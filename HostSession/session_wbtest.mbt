///|
test "session transactional capability revocation retry output-args and deferred close" {
  let stopped : Ref[Int] = Ref(0)
  let rolled_back : Ref[Int] = Ref(0)
  let sess = Session::new()
  let rt = sess.runtime()

  // 1. Setup failure revokes retained JS references and runs rollback
  let bad_svc = CapService::system("clip", ["read", "readInto"], outputs=[-1, 0], fn(
    op,
    _args,
    ctx,
  ) {
    if op == "read" {
      Ok(Str("draft"))
    } else {
      let cap = ctx.arg_byte_length(0) catch { e => return Err(e.message()) }
      if cap < 4 {
        return Err("buffer-too-small")
      }
      let wrote = ctx.write_output_bytes(0, b"ABCD") catch {
        e => return Err(e.message())
      }
      Ok(Int(wrote))
    }
  })

  let mut setup_failed = false
  sess.install_cap(
    bad_svc,
    setup_js="globalThis.keptRead = __holt.clip.read; throw new Error('setup-boom');",
    stop=fn() { stopped.val += 1 },
    rollback=fn() { rolled_back.val += 1 },
  ) catch {
    _ => setup_failed = true
  }
  assert_true(setup_failed)
  assert_eq(rolled_back.val, 1)
  assert_eq(stopped.val, 0)

  // Retained reference `globalThis.keptRead()` must fail closed while Revoked!
  let revoked_msg = rt
    .eval("try { globalThis.keptRead(); 'unexpected'; } catch (e) { e.message; }")
    .to_string_strict()
  assert_true(revoked_msg.contains("capability revoked: clip"))

  // 2. Retry installation on the same namespace swaps dispatcher to Live!
  sess.install_cap(
    bad_svc,
    setup_js="globalThis.clipReady = __holt.clip.read();",
    stop=fn() { stopped.val += 1 },
  )
  assert_eq(rt.global().get("clipReady").to_string_strict(), "draft")

  // 3. OutputArgs: zero-copy write into Uint8Array slice without input decoding
  let out_script =
    #|const backing = new Uint8Array([9, 0, 0, 0, 0, 9]);
    #|const view = backing.subarray(1, 5);
    #|const n = __holt.clip.readInto(view);
    #|`${n}:${String.fromCharCode(backing[1], backing[2], backing[3], backing[4])}:${backing[0]},${backing[5]}`
  let out_res = rt.eval(out_script).to_string_strict()
  assert_eq(out_res, "4:ABCD:9,9")

  // 4. Strict admission rejects arbitrary JS objects without calling sneaky valueOf()
  let admit_script =
    #|let sneakyCalled = false;
    #|try {
    #|  __holt.clip.read({ valueOf() { sneakyCalled = true; return 1; } });
    #|  "ok";
    #|} catch (e) {
    #|  `${sneakyCalled}:${e.message}`;
    #|}
  let admit_msg = rt.eval(admit_script).to_string_strict()
  assert_true(admit_msg.has_prefix("false:"))

  // 5. Reentrant close inside an active host call defers VM destruction until outer eval unwinds!
  let js_observed : Ref[String] = Ref("")
  sess.install_cap(
    CapService::shell("lifecycle", ["selfClose", "observe"], fn(op, args, _ctx) {
      if op == "selfClose" {
        sess.close()
        // VM is still alive on stack until outer `eval` unwinds
        Ok(Str("closing-gracefully"))
      } else {
        match args[0] {
          Str(s) => js_observed.val = s
          _ => ()
        }
        Ok(Void)
      }
    }),
    stop=fn() { stopped.val += 10 },
  )
  // Once `selfClose()` requests close, subsequent host calls during unwind are rejected cleanly,
  // while JS finishes its expression and outer `eval` tears down the VM on exit!
  let mut post_close_rejected = false
  ignore(
    rt.eval(
      "const r = __holt.lifecycle.selfClose(); __holt.lifecycle.observe(r);",
    ),
  ) catch {
    _ => post_close_rejected = true
  }
  assert_true(post_close_rejected)
  assert_true(sess.is_closed())
  assert_eq(stopped.val, 11)
}

///|
test "two-tier runner HOLTHBC1 trailer zero-copy mmap GuestPayload and deterministic tick flush" {
  let compiler_rt = @HermesRuntime.Runtime::new()
  let guest_ts =
    #|interface BootCfg { appId: string; title: string; }
    #|Promise.resolve("mounted:ok").then((st: string) => {
    #|  globalThis.bootState = st;
    #|});
    #|40 + 2;
  let hbc = compiler_rt.compile_bytecode(guest_ts, source_url="app.ts", typescript=true)
  let hbc_bytes = hbc.to_bytes()
  compiler_rt.close()

  // Simulate packing a prelinked runner binary + BootManifest + 4KB-aligned .hbc into a single file
  let tdir = @HermesRuntime.system_temp_dir()
  let base_bin = "\{tdir}/mbt_hermes_fake_runner.bin"
  let packed_exe = "\{tdir}/mbt_hermes_packed_app.bin"
  let dummy_bc = @HermesRuntime.Bytecode::from_bytes(b"\x7FELF_FAKE_RUNNER_HEADER_BYTES_PADDING")
  dummy_bc.save_to_file(base_bin)
  let manifest_json = b"{\"appId\":\"com.holt.demo\",\"title\":\"Zero-Compiler Shell\"}"
  let packed_trailer = @HermesRuntime.TrailerBundle::pack_file(
    base_path=base_bin,
    output_path=packed_exe,
    manifest=manifest_json,
    hbc=hbc_bytes,
  )
  // Verify 16384-byte (16KB, Android 15+ compatible) page alignment on hbc_offset!
  assert_eq(packed_trailer.hbc_offset % @HermesRuntime.TRAILER_HBC_ALIGNMENT, 0L)
  assert_eq(packed_trailer.hbc_offset % 16384L, 0L)

  // Inspect trailer from disk without reading whole executable
  let inspected = match @HermesRuntime.TrailerBundle::inspect_file(packed_exe) {
    Some(t) => t
    None => abort("expected valid HOLTHBC1 trailer")
  }
  assert_eq(inspected.read_manifest(), manifest_json)

  // Simulate Windows Authenticode trailing signature appended after `HOLTHBC1` footer:
  // `inspect_file_at(path, pre_sig_end)` still resolves the trailer cleanly!
  let pre_sig_end = packed_trailer.hbc_offset + packed_trailer.hbc_size + 48L
  assert_eq(
    @HermesRuntime.TrailerBundle::inspect_file_at(packed_exe, pre_sig_end),
    Some(inspected),
  )

  // Boot `Session` from `GuestPayload::Trailer` and verify Contract D tick order:
  // enqueue_task -> drain_microtasks -> flush_hook!
  let events : Array[String] = []
  let woke_up : Ref[Int] = Ref(0)
  let sess = Session::new()
  sess.set_wakeup_hook(fn() { woke_up.val += 1 })
  sess.set_flush_hook(fn() {
    let st = sess.runtime().global().get("bootState").to_string_strict() catch {
      _ => "unset"
    }
    events.push("flush:\{st}")
  })

  let boot_val = sess.boot_guest(Trailer(inspected, source_url="app.hbc"))
  assert_eq(boot_val.to_int(), 42)
  assert_eq(events, ["flush:mounted:ok"])

  // Enqueue an async host callback that resolves another JS state update, then tick once
  sess.enqueue_task(fn() {
    events.push("task")
    ignore(
      sess
      .runtime()
      .eval("Promise.resolve('frame:2').then(v => { globalThis.bootState = v; });") catch {
        _ => abort("eval in task failed")
      },
    )
  })
  assert_eq(woke_up.val, 1)
  let ran = sess.tick()
  assert_eq(ran, 1)
  assert_eq(events, ["flush:mounted:ok", "task", "flush:frame:2"])

  // Verify retryable `try_close` (`before_close` cancels close on Err, succeeds on retry)
  let allow_close : Ref[Bool] = Ref(false)
  sess.set_before_close(fn() {
    if allow_close.val {
      Ok(())
    } else {
      Err("unsaved gpu work")
    }
  })
  assert_eq(sess.try_close(), Err("unsaved gpu work"))
  assert_false(sess.is_closed())
  assert_eq(sess.runtime().eval("21 * 2").to_int(), 42)
  allow_close.val = true
  assert_eq(sess.try_close(), Ok(()))
  assert_true(sess.is_closed())
}

///|
test "session GuestCalls frame hook order unsigned touches no-early-consume and BytecodeView" {
  let sess = Session::new()
  let flushed : Ref[Int] = Ref(0)
  sess.set_flush_hook(fn() { flushed.val += 1 })
  let js_utf8 : Bytes =
    b"####globalThis.events='';globalThis.kept=[];globalThis.addPair=function(a,b){return a+b;};globalThis.frame=function(b,a,t,h){events+='F';if(b!==4294967295||a!==2147483648||t.length!==8||h.length!==8||t[0]!==4294967295||h[0]!==-2147483648)throw Error('typed');kept.push(t);Promise.resolve().then(()=>{events+='M';});};globalThis.__holtResizeViewport=function(w,h){if(w!==12||h!==34)throw Error('vp');events+='R';};globalThis.__holtWheel=function(x,y){if(x!==2||y!==-3)throw Error('wh');events+='W';};"
  ignore(sess.boot_guest(Utf8Source(js_utf8[4:], source_url="frame.js", typescript=false)))
  assert_true(sess.has_function("frame"))
  assert_false(sess.has_function("missingFn"))
  assert_eq(sess.call_json("addPair", "[10, 20]"), 0)
  assert_eq(sess.call_json("missingFn", "[]"), 1)
  assert_eq(sess.call_json("addPair", "{not-array}"), -2)

  // Stage viewport + two coalesced wheel deltas, then run frame
  sess.stage_frame(Some((12.0, 34.0)), Some((-1.0, -5.0)))
  sess.stage_frame(None, Some((3.0, 2.0)))
  let touches = Array::make(12, 4294967295U)
  let hits = Array::make(12, -2147483648)
  sess.frame(4294967295U, 2147483648U, touches, hits)
  assert_eq(sess.runtime().global().get("events").to_string_strict(), "FRWM")
  assert_true(flushed.val >= 2)

  // Verify throwing `frame` preserves `__holtPendingViewport` without early consume
  ignore(sess.runtime().eval("globalThis.n=0;globalThis.frame=function(){throw Error('boom')};globalThis.__holtResizeViewport=function(){n++;};"))
  sess.stage_frame(Some((800.0, 600.0)), None)
  let mut threw = false
  sess.frame(0U, 0U, [], []) catch {
    _ => threw = true
  }
  assert_true(threw)
  assert_true(sess.runtime().eval("Array.isArray(__holtPendingViewport) && n === 0").to_bool())
  ignore(sess.runtime().eval("globalThis.frame=function(){};"))
  sess.frame(0U, 0U, [], [])
  assert_true(sess.runtime().eval("__holtPendingViewport === null && n === 1").to_bool())

  sess.close()
}
