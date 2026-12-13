# hermes (`mbt-hermes`)

Native MoonBit bindings to Hermes (`opraying/hermes`, `native` target). Pure C11 FFI in `HermesRuntime/` over prebuilt static `hermes-kit` archives (`libhermes-kit.a` + `libhermesNapi.a`).

## Layout

| Path | Role |
| --- | --- |
| `HermesRuntime/` | Pure-C11 MoonBit runtime (`runtime.c`, `abi_probe.c`, `hermes_kit_abi.h`) + typed MoonBit API (`runtime.mbt`, `devtools.mbt`, `source_map.mbt`, `trailer.mbt`, `value.mbt`, `callback.mbt`, `napi_module.mbt`, `error.mbt`) |
| `HostSession/` | Two-tier Runner coordinator (`GuestPayload`, `CapService`, `Session::tick()`, N-API addon registration) |
| `NapiAddon/` | Pure-MoonBit Node-API (`N-API v10`) `.node` addon producer SDK (`foreign_library`, zero `libhermes-kit.a` link dep) |
| `kit/` | C++17 → Pure-C99 bridge (`kit_c_bridge.cpp`, `hermes_kit_abi.h`, `CMakeLists.txt`) built once when cutting `hermes-kit` |
| `examples/` | `mvp_smoke/`, `shermes_aot/`, `swift_app_module/`, `mbt_app_module/`, `engine_bench/` |
| `scripts/` | `hermes-build.sh`, `ci.sh`, `check-tree.sh`, `prebuild.mbtx`, `make-kit.py`, `build-kit.py`, `build-portable-linux.sh`, `win-build-kit.sh`, `apple-cc/`, `android-cc/`, `pack-sdk.sh`, `bench-hermes.py` |
| `BUILD.md`, `README.md` | Kit build, cross-slice, and packaging cookbook |

## Invariants

- **Strict ODR boundary & C99 ABI v2**: Never `#include "hermes/VM/Runtime.h"` outside Hermes's CMake subdir. `kit/kit_c_bridge.cpp` uses only public headers; `hermes_kit_abi.h` layout (`sizeof(hk_config) == 64`, `0x7FFFFFFF` enum sentinels) is verified at compile time by `HermesRuntime/abi_probe.c`.
- **Teardown order**: `hk_runtime_close` destroys `CDPAgent`s, stops async N-API work, and deletes all live/retired `napi_ref`s *before* `rt->vm.reset()`, while `hermes_napi_host` outlives `rt->vm.reset()`.
- **Perceus RC, UTF-16 & Scoped GIL**: `RuntimeBox`/`ValueBox`/`HbcBox`/`CdpBox`/`CdpStateBox`/`SerializedBox` use `moonbit_make_external_object` and **must never** be `#external`; carry `#borrow(...)` + `keep_alive_*` barriers; callback slots store unretained `weak_shell_addr` to avoid RC cycles. Pass `moonbit_string_t` directly as `const uint16_t *`. Release GIL (`HERMES_GIL_RELEASE_SCOPE`) across VM execution/GC and hold (`HERMES_GIL_HOLD_SCOPE`) on callbacks/finalizers.
- **Scalar-only C→MoonBit `FuncRef` callbacks**: Never pass raw C stack pointers where MoonBit expects heap objects; pass/return scalars and write into MoonBit-allocated `#borrow(...)` arrays.
- **Single-process checking & loop bans**: `./scripts/hermes-build.sh check` runs ONE `moon check --deny-warn --target native`. Never loop `for p in ...; moon check`, never `rm -rf _build` / `_cache` blindly, and never run `ci.sh` per save.
- **No machine-local paths or credentials**: Resolve kits and tools via `PATH` and env vars (`HERMES_KIT_DIR`, `MBT_TARGET`).

## Forced Recipes

| # | Situation | Command (from repo root) | Forbidden substitutes |
| --- | --- | --- | --- |
| R1 | Inner loop: sync ABI header / AOT stubs for one package | `./scripts/hermes-build.sh generate HermesRuntime --with-deps` then `./scripts/hermes-build.sh check` | `for p in ...; generate $p`; `ci.sh` |
| R2 | Schema / ABI header update across repo | `./scripts/hermes-build.sh generate -j 8` then `./scripts/hermes-build.sh check` | serial per-package loops; `rm -rf _cache` |
| R3 | Whole-module 0-warning check after `.mbt` edit | `./scripts/hermes-build.sh check` | per-package `moon check` loop; `ci.sh` |
| R4 | Host unit tests (`HermesRuntime`) | `./scripts/hermes-build.sh test` | bare `moon test` without target setup |
| R5 | Tree / ABI sync / Perceus invariants | `./scripts/check-tree.sh` | — |
| R6 | PR / release gate (**once** at end) | `./scripts/ci.sh` (add `--consumer` for SDK packaging) | `ci.sh` per save |
| R7 | Consumer SDK tarball | `./scripts/hermes-build.sh pack --check` | packing without `--check` |
| R14 | Ignore generate stamps | `./scripts/hermes-build.sh generate --force` | deleting `_cache/` or `_build/` blindly |
| R15 | Refresh synced headers / READMEs | `./scripts/hermes-build.sh generate` | rebuilding C++ `hermes-kit` when unchanged |

## Guardrails

- **Write-if-changed**: `hermes-build.sh generate` only overwrites `HermesRuntime/hermes_kit_abi.h` and `examples/shermes_aot/aot_kernel.generated.c` when bytes differ so warm `moon check` and C object timestamps stay incremental.
- **Regression check**: After editing `scripts/{hermes-build,ci,pack-sdk}.sh`, run `../../mbt-platforms/verify-script-ux.sh` and `../../mbt-platforms/bench-platforms.py --help`.

## Workspace, Temp Artifacts & Release

- **Shared external workspace (`mbt-workspace`)**: Develop, check, and test this repo as a member of the shared external workspace (`source "$HOME/.cache/mbt/workspaces/core/env.sh"`, initialized via `mbt-workspace ws init`) so all 32 `opraying/*` modules and consumers share one external `_build/` + `ccache`. Do not create or commit in-repo `_build/`, `.mooncakes/`, or `moon.work` (`mbt-workspace ws hygiene` enforces zero in-repo build artifacts); committed `moon.mod` keeps registry version pins only (never `path =` or machine-local paths).
- **Project-local temp & verification artifacts (`scratchpad/`)**: Place all agent-generated temporary files, verification logs, screenshots, recordings, and one-off scripts inside this repo's gitignored & `.moonignore`d `scratchpad/` directory — **never** write to `/tmp`, `$TMPDIR`, or `$HOME`. Never import from or commit `scratchpad/`.
- **Zero-bump daily dev & milestone releases**: Do **not** manually bump `version` in `moon.mod`, edit `pub fn version()`, tag `v*`, or run `moon publish` after edits. Use Conventional Commits (`feat:`, `fix:`, `feat!:` / `BREAKING CHANGE:` for public API removals or signature changes, `docs:`/`test:`/`chore:` for non-release commits) and keep `pkg.generated.mbti` synced (`moon info`). Versioning (`0.x`: breaking → minor, feat/fix → patch), `CHANGELOG.md`, downstream `moon work sync` pins, isolated `MOON_WORK=off` registry gate + `ci package-audit`, consumer acceptance (`holt`, `verx-studio`, `design-studio`), and publishing are automated at milestones via `mbt-workspace` (`milestone plan` → `milestone run` → `milestone remote`; see `mbt-workspace/RELEASE_FLOW.md`).
