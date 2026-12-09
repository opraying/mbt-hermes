///|
fn ascii_bytes(s : String) -> Bytes {
  Bytes::makei(s.length(), fn(i) { s.code_unit_at(i).to_byte() })
}

///|
fn median_f64(values : Array[Double]) -> Double {
  let sorted = values.copy()
  sorted.sort()
  let n = sorted.length()
  if n == 0 {
    0.0
  } else if n % 2 == 1 {
    sorted[n / 2]
  } else {
    (sorted[n / 2 - 1] + sorted[n / 2]) * 0.5
  }
}

///|
fn round2(v : Double) -> Double {
  (v * 100.0).round() / 100.0
}

///|
let bench_driver_js : String =
  #|globalThis.__runReactiveBench = function() {
  #|  const R = globalThis.__holtR;
  #|  let glitchCount = 0;
  #|  let fanoutSum = 0;
  #|  let cleanedUp = 0;
  #|  let setSrc, setBase;
  #|  const dispose = R.createRoot((d) => {
  #|    let src;
  #|    [src, setSrc] = R.createSignal(1);
  #|    for (let i = 0; i < 1000; i++) {
  #|      R.createRenderEffect(() => {
  #|        fanoutSum += src();
  #|        R.onCleanup(() => { cleanedUp++; });
  #|      });
  #|    }
  #|    let base;
  #|    [base, setBase] = R.createSignal(1);
  #|    let left = base;
  #|    let right = base;
  #|    for (let i = 0; i < 20; i++) {
  #|      const lPrev = left;
  #|      const rPrev = right;
  #|      left = R.createMemo(() => lPrev() + 1);
  #|      right = R.createMemo(() => rPrev() + 1);
  #|    }
  #|    R.createRenderEffect(() => {
  #|      if (left() !== right()) glitchCount++;
  #|    });
  #|    return d;
  #|  });
  #|  for (let k = 2; k <= 11; k++) setSrc(k);
  #|  for (let k = 2; k <= 50; k++) setBase(k);
  #|  dispose();
  #|  return "glitch=" + glitchCount + ",fanout=" + fanoutSum + ",cleanups=" + cleanedUp;
  #|};

///|
fn bench_variant(
  label : String,
  config : @HermesRuntime.Config,
  setup : (@HermesRuntime.Runtime) -> Unit raise,
  fn_name : String,
) -> Unit raise {
  let rt = @HermesRuntime.Runtime::new(config~)
  setup(rt)
  let g = rt.global()
  let f = g.get(fn_name)
  // Warmup
  let check = f.call().to_string_strict()
  if check != "glitch=0,fanout=66000,cleanups=11000" {
    abort("\{label}: semantic mismatch: \{check}")
  }
  let samples : Array[Double] = []
  for _ in 0..<7 {
    let t0 = @bench_support.mono_ns()
    ignore(f.call())
    let dt_ms = (@bench_support.mono_ns() - t0).to_double() / 1_000_000.0
    samples.push(dt_ms)
  }
  println("\{label}: median=\{round2(median_f64(samples))}ms")
  rt.close()
}

///|
fn run_suite(mode_label : String, config : @HermesRuntime.Config) -> Unit raise {
  let dir = "examples/reactive_exp"
  let core_orig = @bench_support.read_file_ascii(
    ascii_bytes("\{dir}/reactive_core_orig.hbc"),
  )
  let core_nb = @bench_support.read_file_ascii(
    ascii_bytes("\{dir}/reactive_core_nobigint.hbc"),
  )
  let shell_hbc = @bench_support.read_file_ascii(
    ascii_bytes("\{dir}/reactive_shell.hbc"),
  )

  println(
    "=== Reactive Kernel Comparison [\{mode_label}] (1k fanout x10 + depth-20 diamond, 7-run median) ===",
  )
  bench_variant(
    "1. MBT-JS orig (BigInt) HBC      ",
    config,
    fn(rt) raise {
      ignore(
        rt.eval_bytecode_view(
          core_orig[:],
          source_url="orig.hbc",
          persistent=true,
        ),
      )
      ignore(
        rt.eval_bytecode_view(
          shell_hbc[:],
          source_url="shell.hbc",
          persistent=true,
        ),
      )
      let drv = rt.compile_bytecode(bench_driver_js, source_url="drv.js")
      ignore(rt.eval_bytecode(drv))
    },
    "__runReactiveBench",
  )

  bench_variant(
    "2. MBT-JS no-BigInt HBC          ",
    config,
    fn(rt) raise {
      ignore(
        rt.eval_bytecode_view(core_nb[:], source_url="nb.hbc", persistent=true),
      )
      ignore(
        rt.eval_bytecode_view(
          shell_hbc[:],
          source_url="shell.hbc",
          persistent=true,
        ),
      )
      let drv = rt.compile_bytecode(bench_driver_js, source_url="drv.js")
      ignore(rt.eval_bytecode(drv))
    },
    "__runReactiveBench",
  )

  bench_variant(
    "3. MBT-JS no-BigInt SHUnit(untyp)",
    config,
    fn(rt) raise {
      ignore(rt.eval_sh_unit("reactive_core_nobigint"))
      ignore(
        rt.eval_bytecode_view(
          shell_hbc[:],
          source_url="shell.hbc",
          persistent=true,
        ),
      )
      let drv = rt.compile_bytecode(bench_driver_js, source_url="drv.js")
      ignore(rt.eval_bytecode(drv))
    },
    "__runReactiveBench",
  )

  bench_variant(
    "4. Handwritten shermes -typed    ",
    config,
    fn(rt) raise { ignore(rt.eval_sh_unit("typed_reactive")) },
    "__typedReactiveBench",
  )

  bench_variant(
    "5. HBC App -> shermes -typed R   ",
    config,
    fn(rt) raise {
      ignore(rt.eval_sh_unit("typed_reactive"))
      ignore(rt.eval("globalThis.__holtR = globalThis.__typedR;"))
      let drv = rt.compile_bytecode(bench_driver_js, source_url="drv_typed.js")
      ignore(rt.eval_bytecode(drv))
    },
    "__runReactiveBench",
  )
}

///|
fn main {
  run_suite("JIT=OFF / watchos", @HermesRuntime.Config::watchos()) catch {
    err => abort("reactive_exp JIT=OFF failed: \{err}")
  }
  run_suite("JIT=ON  / macOS  ", @HermesRuntime.Config::default()) catch {
    err => abort("reactive_exp JIT=ON failed: \{err}")
  }
}
