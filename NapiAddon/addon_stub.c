/*
 * Pure C11 Node-API v10 guest/addon producer shim for MoonBit native plugins.
 *
 * Links ZERO Hermes C++ archives: resolves standard `napi_*` symbols from the
 * host executable (whether dynamically loaded via `dlopen` as a `.node` addon
 * or statically linked into an iOS / visionOS / watchOS binary).
 */

#define NAPI_VERSION 10
#include "../HermesRuntime/include/hermes/napi/node_api.h"

#include <moonbit.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static inline int32_t addon_str_len(moonbit_string_t s) {
  return s ? Moonbit_array_length(s) : 0;
}

static inline size_t addon_bytes_len(moonbit_bytes_t b) {
  return b ? (size_t)Moonbit_array_length(b) : 0;
}

typedef void (*mbt_addon_cb_fn)(
    int32_t cb_id,
    uint64_t env_u,
    uint64_t info_u,
    int32_t argc,
    uint64_t argv_u,
    uint64_t *ret_out);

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
    if (d->drop_cb) d->drop_cb(d->cb_id);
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
  napi_get_cb_info(env, info, &argc, argv, NULL, NULL);

  uint64_t ret_u = 0;
  d->invoke(
      d->cb_id,
      (uint64_t)(uintptr_t)env,
      (uint64_t)(uintptr_t)info,
      (int32_t)argc,
      (uint64_t)(uintptr_t)argv,
      &ret_u);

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

MOONBIT_FFI_EXPORT int32_t mbt_napi_addon_def_fn(
    uint64_t env_u,
    uint64_t exports_u,
    moonbit_bytes_t name_utf8,
    int32_t cb_id,
    void *invoke,
    void *drop_cb) {
  napi_env env = (napi_env)(uintptr_t)env_u;
  napi_value exports = (napi_value)(uintptr_t)exports_u;
  if (!env || !exports) return -1;

  AddonFnData *d = (AddonFnData *)malloc(sizeof(AddonFnData));
  if (!d) return -1;
  d->cb_id = cb_id;
  d->invoke = (mbt_addon_cb_fn)invoke;
  d->drop_cb = (mbt_addon_drop_fn)drop_cb;

  napi_value fn_val = NULL;
  size_t nlen = addon_bytes_len(name_utf8);
  if (napi_create_function(
          env, (const char *)name_utf8, nlen, addon_fn_trampoline, d, &fn_val) != napi_ok) {
    free(d);
    return -1;
  }
  napi_add_finalizer(env, fn_val, d, addon_fn_finalize, NULL, NULL);

  char stack_name[128];
  char *c_name = stack_name;
  if (nlen + 1 > sizeof(stack_name)) {
    c_name = (char *)malloc(nlen + 1);
  }
  memcpy(c_name, name_utf8, nlen);
  c_name[nlen] = '\0';
  napi_status st = napi_set_named_property(env, exports, c_name, fn_val);
  if (c_name != stack_name) free(c_name);
  return st == napi_ok ? 0 : -1;
}

MOONBIT_FFI_EXPORT int32_t mbt_napi_addon_set_string(
    uint64_t env_u,
    uint64_t obj_u,
    moonbit_bytes_t key_utf8,
    moonbit_string_t val_u16) {
  napi_env env = (napi_env)(uintptr_t)env_u;
  napi_value obj = (napi_value)(uintptr_t)obj_u;
  napi_value sv = NULL;
  if (napi_create_string_utf16(
          env, (const char16_t *)val_u16, (size_t)addon_str_len(val_u16), &sv) != napi_ok) {
    return -1;
  }
  size_t klen = addon_bytes_len(key_utf8);
  char stack_k[128];
  char *ck = klen + 1 <= sizeof(stack_k) ? stack_k : (char *)malloc(klen + 1);
  memcpy(ck, key_utf8, klen);
  ck[klen] = '\0';
  napi_status st = napi_set_named_property(env, obj, ck, sv);
  if (ck != stack_k) free(ck);
  return st == napi_ok ? 0 : -1;
}

MOONBIT_FFI_EXPORT int32_t mbt_napi_addon_set_int(
    uint64_t env_u,
    uint64_t obj_u,
    moonbit_bytes_t key_utf8,
    int32_t v) {
  napi_env env = (napi_env)(uintptr_t)env_u;
  napi_value obj = (napi_value)(uintptr_t)obj_u;
  napi_value nv = NULL;
  if (napi_create_int32(env, v, &nv) != napi_ok) return -1;
  size_t klen = addon_bytes_len(key_utf8);
  char stack_k[128];
  char *ck = klen + 1 <= sizeof(stack_k) ? stack_k : (char *)malloc(klen + 1);
  memcpy(ck, key_utf8, klen);
  ck[klen] = '\0';
  napi_status st = napi_set_named_property(env, obj, ck, nv);
  if (ck != stack_k) free(ck);
  return st == napi_ok ? 0 : -1;
}

MOONBIT_FFI_EXPORT int32_t mbt_napi_addon_arg_typeof(
    uint64_t env_u,
    uint64_t argv_u,
    int32_t idx) {
  napi_env env = (napi_env)(uintptr_t)env_u;
  napi_value *argv = (napi_value *)(uintptr_t)argv_u;
  napi_valuetype vt = napi_undefined;
  if (napi_typeof(env, argv[idx], &vt) != napi_ok) return -1;
  return (int32_t)vt;
}

MOONBIT_FFI_EXPORT int32_t mbt_napi_addon_arg_int(
    uint64_t env_u,
    uint64_t argv_u,
    int32_t idx,
    int32_t *ok_out) {
  napi_env env = (napi_env)(uintptr_t)env_u;
  napi_value *argv = (napi_value *)(uintptr_t)argv_u;
  int32_t v = 0;
  napi_status st = napi_get_value_int32(env, argv[idx], &v);
  ok_out[0] = (st == napi_ok) ? 1 : 0;
  return v;
}

MOONBIT_FFI_EXPORT double mbt_napi_addon_arg_double(
    uint64_t env_u,
    uint64_t argv_u,
    int32_t idx,
    int32_t *ok_out) {
  napi_env env = (napi_env)(uintptr_t)env_u;
  napi_value *argv = (napi_value *)(uintptr_t)argv_u;
  double v = 0.0;
  napi_status st = napi_get_value_double(env, argv[idx], &v);
  ok_out[0] = (st == napi_ok) ? 1 : 0;
  return v;
}

MOONBIT_FFI_EXPORT moonbit_string_t mbt_napi_addon_arg_string(
    uint64_t env_u,
    uint64_t argv_u,
    int32_t idx,
    int32_t *ok_out) {
  napi_env env = (napi_env)(uintptr_t)env_u;
  napi_value *argv = (napi_value *)(uintptr_t)argv_u;
  size_t len = 0;
  if (napi_get_value_string_utf16(env, argv[idx], NULL, 0, &len) != napi_ok) {
    ok_out[0] = 0;
    return moonbit_make_string_raw(0);
  }
  moonbit_string_t out = moonbit_make_string_raw((int32_t)len);
  if (len > 0) {
    char16_t *tmp = (char16_t *)malloc((len + 1) * sizeof(char16_t));
    size_t copied = 0;
    napi_get_value_string_utf16(env, argv[idx], tmp, len + 1, &copied);
    memcpy(out, tmp, copied * sizeof(char16_t));
    free(tmp);
  }
  ok_out[0] = 1;
  return out;
}

MOONBIT_FFI_EXPORT moonbit_bytes_t mbt_napi_addon_arg_bytes(
    uint64_t env_u,
    uint64_t argv_u,
    int32_t idx,
    int32_t *ok_out) {
  napi_env env = (napi_env)(uintptr_t)env_u;
  napi_value *argv = (napi_value *)(uintptr_t)argv_u;
  bool is_ta = false;
  if (napi_is_typedarray(env, argv[idx], &is_ta) == napi_ok && is_ta) {
    napi_typedarray_type t;
    size_t len = 0;
    void *data = NULL;
    napi_value ab = NULL;
    size_t off = 0;
    if (napi_get_typedarray_info(env, argv[idx], &t, &len, &data, &ab, &off) == napi_ok) {
      moonbit_bytes_t b = moonbit_make_bytes((int32_t)len, 0);
      if (len > 0 && data) memcpy(b, data, len);
      ok_out[0] = 1;
      return b;
    }
  }
  bool is_ab = false;
  if (napi_is_arraybuffer(env, argv[idx], &is_ab) == napi_ok && is_ab) {
    void *data = NULL;
    size_t len = 0;
    if (napi_get_arraybuffer_info(env, argv[idx], &data, &len) == napi_ok) {
      moonbit_bytes_t b = moonbit_make_bytes((int32_t)len, 0);
      if (len > 0 && data) memcpy(b, data, len);
      ok_out[0] = 1;
      return b;
    }
  }
  ok_out[0] = 0;
  return moonbit_make_bytes(0, 0);
}

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_mk_int(uint64_t env_u, int32_t v) {
  napi_value out = NULL;
  napi_create_int32((napi_env)(uintptr_t)env_u, v, &out);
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

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_mk_string(uint64_t env_u, moonbit_string_t s) {
  napi_value out = NULL;
  napi_create_string_utf16(
      (napi_env)(uintptr_t)env_u, (const char16_t *)s, (size_t)addon_str_len(s), &out);
  return (uint64_t)(uintptr_t)out;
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

MOONBIT_FFI_EXPORT uint64_t mbt_napi_addon_mk_resolved_promise(uint64_t env_u, uint64_t val_u) {
  napi_env env = (napi_env)(uintptr_t)env_u;
  napi_deferred def = NULL;
  napi_value prom = NULL;
  if (napi_create_promise(env, &def, &prom) != napi_ok) return 0;
  napi_value res = (napi_value)(uintptr_t)val_u;
  if (!res) napi_get_undefined(env, &res);
  napi_resolve_deferred(env, def, res);
  return (uint64_t)(uintptr_t)prom;
}

MOONBIT_FFI_EXPORT void mbt_napi_addon_throw(
    uint64_t env_u,
    int32_t is_type_err,
    moonbit_bytes_t msg_utf8) {
  napi_env env = (napi_env)(uintptr_t)env_u;
  size_t n = addon_bytes_len(msg_utf8);
  char stack_m[256];
  char *cm = n + 1 <= sizeof(stack_m) ? stack_m : (char *)malloc(n + 1);
  memcpy(cm, msg_utf8, n);
  cm[n] = '\0';
  if (is_type_err) {
    napi_throw_type_error(env, "ERR_INVALID_ARG_TYPE", cm);
  } else {
    napi_throw_error(env, "ERR_ADDON", cm);
  }
  if (cm != stack_m) free(cm);
}

typedef uint64_t (*mbt_addon_setup_fn)(int32_t cb_id, uint64_t env_u, uint64_t exports_u);
static int32_t g_plugin_cb_id = -1;
static mbt_addon_setup_fn g_plugin_setup_fn = NULL;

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
  if (!g_addon_rt_ready) {
    g_addon_rt_ready = 1;
    if (moonbit_init) {
      moonbit_init();
    }
  }
  if (!g_plugin_setup_fn || g_plugin_cb_id < 0) {
    napi_throw_error(env, "ERR_ADDON_UNINITIALIZED", "MoonBit NapiAddon plugin did not call register_plugin in fn init");
    return NULL;
  }
  uint64_t res = g_plugin_setup_fn(
      g_plugin_cb_id,
      (uint64_t)(uintptr_t)env,
      (uint64_t)(uintptr_t)exports);
  return res ? (napi_value)(uintptr_t)res : NULL;
}
