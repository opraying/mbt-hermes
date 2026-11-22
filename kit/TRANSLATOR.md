# Hermes Kit Pure-C99 ABI & Bridge Contract (`kit/`)

`kit/` defines the boundary between prebuilt C++17 Hermes binaries (`libhermes-kit.a` + `libhermesNapi.a`) and pure-C11 MoonBit consumers (`HermesRuntime/runtime.c`).

## Contract Rules

1. **Pure C99 Header (`hermes_kit_abi.h`)**:
   - Guarded by `HERMES_KIT_ABI_VERSION` (`2`), `HK_CONFIG_MIN_SIZE` (`sizeof(hk_config) == 64`), and `sizeof(hk_heap_info) == 64`.
   - Verified in plain C11 mode on every MoonBit build via `HermesRuntime/abi_probe.c` (`_Static_assert`).
   - All enums include `0x7FFFFFFF` sentinels so C and C++ agree on `int32_t` representation.
2. **ODR Isolation (`kit_c_bridge.cpp`)**:
   - Includes **only** public Hermes headers (`hermes/hermes.h`, `hermes/extensions/Extensions.h`, `hermes/cdp/CDPAgent.h`, `jsi/jsi.h`, `jsi/instrumentation.h`, `hermes_napi.h`, `hermes_napi_compile.h` with `JSI_UNSTABLE`).
   - Never includes `hermes/VM/Runtime.h` (whose layout depends on subdirectory-private CMake defines).
3. **Archive Cutting (`scripts/make-kit.py`)**:
   - Intercepts CMake's `hermes-kit-probe` link command via `RULE_LAUNCH_LINK`.
   - Merges static archives via `/usr/bin/libtool -static` (Apple) or `ar -M` (Linux/Android) to preserve dead-strip atoms (`MH_SUBSECTIONS_VIA_SYMBOLS` / `-ffunction-sections`).
   - Keeps `libhermesNapi.a` separate so `-Wl,-force_load` / `--whole-archive` applies only to Node-API symbols.
   - Bundles `hermes/VM/static_h.h`, `sh_*.h`, `SHRuntimeHermesValueFields.def`, and `libhermesvm-config.h` so `shermes -emit-c` native AOT units compile directly against `<kit>/include`.
