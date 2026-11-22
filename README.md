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
- **Holt High-Throughput Lanes**: First-class `(slot, ordinal)` namespace dispatch (`Runtime::install_namespace`), zero-allocation scalar integer lane (`Runtime::install_integers`), `TypedArray`/`DataView` `byteOffset`-exact slices, and zero-copy external `ArrayBuffer`s (`Value::from_external_bytes`).

## Platform Matrix

| Platform Slice | Baseline JIT (`HERMESVM_ALLOW_JIT`) | Static Hermes AOT (`SHUnit`) | Notes |
| --- | --- | --- | --- |
| `macos-arm64`, `macos-x86_64`, `maccatalyst` | Enabled (`arm64` / `x86_64` SysV) | Supported | Default macOS floor `14.0` |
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
```

## Documentation

- [`AGENTS.md`](AGENTS.md) — Architecture invariants, FFI/GIL/ODR rules, and forced recipes.
- [`BUILD.md`](BUILD.md) — Building static `hermes-kit` slices, testing, and packaging consumer SDKs.
- [`HermesRuntime/README.md`](HermesRuntime/README.md) — Public MoonBit API overview.
- [`kit/TRANSLATOR.md`](kit/TRANSLATOR.md) — Pure-C99 ABI (`hermes_kit_abi.h`) & C++/N-API bridge contract.

## License

Apache-2.0 (`LICENSE`). Hermes upstream (`tmikov/hermes`) is licensed under MIT.
