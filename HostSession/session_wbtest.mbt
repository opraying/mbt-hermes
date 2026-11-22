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
  let base_bin = "/tmp/mbt_hermes_fake_runner.bin"
  let packed_exe = "/tmp/mbt_hermes_packed_app.bin"
  let dummy_bc = @HermesRuntime.Bytecode::from_bytes(b"\x7FELF_FAKE_RUNNER_HEADER_BYTES_PADDING")
  dummy_bc.save_to_file(base_bin)
  let manifest_json = b"{\"appId\":\"com.holt.demo\",\"title\":\"Zero-Compiler Shell\"}"
  let packed_trailer = @HermesRuntime.TrailerBundle::pack_file(
    base_path=base_bin,
    output_path=packed_exe,
    manifest=manifest_json,
    hbc=hbc_bytes,
  )
  // Verify 4096-byte page alignment on hbc_offset!
  assert_eq(packed_trailer.hbc_offset % 4096L, 0L)

  // Inspect trailer from disk without reading whole executable
  let inspected = match @HermesRuntime.TrailerBundle::inspect_file(packed_exe) {
    Some(t) => t
    None => abort("expected valid HOLTHBC1 trailer")
  }
  assert_eq(inspected.read_manifest(), manifest_json)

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

  sess.close()
}
