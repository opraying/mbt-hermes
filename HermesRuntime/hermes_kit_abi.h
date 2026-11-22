/*
 * Pure C99 ABI between MoonBit (`HermesRuntime/runtime.c`) and the prebuilt
 * Hermes static kit (`kit/kit_c_bridge.cpp` inside `libhermes-kit.a`).
 *
 * Design rules (following tmikov/hermes-node `hnui_abi.h`):
 *   1. Strict C99 compatibility (`-std=c99 -pedantic` verified by `abi_probe.c`):
 *      no C++ headers, no namespaces, no default initializers.
 *   2. Size-prefixed option structs (`uint32_t size` + `HK_*_MIN_SIZE`) so
 *      fields can be appended in newer kits without breaking older callers.
 *   3. Status codes and enum fields cross the ABI as fixed-width integers
 *      (`int32_t` / `uint32_t`), with `0x7FFFFFFF` enum sentinels so C and C++
 *      always agree on underlying enum widths.
 */

#ifndef HERMES_KIT_ABI_H
#define HERMES_KIT_ABI_H

#include <stddef.h>
#include <stdint.h>
#ifndef __cplusplus
#include <stdbool.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#define HERMES_KIT_ABI_VERSION 1

typedef struct hk_runtime hk_runtime;
typedef struct hk_value hk_value;
typedef struct hk_call_context hk_call_context;
typedef struct SHUnit SHUnit;
typedef SHUnit *(*hk_sh_unit_creator_fn)(void);
typedef void *(*hk_napi_init_fn)(void *napi_env_ptr, void *exports_val);
typedef void (*hk_finalizer_fn)(void *user_data);
typedef void (*hk_buffer_free_fn)(const uint8_t *data, size_t len, void *hint);

static inline bool hk_size_ok(uint32_t provided, uint32_t min_required) {
  return provided >= min_required;
}

typedef enum hk_status {
  HK_OK = 0,
  HK_ERR_INVALID_ARG = 1,
  HK_ERR_JS_EXCEPTION = 2,
  HK_ERR_OWNER_THREAD = 3,
  HK_ERR_CLOSED = 4,
  HK_ERR_OOM = 5,
  HK_ERR_BYTECODE = 6,
  HK_ERR_TYPE = 7,
  HK_ERR_UNSUPPORTED = 8,
  HK_STATUS_FORCE_I32 = 0x7FFFFFFF
} hk_status;

typedef enum hk_value_type {
  HK_TYPE_UNDEFINED = 0,
  HK_TYPE_NULL = 1,
  HK_TYPE_BOOL = 2,
  HK_TYPE_NUMBER = 3,
  HK_TYPE_STRING = 4,
  HK_TYPE_SYMBOL = 5,
  HK_TYPE_OBJECT = 6,
  HK_TYPE_FUNCTION = 7,
  HK_TYPE_BIGINT = 8,
  HK_TYPE_EXTERNAL = 9,
  HK_VALUE_TYPE_FORCE_I32 = 0x7FFFFFFF
} hk_value_type;

/* Compile / eval bitflags */
#define HK_EVAL_DEFAULT      0u
#define HK_EVAL_TYPESCRIPT   (1u << 0)
#define HK_EVAL_STRICT       (1u << 1)
#define HK_EVAL_OPTIMIZE     (1u << 2)
#define HK_EVAL_ASYNC_BREAK  (1u << 3)

typedef struct hk_config {
  uint32_t size;
  uint32_t enable_jit;             /* 0 = off, 1 = enable if compiled in */
  uint32_t jit_threshold;          /* default 32 when 0 */
  uint32_t enable_async_generators;/* default 1 */
  uint32_t enable_microtask_queue; /* default 1 */
  uint32_t enable_block_scoping;   /* default 1 */
  uint64_t init_heap_bytes;        /* default 32 MiB when 0 */
  uint64_t max_heap_bytes;         /* default 512 MiB when 0 */
  uint64_t jit_memory_limit_bytes; /* default 32 MiB when 0 */
} hk_config;

#define HK_CONFIG_MIN_SIZE ((uint32_t)sizeof(hk_config))

/* --- Kit & VM introspection ---------------------------------------------- */
uint32_t hk_abi_version(void);
uint32_t hk_hbc_bytecode_version(void);
int32_t hk_jit_compiled_in(void);

/* --- Runtime lifecycle & execution controls ------------------------------ */
int32_t hk_runtime_new(const hk_config *cfg, hk_runtime **out_rt);
void hk_runtime_close(hk_runtime *rt);
int32_t hk_runtime_is_closed(const hk_runtime *rt);
int32_t hk_runtime_check_owner(const hk_runtime *rt);
void *hk_runtime_napi_env(hk_runtime *rt);

int32_t hk_drain_microtasks(hk_runtime *rt, int32_t max_hint);
int32_t hk_collect_garbage(hk_runtime *rt);
void hk_watch_time_limit(hk_runtime *rt, uint32_t timeout_ms);
void hk_unwatch_time_limit(hk_runtime *rt);
void hk_trigger_async_timeout(hk_runtime *rt);

int32_t hk_last_error_code(const hk_runtime *rt);
const uint16_t *hk_last_error_utf16(const hk_runtime *rt, size_t *len_out);
const char *hk_last_error_utf8(const hk_runtime *rt, size_t *len_out);
void hk_clear_error(hk_runtime *rt);

/* --- Source / TypeScript / HBC Bytecode / SHUnit evaluation -------------- */
int32_t hk_compile_to_hbc(
    hk_runtime *rt,
    const uint8_t *src_utf8,
    size_t src_len,
    const char *source_url,
    uint32_t flags,
    uint8_t **hbc_out,
    size_t *hbc_len_out);
void hk_free_hbc(uint8_t *hbc);

int32_t hk_eval_utf8(
    hk_runtime *rt,
    const uint8_t *src_utf8,
    size_t src_len,
    const char *source_url,
    uint32_t flags,
    hk_value **out_opt);

int32_t hk_eval_hbc(
    hk_runtime *rt,
    const uint8_t *hbc_data,
    size_t hbc_len,
    hk_buffer_free_fn free_cb,
    void *free_hint,
    const char *source_url,
    int32_t persistent,
    hk_value **out_opt);

int32_t hk_eval_sh_unit(
    hk_runtime *rt,
    hk_sh_unit_creator_fn creator,
    hk_value **out_opt);

/* --- Node-API (N-API v10) Native Addons & Application Modules ------------ */
int32_t hk_load_napi_module(
    hk_runtime *rt,
    hk_napi_init_fn init_fn,
    hk_value **out);

int32_t hk_register_napi_module(
    hk_runtime *rt,
    const uint16_t *name_utf16,
    size_t name_len,
    hk_napi_init_fn init_fn);

int32_t hk_install_napi_require(
    hk_runtime *rt,
    const uint16_t *global_fn_utf16,
    size_t fn_len);

int32_t hk_dlopen_napi_addon(
    hk_runtime *rt,
    const char *library_path,
    hk_value **out);

/* --- Values & worker-safe root retirement -------------------------------- */
int32_t hk_value_undefined(hk_runtime *rt, hk_value **out);
int32_t hk_value_null(hk_runtime *rt, hk_value **out);
int32_t hk_value_from_bool(hk_runtime *rt, int32_t b, hk_value **out);
int32_t hk_value_from_f64(hk_runtime *rt, double n, hk_value **out);
int32_t hk_value_from_i32(hk_runtime *rt, int32_t n, hk_value **out);
int32_t hk_value_from_i64(hk_runtime *rt, int64_t n, hk_value **out);
int32_t hk_value_from_utf16(
    hk_runtime *rt,
    const uint16_t *chars,
    size_t len,
    hk_value **out);
int32_t hk_value_from_utf8(
    hk_runtime *rt,
    const char *chars,
    size_t len,
    hk_value **out);
int32_t hk_value_from_bytes(
    hk_runtime *rt,
    const uint8_t *data,
    size_t len,
    hk_value **out);
int32_t hk_value_from_external_bytes(
    hk_runtime *rt,
    uint8_t *data,
    size_t len,
    hk_buffer_free_fn free_cb,
    void *free_hint,
    hk_value **out);

int32_t hk_value_clone(hk_runtime *rt, const hk_value *val, hk_value **out);
/* Explicit deterministic invalidation on owner thread (invalidates aliases). */
int32_t hk_value_release(hk_runtime *rt, hk_value *val);
/* Thread-safe finalizer hook for MoonBit Perceus RC drop (no VM work off-thread). */
void hk_value_retire(hk_value *val);
int32_t hk_value_is_valid(const hk_value *val);
size_t hk_live_value_count(const hk_runtime *rt);

int32_t hk_value_typeof(hk_runtime *rt, const hk_value *val, int32_t *type_out);
int32_t hk_value_is_array(hk_runtime *rt, const hk_value *val, int32_t *out);
int32_t hk_value_is_bytes_view(hk_runtime *rt, const hk_value *val, int32_t *out);

int32_t hk_value_to_bool(hk_runtime *rt, const hk_value *val, int32_t *out);
int32_t hk_value_to_f64(hk_runtime *rt, const hk_value *val, double *out);
int32_t hk_value_to_i32(hk_runtime *rt, const hk_value *val, int32_t *out);
int32_t hk_value_to_i64(hk_runtime *rt, const hk_value *val, int64_t *out);
int32_t hk_value_utf16_len(hk_runtime *rt, const hk_value *val, size_t *len_out);
int32_t hk_value_copy_utf16(
    hk_runtime *rt,
    const hk_value *val,
    uint16_t *dst,
    size_t dst_units,
    size_t *copied_out);
int32_t hk_value_bytes_view(
    hk_runtime *rt,
    const hk_value *val,
    const uint8_t **ptr_out,
    size_t *len_out);

/* --- Objects, Arrays, JSON & Calls --------------------------------------- */
int32_t hk_global(hk_runtime *rt, hk_value **out);
int32_t hk_new_object(hk_runtime *rt, hk_value **out);
int32_t hk_new_array(hk_runtime *rt, size_t len, hk_value **out);

int32_t hk_get_prop_utf16(
    hk_runtime *rt,
    const hk_value *obj,
    const uint16_t *key,
    size_t key_len,
    hk_value **out);
int32_t hk_set_prop_utf16(
    hk_runtime *rt,
    const hk_value *obj,
    const uint16_t *key,
    size_t key_len,
    const hk_value *val);
int32_t hk_has_prop_utf16(
    hk_runtime *rt,
    const hk_value *obj,
    const uint16_t *key,
    size_t key_len,
    int32_t *out);
int32_t hk_delete_prop_utf16(
    hk_runtime *rt,
    const hk_value *obj,
    const uint16_t *key,
    size_t key_len,
    int32_t *out);

int32_t hk_array_length(hk_runtime *rt, const hk_value *arr, uint32_t *len_out);
int32_t hk_get_elem(
    hk_runtime *rt,
    const hk_value *arr,
    uint32_t index,
    hk_value **out);
int32_t hk_set_elem(
    hk_runtime *rt,
    const hk_value *arr,
    uint32_t index,
    const hk_value *val);

int32_t hk_call(
    hk_runtime *rt,
    const hk_value *fn,
    const hk_value *this_opt,
    hk_value *const *argv,
    size_t argc,
    hk_value **out);
int32_t hk_call_global_utf16(
    hk_runtime *rt,
    const uint16_t *name,
    size_t name_len,
    hk_value *const *argv,
    size_t argc,
    hk_value **out);

/* Zero-box Host -> JS (int32, int32) -> int32 call (Holt `invoke_integer2`). */
int32_t hk_call_i32_2(
    hk_runtime *rt,
    const hk_value *fn,
    int32_t a,
    int32_t b,
    int32_t *out);

int32_t hk_value_from_f64_array(
    hk_runtime *rt,
    const double *vals,
    size_t count,
    hk_value **out);

int32_t hk_json_stringify(hk_runtime *rt, const hk_value *val, hk_value **out_str);
int32_t hk_json_parse(
    hk_runtime *rt,
    const uint16_t *json_utf16,
    size_t len,
    hk_value **out_val);

/* --- Host Callbacks & Holt Fast-Path Bridges ----------------------------- */

/* General host callback: returns HK_OK (having called hk_call_return_*) or
 * HK_ERR_JS_EXCEPTION (having called hk_call_throw_utf16). */
typedef int32_t (*hk_host_fn)(
    void *user_data,
    hk_call_context *ctx,
    size_t argc);

/* Ordinal namespace callback (Holt `@engine.Runtime::install`):
 * dispatches `(slot, ordinal)` in O(1) without per-call op-name decoding. */
typedef int32_t (*hk_namespace_fn)(
    void *user_data,
    int32_t slot,
    int32_t ordinal,
    hk_call_context *ctx,
    size_t argc);

/* Zero-allocation scalar integer lane (Holt `@engine.IntegerCalls`):
 * `(slot, ordinal, a0, a1, a2, a3) -> int32_t`. */
typedef int32_t (*hk_integer_fn)(
    void *user_data,
    int32_t slot,
    int32_t ordinal,
    int32_t a0,
    int32_t a1,
    int32_t a2,
    int32_t a3);

int32_t hk_create_function_utf16(
    hk_runtime *rt,
    const uint16_t *name,
    size_t name_len,
    hk_host_fn fn,
    void *user_data,
    hk_finalizer_fn finalize_user_data,
    hk_value **out_fn);

/* `ops_nul_packed` holds `op_count` NUL-separated UTF-8 method names.
 * If `target_opt` is NULL, installs `globalThis.<ns>`. */
int32_t hk_install_namespace(
    hk_runtime *rt,
    const hk_value *target_opt,
    const uint16_t *ns_utf16,
    size_t ns_len,
    const char *ops_nul_packed,
    size_t ops_bytes_len,
    int32_t op_count,
    int32_t slot,
    hk_namespace_fn fn,
    void *user_data,
    hk_finalizer_fn finalize_user_data);

int32_t hk_install_integers(
    hk_runtime *rt,
    const uint16_t *ns_utf16,
    size_t ns_len,
    const char *ops_nul_packed,
    size_t ops_bytes_len,
    int32_t op_count,
    int32_t slot,
    hk_integer_fn fn,
    void *user_data,
    hk_finalizer_fn finalize_user_data);

/* Zero-box stack argument inspection & return setters inside a host callback */
hk_runtime *hk_call_runtime(hk_call_context *ctx);
size_t hk_call_argc(const hk_call_context *ctx);
int32_t hk_call_arg_typeof(hk_call_context *ctx, size_t index, int32_t *type_out);
int32_t hk_call_arg_is_bytes_view(hk_call_context *ctx, size_t index, int32_t *out);
int32_t hk_call_arg_bool(hk_call_context *ctx, size_t index, int32_t *out);
int32_t hk_call_arg_f64(hk_call_context *ctx, size_t index, double *out);
int32_t hk_call_arg_i32(hk_call_context *ctx, size_t index, int32_t *out);
int32_t hk_call_arg_utf16_len(hk_call_context *ctx, size_t index, size_t *len_out);
int32_t hk_call_arg_copy_utf16(
    hk_call_context *ctx,
    size_t index,
    uint16_t *dst,
    size_t dst_units,
    size_t *copied_out);
int32_t hk_call_arg_bytes_view(
    hk_call_context *ctx,
    size_t index,
    const uint8_t **ptr_out,
    size_t *len_out);
int32_t hk_call_arg_byte_length(
    hk_call_context *ctx,
    size_t index,
    size_t *len_out);
int32_t hk_call_arg_is_holt_admitted(
    hk_call_context *ctx,
    size_t index,
    int32_t *out);
int32_t hk_call_arg_copy_into_bytes(
    hk_call_context *ctx,
    size_t index,
    const uint8_t *src,
    size_t len);
int32_t hk_call_arg_value(hk_call_context *ctx, size_t index, hk_value **out);
int32_t hk_call_this_value(hk_call_context *ctx, hk_value **out);

void hk_call_return_undefined(hk_call_context *ctx);
void hk_call_return_null(hk_call_context *ctx);
void hk_call_return_bool(hk_call_context *ctx, int32_t b);
void hk_call_return_f64(hk_call_context *ctx, double n);
void hk_call_return_i32(hk_call_context *ctx, int32_t n);
int32_t hk_call_return_utf16(
    hk_call_context *ctx,
    const uint16_t *chars,
    size_t len);
int32_t hk_call_return_bytes(
    hk_call_context *ctx,
    const uint8_t *data,
    size_t len);
int32_t hk_call_return_external_bytes(
    hk_call_context *ctx,
    uint8_t *data,
    size_t len,
    hk_buffer_free_fn free_cb,
    void *free_hint);
int32_t hk_call_return_value(hk_call_context *ctx, const hk_value *val);
int32_t hk_call_return_f64_array(
    hk_call_context *ctx,
    const double *vals,
    size_t count);
void hk_call_throw_utf16(
    hk_call_context *ctx,
    const uint16_t *msg,
    size_t msg_len);

#ifdef __cplusplus
}
#endif

#endif /* HERMES_KIT_ABI_H */
