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
#if !defined(_MSC_VER) || defined(__clang__)
#include "include/hermes/VM/static_h.h"
#endif
#include "include/hermes/napi/node_api.h"
#include "include/mbt_shunit.h"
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

/* --- Dead-Strippable Reference SHUnit Fixture for Unit Tests ------------- */
/*
 * Upstream `static_h.h` / `sh_legacy_value.h` rely on GNU/Clang C extensions
 * (`static const` constant expressions & embedded flexible-array structs) that
 * trigger `C2099` / `C2229` under MSVC `cl.exe /std:c11`. Guard the C-level
 * test fixture to Clang/GCC while keeping the FFI symbol defined (`0`) on MSVC.
 */
#if !defined(_MSC_VER) || defined(__clang__)

static uint32_t s_test_shunit_index;

struct TestShUnitData {
  SHUnit unit;
  SHSymbolID symbol_data[11];
  SHWritePropertyCacheEntry write_prop_cache_data[1];
  SHReadPropertyCacheEntry read_prop_cache_data[13];
  SHPrivateNameCacheEntry private_name_cache_data[1];
  SHCompressedPointer object_literal_class_cache[1];
};

static SHLegacyValue test_shunit_global(SHRuntime *shr) {
  _SH_MODEL();
  struct {
    SHLocals head;
    SHLegacyValue t0;
    SHLegacyValue t1;
    SHLegacyValue t2;
    SHLegacyValue t3;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 1);
  locals.head.count = 4;
  SHUnit *shUnit = shr->units[s_test_shunit_index];
  struct TestShUnitData *ud = (struct TestShUnitData *)shUnit;
  locals.t0 = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_undefined();
  locals.t2 = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();

  locals.t0 = _sh_ljs_get_global_object(shr);
  locals.t2 = _sh_ljs_try_get_by_id_rjs(shr, &locals.t0, ud->symbol_data[1], ud->read_prop_cache_data + 0);
  locals.t1 = _sh_ljs_try_get_by_id_rjs(shr, &locals.t0, ud->symbol_data[1], ud->read_prop_cache_data + 1);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr, &locals.t1, ud->symbol_data[2], ud->read_prop_cache_data + 2);
  if (!_sh_ljs_to_boolean(locals.t1)) {
    locals.t1 = _sh_ljs_double(0);
  }
  np0 = _sh_ljs_double(1);
  locals.t1 = _sh_ljs_add_rjs_inline(shr, &locals.t1, &np0);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, ud->symbol_data[2], &locals.t1, ud->write_prop_cache_data + 0);
  locals.t1 = _sh_ljs_try_get_by_id_rjs(shr, &locals.t0, ud->symbol_data[1], ud->read_prop_cache_data + 3);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr, &locals.t1, ud->symbol_data[3], ud->read_prop_cache_data + 4);
  locals.t2 = _sh_ljs_get_string(shr, ud->symbol_data[4]);
  if (_sh_ljs_to_boolean(locals.t1)) {
    locals.t1 = _sh_ljs_try_get_by_id_rjs(shr, &locals.t0, ud->symbol_data[1], ud->read_prop_cache_data + 5);
    locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr, &locals.t1, ud->symbol_data[3], ud->read_prop_cache_data + 6);
    locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr, &locals.t1, ud->symbol_data[5], ud->read_prop_cache_data + 7);
    locals.t1 = _sh_ljs_get_string(shr, ud->symbol_data[6]);
    locals.t3 = _sh_ljs_add_rjs_inline(shr, &locals.t3, &locals.t1);
    locals.t1 = _sh_ljs_try_get_by_id_rjs(shr, &locals.t0, ud->symbol_data[1], ud->read_prop_cache_data + 8);
    locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr, &locals.t1, ud->symbol_data[3], ud->read_prop_cache_data + 9);
    locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr, &locals.t1, ud->symbol_data[7], ud->read_prop_cache_data + 10);
    locals.t2 = _sh_ljs_add_rjs_inline(shr, &locals.t3, &locals.t1);
  }
  locals.t0 = _sh_ljs_try_get_by_id_rjs(shr, &locals.t0, ud->symbol_data[1], ud->read_prop_cache_data + 11);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr, &locals.t0, ud->symbol_data[2], ud->read_prop_cache_data + 12);
  locals.t0 = _sh_ljs_get_string(shr, ud->symbol_data[8]);
  locals.t1 = _sh_ljs_add_rjs_inline(shr, &locals.t0, &locals.t1);
  locals.t0 = _sh_ljs_get_string(shr, ud->symbol_data[9]);
  locals.t0 = _sh_string_concat(shr, 3, &locals.t1, &locals.t0, &locals.t2);
  _sh_leave(shr, &locals.head, frame);
  return locals.t0;
}

static unsigned char s_test_lit_val_buf[1] = {0};
static unsigned char s_test_obj_key_buf[1] = {0};
static const SHShapeTableEntry s_test_obj_shape_table[1] = {{0, 0}};
static const SHSrcLoc s_test_source_locations[1] = {{0, 0, 0}};
static SHNativeFuncInfo s_test_func_info_table[1] = {{10, 0, 2, 0}};
static const char s_test_ascii_pool[] =
    "\0globalThis\0shunitBootSeq\0__route\0init:0\0page\0:\0count\0shunit#\0@\0global";
static const char16_t s_test_u16_pool[1] = {0};
static const uint32_t s_test_strings[] = {
    0, 0, 0,
    1, 10, 4077459857u,
    12, 13, 3280786907u,
    26, 7, 3607399293u,
    34, 6, 3107839757u,
    41, 4, 1837722036u,
    46, 1, 60314u,
    48, 5, 123589934u,
    54, 7, 650934809u,
    62, 1, 66625u,
    64, 6, 615793799u,
};
static const unsigned char s_test_binary_data[1] = {0};

static SHUnit *create_test_shunit(void) {
  struct TestShUnitData *ud = (struct TestShUnitData *)calloc(sizeof(struct TestShUnitData), 1);
  ud->unit.index = &s_test_shunit_index;
  ud->unit.num_symbols = 11;
  ud->unit.num_write_prop_cache_entries = 1;
  ud->unit.num_read_prop_cache_entries = 13;
  ud->unit.ascii_pool = s_test_ascii_pool;
  ud->unit.u16_pool = s_test_u16_pool;
  ud->unit.strings = s_test_strings;
  ud->unit.symbols = ud->symbol_data;
  ud->unit.write_prop_cache = ud->write_prop_cache_data;
  ud->unit.read_prop_cache = ud->read_prop_cache_data;
  ud->unit.private_name_cache = ud->private_name_cache_data;
  ud->unit.obj_key_buffer = s_test_obj_key_buf;
  ud->unit.obj_key_buffer_size = 0;
  ud->unit.literal_val_buffer = s_test_lit_val_buf;
  ud->unit.literal_val_buffer_size = 0;
  ud->unit.obj_shape_table = s_test_obj_shape_table;
  ud->unit.obj_shape_table_count = 0;
  ud->unit.object_literal_class_cache = ud->object_literal_class_cache;
  ud->unit.source_locations = s_test_source_locations;
  ud->unit.source_locations_size = 1;
  ud->unit.unit_main = test_shunit_global;
  ud->unit.unit_main_info = &s_test_func_info_table[0];
  ud->unit.unit_name = "mbt_test_shunit";
  ud->unit.binary_data = s_test_binary_data;
  ud->unit.binary_data_size = 0;
  return &ud->unit;
}

uint64_t mbt_hermes_test_shunit_creator_ptr(void) {
  return (uint64_t)(uintptr_t)&create_test_shunit;
}

#else

uint64_t mbt_hermes_test_shunit_creator_ptr(void) {
  return 0;
}

#endif

#if !defined(_WIN32) && (defined(__GNUC__) || defined(__clang__))
#pragma GCC visibility pop
#endif
