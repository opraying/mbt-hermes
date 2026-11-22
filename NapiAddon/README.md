# `opraying/hermes/NapiAddon`

Complete, zero-copy **Node-API (`N-API v10`) Producer SDK** for authoring runtime-loadable `.node` (`.dylib` / `.so` / `.dll`) or statically-registered native plugins **in pure MoonBit** (paired with `opraying/objc2`, `opraying/jni`, `opraying/win32`, or `opraying/linux`).

## Why `NapiAddon` Exists

- **Zero Hermes VM link dependency**: Unlike `HermesRuntime` (which links `libhermes-kit.a` into the Host Runner), `NapiAddon` compiles pure C11 (`addon_stub.c`) against `node_api.h` and resolves `napi_*` symbols from the host process (`-Wl,-undefined,dynamic_lookup` on macOS, `--export-dynamic` `.dynsym` on Linux/Android, or in-process static link on iOS/visionOS/watchOS).
- **ABI Firewall + Plugin-Internal Scoped GIL**: Prebuilt Host Runner binaries and user-compiled MoonBit `.node` plugins never share MoonBit internal heap/RC state across `dlopen`. Inside each `.node` dylib, `addon_stub.c` enforces a dedicated Scoped MoonBit GIL so Perceus RC mutations across JS callbacks, `spawn_async` completion hooks, `ThreadsafeFunction` dispatchers, and finalizers are 100% data-race-free while background `execute` tasks run completely lock-free in parallel.
- **Hot-Reload Safe (`Exports::on_cleanup`)**: `Exports::on_cleanup(hook)` binds `napi_add_env_cleanup_hook` so per-VM native handles, watchers, or `ThreadsafeFunction`s inside a `.node` plugin are deterministically cleaned up in LIFO order whenever the host closes or hot-reloads a `Runtime` / `Session`.

## Capabilities

- **Core Handles & Scopes**: `Env`, `JsValue`, `NapiValType`, `Env::with_handle_scope`, `NapiError` (`throw_error`, `throw_type_error`, `throw_range_error`), `global`, `undefined`, `null`, `typeof_val`, `strict_equals`, `instanceof`.
- **Scalars, UTF-16LE Strings & Containers**: `bool`, `int`, `int64`, `double`, `BigInt` (`int64` / `uint64` lossless check), `Date` (`ms`), UTF-16LE zero-transcode `String` (512-unit stack fast path), Objects (`get_prop`, `set_prop`, `has_prop`, `has_own_prop`, `delete_prop`, `keys`, `get_element`, `set_element`), Arrays, and Functions (`new_function`, `call`, `new_instance`).
- **Zero-Copy Buffers**: `alloc_arraybuffer`, `alloc_uint8array`, `external_arraybuffer`, `external_uint8array` (Perceus-pinned `Bytes` with automatic GC finalizer), `bytes_raw_view` (`(ptr, len)` without copying), `write_into_bytes`, `copy_bytes`, `CallInfo::write_into_arg_bytes`, and `CallInfo::ret_external_bytes`.
- **Persistent References & Type-Safe Native Wrapping**: `JsRef` (`create_ref`, `get`, `ref_up`, `unref`, `release`) and UUID-tagged `WrapKey[T]` (`wrap`, `unwrap`, `try_unwrap`, `remove_wrap` via `napi_type_tag` + `napi_check_object_type_tag`).
- **Promises, Background Pool & Multi-Thread Callbacks**: `Deferred` (`create_promise`, `resolve`, `reject`), `Env::spawn_async(execute~, complete~)` (`napi_async_work`), and `ThreadsafeFunction[T]` (`create`, `call_nonblocking`, `call_blocking`, `ref_loop`, `unref_loop`, `release` via `napi_threadsafe_function`).
