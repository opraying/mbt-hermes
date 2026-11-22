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

#include "hermes_kit_abi.h"

#include <fcntl.h>
#include <moonbit.h>
#include <pthread.h>
#include <stdatomic.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#ifdef __APPLE__
#include <mach-o/dyld.h>
#endif

/* --- Scoped MoonBit GIL -------------------------------------------------- */
static pthread_mutex_t g_gil = PTHREAD_MUTEX_INITIALIZER;
static pthread_t g_home_thread;
static pthread_once_t g_home_once = PTHREAD_ONCE_INIT;
static _Thread_local int32_t g_gil_depth = 0;
static _Thread_local int32_t g_gil_base = 0;
static _Thread_local int32_t g_gil_foreign = 0;
static _Atomic int64_t g_gil_sources = 0;

static void init_home_thread(void) { g_home_thread = pthread_self(); }

static inline int is_home_thread(void) {
  pthread_once(&g_home_once, init_home_thread);
  return pthread_equal(pthread_self(), g_home_thread) != 0;
}

#define GIL_HELD() (g_gil_depth > 0 || g_gil_base != 0)

static inline void gil_maybe_drop(void) {
  if (g_gil_base &&
      atomic_load_explicit(&g_gil_sources, memory_order_acquire) <= 0) {
    g_gil_base = 0;
    if (g_gil_depth == 0) {
      pthread_mutex_unlock(&g_gil);
    }
  }
}

static void gil_source_acquire(void) {
  atomic_fetch_add_explicit(&g_gil_sources, 1, memory_order_acq_rel);
  if (!g_gil_foreign && !g_gil_base && is_home_thread()) {
    if (!GIL_HELD()) {
      pthread_mutex_lock(&g_gil);
    }
    g_gil_base = 1;
  }
}

static void gil_source_release(void) {
  atomic_fetch_sub_explicit(&g_gil_sources, 1, memory_order_acq_rel);
  gil_maybe_drop();
}

static int32_t gil_release(void) {
  if (!GIL_HELD()) {
    return 0;
  }
  int32_t tok = (g_gil_depth << 1) | (g_gil_base ? 1 : 0);
  g_gil_depth = 0;
  g_gil_base = 0;
  pthread_mutex_unlock(&g_gil);
  return tok;
}

static void gil_restore(int32_t tok) {
  if (tok <= 0) return;
  if (!GIL_HELD()) {
    pthread_mutex_lock(&g_gil);
  }
  g_gil_depth = tok >> 1;
  if (tok & 1) g_gil_base = 1;
  gil_maybe_drop();
}

static void gil_restore_ptr(int32_t *tok) { gil_restore(*tok); }

static int32_t gil_enter(void) {
  if (GIL_HELD()) {
    g_gil_depth += 1;
    return 0;
  }
  if (atomic_load_explicit(&g_gil_sources, memory_order_acquire) <= 0 &&
      is_home_thread()) {
    return 2;
  }
  pthread_mutex_lock(&g_gil);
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
    pthread_mutex_unlock(&g_gil);
  }
}

static void gil_exit_ptr(int32_t *acq) { gil_exit(*acq); }

#define HERMES_GIL_RELEASE_SCOPE \
  int32_t h_gil_tok_ __attribute__((cleanup(gil_restore_ptr), unused)) = gil_release()

#define HERMES_GIL_HOLD_SCOPE \
  int32_t h_gil_acq_ __attribute__((cleanup(gil_exit_ptr), unused)) = gil_enter()

/* --- Managed External Object Shells -------------------------------------- */
typedef void (*mbt_drop_cb_fn)(int32_t cb_id);

typedef struct {
  hk_runtime *rt;
  int32_t active_calls;
  int32_t close_requested;
  int32_t close_hook_id;
  mbt_drop_cb_fn close_hook_invoke;
  mbt_drop_cb_fn close_hook_drop;
} RuntimeShell;

typedef struct {
  hk_value *val;
} ValueShell;

typedef struct HbcShared {
  _Atomic size_t refs;
  uint8_t *data;
  size_t len;
  int from_kit;
} HbcShared;

typedef struct {
  HbcShared *shared;
} HbcShell;

static void runtime_perform_close(RuntimeShell *s) {
  if (!s || !s->rt) return;
  if (s->close_hook_id >= 0 && s->close_hook_invoke) {
    int32_t hid = s->close_hook_id;
    mbt_drop_cb_fn inv = s->close_hook_invoke;
    mbt_drop_cb_fn drp = s->close_hook_drop;
    s->close_hook_id = -1;
    s->close_hook_invoke = NULL;
    s->close_hook_drop = NULL;
    {
      HERMES_GIL_HOLD_SCOPE;
      inv(hid);
      if (drp) drp(hid);
    }
    gil_source_release();
  }
  hk_runtime *rt = s->rt;
  s->rt = NULL;
  s->close_requested = 1;
  HERMES_GIL_RELEASE_SCOPE;
  hk_runtime_close(rt);
}

static void runtime_shell_finalize(void *raw) {
  RuntimeShell *s = (RuntimeShell *)raw;
  if (s && s->rt) {
    hk_runtime *rt = s->rt;
    s->rt = NULL;
    if (s->close_hook_id >= 0 && s->close_hook_drop) {
      HERMES_GIL_HOLD_SCOPE;
      s->close_hook_drop(s->close_hook_id);
      s->close_hook_id = -1;
      gil_source_release();
    }
    if (hk_runtime_check_owner(rt) == HK_OK) {
      hk_runtime_close(rt);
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
  if (atomic_fetch_sub_explicit(&sh->refs, 1, memory_order_acq_rel) == 1) {
    if (sh->data) {
      if (sh->from_kit) {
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
      munmap(mh->base, mh->len);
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
  atomic_signal_fence(memory_order_seq_cst);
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

MOONBIT_FFI_EXPORT RuntimeShell *mbt_hermes_runtime_new(
    int32_t enable_jit,
    uint32_t jit_threshold,
    int32_t enable_async_gen,
    int32_t enable_microtask,
    int32_t enable_block_scoping,
    uint64_t init_heap,
    uint64_t max_heap,
    uint64_t jit_mem) {
  pthread_once(&g_home_once, init_home_thread);
  hk_config cfg;
  memset(&cfg, 0, sizeof(cfg));
  cfg.size = HK_CONFIG_MIN_SIZE;
  cfg.enable_jit = enable_jit ? 1u : 0u;
  cfg.jit_threshold = jit_threshold;
  cfg.enable_async_generators = enable_async_gen ? 1u : 0u;
  cfg.enable_microtask_queue = enable_microtask ? 1u : 0u;
  cfg.enable_block_scoping = enable_block_scoping ? 1u : 0u;
  cfg.init_heap_bytes = init_heap;
  cfg.max_heap_bytes = max_heap;
  cfg.jit_memory_limit_bytes = jit_mem;

  hk_runtime *rt = NULL;
  (void)hk_runtime_new(&cfg, &rt);
  RuntimeShell *s = (RuntimeShell *)moonbit_make_external_object(
      runtime_shell_finalize, sizeof(RuntimeShell));
  s->rt = rt;
  s->active_calls = 0;
  s->close_requested = 0;
  s->close_hook_id = -1;
  s->close_hook_invoke = NULL;
  s->close_hook_drop = NULL;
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
    gil_source_release();
  }
  s->close_hook_id = cb_id;
  s->close_hook_invoke = (mbt_drop_cb_fn)invoke;
  s->close_hook_drop = (mbt_drop_cb_fn)drop_cb;
  gil_source_acquire();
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
  int32_t rc;
  {
    HERMES_GIL_RELEASE_SCOPE;
    rc = hk_drain_microtasks(s->rt, max_hint);
  }
  leave_shell_call(s);
  return rc;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_collect_garbage(RuntimeShell *s) {
  if (!s || !s->rt) return HK_ERR_CLOSED;
  HERMES_GIL_RELEASE_SCOPE;
  return hk_collect_garbage(s->rt);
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
  int32_t rc;
  {
    HERMES_GIL_RELEASE_SCOPE;
    rc = hk_compile_to_hbc(
        s->rt, src_utf8, mbt_bytes_len(src_utf8), url, flags, &hbc_ptr, &hbc_len);
  }
  if (url != url_stack) free(url);
  status_out[0] = rc;
  if (rc != HK_OK || !hbc_ptr) {
    return wrap_hbc(NULL);
  }
  HbcShared *sh = (HbcShared *)malloc(sizeof(HbcShared));
  atomic_init(&sh->refs, 1);
  sh->data = hbc_ptr;
  sh->len = hbc_len;
  sh->from_kit = 1;
  return wrap_hbc(sh);
}

MOONBIT_FFI_EXPORT HbcShell *mbt_hermes_hbc_from_bytes(moonbit_bytes_t bytes) {
  size_t n = mbt_bytes_len(bytes);
  if (n == 0) return wrap_hbc(NULL);
  uint8_t *copy = (uint8_t *)malloc(n);
  if (!copy) return wrap_hbc(NULL);
  memcpy(copy, bytes, n);
  HbcShared *sh = (HbcShared *)malloc(sizeof(HbcShared));
  atomic_init(&sh->refs, 1);
  sh->data = copy;
  sh->len = n;
  sh->from_kit = 0;
  return wrap_hbc(sh);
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
  int32_t rc;
  enter_shell_call(s);
  {
    HERMES_GIL_RELEASE_SCOPE;
    rc = hk_eval_utf8(s->rt, src_utf8, mbt_bytes_len(src_utf8), url, flags, &val);
  }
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
  atomic_fetch_add_explicit(&sh->refs, 1, memory_order_relaxed);
  hk_value *val = NULL;
  int32_t rc;
  enter_shell_call(s);
  {
    HERMES_GIL_RELEASE_SCOPE;
    rc = hk_eval_hbc(
        s->rt, sh->data, sh->len, hbc_vm_buffer_free, sh, url, persistent, &val);
  }
  leave_shell_call(s);
  if (url != url_stack) free(url);
  status_out[0] = rc;
  return wrap_value(val);
}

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
  int32_t rc;
  enter_shell_call(s);
  {
    HERMES_GIL_RELEASE_SCOPE;
    rc = hk_eval_hbc(
        s->rt,
        (const uint8_t *)base + delta,
        (size_t)actual_len,
        mmap_vm_buffer_free,
        mh,
        url,
        1,
        &val);
  }
  leave_shell_call(s);
  if (url != url_stack) free(url);
  status_out[0] = rc;
  return wrap_value(val);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_eval_hbc_file_mmap(
    RuntimeShell *s,
    moonbit_bytes_t path_utf8,
    moonbit_bytes_t url_utf8,
    int32_t *status_out) {
  char path_stack[512];
  char *path = bytes_to_cstr_temp(path_utf8, path_stack, sizeof(path_stack));
  int fd = open(path, O_RDONLY);
  if (path != path_stack) free(path);
  if (fd < 0) {
    status_out[0] = HK_ERR_INVALID_ARG;
    return wrap_value(NULL);
  }
  return eval_mmap_fd_slice_impl(s, fd, 0, -1, 1, url_utf8, status_out);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_eval_hbc_file_slice_mmap(
    RuntimeShell *s,
    moonbit_bytes_t path_utf8,
    int64_t offset,
    int64_t slice_len,
    moonbit_bytes_t url_utf8,
    int32_t *status_out) {
  char path_stack[512];
  char *path = bytes_to_cstr_temp(path_utf8, path_stack, sizeof(path_stack));
  int fd = open(path, O_RDONLY);
  if (path != path_stack) free(path);
  if (fd < 0) {
    status_out[0] = HK_ERR_INVALID_ARG;
    return wrap_value(NULL);
  }
  return eval_mmap_fd_slice_impl(s, fd, offset, slice_len, 1, url_utf8, status_out);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_eval_hbc_fd_slice_mmap(
    RuntimeShell *s,
    int32_t fd,
    int64_t offset,
    int64_t slice_len,
    int32_t close_fd,
    moonbit_bytes_t url_utf8,
    int32_t *status_out) {
  return eval_mmap_fd_slice_impl(s, fd, offset, slice_len, close_fd != 0, url_utf8, status_out);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_eval_sh_unit_ptr(
    RuntimeShell *s,
    uint64_t creator_addr,
    int32_t *status_out) {
  if (!s || !s->rt) {
    status_out[0] = HK_ERR_CLOSED;
    return wrap_value(NULL);
  }
  hk_value *val = NULL;
  int32_t rc;
  {
    HERMES_GIL_RELEASE_SCOPE;
    rc = hk_eval_sh_unit(
        s->rt, (hk_sh_unit_creator_fn)(uintptr_t)creator_addr, &val);
  }
  status_out[0] = rc;
  return wrap_value(val);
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
  {
    HERMES_GIL_RELEASE_SCOPE;
    st[0] = hk_load_napi_module(s->rt, (hk_napi_init_fn)(uintptr_t)init_fn_addr, &val);
  }
  return wrap_value(val);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_register_napi_module_ptr(
    RuntimeShell *s,
    moonbit_string_t name,
    uint64_t init_fn_addr) {
  if (!rt_usable(s)) return HK_ERR_CLOSED;
  HERMES_GIL_RELEASE_SCOPE;
  return hk_register_napi_module(
      s->rt, (const uint16_t *)name, mbt_str_len(name), (hk_napi_init_fn)(uintptr_t)init_fn_addr);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_install_napi_require(
    RuntimeShell *s,
    moonbit_string_t global_fn_name) {
  if (!rt_usable(s)) return HK_ERR_CLOSED;
  HERMES_GIL_RELEASE_SCOPE;
  return hk_install_napi_require(
      s->rt, (const uint16_t *)global_fn_name, mbt_str_len(global_fn_name));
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
  {
    HERMES_GIL_RELEASE_SCOPE;
    st[0] = hk_dlopen_napi_addon(s->rt, path, &val);
  }
  if (path != path_stack) free(path);
  return wrap_value(val);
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
    {
      HERMES_GIL_HOLD_SCOPE;
      moonbit_decref(hint);
    }
    gil_source_release();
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
  gil_source_acquire();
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
      HERMES_GIL_HOLD_SCOPE;
      fh->invoke_release(fh->cb_id);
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
  {
    HERMES_GIL_RELEASE_SCOPE;
    st[0] = hk_eval_hbc(
        s->rt,
        (const uint8_t *)(uintptr_t)data_ptr,
        (size_t)byte_len,
        mbt_foreign_buf_free,
        fh,
        url,
        1,
        &v);
  }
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
  HERMES_GIL_RELEASE_SCOPE;
  st[0] = hk_value_from_f64_array(s->rt, vals, count < 0 ? 0 : (size_t)count, &v);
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
    uint16_t stack_tmp[256];
    uint16_t *tmp = (len + 1 <= 256) ? stack_tmp : (uint16_t *)malloc((len + 1) * sizeof(uint16_t));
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
  HERMES_GIL_RELEASE_SCOPE;
  st[0] = hk_get_prop_utf16(
      s->rt, obj ? obj->val : NULL, (const uint16_t *)key, mbt_str_len(key), &v);
  return wrap_value(v);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_set_prop(
    RuntimeShell *s,
    ValueShell *obj,
    moonbit_string_t key,
    ValueShell *val) {
  if (!s || !s->rt) return HK_ERR_CLOSED;
  HERMES_GIL_RELEASE_SCOPE;
  return hk_set_prop_utf16(
      s->rt,
      obj ? obj->val : NULL,
      (const uint16_t *)key,
      mbt_str_len(key),
      val ? val->val : NULL);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_has_prop(
    RuntimeShell *s,
    ValueShell *obj,
    moonbit_string_t key,
    int32_t *st) {
  if (!s || !s->rt) { st[0] = HK_ERR_CLOSED; return 0; }
  int32_t has = 0;
  HERMES_GIL_RELEASE_SCOPE;
  st[0] = hk_has_prop_utf16(
      s->rt, obj ? obj->val : NULL, (const uint16_t *)key, mbt_str_len(key), &has);
  return has;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_delete_prop(
    RuntimeShell *s,
    ValueShell *obj,
    moonbit_string_t key,
    int32_t *st) {
  if (!s || !s->rt) { st[0] = HK_ERR_CLOSED; return 0; }
  int32_t del = 0;
  HERMES_GIL_RELEASE_SCOPE;
  st[0] = hk_delete_prop_utf16(
      s->rt, obj ? obj->val : NULL, (const uint16_t *)key, mbt_str_len(key), &del);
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
  HERMES_GIL_RELEASE_SCOPE;
  st[0] = hk_get_elem(s->rt, arr ? arr->val : NULL, idx, &v);
  return wrap_value(v);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_set_elem(
    RuntimeShell *s,
    ValueShell *arr,
    uint32_t idx,
    ValueShell *val) {
  if (!s || !s->rt) return HK_ERR_CLOSED;
  HERMES_GIL_RELEASE_SCOPE;
  return hk_set_elem(s->rt, arr ? arr->val : NULL, idx, val ? val->val : NULL);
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
  {
    HERMES_GIL_RELEASE_SCOPE;
    st[0] = hk_call(
        s->rt,
        fn_val ? fn_val->val : NULL,
        (has_this && this_val) ? this_val->val : NULL,
        raw_args,
        n,
        &out);
  }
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
  {
    HERMES_GIL_RELEASE_SCOPE;
    st[0] = hk_call_global_utf16(
        s->rt, (const uint16_t *)name, mbt_str_len(name), raw_args, n, &out);
  }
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
  {
    HERMES_GIL_RELEASE_SCOPE;
    st[0] = hk_call_i32_2(s->rt, fn_val ? fn_val->val : NULL, a, b, &out);
  }
  leave_shell_call(s);
  return out;
}

MOONBIT_FFI_EXPORT moonbit_string_t mbt_hermes_json_stringify(
    RuntimeShell *s,
    ValueShell *val,
    int32_t *st) {
  if (!s || !s->rt) { st[0] = HK_ERR_CLOSED; return moonbit_make_string_raw(0); }
  hk_value *str_val = NULL;
  {
    HERMES_GIL_RELEASE_SCOPE;
    st[0] = hk_json_stringify(s->rt, val ? val->val : NULL, &str_val);
  }
  if (st[0] != HK_OK || !str_val) return moonbit_make_string_raw(0);
  ValueShell tmp = {str_val};
  moonbit_string_t out = mbt_hermes_val_to_string(s, &tmp, st);
  hk_value_retire(str_val);
  return out;
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_json_parse(
    RuntimeShell *s,
    moonbit_string_t json,
    int32_t *st) {
  if (!s || !s->rt) { st[0] = HK_ERR_CLOSED; return wrap_value(NULL); }
  hk_value *out = NULL;
  {
    HERMES_GIL_RELEASE_SCOPE;
    st[0] = hk_json_parse(s->rt, (const uint16_t *)json, mbt_str_len(json), &out);
  }
  return wrap_value(out);
}

/* --- Host Callbacks & Holt Fast-Path Bridges ----------------------------- */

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

static int32_t c_host_trampoline(void *user_data, hk_call_context *ctx, size_t argc) {
  HERMES_GIL_HOLD_SCOPE;
  MbtCallbackSlot *s = (MbtCallbackSlot *)user_data;
  RuntimeShell *sh = (RuntimeShell *)(uintptr_t)s->weak_shell_addr;
  if (sh && sh->close_requested) {
    hk_call_throw_utf16(ctx, (const uint16_t *)u"runtime is closing", 18);
    return HK_ERR_CLOSED;
  }
  enter_shell_call(sh);
  int32_t rc = s->host_invoke(
      s->cb_id, s->weak_shell_addr, (uint64_t)(uintptr_t)ctx, (int32_t)argc);
  leave_shell_call(sh);
  return rc;
}

static int32_t c_ns_trampoline(
    void *user_data,
    int32_t slot,
    int32_t ordinal,
    hk_call_context *ctx,
    size_t argc) {
  HERMES_GIL_HOLD_SCOPE;
  MbtCallbackSlot *s = (MbtCallbackSlot *)user_data;
  RuntimeShell *sh = (RuntimeShell *)(uintptr_t)s->weak_shell_addr;
  if (sh && sh->close_requested) {
    hk_call_throw_utf16(ctx, (const uint16_t *)u"runtime is closing", 18);
    return HK_ERR_CLOSED;
  }
  enter_shell_call(sh);
  int32_t rc = s->ns_invoke(
      s->cb_id,
      slot,
      ordinal,
      s->weak_shell_addr,
      (uint64_t)(uintptr_t)ctx,
      (int32_t)argc);
  leave_shell_call(sh);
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
  HERMES_GIL_HOLD_SCOPE;
  MbtCallbackSlot *s = (MbtCallbackSlot *)user_data;
  RuntimeShell *sh = (RuntimeShell *)(uintptr_t)s->weak_shell_addr;
  if (sh && sh->close_requested) return 0;
  enter_shell_call(sh);
  int32_t res = s->int_invoke(s->cb_id, slot, ordinal, a0, a1, a2, a3);
  leave_shell_call(sh);
  return res;
}

static void c_slot_finalize(void *user_data) {
  MbtCallbackSlot *s = (MbtCallbackSlot *)user_data;
  if (!s) return;
  {
    HERMES_GIL_HOLD_SCOPE;
    if (s->drop_cb) s->drop_cb(s->cb_id);
  }
  free(s);
  gil_source_release();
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
  gil_source_acquire();

  hk_value *fn_out = NULL;
  {
    HERMES_GIL_RELEASE_SCOPE;
    st[0] = hk_create_function_utf16(
        s->rt,
        (const uint16_t *)name,
        mbt_str_len(name),
        c_host_trampoline,
        slot,
        c_slot_finalize,
        &fn_out);
  }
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
  gil_source_acquire();

  HERMES_GIL_RELEASE_SCOPE;
  return hk_install_namespace(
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
  gil_source_acquire();

  HERMES_GIL_RELEASE_SCOPE;
  return hk_install_namespace(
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
  gil_source_acquire();

  HERMES_GIL_RELEASE_SCOPE;
  return hk_install_integers(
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

MOONBIT_FFI_EXPORT int32_t mbt_hermes_ctx_arg_is_admitted(uint64_t ctx, int32_t idx) {
  int32_t ok = 0;
  hk_call_arg_is_holt_admitted((hk_call_context *)(uintptr_t)ctx, (size_t)idx, &ok);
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
  gil_source_acquire();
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
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_unlink_file(moonbit_bytes_t path_utf8) {
  char path_stack[512];
  char *path = bytes_to_cstr_temp(path_utf8, path_stack, sizeof(path_stack));
  int rc = unlink(path);
  if (path != path_stack) free(path);
  return rc;
}

MOONBIT_FFI_EXPORT moonbit_bytes_t mbt_hermes_self_exe_path(void) {
#ifdef __APPLE__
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
  struct stat st;
  int rc = stat(path, &st);
  if (path != path_stack) free(path);
  return (rc == 0) ? (int64_t)st.st_size : -1;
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
}

static void write_u64_le(uint8_t *dst, uint64_t v) {
  for (int i = 0; i < 8; ++i) {
    dst[i] = (uint8_t)((v >> (i * 8)) & 0xFFu);
  }
}

static int write_all_fd(int fd, const uint8_t *buf, size_t len) {
  size_t off = 0;
  while (off < len) {
    ssize_t w = write(fd, buf + off, len - off);
    if (w <= 0) return -1;
    off += (size_t)w;
  }
  return 0;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_pack_trailer_file(
    moonbit_bytes_t src_path_utf8,
    moonbit_bytes_t dst_path_utf8,
    moonbit_bytes_t manifest_bytes,
    moonbit_bytes_t hbc_bytes,
    int64_t *offsets_out) {
  char s_stack[512], d_stack[512];
  char *src_p = bytes_to_cstr_temp(src_path_utf8, s_stack, sizeof(s_stack));
  char *dst_p = bytes_to_cstr_temp(dst_path_utf8, d_stack, sizeof(d_stack));
  int sfd = open(src_p, O_RDONLY);
  int dfd = (sfd >= 0) ? open(dst_p, O_WRONLY | O_CREAT | O_TRUNC, 0755) : -1;
  if (src_p != s_stack) free(src_p);
  if (dst_p != d_stack) free(dst_p);
  if (sfd < 0 || dfd < 0) {
    if (sfd >= 0) close(sfd);
    if (dfd >= 0) close(dfd);
    return -1;
  }

  uint8_t copy_buf[16384];
  int64_t cursor = 0;
  for (;;) {
    ssize_t r = read(sfd, copy_buf, sizeof(copy_buf));
    if (r < 0) { close(sfd); close(dfd); return -1; }
    if (r == 0) break;
    if (write_all_fd(dfd, copy_buf, (size_t)r) != 0) { close(sfd); close(dfd); return -1; }
    cursor += (int64_t)r;
  }
  close(sfd);

  size_t man_len = mbt_bytes_len(manifest_bytes);
  int64_t man_off = cursor;
  if (man_len > 0) {
    if (write_all_fd(dfd, manifest_bytes, man_len) != 0) { close(dfd); return -1; }
    cursor += (int64_t)man_len;
  }

  /* Pad `.hbc` offset to 4096-byte page boundary for zero-copy mmap alignment */
  int64_t rem = cursor % 4096;
  if (rem != 0) {
    size_t pad = (size_t)(4096 - rem);
    memset(copy_buf, 0, pad);
    if (write_all_fd(dfd, copy_buf, pad) != 0) { close(dfd); return -1; }
    cursor += (int64_t)pad;
  }

  size_t hbc_len = mbt_bytes_len(hbc_bytes);
  int64_t hbc_off = cursor;
  if (hbc_len > 0) {
    if (write_all_fd(dfd, hbc_bytes, hbc_len) != 0) { close(dfd); return -1; }
    cursor += (int64_t)hbc_len;
  }

  /* 48-byte `HOLTHBC1` footer */
  uint8_t footer[48];
  memcpy(footer, "HOLTHBC1", 8);
  write_u64_le(footer + 8, 1ULL);
  write_u64_le(footer + 16, (uint64_t)man_off);
  write_u64_le(footer + 24, (uint64_t)man_len);
  write_u64_le(footer + 32, (uint64_t)hbc_off);
  write_u64_le(footer + 40, (uint64_t)hbc_len);
  if (write_all_fd(dfd, footer, sizeof(footer)) != 0) { close(dfd); return -1; }
  close(dfd);

  offsets_out[0] = man_off;
  offsets_out[1] = (int64_t)man_len;
  offsets_out[2] = hbc_off;
  offsets_out[3] = (int64_t)hbc_len;
  return 0;
}
