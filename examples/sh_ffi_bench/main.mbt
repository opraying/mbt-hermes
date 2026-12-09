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
fn bench_loop(
  label : String,
  iters : Int32,
  samples : Int32,
  run_once : () -> Int32 raise,
) -> Unit raise {
  // Warmup
  ignore(run_once())
  let times_ms : Array[Double] = []
  let mut last_acc : Int32 = 0
  @HermesRuntime.reset_gil_stats()
  for _ in 0..<samples {
    let t0 = @bench_support.mono_ns()
    last_acc = run_once()
    let dt_ms = (@bench_support.mono_ns() - t0).to_double() / 1_000_000.0
    times_ms.push(dt_ms)
  }
  let gs = @HermesRuntime.gil_stats()
  let med_ms = median_f64(times_ms)
  let ns_per_op = med_ms * 1_000_000.0 / iters.to_double()
  println(
    "\{label}: median=\{round2(med_ms)}ms (\{round2(ns_per_op)} ns/op, acc=\{last_acc}) | GIL locks=\{gs.locks} unlocks=\{gs.unlocks} releases=\{gs.releases} leaf_rel=\{gs.leaf_releases}",
  )
}

///|
fn main {
  run_bench() catch {
    err => abort("sh_ffi_bench failed: \{err}")
  }
}

///|
fn run_bench() -> Unit raise {
  let n = 1_000_000
  let samples = 7
  let rt = @HermesRuntime.Runtime::new(config=@HermesRuntime.Config::watchos())
  let checksum : Ref[Int64] = { val: 0L, }
  rt.install_integers("$uiInt", ["insertBefore"], slot=1, fn(
    _slot,
    _ord,
    parent,
    child,
    before,
    _a3,
  ) {
    let eff_before = if before <= 0 { -1 } else { before }
    let r = (parent * 31 + child * 17 + eff_before) & 0x7fffffff
    checksum.val = checksum.val + r.to_int64()
    r
  })

  // Command-buffer flush namespace (`$uiCmd.flush(int32Array, intCount)`)
  rt.install_namespace("$uiCmd", ["flush"], slot=2, fn(_slot, ord, ctx) raise {
    if ord == 0 {
      let bytes = ctx.arg_bytes(0)
      let int_count = ctx.arg_int(1).to_int()
      let max_ints = bytes.length() / 4
      let count = if int_count < max_ints { int_count } else { max_ints }
      let mut acc : Int32 = 0
      let mut off = 0
      let mut i = 0
      while i + 3 < count {
        let _op = bytes[off].to_int() |
          (bytes[off + 1].to_int() << 8) |
          (bytes[off + 2].to_int() << 16) |
          (bytes[off + 3].to_int() << 24)
        let parent = bytes[off + 4].to_int() |
          (bytes[off + 5].to_int() << 8) |
          (bytes[off + 6].to_int() << 16) |
          (bytes[off + 7].to_int() << 24)
        let child = bytes[off + 8].to_int() |
          (bytes[off + 9].to_int() << 8) |
          (bytes[off + 10].to_int() << 16) |
          (bytes[off + 11].to_int() << 24)
        let before = bytes[off + 12].to_int() |
          (bytes[off + 13].to_int() << 8) |
          (bytes[off + 14].to_int() << 16) |
          (bytes[off + 15].to_int() << 24)
        let eff_before = if before <= 0 { -1 } else { before }
        let r = (parent * 31 + child * 17 + eff_before) & 0x7fffffff
        checksum.val = checksum.val + r.to_int64()
        acc = acc + r
        off = off + 16
        i = i + 4
      }
      ctx.ret_int(acc)
    } else {
      ctx.ret_int(0)
    }
  })

  // Load typed FFI unit + untyped framework unit (auto-registered via MBT_HERMES_EXPORT_SH_UNIT)
  ignore(rt.eval_sh_unit("bench_ui_ffi"))
  ignore(rt.eval_sh_unit("bench_framework"))

  // Compile HBC guest driver (simulating App .hbc bytecode)
  let hbc_src =
    #|const hbcCmdBuf = new Int32Array(4096 * 4);
    #|globalThis.__hbcDriver = {
    #|  runNapi(n) {
    #|    const fn = globalThis.$uiInt.insertBefore;
    #|    let acc = 0;
    #|    for (let i = 0; i < n; i++) {
    #|      acc = (acc + fn(1, i, -1)) | 0;
    #|    }
    #|    return acc;
    #|  },
    #|  runShFfi(n) {
    #|    const fn = globalThis.__benchUiFFI.insertBefore;
    #|    let acc = 0;
    #|    for (let i = 0; i < n; i++) {
    #|      acc = (acc + fn(1, i, -1)) | 0;
    #|    }
    #|    return acc;
    #|  },
    #|  runShFfiLocked(n) {
    #|    const fn = globalThis.__benchUiFFI.insertBeforeLocked;
    #|    let acc = 0;
    #|    for (let i = 0; i < n; i++) {
    #|      acc = (acc + fn(1, i, -1)) | 0;
    #|    }
    #|    return acc;
    #|  },
    #|  runCmdBuf(n) {
    #|    const flush = globalThis.$uiCmd.flush;
    #|    const buf = hbcCmdBuf;
    #|    const cap = buf.length;
    #|    let pos = 0;
    #|    let acc = 0;
    #|    for (let i = 0; i < n; i++) {
    #|      buf[pos] = 1;
    #|      buf[pos + 1] = 1;
    #|      buf[pos + 2] = i;
    #|      buf[pos + 3] = -1;
    #|      pos += 4;
    #|      if (pos === cap) {
    #|        acc = (acc + flush(buf, pos)) | 0;
    #|        pos = 0;
    #|      }
    #|    }
    #|    if (pos > 0) {
    #|      acc = (acc + flush(buf, pos)) | 0;
    #|    }
    #|    return acc;
    #|  },
    #|};
  let hbc = rt.compile_bytecode(hbc_src, source_url="driver.js")
  ignore(rt.eval_bytecode(hbc))

  let g = rt.global()
  let hbc_drv = g.get("__hbcDriver")
  let fw = g.get("__benchFramework")
  let ffi = g.get("__benchUiFFI")
  let arg_n = [@HermesRuntime.Value::from_int(rt, n)]

  println(
    "=== §4 #4 Microbench: 1,000,000 x insertBefore(parent, child, before) [JIT=OFF, ios config] ===",
  )
  println("--- Phase A: no wakeup hook (g_gil_sources == 0) ---")
  bench_loop("1. HBC -> N-API slot1 (baseline)  ", n, samples, fn() raise {
    hbc_drv.get("runNapi").call(args=arg_n).to_int()
  })
  bench_loop("2. HBC -> SH extern_c FFI         ", n, samples, fn() raise {
    hbc_drv.get("runShFfi").call(args=arg_n).to_int()
  })
  bench_loop("3. SH Framework -> N-API slot1    ", n, samples, fn() raise {
    fw.get("runNapiLoop").call(args=arg_n).to_int()
  })
  bench_loop("4. SH Framework -> SH extern_c FFI", n, samples, fn() raise {
    fw.get("runShFfiLoop").call(args=arg_n).to_int()
  })
  bench_loop("5. SH Typed direct extern_c loop  ", n, samples, fn() raise {
    ffi.get("runTypedLoop").call(args=arg_n).to_int()
  })
  bench_loop("6. HBC -> SH extern_c + mutex HOLD", n, samples, fn() raise {
    hbc_drv.get("runShFfiLocked").call(args=arg_n).to_int()
  })
  bench_loop("7. SH untyped -> untyped local fn ", n, samples, fn() raise {
    fw.get("runUntypedToUntyped").call(args=arg_n).to_int()
  })
  bench_loop("8. HBC -> Int32Array CmdBuf flush ", n, samples, fn() raise {
    hbc_drv.get("runCmdBuf").call(args=arg_n).to_int()
  })
  bench_loop("9. SH -> Int32Array CmdBuf flush  ", n, samples, fn() raise {
    fw.get("runCmdBufLoop").call(args=arg_n).to_int()
  })

  // Enable production-like base=1 GIL mode via wakeup hook
  rt.set_wakeup_hook(fn() { () })
  println("--- Phase B: with wakeup hook (production base=1 GIL mode) ---")
  bench_loop("1B. HBC -> N-API slot1 (base=1)   ", n, samples, fn() raise {
    hbc_drv.get("runNapi").call(args=arg_n).to_int()
  })
  bench_loop("8B. HBC -> Int32Array CmdBuf (b=1)", n, samples, fn() raise {
    hbc_drv.get("runCmdBuf").call(args=arg_n).to_int()
  })
  bench_loop("9B. SH -> Int32Array CmdBuf (b=1) ", n, samples, fn() raise {
    fw.get("runCmdBufLoop").call(args=arg_n).to_int()
  })
  println("checksum_mbt=\{checksum.val}")
  rt.close()
}
