///|
#borrow(path_utf8)
extern "C" fn test_unlink_file(path_utf8 : Bytes) -> Int32 = "mbt_hermes_unlink_file"

///|
extern "C" fn test_static_napi_init_ptr() -> UInt64 = "mbt_hermes_test_static_napi_init_ptr"

///|
extern "C" fn test_shunit_creator_ptr() -> UInt64 = "mbt_hermes_test_shunit_creator_ptr"

///|
extern "C" fn test_wrapped_finalized_count() -> Int32 = "mbt_hermes_test_wrapped_finalized_count"

///|
extern "C" fn mbt_hermes_test_gil_is_unlocked() -> Int32 = "mbt_hermes_test_gil_is_unlocked"

///|
test "abi probe and kit metadata" {
  assert_eq(abi_version(), 2U)
  assert_eq(c_abi_probe_size(), 64)
  assert_true(hbc_bytecode_version() >= 96U)
  // JIT is compiled in on macOS/Linux/Android and intentionally disabled on W^X Apple slices (iOS/visionOS/watchOS/Catalyst)
  let _ = is_jit_available()
  let _ = is_debugger_available()
  let _ = is_sampling_profiler_available()
}

///|
test "js and typescript evaluation" {
  let rt = Runtime::new()
  let js_res = rt.eval(
    "const xs = [10, 20, 30]; xs.reduce((a, b) => a + b, 0) + (null ?? 7)",
    source_url="calc.js",
  )
  assert_eq(js_res.value_type(), Number)
  assert_eq(js_res.to_int(), 67)

  let ts_src =
    #|interface Vec2 { x: number; y: number; }
    #|function dot(a: Vec2, b: Vec2): number {
    #|  return a.x * b.x + a.y * b.y;
    #|}
    #|dot({ x: 3, y: 4 }, { x: 5, y: 6 });
  let ts_res = rt.eval(ts_src, source_url="vec.ts", typescript=true)
  assert_eq(ts_res.to_int(), 39)

  let big = Value::from_int64(rt, 9007199254740993L)
  assert_eq(big.value_type(), BigInt)
  assert_eq(big.to_int64(), 9007199254740993L)
  rt.close()
  assert_true(rt.is_closed())
}

///|
test "utf16 zero-transcode strings with cjk emoji and embedded nul" {
  let rt = Runtime::new()
  let g = rt.global()
  let sample = "Hello 中文 🚀🔥\u0000Tail"
  g.set("sample", sample)
  let roundtrip = g.get("sample").to_string_strict()
  assert_eq(roundtrip, sample)
  let nul_code = rt.eval("globalThis.sample.charCodeAt(13)").to_int()
  assert_eq(nul_code, 0)
  let tail_ok = rt.eval("globalThis.sample.endsWith('Tail')").to_bool()
  assert_true(tail_ok)
  rt.close()
}

///|
test "bytecode compile multi-runtime reuse and mmap execution" {
  let rt1 = Runtime::new()
  let ts_mod =
    #|type Pair = [number, number];
    #|function hypotSq(p: Pair): number { return p[0] * p[0] + p[1] * p[1]; }
    #|hypotSq([9, 12]);
  let bc = rt1.compile_bytecode(
    ts_mod,
    source_url="hypot.ts",
    typescript=true,
    optimize=true,
  )
  assert_true(bc.byte_length() > 32)
  assert_eq(rt1.eval_bytecode(bc, source_url="hypot.hbc").to_int(), 225)

  // Reuse the same precompiled bytecode in a fresh Runtime zero-copy
  let rt2 = Runtime::new()
  assert_eq(rt2.eval_bytecode(bc, source_url="hypot.hbc").to_int(), 225)

  // Save bytecode to a temporary file and execute via read-only mmap
  let tmp_path = "\{system_temp_dir()}/mbt_hermes_mmap_test.hbc"
  bc.save_to_file(tmp_path)
  let mmap_val = rt2.eval_bytecode_file_mmap(tmp_path)
  ignore(test_unlink_file(@utf8.encode(tmp_path)))
  assert_eq(mmap_val.to_int(), 225)

  // Corrupted bytecode must raise InvalidBytecode
  let bad_bc = Bytecode::from_bytes(b"\x00\x01\x02\x03not-hermes-hbc")
  let mut caught_bad_bc = false
  let _ = rt2.eval_bytecode(bad_bc) catch {
    InvalidBytecode(_) => {
      caught_bad_bc = true
      Value::undefined(rt2)
    }
    err => raise err
  }
  assert_true(caught_bad_bc)

  // Zero-copy BytesView entrypoints (`from_bytes_view`, `eval_bytecode_view`, `eval_utf8_bytes`)
  // on a multi-section `.jsbundle`-shaped container (both 8-byte-aligned and odd-offset slices):
  let hbc_raw = bc.to_bytes()
  let ts_utf8 = @utf8.encode("const k: number = 19; k * 3;")
  let bundle_buf : Array[Byte] = []
  for _i in 0..<8 {
    bundle_buf.push(b'J')
  }
  for b in hbc_raw {
    bundle_buf.push(b)
  }
  for _i in 0..<5 {
    bundle_buf.push(b'#')
  }
  for b in ts_utf8 {
    bundle_buf.push(b)
  }
  let bundle = Bytes::from_array(bundle_buf)
  let aligned_hbc_view = bundle[8:8 + hbc_raw.length()]
  let bc_from_view = Bytecode::from_bytes_view(aligned_hbc_view)
  assert_eq(
    rt2.eval_bytecode(bc_from_view, source_url="aligned.hbc").to_int(),
    225,
  )
  assert_eq(
    rt2.eval_bytecode_view(aligned_hbc_view, source_url="view.hbc").to_int(),
    225,
  )

  // Odd-offset unaligned HBC slice fallback (offset = 3)
  let odd_buf : Array[Byte] = [b'X', b'Y', b'Z']
  for b in hbc_raw {
    odd_buf.push(b)
  }
  let odd_bytes = Bytes::from_array(odd_buf)
  assert_eq(
    rt2
    .eval_bytecode_view(odd_bytes[3:3 + hbc_raw.length()], source_url="odd.hbc")
    .to_int(),
    225,
  )

  // Zero-copy UTF-8 TS slice evaluation without String UTF-16 transcoding
  let ts_off = 8 + hbc_raw.length() + 5
  let ts_view = bundle[ts_off:ts_off + ts_utf8.length()]
  assert_eq(
    rt2
    .eval_utf8_bytes(ts_view, source_url="slice.ts", typescript=true)
    .to_int(),
    57,
  )

  rt1.close()
  rt2.close()
}

///|
test "objects arrays json microtasks and bidirectional exceptions" {
  let rt = Runtime::new()
  let obj = rt.new_object()
  obj.set("name", "hermes-mbt")
  obj.set("version", 2)
  assert_true(obj.has("name"))
  let arr = rt.new_array(length=2)
  arr.set_index(0, "alpha")
  arr.set_index(1, 42)
  assert_true(arr.is_array())
  assert_eq(arr.array_length(), 2)
  obj.set("items", arr)

  let json_text = obj.json_stringify()
  let parsed = rt.json_parse(json_text)
  assert_eq(parsed.get("name").to_string_strict(), "hermes-mbt")
  assert_eq(parsed.get("items").get_index(1).to_int(), 42)
  assert_true(obj.delete("version"))
  assert_true(!obj.has("version"))

  // Native zero-eval strict equality (`Value::strict_equals` & `Runtime::strict_equals`)
  let obj_clone = obj.clone()
  assert_true(obj.strict_equals(obj))
  assert_true(obj.strict_equals(obj_clone))
  assert_true(rt.strict_equals(obj, obj_clone))
  assert_true(!obj.strict_equals(rt.new_object()))
  assert_true(
    Value::from_string(rt, "hermes-mbt").strict_equals(
      Value::from_string(rt, "hermes-mbt"),
    ),
  )
  assert_true(
    Value::from_int(rt, 42).strict_equals(Value::from_double(rt, 42.0)),
  )
  assert_true(
    !Value::from_int(rt, 42).strict_equals(Value::from_string(rt, "42")),
  )
  assert_true(
    !Value::from_int64(rt, 42L).strict_equals(Value::from_int(rt, 42)),
  )
  assert_true(!Value::null(rt).strict_equals(Value::undefined(rt)))
  assert_true(
    Value::from_double(rt, -0.0).strict_equals(Value::from_double(rt, 0.0)),
  )
  let nan_v = Value::from_double(rt, 0.0 / 0.0)
  assert_true(!nan_v.strict_equals(nan_v))
  let other_rt = Runtime::new()
  let foreign_v = Value::from_int(other_rt, 42)
  let mut caught_foreign = false
  ignore(Value::from_int(rt, 42).strict_equals(foreign_v)) catch {
    InvalidArgument(_) => caught_foreign = true
    _ => ()
  }
  assert_true(caught_foreign)
  other_rt.close()
  obj_clone.release()
  let mut caught_released = false
  ignore(obj_clone.strict_equals(obj)) catch {
    Closed(_) => caught_released = true
    _ => ()
  }
  assert_true(caught_released)

  // Promise microtask queue
  ignore(
    rt.eval(
      "globalThis.asyncResult = 0; Promise.resolve(21).then(v => { globalThis.asyncResult = v * 2; });",
    ),
  )
  rt.drain_microtasks()
  assert_eq(rt.global().get("asyncResult").to_int(), 42)

  // Host function raising HermesError -> caught by JS try/catch
  let risky = rt.new_function("risky", ctx => {
    if ctx.arg_int(0) < 0 {
      raise InvalidArgument(message="negative-input-rejected")
    }
    ctx.ret_int(ctx.arg_int(0) * 10)
  })
  rt.global().set("risky", risky)
  assert_eq(rt.call_global("risky", args=[Value::from_int(rt, 5)]).to_int(), 50)
  let js_caught = rt.eval(
    "try { risky(-1); 'no-err'; } catch (e) { String(e.message); }",
  )
  assert_true(js_caught.to_string_strict().contains("negative-input-rejected"))

  // Uncaught JS exception -> caught in MoonBit with stack info
  let mut saw_js_err = false
  let _ = rt.eval(
    "function boom() { throw new TypeError('kaboom-42'); } boom();",
    source_url="boom.js",
  ) catch {
    JsException(message~) => {
      assert_true(message.contains("kaboom-42"))
      assert_true(message.contains("boom.js"))
      saw_js_err = true
      Value::undefined(rt)
    }
    err => raise err
  }
  assert_true(saw_js_err)
  rt.close()
}

///|
test "typedarray byteoffset views and zero-copy external bytes" {
  let rt = Runtime::new()
  let backing : Bytes = b"\x10\x20\x30\x40\x50\x60\x70\x80"
  let ext_ab = Value::from_external_bytes(rt, backing)
  rt.global().set("extAb", ext_ab)
  rt.collect_garbage()

  // Sliced Uint8Array with non-zero byteOffset=2, byteLength=4
  let sub_view = rt.eval("new Uint8Array(globalThis.extAb, 2, 4)")
  assert_true(sub_view.is_bytes_view())
  assert_eq(sub_view.to_bytes(), b"\x30\x40\x50\x60")

  // DataView with byteOffset=4, byteLength=3
  let dv = rt.eval("new DataView(globalThis.extAb, 4, 3)")
  assert_true(dv.is_bytes_view())
  assert_eq(dv.to_bytes(), b"\x50\x60\x70")

  // Mutate a sliced TypedArray in-place from a MoonBit callback via copy_into_arg_bytes
  let patch_fn = rt.new_function("patchSlice", ctx => {
    assert_true(ctx.arg_is_bytes_view(0))
    let orig = ctx.arg_bytes(0)
    assert_eq(orig, b"\x01\x02\x03")
    ctx.copy_into_arg_bytes(0, b"\xAA\xBB\xCC")
    ctx.ret_external_bytes(b"\xFE\xED")
  })
  rt.global().set("patchSlice", patch_fn)
  let slice_script =
    #|const raw = new Uint8Array([9, 1, 2, 3, 8]);
    #|const mid = raw.subarray(1, 4);
    #|const retAb = patchSlice(mid);
    #|const retView = new Uint8Array(retAb);
    #|`${raw[0]},${raw[1]},${raw[2]},${raw[3]},${raw[4]}|${retView[0]},${retView[1]}`
  let check_sum = rt.eval(slice_script)
  assert_eq(check_sum.to_string_strict(), "9,170,187,204,8|254,237")
  rt.collect_garbage()
  rt.close()
}

///|
test "ordinal namespace integer fast lane and deterministic release" {
  let rt = Runtime::new()

  // 1. Ordinal-indexed host namespace dispatch
  rt.install_namespace("$host", ["add", "greet", "makePair"], slot=4, (
    slot,
    ordinal,
    ctx,
  ) => {
    assert_eq(slot, 4)
    match ordinal {
      0 => ctx.ret_int(ctx.arg_int(0) + ctx.arg_int(1))
      1 => ctx.ret_string("hi:\{ctx.arg_string(0)}")
      2 => {
        let sub_rt = ctx.runtime()
        let o = sub_rt.new_object()
        o.set("a", ctx.arg_int(0))
        o.set("b", ctx.arg_int(1))
        ctx.ret_value(o)
      }
      _ => raise InvalidArgument(message="unknown ordinal")
    }
  })

  // 2. Zero-allocation scalar integer lane
  rt.install_integers("$int", ["fma", "xorMix"], slot=9, fn(
    slot,
    ordinal,
    a0,
    a1,
    a2,
    _a3,
  ) {
    if slot != 9 {
      return -1
    }
    match ordinal {
      0 => a0 * a1 + a2
      1 => (a0 ^ a1) + a2
      _ => 0
    }
  })

  let bench_script =
    #|let acc = 0;
    #|for (let i = 0; i < 2000; i++) {
    #|  acc = $int.fma(i, 2, $int.xorMix(acc, i, 1));
    #|}
    #|const p = $host.makePair($host.add(10, 32), acc);
    #|`${$host.greet('moonbit')}:${p.a}:${typeof p.b}`
  let res = rt.eval(bench_script)
  assert_eq(res.to_string_strict(), "hi:moonbit:42:number")
  res.release()

  // 3. Deterministic handle release vs cloned root
  let v1 = rt.eval("({ tag: 'ephemeral' })")
  let v2 = v1.clone()
  assert_true(v1.is_valid())
  assert_true(v2.is_valid())
  assert_eq(rt.live_value_count(), 2UL)

  v1.release()
  assert_true(!v1.is_valid())
  assert_true(v2.is_valid())
  assert_eq(rt.live_value_count(), 1UL)
  assert_eq(v2.get("tag").to_string_strict(), "ephemeral")

  v2.release()
  rt.close()
}

///|
test "call_int2 number arrays raw_napi_env and close_hook" {
  let closed_flag : Ref[Int32] = Ref(0)
  let rt = Runtime::new()
  assert_true(rt.raw_napi_env() != 0UL)
  rt.set_close_hook(fn() { closed_flag.val += 1 })

  // Host -> JS zero-box integer invocation (`invoke_integer2`)
  let fn_val = rt.eval("(function(a, b) { return a * 100 + b; })")
  assert_true(fn_val.is_callable())
  assert_eq(fn_val.call_int2(7, 25), 725)
  assert_eq(fn_val.call_int2_or(3, 9, -1), 309)

  // Number array creation & return without JSON serialization
  let nums = Value::from_number_array(rt, [1.5, 2.5, 3.0])
  rt.global().set("nums", nums)
  let plot = rt.new_function("scaleNums", ctx => {
    ctx.ret_number_array([10.0, 20.5, 30.25])
  })
  rt.global().set("scaleNums", plot)
  let sum = rt.eval("nums[0] + nums[1] + scaleNums()[2]").to_double()
  assert_eq(sum, 34.25)

  fn_val.release()
  rt.close()
  assert_eq(closed_flag.val, 1)
  assert_eq(rt.raw_napi_env(), 0UL)
}

///|
test "static napi application module with requireNativeModule promises and napi_wrap gc" {
  let before_finalized = test_wrapped_finalized_count()
  let rt = Runtime::new()
  rt.install_napi_require()
  rt.register_napi_module("DemoNative", test_static_napi_init_ptr())

  let script =
    #|const m1 = requireNativeModule("DemoNative");
    #|const m2 = requireNativeModule("DemoNative");
    #|const sameRef = (m1 === m2);
    #|let hVal = 0;
    #|{
    #|  const h = m1.makeHandle(777);
    #|  hVal = m1.readHandle(h);
    #|}
    #|globalThis.asyncOut = 0;
    #|m1.asyncDouble(21).then((v: number) => { globalThis.asyncOut = v; });
    #|`${sameRef}:${hVal}`
  let sync_res = rt.eval(script, typescript=true).to_string_strict()
  assert_eq(sync_res, "true:777")

  rt.drain_microtasks()
  assert_eq(rt.global().get("asyncOut").to_int(), 42)

  // Background worker pool (`napi_create_async_work` + `wakeup_hook` + `drain_platform_tasks`)
  let wake_count : Ref[Int32] = Ref(0)
  rt.set_wakeup_hook(fn() { wake_count.val += 1 })
  ignore(
    rt.eval(
      "globalThis.workerOut = -1; requireNativeModule('DemoNative').workerCompute(12).then(v => { globalThis.workerOut = v; });",
    ),
  )
  let mut spins = 0
  while (rt.global().get("workerOut").to_int() < 0 || wake_count.val == 0) &&
        spins < 200000 {
    let ran = rt.drain_platform_tasks()
    if ran > 0 {
      rt.drain_microtasks()
    }
    spins += 1
  }
  assert_eq(rt.global().get("workerOut").to_int(), 145)
  assert_true(wake_count.val >= 1)

  // Closing the runtime guarantees all `napi_wrap` native handles run their C finalizers!
  rt.close()
  assert_true(test_wrapped_finalized_count() > before_finalized)
}

///|
test "bytecode introspection textencoder heap telemetry sampling profiler hardened config and cdp" {
  let rt = Runtime::new()

  // 1. Native C++ TextEncoder & TextDecoder extensions
  let utf8_rt = rt
    .eval(
      "const enc = new TextEncoder().encode('MoonBit🚀'); new TextDecoder().decode(enc) + ':' + enc.byteLength;",
    )
    .to_string_strict()
  assert_eq(utf8_rt, "MoonBit🚀:11")

  // 2. Bytecode introspection (`is_bytecode`, `sanity_check`, `prefetch`, `epilogue`)
  let bc = rt.compile_bytecode(
    "const z: number = 99; z + 1;",
    source_url="meta.ts",
    typescript=true,
  )
  let raw = bc.to_bytes()
  assert_true(Bytecode::is_bytecode(raw[:]))
  assert_false(Bytecode::is_bytecode(b"not-hbc-bytes"[:]))
  assert_eq(Bytecode::sanity_check(raw[:]), Ok(()))
  match Bytecode::sanity_check(b"\x00\x01\x02\x03bad"[:]) {
    Err(msg) => assert_true(msg.length() > 0)
    Ok(_) => abort("expected sanity_check failure on invalid bytes")
  }
  Bytecode::prefetch(raw[:])
  let ep = Bytecode::epilogue(raw[:])
  assert_eq(ep.length(), 0)

  // 3. `eval_with_source_map` + `collect_garbage(cause~)` + `reset_timezone_cache` + `cancel_async_timeout`
  let sm_js = b"function mappedAdd(a, b) { return a + b; }\nmappedAdd(19, 23);\n"
  let sm_map = b"{\"version\":3,\"file\":\"bundle.js\",\"sources\":[\"orig.ts\"],\"names\":[],\"mappings\":\"AAAA\"}"
  let sm_val = rt.eval_with_source_map(
    sm_js[:],
    sm_map[:],
    source_url="bundle.js",
  )
  assert_eq(sm_val.to_int(), 42)
  rt.collect_garbage(cause="unit-test")
  rt.reset_timezone_cache()
  let _ = rt.cancel_async_timeout()

  // 4. Heap telemetry (`heap_info` & `heap_info_json`)
  let hi = rt.heap_info(include_expensive=true)
  assert_true(hi.heap_size_bytes > 0UL)
  assert_true(hi.total_allocated_bytes > 0UL)
  let hi_json = rt.heap_info_json()
  assert_true(hi_json.contains("hermes_heapSize"))

  // 5. Statistical CPU Sampling Profiler (Chrome DevTools `.cpuprofile`)
  if is_sampling_profiler_available() {
    rt.enable_sampling_profiler(mean_hz=200.0)
    ignore(
      rt.eval(
        "function busySpin(n) { let s = 0; for (let i = 0; i < n; i++) s += (i & 7); return s; } busySpin(50000);",
      ),
    )
    let profile_json = rt.disable_sampling_profiler_and_dump()
    assert_true(profile_json.contains("\"nodes\""))
  }

  // 6. Hardened config (`enable_eval = false` blocks dynamic `eval` while host `compile_module_function` works!)
  let hard_rt = Runtime::new(config=Config::hardened())
  let eval_blocked = hard_rt
    .eval(
      "try { eval('1 + 1'); 'allowed'; } catch (e) { 'blocked:' + e.name; }",
    )
    .to_string_strict()
  assert_true(eval_blocked.has_prefix("blocked:"))

  // Pure-JS/TS HMR scoped module factory: re-declaring top-level `const`/`let`/`interface`
  // across HMR updates never collides on `globalThis`, preserves 1:1 line numbers, and handles trailing `//`!
  let mod_v1 =
    #|interface State { step: number }
    #|const stepVal: State = { step: 10 };
    #|exports.render = () => stepVal.step;
    #|// trailing single-line comment without newline
  let mod_v2 =
    #|interface State { step: number }
    #|const stepVal: State = { step: 42 };
    #|if (hot && hot.prev) { exports.disposed = hot.prev; }
    #|exports.render = () => stepVal.step;
    #|// updated HMR version
  let fn_v1 = hard_rt.compile_module_function(
    mod_v1,
    source_url="file:///src/Counter.ts",
    typescript=true,
  )
  let exports_v1 = hard_rt.new_object()
  let undef = Value::undefined(hard_rt)
  ignore(fn_v1.call(args=[undef, exports_v1, undef, undef]))
  assert_eq(exports_v1.get("render").call().to_int(), 10)

  let fn_v2 = hard_rt.compile_module_function(
    mod_v2,
    source_url="file:///src/Counter.ts",
    typescript=true,
  )
  let exports_v2 = hard_rt.new_object()
  let hot_ctx = hard_rt.new_object()
  hot_ctx.set("prev", "cleaned-v1")
  ignore(fn_v2.call(args=[undef, exports_v2, undef, hot_ctx]))
  assert_eq(exports_v2.get("render").call().to_int(), 42)
  assert_eq(exports_v2.get("disposed").to_string_strict(), "cleaned-v1")
  hard_rt.close()

  // 7. Chrome DevTools Protocol (`CdpSession` + `CdpState` + `.heapsnapshot`)
  if is_debugger_available() {
    let cdp_msgs : Array[String] = []
    let cdp = CdpSession::new(rt, fn(m) { cdp_msgs.push(m) })
    ignore(
      rt.eval(
        "globalThis.dbgVal = 41;",
        source_url="file:///app/debug_target.js",
      ),
    )
    cdp.handle_command(
      "{\"id\":101,\"method\":\"Runtime.evaluate\",\"params\":{\"expression\":\"globalThis.dbgVal + 1\",\"returnByValue\":true}}",
    )
    ignore(cdp.service_tasks())
    ignore(rt.drain_platform_tasks())
    let mut saw_eval_42 = false
    let mut saw_script_parsed = false
    for m in cdp_msgs {
      if m.contains("\"id\":101") && m.contains("42") {
        saw_eval_42 = true
      }
      if m.contains("Debugger.scriptParsed") && m.contains("debug_target.js") {
        saw_script_parsed = true
      }
    }
    assert_true(saw_eval_42)
    assert_true(saw_script_parsed)

    // Set breakpoint, extract `CdpState`, close session, and re-hydrate on a fresh Runtime!
    cdp.handle_command(
      "{\"id\":102,\"method\":\"Debugger.setBreakpointByUrl\",\"params\":{\"lineNumber\":0,\"url\":\"file:///app/reload.js\"}}",
    )
    ignore(cdp.service_tasks())
    let saved_state = cdp.extract_state()
    cdp.close()
    assert_true(cdp.is_closed())

    let rt_reloaded = Runtime::new(config={
      ..Config::default(),
      enable_jit: false,
    })
    let reload_msgs : Array[String] = []
    let cdp2 = CdpSession::new(
      rt_reloaded,
      fn(m) { reload_msgs.push(m) },
      state=saved_state,
    )
    cdp2.handle_command(
      "{\"id\":201,\"method\":\"Runtime.evaluate\",\"params\":{\"expression\":\"6 * 7\"}}",
    )
    ignore(cdp2.service_tasks())
    let mut saw_reload_42 = false
    for m in reload_msgs {
      if m.contains("\"id\":201") && m.contains("42") {
        saw_reload_42 = true
      }
    }
    assert_true(saw_reload_42)
    cdp2.close()

    // Memory-instrumented `.heapsnapshot`
    let snap = rt_reloaded.create_heap_snapshot()
    assert_true(snap.contains("\"snapshot\""))
    rt_reloaded.close()
  } else {
    let mut got_unsupported = false
    try {
      let cdp = CdpSession::new(rt, fn(_m) { () })
      cdp.close()
    } catch {
      Unsupported(_) => got_unsupported = true
      e => raise e
    }
    assert_true(got_unsupported)
  }

  rt.close()
}

///|
test "multithreaded Worker structuredClone SerializedValue crypto performance timers and console" {
  let rt = Runtime::new()

  // 1. Built-in `console` -> zero-transcode UTF-16LE `set_console_hook`
  let logs : Array[(ConsoleLevel, String)] = []
  rt.set_console_hook(fn(lv, msg) { logs.push((lv, msg)) })
  ignore(rt.eval("console.log('hello', 42); console.warn('careful 🚀');"))
  assert_eq(logs, [(Log, "hello 42"), (Warn, "careful 🚀")])

  // 2. OS CSPRNG `crypto.getRandomValues` & `crypto.randomUUID` + `performance.now` + `atob`/`btoa`
  let std_src =
    #|const u = crypto.randomUUID();
    #|const bytes = new Uint8Array(32);
    #|crypto.getRandomValues(bytes);
    #|let nonZero = 0;
    #|for (const b of bytes) if (b !== 0) nonZero++;
    #|let floatRejected = false;
    #|try { crypto.getRandomValues(new Float32Array(4)); } catch { floatRejected = true; }
    #|const t0 = performance.now();
    #|const b64 = atob(btoa("hermes-std"));
    #|`${u.length}:${u[14]}:${nonZero > 0}:${floatRejected}:${t0 >= 0}:${performance.timeOrigin > 0}:${b64}`
  let std_check = rt.eval(std_src).to_string_strict()
  assert_eq(std_check, "36:4:true:true:true:true:hermes-std")

  // 3. Native C++ `structuredClone` (cyclic graphs + Map/Set + zero-copy ArrayBuffer transfer!)
  let sc_src =
    #|const ab = new Uint8Array([10, 20, 30, 40]).buffer;
    #|const node = { name: "root", map: new Map([["k", 99]]), buf: ab };
    #|node.self = node;
    #|const cloned = structuredClone(node, { transfer: [ab] });
    #|const view = new Uint8Array(cloned.buf);
    #|`${ab.byteLength}:${view[0]},${view[3]}:${cloned.self === cloned}:${cloned.map.get("k")}`
  let sc_check = rt.eval(sc_src).to_string_strict()
  assert_eq(sc_check, "0:10,40:true:99")

  // 4. Cross-Runtime `@HermesRuntime.SerializedValue` (reusable clone + zero-copy transfer across VMs!)
  let rt2 = Runtime::new()
  let src_val = rt.eval("({ title: 'cross-vm', items: new Set([1, 2, 3]) })")
  let ser = rt.serialize(src_val)
  let dst_a = rt2.deserialize(ser)
  let dst_b = rt2.deserialize(ser)
  rt2.global().set("a", dst_a)
  rt2.global().set("b", dst_b)
  assert_eq(
    rt2
    .eval("`${a.title}:${a.items.has(2)}:${b.items.size}:${a !== b}`")
    .to_string_strict(),
    "cross-vm:true:3:true",
  )

  let xfer_ab = rt.eval("new Uint8Array([7, 8, 9]).buffer")
  let xfer_ser = rt.serialize(xfer_ab, transfer=[xfer_ab])
  let xfer_in_rt2 = rt2.deserialize(xfer_ser)
  rt2.global().set("xab", xfer_in_rt2)
  assert_eq(rt2.eval("new Uint8Array(xab)[1]").to_int(), 8)
  rt2.close()

  // 5. Event-loop timers (`setImmediate`, `setTimeout`, `setInterval`, `clear_timers`)
  let timer_src =
    #|globalThis.timerLog = [];
    #|setImmediate((x) => timerLog.push("imm:" + x), 1);
    #|setTimeout(() => timerLog.push("to"), 5);
    #|const iv = setInterval(() => {
    #|  timerLog.push("iv");
    #|  if (timerLog.length >= 4) clearInterval(iv);
    #|}, 3);
    #|setTimeout(() => timerLog.push("never-after-clear"), 5000);
  ignore(rt.eval(timer_src))
  let mut spins = 0
  while rt.eval("timerLog.length").to_int() < 4 && spins < 300000 {
    if rt.drain_platform_tasks() > 0 {
      rt.drain_microtasks()
    }
    spins += 1
  }
  assert_true(
    rt
    .eval(
      "timerLog.includes('imm:1') && timerLog.includes('to') && timerLog.includes('iv')",
    )
    .to_bool(),
  )
  rt.clear_timers()

  // 6. Native multithreaded `globalThis.Worker` (`.hbc` bytecode Worker + zero-copy ArrayBuffer transfer!)
  let worker_hbc = rt.compile_bytecode(
    "globalThis.onmessage = function(buf) { const u8 = new Uint8Array(buf); u8[0] += 100; postMessage(buf, [buf]); };",
    source_url="worker.js",
  )
  rt.global().set("workerHbc", Value::from_bytes(rt, worker_hbc.to_bytes()))
  let worker_src =
    #|globalThis.workerReply = -1;
    #|const w = new Worker(globalThis.workerHbc);
    #|w.onmessage = (resBuf) => {
    #|  globalThis.workerReply = new Uint8Array(resBuf)[0];
    #|  w.terminate();
    #|};
    #|const sendAb = new Uint8Array([42, 1, 2]).buffer;
    #|w.postMessage(sendAb, [sendAb]);
    #|globalThis.sentDetached = (sendAb.byteLength === 0);
  ignore(rt.eval(worker_src))
  assert_true(rt.global().get("sentDetached").to_bool())
  spins = 0
  while rt.global().get("workerReply").to_int() < 0 && spins < 500000 {
    if rt.drain_platform_tasks() > 0 {
      rt.drain_microtasks()
    }
    spins += 1
  }
  assert_eq(rt.global().get("workerReply").to_int(), 142)

  rt.close()

  // 7. Named `SHUnit` registry (`register_sh_unit_ptr`, `has_sh_unit`, `registered_sh_units`, `Runtime::eval_sh_unit`)
  assert_true(!has_sh_unit("missing_unit"))
  let rt_sh1 = Runtime::new(config=Config::watchos())
  let mut caught_missing_sh = false
  ignore(rt_sh1.eval_sh_unit("missing_unit")) catch {
    InvalidArgument(_) => caught_missing_sh = true
    _ => ()
  }
  assert_true(caught_missing_sh)
  let sh_ptr = test_shunit_creator_ptr()
  if sh_ptr != 0UL {
    register_sh_unit_ptr("mbt_test_shunit", sh_ptr)
    assert_true(has_sh_unit("mbt_test_shunit"))
    assert_true(registered_sh_units().contains("mbt_test_shunit"))
    assert_eq(
      rt_sh1.eval_sh_unit("mbt_test_shunit").to_string_strict(),
      "shunit#1@init:0",
    )
    rt_sh1.close()

    // After `rt_sh1.close()`, the same static `SHUnit` can be initialized in a fresh `Runtime`!
    let rt_sh2 = Runtime::new(config=Config::watchos())
    assert_eq(
      rt_sh2.eval_sh_unit("mbt_test_shunit").to_string_strict(),
      "shunit#1@init:0",
    )
    rt_sh2.close()
  } else {
    rt_sh1.close()
  }
}

///|
test "zero-copy BytesView and Float32Array fast-lane transfers across Value and CallContext" {
  let rt = Runtime::new()
  let setup_js =
    #|globalThis.rawAb = new ArrayBuffer(64);
    #|globalThis.u8View = new Uint8Array(rawAb, 8, 12);
    #|globalThis.dvView = new DataView(rawAb, 4, 16);
    #|globalThis.f32View = new Float32Array(rawAb, 16, 6);
    #|globalThis.emptyAb = new ArrayBuffer(0);
    #|globalThis.plainObj = { a: 1 };
    #|globalThis.u8View[0] = 0xAA;
    #|globalThis.u8View[1] = 0xBB;
  ignore(rt.eval(setup_js))

  let g = rt.global()
  let u8 = g.get("u8View")
  let dv = g.get("dvView")
  let f32 = g.get("f32View")
  let empty_ab = g.get("emptyAb")
  let plain_obj = g.get("plainObj")

  assert_eq(u8.byte_length(), 12)
  assert_eq(dv.byte_length(), 16)
  assert_eq(f32.byte_length(), 24)
  assert_eq(empty_ab.byte_length(), 0)

  let (u8_ptr, u8_len) = u8.bytes_raw_view()
  let (dv_ptr, dv_len) = dv.bytes_raw_view()
  let (_empty_ptr, empty_len) = empty_ab.bytes_raw_view()
  assert_true(u8_ptr != 0UL)
  assert_eq(u8_len, 12)
  assert_eq(dv_len, 16)
  assert_eq(u8_ptr, dv_ptr + 4UL)
  assert_eq(empty_len, 0)

  // Write a BytesView slice (`"draw-batch"`) into `u8View` at `dst_offset=2`
  let payload = b"hello-draw-batch"
  let slice = payload[6:16]
  assert_eq(u8.write_into_bytes(slice, dst_offset=2), 10)
  let dst_bytes : FixedArray[Byte] = FixedArray::make(12, b'\x00')
  assert_eq(u8.read_bytes_into(dst_bytes), 12)
  assert_eq(dst_bytes[0], b'\xAA')
  assert_eq(dst_bytes[1], b'\xBB')
  assert_eq(dst_bytes[2], b'd')
  assert_eq(dst_bytes[11], b'h')

  // Partial read into offset of reusable FixedArray[Byte]
  let scratch : FixedArray[Byte] = FixedArray::make(8, b'\x00')
  assert_eq(
    u8.read_bytes_into(scratch, dst_offset=3, src_offset=7, byte_len=5),
    5,
  )
  assert_eq(scratch[3], b'b')
  assert_eq(scratch[7], b'h')

  // Write & read IEEE-754 float32 samples across sub-sliced Float32Array
  let pcm_out : FixedArray[Float] = [
    (0.0 : Float),
    (-0.5 : Float),
    (0.25 : Float),
    (1.0 : Float),
    (-1.0 : Float),
    (3.5 : Float),
  ]
  assert_eq(f32.write_f32_into(pcm_out), 6)
  let pcm_in : FixedArray[Float] = FixedArray::make(6, (0.0 : Float))
  assert_eq(f32.read_f32_into(pcm_in), 6)
  for i = 0; i < 6; i = i + 1 {
    assert_eq(pcm_in[i], pcm_out[i])
  }
  assert_eq(
    rt
    .eval("f32View[0] + ',' + f32View[1] + ',' + f32View[2] + ',' + f32View[5]")
    .to_string_strict(),
    "0,-0.5,0.25,3.5",
  )

  // CallContext host callback exercising arg_bytes_raw_view, write_into_arg_bytes, read_arg_bytes_into,
  // write_f32_into_arg, and read_arg_f32_into
  let cb = rt.new_function("fastTransfer", ctx => {
    let (_p0, l0) = ctx.arg_bytes_raw_view(0)
    assert_eq(l0, 12)
    let cmd_buf : FixedArray[Byte] = FixedArray::make(4, b'\x00')
    assert_eq(ctx.read_arg_bytes_into(0, cmd_buf, src_offset=2, byte_len=4), 4)
    assert_eq(cmd_buf[0], b'd')
    assert_eq(cmd_buf[3], b'w')

    let patch = b"XYZW"
    assert_eq(ctx.write_into_arg_bytes(0, patch[1:3], dst_offset=0), 2)

    let audio_in : FixedArray[Float] = FixedArray::make(4, (0.0 : Float))
    assert_eq(ctx.read_arg_f32_into(1, audio_in, src_byte_offset=4, count=3), 3)
    assert_eq(audio_in[0], (-0.5 : Float))
    assert_eq(audio_in[1], (0.25 : Float))
    assert_eq(audio_in[2], (1.0 : Float))

    let audio_out : FixedArray[Float] = [(2.25 : Float), (-0.75 : Float)]
    assert_eq(ctx.write_f32_into_arg(1, audio_out, dst_byte_offset=16), 2)
    ctx.ret_int(l0)
  })
  g.set("fastTransfer", cb)
  assert_eq(rt.eval("fastTransfer(u8View, f32View)").to_int(), 12)
  assert_eq(
    rt
    .eval("u8View[0] + ',' + u8View[1] + ',' + f32View[4] + ',' + f32View[5]")
    .to_string_strict(),
    "89,90,2.25,-0.75",
  )

  // Bounds & type error guards
  let mut caught_oob = false
  ignore(u8.write_into_bytes(payload[0:4], dst_offset=10)) catch {
    InvalidArgument(_) => caught_oob = true
    _ => ()
  }
  assert_true(caught_oob)

  let mut caught_neg = false
  ignore(f32.read_f32_into(pcm_in, src_byte_offset=-4)) catch {
    InvalidArgument(_) => caught_neg = true
    _ => ()
  }
  assert_true(caught_neg)

  let mut caught_type = false
  ignore(plain_obj.bytes_raw_view()) catch {
    TypeError(_) => caught_type = true
    _ => ()
  }
  assert_true(caught_type)

  let err_js =
    #|(() => { try { fastTransfer({}, f32View); return "NOERR"; } catch (e) { return e.message; } })()
  let cb_err = rt.eval(err_js).to_string_strict()
  assert_true(cb_err.contains("arg_bytes_raw_view"))

  rt.close()
}

///|
#borrow(rt)
extern "C" fn wbtest_ensure_web_byte_primitives(rt : RuntimeBox) -> Unit = "mbt_hermes_ensure_web_byte_primitives"

///|
test "builtin globals audit and native C11 web byte primitives" {
  // 1. Audit all built-in globals natively present on a fresh Runtime
  let rt = Runtime::new()
  let audit_js =
    #|JSON.stringify({
    #|  structuredClone: typeof structuredClone,
    #|  cryptoRng: typeof crypto?.getRandomValues,
    #|  cryptoUuid: typeof crypto?.randomUUID,
    #|  perfNow: typeof performance?.now,
    #|  perfOrigin: typeof performance?.timeOrigin,
    #|  consoleLog: typeof console?.log,
    #|  timers: [typeof setTimeout, typeof clearTimeout, typeof setInterval, typeof clearInterval, typeof setImmediate, typeof clearImmediate],
    #|  worker: typeof Worker,
    #|  textEncoder: typeof TextEncoder,
    #|  textDecoder: typeof TextDecoder,
    #|  atob: typeof atob,
    #|  btoa: typeof btoa,
    #|  queueMicrotask: typeof queueMicrotask,
    #|  u8FromBase64: typeof Uint8Array.fromBase64,
    #|  u8ToBase64: typeof Uint8Array.prototype.toBase64,
    #|  u8FromHex: typeof Uint8Array.fromHex,
    #|  u8ToHex: typeof Uint8Array.prototype.toHex
    #|})
  let audit_val = rt.eval(audit_js)
  let audit_json = audit_val.to_string_strict()
  audit_val.release()
  assert_true(audit_json.contains("\"structuredClone\":\"function\""))
  assert_true(audit_json.contains("\"cryptoRng\":\"function\""))
  assert_true(audit_json.contains("\"cryptoUuid\":\"function\""))
  assert_true(audit_json.contains("\"perfNow\":\"function\""))
  assert_true(audit_json.contains("\"perfOrigin\":\"number\""))
  assert_true(audit_json.contains("\"consoleLog\":\"function\""))
  assert_true(audit_json.contains("\"worker\":\"function\""))
  assert_true(audit_json.contains("\"textEncoder\":\"function\""))
  assert_true(audit_json.contains("\"textDecoder\":\"function\""))
  assert_true(audit_json.contains("\"atob\":\"function\""))
  assert_true(audit_json.contains("\"btoa\":\"function\""))
  assert_true(audit_json.contains("\"queueMicrotask\":\"function\""))
  assert_true(audit_json.contains("\"u8FromBase64\":\"function\""))
  assert_true(audit_json.contains("\"u8ToBase64\":\"function\""))
  assert_true(audit_json.contains("\"u8FromHex\":\"function\""))
  assert_true(audit_json.contains("\"u8ToHex\":\"function\""))
  assert_eq(rt.live_value_count(), 0UL)
  rt.close()

  // 2. Delete VM-supplied web/byte primitives and install pure C11 fallbacks on define-if-missing path
  let rt_c11 = Runtime::new()
  let delete_js =
    #|delete Uint8Array.fromBase64;
    #|delete Uint8Array.fromHex;
    #|delete Uint8Array.prototype.toBase64;
    #|delete Uint8Array.prototype.toHex;
    #|delete globalThis.atob;
    #|delete globalThis.btoa;
    #|delete globalThis.TextEncoder;
    #|delete globalThis.TextDecoder;
    #|delete globalThis.queueMicrotask;
    #|globalThis.__keepSentinel = "intact";
    #|typeof Uint8Array.fromBase64 + ":" + typeof globalThis.TextEncoder + ":" + typeof globalThis.queueMicrotask;
  let deleted = rt_c11.eval(delete_js)
  assert_eq(deleted.to_string_strict(), "undefined:undefined:undefined")
  deleted.release()

  wbtest_ensure_web_byte_primitives(rt_c11.0)
  keep_alive_rt(rt_c11.0)

  let c11_js =
    #|const b1 = Uint8Array.fromBase64(" S G V s \n b G 8 = ");
    #|const b2 = Uint8Array.fromBase64("SGVsbG8");
    #|const subBacking = new Uint8Array([9, 72, 101, 108, 108, 111, 9]);
    #|const subU8 = new Uint8Array(subBacking.buffer, 1, 5);
    #|const h1 = Uint8Array.fromHex(" de ad \n BE EF ");
    #|const subHexBacking = new Uint8Array([1, 0xde, 0xad, 2]);
    #|const subHexU8 = new Uint8Array(subHexBacking.buffer, 1, 2);
    #|function errKind(fn) { try { fn(); return "NO_ERR"; } catch (e) { return e.name; } }
    #|const enc = new TextEncoder();
    #|const encoded = enc.encode("Hi🚀");
    #|const intoBuf = new Uint8Array(5);
    #|const intoRes = enc.encodeInto("Hi🚀", intoBuf);
    #|const dec = new TextDecoder("UTF-8");
    #|const decBom = new TextDecoder("utf8", { ignoreBOM: true });
    #|const decFatal = new TextDecoder("utf-8", { fatal: true });
    #|const dv = new DataView(new Uint8Array([0x41, 0x42, 0x43]).buffer, 1, 2);
    #|globalThis.__qmDone = 0;
    #|queueMicrotask(() => { globalThis.__qmDone = 99; });
    #|JSON.stringify({
    #|  b1: Array.from(b1),
    #|  b2: Array.from(b2),
    #|  toB64: subU8.toBase64(),
    #|  b64Bad: errKind(() => Uint8Array.fromBase64("!!!")),
    #|  b64Odd: errKind(() => Uint8Array.fromBase64("A")),
    #|  b64PadMid: errKind(() => Uint8Array.fromBase64("SG=s")),
    #|  h1: Array.from(h1),
    #|  toHex: subHexU8.toHex(),
    #|  hexOdd: errKind(() => Uint8Array.fromHex("abc")),
    #|  hexBad: errKind(() => Uint8Array.fromHex("zzzz")),
    #|  atobOk: atob(" a G k = "),
    #|  atobBad: errKind(() => atob("!!!")),
    #|  btoaOk: btoa("Hello"),
    #|  btoaLatin1Max: btoa("\xFF"),
    #|  btoaHi: errKind(() => btoa("\u0100")),
    #|  encName: enc.encoding,
    #|  encLen: encoded.byteLength,
    #|  encInto: intoRes,
    #|  intoBytes: [intoBuf[0], intoBuf[1]],
    #|  decEmpty: dec.decode(),
    #|  decBytes: dec.decode(encoded),
    #|  decBomSkip: dec.decode(new Uint8Array([0xEF, 0xBB, 0xBF, 0x5A])),
    #|  decBomKeepLen: decBom.decode(new Uint8Array([0xEF, 0xBB, 0xBF, 0x5A])).length,
    #|  decDataView: dec.decode(dv),
    #|  decLossy: dec.decode(new Uint8Array([0xFF])) === "\uFFFD",
    #|  decFatalErr: errKind(() => decFatal.decode(new Uint8Array([0xFF]))),
    #|  qmtErr: errKind(() => queueMicrotask(123)),
    #|  sentinel: globalThis.__keepSentinel,
    #|  cryptoAlive: typeof crypto.getRandomValues === "function"
    #|});
  let c11_val = rt_c11.eval(c11_js)
  let c11_json = c11_val.to_string_strict()
  c11_val.release()
  assert_true(c11_json.contains("\"b1\":[72,101,108,108,111]"))
  assert_true(c11_json.contains("\"b2\":[72,101,108,108,111]"))
  assert_true(c11_json.contains("\"toB64\":\"SGVsbG8=\""))
  assert_true(c11_json.contains("\"b64Bad\":\"TypeError\""))
  assert_true(c11_json.contains("\"b64Odd\":\"TypeError\""))
  assert_true(c11_json.contains("\"b64PadMid\":\"TypeError\""))
  assert_true(c11_json.contains("\"h1\":[222,173,190,239]"))
  assert_true(c11_json.contains("\"toHex\":\"dead\""))
  assert_true(c11_json.contains("\"hexOdd\":\"TypeError\""))
  assert_true(c11_json.contains("\"hexBad\":\"TypeError\""))
  assert_true(c11_json.contains("\"atobOk\":\"hi\""))
  assert_true(c11_json.contains("\"atobBad\":\"Error\""))
  assert_true(c11_json.contains("\"btoaOk\":\"SGVsbG8=\""))
  assert_true(c11_json.contains("\"btoaLatin1Max\":\"/w==\""))
  assert_true(c11_json.contains("\"btoaHi\":\"Error\""))
  assert_true(c11_json.contains("\"encName\":\"utf-8\""))
  assert_true(c11_json.contains("\"encLen\":6"))
  assert_true(c11_json.contains("\"encInto\":{\"read\":2,\"written\":2}"))
  assert_true(c11_json.contains("\"intoBytes\":[72,105]"))
  assert_true(c11_json.contains("\"decEmpty\":\"\""))
  assert_true(c11_json.contains("\"decBytes\":\"Hi🚀\""))
  assert_true(c11_json.contains("\"decBomSkip\":\"Z\""))
  assert_true(c11_json.contains("\"decBomKeepLen\":2"))
  assert_true(c11_json.contains("\"decDataView\":\"BC\""))
  assert_true(c11_json.contains("\"decLossy\":true"))
  assert_true(c11_json.contains("\"decFatalErr\":\"TypeError\""))
  assert_true(c11_json.contains("\"qmtErr\":\"TypeError\""))
  assert_true(c11_json.contains("\"sentinel\":\"intact\""))
  assert_true(c11_json.contains("\"cryptoAlive\":true"))

  rt_c11.drain_microtasks()
  let qm_v = rt_c11.global().get("__qmDone")
  assert_eq(qm_v.to_int(), 99)
  qm_v.release()

  // Verify define-if-missing does not clobber custom existing global
  let custom_v = rt_c11.eval("globalThis.atob = () => 'custom';")
  custom_v.release()
  wbtest_ensure_web_byte_primitives(rt_c11.0)
  keep_alive_rt(rt_c11.0)
  let custom_chk = rt_c11.eval("atob('AA==')")
  assert_eq(custom_chk.to_string_strict(), "custom")
  custom_chk.release()
  assert_eq(rt_c11.live_value_count(), 0UL)
  rt_c11.close()
}

///|
test "define_data_property and define_lazy_property semantics recovery recursion guard and zero leaks" {
  let rt = Runtime::new()

  // 1. define_data_property on global & nested target with descriptor flags
  let ro_val = Value::from_int(rt, 123)
  rt.define_data_property(
    "fixedGlobal",
    ro_val,
    writable=false,
    enumerable=true,
    configurable=false,
  )
  ro_val.release()

  let sub_obj = rt.new_object()
  let g = rt.global()
  g.set("holder", sub_obj)
  let sub_v = Value::from_string(rt, "sub-ok")
  rt.define_data_property(
    target=sub_obj,
    "tag",
    sub_v,
    writable=true,
    enumerable=false,
    configurable=true,
  )
  sub_v.release()
  sub_obj.release()
  g.release()

  let desc_js =
    #|const d1 = Object.getOwnPropertyDescriptor(globalThis, "fixedGlobal");
    #|const d2 = Object.getOwnPropertyDescriptor(globalThis.holder, "tag");
    #|let strictRoErr = false;
    #|try { (() => { "use strict"; globalThis.fixedGlobal = 456; })(); } catch { strictRoErr = true; }
    #|JSON.stringify({ v1: fixedGlobal, w1: d1.writable, e1: d1.enumerable, c1: d1.configurable, ro: strictRoErr, v2: holder.tag, w2: d2.writable, e2: d2.enumerable, c2: d2.configurable });
  let desc_res = rt.eval(desc_js)
  let desc_json = desc_res.to_string_strict()
  desc_res.release()
  assert_true(desc_json.contains("\"v1\":123"))
  assert_true(desc_json.contains("\"w1\":false"))
  assert_true(desc_json.contains("\"e1\":true"))
  assert_true(desc_json.contains("\"c1\":false"))
  assert_true(desc_json.contains("\"ro\":true"))
  assert_true(desc_json.contains("\"v2\":\"sub-ok\""))
  assert_true(desc_json.contains("\"w2\":true"))
  assert_true(desc_json.contains("\"e2\":false"))
  assert_true(desc_json.contains("\"c2\":true"))

  // Redefining non-configurable property fails cleanly without crashing
  let mut caught_redef = false
  let nv = Value::from_int(rt, 999)
  rt.define_data_property("fixedGlobal", nv) catch {
    JsException(_) => caught_redef = true
    _ => ()
  }
  nv.release()
  assert_true(caught_redef)

  // Non-object target raises TypeError
  let mut caught_non_obj = false
  let bad_target = Value::from_int(rt, 7)
  let dummy_val = Value::from_int(rt, 8)
  rt.define_data_property(target=bad_target, "x", dummy_val) catch {
    TypeError(_) => caught_non_obj = true
    _ => ()
  }
  bad_target.release()
  dummy_val.release()
  assert_true(caught_non_obj)

  // 2. define_lazy_property: 0 inits before read, 1 init on 1st read, data property afterward
  let lazy_count : Ref[Int32] = Ref(0)
  rt.define_lazy_property("lazySvc", r => {
    lazy_count.val += 1
    let obj = r.new_object()
    obj.set("token", "mat-" + lazy_count.val.to_string())
    obj
  })
  assert_eq(lazy_count.val, 0)

  let pre_js =
    #|const inGlobal = ("lazySvc" in globalThis);
    #|const inKeys = Object.keys(globalThis).includes("lazySvc");
    #|const preDesc = Object.getOwnPropertyDescriptor(globalThis, "lazySvc");
    #|JSON.stringify({ inGlobal, inKeys, hasGet: typeof preDesc.get === "function", hasVal: "value" in preDesc });
  let pre_check = rt.eval(pre_js)
  let pre_json = pre_check.to_string_strict()
  pre_check.release()
  assert_eq(lazy_count.val, 0)
  assert_true(pre_json.contains("\"inGlobal\":true"))
  assert_true(pre_json.contains("\"inKeys\":false"))
  assert_true(pre_json.contains("\"hasGet\":true"))
  assert_true(pre_json.contains("\"hasVal\":false"))

  let reads_js =
    #|const a = globalThis.lazySvc;
    #|const b = globalThis.lazySvc;
    #|const c = globalThis.lazySvc;
    #|const postDesc = Object.getOwnPropertyDescriptor(globalThis, "lazySvc");
    #|JSON.stringify({ tok: a.token, sameAB: a === b, sameAC: a === c, hasVal: "value" in postDesc, hasGet: "get" in postDesc, writable: postDesc.writable, enumerable: postDesc.enumerable, configurable: postDesc.configurable });
  let reads_val = rt.eval(reads_js)
  let reads_json = reads_val.to_string_strict()
  reads_val.release()
  assert_eq(lazy_count.val, 1)
  assert_true(reads_json.contains("\"tok\":\"mat-1\""))
  assert_true(reads_json.contains("\"sameAB\":true"))
  assert_true(reads_json.contains("\"sameAC\":true"))
  assert_true(reads_json.contains("\"hasVal\":true"))
  assert_true(reads_json.contains("\"hasGet\":false"))
  assert_true(reads_json.contains("\"writable\":true"))
  assert_true(reads_json.contains("\"enumerable\":false"))
  assert_true(reads_json.contains("\"configurable\":true"))

  // 3. Nested target object with enumerable = true
  let mod_target = rt.new_object()
  let nested_hits : Ref[Int32] = Ref(0)
  rt.define_lazy_property(target=mod_target, "api", enumerable=true, r => {
    nested_hits.val += 1
    Value::from_int(r, 777)
  })
  let g2 = rt.global()
  g2.set("modTarget", mod_target)
  g2.release()
  mod_target.release()
  assert_eq(nested_hits.val, 0)
  let enum_v = rt.eval(
    "Object.keys(modTarget).join(',') + ':' + modTarget.api + ':' + modTarget.api",
  )
  assert_eq(enum_v.to_string_strict(), "api:777:777")
  enum_v.release()
  assert_eq(nested_hits.val, 1)

  // 4. Error in init converts to JS Error cleanly, leaves property unmaterialized, and recovers on retry
  let fail_flag : Ref[Bool] = Ref(true)
  let retry_hits : Ref[Int32] = Ref(0)
  rt.define_lazy_property("flakyLazy", r => {
    retry_hits.val += 1
    if fail_flag.val {
      raise InvalidArgument(message="lazy-boom-\{retry_hits.val}")
    }
    Value::from_string(r, "recovered-\{retry_hits.val}")
  })
  let try1 = rt.eval(
    "try { globalThis.flakyLazy; 'NOERR'; } catch (e) { e.name + ':' + e.message; }",
  )
  assert_eq(try1.to_string_strict(), "Error:lazy-boom-1")
  try1.release()
  assert_eq(retry_hits.val, 1)
  fail_flag.val = false
  let try2 = rt.eval("globalThis.flakyLazy + '|' + globalThis.flakyLazy")
  assert_eq(try2.to_string_strict(), "recovered-2|recovered-2")
  try2.release()
  assert_eq(retry_hits.val, 2)

  // 5. Recursive self-access guard inside init
  let rec_guard : Ref[Bool] = Ref(true)
  rt.define_lazy_property("selfRef", r => {
    if rec_guard.val {
      ignore(r.eval("globalThis.selfRef"))
    }
    Value::from_int(r, 88)
  })
  let rec_try = rt.eval(
    "try { globalThis.selfRef; 'NOERR'; } catch (e) { e.message; }",
  )
  assert_true(rec_try.to_string_strict().contains("recursive"))
  rec_try.release()
  rec_guard.val = false
  let rec_ok = rt.eval("globalThis.selfRef")
  assert_eq(rec_ok.to_int(), 88)
  rec_ok.release()

  // 6. Pre-read JS assignment overrides property without running init
  let pre_write_calls : Ref[Int32] = Ref(0)
  rt.define_lazy_property("preAssigned", r => {
    pre_write_calls.val += 1
    Value::from_int(r, -1)
  })
  let pa_v = rt.eval("globalThis.preAssigned = 321; globalThis.preAssigned;")
  assert_eq(pa_v.to_int(), 321)
  pa_v.release()
  assert_eq(pre_write_calls.val, 0)

  // 7. Unmaterialized lazy property disposed cleanly on rt.close()
  let dead_calls : Ref[Int32] = Ref(0)
  rt.define_lazy_property("neverRead", r => {
    dead_calls.val += 1
    Value::from_int(r, 1)
  })
  assert_eq(rt.live_value_count(), 0UL)
  rt.close()
  assert_eq(dead_calls.val, 0)
}

///|
#borrow(path_utf8)
extern "C" fn wbtest_read_file_bytes(path_utf8 : Bytes) -> Bytes = "mbt_hermes_read_file_bytes"

///|
extern "C" fn wbtest_sleep_ms(ms : Int32) -> Unit = "mbt_hermes_sleep_ms"

///|
fn wbtest_find_effect_file(rel : String) -> Bytes? {
  for prefix in ["../mbt-effect/", "../../mbt-effect/"] {
    let raw = wbtest_read_file_bytes(@utf8.encode(prefix + rel))
    if raw.length() > 0 {
      return Some(raw)
    }
  }
  None
}

///|
fn wbtest_drain_all(
  rt : Runtime,
  max_wait_ms~ : Int32 = 5000,
) -> Unit raise HermesError {
  rt.drain_microtasks()
  let mut waited = 0
  while rt.has_pending_async_work() && waited < max_wait_ms {
    let ran = rt.drain_platform_tasks()
    rt.drain_microtasks()
    if ran == 0 && rt.has_pending_async_work() {
      wbtest_sleep_ms(1)
      waited += 1
    }
  }
  rt.drain_microtasks()
}

///|
fn wbtest_run_effect_bundle(bundle : Bytes) -> Array[String] raise HermesError {
  let rt = Runtime::new()
  let logs : Array[String] = []
  rt.set_console_hook(fn(_lv, msg) { logs.push(msg) })
  ignore(rt.eval_utf8_bytes(bundle[:], source_url="bundle.js"))
  wbtest_drain_all(rt)
  rt.close()
  logs
}

///|
test "TextDecoder fatal ignoreBOM and AbortController AbortSignal shims" {
  let rt = Runtime::new()

  // TextDecoder ignoreBOM & fatal behavior
  let td_js =
    #|(() => {
    #|  const bomBytes = new Uint8Array([0xEF, 0xBB, 0xBF, 0x41, 0x42]);
    #|  const dDefault = new TextDecoder();
    #|  const dKeepBom = new TextDecoder("utf-8", { ignoreBOM: true });
    #|  const dFatal = new TextDecoder("utf-8", { fatal: true });
    #|  const dLossy = new TextDecoder("utf-8", { fatal: false });
    #|  let errName = "none";
    #|  try {
    #|    dFatal.decode(new Uint8Array([0xFF, 0xFE]));
    #|  } catch (e) {
    #|    errName = e.name;
    #|  }
    #|  const lossy = dLossy.decode(new Uint8Array([0xFF, 0x41]));
    #|  return [
    #|    dDefault.decode(bomBytes),
    #|    dKeepBom.decode(bomBytes).charCodeAt(0) === 0xFEFF ? "bom-kept" : "bom-lost",
    #|    dDefault.fatal,
    #|    dFatal.fatal,
    #|    dKeepBom.ignoreBOM,
    #|    errName,
    #|    lossy.charCodeAt(0) === 0xFFFD && lossy.charCodeAt(1) === 0x41 ? "lossy-ok" : "lossy-bad",
    #|  ].join("|");
    #|})()
  let td_res = rt.eval(td_js).to_string_strict()
  assert_eq(td_res, "AB|bom-kept|false|true|true|TypeError|lossy-ok")
  td_res |> ignore

  // AbortController & AbortSignal full lifecycle
  let ac_js =
    #|(() => {
    #|  const events = [];
    #|  const ac = new AbortController();
    #|  const sig = ac.signal;
    #|  events.push(String(sig instanceof AbortSignal));
    #|  events.push(String(sig.aborted));
    #|  events.push(String(sig.reason === undefined));
    #|  sig.onabort = (e) => events.push("onabort:" + e.type + ":" + (e.target === sig));
    #|  const removed = () => events.push("SHOULD_NOT_FIRE");
    #|  sig.addEventListener("abort", removed);
    #|  sig.removeEventListener("abort", removed);
    #|  sig.addEventListener("abort", (e) => events.push("listener:" + sig.aborted + ":" + sig.reason + ":" + e.target.aborted));
    #|  ac.abort("user-stop");
    #|  ac.abort("ignored-second");
    #|  events.push("after:" + sig.aborted + ":" + sig.reason);
    #|  let threw = "none";
    #|  try { sig.throwIfAborted(); } catch (e) { threw = String(e); }
    #|  const pre = AbortSignal.abort("instant");
    #|  const c1 = new AbortController();
    #|  const c2 = new AbortController();
    #|  const anySig = AbortSignal.any([c1.signal, c2.signal]);
    #|  let anyFired = "no";
    #|  anySig.addEventListener("abort", () => { anyFired = String(anySig.reason); });
    #|  c2.abort("from-c2");
    #|  return [events.join(","), threw, pre.aborted, pre.reason, anySig.aborted, anyFired].join("|");
    #|})()
  let ac_res = rt.eval(ac_js).to_string_strict()
  assert_eq(
    ac_res, "true,false,true,onabort:abort:true,listener:true:user-stop:true,after:true:user-stop|user-stop|true|instant|true|from-c2",
  )

  // Verify AbortSignal.timeout fires on platform task pump
  ignore(
    rt.eval(
      "globalThis.__toFired = false; const ts = AbortSignal.timeout(5); ts.addEventListener('abort', () => { globalThis.__toFired = ts.reason.name; });",
    ),
  )
  wbtest_drain_all(rt, max_wait_ms=1000)
  assert_eq(rt.global()["__toFired"].to_string_strict(), "TimeoutError")
  rt.close()
}

///|
test "HermesError parity and Value Eq Show Debug and indexing idioms" {
  let err_js : HermesError = JsException(message="boom")
  assert_eq(err_js.code(), 2)
  assert_eq(err_js.domain(), "HermesJS")
  assert_false(err_js.is_unavailable())
  assert_false(err_js.is_timeout())
  assert_false(err_js.is_cancelled())

  let err_unsup : HermesError = Unsupported(message="no dbg")
  assert_eq(err_unsup.code(), 8)
  assert_eq(err_unsup.domain(), "Hermes")
  assert_true(err_unsup.is_unavailable())

  let err_to : HermesError = JsException(
    message="TimeoutError: signal timed out",
  )
  assert_true(err_to.is_timeout())

  let err_cancel : HermesError = JsException(message="AbortError: aborted")
  assert_true(err_cancel.is_cancelled())

  let rt = Runtime::new()
  let obj = rt.new_object()
  obj["greeting"] = "hello"
  obj["count"] = 42
  assert_eq(obj["greeting"].to_string_strict(), "hello")
  assert_eq(obj["count"].to_int(), 42)
  let n1 = Value::from_int(rt, 42)
  let n2 = Value::from_int(rt, 42)
  let n3 = Value::from_int(rt, 7)
  assert_true(n1 == n2)
  assert_true(n1 != n3)
  assert_eq(n1.to_string(), "42")
  assert_eq(obj["greeting"].to_string(), "hello")
  assert_true(obj.to_string().contains("\"greeting\":\"hello\""))
  ignore(obj.to_repr())
  rt.close()
}

///|
test "mbt-effect app and workbench JS bundles execute with exact expected output" {
  guard wbtest_find_effect_file("examples/app/dist/app.bundle.js")
    is Some(app_js) else {
    abort("missing ../mbt-effect/examples/app/dist/app.bundle.js")
  }
  guard wbtest_find_effect_file("examples/app/expected.txt")
    is Some(app_exp_bytes) else {
    abort("missing ../mbt-effect/examples/app/expected.txt")
  }
  let app_logs = wbtest_run_effect_bundle(app_js)
  let app_actual = app_logs.join("\n").trim()
  let app_expected = @utf8.decode_lossy(app_exp_bytes[:]).trim()
  assert_eq(app_actual, app_expected)

  guard wbtest_find_effect_file("examples/workbench/dist/workbench.bundle.js")
    is Some(wb_js) else {
    abort("missing ../mbt-effect/examples/workbench/dist/workbench.bundle.js")
  }
  guard wbtest_find_effect_file("examples/workbench/expected.txt")
    is Some(wb_exp_bytes) else {
    abort("missing ../mbt-effect/examples/workbench/expected.txt")
  }
  let wb_logs = wbtest_run_effect_bundle(wb_js)
  let wb_actual = wb_logs.join("\n").trim()
  let wb_expected = @utf8.decode_lossy(wb_exp_bytes[:]).trim()
  assert_eq(wb_actual, wb_expected)
}

///|
test "JsView classify ToJsValue FromJsValue keys entries iter_array and BytesView" {
  let rt = Runtime::new()

  // 1. Value::classify -> JsView algebraic matching
  assert_eq(Value::undefined(rt).classify(), Undefined)
  assert_eq(Value::null(rt).classify(), Null)
  assert_eq(Value::from_bool(rt, true).classify(), Bool(true))
  assert_eq(Value::from_int(rt, 42).classify(), Number(42.0))
  assert_eq(Value::from_string(rt, "abc").classify(), String("abc"))
  assert_eq(
    Value::from_int64(rt, 9007199254740993L).classify(),
    BigInt(9007199254740993L),
  )
  assert_true(rt.eval("[1, 2, 3]").classify() is Array(_))
  assert_true(rt.eval("({ a: 1 })").classify() is Object(_))
  assert_true(rt.eval("(function() {})").classify() is Function(_))
  assert_true(rt.eval("Symbol('s')").classify() is Symbol(_))
  assert_eq(JsView::Number(1.5).to_string(), "1.5")

  // 2. Runtime::array_of, Runtime::object_of, ToJsValue extensions (UInt, Float, StringView, BytesView, Option, Array, ArrayView)
  let sv : StringView = "hello-view"[1:5]
  let bv_src = b"\x01\x02\x03\x04\x05"
  let bv : BytesView = bv_src[1:4]
  let opt_some : Int32? = Some(99)
  let opt_none : Int32? = None
  let obj = rt.object_of([("str", "world")])
  obj["u32"] = 4000000000U
  obj["f32"] = (1.5 : Float)
  obj["sv"] = sv
  obj["bv"] = bv
  obj["some"] = opt_some
  obj["none"] = opt_none
  obj["arr"] = [10, 20, 30]
  obj["view"] = [40, 50][:]

  assert_eq((obj.get_as("u32") : Double), 4000000000.0)
  assert_eq((obj.get_as("f32") : Double), 1.5)
  assert_eq((obj.get_as("sv") : String), "ello")
  assert_eq((obj.get_as("bv") : Bytes), b"\x02\x03\x04")
  assert_eq((obj.get_as("some") : Int32?), Some(99))
  assert_eq((obj.get_as("none") : Int32?), None)
  assert_eq((obj.get_as("arr") : Array[Int32]), [10, 20, 30])
  assert_eq((obj.get_as("view") : Array[Int32]), [40, 50])
  assert_eq((rt.array_of([1, 2, 3][:]).decode() : Array[Int32]), [1, 2, 3])
  assert_eq((Value::from_bytes_view(rt, bv).decode() : Bytes), b"\x02\x03\x04")

  // 3. Value::keys, Value::entries, Value::iter_array
  let rec = rt.eval("({ a: 1, b: 'two', [Symbol('hidden')]: 9 })")
  assert_eq(rec.keys(), ["a", "b"])
  let ents = rec.entries()
  assert_eq(ents.length(), 2)
  assert_eq(ents[0].0, "a")
  assert_eq((ents[0].1.decode() : Int32), 1)
  assert_eq(ents[1].0, "b")
  assert_eq((ents[1].1.decode() : String), "two")

  let arr_v = rt.array_of(["x", "y", "z"][:])
  let collected : Array[String] = []
  for el in arr_v.iter_array() {
    collected.push(el.to_string_strict())
  }
  assert_eq(collected, ["x", "y", "z"])

  // 4. CallContext::ret_bytes_view zero-copy subslice return
  let echo_sub = rt.new_function("echoSub", ctx => {
    let raw = b"PREFIX_OK_SUFFIX"
    ctx.ret_bytes_view(raw[7:9])
  })
  assert_eq(echo_sub.call().to_bytes(), b"OK")

  // 5. Runtime::with_time_limit scoped watch/unwatch (`raise?` polymorphism: both noraise & raising)
  let noraise_val = rt.with_time_limit(500U, fn() { 40 + 2 })
  assert_eq(noraise_val, 42)
  let ok_val = rt.with_time_limit(500U, fn() raise HermesError {
    rt.eval("21 * 2").to_int()
  })
  assert_eq(ok_val, 42)
  let mut caught_boom = false
  ignore(
    rt.with_time_limit(500U, fn() -> Int32 raise HermesError {
      ignore(rt.eval("throw new Error('boom-in-limit')"))
      0
    }),
  ) catch {
    JsException(_) => caught_boom = true
    e => raise e
  }
  assert_true(caught_boom)
  // Unwatch must still run on error exit via `defer` so subsequent evals succeed
  assert_eq(rt.eval("6 * 7").to_int(), 42)

  // 6. Zero-box tuple-struct handles (`Runtime`, `Bytecode`, `SerializedValue`)
  let bc_z = rt.compile_bytecode("3 * 14", source_url="z.hbc")
  assert_eq(rt.eval_bytecode(bc_z).to_int(), 42)
  let v_z = Value::from_int(rt, 99)
  let ser_z = rt.serialize(v_z)
  v_z.release()
  let d_z = rt.deserialize(ser_z)
  assert_eq(d_z.to_int(), 99)
  d_z.release()
  rt.close()
}

///|
test "Value::to_json_pretty formats with configurable indent and leaks zero handles" {
  let rt = Runtime::new()
  let nested = rt.object_of([("x", 1), ("y", 2)])
  let obj = rt.new_object()
  obj["name"] = "hermes"
  obj["nested"] = nested
  nested.release()

  let pretty2 = obj.to_json_pretty()
  assert_eq(
    pretty2, "{\n  \"name\": \"hermes\",\n  \"nested\": {\n    \"x\": 1,\n    \"y\": 2\n  }\n}",
  )
  let pretty4 = obj.to_json_pretty(indent=4)
  assert_true(pretty4.contains("\n    \"name\": \"hermes\""))
  let compact = obj.to_json_pretty(indent=0)
  assert_eq(compact, "{\"name\":\"hermes\",\"nested\":{\"x\":1,\"y\":2}}")

  let undef = Value::undefined(rt)
  assert_eq(undef.to_json_pretty(), "")
  undef.release()
  obj.release()
  assert_eq(rt.live_value_count(), 0UL)
  rt.close()
}

///|
test "CdpSession::handle_command_utf8 zero-copy BytesView with non-zero start_offset" {
  let rt = Runtime::new(config={ ..Config::default(), enable_jit: false, })
  if is_debugger_available() {
    let cdp_msgs : Array[String] = []
    let cdp = CdpSession::new(rt, fn(m) { cdp_msgs.push(m) })
    let frame1 = b"xxxx{\"id\":1,\"method\":\"Runtime.enable\"}yyyy"
    let slice1 = frame1[4:38]
    assert_eq(slice1.start_offset(), 4)
    assert_eq(slice1.length(), 34)
    cdp.handle_command_utf8(slice1)

    let frame2 = b"prefix:{\"id\":2,\"method\":\"Runtime.evaluate\",\"params\":{\"expression\":\"20 + 22\",\"returnByValue\":true}}:suffix"
    let slice2 = frame2[7:frame2.length() - 7]
    assert_eq(slice2.start_offset(), 7)
    cdp.handle_command_utf8(slice2)
    ignore(cdp.service_tasks())
    ignore(rt.drain_platform_tasks())

    let mut saw_enable_ack = false
    let mut saw_eval_42 = false
    for m in cdp_msgs {
      if m.contains("\"id\":1") {
        saw_enable_ack = true
      }
      if m.contains("\"id\":2") && m.contains("42") {
        saw_eval_42 = true
      }
    }
    assert_true(saw_enable_ack)
    assert_true(saw_eval_42)
    cdp.close()
  } else {
    let mut got_unsupported = false
    try {
      let cdp = CdpSession::new(rt, fn(_m) { () })
      cdp.close()
    } catch {
      Unsupported(_) => got_unsupported = true
      e => raise e
    }
    assert_true(got_unsupported)
  }
  rt.close()
}

///|
test "Value::call_void zero-box arities (0..5), this_ receiver, error propagation, and >256-char ctx_arg_string" {
  let rt = Runtime::new(config={ ..Config::default(), enable_jit: false, })
  let acc : Ref[Int32] = { val: 0, }
  let seen_long : Ref[String] = { val: "", }
  let g = rt.global()
  rt.install_namespace("$voidTest", ["onLong"], (_slot, _ord, ctx) => {
    seen_long.val = ctx.arg_string(0)
  })

  let js_fn = rt.eval(
    "(function(...xs) { let s = (this && this.bias) ? this.bias : 0; for (const x of xs) s += x; globalThis.__sum = (globalThis.__sum || 0) + s; return { ignored: true }; })",
  ) catch {
    Unsupported(_) => {
      g.release()
      rt.close()
      return
    }
    e => raise e
  }
  let v1 = Value::from_int(rt, 1)
  let v2 = Value::from_int(rt, 2)
  let v3 = Value::from_int(rt, 3)
  let v4 = Value::from_int(rt, 4)
  let v5 = Value::from_int(rt, 5)
  let recv = rt.new_object()
  recv.set("bias", 100)

  let live_before = rt.live_value_count()
  js_fn.call_void()
  js_fn.call_void(args=[v1])
  js_fn.call_void(args=[v1, v2])
  js_fn.call_void(args=[v1, v2, v3])
  js_fn.call_void(args=[v1, v2, v3, v4, v5], this_=recv)
  assert_eq(rt.live_value_count(), live_before)
  let sum_v = g.get("__sum")
  acc.val = sum_v.to_int()
  sum_v.release()
  // 0 + 1 + 3 + 6 + (100 + 15) = 125
  assert_eq(acc.val, 125)

  // Verify JS exception propagates cleanly through call_void
  let throw_fn = rt.eval("(function() { throw new Error('boom-void'); })")
  let mut caught = false
  throw_fn.call_void() catch {
    JsException(message~) => caught = message.contains("boom-void")
    _ => ()
  }
  assert_true(caught)
  throw_fn.release()

  // Verify direct in-place UTF-16 copy in ctx_arg_string for empty, short, and >256-code-unit strings
  let u1 = rt.eval("globalThis.$voidTest.onLong('');")
  u1.release()
  assert_eq(seen_long.val, "")
  let u2 = rt.eval("globalThis.$voidTest.onLong('abc😀' + 'x'.repeat(600));")
  u2.release()
  assert_eq(seen_long.val.length(), 605)

  v1.release()
  v2.release()
  v3.release()
  v4.release()
  v5.release()
  recv.release()
  js_fn.release()
  g.release()
  rt.close()
}

///|
test "crypto.getRandomValues multi-byte TypedArray fill and quota enforcement" {
  let rt = Runtime::new(config={ ..Config::default(), enable_jit: false, })
  let res = rt.eval(
    (
      #|(() => {
      #|  const u32 = new Uint32Array(8);
      #|  crypto.getRandomValues(u32);
      #|  const bytes = new Uint8Array(u32.buffer);
      #|  let tailNonZero = 0;
      #|  for (let i = 8; i < 32; i++) {
      #|    if (bytes[i] !== 0) tailNonZero++;
      #|  }
      #|  const maxOk = new BigUint64Array(8192);
      #|  crypto.getRandomValues(maxOk);
      #|  const maxBytes = new Uint8Array(maxOk.buffer);
      #|  let maxTailNonZero = 0;
      #|  for (let i = 65504; i < 65536; i++) {
      #|    if (maxBytes[i] !== 0) maxTailNonZero++;
      #|  }
      #|  let quotaCode = "";
      #|  let quotaIsRange = false;
      #|  try {
      #|    crypto.getRandomValues(new BigUint64Array(8193));
      #|  } catch (e) {
      #|    quotaCode = String(e.code || e.name || "");
      #|    quotaIsRange = e instanceof RangeError;
      #|  }
      #|  let detachedRejected = true;
      #|  if (typeof ArrayBuffer.prototype.transfer === "function") {
      #|    detachedRejected = false;
      #|    const ab = new ArrayBuffer(16);
      #|    const view = new Uint32Array(ab);
      #|    ab.transfer();
      #|    try {
      #|      crypto.getRandomValues(view);
      #|    } catch (e) {
      #|      detachedRejected = e instanceof TypeError;
      #|    }
      #|  }
      #|  return JSON.stringify({
      #|    tailNonZero: tailNonZero > 0,
      #|    maxTailNonZero: maxTailNonZero > 0,
      #|    quotaCode,
      #|    quotaIsRange,
      #|    detachedRejected,
      #|  });
      #|})()
    ),
  )
  let s = res.to_string_strict()
  res.release()
  assert_true(s.contains("\"tailNonZero\":true"))
  assert_true(s.contains("\"maxTailNonZero\":true"))
  assert_true(s.contains("\"quotaCode\":\"QuotaExceededError\""))
  assert_true(s.contains("\"quotaIsRange\":true"))
  assert_true(s.contains("\"detachedRejected\":true"))

  // Detached ArrayBuffer / TypedArray must report `is_bytes_view() == false`
  let has_transfer = rt
    .eval("typeof ArrayBuffer.prototype.transfer === 'function'")
    .to_bool()
  if has_transfer {
    let detached_ab = rt.eval("const b = new ArrayBuffer(8); b.transfer(); b")
    assert_false(detached_ab.is_bytes_view())
    detached_ab.release()
    let detached_ta = rt.eval(
      "const b2 = new ArrayBuffer(8); const t2 = new Uint8Array(b2); b2.transfer(); t2",
    )
    assert_false(detached_ta.is_bytes_view())
    detached_ta.release()
  }
  rt.close()
}

///|
test "Value::from_external_bytes on static rodata Bytes is safe to mutate in JS" {
  let rt = Runtime::new(config={ ..Config::default(), enable_jit: false, })
  let g = rt.global()
  let ext = Value::from_external_bytes(rt, b"static")
  g.set("extStatic", ext)
  let mutated = rt.eval(
    (
      #|(() => {
      #|  const u8 = new Uint8Array(globalThis.extStatic);
      #|  const before = u8[0];
      #|  u8[0] = 99;
      #|  return before + ":" + u8[0] + ":" + u8.byteLength;
      #|})()
    ),
  )
  assert_eq(mutated.to_string_strict(), "115:99:6")
  mutated.release()
  ext.release()

  // Also test ctx.ret_external_bytes with static rodata literal
  rt.install_namespace("$extRo", ["getStatic"], (_slot, _ord, ctx) => {
    ctx.ret_external_bytes(b"rodata")
  })
  let ctx_res = rt.eval(
    (
      #|(() => {
      #|  const u8 = new Uint8Array(globalThis.$extRo.getStatic());
      #|  u8[0] = 88;
      #|  return u8[0] + ":" + u8.byteLength;
      #|})()
    ),
  )
  assert_eq(ctx_res.to_string_strict(), "88:6")
  ctx_res.release()

  g.release()
  rt.close()
}

///|
test "Value::json_stringify undefined, call/call_global 0..4 arities, and reentrant rt.close()" {
  let rt = Runtime::new(config={ ..Config::default(), enable_jit: false, })
  let undef = Value::undefined(rt)
  assert_eq(undef.json_stringify(), "")
  undef.release()

  let obj = rt.eval("({ a: 1, b: '中文🚀' })")
  assert_eq(obj.json_stringify(), "{\"a\":1,\"b\":\"中文🚀\"}")
  obj.release()

  // Exercise Value::call and Runtime::call_global 0..4 fast lanes
  ignore(
    rt.eval(
      "globalThis.__sumAll = function(...xs) { let s = (this && this.bias) ? this.bias : 0; for (const x of xs) s += x; return s; };",
    ),
  )
  let fn_v = rt.global().get("__sumAll")
  let a1 = Value::from_int(rt, 10)
  let a2 = Value::from_int(rt, 20)
  let a3 = Value::from_int(rt, 30)
  let a4 = Value::from_int(rt, 40)
  assert_eq(fn_v.call().to_int(), 0)
  assert_eq(fn_v.call(args=[a1]).to_int(), 10)
  assert_eq(fn_v.call(args=[a1, a2]).to_int(), 30)
  assert_eq(fn_v.call(args=[a1, a2, a3]).to_int(), 60)
  assert_eq(fn_v.call(args=[a1, a2, a3, a4]).to_int(), 100)
  assert_eq(rt.call_global("__sumAll").to_int(), 0)
  assert_eq(rt.call_global("__sumAll", args=[a1]).to_int(), 10)
  assert_eq(rt.call_global("__sumAll", args=[a1, a2]).to_int(), 30)
  assert_eq(rt.call_global("__sumAll", args=[a1, a2, a3]).to_int(), 60)
  assert_eq(rt.call_global("__sumAll", args=[a1, a2, a3, a4]).to_int(), 100)
  a1.release()
  a2.release()
  a3.release()
  a4.release()
  fn_v.release()
  rt.close()

  // Reentrant rt.close() inside property getter must not UAF
  let rt_get = Runtime::new(config={ ..Config::default(), enable_jit: false, })
  rt_get.install_namespace("$closeHost", ["now"], (_slot, _ord, _ctx) => {
    rt_get.close()
  })
  let g_obj = rt_get.eval(
    "({ get boom() { globalThis.$closeHost.now(); return 7; } })",
  )
  let got = g_obj.get("boom")
  assert_true(rt_get.is_closed())
  let mut got_closed = false
  let _ = got.to_int() catch {
    Closed(_) => {
      got_closed = true
      0
    }
    e => raise e
  }
  assert_true(got_closed)

  // Reentrant rt.close() inside toJSON() during json_stringify() must not UAF
  let rt_json = Runtime::new(config={ ..Config::default(), enable_jit: false, })
  rt_json.install_namespace("$closeHost", ["now"], (_slot, _ord, _ctx) => {
    rt_json.close()
  })
  let j_obj = rt_json.eval(
    "({ toJSON() { globalThis.$closeHost.now(); return { ok: true }; } })",
  )
  assert_eq(j_obj.json_stringify(), "{\"ok\":true}")
  assert_true(rt_json.is_closed())
}

///|
test "cdp_escape_json_str escapes control characters as \\u00XX and preserves UTF-16" {
  assert_eq(cdp_escape_json_str("a\u0001b"), "a\\u0001b")
  assert_eq(cdp_escape_json_str("\u0000\u0007\u001f"), "\\u0000\\u0007\\u001f")
  assert_eq(
    cdp_escape_json_str("q\"\\s\n\r\t\b\f中文🚀"),
    "q\\\"\\\\s\\n\\r\\t\\b\\f中文🚀",
  )
}

///|
test "AbortSignal.any cleans up source listeners and AbortSignal.timeout releases loop ref" {
  let rt = Runtime::new(config={ ..Config::default(), enable_jit: false, })

  // 1. AbortSignal.any unsubscribes from all source signals once aborted
  let cleanup_js =
    #|(() => {
    #|  const sym = Symbol.for("__mbt_hermes_abort_state");
    #|  const parent = new AbortController();
    #|  let removeCalls = 0;
    #|  const origRemove = parent.signal.removeEventListener.bind(parent.signal);
    #|  parent.signal.removeEventListener = function(type, listener) {
    #|    removeCalls += 1;
    #|    return origRemove(type, listener);
    #|  };
    #|  const t1 = new AbortController();
    #|  const combined = AbortSignal.any([parent.signal, t1.signal]);
    #|  const beforeCount = parent.signal[sym].listeners.length;
    #|  t1.abort("done-1");
    #|  const afterCount = parent.signal[sym].listeners.length;
    #|  for (let i = 0; i < 64; i++) {
    #|    const tmp = new AbortController();
    #|    AbortSignal.any([parent.signal, tmp.signal]);
    #|    tmp.abort("tmp-" + i);
    #|  }
    #|  const finalCount = parent.signal[sym].listeners.length;
    #|  return `${combined.aborted}|${combined.reason}|${beforeCount}|${afterCount}|${finalCount}|${removeCalls}`;
    #|})()
  let cleanup_res = rt.eval(cleanup_js).to_string_strict()
  assert_eq(cleanup_res, "true|done-1|1|0|0|65")

  // 2. AbortSignal.timeout cleared on early abort releases has_pending_async_work()
  ignore(rt.eval("globalThis.__earlyTo = AbortSignal.timeout(60000);"))
  assert_true(rt.has_pending_async_work())
  ignore(rt.eval("globalThis.__earlyTo.dispatchEvent({ type: 'abort' });"))
  assert_false(rt.has_pending_async_work())

  // 3. Dropped / GC'd AbortSignal.timeout without listeners releases has_pending_async_work()
  ignore(rt.eval("(() => { AbortSignal.timeout(60000); })();"))
  assert_true(rt.has_pending_async_work())
  rt.collect_garbage()
  assert_false(rt.has_pending_async_work())

  // 4. AbortSignal.any([ctrl.signal, AbortSignal.timeout(60000)]) releases timeout after ctrl.abort() + GC
  let race_res = rt
    .eval(
      (
        #|(() => {
        #|  const c = new AbortController();
        #|  const a = AbortSignal.any([c.signal, AbortSignal.timeout(60000)]);
        #|  c.abort("fast-win");
        #|  return a.reason;
        #|})()
      ),
    )
    .to_string_strict()
  assert_eq(race_res, "fast-win")
  rt.collect_garbage()
  assert_false(rt.has_pending_async_work())

  rt.close()
}

///|
test "preserved JS exception messages in json_stringify, define_data_property, define_lazy_property, and val_own_keys" {
  let rt = Runtime::new(config={ ..Config::default(), enable_jit: false, })

  // 1. json_stringify preserves thrown error message (toJSON & circular)
  let bad_tojson = rt.eval(
    "({ toJSON() { throw new Error('custom-tojson-boom'); } })",
  )
  let mut tojson_msg = ""
  ignore(
    bad_tojson.json_stringify() catch {
      JsException(message~) => {
        tojson_msg = message
        ""
      }
      other => raise other
    },
  )
  bad_tojson.release()
  assert_true(tojson_msg != "")
  assert_true(tojson_msg.contains("custom-tojson-boom"))

  let circ = rt.eval("(() => { const o = {}; o.self = o; return o; })()")
  let mut circ_msg = ""
  ignore(
    circ.json_stringify() catch {
      JsException(message~) => {
        circ_msg = message
        ""
      }
      other => raise other
    },
  )
  circ.release()
  assert_true(circ_msg != "")
  assert_false(circ_msg.has_prefix("Hermes status"))

  // 2. define_data_property preserves JS TypeError when redefining non-configurable property
  let fixed_val = Value::from_int(rt, 1)
  rt.define_data_property(
    "__fixedErrProp",
    fixed_val,
    writable=false,
    configurable=false,
  )
  fixed_val.release()
  let next_val = Value::from_int(rt, 2)
  let mut data_err_msg = ""
  rt.define_data_property("__fixedErrProp", next_val) catch {
    JsException(message~) => data_err_msg = message
    other => raise other
  }
  next_val.release()
  assert_true(data_err_msg != "")
  assert_false(data_err_msg.has_prefix("Hermes status"))

  // 3. define_lazy_property preserves JS TypeError when redefining non-configurable property
  let mut lazy_err_msg = ""
  rt.define_lazy_property("__fixedErrProp", r => Value::from_int(r, 3)) catch {
    JsException(message~) => lazy_err_msg = message
    other => raise other
  }
  assert_true(lazy_err_msg != "")
  assert_false(lazy_err_msg.has_prefix("Hermes status"))

  // 4. Value::keys() (val_own_keys) preserves JS exception message from Proxy ownKeys trap
  let proxy = rt.eval(
    "new Proxy({}, { ownKeys() { throw new Error('proxy-ownkeys-boom'); } })",
  )
  let mut keys_err_msg = ""
  ignore(
    proxy.keys() catch {
      JsException(message~) => {
        keys_err_msg = message
        []
      }
      other => raise other
    },
  )
  proxy.release()
  assert_true(keys_err_msg != "")
  assert_true(keys_err_msg.contains("proxy-ownkeys-boom"))

  // 5. Subsequent valid call succeeds and clears shell error
  let ok_obj = rt.eval("({ k: 42 })")
  assert_eq(ok_obj.json_stringify(), "{\"k\":42}")
  assert_eq(ok_obj.keys(), ["k"])
  ok_obj.release()

  rt.close()
}

///|
extern "C" fn mbt_hermes_drain_safepoint() -> Unit = "mbt_hermes_drain_safepoint"

///|
fn[T] wbtest_count_active_slots(arr : Array[T?]) -> Int32 {
  let mut count = 0
  for slot in arr {
    if slot is Some(_) {
      count += 1
    }
  }
  count
}

///|
fn wbtest_drop_unclosed_cdp(rt : Runtime) -> Unit raise HermesError {
  let cdp = CdpSession::new_buffered(rt, auto_enable_domains=true)
  cdp.handle_command(
    "{\"id\":1,\"method\":\"Runtime.evaluate\",\"params\":{\"expression\":\"1+1\"}}",
  )
  ignore(cdp.service_tasks())
  // Intentionally omit `cdp.close()` so `cdp_shell_finalize` runs via Perceus GC.
}

///|
fn wbtest_spawn_unclosed_runtime(
  iter : Int32,
  compiled_hbc : Bytes,
  gc_close_invoked : Ref[Int32],
  explicit_close_invoked : Ref[Int32],
) -> Unit raise {
  let rt = Runtime::new(config={ ..Config::default(), enable_jit: false, })
  let explicit_rt_close = is_debugger_available() && iter % 3 == 2
  if explicit_rt_close {
    rt.set_close_hook(fn() { explicit_close_invoked.val += 1 })
  } else {
    rt.set_close_hook(fn() { gc_close_invoked.val += 1 })
  }
  rt.set_wakeup_hook(fn() { () })
  rt.set_console_hook(fn(_lv, _msg) { () })
  rt.define_lazy_property("__gcLazy", r => Value::from_int(r, iter))
  rt.install_namespace("$gcHost", ["ping"], (_s, _o, ctx) => ctx.ret_int(7))
  // Exercise `hbc_shell_finalize` with dynamically allocated `pinned_mbt` Bytes.
  let hbc_copy = Bytes::makei(compiled_hbc.length(), fn(i) { compiled_hbc[i] })
  let hbc = Bytecode::from_bytes(hbc_copy)
  let eval_res = rt.eval_bytecode(hbc, source_url="gc_hbc.js")
  assert_eq(eval_res.to_int(), 42)
  ignore(
    rt.eval(
      "console.log('gc-iter'); globalThis.__to = AbortSignal.timeout(60000); $gcHost.ping();",
    ),
  )
  if is_debugger_available() {
    match iter % 3 {
      0 => {
        // Case A: CdpSession GC-finalized while Runtime is still alive, then Runtime GC-finalized.
        wbtest_drop_unclosed_cdp(rt)
        rt.collect_garbage()
      }
      1 => {
        // Case B: Both CdpSession and Runtime GC-finalized together without explicit close().
        let cdp = CdpSession::new_buffered(rt, auto_enable_domains=true)
        cdp.handle_command(
          "{\"id\":2,\"method\":\"Runtime.evaluate\",\"params\":{\"expression\":\"2+2\"}}",
        )
        ignore(cdp.service_tasks())
      }
      _ => {
        // Case C: Runtime explicitly closed first, then CdpSession GC-finalized without close().
        let cdp = CdpSession::new_buffered(rt, auto_enable_domains=true)
        cdp.handle_command(
          "{\"id\":3,\"method\":\"Runtime.evaluate\",\"params\":{\"expression\":\"3+3\"}}",
        )
        ignore(cdp.service_tasks())
        rt.close()
        // Keep `cdp` live across `rt.close()`, then drop `cdp` unclosed at scope exit.
        ignore(cdp.is_closed())
      }
    }
  }
  // Intentionally omit `rt.close()` for non-explicit iterations so `runtime_shell_finalize`
  // enqueues onto the deferred safepoint queue without releasing GIL or calling MoonBit closures.
}

///|
test "gc finalizer deferred safepoint under concurrent worker wakeups and cdp" {
  // Drain any pending safepoint items from earlier tests before recording baselines.
  mbt_hermes_drain_safepoint()
  let base_persistent = wbtest_count_active_slots(persistent_hooks)
  let base_console = wbtest_count_active_slots(console_hooks)
  let base_callbacks = wbtest_count_active_slots(callback_slots)
  let base_cdp = wbtest_count_active_slots(cdp_bridge_slots)

  let bg_rt = Runtime::new(config={ ..Config::default(), enable_jit: false, })
  let bg_wakeups : Ref[Int32] = { val: 0, }
  let bg_scratch : Array[String] = []
  bg_rt.set_wakeup_hook(fn() {
    bg_wakeups.val += 1
    // Allocate on MoonBit heap from background wakeup thread under GIL to catch
    // any illegal GIL release during home-thread Perceus finalization.
    let s = "wake:" + bg_wakeups.val.to_string()
    if bg_scratch.length() < 16 {
      bg_scratch.push(s)
    }
  })

  let sample_hbc = bg_rt
    .compile_bytecode("40 + 2", source_url="sample.js")
    .to_bytes()
  let worker_hbc = bg_rt.compile_bytecode(
    "globalThis.onmessage = function(n) { postMessage(n + 1); };",
    source_url="gc_stress_worker.js",
  )
  bg_rt
  .global()
  .set("workerHbc", Value::from_bytes(bg_rt, worker_hbc.to_bytes()))
  ignore(
    bg_rt.eval(
      (
        #|globalThis.__wCount = 0;
        #|globalThis.__w = new Worker(globalThis.workerHbc);
        #|globalThis.__w.onmessage = (n) => {
        #|  globalThis.__wCount = n;
        #|  if (n < 64) globalThis.__w.postMessage(n);
        #|};
        #|globalThis.__iv = setInterval(() => {}, 1);
        #|globalThis.__w.postMessage(1);
      ),
    ),
  )

  let gc_close_invoked : Ref[Int32] = { val: 0, }
  let explicit_close_invoked : Ref[Int32] = { val: 0, }
  let total_iters = 24
  for i = 0; i < total_iters; i = i + 1 {
    wbtest_spawn_unclosed_runtime(
      i, sample_hbc, gc_close_invoked, explicit_close_invoked,
    )
    if bg_rt.drain_platform_tasks() > 0 {
      bg_rt.drain_microtasks()
    }
  }

  let mut spins = 0
  while bg_wakeups.val == 0 && spins < 200000 {
    if bg_rt.drain_platform_tasks() > 0 {
      bg_rt.drain_microtasks()
    }
    spins += 1
  }

  ignore(
    bg_rt.eval("clearInterval(globalThis.__iv); globalThis.__w.terminate();"),
  )
  bg_rt.clear_timers()
  bg_rt.close()
  mbt_hermes_drain_safepoint()

  assert_true(bg_wakeups.val > 0)
  assert_eq(gc_close_invoked.val, 0)
  if is_debugger_available() {
    assert_eq(explicit_close_invoked.val, total_iters / 3)
  } else {
    assert_eq(explicit_close_invoked.val, 0)
  }
  assert_eq(wbtest_count_active_slots(persistent_hooks), base_persistent)
  assert_eq(wbtest_count_active_slots(console_hooks), base_console)
  assert_eq(wbtest_count_active_slots(callback_slots), base_callbacks)
  assert_eq(wbtest_count_active_slots(cdp_bridge_slots), base_cdp)
}

///|
test "reentrant close with unclosed cdp and FixedArray FFI bounds guards" {
  mbt_hermes_drain_safepoint()
  let base_cdp = wbtest_count_active_slots(cdp_bridge_slots)
  let base_cb = wbtest_count_active_slots(callback_slots)

  // 1. Reentrant rt.close() inside host callback while an unclosed CdpSession is dropped
  // (`close_requested == 1` while `rt != NULL` and `active_calls > 0`).
  let rt_re = Runtime::new(config={ ..Config::default(), enable_jit: false, })
  rt_re.install_namespace("$reCloseCdp", ["trigger"], (_slot, _ord, _ctx) => {
    rt_re.close()
    if is_debugger_available() {
      wbtest_drop_unclosed_cdp(rt_re) catch {
        _ => ()
      }
    }
  })
  ignore(rt_re.eval("globalThis.$reCloseCdp.trigger();"))
  assert_true(rt_re.is_closed())
  mbt_hermes_drain_safepoint()
  assert_eq(wbtest_count_active_slots(cdp_bridge_slots), base_cdp)
  assert_eq(wbtest_count_active_slots(callback_slots), base_cb)

  // 2. FixedArray FFI bounds guards reject OOB offsets/counts cleanly without heap overflow.
  let rt = Runtime::new(config={ ..Config::default(), enable_jit: false, })
  let u8 = rt.eval("new Uint8Array([1, 2, 3, 4, 5, 6, 7, 8])")
  let f32 = rt.eval("new Float32Array([1.0, 2.0, 3.0, 4.0])")
  let small_bytes : FixedArray[Byte] = FixedArray::make(4, b'\x00')
  let mut caught_read_bytes_oob = false
  ignore(u8.read_bytes_into(small_bytes, dst_offset=2, byte_len=4)) catch {
    InvalidArgument(_) => caught_read_bytes_oob = true
    e => raise e
  }
  assert_true(caught_read_bytes_oob)
  let mut caught_read_bytes_off = false
  ignore(u8.read_bytes_into(small_bytes, dst_offset=5, byte_len=0)) catch {
    InvalidArgument(_) => caught_read_bytes_off = true
    e => raise e
  }
  assert_true(caught_read_bytes_off)

  let small_f32 : FixedArray[Float] = FixedArray::make(2, (0.0 : Float))
  let mut caught_read_f32_oob = false
  ignore(f32.read_f32_into(small_f32, dst_offset=1, count=2)) catch {
    InvalidArgument(_) => caught_read_f32_oob = true
    e => raise e
  }
  assert_true(caught_read_f32_oob)
  let mut caught_write_f32_oob = false
  ignore(f32.write_f32_into(small_f32, src_offset=1, count=2)) catch {
    InvalidArgument(_) => caught_write_f32_oob = true
    e => raise e
  }
  assert_true(caught_write_f32_oob)

  // Low-level C FFI FixedArray length guards (`HK_ERR_INVALID_ARG == 1`)
  let bad_f64_oob = mbt_hermes_val_f64_array(rt.0, [1.0], 4)
  assert_eq(mbt_hermes_last_status(rt.0), 1)
  assert_eq(mbt_hermes_val_is_valid(bad_f64_oob), 0)
  let bad_f64_neg = mbt_hermes_val_f64_array(rt.0, [], -1)
  assert_eq(mbt_hermes_last_status(rt.0), 1)
  assert_eq(mbt_hermes_val_is_valid(bad_f64_neg), 0)

  ignore(rt.eval("globalThis.__boundsFn = (x) => x;"))
  let fn_v = rt.global().get("__boundsFn")
  let arg_v = Value::from_int(rt, 7)
  let bad_call = mbt_hermes_call(rt.0, fn_v.box, fn_v.box, 0, [arg_v.box], 4)
  assert_eq(mbt_hermes_last_status(rt.0), 1)
  assert_eq(mbt_hermes_val_is_valid(bad_call), 0)
  mbt_hermes_call_void(rt.0, fn_v.box, fn_v.box, 0, [arg_v.box], 4)
  assert_eq(mbt_hermes_last_status(rt.0), 1)
  let bad_global = mbt_hermes_call_global(rt.0, "__boundsFn", [arg_v.box], 4)
  assert_eq(mbt_hermes_last_status(rt.0), 1)
  assert_eq(mbt_hermes_val_is_valid(bad_global), 0)
  let _ = mbt_hermes_val_serialize(rt.0, arg_v.box, [arg_v.box], 4)
  assert_eq(mbt_hermes_last_status(rt.0), 1)

  keep_alive_rt(rt.0)
  arg_v.release()
  fn_v.release()
  f32.release()
  u8.release()
  rt.close()
}

///|
test "gil stats, reentrant with_frame, and idle with_gil_parked" {
  let rt = Runtime::new()
  // Enter production base=1 GIL mode via wakeup hook
  rt.set_wakeup_hook(fn() { () })
  reset_gil_stats()
  let parked_ran = with_gil_parked(fn() { 42 })
  assert_eq(parked_ran, 42)
  let gs_park = gil_stats()
  assert_true(gs_park.releases >= 1L)
  assert_true(gs_park.locks >= 1L)
  assert_true(gs_park.unlocks >= 1L)

  // Nested 3-level re-entrant frame scope + exception unwind
  rt.install_integers("$reent", ["hop"], slot=0, fn(_s, _o, level, _a, _b, _c) {
    if level >= 3 {
      99
    } else {
      level + 1
    }
  })
  let mut caught = false
  let _ : Unit = with_frame(fn() raise {
    with_frame(fn() raise {
      with_frame(fn() raise {
        let v = rt.eval("globalThis.$reent.hop(3)").to_int()
        assert_eq(v, 99)
        ignore(rt.eval("throw new Error('unwind_frame')"))
      })
    })
  }) catch {
    JsException(_) => caught = true
    e => raise e
  }
  assert_true(caught)
  assert_eq(safepoint_queued(), 0L)
  rt.close()

  // Regression test (§6.1): last GIL source dropped (runtime closed) while inside `with_frame`
  // in base=1 mode MUST still release the underlying mutex on `frame_exit`.
  let rt2 = Runtime::new()
  rt2.set_wakeup_hook(fn() { () })
  with_frame(fn() { rt2.close() })
  assert_eq(mbt_hermes_test_gil_is_unlocked(), 1)
  assert_eq(safepoint_queued(), 0L)

  // Regression test (§10.2): non-blocking external wakeup sets pending flag while home holds GIL,
  // and `try_with_gil_parked` immediately returns false (skipping sleep) without losing the wake.
  ignore(consume_pending_wake())
  let rt3 = Runtime::new()
  let wake_count : Ref[Int32] = { val: 0, }
  rt3.set_wakeup_hook(fn() { wake_count.val = wake_count.val + 1 })
  ignore(rt3.eval("setTimeout(() => {}, 5);"))
  // Busy-wait briefly while home holds GIL in base=1 mode until timer thread fires wakeup
  let mut waited = 0
  while !has_pending_wake() && waited < 50_000_000 {
    waited = waited + 1
  }
  assert_true(has_pending_wake())
  let mut slept = false
  let did_park = try_with_gil_parked(fn() { slept = true })
  assert_false(did_park)
  assert_false(slept)
  // Pending wake was consumed; subsequent park succeeds cleanly
  let did_park2 = try_with_gil_parked(fn() { slept = true })
  assert_true(did_park2)
  assert_true(slept)
  rt3.close()

  // Regression test (H1 zero-GIL wakeup): `set_wakeup_raw` MUST NOT increment `g_gil_sources`,
  // keeping production runloops on the zero-mutex fast path (`gil_stats().locks == 0`).
  let before_sources = gil_sources_count()
  let rt4 = Runtime::new()
  rt4.set_wakeup_raw(0UL, 0UL)
  assert_eq(gil_sources_count(), before_sources)
  reset_gil_stats()
  ignore(rt4.eval("1 + 2"))
  assert_eq(gil_stats().locks, 0L)
  rt4.close()
}

///|
#borrow(bytes)
extern "C" fn wbtest_native_copy(bytes : Bytes) -> UInt64 = "mbt_hermes_test_native_copy"

///|
extern "C" fn wbtest_native_free(ptr : UInt64) -> Unit = "mbt_hermes_test_native_free"

///|
extern "C" fn wbtest_foreign_free_off_thread(
  cb_id : Int32,
  invoke_release : FuncRef[(Int32) -> Unit],
) -> Int32 = "mbt_hermes_test_foreign_free_off_thread"

///|
extern "C" fn wbtest_has_deferred_releases() -> Int32 = "mbt_hermes_test_has_deferred_releases"

///|
let h3_off_thread_hits : Ref[Int32] = { val: 0, }

///|
test "H3 foreign hbc/bytes release keeps gil sources at zero" {
  mbt_hermes_drain_safepoint()
  assert_eq(gil_sources_count(), 0L)
  let rt = Runtime::new()
  let hbc = rt.compile_bytecode("globalThis.h3v = 40 + 2; h3v").to_bytes()
  let hbc_ptr = wbtest_native_copy(hbc)
  let buf_ptr = wbtest_native_copy(b"\x01\x02\x03\x04\x05\x06\x07\x08")
  let hbc_released : Ref[Int32] = { val: 0, }
  let buf_released : Ref[Int32] = { val: 0, }
  reset_gil_stats()
  let v = rt.eval_bytecode_foreign_ptr(
    hbc_ptr,
    hbc.length(),
    fn() { hbc_released.val += 1 },
    source_url="h3.hbc",
  )
  assert_eq(v.to_int(), 42)
  assert_eq(gil_sources_count(), 0L)
  let ab = Value::from_foreign_ptr(rt, buf_ptr, 8, fn() {
    buf_released.val += 1
  })
  assert_eq(ab.byte_length(), 8)
  assert_eq(gil_sources_count(), 0L)
  // Zero-mutex fast path for the whole foreign-buffer lifecycle.
  assert_eq(gil_stats().locks, 0L)
  ab.release()
  v.release()
  rt.collect_garbage()
  assert_eq(gil_sources_count(), 0L)
  rt.close()
  // hk_runtime_close finalizes the external buffers on the owner thread.
  assert_eq(hbc_released.val, 1)
  assert_eq(buf_released.val, 1)
  assert_eq(gil_sources_count(), 0L)
  assert_eq(wbtest_has_deferred_releases(), 0)
  wbtest_native_free(hbc_ptr)
  wbtest_native_free(buf_ptr)

  // Early-failure paths (closed runtime / empty HBC) release once, no source.
  let rt2 = Runtime::new()
  let empty_released : Ref[Int32] = { val: 0, }
  ignore(
    rt2.eval_bytecode_foreign_ptr(0UL, 0, fn() { empty_released.val += 1 }),
  ) catch {
    _ => ()
  }
  assert_eq(empty_released.val, 1)
  rt2.close()
  let closed_released : Ref[Int32] = { val: 0, }
  ignore(
    Value::from_foreign_ptr(rt2, 0UL, 0, fn() { closed_released.val += 1 }),
  ) catch {
    _ => ()
  }
  assert_eq(closed_released.val, 1)
  assert_eq(gil_sources_count(), 0L)
}

///|
test "H3 off-thread foreign buffer release is deferred to the owner thread" {
  mbt_hermes_drain_safepoint()
  assert_eq(gil_sources_count(), 0L)
  h3_off_thread_hits.val = 0
  let rc = wbtest_foreign_free_off_thread(7, fn(id) {
    h3_off_thread_hits.val += id
  })
  assert_eq(rc, 0)
  // Not run on the background thread, and no GIL source was taken.
  assert_eq(h3_off_thread_hits.val, 0)
  assert_eq(wbtest_has_deferred_releases(), 1)
  assert_eq(gil_sources_count(), 0L)
  // Drained at the next owner-thread boundary (enter/leave_shell_call).
  let rt = Runtime::new()
  ignore(rt.eval("1 + 1"))
  assert_eq(h3_off_thread_hits.val, 7)
  assert_eq(wbtest_has_deferred_releases(), 0)
  // Explicit safepoint drain path.
  let rc2 = wbtest_foreign_free_off_thread(5, fn(id) {
    h3_off_thread_hits.val += id
  })
  assert_eq(rc2, 0)
  assert_eq(h3_off_thread_hits.val, 7)
  mbt_hermes_drain_safepoint()
  assert_eq(h3_off_thread_hits.val, 12)
  // Close path.
  let rc3 = wbtest_foreign_free_off_thread(3, fn(id) {
    h3_off_thread_hits.val += id
  })
  assert_eq(rc3, 0)
  rt.close()
  assert_eq(h3_off_thread_hits.val, 15)
  assert_eq(wbtest_has_deferred_releases(), 0)
  assert_eq(gil_sources_count(), 0L)
}

///|
/// JS-side ns/op of `call_expr` over `iters` calls (performance.now timing).
fn bridge_ns_per_op(
  rt : Runtime,
  call_expr : String,
  iters : Int32,
) -> Double raise HermesError {
  let n = iters.to_string()
  let src = "(() => { const s = 'hello-bridge'; let acc = 0;" +
    "for (let i = 0; i < 2000; i++) { const r = " +
    call_expr +
    "; acc += r.length; }" +
    "const t0 = performance.now();" +
    "for (let i = 0; i < " +
    n +
    "; i++) { const r = " +
    call_expr +
    "; acc += r.length; }" +
    "const t1 = performance.now();" +
    "return acc > 0 ? ((t1 - t0) * 1e6) / " +
    n +
    " : -1; })()"
  rt.eval(src).to_double()
}

///|
test "bridge: arg_string / ret_string UTF-16 round-trip edge cases" {
  let rt = Runtime::new()
  rt.install_namespace("$s", ["echo", "len", "typed"], (_slot, ord, ctx) => {
    match ord {
      0 => ctx.ret_string(ctx.arg_string(0))
      1 => ctx.ret_int(ctx.arg_string(0).length())
      _ => ctx.ret_string(ctx.arg_string(0) + "|" + ctx.arg_string(1))
    }
  })
  let out = rt.eval(
    (
      #|(() => {
      #|  const mk = (n) => { let s = ""; for (let i = 0; i < n; i++) s += String.fromCharCode(97 + (i % 26)); return s; };
      #|  const cases = ["", "a", "\u00e9\u4e2d\u{1F600}", "nul\u0000mid", mk(62), mk(63), mk(64), mk(126), mk(127), mk(128), mk(255), mk(256), mk(4096)];
      #|  for (const c of cases) {
      #|    if ($s.echo(c) !== c) return "echo mismatch len=" + c.length;
      #|    if ($s.len(c) !== c.length) return "len mismatch len=" + c.length;
      #|  }
      #|  const lone = "x\ud800y";
      #|  if ($s.echo(lone) !== lone) return "lone surrogate";
      #|  if ($s.typed(42, "b") !== "|b") return "number arg: " + $s.typed(42, "b");
      #|  if ($s.typed(undefined, mk(200)) !== "|" + mk(200)) return "undefined arg";
      #|  return "ok";
      #|})()
    ),
  )
  assert_eq(out.to_string_strict(), "ok")
  rt.close()
}

///|
test "bridge perf: CallContext string lane vs boxed Value lane (ns/op)" {
  let rt = Runtime::new()
  rt.install_namespace("$p", ["echo", "echoBoxed", "nop"], (_slot, ord, ctx) => {
    match ord {
      0 => ctx.ret_string(ctx.arg_string(0))
      1 => ctx.ret_value(ctx.arg_value(0))
      _ => ctx.ret_int(ctx.argc())
    }
  })
  rt.install_integers("$pi", ["nop"], fn(_s, _o, a0, _a1, _a2, _a3) { a0 })
  let iters = 200_000
  // H1..H5: with no wakeup hook / CDP session / foreign owner installed, the
  // whole JS <-> MoonBit bridge runs on the zero-mutex fast path.
  assert_eq(gil_sources_count(), 0L)
  reset_gil_stats()
  let fast = bridge_ns_per_op(rt, "$p.echo(s)", iters)
  let boxed = bridge_ns_per_op(rt, "$p.echoBoxed(s)", iters)
  let nop = bridge_ns_per_op(rt, "String($p.nop(s))", iters)
  let int_lane = bridge_ns_per_op(rt, "String($pi.nop(1))", iters)
  let js_only = bridge_ns_per_op(rt, "String(s.length)", iters)
  println(
    "bridge perf (ns/op, \{iters} iters): js_baseline=\{js_only} int_lane=\{int_lane} ns_nop=\{nop} arg_string+ret_string=\{fast} arg_value+ret_value=\{boxed}",
  )
  assert_eq(gil_stats().locks, 0L)
  assert_eq(gil_sources_count(), 0L)
  assert_true(fast > 0.0 && boxed > 0.0 && nop > 0.0)
  // The unboxed string lane must not be slower than boxing a Value root (+25% slack for noise).
  assert_true(fast <= boxed * 1.25)
  rt.close()
}

///|
test "zero-box setters / getters: parity with Value::set / Value::get" {
  let rt = Runtime::new()
  let a = rt.eval("({})")
  let b = rt.eval("({})")
  a.set_double("d", 1.5)
  b.set("d", 1.5)
  a.set_double("neg0", -0.0)
  b.set("neg0", -0.0)
  a.set_double("nan", 0.0 / 0.0)
  b.set("nan", 0.0 / 0.0)
  a.set_int("i", -7)
  b.set("i", -7)
  a.set_bool("t", true)
  b.set("t", true)
  a.set_bool("f", false)
  b.set("f", false)
  a.set_string("s", "h\u{e9}llo \u{1F600}")
  b.set("s", "h\u{e9}llo \u{1F600}")
  a.set_string("", "")
  b.set("", "")
  a.set_null("n")
  b.set("n", rt.eval("null"))
  let check = rt.eval(
    (
      #|(function (a, b) {
      #|  const ks = ["d", "neg0", "nan", "i", "t", "f", "s", "", "n"];
      #|  for (const k of ks) {
      #|    if (!Object.is(a[k], b[k])) return "mismatch " + k + ": " + String(a[k]) + " vs " + String(b[k]);
      #|    if (typeof a[k] !== typeof b[k]) return "type " + k;
      #|  }
      #|  return Object.keys(a).join(",") === Object.keys(b).join(",") ? "ok" : "keys";
      #|})
    ),
  )
  assert_eq(check.call(args=[a, b]).to_string_strict(), "ok")
  // Readers.
  assert_eq(a.get_double_or("d", -1.0), 1.5)
  assert_eq(a.get_double_or("d", -1.0), a.get("d").to_double())
  assert_eq(a.get_int_or("i", 0), -7)
  assert_eq(a.get_double_or("missing", 9.25), 9.25)
  assert_eq(a.get_int_or("s", 42), 42)
  assert_eq(a.get_int_or("n", 3), 3)
  assert_eq(a.get_int_or("t", 3), 3)
  // Int conversion matches Value::to_int.
  a.set_double("frac", -3.7)
  assert_eq(a.get_int_or("frac", 0), a.get("frac").to_int())
  a.set_double("big", 4294967298.0)
  assert_eq(a.get_int_or("big", 0), a.get("big").to_int())
  // Non-object receivers: getters fall back.
  let num = rt.eval("5")
  assert_eq(num.get_double_or("x", 2.0), 2.0)
  rt.close()
}

///|
test "zero-box setters / getters: exceptions propagate and are cleared" {
  let rt = Runtime::new()
  let o = rt.eval(
    (
      #|({
      #|  set boom(v) { throw new Error("setter boom " + v); },
      #|  get bad() { throw new Error("getter boom"); },
      #|  get eight() { return 8; },
      #|})
    ),
  )
  let err = try {
    o.set_double("boom", 2.0)
    ""
  } catch {
    JsException(message~) => message
    e => "other: \{e}"
  }
  assert_true(err.contains("setter boom 2"))
  let err2 = try {
    o.set_string("boom", "zz")
    ""
  } catch {
    JsException(message~) => message
    e => "other: \{e}"
  }
  assert_true(err2.contains("setter boom zz"))
  // Strict-mode frozen object: set fails.
  let frozen = rt.eval("Object.freeze({ a: 1 })")
  frozen.set_int("a", 2)
  assert_eq(frozen.get_int_or("a", -1), 1)
  // Throwing getter -> fallback, exception cleared (VM keeps running).
  assert_eq(o.get_double_or("bad", 1.25), 1.25)
  assert_eq(o.get_int_or("bad", 11), 11)
  assert_eq(o.get_int_or("eight", 0), 8)
  assert_eq(rt.eval("1 + 1").to_int(), 2)
  // Success after a failure leaves no stale error behind.
  o.set_double("ok", 3.0)
  assert_eq(o.get_double_or("ok", 0.0), 3.0)
  // Closed runtime.
  rt.close()
  let closed = try {
    o.set_double("x", 1.0)
    false
  } catch {
    Closed(_) => true
    _ => false
  }
  assert_true(closed)
  assert_eq(o.get_double_or("x", 7.0), 7.0)
}

///|
test "zero-box call_void fast paths: parity, receiver, exceptions" {
  let rt = Runtime::new()
  let log = rt.eval(
    (
      #|(globalThis.__zlog = [], function () {
      #|  "use strict";
      #|  __zlog.push(JSON.stringify([this === undefined, ...Array.from(arguments, (x) => typeof x === "object" && x !== null ? x.tag : x)]));
      #|})
    ),
  )
  let p = rt.eval("({ tag: 'P' })")
  let q = rt.eval("({ tag: 'Q' })")
  log.call_void_f64_2(1.5, -2.0)
  log.call_void(args=[
    ToJsValue::to_js_value(1.5, rt),
    ToJsValue::to_js_value(-2.0, rt),
  ])
  log.call_void_f64_2_val_2(3.0, 4.0, p, q)
  log.call_void(args=[
    ToJsValue::to_js_value(3.0, rt),
    ToJsValue::to_js_value(4.0, rt),
    p,
    q,
  ])
  log.call_void_str_1("h\u{e9}")
  log.call_void(args=[ToJsValue::to_js_value("h\u{e9}", rt)])
  log.call_void_str_2("", "b")
  log.call_void(args=[
    ToJsValue::to_js_value("", rt),
    ToJsValue::to_js_value("b", rt),
  ])
  // 4-arg Value lane (no FixedArray).
  log.call_void(args=[p, q, p, q])
  log.call_void(args=[p, q, p, q, p])
  let out = rt.eval("JSON.stringify(__zlog)").to_string_strict()
  assert_eq(
    out,
    (
      #|["[true,1.5,-2]","[true,1.5,-2]","[true,3,4,\"P\",\"Q\"]","[true,3,4,\"P\",\"Q\"]","[true,\"hé\"]","[true,\"hé\"]","[true,\"\",\"b\"]","[true,\"\",\"b\"]","[true,\"P\",\"Q\",\"P\",\"Q\"]","[true,\"P\",\"Q\",\"P\",\"Q\",\"P\"]"]
    ),
  )
  // Exceptions.
  let thrower = rt.eval(
    "(function (a, b) { throw new Error('call boom ' + a + ':' + b); })",
  )
  let e1 = try {
    thrower.call_void_f64_2(1.0, 2.0)
    ""
  } catch {
    JsException(message~) => message
    e => "other: \{e}"
  }
  assert_true(e1.contains("call boom 1:2"))
  let e2 = try {
    thrower.call_void_str_2("x", "y")
    ""
  } catch {
    JsException(message~) => message
    e => "other: \{e}"
  }
  assert_true(e2.contains("call boom x:y"))
  let e3 = try {
    thrower.call_void_f64_2_val_2(5.0, 6.0, p, q)
    ""
  } catch {
    JsException(message~) => message
    e => "other: \{e}"
  }
  assert_true(e3.contains("call boom 5:6"))
  // Non-function callee: same error kind as the boxed lane, no pending
  // exception left behind.
  let not_fn = rt.eval("({})")
  let kind = (e : HermesError) => {
    match e {
      TypeError(_) => "type"
      InvalidArgument(_) => "invalid"
      JsException(_) => "js"
      _ => "other"
    }
  }
  let e4 = try {
    not_fn.call_void_str_1("x")
    "none"
  } catch {
    e => kind(e)
  }
  let e5 = try {
    not_fn.call_void(args=[ToJsValue::to_js_value("x", rt)])
    "none"
  } catch {
    e => kind(e)
  }
  assert_eq(e4, e5)
  assert_true(e4 != "none")
  log.call_void_str_1("after")
  assert_eq(
    rt.eval("__zlog[__zlog.length - 1]").to_string_strict(),
    "[true,\"after\"]",
  )
  rt.close()
}

///|
/// Wall time (ns/op) of a MoonBit loop, measured with the VM's performance.now().
fn zero_box_ns_per_op(
  rt : Runtime,
  iters : Int32,
  body : () -> Unit raise HermesError,
) -> Double raise HermesError {
  for _ in 0..<2000 {
    body()
  }
  let t0 = rt.eval("performance.now()").to_double()
  for _ in 0..<iters {
    body()
  }
  let t1 = rt.eval("performance.now()").to_double()
  (t1 - t0) * 1.0e6 / iters.to_double()
}

///|
test "zero-box perf: primitive set/get and fixed-arity call_void vs boxed lanes" {
  let rt = Runtime::new()
  let o = rt.eval("({ x: 0, y: 0 })")
  let sink = rt.eval("(function (a, b, c, d) { globalThis.__zs = a; })")
  let p = rt.eval("({})")
  assert_eq(gil_sources_count(), 0L)
  reset_gil_stats()
  // Zero-box lanes create no hk_value / napi_ref handles.
  let live0 = rt.live_value_count()
  for i in 0..<1000 {
    o.set_double("x", i.to_double())
    o.set_int("y", i)
    o.set_bool("b", true)
    o.set_string("s", "v")
    o.set_null("n")
    ignore(o.get_double_or("x", 0.0))
    ignore(o.get_int_or("y", 0))
    sink.call_void_f64_2(1.0, 2.0)
    sink.call_void_f64_2_val_2(1.0, 2.0, p, p)
    sink.call_void_str_1("a")
    sink.call_void_str_2("a", "b")
  }
  // (May shrink if finalizers run; must never grow.)
  assert_true(rt.live_value_count() <= live0)
  let iters = 100_000
  let set_fast = zero_box_ns_per_op(rt, iters, () => o.set_double("x", 1.5))
  let set_boxed = zero_box_ns_per_op(rt, iters, () => o.set("x", 1.5))
  let get_fast = zero_box_ns_per_op(rt, iters, () => {
    ignore(o.get_double_or("x", 0.0))
  })
  let get_boxed = zero_box_ns_per_op(rt, iters, () => {
    ignore(o.get("x").to_double())
  })
  let call_fast = zero_box_ns_per_op(rt, iters, () => {
    sink.call_void_f64_2(1.0, 2.0)
  })
  let call_boxed = zero_box_ns_per_op(rt, iters, () => {
    sink.call_void(args=[
      ToJsValue::to_js_value(1.0, rt),
      ToJsValue::to_js_value(2.0, rt),
    ])
  })
  let str_fast = zero_box_ns_per_op(rt, iters, () => {
    sink.call_void_str_1("hello")
  })
  let str_boxed = zero_box_ns_per_op(rt, iters, () => {
    sink.call_void(args=[ToJsValue::to_js_value("hello", rt)])
  })
  println(
    "zero-box perf (ns/op, \{iters} iters): set_double=\{set_fast} set(boxed)=\{set_boxed} get_double_or=\{get_fast} get().to_double=\{get_boxed} call_void_f64_2=\{call_fast} call_void(boxed f64x2)=\{call_boxed} call_void_str_1=\{str_fast} call_void(boxed str)=\{str_boxed}",
  )
  assert_eq(gil_stats().locks, 0L)
  assert_eq(gil_sources_count(), 0L)
  assert_true(set_fast > 0.0 && get_fast > 0.0 && call_fast > 0.0)
  // Zero-box lanes must beat the boxed lanes (generous slack for noise).
  assert_true(set_fast < set_boxed)
  assert_true(get_fast < get_boxed)
  assert_true(call_fast < call_boxed)
  assert_true(str_fast < str_boxed)
  rt.close()
  assert_eq(gil_sources_count(), 0L)
}

///|
test "Value::is_bytes_view fail-closed detached detection without JS getter reentrancy" {
  let rt = Runtime::new()
  let attached_ab = rt.eval("new ArrayBuffer(8)")
  let attached_u8_empty = rt.eval("new Uint8Array(0)")
  let attached_u8 = rt.eval("new Uint8Array(8)")
  let attached_dv = rt.eval("new DataView(new ArrayBuffer(8))")
  let attached_dv_empty = rt.eval("new DataView(new ArrayBuffer(0))")
  assert_true(attached_ab.is_bytes_view())
  assert_true(attached_u8_empty.is_bytes_view())
  assert_true(attached_u8.is_bytes_view())
  assert_true(attached_dv.is_bytes_view())
  assert_true(attached_dv_empty.is_bytes_view())
  attached_ab.release()
  attached_u8_empty.release()
  attached_u8.release()
  attached_dv.release()
  attached_dv_empty.release()

  ignore(
    rt.eval(
      (
        #|globalThis.__detAb = new ArrayBuffer(8);
        #|globalThis.__detU8 = new Uint8Array(globalThis.__detAb);
        #|globalThis.__detDv = new DataView(globalThis.__detAb);
        #|globalThis.__detPoison = new Uint8Array(globalThis.__detAb);
        #|globalThis.__poisonCalls = 0;
        #|Object.defineProperty(globalThis.__detPoison, "buffer", {
        #|  get() {
        #|    globalThis.__poisonCalls++;
        #|    throw new Error("boom");
        #|  }
        #|});
        #|structuredClone(globalThis.__detAb, { transfer: [globalThis.__detAb] });
      ),
    ),
  )

  let det_ab = rt.eval("globalThis.__detAb")
  let det_u8 = rt.eval("globalThis.__detU8")
  let det_dv = rt.eval("globalThis.__detDv")
  let det_poison = rt.eval("globalThis.__detPoison")
  assert_false(det_ab.is_bytes_view())
  assert_false(det_u8.is_bytes_view())
  assert_false(det_dv.is_bytes_view())
  assert_false(det_poison.is_bytes_view())
  assert_eq(rt.eval("globalThis.__poisonCalls").to_int(), 0)
  assert_eq(rt.eval("1 + 1").to_int(), 2)
  det_ab.release()
  det_u8.release()
  det_dv.release()
  det_poison.release()
  rt.close()
}

///|
test "detached Uint8Array throws TypeError in crypto.getRandomValues TextDecoder.decode and Uint8Array.prototype.toBase64" {
  let rt = Runtime::new()
  let delete_val = rt.eval(
    (
      #|delete Uint8Array.prototype.toBase64;
      #|delete globalThis.TextDecoder;
      #|typeof Uint8Array.prototype.toBase64 + ":" + typeof globalThis.TextDecoder;
    ),
  )
  assert_eq(delete_val.to_string_strict(), "undefined:undefined")
  delete_val.release()

  wbtest_ensure_web_byte_primitives(rt.0)
  keep_alive_rt(rt.0)

  let res = rt.eval(
    (
      #|(() => {
      #|  function errName(fn) {
      #|    try {
      #|      fn();
      #|      return "NO_ERR";
      #|    } catch (e) {
      #|      return e instanceof TypeError ? "TypeError" : String(e && e.name || e);
      #|    }
      #|  }
      #|  const ab = new ArrayBuffer(8);
      #|  const u8 = new Uint8Array(ab);
      #|  u8.set([72, 101, 108, 108, 111, 33, 0, 0]);
      #|  const dv = new DataView(ab);
      #|  const dec = new TextDecoder();
      #|  const beforeDecode = dec.decode(new Uint8Array(ab, 0, 5));
      #|  const beforeB64 = new Uint8Array(ab, 0, 5).toBase64();
      #|  structuredClone(ab, { transfer: [ab] });
      #|  return JSON.stringify({
      #|    beforeDecode,
      #|    beforeB64,
      #|    rngErr: errName(() => crypto.getRandomValues(u8)),
      #|    decU8Err: errName(() => dec.decode(u8)),
      #|    decDvErr: errName(() => dec.decode(dv)),
      #|    decAbErr: errName(() => dec.decode(ab)),
      #|    b64Err: errName(() => u8.toBase64()),
      #|    emptyOk: new Uint8Array(0).toBase64(),
      #|    alive: 1 + 1,
      #|  });
      #|})()
    ),
  )
  let s = res.to_string_strict()
  res.release()
  assert_true(s.contains("\"beforeDecode\":\"Hello\""))
  assert_true(s.contains("\"beforeB64\":\"SGVsbG8=\""))
  assert_true(s.contains("\"rngErr\":\"TypeError\""))
  assert_true(s.contains("\"decU8Err\":\"TypeError\""))
  assert_true(s.contains("\"decDvErr\":\"TypeError\""))
  assert_true(s.contains("\"decAbErr\":\"TypeError\""))
  assert_true(s.contains("\"b64Err\":\"TypeError\""))
  assert_true(s.contains("\"emptyOk\":\"\""))
  assert_true(s.contains("\"alive\":2"))
  assert_eq(rt.live_value_count(), 0UL)
  rt.close()
}
