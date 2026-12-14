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
#ifdef _MSC_VER
#include <intrin.h>
#endif
#define HERMES_TLS __declspec(thread)
#if defined(_MSC_VER) && (defined(_M_X64) || defined(__x86_64__))
/* AVX usable: CPUID.1:ECX.AVX set and the OS saves YMM state. MSVC and
 * clang-cl use this instead of `__builtin_cpu_supports`, whose `__cpu_model`
 * lives in compiler-rt builtins that the MSVC link line does not carry. */
static int mbt_hermes_cpu_has_avx(void) {
  int regs[4];
  __cpuid(regs, 1);
  if ((((unsigned)regs[2]) & (1u << 28)) == 0) {
    return 0;
  }
  return (GetEnabledXStateFeatures() & XSTATE_MASK_AVX) != 0;
}
#endif
#else
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdatomic.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#ifdef __APPLE__
#include <mach-o/dyld.h>
#elif defined(__linux__) && !defined(__ANDROID__) && defined(__GLIBC__) && \
    (__GLIBC__ > 2 || (__GLIBC__ == 2 && __GLIBC_MINOR__ >= 25))
#include <sys/random.h>
#define HERMES_HAVE_GETRANDOM 1
#endif
#define HERMES_TLS _Thread_local
#endif

#if !defined(_WIN32) && (defined(__GNUC__) || defined(__clang__))
#pragma GCC visibility push(hidden)
#endif

/* --- Portable Atomics & Scoped MoonBit GIL ------------------------------- */
#if defined(__GNUC__) || defined(__clang__)
#define HERMES_UNLIKELY(x) __builtin_expect(!!(x), 0)
#else
#define HERMES_UNLIKELY(x) (x)
#endif

typedef struct {
  int32_t depth;
  int32_t base;
  int32_t foreign;
  int32_t is_home;
  int32_t cb_depth;
  int32_t in_finalizer;
  int32_t in_safepoint_drain;
  int32_t frame_depth;
  int32_t frame_acquired;
  int32_t in_wake_flush;
} HermesGilTls;
static HERMES_TLS HermesGilTls g_gil_tls = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
#define g_gil_depth (g_gil_tls.depth)
#define g_gil_base (g_gil_tls.base)
#define g_gil_foreign (g_gil_tls.foreign)
#define g_is_home_tls (g_gil_tls.is_home)
#define g_cb_depth (g_gil_tls.cb_depth)
#define g_in_mbt_finalizer (g_gil_tls.in_finalizer)
#define g_in_safepoint_drain (g_gil_tls.in_safepoint_drain)
static HERMES_TLS int32_t g_tls_aux_status = 0;
static HERMES_TLS uint64_t g_tls_raw_ptr = 0;
static HERMES_TLS uint64_t g_tls_u64_slots[8] = {0};
static HERMES_TLS int64_t g_tls_i64_slots[4] = {0};

/* Owner(home)-thread deferred work: either a MoonBit decref (`mbt_obj`) or a
 * MoonBit drop callback (`drop_cb(cb_id)`, e.g. foreign HBC / byte buffer
 * releases finalized off the home thread or inside a MoonBit finalizer). */
typedef struct DeferredDecrefNode {
  void *mbt_obj;
  void (*drop_cb)(int32_t cb_id);
  int32_t cb_id;
  struct DeferredDecrefNode *next;
} DeferredDecrefNode;

#ifdef _WIN32
static INIT_ONCE g_gil_once = INIT_ONCE_STATIC_INIT;
static CRITICAL_SECTION g_gil_cs;
static CRITICAL_SECTION g_safepoint_cs;
static DWORD g_home_tid = 0;
static volatile LONG64 g_gil_sources = 0;
static volatile LONG64 g_safepoint_queued = 0;

static BOOL CALLBACK init_gil_win32(PINIT_ONCE once, PVOID param, PVOID *ctx) {
  (void)once;
  (void)param;
  (void)ctx;
  InitializeCriticalSection(&g_gil_cs);
  InitializeCriticalSection(&g_safepoint_cs);
  g_home_tid = GetCurrentThreadId();
  return TRUE;
}

static inline void ensure_home_init(void) {
  InitOnceExecuteOnce(&g_gil_once, init_gil_win32, NULL, NULL);
}

static inline void safepoint_lock(void) {
  ensure_home_init();
  EnterCriticalSection(&g_safepoint_cs);
}

static inline void safepoint_unlock(void) {
  LeaveCriticalSection(&g_safepoint_cs);
}

static inline int64_t safepoint_queued_load(void) {
  return InterlockedCompareExchange64(&g_safepoint_queued, 0, 0);
}
static inline void safepoint_queued_add(int64_t delta) {
  InterlockedExchangeAdd64(&g_safepoint_queued, (LONG64)delta);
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
static inline int has_deferred_decrefs(void) {
  return InterlockedCompareExchangePointer(
             (PVOID volatile *)&g_deferred_decref_head, NULL, NULL) != NULL;
}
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

static volatile LONG g_gil_waiters = 0;
static volatile LONG64 g_gil_stat_locks = 0;
static volatile LONG64 g_gil_stat_unlocks = 0;
static volatile LONG64 g_gil_stat_releases = 0;
static volatile LONG64 g_gil_stat_leaf_releases = 0;
static volatile LONG64 g_gil_stat_contentions = 0;

static inline void gil_stat_inc_locks(void) { InterlockedIncrement64(&g_gil_stat_locks); }
static inline void gil_stat_inc_unlocks(void) { InterlockedIncrement64(&g_gil_stat_unlocks); }
static inline void gil_stat_inc_releases(void) { InterlockedIncrement64(&g_gil_stat_releases); }
static inline void gil_stat_inc_leaf_releases(void) { InterlockedIncrement64(&g_gil_stat_leaf_releases); }
static inline void gil_stat_inc_contentions(void) { InterlockedIncrement64(&g_gil_stat_contentions); }

static inline int64_t gil_stat_load(volatile LONG64 *p) { return (int64_t)InterlockedCompareExchange64(p, 0, 0); }
static inline void gil_stat_zero(volatile LONG64 *p) { InterlockedExchange64(p, 0); }

static inline void gil_raw_lock(void) {
  ensure_home_init();
  gil_stat_inc_locks();
  if (!TryEnterCriticalSection(&g_gil_cs)) {
    gil_stat_inc_contentions();
    InterlockedIncrement(&g_gil_waiters);
    EnterCriticalSection(&g_gil_cs);
    InterlockedDecrement(&g_gil_waiters);
  }
}

static inline int32_t gil_waiters_load(void) {
  return (int32_t)InterlockedCompareExchange(&g_gil_waiters, 0, 0);
}

static inline void gil_raw_unlock(void) {
  gil_stat_inc_unlocks();
  LeaveCriticalSection(&g_gil_cs);
}

static volatile LONG g_wake_pending = 0;
static inline void wake_pending_set(void) {
  InterlockedExchange(&g_wake_pending, 1);
}
static inline int32_t wake_pending_take(void) {
  return (int32_t)InterlockedExchange(&g_wake_pending, 0);
}
static inline int32_t wake_pending_load(void) {
  return (int32_t)InterlockedCompareExchange(&g_wake_pending, 0, 0);
}
static inline void wake_seq_cst_fence(void) {
  MemoryBarrier();
}
static inline int gil_try_raw_lock(void) {
  ensure_home_init();
  if (TryEnterCriticalSection(&g_gil_cs)) {
    gil_stat_inc_locks();
    return 1;
  }
  return 0;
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
static pthread_mutex_t g_safepoint_mu = PTHREAD_MUTEX_INITIALIZER;
static pthread_t g_home_thread;
static pthread_once_t g_home_once = PTHREAD_ONCE_INIT;
static _Atomic int64_t g_gil_sources = 0;
static _Atomic int64_t g_safepoint_queued = 0;

static void init_home_thread(void) { g_home_thread = pthread_self(); }

static inline void ensure_home_init(void) {
  pthread_once(&g_home_once, init_home_thread);
}

static inline void safepoint_lock(void) { pthread_mutex_lock(&g_safepoint_mu); }
static inline void safepoint_unlock(void) { pthread_mutex_unlock(&g_safepoint_mu); }
static inline int64_t safepoint_queued_load(void) {
  return atomic_load_explicit(&g_safepoint_queued, memory_order_acquire);
}
static inline void safepoint_queued_add(int64_t delta) {
  atomic_fetch_add_explicit(&g_safepoint_queued, delta, memory_order_acq_rel);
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
static inline int has_deferred_decrefs(void) {
  return atomic_load_explicit(&g_deferred_decref_head, memory_order_acquire) != NULL;
}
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

static _Atomic int32_t g_gil_waiters = 0;
static _Atomic int64_t g_gil_stat_locks = 0;
static _Atomic int64_t g_gil_stat_unlocks = 0;
static _Atomic int64_t g_gil_stat_releases = 0;
static _Atomic int64_t g_gil_stat_leaf_releases = 0;
static _Atomic int64_t g_gil_stat_contentions = 0;

static inline void gil_stat_inc_locks(void) {
  atomic_fetch_add_explicit(&g_gil_stat_locks, 1, memory_order_relaxed);
}
static inline void gil_stat_inc_unlocks(void) {
  atomic_fetch_add_explicit(&g_gil_stat_unlocks, 1, memory_order_relaxed);
}
static inline void gil_stat_inc_releases(void) {
  atomic_fetch_add_explicit(&g_gil_stat_releases, 1, memory_order_relaxed);
}
static inline void gil_stat_inc_leaf_releases(void) {
  atomic_fetch_add_explicit(&g_gil_stat_leaf_releases, 1, memory_order_relaxed);
}
static inline void gil_stat_inc_contentions(void) {
  atomic_fetch_add_explicit(&g_gil_stat_contentions, 1, memory_order_relaxed);
}
static inline int64_t gil_stat_load(_Atomic int64_t *p) {
  return atomic_load_explicit(p, memory_order_relaxed);
}
static inline void gil_stat_zero(_Atomic int64_t *p) {
  atomic_store_explicit(p, 0, memory_order_relaxed);
}

static inline void gil_raw_lock(void) {
  gil_stat_inc_locks();
  if (__builtin_expect(pthread_mutex_trylock(&g_gil) != 0, 0)) {
    gil_stat_inc_contentions();
    atomic_fetch_add_explicit(&g_gil_waiters, 1, memory_order_relaxed);
    pthread_mutex_lock(&g_gil);
    atomic_fetch_sub_explicit(&g_gil_waiters, 1, memory_order_relaxed);
  }
}

static inline int32_t gil_waiters_load(void) {
  return atomic_load_explicit(&g_gil_waiters, memory_order_relaxed);
}
static inline void gil_raw_unlock(void) {
  gil_stat_inc_unlocks();
  pthread_mutex_unlock(&g_gil);
}

static _Atomic int32_t g_wake_pending = 0;
static inline void wake_pending_set(void) {
  atomic_store_explicit(&g_wake_pending, 1, memory_order_seq_cst);
}
static inline int32_t wake_pending_take(void) {
  return atomic_exchange_explicit(&g_wake_pending, 0, memory_order_seq_cst);
}
static inline int32_t wake_pending_load(void) {
  return atomic_load_explicit(&g_wake_pending, memory_order_seq_cst);
}
static inline void wake_seq_cst_fence(void) {
  atomic_thread_fence(memory_order_seq_cst);
}
static inline int gil_try_raw_lock(void) {
  if (pthread_mutex_trylock(&g_gil) == 0) {
    gil_stat_inc_locks();
    return 1;
  }
  return 0;
}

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

static inline void run_deferred_node(DeferredDecrefNode *n) {
  if (n->drop_cb) {
    void (*cb)(int32_t) = n->drop_cb;
    n->drop_cb = NULL;
    cb(n->cb_id);
  } else if (n->mbt_obj) {
    moonbit_decref(n->mbt_obj);
  }
}

static inline int safepoint_has_pending(void) {
  return safepoint_queued_load() > 0 || (is_home_thread() && has_deferred_decrefs());
}

static void drain_deferred_safepoint_unlocked(void);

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

static int32_t gil_release_nodrain(void) {
  HermesGilTls *t = &g_gil_tls;
  if (HERMES_UNLIKELY(t->in_finalizer > 0)) {
    abort();
  }
  int32_t tok = 0;
  if (t->depth > 0 || t->base != 0) {
    tok = (t->depth << 1) | (t->base ? 1 : 0);
    t->depth = 0;
    t->base = 0;
    gil_stat_inc_releases();
    gil_raw_unlock();
  }
  return tok;
}

static int32_t gil_release(void) {
  HermesGilTls *t = &g_gil_tls;
  if (HERMES_UNLIKELY(t->in_finalizer > 0)) {
    abort();
  }
  int32_t tok = 0;
  if (t->depth > 0 || t->base != 0) {
    tok = (t->depth << 1) | (t->base ? 1 : 0);
    t->depth = 0;
    t->base = 0;
    gil_stat_inc_releases();
    gil_raw_unlock();
  }
  drain_deferred_safepoint_unlocked();
  return tok;
}

static int32_t gil_leaf_release(void) {
  HermesGilTls *t = &g_gil_tls;
  if (HERMES_UNLIKELY(t->in_finalizer > 0)) {
    abort();
  }
  if (t->depth <= 0 && t->base == 0) {
    drain_deferred_safepoint_unlocked();
    return 0;
  }
  int need_drain =
      (safepoint_has_pending() && t->cb_depth == 0 && t->in_safepoint_drain == 0);
  if (gil_waiters_load() == 0 && !need_drain) {
    return 0;
  }
  int32_t tok = (t->depth << 1) | (t->base ? 1 : 0);
  t->depth = 0;
  t->base = 0;
  gil_stat_inc_leaf_releases();
  gil_raw_unlock();
  drain_deferred_safepoint_unlocked();
  return tok;
}

static void gil_restore(int32_t tok) {
  if (tok <= 0) return;
  HermesGilTls *t = &g_gil_tls;
  if (t->depth <= 0 && t->base == 0) {
    gil_raw_lock();
  }
  t->depth = tok >> 1;
  if (tok & 1) t->base = 1;
  gil_maybe_drop();
}

static int32_t gil_enter(void) {
  HermesGilTls *t = &g_gil_tls;
  if (GIL_HELD()) {
    t->depth += 1;
    t->cb_depth += 1;
    return 0;
  }
  if (sources_load() <= 0 && is_home_thread()) {
    t->cb_depth += 1;
    return 2;
  }
  gil_raw_lock();
  if (!is_home_thread()) t->foreign = 1;
  t->depth = 1;
  t->cb_depth += 1;
  return 1;
}

static inline void gil_depth_dec(HermesGilTls *t) {
  if (t->depth > 0) {
    t->depth -= 1;
  }
  if (!GIL_HELD()) {
    gil_raw_unlock();
  }
}

static void gil_flush_pending_wakes_unlocked(void);

static int32_t gil_try_enter(void) {
  HermesGilTls *t = &g_gil_tls;
  if (GIL_HELD()) {
    t->depth += 1;
    t->cb_depth += 1;
    return 0;
  }
  if (!gil_try_raw_lock()) {
    return -1;
  }
  if (!is_home_thread()) t->foreign = 1;
  t->depth = 1;
  t->cb_depth += 1;
  return 1;
}

static void gil_exit(int32_t acq) {
  HermesGilTls *t = &g_gil_tls;
  if (t->cb_depth > 0) {
    t->cb_depth -= 1;
  }
  if (acq == 2) {
    if (t->cb_depth == 0 && !GIL_HELD()) {
      drain_deferred_safepoint_unlocked();
    }
    return;
  }
  if (acq == 0) {
    gil_depth_dec(t);
    if (t->cb_depth == 0 && !GIL_HELD()) {
      drain_deferred_safepoint_unlocked();
    }
    return;
  }
  t->depth = 0;
  int was_foreign = t->foreign;
  if (!t->base) {
    t->foreign = 0;
    gil_raw_unlock();
    if (t->cb_depth == 0) {
      drain_deferred_safepoint_unlocked();
      if (was_foreign && !t->in_wake_flush) {
        gil_flush_pending_wakes_unlocked();
      }
    }
  }
}

#define HERMES_WITH_GIL_RELEASE(body)       \
  do {                                      \
    int32_t _h_gil_tok = gil_release();     \
    body                                    \
    if (!GIL_HELD()) {                      \
      drain_deferred_safepoint_unlocked();  \
    }                                       \
    gil_restore(_h_gil_tok);                \
  } while (0)

#define HERMES_WITH_GIL_LEAF_RELEASE(body)  \
  do {                                      \
    int32_t _h_gil_tok = gil_leaf_release();\
    body                                    \
    if (!GIL_HELD()) {                      \
      drain_deferred_safepoint_unlocked();  \
    }                                       \
    gil_restore(_h_gil_tok);                \
  } while (0)

/*
 * P0-3 Step 3 gate: `hk_call` / `hk_drain_microtasks` / `hk_drain_platform_tasks`
 * can only use conditional LEAF release when the linked `hermes-kit` exports
 * `hk_set_blocking_hooks` (releasing the GIL around kit-internal blocking waits
 * and triggering CDP interrupts before host wakeup). Against older prebuilt kits
 * without `MBT_HERMES_KIT_HAS_BLOCKING_HOOKS`, this safely falls back to full
 * `HERMES_WITH_GIL_RELEASE`.
 */
#if defined(MBT_HERMES_KIT_HAS_BLOCKING_HOOKS)
#define HERMES_WITH_GIL_CALL_RELEASE(body) HERMES_WITH_GIL_LEAF_RELEASE(body)
#else
#define HERMES_WITH_GIL_CALL_RELEASE(body) HERMES_WITH_GIL_RELEASE(body)
#endif

#define HERMES_WITH_GIL_HOLD(body)          \
  do {                                      \
    int32_t _h_gil_acq = gil_enter();       \
    body                                    \
    gil_exit(_h_gil_acq);                   \
  } while (0)

/* --- Managed External Object Shells -------------------------------------- */
typedef void (*mbt_drop_cb_fn)(int32_t cb_id);
typedef int32_t (*mbt_lazy_init_fn)(int32_t cb_id, uint64_t shell_addr, uint64_t ctx_addr);

typedef struct LazyPropSlot {
  int32_t cb_id;
  uint64_t weak_shell_addr;
  mbt_lazy_init_fn init_invoke;
  mbt_drop_cb_fn drop_cb;
  napi_ref target_ref;
  uint16_t *name_u16;
  size_t name_len;
  int32_t enumerable;
  int32_t initializing;
  int32_t materialized;
  int32_t overwritten_during_init;
  int32_t disposed;
  struct LazyPropSlot *next;
} LazyPropSlot;

typedef struct OrphanedCdpNode {
  hk_cdp_session *cdp;
  struct OrphanedCdpNode *next;
} OrphanedCdpNode;

typedef struct AbortTimeoutNode {
  struct RuntimeShell *shell;
  napi_ref sig_ref;
  int32_t strong;
  int64_t timer_id;
  int32_t cleared;
  int32_t sig_dead;
  int32_t cb_dead;
  int32_t in_list;
  struct AbortTimeoutNode *next;
} AbortTimeoutNode;

struct DeferredRuntimeCloseNode;

typedef struct RuntimeShell {
  hk_runtime *rt;
  int32_t active_calls;
  int32_t close_requested;
  int32_t closing_in_progress;
  int32_t foreign_owner;
  int32_t last_status;
  int32_t close_hook_id;
  mbt_drop_cb_fn close_hook_invoke;
  mbt_drop_cb_fn close_hook_drop;
  LazyPropSlot *lazy_slots;
#ifdef _WIN32
  OrphanedCdpNode *volatile orphaned_cdp_head;
#else
  _Atomic(OrphanedCdpNode *) orphaned_cdp_head;
#endif
  AbortTimeoutNode *abort_timeouts;
  struct DeferredRuntimeCloseNode *deferred_close_node;
  uint16_t *last_err_u16;
  size_t last_err_u16_len;
  int32_t last_err_code;
} RuntimeShell;

static inline void shell_clear_error(RuntimeShell *s) {
  if (!s) return;
  if (s->last_err_u16) {
    free(s->last_err_u16);
    s->last_err_u16 = NULL;
  }
  s->last_err_u16_len = 0;
  s->last_err_code = HK_OK;
}

static inline void set_shell_status(RuntimeShell *s, int32_t st) {
  if (s) {
    s->last_status = st;
    if (st == HK_OK) {
      shell_clear_error(s);
    }
  }
}

static inline void push_orphaned_cdp(RuntimeShell *rs, hk_cdp_session *c) {
  if (!rs || !c) return;
  OrphanedCdpNode *n = (OrphanedCdpNode *)malloc(sizeof(OrphanedCdpNode));
  if (!n) return;
  n->cdp = c;
#ifdef _WIN32
  for (;;) {
    OrphanedCdpNode *old = rs->orphaned_cdp_head;
    n->next = old;
    if (InterlockedCompareExchangePointer(
            (PVOID volatile *)&rs->orphaned_cdp_head, n, old) == old) {
      break;
    }
  }
#else
  OrphanedCdpNode *old = atomic_load_explicit(&rs->orphaned_cdp_head, memory_order_relaxed);
  do {
    n->next = old;
  } while (!atomic_compare_exchange_weak_explicit(
      &rs->orphaned_cdp_head, &old, n, memory_order_release, memory_order_relaxed));
#endif
}

static inline OrphanedCdpNode *pop_all_orphaned_cdps(RuntimeShell *rs) {
  if (!rs) return NULL;
#ifdef _WIN32
  if (rs->orphaned_cdp_head == NULL) return NULL;
  return (OrphanedCdpNode *)InterlockedExchangePointer(
      (PVOID volatile *)&rs->orphaned_cdp_head, NULL);
#else
  if (atomic_load_explicit(&rs->orphaned_cdp_head, memory_order_relaxed) == NULL) {
    return NULL;
  }
  return atomic_exchange_explicit(&rs->orphaned_cdp_head, NULL, memory_order_acquire);
#endif
}

static void drain_orphaned_cdps_on_owner(RuntimeShell *rs) {
  OrphanedCdpNode *cur = pop_all_orphaned_cdps(rs);
  while (cur) {
    OrphanedCdpNode *nxt = cur->next;
    if (cur->cdp) {
      HERMES_WITH_GIL_RELEASE({
        hk_cdp_session_close(cur->cdp);
      });
    }
    free(cur);
    cur = nxt;
  }
}

static void close_or_stash_cdp(hk_cdp_session *c, RuntimeShell *rs) {
  if (!c) return;
  int can_close = (!rs || (!rs->rt && !rs->closing_in_progress) ||
                   (rs->rt && hk_runtime_check_owner(rs->rt) == HK_OK))
      ? 1
      : 0;
  if (can_close) {
    HERMES_WITH_GIL_RELEASE({
      hk_cdp_session_close(c);
    });
  } else {
    push_orphaned_cdp(rs, c);
  }
}

static void cleanup_detached_abort_timeouts(AbortTimeoutNode *cur, napi_env env);
static void runtime_cleanup_abort_timeouts(RuntimeShell *s, int env_alive);
static void runtime_reap_dead_abort_timeouts(RuntimeShell *s);

static inline void drain_deferred_mbt_decrefs_locked(void) {
  for (;;) {
    DeferredDecrefNode *cur = pop_all_deferred_decrefs();
    if (!cur) break;
    while (cur) {
      DeferredDecrefNode *nxt = cur->next;
      run_deferred_node(cur);
      free(cur);
      cur = nxt;
    }
  }
}

static inline void enqueue_deferred_mbt_decref(void *mbt_obj) {
  if (!mbt_obj) return;
  DeferredDecrefNode *n = (DeferredDecrefNode *)malloc(sizeof(DeferredDecrefNode));
  if (!n) return;
  n->mbt_obj = mbt_obj;
  n->drop_cb = NULL;
  n->cb_id = -1;
  n->next = NULL;
  push_deferred_decref(n);
}

static inline void enqueue_deferred_drop_cb(void (*drop_cb)(int32_t), int32_t cb_id) {
  if (!drop_cb) return;
  DeferredDecrefNode *n = (DeferredDecrefNode *)malloc(sizeof(DeferredDecrefNode));
  if (!n) return;
  n->mbt_obj = NULL;
  n->drop_cb = drop_cb;
  n->cb_id = cb_id;
  n->next = NULL;
  push_deferred_decref(n);
}

static inline void defer_or_run_mbt_decref(void *mbt_obj) {
  if (!mbt_obj) return;
  if (is_home_thread() && g_in_mbt_finalizer == 0) {
    HERMES_WITH_GIL_HOLD({
      moonbit_decref(mbt_obj);
      drain_deferred_mbt_decrefs_locked();
    });
    return;
  }
  enqueue_deferred_mbt_decref(mbt_obj);
}

/* Owner-thread safe boundary: run deferred MoonBit decrefs / drop callbacks
 * (e.g. foreign HBC / byte buffer releases queued from a GC/background thread
 * or a MoonBit finalizer) without elevating `g_gil_sources`. */
static inline void drain_deferred_at_owner_boundary(void) {
  if (HERMES_UNLIKELY(has_deferred_decrefs()) && g_in_mbt_finalizer == 0 &&
      g_gil_tls.in_safepoint_drain == 0 && is_home_thread()) {
    HERMES_WITH_GIL_HOLD({
      drain_deferred_mbt_decrefs_locked();
    });
  }
}

typedef struct DeferredRuntimeCloseNode {
  hk_runtime *rt;
  OrphanedCdpNode *orphaned_cdps;
  LazyPropSlot *lazy_slots;
  AbortTimeoutNode *abort_timeouts;
  int32_t close_hook_id;
  mbt_drop_cb_fn close_hook_drop;
  int32_t foreign_owner;
  struct DeferredRuntimeCloseNode *next;
} DeferredRuntimeCloseNode;

static OrphanedCdpNode *g_deferred_cdp_head = NULL;
static DeferredRuntimeCloseNode *g_deferred_rt_head = NULL;

static void enqueue_deferred_cdp_close(hk_cdp_session *c) {
  if (!c) return;
  OrphanedCdpNode *n = (OrphanedCdpNode *)malloc(sizeof(OrphanedCdpNode));
  if (!n) return;
  n->cdp = c;
  safepoint_lock();
  n->next = g_deferred_cdp_head;
  g_deferred_cdp_head = n;
  safepoint_queued_add(1);
  safepoint_unlock();
}

static void enqueue_deferred_cdp_list(OrphanedCdpNode *head) {
  if (!head) return;
  OrphanedCdpNode *tail = head;
  int64_t count = 1;
  while (tail->next) {
    tail = tail->next;
    count += 1;
  }
  safepoint_lock();
  tail->next = g_deferred_cdp_head;
  g_deferred_cdp_head = head;
  safepoint_queued_add(count);
  safepoint_unlock();
}

static void enqueue_deferred_runtime_close(DeferredRuntimeCloseNode *node) {
  if (!node) return;
  safepoint_lock();
  node->next = g_deferred_rt_head;
  g_deferred_rt_head = node;
  safepoint_queued_add(1);
  safepoint_unlock();
}

static void drain_deferred_safepoint_unlocked(void) {
  HermesGilTls *t = &g_gil_tls;
  if (HERMES_UNLIKELY(t->in_finalizer > 0 || t->in_safepoint_drain > 0 ||
                      t->cb_depth > 0 || GIL_HELD())) {
    return;
  }
  if (!safepoint_has_pending()) {
    return;
  }
  t->in_safepoint_drain = 1;
  int32_t saved_aux = g_tls_aux_status;
  uint64_t saved_raw = g_tls_raw_ptr;
  uint64_t saved_u64[8];
  int64_t saved_i64[4];
  memcpy(saved_u64, g_tls_u64_slots, sizeof(saved_u64));
  memcpy(saved_i64, g_tls_i64_slots, sizeof(saved_i64));
  int on_home = is_home_thread();

  for (;;) {
    int did_work = 0;

    if (on_home) {
      DeferredDecrefNode *decrefs = pop_all_deferred_decrefs();
      if (decrefs != NULL) {
        did_work = 1;
        HERMES_WITH_GIL_HOLD({
          while (decrefs) {
            DeferredDecrefNode *nxt = decrefs->next;
            run_deferred_node(decrefs);
            free(decrefs);
            decrefs = nxt;
          }
        });
      }
    }

    OrphanedCdpNode *cdps = NULL;
    DeferredRuntimeCloseNode *rts = NULL;
    int64_t popped = 0;
    if (safepoint_queued_load() > 0) {
      int has_gil_src = (sources_load() > 0) ? 1 : 0;
      safepoint_lock();
      if (on_home || has_gil_src) {
        cdps = g_deferred_cdp_head;
        g_deferred_cdp_head = NULL;
        for (OrphanedCdpNode *c = cdps; c != NULL; c = c->next) {
          popped += 1;
        }
      }
      DeferredRuntimeCloseNode **pp = &g_deferred_rt_head;
      DeferredRuntimeCloseNode *rt_tail = NULL;
      while (*pp) {
        DeferredRuntimeCloseNode *cur = *pp;
        int can_pop_rt = cur->rt
            ? (hk_runtime_check_owner(cur->rt) == HK_OK)
            : (cur->foreign_owner ? has_gil_src : on_home);
        if (can_pop_rt) {
          *pp = cur->next;
          cur->next = NULL;
          if (rt_tail) {
            rt_tail->next = cur;
          } else {
            rts = cur;
          }
          rt_tail = cur;
          popped += 1;
        } else {
          pp = &cur->next;
        }
      }
      if (popped > 0) {
        safepoint_queued_add(-popped);
      }
      safepoint_unlock();
    }

    if (cdps != NULL) {
      did_work = 1;
      while (cdps) {
        OrphanedCdpNode *nxt = cdps->next;
        if (cdps->cdp) {
          hk_cdp_session_close(cdps->cdp);
        }
        free(cdps);
        cdps = nxt;
      }
    }

    if (rts != NULL) {
      did_work = 1;
      while (rts) {
        DeferredRuntimeCloseNode *nxt = rts->next;
        OrphanedCdpNode *oc = rts->orphaned_cdps;
        rts->orphaned_cdps = NULL;
        while (oc) {
          OrphanedCdpNode *onxt = oc->next;
          if (oc->cdp) {
            hk_cdp_session_close(oc->cdp);
          }
          free(oc);
          oc = onxt;
        }
        if (rts->rt) {
          napi_env env = (napi_env)hk_runtime_napi_env(rts->rt);
          LazyPropSlot *ls = rts->lazy_slots;
          while (ls) {
            if (env && ls->target_ref) {
              napi_delete_reference(env, ls->target_ref);
              ls->target_ref = NULL;
            }
            ls = ls->next;
          }
          cleanup_detached_abort_timeouts(rts->abort_timeouts, env);
          rts->abort_timeouts = NULL;
          hk_runtime_close(rts->rt);
          rts->rt = NULL;
        } else if (rts->abort_timeouts) {
          cleanup_detached_abort_timeouts(rts->abort_timeouts, NULL);
          rts->abort_timeouts = NULL;
        }
        if ((rts->close_hook_id >= 0 && rts->close_hook_drop) || rts->lazy_slots) {
          HERMES_WITH_GIL_HOLD({
            if (rts->close_hook_id >= 0 && rts->close_hook_drop) {
              int32_t hid = rts->close_hook_id;
              mbt_drop_cb_fn drp = rts->close_hook_drop;
              rts->close_hook_id = -1;
              rts->close_hook_drop = NULL;
              drp(hid);
            }
            LazyPropSlot *cur = rts->lazy_slots;
            rts->lazy_slots = NULL;
            while (cur) {
              LazyPropSlot *lnxt = cur->next;
              cur->next = NULL;
              if (cur->cb_id >= 0 && cur->drop_cb) {
                int32_t cid = cur->cb_id;
                mbt_drop_cb_fn drp = cur->drop_cb;
                cur->cb_id = -1;
                cur->drop_cb = NULL;
                drp(cid);
              }
              if (cur->name_u16) {
                free(cur->name_u16);
                cur->name_u16 = NULL;
              }
              free(cur);
              cur = lnxt;
            }
          });
        }
        if (rts->foreign_owner) {
          rts->foreign_owner = 0;
          gil_source_release();
        }
        free(rts);
        rts = nxt;
      }
    }

    if (!did_work) {
      break;
    }
  }

  memcpy(g_tls_u64_slots, saved_u64, sizeof(saved_u64));
  memcpy(g_tls_i64_slots, saved_i64, sizeof(saved_i64));
  g_tls_aux_status = saved_aux;
  g_tls_raw_ptr = saved_raw;
  t->in_safepoint_drain = 0;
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
  RuntimeShell *rt_shell;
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

static void runtime_cleanup_lazy_slots(RuntimeShell *s, int env_alive) {
  if (!s) return;
  LazyPropSlot *cur = s->lazy_slots;
  s->lazy_slots = NULL;
  napi_env env = (env_alive && s->rt) ? (napi_env)hk_runtime_napi_env(s->rt) : NULL;
  while (cur) {
    LazyPropSlot *nxt = cur->next;
    cur->next = NULL;
    cur->disposed = 1;
    if (env && cur->target_ref) {
      napi_delete_reference(env, cur->target_ref);
      cur->target_ref = NULL;
    }
    if (cur->cb_id >= 0 && cur->drop_cb) {
      int32_t cid = cur->cb_id;
      mbt_drop_cb_fn drp = cur->drop_cb;
      cur->cb_id = -1;
      cur->drop_cb = NULL;
      HERMES_WITH_GIL_HOLD({
        drp(cid);
      });
    }
    if (cur->name_u16) {
      free(cur->name_u16);
      cur->name_u16 = NULL;
    }
    free(cur);
    cur = nxt;
  }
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
  runtime_cleanup_lazy_slots(s, 1);
  runtime_cleanup_abort_timeouts(s, 1);
  drain_orphaned_cdps_on_owner(s);
  shell_clear_error(s);
  hk_runtime *rt = s->rt;
  s->rt = NULL;
  s->close_requested = 1;
  s->closing_in_progress = 1;
  HERMES_WITH_GIL_RELEASE({
    hk_runtime_close(rt);
  });
  s->closing_in_progress = 0;
  drain_orphaned_cdps_on_owner(s);
  if (s->foreign_owner) {
    s->foreign_owner = 0;
    gil_source_release();
  }
  /* `hk_runtime_close` finalizes outstanding external buffers; run any
   * releases that had to be queued (e.g. close from a MoonBit finalizer). */
  drain_deferred_at_owner_boundary();
}

static void runtime_shell_finalize(void *raw) {
  RuntimeShell *s = (RuntimeShell *)raw;
  if (!s) return;
  g_in_mbt_finalizer += 1;
  shell_clear_error(s);
  OrphanedCdpNode *orphans = pop_all_orphaned_cdps(s);
  hk_runtime *rt = s->rt;
  s->rt = NULL;
  s->close_requested = 1;

  int32_t close_hook_id = s->close_hook_id;
  mbt_drop_cb_fn close_hook_drop = s->close_hook_drop;
  s->close_hook_id = -1;
  s->close_hook_invoke = NULL;
  s->close_hook_drop = NULL;

  LazyPropSlot *lazy = s->lazy_slots;
  s->lazy_slots = NULL;
  for (LazyPropSlot *ls = lazy; ls != NULL; ls = ls->next) {
    ls->disposed = 1;
    ls->weak_shell_addr = 0;
  }

  AbortTimeoutNode *aborts = s->abort_timeouts;
  s->abort_timeouts = NULL;
  for (AbortTimeoutNode *ab = aborts; ab != NULL; ab = ab->next) {
    ab->shell = NULL;
    ab->cleared = 1;
    ab->timer_id = 0;
  }

  int32_t foreign_owner = s->foreign_owner;
  s->foreign_owner = 0;

  DeferredRuntimeCloseNode *prealloc = s->deferred_close_node;
  s->deferred_close_node = NULL;

  if (!rt && !lazy && !aborts && !(close_hook_id >= 0 && close_hook_drop) && !foreign_owner) {
    if (prealloc) {
      free(prealloc);
    }
    if (orphans) {
      enqueue_deferred_cdp_list(orphans);
    }
  } else {
    DeferredRuntimeCloseNode *node = prealloc
        ? prealloc
        : (DeferredRuntimeCloseNode *)malloc(sizeof(DeferredRuntimeCloseNode));
    if (node) {
      node->rt = rt;
      node->orphaned_cdps = orphans;
      node->lazy_slots = lazy;
      node->abort_timeouts = aborts;
      node->close_hook_id = close_hook_id;
      node->close_hook_drop = close_hook_drop;
      node->foreign_owner = foreign_owner;
      node->next = NULL;
      enqueue_deferred_runtime_close(node);
    }
  }
  g_in_mbt_finalizer -= 1;
}

static void value_shell_finalize(void *raw) {
  ValueShell *s = (ValueShell *)raw;
  if (s && s->val) {
    g_in_mbt_finalizer += 1;
    hk_value *v = s->val;
    s->val = NULL;
    /* Thread-safe ticket retirement: never touches VM off-thread. */
    hk_value_retire(v);
    g_in_mbt_finalizer -= 1;
  }
}

static void hbc_shared_free_data(HbcShared *sh) {
  if (!sh->data) return;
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

static void hbc_shared_release(HbcShared *sh) {
  if (!sh) return;
  if (hbc_ref_dec_is_zero(&sh->refs)) {
    if (sh->pinned_mbt) {
      defer_or_run_mbt_decref(sh->pinned_mbt);
    } else {
      hbc_shared_free_data(sh);
    }
    free(sh);
  }
}

static void hbc_shared_release_finalizer(HbcShared *sh) {
  if (!sh) return;
  if (hbc_ref_dec_is_zero(&sh->refs)) {
    if (sh->pinned_mbt) {
      enqueue_deferred_mbt_decref(sh->pinned_mbt);
    } else {
      hbc_shared_free_data(sh);
    }
    free(sh);
  }
}

static void hbc_shell_finalize(void *raw) {
  HbcShell *s = (HbcShell *)raw;
  if (s && s->shared) {
    g_in_mbt_finalizer += 1;
    HbcShared *sh = s->shared;
    s->shared = NULL;
    hbc_shared_release_finalizer(sh);
    g_in_mbt_finalizer -= 1;
  }
}

static void cdp_shell_finalize(void *raw) {
  CdpShell *s = (CdpShell *)raw;
  if (s) {
    g_in_mbt_finalizer += 1;
    hk_cdp_session *c = s->cdp;
    RuntimeShell *rs = s->rt_shell;
    s->cdp = NULL;
    s->rt_shell = NULL;
    if (c) {
      if (rs && (rs->rt != NULL || rs->closing_in_progress != 0)) {
        push_orphaned_cdp(rs, c);
      } else {
        enqueue_deferred_cdp_close(c);
      }
    }
    if (rs) {
      enqueue_deferred_mbt_decref(rs);
    }
    g_in_mbt_finalizer -= 1;
  }
}

static void cdp_state_shell_finalize(void *raw) {
  CdpStateShell *s = (CdpStateShell *)raw;
  if (s && s->state) {
    g_in_mbt_finalizer += 1;
    hk_cdp_state *st = s->state;
    s->state = NULL;
    hk_cdp_state_free(st);
    g_in_mbt_finalizer -= 1;
  }
}

static void serialized_shell_finalize(void *raw) {
  SerializedShell *s = (SerializedShell *)raw;
  if (s && s->ser) {
    g_in_mbt_finalizer += 1;
    hk_serialized *ser = s->ser;
    s->ser = NULL;
    hk_serialized_free(ser);
    g_in_mbt_finalizer -= 1;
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

static CdpShell *wrap_cdp(hk_cdp_session *c, RuntimeShell *rt_shell) {
  CdpShell *s = (CdpShell *)moonbit_make_external_object(
      cdp_shell_finalize, sizeof(CdpShell));
  s->cdp = c;
  if (c && rt_shell) {
    moonbit_incref(rt_shell);
    s->rt_shell = rt_shell;
  } else {
    s->rt_shell = NULL;
  }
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
#if defined(_MSC_VER)
  _ReadWriteBarrier();
#elif defined(_WIN32)
  __asm__ volatile("" ::: "memory");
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

static void install_missing_web_byte_primitives(RuntimeShell *s);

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
#if defined(MBT_HERMES_KIT_HAS_BLOCKING_HOOKS)
  hk_set_blocking_hooks(gil_release_nodrain, gil_restore);
#endif
  hk_config cfg;
  memset(&cfg, 0, sizeof(cfg));
  cfg.size = HK_CONFIG_MIN_SIZE;
  cfg.enable_jit = enable_jit ? 1u : 0u;
  /*
   * Upstream Static Hermes `Runtime::Runtime` (`lib/VM/Runtime.cpp:491`)
   * calls `jitContext_.setEnabled(runtimeConfig.getEnableJIT())` after
   * `runInternalJavaScript()`, overwriting `JITContext`'s constructor-time
   * `!__builtin_cpu_supports("avx")` disablement while leaving `impl_ == nullptr`.
   * Gate `enable_jit` on AVX so non-AVX x86_64 hosts (e.g. Rosetta 2
   * containers) and zeroed `__cpu_model` cross-link stubs fall back cleanly
   * to the bytecode interpreter instead of dereferencing null.
   */
#if defined(_MSC_VER) && (defined(_M_X64) || defined(__x86_64__))
  if (cfg.enable_jit && !mbt_hermes_cpu_has_avx()) {
    cfg.enable_jit = 0u;
  }
#elif defined(__x86_64__) && (defined(__GNUC__) || defined(__clang__))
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
  HERMES_WITH_GIL_RELEASE({
    (void)hk_runtime_new(&cfg, &rt);
  });
  RuntimeShell *s = (RuntimeShell *)moonbit_make_external_object(
      runtime_shell_finalize, sizeof(RuntimeShell));
  s->rt = rt;
  s->active_calls = 0;
  s->close_requested = 0;
  s->closing_in_progress = 0;
  s->last_status = 0;
  s->foreign_owner = is_home_thread() ? 0 : 1;
  if (s->foreign_owner) {
    gil_source_acquire();
  }
  s->close_hook_id = -1;
  s->close_hook_invoke = NULL;
  s->close_hook_drop = NULL;
  s->lazy_slots = NULL;
#ifdef _WIN32
  s->orphaned_cdp_head = NULL;
#else
  atomic_init(&s->orphaned_cdp_head, NULL);
#endif
  s->abort_timeouts = NULL;
  s->deferred_close_node = (DeferredRuntimeCloseNode *)calloc(1, sizeof(DeferredRuntimeCloseNode));
  s->last_err_u16 = NULL;
  s->last_err_u16_len = 0;
  s->last_err_code = HK_OK;
  if (rt) {
    install_missing_web_byte_primitives(s);
  }
  if (!s->foreign_owner) {
    drain_deferred_mbt_decrefs_locked();
  }
  return s;
}

static inline int rt_usable(RuntimeShell *s) {
  return s && s->rt && !s->close_requested && !hk_runtime_is_closed(s->rt);
}

static inline void enter_shell_call(RuntimeShell *sh) {
  if (!sh) return;
  sh->active_calls += 1;
  /* After the increment: a drop callback that calls `rt.close()` defers VM
   * destruction to the matching `leave_shell_call`. */
  drain_deferred_at_owner_boundary();
}

static inline void leave_shell_call(RuntimeShell *sh) {
  if (!sh) return;
  drain_deferred_at_owner_boundary();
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

MOONBIT_FFI_EXPORT void mbt_hermes_drain_safepoint(void) {
  HERMES_WITH_GIL_RELEASE({});
}

MOONBIT_FFI_EXPORT void mbt_hermes_runtime_close(RuntimeShell *s) {
  if (!s || !s->rt) {
    if (safepoint_has_pending() && g_cb_depth == 0 && g_in_mbt_finalizer == 0) {
      HERMES_WITH_GIL_RELEASE({});
    }
    return;
  }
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

MOONBIT_FFI_EXPORT int32_t mbt_hermes_last_status(RuntimeShell *s) {
  return s ? s->last_status : HK_ERR_CLOSED;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_tls_aux_status(void) {
  return g_tls_aux_status;
}

MOONBIT_FFI_EXPORT uint64_t mbt_hermes_tls_raw_ptr(void) {
  return g_tls_raw_ptr;
}

MOONBIT_FFI_EXPORT uint64_t mbt_hermes_tls_u64_at(int32_t idx) {
  return (idx >= 0 && idx < 8) ? g_tls_u64_slots[idx] : 0;
}

MOONBIT_FFI_EXPORT int64_t mbt_hermes_tls_i64_at(int32_t idx) {
  return (idx >= 0 && idx < 4) ? g_tls_i64_slots[idx] : 0;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_last_error_code(RuntimeShell *s) {
  if (!s || !s->rt) return HK_ERR_CLOSED;
  int32_t code = hk_last_error_code(s->rt);
  return code != HK_OK ? code : s->last_err_code;
}

MOONBIT_FFI_EXPORT moonbit_string_t mbt_hermes_last_error_string(RuntimeShell *s) {
  if (!s || !s->rt) {
    return moonbit_make_string_raw(0);
  }
  size_t len = 0;
  const uint16_t *u16 = hk_last_error_utf16(s->rt, &len);
  if ((!u16 || len == 0) && s->last_err_u16 && s->last_err_u16_len > 0) {
    u16 = s->last_err_u16;
    len = s->last_err_u16_len;
  }
  moonbit_string_t out = moonbit_make_string_raw((int32_t)len);
  if (len > 0 && u16) {
    memcpy(out, u16, len * sizeof(uint16_t));
  }
  return out;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_drain_microtasks(RuntimeShell *s, int32_t max_hint) {
  if (!rt_usable(s)) return HK_ERR_CLOSED;
  if (hk_runtime_check_owner(s->rt) == HK_OK) {
    drain_orphaned_cdps_on_owner(s);
  }
  enter_shell_call(s);
  int32_t rc = HK_OK;
  HERMES_WITH_GIL_CALL_RELEASE({
    rc = hk_drain_microtasks(s->rt, max_hint);
  });
  leave_shell_call(s);
  return rc;
}

typedef struct WakeupHookCtx {
  int32_t cb_id;
  mbt_drop_cb_fn invoke;
  mbt_drop_cb_fn drop_cb;
  struct WakeupHookCtx *next;
} WakeupHookCtx;

/* Singly-linked registry of active wakeup hooks, mutated and read strictly under `g_gil`. */
static WakeupHookCtx *g_wake_hooks = NULL;

static void invoke_wake_hooks_locked(void) {
  HermesGilTls *t = &g_gil_tls;
  if (t->in_wake_flush) return;
  t->in_wake_flush = 1;
  for (WakeupHookCtx *h = g_wake_hooks; h != NULL; h = h->next) {
    if (h->invoke) {
      h->invoke(h->cb_id);
    }
  }
  t->in_wake_flush = 0;
}

static void flush_pending_wakes_on_home(void) {
  if (!is_home_thread() || !wake_pending_load()) return;
  if (wake_pending_take()) {
    HERMES_WITH_GIL_HOLD({
      invoke_wake_hooks_locked();
    });
  }
}

static void gil_flush_pending_wakes_unlocked(void) {
  HermesGilTls *t = &g_gil_tls;
  if (t->in_wake_flush) return;
  for (;;) {
    wake_seq_cst_fence();
    if (!wake_pending_load()) return;
    int32_t acq = gil_try_enter();
    if (acq < 0) return;
    int ran = 0;
    if (wake_pending_take()) {
      invoke_wake_hooks_locked();
      ran = 1;
    }
    /* Iterative drain: keep in_wake_flush=1 across gil_exit so it never
     * recurses back into gil_flush_pending_wakes_unlocked. */
    t->in_wake_flush = 1;
    gil_exit(acq);
    t->in_wake_flush = 0;
    if (!ran) return;
  }
}

static void wakeup_trampoline(void *user_data) {
  WakeupHookCtx *ctx = (WakeupHookCtx *)user_data;
  if (!ctx || !ctx->invoke) return;
  /* Dekker symmetry: store pending flag + seq_cst fence BEFORE trylock
   * (paired with unlock + seq_cst fence + load in `mbt_hermes_gil_park` and
   * `gil_flush_pending_wakes_unlocked` on foreign-thread `gil_exit`). */
  wake_pending_set();
  wake_seq_cst_fence();
  if (is_home_thread()) {
    wake_pending_take();
    HERMES_WITH_GIL_HOLD({
      ctx->invoke(ctx->cb_id);
    });
    return;
  }
  int32_t acq = gil_try_enter();
  if (acq < 0) {
    return;
  }
  if (wake_pending_take()) {
    ctx->invoke(ctx->cb_id);
  }
  gil_exit(acq);
}

static void wakeup_finalize(void *user_data) {
  WakeupHookCtx *ctx = (WakeupHookCtx *)user_data;
  if (!ctx) return;
  HERMES_WITH_GIL_HOLD({
    WakeupHookCtx **pp = &g_wake_hooks;
    while (*pp) {
      if (*pp == ctx) {
        *pp = ctx->next;
        break;
      }
      pp = &(*pp)->next;
    }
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
  ctx->next = NULL;
  gil_source_acquire();
  HERMES_WITH_GIL_HOLD({
    ctx->next = g_wake_hooks;
    g_wake_hooks = ctx;
  });
  hk_set_wakeup_handler(s->rt, wakeup_trampoline, ctx, wakeup_finalize);
  return HK_OK;
}

/*
 * Zero-GIL raw C wakeup handler (`H1` GIL elimination path):
 * Registers a pure-C `void (*fn)(void *user_data)` directly with `hermes-kit`
 * (e.g. `CFRunLoopWakeUp` / `eventfd` / `PostMessage` / `ALooper_wake`).
 * Because the callback never touches the MoonBit heap or RC, it does NOT call
 * `gil_source_acquire()`, keeping `g_gil_sources == 0` (zero mutex overhead).
 */
MOONBIT_FFI_EXPORT int32_t mbt_hermes_set_wakeup_raw(
    RuntimeShell *s,
    uint64_t fn_ptr,
    uint64_t user_data) {
  if (!rt_usable(s)) {
    return HK_ERR_CLOSED;
  }
  hk_wakeup_fn fn = (hk_wakeup_fn)(uintptr_t)fn_ptr;
  void *ud = (void *)(uintptr_t)user_data;
  hk_set_wakeup_handler(s->rt, fn, ud, NULL);
  return HK_OK;
}

MOONBIT_FFI_EXPORT int64_t mbt_hermes_gil_sources_count(void) {
  return sources_load();
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_drain_platform_tasks(
    RuntimeShell *s,
    int32_t max_tasks) {
  if (!rt_usable(s)) {
    set_shell_status(s, HK_ERR_CLOSED);
    return 0;
  }
  if (hk_runtime_check_owner(s->rt) == HK_OK) {
    drain_orphaned_cdps_on_owner(s);
  }
  int32_t ran = 0;
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_CALL_RELEASE({
    if (s->abort_timeouts && hk_runtime_check_owner(s->rt) == HK_OK) {
      runtime_reap_dead_abort_timeouts(s);
    }
    rc = hk_drain_platform_tasks(s->rt, max_tasks, &ran);
    if (rc == HK_OK && s->abort_timeouts && rt_usable(s) &&
        hk_runtime_check_owner(s->rt) == HK_OK) {
      runtime_reap_dead_abort_timeouts(s);
    }
  });
  leave_shell_call(s);
  flush_pending_wakes_on_home();
  set_shell_status(s, rc);
  return ran;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_has_pending_async_work(RuntimeShell *s) {
  if (!rt_usable(s)) return 0;
  if (s->abort_timeouts && hk_runtime_check_owner(s->rt) == HK_OK) {
    HERMES_WITH_GIL_RELEASE({
      runtime_reap_dead_abort_timeouts(s);
    });
  }
  return hk_has_pending_async_work(s->rt);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_collect_garbage(RuntimeShell *s) {
  if (!s || !s->rt) return HK_ERR_CLOSED;
  if (hk_runtime_check_owner(s->rt) == HK_OK) {
    drain_orphaned_cdps_on_owner(s);
  }
  int32_t rc = HK_OK;
  HERMES_WITH_GIL_RELEASE({
    rc = hk_collect_garbage(s->rt);
    if (rc == HK_OK && s->abort_timeouts && rt_usable(s) &&
        hk_runtime_check_owner(s->rt) == HK_OK) {
      runtime_reap_dead_abort_timeouts(s);
    }
  });
  return rc;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_collect_garbage_cause(
    RuntimeShell *s,
    moonbit_bytes_t cause_utf8) {
  if (!s || !s->rt) return HK_ERR_CLOSED;
  if (hk_runtime_check_owner(s->rt) == HK_OK) {
    drain_orphaned_cdps_on_owner(s);
  }
  char cause_stack[128];
  char *cause = bytes_to_cstr_temp(cause_utf8, cause_stack, sizeof(cause_stack));
  int32_t rc = HK_OK;
  HERMES_WITH_GIL_RELEASE({
    rc = hk_collect_garbage_with_cause(s->rt, cause);
    if (rc == HK_OK && s->abort_timeouts && rt_usable(s) &&
        hk_runtime_check_owner(s->rt) == HK_OK) {
      runtime_reap_dead_abort_timeouts(s);
    }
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

MOONBIT_FFI_EXPORT int32_t mbt_hermes_cancel_async_timeout(RuntimeShell *s) {
  if (!s || !s->rt) {
    set_shell_status(s, HK_ERR_CLOSED);
    return 0;
  }
  int32_t cancelled = 0;
  set_shell_status(s, hk_cancel_async_timeout(s->rt, &cancelled));
  return cancelled;
}

MOONBIT_FFI_EXPORT void mbt_hermes_reset_timezone_cache(RuntimeShell *s) {
  if (s && s->rt) hk_reset_timezone_cache(s->rt);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_clear_timers(RuntimeShell *s) {
  if (!rt_usable(s)) return HK_ERR_CLOSED;
  int32_t rc = hk_clear_timers(s->rt);
  if (rc == HK_OK && s->abort_timeouts && hk_runtime_check_owner(s->rt) == HK_OK) {
    AbortTimeoutNode *cur = s->abort_timeouts;
    while (cur) {
      cur->cleared = 1;
      cur->timer_id = 0;
      cur = cur->next;
    }
    HERMES_WITH_GIL_RELEASE({
      runtime_reap_dead_abort_timeouts(s);
    });
  }
  return rc;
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
    int32_t transfer_count) {
  if (!rt_usable(s)) {
    set_shell_status(s, HK_ERR_CLOSED);
    return wrap_serialized(NULL);
  }
  if (transfer_count < 0 ||
      (transfer_count > 0 && (!transfers || transfer_count > Moonbit_array_length(transfers)))) {
    set_shell_status(s, HK_ERR_INVALID_ARG);
    return wrap_serialized(NULL);
  }
  hk_value *stack_tr[16];
  hk_value **tr_ptrs = NULL;
  if (transfer_count > 0) {
    tr_ptrs = (transfer_count <= 16)
        ? stack_tr
        : (hk_value **)malloc((size_t)transfer_count * sizeof(hk_value *));
    if (!tr_ptrs) {
      set_shell_status(s, HK_ERR_OOM);
      return wrap_serialized(NULL);
    }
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
  set_shell_status(s, rc);
  return wrap_serialized(ser);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_val_deserialize(
    RuntimeShell *s,
    SerializedShell *ser) {
  if (!rt_usable(s)) {
    set_shell_status(s, HK_ERR_CLOSED);
    return wrap_value(NULL);
  }
  if (!ser || !ser->ser) {
    set_shell_status(s, HK_ERR_INVALID_ARG);
    return wrap_value(NULL);
  }
  hk_value *out = NULL;
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_RELEASE({
    rc = hk_value_deserialize(s->rt, ser->ser, &out);
  });
  leave_shell_call(s);
  set_shell_status(s, rc);
  return wrap_value(out);
}

MOONBIT_FFI_EXPORT uint64_t mbt_hermes_live_values(RuntimeShell *s) {
  return (s && s->rt) ? (uint64_t)hk_live_value_count(s->rt) : 0;
}

MOONBIT_FFI_EXPORT HbcShell *mbt_hermes_compile_hbc(
    RuntimeShell *s,
    moonbit_bytes_t src_utf8,
    moonbit_bytes_t url_utf8,
    uint32_t flags) {
  if (!s || !s->rt) {
    set_shell_status(s, HK_ERR_CLOSED);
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
  set_shell_status(s, rc);
  if (rc != HK_OK || !hbc_ptr) {
    return wrap_hbc(NULL);
  }
  HbcShared *sh = (HbcShared *)malloc(sizeof(HbcShared));
  if (!sh) {
    hk_free_hbc(hbc_ptr);
    set_shell_status(s, HK_ERR_OOM);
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
      set_shell_status(s, HK_ERR_OOM);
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
  if (n == 0) return moonbit_make_bytes(0, 0);
  moonbit_bytes_t out = moonbit_make_bytes_raw((int32_t)n);
  memcpy(out, hbc->shared->data, n);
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
    int32_t slice_len) {
  size_t total = mbt_bytes_len(bytes);
  if (offset < 0 || slice_len < 0 || (size_t)offset > total ||
      (size_t)slice_len > total - (size_t)offset) {
    g_tls_aux_status = 0;
    const char *msg = "slice out of bounds";
    size_t ml = strlen(msg);
    moonbit_bytes_t out = moonbit_make_bytes_raw((int32_t)ml);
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
  g_tls_aux_status = ok;
  if (ok || err_len == 0) {
    return moonbit_make_bytes(0, 0);
  }
  moonbit_bytes_t out = moonbit_make_bytes_raw((int32_t)err_len);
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

MOONBIT_FFI_EXPORT int64_t mbt_hermes_hbc_epilogue_slice(
    moonbit_bytes_t bytes,
    int32_t offset,
    int32_t slice_len) {
  g_tls_aux_status = HK_OK;
  size_t total = mbt_bytes_len(bytes);
  if (offset < 0 || slice_len <= 0 || (size_t)offset > total ||
      (size_t)slice_len > total - (size_t)offset) {
    g_tls_aux_status = HK_ERR_INVALID_ARG;
    return -1LL;
  }
  const uint8_t *ep_ptr = NULL;
  size_t ep_len = 0;
  int32_t rc = hk_get_hbc_epilogue(
      (const uint8_t *)bytes + (size_t)offset, (size_t)slice_len, &ep_ptr, &ep_len);
  if (rc != HK_OK) {
    g_tls_aux_status = rc;
    return -1LL;
  }
  if (ep_ptr && ep_len > 0) {
    int32_t ep_off = (int32_t)(ep_ptr - (const uint8_t *)bytes);
    return (((int64_t)(uint32_t)ep_off) << 32) | (int64_t)(uint32_t)(int32_t)ep_len;
  }
  return 0LL;
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_eval_utf8(
    RuntimeShell *s,
    moonbit_bytes_t src_utf8,
    moonbit_bytes_t url_utf8,
    uint32_t flags) {
  if (!rt_usable(s)) {
    set_shell_status(s, HK_ERR_CLOSED);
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
  set_shell_status(s, rc);
  return wrap_value(val);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_eval_utf8_slice(
    RuntimeShell *s,
    moonbit_bytes_t bytes,
    int32_t offset,
    int32_t slice_len,
    moonbit_bytes_t url_utf8,
    uint32_t flags) {
  if (!rt_usable(s)) {
    set_shell_status(s, HK_ERR_CLOSED);
    return wrap_value(NULL);
  }
  size_t total = mbt_bytes_len(bytes);
  if (offset < 0 || slice_len < 0 || (size_t)offset > total ||
      (size_t)slice_len > total - (size_t)offset) {
    set_shell_status(s, HK_ERR_INVALID_ARG);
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
  set_shell_status(s, rc);
  return wrap_value(val);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_compile_module_func_slice(
    RuntimeShell *s,
    moonbit_bytes_t bytes,
    int32_t offset,
    int32_t slice_len,
    moonbit_bytes_t url_utf8,
    uint32_t flags) {
  if (!rt_usable(s)) {
    set_shell_status(s, HK_ERR_CLOSED);
    return wrap_value(NULL);
  }
  size_t total = mbt_bytes_len(bytes);
  if (offset < 0 || slice_len < 0 || (size_t)offset > total ||
      (size_t)slice_len > total - (size_t)offset) {
    set_shell_status(s, HK_ERR_INVALID_ARG);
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
    set_shell_status(s, HK_ERR_OOM);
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
  set_shell_status(s, rc);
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
    moonbit_bytes_t url_utf8) {
  if (!rt_usable(s)) {
    set_shell_status(s, HK_ERR_CLOSED);
    return wrap_value(NULL);
  }
  size_t src_total = mbt_bytes_len(src_bytes);
  size_t map_total = mbt_bytes_len(map_bytes);
  if (src_off < 0 || src_len < 0 || (size_t)src_off > src_total ||
      (size_t)src_len > src_total - (size_t)src_off || map_off < 0 || map_len < 0 ||
      (size_t)map_off > map_total || (size_t)map_len > map_total - (size_t)map_off) {
    set_shell_status(s, HK_ERR_INVALID_ARG);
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
  set_shell_status(s, rc);
  return wrap_value(val);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_eval_hbc(
    RuntimeShell *s,
    HbcShell *hbc,
    moonbit_bytes_t url_utf8,
    int32_t persistent) {
  if (!rt_usable(s)) {
    set_shell_status(s, HK_ERR_CLOSED);
    return wrap_value(NULL);
  }
  if (!hbc || !hbc->shared || !hbc->shared->data || hbc->shared->len == 0) {
    set_shell_status(s, HK_ERR_BYTECODE);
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
  set_shell_status(s, rc);
  return wrap_value(val);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_eval_hbc_bytes_slice(
    RuntimeShell *s,
    moonbit_bytes_t bytes,
    int32_t offset,
    int32_t slice_len,
    moonbit_bytes_t url_utf8,
    int32_t persistent) {
  HbcShell *hbc = mbt_hermes_hbc_from_bytes_slice(bytes, offset, slice_len);
  ValueShell *res = mbt_hermes_eval_hbc(s, hbc, url_utf8, persistent);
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
    moonbit_bytes_t url_utf8) {
  if (!rt_usable(s)) {
    if (close_handle && hf != INVALID_HANDLE_VALUE) CloseHandle(hf);
    set_shell_status(s, HK_ERR_CLOSED);
    return wrap_value(NULL);
  }
  LARGE_INTEGER fsize;
  if (hf == INVALID_HANDLE_VALUE || offset < 0 || !GetFileSizeEx(hf, &fsize) || fsize.QuadPart <= 0) {
    if (close_handle && hf != INVALID_HANDLE_VALUE) CloseHandle(hf);
    set_shell_status(s, HK_ERR_BYTECODE);
    return wrap_value(NULL);
  }
  int64_t actual_len = slice_len <= 0 ? (fsize.QuadPart - offset) : slice_len;
  if (actual_len <= 0 || offset + actual_len > fsize.QuadPart) {
    if (close_handle) CloseHandle(hf);
    set_shell_status(s, HK_ERR_BYTECODE);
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
    set_shell_status(s, HK_ERR_OOM);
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
    set_shell_status(s, HK_ERR_OOM);
    return wrap_value(NULL);
  }
  MmapHint *mh = (MmapHint *)malloc(sizeof(MmapHint));
  if (!mh) {
    UnmapViewOfFile(base);
    set_shell_status(s, HK_ERR_OOM);
    return wrap_value(NULL);
  }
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
  set_shell_status(s, rc);
  return wrap_value(val);
}

static ValueShell *eval_mmap_path_slice_win32(
    RuntimeShell *s,
    moonbit_bytes_t path_utf8,
    int64_t offset,
    int64_t slice_len,
    moonbit_bytes_t url_utf8) {
  char path_stack[512];
  char *path = bytes_to_cstr_temp(path_utf8, path_stack, sizeof(path_stack));
  wchar_t *wpath = utf8_to_wide_alloc(path);
  if (path != path_stack) free(path);
  if (!wpath) {
    set_shell_status(s, HK_ERR_INVALID_ARG);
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
    set_shell_status(s, HK_ERR_INVALID_ARG);
    return wrap_value(NULL);
  }
  return eval_mmap_win32_handle_slice(s, hf, offset, slice_len, 1, url_utf8);
}
#else
static ValueShell *eval_mmap_fd_slice_impl(
    RuntimeShell *s,
    int fd,
    int64_t offset,
    int64_t slice_len,
    int close_fd,
    moonbit_bytes_t url_utf8) {
  if (!rt_usable(s)) {
    if (close_fd && fd >= 0) close(fd);
    set_shell_status(s, HK_ERR_CLOSED);
    return wrap_value(NULL);
  }
  if (fd < 0 || offset < 0) {
    if (close_fd && fd >= 0) close(fd);
    set_shell_status(s, HK_ERR_INVALID_ARG);
    return wrap_value(NULL);
  }
  struct stat st;
  if (fstat(fd, &st) != 0 || st.st_size <= 0) {
    if (close_fd) close(fd);
    set_shell_status(s, HK_ERR_BYTECODE);
    return wrap_value(NULL);
  }
  int64_t actual_len = slice_len;
  if (actual_len <= 0) {
    actual_len = (int64_t)st.st_size - offset;
  }
  if (actual_len <= 0 || offset + actual_len > (int64_t)st.st_size) {
    if (close_fd) close(fd);
    set_shell_status(s, HK_ERR_BYTECODE);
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
    set_shell_status(s, HK_ERR_OOM);
    return wrap_value(NULL);
  }
  MmapHint *mh = (MmapHint *)malloc(sizeof(MmapHint));
  if (!mh) {
    munmap(base, map_len);
    set_shell_status(s, HK_ERR_OOM);
    return wrap_value(NULL);
  }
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
  set_shell_status(s, rc);
  return wrap_value(val);
}
#endif

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_eval_hbc_file_mmap(
    RuntimeShell *s,
    moonbit_bytes_t path_utf8,
    moonbit_bytes_t url_utf8) {
#ifdef _WIN32
  return eval_mmap_path_slice_win32(s, path_utf8, 0, -1, url_utf8);
#else
  char path_stack[512];
  char *path = bytes_to_cstr_temp(path_utf8, path_stack, sizeof(path_stack));
  int fd = open(path, O_RDONLY);
  if (path != path_stack) free(path);
  if (fd < 0) {
    set_shell_status(s, HK_ERR_INVALID_ARG);
    return wrap_value(NULL);
  }
  return eval_mmap_fd_slice_impl(s, fd, 0, -1, 1, url_utf8);
#endif
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_eval_hbc_file_slice_mmap(
    RuntimeShell *s,
    moonbit_bytes_t path_utf8,
    int64_t offset,
    int64_t slice_len,
    moonbit_bytes_t url_utf8) {
#ifdef _WIN32
  return eval_mmap_path_slice_win32(s, path_utf8, offset, slice_len, url_utf8);
#else
  char path_stack[512];
  char *path = bytes_to_cstr_temp(path_utf8, path_stack, sizeof(path_stack));
  int fd = open(path, O_RDONLY);
  if (path != path_stack) free(path);
  if (fd < 0) {
    set_shell_status(s, HK_ERR_INVALID_ARG);
    return wrap_value(NULL);
  }
  return eval_mmap_fd_slice_impl(s, fd, offset, slice_len, 1, url_utf8);
#endif
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_eval_hbc_fd_slice_mmap(
    RuntimeShell *s,
    int32_t fd,
    int64_t offset,
    int64_t slice_len,
    int32_t close_fd,
    moonbit_bytes_t url_utf8) {
#ifdef _WIN32
  (void)fd;
  (void)offset;
  (void)slice_len;
  (void)close_fd;
  (void)url_utf8;
  set_shell_status(s, HK_ERR_UNSUPPORTED);
  return wrap_value(NULL);
#else
  return eval_mmap_fd_slice_impl(s, fd, offset, slice_len, close_fd != 0, url_utf8);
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
  if (!src || len == 0) {
    shunit_unlock();
    return moonbit_make_bytes(0, 0);
  }
  moonbit_bytes_t out = moonbit_make_bytes_raw((int32_t)len);
  memcpy(out, src, len);
  shunit_unlock();
  return out;
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_eval_sh_unit_ptr(
    RuntimeShell *s,
    uint64_t creator_addr) {
  if (!rt_usable(s)) {
    set_shell_status(s, HK_ERR_CLOSED);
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
  set_shell_status(s, rc);
  return wrap_value(val);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_eval_sh_unit_utf8(
    RuntimeShell *s,
    moonbit_bytes_t name_utf8) {
  if (!rt_usable(s)) {
    set_shell_status(s, HK_ERR_CLOSED);
    return wrap_value(NULL);
  }
  char stack_buf[128];
  char *cstr = bytes_to_cstr_temp(name_utf8, stack_buf, sizeof(stack_buf));
  hk_sh_unit_creator_fn creator = mbt_hermes_find_sh_unit(cstr);
  if (cstr != stack_buf) free(cstr);
  if (!creator) {
    set_shell_status(s, HK_ERR_INVALID_ARG);
    return wrap_value(NULL);
  }
  return mbt_hermes_eval_sh_unit_ptr(s, (uint64_t)(uintptr_t)creator);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_load_napi_module_ptr(
    RuntimeShell *s,
    uint64_t init_fn_addr) {
  if (!rt_usable(s)) {
    set_shell_status(s, HK_ERR_CLOSED);
    return wrap_value(NULL);
  }
  hk_value *val = NULL;
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_RELEASE({
    rc = hk_load_napi_module(s->rt, (hk_napi_init_fn)(uintptr_t)init_fn_addr, &val);
  });
  leave_shell_call(s);
  set_shell_status(s, rc);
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
    moonbit_bytes_t path_utf8) {
  if (!rt_usable(s)) {
    set_shell_status(s, HK_ERR_CLOSED);
    return wrap_value(NULL);
  }
  char path_stack[512];
  char *path = bytes_to_cstr_temp(path_utf8, path_stack, sizeof(path_stack));
  hk_value *val = NULL;
#ifdef _WIN32
  wchar_t *wpath = utf8_to_wide_alloc(path);
  if (path != path_stack) free(path);
  if (!wpath) {
    set_shell_status(s, HK_ERR_INVALID_ARG);
    return wrap_value(NULL);
  }
  HMODULE hmod = LoadLibraryW(wpath);
  free(wpath);
  if (!hmod) {
    set_shell_status(s, HK_ERR_INVALID_ARG);
    return wrap_value(NULL);
  }
  FARPROC sym = GetProcAddress(hmod, "napi_register_module_v1");
  if (!sym) {
    FreeLibrary(hmod);
    set_shell_status(s, HK_ERR_INVALID_ARG);
    return wrap_value(NULL);
  }
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_RELEASE({
    rc = hk_load_napi_module(s->rt, (hk_napi_init_fn)(uintptr_t)sym, &val);
  });
  leave_shell_call(s);
  set_shell_status(s, rc);
  return wrap_value(val);
#else
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_RELEASE({
    rc = hk_dlopen_napi_addon(s->rt, path, &val);
  });
  leave_shell_call(s);
  if (path != path_stack) free(path);
  set_shell_status(s, rc);
  return wrap_value(val);
#endif
}

/* --- Values & UTF-16 Zero-Transcode Strings ------------------------------ */

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_val_undefined(RuntimeShell *s) {
  if (!s || !s->rt) { set_shell_status(s, HK_ERR_CLOSED); return wrap_value(NULL); }
  hk_value *v = NULL;
  set_shell_status(s, hk_value_undefined(s->rt, &v));
  return wrap_value(v);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_val_null(RuntimeShell *s) {
  if (!s || !s->rt) { set_shell_status(s, HK_ERR_CLOSED); return wrap_value(NULL); }
  hk_value *v = NULL;
  set_shell_status(s, hk_value_null(s->rt, &v));
  return wrap_value(v);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_val_bool(RuntimeShell *s, int32_t b) {
  if (!s || !s->rt) { set_shell_status(s, HK_ERR_CLOSED); return wrap_value(NULL); }
  hk_value *v = NULL;
  set_shell_status(s, hk_value_from_bool(s->rt, b, &v));
  return wrap_value(v);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_val_f64(RuntimeShell *s, double n) {
  if (!s || !s->rt) { set_shell_status(s, HK_ERR_CLOSED); return wrap_value(NULL); }
  hk_value *v = NULL;
  set_shell_status(s, hk_value_from_f64(s->rt, n, &v));
  return wrap_value(v);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_val_i32(RuntimeShell *s, int32_t n) {
  if (!s || !s->rt) { set_shell_status(s, HK_ERR_CLOSED); return wrap_value(NULL); }
  hk_value *v = NULL;
  set_shell_status(s, hk_value_from_i32(s->rt, n, &v));
  return wrap_value(v);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_val_i64(RuntimeShell *s, int64_t n) {
  if (!s || !s->rt) { set_shell_status(s, HK_ERR_CLOSED); return wrap_value(NULL); }
  hk_value *v = NULL;
  set_shell_status(s, hk_value_from_i64(s->rt, n, &v));
  return wrap_value(v);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_val_string(
    RuntimeShell *s,
    moonbit_string_t str) {
  if (!s || !s->rt) { set_shell_status(s, HK_ERR_CLOSED); return wrap_value(NULL); }
  hk_value *v = NULL;
  set_shell_status(s, hk_value_from_utf16(s->rt, (const uint16_t *)str, mbt_str_len(str), &v));
  return wrap_value(v);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_val_bytes(
    RuntimeShell *s,
    moonbit_bytes_t bytes) {
  if (!s || !s->rt) { set_shell_status(s, HK_ERR_CLOSED); return wrap_value(NULL); }
  hk_value *v = NULL;
  set_shell_status(s, hk_value_from_bytes(s->rt, bytes, mbt_bytes_len(bytes), &v));
  return wrap_value(v);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_val_bytes_slice(
    RuntimeShell *s,
    moonbit_bytes_t bytes,
    int32_t offset,
    int32_t slice_len) {
  if (!s || !s->rt) { set_shell_status(s, HK_ERR_CLOSED); return wrap_value(NULL); }
  size_t total = mbt_bytes_len(bytes);
  if (offset < 0 || slice_len < 0 || (size_t)offset > total ||
      (size_t)slice_len > total - (size_t)offset) {
    set_shell_status(s, HK_ERR_INVALID_ARG);
    return wrap_value(NULL);
  }
  hk_value *v = NULL;
  set_shell_status(s, hk_value_from_bytes(
      s->rt, (const uint8_t *)bytes + (size_t)offset, (size_t)slice_len, &v));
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
    moonbit_bytes_t bytes) {
  if (!s || !s->rt) { set_shell_status(s, HK_ERR_CLOSED); return wrap_value(NULL); }
  size_t n = mbt_bytes_len(bytes);
  if (n == 0 || Moonbit_rc_count(Moonbit_object_header(bytes)) < 0) {
    return mbt_hermes_val_bytes(s, bytes);
  }
  moonbit_incref(bytes);
  hk_value *v = NULL;
  set_shell_status(s, hk_value_from_external_bytes(
      s->rt, (uint8_t *)bytes, n, mbt_bytes_external_free, bytes, &v));
  return wrap_value(v);
}

typedef struct {
  int32_t cb_id;
  int32_t foreign_owner;
  mbt_drop_cb_fn invoke_release;
} ForeignBufHint;

/*
 * H3: foreign HBC / byte buffers do NOT hold a GIL source. The release
 * callback runs MoonBit code, so it only runs inline where that is already
 * safe:
 *   - on the home thread outside a MoonBit finalizer (zero-mutex fast path
 *     when `g_gil_sources == 0`), or
 *   - on the owner thread of a foreign-owner runtime, whose own
 *     `foreign_owner` source keeps the real GIL protocol active.
 * Anywhere else (GC/background thread, inside a MoonBit finalizer) the
 * callback is queued on the home-thread deferred queue and drained at the next
 * safe boundary (`enter_shell_call` / `leave_shell_call` / safepoint drain /
 * `runtime_perform_close`).
 */
static void mbt_foreign_buf_free(const uint8_t *data, size_t len, void *hint) {
  (void)data;
  (void)len;
  ForeignBufHint *fh = (ForeignBufHint *)hint;
  if (!fh) return;
  mbt_drop_cb_fn inv = fh->invoke_release;
  int32_t cb_id = fh->cb_id;
  int32_t foreign_owner = fh->foreign_owner;
  free(fh);
  if (!inv) return;
  if (g_in_mbt_finalizer == 0) {
    if (is_home_thread()) {
      HERMES_WITH_GIL_HOLD({
        inv(cb_id);
        drain_deferred_mbt_decrefs_locked();
      });
      return;
    }
    if (foreign_owner && sources_load() > 0) {
      HERMES_WITH_GIL_HOLD({
        inv(cb_id);
      });
      return;
    }
  }
  enqueue_deferred_drop_cb(inv, cb_id);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_val_foreign_bytes(
    RuntimeShell *s,
    uint64_t data_ptr,
    int32_t byte_len,
    int32_t cb_id,
    void *invoke_release) {
  if (!rt_usable(s)) {
    if (invoke_release) ((mbt_drop_cb_fn)invoke_release)(cb_id);
    set_shell_status(s, HK_ERR_CLOSED);
    return wrap_value(NULL);
  }
  ForeignBufHint *fh = (ForeignBufHint *)malloc(sizeof(ForeignBufHint));
  if (!fh) {
    if (invoke_release) ((mbt_drop_cb_fn)invoke_release)(cb_id);
    set_shell_status(s, HK_ERR_OOM);
    return wrap_value(NULL);
  }
  fh->cb_id = cb_id;
  fh->foreign_owner = s->foreign_owner;
  fh->invoke_release = (mbt_drop_cb_fn)invoke_release;
  hk_value *v = NULL;
  set_shell_status(s, hk_value_from_external_bytes(
      s->rt,
      (uint8_t *)(uintptr_t)data_ptr,
      byte_len < 0 ? 0 : (size_t)byte_len,
      mbt_foreign_buf_free,
      fh,
      &v));
  return wrap_value(v);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_eval_hbc_foreign_ptr(
    RuntimeShell *s,
    uint64_t data_ptr,
    int32_t byte_len,
    int32_t cb_id,
    void *invoke_release,
    moonbit_bytes_t url_utf8) {
  if (!rt_usable(s)) {
    if (invoke_release) ((mbt_drop_cb_fn)invoke_release)(cb_id);
    set_shell_status(s, HK_ERR_CLOSED);
    return wrap_value(NULL);
  }
  if (data_ptr == 0 || byte_len <= 0) {
    if (invoke_release) ((mbt_drop_cb_fn)invoke_release)(cb_id);
    set_shell_status(s, HK_ERR_BYTECODE);
    return wrap_value(NULL);
  }
  ForeignBufHint *fh = (ForeignBufHint *)malloc(sizeof(ForeignBufHint));
  if (!fh) {
    if (invoke_release) ((mbt_drop_cb_fn)invoke_release)(cb_id);
    set_shell_status(s, HK_ERR_OOM);
    return wrap_value(NULL);
  }
  fh->cb_id = cb_id;
  fh->foreign_owner = s->foreign_owner;
  fh->invoke_release = (mbt_drop_cb_fn)invoke_release;
  char url_stack[256];
  char *url = bytes_to_cstr_temp(url_utf8, url_stack, sizeof(url_stack));
  hk_value *v = NULL;
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_RELEASE({
    rc = hk_eval_hbc(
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
  set_shell_status(s, rc);
  return wrap_value(v);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_val_f64_array(
    RuntimeShell *s,
    double *vals,
    int32_t count) {
  if (!rt_usable(s)) { set_shell_status(s, HK_ERR_CLOSED); return wrap_value(NULL); }
  if (count < 0 || (count > 0 && (!vals || count > Moonbit_array_length(vals)))) {
    set_shell_status(s, HK_ERR_INVALID_ARG);
    return wrap_value(NULL);
  }
  hk_value *v = NULL;
  int32_t rc = HK_OK;
  HERMES_WITH_GIL_RELEASE({
    rc = hk_value_from_f64_array(s->rt, count > 0 ? vals : NULL, (size_t)count, &v);
  });
  set_shell_status(s, rc);
  return wrap_value(v);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_val_clone(
    RuntimeShell *s,
    ValueShell *v) {
  if (!s || !s->rt) { set_shell_status(s, HK_ERR_CLOSED); return wrap_value(NULL); }
  hk_value *out = NULL;
  set_shell_status(s, hk_value_clone(s->rt, v ? v->val : NULL, &out));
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

static int32_t unbox_shell_value_napi(
    RuntimeShell *s,
    ValueShell *vs,
    napi_env env,
    napi_value *out) {
  if (!vs || !vs->val) return HK_ERR_INVALID_ARG;
  const hk_value_napi_prefix *p = (const hk_value_napi_prefix *)vs->val;
  if (p->owner_rt != s->rt) return HK_ERR_INVALID_ARG;
  if (!hk_value_is_valid(vs->val) || !p->ref) return HK_ERR_CLOSED;
  if (napi_get_reference_value(env, p->ref, out) != napi_ok || !*out) {
    return HK_ERR_CLOSED;
  }
  return HK_OK;
}

static void shell_set_error_u16(
    RuntimeShell *s,
    int32_t code,
    const uint16_t *u16,
    size_t len) {
  if (!s) return;
  shell_clear_error(s);
  s->last_err_code = code;
  if (u16 && len > 0) {
    uint16_t *copy = (uint16_t *)malloc(len * sizeof(uint16_t));
    if (copy) {
      memcpy(copy, u16, len * sizeof(uint16_t));
      s->last_err_u16 = copy;
      s->last_err_u16_len = len;
    }
  }
}

static void shell_set_error_ascii(RuntimeShell *s, int32_t code, const char *msg) {
  if (!s) return;
  shell_clear_error(s);
  s->last_err_code = code;
  if (msg && msg[0]) {
    size_t len = strlen(msg);
    uint16_t *copy = (uint16_t *)malloc(len * sizeof(uint16_t));
    if (copy) {
      for (size_t i = 0; i < len; ++i) {
        copy[i] = (uint16_t)(unsigned char)msg[i];
      }
      s->last_err_u16 = copy;
      s->last_err_u16_len = len;
    }
  }
}

static inline void clear_secondary_napi_exc(napi_env env) {
  bool pend = false;
  if (napi_is_exception_pending(env, &pend) == napi_ok && pend) {
    napi_value ex = NULL;
    napi_get_and_clear_last_exception(env, &ex);
  }
}

static int32_t status_from_pending_napi_exc(RuntimeShell *s, napi_env env) {
  bool pending = false;
  if (napi_is_exception_pending(env, &pending) == napi_ok && pending) {
    napi_value exc = NULL;
    napi_get_and_clear_last_exception(env, &exc);
    napi_value msg_val = NULL;
    if (exc) {
      napi_valuetype exc_type = napi_undefined;
      if (napi_typeof(env, exc, &exc_type) == napi_ok &&
          (exc_type == napi_object || exc_type == napi_function)) {
        napi_value stack_val = NULL;
        if (napi_get_named_property(env, exc, "stack", &stack_val) == napi_ok && stack_val) {
          napi_valuetype st_type = napi_undefined;
          if (napi_typeof(env, stack_val, &st_type) == napi_ok && st_type == napi_string) {
            msg_val = stack_val;
          }
        }
        clear_secondary_napi_exc(env);
      }
      if (!msg_val) {
        if (napi_coerce_to_string(env, exc, &msg_val) != napi_ok) {
          msg_val = NULL;
        }
        clear_secondary_napi_exc(env);
      }
    }
    if (msg_val) {
      size_t u16_len = 0;
      if (napi_get_value_string_utf16(env, msg_val, NULL, 0, &u16_len) == napi_ok &&
          u16_len > 0) {
        uint16_t *buf = (uint16_t *)malloc((u16_len + 1) * sizeof(uint16_t));
        if (buf) {
          size_t copied = 0;
          if (napi_get_value_string_utf16(
                  env, msg_val, (char16_t *)buf, u16_len + 1, &copied) == napi_ok &&
              copied > 0) {
            shell_set_error_u16(s, HK_ERR_JS_EXCEPTION, buf, copied);
            free(buf);
            return HK_ERR_JS_EXCEPTION;
          }
          free(buf);
        }
      }
    }
    shell_set_error_ascii(s, HK_ERR_JS_EXCEPTION, "JavaScript exception");
    return HK_ERR_JS_EXCEPTION;
  }
  const napi_extended_error_info *info = NULL;
  if (napi_get_last_error_info(env, &info) == napi_ok &&
      info && info->error_message && info->error_message[0]) {
    shell_set_error_ascii(s, HK_ERR_TYPE, info->error_message);
  } else {
    shell_set_error_ascii(s, HK_ERR_TYPE, "N-API operation failed");
  }
  return HK_ERR_TYPE;
}

static int napi_ab_is_detached_fail_closed(napi_env env, napi_value ab) {
  bool is_ab = false;
  bool det = false;
  void *ab_data = NULL;
  size_t ab_len = 0;
  /* Hermes N-API returns JS `undefined` as `ab` for detached views, so
   * `napi_is_detached_arraybuffer(env, ab, &det)` returns `napi_ok` + `false`.
   * Verify `ab` is actually an ArrayBuffer and inspectable before trusting `det`. */
  if (!ab ||
      napi_is_arraybuffer(env, ab, &is_ab) != napi_ok || !is_ab ||
      napi_is_detached_arraybuffer(env, ab, &det) != napi_ok || det ||
      napi_get_arraybuffer_info(env, ab, &ab_data, &ab_len) != napi_ok) {
    napi_value ignored = NULL;
    napi_get_and_clear_last_exception(env, &ignored);
    return 1;
  }
  return 0;
}

static int val_is_detached_napi_bytes(RuntimeShell *s, ValueShell *v) {
  if (!s || !s->rt || !v || !v->val) return 0;
  napi_env env = (napi_env)hk_runtime_napi_env(s->rt);
  if (!env) return 0;
  napi_handle_scope scope = NULL;
  if (napi_open_handle_scope(env, &scope) != napi_ok) return 0;
  int detached_res = 0;
  napi_value nv = NULL;
  if (unbox_shell_value_napi(s, v, env, &nv) == HK_OK && nv) {
    bool is_ab = false;
    if (napi_is_arraybuffer(env, nv, &is_ab) == napi_ok && is_ab) {
      detached_res = napi_ab_is_detached_fail_closed(env, nv);
    } else {
      bool is_ta = false;
      if (napi_is_typedarray(env, nv, &is_ta) == napi_ok && is_ta) {
        napi_typedarray_type t = napi_uint8_array;
        size_t elen = 0;
        void *data = NULL;
        napi_value ab = NULL;
        size_t off = 0;
        if (napi_get_typedarray_info(env, nv, &t, &elen, &data, &ab, &off) != napi_ok || !ab) {
          napi_value ignored = NULL;
          napi_get_and_clear_last_exception(env, &ignored);
          detached_res = 1;
        } else {
          detached_res = napi_ab_is_detached_fail_closed(env, ab);
        }
      } else {
        bool is_dv = false;
        if (napi_is_dataview(env, nv, &is_dv) == napi_ok && is_dv) {
          size_t blen = 0;
          void *data = NULL;
          napi_value ab = NULL;
          size_t off = 0;
          if (napi_get_dataview_info(env, nv, &blen, &data, &ab, &off) != napi_ok || !ab) {
            napi_value ignored = NULL;
            napi_get_and_clear_last_exception(env, &ignored);
            detached_res = 1;
          } else {
            detached_res = napi_ab_is_detached_fail_closed(env, ab);
          }
        }
      }
    }
  }
  napi_close_handle_scope(env, scope);
  return detached_res;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_val_strict_equals(
    RuntimeShell *s,
    ValueShell *a,
    ValueShell *b) {
  if (!rt_usable(s)) {
    set_shell_status(s, HK_ERR_CLOSED);
    return 0;
  }
  int32_t orc = hk_runtime_check_owner(s->rt);
  if (orc != HK_OK) {
    set_shell_status(s, orc);
    return 0;
  }
  const hk_value *va = a ? a->val : NULL;
  const hk_value *vb = b ? b->val : NULL;
  if (!va || !vb) {
    set_shell_status(s, HK_ERR_INVALID_ARG);
    return 0;
  }
  const hk_value_napi_prefix *pa = (const hk_value_napi_prefix *)va;
  const hk_value_napi_prefix *pb = (const hk_value_napi_prefix *)vb;
  if (pa->owner_rt != s->rt || pb->owner_rt != s->rt) {
    set_shell_status(s, HK_ERR_INVALID_ARG);
    return 0;
  }
  if (!hk_value_is_valid(va) || !hk_value_is_valid(vb) || !pa->ref || !pb->ref) {
    set_shell_status(s, HK_ERR_CLOSED);
    return 0;
  }
  napi_env env = (napi_env)hk_runtime_napi_env(s->rt);
  if (!env) {
    set_shell_status(s, HK_ERR_CLOSED);
    return 0;
  }
  napi_handle_scope scope = NULL;
  if (napi_open_handle_scope(env, &scope) != napi_ok) {
    set_shell_status(s, HK_ERR_TYPE);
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
    set_shell_status(s, (ns == napi_invalid_arg) ? HK_ERR_INVALID_ARG : HK_ERR_TYPE);
    return 0;
  }
  set_shell_status(s, HK_OK);
  return eq ? 1 : 0;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_val_typeof(
    RuntimeShell *s,
    ValueShell *v) {
  if (!s || !s->rt) { set_shell_status(s, HK_ERR_CLOSED); return 0; }
  int32_t t = 0;
  set_shell_status(s, hk_value_typeof(s->rt, v ? v->val : NULL, &t));
  return t;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_val_is_array(
    RuntimeShell *s,
    ValueShell *v) {
  if (!s || !s->rt) { set_shell_status(s, HK_ERR_CLOSED); return 0; }
  int32_t r = 0;
  set_shell_status(s, hk_value_is_array(s->rt, v ? v->val : NULL, &r));
  return r;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_val_is_bytes_view(
    RuntimeShell *s,
    ValueShell *v) {
  if (!s || !s->rt) { set_shell_status(s, HK_ERR_CLOSED); return 0; }
  int32_t r = 0;
  int32_t rc = hk_value_is_bytes_view(s->rt, v ? v->val : NULL, &r);
  if (rc == HK_OK && r != 0 && val_is_detached_napi_bytes(s, v)) {
    r = 0;
  }
  set_shell_status(s, rc);
  return r;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_val_to_bool(
    RuntimeShell *s,
    ValueShell *v) {
  if (!s || !s->rt) { set_shell_status(s, HK_ERR_CLOSED); return 0; }
  int32_t b = 0;
  set_shell_status(s, hk_value_to_bool(s->rt, v ? v->val : NULL, &b));
  return b;
}

MOONBIT_FFI_EXPORT double mbt_hermes_val_to_f64(
    RuntimeShell *s,
    ValueShell *v) {
  if (!s || !s->rt) { set_shell_status(s, HK_ERR_CLOSED); return 0.0; }
  double d = 0.0;
  set_shell_status(s, hk_value_to_f64(s->rt, v ? v->val : NULL, &d));
  return d;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_val_to_i32(
    RuntimeShell *s,
    ValueShell *v) {
  if (!s || !s->rt) { set_shell_status(s, HK_ERR_CLOSED); return 0; }
  int32_t i = 0;
  set_shell_status(s, hk_value_to_i32(s->rt, v ? v->val : NULL, &i));
  return i;
}

MOONBIT_FFI_EXPORT int64_t mbt_hermes_val_to_i64(
    RuntimeShell *s,
    ValueShell *v) {
  if (!s || !s->rt) { set_shell_status(s, HK_ERR_CLOSED); return 0; }
  int64_t i = 0;
  set_shell_status(s, hk_value_to_i64(s->rt, v ? v->val : NULL, &i));
  return i;
}

MOONBIT_FFI_EXPORT moonbit_string_t mbt_hermes_val_to_string(
    RuntimeShell *s,
    ValueShell *v) {
  if (!s || !s->rt) {
    set_shell_status(s, HK_ERR_CLOSED);
    return moonbit_make_string_raw(0);
  }
  size_t len = 0;
  int32_t rc = hk_value_utf16_len(s->rt, v ? v->val : NULL, &len);
  if (rc != HK_OK) {
    set_shell_status(s, rc);
    return moonbit_make_string_raw(0);
  }
  if (len == 0) {
    set_shell_status(s, HK_OK);
    return moonbit_make_string_raw(0);
  }
  /* `moonbit_make_string_raw(len)` allocates `len + 1` uint16_t units so
   * `hk_value_copy_utf16` writes directly in-place with zero bounce buffer. */
  moonbit_string_t out = moonbit_make_string_raw((int32_t)len);
  size_t copied = 0;
  rc = hk_value_copy_utf16(s->rt, v->val, (uint16_t *)out, len + 1, &copied);
  if (rc != HK_OK) {
    moonbit_decref(out);
    set_shell_status(s, rc);
    return moonbit_make_string_raw(0);
  }
  out[copied <= len ? copied : len] = 0;
  set_shell_status(s, HK_OK);
  return out;
}

MOONBIT_FFI_EXPORT moonbit_bytes_t mbt_hermes_val_to_bytes(
    RuntimeShell *s,
    ValueShell *v) {
  if (!s || !s->rt) {
    set_shell_status(s, HK_ERR_CLOSED);
    return moonbit_make_bytes(0, 0);
  }
  const uint8_t *ptr = NULL;
  size_t len = 0;
  int32_t rc = hk_value_bytes_view(s->rt, v ? v->val : NULL, &ptr, &len);
  if (rc == HK_OK && val_is_detached_napi_bytes(s, v)) {
    rc = HK_ERR_TYPE;
  }
  set_shell_status(s, rc);
  if (rc != HK_OK || len == 0) return moonbit_make_bytes(0, 0);
  if (len > (size_t)INT32_MAX) {
    set_shell_status(s, HK_ERR_INVALID_ARG);
    return moonbit_make_bytes(0, 0);
  }
  moonbit_bytes_t out = ptr ? moonbit_make_bytes_raw((int32_t)len) : moonbit_make_bytes((int32_t)len, 0);
  if (ptr) memcpy(out, ptr, len);
  return out;
}

static int32_t view_copy_bytes_out(
    const uint8_t *view_ptr,
    size_t view_len,
    int32_t src_offset,
    uint8_t *dst,
    size_t dst_total,
    int32_t dst_offset,
    int32_t byte_len) {
  if (src_offset < 0 || dst_offset < 0 || byte_len < 0) return HK_ERR_INVALID_ARG;
  size_t soff = (size_t)src_offset;
  size_t doff = (size_t)dst_offset;
  size_t blen = (size_t)byte_len;
  if (soff > view_len || blen > view_len - soff) return HK_ERR_INVALID_ARG;
  if (doff > dst_total || blen > dst_total - doff) return HK_ERR_INVALID_ARG;
  if (blen > 0) {
    if (!view_ptr || !dst) return HK_ERR_INVALID_ARG;
    memmove(dst + doff, view_ptr + soff, blen);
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
    size_t dst_elems,
    int32_t dst_offset,
    int32_t count) {
  if (src_byte_offset < 0 || dst_offset < 0 || count < 0) return HK_ERR_INVALID_ARG;
  size_t cnt = (size_t)count;
  size_t doff = (size_t)dst_offset;
  if (doff > dst_elems || cnt > dst_elems - doff) return HK_ERR_INVALID_ARG;
  if (cnt > view_len / sizeof(float)) return HK_ERR_INVALID_ARG;
  size_t blen = cnt * sizeof(float);
  size_t soff = (size_t)src_byte_offset;
  if (soff > view_len || blen > view_len - soff) return HK_ERR_INVALID_ARG;
  if (blen > 0) {
    if (!view_ptr || !dst) return HK_ERR_INVALID_ARG;
    memmove(dst + doff, view_ptr + soff, blen);
  }
  return HK_OK;
}

static int32_t view_copy_f32_in(
    const uint8_t *view_ptr,
    size_t view_len,
    int32_t dst_byte_offset,
    const float *src,
    size_t src_elems,
    int32_t src_offset,
    int32_t count) {
  if (dst_byte_offset < 0 || src_offset < 0 || count < 0) return HK_ERR_INVALID_ARG;
  size_t cnt = (size_t)count;
  size_t soff = (size_t)src_offset;
  if (soff > src_elems || cnt > src_elems - soff) return HK_ERR_INVALID_ARG;
  if (cnt > view_len / sizeof(float)) return HK_ERR_INVALID_ARG;
  size_t blen = cnt * sizeof(float);
  size_t doff = (size_t)dst_byte_offset;
  if (doff > view_len || blen > view_len - doff) return HK_ERR_INVALID_ARG;
  if (blen > 0) {
    if (!view_ptr || !src) return HK_ERR_INVALID_ARG;
    memmove((uint8_t *)view_ptr + doff, src + soff, blen);
  }
  return HK_OK;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_val_bytes_raw_view(
    RuntimeShell *s,
    ValueShell *v) {
  if (!s || !s->rt) return HK_ERR_CLOSED;
  const uint8_t *ptr = NULL;
  size_t len = 0;
  int32_t rc = hk_value_bytes_view(s->rt, v ? v->val : NULL, &ptr, &len);
  if (rc != HK_OK) return rc;
  if (len > (size_t)INT32_MAX) return HK_ERR_INVALID_ARG;
  g_tls_raw_ptr = (uint64_t)(uintptr_t)ptr;
  g_tls_aux_status = (int32_t)len;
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
  size_t dst_total = dst ? (size_t)Moonbit_array_length(dst) : 0;
  return view_copy_bytes_out(ptr, len, src_offset, dst, dst_total, dst_offset, byte_len);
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
  size_t dst_elems = dst ? (size_t)Moonbit_array_length(dst) : 0;
  return view_copy_f32_out(ptr, len, src_byte_offset, dst, dst_elems, dst_offset, count);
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
  size_t src_elems = src ? (size_t)Moonbit_array_length(src) : 0;
  return view_copy_f32_in(ptr, len, dst_byte_offset, src, src_elems, src_offset, count);
}

/* --- Objects, Arrays, JSON & Calls --------------------------------------- */

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_global(RuntimeShell *s) {
  if (!s || !s->rt) { set_shell_status(s, HK_ERR_CLOSED); return wrap_value(NULL); }
  hk_value *v = NULL;
  set_shell_status(s, hk_global(s->rt, &v));
  return wrap_value(v);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_new_object(RuntimeShell *s) {
  if (!s || !s->rt) { set_shell_status(s, HK_ERR_CLOSED); return wrap_value(NULL); }
  hk_value *v = NULL;
  set_shell_status(s, hk_new_object(s->rt, &v));
  return wrap_value(v);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_new_array(RuntimeShell *s, int32_t len) {
  if (!s || !s->rt) { set_shell_status(s, HK_ERR_CLOSED); return wrap_value(NULL); }
  hk_value *v = NULL;
  set_shell_status(s, hk_new_array(s->rt, len < 0 ? 0 : (size_t)len, &v));
  return wrap_value(v);
}

static inline void drop_temp_hk_val(hk_runtime *rt, hk_value *v) {
  if (v) {
    hk_value_release(rt, v);
    hk_value_retire(v);
  }
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_val_own_keys(
    RuntimeShell *s,
    ValueShell *obj) {
  if (!rt_usable(s)) { set_shell_status(s, HK_ERR_CLOSED); return wrap_value(NULL); }
  int32_t orc = hk_runtime_check_owner(s->rt);
  if (orc != HK_OK) { set_shell_status(s, orc); return wrap_value(NULL); }
  const hk_value *vo = obj ? obj->val : NULL;
  if (!vo) { set_shell_status(s, HK_ERR_INVALID_ARG); return wrap_value(NULL); }
  const hk_value_napi_prefix *po = (const hk_value_napi_prefix *)vo;
  if (po->owner_rt != s->rt) { set_shell_status(s, HK_ERR_INVALID_ARG); return wrap_value(NULL); }
  if (!hk_value_is_valid(vo) || !po->ref) { set_shell_status(s, HK_ERR_CLOSED); return wrap_value(NULL); }
  napi_env env = (napi_env)hk_runtime_napi_env(s->rt);
  if (!env) { set_shell_status(s, HK_ERR_CLOSED); return wrap_value(NULL); }
  hk_clear_error(s->rt);
  shell_clear_error(s);
  napi_handle_scope scope = NULL;
  if (napi_open_handle_scope(env, &scope) != napi_ok) {
    set_shell_status(s, HK_ERR_TYPE);
    return wrap_value(NULL);
  }
  napi_value obj_nv = NULL;
  napi_value names_nv = NULL;
  uint32_t n = 0;
  int32_t rc = HK_OK;
  if (napi_get_reference_value(env, po->ref, &obj_nv) != napi_ok || !obj_nv) {
    rc = HK_ERR_CLOSED;
  } else if (napi_get_all_property_names(
                 env,
                 obj_nv,
                 napi_key_own_only,
                 (napi_key_filter)(napi_key_enumerable | napi_key_skip_symbols),
                 napi_key_numbers_to_strings,
                 &names_nv) != napi_ok ||
             !names_nv) {
    rc = status_from_pending_napi_exc(s, env);
  } else if (napi_get_array_length(env, names_nv, &n) != napi_ok) {
    rc = status_from_pending_napi_exc(s, env);
  }
  if (rc != HK_OK) {
    napi_close_handle_scope(env, scope);
    set_shell_status(s, rc);
    return wrap_value(NULL);
  }
  hk_value *out_arr = NULL;
  rc = hk_new_array(s->rt, (size_t)n, &out_arr);
  if (rc == HK_OK && out_arr) {
    uint16_t stack_buf[256];
    for (uint32_t i = 0; i < n; ++i) {
      napi_value el = NULL;
      if (napi_get_element(env, names_nv, i, &el) != napi_ok || !el) {
        rc = HK_ERR_TYPE;
        break;
      }
      size_t u16_len = 0;
      if (napi_get_value_string_utf16(env, el, NULL, 0, &u16_len) != napi_ok) {
        rc = HK_ERR_TYPE;
        break;
      }
      uint16_t *buf = (u16_len + 1 <= 256)
          ? stack_buf
          : (uint16_t *)malloc((u16_len + 1) * sizeof(uint16_t));
      if (!buf) {
        rc = HK_ERR_OOM;
        break;
      }
      size_t copied = 0;
      if (napi_get_value_string_utf16(env, el, (char16_t *)buf, u16_len + 1, &copied) != napi_ok) {
        if (buf != stack_buf) free(buf);
        rc = HK_ERR_TYPE;
        break;
      }
      hk_value *sv = NULL;
      rc = hk_value_from_utf16(s->rt, buf, copied, &sv);
      if (buf != stack_buf) free(buf);
      if (rc != HK_OK || !sv) {
        if (sv) drop_temp_hk_val(s->rt, sv);
        break;
      }
      rc = hk_set_elem(s->rt, out_arr, i, sv);
      drop_temp_hk_val(s->rt, sv);
      if (rc != HK_OK) break;
    }
  }
  napi_close_handle_scope(env, scope);
  if (rc != HK_OK && out_arr) {
    drop_temp_hk_val(s->rt, out_arr);
    out_arr = NULL;
  }
  set_shell_status(s, rc);
  return wrap_value(out_arr);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_get_prop(
    RuntimeShell *s,
    ValueShell *obj,
    moonbit_string_t key) {
  if (!rt_usable(s)) { set_shell_status(s, HK_ERR_CLOSED); return wrap_value(NULL); }
  hk_value *v = NULL;
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_LEAF_RELEASE({
    rc = hk_get_prop_utf16(
        s->rt, obj ? obj->val : NULL, (const uint16_t *)key, mbt_str_len(key), &v);
  });
  leave_shell_call(s);
  set_shell_status(s, rc);
  return wrap_value(v);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_set_prop(
    RuntimeShell *s,
    ValueShell *obj,
    moonbit_string_t key,
    ValueShell *val) {
  if (!rt_usable(s)) return HK_ERR_CLOSED;
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_LEAF_RELEASE({
    rc = hk_set_prop_utf16(
        s->rt,
        obj ? obj->val : NULL,
        (const uint16_t *)key,
        mbt_str_len(key),
        val ? val->val : NULL);
  });
  leave_shell_call(s);
  return rc;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_has_prop(
    RuntimeShell *s,
    ValueShell *obj,
    moonbit_string_t key) {
  if (!rt_usable(s)) { set_shell_status(s, HK_ERR_CLOSED); return 0; }
  int32_t has = 0;
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_LEAF_RELEASE({
    rc = hk_has_prop_utf16(
        s->rt, obj ? obj->val : NULL, (const uint16_t *)key, mbt_str_len(key), &has);
  });
  leave_shell_call(s);
  set_shell_status(s, rc);
  return has;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_delete_prop(
    RuntimeShell *s,
    ValueShell *obj,
    moonbit_string_t key) {
  if (!rt_usable(s)) { set_shell_status(s, HK_ERR_CLOSED); return 0; }
  int32_t del = 0;
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_LEAF_RELEASE({
    rc = hk_delete_prop_utf16(
        s->rt, obj ? obj->val : NULL, (const uint16_t *)key, mbt_str_len(key), &del);
  });
  leave_shell_call(s);
  set_shell_status(s, rc);
  return del;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_array_len(
    RuntimeShell *s,
    ValueShell *arr) {
  if (!s || !s->rt) { set_shell_status(s, HK_ERR_CLOSED); return 0; }
  uint32_t len = 0;
  set_shell_status(s, hk_array_length(s->rt, arr ? arr->val : NULL, &len));
  return (int32_t)len;
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_get_elem(
    RuntimeShell *s,
    ValueShell *arr,
    uint32_t idx) {
  if (!rt_usable(s)) { set_shell_status(s, HK_ERR_CLOSED); return wrap_value(NULL); }
  hk_value *v = NULL;
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_LEAF_RELEASE({
    rc = hk_get_elem(s->rt, arr ? arr->val : NULL, idx, &v);
  });
  leave_shell_call(s);
  set_shell_status(s, rc);
  return wrap_value(v);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_set_elem(
    RuntimeShell *s,
    ValueShell *arr,
    uint32_t idx,
    ValueShell *val) {
  if (!rt_usable(s)) return HK_ERR_CLOSED;
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_LEAF_RELEASE({
    rc = hk_set_elem(s->rt, arr ? arr->val : NULL, idx, val ? val->val : NULL);
  });
  leave_shell_call(s);
  return rc;
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_call(
    RuntimeShell *s,
    ValueShell *fn_val,
    ValueShell *this_val,
    int32_t has_this,
    ValueShell **argv,
    int32_t argc) {
  if (!rt_usable(s)) { set_shell_status(s, HK_ERR_CLOSED); return wrap_value(NULL); }
  if (argc < 0 || (argc > 0 && (!argv || argc > Moonbit_array_length(argv)))) {
    set_shell_status(s, HK_ERR_INVALID_ARG);
    return wrap_value(NULL);
  }
  hk_value *stack_args[16];
  size_t n = (size_t)argc;
  hk_value **raw_args = (n <= 16) ? stack_args : (hk_value **)malloc(n * sizeof(hk_value *));
  if (!raw_args) { set_shell_status(s, HK_ERR_OOM); return wrap_value(NULL); }
  for (size_t i = 0; i < n; ++i) {
    raw_args[i] = argv[i] ? argv[i]->val : NULL;
  }
  hk_value *out = NULL;
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_CALL_RELEASE({
    rc = hk_call(
        s->rt,
        fn_val ? fn_val->val : NULL,
        (has_this && this_val) ? this_val->val : NULL,
        raw_args,
        n,
        &out);
  });
  leave_shell_call(s);
  if (raw_args != stack_args) free(raw_args);
  set_shell_status(s, rc);
  return wrap_value(out);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_call_0(
    RuntimeShell *s,
    ValueShell *fn_val,
    ValueShell *this_val,
    int32_t has_this) {
  if (!rt_usable(s)) { set_shell_status(s, HK_ERR_CLOSED); return wrap_value(NULL); }
  hk_value *out = NULL;
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_CALL_RELEASE({
    rc = hk_call(
        s->rt,
        fn_val ? fn_val->val : NULL,
        (has_this && this_val) ? this_val->val : NULL,
        NULL,
        0,
        &out);
  });
  leave_shell_call(s);
  set_shell_status(s, rc);
  return wrap_value(out);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_call_1(
    RuntimeShell *s,
    ValueShell *fn_val,
    ValueShell *this_val,
    int32_t has_this,
    ValueShell *a0) {
  if (!rt_usable(s)) { set_shell_status(s, HK_ERR_CLOSED); return wrap_value(NULL); }
  hk_value *raw_args[1] = { a0 ? a0->val : NULL };
  hk_value *out = NULL;
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_CALL_RELEASE({
    rc = hk_call(
        s->rt,
        fn_val ? fn_val->val : NULL,
        (has_this && this_val) ? this_val->val : NULL,
        raw_args,
        1,
        &out);
  });
  leave_shell_call(s);
  set_shell_status(s, rc);
  return wrap_value(out);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_call_2(
    RuntimeShell *s,
    ValueShell *fn_val,
    ValueShell *this_val,
    int32_t has_this,
    ValueShell *a0,
    ValueShell *a1) {
  if (!rt_usable(s)) { set_shell_status(s, HK_ERR_CLOSED); return wrap_value(NULL); }
  hk_value *raw_args[2] = { a0 ? a0->val : NULL, a1 ? a1->val : NULL };
  hk_value *out = NULL;
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_CALL_RELEASE({
    rc = hk_call(
        s->rt,
        fn_val ? fn_val->val : NULL,
        (has_this && this_val) ? this_val->val : NULL,
        raw_args,
        2,
        &out);
  });
  leave_shell_call(s);
  set_shell_status(s, rc);
  return wrap_value(out);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_call_3(
    RuntimeShell *s,
    ValueShell *fn_val,
    ValueShell *this_val,
    int32_t has_this,
    ValueShell *a0,
    ValueShell *a1,
    ValueShell *a2) {
  if (!rt_usable(s)) { set_shell_status(s, HK_ERR_CLOSED); return wrap_value(NULL); }
  hk_value *raw_args[3] = {
    a0 ? a0->val : NULL,
    a1 ? a1->val : NULL,
    a2 ? a2->val : NULL
  };
  hk_value *out = NULL;
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_CALL_RELEASE({
    rc = hk_call(
        s->rt,
        fn_val ? fn_val->val : NULL,
        (has_this && this_val) ? this_val->val : NULL,
        raw_args,
        3,
        &out);
  });
  leave_shell_call(s);
  set_shell_status(s, rc);
  return wrap_value(out);
}

MOONBIT_FFI_EXPORT void mbt_hermes_call_void(
    RuntimeShell *s,
    ValueShell *fn_val,
    ValueShell *this_val,
    int32_t has_this,
    ValueShell **argv,
    int32_t argc) {
  if (!s || !s->rt) { set_shell_status(s, HK_ERR_CLOSED); return; }
  if (argc < 0 || (argc > 0 && (!argv || argc > Moonbit_array_length(argv)))) {
    set_shell_status(s, HK_ERR_INVALID_ARG);
    return;
  }
  hk_value *stack_args[16];
  size_t n = (size_t)argc;
  hk_value **raw_args = (n <= 16) ? stack_args : (hk_value **)malloc(n * sizeof(hk_value *));
  if (!raw_args) { set_shell_status(s, HK_ERR_OOM); return; }
  for (size_t i = 0; i < n; ++i) {
    raw_args[i] = argv[i] ? argv[i]->val : NULL;
  }
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_CALL_RELEASE({
    rc = hk_call(
        s->rt,
        fn_val ? fn_val->val : NULL,
        (has_this && this_val) ? this_val->val : NULL,
        raw_args,
        n,
        NULL);
  });
  leave_shell_call(s);
  if (raw_args != stack_args) free(raw_args);
  set_shell_status(s, rc);
}

MOONBIT_FFI_EXPORT void mbt_hermes_call_void_0(
    RuntimeShell *s,
    ValueShell *fn_val,
    ValueShell *this_val,
    int32_t has_this) {
  if (!s || !s->rt) { set_shell_status(s, HK_ERR_CLOSED); return; }
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_CALL_RELEASE({
    rc = hk_call(
        s->rt,
        fn_val ? fn_val->val : NULL,
        (has_this && this_val) ? this_val->val : NULL,
        NULL,
        0,
        NULL);
  });
  leave_shell_call(s);
  set_shell_status(s, rc);
}

MOONBIT_FFI_EXPORT void mbt_hermes_call_void_1(
    RuntimeShell *s,
    ValueShell *fn_val,
    ValueShell *this_val,
    int32_t has_this,
    ValueShell *a0) {
  if (!s || !s->rt) { set_shell_status(s, HK_ERR_CLOSED); return; }
  hk_value *raw_args[1] = { a0 ? a0->val : NULL };
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_CALL_RELEASE({
    rc = hk_call(
        s->rt,
        fn_val ? fn_val->val : NULL,
        (has_this && this_val) ? this_val->val : NULL,
        raw_args,
        1,
        NULL);
  });
  leave_shell_call(s);
  set_shell_status(s, rc);
}

MOONBIT_FFI_EXPORT void mbt_hermes_call_void_2(
    RuntimeShell *s,
    ValueShell *fn_val,
    ValueShell *this_val,
    int32_t has_this,
    ValueShell *a0,
    ValueShell *a1) {
  if (!s || !s->rt) { set_shell_status(s, HK_ERR_CLOSED); return; }
  hk_value *raw_args[2] = { a0 ? a0->val : NULL, a1 ? a1->val : NULL };
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_CALL_RELEASE({
    rc = hk_call(
        s->rt,
        fn_val ? fn_val->val : NULL,
        (has_this && this_val) ? this_val->val : NULL,
        raw_args,
        2,
        NULL);
  });
  leave_shell_call(s);
  set_shell_status(s, rc);
}

MOONBIT_FFI_EXPORT void mbt_hermes_call_void_3(
    RuntimeShell *s,
    ValueShell *fn_val,
    ValueShell *this_val,
    int32_t has_this,
    ValueShell *a0,
    ValueShell *a1,
    ValueShell *a2) {
  if (!s || !s->rt) { set_shell_status(s, HK_ERR_CLOSED); return; }
  hk_value *raw_args[3] = {
    a0 ? a0->val : NULL,
    a1 ? a1->val : NULL,
    a2 ? a2->val : NULL
  };
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_CALL_RELEASE({
    rc = hk_call(
        s->rt,
        fn_val ? fn_val->val : NULL,
        (has_this && this_val) ? this_val->val : NULL,
        raw_args,
        3,
        NULL);
  });
  leave_shell_call(s);
  set_shell_status(s, rc);
}

MOONBIT_FFI_EXPORT void mbt_hermes_call_void_4(
    RuntimeShell *s,
    ValueShell *fn_val,
    ValueShell *this_val,
    int32_t has_this,
    ValueShell *a0,
    ValueShell *a1,
    ValueShell *a2,
    ValueShell *a3) {
  if (!s || !s->rt) { set_shell_status(s, HK_ERR_CLOSED); return; }
  hk_value *raw_args[4] = {
    a0 ? a0->val : NULL,
    a1 ? a1->val : NULL,
    a2 ? a2->val : NULL,
    a3 ? a3->val : NULL
  };
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_CALL_RELEASE({
    rc = hk_call(
        s->rt,
        fn_val ? fn_val->val : NULL,
        (has_this && this_val) ? this_val->val : NULL,
        raw_args,
        4,
        NULL);
  });
  leave_shell_call(s);
  set_shell_status(s, rc);
}

/* --- Zero-box primitive property / call lanes ----------------------------
 *
 * Each lane runs inside exactly one napi_handle_scope and talks to N-API
 * directly: no hk_value, no napi_ref, no ValueShell and no MoonBit heap object
 * is created for keys, primitive values, arguments or results. Error reporting
 * mirrors the kit's capture_napi_error (JS exception -> HK_ERR_JS_EXCEPTION
 * with stack text; napi_invalid_arg -> HK_ERR_INVALID_ARG; other -> HK_ERR_TYPE)
 * and clears any stale kit error so check_status reports this failure.
 * GIL: property lanes use LEAF release like mbt_hermes_get/set_prop; call
 * lanes use CALL release like mbt_hermes_call_void_N. */

static const char16_t kFastEmptyU16 = 0;

static inline const char16_t *fast_u16_ptr(moonbit_string_t str, size_t len) {
  return len ? (const char16_t *)str : &kFastEmptyU16;
}

static int32_t fast_napi_fail(RuntimeShell *s, napi_env env, napi_status st) {
  int32_t rc;
  bool pending = false;
  napi_is_exception_pending(env, &pending);
  if (pending || st == napi_pending_exception) {
    rc = status_from_pending_napi_exc(s, env);
  } else {
    const napi_extended_error_info *info = NULL;
    rc = (st == napi_invalid_arg) ? HK_ERR_INVALID_ARG : HK_ERR_TYPE;
    if (napi_get_last_error_info(env, &info) == napi_ok &&
        info && info->error_message && info->error_message[0]) {
      shell_set_error_ascii(s, rc, info->error_message);
    } else {
      shell_set_error_ascii(s, rc, "N-API operation failed");
    }
  }
  hk_clear_error(s->rt);
  return rc;
}

static inline int32_t fast_unbox_fail(RuntimeShell *s, int32_t rc) {
  hk_clear_error(s->rt);
  shell_clear_error(s);
  return rc;
}

/* Returns the env when the shell is usable on the owner thread, else NULL with *rc set. */
static inline napi_env fast_lane_env(RuntimeShell *s, int32_t *rc) {
  if (!rt_usable(s)) { *rc = HK_ERR_CLOSED; return NULL; }
  int32_t orc = hk_runtime_check_owner(s->rt);
  if (orc != HK_OK) { *rc = orc; return NULL; }
  napi_env env = (napi_env)hk_runtime_napi_env(s->rt);
  if (!env) { *rc = HK_ERR_CLOSED; return NULL; }
  *rc = HK_OK;
  return env;
}

enum { FAST_PRIM_F64 = 0, FAST_PRIM_I32 = 1, FAST_PRIM_BOOL = 2, FAST_PRIM_STR = 3, FAST_PRIM_NULL = 4 };

static int32_t set_prop_prim_unlocked(
    RuntimeShell *s,
    napi_env env,
    ValueShell *obj,
    moonbit_string_t key,
    int kind,
    double d,
    int32_t i,
    moonbit_string_t sv) {
  napi_handle_scope scope = NULL;
  if (napi_open_handle_scope(env, &scope) != napi_ok) return HK_ERR_OOM;
  napi_value o = NULL;
  int32_t rc = unbox_shell_value_napi(s, obj, env, &o);
  if (rc != HK_OK) {
    rc = fast_unbox_fail(s, rc);
  } else {
    size_t klen = mbt_str_len(key);
    napi_value k = NULL;
    napi_value v = NULL;
    napi_status st = napi_create_string_utf16(env, fast_u16_ptr(key, klen), klen, &k);
    if (st == napi_ok) {
      switch (kind) {
        case FAST_PRIM_F64: st = napi_create_double(env, d, &v); break;
        case FAST_PRIM_I32: st = napi_create_int32(env, i, &v); break;
        case FAST_PRIM_BOOL: st = napi_get_boolean(env, i != 0, &v); break;
        case FAST_PRIM_STR: {
          size_t slen = mbt_str_len(sv);
          st = napi_create_string_utf16(env, fast_u16_ptr(sv, slen), slen, &v);
          break;
        }
        default: st = napi_get_null(env, &v); break;
      }
    }
    if (st == napi_ok) st = napi_set_property(env, o, k, v);
    if (st != napi_ok) rc = fast_napi_fail(s, env, st);
  }
  napi_close_handle_scope(env, scope);
  return rc;
}

static int32_t set_prop_prim(
    RuntimeShell *s,
    ValueShell *obj,
    moonbit_string_t key,
    int kind,
    double d,
    int32_t i,
    moonbit_string_t sv) {
  int32_t rc = HK_OK;
  napi_env env = fast_lane_env(s, &rc);
  if (!env) return rc;
  enter_shell_call(s);
  HERMES_WITH_GIL_LEAF_RELEASE({
    rc = set_prop_prim_unlocked(s, env, obj, key, kind, d, i, sv);
  });
  leave_shell_call(s);
  return rc;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_set_prop_f64(
    RuntimeShell *s, ValueShell *obj, moonbit_string_t key, double v) {
  return set_prop_prim(s, obj, key, FAST_PRIM_F64, v, 0, NULL);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_set_prop_i32(
    RuntimeShell *s, ValueShell *obj, moonbit_string_t key, int32_t v) {
  return set_prop_prim(s, obj, key, FAST_PRIM_I32, 0.0, v, NULL);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_set_prop_bool(
    RuntimeShell *s, ValueShell *obj, moonbit_string_t key, int32_t v) {
  return set_prop_prim(s, obj, key, FAST_PRIM_BOOL, 0.0, v, NULL);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_set_prop_str(
    RuntimeShell *s, ValueShell *obj, moonbit_string_t key, moonbit_string_t v) {
  return set_prop_prim(s, obj, key, FAST_PRIM_STR, 0.0, 0, v);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_set_prop_null(
    RuntimeShell *s, ValueShell *obj, moonbit_string_t key) {
  return set_prop_prim(s, obj, key, FAST_PRIM_NULL, 0.0, 0, NULL);
}

/* Reads obj[key]; returns 1 and writes *d / *i only when the result is a JS
 * number. Any failure (closed value, non-object, throwing getter) is swallowed:
 * a pending exception is cleared and the caller's fallback is used. */
static int get_prop_number(
    RuntimeShell *s,
    ValueShell *obj,
    moonbit_string_t key,
    int want_i32,
    double *d,
    int32_t *i) {
  int32_t rc = HK_OK;
  napi_env env = fast_lane_env(s, &rc);
  if (!env) return 0;
  int ok = 0;
  enter_shell_call(s);
  HERMES_WITH_GIL_LEAF_RELEASE({
    napi_handle_scope scope = NULL;
    if (napi_open_handle_scope(env, &scope) == napi_ok) {
      napi_value o = NULL;
      if (unbox_shell_value_napi(s, obj, env, &o) == HK_OK) {
        size_t klen = mbt_str_len(key);
        napi_value k = NULL;
        napi_value res = NULL;
        napi_valuetype vt = napi_undefined;
        if (napi_create_string_utf16(env, fast_u16_ptr(key, klen), klen, &k) == napi_ok &&
            napi_get_property(env, o, k, &res) == napi_ok && res &&
            napi_typeof(env, res, &vt) == napi_ok && vt == napi_number) {
          if (want_i32) {
            ok = napi_get_value_int32(env, res, i) == napi_ok;
          } else {
            ok = napi_get_value_double(env, res, d) == napi_ok;
          }
        } else {
          clear_secondary_napi_exc(env);
        }
      }
      napi_close_handle_scope(env, scope);
    }
  });
  leave_shell_call(s);
  return ok;
}

MOONBIT_FFI_EXPORT double mbt_hermes_get_prop_f64_or(
    RuntimeShell *s, ValueShell *obj, moonbit_string_t key, double fallback) {
  double d = 0.0;
  int32_t unused = 0;
  return get_prop_number(s, obj, key, 0, &d, &unused) ? d : fallback;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_get_prop_i32_or(
    RuntimeShell *s, ValueShell *obj, moonbit_string_t key, int32_t fallback) {
  double unused = 0.0;
  int32_t i = 0;
  return get_prop_number(s, obj, key, 1, &unused, &i) ? i : fallback;
}

/* Fixed-arity call lane: each argument is a double, a MoonBit string or a
 * ValueShell, converted to a napi_value inside the call's handle scope. */
enum { FAST_ARG_F64 = 0, FAST_ARG_STR = 1, FAST_ARG_VAL = 2 };

typedef struct {
  int32_t argc;
  uint8_t kind[4];
  double d[4];
  moonbit_string_t str[4];
  ValueShell *val[4];
} FastCallArgs;

static int32_t call_void_fast_unlocked(
    RuntimeShell *s, napi_env env, ValueShell *fn_val, const FastCallArgs *a) {
  napi_handle_scope scope = NULL;
  if (napi_open_handle_scope(env, &scope) != napi_ok) return HK_ERR_OOM;
  napi_value nfn = NULL;
  napi_value recv = NULL;
  napi_value argv[4] = {NULL, NULL, NULL, NULL};
  int32_t rc = unbox_shell_value_napi(s, fn_val, env, &nfn);
  napi_status st = napi_ok;
  for (int32_t j = 0; rc == HK_OK && st == napi_ok && j < a->argc; ++j) {
    switch (a->kind[j]) {
      case FAST_ARG_F64: st = napi_create_double(env, a->d[j], &argv[j]); break;
      case FAST_ARG_STR: {
        size_t len = mbt_str_len(a->str[j]);
        st = napi_create_string_utf16(env, fast_u16_ptr(a->str[j], len), len, &argv[j]);
        break;
      }
      default: rc = unbox_shell_value_napi(s, a->val[j], env, &argv[j]); break;
    }
  }
  if (rc != HK_OK) {
    rc = fast_unbox_fail(s, rc);
  } else {
    if (st == napi_ok) st = napi_get_undefined(env, &recv);
    if (st == napi_ok) {
      napi_value ignored = NULL;
      st = napi_call_function(env, recv, nfn, (size_t)a->argc, argv, &ignored);
    }
    if (st != napi_ok) rc = fast_napi_fail(s, env, st);
  }
  napi_close_handle_scope(env, scope);
  return rc;
}

static void call_void_fast(RuntimeShell *s, ValueShell *fn_val, const FastCallArgs *a) {
  int32_t rc = HK_OK;
  napi_env env = fast_lane_env(s, &rc);
  if (!env) { set_shell_status(s, rc); return; }
  enter_shell_call(s);
  HERMES_WITH_GIL_CALL_RELEASE({
    rc = call_void_fast_unlocked(s, env, fn_val, a);
  });
  leave_shell_call(s);
  set_shell_status(s, rc);
}

MOONBIT_FFI_EXPORT void mbt_hermes_call_void_f64_2(
    RuntimeShell *s, ValueShell *fn_val, double a0, double a1) {
  FastCallArgs a = {2, {FAST_ARG_F64, FAST_ARG_F64, 0, 0}, {a0, a1, 0.0, 0.0},
                    {NULL, NULL, NULL, NULL}, {NULL, NULL, NULL, NULL}};
  call_void_fast(s, fn_val, &a);
}

MOONBIT_FFI_EXPORT void mbt_hermes_call_void_f64_2_val_2(
    RuntimeShell *s, ValueShell *fn_val, double a0, double a1, ValueShell *a2, ValueShell *a3) {
  FastCallArgs a = {4, {FAST_ARG_F64, FAST_ARG_F64, FAST_ARG_VAL, FAST_ARG_VAL},
                    {a0, a1, 0.0, 0.0}, {NULL, NULL, NULL, NULL}, {NULL, NULL, a2, a3}};
  call_void_fast(s, fn_val, &a);
}

MOONBIT_FFI_EXPORT void mbt_hermes_call_void_str_1(
    RuntimeShell *s, ValueShell *fn_val, moonbit_string_t a0) {
  FastCallArgs a = {1, {FAST_ARG_STR, 0, 0, 0}, {0.0, 0.0, 0.0, 0.0},
                    {a0, NULL, NULL, NULL}, {NULL, NULL, NULL, NULL}};
  call_void_fast(s, fn_val, &a);
}

MOONBIT_FFI_EXPORT void mbt_hermes_call_void_str_2(
    RuntimeShell *s, ValueShell *fn_val, moonbit_string_t a0, moonbit_string_t a1) {
  FastCallArgs a = {2, {FAST_ARG_STR, FAST_ARG_STR, 0, 0}, {0.0, 0.0, 0.0, 0.0},
                    {a0, a1, NULL, NULL}, {NULL, NULL, NULL, NULL}};
  call_void_fast(s, fn_val, &a);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_call_global(
    RuntimeShell *s,
    moonbit_string_t name,
    ValueShell **argv,
    int32_t argc) {
  if (!rt_usable(s)) { set_shell_status(s, HK_ERR_CLOSED); return wrap_value(NULL); }
  if (argc < 0 || (argc > 0 && (!argv || argc > Moonbit_array_length(argv)))) {
    set_shell_status(s, HK_ERR_INVALID_ARG);
    return wrap_value(NULL);
  }
  hk_value *stack_args[16];
  size_t n = (size_t)argc;
  hk_value **raw_args = (n <= 16) ? stack_args : (hk_value **)malloc(n * sizeof(hk_value *));
  if (!raw_args) { set_shell_status(s, HK_ERR_OOM); return wrap_value(NULL); }
  for (size_t i = 0; i < n; ++i) {
    raw_args[i] = argv[i] ? argv[i]->val : NULL;
  }
  hk_value *out = NULL;
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_RELEASE({
    rc = hk_call_global_utf16(
        s->rt, (const uint16_t *)name, mbt_str_len(name), raw_args, n, &out);
  });
  leave_shell_call(s);
  if (raw_args != stack_args) free(raw_args);
  set_shell_status(s, rc);
  return wrap_value(out);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_call_global_0(
    RuntimeShell *s,
    moonbit_string_t name) {
  if (!rt_usable(s)) { set_shell_status(s, HK_ERR_CLOSED); return wrap_value(NULL); }
  hk_value *out = NULL;
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_RELEASE({
    rc = hk_call_global_utf16(
        s->rt, (const uint16_t *)name, mbt_str_len(name), NULL, 0, &out);
  });
  leave_shell_call(s);
  set_shell_status(s, rc);
  return wrap_value(out);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_call_global_1(
    RuntimeShell *s,
    moonbit_string_t name,
    ValueShell *a0) {
  if (!rt_usable(s)) { set_shell_status(s, HK_ERR_CLOSED); return wrap_value(NULL); }
  hk_value *raw_args[1] = { a0 ? a0->val : NULL };
  hk_value *out = NULL;
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_RELEASE({
    rc = hk_call_global_utf16(
        s->rt, (const uint16_t *)name, mbt_str_len(name), raw_args, 1, &out);
  });
  leave_shell_call(s);
  set_shell_status(s, rc);
  return wrap_value(out);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_call_global_2(
    RuntimeShell *s,
    moonbit_string_t name,
    ValueShell *a0,
    ValueShell *a1) {
  if (!rt_usable(s)) { set_shell_status(s, HK_ERR_CLOSED); return wrap_value(NULL); }
  hk_value *raw_args[2] = { a0 ? a0->val : NULL, a1 ? a1->val : NULL };
  hk_value *out = NULL;
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_RELEASE({
    rc = hk_call_global_utf16(
        s->rt, (const uint16_t *)name, mbt_str_len(name), raw_args, 2, &out);
  });
  leave_shell_call(s);
  set_shell_status(s, rc);
  return wrap_value(out);
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_call_global_3(
    RuntimeShell *s,
    moonbit_string_t name,
    ValueShell *a0,
    ValueShell *a1,
    ValueShell *a2) {
  if (!rt_usable(s)) { set_shell_status(s, HK_ERR_CLOSED); return wrap_value(NULL); }
  hk_value *raw_args[3] = {
    a0 ? a0->val : NULL,
    a1 ? a1->val : NULL,
    a2 ? a2->val : NULL
  };
  hk_value *out = NULL;
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_RELEASE({
    rc = hk_call_global_utf16(
        s->rt, (const uint16_t *)name, mbt_str_len(name), raw_args, 3, &out);
  });
  leave_shell_call(s);
  set_shell_status(s, rc);
  return wrap_value(out);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_call_i32_2(
    RuntimeShell *s,
    ValueShell *fn_val,
    int32_t a,
    int32_t b) {
  if (!rt_usable(s)) { set_shell_status(s, HK_ERR_CLOSED); return 0; }
  int32_t out = 0;
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_RELEASE({
    rc = hk_call_i32_2(s->rt, fn_val ? fn_val->val : NULL, a, b, &out);
  });
  leave_shell_call(s);
  set_shell_status(s, rc);
  return out;
}

MOONBIT_FFI_EXPORT moonbit_string_t mbt_hermes_json_stringify(
    RuntimeShell *s,
    ValueShell *val) {
  if (!rt_usable(s)) { set_shell_status(s, HK_ERR_CLOSED); return moonbit_make_string_raw(0); }
  int32_t orc = hk_runtime_check_owner(s->rt);
  if (orc != HK_OK) { set_shell_status(s, orc); return moonbit_make_string_raw(0); }
  napi_env env = (napi_env)hk_runtime_napi_env(s->rt);
  if (!env) { set_shell_status(s, HK_ERR_CLOSED); return moonbit_make_string_raw(0); }
  hk_clear_error(s->rt);
  shell_clear_error(s);

  moonbit_string_t out = NULL;
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_RELEASE({
    napi_handle_scope scope = NULL;
    if (napi_open_handle_scope(env, &scope) != napi_ok) {
      rc = HK_ERR_OOM;
    } else {
      napi_value nv = NULL;
      rc = unbox_shell_value_napi(s, val, env, &nv);
      if (rc == HK_OK) {
        napi_value g = NULL;
        napi_value json_obj = NULL;
        napi_value fn = NULL;
        napi_value res = NULL;
        if (napi_get_global(env, &g) != napi_ok || !g ||
            napi_get_named_property(env, g, "JSON", &json_obj) != napi_ok || !json_obj ||
            napi_get_named_property(env, json_obj, "stringify", &fn) != napi_ok || !fn) {
          rc = status_from_pending_napi_exc(s, env);
        } else if (napi_call_function(env, json_obj, fn, 1, &nv, &res) != napi_ok) {
          rc = status_from_pending_napi_exc(s, env);
        } else if (res) {
          napi_valuetype vt = napi_undefined;
          if (napi_typeof(env, res, &vt) != napi_ok) {
            rc = status_from_pending_napi_exc(s, env);
          } else if (vt == napi_string) {
            size_t str_len = 0;
            if (napi_get_value_string_utf16(env, res, NULL, 0, &str_len) != napi_ok) {
              rc = status_from_pending_napi_exc(s, env);
            } else if (str_len > 0) {
              HERMES_WITH_GIL_HOLD({
                out = moonbit_make_string_raw((int32_t)str_len);
              });
              size_t copied = 0;
              if (napi_get_value_string_utf16(
                      env, res, (char16_t *)out, str_len + 1, &copied) != napi_ok) {
                HERMES_WITH_GIL_HOLD({
                  moonbit_decref(out);
                  out = NULL;
                });
                rc = status_from_pending_napi_exc(s, env);
              } else {
                out[copied <= str_len ? copied : str_len] = 0;
              }
            }
          }
          /* JS `undefined` (or non-string) -> empty string `""` with `HK_OK`. */
        }
      }
      napi_close_handle_scope(env, scope);
    }
  });
  leave_shell_call(s);
  set_shell_status(s, rc);
  return out ? out : moonbit_make_string_raw(0);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_call_global_json(
    RuntimeShell *s,
    moonbit_string_t name,
    moonbit_string_t args_json) {
  if (!rt_usable(s)) {
    set_shell_status(s, HK_ERR_CLOSED);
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
  set_shell_status(s, status);
  return call_code;
}

MOONBIT_FFI_EXPORT ValueShell *mbt_hermes_json_parse(
    RuntimeShell *s,
    moonbit_string_t json) {
  if (!rt_usable(s)) { set_shell_status(s, HK_ERR_CLOSED); return wrap_value(NULL); }
  hk_value *out = NULL;
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_RELEASE({
    rc = hk_json_parse(s->rt, (const uint16_t *)json, mbt_str_len(json), &out);
  });
  leave_shell_call(s);
  set_shell_status(s, rc);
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
    void *drop_cb) {
  if (!s || !s->rt) {
    if (drop_cb) ((mbt_drop_cb_fn)drop_cb)(cb_id);
    set_shell_status(s, HK_ERR_CLOSED);
    return wrap_value(NULL);
  }
  MbtCallbackSlot *slot = (MbtCallbackSlot *)calloc(1, sizeof(MbtCallbackSlot));
  if (!slot) {
    if (drop_cb) ((mbt_drop_cb_fn)drop_cb)(cb_id);
    set_shell_status(s, HK_ERR_OOM);
    return wrap_value(NULL);
  }
  slot->cb_id = cb_id;
  slot->weak_shell_addr = (uint64_t)(uintptr_t)s;
  slot->host_invoke = (mbt_host_invoke_fn)invoke;
  slot->drop_cb = (mbt_drop_cb_fn)drop_cb;

  hk_value *fn_out = NULL;
  int32_t rc = HK_OK;
  HERMES_WITH_GIL_RELEASE({
    rc = hk_create_function_utf16(
        s->rt,
        (const uint16_t *)name,
        mbt_str_len(name),
        c_host_trampoline,
        slot,
        c_slot_finalize,
        &fn_out);
  });
  set_shell_status(s, rc);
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
  if (!slot) {
    if (drop_cb) ((mbt_drop_cb_fn)drop_cb)(cb_id);
    return HK_ERR_OOM;
  }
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
  if (!slot) {
    if (drop_cb) ((mbt_drop_cb_fn)drop_cb)(cb_id);
    return HK_ERR_OOM;
  }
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
  if (!slot) {
    if (drop_cb) ((mbt_drop_cb_fn)drop_cb)(cb_id);
    return HK_ERR_OOM;
  }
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

/* Short-string lane: one N-API string read into a stack buffer, then a single
 * exact-size MoonBit allocation. Strings that fill the buffer fall back to the
 * length query + in-place copy below. */
#define MBT_CTX_STR_INLINE 128

MOONBIT_FFI_EXPORT moonbit_string_t mbt_hermes_ctx_arg_string(uint64_t ctx, int32_t idx) {
  hk_call_context *c = (hk_call_context *)(uintptr_t)ctx;
  uint16_t inline_buf[MBT_CTX_STR_INLINE];
  size_t got = 0;
  if (hk_call_arg_copy_utf16(c, (size_t)idx, inline_buf, MBT_CTX_STR_INLINE, &got) != HK_OK) {
    return moonbit_make_string_raw(0);
  }
  if (got + 1 < MBT_CTX_STR_INLINE) {
    /* Not truncated: `got` is the full UTF-16 length. */
    moonbit_string_t s = moonbit_make_string_raw((int32_t)got);
    if (got) memcpy(s, inline_buf, got * sizeof(uint16_t));
    return s;
  }
  size_t len = 0;
  if (hk_call_arg_utf16_len(c, (size_t)idx, &len) != HK_OK || len == 0) {
    return moonbit_make_string_raw(0);
  }
  /* `moonbit_make_string_raw(len)` allocates `len + 1` uint16_t units so
   * `hk_call_arg_copy_utf16` writes directly in-place with zero stack/heap bounce. */
  moonbit_string_t out = moonbit_make_string_raw((int32_t)len);
  size_t copied = 0;
  if (hk_call_arg_copy_utf16(c, (size_t)idx, (uint16_t *)out, len + 1, &copied) != HK_OK) {
    moonbit_decref(out);
    return moonbit_make_string_raw(0);
  }
  out[copied <= len ? copied : len] = 0;
  return out;
}

MOONBIT_FFI_EXPORT moonbit_bytes_t mbt_hermes_ctx_arg_bytes(uint64_t ctx, int32_t idx) {
  const uint8_t *ptr = NULL;
  size_t len = 0;
  if (hk_call_arg_bytes_view((hk_call_context *)(uintptr_t)ctx, (size_t)idx, &ptr, &len) !=
      HK_OK || len == 0) {
    return moonbit_make_bytes(0, 0);
  }
  if (len > (size_t)INT32_MAX) {
    return moonbit_make_bytes(0, 0);
  }
  moonbit_bytes_t out = ptr ? moonbit_make_bytes_raw((int32_t)len) : moonbit_make_bytes((int32_t)len, 0);
  if (ptr) memcpy(out, ptr, len);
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
  if (len > (size_t)INT32_MAX) return -1;
  return (int32_t)len;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_ctx_arg_bytes_raw_view(
    uint64_t ctx,
    int32_t idx) {
  const uint8_t *ptr = NULL;
  size_t len = 0;
  int32_t rc = hk_call_arg_bytes_view(
      (hk_call_context *)(uintptr_t)ctx, (size_t)idx, &ptr, &len);
  if (rc != HK_OK) return rc;
  if (len > (size_t)INT32_MAX) return HK_ERR_INVALID_ARG;
  g_tls_raw_ptr = (uint64_t)(uintptr_t)ptr;
  g_tls_aux_status = (int32_t)len;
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
  size_t dst_total = dst ? (size_t)Moonbit_array_length(dst) : 0;
  return view_copy_bytes_out(ptr, len, src_offset, dst, dst_total, dst_offset, byte_len);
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
  size_t dst_elems = dst ? (size_t)Moonbit_array_length(dst) : 0;
  return view_copy_f32_out(ptr, len, src_byte_offset, dst, dst_elems, dst_offset, count);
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
  size_t src_elems = src ? (size_t)Moonbit_array_length(src) : 0;
  return view_copy_f32_in(ptr, len, dst_byte_offset, src, src_elems, src_offset, count);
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
  if (count < 0 || (count > 0 && (!vals || count > Moonbit_array_length(vals)))) {
    return HK_ERR_INVALID_ARG;
  }
  return hk_call_return_f64_array(
      (hk_call_context *)(uintptr_t)ctx, count > 0 ? vals : NULL, (size_t)count);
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

MOONBIT_FFI_EXPORT int32_t mbt_hermes_ctx_ret_bytes_slice(
    uint64_t ctx,
    moonbit_bytes_t b,
    int32_t offset,
    int32_t slice_len) {
  size_t total = mbt_bytes_len(b);
  if (offset < 0 || slice_len < 0 || (size_t)offset > total ||
      (size_t)slice_len > total - (size_t)offset) {
    return HK_ERR_INVALID_ARG;
  }
  return hk_call_return_bytes(
      (hk_call_context *)(uintptr_t)ctx,
      (const uint8_t *)b + (size_t)offset,
      (size_t)slice_len);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_ctx_ret_external_bytes(uint64_t ctx, moonbit_bytes_t b) {
  size_t n = mbt_bytes_len(b);
  if (n == 0 || Moonbit_rc_count(Moonbit_object_header(b)) < 0) {
    return hk_call_return_bytes((hk_call_context *)(uintptr_t)ctx, b, n);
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

static int32_t write_raw_file(
    moonbit_bytes_t path_utf8,
    const uint8_t *data,
    size_t n) {
  char path_stack[512];
  char *path = bytes_to_cstr_temp(path_utf8, path_stack, sizeof(path_stack));
#ifdef _WIN32
  wchar_t *wpath = utf8_to_wide_alloc(path);
  if (path != path_stack) free(path);
  if (!wpath) return -1;
  HANDLE hf = CreateFileW(wpath, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
  free(wpath);
  if (hf == INVALID_HANDLE_VALUE) return -1;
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

MOONBIT_FFI_EXPORT int32_t mbt_hermes_write_file(
    moonbit_bytes_t path_utf8,
    moonbit_bytes_t data) {
  return write_raw_file(path_utf8, (const uint8_t *)data, mbt_bytes_len(data));
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_hbc_write_file(
    HbcShell *hbc,
    moonbit_bytes_t path_utf8) {
  if (!hbc || !hbc->shared || (!hbc->shared->data && hbc->shared->len > 0)) {
    return -1;
  }
  return write_raw_file(path_utf8, hbc->shared->data, hbc->shared->len);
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
    moonbit_bytes_t fb = moonbit_make_bytes_raw(1);
    fb[0] = '.';
    return fb;
  }
  while (wlen > 1 && (wbuf[wlen - 1] == L'\\' || wbuf[wlen - 1] == L'/')) {
    wlen -= 1;
  }
  wbuf[wlen] = 0;
  int u8len = WideCharToMultiByte(CP_UTF8, 0, wbuf, (int)wlen, NULL, 0, NULL, NULL);
  if (u8len <= 0) return moonbit_make_bytes(0, 0);
  moonbit_bytes_t out = moonbit_make_bytes_raw(u8len);
  WideCharToMultiByte(CP_UTF8, 0, wbuf, (int)wlen, (char *)out, u8len, NULL, NULL);
  return out;
#else
  const char *td = getenv("TMPDIR");
  if (!td || !td[0]) td = "/tmp";
  size_t len = strlen(td);
  while (len > 1 && td[len - 1] == '/') len -= 1;
  moonbit_bytes_t out = moonbit_make_bytes_raw((int32_t)len);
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
  moonbit_bytes_t out = moonbit_make_bytes_raw(u8len);
  WideCharToMultiByte(CP_UTF8, 0, wbuf, (int)wlen, (char *)out, u8len, NULL, NULL);
  return out;
#elif defined(__APPLE__)
  char stack_buf[1024];
  uint32_t sz = (uint32_t)sizeof(stack_buf);
  if (_NSGetExecutablePath(stack_buf, &sz) == 0) {
    size_t len = strlen(stack_buf);
    if (len == 0) return moonbit_make_bytes(0, 0);
    moonbit_bytes_t out = moonbit_make_bytes_raw((int32_t)len);
    memcpy(out, stack_buf, len);
    return out;
  }
  char *dyn = (char *)malloc(sz);
  if (dyn && _NSGetExecutablePath(dyn, &sz) == 0) {
    size_t len = strlen(dyn);
    if (len == 0) {
      free(dyn);
      return moonbit_make_bytes(0, 0);
    }
    moonbit_bytes_t out = moonbit_make_bytes_raw((int32_t)len);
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
  moonbit_bytes_t out = moonbit_make_bytes_raw((int32_t)n);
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
    int32_t len) {
  g_tls_aux_status = 0;
  if (offset < 0 || len < 0) return moonbit_make_bytes(0, 0);
  if (len == 0) {
    g_tls_aux_status = 1;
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
  moonbit_bytes_t out = moonbit_make_bytes_raw(len);
  size_t done = 0;
  while (done < (size_t)len) {
    DWORD got = 0;
    if (!ReadFile(hf, out + done, (DWORD)((size_t)len - done), &got, NULL) || got == 0) {
      CloseHandle(hf);
      moonbit_decref(out);
      return moonbit_make_bytes(0, 0);
    }
    done += (size_t)got;
  }
  CloseHandle(hf);
  g_tls_aux_status = 1;
  return out;
#else
  int fd = open(path, O_RDONLY);
  if (path != path_stack) free(path);
  if (fd < 0) return moonbit_make_bytes(0, 0);
  moonbit_bytes_t out = moonbit_make_bytes_raw(len);
  size_t done = 0;
  while (done < (size_t)len) {
    ssize_t r = pread(fd, out + done, (size_t)len - done, (off_t)(offset + (int64_t)done));
    if (r <= 0) {
      close(fd);
      moonbit_decref(out);
      return moonbit_make_bytes(0, 0);
    }
    done += (size_t)r;
  }
  close(fd);
  g_tls_aux_status = 1;
  return out;
#endif
}

MOONBIT_FFI_EXPORT moonbit_bytes_t mbt_hermes_read_file_bytes(moonbit_bytes_t path_utf8) {
  g_tls_aux_status = 0;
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
  LARGE_INTEGER fsz;
  if (!GetFileSizeEx(hf, &fsz) || fsz.QuadPart < 0 || fsz.QuadPart > (int64_t)INT32_MAX) {
    CloseHandle(hf);
    return moonbit_make_bytes(0, 0);
  }
  int32_t total = (int32_t)fsz.QuadPart;
  if (total == 0) {
    CloseHandle(hf);
    g_tls_aux_status = 1;
    return moonbit_make_bytes(0, 0);
  }
  moonbit_bytes_t out = moonbit_make_bytes_raw(total);
  size_t done = 0;
  while (done < (size_t)total) {
    DWORD got = 0;
    if (!ReadFile(hf, out + done, (DWORD)((size_t)total - done), &got, NULL) || got == 0) {
      CloseHandle(hf);
      moonbit_decref(out);
      return moonbit_make_bytes(0, 0);
    }
    done += (size_t)got;
  }
  CloseHandle(hf);
  g_tls_aux_status = 1;
  return out;
#else
  int fd = open(path, O_RDONLY);
  if (path != path_stack) free(path);
  if (fd < 0) return moonbit_make_bytes(0, 0);
  struct stat st;
  if (fstat(fd, &st) != 0 || st.st_size < 0 || (uint64_t)st.st_size > (uint64_t)INT32_MAX) {
    close(fd);
    return moonbit_make_bytes(0, 0);
  }
  int32_t total = (int32_t)st.st_size;
  if (total == 0) {
    close(fd);
    g_tls_aux_status = 1;
    return moonbit_make_bytes(0, 0);
  }
  moonbit_bytes_t out = moonbit_make_bytes_raw(total);
  size_t done = 0;
  while (done < (size_t)total) {
    ssize_t r = read(fd, out + done, (size_t)total - done);
    if (r <= 0) {
      close(fd);
      moonbit_decref(out);
      return moonbit_make_bytes(0, 0);
    }
    done += (size_t)r;
  }
  close(fd);
  g_tls_aux_status = 1;
  return out;
#endif
}

MOONBIT_FFI_EXPORT void mbt_hermes_sleep_ms(int32_t ms) {
  if (ms <= 0) return;
#ifdef _WIN32
  Sleep((DWORD)ms);
#else
  usleep((useconds_t)ms * 1000u);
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
    moonbit_bytes_t magic_bytes) {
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
  g_tls_i64_slots[0] = man_off;
  g_tls_i64_slots[1] = man_sz;
  g_tls_i64_slots[2] = hbc_off;
  g_tls_i64_slots[3] = hbc_sz;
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
    moonbit_bytes_t magic_bytes) {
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

  g_tls_i64_slots[0] = man_off;
  g_tls_i64_slots[1] = (int64_t)man_len;
  g_tls_i64_slots[2] = hbc_off;
  g_tls_i64_slots[3] = (int64_t)hbc_len;
  return 0;
}

/* --- Heap Telemetry, Sampling Profiler & CDPAgent FFI -------------------- */

MOONBIT_FFI_EXPORT int32_t mbt_hermes_heap_info(
    RuntimeShell *s,
    int32_t include_expensive) {
  if (!rt_usable(s)) return HK_ERR_CLOSED;
  hk_heap_info info;
  memset(&info, 0, sizeof(info));
  int32_t rc = HK_OK;
  HERMES_WITH_GIL_RELEASE({
    rc = hk_get_heap_info(s->rt, include_expensive, &info);
  });
  if (rc == HK_OK) {
    g_tls_u64_slots[0] = info.allocated_bytes;
    g_tls_u64_slots[1] = info.heap_size_bytes;
    g_tls_u64_slots[2] = info.total_allocated_bytes;
    g_tls_u64_slots[3] = info.peak_allocated_bytes;
    g_tls_u64_slots[4] = info.peak_live_after_gc_bytes;
    g_tls_u64_slots[5] = info.external_bytes;
    g_tls_u64_slots[6] = info.malloc_size_estimate;
    g_tls_u64_slots[7] = info.num_collections;
  }
  return rc;
}

MOONBIT_FFI_EXPORT moonbit_bytes_t mbt_hermes_heap_info_json(
    RuntimeShell *s,
    int32_t include_expensive) {
  if (!rt_usable(s)) {
    set_shell_status(s, HK_ERR_CLOSED);
    return moonbit_make_bytes(0, 0);
  }
  uint8_t *json_ptr = NULL;
  size_t json_len = 0;
  int32_t rc = HK_OK;
  HERMES_WITH_GIL_RELEASE({
    rc = hk_get_heap_info_json(s->rt, include_expensive, &json_ptr, &json_len);
  });
  set_shell_status(s, rc);
  if (rc != HK_OK || !json_ptr || json_len == 0) {
    if (json_ptr) hk_free_bytes(json_ptr);
    return moonbit_make_bytes(0, 0);
  }
  moonbit_bytes_t out = moonbit_make_bytes_raw((int32_t)json_len);
  memcpy(out, json_ptr, json_len);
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
    int32_t capture_numeric) {
  if (!rt_usable(s)) {
    set_shell_status(s, HK_ERR_CLOSED);
    return moonbit_make_bytes(0, 0);
  }
  uint8_t *json_ptr = NULL;
  size_t json_len = 0;
  int32_t rc = HK_OK;
  HERMES_WITH_GIL_RELEASE({
    rc = hk_create_heap_snapshot_bytes(s->rt, capture_numeric, &json_ptr, &json_len);
  });
  set_shell_status(s, rc);
  if (rc != HK_OK || !json_ptr || json_len == 0) {
    if (json_ptr) hk_free_bytes(json_ptr);
    return moonbit_make_bytes(0, 0);
  }
  moonbit_bytes_t out = moonbit_make_bytes_raw((int32_t)json_len);
  memcpy(out, json_ptr, json_len);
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
    RuntimeShell *s) {
  if (!rt_usable(s)) {
    set_shell_status(s, HK_ERR_CLOSED);
    return moonbit_make_bytes(0, 0);
  }
  uint8_t *json_ptr = NULL;
  size_t json_len = 0;
  int32_t rc = HK_OK;
  HERMES_WITH_GIL_RELEASE({
    rc = hk_sampling_profiler_disable_and_dump(s->rt, &json_ptr, &json_len);
  });
  set_shell_status(s, rc);
  if (rc != HK_OK || !json_ptr || json_len == 0) {
    if (json_ptr) hk_free_bytes(json_ptr);
    return moonbit_make_bytes(0, 0);
  }
  moonbit_bytes_t out = moonbit_make_bytes_raw((int32_t)json_len);
  memcpy(out, json_ptr, json_len);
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
  moonbit_bytes_t out = moonbit_make_bytes_raw(len);
  memcpy(out, (const void *)(uintptr_t)ptr, (size_t)len);
  return out;
}

MOONBIT_FFI_EXPORT CdpShell *mbt_hermes_cdp_null_box(void) {
  return wrap_cdp(NULL, NULL);
}

MOONBIT_FFI_EXPORT CdpStateShell *mbt_hermes_cdp_state_null_box(void) {
  return wrap_cdp_state(NULL);
}

MOONBIT_FFI_EXPORT CdpShell *mbt_hermes_cdp_new(
    RuntimeShell *s,
    int32_t context_id,
    CdpStateShell *state_opt,
    int32_t has_state,
    int32_t cb_id,
    void *invoke_msg,
    void *drop_cb) {
  if (!rt_usable(s)) {
    if (drop_cb) ((mbt_drop_cb_fn)drop_cb)(cb_id);
    set_shell_status(s, HK_ERR_CLOSED);
    return wrap_cdp(NULL, NULL);
  }
  if (hk_runtime_check_owner(s->rt) == HK_OK) {
    drain_orphaned_cdps_on_owner(s);
  }
  CdpMsgCtx *ctx = (CdpMsgCtx *)malloc(sizeof(CdpMsgCtx));
  if (!ctx) {
    if (drop_cb) ((mbt_drop_cb_fn)drop_cb)(cb_id);
    set_shell_status(s, HK_ERR_OOM);
    return wrap_cdp(NULL, NULL);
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
  set_shell_status(s, rc);
  return wrap_cdp(cdp, cdp ? s : NULL);
}

MOONBIT_FFI_EXPORT void mbt_hermes_cdp_close(CdpShell *cs) {
  if (!cs || !cs->cdp) return;
  hk_cdp_session *c = cs->cdp;
  RuntimeShell *rs = cs->rt_shell;
  cs->cdp = NULL;
  cs->rt_shell = NULL;
  close_or_stash_cdp(c, rs);
  if (rs) {
    moonbit_decref(rs);
  }
  if (safepoint_has_pending() && g_cb_depth == 0 && g_in_mbt_finalizer == 0) {
    HERMES_WITH_GIL_RELEASE({});
  }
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

MOONBIT_FFI_EXPORT int32_t mbt_hermes_cdp_handle_command_slice(
    CdpShell *cs,
    moonbit_bytes_t json_utf8,
    int32_t offset,
    int32_t len) {
  if (!cs || !cs->cdp) return HK_ERR_CLOSED;
  size_t total = mbt_bytes_len(json_utf8);
  if (offset < 0 || len < 0 || (size_t)offset > total ||
      (size_t)len > total - (size_t)offset) {
    return HK_ERR_INVALID_ARG;
  }
  int32_t rc = HK_OK;
  const char *ptr = (const char *)(json_utf8 + (size_t)offset);
  HERMES_WITH_GIL_RELEASE({
    rc = hk_cdp_handle_command(cs->cdp, ptr, (size_t)len);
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
    RuntimeShell *s,
    CdpShell *cs) {
  if (!rt_usable(s) || !cs || !cs->cdp) {
    set_shell_status(s, HK_ERR_CLOSED);
    return 0;
  }
  int32_t ran = 0;
  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_RELEASE({
    rc = hk_cdp_service_tasks(cs->cdp, &ran);
  });
  leave_shell_call(s);
  set_shell_status(s, rc);
  return ran;
}

MOONBIT_FFI_EXPORT CdpStateShell *mbt_hermes_cdp_extract_state(
    RuntimeShell *s,
    CdpShell *cs) {
  if (!cs || !cs->cdp) {
    set_shell_status(s, HK_ERR_CLOSED);
    return wrap_cdp_state(NULL);
  }
  hk_cdp_state *st = NULL;
  int32_t rc = HK_OK;
  HERMES_WITH_GIL_RELEASE({
    rc = hk_cdp_extract_state(cs->cdp, &st);
  });
  set_shell_status(s, rc);
  return wrap_cdp_state(st);
}

/* --- Native C11 Define-If-Missing Web / Byte Primitives ------------------ */

static int is_ascii_ws_u16(uint16_t c) {
  return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f';
}

static int b64_decode_char(uint16_t c) {
  if (c >= 'A' && c <= 'Z') return (int)(c - 'A');
  if (c >= 'a' && c <= 'z') return (int)(c - 'a' + 26);
  if (c >= '0' && c <= '9') return (int)(c - '0' + 52);
  if (c == '+') return 62;
  if (c == '/') return 63;
  return -1;
}

static int hex_nibble(uint16_t c) {
  if (c >= '0' && c <= '9') return (int)(c - '0');
  if (c >= 'a' && c <= 'f') return (int)(c - 'a' + 10);
  if (c >= 'A' && c <= 'F') return (int)(c - 'A' + 10);
  return -1;
}

static size_t typedarray_elem_size(napi_typedarray_type t) {
  switch (t) {
    case napi_int8_array:
    case napi_uint8_array:
    case napi_uint8_clamped_array:
      return 1;
    case napi_int16_array:
    case napi_uint16_array:
      return 2;
    case napi_int32_array:
    case napi_uint32_array:
    case napi_float32_array:
      return 4;
    case napi_float64_array:
    case napi_bigint64_array:
    case napi_biguint64_array:
      return 8;
    default:
      return 1;
  }
}

static int napi_has_own_utf8(napi_env env, napi_value obj, const char *name) {
  napi_value key = NULL;
  if (napi_create_string_utf8(env, name, NAPI_AUTO_LENGTH, &key) != napi_ok || !key) {
    return 0;
  }
  bool has = false;
  if (napi_has_own_property(env, obj, key, &has) != napi_ok) {
    return 0;
  }
  return has ? 1 : 0;
}

static void napi_define_method_if_missing(
    napi_env env,
    napi_value obj,
    const char *name,
    napi_callback cb) {
  if (!obj || napi_has_own_utf8(env, obj, name)) return;
  napi_property_descriptor desc = {
      name,
      NULL,
      cb,
      NULL,
      NULL,
      NULL,
      (napi_property_attributes)(napi_writable | napi_configurable),
      NULL};
  napi_define_properties(env, obj, 1, &desc);
}

static void napi_define_value_if_missing(
    napi_env env,
    napi_value obj,
    const char *name,
    napi_value val) {
  if (!obj || !val || napi_has_own_utf8(env, obj, name)) return;
  napi_property_descriptor desc = {
      name,
      NULL,
      NULL,
      NULL,
      NULL,
      val,
      (napi_property_attributes)(napi_writable | napi_configurable),
      NULL};
  napi_define_properties(env, obj, 1, &desc);
}

static int read_js_string_u16(
    napi_env env,
    napi_value str_val,
    uint16_t *stack_buf,
    size_t stack_cap,
    uint16_t **out_buf,
    size_t *out_len) {
  size_t len = 0;
  if (napi_get_value_string_utf16(env, str_val, NULL, 0, &len) != napi_ok) {
    return 0;
  }
  uint16_t *buf = (len + 1 <= stack_cap)
      ? stack_buf
      : (uint16_t *)malloc((len + 1) * sizeof(uint16_t));
  if (!buf) return 0;
  size_t copied = 0;
  if (napi_get_value_string_utf16(env, str_val, (char16_t *)buf, len + 1, &copied) != napi_ok) {
    if (buf != stack_buf) free(buf);
    return 0;
  }
  *out_buf = buf;
  *out_len = copied;
  return 1;
}

static int decode_b64_u16_validate(const uint16_t *src, size_t len, size_t *out_byte_len) {
  size_t data_count = 0;
  size_t eq_count = 0;
  int saw_eq = 0;
  for (size_t i = 0; i < len; ++i) {
    uint16_t c = src[i];
    if (is_ascii_ws_u16(c)) continue;
    if (c == '=') {
      saw_eq = 1;
      eq_count += 1;
      if (eq_count > 2) return 0;
      continue;
    }
    if (saw_eq) return 0;
    if (b64_decode_char(c) < 0) return 0;
    data_count += 1;
  }
  if (saw_eq) {
    if ((data_count + eq_count) % 4 != 0) return 0;
  } else {
    if ((data_count % 4) == 1) return 0;
  }
  size_t rem = data_count % 4;
  *out_byte_len = (data_count / 4) * 3 + (rem == 2 ? 1u : (rem == 3 ? 2u : 0u));
  return 1;
}

static void decode_b64_u16_write(const uint16_t *src, size_t len, uint8_t *dst) {
  uint32_t acc = 0;
  int bits = 0;
  size_t out_i = 0;
  for (size_t i = 0; i < len; ++i) {
    uint16_t c = src[i];
    if (is_ascii_ws_u16(c) || c == '=') continue;
    int v = b64_decode_char(c);
    acc = (acc << 6) | (uint32_t)v;
    bits += 6;
    if (bits >= 8) {
      bits -= 8;
      dst[out_i++] = (uint8_t)((acc >> bits) & 0xFFu);
    }
  }
}

static void encode_b64_bytes(const uint8_t *src, size_t len, char *dst) {
  static const char tbl[] =
      "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
  size_t i = 0;
  size_t o = 0;
  while (i + 3 <= len) {
    uint32_t n = ((uint32_t)src[i] << 16) | ((uint32_t)src[i + 1] << 8) | (uint32_t)src[i + 2];
    dst[o++] = tbl[(n >> 18) & 0x3Fu];
    dst[o++] = tbl[(n >> 12) & 0x3Fu];
    dst[o++] = tbl[(n >> 6) & 0x3Fu];
    dst[o++] = tbl[n & 0x3Fu];
    i += 3;
  }
  size_t rem = len - i;
  if (rem == 1) {
    uint32_t n = (uint32_t)src[i] << 16;
    dst[o++] = tbl[(n >> 18) & 0x3Fu];
    dst[o++] = tbl[(n >> 12) & 0x3Fu];
    dst[o++] = '=';
    dst[o++] = '=';
  } else if (rem == 2) {
    uint32_t n = ((uint32_t)src[i] << 16) | ((uint32_t)src[i + 1] << 8);
    dst[o++] = tbl[(n >> 18) & 0x3Fu];
    dst[o++] = tbl[(n >> 12) & 0x3Fu];
    dst[o++] = tbl[(n >> 6) & 0x3Fu];
    dst[o++] = '=';
  }
}

static int get_u8_info(
    napi_env env,
    napi_value val,
    uint8_t **out_ptr,
    size_t *out_len) {
  bool is_ta = false;
  if (napi_is_typedarray(env, val, &is_ta) != napi_ok || !is_ta) {
    return 0;
  }
  napi_typedarray_type ta_type = napi_uint8_array;
  size_t elem_len = 0;
  void *data = NULL;
  napi_value ab = NULL;
  size_t byte_off = 0;
  if (napi_get_typedarray_info(env, val, &ta_type, &elem_len, &data, &ab, &byte_off) != napi_ok) {
    return 0;
  }
  if (ta_type != napi_uint8_array) {
    return 0;
  }
  bool detached = false;
  if (ab && napi_is_detached_arraybuffer(env, ab, &detached) == napi_ok && detached) {
    return 0;
  }
  *out_ptr = (uint8_t *)data;
  *out_len = elem_len;
  return 1;
}

static int get_buffer_source_info(
    napi_env env,
    napi_value val,
    const uint8_t **out_ptr,
    size_t *out_byte_len) {
  bool is_ta = false;
  if (napi_is_typedarray(env, val, &is_ta) == napi_ok && is_ta) {
    napi_typedarray_type ta_type = napi_uint8_array;
    size_t elem_len = 0;
    void *data = NULL;
    napi_value ab = NULL;
    size_t byte_off = 0;
    if (napi_get_typedarray_info(env, val, &ta_type, &elem_len, &data, &ab, &byte_off) != napi_ok) {
      return 0;
    }
    bool detached = false;
    if (ab && napi_is_detached_arraybuffer(env, ab, &detached) == napi_ok && detached) {
      return 0;
    }
    *out_ptr = (const uint8_t *)data;
    *out_byte_len = elem_len * typedarray_elem_size(ta_type);
    return 1;
  }
  bool is_ab = false;
  if (napi_is_arraybuffer(env, val, &is_ab) == napi_ok && is_ab) {
    bool detached = false;
    if (napi_is_detached_arraybuffer(env, val, &detached) == napi_ok && detached) {
      return 0;
    }
    void *data = NULL;
    size_t byte_len = 0;
    if (napi_get_arraybuffer_info(env, val, &data, &byte_len) != napi_ok) {
      return 0;
    }
    *out_ptr = (const uint8_t *)data;
    *out_byte_len = byte_len;
    return 1;
  }
  bool is_dv = false;
  if (napi_is_dataview(env, val, &is_dv) == napi_ok && is_dv) {
    void *data = NULL;
    size_t byte_len = 0;
    napi_value ab = NULL;
    size_t byte_off = 0;
    if (napi_get_dataview_info(env, val, &byte_len, &data, &ab, &byte_off) != napi_ok) {
      return 0;
    }
    bool detached = false;
    if (ab && napi_is_detached_arraybuffer(env, ab, &detached) == napi_ok && detached) {
      return 0;
    }
    *out_ptr = (const uint8_t *)data;
    *out_byte_len = byte_len;
    return 1;
  }
  return 0;
}

static napi_value c_u8_from_base64(napi_env env, napi_callback_info info) {
  size_t argc = 1;
  napi_value arg0 = NULL;
  napi_get_cb_info(env, info, &argc, &arg0, NULL, NULL);
  napi_valuetype vt = napi_undefined;
  if (argc < 1 || !arg0 || napi_typeof(env, arg0, &vt) != napi_ok || vt != napi_string) {
    napi_throw_type_error(env, "ERR_INVALID_ARG", "Uint8Array.fromBase64 requires a string");
    return NULL;
  }
  uint16_t stack_src[256];
  uint16_t *src = NULL;
  size_t src_len = 0;
  if (!read_js_string_u16(env, arg0, stack_src, 256, &src, &src_len)) {
    napi_throw_error(env, "ERR_OOM", "failed to read base64 string");
    return NULL;
  }
  size_t out_len = 0;
  int ok = decode_b64_u16_validate(src, src_len, &out_len);
  if (!ok) {
    if (src != stack_src) free(src);
    napi_throw_type_error(env, "ERR_INVALID_BASE64", "Invalid base64 string");
    return NULL;
  }
  void *ab_data = NULL;
  napi_value ab = NULL;
  if (napi_create_arraybuffer(env, out_len, &ab_data, &ab) != napi_ok || !ab) {
    if (src != stack_src) free(src);
    napi_throw_error(env, "ERR_ALLOC", "failed to allocate ArrayBuffer");
    return NULL;
  }
  if (out_len > 0 && ab_data) {
    decode_b64_u16_write(src, src_len, (uint8_t *)ab_data);
  }
  if (src != stack_src) free(src);
  napi_value u8 = NULL;
  if (napi_create_typedarray(env, napi_uint8_array, out_len, ab, 0, &u8) != napi_ok) {
    napi_throw_error(env, "ERR_ALLOC", "failed to create Uint8Array");
    return NULL;
  }
  return u8;
}

static napi_value c_u8_to_base64(napi_env env, napi_callback_info info) {
  size_t argc = 0;
  napi_value this_arg = NULL;
  napi_get_cb_info(env, info, &argc, NULL, &this_arg, NULL);
  uint8_t *data = NULL;
  size_t len = 0;
  if (!this_arg || !get_u8_info(env, this_arg, &data, &len)) {
    napi_throw_type_error(env, "ERR_INVALID_THIS", "Uint8Array.prototype.toBase64 requires a Uint8Array");
    return NULL;
  }
  size_t out_len = ((len + 2u) / 3u) * 4u;
  char stack_out[512];
  char *out = (out_len <= sizeof(stack_out)) ? stack_out : (char *)malloc(out_len > 0 ? out_len : 1);
  if (!out) {
    napi_throw_error(env, "ERR_OOM", "out of memory");
    return NULL;
  }
  if (len > 0 && data) {
    encode_b64_bytes(data, len, out);
  }
  napi_value res = NULL;
  napi_create_string_utf8(env, out_len > 0 ? out : "", out_len, &res);
  if (out != stack_out) free(out);
  return res;
}

static napi_value c_u8_from_hex(napi_env env, napi_callback_info info) {
  size_t argc = 1;
  napi_value arg0 = NULL;
  napi_get_cb_info(env, info, &argc, &arg0, NULL, NULL);
  napi_valuetype vt = napi_undefined;
  if (argc < 1 || !arg0 || napi_typeof(env, arg0, &vt) != napi_ok || vt != napi_string) {
    napi_throw_type_error(env, "ERR_INVALID_ARG", "Uint8Array.fromHex requires a string");
    return NULL;
  }
  uint16_t stack_src[256];
  uint16_t *src = NULL;
  size_t src_len = 0;
  if (!read_js_string_u16(env, arg0, stack_src, 256, &src, &src_len)) {
    napi_throw_error(env, "ERR_OOM", "failed to read hex string");
    return NULL;
  }
  size_t nib_count = 0;
  for (size_t i = 0; i < src_len; ++i) {
    if (is_ascii_ws_u16(src[i])) continue;
    if (hex_nibble(src[i]) < 0) {
      if (src != stack_src) free(src);
      napi_throw_type_error(env, "ERR_INVALID_HEX", "Invalid character in hex string");
      return NULL;
    }
    nib_count += 1;
  }
  if ((nib_count & 1u) != 0) {
    if (src != stack_src) free(src);
    napi_throw_type_error(env, "ERR_INVALID_HEX", "Hex string must have an even length");
    return NULL;
  }
  size_t out_len = nib_count / 2u;
  void *ab_data = NULL;
  napi_value ab = NULL;
  if (napi_create_arraybuffer(env, out_len, &ab_data, &ab) != napi_ok || !ab) {
    if (src != stack_src) free(src);
    napi_throw_error(env, "ERR_ALLOC", "failed to allocate ArrayBuffer");
    return NULL;
  }
  if (out_len > 0 && ab_data) {
    uint8_t *dst = (uint8_t *)ab_data;
    int hi = -1;
    size_t di = 0;
    for (size_t i = 0; i < src_len; ++i) {
      if (is_ascii_ws_u16(src[i])) continue;
      int nib = hex_nibble(src[i]);
      if (hi < 0) {
        hi = nib;
      } else {
        dst[di++] = (uint8_t)((hi << 4) | nib);
        hi = -1;
      }
    }
  }
  if (src != stack_src) free(src);
  napi_value u8 = NULL;
  if (napi_create_typedarray(env, napi_uint8_array, out_len, ab, 0, &u8) != napi_ok) {
    napi_throw_error(env, "ERR_ALLOC", "failed to create Uint8Array");
    return NULL;
  }
  return u8;
}

static napi_value c_u8_to_hex(napi_env env, napi_callback_info info) {
  static const char hex_tbl[] = "0123456789abcdef";
  size_t argc = 0;
  napi_value this_arg = NULL;
  napi_get_cb_info(env, info, &argc, NULL, &this_arg, NULL);
  uint8_t *data = NULL;
  size_t len = 0;
  if (!this_arg || !get_u8_info(env, this_arg, &data, &len)) {
    napi_throw_type_error(env, "ERR_INVALID_THIS", "Uint8Array.prototype.toHex requires a Uint8Array");
    return NULL;
  }
  size_t out_len = len * 2u;
  char stack_out[512];
  char *out = (out_len <= sizeof(stack_out)) ? stack_out : (char *)malloc(out_len > 0 ? out_len : 1);
  if (!out) {
    napi_throw_error(env, "ERR_OOM", "out of memory");
    return NULL;
  }
  for (size_t i = 0; i < len; ++i) {
    out[i * 2u] = hex_tbl[(data[i] >> 4) & 0x0Fu];
    out[i * 2u + 1u] = hex_tbl[data[i] & 0x0Fu];
  }
  napi_value res = NULL;
  napi_create_string_utf8(env, out_len > 0 ? out : "", out_len, &res);
  if (out != stack_out) free(out);
  return res;
}

static napi_value c_atob(napi_env env, napi_callback_info info) {
  size_t argc = 1;
  napi_value arg0 = NULL;
  napi_get_cb_info(env, info, &argc, &arg0, NULL, NULL);
  if (argc < 1 || !arg0) {
    napi_throw_type_error(env, "ERR_MISSING_ARG", "atob requires 1 argument");
    return NULL;
  }
  napi_value str_v = NULL;
  if (napi_coerce_to_string(env, arg0, &str_v) != napi_ok || !str_v) {
    return NULL;
  }
  uint16_t stack_src[256];
  uint16_t *src = NULL;
  size_t src_len = 0;
  if (!read_js_string_u16(env, str_v, stack_src, 256, &src, &src_len)) {
    napi_throw_error(env, "ERR_OOM", "failed to read string");
    return NULL;
  }
  size_t out_len = 0;
  if (!decode_b64_u16_validate(src, src_len, &out_len)) {
    if (src != stack_src) free(src);
    napi_throw_error(env, "InvalidCharacterError", "atob: the string to be decoded is not correctly encoded");
    return NULL;
  }
  uint8_t stack_out[512];
  uint8_t *out = (out_len <= sizeof(stack_out)) ? stack_out : (uint8_t *)malloc(out_len > 0 ? out_len : 1);
  if (!out) {
    if (src != stack_src) free(src);
    napi_throw_error(env, "ERR_OOM", "out of memory");
    return NULL;
  }
  if (out_len > 0) {
    decode_b64_u16_write(src, src_len, out);
  }
  if (src != stack_src) free(src);
  napi_value res = NULL;
  napi_create_string_latin1(env, (const char *)(out_len > 0 ? out : (const uint8_t *)""), out_len, &res);
  if (out != stack_out) free(out);
  return res;
}

static napi_value c_btoa(napi_env env, napi_callback_info info) {
  size_t argc = 1;
  napi_value arg0 = NULL;
  napi_get_cb_info(env, info, &argc, &arg0, NULL, NULL);
  if (argc < 1 || !arg0) {
    napi_throw_type_error(env, "ERR_MISSING_ARG", "btoa requires 1 argument");
    return NULL;
  }
  napi_value str_v = NULL;
  if (napi_coerce_to_string(env, arg0, &str_v) != napi_ok || !str_v) {
    return NULL;
  }
  uint16_t stack_src[256];
  uint16_t *src = NULL;
  size_t src_len = 0;
  if (!read_js_string_u16(env, str_v, stack_src, 256, &src, &src_len)) {
    napi_throw_error(env, "ERR_OOM", "failed to read string");
    return NULL;
  }
  uint8_t stack_in[256];
  uint8_t *latin1 = (src_len <= sizeof(stack_in)) ? stack_in : (uint8_t *)malloc(src_len > 0 ? src_len : 1);
  if (!latin1) {
    if (src != stack_src) free(src);
    napi_throw_error(env, "ERR_OOM", "out of memory");
    return NULL;
  }
  for (size_t i = 0; i < src_len; ++i) {
    if (src[i] > 0xFFu) {
      free(latin1 != stack_in ? latin1 : NULL);
      if (src != stack_src) free(src);
      napi_throw_error(env, "InvalidCharacterError", "btoa: string contains characters outside the Latin1 range");
      return NULL;
    }
    latin1[i] = (uint8_t)src[i];
  }
  if (src != stack_src) free(src);

  size_t out_len = ((src_len + 2u) / 3u) * 4u;
  char stack_out[512];
  char *out = (out_len <= sizeof(stack_out)) ? stack_out : (char *)malloc(out_len > 0 ? out_len : 1);
  if (!out) {
    if (latin1 != stack_in) free(latin1);
    napi_throw_error(env, "ERR_OOM", "out of memory");
    return NULL;
  }
  if (src_len > 0) {
    encode_b64_bytes(latin1, src_len, out);
  }
  if (latin1 != stack_in) free(latin1);
  napi_value res = NULL;
  napi_create_string_utf8(env, out_len > 0 ? out : "", out_len, &res);
  if (out != stack_out) free(out);
  return res;
}

static napi_value c_text_encoder_ctor(napi_env env, napi_callback_info info) {
  (void)env;
  napi_value this_arg = NULL;
  napi_get_cb_info(env, info, NULL, NULL, &this_arg, NULL);
  return this_arg;
}

static size_t u16_unit_to_utf8(const uint16_t *src, size_t len, size_t i, uint8_t tmp[4], size_t *step_out) {
  uint32_t c = src[i];
  if (c < 0x80u) {
    tmp[0] = (uint8_t)c;
    *step_out = 1;
    return 1;
  }
  if (c < 0x800u) {
    tmp[0] = (uint8_t)(0xC0u | (c >> 6));
    tmp[1] = (uint8_t)(0x80u | (c & 0x3Fu));
    *step_out = 1;
    return 2;
  }
  if (c >= 0xD800u && c <= 0xDBFFu && i + 1 < len) {
    uint32_t c2 = src[i + 1];
    if (c2 >= 0xDC00u && c2 <= 0xDFFFu) {
      uint32_t cp = 0x10000u + (((c - 0xD800u) << 10) | (c2 - 0xDC00u));
      tmp[0] = (uint8_t)(0xF0u | (cp >> 18));
      tmp[1] = (uint8_t)(0x80u | ((cp >> 12) & 0x3Fu));
      tmp[2] = (uint8_t)(0x80u | ((cp >> 6) & 0x3Fu));
      tmp[3] = (uint8_t)(0x80u | (cp & 0x3Fu));
      *step_out = 2;
      return 4;
    }
  }
  if (c >= 0xD800u && c <= 0xDFFFu) {
    /* Unpaired surrogate -> U+FFFD */
    c = 0xFFFDu;
  }
  tmp[0] = (uint8_t)(0xE0u | (c >> 12));
  tmp[1] = (uint8_t)(0x80u | ((c >> 6) & 0x3Fu));
  tmp[2] = (uint8_t)(0x80u | (c & 0x3Fu));
  *step_out = 1;
  return 3;
}

static napi_value c_text_encoder_encode(napi_env env, napi_callback_info info) {
  size_t argc = 1;
  napi_value arg0 = NULL;
  napi_get_cb_info(env, info, &argc, &arg0, NULL, NULL);
  napi_valuetype vt = napi_undefined;
  if (argc == 0 || !arg0 || (napi_typeof(env, arg0, &vt) == napi_ok && vt == napi_undefined)) {
    void *ab_data = NULL;
    napi_value ab = NULL;
    napi_value u8 = NULL;
    napi_create_arraybuffer(env, 0, &ab_data, &ab);
    napi_create_typedarray(env, napi_uint8_array, 0, ab, 0, &u8);
    return u8;
  }
  napi_value str_v = NULL;
  if (napi_coerce_to_string(env, arg0, &str_v) != napi_ok || !str_v) {
    return NULL;
  }
  uint16_t stack_src[256];
  uint16_t *src = NULL;
  size_t src_len = 0;
  if (!read_js_string_u16(env, str_v, stack_src, 256, &src, &src_len)) {
    napi_throw_error(env, "ERR_OOM", "failed to read string");
    return NULL;
  }
  size_t byte_len = 0;
  for (size_t i = 0; i < src_len;) {
    uint8_t tmp[4];
    size_t step = 1;
    byte_len += u16_unit_to_utf8(src, src_len, i, tmp, &step);
    i += step;
  }
  void *ab_data = NULL;
  napi_value ab = NULL;
  if (napi_create_arraybuffer(env, byte_len, &ab_data, &ab) != napi_ok || !ab) {
    if (src != stack_src) free(src);
    napi_throw_error(env, "ERR_ALLOC", "failed to allocate ArrayBuffer");
    return NULL;
  }
  if (byte_len > 0 && ab_data) {
    uint8_t *dst = (uint8_t *)ab_data;
    size_t o = 0;
    for (size_t i = 0; i < src_len;) {
      uint8_t tmp[4];
      size_t step = 1;
      size_t n = u16_unit_to_utf8(src, src_len, i, tmp, &step);
      memcpy(dst + o, tmp, n);
      o += n;
      i += step;
    }
  }
  if (src != stack_src) free(src);
  napi_value u8 = NULL;
  napi_create_typedarray(env, napi_uint8_array, byte_len, ab, 0, &u8);
  return u8;
}

static napi_value c_text_encoder_encode_into(napi_env env, napi_callback_info info) {
  size_t argc = 2;
  napi_value argv[2] = {NULL, NULL};
  napi_get_cb_info(env, info, &argc, argv, NULL, NULL);
  uint8_t *dst = NULL;
  size_t dst_cap = 0;
  if (argc < 2 || !argv[1] || !get_u8_info(env, argv[1], &dst, &dst_cap)) {
    napi_throw_type_error(env, "ERR_INVALID_ARG", "TextEncoder.encodeInto requires a Uint8Array destination");
    return NULL;
  }
  size_t read_units = 0;
  size_t written_bytes = 0;
  napi_valuetype s_vt = napi_undefined;
  if (argv[0] && !(napi_typeof(env, argv[0], &s_vt) == napi_ok && s_vt == napi_undefined)) {
    napi_value str_v = NULL;
    if (napi_coerce_to_string(env, argv[0], &str_v) != napi_ok || !str_v) {
      return NULL;
    }
    uint16_t stack_src[256];
    uint16_t *src = NULL;
    size_t src_len = 0;
    if (!read_js_string_u16(env, str_v, stack_src, 256, &src, &src_len)) {
      napi_throw_error(env, "ERR_OOM", "failed to read string");
      return NULL;
    }
    for (size_t i = 0; i < src_len;) {
      uint8_t tmp[4];
      size_t step = 1;
      size_t n = u16_unit_to_utf8(src, src_len, i, tmp, &step);
      if (n > dst_cap - written_bytes) {
        break;
      }
      if (dst) {
        memcpy(dst + written_bytes, tmp, n);
      }
      written_bytes += n;
      read_units += step;
      i += step;
    }
    if (src != stack_src) free(src);
  }
  napi_value out = NULL;
  napi_create_object(env, &out);
  napi_value rv = NULL;
  napi_value wv = NULL;
  napi_create_uint32(env, (uint32_t)read_units, &rv);
  napi_create_uint32(env, (uint32_t)written_bytes, &wv);
  napi_set_named_property(env, out, "read", rv);
  napi_set_named_property(env, out, "written", wv);
  return out;
}

static int ascii_ci_eq_trimmed_u16(const uint16_t *s, size_t n, const char *lit) {
  size_t b = 0;
  while (b < n && is_ascii_ws_u16(s[b])) b++;
  while (n > b && is_ascii_ws_u16(s[n - 1])) n--;
  size_t m = strlen(lit);
  if (n - b != m) return 0;
  for (size_t i = 0; i < m; ++i) {
    uint16_t c = s[b + i];
    if (c >= 'A' && c <= 'Z') c = (uint16_t)(c - 'A' + 'a');
    if (c != (uint16_t)(unsigned char)lit[i]) return 0;
  }
  return 1;
}

static napi_value c_text_decoder_ctor(napi_env env, napi_callback_info info) {
  size_t argc = 2;
  napi_value argv[2] = {NULL, NULL};
  napi_value this_arg = NULL;
  napi_get_cb_info(env, info, &argc, argv, &this_arg, NULL);
  if (argc >= 1 && argv[0]) {
    napi_valuetype t0 = napi_undefined;
    if (napi_typeof(env, argv[0], &t0) == napi_ok && t0 != napi_undefined) {
      napi_value lbl_v = NULL;
      if (napi_coerce_to_string(env, argv[0], &lbl_v) != napi_ok || !lbl_v) {
        return NULL;
      }
      uint16_t stack_lbl[64];
      uint16_t *lbl = NULL;
      size_t lbl_len = 0;
      if (!read_js_string_u16(env, lbl_v, stack_lbl, 64, &lbl, &lbl_len)) {
        napi_throw_error(env, "ERR_OOM", "out of memory");
        return NULL;
      }
      int is_utf8 = ascii_ci_eq_trimmed_u16(lbl, lbl_len, "utf-8") ||
                    ascii_ci_eq_trimmed_u16(lbl, lbl_len, "utf8") ||
                    ascii_ci_eq_trimmed_u16(lbl, lbl_len, "unicode-1-1-utf-8");
      if (lbl != stack_lbl) free(lbl);
      if (!is_utf8) {
        napi_throw_range_error(env, "ERR_ENCODING_NOT_SUPPORTED", "TextDecoder: unsupported encoding label");
        return NULL;
      }
    }
  }
  bool fatal = false;
  bool ignore_bom = false;
  if (argc >= 2 && argv[1]) {
    napi_valuetype t1 = napi_undefined;
    if (napi_typeof(env, argv[1], &t1) == napi_ok && t1 != napi_undefined && t1 != napi_null) {
      if (t1 != napi_object) {
        napi_throw_type_error(env, "ERR_INVALID_ARG", "TextDecoder options must be an object");
        return NULL;
      }
      napi_value fv = NULL;
      if (napi_get_named_property(env, argv[1], "fatal", &fv) == napi_ok && fv) {
        napi_value fb = NULL;
        if (napi_coerce_to_bool(env, fv, &fb) == napi_ok && fb) {
          napi_get_value_bool(env, fb, &fatal);
        }
      }
      napi_value bv = NULL;
      if (napi_get_named_property(env, argv[1], "ignoreBOM", &bv) == napi_ok && bv) {
        napi_value bb = NULL;
        if (napi_coerce_to_bool(env, bv, &bb) == napi_ok && bb) {
          napi_get_value_bool(env, bb, &ignore_bom);
        }
      }
    }
  }
  napi_value enc_v = NULL;
  napi_value fatal_v = NULL;
  napi_value bom_v = NULL;
  napi_create_string_utf8(env, "utf-8", 5, &enc_v);
  napi_get_boolean(env, fatal, &fatal_v);
  napi_get_boolean(env, ignore_bom, &bom_v);
  napi_property_descriptor inst_descs[3] = {
      {"encoding", NULL, NULL, NULL, NULL, enc_v,
       (napi_property_attributes)(napi_enumerable | napi_configurable), NULL},
      {"fatal", NULL, NULL, NULL, NULL, fatal_v,
       (napi_property_attributes)(napi_enumerable | napi_configurable), NULL},
      {"ignoreBOM", NULL, NULL, NULL, NULL, bom_v,
       (napi_property_attributes)(napi_enumerable | napi_configurable), NULL},
  };
  napi_define_properties(env, this_arg, 3, inst_descs);
  return this_arg;
}

static napi_value c_text_decoder_decode(napi_env env, napi_callback_info info) {
  size_t argc = 1;
  napi_value arg0 = NULL;
  napi_value this_arg = NULL;
  napi_get_cb_info(env, info, &argc, &arg0, &this_arg, NULL);

  bool fatal = false;
  bool ignore_bom = false;
  if (this_arg) {
    napi_value fv = NULL;
    if (napi_get_named_property(env, this_arg, "fatal", &fv) == napi_ok && fv) {
      napi_get_value_bool(env, fv, &fatal);
    }
    napi_value bv = NULL;
    if (napi_get_named_property(env, this_arg, "ignoreBOM", &bv) == napi_ok && bv) {
      napi_get_value_bool(env, bv, &ignore_bom);
    }
  }

  napi_valuetype vt = napi_undefined;
  if (argc == 0 || !arg0 || (napi_typeof(env, arg0, &vt) == napi_ok && vt == napi_undefined)) {
    napi_value empty = NULL;
    napi_create_string_utf8(env, "", 0, &empty);
    return empty;
  }

  const uint8_t *src = NULL;
  size_t len = 0;
  if (!get_buffer_source_info(env, arg0, &src, &len)) {
    napi_throw_type_error(
        env,
        "ERR_INVALID_ARG",
        "TextDecoder.decode expects an ArrayBuffer, TypedArray, or DataView");
    return NULL;
  }
  if (!ignore_bom && len >= 3 && src && src[0] == 0xEFu && src[1] == 0xBBu && src[2] == 0xBFu) {
    src += 3;
    len -= 3;
  }
  if (len == 0 || !src) {
    napi_value empty = NULL;
    napi_create_string_utf8(env, "", 0, &empty);
    return empty;
  }

  uint16_t stack_out[512];
  uint16_t *out = (len <= 512) ? stack_out : (uint16_t *)malloc(len * sizeof(uint16_t));
  if (!out) {
    napi_throw_error(env, "ERR_OOM", "out of memory");
    return NULL;
  }

  size_t out_len = 0;
  size_t i = 0;
  while (i < len) {
    uint8_t b0 = src[i];
    if (b0 < 0x80u) {
      out[out_len++] = (uint16_t)b0;
      i += 1;
      continue;
    }
    if (b0 >= 0xC2u && b0 <= 0xDFu) {
      if (i + 1 < len && (src[i + 1] & 0xC0u) == 0x80u) {
        uint32_t cp = ((uint32_t)(b0 & 0x1Fu) << 6) | (uint32_t)(src[i + 1] & 0x3Fu);
        out[out_len++] = (uint16_t)cp;
        i += 2;
        continue;
      }
      if (fatal) goto invalid_utf8;
      out[out_len++] = 0xFFFDu;
      i += 1;
      continue;
    }
    if (b0 >= 0xE0u && b0 <= 0xEFu) {
      if (i + 1 < len) {
        uint8_t b1 = src[i + 1];
        int b1_ok = (b0 == 0xE0u) ? (b1 >= 0xA0u && b1 <= 0xBFu)
                  : ((b0 == 0xEDu) ? (b1 >= 0x80u && b1 <= 0x9Fu)
                                   : ((b1 & 0xC0u) == 0x80u));
        if (b1_ok && i + 2 < len && (src[i + 2] & 0xC0u) == 0x80u) {
          uint32_t cp = ((uint32_t)(b0 & 0x0Fu) << 12) |
                        ((uint32_t)(b1 & 0x3Fu) << 6) |
                        (uint32_t)(src[i + 2] & 0x3Fu);
          out[out_len++] = (uint16_t)cp;
          i += 3;
          continue;
        }
        if (fatal) goto invalid_utf8;
        out[out_len++] = 0xFFFDu;
        i += b1_ok ? 2u : 1u;
        continue;
      }
      if (fatal) goto invalid_utf8;
      out[out_len++] = 0xFFFDu;
      i += 1;
      continue;
    }
    if (b0 >= 0xF0u && b0 <= 0xF4u) {
      if (i + 1 < len) {
        uint8_t b1 = src[i + 1];
        int b1_ok = (b0 == 0xF0u) ? (b1 >= 0x90u && b1 <= 0xBFu)
                  : ((b0 == 0xF4u) ? (b1 >= 0x80u && b1 <= 0x8Fu)
                                   : ((b1 & 0xC0u) == 0x80u));
        if (b1_ok && i + 2 < len && (src[i + 2] & 0xC0u) == 0x80u) {
          if (i + 3 < len && (src[i + 3] & 0xC0u) == 0x80u) {
            uint32_t cp = ((uint32_t)(b0 & 0x07u) << 18) |
                          ((uint32_t)(b1 & 0x3Fu) << 12) |
                          ((uint32_t)(src[i + 2] & 0x3Fu) << 6) |
                          (uint32_t)(src[i + 3] & 0x3Fu);
            cp -= 0x10000u;
            out[out_len++] = (uint16_t)(0xD800u + (cp >> 10));
            out[out_len++] = (uint16_t)(0xDC00u + (cp & 0x3FFu));
            i += 4;
            continue;
          }
          if (fatal) goto invalid_utf8;
          out[out_len++] = 0xFFFDu;
          i += 3;
          continue;
        }
        if (fatal) goto invalid_utf8;
        out[out_len++] = 0xFFFDu;
        i += b1_ok ? 2u : 1u;
        continue;
      }
      if (fatal) goto invalid_utf8;
      out[out_len++] = 0xFFFDu;
      i += 1;
      continue;
    }
    if (fatal) goto invalid_utf8;
    out[out_len++] = 0xFFFDu;
    i += 1;
  }

  napi_value res = NULL;
  napi_create_string_utf16(env, (const char16_t *)out, out_len, &res);
  if (out != stack_out) free(out);
  return res;

invalid_utf8:
  if (out != stack_out) free(out);
  napi_throw_type_error(
      env,
      "ERR_ENCODING_INVALID_ENCODED_DATA",
      "The encoded data was not valid for encoding utf-8");
  return NULL;
}

static napi_value c_queue_microtask(napi_env env, napi_callback_info info) {
  size_t argc = 1;
  napi_value arg0 = NULL;
  napi_get_cb_info(env, info, &argc, &arg0, NULL, NULL);
  napi_valuetype vt = napi_undefined;
  if (argc < 1 || !arg0 || napi_typeof(env, arg0, &vt) != napi_ok || vt != napi_function) {
    napi_throw_type_error(env, "ERR_INVALID_CALLBACK", "queueMicrotask callback must be a function");
    return NULL;
  }
  napi_deferred deferred = NULL;
  napi_value promise = NULL;
  if (napi_create_promise(env, &deferred, &promise) != napi_ok || !promise) {
    napi_throw_error(env, "ERR_MICROTASK", "failed to schedule microtask");
    return NULL;
  }
  napi_value undef = NULL;
  napi_get_undefined(env, &undef);
  napi_resolve_deferred(env, deferred, undef);
  napi_value then_fn = NULL;
  if (napi_get_named_property(env, promise, "then", &then_fn) == napi_ok && then_fn) {
    napi_value ignored = NULL;
    napi_call_function(env, promise, then_fn, 1, &arg0, &ignored);
  }
  return undef;
}

/* --- Native C11 Web AbortController / AbortSignal ------------------------ */

static napi_value abort_get_state_sym(napi_env env) {
  napi_value global = NULL;
  napi_value sym_ctor = NULL;
  napi_value for_fn = NULL;
  napi_value key_str = NULL;
  napi_value sym = NULL;
  if (napi_get_global(env, &global) == napi_ok && global &&
      napi_get_named_property(env, global, "Symbol", &sym_ctor) == napi_ok && sym_ctor &&
      napi_get_named_property(env, sym_ctor, "for", &for_fn) == napi_ok && for_fn &&
      napi_create_string_utf8(env, "__mbt_hermes_abort_state", NAPI_AUTO_LENGTH, &key_str) == napi_ok &&
      napi_call_function(env, sym_ctor, for_fn, 1, &key_str, &sym) == napi_ok && sym) {
    return sym;
  }
  napi_value fallback = NULL;
  napi_create_string_utf8(env, "__mbt_hermes_abort_state", NAPI_AUTO_LENGTH, &fallback);
  return fallback;
}

static napi_value abort_make_error(napi_env env, const char *name, const char *msg) {
  napi_value msg_v = NULL;
  napi_value err_v = NULL;
  napi_create_string_utf8(env, msg, NAPI_AUTO_LENGTH, &msg_v);
  if (napi_create_error(env, NULL, msg_v, &err_v) == napi_ok && err_v) {
    napi_value name_v = NULL;
    if (napi_create_string_utf8(env, name, NAPI_AUTO_LENGTH, &name_v) == napi_ok && name_v) {
      napi_set_named_property(env, err_v, "name", name_v);
    }
    return err_v;
  }
  napi_value undef = NULL;
  napi_get_undefined(env, &undef);
  return undef;
}

static napi_value abort_get_state(napi_env env, napi_value obj) {
  if (!obj) return NULL;
  napi_value sym = abort_get_state_sym(env);
  napi_value st = NULL;
  if (sym && napi_get_property(env, obj, sym, &st) == napi_ok && st) {
    napi_valuetype vt = napi_undefined;
    if (napi_typeof(env, st, &vt) == napi_ok && vt == napi_object) {
      return st;
    }
  }
  return NULL;
}

static void abort_clear_timer_id(napi_env env, napi_value tid_val, int64_t tid_i64) {
  if (!env) return;
  napi_value arg = tid_val;
  if (!arg && tid_i64 > 0) {
    napi_create_int64(env, tid_i64, &arg);
  }
  if (!arg) return;
  napi_valuetype vt = napi_undefined;
  if (napi_typeof(env, arg, &vt) != napi_ok || vt == napi_undefined || vt == napi_null) {
    return;
  }
  napi_value global = NULL;
  napi_value clr_fn = NULL;
  napi_valuetype ft = napi_undefined;
  if (napi_get_global(env, &global) == napi_ok && global &&
      napi_get_named_property(env, global, "clearTimeout", &clr_fn) == napi_ok && clr_fn &&
      napi_typeof(env, clr_fn, &ft) == napi_ok && ft == napi_function) {
    napi_value ignored = NULL;
    if (napi_call_function(env, global, clr_fn, 1, &arg, &ignored) != napi_ok) {
      clear_secondary_napi_exc(env);
    }
  }
}

static AbortTimeoutNode *abort_state_timeout_node(napi_env env, napi_value st) {
  if (!st) return NULL;
  napi_value ext = NULL;
  if (napi_get_named_property(env, st, "_timeoutNode", &ext) != napi_ok || !ext) return NULL;
  napi_valuetype vt = napi_undefined;
  if (napi_typeof(env, ext, &vt) != napi_ok || vt != napi_external) return NULL;
  void *raw = NULL;
  if (napi_get_value_external(env, ext, &raw) != napi_ok) return NULL;
  return (AbortTimeoutNode *)raw;
}

static void abort_timeout_sync_ref(napi_env env, napi_value st) {
  AbortTimeoutNode *node = abort_state_timeout_node(env, st);
  if (!node || node->cleared || !node->sig_ref) return;
  int has_interest = 0;
  napi_value onabort_fn = NULL;
  if (napi_get_named_property(env, st, "onabort", &onabort_fn) == napi_ok && onabort_fn) {
    napi_valuetype ft = napi_undefined;
    if (napi_typeof(env, onabort_fn, &ft) == napi_ok && ft == napi_function) {
      has_interest = 1;
    }
  }
  if (!has_interest) {
    napi_value listeners = NULL;
    uint32_t n = 0;
    if (napi_get_named_property(env, st, "listeners", &listeners) == napi_ok && listeners &&
        napi_get_array_length(env, listeners, &n) == napi_ok && n > 0) {
      has_interest = 1;
    }
  }
  if (has_interest && !node->strong) {
    if (napi_reference_ref(env, node->sig_ref, NULL) == napi_ok) {
      node->strong = 1;
    }
  } else if (!has_interest && node->strong) {
    if (napi_reference_unref(env, node->sig_ref, NULL) == napi_ok) {
      node->strong = 0;
    }
  }
}

static void abort_clear_signal_timer(napi_env env, napi_value st) {
  if (!st) return;
  napi_value tid_val = NULL;
  int64_t tid_i64 = 0;
  AbortTimeoutNode *node = abort_state_timeout_node(env, st);
  if (napi_get_named_property(env, st, "timerId", &tid_val) == napi_ok && tid_val) {
    napi_value null_v = NULL;
    napi_get_null(env, &null_v);
    napi_set_named_property(env, st, "timerId", null_v);
  }
  if (node) {
    if (!node->cleared) {
      tid_i64 = node->timer_id;
      node->cleared = 1;
      node->timer_id = 0;
      abort_clear_timer_id(env, tid_val, tid_i64);
    }
    if (node->strong && node->sig_ref) {
      napi_reference_unref(env, node->sig_ref, NULL);
      node->strong = 0;
    }
  } else if (tid_val) {
    abort_clear_timer_id(env, tid_val, 0);
  }
}

static void abort_timeout_sig_finalize(napi_env env, void *data, void *hint) {
  (void)env;
  (void)hint;
  AbortTimeoutNode *node = (AbortTimeoutNode *)data;
  if (!node) return;
  node->sig_dead = 1;
  if (!node->in_list && node->cb_dead) {
    free(node);
  }
}

static void abort_timeout_cb_finalize(napi_env env, void *data, void *hint) {
  (void)env;
  (void)hint;
  AbortTimeoutNode *node = (AbortTimeoutNode *)data;
  if (!node) return;
  node->cb_dead = 1;
  if (!node->in_list && node->sig_dead) {
    free(node);
  }
}

static void runtime_reap_dead_abort_timeouts(RuntimeShell *s) {
  if (!s || !s->abort_timeouts || !s->rt) return;
  napi_env env = (napi_env)hk_runtime_napi_env(s->rt);
  if (!env) return;
  napi_handle_scope scope = NULL;
  if (napi_open_handle_scope(env, &scope) != napi_ok) return;

  AbortTimeoutNode **pp = &s->abort_timeouts;
  while (*pp) {
    AbortTimeoutNode *node = *pp;
    int dead = node->sig_dead;
    if (!dead && !node->cleared && !node->strong && node->sig_ref) {
      napi_value probe = NULL;
      if (napi_get_reference_value(env, node->sig_ref, &probe) != napi_ok || !probe) {
        dead = 1;
      }
    }
    if (dead || node->cleared) {
      if (!node->cleared && node->timer_id > 0) {
        int64_t tid = node->timer_id;
        node->cleared = 1;
        node->timer_id = 0;
        abort_clear_timer_id(env, NULL, tid);
      }
      if (node->sig_ref) {
        if (node->strong) {
          napi_reference_unref(env, node->sig_ref, NULL);
          node->strong = 0;
        }
        napi_delete_reference(env, node->sig_ref);
        node->sig_ref = NULL;
      }
      *pp = node->next;
      node->next = NULL;
      node->in_list = 0;
      node->shell = NULL;
      if (node->sig_dead && node->cb_dead) {
        free(node);
      }
    } else {
      pp = &node->next;
    }
  }
  napi_close_handle_scope(env, scope);
}

static void cleanup_detached_abort_timeouts(AbortTimeoutNode *cur, napi_env env) {
  while (cur) {
    AbortTimeoutNode *nxt = cur->next;
    cur->next = NULL;
    cur->in_list = 0;
    cur->shell = NULL;
    cur->cleared = 1;
    cur->timer_id = 0;
    if (env && cur->sig_ref) {
      if (cur->strong) {
        napi_reference_unref(env, cur->sig_ref, NULL);
        cur->strong = 0;
      }
      napi_delete_reference(env, cur->sig_ref);
      cur->sig_ref = NULL;
    }
    if (cur->sig_dead && cur->cb_dead) {
      free(cur);
    }
    cur = nxt;
  }
}

static void runtime_cleanup_abort_timeouts(RuntimeShell *s, int env_alive) {
  if (!s || !s->abort_timeouts) return;
  napi_env env = (env_alive && s->rt) ? (napi_env)hk_runtime_napi_env(s->rt) : NULL;
  AbortTimeoutNode *cur = s->abort_timeouts;
  s->abort_timeouts = NULL;
  cleanup_detached_abort_timeouts(cur, env);
}

static napi_value abort_init_signal_state(napi_env env, napi_value sig) {
  napi_value st = NULL;
  if (napi_create_object(env, &st) != napi_ok || !st) return NULL;
  napi_value f_val = NULL;
  napi_value undef = NULL;
  napi_value null_v = NULL;
  napi_value arr = NULL;
  napi_get_boolean(env, false, &f_val);
  napi_get_undefined(env, &undef);
  napi_get_null(env, &null_v);
  napi_create_array_with_length(env, 0, &arr);
  napi_set_named_property(env, st, "aborted", f_val);
  napi_set_named_property(env, st, "reason", undef);
  napi_set_named_property(env, st, "onabort", null_v);
  napi_set_named_property(env, st, "listeners", arr);
  napi_set_named_property(env, st, "unsubs", null_v);
  napi_set_named_property(env, st, "timerId", null_v);
  napi_set_named_property(env, st, "_timeoutNode", null_v);
  napi_value sym = abort_get_state_sym(env);
  if (sym) {
    napi_property_descriptor d = {NULL, sym, NULL, NULL, NULL, st, (napi_property_attributes)0, NULL};
    napi_define_properties(env, sig, 1, &d);
  }
  return st;
}

static napi_value abort_create_signal(napi_env env) {
  napi_value global = NULL;
  napi_value sig_ctor = NULL;
  napi_value proto = NULL;
  napi_value obj_ctor = NULL;
  napi_value create_fn = NULL;
  napi_value sig = NULL;
  if (napi_get_global(env, &global) == napi_ok && global &&
      napi_get_named_property(env, global, "AbortSignal", &sig_ctor) == napi_ok && sig_ctor &&
      napi_get_named_property(env, sig_ctor, "prototype", &proto) == napi_ok && proto &&
      napi_get_named_property(env, global, "Object", &obj_ctor) == napi_ok && obj_ctor &&
      napi_get_named_property(env, obj_ctor, "create", &create_fn) == napi_ok && create_fn) {
    napi_call_function(env, obj_ctor, create_fn, 1, &proto, &sig);
  }
  if (!sig) {
    napi_create_object(env, &sig);
  }
  abort_init_signal_state(env, sig);
  return sig;
}

static void abort_trigger_signal(napi_env env, napi_value sig, napi_value reason_opt) {
  napi_value st = abort_get_state(env, sig);
  if (!st) return;
  napi_value cur_aborted = NULL;
  bool already = false;
  if (napi_get_named_property(env, st, "aborted", &cur_aborted) == napi_ok && cur_aborted) {
    napi_get_value_bool(env, cur_aborted, &already);
  }
  if (already) return;

  napi_value eff_reason = NULL;
  if (reason_opt) {
    napi_valuetype rt = napi_undefined;
    if (napi_typeof(env, reason_opt, &rt) == napi_ok && rt != napi_undefined) {
      eff_reason = reason_opt;
    }
  }
  if (!eff_reason) {
    eff_reason = abort_make_error(env, "AbortError", "The operation was aborted.");
  }

  napi_value t_val = NULL;
  napi_get_boolean(env, true, &t_val);
  napi_set_named_property(env, st, "aborted", t_val);
  napi_set_named_property(env, st, "reason", eff_reason);

  napi_value listeners = NULL;
  napi_get_named_property(env, st, "listeners", &listeners);
  napi_value empty_arr = NULL;
  napi_create_array_with_length(env, 0, &empty_arr);
  napi_set_named_property(env, st, "listeners", empty_arr);

  abort_clear_signal_timer(env, st);

  napi_value unsubs = NULL;
  if (napi_get_named_property(env, st, "unsubs", &unsubs) == napi_ok && unsubs) {
    bool is_arr = false;
    if (napi_is_array(env, unsubs, &is_arr) == napi_ok && is_arr) {
      napi_value null_v = NULL;
      napi_get_null(env, &null_v);
      napi_set_named_property(env, st, "unsubs", null_v);
      uint32_t un = 0;
      if (napi_get_array_length(env, unsubs, &un) == napi_ok && un > 0) {
        napi_value ev_str = NULL;
        napi_create_string_utf8(env, "abort", 5, &ev_str);
        for (uint32_t i = 0; i < un; ++i) {
          napi_value entry = NULL;
          if (napi_get_element(env, unsubs, i, &entry) != napi_ok || !entry) continue;
          napi_value src = NULL;
          napi_value listener = NULL;
          napi_value rem_fn = NULL;
          napi_valuetype rft = napi_undefined;
          if (napi_get_named_property(env, entry, "src", &src) == napi_ok && src &&
              napi_get_named_property(env, entry, "listener", &listener) == napi_ok && listener &&
              napi_get_named_property(env, src, "removeEventListener", &rem_fn) == napi_ok &&
              rem_fn && napi_typeof(env, rem_fn, &rft) == napi_ok && rft == napi_function) {
            napi_value rem_args[2] = {ev_str, listener};
            napi_value ignored = NULL;
            if (napi_call_function(env, src, rem_fn, 2, rem_args, &ignored) != napi_ok) {
              clear_secondary_napi_exc(env);
            }
          }
        }
      }
    }
  }

  napi_value evt = NULL;
  napi_create_object(env, &evt);
  if (evt) {
    napi_value type_s = NULL;
    napi_value false_v = NULL;
    napi_create_string_utf8(env, "abort", 5, &type_s);
    napi_get_boolean(env, false, &false_v);
    napi_set_named_property(env, evt, "type", type_s);
    napi_set_named_property(env, evt, "target", sig);
    napi_set_named_property(env, evt, "currentTarget", sig);
    napi_set_named_property(env, evt, "bubbles", false_v);
    napi_set_named_property(env, evt, "cancelable", false_v);
    napi_set_named_property(env, evt, "defaultPrevented", false_v);
  }

  napi_value onabort_fn = NULL;
  if (napi_get_named_property(env, st, "onabort", &onabort_fn) == napi_ok && onabort_fn) {
    napi_valuetype ft = napi_undefined;
    if (napi_typeof(env, onabort_fn, &ft) == napi_ok && ft == napi_function) {
      napi_value ignored = NULL;
      if (napi_call_function(env, sig, onabort_fn, 1, &evt, &ignored) != napi_ok) {
        bool pend = false;
        if (napi_is_exception_pending(env, &pend) == napi_ok && pend) {
          napi_value ex = NULL;
          napi_get_and_clear_last_exception(env, &ex);
        }
      }
    }
  }

  if (listeners) {
    uint32_t n = 0;
    if (napi_get_array_length(env, listeners, &n) == napi_ok) {
      for (uint32_t i = 0; i < n; ++i) {
        napi_value item = NULL;
        if (napi_get_element(env, listeners, i, &item) != napi_ok || !item) continue;
        napi_valuetype it = napi_undefined;
        if (napi_typeof(env, item, &it) != napi_ok) continue;
        napi_value ignored = NULL;
        napi_status cs = napi_ok;
        if (it == napi_function) {
          cs = napi_call_function(env, sig, item, 1, &evt, &ignored);
        } else if (it == napi_object) {
          napi_value he = NULL;
          napi_valuetype ht = napi_undefined;
          if (napi_get_named_property(env, item, "handleEvent", &he) == napi_ok && he &&
              napi_typeof(env, he, &ht) == napi_ok && ht == napi_function) {
            cs = napi_call_function(env, item, he, 1, &evt, &ignored);
          }
        }
        if (cs != napi_ok) {
          bool pend = false;
          if (napi_is_exception_pending(env, &pend) == napi_ok && pend) {
            napi_value ex = NULL;
            napi_get_and_clear_last_exception(env, &ex);
          }
        }
      }
    }
  }
}

static napi_value c_abort_signal_ctor(napi_env env, napi_callback_info info) {
  napi_value this_arg = NULL;
  napi_get_cb_info(env, info, NULL, NULL, &this_arg, NULL);
  napi_throw_type_error(env, "ERR_ILLEGAL_CONSTRUCTOR", "Illegal constructor");
  return NULL;
}

static napi_value c_abort_signal_get_aborted(napi_env env, napi_callback_info info) {
  napi_value this_arg = NULL;
  napi_get_cb_info(env, info, NULL, NULL, &this_arg, NULL);
  napi_value st = abort_get_state(env, this_arg);
  napi_value out = NULL;
  if (st && napi_get_named_property(env, st, "aborted", &out) == napi_ok && out) return out;
  napi_get_boolean(env, false, &out);
  return out;
}

static napi_value c_abort_signal_get_reason(napi_env env, napi_callback_info info) {
  napi_value this_arg = NULL;
  napi_get_cb_info(env, info, NULL, NULL, &this_arg, NULL);
  napi_value st = abort_get_state(env, this_arg);
  napi_value out = NULL;
  if (st && napi_get_named_property(env, st, "reason", &out) == napi_ok && out) return out;
  napi_get_undefined(env, &out);
  return out;
}

static napi_value c_abort_signal_get_onabort(napi_env env, napi_callback_info info) {
  napi_value this_arg = NULL;
  napi_get_cb_info(env, info, NULL, NULL, &this_arg, NULL);
  napi_value st = abort_get_state(env, this_arg);
  napi_value out = NULL;
  if (st && napi_get_named_property(env, st, "onabort", &out) == napi_ok && out) return out;
  napi_get_null(env, &out);
  return out;
}

static napi_value c_abort_signal_set_onabort(napi_env env, napi_callback_info info) {
  size_t argc = 1;
  napi_value arg0 = NULL;
  napi_value this_arg = NULL;
  napi_get_cb_info(env, info, &argc, &arg0, &this_arg, NULL);
  napi_value st = abort_get_state(env, this_arg);
  if (st && argc >= 1 && arg0) {
    napi_valuetype vt = napi_undefined;
    if (napi_typeof(env, arg0, &vt) == napi_ok && (vt == napi_function || vt == napi_null)) {
      napi_set_named_property(env, st, "onabort", arg0);
    } else {
      napi_value null_v = NULL;
      napi_get_null(env, &null_v);
      napi_set_named_property(env, st, "onabort", null_v);
    }
    abort_timeout_sync_ref(env, st);
  }
  napi_value undef = NULL;
  napi_get_undefined(env, &undef);
  return undef;
}

static napi_value c_abort_signal_throw_if_aborted(napi_env env, napi_callback_info info) {
  napi_value this_arg = NULL;
  napi_get_cb_info(env, info, NULL, NULL, &this_arg, NULL);
  napi_value st = abort_get_state(env, this_arg);
  if (st) {
    napi_value ab = NULL;
    bool aborted = false;
    if (napi_get_named_property(env, st, "aborted", &ab) == napi_ok && ab) {
      napi_get_value_bool(env, ab, &aborted);
    }
    if (aborted) {
      napi_value reason = NULL;
      napi_get_named_property(env, st, "reason", &reason);
      if (!reason) reason = abort_make_error(env, "AbortError", "The operation was aborted.");
      napi_throw(env, reason);
      return NULL;
    }
  }
  napi_value undef = NULL;
  napi_get_undefined(env, &undef);
  return undef;
}

static napi_value c_abort_signal_add_listener(napi_env env, napi_callback_info info) {
  size_t argc = 3;
  napi_value argv[3] = {NULL, NULL, NULL};
  napi_value this_arg = NULL;
  napi_get_cb_info(env, info, &argc, argv, &this_arg, NULL);
  napi_value undef = NULL;
  napi_get_undefined(env, &undef);
  napi_value st = abort_get_state(env, this_arg);
  if (!st || argc < 2 || !argv[0] || !argv[1]) return undef;

  napi_value type_str = NULL;
  if (napi_coerce_to_string(env, argv[0], &type_str) != napi_ok || !type_str) return undef;
  uint16_t stack_t[16];
  uint16_t *tbuf = NULL;
  size_t tlen = 0;
  if (!read_js_string_u16(env, type_str, stack_t, 16, &tbuf, &tlen)) return undef;
  int is_abort = (tlen == 5 && tbuf[0] == 'a' && tbuf[1] == 'b' && tbuf[2] == 'o' &&
                  tbuf[3] == 'r' && tbuf[4] == 't');
  if (tbuf != stack_t) free(tbuf);
  if (!is_abort) return undef;

  napi_valuetype lt = napi_undefined;
  if (napi_typeof(env, argv[1], &lt) != napi_ok || (lt != napi_function && lt != napi_object)) {
    return undef;
  }
  if (argc >= 3 && argv[2]) {
    napi_valuetype ot = napi_undefined;
    if (napi_typeof(env, argv[2], &ot) == napi_ok && ot == napi_object) {
      napi_value nested_sig = NULL;
      if (napi_get_named_property(env, argv[2], "signal", &nested_sig) == napi_ok && nested_sig) {
        napi_value nab = NULL;
        bool is_ab = false;
        if (napi_get_named_property(env, nested_sig, "aborted", &nab) == napi_ok && nab &&
            napi_get_value_bool(env, nab, &is_ab) == napi_ok && is_ab) {
          return undef;
        }
      }
    }
  }

  napi_value listeners = NULL;
  if (napi_get_named_property(env, st, "listeners", &listeners) != napi_ok || !listeners) return undef;
  uint32_t n = 0;
  if (napi_get_array_length(env, listeners, &n) != napi_ok) return undef;
  for (uint32_t i = 0; i < n; ++i) {
    napi_value existing = NULL;
    bool eq = false;
    if (napi_get_element(env, listeners, i, &existing) == napi_ok && existing &&
        napi_strict_equals(env, existing, argv[1], &eq) == napi_ok && eq) {
      return undef;
    }
  }
  napi_set_element(env, listeners, n, argv[1]);
  abort_timeout_sync_ref(env, st);
  return undef;
}

static napi_value c_abort_signal_remove_listener(napi_env env, napi_callback_info info) {
  size_t argc = 2;
  napi_value argv[2] = {NULL, NULL};
  napi_value this_arg = NULL;
  napi_get_cb_info(env, info, &argc, argv, &this_arg, NULL);
  napi_value undef = NULL;
  napi_get_undefined(env, &undef);
  napi_value st = abort_get_state(env, this_arg);
  if (!st || argc < 2 || !argv[1]) return undef;
  napi_value listeners = NULL;
  if (napi_get_named_property(env, st, "listeners", &listeners) != napi_ok || !listeners) return undef;
  uint32_t n = 0;
  if (napi_get_array_length(env, listeners, &n) != napi_ok) return undef;
  napi_value next = NULL;
  napi_create_array_with_length(env, 0, &next);
  uint32_t out_i = 0;
  for (uint32_t i = 0; i < n; ++i) {
    napi_value item = NULL;
    bool eq = false;
    if (napi_get_element(env, listeners, i, &item) == napi_ok && item) {
      if (napi_strict_equals(env, item, argv[1], &eq) == napi_ok && eq) continue;
      napi_set_element(env, next, out_i++, item);
    }
  }
  napi_set_named_property(env, st, "listeners", next);
  abort_timeout_sync_ref(env, st);
  return undef;
}

static napi_value c_abort_signal_dispatch_event(napi_env env, napi_callback_info info) {
  size_t argc = 1;
  napi_value arg0 = NULL;
  napi_value this_arg = NULL;
  napi_get_cb_info(env, info, &argc, &arg0, &this_arg, NULL);
  napi_value t_val = NULL;
  napi_get_boolean(env, true, &t_val);
  if (argc >= 1 && arg0 && abort_get_state(env, this_arg)) {
    napi_value type_v = NULL;
    if (napi_get_named_property(env, arg0, "type", &type_v) == napi_ok && type_v) {
      napi_value type_s = NULL;
      if (napi_coerce_to_string(env, type_v, &type_s) == napi_ok && type_s) {
        uint16_t sb[16];
        uint16_t *tb = NULL;
        size_t tl = 0;
        if (read_js_string_u16(env, type_s, sb, 16, &tb, &tl)) {
          int is_abort = (tl == 5 && tb[0] == 'a' && tb[1] == 'b' && tb[2] == 'o' &&
                          tb[3] == 'r' && tb[4] == 't');
          if (tb != sb) free(tb);
          if (is_abort) {
            abort_trigger_signal(env, this_arg, NULL);
          }
        }
      }
    }
  }
  return t_val;
}

static napi_value c_abort_signal_static_abort(napi_env env, napi_callback_info info) {
  size_t argc = 1;
  napi_value arg0 = NULL;
  napi_get_cb_info(env, info, &argc, &arg0, NULL, NULL);
  napi_value sig = abort_create_signal(env);
  abort_trigger_signal(env, sig, argc >= 1 ? arg0 : NULL);
  return sig;
}

static napi_value c_abort_any_handle_event(napi_env env, napi_callback_info info) {
  napi_value this_arg = NULL;
  napi_get_cb_info(env, info, NULL, NULL, &this_arg, NULL);
  napi_value sym = abort_get_state_sym(env);
  napi_value pair = NULL;
  if (this_arg && sym && napi_get_property(env, this_arg, sym, &pair) == napi_ok && pair) {
    napi_value out_sig = NULL;
    napi_value src_sig = NULL;
    napi_get_named_property(env, pair, "out", &out_sig);
    napi_get_named_property(env, pair, "src", &src_sig);
    napi_value reason = NULL;
    if (src_sig) napi_get_named_property(env, src_sig, "reason", &reason);
    if (out_sig) abort_trigger_signal(env, out_sig, reason);
  }
  napi_value undef = NULL;
  napi_get_undefined(env, &undef);
  return undef;
}

static napi_value c_abort_signal_static_any(napi_env env, napi_callback_info info) {
  size_t argc = 1;
  napi_value arg0 = NULL;
  napi_get_cb_info(env, info, &argc, &arg0, NULL, NULL);
  napi_value global = NULL;
  napi_value arr_ctor = NULL;
  napi_value from_fn = NULL;
  napi_value arr = NULL;
  if (argc >= 1 && arg0 &&
      napi_get_global(env, &global) == napi_ok && global &&
      napi_get_named_property(env, global, "Array", &arr_ctor) == napi_ok && arr_ctor &&
      napi_get_named_property(env, arr_ctor, "from", &from_fn) == napi_ok && from_fn) {
    napi_call_function(env, arr_ctor, from_fn, 1, &arg0, &arr);
  }
  uint32_t len = 0;
  if (arr) napi_get_array_length(env, arr, &len);
  for (uint32_t i = 0; i < len; ++i) {
    napi_value s = NULL;
    if (napi_get_element(env, arr, i, &s) == napi_ok && s) {
      napi_value ab = NULL;
      bool is_ab = false;
      if (napi_get_named_property(env, s, "aborted", &ab) == napi_ok && ab &&
          napi_get_value_bool(env, ab, &is_ab) == napi_ok && is_ab) {
        napi_value r = NULL;
        napi_get_named_property(env, s, "reason", &r);
        napi_value out = abort_create_signal(env);
        abort_trigger_signal(env, out, r);
        return out;
      }
    }
  }
  napi_value out = abort_create_signal(env);
  napi_value out_st = abort_get_state(env, out);
  napi_value sym = abort_get_state_sym(env);
  napi_value he_fn = NULL;
  napi_create_function(env, "handleEvent", NAPI_AUTO_LENGTH, c_abort_any_handle_event, NULL, &he_fn);
  napi_value unsubs = NULL;
  napi_create_array_with_length(env, 0, &unsubs);
  uint32_t unsub_i = 0;
  for (uint32_t i = 0; i < len; ++i) {
    napi_value s = NULL;
    if (napi_get_element(env, arr, i, &s) == napi_ok && s) {
      napi_value add_fn = NULL;
      napi_valuetype ft = napi_undefined;
      if (napi_get_named_property(env, s, "addEventListener", &add_fn) == napi_ok && add_fn &&
          napi_typeof(env, add_fn, &ft) == napi_ok && ft == napi_function) {
        napi_value listener_obj = NULL;
        napi_value pair = NULL;
        napi_create_object(env, &listener_obj);
        napi_create_object(env, &pair);
        napi_set_named_property(env, pair, "out", out);
        napi_set_named_property(env, pair, "src", s);
        if (sym) {
          napi_property_descriptor d = {NULL, sym, NULL, NULL, NULL, pair, (napi_property_attributes)0, NULL};
          napi_define_properties(env, listener_obj, 1, &d);
        }
        napi_set_named_property(env, listener_obj, "handleEvent", he_fn);
        napi_value ev_str = NULL;
        napi_create_string_utf8(env, "abort", 5, &ev_str);
        napi_value args[2] = {ev_str, listener_obj};
        napi_value ignored = NULL;
        if (napi_call_function(env, s, add_fn, 2, args, &ignored) == napi_ok && unsubs) {
          napi_value unsub_entry = NULL;
          if (napi_create_object(env, &unsub_entry) == napi_ok && unsub_entry) {
            napi_set_named_property(env, unsub_entry, "src", s);
            napi_set_named_property(env, unsub_entry, "listener", listener_obj);
            napi_set_element(env, unsubs, unsub_i++, unsub_entry);
          }
        } else {
          clear_secondary_napi_exc(env);
        }
      }
    }
  }
  if (out_st && unsubs && unsub_i > 0) {
    napi_set_named_property(env, out_st, "unsubs", unsubs);
  }
  return out;
}

static napi_value c_abort_timeout_cb(napi_env env, napi_callback_info info) {
  void *raw_data = NULL;
  napi_get_cb_info(env, info, NULL, NULL, NULL, &raw_data);
  AbortTimeoutNode *node = (AbortTimeoutNode *)raw_data;
  napi_value undef = NULL;
  napi_get_undefined(env, &undef);
  if (!node || node->cleared || node->sig_dead || !node->sig_ref) {
    return undef;
  }
  node->cleared = 1;
  node->timer_id = 0;
  napi_value sig = NULL;
  if (napi_get_reference_value(env, node->sig_ref, &sig) != napi_ok) {
    sig = NULL;
  }
  if (node->strong) {
    napi_reference_unref(env, node->sig_ref, NULL);
    node->strong = 0;
  }
  napi_delete_reference(env, node->sig_ref);
  node->sig_ref = NULL;
  if (sig) {
    napi_value terr = abort_make_error(env, "TimeoutError", "signal timed out");
    abort_trigger_signal(env, sig, terr);
  }
  return undef;
}

static napi_value c_abort_signal_static_timeout(napi_env env, napi_callback_info info) {
  size_t argc = 1;
  napi_value arg0 = NULL;
  void *raw_data = NULL;
  napi_get_cb_info(env, info, &argc, &arg0, NULL, &raw_data);
  RuntimeShell *shell = (RuntimeShell *)raw_data;
  napi_value sig = abort_create_signal(env);
  napi_value st = abort_get_state(env, sig);
  napi_value global = NULL;
  napi_value set_to = NULL;
  napi_valuetype st_t = napi_undefined;
  if (napi_get_global(env, &global) == napi_ok && global &&
      napi_get_named_property(env, global, "setTimeout", &set_to) == napi_ok && set_to &&
      napi_typeof(env, set_to, &st_t) == napi_ok && st_t == napi_function) {
    AbortTimeoutNode *node = (AbortTimeoutNode *)calloc(1, sizeof(AbortTimeoutNode));
    if (node) {
      napi_value cb_fn = NULL;
      if (napi_create_reference(env, sig, 0, &node->sig_ref) == napi_ok && node->sig_ref &&
          napi_create_function(
              env, "abortTimeout", NAPI_AUTO_LENGTH, c_abort_timeout_cb, node, &cb_fn) == napi_ok &&
          cb_fn) {
        if (napi_add_finalizer(env, sig, node, abort_timeout_sig_finalize, NULL, NULL) != napi_ok) {
          node->sig_dead = 1;
        }
        if (napi_add_finalizer(env, cb_fn, node, abort_timeout_cb_finalize, NULL, NULL) != napi_ok) {
          node->cb_dead = 1;
        }
        if (st) {
          napi_value ext = NULL;
          if (napi_create_external(env, node, NULL, NULL, &ext) == napi_ok && ext) {
            napi_set_named_property(env, st, "_timeoutNode", ext);
          }
        }
        napi_value ms = arg0;
        if (!ms) napi_create_int32(env, 0, &ms);
        napi_value to_args[2] = {cb_fn, ms};
        napi_value tid_val = NULL;
        if (napi_call_function(env, global, set_to, 2, to_args, &tid_val) == napi_ok && tid_val) {
          int64_t tid_i64 = 0;
          if (napi_get_value_int64(env, tid_val, &tid_i64) == napi_ok && tid_i64 > 0) {
            node->timer_id = tid_i64;
          }
          if (st) {
            napi_set_named_property(env, st, "timerId", tid_val);
          }
          if (shell) {
            node->shell = shell;
            node->in_list = 1;
            node->next = shell->abort_timeouts;
            shell->abort_timeouts = node;
          }
        } else {
          clear_secondary_napi_exc(env);
          node->cleared = 1;
          napi_delete_reference(env, node->sig_ref);
          node->sig_ref = NULL;
          if (node->sig_dead && node->cb_dead) {
            free(node);
          }
        }
      } else {
        if (node->sig_ref) {
          napi_delete_reference(env, node->sig_ref);
        }
        free(node);
      }
    }
  }
  return sig;
}

static napi_value c_abort_controller_ctor(napi_env env, napi_callback_info info) {
  napi_value this_arg = NULL;
  napi_get_cb_info(env, info, NULL, NULL, &this_arg, NULL);
  napi_value sig = abort_create_signal(env);
  napi_property_descriptor sig_desc = {
      "signal", NULL, NULL, NULL, NULL, sig,
      (napi_property_attributes)(napi_enumerable | napi_configurable), NULL};
  napi_define_properties(env, this_arg, 1, &sig_desc);
  return this_arg;
}

static napi_value c_abort_controller_abort(napi_env env, napi_callback_info info) {
  size_t argc = 1;
  napi_value arg0 = NULL;
  napi_value this_arg = NULL;
  napi_get_cb_info(env, info, &argc, &arg0, &this_arg, NULL);
  napi_value sig = NULL;
  if (this_arg && napi_get_named_property(env, this_arg, "signal", &sig) == napi_ok && sig) {
    abort_trigger_signal(env, sig, argc >= 1 ? arg0 : NULL);
  }
  napi_value undef = NULL;
  napi_get_undefined(env, &undef);
  return undef;
}

#if defined(_WIN32)
typedef long (__stdcall *mbt_bcrypt_gen_random_fn)(
    void *,
    unsigned char *,
    unsigned long,
    unsigned long);
extern unsigned char __stdcall SystemFunction036(void *, unsigned long);

static int rt_fill_os_csprng(uint8_t *dst, size_t len) {
  if (len == 0) return 1;
  static mbt_bcrypt_gen_random_fn s_bcrypt = NULL;
  static int s_bcrypt_checked = 0;
  if (!s_bcrypt_checked) {
    HMODULE h = LoadLibraryW(L"bcrypt.dll");
    if (h) {
      s_bcrypt = (mbt_bcrypt_gen_random_fn)(void *)GetProcAddress(h, "BCryptGenRandom");
    }
    s_bcrypt_checked = 1;
  }
  size_t off = 0;
  while (off < len) {
    unsigned long chunk =
        (len - off > 0x7FFFFFFFul) ? 0x7FFFFFFFul : (unsigned long)(len - off);
    if (s_bcrypt) {
      /* BCRYPT_USE_SYSTEM_PREFERRED_RNG = 0x00000002 */
      if (s_bcrypt(NULL, dst + off, chunk, 0x00000002ul) != 0) return 0;
    } else {
      if (!SystemFunction036(dst + off, chunk)) return 0;
    }
    off += (size_t)chunk;
  }
  return 1;
}
#elif defined(__APPLE__) || defined(__ANDROID__)
static int rt_fill_os_csprng(uint8_t *dst, size_t len) {
  if (len == 0) return 1;
  arc4random_buf(dst, len);
  return 1;
}
#else
static int rt_fill_os_csprng(uint8_t *dst, size_t len) {
  if (len == 0) return 1;
  size_t off = 0;
#ifdef HERMES_HAVE_GETRANDOM
  while (off < len) {
    ssize_t r = getrandom(dst + off, len - off, 0);
    if (r > 0) {
      off += (size_t)r;
      continue;
    }
    if (r < 0 && errno == EINTR) continue;
    if (r < 0 && errno == ENOSYS) break;
    return 0;
  }
  if (off == len) return 1;
#endif
  int fd = open("/dev/urandom", O_RDONLY | O_CLOEXEC);
  if (fd < 0) return 0;
  while (off < len) {
    ssize_t r = read(fd, dst + off, len - off);
    if (r > 0) {
      off += (size_t)r;
      continue;
    }
    if (r < 0 && errno == EINTR) continue;
    close(fd);
    return 0;
  }
  close(fd);
  return 1;
}
#endif

static int is_integer_typedarray_c(napi_typedarray_type t) {
  switch (t) {
    case napi_int8_array:
    case napi_uint8_array:
    case napi_uint8_clamped_array:
    case napi_int16_array:
    case napi_uint16_array:
    case napi_int32_array:
    case napi_uint32_array:
    case napi_bigint64_array:
    case napi_biguint64_array:
      return 1;
    default:
      return 0;
  }
}

static napi_value c_crypto_get_random_values(napi_env env, napi_callback_info info) {
  size_t argc = 1;
  napi_value arg0 = NULL;
  napi_get_cb_info(env, info, &argc, &arg0, NULL, NULL);
  bool is_ta = false;
  if (argc < 1 || !arg0 || napi_is_typedarray(env, arg0, &is_ta) != napi_ok || !is_ta) {
    napi_throw_type_error(
        env, "ERR_INVALID_ARG", "crypto.getRandomValues requires an integer TypedArray");
    return NULL;
  }
  napi_typedarray_type ta_type = napi_uint8_array;
  size_t elem_len = 0;
  void *data = NULL;
  napi_value ab = NULL;
  size_t byte_off = 0;
  if (napi_get_typedarray_info(env, arg0, &ta_type, &elem_len, &data, &ab, &byte_off) != napi_ok ||
      !is_integer_typedarray_c(ta_type)) {
    napi_throw_type_error(
        env, "ERR_INVALID_ARG", "crypto.getRandomValues requires an integer TypedArray");
    return NULL;
  }
  bool detached = false;
  if (ab && napi_is_detached_arraybuffer(env, ab, &detached) == napi_ok && detached) {
    napi_throw_type_error(
        env, "ERR_DETACHED", "crypto.getRandomValues: ArrayBuffer is detached");
    return NULL;
  }
  size_t elem_sz = typedarray_elem_size(ta_type);
  if (elem_len > 65536u / elem_sz) {
    napi_throw_range_error(
        env, "QuotaExceededError", "crypto.getRandomValues quota exceeded (max 65536 bytes)");
    return NULL;
  }
  size_t byte_len = elem_len * elem_sz;
  if (byte_len > 0 && data) {
    if (!rt_fill_os_csprng((uint8_t *)data, byte_len)) {
      napi_throw_error(env, "ERR_CSPRNG", "OS CSPRNG failed");
      return NULL;
    }
  }
  return arg0;
}

static void install_missing_web_byte_primitives(RuntimeShell *s) {
  if (!s || !s->rt) return;
  napi_env env = (napi_env)hk_runtime_napi_env(s->rt);
  if (!env) return;
  napi_handle_scope scope = NULL;
  if (napi_open_handle_scope(env, &scope) != napi_ok) return;

  napi_value global = NULL;
  if (napi_get_global(env, &global) == napi_ok && global) {
    /* Override `crypto.getRandomValues` so prebuilt `libhermes-kit.a` slices get
     * the corrected `elem_len * elem_sz` byte-length calculation & quota check. */
    napi_value crypto_obj = NULL;
    if (napi_get_named_property(env, global, "crypto", &crypto_obj) == napi_ok && crypto_obj) {
      napi_valuetype ct = napi_undefined;
      if (napi_typeof(env, crypto_obj, &ct) == napi_ok && ct == napi_object) {
        napi_property_descriptor grv_desc = {
            "getRandomValues",
            NULL,
            c_crypto_get_random_values,
            NULL,
            NULL,
            NULL,
            (napi_property_attributes)(napi_writable | napi_configurable),
            NULL};
        napi_define_properties(env, crypto_obj, 1, &grv_desc);
      }
    }
    napi_value u8_ctor = NULL;
    if (napi_get_named_property(env, global, "Uint8Array", &u8_ctor) == napi_ok && u8_ctor) {
      napi_valuetype u8t = napi_undefined;
      if (napi_typeof(env, u8_ctor, &u8t) == napi_ok && (u8t == napi_function || u8t == napi_object)) {
        napi_define_method_if_missing(env, u8_ctor, "fromBase64", c_u8_from_base64);
        napi_define_method_if_missing(env, u8_ctor, "fromHex", c_u8_from_hex);
        napi_value u8_proto = NULL;
        if (napi_get_named_property(env, u8_ctor, "prototype", &u8_proto) == napi_ok && u8_proto) {
          napi_define_method_if_missing(env, u8_proto, "toBase64", c_u8_to_base64);
          napi_define_method_if_missing(env, u8_proto, "toHex", c_u8_to_hex);
        }
      }
    }

    napi_define_method_if_missing(env, global, "atob", c_atob);
    napi_define_method_if_missing(env, global, "btoa", c_btoa);

    if (!napi_has_own_utf8(env, global, "TextEncoder")) {
      napi_value te_ctor = NULL;
      napi_property_descriptor te_descs[2] = {
          {"encode", NULL, c_text_encoder_encode, NULL, NULL, NULL,
           (napi_property_attributes)(napi_writable | napi_configurable), NULL},
          {"encodeInto", NULL, c_text_encoder_encode_into, NULL, NULL, NULL,
           (napi_property_attributes)(napi_writable | napi_configurable), NULL},
      };
      if (napi_define_class(
              env, "TextEncoder", NAPI_AUTO_LENGTH, c_text_encoder_ctor, NULL, 2, te_descs, &te_ctor) == napi_ok &&
          te_ctor) {
        napi_value te_proto = NULL;
        napi_value utf8_str = NULL;
        if (napi_get_named_property(env, te_ctor, "prototype", &te_proto) == napi_ok &&
            te_proto &&
            napi_create_string_utf8(env, "utf-8", 5, &utf8_str) == napi_ok &&
            utf8_str) {
          napi_property_descriptor enc_desc = {
              "encoding", NULL, NULL, NULL, NULL, utf8_str, napi_configurable, NULL};
          napi_define_properties(env, te_proto, 1, &enc_desc);
        }
        napi_define_value_if_missing(env, global, "TextEncoder", te_ctor);
      }
    }

    if (!napi_has_own_utf8(env, global, "TextDecoder")) {
      napi_value td_ctor = NULL;
      napi_property_descriptor td_descs[1] = {
          {"decode", NULL, c_text_decoder_decode, NULL, NULL, NULL,
           (napi_property_attributes)(napi_writable | napi_configurable), NULL},
      };
      if (napi_define_class(
              env, "TextDecoder", NAPI_AUTO_LENGTH, c_text_decoder_ctor, NULL, 1, td_descs, &td_ctor) == napi_ok &&
          td_ctor) {
        napi_define_value_if_missing(env, global, "TextDecoder", td_ctor);
      }
    }

    napi_define_method_if_missing(env, global, "queueMicrotask", c_queue_microtask);

    if (!napi_has_own_utf8(env, global, "AbortSignal")) {
      napi_value as_ctor = NULL;
      napi_property_descriptor as_descs[10] = {
          {"aborted", NULL, NULL, c_abort_signal_get_aborted, NULL, NULL,
           (napi_property_attributes)(napi_enumerable | napi_configurable), NULL},
          {"reason", NULL, NULL, c_abort_signal_get_reason, NULL, NULL,
           (napi_property_attributes)(napi_enumerable | napi_configurable), NULL},
          {"onabort", NULL, NULL, c_abort_signal_get_onabort, c_abort_signal_set_onabort, NULL,
           (napi_property_attributes)(napi_enumerable | napi_configurable), NULL},
          {"throwIfAborted", NULL, c_abort_signal_throw_if_aborted, NULL, NULL, NULL,
           (napi_property_attributes)(napi_writable | napi_configurable), NULL},
          {"addEventListener", NULL, c_abort_signal_add_listener, NULL, NULL, NULL,
           (napi_property_attributes)(napi_writable | napi_configurable), NULL},
          {"removeEventListener", NULL, c_abort_signal_remove_listener, NULL, NULL, NULL,
           (napi_property_attributes)(napi_writable | napi_configurable), NULL},
          {"dispatchEvent", NULL, c_abort_signal_dispatch_event, NULL, NULL, NULL,
           (napi_property_attributes)(napi_writable | napi_configurable), NULL},
          {"abort", NULL, c_abort_signal_static_abort, NULL, NULL, NULL,
           (napi_property_attributes)(napi_static | napi_writable | napi_configurable), NULL},
          {"any", NULL, c_abort_signal_static_any, NULL, NULL, NULL,
           (napi_property_attributes)(napi_static | napi_writable | napi_configurable), NULL},
          {"timeout", NULL, c_abort_signal_static_timeout, NULL, NULL, NULL,
           (napi_property_attributes)(napi_static | napi_writable | napi_configurable), s},
      };
      if (napi_define_class(
              env, "AbortSignal", NAPI_AUTO_LENGTH, c_abort_signal_ctor, NULL, 10, as_descs, &as_ctor) == napi_ok &&
          as_ctor) {
        napi_define_value_if_missing(env, global, "AbortSignal", as_ctor);
      }
    }

    if (!napi_has_own_utf8(env, global, "AbortController")) {
      napi_value ac_ctor = NULL;
      napi_property_descriptor ac_descs[1] = {
          {"abort", NULL, c_abort_controller_abort, NULL, NULL, NULL,
           (napi_property_attributes)(napi_writable | napi_configurable), NULL},
      };
      if (napi_define_class(
              env, "AbortController", NAPI_AUTO_LENGTH, c_abort_controller_ctor, NULL, 1, ac_descs, &ac_ctor) == napi_ok &&
          ac_ctor) {
        napi_define_value_if_missing(env, global, "AbortController", ac_ctor);
      }
    }
  }

  napi_close_handle_scope(env, scope);
}

MOONBIT_FFI_EXPORT void mbt_hermes_ensure_web_byte_primitives(RuntimeShell *s) {
  if (!rt_usable(s)) return;
  if (hk_runtime_check_owner(s->rt) != HK_OK) return;
  HERMES_WITH_GIL_RELEASE({
    install_missing_web_byte_primitives(s);
  });
}

/* --- Native Property Definitions & Lazy Materializing Accessors ---------- */

static int32_t define_data_property_unlocked(
    RuntimeShell *s,
    napi_env env,
    ValueShell *target,
    int32_t has_target,
    const uint16_t *name_u16,
    size_t name_len,
    ValueShell *val,
    int32_t writable,
    int32_t enumerable,
    int32_t configurable) {
  int32_t rc = HK_OK;
  napi_handle_scope scope = NULL;
  if (napi_open_handle_scope(env, &scope) != napi_ok) {
    return HK_ERR_OOM;
  }
  napi_value target_nv = NULL;
  if (!has_target) {
    if (napi_get_global(env, &target_nv) != napi_ok || !target_nv) {
      rc = HK_ERR_TYPE;
    }
  } else {
    rc = unbox_shell_value_napi(s, target, env, &target_nv);
    if (rc == HK_OK) {
      napi_valuetype tvt = napi_undefined;
      if (napi_typeof(env, target_nv, &tvt) != napi_ok ||
          (tvt != napi_object && tvt != napi_function)) {
        rc = HK_ERR_TYPE;
      }
    }
  }
  napi_value val_nv = NULL;
  if (rc == HK_OK) {
    rc = unbox_shell_value_napi(s, val, env, &val_nv);
  }
  if (rc == HK_OK) {
    napi_value key_nv = NULL;
    napi_status st = napi_create_string_utf16(
        env, (const char16_t *)(name_len > 0 ? name_u16 : (const uint16_t *)u""), name_len, &key_nv);
    if (st != napi_ok || !key_nv) {
      rc = status_from_pending_napi_exc(s, env);
    } else {
      int attrs = 0;
      if (writable) attrs |= (int)napi_writable;
      if (enumerable) attrs |= (int)napi_enumerable;
      if (configurable) attrs |= (int)napi_configurable;
      napi_property_descriptor desc = {
          NULL,
          key_nv,
          NULL,
          NULL,
          NULL,
          val_nv,
          (napi_property_attributes)attrs,
          NULL};
      st = napi_define_properties(env, target_nv, 1, &desc);
      if (st != napi_ok) {
        rc = status_from_pending_napi_exc(s, env);
      }
    }
  }
  napi_close_handle_scope(env, scope);
  return rc;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_define_data_property(
    RuntimeShell *s,
    ValueShell *target,
    int32_t has_target,
    moonbit_string_t name,
    ValueShell *val,
    int32_t writable,
    int32_t enumerable,
    int32_t configurable) {
  if (!rt_usable(s)) return HK_ERR_CLOSED;
  int32_t orc = hk_runtime_check_owner(s->rt);
  if (orc != HK_OK) return orc;
  hk_clear_error(s->rt);
  shell_clear_error(s);

  const uint16_t *name_u16 = (const uint16_t *)name;
  size_t name_len = mbt_str_len(name);
  if (!name_u16 && name_len > 0) return HK_ERR_INVALID_ARG;

  napi_env env = (napi_env)hk_runtime_napi_env(s->rt);
  if (!env) return HK_ERR_CLOSED;

  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_RELEASE({
    rc = define_data_property_unlocked(
        s, env, target, has_target, name_u16, name_len, val, writable, enumerable, configurable);
  });
  leave_shell_call(s);
  return rc;
}

typedef struct {
  RuntimeShell *shell;
  napi_env env;
  napi_value result_val;
  int has_result;
  uint16_t *err_u16;
  size_t err_len;
} LazyInitCtx;

static void drop_lazy_slot_cb_locked(LazyPropSlot *slot) {
  if (slot->cb_id >= 0 && slot->drop_cb) {
    int32_t cid = slot->cb_id;
    mbt_drop_cb_fn drp = slot->drop_cb;
    slot->cb_id = -1;
    slot->drop_cb = NULL;
    HERMES_WITH_GIL_HOLD({
      drp(cid);
    });
  }
}

static napi_value c_lazy_getter(napi_env env, napi_callback_info info);

static napi_value c_lazy_setter(napi_env env, napi_callback_info info) {
  size_t argc = 1;
  napi_value arg0 = NULL;
  napi_value this_arg = NULL;
  void *raw_data = NULL;
  napi_get_cb_info(env, info, &argc, &arg0, &this_arg, &raw_data);
  LazyPropSlot *slot = (LazyPropSlot *)raw_data;
  napi_value undef = NULL;
  napi_get_undefined(env, &undef);
  if (!slot || slot->disposed || !this_arg) {
    return undef;
  }
  if (argc < 1 || !arg0) arg0 = undef;

  napi_value key_nv = NULL;
  if (napi_create_string_utf16(
          env,
          (const char16_t *)(slot->name_len > 0 ? slot->name_u16 : (const uint16_t *)u""),
          slot->name_len,
          &key_nv) != napi_ok ||
      !key_nv) {
    return undef;
  }

  int attrs = (int)napi_writable | (int)napi_configurable;
  if (slot->enumerable) attrs |= (int)napi_enumerable;
  napi_property_descriptor desc = {
      NULL, key_nv, NULL, NULL, NULL, arg0, (napi_property_attributes)attrs, NULL};
  napi_define_properties(env, this_arg, 1, &desc);

  bool is_target = false;
  if (slot->target_ref) {
    napi_value target_nv = NULL;
    if (napi_get_reference_value(env, slot->target_ref, &target_nv) == napi_ok && target_nv) {
      napi_strict_equals(env, this_arg, target_nv, &is_target);
    }
  }
  if (is_target) {
    if (slot->initializing) {
      slot->overwritten_during_init = 1;
    } else {
      slot->materialized = 1;
      drop_lazy_slot_cb_locked(slot);
    }
  }
  return undef;
}

static napi_value c_lazy_getter(napi_env env, napi_callback_info info) {
  void *raw_data = NULL;
  napi_get_cb_info(env, info, NULL, NULL, NULL, &raw_data);
  LazyPropSlot *slot = (LazyPropSlot *)raw_data;
  if (!slot || slot->disposed) {
    napi_throw_error(env, "ERR_LAZY_DISPOSED", "lazy property accessed after runtime close");
    return NULL;
  }
  RuntimeShell *sh = (RuntimeShell *)(uintptr_t)slot->weak_shell_addr;
  if (!sh || sh->close_requested || !sh->rt) {
    napi_throw_error(env, "ERR_CLOSED", "runtime is closing");
    return NULL;
  }
  if (slot->initializing) {
    napi_throw_error(
        env,
        "ERR_LAZY_RECURSION",
        "recursive read of lazy property while initializing");
    return NULL;
  }
  if (slot->materialized) {
    napi_value undef = NULL;
    napi_get_undefined(env, &undef);
    if (slot->target_ref) {
      napi_value target_nv = NULL;
      napi_value key_nv = NULL;
      if (napi_get_reference_value(env, slot->target_ref, &target_nv) == napi_ok &&
          target_nv &&
          napi_create_string_utf16(
              env,
              (const char16_t *)(slot->name_len > 0 ? slot->name_u16 : (const uint16_t *)u""),
              slot->name_len,
              &key_nv) == napi_ok &&
          key_nv) {
        bool has = false;
        napi_value cur_v = NULL;
        if (napi_has_own_property(env, target_nv, key_nv, &has) == napi_ok && has) {
          /* Only reachable if JS kept a direct reference to the raw getter fn */
          (void)cur_v;
        }
      }
    }
    return undef;
  }

  slot->initializing = 1;
  slot->overwritten_during_init = 0;

  LazyInitCtx lctx;
  lctx.shell = sh;
  lctx.env = env;
  lctx.result_val = NULL;
  lctx.has_result = 0;
  lctx.err_u16 = NULL;
  lctx.err_len = 0;

  int32_t rc = HK_OK;
  HERMES_WITH_GIL_HOLD({
    enter_shell_call(sh);
    rc = slot->init_invoke(
        slot->cb_id,
        slot->weak_shell_addr,
        (uint64_t)(uintptr_t)&lctx);
    leave_shell_call(sh);
  });
  slot->initializing = 0;

  if (slot->disposed || !sh->rt || sh->close_requested) {
    free(lctx.err_u16);
    napi_throw_error(env, "ERR_CLOSED", "runtime is closing");
    return NULL;
  }

  napi_value target_nv = NULL;
  napi_value key_nv = NULL;
  int have_target_key = 0;
  if (slot->target_ref &&
      napi_get_reference_value(env, slot->target_ref, &target_nv) == napi_ok &&
      target_nv &&
      napi_create_string_utf16(
          env,
          (const char16_t *)(slot->name_len > 0 ? slot->name_u16 : (const uint16_t *)u""),
          slot->name_len,
          &key_nv) == napi_ok &&
      key_nv) {
    have_target_key = 1;
  }

  if (rc != HK_OK || !lctx.has_result || !lctx.result_val) {
    bool pending = false;
    if (napi_is_exception_pending(env, &pending) == napi_ok && pending) {
      napi_value ignored = NULL;
      napi_get_and_clear_last_exception(env, &ignored);
    }
    if (slot->overwritten_during_init && have_target_key) {
      slot->overwritten_during_init = 0;
      int attrs = (int)napi_configurable;
      if (slot->enumerable) attrs |= (int)napi_enumerable;
      napi_property_descriptor restore_desc = {
          NULL, key_nv, NULL, c_lazy_getter, c_lazy_setter, NULL,
          (napi_property_attributes)attrs, slot};
      napi_define_properties(env, target_nv, 1, &restore_desc);
    }
    if (lctx.err_u16 && lctx.err_len > 0) {
      napi_value msg_v = NULL;
      napi_value err_v = NULL;
      if (napi_create_string_utf16(env, (const char16_t *)lctx.err_u16, lctx.err_len, &msg_v) == napi_ok &&
          msg_v &&
          napi_create_error(env, NULL, msg_v, &err_v) == napi_ok &&
          err_v) {
        free(lctx.err_u16);
        napi_throw(env, err_v);
        return NULL;
      }
    }
    free(lctx.err_u16);
    napi_throw_error(env, "ERR_LAZY_INIT", "lazy property initializer failed");
    return NULL;
  }

  free(lctx.err_u16);
  lctx.err_u16 = NULL;

  if (have_target_key) {
    int attrs = (int)napi_writable | (int)napi_configurable;
    if (slot->enumerable) attrs |= (int)napi_enumerable;
    napi_property_descriptor data_desc = {
        NULL,
        key_nv,
        NULL,
        NULL,
        NULL,
        lctx.result_val,
        (napi_property_attributes)attrs,
        NULL};
    napi_define_properties(env, target_nv, 1, &data_desc);
  }
  slot->materialized = 1;
  slot->overwritten_during_init = 0;
  drop_lazy_slot_cb_locked(slot);
  return lctx.result_val;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_lazy_ctx_set_result(uint64_t ctx_raw, ValueShell *vs) {
  LazyInitCtx *lctx = (LazyInitCtx *)(uintptr_t)ctx_raw;
  if (!lctx || !lctx->shell || !lctx->env) return HK_ERR_INVALID_ARG;
  napi_value nv = NULL;
  int32_t rc = unbox_shell_value_napi(lctx->shell, vs, lctx->env, &nv);
  if (rc != HK_OK) return rc;
  lctx->result_val = nv;
  lctx->has_result = 1;
  return HK_OK;
}

MOONBIT_FFI_EXPORT void mbt_hermes_lazy_ctx_set_error(uint64_t ctx_raw, moonbit_string_t msg) {
  LazyInitCtx *lctx = (LazyInitCtx *)(uintptr_t)ctx_raw;
  if (!lctx) return;
  if (lctx->err_u16) {
    free(lctx->err_u16);
    lctx->err_u16 = NULL;
    lctx->err_len = 0;
  }
  const uint16_t *u16 = (const uint16_t *)msg;
  size_t n = mbt_str_len(msg);
  if (!u16 || n == 0) return;
  uint16_t *copy = (uint16_t *)malloc(n * sizeof(uint16_t));
  if (!copy) return;
  memcpy(copy, u16, n * sizeof(uint16_t));
  lctx->err_u16 = copy;
  lctx->err_len = n;
}

static int32_t define_lazy_property_unlocked(
    RuntimeShell *s,
    napi_env env,
    ValueShell *target_opt,
    int32_t has_target,
    LazyPropSlot *slot,
    size_t name_len,
    int32_t enumerable) {
  int32_t rc = HK_OK;
  napi_handle_scope scope = NULL;
  if (napi_open_handle_scope(env, &scope) != napi_ok) {
    return HK_ERR_OOM;
  }
  napi_value target_nv = NULL;
  if (!has_target) {
    if (napi_get_global(env, &target_nv) != napi_ok || !target_nv) {
      rc = HK_ERR_TYPE;
    }
  } else {
    rc = unbox_shell_value_napi(s, target_opt, env, &target_nv);
    if (rc == HK_OK) {
      napi_valuetype tvt = napi_undefined;
      if (napi_typeof(env, target_nv, &tvt) != napi_ok ||
          (tvt != napi_object && tvt != napi_function)) {
        rc = HK_ERR_TYPE;
      }
    }
  }
  if (rc == HK_OK) {
    if (napi_create_reference(env, target_nv, 0, &slot->target_ref) != napi_ok ||
        !slot->target_ref) {
      rc = HK_ERR_OOM;
    }
  }
  if (rc == HK_OK) {
    napi_value key_nv = NULL;
    napi_status st = napi_create_string_utf16(
        env,
        (const char16_t *)(name_len > 0 ? slot->name_u16 : (const uint16_t *)u""),
        name_len,
        &key_nv);
    if (st != napi_ok || !key_nv) {
      rc = status_from_pending_napi_exc(s, env);
    } else {
      int attrs = (int)napi_configurable;
      if (enumerable) attrs |= (int)napi_enumerable;
      napi_property_descriptor desc = {
          NULL,
          key_nv,
          NULL,
          c_lazy_getter,
          c_lazy_setter,
          NULL,
          (napi_property_attributes)attrs,
          slot};
      st = napi_define_properties(env, target_nv, 1, &desc);
      if (st != napi_ok) {
        rc = status_from_pending_napi_exc(s, env);
      }
    }
  }
  napi_close_handle_scope(env, scope);
  return rc;
}

static int32_t define_lazy_property_impl(
    RuntimeShell *s,
    ValueShell *target_opt,
    int32_t has_target,
    moonbit_string_t name,
    int32_t enumerable,
    int32_t cb_id,
    void *invoke,
    void *drop_cb) {
  if (!rt_usable(s)) {
    if (drop_cb) ((mbt_drop_cb_fn)drop_cb)(cb_id);
    return HK_ERR_CLOSED;
  }
  int32_t orc = hk_runtime_check_owner(s->rt);
  if (orc != HK_OK) {
    if (drop_cb) ((mbt_drop_cb_fn)drop_cb)(cb_id);
    return orc;
  }
  hk_clear_error(s->rt);
  shell_clear_error(s);

  const uint16_t *name_u16 = (const uint16_t *)name;
  size_t name_len = mbt_str_len(name);
  if ((!name_u16 && name_len > 0) || !invoke) {
    if (drop_cb) ((mbt_drop_cb_fn)drop_cb)(cb_id);
    return HK_ERR_INVALID_ARG;
  }

  napi_env env = (napi_env)hk_runtime_napi_env(s->rt);
  if (!env) {
    if (drop_cb) ((mbt_drop_cb_fn)drop_cb)(cb_id);
    return HK_ERR_CLOSED;
  }

  LazyPropSlot *slot = (LazyPropSlot *)calloc(1, sizeof(LazyPropSlot));
  if (!slot) {
    if (drop_cb) ((mbt_drop_cb_fn)drop_cb)(cb_id);
    return HK_ERR_OOM;
  }
  slot->cb_id = cb_id;
  slot->weak_shell_addr = (uint64_t)(uintptr_t)s;
  slot->init_invoke = (mbt_lazy_init_fn)invoke;
  slot->drop_cb = (mbt_drop_cb_fn)drop_cb;
  slot->enumerable = enumerable ? 1 : 0;
  slot->name_len = name_len;
  if (name_len > 0) {
    slot->name_u16 = (uint16_t *)malloc(name_len * sizeof(uint16_t));
    if (!slot->name_u16) {
      free(slot);
      if (drop_cb) ((mbt_drop_cb_fn)drop_cb)(cb_id);
      return HK_ERR_OOM;
    }
    memcpy(slot->name_u16, name_u16, name_len * sizeof(uint16_t));
  }

  int32_t rc = HK_OK;
  enter_shell_call(s);
  HERMES_WITH_GIL_RELEASE({
    rc = define_lazy_property_unlocked(
        s, env, target_opt, has_target, slot, name_len, enumerable);
  });
  leave_shell_call(s);

  if (rc != HK_OK) {
    if (slot->target_ref && env) {
      napi_delete_reference(env, slot->target_ref);
      slot->target_ref = NULL;
    }
    if (slot->cb_id >= 0 && slot->drop_cb) {
      slot->drop_cb(slot->cb_id);
      slot->cb_id = -1;
    }
    free(slot->name_u16);
    free(slot);
    return rc;
  }

  slot->next = s->lazy_slots;
  s->lazy_slots = slot;
  return HK_OK;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_define_global_lazy_property(
    RuntimeShell *s,
    moonbit_string_t name,
    int32_t enumerable,
    int32_t cb_id,
    void *invoke,
    void *drop_cb) {
  return define_lazy_property_impl(s, NULL, 0, name, enumerable, cb_id, invoke, drop_cb);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_define_target_lazy_property(
    RuntimeShell *s,
    ValueShell *target,
    moonbit_string_t name,
    int32_t enumerable,
    int32_t cb_id,
    void *invoke,
    void *drop_cb) {
  return define_lazy_property_impl(s, target, 1, name, enumerable, cb_id, invoke, drop_cb);
}

MOONBIT_FFI_EXPORT void mbt_hermes_gil_stats_reset(void) {
  gil_stat_zero(&g_gil_stat_locks);
  gil_stat_zero(&g_gil_stat_unlocks);
  gil_stat_zero(&g_gil_stat_releases);
  gil_stat_zero(&g_gil_stat_leaf_releases);
  gil_stat_zero(&g_gil_stat_contentions);
}

MOONBIT_FFI_EXPORT int64_t mbt_hermes_gil_stat_locks(void) {
  return gil_stat_load(&g_gil_stat_locks);
}

MOONBIT_FFI_EXPORT int64_t mbt_hermes_gil_stat_unlocks(void) {
  return gil_stat_load(&g_gil_stat_unlocks);
}

MOONBIT_FFI_EXPORT int64_t mbt_hermes_gil_stat_releases(void) {
  return gil_stat_load(&g_gil_stat_releases);
}

MOONBIT_FFI_EXPORT int64_t mbt_hermes_gil_stat_leaf_releases(void) {
  return gil_stat_load(&g_gil_stat_leaf_releases);
}

MOONBIT_FFI_EXPORT int64_t mbt_hermes_gil_stat_contentions(void) {
  return gil_stat_load(&g_gil_stat_contentions);
}

MOONBIT_FFI_EXPORT int64_t mbt_hermes_safepoint_queued(void) {
  return safepoint_queued_load();
}

MOONBIT_FFI_EXPORT void mbt_hermes_frame_enter(void) {
  HermesGilTls *t = &g_gil_tls;
  if (HERMES_UNLIKELY(!is_home_thread() || t->in_finalizer > 0)) {
    abort();
  }
  t->frame_depth += 1;
  if (t->frame_depth == 1) {
    if (GIL_HELD()) {
      t->depth += 1;
      t->frame_acquired = 1;
    } else if (sources_load() > 0) {
      gil_raw_lock();
      t->depth += 1;
      t->frame_acquired = 2;
    } else {
      t->frame_acquired = 0;
    }
  }
}

MOONBIT_FFI_EXPORT void mbt_hermes_frame_exit(void) {
  HermesGilTls *t = &g_gil_tls;
  if (HERMES_UNLIKELY(!is_home_thread() || t->in_finalizer > 0 || t->frame_depth <= 0)) {
    abort();
  }
  t->frame_depth -= 1;
  if (t->frame_depth == 0) {
    int32_t acq = t->frame_acquired;
    t->frame_acquired = 0;
    if (acq != 0) {
      gil_depth_dec(t);
    }
    HERMES_WITH_GIL_RELEASE({});
    flush_pending_wakes_on_home();
  }
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_gil_park(void) {
  HermesGilTls *t = &g_gil_tls;
  if (HERMES_UNLIKELY(
          !is_home_thread() || t->in_finalizer > 0 || t->frame_depth > 0 ||
          t->cb_depth > 0)) {
    abort();
  }
  int32_t tok = gil_release();
  wake_seq_cst_fence();
  if (wake_pending_take()) {
    gil_restore(tok);
    HERMES_WITH_GIL_HOLD({
      invoke_wake_hooks_locked();
    });
    return -1;
  }
  return tok;
}

MOONBIT_FFI_EXPORT void mbt_hermes_gil_unpark(int32_t tok) {
  HermesGilTls *t = &g_gil_tls;
  if (HERMES_UNLIKELY(!is_home_thread() || t->in_finalizer > 0)) {
    abort();
  }
  if (tok < 0) return;
  gil_restore(tok);
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_has_pending_wake(void) {
  return wake_pending_load();
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_consume_pending_wake(void) {
  return wake_pending_take();
}

/* Public C ABI for Static Hermes `$SHBuiltin.extern_c` callbacks that re-enter
 * MoonBit from JS. Follows identical zero-GIL fast-path semantics as N-API
 * `HERMES_WITH_GIL_HOLD` (0 mutex ops when `g_gil_sources == 0`). */
MOONBIT_FFI_EXPORT int32_t mbt_hermes_gil_enter(void) {
  return gil_enter();
}

MOONBIT_FFI_EXPORT void mbt_hermes_gil_exit(int32_t acq) {
  gil_exit(acq);
}

/* Test-only helpers for H3 (foreign buffer release without a GIL source). */
MOONBIT_FFI_EXPORT uint64_t mbt_hermes_test_native_copy(moonbit_bytes_t bytes) {
  size_t n = mbt_bytes_len(bytes);
  uint8_t *p = (uint8_t *)malloc(n ? n : 1);
  if (!p) return 0;
  if (n) memcpy(p, bytes, n);
  return (uint64_t)(uintptr_t)p;
}

MOONBIT_FFI_EXPORT void mbt_hermes_test_native_free(uint64_t ptr) {
  free((void *)(uintptr_t)ptr);
}

#ifdef _WIN32
static DWORD WINAPI test_foreign_free_thread(LPVOID arg) {
  mbt_foreign_buf_free(NULL, 0, arg);
  return 0;
}
#else
static void *test_foreign_free_thread(void *arg) {
  mbt_foreign_buf_free(NULL, 0, arg);
  return NULL;
}
#endif

/* Simulates a GC/background-thread finalization of a foreign buffer owned by a
 * home-thread runtime: the release must be queued, not run off-thread. */
MOONBIT_FFI_EXPORT int32_t mbt_hermes_test_foreign_free_off_thread(
    int32_t cb_id,
    void *invoke_release) {
  ForeignBufHint *fh = (ForeignBufHint *)malloc(sizeof(ForeignBufHint));
  if (!fh) return HK_ERR_OOM;
  fh->cb_id = cb_id;
  fh->foreign_owner = 0;
  fh->invoke_release = (mbt_drop_cb_fn)invoke_release;
#ifdef _WIN32
  HANDLE th = CreateThread(NULL, 0, test_foreign_free_thread, fh, 0, NULL);
  if (!th) {
    free(fh);
    return HK_ERR_OOM;
  }
  WaitForSingleObject(th, INFINITE);
  CloseHandle(th);
#else
  pthread_t th;
  if (pthread_create(&th, NULL, test_foreign_free_thread, fh) != 0) {
    free(fh);
    return HK_ERR_OOM;
  }
  pthread_join(th, NULL);
#endif
  return HK_OK;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_test_has_deferred_releases(void) {
  return has_deferred_decrefs() ? 1 : 0;
}

MOONBIT_FFI_EXPORT int32_t mbt_hermes_test_gil_is_unlocked(void) {
#ifdef _WIN32
  ensure_home_init();
  if (TryEnterCriticalSection(&g_gil_cs)) {
    LeaveCriticalSection(&g_gil_cs);
    return 1;
  }
  return 0;
#else
  if (pthread_mutex_trylock(&g_gil) == 0) {
    pthread_mutex_unlock(&g_gil);
    return 1;
  }
  return 0;
#endif
}

#if !defined(_WIN32) && (defined(__GNUC__) || defined(__clang__))
#pragma GCC visibility pop
#endif