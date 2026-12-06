/*
 * Pure C11 Node-API v10 guest/addon producer shim for MoonBit native plugins.
 *
 * Design guarantees:
 *   1. Zero Hermes C++ link dependency: compiles solely against `node_api.h`
 *      and resolves `napi_*` symbols from the host executable (`dlopen` `.node`
 *      or static link on iOS/visionOS/watchOS).
 *   2. Scoped Plugin MoonBit GIL: lock-free single-threaded fast path when
 *      `g_addon_mt_sources == 0`; full mutex protection across `AsyncWork`,
 *      `ThreadsafeFunction`, and worker-thread Perceus `Bytes` finalizers.
 *   3. Zero-copy buffers & UTF-16LE zero-transcode strings.
 */

#define NAPI_VERSION 10
#include "../HermesRuntime/include/hermes/napi/node_api.h"

#include <moonbit.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#ifdef _MSC_VER
#include <intrin.h>
#endif
#define ADDON_TLS __declspec(thread)
#else
#include <pthread.h>
#include <stdatomic.h>
#define ADDON_TLS _Thread_local
#endif

#if !defined(_WIN32) && (defined(__GNUC__) || defined(__clang__))
#pragma GCC visibility push(hidden)
#endif

/* --- Plugin-Internal Scoped MoonBit GIL ---------------------------------- */
static ADDON_TLS int32_t g_addon_gil_depth = 0;
static ADDON_TLS int32_t g_addon_tls_ok = 0;
static ADDON_TLS int32_t g_addon_tls_lossless = 0;
static ADDON_TLS uint64_t g_addon_tls_ptr = 0;
static ADDON_TLS int32_t g_addon_tls_len = 0;

MOONBIT_FFI_EXPORT int32_t mbt_napi_addon_tls_ok(void) {
  return g_addon_tls_ok;
}

MOONBIT_FFI_EXPORT int32_t mbt_napi_addon_tls_lossless(void) {
  return g_addon_tls_lossless;
}

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_tls_ptr(void) {
  return g_addon_tls_ptr;
}

MOONBIT_FFI_EXPORT int32_t mbt_napi_addon_tls_len(void) {
  return g_addon_tls_len;
}

#ifdef _WIN32
static INIT_ONCE g_addon_once = INIT_ONCE_STATIC_INIT;
static CRITICAL_SECTION g_addon_cs;
static volatile LONG64 g_addon_mt_sources = 0;

static BOOL CALLBACK init_addon_gil_win32(PINIT_ONCE o, PVOID p, PVOID *c) {
  (void)o; (void)p; (void)c;
  InitializeCriticalSection(&g_addon_cs);
  return TRUE;
}
static inline void addon_gil_raw_lock(void) {
  InitOnceExecuteOnce(&g_addon_once, init_addon_gil_win32, NULL, NULL);
  EnterCriticalSection(&g_addon_cs);
}
static inline void addon_gil_raw_unlock(void) { LeaveCriticalSection(&g_addon_cs); }
static inline int64_t addon_mt_load(void) {
  return InterlockedCompareExchange64(&g_addon_mt_sources, 0, 0);
}
static inline void addon_mt_inc(void) { InterlockedIncrement64(&g_addon_mt_sources); }
static inline void addon_mt_dec(void) { InterlockedDecrement64(&g_addon_mt_sources); }
#else
static pthread_mutex_t g_addon_mu = PTHREAD_MUTEX_INITIALIZER;
static _Atomic int64_t g_addon_mt_sources = 0;

static inline void addon_gil_raw_lock(void) { pthread_mutex_lock(&g_addon_mu); }
static inline void addon_gil_raw_unlock(void) { pthread_mutex_unlock(&g_addon_mu); }
static inline int64_t addon_mt_load(void) {
  return atomic_load_explicit(&g_addon_mt_sources, memory_order_acquire);
}
static inline void addon_mt_inc(void) {
  atomic_fetch_add_explicit(&g_addon_mt_sources, 1, memory_order_acq_rel);
}
static inline void addon_mt_dec(void) {
  atomic_fetch_sub_explicit(&g_addon_mt_sources, 1, memory_order_acq_rel);
}
#endif

static inline int32_t addon_gil_enter(int force_lock) {
  if (g_addon_gil_depth > 0) {
    g_addon_gil_depth += 1;
    return 0;
  }
  if (!force_lock && addon_mt_load() <= 0) {
    return 2;
  }
  addon_gil_raw_lock();
  g_addon_gil_depth = 1;
  return 1;
}

static inline void addon_gil_exit(int32_t tok) {
  if (tok == 2) return;
  if (tok == 0) {
    g_addon_gil_depth -= 1;
    return;
  }
  g_addon_gil_depth = 0;
  addon_gil_raw_unlock();
}

MOONBIT_FFI_EXPORT int32_t mbt_napi_addon_gil_enter_mt(void) {
  return addon_gil_enter(1);
}

MOONBIT_FFI_EXPORT void mbt_napi_addon_gil_exit_mt(int32_t acq) {
  addon_gil_exit(acq);
}

#define ADDON_WITH_GIL(force, body)            \
  do {                                         \
    int32_t _ag_tok = addon_gil_enter(force);  \
    body                                       \
    addon_gil_exit(_ag_tok);                   \
  } while (0)

static inline int32_t addon_str_len(moonbit_string_t s) {
  return s ? Moonbit_array_length(s) : 0;
}

static inline size_t addon_bytes_len(moonbit_bytes_t b) {
  return b ? (size_t)Moonbit_array_length(b) : 0;
}

static char *addon_cstr_temp(moonbit_bytes_t b, char *stack_buf, size_t cap) {
  size_t n = addon_bytes_len(b);
  char *dst = (n + 1 <= cap) ? stack_buf : (char *)malloc(n + 1);
  if (!dst) return stack_buf;
  if (n > 0) memcpy(dst, b, n);
  dst[n] = '\0';
  return dst;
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

static int inspect_napi_bytes(
    napi_env env,
    napi_value val,
    uint8_t **ptr_out,
    size_t *len_out) {
  if (!env || !val) return 0;
  bool is_ta = false;
  if (napi_is_typedarray(env, val, &is_ta) == napi_ok && is_ta) {
    napi_typedarray_type t = napi_uint8_array;
    size_t elem_len = 0;
    void *data = NULL;
    napi_value ab = NULL;
    size_t off = 0;
    if (napi_get_typedarray_info(env, val, &t, &elem_len, &data, &ab, &off) == napi_ok) {
      bool detached = false;
      if (ab && napi_is_detached_arraybuffer(env, ab, &detached) == napi_ok && detached) {
        return 0;
      }
      size_t elem_sz = typedarray_elem_size(t);
      if (elem_len > SIZE_MAX / elem_sz) return 0;
      /* `napi_get_typedarray_info` already returns `data` offset by `byteOffset`,
       * while `length` is in elements — multiply by `elem_sz` for bytes! */
      if (ptr_out) *ptr_out = (uint8_t *)data;
      if (len_out) *len_out = elem_len * elem_sz;
      return 1;
    }
  }
  bool is_ab = false;
  if (napi_is_arraybuffer(env, val, &is_ab) == napi_ok && is_ab) {
    bool detached = false;
    if (napi_is_detached_arraybuffer(env, val, &detached) == napi_ok && detached) {
      return 0;
    }
    void *data = NULL;
    size_t byte_len = 0;
    if (napi_get_arraybuffer_info(env, val, &data, &byte_len) == napi_ok) {
      if (ptr_out) *ptr_out = (uint8_t *)data;
      if (len_out) *len_out = byte_len;
      return 1;
    }
  }
  bool is_dv = false;
  if (napi_is_dataview(env, val, &is_dv) == napi_ok && is_dv) {
    size_t byte_len = 0;
    void *data = NULL;
    napi_value ab = NULL;
    size_t off = 0;
    if (napi_get_dataview_info(env, val, &byte_len, &data, &ab, &off) == napi_ok) {
      bool detached = false;
      if (ab && napi_is_detached_arraybuffer(env, ab, &detached) == napi_ok && detached) {
        return 0;
      }
      if (ptr_out) *ptr_out = (uint8_t *)data;
      if (len_out) *len_out = byte_len;
      return 1;
    }
  }
  return 0;
}

/* --- Function Trampoline ------------------------------------------------- */

typedef uint64_t (*mbt_addon_cb_fn)(
    int32_t cb_id,
    uint64_t env_u,
    uint64_t this_u,
    int32_t argc,
    uint64_t argv_u);

typedef void (*mbt_addon_drop_fn)(int32_t cb_id);

typedef struct {
  int32_t cb_id;
  mbt_addon_cb_fn invoke;
  mbt_addon_drop_fn drop_cb;
} AddonFnData;

static void addon_fn_finalize(napi_env env, void *data, void *hint) {
  (void)env;
  (void)hint;
  AddonFnData *d = (AddonFnData *)data;
  if (d) {
    if (d->drop_cb) {
      ADDON_WITH_GIL(0, { d->drop_cb(d->cb_id); });
    }
    free(d);
  }
}

static napi_value addon_fn_trampoline(napi_env env, napi_callback_info info) {
  size_t argc = 0;
  void *raw = NULL;
  napi_get_cb_info(env, info, &argc, NULL, NULL, &raw);
  AddonFnData *d = (AddonFnData *)raw;
  if (!d || !d->invoke) return NULL;

  napi_value stack_argv[16];
  napi_value *argv = stack_argv;
  if (argc > 16) {
    argv = (napi_value *)malloc(argc * sizeof(napi_value));
    if (!argv) return NULL;
  }
  napi_value this_arg = NULL;
  napi_get_cb_info(env, info, &argc, argv, &this_arg, NULL);

  uint64_t ret_u = 0;
  ADDON_WITH_GIL(0, {
    ret_u = d->invoke(
        d->cb_id,
        (uint64_t)(uintptr_t)env,
        (uint64_t)(uintptr_t)this_arg,
        (int32_t)argc,
        (uint64_t)(uintptr_t)argv);
  });

  if (argv != stack_argv) free(argv);

  bool pending = false;
  napi_is_exception_pending(env, &pending);
  if (pending) return NULL;

  if (ret_u != 0) {
    return (napi_value)(uintptr_t)ret_u;
  }
  napi_value undef = NULL;
  napi_get_undefined(env, &undef);
  return undef;
}

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_new_fn(
    uint64_t env_u,
    moonbit_bytes_t name_utf8,
    int32_t cb_id,
    void *invoke,
    void *drop_cb) {
  napi_env env = (napi_env)(uintptr_t)env_u;
  if (!env) return 0;
  AddonFnData *d = (AddonFnData *)malloc(sizeof(AddonFnData));
  if (!d) return 0;
  d->cb_id = cb_id;
  d->invoke = (mbt_addon_cb_fn)invoke;
  d->drop_cb = (mbt_addon_drop_fn)drop_cb;

  napi_value fn_val = NULL;
  size_t nlen = addon_bytes_len(name_utf8);
  if (napi_create_function(
          env, (const char *)name_utf8, nlen, addon_fn_trampoline, d, &fn_val) != napi_ok) {
    free(d);
    return 0;
  }
  if (napi_add_finalizer(env, fn_val, d, addon_fn_finalize, NULL, NULL) != napi_ok) {
    free(d);
    return 0;
  }
  return (uint64_t)(uintptr_t)fn_val;
}

MOONBIT_FFI_EXPORT int32_t mbt_napi_addon_def_fn(
    uint64_t env_u,
    uint64_t exports_u,
    moonbit_bytes_t name_utf8,
    int32_t cb_id,
    void *invoke,
    void *drop_cb) {
  uint64_t fn_u = mbt_napi_addon_new_fn(env_u, name_utf8, cb_id, invoke, drop_cb);
  if (!fn_u) return -1;
  napi_env env = (napi_env)(uintptr_t)env_u;
  napi_value exports = (napi_value)(uintptr_t)exports_u;
  char stack_n[128];
  char *c_name = addon_cstr_temp(name_utf8, stack_n, sizeof(stack_n));
  napi_status st = napi_set_named_property(env, exports, c_name, (napi_value)(uintptr_t)fn_u);
  if (c_name != stack_n) free(c_name);
  /* Return -2 when `fn_val` already owns `addon_fn_finalize(cb_id)` so the
   * caller does not double-drop `cb_id` while GC still owns the finalizer. */
  return st == napi_ok ? 0 : -2;
}

/* --- Handle Scopes & Globals --------------------------------------------- */

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_open_scope(uint64_t env_u) {
  napi_handle_scope sc = NULL;
  if (napi_open_handle_scope((napi_env)(uintptr_t)env_u, &sc) != napi_ok) return 0;
  return (uint64_t)(uintptr_t)sc;
}

MOONBIT_FFI_EXPORT void mbt_napi_addon_close_scope(uint64_t env_u, uint64_t sc_u) {
  if (sc_u) {
    napi_close_handle_scope((napi_env)(uintptr_t)env_u, (napi_handle_scope)(uintptr_t)sc_u);
  }
}

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_global(uint64_t env_u) {
  napi_value g = NULL;
  napi_get_global((napi_env)(uintptr_t)env_u, &g);
  return (uint64_t)(uintptr_t)g;
}

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_undefined(uint64_t env_u) {
  napi_value v = NULL;
  napi_get_undefined((napi_env)(uintptr_t)env_u, &v);
  return (uint64_t)(uintptr_t)v;
}

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_null(uint64_t env_u) {
  napi_value v = NULL;
  napi_get_null((napi_env)(uintptr_t)env_u, &v);
  return (uint64_t)(uintptr_t)v;
}

/* --- Value Constructors -------------------------------------------------- */

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_mk_int(uint64_t env_u, int32_t v) {
  napi_value out = NULL;
  napi_create_int32((napi_env)(uintptr_t)env_u, v, &out);
  return (uint64_t)(uintptr_t)out;
}

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_mk_uint(uint64_t env_u, uint32_t v) {
  napi_value out = NULL;
  napi_create_uint32((napi_env)(uintptr_t)env_u, v, &out);
  return (uint64_t)(uintptr_t)out;
}

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_mk_int64(uint64_t env_u, int64_t v) {
  napi_value out = NULL;
  napi_create_int64((napi_env)(uintptr_t)env_u, v, &out);
  return (uint64_t)(uintptr_t)out;
}

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_mk_double(uint64_t env_u, double v) {
  napi_value out = NULL;
  napi_create_double((napi_env)(uintptr_t)env_u, v, &out);
  return (uint64_t)(uintptr_t)out;
}

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_mk_bool(uint64_t env_u, int32_t v) {
  napi_value out = NULL;
  napi_get_boolean((napi_env)(uintptr_t)env_u, v != 0, &out);
  return (uint64_t)(uintptr_t)out;
}

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_mk_bigint_i64(uint64_t env_u, int64_t v) {
  napi_value out = NULL;
  napi_create_bigint_int64((napi_env)(uintptr_t)env_u, v, &out);
  return (uint64_t)(uintptr_t)out;
}

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_mk_bigint_u64(uint64_t env_u, uint64_t v) {
  napi_value out = NULL;
  napi_create_bigint_uint64((napi_env)(uintptr_t)env_u, v, &out);
  return (uint64_t)(uintptr_t)out;
}

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_mk_date(uint64_t env_u, double time_ms) {
  napi_value out = NULL;
  napi_create_date((napi_env)(uintptr_t)env_u, time_ms, &out);
  return (uint64_t)(uintptr_t)out;
}

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_mk_object(uint64_t env_u) {
  napi_value out = NULL;
  napi_create_object((napi_env)(uintptr_t)env_u, &out);
  return (uint64_t)(uintptr_t)out;
}

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_mk_array(uint64_t env_u, int32_t len) {
  napi_value out = NULL;
  if (len <= 0) {
    napi_create_array((napi_env)(uintptr_t)env_u, &out);
  } else {
    napi_create_array_with_length((napi_env)(uintptr_t)env_u, (size_t)len, &out);
  }
  return (uint64_t)(uintptr_t)out;
}

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_mk_string(uint64_t env_u, moonbit_string_t s) {
  napi_value out = NULL;
  static const char16_t kEmpty = 0;
  size_t len = (size_t)addon_str_len(s);
  napi_create_string_utf16(
      (napi_env)(uintptr_t)env_u, len ? (const char16_t *)s : &kEmpty, len, &out);
  return (uint64_t)(uintptr_t)out;
}

/* --- Zero-Copy & Managed Buffers ----------------------------------------- */

MOONBIT_FFI_EXPORT void mbt_napi_addon_keep_alive(void *obj) {
#if defined(_MSC_VER)
  _ReadWriteBarrier();
#elif defined(_WIN32)
  __asm__ volatile("" ::: "memory");
#else
  atomic_signal_fence(memory_order_seq_cst);
#endif
  (void)obj;
}

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_mk_bytes(uint64_t env_u, moonbit_bytes_t b) {
  napi_env env = (napi_env)(uintptr_t)env_u;
  size_t n = addon_bytes_len(b);
  void *dst = NULL;
  napi_value ab = NULL;
  if (napi_create_arraybuffer(env, n, &dst, &ab) != napi_ok) return 0;
  if (n > 0 && dst) memcpy(dst, b, n);
  napi_value u8 = NULL;
  napi_create_typedarray(env, napi_uint8_array, n, ab, 0, &u8);
  return (uint64_t)(uintptr_t)u8;
}

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_mk_bytes_slice(
    uint64_t env_u,
    moonbit_bytes_t b,
    int32_t offset,
    int32_t slice_len) {
  size_t total = addon_bytes_len(b);
  if (offset < 0 || slice_len < 0 || (size_t)offset > total ||
      (size_t)slice_len > total - (size_t)offset) {
    return 0;
  }
  napi_env env = (napi_env)(uintptr_t)env_u;
  size_t n = (size_t)slice_len;
  void *dst = NULL;
  napi_value ab = NULL;
  if (napi_create_arraybuffer(env, n, &dst, &ab) != napi_ok) return 0;
  if (n > 0 && dst) memcpy(dst, (const uint8_t *)b + (size_t)offset, n);
  napi_value u8 = NULL;
  napi_create_typedarray(env, napi_uint8_array, n, ab, 0, &u8);
  return (uint64_t)(uintptr_t)u8;
}

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_alloc_ab(
    uint64_t env_u,
    int32_t byte_len) {
  g_addon_tls_ptr = 0;
  if (byte_len < 0) return 0;
  void *dst = NULL;
  napi_value ab = NULL;
  if (napi_create_arraybuffer((napi_env)(uintptr_t)env_u, (size_t)byte_len, &dst, &ab) != napi_ok) {
    return 0;
  }
  g_addon_tls_ptr = (uint64_t)(uintptr_t)dst;
  return (uint64_t)(uintptr_t)ab;
}

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_alloc_u8(
    uint64_t env_u,
    int32_t byte_len) {
  uint64_t ab_u = mbt_napi_addon_alloc_ab(env_u, byte_len);
  if (!ab_u) return 0;
  napi_value u8 = NULL;
  if (napi_create_typedarray(
          (napi_env)(uintptr_t)env_u,
          napi_uint8_array,
          (size_t)byte_len,
          (napi_value)(uintptr_t)ab_u,
          0,
          &u8) != napi_ok) {
    return 0;
  }
  return (uint64_t)(uintptr_t)u8;
}

static void addon_ext_bytes_finalize(napi_env env, void *data, void *hint) {
  (void)env;
  (void)data;
  if (hint) {
    ADDON_WITH_GIL(1, { moonbit_decref(hint); });
    addon_mt_dec();
  }
}

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_mk_ext_ab(uint64_t env_u, moonbit_bytes_t b) {
  napi_env env = (napi_env)(uintptr_t)env_u;
  size_t n = addon_bytes_len(b);
  if (n == 0 || Moonbit_rc_count(Moonbit_object_header(b)) < 0) {
    void *dst = NULL;
    napi_value ab = NULL;
    if (napi_create_arraybuffer(env, n, &dst, &ab) != napi_ok) return 0;
    if (n > 0 && dst) memcpy(dst, b, n);
    return (uint64_t)(uintptr_t)ab;
  }
  moonbit_incref(b);
  addon_mt_inc();
  napi_value ab = NULL;
  if (napi_create_external_arraybuffer(env, (void *)b, n, addon_ext_bytes_finalize, b, &ab) !=
      napi_ok) {
    moonbit_decref(b);
    addon_mt_dec();
    return 0;
  }
  return (uint64_t)(uintptr_t)ab;
}

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_mk_ext_u8(uint64_t env_u, moonbit_bytes_t b) {
  size_t n = addon_bytes_len(b);
  uint64_t ab_u = mbt_napi_addon_mk_ext_ab(env_u, b);
  if (!ab_u) return 0;
  napi_value u8 = NULL;
  if (napi_create_typedarray(
          (napi_env)(uintptr_t)env_u,
          napi_uint8_array,
          n,
          (napi_value)(uintptr_t)ab_u,
          0,
          &u8) != napi_ok) {
    return 0;
  }
  return (uint64_t)(uintptr_t)u8;
}

/* --- Type Inspection & Readers ------------------------------------------- */

MOONBIT_FFI_EXPORT int32_t mbt_napi_addon_typeof(uint64_t env_u, uint64_t val_u) {
  if (!val_u) return 0;
  napi_valuetype vt = napi_undefined;
  if (napi_typeof((napi_env)(uintptr_t)env_u, (napi_value)(uintptr_t)val_u, &vt) != napi_ok) {
    return -1;
  }
  return (int32_t)vt;
}

MOONBIT_FFI_EXPORT int32_t mbt_napi_addon_check_kind(uint64_t env_u, uint64_t val_u, int32_t kind) {
  if (!val_u) return 0;
  napi_env env = (napi_env)(uintptr_t)env_u;
  napi_value val = (napi_value)(uintptr_t)val_u;
  bool res = false;
  napi_status st = napi_ok;
  switch (kind) {
    case 0: st = napi_is_array(env, val, &res); break;
    case 1: st = napi_is_typedarray(env, val, &res); break;
    case 2: st = napi_is_arraybuffer(env, val, &res); break;
    case 3: st = napi_is_dataview(env, val, &res); break;
    case 4: st = napi_is_date(env, val, &res); break;
    case 5: st = napi_is_promise(env, val, &res); break;
    case 6: st = napi_is_error(env, val, &res); break;
    default: return 0;
  }
  return (st == napi_ok && res) ? 1 : 0;
}

MOONBIT_FFI_EXPORT int32_t mbt_napi_addon_strict_equals(uint64_t env_u, uint64_t a_u, uint64_t b_u) {
  if (!a_u || !b_u) return a_u == b_u ? 1 : 0;
  bool eq = false;
  if (napi_strict_equals(
          (napi_env)(uintptr_t)env_u,
          (napi_value)(uintptr_t)a_u,
          (napi_value)(uintptr_t)b_u,
          &eq) != napi_ok) {
    return 0;
  }
  return eq ? 1 : 0;
}

MOONBIT_FFI_EXPORT int32_t mbt_napi_addon_val_bool(uint64_t env_u, uint64_t val_u) {
  bool b = false;
  napi_status st = napi_get_value_bool((napi_env)(uintptr_t)env_u, (napi_value)(uintptr_t)val_u, &b);
  g_addon_tls_ok = (st == napi_ok) ? 1 : 0;
  return b ? 1 : 0;
}

MOONBIT_FFI_EXPORT int32_t mbt_napi_addon_val_int(uint64_t env_u, uint64_t val_u) {
  int32_t v = 0;
  napi_status st = napi_get_value_int32((napi_env)(uintptr_t)env_u, (napi_value)(uintptr_t)val_u, &v);
  g_addon_tls_ok = (st == napi_ok) ? 1 : 0;
  return v;
}

MOONBIT_FFI_EXPORT uint32_t mbt_napi_addon_val_uint(uint64_t env_u, uint64_t val_u) {
  uint32_t v = 0;
  napi_status st = napi_get_value_uint32((napi_env)(uintptr_t)env_u, (napi_value)(uintptr_t)val_u, &v);
  g_addon_tls_ok = (st == napi_ok) ? 1 : 0;
  return v;
}

MOONBIT_FFI_EXPORT int64_t mbt_napi_addon_val_int64(uint64_t env_u, uint64_t val_u) {
  int64_t v = 0;
  napi_status st = napi_get_value_int64((napi_env)(uintptr_t)env_u, (napi_value)(uintptr_t)val_u, &v);
  g_addon_tls_ok = (st == napi_ok) ? 1 : 0;
  return v;
}

MOONBIT_FFI_EXPORT double mbt_napi_addon_val_double(uint64_t env_u, uint64_t val_u) {
  double v = 0.0;
  napi_status st = napi_get_value_double((napi_env)(uintptr_t)env_u, (napi_value)(uintptr_t)val_u, &v);
  g_addon_tls_ok = (st == napi_ok) ? 1 : 0;
  return v;
}

MOONBIT_FFI_EXPORT double mbt_napi_addon_val_date(uint64_t env_u, uint64_t val_u) {
  double v = 0.0;
  napi_status st = napi_get_date_value((napi_env)(uintptr_t)env_u, (napi_value)(uintptr_t)val_u, &v);
  g_addon_tls_ok = (st == napi_ok) ? 1 : 0;
  return v;
}

MOONBIT_FFI_EXPORT int64_t mbt_napi_addon_val_bigint_i64(
    uint64_t env_u,
    uint64_t val_u) {
  int64_t v = 0;
  bool ll = false;
  napi_status st = napi_get_value_bigint_int64(
      (napi_env)(uintptr_t)env_u, (napi_value)(uintptr_t)val_u, &v, &ll);
  g_addon_tls_lossless = ll ? 1 : 0;
  g_addon_tls_ok = (st == napi_ok) ? 1 : 0;
  return v;
}

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_val_bigint_u64(
    uint64_t env_u,
    uint64_t val_u) {
  uint64_t v = 0;
  bool ll = false;
  napi_status st = napi_get_value_bigint_uint64(
      (napi_env)(uintptr_t)env_u, (napi_value)(uintptr_t)val_u, &v, &ll);
  g_addon_tls_lossless = ll ? 1 : 0;
  g_addon_tls_ok = (st == napi_ok) ? 1 : 0;
  return v;
}

MOONBIT_FFI_EXPORT moonbit_string_t mbt_napi_addon_val_string(
    uint64_t env_u,
    uint64_t val_u) {
  napi_env env = (napi_env)(uintptr_t)env_u;
  napi_value val = (napi_value)(uintptr_t)val_u;
  size_t len = 0;
  if (!val || napi_get_value_string_utf16(env, val, NULL, 0, &len) != napi_ok) {
    g_addon_tls_ok = 0;
    return moonbit_make_string_raw(0);
  }
  if (len == 0) {
    g_addon_tls_ok = 1;
    return moonbit_make_string_raw(0);
  }
  moonbit_string_t out = moonbit_make_string_raw((int32_t)len);
  size_t copied = 0;
  if (napi_get_value_string_utf16(env, val, (char16_t *)out, len + 1, &copied) != napi_ok) {
    moonbit_decref(out);
    g_addon_tls_ok = 0;
    return moonbit_make_string_raw(0);
  }
  out[copied <= len ? copied : len] = 0;
  g_addon_tls_ok = 1;
  return out;
}

MOONBIT_FFI_EXPORT moonbit_bytes_t mbt_napi_addon_val_bytes(
    uint64_t env_u,
    uint64_t val_u) {
  uint8_t *ptr = NULL;
  size_t len = 0;
  if (!inspect_napi_bytes((napi_env)(uintptr_t)env_u, (napi_value)(uintptr_t)val_u, &ptr, &len)) {
    g_addon_tls_ok = 0;
    return moonbit_make_bytes(0, 0);
  }
  if (len == 0) {
    g_addon_tls_ok = 1;
    return moonbit_make_bytes(0, 0);
  }
  moonbit_bytes_t out = ptr ? moonbit_make_bytes_raw((int32_t)len) : moonbit_make_bytes((int32_t)len, 0);
  if (ptr) memcpy(out, ptr, len);
  g_addon_tls_ok = 1;
  return out;
}

MOONBIT_FFI_EXPORT int32_t mbt_napi_addon_bytes_view(
    uint64_t env_u,
    uint64_t val_u) {
  uint8_t *ptr = NULL;
  size_t len = 0;
  if (!inspect_napi_bytes((napi_env)(uintptr_t)env_u, (napi_value)(uintptr_t)val_u, &ptr, &len)) {
    g_addon_tls_ptr = 0;
    g_addon_tls_len = 0;
    return 0;
  }
  g_addon_tls_ptr = (uint64_t)(uintptr_t)ptr;
  g_addon_tls_len = (int32_t)len;
  return 1;
}

MOONBIT_FFI_EXPORT int32_t mbt_napi_addon_write_bytes_slice(
    uint64_t env_u,
    uint64_t val_u,
    int32_t dst_off,
    moonbit_bytes_t src_bytes,
    int32_t src_off,
    int32_t src_len) {
  size_t src_total = addon_bytes_len(src_bytes);
  if (dst_off < 0 || src_off < 0 || src_len < 0 || (size_t)src_off > src_total ||
      (size_t)src_len > src_total - (size_t)src_off) {
    return -1;
  }
  uint8_t *dst_ptr = NULL;
  size_t dst_cap = 0;
  if (!inspect_napi_bytes(
          (napi_env)(uintptr_t)env_u, (napi_value)(uintptr_t)val_u, &dst_ptr, &dst_cap)) {
    return -1;
  }
  if ((size_t)dst_off > dst_cap || (size_t)src_len > dst_cap - (size_t)dst_off) {
    return -1;
  }
  if (src_len > 0 && dst_ptr) {
    memcpy(dst_ptr + (size_t)dst_off, (const uint8_t *)src_bytes + (size_t)src_off, (size_t)src_len);
  }
  return src_len;
}

/* --- CallInfo Indexed Fast Helpers --------------------------------------- */

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_argv_at(uint64_t argv_u, int32_t idx) {
  napi_value *argv = (napi_value *)(uintptr_t)argv_u;
  return argv ? (uint64_t)(uintptr_t)argv[idx] : 0;
}

MOONBIT_FFI_EXPORT int32_t mbt_napi_addon_arg_int(
    uint64_t env_u,
    uint64_t argv_u,
    int32_t idx) {
  return mbt_napi_addon_val_int(env_u, mbt_napi_addon_argv_at(argv_u, idx));
}

MOONBIT_FFI_EXPORT double mbt_napi_addon_arg_double(
    uint64_t env_u,
    uint64_t argv_u,
    int32_t idx) {
  return mbt_napi_addon_val_double(env_u, mbt_napi_addon_argv_at(argv_u, idx));
}

MOONBIT_FFI_EXPORT moonbit_string_t mbt_napi_addon_arg_string(
    uint64_t env_u,
    uint64_t argv_u,
    int32_t idx) {
  return mbt_napi_addon_val_string(env_u, mbt_napi_addon_argv_at(argv_u, idx));
}

MOONBIT_FFI_EXPORT moonbit_bytes_t mbt_napi_addon_arg_bytes(
    uint64_t env_u,
    uint64_t argv_u,
    int32_t idx) {
  return mbt_napi_addon_val_bytes(env_u, mbt_napi_addon_argv_at(argv_u, idx));
}

/* --- Objects, Properties, Arrays & Calls --------------------------------- */

MOONBIT_FFI_EXPORT int32_t mbt_napi_addon_set_prop_u16(
    uint64_t env_u,
    uint64_t obj_u,
    moonbit_string_t key_u16,
    uint64_t val_u);

MOONBIT_FFI_EXPORT int32_t mbt_napi_addon_set_string(
    uint64_t env_u,
    uint64_t obj_u,
    moonbit_string_t key_u16,
    moonbit_string_t val_u16) {
  uint64_t sv = mbt_napi_addon_mk_string(env_u, val_u16);
  if (!sv) return -1;
  return mbt_napi_addon_set_prop_u16(env_u, obj_u, key_u16, sv);
}

MOONBIT_FFI_EXPORT int32_t mbt_napi_addon_set_int(
    uint64_t env_u,
    uint64_t obj_u,
    moonbit_string_t key_u16,
    int32_t v) {
  uint64_t nv = mbt_napi_addon_mk_int(env_u, v);
  if (!nv) return -1;
  return mbt_napi_addon_set_prop_u16(env_u, obj_u, key_u16, nv);
}

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_get_prop_u16(
    uint64_t env_u,
    uint64_t obj_u,
    moonbit_string_t key_u16) {
  uint64_t kv = mbt_napi_addon_mk_string(env_u, key_u16);
  napi_value out = NULL;
  napi_status st = napi_get_property(
      (napi_env)(uintptr_t)env_u, (napi_value)(uintptr_t)obj_u, (napi_value)(uintptr_t)kv, &out);
  g_addon_tls_ok = (st == napi_ok) ? 1 : 0;
  return (uint64_t)(uintptr_t)out;
}

MOONBIT_FFI_EXPORT int32_t mbt_napi_addon_set_prop_u16(
    uint64_t env_u,
    uint64_t obj_u,
    moonbit_string_t key_u16,
    uint64_t val_u) {
  uint64_t kv = mbt_napi_addon_mk_string(env_u, key_u16);
  napi_status st = napi_set_property(
      (napi_env)(uintptr_t)env_u,
      (napi_value)(uintptr_t)obj_u,
      (napi_value)(uintptr_t)kv,
      (napi_value)(uintptr_t)val_u);
  return st == napi_ok ? 0 : -1;
}

MOONBIT_FFI_EXPORT int32_t mbt_napi_addon_has_prop_u16(
    uint64_t env_u,
    uint64_t obj_u,
    moonbit_string_t key_u16,
    int32_t own_only) {
  uint64_t kv = mbt_napi_addon_mk_string(env_u, key_u16);
  bool res = false;
  napi_status st = own_only
      ? napi_has_own_property(
            (napi_env)(uintptr_t)env_u,
            (napi_value)(uintptr_t)obj_u,
            (napi_value)(uintptr_t)kv,
            &res)
      : napi_has_property(
            (napi_env)(uintptr_t)env_u,
            (napi_value)(uintptr_t)obj_u,
            (napi_value)(uintptr_t)kv,
            &res);
  return (st == napi_ok && res) ? 1 : 0;
}

MOONBIT_FFI_EXPORT int32_t mbt_napi_addon_del_prop_u16(
    uint64_t env_u,
    uint64_t obj_u,
    moonbit_string_t key_u16) {
  uint64_t kv = mbt_napi_addon_mk_string(env_u, key_u16);
  bool deleted = false;
  if (napi_delete_property(
          (napi_env)(uintptr_t)env_u,
          (napi_value)(uintptr_t)obj_u,
          (napi_value)(uintptr_t)kv,
          &deleted) != napi_ok) {
    return -1;
  }
  return deleted ? 1 : 0;
}

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_prop_names(
    uint64_t env_u,
    uint64_t obj_u) {
  napi_value names = NULL;
  napi_status st = napi_get_property_names(
      (napi_env)(uintptr_t)env_u, (napi_value)(uintptr_t)obj_u, &names);
  g_addon_tls_ok = (st == napi_ok) ? 1 : 0;
  return (uint64_t)(uintptr_t)names;
}

MOONBIT_FFI_EXPORT int32_t mbt_napi_addon_array_len(uint64_t env_u, uint64_t arr_u) {
  uint32_t len = 0;
  if (napi_get_array_length(
          (napi_env)(uintptr_t)env_u, (napi_value)(uintptr_t)arr_u, &len) != napi_ok) {
    return -1;
  }
  return (int32_t)len;
}

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_get_elem(
    uint64_t env_u,
    uint64_t arr_u,
    int32_t idx) {
  napi_value out = NULL;
  napi_status st = napi_get_element(
      (napi_env)(uintptr_t)env_u, (napi_value)(uintptr_t)arr_u, (uint32_t)idx, &out);
  g_addon_tls_ok = (st == napi_ok) ? 1 : 0;
  return (uint64_t)(uintptr_t)out;
}

MOONBIT_FFI_EXPORT int32_t mbt_napi_addon_set_elem(
    uint64_t env_u,
    uint64_t arr_u,
    int32_t idx,
    uint64_t val_u) {
  napi_status st = napi_set_element(
      (napi_env)(uintptr_t)env_u,
      (napi_value)(uintptr_t)arr_u,
      (uint32_t)idx,
      (napi_value)(uintptr_t)val_u);
  return st == napi_ok ? 0 : -1;
}

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_call_fn(
    uint64_t env_u,
    uint64_t recv_u,
    uint64_t fn_u,
    uint64_t *argv_raw,
    int32_t argc) {
  napi_env env = (napi_env)(uintptr_t)env_u;
  napi_value recv = recv_u ? (napi_value)(uintptr_t)recv_u : NULL;
  if (!recv) napi_get_undefined(env, &recv);
  if (argc < 0 || (argc > 0 && (!argv_raw || argc > Moonbit_array_length(argv_raw)))) {
    g_addon_tls_ok = 0;
    return 0;
  }
  napi_value stack_argv[16];
  napi_value *argv = stack_argv;
  if (argc > 16) {
    argv = (napi_value *)malloc((size_t)argc * sizeof(napi_value));
    if (!argv) {
      g_addon_tls_ok = 0;
      return 0;
    }
  }
  for (int32_t i = 0; i < argc; ++i) {
    argv[i] = (napi_value)(uintptr_t)argv_raw[i];
  }
  napi_value out = NULL;
  napi_status st = napi_call_function(
      env, recv, (napi_value)(uintptr_t)fn_u, (size_t)argc, argc > 0 ? argv : NULL, &out);
  if (argv != stack_argv) free(argv);
  g_addon_tls_ok = (st == napi_ok) ? 1 : 0;
  return (uint64_t)(uintptr_t)out;
}

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_new_instance(
    uint64_t env_u,
    uint64_t ctor_u,
    uint64_t *argv_raw,
    int32_t argc) {
  napi_env env = (napi_env)(uintptr_t)env_u;
  if (argc < 0 || (argc > 0 && (!argv_raw || argc > Moonbit_array_length(argv_raw)))) {
    g_addon_tls_ok = 0;
    return 0;
  }
  napi_value stack_argv[16];
  napi_value *argv = stack_argv;
  if (argc > 16) {
    argv = (napi_value *)malloc((size_t)argc * sizeof(napi_value));
    if (!argv) {
      g_addon_tls_ok = 0;
      return 0;
    }
  }
  for (int32_t i = 0; i < argc; ++i) {
    argv[i] = (napi_value)(uintptr_t)argv_raw[i];
  }
  napi_value out = NULL;
  napi_status st = napi_new_instance(
      env, (napi_value)(uintptr_t)ctor_u, (size_t)argc, argc > 0 ? argv : NULL, &out);
  if (argv != stack_argv) free(argv);
  g_addon_tls_ok = (st == napi_ok) ? 1 : 0;
  return (uint64_t)(uintptr_t)out;
}

/* --- Persistent References & Type-Tagged Native Handle Wrapping ---------- */

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_ref_new(
    uint64_t env_u,
    uint64_t val_u,
    int32_t init_rc) {
  napi_ref r = NULL;
  if (napi_create_reference(
          (napi_env)(uintptr_t)env_u,
          (napi_value)(uintptr_t)val_u,
          (uint32_t)(init_rc < 0 ? 0 : init_rc),
          &r) != napi_ok) {
    return 0;
  }
  return (uint64_t)(uintptr_t)r;
}

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_ref_get(uint64_t env_u, uint64_t ref_u) {
  if (!ref_u) return 0;
  napi_value v = NULL;
  if (napi_get_reference_value(
          (napi_env)(uintptr_t)env_u, (napi_ref)(uintptr_t)ref_u, &v) != napi_ok) {
    return 0;
  }
  return (uint64_t)(uintptr_t)v;
}

MOONBIT_FFI_EXPORT int32_t mbt_napi_addon_ref_inc(uint64_t env_u, uint64_t ref_u) {
  uint32_t rc = 0;
  if (!ref_u ||
      napi_reference_ref((napi_env)(uintptr_t)env_u, (napi_ref)(uintptr_t)ref_u, &rc) != napi_ok) {
    return -1;
  }
  return (int32_t)rc;
}

MOONBIT_FFI_EXPORT int32_t mbt_napi_addon_ref_dec(uint64_t env_u, uint64_t ref_u) {
  uint32_t rc = 0;
  if (!ref_u ||
      napi_reference_unref((napi_env)(uintptr_t)env_u, (napi_ref)(uintptr_t)ref_u, &rc) !=
          napi_ok) {
    return -1;
  }
  return (int32_t)rc;
}

MOONBIT_FFI_EXPORT void mbt_napi_addon_ref_free(uint64_t env_u, uint64_t ref_u) {
  if (ref_u) {
    napi_delete_reference((napi_env)(uintptr_t)env_u, (napi_ref)(uintptr_t)ref_u);
  }
}

typedef void (*mbt_wrap_drop_fn)(int32_t key_id, int32_t slot_id);

typedef struct {
  int32_t key_id;
  int32_t slot_id;
  int32_t detached;
  mbt_wrap_drop_fn drop_cb;
} AddonWrapBox;

static void addon_wrap_finalize(napi_env env, void *data, void *hint) {
  (void)env;
  (void)hint;
  AddonWrapBox *box = (AddonWrapBox *)data;
  if (box) {
    if (!box->detached && box->drop_cb) {
      ADDON_WITH_GIL(0, { box->drop_cb(box->key_id, box->slot_id); });
    }
    free(box);
  }
}

MOONBIT_FFI_EXPORT int32_t mbt_napi_addon_wrap(
    uint64_t env_u,
    uint64_t obj_u,
    uint64_t tag_lo,
    uint64_t tag_hi,
    int32_t key_id,
    int32_t slot_id,
    void *drop_cb) {
  napi_env env = (napi_env)(uintptr_t)env_u;
  napi_value obj = (napi_value)(uintptr_t)obj_u;
  if (!env || !obj) return -1;
  napi_type_tag tag = {tag_lo, tag_hi};
  if (tag_lo != 0 || tag_hi != 0) {
    if (napi_type_tag_object(env, obj, &tag) != napi_ok) return -1;
  }
  AddonWrapBox *box = (AddonWrapBox *)malloc(sizeof(AddonWrapBox));
  if (!box) return -1;
  box->key_id = key_id;
  box->slot_id = slot_id;
  box->detached = 0;
  box->drop_cb = (mbt_wrap_drop_fn)drop_cb;
  if (napi_wrap(env, obj, box, addon_wrap_finalize, NULL, NULL) != napi_ok) {
    free(box);
    return -1;
  }
  return 0;
}

MOONBIT_FFI_EXPORT int32_t mbt_napi_addon_unwrap(
    uint64_t env_u,
    uint64_t obj_u,
    uint64_t tag_lo,
    uint64_t tag_hi,
    int32_t expected_key_id,
    int32_t *slot_out) {
  napi_env env = (napi_env)(uintptr_t)env_u;
  napi_value obj = (napi_value)(uintptr_t)obj_u;
  if (!env || !obj || !slot_out || Moonbit_array_length(slot_out) <= 0) return -1;
  if (tag_lo != 0 || tag_hi != 0) {
    napi_type_tag tag = {tag_lo, tag_hi};
    bool match = false;
    if (napi_check_object_type_tag(env, obj, &tag, &match) != napi_ok || !match) {
      return -2;
    }
  }
  AddonWrapBox *box = NULL;
  if (napi_unwrap(env, obj, (void **)&box) != napi_ok || !box || box->detached ||
      box->key_id != expected_key_id) {
    return -2;
  }
  slot_out[0] = box->slot_id;
  return 0;
}

MOONBIT_FFI_EXPORT int32_t mbt_napi_addon_remove_wrap(
    uint64_t env_u,
    uint64_t obj_u,
    uint64_t tag_lo,
    uint64_t tag_hi,
    int32_t expected_key_id,
    int32_t *slot_out) {
  int32_t check =
      mbt_napi_addon_unwrap(env_u, obj_u, tag_lo, tag_hi, expected_key_id, slot_out);
  if (check != 0) return check;
  AddonWrapBox *box = NULL;
  if (napi_remove_wrap(
          (napi_env)(uintptr_t)env_u, (napi_value)(uintptr_t)obj_u, (void **)&box) != napi_ok ||
      !box) {
    return -1;
  }
  box->detached = 1;
  free(box);
  return 0;
}

/* --- Errors, Promises, AsyncWork & ThreadsafeFunction -------------------- */

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_mk_error(
    uint64_t env_u,
    int32_t kind,
    moonbit_string_t msg_u16) {
  napi_env env = (napi_env)(uintptr_t)env_u;
  static const char16_t kEmpty = 0;
  size_t mlen = (size_t)addon_str_len(msg_u16);
  napi_value msg_v = NULL;
  napi_create_string_utf16(env, mlen ? (const char16_t *)msg_u16 : &kEmpty, mlen, &msg_v);
  napi_value err_v = NULL;
  if (kind == 1) {
    napi_create_type_error(env, NULL, msg_v, &err_v);
  } else if (kind == 2) {
    napi_create_range_error(env, NULL, msg_v, &err_v);
  } else {
    napi_create_error(env, NULL, msg_v, &err_v);
  }
  return (uint64_t)(uintptr_t)err_v;
}

MOONBIT_FFI_EXPORT void mbt_napi_addon_throw(
    uint64_t env_u,
    int32_t kind,
    moonbit_string_t msg_u16) {
  napi_env env = (napi_env)(uintptr_t)env_u;
  static const char16_t kEmpty = 0;
  size_t mlen = (size_t)addon_str_len(msg_u16);
  const char *code_cstr = (kind == 1) ? "ERR_INVALID_ARG_TYPE"
      : (kind == 2) ? "ERR_OUT_OF_RANGE" : "ERR_ADDON";
  napi_value code_v = NULL;
  napi_value msg_v = NULL;
  napi_create_string_utf8(env, code_cstr, NAPI_AUTO_LENGTH, &code_v);
  napi_create_string_utf16(env, mlen ? (const char16_t *)msg_u16 : &kEmpty, mlen, &msg_v);
  napi_value err_v = NULL;
  napi_status st = napi_ok;
  if (kind == 1) {
    st = napi_create_type_error(env, code_v, msg_v, &err_v);
  } else if (kind == 2) {
    st = napi_create_range_error(env, code_v, msg_v, &err_v);
  } else {
    st = napi_create_error(env, code_v, msg_v, &err_v);
  }
  if (st == napi_ok && err_v) {
    napi_throw(env, err_v);
  } else if (kind == 1) {
    napi_throw_type_error(env, code_cstr, "");
  } else if (kind == 2) {
    napi_throw_range_error(env, code_cstr, "");
  } else {
    napi_throw_error(env, code_cstr, "");
  }
}

static uint64_t addon_promise_new_raw(
    uint64_t env_u,
    uint64_t *def_out_scalar) {
  napi_deferred def = NULL;
  napi_value prom = NULL;
  if (napi_create_promise((napi_env)(uintptr_t)env_u, &def, &prom) != napi_ok) {
    if (def_out_scalar) *def_out_scalar = 0;
    return 0;
  }
  if (def_out_scalar) *def_out_scalar = (uint64_t)(uintptr_t)def;
  return (uint64_t)(uintptr_t)prom;
}

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_promise_new(
    uint64_t env_u,
    uint64_t *def_out) {
  if (!def_out || Moonbit_array_length(def_out) <= 0) {
    return 0;
  }
  return addon_promise_new_raw(env_u, &def_out[0]);
}

MOONBIT_FFI_EXPORT int32_t mbt_napi_addon_promise_settle(
    uint64_t env_u,
    uint64_t def_u,
    uint64_t val_u,
    int32_t is_resolve) {
  if (!def_u) return -1;
  napi_env env = (napi_env)(uintptr_t)env_u;
  napi_value val = val_u ? (napi_value)(uintptr_t)val_u : NULL;
  if (!val) napi_get_undefined(env, &val);
  napi_status st = is_resolve
      ? napi_resolve_deferred(env, (napi_deferred)(uintptr_t)def_u, val)
      : napi_reject_deferred(env, (napi_deferred)(uintptr_t)def_u, val);
  return st == napi_ok ? 0 : -1;
}

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_mk_resolved_promise(uint64_t env_u, uint64_t val_u) {
  uint64_t def_u = 0;
  uint64_t prom = addon_promise_new_raw(env_u, &def_u);
  if (prom) mbt_napi_addon_promise_settle(env_u, def_u, val_u, 1);
  return prom;
}

typedef void (*mbt_async_exec_fn)(int32_t job_id);
typedef void (*mbt_async_comp_fn)(
    int32_t job_id,
    uint64_t env_u,
    uint64_t def_u,
    int32_t cancelled);

typedef struct {
  int32_t job_id;
  napi_deferred deferred;
  napi_async_work work;
  mbt_async_exec_fn exec_fn;
  mbt_async_comp_fn comp_fn;
} AddonAsyncJob;

static void addon_async_execute(napi_env env, void *data) {
  (void)env;
  AddonAsyncJob *job = (AddonAsyncJob *)data;
  if (job && job->exec_fn) {
    ADDON_WITH_GIL(1, { job->exec_fn(job->job_id); });
  }
}

static void addon_async_complete(napi_env env, napi_status status, void *data) {
  AddonAsyncJob *job = (AddonAsyncJob *)data;
  if (!job) return;
  if (job->comp_fn) {
    ADDON_WITH_GIL(1, {
      job->comp_fn(
          job->job_id,
          (uint64_t)(uintptr_t)env,
          (uint64_t)(uintptr_t)job->deferred,
          status == napi_cancelled ? 1 : 0);
    });
  }
  if (job->work) {
    napi_delete_async_work(env, job->work);
  }
  addon_mt_dec();
  free(job);
}

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_spawn_async(
    uint64_t env_u,
    moonbit_bytes_t name_utf8,
    int32_t job_id,
    void *exec_fn,
    void *comp_fn) {
  napi_env env = (napi_env)(uintptr_t)env_u;
  if (!env) return 0;

  AddonAsyncJob *job = (AddonAsyncJob *)malloc(sizeof(AddonAsyncJob));
  if (!job) return 0;
  job->job_id = job_id;
  job->deferred = NULL;
  job->work = NULL;
  job->exec_fn = (mbt_async_exec_fn)exec_fn;
  job->comp_fn = (mbt_async_comp_fn)comp_fn;

  napi_value res_name = NULL;
  napi_create_string_utf8(env, (const char *)name_utf8, addon_bytes_len(name_utf8), &res_name);
  if (napi_create_async_work(
          env, NULL, res_name, addon_async_execute, addon_async_complete, job, &job->work) !=
      napi_ok) {
    free(job);
    return 0;
  }

  napi_deferred def = NULL;
  napi_value prom = NULL;
  if (napi_create_promise(env, &def, &prom) != napi_ok) {
    napi_delete_async_work(env, job->work);
    free(job);
    return 0;
  }
  job->deferred = def;

  addon_mt_inc();
  if (napi_queue_async_work(env, job->work) != napi_ok) {
    napi_value rej = NULL;
    napi_value msg_v = NULL;
    if (napi_create_string_utf8(env, "napi_queue_async_work failed", NAPI_AUTO_LENGTH, &msg_v) ==
            napi_ok &&
        msg_v && napi_create_error(env, NULL, msg_v, &rej) == napi_ok && rej) {
      napi_reject_deferred(env, def, rej);
    } else {
      napi_get_undefined(env, &rej);
      napi_reject_deferred(env, def, rej);
    }
    napi_delete_async_work(env, job->work);
    addon_mt_dec();
    free(job);
    return 0;
  }
  return (uint64_t)(uintptr_t)prom;
}

typedef void (*mbt_tsfn_call_fn)(
    int32_t tsfn_id,
    uint64_t env_u,
    uint64_t js_cb_u,
    int32_t item_id);

typedef struct {
  int32_t tsfn_id;
  mbt_tsfn_call_fn call_fn;
  mbt_addon_drop_fn drop_fn;
} AddonTsfnCtx;

static void addon_tsfn_call_js(
    napi_env env,
    napi_value js_callback,
    void *context,
    void *data) {
  AddonTsfnCtx *ctx = (AddonTsfnCtx *)context;
  int32_t item_id = (int32_t)(intptr_t)data - 1;
  if (ctx && ctx->call_fn) {
    ADDON_WITH_GIL(1, {
      ctx->call_fn(
          ctx->tsfn_id,
          (uint64_t)(uintptr_t)env,
          (uint64_t)(uintptr_t)js_callback,
          item_id);
    });
  }
}

static void addon_tsfn_finalize(napi_env env, void *finalize_data, void *finalize_hint) {
  (void)env;
  (void)finalize_hint;
  AddonTsfnCtx *ctx = (AddonTsfnCtx *)finalize_data;
  if (ctx) {
    if (ctx->drop_fn) {
      ADDON_WITH_GIL(1, { ctx->drop_fn(ctx->tsfn_id); });
    }
    addon_mt_dec();
    free(ctx);
  }
}

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_tsfn_new(
    uint64_t env_u,
    moonbit_bytes_t name_utf8,
    uint64_t cb_val_u,
    int32_t max_queue_size,
    int32_t tsfn_id,
    void *call_js_fn,
    void *drop_fn) {
  napi_env env = (napi_env)(uintptr_t)env_u;
  if (!env || !cb_val_u) return 0;
  AddonTsfnCtx *ctx = (AddonTsfnCtx *)malloc(sizeof(AddonTsfnCtx));
  if (!ctx) return 0;
  ctx->tsfn_id = tsfn_id;
  ctx->call_fn = (mbt_tsfn_call_fn)call_js_fn;
  ctx->drop_fn = (mbt_addon_drop_fn)drop_fn;

  napi_value res_name = NULL;
  napi_create_string_utf8(env, (const char *)name_utf8, addon_bytes_len(name_utf8), &res_name);
  addon_mt_inc();
  napi_threadsafe_function tsfn = NULL;
  if (napi_create_threadsafe_function(
          env,
          (napi_value)(uintptr_t)cb_val_u,
          NULL,
          res_name,
          (size_t)(max_queue_size < 0 ? 0 : max_queue_size),
          1,
          ctx,
          addon_tsfn_finalize,
          ctx,
          addon_tsfn_call_js,
          &tsfn) != napi_ok) {
    addon_mt_dec();
    free(ctx);
    return 0;
  }
  return (uint64_t)(uintptr_t)tsfn;
}

MOONBIT_FFI_EXPORT int32_t mbt_napi_addon_tsfn_call(
    uint64_t tsfn_u,
    int32_t item_id,
    int32_t blocking) {
  if (!tsfn_u) return -1;
  napi_status st = napi_call_threadsafe_function(
      (napi_threadsafe_function)(uintptr_t)tsfn_u,
      (void *)(intptr_t)(item_id + 1),
      blocking ? napi_tsfn_blocking : napi_tsfn_nonblocking);
  return st == napi_ok ? 0 : -1;
}

MOONBIT_FFI_EXPORT int32_t mbt_napi_addon_tsfn_acquire(uint64_t tsfn_u) {
  if (!tsfn_u) return -1;
  return napi_acquire_threadsafe_function((napi_threadsafe_function)(uintptr_t)tsfn_u) == napi_ok
      ? 0
      : -1;
}

MOONBIT_FFI_EXPORT int32_t mbt_napi_addon_tsfn_ref(
    uint64_t env_u,
    uint64_t tsfn_u,
    int32_t is_ref) {
  if (!env_u || !tsfn_u) return -1;
  napi_status st = is_ref
      ? napi_ref_threadsafe_function(
            (napi_env)(uintptr_t)env_u, (napi_threadsafe_function)(uintptr_t)tsfn_u)
      : napi_unref_threadsafe_function(
            (napi_env)(uintptr_t)env_u, (napi_threadsafe_function)(uintptr_t)tsfn_u);
  return st == napi_ok ? 0 : -1;
}

MOONBIT_FFI_EXPORT int32_t mbt_napi_addon_tsfn_release(uint64_t tsfn_u, int32_t is_abort) {
  if (!tsfn_u) return -1;
  napi_status st = napi_release_threadsafe_function(
      (napi_threadsafe_function)(uintptr_t)tsfn_u,
      is_abort ? napi_tsfn_abort : napi_tsfn_release);
  return st == napi_ok ? 0 : -1;
}

/* --- Env Cleanup & Plugin Entrypoint ------------------------------------- */

typedef uint64_t (*mbt_addon_setup_fn)(int32_t cb_id, uint64_t env_u, uint64_t exports_u);
static int32_t g_plugin_cb_id = -1;
static mbt_addon_setup_fn g_plugin_setup_fn = NULL;

typedef struct {
  int32_t cb_id;
  mbt_addon_drop_fn run_and_drop;
} AddonCleanupData;

static void addon_env_cleanup_trampoline(void *arg) {
  AddonCleanupData *d = (AddonCleanupData *)arg;
  if (d) {
    if (d->run_and_drop) {
      ADDON_WITH_GIL(0, { d->run_and_drop(d->cb_id); });
    }
    free(d);
  }
}

MOONBIT_FFI_EXPORT int32_t mbt_napi_addon_on_cleanup(
    uint64_t env_u,
    int32_t cb_id,
    void *run_and_drop) {
  napi_env env = (napi_env)(uintptr_t)env_u;
  if (!env) return -1;
  AddonCleanupData *d = (AddonCleanupData *)malloc(sizeof(AddonCleanupData));
  if (!d) return -1;
  d->cb_id = cb_id;
  d->run_and_drop = (mbt_addon_drop_fn)run_and_drop;
  if (napi_add_env_cleanup_hook(env, addon_env_cleanup_trampoline, d) != napi_ok) {
    free(d);
    return -1;
  }
  return 0;
}

MOONBIT_FFI_EXPORT void mbt_napi_addon_set_plugin_entry(
    int32_t cb_id,
    void *setup_fn) {
  g_plugin_cb_id = cb_id;
  g_plugin_setup_fn = (mbt_addon_setup_fn)setup_fn;
}

#ifdef _WIN32
static void mbt_addon_noop_init(void) {}
extern void moonbit_init(void);
#pragma comment(linker, "/alternatename:moonbit_init=mbt_addon_noop_init")
#define MBT_NAPI_EXPORT __declspec(dllexport)
#else
extern void moonbit_init(void) __attribute__((weak));
#define MBT_NAPI_EXPORT __attribute__((visibility("default")))
#endif

static int g_addon_rt_ready = 0;

MBT_NAPI_EXPORT napi_value napi_register_module_v1(napi_env env, napi_value exports) {
  uint64_t res = 0;
  ADDON_WITH_GIL(0, {
    if (!g_addon_rt_ready) {
      g_addon_rt_ready = 1;
      if (!g_plugin_setup_fn && moonbit_init) {
        moonbit_init();
      }
    }
    if (!g_plugin_setup_fn || g_plugin_cb_id < 0) {
      napi_throw_error(
          env,
          "ERR_ADDON_UNINITIALIZED",
          "MoonBit NapiAddon plugin did not call register_plugin in fn init");
    } else {
      res = g_plugin_setup_fn(
          g_plugin_cb_id, (uint64_t)(uintptr_t)env, (uint64_t)(uintptr_t)exports);
    }
  });
  return res ? (napi_value)(uintptr_t)res : NULL;
}

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_register_module_ptr(void) {
  return (uint64_t)(uintptr_t)&napi_register_module_v1;
}

#if !defined(_WIN32) && (defined(__GNUC__) || defined(__clang__))
#pragma GCC visibility pop
#endif
