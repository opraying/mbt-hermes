# Build & Kit Cookbook

How to cut static `hermes-kit` slices, run incremental checks/tests, and package `opraying/hermes` for downstream native & desktop/mobile host applications.

## Two distinct layers

| Layer | Command | When it runs | Cost |
| --- | --- | --- | --- |
| **Cut `hermes-kit` (C++17)** | `./scripts/hermes-build.sh kit --target <slice> [--debugger]` | Once per Hermes commit / new OS slice (cached in `deps/hermes-kit/<slice>/`) | ~2 min cold, ~2s incremental |
| **MoonBit check / test / run (C11)** | `./scripts/hermes-build.sh check` / `test` / `run` | Day-to-day MoonBit & consumer builds (zero C++ compilation) | ~0.2s–1.5s |

## Cutting Static `hermes-kit` Slices

```bash
# Host macOS arm64: Release (with TS/JS compiler + JIT), Lean (~2.15MB VM-only, JIT off unless --lean-with-jit), & Debugger (`-dbg` CDPAgent)
./scripts/hermes-build.sh kit --target macos-arm64
./scripts/hermes-build.sh kit --target macos-arm64 --lean
./scripts/hermes-build.sh kit --target macos-arm64 --debugger

# Apple mobile / spatial / wearable slices (JIT=0, Static Hermes SHUnit AOT ready)
./scripts/hermes-build.sh kit --target ios
./scripts/hermes-build.sh kit --target ios-sim
./scripts/hermes-build.sh kit --target visionos
./scripts/hermes-build.sh kit --target visionos-sim
./scripts/hermes-build.sh kit --target watchos
./scripts/hermes-build.sh kit --target watchos-arm64_32
./scripts/hermes-build.sh kit --target watchos-sim

# Android NDK (requires ANDROID_NDK_HOME; HERMES_IS_ANDROID=OFF => zero fbjni/Java dep!)
./scripts/hermes-build.sh kit --target android-arm64-v8a
./scripts/hermes-build.sh kit --target android-arm64-v8a --lean
./scripts/hermes-build.sh kit --target android-arm64-v8a --debugger
./scripts/hermes-build.sh kit --target android-x86_64

# Portable Linux (AlmaLinux 8 container, GLIBC_2.28 floor, ICU-free, PIC=ON, JIT=1; optional --lean / --debugger)
./scripts/build-portable-linux.sh x86_64
./scripts/build-portable-linux.sh x86_64 --lean
./scripts/build-portable-linux.sh x86_64 --debugger
./scripts/build-portable-linux.sh aarch64
./scripts/build-portable-linux.sh aarch64 --lean
./scripts/build-portable-linux.sh aarch64 --debugger

# Windows x64 MSVC /MT (remote Win11 host via WIN32_SSH_HOST, optional --lean / --debugger)
./scripts/win-build-kit.sh
./scripts/win-build-kit.sh --lean
./scripts/win-build-kit.sh --debugger
```

### Slice Flavor Selection (`Release` vs `HERMES_LEAN=1` vs `HERMES_DEBUGGER=1`)

| Mode / Env | Resolved Slice | Compiler (`eval` / TS) | Baseline JIT | `CDPAgent` / `.heapsnapshot` | Typical Stripped Shell Size |
| --- | --- | --- | --- | --- | --- |
| Default (`Release`) | `<slice>` | Included | Platform default | `Unsupported` (`SamplingProfiler` works!) | ~4.00 MB |
| **`HERMES_LEAN=1`** (or `--lean`) | `<slice>-lean` (auto-falls back to `<slice>` if unbuilt) | Excluded (`HermesError::Unsupported`) | **Off** unless the slice was cut with `--lean-with-jit` (`scripts/build-kit.py`); check the slice's `kit.json` `jit_mode` | `Unsupported` (`SamplingProfiler` works!) | **~2.15 MB** (`.hbc` / `SHUnit` production shells!) |
| **`HERMES_DEBUGGER=1`** (or `--debugger`) | `<slice>-dbg` (all 7 Tier-1 targets prebuilt) | Included | Interpreter | **Enabled** (`CdpSession` + `CdpState`) | ~4.42 MB |

## Forced recipes

| # | Situation | Command |
| --- | --- | --- |
| R1 | Inner loop (sync headers / AOT C stub for one package) | `./scripts/hermes-build.sh generate HermesRuntime --with-deps` then `./scripts/hermes-build.sh check` |
| R2 | Full sync across repo | `./scripts/hermes-build.sh generate -j 8` then `./scripts/hermes-build.sh check` |
| R3 | Type-check whole module (1 `moon` process, 0 warnings) | `./scripts/hermes-build.sh check` |
| R4 | Host unit tests (`HermesRuntime` + `HostSession`) | `./scripts/hermes-build.sh test` |
| R4b | Live Apple Simulator unit tests (`ios-sim`, `visionos-sim`, `watchos-sim`) | `./scripts/test-apple-sim.sh` |
| R5 | Tree & ABI header sync invariants | `./scripts/check-tree.sh` |
| R6 | PR / release gate (add `--consumer` for packed SDK verification) | `./scripts/ci.sh` |
| R7 | Consumer SDK tarball (`_release/hermes-<ver>.tar.gz`) | `./scripts/hermes-build.sh pack --check` |
| R14 | Ignore generate stamps | `./scripts/hermes-build.sh generate --force` |
| R15 | Refresh synced headers / AOT stubs without rebuilding C++ kit | `./scripts/hermes-build.sh generate` |

## Static Hermes AOT (`shermes -emit-c`) Flags

When compiling JS/TS ahead-of-time with `shermes` (especially for JIT-less `iOS` / `visionOS` / `watchOS`), always match `hermesc` / VM flags:

```bash
shermes -O -parse-ts -transform-ts \
  -Xes6-block-scoping -Xasync-generators \
  -exported-unit=my_unit -emit-c -o my_unit.generated.c my_unit.ts
```

And compile `my_unit.generated.c` with `-DNDEBUG` when linking against a `Release` `hermes-kit` (`_SH_MODEL()` ABI guard). Include `"mbt_shunit.h"` and append `MBT_HERMES_EXPORT_SH_UNIT(my_unit)` for zero-`bridge.c` automatic constructor registration (selectable via `Runtime::eval_sh_unit("my_unit")` or `GuestPayload::StaticUnitName(name="my_unit")`).

## API Freeze & Consumer SDK Packaging

```bash
./scripts/api-snapshot.sh diff          # verify 0 breaking changes against 0.1.0 baseline
./scripts/hermes-build.sh pack --check
./scripts/test-sdk-consumer.sh
```
