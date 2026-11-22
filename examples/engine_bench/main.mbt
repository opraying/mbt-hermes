///|
extern "C" fn mbt_bench_mono_ns() -> Int64 = "mbt_bench_mono_ns"

///|
extern "C" fn mbt_bench_temp_dir() -> String = "mbt_bench_temp_dir"

///|
extern "C" fn mbt_bench_lean_dir() -> String = "mbt_bench_lean_dir"

///|
#borrow(path_u8)
extern "C" fn mbt_bench_read_file_ascii(path_u8 : Bytes) -> Bytes = "mbt_bench_read_file_ascii"

///|
#borrow(path_u8)
extern "C" fn mbt_bench_remove_ascii(path_u8 : Bytes) -> Unit = "mbt_bench_remove_ascii"

///|
extern "C" fn mbt_bench_napi_init_ptr() -> UInt64 = "mbt_bench_napi_init_ptr"

///|
fn median_f64(values : Array[Double]) -> Double {
  let n = values.length()
  if n == 0 {
    return 0.0
  }
  let sorted = values.copy()
  sorted.sort()
  if n % 2 == 1 {
    sorted[n / 2]
  } else {
    (sorted[n / 2 - 1] + sorted[n / 2]) * 0.5
  }
}

///|
fn ascii_bytes(s : String) -> Bytes {
  Bytes::makei(s.length(), fn(i) { s.code_unit_at(i).to_byte() })
}

///|
fn round2(v : Double) -> Double {
  (v * 100.0).round() / 100.0
}

///|
fn main {
  run_bench() catch {
    err => abort("engine_bench failed: \{err}")
  }
}

///|
fn run_bench() -> Unit raise @HermesRuntime.HermesError {
  // 1. `runtime_boot_us`: Fresh Runtime::new() + close()
  for _ in 0..<3 {
    let w = @HermesRuntime.Runtime::new()
    w.close()
  }
  let boot_samples : Array[Double] = []
  for _ in 0..<9 {
    let t0 = mbt_bench_mono_ns()
    let rt = @HermesRuntime.Runtime::new()
    rt.close()
    let dt_us = (mbt_bench_mono_ns() - t0).to_double() / 1000.0
    boot_samples.push(dt_us)
  }

  // Shared steady-state Runtime for HBC, TS, Trailer mmap, HMR, and N-API microbenchmarks
  let rt = @HermesRuntime.Runtime::new()
  rt.register_napi_module("bench_napi", mbt_bench_napi_init_ptr())
  rt.install_napi_require()
  rt.install_integers("$fast", ["add"], slot=0, fn(_s, _o, a, b, _c, _d) {
    a + b
  })

  let lean_dir = mbt_bench_lean_dir()
  let is_lean = lean_dir != ""

  let workload_ts =
    #|interface Point { x: number; y: number; }
    #|function dotSum(n: number): number {
    #|  let acc = 0;
    #|  for (let i = 0; i < n; i++) {
    #|    const p: Point = { x: i, y: i + 1 };
    #|    acc += p.x * p.y;
    #|  }
    #|  return acc;
    #|}
    #|dotSum(32);

  let hbc_bytes = if is_lean {
    let b = mbt_bench_read_file_ascii(ascii_bytes("\{lean_dir}/workload.hbc"))
    if b.length() == 0 {
      abort("missing precompiled workload.hbc in HERMES_BENCH_LEAN_DIR")
    }
    b
  } else {
    rt.compile_bytecode(workload_ts, source_url="workload.ts", typescript=true).to_bytes()
  }

  // 2. `trailer_mmap_verify_us`: Inspect 16KB-aligned MBTHBC01 single-file trailer + read_manifest + mmap eval_trailer
  let tdir = mbt_bench_temp_dir()
  let base_bin = "\{tdir}/mbt_hermes_bench_base.bin"
  let packed_bin = "\{tdir}/mbt_hermes_bench_packed.bin"
  let stub_bc = @HermesRuntime.Bytecode::from_bytes(b"\x7FELF_BENCH_RUNNER_STUB_HEADER_PADDING_64B")
  stub_bc.save_to_file(base_bin)
  let manifest_bytes = b"{\"entry\":\"workload.hbc\",\"version\":\"0.1.0\"}"
  ignore(
    @HermesRuntime.TrailerBundle::pack_file(
      base_path=base_bin,
      output_path=packed_bin,
      manifest=manifest_bytes,
      hbc=hbc_bytes,
    ),
  )
  for _ in 0..<5 {
    match @HermesRuntime.TrailerBundle::inspect_file(packed_bin) {
      Some(tr) => {
        ignore(tr.read_manifest())
        ignore(rt.eval_trailer(tr, source_url="packed.hbc"))
      }
      None => abort("missing trailer")
    }
  }
  let trailer_samples : Array[Double] = []
  for _ in 0..<15 {
    let t0 = mbt_bench_mono_ns()
    match @HermesRuntime.TrailerBundle::inspect_file(packed_bin) {
      Some(tr) => {
        let mf = tr.read_manifest()
        let v = rt.eval_trailer(tr, source_url="packed.hbc")
        if mf.length() == 0 || v.to_int() != 10912 {
          abort("unexpected trailer result")
        }
      }
      None => abort("missing trailer")
    }
    let dt_us = (mbt_bench_mono_ns() - t0).to_double() / 1000.0
    trailer_samples.push(dt_us)
  }
  mbt_bench_remove_ascii(ascii_bytes(base_bin))
  mbt_bench_remove_ascii(ascii_bytes(packed_bin))

  // 3. `hbc_eval_us`: Zero-copy BytesView precompiled .hbc evaluation
  for _ in 0..<10 {
    ignore(rt.eval_bytecode_view(hbc_bytes[:], source_url="workload.hbc"))
  }
  let hbc_samples : Array[Double] = []
  for _ in 0..<25 {
    let t0 = mbt_bench_mono_ns()
    let v = rt.eval_bytecode_view(hbc_bytes[:], source_url="workload.hbc")
    if v.to_int() != 10912 {
      abort("unexpected hbc result")
    }
    let dt_us = (mbt_bench_mono_ns() - t0).to_double() / 1000.0
    hbc_samples.push(dt_us)
  }

  // 4. `ts_eval_us`: Native C++ TypeScript stripping + source compilation + evaluation (non-lean only)
  let ts_samples : Array[Double] = []
  if !is_lean {
    for _ in 0..<5 {
      ignore(rt.eval(workload_ts, source_url="workload.ts", typescript=true))
    }
    for _ in 0..<15 {
      let t0 = mbt_bench_mono_ns()
      let v = rt.eval(workload_ts, source_url="workload.ts", typescript=true)
      if v.to_int() != 10912 {
        abort("unexpected ts result")
      }
      let dt_us = (mbt_bench_mono_ns() - t0).to_double() / 1000.0
      ts_samples.push(dt_us)
    }
  }

  // 5. `hmr_patch_us`: 1:1 line-preserving pure-JS/TS HMR module factory compile + invoke (non-lean only)
  let hmr_samples : Array[Double] = []
  if !is_lean {
    let mod_obj = rt.eval("({ exports: {} })")
    let exp_obj = mod_obj.get("exports")
    let req_fn = rt.eval("(function(id) { return null; })")
    let hot_obj = rt.eval("({ data: {}, accept() {} })")
    let hmr_patched_body =
      #|interface PatchMeta { rev: number; label: string; }
      #|const meta: PatchMeta = { rev: 7, label: "hot" };
      #|exports.apply = function(x: number): number { return x + meta.rev; };
    for _ in 0..<10 {
      let fn_val = rt.compile_module_function(
        hmr_patched_body,
        source_url="component.ts",
        typescript=true,
      )
      ignore(fn_val.call(args=[mod_obj, exp_obj, req_fn, hot_obj]))
    }
    for _ in 0..<25 {
      let t0 = mbt_bench_mono_ns()
      let fn_val = rt.compile_module_function(
        hmr_patched_body,
        source_url="component.ts",
        typescript=true,
      )
      ignore(fn_val.call(args=[mod_obj, exp_obj, req_fn, hot_obj]))
      let dt_us = (mbt_bench_mono_ns() - t0).to_double() / 1000.0
      hmr_samples.push(dt_us)
    }
  }

  // 6. `napi_call_ns` & `fast_lane_int_ns`: 50,000 tight-loop calls per sample
  let napi_driver = if is_lean {
    let b = mbt_bench_read_file_ascii(ascii_bytes("\{lean_dir}/napi_driver.hbc"))
    rt.eval_bytecode_view(b[:], source_url="napi_driver.hbc")
  } else {
    rt.eval(
      "(function() { const m = requireNativeModule('bench_napi'); return function(n) { let s = 0; for (let i = 0; i < n; i++) { s = m.fastAdd(s, 1); } return s; }; })()",
    )
  }
  let fast_driver = if is_lean {
    let b = mbt_bench_read_file_ascii(ascii_bytes("\{lean_dir}/fast_driver.hbc"))
    rt.eval_bytecode_view(b[:], source_url="fast_driver.hbc")
  } else {
    rt.eval(
      "(function() { const f = $fast; return function(n) { let s = 0; for (let i = 0; i < n; i++) { s = f.add(s, 1); } return s; }; })()",
    )
  }
  let batch_n = 50000
  let batch_arg = @HermesRuntime.Value::from_int(rt, batch_n)
  for _ in 0..<5 {
    ignore(napi_driver.call(args=[batch_arg]))
    ignore(fast_driver.call(args=[batch_arg]))
  }
  let napi_samples : Array[Double] = []
  let fast_samples : Array[Double] = []
  for _ in 0..<11 {
    let t0 = mbt_bench_mono_ns()
    let r1 = napi_driver.call(args=[batch_arg])
    let dt_napi_ns = (mbt_bench_mono_ns() - t0).to_double() / batch_n.to_double()
    if r1.to_int() != batch_n {
      abort("unexpected napi sum")
    }
    napi_samples.push(dt_napi_ns)

    let t1 = mbt_bench_mono_ns()
    let r2 = fast_driver.call(args=[batch_arg])
    let dt_fast_ns = (mbt_bench_mono_ns() - t1).to_double() / batch_n.to_double()
    if r2.to_int() != batch_n {
      abort("unexpected fast sum")
    }
    fast_samples.push(dt_fast_ns)
  }

  rt.close()

  // 7. `session_reload_us`: Full transactional HostSession::Session::reload
  let sess = @HostSession.Session::new()
  sess.register_napi_module("bench_napi", mbt_bench_napi_init_ptr())
  sess.install_integers("$fast", ["add"], slot=0, fn(_s, _o, a, b, _c, _d) {
    a + b
  })
  sess.install_cap(
    @HostSession.CapService::system("env", ["ping"], fn(_op, _args, _ctx) {
      Ok(Int(1))
    }),
  )
  let guest_boot_hbc_src =
    #|globalThis.__benchRoute = globalThis.__benchRoute ?? { path: "/bench", seq: 1 };
    #|const m = requireNativeModule("bench_napi");
    #|m.fastAdd(__host.env.ping(), $fast.add(20, 21));
  let boot_hbc = if is_lean {
    mbt_bench_read_file_ascii(ascii_bytes("\{lean_dir}/boot.hbc"))
  } else {
    let boot_compiler = @HermesRuntime.Runtime::new()
    let compiled = boot_compiler
      .compile_bytecode(guest_boot_hbc_src, source_url="boot.js")
      .to_bytes()
    boot_compiler.close()
    compiled
  }
  ignore(sess.boot_guest(BytecodeView(boot_hbc[:], source_url="boot.hbc")))
  for _ in 0..<3 {
    ignore(sess.reload(preserve_globals=["__benchRoute"]))
  }
  let reload_samples : Array[Double] = []
  for _ in 0..<9 {
    let t0 = mbt_bench_mono_ns()
    let rv = sess.reload(preserve_globals=["__benchRoute"])
    if rv.to_int() != 42 {
      abort("unexpected reload result")
    }
    let dt_us = (mbt_bench_mono_ns() - t0).to_double() / 1000.0
    reload_samples.push(dt_us)
  }
  sess.close()

  let boot_med = round2(median_f64(boot_samples))
  let trailer_med = round2(median_f64(trailer_samples))
  let hbc_med = round2(median_f64(hbc_samples))
  let ts_med = round2(median_f64(ts_samples))
  let reload_med = round2(median_f64(reload_samples))
  let hmr_med = round2(median_f64(hmr_samples))
  let napi_med = round2(median_f64(napi_samples))
  let fast_med = round2(median_f64(fast_samples))

  println(
    "BENCH_JSON:{\"runtime_boot_us\":\{boot_med},\"trailer_mmap_verify_us\":\{trailer_med},\"hbc_eval_us\":\{hbc_med},\"ts_eval_us\":\{ts_med},\"session_reload_us\":\{reload_med},\"hmr_patch_us\":\{hmr_med},\"napi_call_ns\":\{napi_med},\"fast_lane_int_ns\":\{fast_med}}",
  )
}
