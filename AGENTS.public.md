# opraying/hermes — Consumer Guide

## Architecture

`opraying/hermes` embeds the Hermes JS/TS/HBC/SHUnit engine on `native` targets through a pure-C11 FFI boundary (`HermesRuntime`) backed by prebuilt static `hermes-kit` archives. `HostSession` layers structured guest lifecycle, capability services, hot reload, and CDP debugging on top, while `NapiAddon` provides a standalone Node-API v10 addon producer SDK with no `libhermes-kit.a` link dependency.

## Packages

- `HermesRuntime`: `Runtime`, `Config`, `Value`, `Bytecode`, `CallContext`, `CdpSession`, `SourceMap`, `TrailerBundle`, `HermesError`, `FromJsValue`/`ToJsValue`, fast lanes
- `HostSession`: `Session`, `GuestPayload`, `CapService`, `CapKind`, HMR/CDP/N-API integration
- `NapiAddon`: `init_module`, `register_plugin`, `Exports`, `Env`, `JsValue`, `CallInfo`, `JsRef`, `WrapKey`, `ThreadsafeFunction`, `AddonError`

## Common Usage Patterns

```moonbit
fn run_session() -> Unit raise @HermesRuntime.HermesError {
  let session = @HostSession.Session::new(config=@HermesRuntime.Config::default())
  let res = session.boot_guest(
    @HostSession.GuestPayload::Source(
      code="export const x: number = 42; x;",
      source_url="app.ts",
      typescript=true,
    ),
  )
  println(res.to_int())
  session.close()
}
```

- Use `rt.install_integers` / `rt.install_namespace` for zero-alloc host calls, or `CallContext` (`arg_string`, `arg_int`, `ret_string`) in `rt.new_function`.
- Map bytecode files directly with `rt.eval_bytecode_file_mmap(path)` or embed bundles via `TrailerBundle`.

## Consumer Invariants & Pitfalls

- **Owner-thread discipline**: `Runtime` and `Value` calls must run on the owner thread (`HermesError::OwnerThreadViolation` otherwise). Call `rt.close()` / `session.close()` explicitly before dropping or exiting.
- **No JIT on restricted OSes**: Check `@HermesRuntime.is_jit_available()`; use `Bytecode` (HBC) or `GuestPayload::StaticUnit` (Static Hermes AOT) on iOS/watchOS/visionOS/tvOS.
- **Scoped GIL for blocking host work**: Park the MoonBit GIL (`@HermesRuntime.with_gil_parked`) around blocking host I/O inside callbacks.
- **Kit resolution**: Set `MBT_TARGET` or `HERMES_TARGET` (plus `HERMES_KIT_DIR` / `HERMES_KIT_ROOT` if using custom kit locations) when cross-compiling.
