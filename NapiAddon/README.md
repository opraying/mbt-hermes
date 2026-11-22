# `opraying/hermes/NapiAddon`

Lightweight **Node-API (`N-API v10`) Producer SDK** for authoring runtime-loadable `.node` (`.dylib` / `.so` / `.dll`) or statically-registered native plugins **in pure MoonBit** (paired with `opraying/objc2`, `opraying/jni`, `opraying/win32`, or `opraying/linux`).

## Why `NapiAddon` Exists

- **Zero Hermes VM link dependency**: Unlike `HermesRuntime` (which links `libhermes-kit.a` into the Host Runner), `NapiAddon` compiles only against `node_api.h` and resolves `napi_*` symbols from the host process (`-Wl,-undefined,dynamic_lookup` on macOS, `--export-dynamic` `.dynsym` on Linux/Android, or in-process static link on iOS/visionOS/watchOS).
- **ABI Firewall Across `dlopen`**: Prebuilt `holt` Runner binaries and user-compiled MoonBit `.node` plugins never share MoonBit internal heap/RC state across `dlopen`; they communicate strictly through ABI-stable Node-API v10 (`napi_env`, `napi_value`) with UTF-16LE zero-transcode strings.
