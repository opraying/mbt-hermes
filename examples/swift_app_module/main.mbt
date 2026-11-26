///|
fn main {
  run_swift_demo() catch {
    err => abort("swift_app_module failed: \{err}")
  }
}

///|
fn run_swift_demo() -> Unit raise @HermesRuntime.HermesError {
  let sess = @HostSession.Session::new()
  let rt = sess.runtime()

  // Dynamically load the compiled Swift Node-API Application Module (`swift_clipboard.node`)
  let clip = sess.load_napi_addon(
    "_cache/swift_app_module/swift_clipboard.node",
    mount_as="SwiftClipboard",
  )
  ignore(clip)

  let ts_guest =
    #|interface ClipboardSnapshot {
    #|  text: string;
    #|  changeCount: number;
    #|  engine: string;
    #|  utf8: Uint8Array;
    #|}
    #|interface ClipboardModule {
    #|  getString(): string;
    #|  setString(s: string): number;
    #|  snapshot(): ClipboardSnapshot;
    #|}
    #|const clipMod = (globalThis as any).SwiftClipboard as ClipboardModule;
    #|const before: string = clipMod.getString();
    #|const rev: number = clipMod.setString("Hello from Swift N-API 🚀");
    #|const snap: ClipboardSnapshot = clipMod.snapshot();
    #|let typeErr: string = "";
    #|try {
    #|  (clipMod.setString as any)(12345);
    #|} catch (e) {
    #|  typeErr = (e as Error).message;
    #|}
    #|`${before} -> ${snap.text} (rev=${rev}, bytes=${snap.utf8.byteLength}, isU8=${snap.utf8 instanceof Uint8Array}, engine=${snap.engine}, err=${typeErr})`

  let summary = rt
    .eval(ts_guest, source_url="guest.ts", typescript=true)
    .to_string_strict()
  println("[Swift N-API Application Module] \{summary}")
  sess.close()
}
