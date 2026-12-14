///|
extern "C" fn session_test_static_napi_init_ptr() -> UInt64 = "mbt_hermes_test_static_napi_init_ptr"

///|
extern "C" fn session_test_shunit_creator_ptr() -> UInt64 = "mbt_hermes_test_shunit_creator_ptr"

///|
extern "C" fn session_test_napi_addon_register_ptr() -> UInt64 = "mbt_napi_addon_register_module_ptr"

///|
test "session transactional capability revocation retry output-args and deferred close" {
  let stopped : Ref[Int32] = Ref(0)
  let rolled_back : Ref[Int32] = Ref(0)
  let sess = Session::new()
  let rt = sess.runtime()

  // 1. Setup failure revokes retained JS references and runs rollback
  let bad_svc = CapService::system(
    "clip",
    ["read", "readInto"],
    outputs=[-1, 0],
    fn(op, _args, ctx) {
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
    },
  )

  let mut setup_failed = false
  sess.install_cap(
    bad_svc,
    setup_js="globalThis.keptRead = __host.clip.read; throw new Error('setup-boom');",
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
    .eval(
      "try { globalThis.keptRead(); 'unexpected'; } catch (e) { e.message; }",
    )
    .to_string_strict()
  assert_true(revoked_msg.contains("capability revoked: clip"))

  // 2. Retry installation on the same namespace swaps dispatcher to Live!
  sess.install_cap(
    bad_svc,
    setup_js="globalThis.clipReady = __host.clip.read();",
    stop=fn() { stopped.val += 1 },
  )
  assert_eq(rt.global().get("clipReady").to_string_strict(), "draft")

  // 3. OutputArgs: zero-copy write into Uint8Array slice without input decoding
  let out_script =
    #|const backing = new Uint8Array([9, 0, 0, 0, 0, 9]);
    #|const view = backing.subarray(1, 5);
    #|const n = __host.clip.readInto(view);
    #|`${n}:${String.fromCharCode(backing[1], backing[2], backing[3], backing[4])}:${backing[0]},${backing[5]}`
  let out_res = rt.eval(out_script).to_string_strict()
  assert_eq(out_res, "4:ABCD:9,9")

  // 4. Strict admission rejects arbitrary JS objects without calling sneaky valueOf()
  let admit_script =
    #|let sneakyCalled = false;
    #|try {
    #|  __host.clip.read({ valueOf() { sneakyCalled = true; return 1; } });
    #|  "ok";
    #|} catch (e) {
    #|  `${sneakyCalled}:${e.message}`;
    #|}
  let admit_msg = rt.eval(admit_script).to_string_strict()
  assert_true(admit_msg.has_prefix("false:"))

  // 5. Reentrant close inside an active host call defers VM destruction until outer eval unwinds!
  let js_observed : Ref[String] = Ref("")
  sess.install_cap(
    CapService::shell("lifecycle", ["selfClose", "observe"], fn(
      op,
      args,
      _ctx,
    ) {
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
  let mut post_close_rejected = false
  ignore(
    rt.eval(
      "const r = __host.lifecycle.selfClose(); __host.lifecycle.observe(r);",
    ),
  ) catch {
    _ => post_close_rejected = true
  }
  assert_true(post_close_rejected)
  assert_true(sess.is_closed())
  assert_eq(stopped.val, 11)
}

///|
test "two-tier runner MBTHBC01 and custom magic trailer zero-copy mmap GuestPayload and tick flush" {
  let compiler_rt = @HermesRuntime.Runtime::new()
  let guest_ts =
    #|interface BootCfg { appId: string; title: string; }
    #|Promise.resolve("mounted:ok").then((st: string) => {
    #|  globalThis.bootState = st;
    #|});
    #|40 + 2;
  let hbc = compiler_rt.compile_bytecode(
    guest_ts,
    source_url="app.ts",
    typescript=true,
  )
  let hbc_bytes = hbc.to_bytes()
  compiler_rt.close()

  // Simulate packing a prelinked runner binary + manifest + 16KB-aligned .hbc into a single file
  let tdir = @HermesRuntime.system_temp_dir()
  let base_bin = "\{tdir}/mbt_hermes_fake_runner.bin"
  let packed_exe = "\{tdir}/mbt_hermes_packed_app.bin"
  let custom_exe = "\{tdir}/mbt_hermes_custom_magic.bin"
  let dummy_bc = @HermesRuntime.Bytecode::from_bytes(
    b"\x7FELF_FAKE_RUNNER_HEADER_BYTES_PADDING",
  )
  dummy_bc.save_to_file(base_bin)
  let manifest_json = b"{\"appId\":\"com.example.demo\",\"title\":\"Zero-Compiler Shell\"}"
  let packed_trailer = @HermesRuntime.TrailerBundle::pack_file(
    base_path=base_bin,
    output_path=packed_exe,
    manifest=manifest_json,
    hbc=hbc_bytes,
  )
  // Verify 16384-byte (16KB, Android 15+ compatible) page alignment on hbc_offset!
  assert_eq(
    packed_trailer.hbc_offset % @HermesRuntime.TRAILER_HBC_ALIGNMENT,
    0L,
  )
  assert_eq(packed_trailer.hbc_offset % 16384L, 0L)

  // Inspect default `MBTHBC01` trailer from disk without reading whole executable
  let inspected = match @HermesRuntime.TrailerBundle::inspect_file(packed_exe) {
    Some(t) => t
    None => abort("expected valid MBTHBC01 trailer")
  }
  assert_eq(inspected.read_manifest(), manifest_json)
  assert_eq(
    @HermesRuntime.TrailerBundle::inspect_file(packed_exe, magic=b"OTHERMAG"),
    None,
  )

  // Verify custom 8-byte downstream magic signature works identically
  let custom_magic = b"APPTRLR1"
  let custom_packed = @HermesRuntime.TrailerBundle::pack_file(
    base_path=base_bin,
    output_path=custom_exe,
    manifest=manifest_json,
    hbc=hbc_bytes,
    magic=custom_magic,
  )
  assert_eq(
    @HermesRuntime.TrailerBundle::inspect_file(custom_exe, magic=custom_magic),
    Some(custom_packed),
  )

  // Simulate Windows Authenticode trailing signature appended after 48-byte footer:
  let pre_sig_end = packed_trailer.hbc_offset + packed_trailer.hbc_size + 48L
  assert_eq(
    @HermesRuntime.TrailerBundle::inspect_file_at(packed_exe, pre_sig_end),
    Some(inspected),
  )

  // Boot `Session` from `GuestPayload::Trailer` and verify deterministic tick order
  let events : Array[String] = []
  let woke_up : Ref[Int32] = Ref(0)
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
      .eval(
        "Promise.resolve('turn:2').then(v => { globalThis.bootState = v; });",
      ) catch {
        _ => abort("eval in task failed")
      },
    )
  })
  assert_eq(woke_up.val, 1)
  let ran = sess.tick()
  assert_eq(ran, 1)
  assert_eq(events, ["flush:mounted:ok", "task", "flush:turn:2"])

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
test "session call_json has_function Utf8Source and background napi_async_work wakeup tick" {
  let sess = Session::new()
  let woke : Ref[Int32] = Ref(0)
  let flushed : Ref[Int32] = Ref(0)
  sess.set_wakeup_hook(fn() { woke.val += 1 })
  sess.set_flush_hook(fn() { flushed.val += 1 })
  sess.register_napi_module("DemoNative", session_test_static_napi_init_ptr())

  let js_utf8 : Bytes = b"####globalThis.acc=0;globalThis.bgDone=-1;globalThis.addPair=function(a,b){globalThis.acc=a+b;return globalThis.acc;};"
  ignore(
    sess.boot_guest(
      Utf8Source(js_utf8[4:], source_url="guest.js", typescript=false),
    ),
  )
  assert_true(sess.has_function("addPair"))
  assert_false(sess.has_function("missingFn"))
  assert_eq(sess.call_json("addPair", "[19, 23]"), 0)
  assert_eq(sess.runtime().global().get("acc").to_int(), 42)
  assert_eq(sess.call_json("missingFn", "[]"), 1)
  assert_eq(sess.call_json("addPair", "{not-array}"), -2)

  // Dispatch background `napi_async_work` and let `Session::tick()` drain platform tasks -> Promise -> flush!
  ignore(
    sess
    .runtime()
    .eval(
      "requireNativeModule('DemoNative').workerCompute(9).then(v => { globalThis.bgDone = v; });",
    ),
  )
  let mut spins = 0
  while (sess.runtime().global().get("bgDone").to_int() < 0 || woke.val == 0) &&
        spins < 200000 {
    ignore(sess.tick())
    spins += 1
  }
  assert_eq(sess.runtime().global().get("bgDone").to_int(), 82)
  assert_true(woke.val >= 1)
  assert_true(flushed.val >= 2)
  sess.close()
}

///|
test "session transactional reload self-reload guard generation fence and dev HMR" {
  let sess = Session::new()
  let before_reloads : Ref[Int32] = Ref(0)
  let cap_stops : Ref[Int32] = Ref(0)
  sess.on_before_reload(fn() { before_reloads.val += 1 })
  sess.register_napi_module("DemoNative", session_test_static_napi_init_ptr())
  sess.install_integers("$fast", ["mulAdd"], slot=3, fn(_s, _o, a, b, c, _d) {
    a * b + c
  })
  sess.install_cap(
    CapService::system("dev", ["syncSelfReload", "asyncSelfReload", "tag"], fn(
      op,
      _args,
      _ctx,
    ) {
      if op == "syncSelfReload" {
        // Must be rejected because active_call_depth() > 0!
        let _ = sess.reload() catch { e => return Err(e.message()) }
        Ok(Str("unexpected"))
      } else if op == "asyncSelfReload" {
        sess.request_reload(preserve_globals=["__route"])
        Ok(Str("scheduled"))
      } else {
        Ok(Str("v1"))
      }
    }),
    stop=fn() { cap_stops.val += 1 },
  )

  let v1_src =
    #|globalThis.__route = globalThis.__route ?? { page: "/home", count: 1 };
    #|globalThis.bootCount = (globalThis.bootCount ?? 0) + 1;
    #|const m = requireNativeModule("DemoNative");
    #|globalThis.summary = `${__host.dev.tag()}|${$fast.mulAdd(6, 7, 0)}|${m.readHandle(m.makeHandle(9))}|${__route.page}:${__route.count}`;
    #|globalThis.summary;
  let boot1 = sess.boot_guest(
    Source(code=v1_src, source_url="app.ts", typescript=true),
  )
  assert_eq(boot1.to_string_strict(), "v1|42|9|/home:1")
  assert_eq(sess.generation(), 1UL)

  // Mutate route state in generation 1
  ignore(
    sess.runtime().eval("globalThis.__route = { page: '/editor', count: 5 };"),
  )

  // 1. Synchronous self-reload inside guest callback is rejected safely
  let self_err = sess
    .runtime()
    .eval(
      "try { __host.dev.syncSelfReload(); } catch (e) { String(e.message); }",
    )
    .to_string_strict()
  assert_true(self_err.contains("request_reload"))
  assert_eq(sess.generation(), 1UL)

  // 2. Broken reload payload (syntax/runtime error) rolls back candidate & keeps gen 1 alive!
  let mut bad_caught = false
  let _ = sess.reload(
    payload=Source(
      code="throw new SyntaxError('broken-dev-save');",
      source_url="bad.ts",
      typescript=true,
    ),
    preserve_globals=["__route"],
  ) catch {
    _ => {
      bad_caught = true
      @HermesRuntime.Value::undefined(sess.runtime())
    }
  }
  assert_true(bad_caught)
  assert_eq(sess.generation(), 1UL)
  assert_eq(before_reloads.val, 0)
  assert_eq(cap_stops.val, 0)
  assert_eq(
    sess.runtime().eval("globalThis.__route.page").to_string_strict(),
    "/editor",
  )

  // 3. Stale async task queued for generation 1 BEFORE reload must be dropped after reload!
  let stale_ran : Ref[Int32] = Ref(0)
  let gen1 = sess.generation()
  sess.enqueue_for_generation(gen1, fn() { stale_ran.val += 1 })

  // 4. Valid `Session::reload` swaps VM in-place, replays caps + integers + N-API, and restores `__route`!
  let boot2 = sess.reload(preserve_globals=["__route"])
  assert_eq(boot2.to_string_strict(), "v1|42|9|/editor:5")
  assert_eq(sess.generation(), 2UL)
  assert_eq(before_reloads.val, 1)
  assert_eq(cap_stops.val, 1)
  assert_eq(stale_ran.val, 0)
  // Fresh VM proves `bootCount` reset to 1 while `__route` survived!
  assert_eq(sess.runtime().eval("globalThis.bootCount").to_int(), 1)

  // 5. Deferred `request_reload()` from inside guest JS callback executes cleanly on `Session::tick()`!
  let sched = sess
    .runtime()
    .eval("__host.dev.asyncSelfReload()")
    .to_string_strict()
  assert_eq(sched, "scheduled")
  assert_eq(sess.generation(), 2UL)
  ignore(sess.tick())
  assert_eq(sess.generation(), 3UL)
  assert_eq(
    sess.runtime().eval("globalThis.__route.page").to_string_strict(),
    "/editor",
  )

  // 6. In-place Dev HMR (`install_cap(replace=true)` + `eval_hmr_patch` + `eval_hmr_source_map` + `evict_napi_module`)
  sess.install_cap(
    CapService::system(
      "dev",
      ["syncSelfReload", "asyncSelfReload", "tag", "extraOp"],
      fn(op, _args, _ctx) {
        if op == "tag" {
          Ok(Str("v2-hmr"))
        } else if op == "extraOp" {
          Ok(Int(777))
        } else {
          Ok(Str("noop"))
        }
      },
    ),
    replace=true,
  )
  let patch_bc = sess
    .runtime()
    .compile_bytecode(
      "globalThis.hmrCount = (globalThis.bootCount * 100) + __host.dev.extraOp(); __host.dev.tag() + ':' + globalThis.hmrCount;",
      source_url="Component.tsx?hmr=1",
      typescript=true,
    )
  let hmr_res = sess.eval_hmr_patch(
    Bytecode(patch_bc, source_url="Component.tsx?hmr=1"),
    reclaim_garbage=true,
  )
  assert_eq(hmr_res.to_string_strict(), "v2-hmr:877")
  // Same VM generation (state preserved without full restart!)
  assert_eq(sess.generation(), 3UL)

  let sm_patch = b"globalThis.smPatched = 42;\nglobalThis.smPatched;\n"
  let sm_json = b"{\"version\":3,\"file\":\"Hot.js\",\"sources\":[\"Hot.tsx\"],\"names\":[],\"mappings\":\"AAAA\"}"
  assert_eq(
    sess
    .eval_hmr_source_map(sm_patch[:], sm_json[:], source_url="Hot.js?hmr=2")
    .to_int(),
    42,
  )
  assert_true(sess.evict_napi_module("DemoNative"))

  // 7. When debugger slice is active, verify `reload_with_cdp` preserves `CdpSession` & `CdpState`
  //    across synchronous self-reload rejection (`active_call_depth() > 0`), unregistered SHUnit
  //    rejection, failed candidate reloads, AND valid reloads!
  if @HermesRuntime.is_debugger_available() {
    let msgs : Array[String] = []
    let cdp_holder : Ref[@HermesRuntime.CdpSession?] = Ref(None)
    let cdp1 = @HermesRuntime.CdpSession::new(sess.runtime(), fn(m) {
      msgs.push(m)
    })
    cdp_holder.val = Some(cdp1)

    // Register a breakpoint on a dedicated URL whose survival we verify after all rejections & reloads!
    cdp1.handle_command(
      "{\"id\":1,\"method\":\"Debugger.setBreakpointByUrl\",\"params\":{\"lineNumber\":99,\"url\":\"file:///app/bp_survives.js\"}}",
    )
    ignore(cdp1.service_tasks())
    // Extract `"breakpointId":"..."` from response #1
    let mut bp_id = ""
    for m in msgs {
      if m.contains("\"id\":1") && m.contains("\"breakpointId\":\"") {
        let marker = "\"breakpointId\":\""
        if m.find(marker) is Some(idx) {
          let after = m[idx + marker.length():].to_owned()
          if after.find("\"") is Some(end_q) {
            bp_id = after[:end_q].to_owned()
          }
        }
      }
    }
    assert_true(bp_id != "")

    // 7a. Synchronous `reload_with_cdp` inside an active guest callback (`active_call_depth() > 0`)
    //     MUST reject BEFORE closing `cdp1` or dropping `CdpState`!
    sess.install_cap(
      CapService::system("cdpGuard", ["trySyncCdpReload"], fn(
        _op,
        _args,
        _ctx,
      ) {
        guard cdp_holder.val is Some(active_cdp) else {
          return Err("missing cdp")
        }
        let res = sess.reload_with_cdp(active_cdp, fn(m) { msgs.push(m) }) catch {
          e => return Err("unexpected raise: \{e.message()}")
        }
        match res {
          Ok(_) => Ok(Str("unexpected-ok"))
          Err((e, returned_cdp)) => {
            cdp_holder.val = Some(returned_cdp)
            let alive = !returned_cdp.is_closed()
            let has_hint = e.message().contains("request_reload")
            Ok(Str("\{alive}:\{has_hint}"))
          }
        }
      }),
    )
    let guard_out = sess
      .runtime()
      .eval("__host.cdpGuard.trySyncCdpReload()")
      .to_string_strict()
    assert_eq(guard_out, "true:true")
    assert_eq(sess.generation(), 3UL)

    // 7b. Unregistered `StaticUnitName` early rejection in `reload_with_cdp` also keeps `cdp` unclosed!
    guard cdp_holder.val is Some(cdp_after_guard) else { abort("missing cdp") }
    let cdp_after_typo = match
      sess.reload_with_cdp(
        cdp_after_guard,
        fn(m) { msgs.push(m) },
        payload=StaticUnitName(name="nonexistent_cdp_shunit"),
      ) {
      Ok(_) => abort("expected reload_with_cdp to reject unregistered SHUnit")
      Err((_e, same_cdp)) => same_cdp
    }
    assert_true(!cdp_after_typo.is_closed())
    assert_eq(sess.generation(), 3UL)

    // 7c. Failed candidate reload recovers `CdpSession` + `CdpState` onto surviving generation 3!
    let cdp_after_fail = match
      sess.reload_with_cdp(
        cdp_after_typo,
        fn(m) { msgs.push(m) },
        payload=Source(
          code="throw new Error('cdp-bad-save');",
          source_url="bad_cdp.js",
          typescript=false,
        ),
      ) {
      Ok(_) => abort("expected reload_with_cdp to return Err on broken payload")
      Err((_e, recovered_cdp)) => recovered_cdp
    }
    assert_eq(sess.generation(), 3UL)

    // 7d. Valid reload hands over `CdpState` onto generation 4 and emits `Debugger.scriptParsed`!
    msgs.clear()
    let (rval, cdp4) = match
      sess.reload_with_cdp(
        cdp_after_fail,
        fn(m) { msgs.push(m) },
        payload=Source(
          code="globalThis.cdpReloaded = 99; globalThis.cdpReloaded;",
          source_url="file:///app/reloaded_cdp.js",
          typescript=false,
        ),
      ) {
      Ok(pair) => pair
      Err((e, c)) => {
        c.close()
        raise e
      }
    }
    assert_eq(rval.to_int(), 99)
    assert_eq(sess.generation(), 4UL)
    let mut saw_reloaded_script = false
    for m in msgs {
      if m.contains("Debugger.scriptParsed") && m.contains("reloaded_cdp.js") {
        saw_reloaded_script = true
      }
    }
    assert_true(saw_reloaded_script)

    // Prove breakpoint `bp_id` set on `cdp1` survived ALL 3 failed reloads + 1 valid reload!
    msgs.clear()
    cdp4.handle_command(
      "{\"id\":77,\"method\":\"Debugger.removeBreakpoint\",\"params\":{\"breakpointId\":\"\{bp_id}\"}}",
    )
    ignore(cdp4.service_tasks())
    let mut bp_removed_cleanly = false
    for m in msgs {
      if m.contains("\"id\":77") &&
        m.contains("\"result\":{}") &&
        !m.contains("\"error\"") {
        bp_removed_cleanly = true
      }
    }
    assert_true(bp_removed_cleanly)
    cdp4.close()
  }

  sess.close()
  assert_true(cap_stops.val >= 3)
}

///|
test "session StaticUnitName and StaticUnit consecutive reloads respect single-SHRuntime constraint" {
  let ptr = session_test_shunit_creator_ptr()
  if ptr == 0UL {
    // MSVC `cl.exe /std:c11` omits the inline `static_h.h` C test fixture in `abi_probe.c`.
    return
  }
  @HermesRuntime.register_sh_unit_ptr("session_test_unit", ptr)
  assert_true(@HermesRuntime.has_sh_unit("session_test_unit"))

  let reloads : Ref[Int32] = Ref(0)
  let stops : Ref[Int32] = Ref(0)
  let sess = Session::new(config=@HermesRuntime.Config::watchos())
  sess.on_before_reload(fn() { reloads.val += 1 })
  sess.install_cap(
    CapService::system("env", ["ping"], fn(_op, _args, _ctx) { Ok(Int(7)) }),
    stop=fn() { stops.val += 1 },
  )

  // Boot via `GuestPayload::StaticUnitName`
  let b1 = sess.boot_guest(StaticUnitName(name="session_test_unit"))
  assert_eq(b1.to_string_strict(), "shunit#1@init:0")
  assert_eq(sess.generation(), 1UL)

  // Missing `StaticUnitName` on reload rejects BEFORE tearing down the live `SHUnit` VM!
  let mut caught_typo = false
  ignore(sess.reload(payload=StaticUnitName(name="unregistered_unit"))) catch {
    InvalidArgument(_) => caught_typo = true
    _ => ()
  }
  assert_true(caught_typo)
  assert_eq(sess.generation(), 1UL)
  assert_eq(reloads.val, 0)

  // Mutate preserved state in generation 1 (`Config::watchos()` has no compiler, so use `Value` API!)
  let route1 = sess.runtime().new_object()
  route1.set("page", "/aot-v1")
  route1.set("count", 2)
  sess.runtime().global().set("__route", route1)

  // Reload #1 (`StaticUnitName` -> `StaticUnitName`): `old_rt` closes first so `unit_index` resets cleanly!
  let b2 = sess.reload(preserve_globals=["__route"])
  assert_eq(b2.to_string_strict(), "shunit#1@/aot-v1:2")
  assert_eq(sess.generation(), 2UL)
  assert_eq(reloads.val, 1)
  assert_eq(stops.val, 1)

  // Reload #2 (`StaticUnitName` -> `StaticUnit(creator_ptr~)`): back-to-back reload #2!
  let route2 = sess.runtime().new_object()
  route2.set("page", "/aot-v2")
  route2.set("count", 9)
  sess.runtime().global().set("__route", route2)
  let b3 = sess.reload(payload=StaticUnit(creator_ptr=ptr), preserve_globals=[
    "__route",
  ])
  assert_eq(b3.to_string_strict(), "shunit#1@/aot-v2:9")
  assert_eq(sess.generation(), 3UL)
  assert_eq(reloads.val, 2)
  assert_eq(stops.val, 2)

  // Deferred `request_reload` #3 on `StaticUnitName` via `Session::tick()`!
  sess.request_reload(payload=StaticUnitName(name="session_test_unit"), preserve_globals=[
    "__route",
  ])
  ignore(sess.tick())
  assert_eq(sess.generation(), 4UL)
  assert_eq(sess.runtime().global().get("shunitBootSeq").to_int(), 1)
  sess.close()
}

///|
fn extract_first_json_string_after(hay : String, key_prefix : String) -> String {
  guard hay.find(key_prefix) is Some(idx) else { return "" }
  let after = hay[idx + key_prefix.length():].to_owned()
  guard after.find("\"") is Some(end_q) else { return "" }
  after[:end_q].to_owned()
}

///|
test "session live CDP Inspector pause stepOver evaluateOnCallFrame InspectorConsole sourceMapURL and breakpoint-preserving reload" {
  if !@HermesRuntime.is_debugger_available() {
    return
  }

  let sess = Session::new(config={
    ..@HermesRuntime.Config::default(),
    enable_jit: false,
  })
  let term_logs : Array[(@HermesRuntime.ConsoleLevel, String)] = []
  sess.set_console_hook(fn(lv, msg) { term_logs.push((lv, msg)) })
  sess.register_source_map_url(
    "custom_boot.js", "http://127.0.0.1:9229/custom_boot.js.map",
  )

  // 1. Boot BEFORE attaching CDP: `CDPDebugAPI` buffers boot `console.log` + script source!
  let b0 = sess.boot_guest(
    Source(
      code="console.log('boot-before-cdp', 7); 10;",
      source_url="custom_boot.js",
      typescript=false,
    ),
  )
  assert_eq(b0.to_int(), 10)
  assert_eq(term_logs, [(Log, "boot-before-cdp 7")])

  // State machine driving programmatic DevTools client inside `on_message`
  let phase : Ref[Int32] = Ref(0)
  let pause_count : Ref[Int32] = Ref(0)
  let guard_blocked_while_paused : Ref[Bool] = Ref(false)
  let eval_frame_v1_ok : Ref[Bool] = Ref(false)
  let stepped_line3_ok : Ref[Bool] = Ref(false)
  let eval_frame_v2_ok : Ref[Bool] = Ref(false)

  let on_cdp_msg = fn(m : String) -> Unit {
    if m.contains("\"method\":\"Debugger.paused\"") {
      pause_count.val += 1
      let cf_id = extract_first_json_string_after(m, "\"callFrameId\":\"")
      if phase.val == 1 && pause_count.val == 1 {
        // Paused at breakpoint line 2 in v1! Verify `active_call_depth() > 0` blocks sync reload!
        if sess.runtime().active_call_depth() > 0 {
          let blocked = try {
            ignore(sess.reload())
            false
          } catch {
            InvalidArgument(_) => true
            _ => false
          }
          if blocked && sess.cdp() is Some(c) && !c.is_closed() {
            guard_blocked_while_paused.val = true
          }
        }
        // Inspect local variable `localVal` (`21 + 100 == 121`) while paused!
        if sess.cdp() is Some(c) {
          c.handle_command(
            "{\"id\":301,\"method\":\"Debugger.evaluateOnCallFrame\",\"params\":{\"callFrameId\":\"\{cf_id}\",\"expression\":\"localVal + 100\",\"returnByValue\":true}}",
          ) catch {
            _ => ()
          }
        }
      } else if phase.val == 1 && pause_count.val == 2 {
        // Stepped over line 2 onto line 3 (`"reason":"step"`)!
        if m.contains("\"lineNumber\":3") {
          stepped_line3_ok.val = true
        }
        if sess.cdp() is Some(c) {
          c.handle_command("{\"id\":303,\"method\":\"Debugger.resume\"}") catch {
            _ => ()
          }
        }
      } else if phase.val == 2 && pause_count.val == 3 {
        // Hit the PRESERVED breakpoint automatically during `Session::reload` v2 boot!
        if sess.cdp() is Some(c) {
          c.handle_command(
            "{\"id\":401,\"method\":\"Debugger.evaluateOnCallFrame\",\"params\":{\"callFrameId\":\"\{cf_id}\",\"expression\":\"localVal + 100\",\"returnByValue\":true}}",
          ) catch {
            _ => ()
          }
        }
      } else if sess.cdp() is Some(c) {
        c.handle_command("{\"id\":999,\"method\":\"Debugger.resume\"}") catch {
          _ => ()
        }
      }
    } else if m.contains("\"id\":301") && m.contains("\"value\":121") {
      eval_frame_v1_ok.val = true
      if sess.cdp() is Some(c) {
        c.handle_command("{\"id\":302,\"method\":\"Debugger.stepOver\"}") catch {
          _ => ()
        }
      }
    } else if m.contains("\"id\":401") && m.contains("\"value\":150") {
      eval_frame_v2_ok.val = true
      if sess.cdp() is Some(c) {
        c.handle_command("{\"id\":402,\"method\":\"Debugger.resume\"}") catch {
          _ => ()
        }
      }
    }
  }

  let _ = sess.attach_cdp(on_message=on_cdp_msg)

  // 2. Drain initial buffered outbound frames: verify buffered `boot-before-cdp` consoleAPICalled
  //    AND explicit `custom_boot.js` `sourceMapURL`!
  let init_frames = sess.cdp_drain_outbound()
  let mut saw_buffered_console = false
  let mut saw_custom_smap = false
  for f in init_frames {
    if f.contains("Runtime.consoleAPICalled") && f.contains("boot-before-cdp") {
      saw_buffered_console = true
    }
    if f.contains("Debugger.scriptParsed") &&
      f.contains("custom_boot.js") &&
      f.contains(
        "\"sourceMapURL\":\"http://127.0.0.1:9229/custom_boot.js.map\"",
      ) {
      saw_custom_smap = true
    }
  }
  assert_true(saw_buffered_console)
  assert_true(saw_custom_smap)

  // 3. Verify automatic `.hbc` -> `.hbc.map` `sourceMapURL` association on `Debugger.scriptParsed`!
  let guest_hbc = sess
    .runtime()
    .compile_bytecode(
      "globalThis.hbcTag = 77; 77;",
      source_url="file:///app/chunk.hbc?hmr=1",
    )
  assert_eq(
    sess
    .eval_hmr_patch(
      Bytecode(guest_hbc, source_url="file:///app/chunk.hbc?hmr=1"),
    )
    .to_int(),
    77,
  )
  let hbc_frames = sess.cdp_drain_outbound()
  let mut saw_auto_hbc_smap = false
  for f in hbc_frames {
    if f.contains("Debugger.scriptParsed") &&
      f.contains("\"sourceMapURL\":\"file:///app/chunk.hbc.map?hmr=1\"") {
      saw_auto_hbc_smap = true
    }
  }
  assert_true(saw_auto_hbc_smap)

  // 4. Set breakpoint on `file:///app/live_debug.js` line 2 (0-based), trigger pause -> guard -> eval -> stepOver -> resume!
  ignore(
    sess.cdp_handle_command(
      "{\"id\":200,\"method\":\"Debugger.setBreakpointByUrl\",\"params\":{\"lineNumber\":2,\"url\":\"file:///app/live_debug.js\"}}",
    ),
  )
  ignore(sess.cdp_drain_outbound())

  let live_v1 =
    #|function computeStep(base) {
    #|  let localVal = base + 10;
    #|  localVal = localVal * 2;
    #|  return localVal + 1;
    #|}
    #|computeStep(11);
  phase.val = 1
  let v1_res = sess
    .runtime()
    .eval(live_v1, source_url="file:///app/live_debug.js")
    .to_int()
  assert_eq(v1_res, 43)
  assert_true(guard_blocked_while_paused.val)
  assert_true(eval_frame_v1_ok.val)
  assert_true(stepped_line3_ok.val)
  assert_eq(pause_count.val, 2)
  ignore(sess.cdp_drain_outbound())

  // 5. `Session::reload` into `live_v2` (WITHOUT re-setting the breakpoint!):
  //    Automatically migrates `CdpState` + `set_console_hook` + `source_map_urls` and hits the
  //    preserved breakpoint on `file:///app/live_debug.js` line 2 during v2 boot (`localVal = 50`)!
  let live_v2 =
    #|function computeStep(base) {
    #|  let localVal = base + 10;
    #|  localVal = localVal * 2;
    #|  console.warn("reloaded-v2-console");
    #|  return localVal + 1;
    #|}
    #|computeStep(40);
  phase.val = 2
  let v2_res = sess
    .reload(
      payload=Source(
        code=live_v2,
        source_url="file:///app/live_debug.js",
        typescript=false,
      ),
    )
    .to_int()
  assert_eq(v2_res, 101)
  assert_eq(sess.generation(), 2UL)
  assert_true(eval_frame_v2_ok.val)
  assert_eq(pause_count.val, 3)

  // Both `Session::set_console_hook` AND CDP `Runtime.consoleAPICalled` captured v2 console.warn!
  assert_true(term_logs.contains((Warn, "reloaded-v2-console")))
  let v2_frames = sess.cdp_drain_outbound()
  let mut saw_v2_cdp_console = false
  for f in v2_frames {
    if f.contains("Runtime.consoleAPICalled") &&
      f.contains("\"warning\"") &&
      f.contains("reloaded-v2-console") {
      saw_v2_cdp_console = true
    }
  }
  assert_true(saw_v2_cdp_console)

  // 6. Idle WebSocket JSON-RPC `cdp_handle_command` + `cdp_poll_outbound` round-trip
  ignore(
    sess.cdp_handle_command(
      "{\"id\":500,\"method\":\"Runtime.evaluate\",\"params\":{\"expression\":\"21 * 2\",\"returnByValue\":true}}",
    ),
  )
  let mut saw_eval_500 = false
  while sess.cdp_poll_outbound() is Some(frame) {
    if frame.contains("\"id\":500") && frame.contains("\"value\":42") {
      saw_eval_500 = true
    }
  }
  assert_true(saw_eval_500)

  sess.close()
}

///|
test "NapiAddon addon_fn_trampoline returns non-zero napi_value multi-arg void and errors safely" {
  let void_calls : Ref[Int32] = Ref(0)
  @NapiAddon.register_plugin(ex => {
    ex.set_string("tag", "trampoline-ok")
    ex.def_fn("addThree", call => {
      let a = call.arg_int(0)
      let b = call.arg_int(1)
      let c = call.arg_int(2)
      call.ret_int(a + b + c)
    })
    ex.def_fn("makeRecord", call => {
      let env = call.env()
      let obj = env.new_object()
      obj.set(env, call.arg_string(0), env.int(call.arg_int(1)))
      call.ret(obj)
    })
    ex.def_fn("echoStr", call => call.ret_string("echo:" + call.arg_string(0)))
    ex.def_fn("sumMany", call => {
      let n = call.argc()
      let mut total = 0
      for i = 0; i < n; i = i + 1 {
        total += call.arg_int(i)
      }
      call.ret_int(total)
    })
    ex.def_fn("makeGreeter", call => {
      let env = call.env()
      let prefix = call.arg_string(0)
      let fn_val = env.new_function("greet", inner => {
        inner.ret_string(prefix + ":" + inner.arg_string(0))
      })
      call.ret(fn_val)
    })
    ex.def_fn("bumpVoid", _call => void_calls.val += 1)
    ex.def_fn("voidCount", call => call.ret_int(void_calls.val))
    ex.def_fn("failType", call => {
      // Set a non-zero ret_val before raising to ensure error path still returns NULL/pending exception
      call.ret_int(999)
      raise @NapiAddon.AddonError::TypeError(message="bad type")
    })
    ex.def_fn("failRange", _call => {
      raise @NapiAddon.AddonError::RangeError(message="out of range")
    })
    ex.def_fn("failGeneric", _call => {
      raise @NapiAddon.AddonError::Error(message="generic boom")
    })
  })

  let sess = Session::new()
  sess.register_napi_module(
    "MbtAddonTrampoline",
    session_test_napi_addon_register_ptr(),
  )

  let script =
    #|const mod = requireNativeModule("MbtAddonTrampoline");
    #|const sum3 = mod.addThree(10, 20, 12);
    #|const rec = mod.makeRecord("score", 77);
    #|const echoed = mod.echoStr("hermes");
    #|// > 16 args exercises heap-allocated argv path in addon_fn_trampoline
    #|const many = mod.sumMany(1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20);
    #|const greeter = mod.makeGreeter("hi");
    #|const greeted = greeter("world");
    #|const vRes = mod.bumpVoid();
    #|let loopSum = 0;
    #|for (let i = 0; i < 64; i++) {
    #|  loopSum += mod.addThree(i, 1, 2);
    #|}
    #|function catchErr(fn) {
    #|  try {
    #|    return "NOERR:" + String(fn());
    #|  } catch (e) {
    #|    return `${e.name}:${e.message}`;
    #|  }
    #|}
    #|const e1 = catchErr(() => mod.failType());
    #|const e2 = catchErr(() => mod.failRange());
    #|const e3 = catchErr(() => mod.failGeneric());
    #|`${mod.tag}|${sum3}|${rec.score}|${echoed}|${many}|${greeted}|${String(vRes)}|${mod.voidCount()}|${loopSum}|${e1}|${e2}|${e3}`;
  let out1 = sess
    .boot_guest(
      Source(code=script, source_url="addon_trampoline.js", typescript=false),
    )
    .to_string_strict()
  let expected_loop = 64 * 63 / 2 + 64 * 3
  assert_eq(
    out1,
    "trampoline-ok|42|77|echo:hermes|210|hi:world|undefined|1|\{expected_loop}|TypeError:bad type|RangeError:out of range|Error:generic boom",
  )

  // Verify reload cleanly re-runs napi_register_module_v1 and trampoline works in generation 2
  let out2 = sess.reload().to_string_strict()
  assert_eq(
    out2,
    "trampoline-ok|42|77|echo:hermes|210|hi:world|undefined|2|\{expected_loop}|TypeError:bad type|RangeError:out of range|Error:generic boom",
  )
  sess.close()
}

///|
test "session install_lazy_cap is_cap_materialized rollback reload re-arm and zero untouched teardown" {
  let eager_stops : Ref[Int32] = Ref(0)
  let gpu_factories : Ref[Int32] = Ref(0)
  let gpu_setups : Ref[Int32] = Ref(0)
  let gpu_stops : Ref[Int32] = Ref(0)
  let audio_factories : Ref[Int32] = Ref(0)
  let audio_stops : Ref[Int32] = Ref(0)

  let sess = Session::new()
  sess.install_cap(
    CapService::system("eager", ["id"], fn(_op, _args, _ctx) { Ok(Int(1)) }),
    stop=fn() { eager_stops.val += 1 },
  )
  sess.install_lazy_cap(
    "gpu",
    fn() {
      gpu_factories.val += 1
      let svc = CapService::system("gpu", ["ping"], fn(_op, args, _ctx) {
        match args[0] {
          Number(n) => Ok(Int(n.to_int() * 2))
          _ => Ok(Int(0))
        }
      })
      (svc, Some(fn() { gpu_stops.val += 1 }))
    },
    setup_fn=r => {
      gpu_setups.val += 1
      let flag = @HermesRuntime.Value::from_string(r, "fn-ok")
      r.global().set("__gpuSetupFn", flag)
      flag.release()
    },
    setup_js="globalThis.__gpuSetupJs = __host.gpu.ping(5);",
  )
  sess.install_lazy_cap("audio", fn() {
    audio_factories.val += 1
    let svc = CapService::system("audio", ["noop"], fn(_op, _args, _ctx) {
      Ok(Int(99))
    })
    (svc, Some(fn() { audio_stops.val += 1 }))
  })

  assert_true(sess.is_cap_materialized("eager"))
  assert_false(sess.is_cap_materialized("gpu"))
  assert_false(sess.is_cap_materialized("audio"))
  assert_eq(gpu_factories.val, 0)
  assert_eq(gpu_setups.val, 0)
  assert_eq(audio_factories.val, 0)

  // Gen 1 leaves both lazy caps untouched
  let v1 = sess.boot_guest(
    Source(code="__host.eager.id()", source_url="boot.js", typescript=false),
  )
  assert_eq(v1.to_int(), 1)
  v1.release()
  assert_eq(gpu_factories.val, 0)
  assert_eq(audio_factories.val, 0)
  assert_eq(gpu_stops.val, 0)
  assert_eq(audio_stops.val, 0)

  // Reload to gen 2: eager stopped once, untouched lazy caps had ZERO stop/factory calls
  let v2 = sess.reload()
  assert_eq(v2.to_int(), 1)
  v2.release()
  assert_eq(eager_stops.val, 1)
  assert_eq(gpu_factories.val, 0)
  assert_eq(gpu_stops.val, 0)
  assert_eq(audio_factories.val, 0)
  assert_eq(audio_stops.val, 0)
  assert_false(sess.is_cap_materialized("gpu"))

  // First JS access materializes `gpu` (runs factory -> setup_fn -> setup_js) while `audio` stays lazy
  let gpu_js =
    #|const a = __host.gpu.ping(21);
    #|const b = __host.gpu.ping(3);
    #|const d = Object.getOwnPropertyDescriptor(__host, "gpu");
    #|`${a}:${b}:${__gpuSetupFn}:${__gpuSetupJs}:${"value" in d}:${"get" in d}`
  let gpu_res = sess.runtime().eval(gpu_js)
  assert_eq(gpu_res.to_string_strict(), "42:6:fn-ok:10:true:false")
  gpu_res.release()
  assert_true(sess.is_cap_materialized("gpu"))
  assert_false(sess.is_cap_materialized("audio"))
  assert_eq(gpu_factories.val, 1)
  assert_eq(gpu_setups.val, 1)

  // Rollback tests: setup_fn failure, setup_js throw, and ns mismatch all call stop immediately
  let flaky_fail : Ref[Bool] = Ref(true)
  let flaky_stops : Ref[Int32] = Ref(0)
  sess.install_lazy_cap(
    "flaky",
    fn() {
      let svc = CapService::system("flaky", ["id"], fn(_op, _args, _ctx) {
        Ok(Int(77))
      })
      (svc, Some(fn() { flaky_stops.val += 1 }))
    },
    setup_fn=_r => {
      if flaky_fail.val {
        raise @HermesRuntime.HermesError::InvalidArgument(
          message="flaky-setup-failed",
        )
      }
    },
  )
  let fl1 = sess
    .runtime()
    .eval("try { __host.flaky.id(); 'NOERR'; } catch (e) { e.message; }")
  assert_eq(fl1.to_string_strict(), "flaky-setup-failed")
  fl1.release()
  assert_eq(flaky_stops.val, 1)
  assert_false(sess.is_cap_materialized("flaky"))

  flaky_fail.val = false
  let fl2 = sess.runtime().eval("__host.flaky.id()")
  assert_eq(fl2.to_int(), 77)
  fl2.release()
  assert_true(sess.is_cap_materialized("flaky"))

  let badjs_stops : Ref[Int32] = Ref(0)
  sess.install_lazy_cap(
    "badJs",
    fn() {
      let svc = CapService::system("badJs", ["ping"], fn(_op, _args, _ctx) {
        Ok(Int(1))
      })
      (svc, Some(fn() { badjs_stops.val += 1 }))
    },
    setup_js="globalThis.__keptBadOp = __host.badJs.ping; throw new Error('setup-js-boom');",
  )
  let bj = sess
    .runtime()
    .eval("try { __host.badJs.ping(); 'NOERR'; } catch (e) { e.message; }")
  assert_true(bj.to_string_strict().contains("setup-js-boom"))
  bj.release()
  assert_eq(badjs_stops.val, 1)
  assert_false(sess.is_cap_materialized("badJs"))
  let retained_revoked = sess
    .runtime()
    .eval("try { __keptBadOp(); 'NOERR'; } catch (e) { e.message; }")
  assert_true(retained_revoked.to_string_strict().contains("revoked"))
  retained_revoked.release()

  let wrong_ns_stops : Ref[Int32] = Ref(0)
  sess.install_lazy_cap("expectedNs", fn() {
    let svc = CapService::system("actualNs", ["x"], fn(_op, _args, _ctx) {
      Ok(Int(0))
    })
    (svc, Some(fn() { wrong_ns_stops.val += 1 }))
  })
  let wns = sess
    .runtime()
    .eval("try { __host.expectedNs; 'NOERR'; } catch (e) { e.message; }")
  assert_true(wns.to_string_strict().contains("actualNs"))
  wns.release()
  assert_eq(wrong_ns_stops.val, 1)
  assert_false(sess.is_cap_materialized("expectedNs"))

  // Reload to gen 3: stops materialized `gpu` and `flaky` (1x), NOT untouched `audio`!
  let v3 = sess.reload()
  v3.release()
  assert_eq(gpu_stops.val, 1)
  assert_eq(flaky_stops.val, 2)
  assert_eq(audio_stops.val, 0)
  assert_false(sess.is_cap_materialized("gpu"))
  assert_false(sess.is_cap_materialized("flaky"))
  assert_false(sess.is_cap_materialized("audio"))

  // Aborted candidate reload that touches `audio` then throws: cleans up candidate `audio` stop while keeping live gen 3 intact
  let mut reload_aborted = false
  ignore(
    sess.reload(
      payload=Source(
        code="globalThis.__tmp = __host.audio.noop(); throw new Error('candidate-fail');",
        source_url="fail.js",
        typescript=false,
      ),
    ),
  ) catch {
    @HermesRuntime.HermesError::JsException(_) => reload_aborted = true
    _ => ()
  }
  assert_true(reload_aborted)
  assert_eq(audio_factories.val, 1)
  assert_eq(audio_stops.val, 1)
  assert_false(sess.is_cap_materialized("audio"))
  assert_eq(gpu_stops.val, 1)

  // Close with all lazy caps unmaterialized on gen 3 -> zero extra stop calls!
  assert_eq(sess.runtime().live_value_count(), 0UL)
  sess.close()
  assert_eq(eager_stops.val, 3)
  assert_eq(gpu_stops.val, 1)
  assert_eq(audio_stops.val, 1)
}

///|
test "session install_lazy_global on_prepare_runtime reload re-arm conditional stop and StaticUnit" {
  let prep_runs : Ref[Int32] = Ref(0)
  let ctx_inits : Ref[Int32] = Ref(0)
  let ctx_stops : Ref[Int32] = Ref(0)
  let gpu_inits : Ref[Int32] = Ref(0)
  let gpu_stops : Ref[Int32] = Ref(0)
  let subtle_inits : Ref[Int32] = Ref(0)
  let subtle_stops : Ref[Int32] = Ref(0)

  let sess = Session::new()
  sess.on_prepare_runtime(rt => {
    prep_runs.val += 1
    let g = rt.global()
    let nav = rt.new_object()
    nav.set("userAgent", "mbt-runtime/gen-" + prep_runs.val.to_string())
    g.set("navigator", nav)
    nav.release()
    g.release()
  })
  assert_eq(prep_runs.val, 1)

  sess.install_lazy_global(
    "AudioContext",
    rt => {
      ctx_inits.val += 1
      @HermesRuntime.Value::from_string(
        rt,
        "audio-ctx-" + ctx_inits.val.to_string(),
      )
    },
    stop=fn() { ctx_stops.val += 1 },
  )
  sess.install_lazy_global(
    "gpu",
    target_path="navigator",
    enumerable=true,
    rt => {
      gpu_inits.val += 1
      let obj = rt.new_object()
      obj.set("backend", "wgpu-" + gpu_inits.val.to_string())
      obj
    },
    stop=fn() { gpu_stops.val += 1 },
  )
  sess.install_lazy_global(
    "subtle",
    target_path="crypto",
    enumerable=true,
    rt => {
      subtle_inits.val += 1
      let obj = rt.new_object()
      obj.set("alg", "AES-GCM-" + subtle_inits.val.to_string())
      obj
    },
    stop=fn() { subtle_stops.val += 1 },
  )

  assert_eq(ctx_inits.val, 0)
  assert_eq(gpu_inits.val, 0)
  assert_eq(subtle_inits.val, 0)

  // Touch navigator.gpu & crypto.subtle; leave AudioContext untouched; ensure existing navigator/crypto props intact
  let boot_code =
    #|const hasUuid = typeof crypto.randomUUID === "function";
    #|const ua = navigator.userAgent;
    #|const g1 = navigator.gpu.backend;
    #|const g2 = navigator.gpu.backend;
    #|const s1 = crypto.subtle.alg;
    #|const hasAudioKey = ("AudioContext" in globalThis);
    #|`${hasUuid}|${ua}|${g1}|${g1 === g2}|${s1}|${hasAudioKey}`
  let boot_v = sess.boot_guest(
    Source(code=boot_code, source_url="globals.js", typescript=false),
  )
  assert_eq(
    boot_v.to_string_strict(),
    "true|mbt-runtime/gen-1|wgpu-1|true|AES-GCM-1|true",
  )
  boot_v.release()
  assert_eq(gpu_inits.val, 1)
  assert_eq(subtle_inits.val, 1)
  assert_eq(ctx_inits.val, 0)

  // Reload to gen 2: stop fires ONLY for gpu & subtle, on_prepare_runtime replays BEFORE guest runs,
  // and all lazy globals re-arm cleanly for gen 2!
  let v2 = sess.reload()
  assert_eq(
    v2.to_string_strict(),
    "true|mbt-runtime/gen-2|wgpu-2|true|AES-GCM-2|true",
  )
  v2.release()
  assert_eq(prep_runs.val, 2)
  assert_eq(gpu_stops.val, 1)
  assert_eq(subtle_stops.val, 1)
  assert_eq(ctx_stops.val, 0)
  assert_eq(gpu_inits.val, 2)
  assert_eq(subtle_inits.val, 2)
  assert_eq(ctx_inits.val, 0)

  // Now touch AudioContext on gen 2
  let ac_v = sess.runtime().eval("AudioContext")
  assert_eq(ac_v.to_string_strict(), "audio-ctx-1")
  ac_v.release()
  assert_eq(ctx_inits.val, 1)

  // Verify StaticUnit reload path also replays on_prepare_runtime & re-arms lazy globals/caps cleanly
  let sh_ptr = session_test_shunit_creator_ptr()
  if sh_ptr != 0UL {
    let sh_lazy_inits : Ref[Int32] = Ref(0)
    let sh_lazy_stops : Ref[Int32] = Ref(0)
    sess.install_lazy_cap("shLazy", fn() {
      sh_lazy_inits.val += 1
      let svc = CapService::system("shLazy", ["val"], fn(_op, _args, _ctx) {
        Ok(Int(55))
      })
      (svc, Some(fn() { sh_lazy_stops.val += 1 }))
    })
    let sv = sess.reload(payload=StaticUnit(creator_ptr=sh_ptr))
    sv.release()
    assert_eq(prep_runs.val, 3)
    assert_eq(gpu_stops.val, 2)
    assert_eq(subtle_stops.val, 2)
    assert_eq(ctx_stops.val, 1)
    assert_eq(sh_lazy_inits.val, 0)
    let nav_ua = sess
      .runtime()
      .eval("navigator.userAgent + ':' + __host.shLazy.val()")
    assert_eq(nav_ua.to_string_strict(), "mbt-runtime/gen-3:55")
    nav_ua.release()
    assert_eq(sh_lazy_inits.val, 1)
    assert_eq(sess.runtime().live_value_count(), 0UL)
    sess.close()
    assert_eq(sh_lazy_stops.val, 1)
  } else {
    assert_eq(sess.runtime().live_value_count(), 0UL)
    sess.close()
    assert_eq(gpu_stops.val, 2)
    assert_eq(subtle_stops.val, 2)
    assert_eq(ctx_stops.val, 1)
  }
}

///|
test "NapiAddon TypedArray full byte length, detached ArrayBuffer, and static external bytes" {
  @NapiAddon.register_plugin(ex => {
    ex.set_string("utf16Tag", "ok-中文")
    ex.set_int("ver", 15)
    ex.def_fn("byteLen", call => {
      let b = call.arg_bytes(0)
      call.ret_int(b.length())
    })
    ex.def_fn("byteSum", call => {
      let b = call.arg_bytes(0)
      let mut s = 0
      for i = 0; i < b.length(); i = i + 1 {
        s += b[i].to_int()
      }
      call.ret_int(s)
    })
    ex.def_fn("staticExtU8", call => {
      let env = call.env()
      call.ret(env.external_uint8array(b"static"))
    })
  })

  let sess = Session::new()
  sess.register_napi_module(
    "MbtAddonBytesTest",
    session_test_napi_addon_register_ptr(),
  )
  let out = sess
    .runtime()
    .eval(
      (
        #|(() => {
        #|  const m = requireNativeModule("MbtAddonBytesTest");
        #|  const u32 = new Uint32Array([0x04030201, 0x08070605, 0x0c0b0a09]);
        #|  const blen = m.byteLen(u32);
        #|  const bsum = m.byteSum(u32);
        #|  const ext = m.staticExtU8();
        #|  ext[0] = 99;
        #|  let detachedRejected = true;
        #|  if (typeof ArrayBuffer.prototype.transfer === "function") {
        #|    detachedRejected = false;
        #|    const ab = new ArrayBuffer(16);
        #|    const ta = new Uint32Array(ab);
        #|    ab.transfer();
        #|    try {
        #|      m.byteLen(ta);
        #|    } catch {
        #|      detachedRejected = true;
        #|    }
        #|    let detachedAbRejected = false;
        #|    try {
        #|      m.byteLen(ab);
        #|    } catch {
        #|      detachedAbRejected = true;
        #|    }
        #|    detachedRejected = detachedRejected && detachedAbRejected;
        #|  }
        #|  return `${m.utf16Tag}|${m.ver}|len=${blen}|sum=${bsum}|mut=${ext[0]}|det=${detachedRejected}`;
        #|})()
      ),
    )
  // 1+2+...+12 = 78
  assert_eq(
    out.to_string_strict(),
    "ok-中文|15|len=12|sum=78|mut=99|det=true",
  )
  out.release()
  sess.close()
}

///|
test "NapiAddon TLS status reads across to_*, get, get_index, arg_*, bytes_raw_view, and alloc" {
  @NapiAddon.register_plugin(ex => {
    ex.def_fn("roundtrip", call => {
      let env = call.env()
      let b = call.arg_bool(0)
      let i = call.arg_int(1)
      let u = call.arg_uint(2)
      let i64 = call.arg_int64(3)
      let d = call.arg_double(4)
      let s = call.arg_string(5)
      let obj = call.arg(6)
      let arr = call.arg(7)
      let dt = call.arg(8).to_date(env)
      let (bi, bi_ll) = call.arg(9).to_bigint_int64(env)
      let (bu, bu_ll) = call.arg(10).to_bigint_uint64(env)
      let buf = call.arg(11)
      let is_bv = buf.is_bytes_view(env)
      let (_raw_p, raw_len) = buf.bytes_raw_view(env)
      let obj_x = obj.get(env, "x").to_int(env)
      let names = obj.property_names(env)
      let elem1 = arr.get_index(env, 1).to_string(env)
      let (alloc_u8, alloc_ptr) = env.alloc_uint8array(4)
      ignore(alloc_u8)
      let (alloc_ab, ab_ptr) = env.alloc_arraybuffer(8)
      ignore(alloc_ab)
      let res = "\{b}|\{i}|\{u}|\{i64}|\{d.to_int()}|\{s}|x=\{obj_x}|names=\{names.length()}|e1=\{elem1}|dt=\{dt.to_int64()}|bi=\{bi}:\{bi_ll}|bu=\{bu}:\{bu_ll}|bv=\{is_bv}:\{raw_len}|alloc=\{alloc_ptr != 0UL && ab_ptr != 0UL}"
      call.ret_string(res)
    })
    ex.def_fn("expectInt", call => call.ret_int(call.arg_int(0)))
    ex.def_fn("expectDouble", call => call.ret_double(call.arg_double(0)))
    ex.def_fn("expectString", call => call.ret_string(call.arg_string(0)))
    ex.def_fn("expectBool", call => call.ret_bool(call.arg_bool(0)))
    ex.def_fn("expectBytes", call => call.ret_bytes(call.arg_bytes(0)))
    ex.def_fn("expectDate", call => {
      let env = call.env()
      call.ret_double(call.arg(0).to_date(env))
    })
    ex.def_fn("expectBigInt", call => {
      let env = call.env()
      let (v, _ll) = call.arg(0).to_bigint_int64(env)
      call.ret_int64(v)
    })
    ex.def_fn("callFn", call => {
      let env = call.env()
      let f = call.arg(0)
      let a = call.arg(1)
      call.ret(f.call(env, args=[a]))
    })
  })

  let sess = Session::new()
  sess.register_napi_module(
    "MbtAddonTlsStatusTest",
    session_test_napi_addon_register_ptr(),
  )
  let out = sess
    .runtime()
    .eval(
      (
        #|(() => {
        #|  const m = requireNativeModule("MbtAddonTlsStatusTest");
        #|  const ok = m.roundtrip(
        #|    true,
        #|    -42,
        #|    77,
        #|    900719925474099,
        #|    12.5,
        #|    "hi",
        #|    { x: 9, y: 10 },
        #|    ["a", "beta"],
        #|    new Date(1700000000000),
        #|    -123456789n,
        #|    987654321n,
        #|    new Uint8Array([1, 2, 3, 4, 5])
        #|  );
        #|  const errs = [];
        #|  for (const [label, fn] of [
        #|    ["int", () => m.expectInt("nope")],
        #|    ["dbl", () => m.expectDouble("nope")],
        #|    ["str", () => m.expectString(123)],
        #|    ["bool", () => m.expectBool(1)],
        #|    ["bytes", () => m.expectBytes({})],
        #|    ["date", () => m.expectDate(123)],
        #|    ["bigint", () => m.expectBigInt(123)],
        #|    ["call", () => m.callFn(() => { throw new Error("boom"); }, 1)],
        #|  ]) {
        #|    try { fn(); errs.push(label + ":OK"); } catch { errs.push(label + ":ERR"); }
        #|  }
        #|  const callOk = m.callFn((x) => x * 3, 14);
        #|  return ok + "||" + errs.join(",") + "||" + callOk;
        #|})()
      ),
    )
  assert_eq(
    out.to_string_strict(),
    "true|-42|77|900719925474099|12|hi|x=9|names=2|e1=beta|dt=1700000000000|bi=-123456789:true|bu=987654321:true|bv=true:5|alloc=true||int:ERR,dbl:ERR,str:ERR,bool:ERR,bytes:ERR,date:ERR,bigint:ERR,call:ERR||42",
  )
  out.release()
  sess.close()
}

///|
test "Session::install_integers deduplicates by namespace across reloads and tick drains safely" {
  let sess = Session::new()
  let stop_v1 : Ref[Int32] = Ref(0)
  let stop_v2 : Ref[Int32] = Ref(0)

  sess.install_integers("mathLane", ["op"], stop=fn() { stop_v1.val += 1 }, fn(
    _slot,
    _ord,
    a0,
    a1,
    _a2,
    _a3,
  ) {
    a0 + a1
  })
  sess.install_integers("mathLane", ["op"], stop=fn() { stop_v2.val += 1 }, fn(
    _slot,
    _ord,
    a0,
    a1,
    _a2,
    _a3,
  ) {
    a0 * a1
  })
  assert_eq(sess.int_specs.length(), 1)

  let v1 = sess.boot_guest(
    Source(
      code="mathLane.op(6, 7)",
      source_url="int_dedup.js",
      typescript=false,
    ),
  )
  assert_eq(v1.to_int(), 42)
  v1.release()

  // First reload tears down gen-1 stop hooks (both v1 and v2 were mounted on gen-1)
  // and replays only the deduplicated v2 spec on gen-2!
  let v2 = sess.reload()
  assert_eq(v2.to_int(), 42)
  v2.release()
  assert_eq(stop_v1.val, 1)
  assert_eq(stop_v2.val, 1)
  assert_eq(sess.int_specs.length(), 1)

  // Second reload proves v1 was NOT duplicated onto gen-2!
  let v3 = sess.reload()
  assert_eq(v3.to_int(), 42)
  v3.release()
  assert_eq(stop_v1.val, 1)
  assert_eq(stop_v2.val, 2)

  // Verify Session::tick drains FIFO queued tasks safely including re-entrant enqueue_task
  let log : Array[Int32] = []
  sess.enqueue_task(fn() {
    log.push(1)
    sess.enqueue_task(fn() { log.push(3) })
  })
  sess.enqueue_task(fn() { log.push(2) })
  let ran = sess.tick()
  assert_true(ran >= 3)
  assert_eq(log, [1, 2, 3])
  assert_false(sess.has_pending_work())

  sess.close()
  assert_eq(stop_v1.val, 1)
  assert_eq(stop_v2.val, 3)
}

///|
test "CapService dispatch_ord receives exact ordinals and reuses empty args on 0-arg calls" {
  let sess = Session::new()
  let seen : Array[(Int32, Int32)] = []
  sess.install_cap(
    CapService::system(
      "fastord",
      ["ping", "echo"],
      dispatch_ord=Some(fn(ord, args, _ctx) {
        seen.push((ord, args.length()))
        if ord == 0 {
          Ok(Str("pong"))
        } else {
          Ok(Str("echo:" + args.length().to_string()))
        }
      }),
      fn(_op, _args, _ctx) { Err("string dispatch should not be called") },
    ),
  )
  let out = sess
    .boot_guest(
      Source(
        code="__host.fastord.ping() + '|' + __host.fastord.echo('hi')",
        source_url="fastord.js",
        typescript=false,
      ),
    )
    .to_string_strict()
  assert_eq(out, "pong|echo:1")
  assert_eq(seen, [(0, 0), (1, 1)])
  sess.close()
}

///|
test "Session::register_napi_addon runs verify before dlopen and blocks mismatch" {
  let sess = Session::new()
  let checked_paths : Array[String] = []
  sess.register_napi_addon(
    "blockedAddon",
    "/nonexistent/libblocked.dylib",
    verify=Some(fn(path) {
      checked_paths.push(path)
      Err("digest mismatch")
    }),
  )
  let msg = sess
    .boot_guest(
      Source(
        code="try { requireNativeModule('blockedAddon'); 'LOADED'; } catch (e) { String(e.message || e); }",
        source_url="napi_verify.js",
        typescript=false,
      ),
    )
    .to_string_strict()
  assert_true(msg.contains("digest mismatch"))
  assert_eq(checked_paths, ["/nonexistent/libblocked.dylib"])
  sess.close()
}

///|
test "HostSession static N-API symbol registry resolves known symbols and rejects unknown" {
  register_static_napi_symbol(
    "napi_register_test_static",
    session_test_static_napi_init_ptr(),
  )
  let sess = Session::new()
  sess.register_static_napi_module("StaticDemo", "napi_register_test_static")
  let ok_res = sess
    .boot_guest(
      Source(
        code="typeof requireNativeModule('StaticDemo').workerCompute",
        source_url="static_sym.js",
        typescript=false,
      ),
    )
    .to_string_strict()
  assert_eq(ok_res, "function")
  let missing_err = try {
    sess.register_static_napi_module("BadStatic", "napi_register_missing")
    false
  } catch {
    _ => true
  }
  assert_true(missing_err)
  let eager_verify_blocked = try {
    ignore(
      sess.load_napi_addon(
        "/nonexistent/libeager.dylib",
        verify=fn(_p) { Err("eager signature mismatch") },
      ),
    )
    false
  } catch {
    _ => true
  }
  assert_true(eager_verify_blocked)
  sess.close()
}
