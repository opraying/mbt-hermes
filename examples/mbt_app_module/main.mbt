///|
fn main {
  let addon_path = "_cache/mbt_app_module/mbt_native_plugin.node"

  // 1. Precompile TypeScript guest into `.hbc` and pack a 16KB-aligned `MBTHBC01` single-file trailer
  let compiler = @HermesRuntime.Runtime::new() catch { e => abort("\{e}") }
  let ts_guest =
    #|interface MbtPlugin {
    #|  runtime: string;
    #|  cleanupCount(): number;
    #|  greetNative(who: string): string;
    #|  hashBytes(buf: Uint8Array): number;
    #|  hashArgsView(buf: Uint8Array, extra: number): number;
    #|  fillAndPin(dst: Uint8Array): Uint8Array;
    #|  createCounter(init: number): object;
    #|  bumpCounter(c: object, delta: number): number;
    #|  asyncCompute(n: number): Promise<number>;
    #|  emitStream(cb: (msg: string) => void): boolean;
    #|}
    #|const nativeMod = requireNativeModule("MbtNative") as MbtPlugin;
    #|const msg = nativeMod.greetNative("Zero-Compiler Runner");
    #|const digest = nativeMod.hashBytes(new Uint8Array([1, 2, 3, 4]));
    #|const argsSum = nativeMod.hashArgsView(new Uint8Array([10, 20, 30]), 99);
    #|if (argsSum !== 62) {
    #|  throw new Error("unexpected hashArgsView result: " + argsSum);
    #|}
    #|const dst = new Uint8Array(4);
    #|const pinned = nativeMod.fillAndPin(dst);
    #|const ctr = nativeMod.createCounter(10);
    #|const bumped = nativeMod.bumpCounter(ctr, 32);
    #|let spoofRejected = false;
    #|try {
    #|  nativeMod.bumpCounter({}, 1);
    #|} catch {
    #|  spoofRejected = true;
    #|}
    #|const events: string[] = [];
    #|nativeMod.emitStream((s: string) => events.push(s));
    #|const cleanups = nativeMod.cleanupCount();
    #|let typeErr = "";
    #|try {
    #|  (nativeMod.greetNative as any)(999);
    #|} catch (e: any) {
    #|  typeErr = String(e.message);
    #|}
    #|globalThis.summary = "";
    #|nativeMod.asyncCompute(9).then((v: number) => {
    #|  globalThis.summary = `${nativeMod.runtime}|${msg}|hash=${digest}|zc=${dst[0]},${pinned[0]}|ctr=${bumped}:${spoofRejected}|ev=${events.join(",")}|async=${v}|cleanups=${cleanups}|err=${typeErr}`;
    #|});
  let hbc = compiler.compile_bytecode(
    ts_guest,
    source_url="guest.ts",
    typescript=true,
  ) catch {
    e => abort("\{e}")
  }
  let hbc_bytes = hbc.to_bytes()
  compiler.close()

  let base_stub = "_cache/mbt_app_module/runner_stub.bin"
  let packed_runner = "_cache/mbt_app_module/packed_runner.bin"
  let stub_bc = @HermesRuntime.Bytecode::from_bytes(b"RUNNER_EXECUTABLE_STUB")
  stub_bc.save_to_file(base_stub) catch {
    e => abort("\{e}")
  }
  let trailer = @HermesRuntime.TrailerBundle::pack_file(
    base_path=base_stub,
    output_path=packed_runner,
    manifest=b"{\"appId\":\"com.example.mbtplugin\",\"addons\":{\"MbtNative\":\"mbt_native_plugin.node\"}}",
    hbc=hbc_bytes,
  ) catch {
    e => abort("\{e}")
  }

  // 2. Host Runner boots from zero-copy `Trailer` mmap + dynamically loads MoonBit `.node` addon!
  let sess = @HostSession.Session::new() catch { e => abort("\{e}") }
  sess.register_napi_addon("MbtNative", addon_path) catch {
    e => abort("\{e}")
  }
  let flushed_summary : Ref[String] = Ref("")
  sess.set_flush_hook(fn() {
    flushed_summary.val = sess
      .runtime()
      .global()
      .get("summary")
      .to_string_strict() catch {
        _ => ""
      }
  })

  ignore(
    sess.boot_guest(Trailer(trailer, source_url="guest.hbc")) catch {
      e => abort("\{e}")
    },
  )
  let mut spins = 0
  while flushed_summary.val == "" && spins < 200000 {
    ignore(sess.tick() catch { e => abort("\{e}") })
    spins += 1
  }
  if !flushed_summary.val.contains(
      "zc=222,202|ctr=42:true|ev=tick-1,tick-2|async=82|cleanups=0",
    ) {
    abort("unexpected initial summary: \{flushed_summary.val}")
  }
  // Hot-reload Session in-place: candidate generation 2 boots transactionally BEFORE generation 1 closes,
  // and as soon as `reload()` commits, generation 1's `Exports::on_cleanup` (`napi_add_env_cleanup_hook`) has run (`cleanupCount() == 1`)!
  flushed_summary.val = ""
  ignore(sess.reload() catch { e => abort("reload failed: \{e}") })
  spins = 0
  while flushed_summary.val == "" && spins < 200000 {
    ignore(sess.tick() catch { e => abort("\{e}") })
    spins += 1
  }
  let post_reload_cleanups = sess
    .runtime()
    .eval("requireNativeModule('MbtNative').cleanupCount()") catch {
      e => abort("\{e}")
    }
  let n_cleanups = post_reload_cleanups.to_int() catch { e => abort("\{e}") }
  if n_cleanups != 1 {
    abort(
      "expected cleanupCount()==1 after Session::reload() committed, got: \{n_cleanups}",
    )
  }
  println(
    "[MoonBit .node Addon + MBTHBC01 Trailer + Reload (cleanups=\{n_cleanups})] \{flushed_summary.val}",
  )
  sess.close()
}
