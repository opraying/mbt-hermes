///|
#borrow(path_utf8)
extern "C" fn test_unlink_file(path_utf8 : Bytes) -> Int = "mbt_hermes_unlink_file"

///|
extern "C" fn test_static_napi_init_ptr() -> UInt64 = "mbt_hermes_test_static_napi_init_ptr"

///|
extern "C" fn test_wrapped_finalized_count() -> Int = "mbt_hermes_test_wrapped_finalized_count"

///|
test "abi probe and kit metadata" {
  assert_eq(abi_version(), 1U)
  assert_eq(c_abi_probe_size(), 48)
  assert_true(hbc_bytecode_version() >= 96U)
  // JIT is compiled in on macOS/Linux/Android and intentionally disabled on W^X Apple slices (iOS/visionOS/watchOS/Catalyst)
  let _ = is_jit_available()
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
  assert_eq(rt2.eval_bytecode(bc_from_view, source_url="aligned.hbc").to_int(), 225)
  assert_eq(rt2.eval_bytecode_view(aligned_hbc_view, source_url="view.hbc").to_int(), 225)

  // Odd-offset unaligned HBC slice fallback (offset = 3)
  let odd_buf : Array[Byte] = [b'X', b'Y', b'Z']
  for b in hbc_raw {
    odd_buf.push(b)
  }
  let odd_bytes = Bytes::from_array(odd_buf)
  assert_eq(
    rt2.eval_bytecode_view(odd_bytes[3:3 + hbc_raw.length()], source_url="odd.hbc").to_int(),
    225,
  )

  // Zero-copy UTF-8 TS slice evaluation without String UTF-16 transcoding
  let ts_off = 8 + hbc_raw.length() + 5
  let ts_view = bundle[ts_off:ts_off + ts_utf8.length()]
  assert_eq(
    rt2.eval_utf8_bytes(ts_view, source_url="slice.ts", typescript=true).to_int(),
    57,
  )

  rt1.close()
  rt2.close()
}

///|
test "objects arrays json microtasks and bidirectional exceptions" {
  let rt = Runtime::new()
  let obj = rt.new_object()
  obj.set("name", "holt")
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
  assert_eq(parsed.get("name").to_string_strict(), "holt")
  assert_eq(parsed.get("items").get_index(1).to_int(), 42)
  assert_true(obj.delete("version"))
  assert_true(!obj.has("version"))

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
test "holt-shaped ordinal namespace integer fast lane and deterministic release" {
  let rt = Runtime::new()

  // 1. Holt `@engine.Runtime::install`: ordinal-indexed host namespace
  rt.install_namespace(
    "$host",
    ["add", "greet", "makePair"],
    slot=4,
    (slot, ordinal, ctx) => {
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
    },
  )

  // 2. Holt `@engine.IntegerCalls`: zero-allocation scalar integer lane
  rt.install_integers(
    "$int",
    ["fma", "xorMix"],
    slot=9,
    fn(slot, ordinal, a0, a1, a2, _a3) {
      if slot != 9 {
        return -1
      }
      match ordinal {
        0 => a0 * a1 + a2
        1 => (a0 ^ a1) + a2
        _ => 0
      }
    },
  )

  let bench_script =
    #|let acc = 0;
    #|for (let i = 0; i < 2000; i++) {
    #|  acc = $int.fma(i, 2, $int.xorMix(acc, i, 1));
    #|}
    #|const p = $host.makePair($host.add(10, 32), acc);
    #|`${$host.greet('holt')}:${p.a}:${typeof p.b}`
  let res = rt.eval(bench_script)
  assert_eq(res.to_string_strict(), "hi:holt:42:number")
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
  let closed_flag : Ref[Int] = Ref(0)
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

  // Closing the runtime guarantees all `napi_wrap` native handles run their C finalizers!
  rt.close()
  assert_true(test_wrapped_finalized_count() > before_finalized)
}
