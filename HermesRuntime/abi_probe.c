/*
 * Pure C11 ABI & struct-layout probe + built-in static Node-API test module.
 *
 * Compiled as a plain C translation unit inside `HermesRuntime` (`native-stub`).
 * Verifies both `hermes_kit_abi.h` and `node_api.h` compile cleanly in plain C,
 * and provides a reference static N-API Application Module (`Promise` + `napi_wrap`
 * GC finalizer) for unit tests and iOS/visionOS/watchOS static-linking verification.
 */

#define NAPI_VERSION 10
#include "hermes_kit_abi.h"
#include "include/hermes/napi/node_api.h"
#include <stddef.h>
#include <stdlib.h>

#if !defined(_WIN32) && (defined(__GNUC__) || defined(__clang__))
#pragma GCC visibility push(hidden)
#endif

#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
_Static_assert(HERMES_KIT_ABI_VERSION == 2, "expected ABI version 2");
_Static_assert(sizeof(enum hk_status) == sizeof(int32_t), "hk_status must be 32-bit");
_Static_assert(sizeof(enum hk_value_type) == sizeof(int32_t), "hk_value_type must be 32-bit");
_Static_assert(offsetof(hk_config, size) == 0, "hk_config must start with uint32_t size");
_Static_assert(sizeof(hk_config) == 64, "hk_config layout drifted between C and C++");
_Static_assert(sizeof(hk_heap_info) == 64, "hk_heap_info layout drifted between C and C++");
#endif

/*
 * Force-retain all 21 Node-API translation units in `hermesNapi.lib` on MSVC /
 * `lld-link` PE builds without requiring `/WHOLEARCHIVE:` flag deduplication.
 */
#ifdef _MSC_VER
#pragma comment(linker, "/include:hermes_napi_create_env")
#pragma comment(linker, "/include:napi_create_arraybuffer")
#pragma comment(linker, "/include:napi_async_init")
#pragma comment(linker, "/include:napi_create_async_work")
#pragma comment(linker, "/include:napi_create_bigint_int64")
#pragma comment(linker, "/include:napi_create_buffer")
#pragma comment(linker, "/include:napi_create_dataview")
#pragma comment(linker, "/include:napi_throw_error")
#pragma comment(linker, "/include:napi_create_external")
#pragma comment(linker, "/include:napi_create_function")
#pragma comment(linker, "/include:napi_create_object")
#pragma comment(linker, "/include:napi_create_promise")
#pragma comment(linker, "/include:napi_create_reference")
#pragma comment(linker, "/include:napi_open_handle_scope")
#pragma comment(linker, "/include:hermes_init_sh_unit")
#pragma comment(linker, "/include:napi_create_string_utf16")
#pragma comment(linker, "/include:napi_create_threadsafe_function")
#pragma comment(linker, "/include:napi_create_typedarray")
#pragma comment(linker, "/include:napi_type_tag_object")
#pragma comment(linker, "/include:napi_get_undefined")
#pragma comment(linker, "/include:napi_wrap")
#endif

int32_t mbt_hermes_c_abi_probe_size(void) {
  hk_config cfg;
  cfg.size = HK_CONFIG_MIN_SIZE;
  return hk_size_ok(cfg.size, HK_CONFIG_MIN_SIZE) ? (int32_t)sizeof(hk_config) : -1;
}

/* --- Reference Static N-API Module (`Promise` + `napi_wrap` finalizer) --- */

static int32_t g_wrapped_finalized_count = 0;

int32_t mbt_hermes_test_wrapped_finalized_count(void) {
  return g_wrapped_finalized_count;
}

static void wrapped_handle_finalize(napi_env env, void *finalize_data, void *finalize_hint) {
  (void)env;
  (void)finalize_hint;
  free(finalize_data);
  g_wrapped_finalized_count += 1;
}

static napi_value demo_make_wrapped(napi_env env, napi_callback_info info) {
  size_t argc = 1;
  napi_value argv[1];
  int32_t tag = 0;
  napi_get_cb_info(env, info, &argc, argv, NULL, NULL);
  if (argc >= 1) napi_get_value_int32(env, argv[0], &tag);

  napi_value obj = NULL;
  napi_create_object(env, &obj);
  int32_t *native_box = (int32_t *)malloc(sizeof(int32_t));
  *native_box = tag;
  napi_wrap(env, obj, native_box, wrapped_handle_finalize, NULL, NULL);
  return obj;
}

static napi_value demo_read_wrapped(napi_env env, napi_callback_info info) {
  size_t argc = 1;
  napi_value argv[1];
  napi_get_cb_info(env, info, &argc, argv, NULL, NULL);
  int32_t *native_box = NULL;
  if (argc < 1 || napi_unwrap(env, argv[0], (void **)&native_box) != napi_ok || !native_box) {
    napi_throw_type_error(env, "ERR_UNWRAP", "expected wrapped native handle");
    return NULL;
  }
  napi_value out = NULL;
  napi_create_int32(env, *native_box, &out);
  return out;
}

static napi_value demo_async_double(napi_env env, napi_callback_info info) {
  size_t argc = 1;
  napi_value argv[1];
  int32_t x = 0;
  napi_get_cb_info(env, info, &argc, argv, NULL, NULL);
  if (argc >= 1) napi_get_value_int32(env, argv[0], &x);

  napi_deferred deferred = NULL;
  napi_value promise = NULL;
  napi_create_promise(env, &deferred, &promise);
  napi_value resolved = NULL;
  napi_create_int32(env, x * 2, &resolved);
  napi_resolve_deferred(env, deferred, resolved);
  return promise;
}

typedef struct {
  int32_t input;
  int32_t output;
  napi_deferred deferred;
  napi_async_work work;
} DemoAsyncWork;

static void demo_worker_execute(napi_env env, void *data) {
  (void)env;
  DemoAsyncWork *w = (DemoAsyncWork *)data;
  w->output = w->input * w->input + 1;
}

static void demo_worker_complete(napi_env env, napi_status status, void *data) {
  DemoAsyncWork *w = (DemoAsyncWork *)data;
  if (status == napi_ok) {
    napi_value res = NULL;
    napi_create_int32(env, w->output, &res);
    napi_resolve_deferred(env, w->deferred, res);
  } else {
    napi_value err_msg = NULL;
    napi_create_string_utf8(env, "async work cancelled", NAPI_AUTO_LENGTH, &err_msg);
    napi_reject_deferred(env, w->deferred, err_msg);
  }
  napi_delete_async_work(env, w->work);
  free(w);
}

static napi_value demo_worker_compute(napi_env env, napi_callback_info info) {
  size_t argc = 1;
  napi_value argv[1];
  int32_t x = 0;
  napi_get_cb_info(env, info, &argc, argv, NULL, NULL);
  if (argc >= 1) napi_get_value_int32(env, argv[0], &x);

  DemoAsyncWork *w = (DemoAsyncWork *)malloc(sizeof(DemoAsyncWork));
  w->input = x;
  w->output = 0;
  w->deferred = NULL;
  w->work = NULL;

  napi_value promise = NULL;
  napi_create_promise(env, &w->deferred, &promise);
  napi_value res_name = NULL;
  napi_create_string_utf8(env, "DemoWorkerCompute", NAPI_AUTO_LENGTH, &res_name);
  napi_create_async_work(
      env, NULL, res_name, demo_worker_execute, demo_worker_complete, w, &w->work);
  napi_queue_async_work(env, w->work);
  return promise;
}

static napi_value demo_static_napi_init(napi_env env, napi_value exports) {
  napi_property_descriptor descs[] = {
      {"makeHandle", NULL, demo_make_wrapped, NULL, NULL, NULL, napi_default, NULL},
      {"readHandle", NULL, demo_read_wrapped, NULL, NULL, NULL, napi_default, NULL},
      {"asyncDouble", NULL, demo_async_double, NULL, NULL, NULL, napi_default, NULL},
      {"workerCompute", NULL, demo_worker_compute, NULL, NULL, NULL, napi_default, NULL},
  };
  napi_define_properties(env, exports, 4, descs);
  return exports;
}

uint64_t mbt_hermes_test_static_napi_init_ptr(void) {
  return (uint64_t)(uintptr_t)&demo_static_napi_init;
}

#if !defined(_WIN32) && (defined(__GNUC__) || defined(__clang__))
#pragma GCC visibility pop
#endif
