# opraying/hermes

Hermes for MoonBit. A native program embeds the Hermes virtual machine, evaluates JavaScript or TypeScript, and runs Hermes bytecode. Consumers compile a small C file and link a prebuilt static kit. They do not build the C++ engine.

Strings stay UTF-16 between MoonBit and the VM. Dropping a MoonBit value never touches the VM off its thread.

## Scripts

`./scripts/hermes-build.sh` builds a kit slice (`kit`) and runs `check` and `test`. `./scripts/ci.sh` is the full gate. `./scripts/new-app.sh` scaffolds an example. Commands and invariants are in `AGENTS.md`.

## Design

The engine tracks the `static_h` line of [tmikov/hermes](https://github.com/tmikov/hermes), which integrates Static Hermes, a baseline JIT, and Node-API. The commit recorded for the prebuilt kits is the pin. Platforms that disallow a JIT run ahead-of-time units produced by `shermes` instead.

## Example

`examples/mvp_smoke` evaluates a TypeScript expression and then a compiled bytecode unit:

```moonbit
fn run_demo() -> Unit raise @HermesRuntime.HermesError {
  let rt = @HermesRuntime.Runtime::new()
  let msg = rt
    .eval("1 + 41", source_url="demo.ts", typescript=true)
    .to_string_strict()
  println(msg)
  let bc = rt.compile_bytecode(
    "function fib(n: number): number { return n <= 1 ? n : fib(n - 1) + fib(n - 2); } fib(10);",
    source_url="fib.ts",
    typescript=true,
    optimize=true,
  )
  let _ = rt.eval_bytecode(bc, source_url="fib.hbc").to_int()
}
```

`examples/shermes_aot` is the ahead-of-time path. `examples/engine_bench` measures the VM.

## Ways to run code

Evaluate source, including TypeScript with the types stripped by Hermes. Compile bytecode and run it in another runtime. Map a bytecode file and execute it without copying. On platforms without a JIT, register an ahead-of-time unit and call it by name.

## License

Apache-2.0. Copyright the opraying contributors.

Hermes is MIT, copyright Meta Platforms and the Hermes authors.
