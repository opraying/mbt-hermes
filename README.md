# opraying/hermes

Native MoonBit bindings to the Hermes JavaScript and TypeScript engine (`static_h` line with Static Hermes AOT, HBC bytecode, Baseline JIT, and Node-API). Consumers embed the VM by linking a prebuilt static `hermes-kit` archive without building C++ Hermes from source. Strings stay UTF-16 between MoonBit and the VM, and host callbacks run behind a scoped GIL.

## Supported Targets & Environment

- **Target**: `native` (macOS, iOS, visionOS, watchOS, Android, Linux, Windows).
- **Target & kit selection**: Set `MBT_TARGET` or `HERMES_TARGET` (supports `-dbg`, `-lean`, and `-asan` suffixes, or flags `HERMES_DEBUGGER=1`, `HERMES_LEAN=1`, `HERMES_ASAN=1`). Override kit paths with `HERMES_KIT_DIR` (directory containing `kit.json`) or `HERMES_KIT_ROOT` (root containing `<target>/kit.json`). On `js` or non-Hermes targets, prebuild acts as a silent no-op for multi-target `moon.mod` coexistence.

## Packages

- `HermesRuntime` — Core C11 FFI and MoonBit runtime (`Runtime`, `Config`, `Value`, `Bytecode`, `CallContext`, `CdpSession`, `SourceMap`, `TrailerBundle`, `HermesError`, `FromJsValue`/`ToJsValue`, fast integer/namespace host lanes, and Scoped GIL helpers).
- `HostSession` — Higher-level guest runner coordinator (`Session`, `GuestPayload`, `CapService`, `CapKind`, HMR reload, CDP bridge, and N-API addon loading).
- `NapiAddon` — Pure-MoonBit Node-API (`N-API v10`) `.node` addon producer SDK (`init_module`, `register_plugin`, `Exports`, `Env`, `JsValue`, `CallInfo`, `JsRef`, `WrapKey`, `ThreadsafeFunction`, `AddonError`) with zero `libhermes-kit.a` link dependency.

## Usage

Add `opraying/hermes` to `moon.mod`:

```json
{
  "deps": {
    "opraying/hermes": "0.2.4"
  }
}
```

Evaluate TypeScript, compile HBC bytecode, and register zero-alloc host lanes:

```moonbit
fn run_demo() -> Unit raise @HermesRuntime.HermesError {
  let rt = @HermesRuntime.Runtime::new()
  let msg = rt
    .eval("1 + 41", source_url="demo.ts", typescript=true)
    .to_string_strict()
  println(msg)

  let bc = rt.compile_bytecode(
    "function fib(n: number): number { return n <= 1 ? n : fib(n - 1) + fib(n - 2); } fib(15);",
    source_url="fib.ts",
    typescript=true,
    optimize=true,
  )
  let _ = rt.eval_bytecode(bc, source_url="fib.hbc").to_int()

  rt.install_integers("$fast", ["dot2"], slot=1, fn(_s, _o, x0, y0, x1, y1) {
    x0 * x1 + y0 * y1
  })
  let _ = rt.eval("$fast.dot2(1, 2, 3, 5);").to_int()
  rt.close()
}
```

## Runtime & Platform Notes

- **Owner-Thread Affinity & Teardown**: Every `Runtime` is bound to its creating thread (`Runtime::check_owner()`). Always call `rt.close()` on the owner thread when finished and do not use `Value` handles after `close()`.
- **UTF-16 & Zero-Copy Bytecode**: MoonBit `String` values pass to Hermes as UTF-16 without transcoding. Large HBC payloads can run zero-copy via `eval_bytecode_file_mmap` or `TrailerBundle`.
- **JIT-Restricted Platforms**: On platforms where JIT is disallowed (`!@HermesRuntime.is_jit_available()`), run precompiled HBC bytecode or Static Hermes AOT units (`GuestPayload::StaticUnit`, `eval_sh_unit`).
- **Scoped GIL**: Hermes VM execution and GC release the MoonBit GIL (`with_gil_parked` / `gil_park` are available for blocking host operations), while host callbacks re-enter safely under the GIL.

## Changelog & License

See [CHANGELOG.md](CHANGELOG.md) for release notes and [LICENSE](LICENSE) for license details (Apache-2.0; Hermes is MIT, copyright Meta Platforms and the Hermes authors).
