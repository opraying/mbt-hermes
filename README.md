# opraying/hermes

Native MoonBit bindings to the **Hermes** JavaScript / TypeScript / HBC / Static-Hermes engine (`static_h` + Node-API v10).

## Highlights

- **Zero C++ in consumer builds**: Consumers compile pure C11 (`HermesRuntime/runtime.c`) and link against prebuilt static `hermes-kit` slices (`libhermes-kit.a` / `hermes-kit.lib` + `libhermesNapi.a` / `hermesNapi.lib`) automatically via `scripts/prebuild.mjs` (`--moonbit-unstable-prebuild`, honoring unified `MBT_TARGET` with 100% silent no-op on `js`/`wasm`). No `cmake`, `ninja`, `archive.py`, or `moon` compiler wrappers required in downstream apps.
- **Native UTF-16LE zero-transcode strings & zero-copy `BytesView` / `Float32Array` transfers**: Both MoonBit `String` and Hermes/N-API strings use UTF-16LE, while multi-section `.jsbundle` containers and binary/audio host lanes pass `BytesView` and `FixedArray[Byte]`/`FixedArray[Float]` buffers directly via `Bytecode::from_bytes_view`, `Runtime::eval_bytecode_view`, `Runtime::eval_utf8_bytes`, `Value::{bytes_raw_view, write_into_bytes, read_bytes_into, read_f32_into, write_f32_into}`, and `CallContext::{arg_bytes_raw_view, write_into_arg_bytes, read_arg_bytes_into, read_arg_f32_into, write_f32_into_arg}` with zero intermediate `Bytes` copies or UTF-16 transcoding.
- **Perceus RC + Worker-Safe Retirement + Scoped GIL**: `Runtime`, `Value`, and `Bytecode` are managed via `moonbit_make_external_object`. Dropping a `Value` off-thread enqueues lock-safe retirement without touching the Hermes VM off-thread.
- **4 Execution Modes**:
  1. Direct **JavaScript & TypeScript** source evaluation (`typescript=true` strips TS types natively in Hermes).
  2. In-process `.hbc` **Hermes Bytecode** compilation (`Runtime::compile_bytecode`) + multi-runtime zero-copy reuse.
  3. Read-only **`mmap` / `MapViewOfFile` `.hbc` execution** (`Runtime::eval_bytecode_file_mmap`, `eval_bytecode_file_slice_mmap`, `eval_bytecode_fd_mmap`) for mobile/desktop instant startup.
  4. **Static Hermes AOT (`shermes -emit-c` `SHUnit`)** (`MBT_HERMES_EXPORT_SH_UNIT(name)` + `Runtime::eval_sh_unit(name)` / `GuestPayload::StaticUnitName(name~)` or `Runtime::eval_sh_unit_ptr`) for zero-`bridge.c` native C speed on JIT-less platforms (`iOS`, `visionOS`, `watchOS`).
- **High-Throughput Host Lanes & `HostSession` Coordinator**: First-class `(slot, ordinal)` namespace dispatch (`Runtime::install_namespace`), zero-allocation scalar integer lanes (`Runtime::install_integers` + Host->JS `Value::call_int2`), `OutputArgs` live output-buffer views, `OwnedBuffers` zero-copy foreign pointers, transactional capability rows (`Setup` -> `Live` / `Revoked`), retryable teardown (`Session::set_before_close` + `Session::try_close`), and generic guest global invocation (`has_function`, `call_json`).
- **Standard Node-API (`N-API v10`) Runtime Plugin Boundary + Full `NapiAddon` SDK (`NapiAddon` + `HostSession`)**:
  - **Complete Pure-MoonBit `.node` Producer SDK (`opraying/hermes/NapiAddon`)**: Author runtime-loadable `.node` (`.dylib` / `.so` / `.dll`) or static plugins in **100% pure MoonBit** (`opraying/{objc2,jni,win32,linux}`) with symbol-isolated MoonBit runtimes (`napi_register_module_v1`), zero-copy buffers (`alloc_uint8array`, `external_uint8array`, `bytes_raw_view`, `write_into_bytes`), UUID-tagged `WrapKey[T]`, `Deferred` Promises, background `Env::spawn_async` (`napi_async_work`), multi-thread `ThreadsafeFunction[T]`, `Exports::on_cleanup`, and plugin-internal Scoped GIL.
  - **Open Ecosystem & Async `napi-rs` Support**: Full background worker pool (`napi_create_async_work`, `napi_threadsafe_function`, `ISetEventLoopControl` + `Runtime::drain_platform_tasks` / `Session::tick`) loads **Rust (`napi-rs`)**, C/C++, or Swift `node_api.h` modules dynamically via `Session::register_napi_addon` or statically via `Session::register_napi_module` behind `requireNativeModule(name)`.
- **Multithreaded `Worker` & Zero-Polyfill Native Platform Globals**: Built-in C++ multithreaded `globalThis.Worker` (script or `.hbc` + zero-copy `ArrayBuffer` transfer), `structuredClone` + cross-Runtime `SerializedValue` (`Runtime::{serialize, deserialize}`), OS CSPRNG `crypto.{getRandomValues, randomUUID}`, `performance.{now, timeOrigin}`, `TextEncoder` / `TextDecoder`, `setTimeout` / `setInterval` / `setImmediate` (`Runtime::clear_timers`), and `console.*` (`Runtime::set_console_hook`) — installed natively as `configurable + writable` globals with zero JS polyfill overhead.
- **Transactional Engine Reload & Pure-JS/TS Dev HMR**: Candidate-first `Session::{reload, request_reload, reload_with_cdp}` (preserves live VM on error, fences generation tasks, resets timers) plus 1:1 line-preserving `Runtime::{compile_module_function, compile_module_function_utf8}` (`(module, exports, require, hot)` factory with native C++ TS stripping).
- **Folly-Free Chrome DevTools Protocol (`CdpSession`), `.hbc.map` Symbolication (`SourceMap`) & Profiling**: In-memory RFC-8259 JSON `CDPAgent` (`Runtime`, `Debugger`, `Profiler`, `HeapProfiler` domains + `InspectorConsole` `Runtime.consoleAPICalled` + non-blocking WebSocket outbound polling via `CdpSession::new_buffered` / `Session::attach_cdp` + lossless `CdpState` hot-reload breakpoint persistence across all 7 Tier-1 `-dbg` slices), pure-MoonBit SourceMap v3 / `.hbc.map` VLQ stack symbolicator (`SourceMap::{parse_utf8, lookup_hbc_offset, symbolicate_stack, symbolicate_error}`), statistical CPU `SamplingProfiler` (`.cpuprofile` JSON even in Release/JIT builds), and `HeapInfo` / `.heapsnapshot` telemetry.
- **Zero-Compiler Two-Tier Runner & `HERMES_LEAN=1` (~2.15 MB) Production Shells**: Page-aligned subrange `mmap` (`eval_bytecode_file_slice_mmap`), Android APK STORED FD `mmap` (`eval_bytecode_fd_mmap`), foreign buffer `.hbc` (`eval_bytecode_foreign_ptr`), `.hbc` header/epilogue/warmup introspection (`Bytecode::{is_bytecode, sanity_check, prefetch, epilogue}`), 16KB-aligned single-file executable trailers (`TrailerBundle`, default `MBTHBC01` or custom 8-byte `magic`), and compiler-free **`<slice>-lean`** static slices (`HERMES_LEAN=1`, linking `hermesvmlean_a` with Baseline JIT + `SHUnit` + `Worker` + full N-API v10 while shedding ~1.85 MB of JS/TS parser/compiler/optimizer code in shipped binaries).

## Platform Matrix

| Platform Slice | Baseline JIT (`HERMESVM_ALLOW_JIT`) | Static Hermes AOT (`SHUnit`) | Notes |
| --- | --- | --- | --- |
| `macos-arm64`, `macos-x86_64` | Enabled (`arm64` / `x86_64` SysV) | Supported | Default macOS floor `14.0` |
| `maccatalyst` | Disabled (iOS macabi W^X policy) | Supported (`shermes -emit-c`) | Mac Catalyst `17.0+` |
| `ios`, `ios-sim` | Disabled (W^X App Store policy) | Supported (`shermes -emit-c`) | iOS `17.0+` |
| `visionos`, `visionos-sim` | Disabled (W^X policy) | Supported (`shermes -emit-c`) | `xros` / `xrsimulator` `1.0+` |
| `watchos`, `watchos-arm64_32`, `watchos-sim` | Disabled (W^X policy) | Supported (`shermes -emit-c`) | `arm64_32` sets `BOOST_CONTEXT=0` + `HEAP_HV_PREFER32` |
| `android-arm64-v8a`, `android-x86_64` | Enabled (`arm64` / `x86-jit`) | Supported | Built with `HERMES_IS_ANDROID=OFF` + `HERMES_UNICODE_LITE=ON` (zero `fbjni` / `ICU`) |
| `linux-x86_64`, `linux-arm64` | Enabled (`x86-jit` / `arm64`) | Supported | Portable `GLIBC_2.28` static kit (`HERMES_UNICODE_LITE=ON`, zero `ICU`) |
| `windows-x86_64` | Interpreter + `SHUnit` (Win64 ABI) | Supported (`shermes.exe -emit-c`) | MSVC `/MT` + `/std:c11` `/utf-8` static COFF (`Release`, `-lean`, & `-dbg` `CDPAgent`, zero VC++ DLL redistrib) |

## Quick Start

Add `opraying/hermes` to your `moon.work` / `moon.mod`, import `opraying/hermes/HermesRuntime` in `moon.pkg`, and run standard `moon` commands:

```moonbit
fn main {
  let rt = @HermesRuntime.Runtime::new() catch { err => abort("\{err}") }
  let res = rt.eval(
    "function add(a: number, b: number): number { return a + b; } add(20, 22);",
    typescript=true,
  ) catch { err => abort("\{err}") }
  println(res.to_int() catch { err => abort("\{err}") })
  rt.close()
}
```

```bash
./scripts/hermes-build.sh kit --target macos-arm64   # once per machine/slice if not already in deps/hermes-kit/
./scripts/hermes-build.sh test
./scripts/hermes-build.sh run examples/mvp_smoke
./scripts/hermes-build.sh run examples/shermes_aot
./examples/swift_app_module/build-addon.sh && ./scripts/hermes-build.sh run examples/swift_app_module
```

## Documentation

- [`AGENTS.md`](AGENTS.md) — Architecture invariants, FFI/GIL/ODR rules, and forced recipes.
- [`BUILD.md`](BUILD.md) — Building static `hermes-kit` slices, testing, and packaging consumer SDKs.
- [`HermesRuntime/README.md`](HermesRuntime/README.md) — Public MoonBit VM, zero-copy `.hbc` / trailer, DevTools `CdpSession`, profiler, & Node-API host overview.
- [`HostSession/README.md`](HostSession/README.md) — Two-tier `GuestPayload`, capability rows, N-API plugin registry, and `Session::tick()` turn coordinator.
- [`NapiAddon/README.md`](NapiAddon/README.md) — Pure-MoonBit Node-API v10 `.node` plugin producer SDK (zero Hermes link dependency).
- [`kit/TRANSLATOR.md`](kit/TRANSLATOR.md) — Pure-C99 ABI (`hermes_kit_abi.h`) & C++/N-API bridge contract.

## License

Apache-2.0 (`LICENSE`). Hermes upstream (`tmikov/hermes`) is licensed under MIT.
