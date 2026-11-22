# `opraying/hermes/HermesRuntime`

Core MoonBit package providing safe, high-throughput native bindings to Hermes.

## Key Types

- `Config` (`Config::default()`, `Config::watchos()`) — Heap sizes, baseline JIT toggle/threshold, ES6 block scoping, async generators, and microtask queue configuration.
- `Runtime` — Isolated single-owner-thread Hermes VM + Node-API v10 environment (`new`, `eval`, `compile_bytecode`, `eval_bytecode`, `eval_bytecode_file_mmap`, `eval_sh_unit_ptr`, `drain_microtasks`, `collect_garbage`, `new_function`, `install_namespace`, `install_integers`, `close`).
- `Bytecode` — Reference-counted `.hbc` buffer (`from_bytes`, `to_bytes`, `byte_length`, `save_to_file`) shareable zero-copy across multiple `Runtime` instances.
- `Value` & `ValueType` — Persistent GC-rooted JS handle with worker-safe retirement on Perceus RC drop and deterministic owner-thread invalidation via `Value::release()`.
- `CallContext` — Stack-scoped callback argument reader & return setter (`arg_int`, `arg_double`, `arg_bool`, `arg_string`, `arg_bytes`, `copy_into_arg_bytes`, `arg_value`, `ret_*`, `ret_external_bytes`).
- `HermesError` — Structured `suberror` (`JsException`, `OwnerThreadViolation`, `Closed`, `InvalidBytecode`, `TypeError`, `InvalidArgument`, `OutOfMemory`).
