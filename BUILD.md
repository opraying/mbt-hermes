# Build & Kit Cookbook

How to cut static `hermes-kit` slices, run incremental checks/tests, and package `opraying/hermes` for downstream native & desktop/mobile host applications.

## Two distinct layers

| Layer | Command | When it runs | Cost |
| --- | --- | --- | --- |
| **Cut `hermes-kit` (C++17)** | `./scripts/hermes-build.sh kit --target <slice> [--debugger]` | Once per Hermes commit / new OS slice (cached in `deps/hermes-kit/<slice>/`) | ~2 min cold, ~2s incremental |
| **MoonBit check / test / run (C11)** | `./scripts/hermes-build.sh check` / `test` / `run` | Day-to-day MoonBit & consumer builds (zero C++ compilation) | ~0.2s–1.5s |

## Cutting Static `hermes-kit` Slices

```bash
# Host macOS arm64 Release + optional DevTools Debugger (`macos-arm64-dbg`) slice
./scripts/hermes-build.sh kit --target macos-arm64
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
./scripts/hermes-build.sh kit --target android-x86_64

# Portable Linux (AlmaLinux 8 container, GLIBC_2.28 floor, ICU-free, PIC=ON, JIT=1)
./scripts/build-portable-linux.sh x86_64
./scripts/build-portable-linux.sh aarch64
```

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

And compile `my_unit.generated.c` with `-DNDEBUG` when linking against a `Release` `hermes-kit` (`_SH_MODEL()` ABI guard).

## Consumer SDK Packaging

```bash
./scripts/hermes-build.sh pack --check
./scripts/test-sdk-consumer.sh
```
