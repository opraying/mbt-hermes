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

## Workspace & Temporary Files

- **Shared workspace**: Build/test via `source "$HOME/.cache/mbt/workspaces/core/env.sh"` (one shared `_build/` + `ccache`). Never leave in-repo `_build/`, `.mooncakes/`, or `moon.work` (`mbt-workspace ws hygiene --clean`), and keep registry pins only in `moon.mod`.
- **Temp files (`scratchpad/`)**: Put all agent temp files, logs, screenshots, and probes in `scratchpad/` (gitignored & `.moonignore`d) — never `/tmp`, `$TMPDIR`, or `$HOME`. Never commit or import it.
- **Ephemeral workspaces (exception, must expire)**: A non-core workspace is allowed ONLY for an isolated branch override, a custom member subset absent from core, or parallel-session isolation. It MUST be named with task + date (`$HOME/.cache/mbt/workspaces/<task>-<MMDD>` or `scratchpad/<task>-ws-<MMDD>`) and MUST be deleted at task end. Backstop collector: `mbt-workspace ws gc --clean` (default expiry 48h; `core` and `proofs/` are never collected). Unnamed or undated workspaces are garbage by definition.
- **Task-end cleanup contract (proof-only retention)**: A task is NOT done until cleanup runs. Delete every build workspace/directory you created (cache workspaces, trial `*-ws` dirs, in-repo `_build/`, introduced `node_modules/`/`target/`), then run `mbt-workspace ws hygiene --clean`. Retain ONLY acceptance/handoff proof under `scratchpad/proofs/<MMDD>-<task>/`: screenshots of finished pages, trimmed logs for failures/blockers, and a short report — enough for a human to verify the result and continue the work. Limits per proof dir: at most 20 files and 100 MB total (one representative screenshot per page; tail logs and redact secrets). Everything else left in `scratchpad/` becomes garbage. The final reply MUST carry a cleanup line — `Cleanup: deleted <dirs>; proofs retained at <path> (<n> files, <size>)` — no cleanup line means the task is incomplete.
- **Recovery**: Missing/moved repo → re-run `mbt-workspace ws init ...`; isolated branch build → `mbt-workspace ws init --workspace-dir "$HOME/.cache/mbt/workspaces/<branch>" --override <mod>=<dir>`.

## Development & Release Workflow

- **Daily loop**: Load workspace env → edit across repos → run checks/tests → sync `pkg.generated.mbti` (`moon info`) → commit with Conventional Commits (`feat:`, `fix:`, `feat!:`/`BREAKING CHANGE:` for public API changes, `docs:`/`test:`/`chore:` for non-release changes).
- **No manual versioning**: Never bump `moon.mod` `version`, tag `v*`, or run `moon publish` manually; keep `.moonignore` / `.mbtx` prebuilds clean (`mbt-workspace ci package-audit`).
- **Milestones**: Versioning, `CHANGELOG.md`, `moon work sync` pins, `MOON_WORK=off` gating, consumer acceptance, and publishing are automated in `mbt-workspace` (`milestone plan` → `run` → `remote`; see `mbt-workspace/RELEASE_FLOW.md`).
