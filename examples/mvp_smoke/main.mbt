///|
fn main {
  run_demo() catch {
    err => abort("mvp_smoke failed: \{err}")
  }
}

///|
fn run_demo() -> Unit raise @HermesRuntime.HermesError {
  println(
    "opraying/hermes MVP | ABI v\{@HermesRuntime.abi_version()} (struct=\{@HermesRuntime.c_abi_probe_size()}B) | HBC v\{@HermesRuntime.hbc_bytecode_version()} | JIT=\{@HermesRuntime.is_jit_available()}",
  )
  let rt = @HermesRuntime.Runtime::new()

  // 1. Native TypeScript evaluation + UTF-16 zero-transcode strings
  let ts_code =
    #|interface User { name: string; score: number; }
    #|function summarize(u: User): string {
    #|  return `${u.name} => ${u.score * 2}`;
    #|}
    #|summarize({ name: "MoonBit × Hermes 🚀", score: 21 });
  let msg = rt
    .eval(ts_code, source_url="demo.ts", typescript=true)
    .to_string_strict()
  println("[TS + UTF-16] \{msg}")

  // 2. Precompiled HBC bytecode execution
  let bc = rt.compile_bytecode(
    "function fib(n: number): number { return n <= 1 ? n : fib(n - 1) + fib(n - 2); } fib(15);",
    source_url="fib.ts",
    typescript=true,
    optimize=true,
  )
  let fib15 = rt.eval_bytecode(bc, source_url="fib.hbc").to_int()
  println("[HBC \{bc.byte_length()}B] fib(15) = \{fib15}")

  // 3. Ordinal host namespace + zero-alloc integer fast lane
  rt.install_namespace("$host", ["describe"], slot=1, (_slot, ord, ctx) => {
    if ord == 0 {
      ctx.ret_string("slot-ok:\{ctx.arg_string(0)}:\{ctx.arg_int(1)}")
    }
  })
  rt.install_integers("$fast", ["dot2"], slot=1, fn(
    _slot,
    _ord,
    x0,
    y0,
    x1,
    y1,
  ) {
    x0 * x1 + y0 * y1
  })
  let hot_script =
    #|let total = 0;
    #|for (let i = 0; i < 10000; i++) {
    #|  total += $fast.dot2(i, 2, 3, 5);
    #|}
    #|$host.describe("vec-hot", total);
  let hot = rt.eval(hot_script).to_string_strict()
  println("[Fast Lane] \{hot}")

  rt.close()
}
