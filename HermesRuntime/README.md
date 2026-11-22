# `opraying/hermes/HermesRuntime`

Core MoonBit package providing safe, high-throughput native bindings to Hermes (`static_h` + Node-API v10).

## Key Types & Capabilities

- `Config` (`Config::default()`, `Config::watchos()`) — Heap sizes, baseline JIT toggle/threshold, ES6 block scoping, async generators, and microtask queue configuration.
- `Runtime` — Isolated single-owner-thread Hermes VM + Node-API v10 environment:
  - Execution: `new`, `eval` (`typescript=true` native TS stripping), `eval_utf8_bytes` (zero-copy `BytesView` UTF-8 JS/TS evaluation), `compile_bytecode`, `eval_bytecode`, `eval_bytecode_view` (zero-copy `BytesView` `.hbc`), `eval_bytecode_file_mmap`, `eval_bytecode_file_slice_mmap`, `eval_bytecode_fd_mmap`, `eval_bytecode_foreign_ptr`, `eval_trailer`, `eval_sh_unit_ptr`, `drain_microtasks`, `collect_garbage`, `watch_time_limit`, `unwatch_time_limit`, `trigger_async_timeout`.
  - Lifecycle: `close` (reentrant-safe: defers VM destruction until outermost active call unwinds), `set_close_hook`, `is_closed`.
  - Holt Fast Lanes: `install_namespace`, `install_integers`, `new_function`, `call_global`.
  - Node-API (`N-API v10`) Application Modules: `raw_napi_env`, `load_napi_module_ptr`, `register_napi_module`, `install_napi_require` (`requireNativeModule`), `load_napi_addon` (`.node` / `.dylib` / `.so` / `.dll`).
- `Bytecode` & `TrailerBundle` — Reference-counted `.hbc` buffer (`from_bytes`, `from_bytes_view` zero-copy Perceus-pinned slice, `to_bytes`, `byte_length`, `save_to_file`) and 16KB-aligned `HOLTHBC1` single-file trailer (`TRAILER_HBC_ALIGNMENT = 16384L`, `inspect_file`, `inspect_file_at`, `inspect_self`, `read_manifest`, `pack_file`).
- `Value` & `ValueType` — Persistent GC-rooted JS handle with worker-safe retirement on Perceus RC drop, deterministic owner-thread invalidation via `Value::release()`, Host->JS integer fast lane (`Value::call_int2`, `Value::call_int2_or`), zero-JSON `Value::from_number_array`, and zero-copy foreign C/OS buffers (`Value::from_foreign_ptr`, `Value::from_external_bytes`).
- `CallContext` — Stack-scoped callback argument reader & return setter (`arg_int`, `arg_double`, `arg_bool`, `arg_string`, `arg_bytes`, `arg_byte_length`, `write_output_bytes`, `copy_into_arg_bytes`, `arg_is_holt_admitted`, `arg_value`, `ret_*`, `ret_number_array`, `ret_external_bytes`).
- `HermesError` — Structured `suberror` (`JsException`, `OwnerThreadViolation`, `Closed`, `InvalidBytecode`, `TypeError`, `InvalidArgument`, `OutOfMemory`).
