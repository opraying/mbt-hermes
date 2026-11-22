# opraying/hermes

Native MoonBit bindings to the **Hermes** JavaScript / TypeScript / HBC / Static-Hermes engine (`static_h` + Node-API v10).

## Highlights

- **Zero C++ in consumer builds**: Consumers compile pure C11 (`HermesRuntime/runtime.c`) and link against prebuilt static `hermes-kit` slices (`libhermes-kit.a` + `libhermesNapi.a`) automatically via `scripts/prebuild.py` (`--moonbit-unstable-prebuild`). No `cmake`, `ninja`, `archive.py`, or `moon` compiler wrappers required in downstream apps.
- **Native UTF-16LE zero-transcode strings**: Both MoonBit `String` and Hermes/N-API strings use UTF-16LE, avoiding `UTF-16 <-> UTF-8` transcoding across the FFI boundary.
- **Perceus RC + Worker-Safe Retirement + Scoped GIL**: `Runtime`, `Value`, and `Bytecode` are managed via `moonbit_make_external_object`. Dropping a `Value` off-thread enqueues lock-safe retirement without touching the Hermes VM off-thread.
- **4 Execution Modes**:
  1. Direct **JavaScript & TypeScript** source evaluation (`typescript=true` strips TS types natively in Hermes).
  2. In-process `.hbc` **Hermes Bytecode** compilation (`Runtime::compile_bytecode`) + multi-runtime zero-copy reuse.
  3. Read-only **`mmap` `.hbc` execution** (`Runtime::eval_bytecode_file_mmap`) for mobile instant startup.
  4. **Static Hermes AOT (`shermes -emit-c` `SHUnit`)** (`Runtime::eval_sh_unit_ptr`) for native C speed on JIT-less platforms (`iOS`, `visionOS`, `watchOS`).
- **Holt High-Throughput Lanes & `HostSession` Coordinator**: First-class `(slot, ordinal)` namespace dispatch (`Runtime::install_namespace`), zero-allocation scalar integer lanes (`Runtime::install_integers` + Host->JS `Value::call_int2`), `OutputArgs` live output-buffer views, `OwnedBuffers` zero-copy foreign pointers, transactional capability rows (`Setup` -> `Live` / `Revoked`), and deferred reentrant `close()`.
- **Standard Node-API (`N-API v10`) Runtime Plugin Boundary (`NapiAddon` + `HostSession`)**:
  - **First-party & MoonBit `.node` Plugins**: Author runtime-loadable `.node` (`.dylib` / `.so` / `.dll`) plugins in **100% pure MoonBit** (`opraying/hermes/NapiAddon` + `opraying/{objc2,jni,win32,linux}`) with symbol-isolated MoonBit runtimes (`_napi_register_module_v1`), avoiding MoonBit cross-dylib ABI coupling.
  - **Open Ecosystem Escape Hatch**: Load third-party **Rust (`napi-rs`)**, C/C++, or Swift `node_api.h` modules dynamically via `Session::register_napi_addon` (`BootManifest` Tier 1 Runner) or statically via `Session::register_napi_module` (App Store Tier 2 on `iOS` / `visionOS` / `watchOS`) behind one unified JS `requireNativeModule(name)`.
- **Zero-Compiler Two-Tier Runner Support**: Page-aligned subrange `mmap` (`eval_bytecode_file_slice_mmap`), Android APK STORED FD `mmap` (`eval_bytecode_fd_mmap`), foreign buffer `.hbc` (`eval_bytecode_foreign_ptr`), and single-file executable `HOLTHBC1` trailers (`TrailerBundle` + `HostSession::GuestPayload`).

## Platform Matrix

| Platform Slice | Baseline JIT (`HERMESVM_ALLOW_JIT`) | Static Hermes AOT (`SHUnit`) | Notes |
| --- | --- | --- | --- |
| `macos-arm64`, `macos-x86_64` | Enabled (`arm64` / `x86_64` SysV) | Supported | Default macOS floor `14.0` |
| `maccatalyst` | Disabled (iOS macabi W^X policy) | Supported (`shermes -emit-c`) | Mac Catalyst `17.0+` |
| `ios`, `ios-sim` | Disabled (W^X App Store policy) | Supported (`shermes -emit-c`) | iOS `17.0+` |
| `visionos`, `visionos-sim` | Disabled (W^X policy) | Supported (`shermes -emit-c`) | `xros` / `xrsimulator` `1.0+` |
| `watchos`, `watchos-arm64_32`, `watchos-sim` | Disabled (W^X policy) | Supported (`shermes -emit-c`) | `arm64_32` sets `BOOST_CONTEXT=0` + `HEAP_HV_PREFER32` |
| `android-arm64-v8a`, `android-x86_64` | Enabled | Supported | Built with `HERMES_IS_ANDROID=OFF` (zero `fbjni` / Java dependency) |
| `linux-x86_64`, `linux-arm64` | Enabled | Supported | Portable `GLIBC_2.28` static kit (`HERMES_ENABLE_INTL=OFF` via `no-icu`) |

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
- [`HermesRuntime/README.md`](HermesRuntime/README.md) — Public MoonBit VM, zero-copy `.hbc` / `HOLTHBC1` trailer, & Node-API host overview.
- [`HostSession/README.md`](HostSession/README.md) — Two-tier `GuestPayload`, capability rows, N-API plugin registry, and `Session::tick()` turn coordinator.
- [`NapiAddon/README.md`](NapiAddon/README.md) — Pure-MoonBit Node-API v10 `.node` plugin producer SDK (zero Hermes link dependency).
- [`kit/TRANSLATOR.md`](kit/TRANSLATOR.md) — Pure-C99 ABI (`hermes_kit_abi.h`) & C++/N-API bridge contract.

## License

Apache-2.0 (`LICENSE`). Hermes upstream (`tmikov/hermes`) is licensed under MIT.
