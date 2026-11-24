# hermes (`opraying/hermes`)

Native MoonBit bindings to Hermes (`tmikov/hermes` `static_h` + `hermes-node` integration branch). Pure C11 FFI in `HermesRuntime/` over prebuilt static `hermes-kit` archives (`libhermes-kit.a` + `libhermesNapi.a`).

## Layout

| Path | Role |
| --- | --- |
| `HermesRuntime/` | Pure-C11 MoonBit runtime (`runtime.c`, `abi_probe.c`, `hermes_kit_abi.h`, `include/`) + typed MoonBit API (`runtime.mbt`, `devtools.mbt`, `source_map.mbt`, `trailer.mbt`, `value.mbt`, `callback.mbt`, `napi_module.mbt`, `error.mbt`) |
| `HostSession/` | Two-tier Runner coordinator (`GuestPayload`, `CapService`, `OutputArgs`, `Revoked`/`Live` rollback, deferred reentrant `close`, `register_napi_addon`/`register_napi_module`, deterministic `Session::tick()`) |
| `NapiAddon/` | Pure-MoonBit Node-API (`N-API v10`) `.node` addon producer SDK (`pkgtype(kind: "foreign_library")` -> exported `napi_register_module_v1`, zero `libhermes-kit.a` link dependency) |
| `kit/` | C++17 -> Pure-C99 bridge (`kit_c_bridge.cpp`, `hermes_kit_abi.h`, `CMakeLists.txt`) compiled **once** when cutting `hermes-kit`, never by downstream MoonBit consumers |
| `scripts/make-kit.py`, `scripts/build-kit.py`, `scripts/win-build-kit.sh` | `RULE_LAUNCH_LINK` static archive cutter (`libtool -static` / `ar -M` / `lib.exe`) and multi-platform CMake + MSVC `/MT` builder (supports `--lean` & `--debugger` `-dbg` slices) |
| `scripts/build-portable-linux.sh` | AlmaLinux 8 (`GLIBC_2.28` floor, `-fPIC`, ICU-free) portable Linux kit builder |
| `scripts/prebuild.mjs`, `scripts/prebuild.py` | MoonBit `--moonbit-unstable-prebuild` hooks honoring `MBT_TARGET`, `HERMES_LEAN=1`, & `HERMES_DEBUGGER=1` (silent no-op on `js`/non-Hermes) and emitting `link_configs` from `kit.json` |
| `scripts/hermes-build.sh` | Unified developer CLI (`generate`, `kit`, `env`, `check`, `test`, `build`, `run`, `publish-check`, `pack`) |
| `scripts/apple-cc/`, `scripts/android-cc/`, `scripts/test-apple-sim.sh` | Cross-slice `MOON_CC`/`MOON_AR` wrappers and live Simulator (`ios-sim`/`visionos-sim`/`watchos-sim`) test runner |
| `scripts/check-tree.sh`, `scripts/api-snapshot.sh`, `scripts/pack-sdk.sh`, `scripts/test-sdk-consumer.sh`, `scripts/ci.sh` | Tree invariants (including zero downstream brand strings), 0.1.0 `.mbti` API freeze (`save`/`diff`), SDK tarball staging, standalone `moon.work` consumer test, and CI gate |
| `examples/mvp_smoke/` | End-to-end JS/TS, UTF-16, HBC bytecode, and fast-lane smoke app |
| `examples/shermes_aot/` | Static Hermes (`shermes -emit-c`) AOT native `SHUnit` running with `JIT = off` |
| `examples/swift_app_module/` | Pure Swift Node-API (`N-API v10`) Application Module compiled directly against `node_api.h` (`ClipboardModule.swift`) |
| `examples/mbt_app_module/` | Pure MoonBit `.node` dynamic plugin (`NapiAddon`) + 16KB-aligned `MBTHBC01` zero-copy single-file trailer runner |
| `examples/engine_bench/`, `scripts/bench-hermes.py` | Reproducible JSON engine & binary-size benchmark harness (`runtime_boot_us`, `trailer_mmap_verify_us`, `hbc_eval_us`, `ts_eval_us`, `session_reload_us`, `hmr_patch_us`, `napi_call_ns`, `lib_size_bytes`) |

## Core FFI, ODR & Memory Invariants

1. **Strict ODR boundary**: Never `#include "hermes/VM/Runtime.h"` outside Hermes's own CMake subdirectory. `kit/kit_c_bridge.cpp` uses only public `hermes.h`, `jsi.h`, `cdp/CDPAgent.h`, `hermes_napi.h`, and `hermes_napi_compile.h`, passing `getVMRuntimeUnsafe()` as opaque `void *` to `hermes_napi_create_env`.
2. **Pure-C99 ABI v2 (`hermes_kit_abi.h`)**: Size-prefixed `hk_config` (`sizeof(hk_config) == 64`, `sizeof(hk_heap_info) == 64`), fixed-width integer statuses, and `0x7FFFFFFF` enum sentinels verified at compile time by `HermesRuntime/abi_probe.c`.
3. **Teardown order**: `hk_runtime_close` destroys active `CDPAgent`s, drains/stops async N-API work, and deletes all live and retired `napi_ref`s *before* `rt->vm.reset()`, while `hermes_napi_host` storage outlives `rt->vm.reset()`.
4. **Perceus RC & cycle-free callbacks**: `RuntimeBox`, `ValueBox`, `HbcBox`, `CdpBox`, `CdpStateBox`, and `SerializedBox` allocate via `moonbit_make_external_object` and **must never** be marked `#external`. Every `extern "C"` call borrowing managed objects carries `#borrow(...)` plus `keep_alive_*` barriers. Callback slots store unretained `weak_shell_addr` at rest and only retain `RuntimeShell` on demand via `CallContext::runtime()`, avoiding RC cycles.
5. **UTF-16LE zero-transcode**: Pass `moonbit_string_t` directly as `const uint16_t *` to `hk_*_utf16` and materialize strings via `moonbit_make_string_raw` + `hk_value_copy_utf16`.
6. **Scoped MoonBit GIL**: Release (`HERMES_GIL_RELEASE_SCOPE`) across VM execution/GC and acquire (`HERMES_GIL_HOLD_SCOPE`) on JS->MoonBit host callbacks and external `Bytes` finalizers.
7. **Scalar-only C->MoonBit `FuncRef` callbacks**: Never pass raw C stack pointers (`&ret_u`) where MoonBit expects a heap object (`FixedArray[...]`, `Bytes`, etc.) across `FuncRef[...]` — C->MoonBit trampolines must only pass/return scalar values (`Int`, `UInt64`, `Double`, `Unit`) and read/write MoonBit heap arrays via MoonBit-allocated `#borrow(...)` arguments.

## Forced recipes (pick the closest row; do not invent moon loops)

| # | Situation | Command (run from repo root) | Forbidden substitutes |
| --- | --- | --- | --- |
| R1 | Inner loop: sync ABI header / AOT stubs for one package | `./scripts/hermes-build.sh generate HermesRuntime --with-deps` then `./scripts/hermes-build.sh check` | `for p in …; generate $p`; `ci.sh` |
| R2 | Schema / ABI header update across repo | `./scripts/hermes-build.sh generate -j 8` then `./scripts/hermes-build.sh check` | serial per-package loops; `rm -rf _cache` unless needed |
| R3 | “Did I break types?” after a MoonBit edit | `./scripts/hermes-build.sh check` | per-package `moon check` loop; whole `ci.sh` |
| R4 | Host unit tests for `HermesRuntime` | `./scripts/hermes-build.sh test` | bare `moon test` without target setup |
| R5 | Tree / ABI sync / Perceus invariants | `./scripts/check-tree.sh` | — |
| R6 | PR / release gate (**once**, at the end) | `./scripts/ci.sh` (add `--consumer` when verifying SDK packaging) | `ci.sh` after every file save |
| R7 | Consumer SDK tarball | `./scripts/hermes-build.sh pack --check` | packing without `--check` before release |
| R14 | Ignore generate stamps | `./scripts/hermes-build.sh generate --force` | deleting `_cache/` or `_build/` blindly |
| R15 | Refresh package READMEs / synced headers | `./scripts/hermes-build.sh generate` | rebuilding `hermes-kit` from C++ when C++ didn't change |

### Emitter & performance guardrails (ongoing development)

- **Write-if-changed**: `hermes-build.sh generate` only overwrites `HermesRuntime/hermes_kit_abi.h` and `examples/shermes_aot/aot_kernel.generated.c` when bytes actually differ, keeping `moon check` and C object timestamps warm.
- **Single-process check**: `./scripts/hermes-build.sh check` runs ONE `moon check --deny-warn --target native` process; never wrap `moon check` in `for`/`while` loops.
- **Regression check**: After editing `scripts/{hermes-build,ci,pack-sdk}.sh`, run `../../mbt-platforms/verify-script-ux.sh` and `../../mbt-platforms/bench-platforms.py` when benchmarking cross-repo scripts. Keep machine-local paths out of this repository.
