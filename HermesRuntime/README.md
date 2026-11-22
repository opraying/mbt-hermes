# `opraying/hermes/HermesRuntime`

Core MoonBit package providing safe, high-throughput native bindings to Hermes (`static_h` + Node-API v10).

## Key Types & Capabilities

- `Config` (`Config::default()`, `Config::watchos()`) — Heap sizes, baseline JIT toggle/threshold, ES6 block scoping, async generators, and microtask queue configuration.
- `Runtime` — Isolated single-owner-thread Hermes VM + Node-API v10 environment:
  - Execution: `new`, `eval` (`typescript=true` native TS stripping), `compile_bytecode`, `eval_bytecode`, `eval_bytecode_file_mmap`, `eval_sh_unit_ptr`, `drain_microtasks`, `collect_garbage`, `set_time_limit_ms`, `clear_time_limit`, `trigger_timeout`.
  - Lifecycle: `close` (reentrant-safe: defers VM destruction until outermost active call unwinds), `set_close_hook`, `is_closed`.
  - Holt Fast Lanes: `install_namespace`, `install_integers`, `new_function`, `call_global`.
  - Node-API (`N-API v10`) Application Modules: `raw_napi_env`, `load_napi_module_ptr`, `register_napi_module`, `install_napi_require` (`requireNativeModule`), `load_napi_addon` (`.node` / `.dylib` / `.so`).
- `Bytecode` — Reference-counted `.hbc` buffer (`from_bytes`, `to_bytes`, `byte_length`, `save_to_file`) shareable zero-copy across multiple `Runtime` instances.
- `Value` & `ValueType` — Persistent GC-rooted JS handle with worker-safe retirement on Perceus RC drop, deterministic owner-thread invalidation via `Value::release()`, Host->JS integer fast lane (`Value::call_int2`, `Value::call_int2_or`), zero-JSON `Value::from_number_array`, and zero-copy foreign C/OS buffers (`Value::from_foreign_ptr`, `Value::from_external_bytes`).
- `CallContext` — Stack-scoped callback argument reader & return setter (`arg_int`, `arg_double`, `arg_bool`, `arg_string`, `arg_bytes`, `arg_byte_length`, `write_output_bytes`, `copy_into_arg_bytes`, `arg_is_holt_admitted`, `arg_value`, `ret_*`, `ret_number_array`, `ret_external_bytes`).
- `HermesError` — Structured `suberror` (`JsException`, `OwnerThreadViolation`, `Closed`, `InvalidBytecode`, `TypeError`, `InvalidArgument`, `OutOfMemory`).
