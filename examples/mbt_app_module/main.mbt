///|
fn main {
  let addon_path = "_cache/mbt_app_module/mbt_native_plugin.node"

  // 1. Precompile TypeScript guest into `.hbc` and pack a `HOLTHBC1` single-file trailer
  let compiler = @HermesRuntime.Runtime::new() catch { e => abort("\{e}") }
  let ts_guest =
    #|interface MbtPlugin {
    #|  runtime: string;
    #|  greetNative(who: string): string;
    #|  hashBytes(buf: Uint8Array): number;
    #|  asyncCompute(n: number): Promise<number>;
    #|}
    #|const nativeMod = requireNativeModule("MbtNative") as MbtPlugin;
    #|const msg = nativeMod.greetNative("Holt Runner");
    #|const digest = nativeMod.hashBytes(new Uint8Array([1, 2, 3, 4]));
    #|let typeErr = "";
    #|try {
    #|  (nativeMod.greetNative as any)(999);
    #|} catch (e: any) {
    #|  typeErr = String(e.message);
    #|}
    #|nativeMod.asyncCompute(9).then((v: number) => {
    #|  globalThis.summary = `${nativeMod.runtime}|${msg}|hash=${digest}|async=${v}|err=${typeErr}`;
    #|});
  let hbc = compiler.compile_bytecode(ts_guest, source_url="guest.ts", typescript=true) catch {
    e => abort("\{e}")
  }
  let hbc_bytes = hbc.to_bytes()
  compiler.close()

  let base_stub = "_cache/mbt_app_module/runner_stub.bin"
  let packed_runner = "_cache/mbt_app_module/holt_packed_runner.bin"
  let stub_bc = @HermesRuntime.Bytecode::from_bytes(b"RUNNER_EXECUTABLE_STUB")
  stub_bc.save_to_file(base_stub) catch { e => abort("\{e}") }
  let trailer = @HermesRuntime.TrailerBundle::pack_file(
    base_path=base_stub,
    output_path=packed_runner,
    manifest=b"{\"appId\":\"com.holt.mbtplugin\",\"addons\":{\"MbtNative\":\"mbt_native_plugin.node\"}}",
    hbc=hbc_bytes,
  ) catch {
    e => abort("\{e}")
  }

  // 2. Host Runner boots from zero-copy `Trailer` mmap + dynamically loads MoonBit `.node` addon!
  let sess = @HostSession.Session::new() catch { e => abort("\{e}") }
  sess.register_napi_addon("MbtNative", addon_path) catch { e => abort("\{e}") }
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

  ignore(sess.boot_guest(Trailer(trailer, source_url="guest.hbc")) catch { e => abort("\{e}") })
  println("[MoonBit .node Addon + HOLTHBC1 Trailer] \{flushed_summary.val}")
  sess.close()
}
