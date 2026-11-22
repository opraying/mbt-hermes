// Node-API (N-API v10) Application Module & Native Addon Subsystem,
// plus Holt lifecycle hooks (`set_close_hook`, deferred reentrant `close`,
// and `OwnedBuffers` foreign buffer leases).
//
// Replaces bespoke `PhValue` / `HOLT_METHOD` bridge protocols completely:
// Swift (`@_cdecl` + C interop), C/C++/ObjC, Rust (`napi-rs`), and Android
// JNI/KSP modules all target standard `node_api.h` (`napi_env`, `napi_value`).

///|
let oneshot_hooks : Array[(() -> Unit)?] = []

///|
let free_oneshot_ids : Array[Int] = []

///|
fn alloc_oneshot(f : () -> Unit) -> Int {
  match free_oneshot_ids.pop() {
    Some(id) => {
      oneshot_hooks[id] = Some(f)
      id
    }
    None => {
      let id = oneshot_hooks.length()
      oneshot_hooks.push(Some(f))
      id
    }
  }
}

///|
fn run_and_free_oneshot(id : Int) -> Unit {
  if id >= 0 && id < oneshot_hooks.length() {
    match oneshot_hooks[id] {
      Some(f) => {
        oneshot_hooks[id] = None
        free_oneshot_ids.push(id)
        f()
      }
      None => ()
    }
  }
}

///|
fn free_oneshot_only(id : Int) -> Unit {
  if id >= 0 && id < oneshot_hooks.length() {
    if oneshot_hooks[id] is Some(_) {
      oneshot_hooks[id] = None
      free_oneshot_ids.push(id)
    }
  }
}

///|
/// Register a lifecycle teardown hook invoked synchronously right before the
/// Hermes VM is destroyed (including when a reentrant `rt.close()` inside a
/// host callback finishes unwinding).
pub fn Runtime::set_close_hook(
  self : Runtime,
  hook : () -> Unit,
) -> Unit raise HermesError {
  let id = alloc_oneshot(hook)
  let rc = mbt_hermes_set_close_hook(
    self.box,
    id,
    fn(i) { run_and_free_oneshot(i) },
    fn(i) { free_oneshot_only(i) },
  )
  check_status(self.box, rc)
  keep_alive_rt(self.box)
}

///|
/// Wrap an external native C/OS buffer (`data_ptr`, `byte_len`) zero-copy as a
/// JavaScript `ArrayBuffer` (`holt` `OwnedBuffers::value_of_owned`).
/// `on_release` runs under the Scoped MoonBit GIL when Hermes GC or `rt.close()`
/// finalizes the `ArrayBuffer`.
pub fn Value::from_foreign_ptr(
  rt : Runtime,
  data_ptr : UInt64,
  byte_len : Int,
  on_release : () -> Unit,
) -> Value raise HermesError {
  let id = alloc_oneshot(on_release)
  let st : FixedArray[Int] = [0]
  let vbox = mbt_hermes_val_foreign_bytes(
    rt.box,
    data_ptr,
    byte_len,
    id,
    fn(i) { run_and_free_oneshot(i) },
    st,
  )
  check_status(rt.box, st[0])
  keep_alive_rt(rt.box)
  { rt: rt.box, box: vbox }
}

///|
/// Initialize an in-process Node-API module (`napi_value (*init)(napi_env, napi_value)`)
/// linked statically from Swift, Rust (`napi-rs`), C, C++, or Objective-C, returning
/// its `exports` object directly.
///
/// Works on **all** platforms including App Store `iOS`, `visionOS`, and `watchOS`
/// where dynamic `dlopen` of third-party `.node` binaries is prohibited.
pub fn Runtime::load_napi_module_ptr(
  self : Runtime,
  init_fn_addr : UInt64,
) -> Value raise HermesError {
  let st : FixedArray[Int] = [0]
  let vbox = mbt_hermes_load_napi_module_ptr(self.box, init_fn_addr, st)
  check_status(self.box, st[0])
  keep_alive_rt(self.box)
  { rt: self.box, box: vbox }
}

///|
/// Register a named static Node-API Application Module (`name` -> `init_fn_addr`)
/// for lazy lookup via `requireNativeModule(name)`. The initialized `exports`
/// object is cached per `Runtime` and released cleanly at `rt.close()`.
pub fn Runtime::register_napi_module(
  self : Runtime,
  name : String,
  init_fn_addr : UInt64,
) -> Unit raise HermesError {
  let rc = mbt_hermes_register_napi_module_ptr(self.box, name, init_fn_addr)
  check_status(self.box, rc)
  keep_alive_rt(self.box)
}

///|
/// Install `globalThis.<fn_name>(moduleName)` (default `"requireNativeModule"`,
/// matching `holt`'s guest module loader) backed by this runtime's N-API module registry.
pub fn Runtime::install_napi_require(
  self : Runtime,
  fn_name? : String = "requireNativeModule",
) -> Unit raise HermesError {
  let rc = mbt_hermes_install_napi_require(self.box, fn_name)
  check_status(self.box, rc)
  keep_alive_rt(self.box)
}

///|
/// Dynamically load a compiled Node-API shared addon (`.node` / `.dylib` / `.so`)
/// from disk via `hermes_napi_load_module` (`dlopen` -> `napi_register_module_v1`
/// or `napi_module_register` fallback) and return its `exports` object.
///
/// Ideal for desktop/Android plugins, `napi-rs` binaries, and zero-rebuild hot reload
/// during `holt` / `verx dev`.
pub fn Runtime::load_napi_addon(
  self : Runtime,
  path : String,
) -> Value raise HermesError {
  let st : FixedArray[Int] = [0]
  let vbox = mbt_hermes_dlopen_napi_addon(self.box, @utf8.encode(path), st)
  check_status(self.box, st[0])
  keep_alive_rt(self.box)
  { rt: self.box, box: vbox }
}
