/*
 * Pure C11 MoonBit <-> Hermes Kit runtime stub.
 *
 * Invariants:
 *   1. Zero C++ headers: includes only `<moonbit.h>`, POSIX headers, and pure-C
 *      `"hermes_kit_abi.h"`.
 *   2. Managed Perceus RC handles (`RuntimeBox`, `ValueBox`, `HbcBox`) allocate
 *      with `moonbit_make_external_object` (never marked `#external` in `.mbt`).
 *   3. Zero-transcode UTF-16LE strings: `moonbit_string_t` is passed directly
 *      as `const uint16_t *` to `hk_*_utf16` and filled in-place via
 *      `moonbit_make_string_raw`.
 *   4. Scoped MoonBit GIL (`HERMES_GIL_RELEASE_SCOPE` / `HERMES_GIL_HOLD_SCOPE`):
 *      lock-free single-threaded fast path when `g_gil_sources == 0`.
 */

#define NAPI_VERSION 10
#include "hermes_kit_abi.h"
#include "include/hermes/napi/node_api.h"
#include "include/mbt_shunit.h"

#include <moonbit.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <malloc.h>
#include <windows.h>
#define HERMES_TLS __declspec(thread)
#else
#include <fcntl.h>
#include <pthread.h>
#include <stdatomic.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#ifdef __APPLE__
#include <mach-o/dyld.h>
#endif
#define HERMES_TLS _Thread_local
#endif

#if !defined(_WIN32) && (defined(__GNUC__) || defined(__clang__))
#pragma GCC visibility push(hidden)
#endif

/* --- Portable Atomics & Scoped MoonBit GIL ------------------------------- */
static HERMES_TLS int32_t g_gil_depth = 0;
static HERMES_TLS int32_t g_gil_base = 0;
static HERMES_TLS int32_t g_gil_foreign = 0;
static HERMES_TLS int32_t g_is_home_tls = 0;

typedef struct DeferredDecrefNode {
  void *mbt_obj;
  struct DeferredDecrefNode *next;
} DeferredDecrefNode;

#ifdef _WIN32
static INIT_ONCE g_gil_once = INIT_ONCE_STATIC_INIT;
static CRITICAL_SECTION g_gil_cs;
static DWORD g_home_tid = 0;
static volatile LONG64 g_gil_sources = 0;

static BOOL CALLBACK init_gil_win32(PINIT_ONCE once, PVOID param, PVOID *ctx) {
  (void)once;
  (void)param;
  (void)ctx;
  InitializeCriticalSection(&g_gil_cs);
  g_home_tid = GetCurrentThreadId();
  return TRUE;
}

static inline void ensure_home_init(void) {
  InitOnceExecuteOnce(&g_gil_once, init_gil_win32, NULL, NULL);
}

static inline int is_home_thread(void) {
  int32_t cached = g_is_home_tls;
  if (cached != 0) return cached > 0;
  ensure_home_init();
  int ok = (GetCurrentThreadId() == g_home_tid) ? 1 : 0;
  g_is_home_tls = ok ? 1 : -1;
  return ok;
}

static DeferredDecrefNode *volatile g_deferred_decref_head = NULL;
static inline void push_deferred_decref(DeferredDecrefNode *n) {
  for (;;) {
    DeferredDecrefNode *old = g_deferred_decref_head;
    n->next = old;
    if (InterlockedCompareExchangePointer((PVOID volatile *)&g_deferred_decref_head, n, old) == old) {
      break;
    }
  }
}
static inline DeferredDecrefNode *pop_all_deferred_decrefs(void) {
  return (DeferredDecrefNode *)InterlockedExchangePointer((PVOID volatile *)&g_deferred_decref_head, NULL);
}

static inline void gil_raw_lock(void) {
  ensure_home_init();
  EnterCriticalSection(&g_gil_cs);
}

static inline void gil_raw_unlock(void) {
  LeaveCriticalSection(&g_gil_cs);
}

static inline int64_t sources_load(void) {
  return InterlockedCompareExchange64(&g_gil_sources, 0, 0);
}
static inline void sources_inc(void) { InterlockedIncrement64(&g_gil_sources); }
static inline void sources_dec(void) { InterlockedDecrement64(&g_gil_sources); }

typedef volatile LONG64 hbc_refcnt_t;
static inline void hbc_ref_init(hbc_refcnt_t *p, size_t v) { *p = (LONG64)v; }
static inline void hbc_ref_inc(hbc_refcnt_t *p) { InterlockedIncrement64(p); }
static inline int hbc_ref_dec_is_zero(hbc_refcnt_t *p) {
  return InterlockedDecrement64(p) == 0;
}
#else
static pthread_mutex_t g_gil = PTHREAD_MUTEX_INITIALIZER;
static pthread_t g_home_thread;
static pthread_once_t g_home_once = PTHREAD_ONCE_INIT;
static _Atomic int64_t g_gil_sources = 0;

static void init_home_thread(void) { g_home_thread = pthread_self(); }

static inline void ensure_home_init(void) {
  pthread_once(&g_home_once, init_home_thread);
}

static inline int is_home_thread(void) {
  int32_t cached = g_is_home_tls;
  if (cached != 0) return cached > 0;
  ensure_home_init();
  int ok = (pthread_equal(pthread_self(), g_home_thread) != 0) ? 1 : 0;
  g_is_home_tls = ok ? 1 : -1;
  return ok;
}

static _Atomic(DeferredDecrefNode *) g_deferred_decref_head = NULL;
static inline void push_deferred_decref(DeferredDecrefNode *n) {
  DeferredDecrefNode *old = atomic_load_explicit(&g_deferred_decref_head, memory_order_relaxed);
  do {
    n->next = old;
  } while (!atomic_compare_exchange_weak_explicit(
      &g_deferred_decref_head, &old, n, memory_order_release, memory_order_relaxed));
}
static inline DeferredDecrefNode *pop_all_deferred_decrefs(void) {
  if (atomic_load_explicit(&g_deferred_decref_head, memory_order_relaxed) == NULL) {
    return NULL;
  }
  return atomic_exchange_explicit(&g_deferred_decref_head, NULL, memory_order_acquire);
}

static inline void gil_raw_lock(void) { pthread_mutex_lock(&g_gil); }
static inline void gil_raw_unlock(void) { pthread_mutex_unlock(&g_gil); }

static inline int64_t sources_load(void) {
  return atomic_load_explicit(&g_gil_sources, memory_order_acquire);
}
static inline void sources_inc(void) {
  atomic_fetch_add_explicit(&g_gil_sources, 1, memory_order_acq_rel);
}
static inline void sources_dec(void) {
  atomic_fetch_sub_explicit(&g_gil_sources, 1, memory_order_acq_rel);
}

typedef _Atomic size_t hbc_refcnt_t;
static inline void hbc_ref_init(hbc_refcnt_t *p, size_t v) { atomic_init(p, v); }
static inline void hbc_ref_inc(hbc_refcnt_t *p) {
  atomic_fetch_add_explicit(p, 1, memory_order_relaxed);
}
static inline int hbc_ref_dec_is_zero(hbc_refcnt_t *p) {
  return atomic_fetch_sub_explicit(p, 1, memory_order_acq_rel) == 1;
}
#endif

#define GIL_HELD() (g_gil_depth > 0 || g_gil_base != 0)

static inline void gil_maybe_drop(void) {
  if (g_gil_base && sources_load() <= 0) {
    g_gil_base = 0;
    if (g_gil_depth == 0) {
      gil_raw_unlock();
    }
  }
}

static void gil_source_acquire(void) {
  sources_inc();
  if (!g_gil_foreign && !g_gil_base && is_home_thread()) {
    if (!GIL_HELD()) {
      gil_raw_lock();
    }
    g_gil_base = 1;
  }
}

static void gil_source_release(void) {
  sources_dec();
  gil_maybe_drop();
}

static int32_t gil_release(void) {
  if (!GIL_HELD()) {
    return 0;
  }
  int32_t tok = (g_gil_depth << 1) | (g_gil_base ? 1 : 0);
  g_gil_depth = 0;
  g_gil_base = 0;
  gil_raw_unlock();
  return tok;
}

static void gil_restore(int32_t tok) {
  if (tok <= 0) return;
  if (!GIL_HELD()) {
    gil_raw_lock();
  }
  g_gil_depth = tok >> 1;
  if (tok & 1) g_gil_base = 1;
  gil_maybe_drop();
}

static int32_t gil_enter(void) {
  if (GIL_HELD()) {
    g_gil_depth += 1;
    return 0;
  }
  if (sources_load() <= 0 && is_home_thread()) {
    return 2;
  }
  gil_raw_lock();
  if (!is_home_thread()) g_gil_foreign = 1;
  g_gil_depth = 1;
  return 1;
}

static void gil_exit(int32_t acq) {
  if (acq == 2) return;
  if (acq == 0) {
    g_gil_depth -= 1;
    return;
  }
  g_gil_depth = 0;
  if (!g_gil_base) {
    gil_raw_unlock();
  }
}

#define HERMES_WITH_GIL_RELEASE(body)       \
  do {                                      \
    int32_t _h_gil_tok = gil_release();     \
    body                                    \
    gil_restore(_h_gil_tok);                \
  } while (0)

#define HERMES_WITH_GIL_HOLD(body)          \
  do {                                      \
    int32_t _h_gil_acq = gil_enter();       \
    body                                    \
    gil_exit(_h_gil_acq);                   \
  } while (0)

/* --- Managed External Object Shells -------------------------------------- */
typedef void (*mbt_drop_cb_fn)(int32_t cb_id);

typedef struct {
  hk_runtime *rt;
  int32_t active_calls;
  int32_t close_requested;
  int32_t foreign_owner;
  int32_t close_hook_id;
  mbt_drop_cb_fn close_hook_invoke;
  mbt_drop_cb_fn close_hook_drop;
} RuntimeShell;

static inline void drain_deferred_mbt_decrefs_locked(void) {
  DeferredDecrefNode *cur = pop_all_deferred_decrefs();
  while (cur) {
    DeferredDecrefNode *nxt = cur->next;
    if (cur->mbt_obj) {
      moonbit_decref(cur->mbt_obj);
    }
    free(cur);
    cur = nxt;
  }
}

static inline void defer_or_run_mbt_decref(void *mbt_obj) {
  if (!mbt_obj) return;
  if (is_home_thread()) {
    HERMES_WITH_GIL_HOLD({
      moonbit_decref(mbt_obj);
      drain_deferred_mbt_decrefs_locked();
    });
    return;
  }
  DeferredDecrefNode *n = (DeferredDecrefNode *)malloc(sizeof(DeferredDecrefNode));
  if (!n) return;
  n->mbt_obj = mbt_obj;
  n->next = NULL;
  push_deferred_decref(n);
}

typedef struct {
  hk_value *val;
} ValueShell;

typedef struct HbcShared {
  hbc_refcnt_t refs;
  uint8_t *data;
  size_t len;
  int from_kit;
  int aligned_alloc;
  moonbit_bytes_t pinned_mbt;
} HbcShared;

typedef struct {
  HbcShared *shared;
} HbcShell;

typedef struct {
  hk_cdp_session *cdp;
} CdpShell;

typedef struct {
  hk_cdp_state *state;
} CdpStateShell;

typedef struct {
  hk_serialized *ser;
} SerializedShell;

static uint8_t *alloc_debugger_writable_hbc(const uint8_t *src, size_t n) {
  size_t cap = (n + 16383u) & ~(size_t)16383u;
  if (cap == 0) cap = 16384u;
#ifdef _WIN32
  uint8_t *buf = (uint8_t *)_aligned_malloc(cap, 16384u);
#else
  void *raw = NULL;
  uint8_t *buf = (posix_memalign(&raw, 16384u, cap) == 0) ? (uint8_t *)raw : NULL;
#endif
  if (!buf) return NULL;
  if (n > 0) memcpy(buf, src, n);
  if (cap > n) memset(buf + n, 0, cap - n);
  return buf;
}

static void runtime_perform_close(RuntimeShell *s) {
  if (!s || !s->rt) return;
  if (s->close_hook_id >= 0 && s->close_hook_invoke) {
    int32_t hid = s->close_hook_id;
    mbt_drop_cb_fn inv = s->close_hook_invoke;
    mbt_drop_cb_fn drp = s->close_hook_drop;
    s->close_hook_id = -1;
    s->close_hook_invoke = NULL;
    s->close_hook_drop = NULL;
    HERMES_WITH_GIL_HOLD({
      inv(hid);
      if (drp) drp(hid);
      drain_deferred_mbt_decrefs_locked();
    });
  }
  hk_runtime *rt = s->rt;
  s->rt = NULL;
  s->close_requested = 1;
  HERMES_WITH_GIL_RELEASE({
    hk_runtime_close(rt);
  });
  if (s->foreign_owner) {
    s->foreign_owner = 0;
    gil_source_release();
  }
}

static void runtime_shell_finalize(void *raw) {
  RuntimeShell *s = (RuntimeShell *)raw;
  if (s && s->rt) {
    hk_runtime *rt = s->rt;
    s->rt = NULL;
    if (s->close_hook_id >= 0 && s->close_hook_drop) {
      HERMES_WITH_GIL_HOLD({
        s->close_hook_drop(s->close_hook_id);
        s->close_hook_id = -1;
      });
    }
    if (hk_runtime_check_owner(rt) == HK_OK) {
      hk_runtime_close(rt);
    }
    if (s->foreign_owner) {
      s->foreign_owner = 0;
      gil_source_release();
    }
  }
}

static void value_shell_finalize(void *raw) {
  ValueShell *s = (ValueShell *)raw;
  if (s && s->val) {
    hk_value *v = s->val;
    s->val = NULL;
    /* Thread-safe ticket retirement: never touches VM off-thread. */
    hk_value_retire(v);
  }
}

static void hbc_shared_release(HbcShared *sh) {
  if (!sh) return;
  if (hbc_ref_dec_is_zero(&sh->refs)) {
    if (sh->pinned_mbt) {
      defer_or_run_mbt_decref(sh->pinned_mbt);
    } else if (sh->data) {
      if (sh->aligned_alloc) {
#ifdef _WIN32
        _aligned_free(sh->data);
#else
        free(sh->data);
#endif
      } else if (sh->from_kit) {
        hk_free_hbc(sh->data);
      } else {
        free(sh->data);
      }
    }
    free(sh);
  }
}

static void hbc_shell_finalize(void *raw) {
  HbcShell *s = (HbcShell *)raw;
  if (s && s->shared) {
    HbcShared *sh = s->shared;
    s->shared = NULL;
    hbc_shared_release(sh);
  }
}

static void cdp_shell_finalize(void *raw) {
  CdpShell *s = (CdpShell *)raw;
  if (s && s->cdp) {
    hk_cdp_session *c = s->cdp;
    s->cdp = NULL;
    hk_cdp_session_close(c);
  }
}

static void cdp_state_shell_finalize(void *raw) {
  CdpStateShell *s = (CdpStateShell *)raw;
  if (s && s->state) {
    hk_cdp_state *st = s->state;
    s->state = NULL;
    hk_cdp_state_free(st);
  }
}

static void serialized_shell_finalize(void *raw) {
  SerializedShell *s = (SerializedShell *)raw;
  if (s && s->ser) {
    hk_serialized *ser = s->ser;
    s->ser = NULL;
    hk_serialized_free(ser);
  }
}

static void hbc_vm_buffer_free(const uint8_t *data, size_t len, void *hint) {
  (void)data;
  (void)len;
  hbc_shared_release((HbcShared *)hint);
}

typedef struct {
  void *base;
  size_t len;
} MmapHint;

static void mmap_vm_buffer_free(const uint8_t *data, size_t len, void *hint) {
  (void)data;
  (void)len;
  MmapHint *mh = (MmapHint *)hint;
  if (mh) {
    if (mh->base && mh->len > 0) {
#ifdef _WIN32
      UnmapViewOfFile(mh->base);
#else
      munmap(mh->base, mh->len);
#endif
    }
    free(mh);
  }
}

static ValueShell *wrap_value(hk_value *v) {
  ValueShell *s = (ValueShell *)moonbit_make_external_object(
      value_shell_finalize, sizeof(ValueShell));
  s->val = v;
  return s;
}

static HbcShell *wrap_hbc(HbcShared *sh) {
  HbcShell *s = (HbcShell *)moonbit_make_external_object(
      hbc_shell_finalize, sizeof(HbcShell));
  s->shared = sh;
  return s;
}

static CdpShell *wrap_cdp(hk_cdp_session *c) {
  CdpShell *s = (CdpShell *)moonbit_make_external_object(
      cdp_shell_finalize, sizeof(CdpShell));
  s->cdp = c;
  return s;
}

static CdpStateShell *wrap_cdp_state(hk_cdp_state *st) {
  CdpStateShell *s = (CdpStateShell *)moonbit_make_external_object(
      cdp_state_shell_finalize, sizeof(CdpStateShell));
  s->state = st;
  return s;
}

static SerializedShell *wrap_serialized(hk_serialized *ser) {
  SerializedShell *s = (SerializedShell *)moonbit_make_external_object(
      serialized_shell_finalize, sizeof(SerializedShell));
  s->ser = ser;
  return s;
}

static inline size_t mbt_str_len(moonbit_string_t s) {
  return s ? (size_t)Moonbit_array_length(s) : 0;
}

static inline size_t mbt_bytes_len(moonbit_bytes_t b) {
  return b ? (size_t)Moonbit_array_length(b) : 0;
}

static char *bytes_to_cstr_temp(moonbit_bytes_t b, char *stack_buf, size_t cap) {
  size_t n = mbt_bytes_len(b);
  char *dst = (n + 1 <= cap) ? stack_buf : (char *)malloc(n + 1);
  if (!dst) return stack_buf;
  if (n > 0) memcpy(dst, b, n);
  dst[n] = '\0';
  return dst;
}

/* --- Exported FFI Entrypoints -------------------------------------------- */

MOONBIT_FFI_EXPORT void mbt_hermes_keep_alive(void *obj) {
#ifdef _WIN32
  MemoryBarrier();
#else
  atomic_signal_fence(memory_order_seq_cst);
#endif
  (void)obj;
}

MOONBIT_FFI_EXPORT uint32_t mbt_hermes_abi_version(void) {
  return hk_abi_version();
}

MOONBIT_FFI_EXPORT uint32_t mbt_hermes_hbc_version(void) {
  return hk_hbc_bytecode_version();
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_jit_compiled_in(void) {
  return hk_jit_compiled_in();
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_debugger_compiled_in(void) {
  return hk_debugger_compiled_in();
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_sampling_profiler_compiled_in(void) {
  return hk_sampling_profiler_compiled_in();
}

MOONBIT_FFI_EXPORT RuntimeShell *mbt_hermes_runtime_new(
    int32_t enable_jit,
    uint32_t jit_threshold,
    int32_t enable_async_gen,
    int32_t enable_microtask,
    int32_t enable_block_scoping,
    uint64_t init_heap,
    uint64_t max_heap,
    uint64_t jit_mem,
    uint32_t release_unused_mode,
    int32_t hardened,
    int32_t enable_eval,
    uint32_t bytecode_warmup_percent) {
  ensure_home_init();
  hk_config cfg;
  memset(&cfg, 0, sizeof(cfg));
  cfg.size = HK_CONFIG_MIN_SIZE;
  cfg.enable_jit = enable_jit ? 1u : 0u;
#if defined(__x86_64__) && (defined(__GNUC__) || defined(__clang__))
  /*
   * Upstream Static Hermes `Runtime::Runtime` (`lib/VM/Runtime.cpp:491`)
   * calls `jitContext_.setEnabled(runtimeConfig.getEnableJIT())` after
   * `runInternalJavaScript()`, overwriting `JITContext`'s constructor-time
   * `!__builtin_cpu_supports("avx")` disablement while leaving `impl_ == nullptr`.
   * Gate `enable_jit` on `__builtin_cpu_supports("avx")` so non-AVX x86_64 hosts
   * (e.g. Rosetta 2 containers) and zeroed `__cpu_model` cross-link stubs fall
   * back cleanly to the bytecode interpreter instead of dereferencing null.
   */
  if (cfg.enable_jit && !__builtin_cpu_supports("avx")) {
    cfg.enable_jit = 0u;
  }
#endif
  cfg.jit_threshold = jit_threshold;
  cfg.enable_async_generators = enable_async_gen ? 1u : 0u;
  cfg.enable_microtask_queue = enable_microtask ? 1u : 0u;
  cfg.enable_block_scoping = enable_block_scoping ? 1u : 0u;
  cfg.init_heap_bytes = init_heap;
  cfg.max_heap_bytes = max_heap;
  cfg.jit_memory_limit_bytes = jit_mem;
  cfg.release_unused_mode = release_unused_mode;
  cfg.hardened = hardened ? 1u : 0u;
  cfg.enable_eval = enable_eval ? 1u : 0u;
  cfg.bytecode_warmup_percent = bytecode_warmup_percent;

  hk_runtime *rt = NULL;
  (void)hk_runtime_new(&cfg, &rt);
  RuntimeShell *s = (RuntimeShell *)moonbit_make_external_object(
      runtime_shell_finalize, sizeof(RuntimeShell));
  s->rt = rt;
  s->active_calls = 0;
  s->close_requested = 0;
  s->foreign_owner = is_home_thread() ? 0 : 1;
  if (s->foreign_owner) {
    gil_source_acquire();
  }
  s->close_hook_id = -1;
  s->close_hook_invoke = NULL;
  s->close_hook_drop = NULL;
  if (!s->foreign_owner) {
    drain_deferred_mbt_decrefs_locked();
  }
  return s;
}

static inline int rt_usable(RuntimeShell *s) {
  return s && s->rt && !s->close_requested && !hk_runtime_is_closed(s->rt);
}

static inline void enter_shell_call(RuntimeShell *sh) {
  if (sh) sh->active_calls += 1;
}

static inline void leave_shell_call(RuntimeShell *sh) {
  if (!sh) return;
  sh->active_calls -= 1;
  if (sh->active_calls == 0 && sh->close_requested && sh->rt) {
    runtime_perform_close(sh);
  }
}

MOONBIT_FFI_EXPORT uint64_t mbt_hermes_raw_napi_env(RuntimeShell *s) {
  return rt_usable(s) ? (uint64_t)(uintptr_t)hk_runtime_napi_env(s->rt) : 0;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_set_close_hook(
    RuntimeShell *s,
    int32_t cb_id,
    void *invoke,
    void *drop_cb) {
  if (!rt_usable(s)) {
    if (drop_cb) ((mbt_drop_cb_fn)drop_cb)(cb_id);
    return HK_ERR_CLOSED;
  }
  if (s->close_hook_id >= 0 && s->close_hook_drop) {
    s->close_hook_drop(s->close_hook_id);
  }
  s->close_hook_id = cb_id;
  s->close_hook_invoke = (mbt_drop_cb_fn)invoke;
  s->close_hook_drop = (mbt_drop_cb_fn)drop_cb;
  return HK_OK;
}

MOONBIT_FFI_EXPORT RuntimeShell *mbt_hermes_retain_shell(uint64_t shell_addr) {
  RuntimeShell *s = (RuntimeShell *)(uintptr_t)shell_addr;
  if (s) moonbit_incref(s);
  return s;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_runtime_valid(RuntimeShell *s) {
  return rt_usable(s) ? 1 : 0;
}

MOONBIT_FFI_EXPORT void mbt_hermes_runtime_close(RuntimeShell *s) {
  if (!s || !s->rt) return;
  s->close_requested = 1;
  if (s->active_calls > 0) {
    /* Defer actual VM destruction until outermost host dispatch unwinds! */
    return;
  }
  runtime_perform_close(s);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_runtime_is_closed(RuntimeShell *s) {
  return !rt_usable(s) ? 1 : 0;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_active_calls(RuntimeShell *s) {
  return s ? s->active_calls : 0;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_runtime_check_owner(RuntimeShell *s) {
  if (!s || !s->rt) return HK_ERR_CLOSED;
  return hk_runtime_check_owner(s->rt);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_last_error_code(RuntimeShell *s) {
  return (s && s->rt) ? hk_last_error_code(s->rt) : HK_ERR_CLOSED;
}

MOONBIT_FFI_EXPORT moonbit_string_t mbt_hermes_last_error_string(RuntimeShell *s) {
  if (!s || !s->rt) {
    return moonbit_make_string_raw(0);
  }
  size_t len = 0;
  const uint16_t *u16 = hk_last_error_utf16(s->rt, &len);
  moonbit_string_t out = moonbit_make_string_raw((int32_t)len);
  if (len > 0 && u16) {
    memcpy(out, u16, len * sizeof(uint16_t));
  }
  return out;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_drain_microtasks(RuntimeShell *s, int32_t max_hint) {
  if (!rt_usable(s)) return HK_ERR_CLOSED;
  enter_shell_call(s);
  int32_t rc = HK_OK;
  HERMES_WITH_GIL_RELEASE({
    rc = hk_drain_microtasks(s->rt, max_hint);
  });
  leave_shell_call(s);
  return rc;
}

typedef struct {
  int32_t cb_id;
  mbt_drop_cb_fn invoke;
  mbt_drop_cb_fn drop_cb;
} WakeupHookCtx;

static void wakeup_trampoline(void *user_data) {
  WakeupHookCtx *ctx = (WakeupHookCtx *)user_data;
  if (!ctx || !ctx->invoke) return;
  HERMES_WITH_GIL_HOLD({
    ctx->invoke(ctx->cb_id);
  });
}

static void wakeup_finalize(void *user_data) {
  WakeupHookCtx *ctx = (WakeupHookCtx *)user_data;
  if (!ctx) return;
  HERMES_WITH_GIL_HOLD({
    if (ctx->drop_cb) ctx->drop_cb(ctx->cb_id);
  });
  gil_source_release();
  free(ctx);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_set_wakeup_hook(
    RuntimeShell *s,
    int32_t cb_id,
    void *invoke,
    void *drop_cb) {
  if (!rt_usable(s)) {
    if (drop_cb) ((mbt_drop_cb_fn)drop_cb)(cb_id);
    return HK_ERR_CLOSED;
  }
  WakeupHookCtx *ctx = (WakeupHookCtx *)malloc(sizeof(WakeupHookCtx));
  if (!ctx) {
    if (drop_cb) ((mbt_drop_cb_fn)drop_cb)(cb_id);
    return HK_ERR_OOM;
  }
  ctx->cb_id = cb_id;
  ctx->invoke = (mbt_drop_cb_fn)invoke;
  ctx->drop_cb = (mbt_drop_cb_fn)drop_cb;
  gil_source_acquire();
  hk_set_wakeup_handler(s->rt, wakeup_trampoline, ctx, wakeup_finalize);
  return HK_OK;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_drain_platform_tasks(
    RuntimeShell *s,
    int32_t max_tasks,
    int32_t *status_out) {
  if (!rt_usable(s)) {
    status_out[0] = HK_ERR_CLOSED;
    return 0;
  }
  int32_t ran = 0;
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_RELEASE({
    rc = hk_drain_platform_tasks(s->rt, max_tasks, &ran);
  });
  leave_shell_call(s);
  status_out[0] = rc;
  return ran;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_has_pending_async_work(RuntimeShell *s) {
  return rt_usable(s) ? hk_has_pending_async_work(s->rt) : 0;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_collect_garbage(RuntimeShell *s) {
  if (!s || !s->rt) return HK_ERR_CLOSED;
  int32_t rc = HK_OK;
  HERMES_WITH_GIL_RELEASE({
    rc = hk_collect_garbage(s->rt);
  });
  return rc;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_collect_garbage_cause(
    RuntimeShell *s,
    moonbit_bytes_t cause_utf8) {
  if (!s || !s->rt) return HK_ERR_CLOSED;
  char cause_stack[128];
  char *cause = bytes_to_cstr_temp(cause_utf8, cause_stack, sizeof(cause_stack));
  int32_t rc = HK_OK;
  HERMES_WITH_GIL_RELEASE({
    rc = hk_collect_garbage_with_cause(s->rt, cause);
  });
  if (cause != cause_stack) free(cause);
  return rc;
}

MOONBIT_FFI_EXPORT void mbt_hermes_watch_time_limit(RuntimeShell *s, uint32_t timeout_ms) {
  if (s && s->rt) hk_watch_time_limit(s->rt, timeout_ms);
}

MOONBIT_FFI_EXPORT void mbt_hermes_unwatch_time_limit(RuntimeShell *s) {
  if (s && s->rt) hk_unwatch_time_limit(s->rt);
}

MOONBIT_FFI_EXPORT void mbt_hermes_trigger_async_timeout(RuntimeShell *s) {
  if (s && s->rt) hk_trigger_async_timeout(s->rt);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_cancel_async_timeout(
    RuntimeShell *s,
    int32_t *status_out) {
  if (!s || !s->rt) {
    status_out[0] = HK_ERR_CLOSED;
    return 0;
  }
  int32_t cancelled = 0;
  status_out[0] = hk_cancel_async_timeout(s->rt, &cancelled);
  return cancelled;
}

MOONBIT_FFI_EXPORT void mbt_hermes_reset_timezone_cache(RuntimeShell *s) {
  if (s && s->rt) hk_reset_timezone_cache(s->rt);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_clear_timers(RuntimeShell *s) {
  if (!rt_usable(s)) return HK_ERR_CLOSED;
  return hk_clear_timers(s->rt);
}

typedef void (*mbt_console_msg_fn)(
    int32_t cb_id,
    int32_t level,
    uint64_t u16_ptr,
    int32_t u16_len);

typedef struct {
  int32_t cb_id;
  mbt_console_msg_fn invoke;
  mbt_drop_cb_fn drop_cb;
} ConsoleHookCtx;

static void console_trampoline(
    void *user_data,
    int32_t level,
    const uint16_t *msg_u16,
    size_t msg_len) {
  ConsoleHookCtx *ctx = (ConsoleHookCtx *)user_data;
  if (!ctx || !ctx->invoke) return;
  HERMES_WITH_GIL_HOLD({
    ctx->invoke(ctx->cb_id, level, (uint64_t)(uintptr_t)msg_u16, (int32_t)msg_len);
  });
}

static void console_finalize(void *user_data) {
  ConsoleHookCtx *ctx = (ConsoleHookCtx *)user_data;
  if (!ctx) return;
  HERMES_WITH_GIL_HOLD({
    if (ctx->drop_cb) ctx->drop_cb(ctx->cb_id);
  });
  free(ctx);
}

MOONBIT_FFI_EXPORT moonbit_string_t mbt_hermes_string_from_u16_raw(
    uint64_t ptr,
    int32_t len) {
  if (ptr == 0 || len <= 0) return moonbit_make_string_raw(0);
  moonbit_string_t out = moonbit_make_string_raw(len);
  memcpy(out, (const void *)(uintptr_t)ptr, (size_t)len * sizeof(uint16_t));
  return out;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_set_console_hook(
    RuntimeShell *s,
    int32_t cb_id,
    void *invoke,
    void *drop_cb) {
  if (!rt_usable(s)) {
    if (drop_cb) ((mbt_drop_cb_fn)drop_cb)(cb_id);
    return HK_ERR_CLOSED;
  }
  ConsoleHookCtx *ctx = (ConsoleHookCtx *)malloc(sizeof(ConsoleHookCtx));
  if (!ctx) {
    if (drop_cb) ((mbt_drop_cb_fn)drop_cb)(cb_id);
    return HK_ERR_OOM;
  }
  ctx->cb_id = cb_id;
  ctx->invoke = (mbt_console_msg_fn)invoke;
  ctx->drop_cb = (mbt_drop_cb_fn)drop_cb;
  hk_set_console_handler(s->rt, console_trampoline, ctx, console_finalize);
  return HK_OK;
}

MOONBIT_FFI_EXPORT SerializedShell *mbt_hermes_val_serialize(
    RuntimeShell *s,
    ValueShell *val,
    ValueShell **transfers,
    int32_t transfer_count,
    int32_t *status_out) {
  if (!rt_usable(s)) {
    status_out[0] = HK_ERR_CLOSED;
    return wrap_serialized(NULL);
  }
  hk_value *stack_tr[16];
  hk_value **tr_ptrs = NULL;
  if (transfer_count > 0) {
    tr_ptrs = (transfer_count <= 16)
        ? stack_tr
        : (hk_value **)malloc((size_t)transfer_count * sizeof(hk_value *));
    for (int32_t i = 0; i < transfer_count; ++i) {
      tr_ptrs[i] = transfers[i] ? transfers[i]->val : NULL;
    }
  }
  hk_serialized *ser = NULL;
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_RELEASE({
    rc = hk_value_serialize(
        s->rt,
        val ? val->val : NULL,
        tr_ptrs,
        transfer_count > 0 ? (size_t)transfer_count : 0,
        &ser);
  });
  leave_shell_call(s);
  if (tr_ptrs && tr_ptrs != stack_tr) free(tr_ptrs);
  status_out[0] = rc;
  return wrap_serialized(ser);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_val_deserialize(
    RuntimeShell *s,
    SerializedShell *ser,
    int32_t *status_out) {
  if (!rt_usable(s)) {
    status_out[0] = HK_ERR_CLOSED;
    return wrap_value(NULL);
  }
  if (!ser || !ser->ser) {
    status_out[0] = HK_ERR_INVALID_ARG;
    return wrap_value(NULL);
  }
  hk_value *out = NULL;
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_RELEASE({
    rc = hk_value_deserialize(s->rt, ser->ser, &out);
  });
  leave_shell_call(s);
  status_out[0] = rc;
  return wrap_value(out);
}

MOONBIT_FFI_EXPORT uint64_t mbt_hermes_live_values(RuntimeShell *s) {
  return (s && s->rt) ? (uint64_t)hk_live_value_count(s->rt) : 0;
}

MOONBIT_FFI_EXPORT HbcShell *mbt_hermes_compile_hbc(
    RuntimeShell *s,
    moonbit_bytes_t src_utf8,
    moonbit_bytes_t url_utf8,
    uint32_t flags,
    int32_t *status_out) {
  if (!s || !s->rt) {
    status_out[0] = HK_ERR_CLOSED;
    return wrap_hbc(NULL);
  }
  char url_stack[256];
  char *url = bytes_to_cstr_temp(url_utf8, url_stack, sizeof(url_stack));
  uint8_t *hbc_ptr = NULL;
  size_t hbc_len = 0;
  int32_t rc = HK_OK;
  HERMES_WITH_GIL_RELEASE({
    rc = hk_compile_to_hbc(
        s->rt, src_utf8, mbt_bytes_len(src_utf8), url, flags, &hbc_ptr, &hbc_len);
  });
  if (url != url_stack) free(url);
  status_out[0] = rc;
  if (rc != HK_OK || !hbc_ptr) {
    return wrap_hbc(NULL);
  }
  HbcShared *sh = (HbcShared *)malloc(sizeof(HbcShared));
  if (!sh) {
    hk_free_hbc(hbc_ptr);
    status_out[0] = HK_ERR_OOM;
    return wrap_hbc(NULL);
  }
  hbc_ref_init(&sh->refs, 1);
  sh->len = hbc_len;
  sh->pinned_mbt = NULL;
  if (hk_debugger_compiled_in()) {
    /* Debugger patches breakpoint opcodes via mprotect; isolate onto a 16KB page. */
    uint8_t *aligned = alloc_debugger_writable_hbc(hbc_ptr, hbc_len);
    hk_free_hbc(hbc_ptr);
    if (!aligned) {
      free(sh);
      status_out[0] = HK_ERR_OOM;
      return wrap_hbc(NULL);
    }
    sh->data = aligned;
    sh->from_kit = 0;
    sh->aligned_alloc = 1;
  } else {
    sh->data = hbc_ptr;
    sh->from_kit = 1;
    sh->aligned_alloc = 0;
  }
  return wrap_hbc(sh);
}

MOONBIT_FFI_EXPORT HbcShell *mbt_hermes_hbc_from_bytes_slice(
    moonbit_bytes_t bytes,
    int32_t offset,
    int32_t slice_len) {
  size_t total = mbt_bytes_len(bytes);
  if (offset < 0 || slice_len <= 0 || (size_t)offset > total ||
      (size_t)slice_len > total - (size_t)offset) {
    return wrap_hbc(NULL);
  }
  const uint8_t *src = (const uint8_t *)bytes + (size_t)offset;
  size_t n = (size_t)slice_len;
  if (hk_debugger_compiled_in()) {
    uint8_t *aligned = alloc_debugger_writable_hbc(src, n);
    if (!aligned) return wrap_hbc(NULL);
    HbcShared *sh = (HbcShared *)malloc(sizeof(HbcShared));
    if (!sh) {
#ifdef _WIN32
      _aligned_free(aligned);
#else
      free(aligned);
#endif
      return wrap_hbc(NULL);
    }
    hbc_ref_init(&sh->refs, 1);
    sh->data = aligned;
    sh->len = n;
    sh->from_kit = 0;
    sh->aligned_alloc = 1;
    sh->pinned_mbt = NULL;
    return wrap_hbc(sh);
  }
  if ((((uintptr_t)src) & 7u) == 0) {
    HbcShared *sh = (HbcShared *)malloc(sizeof(HbcShared));
    if (!sh) return wrap_hbc(NULL);
    moonbit_incref(bytes);
    hbc_ref_init(&sh->refs, 1);
    sh->data = (uint8_t *)src;
    sh->len = n;
    sh->from_kit = 0;
    sh->aligned_alloc = 0;
    sh->pinned_mbt = bytes;
    return wrap_hbc(sh);
  }
  uint8_t *copy = (uint8_t *)malloc(n);
  if (!copy) return wrap_hbc(NULL);
  memcpy(copy, src, n);
  HbcShared *sh = (HbcShared *)malloc(sizeof(HbcShared));
  if (!sh) {
    free(copy);
    return wrap_hbc(NULL);
  }
  hbc_ref_init(&sh->refs, 1);
  sh->data = copy;
  sh->len = n;
  sh->from_kit = 0;
  sh->aligned_alloc = 0;
  sh->pinned_mbt = NULL;
  return wrap_hbc(sh);
}

MOONBIT_FFI_EXPORT HbcShell *mbt_hermes_hbc_from_bytes(moonbit_bytes_t bytes) {
  return mbt_hermes_hbc_from_bytes_slice(bytes, 0, (int32_t)mbt_bytes_len(bytes));
}

MOONBIT_FFI_EXPORT moonbit_bytes_t mbt_hermes_hbc_to_bytes(HbcShell *hbc) {
  if (!hbc || !hbc->shared || !hbc->shared->data) {
    return moonbit_make_bytes(0, 0);
  }
  size_t n = hbc->shared->len;
  moonbit_bytes_t out = moonbit_make_bytes((int32_t)n, 0);
  if (n > 0) memcpy(out, hbc->shared->data, n);
  return out;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_hbc_size(HbcShell *hbc) {
  return (hbc && hbc->shared) ? (int32_t)hbc->shared->len : 0;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_is_hbc_slice(
    moonbit_bytes_t bytes,
    int32_t offset,
    int32_t slice_len) {
  size_t total = mbt_bytes_len(bytes);
  if (offset < 0 || slice_len <= 0 || (size_t)offset > total ||
      (size_t)slice_len > total - (size_t)offset) {
    return 0;
  }
  return hk_is_hbc_bytecode((const uint8_t *)bytes + (size_t)offset, (size_t)slice_len);
}

MOONBIT_FFI_EXPORT moonbit_bytes_t mbt_hermes_hbc_sanity_check_slice(
    moonbit_bytes_t bytes,
    int32_t offset,
    int32_t slice_len,
    int32_t *ok_out) {
  size_t total = mbt_bytes_len(bytes);
  if (offset < 0 || slice_len < 0 || (size_t)offset > total ||
      (size_t)slice_len > total - (size_t)offset) {
    ok_out[0] = 0;
    const char *msg = "slice out of bounds";
    size_t ml = strlen(msg);
    moonbit_bytes_t out = moonbit_make_bytes((int32_t)ml, 0);
    memcpy(out, msg, ml);
    return out;
  }
  char err_buf[512];
  size_t err_len = 0;
  int32_t ok = hk_hbc_sanity_check(
      (const uint8_t *)bytes + (size_t)offset,
      (size_t)slice_len,
      err_buf,
      sizeof(err_buf),
      &err_len);
  ok_out[0] = ok;
  if (ok || err_len == 0) {
    return moonbit_make_bytes(0, 0);
  }
  moonbit_bytes_t out = moonbit_make_bytes((int32_t)err_len, 0);
  memcpy(out, err_buf, err_len);
  return out;
}

MOONBIT_FFI_EXPORT void mbt_hermes_prefetch_hbc_slice(
    moonbit_bytes_t bytes,
    int32_t offset,
    int32_t slice_len) {
  size_t total = mbt_bytes_len(bytes);
  if (offset < 0 || slice_len <= 0 || (size_t)offset > total ||
      (size_t)slice_len > total - (size_t)offset) {
    return;
  }
  hk_prefetch_hbc((const uint8_t *)bytes + (size_t)offset, (size_t)slice_len);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_hbc_epilogue_slice(
    moonbit_bytes_t bytes,
    int32_t offset,
    int32_t slice_len,
    int32_t *ep_off_out,
    int32_t *ep_len_out) {
  ep_off_out[0] = 0;
  ep_len_out[0] = 0;
  size_t total = mbt_bytes_len(bytes);
  if (offset < 0 || slice_len <= 0 || (size_t)offset > total ||
      (size_t)slice_len > total - (size_t)offset) {
    return HK_ERR_INVALID_ARG;
  }
  const uint8_t *ep_ptr = NULL;
  size_t ep_len = 0;
  int32_t rc = hk_get_hbc_epilogue(
      (const uint8_t *)bytes + (size_t)offset, (size_t)slice_len, &ep_ptr, &ep_len);
  if (rc != HK_OK) return rc;
  if (ep_ptr && ep_len > 0) {
    ep_off_out[0] = (int32_t)(ep_ptr - (const uint8_t *)bytes);
    ep_len_out[0] = (int32_t)ep_len;
  }
  return HK_OK;
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_eval_utf8(
    RuntimeShell *s,
    moonbit_bytes_t src_utf8,
    moonbit_bytes_t url_utf8,
    uint32_t flags,
    int32_t *status_out) {
  if (!rt_usable(s)) {
    status_out[0] = HK_ERR_CLOSED;
    return wrap_value(NULL);
  }
  char url_stack[256];
  char *url = bytes_to_cstr_temp(url_utf8, url_stack, sizeof(url_stack));
  hk_value *val = NULL;
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_RELEASE({
    rc = hk_eval_utf8(s->rt, src_utf8, mbt_bytes_len(src_utf8), url, flags, &val);
  });
  leave_shell_call(s);
  if (url != url_stack) free(url);
  status_out[0] = rc;
  return wrap_value(val);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_eval_utf8_slice(
    RuntimeShell *s,
    moonbit_bytes_t bytes,
    int32_t offset,
    int32_t slice_len,
    moonbit_bytes_t url_utf8,
    uint32_t flags,
    int32_t *status_out) {
  if (!rt_usable(s)) {
    status_out[0] = HK_ERR_CLOSED;
    return wrap_value(NULL);
  }
  size_t total = mbt_bytes_len(bytes);
  if (offset < 0 || slice_len < 0 || (size_t)offset > total ||
      (size_t)slice_len > total - (size_t)offset) {
    status_out[0] = HK_ERR_INVALID_ARG;
    return wrap_value(NULL);
  }
  char url_stack[256];
  char *url = bytes_to_cstr_temp(url_utf8, url_stack, sizeof(url_stack));
  const uint8_t *src = (const uint8_t *)bytes + (size_t)offset;
  hk_value *val = NULL;
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_RELEASE({
    rc = hk_eval_utf8(s->rt, src, (size_t)slice_len, url, flags, &val);
  });
  leave_shell_call(s);
  if (url != url_stack) free(url);
  status_out[0] = rc;
  return wrap_value(val);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_compile_module_func_slice(
    RuntimeShell *s,
    moonbit_bytes_t bytes,
    int32_t offset,
    int32_t slice_len,
    moonbit_bytes_t url_utf8,
    uint32_t flags,
    int32_t *status_out) {
  if (!rt_usable(s)) {
    status_out[0] = HK_ERR_CLOSED;
    return wrap_value(NULL);
  }
  size_t total = mbt_bytes_len(bytes);
  if (offset < 0 || slice_len < 0 || (size_t)offset > total ||
      (size_t)slice_len > total - (size_t)offset) {
    status_out[0] = HK_ERR_INVALID_ARG;
    return wrap_value(NULL);
  }
  static const char prefix[] = "(function(module,exports,require,hot){";
  static const char suffix[] = "\n})";
  const size_t pre_len = sizeof(prefix) - 1;
  const size_t suf_len = sizeof(suffix) - 1;
  const uint8_t *src = (const uint8_t *)bytes + (size_t)offset;
  size_t body_len = (size_t)slice_len;
  if (body_len >= 3 && src[0] == 0xEF && src[1] == 0xBB && src[2] == 0xBF) {
    src += 3;
    body_len -= 3;
  }
  size_t wrapped_len = pre_len + body_len + suf_len;
  uint8_t stack_buf[4096];
  uint8_t *wrapped = (wrapped_len <= sizeof(stack_buf))
      ? stack_buf
      : (uint8_t *)malloc(wrapped_len);
  if (!wrapped) {
    status_out[0] = HK_ERR_OOM;
    return wrap_value(NULL);
  }
  memcpy(wrapped, prefix, pre_len);
  if (body_len > 0) {
    memcpy(wrapped + pre_len, src, body_len);
    if (body_len >= 2 && src[0] == '#' && src[1] == '!') {
      wrapped[pre_len] = '/';
      wrapped[pre_len + 1] = '/';
    }
  }
  memcpy(wrapped + pre_len + body_len, suffix, suf_len);

  char url_stack[256];
  char *url = bytes_to_cstr_temp(url_utf8, url_stack, sizeof(url_stack));
  hk_value *val = NULL;
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_RELEASE({
    rc = hk_eval_utf8(s->rt, wrapped, wrapped_len, url, flags, &val);
  });
  leave_shell_call(s);
  if (url != url_stack) free(url);
  if (wrapped != stack_buf) free(wrapped);
  status_out[0] = rc;
  return wrap_value(val);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_eval_utf8_with_source_map(
    RuntimeShell *s,
    moonbit_bytes_t src_bytes,
    int32_t src_off,
    int32_t src_len,
    moonbit_bytes_t map_bytes,
    int32_t map_off,
    int32_t map_len,
    moonbit_bytes_t url_utf8,
    int32_t *status_out) {
  if (!rt_usable(s)) {
    status_out[0] = HK_ERR_CLOSED;
    return wrap_value(NULL);
  }
  size_t src_total = mbt_bytes_len(src_bytes);
  size_t map_total = mbt_bytes_len(map_bytes);
  if (src_off < 0 || src_len < 0 || (size_t)src_off > src_total ||
      (size_t)src_len > src_total - (size_t)src_off || map_off < 0 || map_len < 0 ||
      (size_t)map_off > map_total || (size_t)map_len > map_total - (size_t)map_off) {
    status_out[0] = HK_ERR_INVALID_ARG;
    return wrap_value(NULL);
  }
  char url_stack[256];
  char *url = bytes_to_cstr_temp(url_utf8, url_stack, sizeof(url_stack));
  const uint8_t *src_ptr = (const uint8_t *)src_bytes + (size_t)src_off;
  const uint8_t *map_ptr = (const uint8_t *)map_bytes + (size_t)map_off;
  hk_value *val = NULL;
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_RELEASE({
    rc = hk_eval_utf8_with_source_map(
        s->rt, src_ptr, (size_t)src_len, map_ptr, (size_t)map_len, url, &val);
  });
  leave_shell_call(s);
  if (url != url_stack) free(url);
  status_out[0] = rc;
  return wrap_value(val);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_eval_hbc(
    RuntimeShell *s,
    HbcShell *hbc,
    moonbit_bytes_t url_utf8,
    int32_t persistent,
    int32_t *status_out) {
  if (!rt_usable(s)) {
    status_out[0] = HK_ERR_CLOSED;
    return wrap_value(NULL);
  }
  if (!hbc || !hbc->shared || !hbc->shared->data || hbc->shared->len == 0) {
    status_out[0] = HK_ERR_BYTECODE;
    return wrap_value(NULL);
  }
  char url_stack[256];
  char *url = bytes_to_cstr_temp(url_utf8, url_stack, sizeof(url_stack));
  HbcShared *sh = hbc->shared;
  hbc_ref_inc(&sh->refs);
  hk_value *val = NULL;
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_RELEASE({
    rc = hk_eval_hbc(
        s->rt, sh->data, sh->len, hbc_vm_buffer_free, sh, url, persistent, &val);
  });
  leave_shell_call(s);
  if (url != url_stack) free(url);
  status_out[0] = rc;
  return wrap_value(val);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_eval_hbc_bytes_slice(
    RuntimeShell *s,
    moonbit_bytes_t bytes,
    int32_t offset,
    int32_t slice_len,
    moonbit_bytes_t url_utf8,
    int32_t persistent,
    int32_t *status_out) {
  HbcShell *hbc = mbt_hermes_hbc_from_bytes_slice(bytes, offset, slice_len);
  ValueShell *res = mbt_hermes_eval_hbc(s, hbc, url_utf8, persistent, status_out);
  moonbit_decref(hbc);
  return res;
}

#ifdef _WIN32
static wchar_t *utf8_to_wide_alloc(const char *u8) {
  int wlen = MultiByteToWideChar(CP_UTF8, 0, u8, -1, NULL, 0);
  if (wlen <= 0) return NULL;
  wchar_t *wbuf = (wchar_t *)malloc((size_t)wlen * sizeof(wchar_t));
  if (!wbuf) return NULL;
  MultiByteToWideChar(CP_UTF8, 0, u8, -1, wbuf, wlen);
  return wbuf;
}

static ValueShell *eval_mmap_win32_handle_slice(
    RuntimeShell *s,
    HANDLE hf,
    int64_t offset,
    int64_t slice_len,
    int close_handle,
    moonbit_bytes_t url_utf8,
    int32_t *status_out) {
  if (!rt_usable(s)) {
    if (close_handle && hf != INVALID_HANDLE_VALUE) CloseHandle(hf);
    status_out[0] = HK_ERR_CLOSED;
    return wrap_value(NULL);
  }
  LARGE_INTEGER fsize;
  if (hf == INVALID_HANDLE_VALUE || offset < 0 || !GetFileSizeEx(hf, &fsize) || fsize.QuadPart <= 0) {
    if (close_handle && hf != INVALID_HANDLE_VALUE) CloseHandle(hf);
    status_out[0] = HK_ERR_BYTECODE;
    return wrap_value(NULL);
  }
  int64_t actual_len = slice_len <= 0 ? (fsize.QuadPart - offset) : slice_len;
  if (actual_len <= 0 || offset + actual_len > fsize.QuadPart) {
    if (close_handle) CloseHandle(hf);
    status_out[0] = HK_ERR_BYTECODE;
    return wrap_value(NULL);
  }
  SYSTEM_INFO si;
  GetSystemInfo(&si);
  int64_t gran = si.dwAllocationGranularity > 0 ? (int64_t)si.dwAllocationGranularity : 65536;
  int64_t pa_off = offset & ~(gran - 1);
  size_t delta = (size_t)(offset - pa_off);
  size_t map_len = delta + (size_t)actual_len;

  int dbg_cow = hk_debugger_compiled_in() != 0;
  HANDLE hmap = CreateFileMappingW(
      hf, NULL, dbg_cow ? PAGE_WRITECOPY : PAGE_READONLY, 0, 0, NULL);
  if (close_handle) CloseHandle(hf);
  if (!hmap) {
    status_out[0] = HK_ERR_OOM;
    return wrap_value(NULL);
  }
  void *base = MapViewOfFile(
      hmap,
      dbg_cow ? FILE_MAP_COPY : FILE_MAP_READ,
      (DWORD)((uint64_t)pa_off >> 32),
      (DWORD)((uint64_t)pa_off & 0xFFFFFFFFULL),
      map_len);
  CloseHandle(hmap);
  if (!base) {
    status_out[0] = HK_ERR_OOM;
    return wrap_value(NULL);
  }
  MmapHint *mh = (MmapHint *)malloc(sizeof(MmapHint));
  mh->base = base;
  mh->len = map_len;
  char url_stack[256];
  char *url = bytes_to_cstr_temp(url_utf8, url_stack, sizeof(url_stack));
  hk_value *val = NULL;
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_RELEASE({
    rc = hk_eval_hbc(
        s->rt,
        (const uint8_t *)base + delta,
        (size_t)actual_len,
        mmap_vm_buffer_free,
        mh,
        url,
        1,
        &val);
  });
  leave_shell_call(s);
  if (url != url_stack) free(url);
  status_out[0] = rc;
  return wrap_value(val);
}

static ValueShell *eval_mmap_path_slice_win32(
    RuntimeShell *s,
    moonbit_bytes_t path_utf8,
    int64_t offset,
    int64_t slice_len,
    moonbit_bytes_t url_utf8,
    int32_t *status_out) {
  char path_stack[512];
  char *path = bytes_to_cstr_temp(path_utf8, path_stack, sizeof(path_stack));
  wchar_t *wpath = utf8_to_wide_alloc(path);
  if (path != path_stack) free(path);
  if (!wpath) {
    status_out[0] = HK_ERR_INVALID_ARG;
    return wrap_value(NULL);
  }
  HANDLE hf = CreateFileW(
      wpath,
      GENERIC_READ,
      FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
      NULL,
      OPEN_EXISTING,
      FILE_ATTRIBUTE_NORMAL,
      NULL);
  free(wpath);
  if (hf == INVALID_HANDLE_VALUE) {
    status_out[0] = HK_ERR_INVALID_ARG;
    return wrap_value(NULL);
  }
  return eval_mmap_win32_handle_slice(s, hf, offset, slice_len, 1, url_utf8, status_out);
}
#else
static ValueShell *eval_mmap_fd_slice_impl(
    RuntimeShell *s,
    int fd,
    int64_t offset,
    int64_t slice_len,
    int close_fd,
    moonbit_bytes_t url_utf8,
    int32_t *status_out) {
  if (!rt_usable(s)) {
    if (close_fd && fd >= 0) close(fd);
    status_out[0] = HK_ERR_CLOSED;
    return wrap_value(NULL);
  }
  if (fd < 0 || offset < 0) {
    if (close_fd && fd >= 0) close(fd);
    status_out[0] = HK_ERR_INVALID_ARG;
    return wrap_value(NULL);
  }
  struct stat st;
  if (fstat(fd, &st) != 0 || st.st_size <= 0) {
    if (close_fd) close(fd);
    status_out[0] = HK_ERR_BYTECODE;
    return wrap_value(NULL);
  }
  int64_t actual_len = slice_len;
  if (actual_len <= 0) {
    actual_len = (int64_t)st.st_size - offset;
  }
  if (actual_len <= 0 || offset + actual_len > (int64_t)st.st_size) {
    if (close_fd) close(fd);
    status_out[0] = HK_ERR_BYTECODE;
    return wrap_value(NULL);
  }
  long page_sz = sysconf(_SC_PAGESIZE);
  if (page_sz <= 0) page_sz = 4096;
  int64_t pa_off = offset & ~((int64_t)page_sz - 1);
  size_t delta = (size_t)(offset - pa_off);
  size_t map_len = delta + (size_t)actual_len;

  void *base = mmap(NULL, map_len, PROT_READ, MAP_PRIVATE, fd, (off_t)pa_off);
  if (close_fd) close(fd);
  if (base == MAP_FAILED) {
    status_out[0] = HK_ERR_OOM;
    return wrap_value(NULL);
  }
  MmapHint *mh = (MmapHint *)malloc(sizeof(MmapHint));
  mh->base = base;
  mh->len = map_len;
  char url_stack[256];
  char *url = bytes_to_cstr_temp(url_utf8, url_stack, sizeof(url_stack));
  hk_value *val = NULL;
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_RELEASE({
    rc = hk_eval_hbc(
        s->rt,
        (const uint8_t *)base + delta,
        (size_t)actual_len,
        mmap_vm_buffer_free,
        mh,
        url,
        1,
        &val);
  });
  leave_shell_call(s);
  if (url != url_stack) free(url);
  status_out[0] = rc;
  return wrap_value(val);
}
#endif

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_eval_hbc_file_mmap(
    RuntimeShell *s,
    moonbit_bytes_t path_utf8,
    moonbit_bytes_t url_utf8,
    int32_t *status_out) {
#ifdef _WIN32
  return eval_mmap_path_slice_win32(s, path_utf8, 0, -1, url_utf8, status_out);
#else
  char path_stack[512];
  char *path = bytes_to_cstr_temp(path_utf8, path_stack, sizeof(path_stack));
  int fd = open(path, O_RDONLY);
  if (path != path_stack) free(path);
  if (fd < 0) {
    status_out[0] = HK_ERR_INVALID_ARG;
    return wrap_value(NULL);
  }
  return eval_mmap_fd_slice_impl(s, fd, 0, -1, 1, url_utf8, status_out);
#endif
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_eval_hbc_file_slice_mmap(
    RuntimeShell *s,
    moonbit_bytes_t path_utf8,
    int64_t offset,
    int64_t slice_len,
    moonbit_bytes_t url_utf8,
    int32_t *status_out) {
#ifdef _WIN32
  return eval_mmap_path_slice_win32(s, path_utf8, offset, slice_len, url_utf8, status_out);
#else
  char path_stack[512];
  char *path = bytes_to_cstr_temp(path_utf8, path_stack, sizeof(path_stack));
  int fd = open(path, O_RDONLY);
  if (path != path_stack) free(path);
  if (fd < 0) {
    status_out[0] = HK_ERR_INVALID_ARG;
    return wrap_value(NULL);
  }
  return eval_mmap_fd_slice_impl(s, fd, offset, slice_len, 1, url_utf8, status_out);
#endif
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_eval_hbc_fd_slice_mmap(
    RuntimeShell *s,
    int32_t fd,
    int64_t offset,
    int64_t slice_len,
    int32_t close_fd,
    moonbit_bytes_t url_utf8,
    int32_t *status_out) {
#ifdef _WIN32
  (void)s;
  (void)fd;
  (void)offset;
  (void)slice_len;
  (void)close_fd;
  (void)url_utf8;
  status_out[0] = HK_ERR_UNSUPPORTED;
  return wrap_value(NULL);
#else
  return eval_mmap_fd_slice_impl(s, fd, offset, slice_len, close_fd != 0, url_utf8, status_out);
#endif
}

/* --- Thread-Safe Named Static Hermes SHUnit Registry --------------------- */

typedef struct ShUnitRegNode {
  char name_inline[64];
  char *name_heap;
  hk_sh_unit_creator_fn creator;
  struct ShUnitRegNode *next;
} ShUnitRegNode;

#define SHUNIT_STATIC_CAP 64
static ShUnitRegNode g_shunit_static_pool[SHUNIT_STATIC_CAP];
static size_t g_shunit_static_used = 0;
static ShUnitRegNode *g_shunit_head = NULL;
static ShUnitRegNode *g_shunit_tail = NULL;
static int32_t g_shunit_count = 0;

#ifdef _WIN32
static SRWLOCK g_shunit_rwlock = SRWLOCK_INIT;
static inline void shunit_lock(void) { AcquireSRWLockExclusive(&g_shunit_rwlock); }
static inline void shunit_unlock(void) { ReleaseSRWLockExclusive(&g_shunit_rwlock); }
#else
static pthread_mutex_t g_shunit_mu = PTHREAD_MUTEX_INITIALIZER;
static inline void shunit_lock(void) { pthread_mutex_lock(&g_shunit_mu); }
static inline void shunit_unlock(void) { pthread_mutex_unlock(&g_shunit_mu); }
#endif

static inline const char *shunit_node_name(const ShUnitRegNode *n) {
  return n->name_heap ? n->name_heap : n->name_inline;
}

void mbt_hermes_register_sh_unit(const char *name, hk_sh_unit_creator_fn creator) {
  if (!name || !name[0] || !creator) return;
  size_t nlen = strlen(name);
  shunit_lock();
  for (ShUnitRegNode *cur = g_shunit_head; cur != NULL; cur = cur->next) {
    if (strcmp(shunit_node_name(cur), name) == 0) {
      cur->creator = creator;
      shunit_unlock();
      return;
    }
  }
  ShUnitRegNode *node = NULL;
  if (g_shunit_static_used < SHUNIT_STATIC_CAP) {
    node = &g_shunit_static_pool[g_shunit_static_used++];
    memset(node, 0, sizeof(*node));
  } else {
    node = (ShUnitRegNode *)calloc(1, sizeof(ShUnitRegNode));
    if (!node) {
      shunit_unlock();
      return;
    }
  }
  if (nlen < sizeof(node->name_inline)) {
    memcpy(node->name_inline, name, nlen + 1);
  } else {
    node->name_heap = (char *)malloc(nlen + 1);
    if (!node->name_heap) {
      shunit_unlock();
      return;
    }
    memcpy(node->name_heap, name, nlen + 1);
  }
  node->creator = creator;
  node->next = NULL;
  if (g_shunit_tail) {
    g_shunit_tail->next = node;
    g_shunit_tail = node;
  } else {
    g_shunit_head = node;
    g_shunit_tail = node;
  }
  g_shunit_count += 1;
  shunit_unlock();
}

hk_sh_unit_creator_fn mbt_hermes_find_sh_unit(const char *name) {
  if (!name || !name[0]) return NULL;
  hk_sh_unit_creator_fn found = NULL;
  shunit_lock();
  for (const ShUnitRegNode *cur = g_shunit_head; cur != NULL; cur = cur->next) {
    if (strcmp(shunit_node_name(cur), name) == 0) {
      found = cur->creator;
      break;
    }
  }
  shunit_unlock();
  return found;
}

MOONBIT_FFI_EXPORT void mbt_hermes_register_sh_unit_utf8(
    moonbit_bytes_t name_utf8,
    uint64_t creator_addr) {
  if (!creator_addr) return;
  char stack_buf[128];
  char *cstr = bytes_to_cstr_temp(name_utf8, stack_buf, sizeof(stack_buf));
  mbt_hermes_register_sh_unit(cstr, (hk_sh_unit_creator_fn)(uintptr_t)creator_addr);
  if (cstr != stack_buf) free(cstr);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_has_sh_unit_utf8(moonbit_bytes_t name_utf8) {
  char stack_buf[128];
  char *cstr = bytes_to_cstr_temp(name_utf8, stack_buf, sizeof(stack_buf));
  hk_sh_unit_creator_fn fn = mbt_hermes_find_sh_unit(cstr);
  if (cstr != stack_buf) free(cstr);
  return fn != NULL ? 1 : 0;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_sh_unit_count(void) {
  int32_t n = 0;
  shunit_lock();
  n = g_shunit_count;
  shunit_unlock();
  return n;
}

MOONBIT_FFI_EXPORT moonbit_bytes_t mbt_hermes_sh_unit_name_at(int32_t index) {
  if (index < 0) return moonbit_make_bytes(0, 0);
  const char *src = NULL;
  size_t len = 0;
  shunit_lock();
  int32_t i = 0;
  for (const ShUnitRegNode *cur = g_shunit_head; cur != NULL; cur = cur->next, ++i) {
    if (i == index) {
      src = shunit_node_name(cur);
      len = strlen(src);
      break;
    }
  }
  moonbit_bytes_t out = moonbit_make_bytes((int32_t)len, 0);
  if (src && len > 0) {
    memcpy(out, src, len);
  }
  shunit_unlock();
  return out;
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_eval_sh_unit_ptr(
    RuntimeShell *s,
    uint64_t creator_addr,
    int32_t *status_out) {
  if (!rt_usable(s)) {
    status_out[0] = HK_ERR_CLOSED;
    return wrap_value(NULL);
  }
  hk_value *val = NULL;
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_RELEASE({
    rc = hk_eval_sh_unit(
        s->rt, (hk_sh_unit_creator_fn)(uintptr_t)creator_addr, &val);
  });
  leave_shell_call(s);
  status_out[0] = rc;
  return wrap_value(val);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_eval_sh_unit_utf8(
    RuntimeShell *s,
    moonbit_bytes_t name_utf8,
    int32_t *status_out) {
  if (!rt_usable(s)) {
    status_out[0] = HK_ERR_CLOSED;
    return wrap_value(NULL);
  }
  char stack_buf[128];
  char *cstr = bytes_to_cstr_temp(name_utf8, stack_buf, sizeof(stack_buf));
  hk_sh_unit_creator_fn creator = mbt_hermes_find_sh_unit(cstr);
  if (cstr != stack_buf) free(cstr);
  if (!creator) {
    status_out[0] = HK_ERR_INVALID_ARG;
    return wrap_value(NULL);
  }
  return mbt_hermes_eval_sh_unit_ptr(s, (uint64_t)(uintptr_t)creator, status_out);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_load_napi_module_ptr(
    RuntimeShell *s,
    uint64_t init_fn_addr,
    int32_t *st) {
  if (!rt_usable(s)) {
    st[0] = HK_ERR_CLOSED;
    return wrap_value(NULL);
  }
  hk_value *val = NULL;
  HERMES_WITH_GIL_RELEASE({
    st[0] = hk_load_napi_module(s->rt, (hk_napi_init_fn)(uintptr_t)init_fn_addr, &val);
  });
  return wrap_value(val);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_register_napi_module_ptr(
    RuntimeShell *s,
    moonbit_string_t name,
    uint64_t init_fn_addr) {
  if (!rt_usable(s)) return HK_ERR_CLOSED;
  int32_t rc = HK_OK;
  HERMES_WITH_GIL_RELEASE({
    rc = hk_register_napi_module(
        s->rt, (const uint16_t *)name, mbt_str_len(name), (hk_napi_init_fn)(uintptr_t)init_fn_addr);
  });
  return rc;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_install_napi_require(
    RuntimeShell *s,
    moonbit_string_t global_fn_name) {
  if (!rt_usable(s)) return HK_ERR_CLOSED;
  int32_t rc = HK_OK;
  HERMES_WITH_GIL_RELEASE({
    rc = hk_install_napi_require(
        s->rt, (const uint16_t *)global_fn_name, mbt_str_len(global_fn_name));
  });
  return rc;
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_dlopen_napi_addon(
    RuntimeShell *s,
    moonbit_bytes_t path_utf8,
    int32_t *st) {
  if (!rt_usable(s)) {
    st[0] = HK_ERR_CLOSED;
    return wrap_value(NULL);
  }
  char path_stack[512];
  char *path = bytes_to_cstr_temp(path_utf8, path_stack, sizeof(path_stack));
  hk_value *val = NULL;
#ifdef _WIN32
  wchar_t *wpath = utf8_to_wide_alloc(path);
  if (path != path_stack) free(path);
  if (!wpath) {
    st[0] = HK_ERR_INVALID_ARG;
    return wrap_value(NULL);
  }
  HMODULE hmod = LoadLibraryW(wpath);
  free(wpath);
  if (!hmod) {
    st[0] = HK_ERR_INVALID_ARG;
    return wrap_value(NULL);
  }
  FARPROC sym = GetProcAddress(hmod, "napi_register_module_v1");
  if (!sym) {
    FreeLibrary(hmod);
    st[0] = HK_ERR_INVALID_ARG;
    return wrap_value(NULL);
  }
  enter_shell_call(s);
  HERMES_WITH_GIL_RELEASE({
    st[0] = hk_load_napi_module(s->rt, (hk_napi_init_fn)(uintptr_t)sym, &val);
  });
  leave_shell_call(s);
  return wrap_value(val);
#else
  enter_shell_call(s);
  HERMES_WITH_GIL_RELEASE({
    st[0] = hk_dlopen_napi_addon(s->rt, path, &val);
  });
  leave_shell_call(s);
  if (path != path_stack) free(path);
  return wrap_value(val);
#endif
}

/* --- Values & UTF-16 Zero-Transcode Strings ------------------------------ */

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_val_undefined(RuntimeShell *s, int32_t *st) {
  if (!s || !s->rt) { st[0] = HK_ERR_CLOSED; return wrap_value(NULL); }
  hk_value *v = NULL;
  st[0] = hk_value_undefined(s->rt, &v);
  return wrap_value(v);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_val_null(RuntimeShell *s, int32_t *st) {
  if (!s || !s->rt) { st[0] = HK_ERR_CLOSED; return wrap_value(NULL); }
  hk_value *v = NULL;
  st[0] = hk_value_null(s->rt, &v);
  return wrap_value(v);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_val_bool(RuntimeShell *s, int32_t b, int32_t *st) {
  if (!s || !s->rt) { st[0] = HK_ERR_CLOSED; return wrap_value(NULL); }
  hk_value *v = NULL;
  st[0] = hk_value_from_bool(s->rt, b, &v);
  return wrap_value(v);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_val_f64(RuntimeShell *s, double n, int32_t *st) {
  if (!s || !s->rt) { st[0] = HK_ERR_CLOSED; return wrap_value(NULL); }
  hk_value *v = NULL;
  st[0] = hk_value_from_f64(s->rt, n, &v);
  return wrap_value(v);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_val_i32(RuntimeShell *s, int32_t n, int32_t *st) {
  if (!s || !s->rt) { st[0] = HK_ERR_CLOSED; return wrap_value(NULL); }
  hk_value *v = NULL;
  st[0] = hk_value_from_i32(s->rt, n, &v);
  return wrap_value(v);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_val_i64(RuntimeShell *s, int64_t n, int32_t *st) {
  if (!s || !s->rt) { st[0] = HK_ERR_CLOSED; return wrap_value(NULL); }
  hk_value *v = NULL;
  st[0] = hk_value_from_i64(s->rt, n, &v);
  return wrap_value(v);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_val_string(
    RuntimeShell *s,
    moonbit_string_t str,
    int32_t *st) {
  if (!s || !s->rt) { st[0] = HK_ERR_CLOSED; return wrap_value(NULL); }
  hk_value *v = NULL;
  st[0] = hk_value_from_utf16(s->rt, (const uint16_t *)str, mbt_str_len(str), &v);
  return wrap_value(v);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_val_bytes(
    RuntimeShell *s,
    moonbit_bytes_t bytes,
    int32_t *st) {
  if (!s || !s->rt) { st[0] = HK_ERR_CLOSED; return wrap_value(NULL); }
  hk_value *v = NULL;
  st[0] = hk_value_from_bytes(s->rt, bytes, mbt_bytes_len(bytes), &v);
  return wrap_value(v);
}

static void mbt_bytes_external_free(const uint8_t *data, size_t len, void *hint) {
  (void)data;
  (void)len;
  if (hint) {
    defer_or_run_mbt_decref(hint);
  }
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_val_external_bytes(
    RuntimeShell *s,
    moonbit_bytes_t bytes,
    int32_t *st) {
  if (!s || !s->rt) { st[0] = HK_ERR_CLOSED; return wrap_value(NULL); }
  size_t n = mbt_bytes_len(bytes);
  if (n == 0) {
    return mbt_hermes_val_bytes(s, bytes, st);
  }
  moonbit_incref(bytes);
  hk_value *v = NULL;
  st[0] = hk_value_from_external_bytes(
      s->rt, (uint8_t *)bytes, n, mbt_bytes_external_free, bytes, &v);
  return wrap_value(v);
}

typedef struct {
  int32_t cb_id;
  mbt_drop_cb_fn invoke_release;
} ForeignBufHint;

static void mbt_foreign_buf_free(const uint8_t *data, size_t len, void *hint) {
  (void)data;
  (void)len;
  ForeignBufHint *fh = (ForeignBufHint *)hint;
  if (fh) {
    if (fh->invoke_release) {
      HERMES_WITH_GIL_HOLD({
        fh->invoke_release(fh->cb_id);
      });
    }
    free(fh);
    gil_source_release();
  }
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_val_foreign_bytes(
    RuntimeShell *s,
    uint64_t data_ptr,
    int32_t byte_len,
    int32_t cb_id,
    void *invoke_release,
    int32_t *st) {
  if (!rt_usable(s)) {
    if (invoke_release) ((mbt_drop_cb_fn)invoke_release)(cb_id);
    st[0] = HK_ERR_CLOSED;
    return wrap_value(NULL);
  }
  ForeignBufHint *fh = (ForeignBufHint *)malloc(sizeof(ForeignBufHint));
  fh->cb_id = cb_id;
  fh->invoke_release = (mbt_drop_cb_fn)invoke_release;
  gil_source_acquire();
  hk_value *v = NULL;
  st[0] = hk_value_from_external_bytes(
      s->rt,
      (uint8_t *)(uintptr_t)data_ptr,
      byte_len < 0 ? 0 : (size_t)byte_len,
      mbt_foreign_buf_free,
      fh,
      &v);
  return wrap_value(v);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_eval_hbc_foreign_ptr(
    RuntimeShell *s,
    uint64_t data_ptr,
    int32_t byte_len,
    int32_t cb_id,
    void *invoke_release,
    moonbit_bytes_t url_utf8,
    int32_t *st) {
  if (!rt_usable(s)) {
    if (invoke_release) ((mbt_drop_cb_fn)invoke_release)(cb_id);
    st[0] = HK_ERR_CLOSED;
    return wrap_value(NULL);
  }
  if (data_ptr == 0 || byte_len <= 0) {
    if (invoke_release) ((mbt_drop_cb_fn)invoke_release)(cb_id);
    st[0] = HK_ERR_BYTECODE;
    return wrap_value(NULL);
  }
  ForeignBufHint *fh = (ForeignBufHint *)malloc(sizeof(ForeignBufHint));
  fh->cb_id = cb_id;
  fh->invoke_release = (mbt_drop_cb_fn)invoke_release;
  gil_source_acquire();
  char url_stack[256];
  char *url = bytes_to_cstr_temp(url_utf8, url_stack, sizeof(url_stack));
  hk_value *v = NULL;
  enter_shell_call(s);
  HERMES_WITH_GIL_RELEASE({
    st[0] = hk_eval_hbc(
        s->rt,
        (const uint8_t *)(uintptr_t)data_ptr,
        (size_t)byte_len,
        mbt_foreign_buf_free,
        fh,
        url,
        1,
        &v);
  });
  leave_shell_call(s);
  if (url != url_stack) free(url);
  return wrap_value(v);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_val_f64_array(
    RuntimeShell *s,
    double *vals,
    int32_t count,
    int32_t *st) {
  if (!rt_usable(s)) { st[0] = HK_ERR_CLOSED; return wrap_value(NULL); }
  hk_value *v = NULL;
  HERMES_WITH_GIL_RELEASE({
    st[0] = hk_value_from_f64_array(s->rt, vals, count < 0 ? 0 : (size_t)count, &v);
  });
  return wrap_value(v);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_val_clone(
    RuntimeShell *s,
    ValueShell *v,
    int32_t *st) {
  if (!s || !s->rt) { st[0] = HK_ERR_CLOSED; return wrap_value(NULL); }
  hk_value *out = NULL;
  st[0] = hk_value_clone(s->rt, v ? v->val : NULL, &out);
  return wrap_value(out);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_val_release(RuntimeShell *s, ValueShell *v) {
  if (!s || !s->rt) return HK_ERR_CLOSED;
  return hk_value_release(s->rt, v ? v->val : NULL);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_val_is_valid(ValueShell *v) {
  return (v && v->val) ? hk_value_is_valid(v->val) : 0;
}

typedef struct {
  void *domain;
  hk_runtime *owner_rt;
  napi_ref ref;
} hk_value_napi_prefix;

MOONBIT_FFI_EXPORT int32_t mbt_hermes_val_strict_equals(
    RuntimeShell *s,
    ValueShell *a,
    ValueShell *b,
    int32_t *st) {
  if (!rt_usable(s)) {
    st[0] = HK_ERR_CLOSED;
    return 0;
  }
  int32_t orc = hk_runtime_check_owner(s->rt);
  if (orc != HK_OK) {
    st[0] = orc;
    return 0;
  }
  const hk_value *va = a ? a->val : NULL;
  const hk_value *vb = b ? b->val : NULL;
  if (!va || !vb) {
    st[0] = HK_ERR_INVALID_ARG;
    return 0;
  }
  const hk_value_napi_prefix *pa = (const hk_value_napi_prefix *)va;
  const hk_value_napi_prefix *pb = (const hk_value_napi_prefix *)vb;
  if (pa->owner_rt != s->rt || pb->owner_rt != s->rt) {
    st[0] = HK_ERR_INVALID_ARG;
    return 0;
  }
  if (!hk_value_is_valid(va) || !hk_value_is_valid(vb) || !pa->ref || !pb->ref) {
    st[0] = HK_ERR_CLOSED;
    return 0;
  }
  napi_env env = (napi_env)hk_runtime_napi_env(s->rt);
  if (!env) {
    st[0] = HK_ERR_CLOSED;
    return 0;
  }
  napi_handle_scope scope = NULL;
  if (napi_open_handle_scope(env, &scope) != napi_ok) {
    st[0] = HK_ERR_TYPE;
    return 0;
  }
  napi_value lhs = NULL;
  napi_value rhs = NULL;
  bool eq = false;
  napi_status ns = napi_get_reference_value(env, pa->ref, &lhs);
  if (ns == napi_ok) {
    ns = napi_get_reference_value(env, pb->ref, &rhs);
  }
  if (ns == napi_ok) {
    ns = napi_strict_equals(env, lhs, rhs, &eq);
  }
  napi_close_handle_scope(env, scope);
  if (ns != napi_ok) {
    st[0] = (ns == napi_invalid_arg) ? HK_ERR_INVALID_ARG : HK_ERR_TYPE;
    return 0;
  }
  st[0] = HK_OK;
  return eq ? 1 : 0;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_val_typeof(
    RuntimeShell *s,
    ValueShell *v,
    int32_t *st) {
  if (!s || !s->rt) { st[0] = HK_ERR_CLOSED; return 0; }
  int32_t t = 0;
  st[0] = hk_value_typeof(s->rt, v ? v->val : NULL, &t);
  return t;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_val_is_array(
    RuntimeShell *s,
    ValueShell *v,
    int32_t *st) {
  if (!s || !s->rt) { st[0] = HK_ERR_CLOSED; return 0; }
  int32_t r = 0;
  st[0] = hk_value_is_array(s->rt, v ? v->val : NULL, &r);
  return r;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_val_is_bytes_view(
    RuntimeShell *s,
    ValueShell *v,
    int32_t *st) {
  if (!s || !s->rt) { st[0] = HK_ERR_CLOSED; return 0; }
  int32_t r = 0;
  st[0] = hk_value_is_bytes_view(s->rt, v ? v->val : NULL, &r);
  return r;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_val_to_bool(
    RuntimeShell *s,
    ValueShell *v,
    int32_t *st) {
  if (!s || !s->rt) { st[0] = HK_ERR_CLOSED; return 0; }
  int32_t b = 0;
  st[0] = hk_value_to_bool(s->rt, v ? v->val : NULL, &b);
  return b;
}

MOONBIT_FFI_EXPORT double mbt_hermes_val_to_f64(
    RuntimeShell *s,
    ValueShell *v,
    int32_t *st) {
  if (!s || !s->rt) { st[0] = HK_ERR_CLOSED; return 0.0; }
  double d = 0.0;
  st[0] = hk_value_to_f64(s->rt, v ? v->val : NULL, &d);
  return d;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_val_to_i32(
    RuntimeShell *s,
    ValueShell *v,
    int32_t *st) {
  if (!s || !s->rt) { st[0] = HK_ERR_CLOSED; return 0; }
  int32_t i = 0;
  st[0] = hk_value_to_i32(s->rt, v ? v->val : NULL, &i);
  return i;
}

MOONBIT_FFI_EXPORT int64_t mbt_hermes_val_to_i64(
    RuntimeShell *s,
    ValueShell *v,
    int32_t *st) {
  if (!s || !s->rt) { st[0] = HK_ERR_CLOSED; return 0; }
  int64_t i = 0;
  st[0] = hk_value_to_i64(s->rt, v ? v->val : NULL, &i);
  return i;
}

MOONBIT_FFI_EXPORT moonbit_string_t mbt_hermes_val_to_string(
    RuntimeShell *s,
    ValueShell *v,
    int32_t *st) {
  if (!s || !s->rt) {
    st[0] = HK_ERR_CLOSED;
    return moonbit_make_string_raw(0);
  }
  size_t len = 0;
  int32_t rc = hk_value_utf16_len(s->rt, v ? v->val : NULL, &len);
  if (rc != HK_OK) {
    st[0] = rc;
    return moonbit_make_string_raw(0);
  }
  /* Allocate N+1 briefly or exact N: napi_get_value_string_utf16 writes NUL at
   * dst[dst_units-1] if buffer == len+1. MoonBit strings store a trailing 0 in
   * padding, or we handle len==0 cleanly and copy into stack/direct buffer. */
  moonbit_string_t out = moonbit_make_string_raw((int32_t)len);
  if (len > 0) {
    uint16_t stack_tmp[1024];
    uint16_t *tmp = (len + 1 <= 1024) ? stack_tmp : (uint16_t *)malloc((len + 1) * sizeof(uint16_t));
    size_t copied = 0;
    rc = hk_value_copy_utf16(s->rt, v->val, tmp, len + 1, &copied);
    if (rc == HK_OK && copied > 0) {
      memcpy(out, tmp, copied * sizeof(uint16_t));
    }
    if (tmp != stack_tmp) free(tmp);
  }
  st[0] = rc;
  return out;
}

MOONBIT_FFI_EXPORT moonbit_bytes_t mbt_hermes_val_to_bytes(
    RuntimeShell *s,
    ValueShell *v,
    int32_t *st) {
  if (!s || !s->rt) {
    st[0] = HK_ERR_CLOSED;
    return moonbit_make_bytes(0, 0);
  }
  const uint8_t *ptr = NULL;
  size_t len = 0;
  int32_t rc = hk_value_bytes_view(s->rt, v ? v->val : NULL, &ptr, &len);
  st[0] = rc;
  if (rc != HK_OK) return moonbit_make_bytes(0, 0);
  moonbit_bytes_t out = moonbit_make_bytes((int32_t)len, 0);
  if (len > 0 && ptr) memcpy(out, ptr, len);
  return out;
}

static int32_t view_copy_bytes_out(
    const uint8_t *view_ptr,
    size_t view_len,
    int32_t src_offset,
    uint8_t *dst,
    int32_t dst_offset,
    int32_t byte_len) {
  if (src_offset < 0 || dst_offset < 0 || byte_len < 0) return HK_ERR_INVALID_ARG;
  size_t soff = (size_t)src_offset;
  size_t blen = (size_t)byte_len;
  if (soff > view_len || blen > view_len - soff) return HK_ERR_INVALID_ARG;
  if (blen > 0) {
    if (!view_ptr || !dst) return HK_ERR_INVALID_ARG;
    memmove(dst + (size_t)dst_offset, view_ptr + soff, blen);
  }
  return HK_OK;
}

static int32_t view_copy_bytes_in(
    const uint8_t *view_ptr,
    size_t view_len,
    int32_t dst_offset,
    const uint8_t *src,
    size_t src_total,
    int32_t src_offset,
    int32_t byte_len) {
  if (dst_offset < 0 || src_offset < 0 || byte_len < 0) return HK_ERR_INVALID_ARG;
  size_t doff = (size_t)dst_offset;
  size_t soff = (size_t)src_offset;
  size_t blen = (size_t)byte_len;
  if (soff > src_total || blen > src_total - soff) return HK_ERR_INVALID_ARG;
  if (doff > view_len || blen > view_len - doff) return HK_ERR_INVALID_ARG;
  if (blen > 0) {
    if (!view_ptr || !src) return HK_ERR_INVALID_ARG;
    memmove((uint8_t *)view_ptr + doff, src + soff, blen);
  }
  return HK_OK;
}

static int32_t view_copy_f32_out(
    const uint8_t *view_ptr,
    size_t view_len,
    int32_t src_byte_offset,
    float *dst,
    int32_t dst_offset,
    int32_t count) {
  if (src_byte_offset < 0 || dst_offset < 0 || count < 0) return HK_ERR_INVALID_ARG;
  size_t cnt = (size_t)count;
  if (cnt > view_len / sizeof(float)) return HK_ERR_INVALID_ARG;
  size_t blen = cnt * sizeof(float);
  size_t soff = (size_t)src_byte_offset;
  if (soff > view_len || blen > view_len - soff) return HK_ERR_INVALID_ARG;
  if (blen > 0) {
    if (!view_ptr || !dst) return HK_ERR_INVALID_ARG;
    memmove(dst + (size_t)dst_offset, view_ptr + soff, blen);
  }
  return HK_OK;
}

static int32_t view_copy_f32_in(
    const uint8_t *view_ptr,
    size_t view_len,
    int32_t dst_byte_offset,
    const float *src,
    int32_t src_offset,
    int32_t count) {
  if (dst_byte_offset < 0 || src_offset < 0 || count < 0) return HK_ERR_INVALID_ARG;
  size_t cnt = (size_t)count;
  if (cnt > view_len / sizeof(float)) return HK_ERR_INVALID_ARG;
  size_t blen = cnt * sizeof(float);
  size_t doff = (size_t)dst_byte_offset;
  if (doff > view_len || blen > view_len - doff) return HK_ERR_INVALID_ARG;
  if (blen > 0) {
    if (!view_ptr || !src) return HK_ERR_INVALID_ARG;
    memmove((uint8_t *)view_ptr + doff, src + (size_t)src_offset, blen);
  }
  return HK_OK;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_val_bytes_raw_view(
    RuntimeShell *s,
    ValueShell *v,
    uint64_t *ptr_out,
    int32_t *len_out) {
  if (!s || !s->rt) return HK_ERR_CLOSED;
  const uint8_t *ptr = NULL;
  size_t len = 0;
  int32_t rc = hk_value_bytes_view(s->rt, v ? v->val : NULL, &ptr, &len);
  if (rc != HK_OK) return rc;
  if (len > (size_t)INT32_MAX) return HK_ERR_INVALID_ARG;
  ptr_out[0] = (uint64_t)(uintptr_t)ptr;
  len_out[0] = (int32_t)len;
  return HK_OK;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_val_write_bytes_slice(
    RuntimeShell *s,
    ValueShell *v,
    int32_t dst_offset,
    moonbit_bytes_t src,
    int32_t src_offset,
    int32_t byte_len) {
  if (!s || !s->rt) return HK_ERR_CLOSED;
  const uint8_t *ptr = NULL;
  size_t len = 0;
  int32_t rc = hk_value_bytes_view(s->rt, v ? v->val : NULL, &ptr, &len);
  if (rc != HK_OK) return rc;
  return view_copy_bytes_in(
      ptr, len, dst_offset, (const uint8_t *)src, mbt_bytes_len(src), src_offset, byte_len);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_val_read_bytes_into(
    RuntimeShell *s,
    ValueShell *v,
    int32_t src_offset,
    uint8_t *dst,
    int32_t dst_offset,
    int32_t byte_len) {
  if (!s || !s->rt) return HK_ERR_CLOSED;
  const uint8_t *ptr = NULL;
  size_t len = 0;
  int32_t rc = hk_value_bytes_view(s->rt, v ? v->val : NULL, &ptr, &len);
  if (rc != HK_OK) return rc;
  return view_copy_bytes_out(ptr, len, src_offset, dst, dst_offset, byte_len);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_val_read_f32_into(
    RuntimeShell *s,
    ValueShell *v,
    int32_t src_byte_offset,
    float *dst,
    int32_t dst_offset,
    int32_t count) {
  if (!s || !s->rt) return HK_ERR_CLOSED;
  const uint8_t *ptr = NULL;
  size_t len = 0;
  int32_t rc = hk_value_bytes_view(s->rt, v ? v->val : NULL, &ptr, &len);
  if (rc != HK_OK) return rc;
  return view_copy_f32_out(ptr, len, src_byte_offset, dst, dst_offset, count);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_val_write_f32_into(
    RuntimeShell *s,
    ValueShell *v,
    int32_t dst_byte_offset,
    const float *src,
    int32_t src_offset,
    int32_t count) {
  if (!s || !s->rt) return HK_ERR_CLOSED;
  const uint8_t *ptr = NULL;
  size_t len = 0;
  int32_t rc = hk_value_bytes_view(s->rt, v ? v->val : NULL, &ptr, &len);
  if (rc != HK_OK) return rc;
  return view_copy_f32_in(ptr, len, dst_byte_offset, src, src_offset, count);
}

/* --- Objects, Arrays, JSON & Calls --------------------------------------- */

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_global(RuntimeShell *s, int32_t *st) {
  if (!s || !s->rt) { st[0] = HK_ERR_CLOSED; return wrap_value(NULL); }
  hk_value *v = NULL;
  st[0] = hk_global(s->rt, &v);
  return wrap_value(v);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_new_object(RuntimeShell *s, int32_t *st) {
  if (!s || !s->rt) { st[0] = HK_ERR_CLOSED; return wrap_value(NULL); }
  hk_value *v = NULL;
  st[0] = hk_new_object(s->rt, &v);
  return wrap_value(v);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_new_array(RuntimeShell *s, int32_t len, int32_t *st) {
  if (!s || !s->rt) { st[0] = HK_ERR_CLOSED; return wrap_value(NULL); }
  hk_value *v = NULL;
  st[0] = hk_new_array(s->rt, len < 0 ? 0 : (size_t)len, &v);
  return wrap_value(v);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_get_prop(
    RuntimeShell *s,
    ValueShell *obj,
    moonbit_string_t key,
    int32_t *st) {
  if (!s || !s->rt) { st[0] = HK_ERR_CLOSED; return wrap_value(NULL); }
  hk_value *v = NULL;
  HERMES_WITH_GIL_RELEASE({
    st[0] = hk_get_prop_utf16(
        s->rt, obj ? obj->val : NULL, (const uint16_t *)key, mbt_str_len(key), &v);
  });
  return wrap_value(v);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_set_prop(
    RuntimeShell *s,
    ValueShell *obj,
    moonbit_string_t key,
    ValueShell *val) {
  if (!s || !s->rt) return HK_ERR_CLOSED;
  int32_t rc = HK_OK;
  HERMES_WITH_GIL_RELEASE({
    rc = hk_set_prop_utf16(
        s->rt,
        obj ? obj->val : NULL,
        (const uint16_t *)key,
        mbt_str_len(key),
        val ? val->val : NULL);
  });
  return rc;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_has_prop(
    RuntimeShell *s,
    ValueShell *obj,
    moonbit_string_t key,
    int32_t *st) {
  if (!s || !s->rt) { st[0] = HK_ERR_CLOSED; return 0; }
  int32_t has = 0;
  HERMES_WITH_GIL_RELEASE({
    st[0] = hk_has_prop_utf16(
        s->rt, obj ? obj->val : NULL, (const uint16_t *)key, mbt_str_len(key), &has);
  });
  return has;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_delete_prop(
    RuntimeShell *s,
    ValueShell *obj,
    moonbit_string_t key,
    int32_t *st) {
  if (!s || !s->rt) { st[0] = HK_ERR_CLOSED; return 0; }
  int32_t del = 0;
  HERMES_WITH_GIL_RELEASE({
    st[0] = hk_delete_prop_utf16(
        s->rt, obj ? obj->val : NULL, (const uint16_t *)key, mbt_str_len(key), &del);
  });
  return del;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_array_len(
    RuntimeShell *s,
    ValueShell *arr,
    int32_t *st) {
  if (!s || !s->rt) { st[0] = HK_ERR_CLOSED; return 0; }
  uint32_t len = 0;
  st[0] = hk_array_length(s->rt, arr ? arr->val : NULL, &len);
  return (int32_t)len;
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_get_elem(
    RuntimeShell *s,
    ValueShell *arr,
    uint32_t idx,
    int32_t *st) {
  if (!s || !s->rt) { st[0] = HK_ERR_CLOSED; return wrap_value(NULL); }
  hk_value *v = NULL;
  HERMES_WITH_GIL_RELEASE({
    st[0] = hk_get_elem(s->rt, arr ? arr->val : NULL, idx, &v);
  });
  return wrap_value(v);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_set_elem(
    RuntimeShell *s,
    ValueShell *arr,
    uint32_t idx,
    ValueShell *val) {
  if (!s || !s->rt) return HK_ERR_CLOSED;
  int32_t rc = HK_OK;
  HERMES_WITH_GIL_RELEASE({
    rc = hk_set_elem(s->rt, arr ? arr->val : NULL, idx, val ? val->val : NULL);
  });
  return rc;
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_call(
    RuntimeShell *s,
    ValueShell *fn_val,
    ValueShell *this_val,
    int32_t has_this,
    ValueShell **argv,
    int32_t argc,
    int32_t *st) {
  if (!s || !s->rt) { st[0] = HK_ERR_CLOSED; return wrap_value(NULL); }
  hk_value *stack_args[16];
  size_t n = argc < 0 ? 0 : (size_t)argc;
  hk_value **raw_args = (n <= 16) ? stack_args : (hk_value **)malloc(n * sizeof(hk_value *));
  for (size_t i = 0; i < n; ++i) {
    raw_args[i] = argv[i] ? argv[i]->val : NULL;
  }
  hk_value *out = NULL;
  enter_shell_call(s);
  HERMES_WITH_GIL_RELEASE({
    st[0] = hk_call(
        s->rt,
        fn_val ? fn_val->val : NULL,
        (has_this && this_val) ? this_val->val : NULL,
        raw_args,
        n,
        &out);
  });
  leave_shell_call(s);
  if (raw_args != stack_args) free(raw_args);
  return wrap_value(out);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_call_global(
    RuntimeShell *s,
    moonbit_string_t name,
    ValueShell **argv,
    int32_t argc,
    int32_t *st) {
  if (!rt_usable(s)) { st[0] = HK_ERR_CLOSED; return wrap_value(NULL); }
  hk_value *stack_args[16];
  size_t n = argc < 0 ? 0 : (size_t)argc;
  hk_value **raw_args = (n <= 16) ? stack_args : (hk_value **)malloc(n * sizeof(hk_value *));
  for (size_t i = 0; i < n; ++i) {
    raw_args[i] = argv[i] ? argv[i]->val : NULL;
  }
  hk_value *out = NULL;
  enter_shell_call(s);
  HERMES_WITH_GIL_RELEASE({
    st[0] = hk_call_global_utf16(
        s->rt, (const uint16_t *)name, mbt_str_len(name), raw_args, n, &out);
  });
  leave_shell_call(s);
  if (raw_args != stack_args) free(raw_args);
  return wrap_value(out);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_call_i32_2(
    RuntimeShell *s,
    ValueShell *fn_val,
    int32_t a,
    int32_t b,
    int32_t *st) {
  if (!rt_usable(s)) { st[0] = HK_ERR_CLOSED; return 0; }
  int32_t out = 0;
  enter_shell_call(s);
  HERMES_WITH_GIL_RELEASE({
    st[0] = hk_call_i32_2(s->rt, fn_val ? fn_val->val : NULL, a, b, &out);
  });
  leave_shell_call(s);
  return out;
}

static inline void drop_temp_hk_val(hk_runtime *rt, hk_value *v) {
  if (v) {
    hk_value_release(rt, v);
    hk_value_retire(v);
  }
}

MOONBIT_FFI_EXPORT moonbit_string_t mbt_hermes_json_stringify(
    RuntimeShell *s,
    ValueShell *val,
    int32_t *st) {
  if (!s || !s->rt) { st[0] = HK_ERR_CLOSED; return moonbit_make_string_raw(0); }
  hk_value *str_val = NULL;
  HERMES_WITH_GIL_RELEASE({
    st[0] = hk_json_stringify(s->rt, val ? val->val : NULL, &str_val);
  });
  if (st[0] != HK_OK || !str_val) return moonbit_make_string_raw(0);
  ValueShell tmp = {str_val};
  moonbit_string_t out = mbt_hermes_val_to_string(s, &tmp, st);
  drop_temp_hk_val(s->rt, str_val);
  return out;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_call_global_json(
    RuntimeShell *s,
    moonbit_string_t name,
    moonbit_string_t args_json,
    int32_t *st) {
  if (!rt_usable(s)) {
    st[0] = HK_ERR_CLOSED;
    return 0;
  }
  int32_t call_code = 0;
  int32_t status = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_RELEASE({
    hk_runtime *rt = s->rt;
    hk_value *g = NULL;
    status = hk_global(rt, &g);
    if (status == HK_OK && g) {
      int32_t has = 0;
      status = hk_has_prop_utf16(rt, g, (const uint16_t *)name, mbt_str_len(name), &has);
      if (status == HK_OK && !has) {
        call_code = 1;
      } else if (status == HK_OK) {
        hk_value *fn_val = NULL;
        status = hk_get_prop_utf16(rt, g, (const uint16_t *)name, mbt_str_len(name), &fn_val);
        if (status == HK_OK && fn_val) {
          int32_t vtype = 0;
          status = hk_value_typeof(rt, fn_val, &vtype);
          if (status == HK_OK && vtype != HK_TYPE_FUNCTION) {
            call_code = 1;
          } else if (status == HK_OK) {
            hk_value *parsed = NULL;
            int32_t jrc = hk_json_parse(
                rt, (const uint16_t *)args_json, mbt_str_len(args_json), &parsed);
            if (jrc != HK_OK || !parsed) {
              drop_temp_hk_val(rt, parsed);
              call_code = -2;
            } else {
              int32_t is_arr = 0;
              status = hk_value_is_array(rt, parsed, &is_arr);
              if (status == HK_OK && !is_arr) {
                call_code = -2;
              } else if (status == HK_OK) {
                uint32_t alen = 0;
                status = hk_array_length(rt, parsed, &alen);
                if (status == HK_OK) {
                  hk_value *stack_argv[16];
                  hk_value **argv = (alen <= 16)
                      ? stack_argv
                      : (hk_value **)calloc(alen, sizeof(hk_value *));
                  uint32_t fetched = 0;
                  for (uint32_t i = 0; i < alen; ++i) {
                    argv[i] = NULL;
                    status = hk_get_elem(rt, parsed, i, &argv[i]);
                    if (status != HK_OK) break;
                    fetched = i + 1;
                  }
                  if (status == HK_OK) {
                    hk_value *ret_val = NULL;
                    status = hk_call(rt, fn_val, NULL, argv, (size_t)alen, &ret_val);
                    drop_temp_hk_val(rt, ret_val);
                  }
                  for (uint32_t i = 0; i < fetched; ++i) {
                    drop_temp_hk_val(rt, argv[i]);
                  }
                  if (argv != stack_argv) free(argv);
                }
              }
              drop_temp_hk_val(rt, parsed);
            }
          }
          drop_temp_hk_val(rt, fn_val);
        }
      }
      drop_temp_hk_val(rt, g);
    }
  });
  leave_shell_call(s);
  st[0] = status;
  return call_code;
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_json_parse(
    RuntimeShell *s,
    moonbit_string_t json,
    int32_t *st) {
  if (!s || !s->rt) { st[0] = HK_ERR_CLOSED; return wrap_value(NULL); }
  hk_value *out = NULL;
  HERMES_WITH_GIL_RELEASE({
    st[0] = hk_json_parse(s->rt, (const uint16_t *)json, mbt_str_len(json), &out);
  });
  return wrap_value(out);
}

/* --- Host Callbacks & Indexed / Integer Fast-Path Bridges ---------------- */

typedef int32_t (*mbt_host_invoke_fn)(
    int32_t cb_id,
    uint64_t shell_addr,
    uint64_t ctx,
    int32_t argc);
typedef int32_t (*mbt_ns_invoke_fn)(
    int32_t cb_id,
    int32_t slot,
    int32_t ordinal,
    uint64_t shell_addr,
    uint64_t ctx,
    int32_t argc);
typedef int32_t (*mbt_int_invoke_fn)(
    int32_t cb_id,
    int32_t slot,
    int32_t ordinal,
    int32_t a0,
    int32_t a1,
    int32_t a2,
    int32_t a3);

typedef struct {
  int32_t cb_id;
  uint64_t weak_shell_addr;
  mbt_host_invoke_fn host_invoke;
  mbt_ns_invoke_fn ns_invoke;
  mbt_int_invoke_fn int_invoke;
  mbt_drop_cb_fn drop_cb;
} MbtCallbackSlot;

static const uint16_t kClosingMsgU16[] = {
    'r', 'u', 'n', 't', 'i', 'm', 'e', ' ', 'i', 's', ' ', 'c', 'l', 'o', 's', 'i', 'n', 'g'};

static int32_t c_host_trampoline(void *user_data, hk_call_context *ctx, size_t argc) {
  int32_t rc = HK_OK;
  HERMES_WITH_GIL_HOLD({
    MbtCallbackSlot *s = (MbtCallbackSlot *)user_data;
    RuntimeShell *sh = (RuntimeShell *)(uintptr_t)s->weak_shell_addr;
    if (sh && sh->close_requested) {
      hk_call_throw_utf16(ctx, kClosingMsgU16, 18);
      rc = HK_ERR_CLOSED;
    } else {
      enter_shell_call(sh);
      rc = s->host_invoke(
          s->cb_id, s->weak_shell_addr, (uint64_t)(uintptr_t)ctx, (int32_t)argc);
      leave_shell_call(sh);
    }
  });
  return rc;
}

static int32_t c_ns_trampoline(
    void *user_data,
    int32_t slot,
    int32_t ordinal,
    hk_call_context *ctx,
    size_t argc) {
  int32_t rc = HK_OK;
  HERMES_WITH_GIL_HOLD({
    MbtCallbackSlot *s = (MbtCallbackSlot *)user_data;
    RuntimeShell *sh = (RuntimeShell *)(uintptr_t)s->weak_shell_addr;
    if (sh && sh->close_requested) {
      hk_call_throw_utf16(ctx, kClosingMsgU16, 18);
      rc = HK_ERR_CLOSED;
    } else {
      enter_shell_call(sh);
      rc = s->ns_invoke(
          s->cb_id,
          slot,
          ordinal,
          s->weak_shell_addr,
          (uint64_t)(uintptr_t)ctx,
          (int32_t)argc);
      leave_shell_call(sh);
    }
  });
  return rc;
}

static int32_t c_int_trampoline(
    void *user_data,
    int32_t slot,
    int32_t ordinal,
    int32_t a0,
    int32_t a1,
    int32_t a2,
    int32_t a3) {
  int32_t res = 0;
  HERMES_WITH_GIL_HOLD({
    MbtCallbackSlot *s = (MbtCallbackSlot *)user_data;
    RuntimeShell *sh = (RuntimeShell *)(uintptr_t)s->weak_shell_addr;
    if (!sh || !sh->close_requested) {
      enter_shell_call(sh);
      res = s->int_invoke(s->cb_id, slot, ordinal, a0, a1, a2, a3);
      leave_shell_call(sh);
    }
  });
  return res;
}

static void c_slot_finalize(void *user_data) {
  MbtCallbackSlot *s = (MbtCallbackSlot *)user_data;
  if (!s) return;
  HERMES_WITH_GIL_HOLD({
    if (s->drop_cb) s->drop_cb(s->cb_id);
  });
  free(s);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_create_function(
    RuntimeShell *s,
    moonbit_string_t name,
    int32_t cb_id,
    void *invoke,
    void *drop_cb,
    int32_t *st) {
  if (!s || !s->rt) {
    if (drop_cb) ((mbt_drop_cb_fn)drop_cb)(cb_id);
    st[0] = HK_ERR_CLOSED;
    return wrap_value(NULL);
  }
  MbtCallbackSlot *slot = (MbtCallbackSlot *)calloc(1, sizeof(MbtCallbackSlot));
  slot->cb_id = cb_id;
  slot->weak_shell_addr = (uint64_t)(uintptr_t)s;
  slot->host_invoke = (mbt_host_invoke_fn)invoke;
  slot->drop_cb = (mbt_drop_cb_fn)drop_cb;

  hk_value *fn_out = NULL;
  HERMES_WITH_GIL_RELEASE({
    st[0] = hk_create_function_utf16(
        s->rt,
        (const uint16_t *)name,
        mbt_str_len(name),
        c_host_trampoline,
        slot,
        c_slot_finalize,
        &fn_out);
  });
  return wrap_value(fn_out);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_install_global_namespace(
    RuntimeShell *s,
    moonbit_string_t ns,
    moonbit_bytes_t ops_packed,
    int32_t op_count,
    int32_t slot_id,
    int32_t cb_id,
    void *invoke,
    void *drop_cb) {
  if (!s || !s->rt) {
    if (drop_cb) ((mbt_drop_cb_fn)drop_cb)(cb_id);
    return HK_ERR_CLOSED;
  }
  MbtCallbackSlot *slot = (MbtCallbackSlot *)calloc(1, sizeof(MbtCallbackSlot));
  slot->cb_id = cb_id;
  slot->weak_shell_addr = (uint64_t)(uintptr_t)s;
  slot->ns_invoke = (mbt_ns_invoke_fn)invoke;
  slot->drop_cb = (mbt_drop_cb_fn)drop_cb;

  int32_t rc = HK_OK;
  HERMES_WITH_GIL_RELEASE({
    rc = hk_install_namespace(
        s->rt,
        NULL,
        (const uint16_t *)ns,
        mbt_str_len(ns),
        (const char *)ops_packed,
        mbt_bytes_len(ops_packed),
        op_count,
        slot_id,
        c_ns_trampoline,
        slot,
        c_slot_finalize);
  });
  return rc;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_install_target_namespace(
    RuntimeShell *s,
    ValueShell *target,
    moonbit_string_t ns,
    moonbit_bytes_t ops_packed,
    int32_t op_count,
    int32_t slot_id,
    int32_t cb_id,
    void *invoke,
    void *drop_cb) {
  if (!s || !s->rt) {
    if (drop_cb) ((mbt_drop_cb_fn)drop_cb)(cb_id);
    return HK_ERR_CLOSED;
  }
  MbtCallbackSlot *slot = (MbtCallbackSlot *)calloc(1, sizeof(MbtCallbackSlot));
  slot->cb_id = cb_id;
  slot->weak_shell_addr = (uint64_t)(uintptr_t)s;
  slot->ns_invoke = (mbt_ns_invoke_fn)invoke;
  slot->drop_cb = (mbt_drop_cb_fn)drop_cb;

  int32_t rc = HK_OK;
  HERMES_WITH_GIL_RELEASE({
    rc = hk_install_namespace(
        s->rt,
        target ? target->val : NULL,
        (const uint16_t *)ns,
        mbt_str_len(ns),
        (const char *)ops_packed,
        mbt_bytes_len(ops_packed),
        op_count,
        slot_id,
        c_ns_trampoline,
        slot,
        c_slot_finalize);
  });
  return rc;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_install_integers(
    RuntimeShell *s,
    moonbit_string_t ns,
    moonbit_bytes_t ops_packed,
    int32_t op_count,
    int32_t slot_id,
    int32_t cb_id,
    void *invoke,
    void *drop_cb) {
  if (!s || !s->rt) {
    if (drop_cb) ((mbt_drop_cb_fn)drop_cb)(cb_id);
    return HK_ERR_CLOSED;
  }
  MbtCallbackSlot *slot = (MbtCallbackSlot *)calloc(1, sizeof(MbtCallbackSlot));
  slot->cb_id = cb_id;
  slot->weak_shell_addr = (uint64_t)(uintptr_t)s;
  slot->int_invoke = (mbt_int_invoke_fn)invoke;
  slot->drop_cb = (mbt_drop_cb_fn)drop_cb;

  int32_t rc = HK_OK;
  HERMES_WITH_GIL_RELEASE({
    rc = hk_install_integers(
        s->rt,
        (const uint16_t *)ns,
        mbt_str_len(ns),
        (const char *)ops_packed,
        mbt_bytes_len(ops_packed),
        op_count,
        slot_id,
        c_int_trampoline,
        slot,
        c_slot_finalize);
  });
  return rc;
}

/* --- Callback Context Helpers -------------------------------------------- */

MOONBIT_FFI_EXPORT int32_t mbt_hermes_ctx_arg_typeof(uint64_t ctx, int32_t idx) {
  int32_t t = 0;
  hk_call_arg_typeof((hk_call_context *)(uintptr_t)ctx, (size_t)idx, &t);
  return t;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_ctx_arg_is_bytes_view(uint64_t ctx, int32_t idx) {
  int32_t r = 0;
  hk_call_arg_is_bytes_view((hk_call_context *)(uintptr_t)ctx, (size_t)idx, &r);
  return r;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_ctx_arg_bool(uint64_t ctx, int32_t idx) {
  int32_t b = 0;
  hk_call_arg_bool((hk_call_context *)(uintptr_t)ctx, (size_t)idx, &b);
  return b;
}

MOONBIT_FFI_EXPORT double mbt_hermes_ctx_arg_f64(uint64_t ctx, int32_t idx) {
  double d = 0.0;
  hk_call_arg_f64((hk_call_context *)(uintptr_t)ctx, (size_t)idx, &d);
  return d;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_ctx_arg_i32(uint64_t ctx, int32_t idx) {
  int32_t v = 0;
  hk_call_arg_i32((hk_call_context *)(uintptr_t)ctx, (size_t)idx, &v);
  return v;
}

MOONBIT_FFI_EXPORT moonbit_string_t mbt_hermes_ctx_arg_string(uint64_t ctx, int32_t idx) {
  hk_call_context *c = (hk_call_context *)(uintptr_t)ctx;
  size_t len = 0;
  if (hk_call_arg_utf16_len(c, (size_t)idx, &len) != HK_OK) {
    return moonbit_make_string_raw(0);
  }
  moonbit_string_t out = moonbit_make_string_raw((int32_t)len);
  if (len > 0) {
    uint16_t stack_tmp[256];
    uint16_t *tmp = (len + 1 <= 256) ? stack_tmp : (uint16_t *)malloc((len + 1) * sizeof(uint16_t));
    size_t copied = 0;
    if (hk_call_arg_copy_utf16(c, (size_t)idx, tmp, len + 1, &copied) == HK_OK && copied > 0) {
      memcpy(out, tmp, copied * sizeof(uint16_t));
    }
    if (tmp != stack_tmp) free(tmp);
  }
  return out;
}

MOONBIT_FFI_EXPORT moonbit_bytes_t mbt_hermes_ctx_arg_bytes(uint64_t ctx, int32_t idx) {
  const uint8_t *ptr = NULL;
  size_t len = 0;
  if (hk_call_arg_bytes_view((hk_call_context *)(uintptr_t)ctx, (size_t)idx, &ptr, &len) !=
      HK_OK) {
    return moonbit_make_bytes(0, 0);
  }
  moonbit_bytes_t out = moonbit_make_bytes((int32_t)len, 0);
  if (len > 0 && ptr) memcpy(out, ptr, len);
  return out;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_ctx_arg_copy_into(
    uint64_t ctx,
    int32_t idx,
    moonbit_bytes_t src) {
  return hk_call_arg_copy_into_bytes(
      (hk_call_context *)(uintptr_t)ctx, (size_t)idx, src, mbt_bytes_len(src));
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_ctx_arg_byte_len(uint64_t ctx, int32_t idx) {
  size_t len = 0;
  if (hk_call_arg_byte_length((hk_call_context *)(uintptr_t)ctx, (size_t)idx, &len) != HK_OK) {
    return -1;
  }
  return (int32_t)len;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_ctx_arg_bytes_raw_view(
    uint64_t ctx,
    int32_t idx,
    uint64_t *ptr_out,
    int32_t *len_out) {
  const uint8_t *ptr = NULL;
  size_t len = 0;
  int32_t rc = hk_call_arg_bytes_view(
      (hk_call_context *)(uintptr_t)ctx, (size_t)idx, &ptr, &len);
  if (rc != HK_OK) return rc;
  if (len > (size_t)INT32_MAX) return HK_ERR_INVALID_ARG;
  ptr_out[0] = (uint64_t)(uintptr_t)ptr;
  len_out[0] = (int32_t)len;
  return HK_OK;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_ctx_arg_write_bytes_slice(
    uint64_t ctx,
    int32_t idx,
    int32_t dst_offset,
    moonbit_bytes_t src,
    int32_t src_offset,
    int32_t byte_len) {
  const uint8_t *ptr = NULL;
  size_t len = 0;
  int32_t rc = hk_call_arg_bytes_view(
      (hk_call_context *)(uintptr_t)ctx, (size_t)idx, &ptr, &len);
  if (rc != HK_OK) return rc;
  return view_copy_bytes_in(
      ptr, len, dst_offset, (const uint8_t *)src, mbt_bytes_len(src), src_offset, byte_len);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_ctx_arg_read_bytes_into(
    uint64_t ctx,
    int32_t idx,
    int32_t src_offset,
    uint8_t *dst,
    int32_t dst_offset,
    int32_t byte_len) {
  const uint8_t *ptr = NULL;
  size_t len = 0;
  int32_t rc = hk_call_arg_bytes_view(
      (hk_call_context *)(uintptr_t)ctx, (size_t)idx, &ptr, &len);
  if (rc != HK_OK) return rc;
  return view_copy_bytes_out(ptr, len, src_offset, dst, dst_offset, byte_len);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_ctx_arg_read_f32_into(
    uint64_t ctx,
    int32_t idx,
    int32_t src_byte_offset,
    float *dst,
    int32_t dst_offset,
    int32_t count) {
  const uint8_t *ptr = NULL;
  size_t len = 0;
  int32_t rc = hk_call_arg_bytes_view(
      (hk_call_context *)(uintptr_t)ctx, (size_t)idx, &ptr, &len);
  if (rc != HK_OK) return rc;
  return view_copy_f32_out(ptr, len, src_byte_offset, dst, dst_offset, count);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_ctx_arg_write_f32_into(
    uint64_t ctx,
    int32_t idx,
    int32_t dst_byte_offset,
    const float *src,
    int32_t src_offset,
    int32_t count) {
  const uint8_t *ptr = NULL;
  size_t len = 0;
  int32_t rc = hk_call_arg_bytes_view(
      (hk_call_context *)(uintptr_t)ctx, (size_t)idx, &ptr, &len);
  if (rc != HK_OK) return rc;
  return view_copy_f32_in(ptr, len, dst_byte_offset, src, src_offset, count);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_ctx_arg_is_strict(uint64_t ctx, int32_t idx) {
  int32_t ok = 0;
  hk_call_arg_is_strict_value((hk_call_context *)(uintptr_t)ctx, (size_t)idx, &ok);
  return ok;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_ctx_ret_f64_array(
    uint64_t ctx,
    double *vals,
    int32_t count) {
  return hk_call_return_f64_array(
      (hk_call_context *)(uintptr_t)ctx, vals, count < 0 ? 0 : (size_t)count);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_ctx_arg_value(uint64_t ctx, int32_t idx) {
  hk_value *v = NULL;
  hk_call_arg_value((hk_call_context *)(uintptr_t)ctx, (size_t)idx, &v);
  return wrap_value(v);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_ctx_this_value(uint64_t ctx) {
  hk_value *v = NULL;
  hk_call_this_value((hk_call_context *)(uintptr_t)ctx, &v);
  return wrap_value(v);
}

MOONBIT_FFI_EXPORT void mbt_hermes_ctx_ret_undef(uint64_t ctx) {
  hk_call_return_undefined((hk_call_context *)(uintptr_t)ctx);
}

MOONBIT_FFI_EXPORT void mbt_hermes_ctx_ret_null(uint64_t ctx) {
  hk_call_return_null((hk_call_context *)(uintptr_t)ctx);
}

MOONBIT_FFI_EXPORT void mbt_hermes_ctx_ret_bool(uint64_t ctx, int32_t b) {
  hk_call_return_bool((hk_call_context *)(uintptr_t)ctx, b);
}

MOONBIT_FFI_EXPORT void mbt_hermes_ctx_ret_f64(uint64_t ctx, double n) {
  hk_call_return_f64((hk_call_context *)(uintptr_t)ctx, n);
}

MOONBIT_FFI_EXPORT void mbt_hermes_ctx_ret_i32(uint64_t ctx, int32_t n) {
  hk_call_return_i32((hk_call_context *)(uintptr_t)ctx, n);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_ctx_ret_string(uint64_t ctx, moonbit_string_t s) {
  return hk_call_return_utf16(
      (hk_call_context *)(uintptr_t)ctx, (const uint16_t *)s, mbt_str_len(s));
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_ctx_ret_bytes(uint64_t ctx, moonbit_bytes_t b) {
  return hk_call_return_bytes((hk_call_context *)(uintptr_t)ctx, b, mbt_bytes_len(b));
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_ctx_ret_external_bytes(uint64_t ctx, moonbit_bytes_t b) {
  size_t n = mbt_bytes_len(b);
  if (n == 0) {
    return hk_call_return_bytes((hk_call_context *)(uintptr_t)ctx, b, 0);
  }
  moonbit_incref(b);
  return hk_call_return_external_bytes(
      (hk_call_context *)(uintptr_t)ctx, (uint8_t *)b, n, mbt_bytes_external_free, b);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_ctx_ret_value(uint64_t ctx, ValueShell *v) {
  return hk_call_return_value((hk_call_context *)(uintptr_t)ctx, v ? v->val : NULL);
}

MOONBIT_FFI_EXPORT void mbt_hermes_ctx_throw(uint64_t ctx, moonbit_string_t msg) {
  hk_call_throw_utf16(
      (hk_call_context *)(uintptr_t)ctx, (const uint16_t *)msg, mbt_str_len(msg));
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_write_file(
    moonbit_bytes_t path_utf8,
    moonbit_bytes_t data) {
  char path_stack[512];
  char *path = bytes_to_cstr_temp(path_utf8, path_stack, sizeof(path_stack));
#ifdef _WIN32
  wchar_t *wpath = utf8_to_wide_alloc(path);
  if (path != path_stack) free(path);
  if (!wpath) return -1;
  HANDLE hf = CreateFileW(wpath, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
  free(wpath);
  if (hf == INVALID_HANDLE_VALUE) return -1;
  size_t n = mbt_bytes_len(data);
  size_t off = 0;
  while (off < n) {
    DWORD chunk = (n - off > 0x40000000u) ? 0x40000000u : (DWORD)(n - off);
    DWORD wrote = 0;
    if (!WriteFile(hf, data + off, chunk, &wrote, NULL) || wrote == 0) {
      CloseHandle(hf);
      return -1;
    }
    off += (size_t)wrote;
  }
  CloseHandle(hf);
  return 0;
#else
  int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
  if (path != path_stack) free(path);
  if (fd < 0) return -1;
  size_t n = mbt_bytes_len(data);
  size_t off = 0;
  while (off < n) {
    ssize_t w = write(fd, data + off, n - off);
    if (w <= 0) {
      close(fd);
      return -1;
    }
    off += (size_t)w;
  }
  close(fd);
  return 0;
#endif
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_unlink_file(moonbit_bytes_t path_utf8) {
  char path_stack[512];
  char *path = bytes_to_cstr_temp(path_utf8, path_stack, sizeof(path_stack));
#ifdef _WIN32
  wchar_t *wpath = utf8_to_wide_alloc(path);
  if (path != path_stack) free(path);
  if (!wpath) return -1;
  BOOL ok = DeleteFileW(wpath);
  free(wpath);
  return ok ? 0 : -1;
#else
  int rc = unlink(path);
  if (path != path_stack) free(path);
  return rc;
#endif
}

MOONBIT_FFI_EXPORT moonbit_bytes_t mbt_hermes_temp_dir(void) {
#ifdef _WIN32
  wchar_t wbuf[MAX_PATH + 4];
  DWORD wlen = GetTempPathW(MAX_PATH + 2, wbuf);
  if (wlen == 0) {
    moonbit_bytes_t fb = moonbit_make_bytes(1, 0);
    fb[0] = '.';
    return fb;
  }
  while (wlen > 1 && (wbuf[wlen - 1] == L'\\' || wbuf[wlen - 1] == L'/')) {
    wlen -= 1;
  }
  wbuf[wlen] = 0;
  int u8len = WideCharToMultiByte(CP_UTF8, 0, wbuf, (int)wlen, NULL, 0, NULL, NULL);
  moonbit_bytes_t out = moonbit_make_bytes(u8len, 0);
  WideCharToMultiByte(CP_UTF8, 0, wbuf, (int)wlen, (char *)out, u8len, NULL, NULL);
  return out;
#else
  const char *td = getenv("TMPDIR");
  if (!td || !td[0]) td = "/tmp";
  size_t len = strlen(td);
  while (len > 1 && td[len - 1] == '/') len -= 1;
  moonbit_bytes_t out = moonbit_make_bytes((int32_t)len, 0);
  memcpy(out, td, len);
  return out;
#endif
}

MOONBIT_FFI_EXPORT moonbit_bytes_t mbt_hermes_self_exe_path(void) {
#ifdef _WIN32
  wchar_t wbuf[2048];
  DWORD wlen = GetModuleFileNameW(NULL, wbuf, 2048);
  if (wlen == 0 || wlen >= 2048) return moonbit_make_bytes(0, 0);
  int u8len = WideCharToMultiByte(CP_UTF8, 0, wbuf, (int)wlen, NULL, 0, NULL, NULL);
  if (u8len <= 0) return moonbit_make_bytes(0, 0);
  moonbit_bytes_t out = moonbit_make_bytes(u8len, 0);
  WideCharToMultiByte(CP_UTF8, 0, wbuf, (int)wlen, (char *)out, u8len, NULL, NULL);
  return out;
#elif defined(__APPLE__)
  char stack_buf[1024];
  uint32_t sz = (uint32_t)sizeof(stack_buf);
  if (_NSGetExecutablePath(stack_buf, &sz) == 0) {
    size_t len = strlen(stack_buf);
    moonbit_bytes_t out = moonbit_make_bytes((int32_t)len, 0);
    memcpy(out, stack_buf, len);
    return out;
  }
  char *dyn = (char *)malloc(sz);
  if (dyn && _NSGetExecutablePath(dyn, &sz) == 0) {
    size_t len = strlen(dyn);
    moonbit_bytes_t out = moonbit_make_bytes((int32_t)len, 0);
    memcpy(out, dyn, len);
    free(dyn);
    return out;
  }
  free(dyn);
  return moonbit_make_bytes(0, 0);
#else
  char buf[2048];
  ssize_t n = readlink("/proc/self/exe", buf, sizeof(buf) - 1);
  if (n <= 0) return moonbit_make_bytes(0, 0);
  moonbit_bytes_t out = moonbit_make_bytes((int32_t)n, 0);
  memcpy(out, buf, (size_t)n);
  return out;
#endif
}

MOONBIT_FFI_EXPORT int64_t mbt_hermes_file_size(moonbit_bytes_t path_utf8) {
  char path_stack[512];
  char *path = bytes_to_cstr_temp(path_utf8, path_stack, sizeof(path_stack));
#ifdef _WIN32
  wchar_t *wpath = utf8_to_wide_alloc(path);
  if (path != path_stack) free(path);
  if (!wpath) return -1;
  WIN32_FILE_ATTRIBUTE_DATA fad;
  BOOL ok = GetFileAttributesExW(wpath, GetFileExInfoStandard, &fad);
  free(wpath);
  if (!ok) return -1;
  return ((int64_t)fad.nFileSizeHigh << 32) | (int64_t)(uint64_t)fad.nFileSizeLow;
#else
  struct stat st;
  int rc = stat(path, &st);
  if (path != path_stack) free(path);
  return (rc == 0) ? (int64_t)st.st_size : -1;
#endif
}

MOONBIT_FFI_EXPORT moonbit_bytes_t mbt_hermes_pread_slice(
    moonbit_bytes_t path_utf8,
    int64_t offset,
    int32_t len,
    int32_t *ok_out) {
  ok_out[0] = 0;
  if (offset < 0 || len < 0) return moonbit_make_bytes(0, 0);
  if (len == 0) {
    ok_out[0] = 1;
    return moonbit_make_bytes(0, 0);
  }
  char path_stack[512];
  char *path = bytes_to_cstr_temp(path_utf8, path_stack, sizeof(path_stack));
#ifdef _WIN32
  wchar_t *wpath = utf8_to_wide_alloc(path);
  if (path != path_stack) free(path);
  if (!wpath) return moonbit_make_bytes(0, 0);
  HANDLE hf = CreateFileW(
      wpath,
      GENERIC_READ,
      FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
      NULL,
      OPEN_EXISTING,
      FILE_ATTRIBUTE_NORMAL,
      NULL);
  free(wpath);
  if (hf == INVALID_HANDLE_VALUE) return moonbit_make_bytes(0, 0);
  LARGE_INTEGER pos;
  pos.QuadPart = offset;
  if (!SetFilePointerEx(hf, pos, NULL, FILE_BEGIN)) {
    CloseHandle(hf);
    return moonbit_make_bytes(0, 0);
  }
  moonbit_bytes_t out = moonbit_make_bytes(len, 0);
  size_t done = 0;
  while (done < (size_t)len) {
    DWORD got = 0;
    if (!ReadFile(hf, out + done, (DWORD)((size_t)len - done), &got, NULL) || got == 0) {
      CloseHandle(hf);
      return moonbit_make_bytes(0, 0);
    }
    done += (size_t)got;
  }
  CloseHandle(hf);
  ok_out[0] = 1;
  return out;
#else
  int fd = open(path, O_RDONLY);
  if (path != path_stack) free(path);
  if (fd < 0) return moonbit_make_bytes(0, 0);
  moonbit_bytes_t out = moonbit_make_bytes(len, 0);
  size_t done = 0;
  while (done < (size_t)len) {
    ssize_t r = pread(fd, out + done, (size_t)len - done, (off_t)(offset + (int64_t)done));
    if (r <= 0) {
      close(fd);
      return moonbit_make_bytes(0, 0);
    }
    done += (size_t)r;
  }
  close(fd);
  ok_out[0] = 1;
  return out;
#endif
}

static inline uint64_t read_u64_le_raw(const uint8_t *src) {
  uint64_t v = 0;
  for (int i = 0; i < 8; ++i) {
    v |= ((uint64_t)src[i]) << (i * 8);
  }
  return v;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_inspect_trailer_fast(
    moonbit_bytes_t path_utf8,
    int64_t trailer_end_or_neg1,
    moonbit_bytes_t magic_bytes,
    int64_t *out_4_i64) {
  if (mbt_bytes_len(magic_bytes) != 8) return 0;
  char path_stack[512];
  char *path = bytes_to_cstr_temp(path_utf8, path_stack, sizeof(path_stack));
  uint8_t foot[48];
  int64_t total = -1;
#ifdef _WIN32
  wchar_t *wpath = utf8_to_wide_alloc(path);
  if (path != path_stack) free(path);
  if (!wpath) return 0;
  HANDLE hf = CreateFileW(
      wpath,
      GENERIC_READ,
      FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
      NULL,
      OPEN_EXISTING,
      FILE_ATTRIBUTE_NORMAL,
      NULL);
  free(wpath);
  if (hf == INVALID_HANDLE_VALUE) return 0;
  LARGE_INTEGER fsz;
  if (!GetFileSizeEx(hf, &fsz)) {
    CloseHandle(hf);
    return 0;
  }
  total = (int64_t)fsz.QuadPart;
  int64_t tend = (trailer_end_or_neg1 < 0) ? total : trailer_end_or_neg1;
  if (tend < 48 || tend > total) {
    CloseHandle(hf);
    return 0;
  }
  LARGE_INTEGER pos;
  pos.QuadPart = tend - 48;
  if (!SetFilePointerEx(hf, pos, NULL, FILE_BEGIN)) {
    CloseHandle(hf);
    return 0;
  }
  size_t done = 0;
  while (done < 48) {
    DWORD got = 0;
    if (!ReadFile(hf, foot + done, (DWORD)(48 - done), &got, NULL) || got == 0) {
      CloseHandle(hf);
      return 0;
    }
    done += (size_t)got;
  }
  CloseHandle(hf);
#else
  int fd = open(path, O_RDONLY);
  if (path != path_stack) free(path);
  if (fd < 0) return 0;
  struct stat st;
  if (fstat(fd, &st) != 0) {
    close(fd);
    return 0;
  }
  total = (int64_t)st.st_size;
  int64_t tend = (trailer_end_or_neg1 < 0) ? total : trailer_end_or_neg1;
  if (tend < 48 || tend > total) {
    close(fd);
    return 0;
  }
  size_t done = 0;
  while (done < 48) {
    ssize_t r = pread(fd, foot + done, 48 - done, (off_t)(tend - 48 + (int64_t)done));
    if (r <= 0) {
      close(fd);
      return 0;
    }
    done += (size_t)r;
  }
  close(fd);
#endif
  if (memcmp(foot, magic_bytes, 8) != 0) return 0;
  uint64_t ver = read_u64_le_raw(foot + 8) & 0xFFFFFFFFULL;
  if (ver != 1ULL) return 0;
  int64_t man_off = (int64_t)read_u64_le_raw(foot + 16);
  int64_t man_sz = (int64_t)read_u64_le_raw(foot + 24);
  int64_t hbc_off = (int64_t)read_u64_le_raw(foot + 32);
  int64_t hbc_sz = (int64_t)read_u64_le_raw(foot + 40);
  int64_t body_end = tend - 48;
  if (man_off < 0 || man_sz < 0 || hbc_off < 0 || hbc_sz < 0 ||
      man_off > body_end - man_sz || hbc_off > body_end - hbc_sz) {
    return 0;
  }
  out_4_i64[0] = man_off;
  out_4_i64[1] = man_sz;
  out_4_i64[2] = hbc_off;
  out_4_i64[3] = hbc_sz;
  return 1;
}

static void write_u64_le(uint8_t *dst, uint64_t v) {
  for (int i = 0; i < 8; ++i) {
    dst[i] = (uint8_t)((v >> (i * 8)) & 0xFFu);
  }
}

#ifdef _WIN32
static int write_all_handle(HANDLE hf, const uint8_t *buf, size_t len) {
  size_t off = 0;
  while (off < len) {
    DWORD w = 0;
    if (!WriteFile(hf, buf + off, (DWORD)(len - off), &w, NULL) || w == 0) return -1;
    off += (size_t)w;
  }
  return 0;
}
#else
static int write_all_fd(int fd, const uint8_t *buf, size_t len) {
  size_t off = 0;
  while (off < len) {
    ssize_t w = write(fd, buf + off, len - off);
    if (w <= 0) return -1;
    off += (size_t)w;
  }
  return 0;
}
#endif

MOONBIT_FFI_EXPORT int32_t mbt_hermes_pack_trailer_file(
    moonbit_bytes_t src_path_utf8,
    moonbit_bytes_t dst_path_utf8,
    moonbit_bytes_t manifest_bytes,
    moonbit_bytes_t hbc_bytes,
    moonbit_bytes_t magic_bytes,
    int64_t *offsets_out) {
  if (mbt_bytes_len(magic_bytes) != 8) return -1;
  char s_stack[512], d_stack[512];
  char *src_p = bytes_to_cstr_temp(src_path_utf8, s_stack, sizeof(s_stack));
  char *dst_p = bytes_to_cstr_temp(dst_path_utf8, d_stack, sizeof(d_stack));
  uint8_t copy_buf[16384];
  int64_t cursor = 0;
  size_t man_len = mbt_bytes_len(manifest_bytes);
  size_t hbc_len = mbt_bytes_len(hbc_bytes);
  int64_t man_off = 0;
  int64_t hbc_off = 0;
  uint8_t footer[48];

#ifdef _WIN32
  wchar_t *wsrc = utf8_to_wide_alloc(src_p);
  wchar_t *wdst = utf8_to_wide_alloc(dst_p);
  if (src_p != s_stack) free(src_p);
  if (dst_p != d_stack) free(dst_p);
  if (!wsrc || !wdst) { free(wsrc); free(wdst); return -1; }
  HANDLE sfd = CreateFileW(wsrc, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
  HANDLE dfd = (sfd != INVALID_HANDLE_VALUE) ? CreateFileW(wdst, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL) : INVALID_HANDLE_VALUE;
  free(wsrc);
  free(wdst);
  if (sfd == INVALID_HANDLE_VALUE || dfd == INVALID_HANDLE_VALUE) {
    if (sfd != INVALID_HANDLE_VALUE) CloseHandle(sfd);
    if (dfd != INVALID_HANDLE_VALUE) CloseHandle(dfd);
    return -1;
  }
  for (;;) {
    DWORD r = 0;
    if (!ReadFile(sfd, copy_buf, sizeof(copy_buf), &r, NULL)) { CloseHandle(sfd); CloseHandle(dfd); return -1; }
    if (r == 0) break;
    if (write_all_handle(dfd, copy_buf, (size_t)r) != 0) { CloseHandle(sfd); CloseHandle(dfd); return -1; }
    cursor += (int64_t)r;
  }
  CloseHandle(sfd);
  man_off = cursor;
  if (man_len > 0) {
    if (write_all_handle(dfd, manifest_bytes, man_len) != 0) { CloseHandle(dfd); return -1; }
    cursor += (int64_t)man_len;
  }
  int64_t rem = cursor % 16384;
  if (rem != 0) {
    size_t pad = (size_t)(16384 - rem);
    memset(copy_buf, 0, pad);
    if (write_all_handle(dfd, copy_buf, pad) != 0) { CloseHandle(dfd); return -1; }
    cursor += (int64_t)pad;
  }
  hbc_off = cursor;
  if (hbc_len > 0) {
    if (write_all_handle(dfd, hbc_bytes, hbc_len) != 0) { CloseHandle(dfd); return -1; }
    cursor += (int64_t)hbc_len;
  }
  memcpy(footer, magic_bytes, 8);
  write_u64_le(footer + 8, 1ULL);
  write_u64_le(footer + 16, (uint64_t)man_off);
  write_u64_le(footer + 24, (uint64_t)man_len);
  write_u64_le(footer + 32, (uint64_t)hbc_off);
  write_u64_le(footer + 40, (uint64_t)hbc_len);
  if (write_all_handle(dfd, footer, sizeof(footer)) != 0) { CloseHandle(dfd); return -1; }
  CloseHandle(dfd);
#else
  int sfd = open(src_p, O_RDONLY);
  int dfd = (sfd >= 0) ? open(dst_p, O_WRONLY | O_CREAT | O_TRUNC, 0755) : -1;
  if (src_p != s_stack) free(src_p);
  if (dst_p != d_stack) free(dst_p);
  if (sfd < 0 || dfd < 0) {
    if (sfd >= 0) close(sfd);
    if (dfd >= 0) close(dfd);
    return -1;
  }
  for (;;) {
    ssize_t r = read(sfd, copy_buf, sizeof(copy_buf));
    if (r < 0) { close(sfd); close(dfd); return -1; }
    if (r == 0) break;
    if (write_all_fd(dfd, copy_buf, (size_t)r) != 0) { close(sfd); close(dfd); return -1; }
    cursor += (int64_t)r;
  }
  close(sfd);
  man_off = cursor;
  if (man_len > 0) {
    if (write_all_fd(dfd, manifest_bytes, man_len) != 0) { close(dfd); return -1; }
    cursor += (int64_t)man_len;
  }
  int64_t rem = cursor % 16384;
  if (rem != 0) {
    size_t pad = (size_t)(16384 - rem);
    memset(copy_buf, 0, pad);
    if (write_all_fd(dfd, copy_buf, pad) != 0) { close(dfd); return -1; }
    cursor += (int64_t)pad;
  }
  hbc_off = cursor;
  if (hbc_len > 0) {
    if (write_all_fd(dfd, hbc_bytes, hbc_len) != 0) { close(dfd); return -1; }
    cursor += (int64_t)hbc_len;
  }
  memcpy(footer, magic_bytes, 8);
  write_u64_le(footer + 8, 1ULL);
  write_u64_le(footer + 16, (uint64_t)man_off);
  write_u64_le(footer + 24, (uint64_t)man_len);
  write_u64_le(footer + 32, (uint64_t)hbc_off);
  write_u64_le(footer + 40, (uint64_t)hbc_len);
  if (write_all_fd(dfd, footer, sizeof(footer)) != 0) { close(dfd); return -1; }
  close(dfd);
#endif

  offsets_out[0] = man_off;
  offsets_out[1] = (int64_t)man_len;
  offsets_out[2] = hbc_off;
  offsets_out[3] = (int64_t)hbc_len;
  return 0;
}

/* --- Heap Telemetry, Sampling Profiler & CDPAgent FFI -------------------- */

MOONBIT_FFI_EXPORT int32_t mbt_hermes_heap_info(
    RuntimeShell *s,
    int32_t include_expensive,
    uint64_t *fields_out) {
  if (!rt_usable(s)) return HK_ERR_CLOSED;
  hk_heap_info info;
  memset(&info, 0, sizeof(info));
  int32_t rc = HK_OK;
  HERMES_WITH_GIL_RELEASE({
    rc = hk_get_heap_info(s->rt, include_expensive, &info);
  });
  if (rc == HK_OK) {
    fields_out[0] = info.allocated_bytes;
    fields_out[1] = info.heap_size_bytes;
    fields_out[2] = info.total_allocated_bytes;
    fields_out[3] = info.peak_allocated_bytes;
    fields_out[4] = info.peak_live_after_gc_bytes;
    fields_out[5] = info.external_bytes;
    fields_out[6] = info.malloc_size_estimate;
    fields_out[7] = info.num_collections;
  }
  return rc;
}

MOONBIT_FFI_EXPORT moonbit_bytes_t mbt_hermes_heap_info_json(
    RuntimeShell *s,
    int32_t include_expensive,
    int32_t *status_out) {
  if (!rt_usable(s)) {
    status_out[0] = HK_ERR_CLOSED;
    return moonbit_make_bytes(0, 0);
  }
  uint8_t *json_ptr = NULL;
  size_t json_len = 0;
  int32_t rc = HK_OK;
  HERMES_WITH_GIL_RELEASE({
    rc = hk_get_heap_info_json(s->rt, include_expensive, &json_ptr, &json_len);
  });
  status_out[0] = rc;
  if (rc != HK_OK || !json_ptr) {
    if (json_ptr) hk_free_bytes(json_ptr);
    return moonbit_make_bytes(0, 0);
  }
  moonbit_bytes_t out = moonbit_make_bytes((int32_t)json_len, 0);
  if (json_len > 0) memcpy(out, json_ptr, json_len);
  hk_free_bytes(json_ptr);
  return out;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_heap_snapshot_file(
    RuntimeShell *s,
    moonbit_bytes_t path_utf8,
    int32_t capture_numeric) {
  if (!rt_usable(s)) return HK_ERR_CLOSED;
  char path_stack[512];
  char *path = bytes_to_cstr_temp(path_utf8, path_stack, sizeof(path_stack));
  int32_t rc = HK_OK;
  HERMES_WITH_GIL_RELEASE({
    rc = hk_create_heap_snapshot_file(s->rt, path, capture_numeric);
  });
  if (path != path_stack) free(path);
  return rc;
}

MOONBIT_FFI_EXPORT moonbit_bytes_t mbt_hermes_heap_snapshot_bytes(
    RuntimeShell *s,
    int32_t capture_numeric,
    int32_t *status_out) {
  if (!rt_usable(s)) {
    status_out[0] = HK_ERR_CLOSED;
    return moonbit_make_bytes(0, 0);
  }
  uint8_t *json_ptr = NULL;
  size_t json_len = 0;
  int32_t rc = HK_OK;
  HERMES_WITH_GIL_RELEASE({
    rc = hk_create_heap_snapshot_bytes(s->rt, capture_numeric, &json_ptr, &json_len);
  });
  status_out[0] = rc;
  if (rc != HK_OK || !json_ptr) {
    if (json_ptr) hk_free_bytes(json_ptr);
    return moonbit_make_bytes(0, 0);
  }
  moonbit_bytes_t out = moonbit_make_bytes((int32_t)json_len, 0);
  if (json_len > 0) memcpy(out, json_ptr, json_len);
  hk_free_bytes(json_ptr);
  return out;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_sampling_profiler_enable(
    RuntimeShell *s,
    double mean_hz) {
  if (!rt_usable(s)) return HK_ERR_CLOSED;
  return hk_sampling_profiler_enable(s->rt, mean_hz);
}

MOONBIT_FFI_EXPORT moonbit_bytes_t mbt_hermes_sampling_profiler_disable_and_dump(
    RuntimeShell *s,
    int32_t *status_out) {
  if (!rt_usable(s)) {
    status_out[0] = HK_ERR_CLOSED;
    return moonbit_make_bytes(0, 0);
  }
  uint8_t *json_ptr = NULL;
  size_t json_len = 0;
  int32_t rc = HK_OK;
  HERMES_WITH_GIL_RELEASE({
    rc = hk_sampling_profiler_disable_and_dump(s->rt, &json_ptr, &json_len);
  });
  status_out[0] = rc;
  if (rc != HK_OK || !json_ptr) {
    if (json_ptr) hk_free_bytes(json_ptr);
    return moonbit_make_bytes(0, 0);
  }
  moonbit_bytes_t out = moonbit_make_bytes((int32_t)json_len, 0);
  if (json_len > 0) memcpy(out, json_ptr, json_len);
  hk_free_bytes(json_ptr);
  return out;
}

typedef void (*mbt_cdp_msg_fn)(int32_t cb_id, uint64_t ptr, int32_t len);

typedef struct {
  int32_t cb_id;
  mbt_cdp_msg_fn invoke_msg;
  mbt_drop_cb_fn drop_cb;
} CdpMsgCtx;

static void cdp_outbound_trampoline(
    void *user_data,
    const char *json_utf8,
    size_t json_len) {
  CdpMsgCtx *ctx = (CdpMsgCtx *)user_data;
  if (!ctx || !ctx->invoke_msg) return;
  HERMES_WITH_GIL_HOLD({
    ctx->invoke_msg(ctx->cb_id, (uint64_t)(uintptr_t)json_utf8, (int32_t)json_len);
  });
}

static void cdp_outbound_finalize(void *user_data) {
  CdpMsgCtx *ctx = (CdpMsgCtx *)user_data;
  if (!ctx) return;
  HERMES_WITH_GIL_HOLD({
    if (ctx->drop_cb) ctx->drop_cb(ctx->cb_id);
  });
  gil_source_release();
  free(ctx);
}

MOONBIT_FFI_EXPORT moonbit_bytes_t mbt_hermes_bytes_from_raw(
    uint64_t ptr,
    int32_t len) {
  if (ptr == 0 || len <= 0) return moonbit_make_bytes(0, 0);
  moonbit_bytes_t out = moonbit_make_bytes(len, 0);
  memcpy(out, (const void *)(uintptr_t)ptr, (size_t)len);
  return out;
}

MOONBIT_FFI_EXPORT CdpShell *mbt_hermes_cdp_null_box(void) {
  return wrap_cdp(NULL);
}

MOONBIT_FFI_EXPORT CdpShell *mbt_hermes_cdp_new(
    RuntimeShell *s,
    int32_t context_id,
    CdpStateShell *state_opt,
    int32_t has_state,
    int32_t cb_id,
    void *invoke_msg,
    void *drop_cb,
    int32_t *status_out) {
  if (!rt_usable(s)) {
    if (drop_cb) ((mbt_drop_cb_fn)drop_cb)(cb_id);
    status_out[0] = HK_ERR_CLOSED;
    return wrap_cdp(NULL);
  }
  CdpMsgCtx *ctx = (CdpMsgCtx *)malloc(sizeof(CdpMsgCtx));
  if (!ctx) {
    if (drop_cb) ((mbt_drop_cb_fn)drop_cb)(cb_id);
    status_out[0] = HK_ERR_OOM;
    return wrap_cdp(NULL);
  }
  ctx->cb_id = cb_id;
  ctx->invoke_msg = (mbt_cdp_msg_fn)invoke_msg;
  ctx->drop_cb = (mbt_drop_cb_fn)drop_cb;
  gil_source_acquire();

  hk_cdp_state *consume_st = NULL;
  if (has_state && state_opt && state_opt->state) {
    consume_st = state_opt->state;
    state_opt->state = NULL;
  }
  hk_cdp_session *cdp = NULL;
  int32_t rc = HK_OK;
  HERMES_WITH_GIL_RELEASE({
    rc = hk_cdp_session_new(
        s->rt,
        context_id,
        consume_st,
        cdp_outbound_trampoline,
        ctx,
        cdp_outbound_finalize,
        &cdp);
  });
  status_out[0] = rc;
  return wrap_cdp(cdp);
}

MOONBIT_FFI_EXPORT void mbt_hermes_cdp_close(CdpShell *cs) {
  if (!cs || !cs->cdp) return;
  hk_cdp_session *c = cs->cdp;
  cs->cdp = NULL;
  HERMES_WITH_GIL_RELEASE({
    hk_cdp_session_close(c);
  });
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_cdp_is_closed(CdpShell *cs) {
  return (!cs || !cs->cdp) ? 1 : 0;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_cdp_handle_command(
    CdpShell *cs,
    moonbit_bytes_t json_utf8) {
  if (!cs || !cs->cdp) return HK_ERR_CLOSED;
  int32_t rc = HK_OK;
  HERMES_WITH_GIL_RELEASE({
    rc = hk_cdp_handle_command(
        cs->cdp, (const char *)json_utf8, mbt_bytes_len(json_utf8));
  });
  return rc;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_cdp_enable_runtime(CdpShell *cs) {
  if (!cs || !cs->cdp) return HK_ERR_CLOSED;
  int32_t rc = HK_OK;
  HERMES_WITH_GIL_RELEASE({
    rc = hk_cdp_enable_runtime(cs->cdp);
  });
  return rc;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_cdp_enable_debugger(CdpShell *cs) {
  if (!cs || !cs->cdp) return HK_ERR_CLOSED;
  int32_t rc = HK_OK;
  HERMES_WITH_GIL_RELEASE({
    rc = hk_cdp_enable_debugger(cs->cdp);
  });
  return rc;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_cdp_service_tasks(
    CdpShell *cs,
    int32_t *status_out) {
  if (!cs || !cs->cdp) {
    status_out[0] = HK_ERR_CLOSED;
    return 0;
  }
  int32_t ran = 0;
  int32_t rc = HK_OK;
  HERMES_WITH_GIL_RELEASE({
    rc = hk_cdp_service_tasks(cs->cdp, &ran);
  });
  status_out[0] = rc;
  return ran;
}

MOONBIT_FFI_EXPORT CdpStateShell *mbt_hermes_cdp_extract_state(
    CdpShell *cs,
    int32_t *status_out) {
  if (!cs || !cs->cdp) {
    status_out[0] = HK_ERR_CLOSED;
    return wrap_cdp_state(NULL);
  }
  hk_cdp_state *st = NULL;
  int32_t rc = HK_OK;
  HERMES_WITH_GIL_RELEASE({
    rc = hk_cdp_extract_state(cs->cdp, &st);
  });
  status_out[0] = rc;
  return wrap_cdp_state(st);
}

#if !defined(_WIN32) && (defined(__GNUC__) || defined(__clang__))
#pragma GCC visibility pop
#endif
