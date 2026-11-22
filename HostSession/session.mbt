///|
/// Strict guest argument value admitted across a typed host capability boundary
/// without invoking guest `toString` / `valueOf` coercion.
#derive(Eq, Debug)
pub(all) enum HostArg {
  Undef
  Null
  Bool(Bool)
  Number(Double)
  Str(String)
  Bytes(Bytes)
}

///|
pub extend HostArg with Eq::{equal, not_equal}

///|
pub extend HostArg with @debug.Debug::{to_repr}

///|
pub impl Show for HostArg with output(self, logger) {
  match self {
    Undef => logger.write_string("Undef")
    Null => logger.write_string("Null")
    Bool(b) => logger.write_string("Bool(\{b})")
    Number(n) => logger.write_string("Number(\{n})")
    Str(s) => logger.write_string("Str(\{s})")
    Bytes(b) => logger.write_string("Bytes(len=\{b.length()})")
  }
}

///|
pub extend HostArg with Show::{output, to_string}

///|
/// Structured return payload from a typed MoonBit host capability (`holt` `HostRet`).
pub(all) enum HostRet {
  Void
  Undef
  Null
  Bool(Bool)
  Number(Double)
  Int(Int)
  Str(String)
  Bytes(Bytes)
  ExternalBytes(Bytes)
  Numbers(FixedArray[Double])
}

///|
/// Classification of a host capability service (`System` vs `Shell`).
#derive(Eq, Debug)
pub(all) enum CapKind {
  System
  Shell
}

///|
pub extend CapKind with Eq::{equal, not_equal}

///|
pub extend CapKind with @debug.Debug::{to_repr}

///|
/// One capability namespace row mounted onto `globalThis.<root>.<ns>` (default `__holt.<ns>`).
///
/// `outputs[op]` optionally marks argument `outputs[op]` as a writable JS output
/// buffer (`Uint8Array`/`ArrayBuffer`/`DataView`) that is **not** copied into `Bytes`
/// on entry (`args[out_idx]` arrives as `Undef`), allowing the handler to inspect
/// `ctx.arg_byte_length(out_idx)` and write in-place via `ctx.write_output_bytes(out_idx, data)`.
pub(all) struct CapService {
  ns : String
  ops : Array[String]
  kind : CapKind
  outputs : Array[Int]
  dispatch : (String, Array[HostArg], @HermesRuntime.CallContext) -> Result[HostRet, String]
}

///|
pub fn CapService::system(
  ns : String,
  ops : Array[String],
  outputs? : Array[Int] = [],
  dispatch : (String, Array[HostArg], @HermesRuntime.CallContext) -> Result[HostRet, String],
) -> CapService {
  { ns, ops, kind: System, outputs, dispatch }
}

///|
pub fn CapService::shell(
  ns : String,
  ops : Array[String],
  outputs? : Array[Int] = [],
  dispatch : (String, Array[HostArg], @HermesRuntime.CallContext) -> Result[HostRet, String],
) -> CapService {
  { ns, ops, kind: Shell, outputs, dispatch }
}

///|
#derive(Eq)
priv enum RowState {
  Setup
  Live
  Revoked
}

///|
priv struct RowCell {
  ns : String
  ops : Array[String]
  outputs : Array[Int]
  mut state : RowState
  mut dispatch : (String, Array[HostArg], @HermesRuntime.CallContext) -> Result[HostRet, String]
}

///|
/// Guest bundle execution payload unifying Tier 1 zero-compiler `.hbc` runners
/// (file `mmap`, APK STORED FD `mmap`, PE/ELF `HOLTHBC1` self-trailer) and
/// Tier 2 Static Hermes AOT (`shermes -emit-c` `SHUnitCreator`) on iOS/visionOS/watchOS.
pub(all) enum GuestPayload {
  Bytecode(@HermesRuntime.Bytecode, source_url~ : String)
  BytecodeView(BytesView, source_url~ : String)
  FileMmap(path~ : String, source_url~ : String)
  FileSliceMmap(path~ : String, offset~ : Int64, size~ : Int64, source_url~ : String)
  FdSliceMmap(fd~ : Int, offset~ : Int64, size~ : Int64, close_fd~ : Bool, source_url~ : String)
  ForeignPtr(data_ptr~ : UInt64, byte_len~ : Int, on_release~ : () -> Unit, source_url~ : String)
  Trailer(@HermesRuntime.TrailerBundle, source_url~ : String)
  StaticUnit(creator_ptr~ : UInt64)
  Source(code~ : String, source_url~ : String, typescript~ : Bool)
  Utf8Source(BytesView, source_url~ : String, typescript~ : Bool)
}

///|
priv enum NapiSlot {
  StaticInit(UInt64)
  DynamicAddon(String)
  Loaded(@HermesRuntime.Value)
}

///|
/// Multi-host session coordinating:
/// 1. Typed MoonBit host capabilities (`install_cap` with transactional `setup_js` + revocation + teardown hooks)
/// 2. Zero-allocation scalar integer lanes (`install_integers` + `call_int2`)
/// 3. Unified Tier 1 dynamic `.node` (`register_napi_addon`) & Tier 2 static (`register_napi_module`) N-API pipeline
/// 4. Deterministic turn orchestration (`enqueue_task` -> `drain_microtasks` -> `flush_hook` `MountBatch`)
/// 5. Dual-track `GuestPayload` boot (`Bytecode` / `BytecodeView` / `FileSliceMmap` / `FdSliceMmap` / `Trailer` / `StaticUnit` / `Utf8Source`)
/// 6. Retryable teardown (`set_before_close` + `try_close`) and typed `GuestCalls` (`stage_frame` / `frame` / `call_json`)
pub struct Session {
  priv rt : @HermesRuntime.Runtime
  priv root_name : String
  priv rows : Map[String, RowCell]
  priv napi_slots : Map[String, NapiSlot]
  priv queued_tasks : Array[() -> Unit]
  priv stop_hooks : Array[() -> Unit]
  priv mut before_close : () -> Result[Unit, String]
  priv mut flush_hook : () -> Unit
  priv mut wakeup_hook : () -> Unit
  priv mut napi_require_installed : Bool
  priv mut closed : Bool
}

///|
pub fn Session::new(
  config? : @HermesRuntime.Config = @HermesRuntime.Config::default(),
  root_name? : String = "__holt",
) -> Session raise @HermesRuntime.HermesError {
  let rt = @HermesRuntime.Runtime::new(config~)
  let sess : Session = {
    rt,
    root_name,
    rows: {},
    napi_slots: {},
    queued_tasks: [],
    stop_hooks: [],
    before_close: fn() { Ok(()) },
    flush_hook: fn() { () },
    wakeup_hook: fn() { () },
    napi_require_installed: false,
    closed: false,
  }
  rt.set_close_hook(fn() {
    sess.closed = true
    while sess.stop_hooks.pop() is Some(stop) {
      stop()
    }
    for _k, slot in sess.napi_slots {
      if slot is Loaded(v) {
        v.release() catch { _ => () }
      }
    }
    sess.napi_slots.clear()
    sess.queued_tasks.clear()
    sess.rows.clear()
  })
  sess
}

///|
pub fn Session::runtime(self : Session) -> @HermesRuntime.Runtime {
  self.rt
}

///|
pub fn Session::is_closed(self : Session) -> Bool {
  self.closed || self.rt.is_closed()
}

///|
/// Register a fallible pre-close gate (`holt` `@engine.Runtime::set_close_hook` contract).
/// When `Session::try_close()` is called, returning `Err(reason)` cancels teardown so the
/// host can flush pending work or prompt the user and retry `try_close()` later.
pub fn Session::set_before_close(
  self : Session,
  hook : () -> Result[Unit, String],
) -> Unit {
  self.before_close = hook
}

///|
/// Attempt graceful teardown: runs `before_close` first and aborts without closing
/// `Session` or `Runtime` if `before_close` returns `Err(msg)`.
pub fn Session::try_close(self : Session) -> Result[Unit, String] {
  if self.is_closed() {
    return Ok(())
  }
  try {
    self.rt.check_owner()
  } catch {
    e => return Err("\{e}")
  }
  match (self.before_close)() {
    Err(msg) => Err(msg)
    Ok(_) => {
      self.close()
      Ok(())
    }
  }
}

///|
pub fn Session::close(self : Session) -> Unit {
  self.closed = true
  self.rt.close()
}

///|
fn Session::ensure_host_root(self : Session) -> @HermesRuntime.Value raise @HermesRuntime.HermesError {
  let g = self.rt.global()
  if g.has(self.root_name) {
    let existing = g.get(self.root_name)
    if existing.value_type() == Object {
      return existing
    }
  }
  let obj = self.rt.new_object()
  g.set(self.root_name, obj)
  obj
}

///|
fn decode_admitted_arg(
  ctx : @HermesRuntime.CallContext,
  index : Int,
) -> HostArg raise @HermesRuntime.HermesError {
  if !ctx.arg_is_holt_admitted(index) {
    raise InvalidArgument(
      message="argument \{index} rejected: arbitrary JS objects/arrays are not admitted across typed host ops",
    )
  }
  match ctx.arg_type(index) {
    Undefined => Undef
    Null => Null
    Bool => Bool(ctx.arg_bool(index))
    Number => Number(ctx.arg_double(index))
    String => Str(ctx.arg_string(index))
    Object => Bytes(ctx.arg_bytes(index))
    _ => raise InvalidArgument(message="unsupported host argument at index \{index}")
  }
}

///|
fn encode_host_ret(
  ctx : @HermesRuntime.CallContext,
  ret : HostRet,
) -> Unit raise @HermesRuntime.HermesError {
  match ret {
    Void | Undef => ctx.ret_undefined()
    Null => ctx.ret_null()
    Bool(b) => ctx.ret_bool(b)
    Number(n) => ctx.ret_double(n)
    Int(i) => ctx.ret_int(i)
    Str(s) => ctx.ret_string(s)
    Bytes(b) => ctx.ret_bytes(b)
    ExternalBytes(b) => ctx.ret_external_bytes(b)
    Numbers(xs) => ctx.ret_number_array(xs)
  }
}

///|
/// Transactional capability installation (`holt` `Session::install_cap`):
/// - Installs `globalThis.<root>.<ns>.<op>` once; if `setup_js` or microtask drain
///   fails, marks the row `Revoked` (retained JS function references fail closed!)
///   and runs `rollback` immediately. A subsequent `install_cap` for the same `ns`
///   cleanly swaps in the new dispatcher and transitions to `Live`!
pub fn Session::install_cap(
  self : Session,
  service : CapService,
  setup_js? : String = "",
  stop? : () -> Unit = fn() { () },
  rollback? : () -> Unit = fn() { () },
) -> Unit raise @HermesRuntime.HermesError {
  self.rt.check_owner()
  if self.is_closed() {
    rollback()
    raise Closed(message="session is closed")
  }
  if service.outputs.length() > 0 && service.outputs.length() != service.ops.length() {
    rollback()
    raise InvalidArgument(message="outputs length must be 0 or match ops.length()")
  }

  let cell = match self.rows.get(service.ns) {
    Some(existing) => {
      if existing.ops != service.ops || existing.outputs != service.outputs {
        rollback()
        raise InvalidArgument(
          message="capability '\{service.ns}' already installed with different ops/outputs",
        )
      }
      if existing.state == Live {
        return
      }
      existing.dispatch = service.dispatch
      existing.state = Setup
      existing
    }
    None => {
      let c : RowCell = {
        ns: service.ns,
        ops: service.ops.copy(),
        outputs: service.outputs.copy(),
        state: Setup,
        dispatch: service.dispatch,
      }
      let root = self.ensure_host_root()
      self.rt.install_namespace(
        service.ns,
        c.ops,
        target=root,
        (_slot, ord, ctx) => {
          if c.state is Revoked {
            raise @HermesRuntime.HermesError::InvalidArgument(
              message="capability revoked: \{c.ns}",
            )
          }
          if ord < 0 || ord >= c.ops.length() {
            raise @HermesRuntime.HermesError::InvalidArgument(
              message="unknown ordinal \{ord} on \{c.ns}",
            )
          }
          let out_idx = if ord < c.outputs.length() { c.outputs[ord] } else { -1 }
          let n = ctx.argc()
          let args : Array[HostArg] = Array::makei(n, fn(_i) { Undef })
          for i in 0..<n {
            if i != out_idx {
              args[i] = decode_admitted_arg(ctx, i)
            }
          }
          match (c.dispatch)(c.ops[ord], args, ctx) {
            Ok(ret) => encode_host_ret(ctx, ret)
            Err(msg) => raise @HermesRuntime.HermesError::JsException(message=msg)
          }
        },
      )
      self.rows.set(service.ns, c)
      c
    }
  }

  if setup_js != "" {
    errdefer {
      cell.state = Revoked
      rollback()
    }
    ignore(self.rt.eval(setup_js, source_url="<cap:\{service.ns}>", typescript=true))
    self.rt.drain_microtasks()
  }

  if cell.state is Setup {
    cell.state = Live
  }
  self.stop_hooks.push(stop)
}

///|
/// Mount a zero-allocation scalar integer namespace `globalThis.<ns>.<op>(a0, a1, a2, a3) -> Int`.
pub fn Session::install_integers(
  self : Session,
  ns : String,
  ops : Array[String],
  slot? : Int = 0,
  stop? : () -> Unit = fn() { () },
  handler : (Int, Int, Int, Int, Int, Int) -> Int,
) -> Unit raise @HermesRuntime.HermesError {
  self.rt.install_integers(ns, ops, slot~, handler)
  self.stop_hooks.push(stop)
}

///|
fn Session::ensure_napi_require(self : Session) -> Unit raise @HermesRuntime.HermesError {
  if self.napi_require_installed {
    return
  }
  let req_fn = self.rt.new_function("requireNativeModule", ctx => {
    let name = ctx.arg_string(0)
    match self.napi_slots.get(name) {
      Some(Loaded(v)) => ctx.ret_value(v)
      Some(StaticInit(addr)) => {
        let exports = self.rt.load_napi_module_ptr(addr)
        self.napi_slots.set(name, Loaded(exports))
        ctx.ret_value(exports)
      }
      Some(DynamicAddon(path)) => {
        let exports = self.rt.load_napi_addon(path)
        self.napi_slots.set(name, Loaded(exports))
        ctx.ret_value(exports)
      }
      None =>
        raise @HermesRuntime.HermesError::InvalidArgument(
          message="Native N-API module not registered: \{name}",
        )
    }
  })
  self.rt.global().set("requireNativeModule", req_fn)
  self.napi_require_installed = true
}

///|
/// Register a Tier 2 static **Node-API (`N-API v10`)** module initializer (`init_fn_addr`)
/// for `requireNativeModule(name)` (App Store compliant on `iOS` / `visionOS` / `watchOS`).
pub fn Session::register_napi_module(
  self : Session,
  name : String,
  init_fn_addr : UInt64,
) -> Unit raise @HermesRuntime.HermesError {
  self.ensure_napi_require()
  if self.napi_slots.get(name) is Some(Loaded(old)) {
    old.release()
  }
  self.napi_slots.set(name, StaticInit(init_fn_addr))
}

///|
/// Register a Tier 1 dynamic `.node` (`.dylib` / `.so` / `.dll`) addon declared in
/// `BootManifest` for lazy `dlopen` loading on `requireNativeModule(name)`.
/// Guest JS calls `requireNativeModule(name)` identically across Tier 1 and Tier 2!
pub fn Session::register_napi_addon(
  self : Session,
  name : String,
  addon_path : String,
) -> Unit raise @HermesRuntime.HermesError {
  self.ensure_napi_require()
  if self.napi_slots.get(name) is Some(Loaded(old)) {
    old.release()
  }
  self.napi_slots.set(name, DynamicAddon(addon_path))
}

///|
/// Dynamically load a `.node` / `.dylib` / `.so` Node-API Application Module eagerly
/// and optionally mount it on `globalThis.<mount_as>` (or return its `exports` `Value`).
pub fn Session::load_napi_addon(
  self : Session,
  path : String,
  mount_as? : String = "",
) -> @HermesRuntime.Value raise @HermesRuntime.HermesError {
  let exports = self.rt.load_napi_addon(path)
  if mount_as != "" {
    self.rt.global().set(mount_as, exports)
  }
  exports
}

///|
/// Register the post-turn UI commit hook (e.g. `holt` `MountBatch` -> native views),
/// executed once at the end of every `Session::tick()`.
pub fn Session::set_flush_hook(self : Session, hook : () -> Unit) -> Unit {
  self.flush_hook = hook
}

///|
/// Register the OS RunLoop wakeup callback (`CFRunLoopSourceSignal` / `ALooper_wake` /
/// `g_main_context_invoke` / `PostMessageW`) triggered when tasks are queued via `enqueue_task`.
pub fn Session::set_wakeup_hook(self : Session, hook : () -> Unit) -> Unit {
  self.wakeup_hook = hook
}

///|
/// Queue a callback for main-thread execution on the next `Session::tick()` and signal `wakeup_hook`.
pub fn Session::enqueue_task(self : Session, task : () -> Unit) -> Unit {
  if self.is_closed() {
    return
  }
  self.queued_tasks.push(task)
  (self.wakeup_hook)()
}

///|
/// Execute one deterministic host turn (Contract D lock-order):
/// 1. Run all queued main-thread host/I/O callbacks (`queued_tasks`)
/// 2. Drain Hermes Promise microtask queue (`rt.drain_microtasks()`)
/// 3. Commit native UI batch (`flush_hook`) once before returning to the OS RunLoop!
pub fn Session::tick(self : Session) -> Int raise @HermesRuntime.HermesError {
  self.rt.check_owner()
  if self.is_closed() {
    raise Closed(message="session is closed")
  }
  let mut ran = 0
  while self.queued_tasks.length() > 0 && !self.is_closed() {
    let batch = self.queued_tasks.copy()
    self.queued_tasks.clear()
    for t in batch {
      if !self.is_closed() {
        t()
        ran += 1
      }
    }
    if !self.is_closed() {
      self.rt.drain_microtasks()
    }
  }
  if !self.is_closed() {
    self.rt.drain_microtasks()
    (self.flush_hook)()
  }
  ran
}

///|
/// Boot a guest bundle across Tier 1 (`.hbc` `mmap` / APK FD / `HOLTHBC1` Trailer)
/// or Tier 2 (`StaticUnit` AOT `SHUnitCreator`), then run an initial `Session::tick()`
/// to drain top-level Promises and flush initial UI mounts.
pub fn Session::boot_guest(
  self : Session,
  payload : GuestPayload,
) -> @HermesRuntime.Value raise @HermesRuntime.HermesError {
  let res = match payload {
    Bytecode(bc, source_url~) => self.rt.eval_bytecode(bc, source_url~)
    BytecodeView(view, source_url~) => self.rt.eval_bytecode_view(view, source_url~)
    FileMmap(path~, source_url~) => self.rt.eval_bytecode_file_mmap(path, source_url~)
    FileSliceMmap(path~, offset~, size~, source_url~) =>
      self.rt.eval_bytecode_file_slice_mmap(path, offset~, size~, source_url~)
    FdSliceMmap(fd~, offset~, size~, close_fd~, source_url~) =>
      self.rt.eval_bytecode_fd_mmap(fd, offset~, size~, close_fd~, source_url~)
    ForeignPtr(data_ptr~, byte_len~, on_release~, source_url~) =>
      self.rt.eval_bytecode_foreign_ptr(data_ptr, byte_len, on_release, source_url~)
    Trailer(trailer, source_url~) => self.rt.eval_trailer(trailer, source_url~)
    StaticUnit(creator_ptr~) => self.rt.eval_sh_unit_ptr(creator_ptr)
    Source(code~, source_url~, typescript~) =>
      self.rt.eval(code, source_url~, typescript~)
    Utf8Source(view, source_url~, typescript~) =>
      self.rt.eval_utf8_bytes(view, source_url~, typescript~)
  }
  ignore(self.tick())
  res
}

///|
fn finite_frame_num(n : Double) -> Double {
  if n.is_nan() || n.is_inf() {
    0.0
  } else {
    n
  }
}

///|
/// Check whether `globalThis[name]` exists and is callable (`holt` `GuestCalls::has_function`).
pub fn Session::has_function(self : Session, name : String) -> Bool {
  if self.is_closed() {
    return false
  }
  try {
    let g = self.rt.global()
    if !g.has(name) {
      return false
    }
    g.get(name).is_callable()
  } catch {
    _ => false
  }
}

///|
/// Invoke `globalThis[name]` with a JSON-encoded argument array (`holt` `GuestCalls::call_json`).
/// Returns `0` when called, `1` when `globalThis[name]` is missing/non-callable, or `-2` when
/// `args_json` is invalid JSON or not an Array. Raises `HermesError` if the guest function throws.
pub fn Session::call_json(
  self : Session,
  name : String,
  args_json : String,
) -> Int raise @HermesRuntime.HermesError {
  self.rt.check_owner()
  if self.is_closed() {
    raise Closed(message="session is closed")
  }
  let g = self.rt.global()
  if !g.has(name) {
    return 1
  }
  let fn_val = g.get(name)
  if !fn_val.is_callable() {
    return 1
  }
  let parsed : @HermesRuntime.Value = try {
    self.rt.json_parse(args_json)
  } catch {
    _ => return -2
  }
  if !parsed.is_array() {
    return -2
  }
  let n = parsed.array_length()
  let argv : Array[@HermesRuntime.Value] = []
  for i = 0; i < n; i = i + 1 {
    argv.push(parsed.get_index(i))
  }
  ignore(fn_val.call(args=argv))
  0
}

///|
/// Stage pending viewport `(width, height)` and scroll wheel `(dx, dy)` deltas onto
/// `globalThis.__holtPendingViewport` / `globalThis.__holtPendingWheel` (`holt` `GuestCalls::stage_frame`).
/// Wheel deltas coalesce additively within a single frame while viewport dimensions keep the latest size.
pub fn Session::stage_frame(
  self : Session,
  viewport : (Double, Double)?,
  wheel : (Double, Double)?,
) -> Unit raise @HermesRuntime.HermesError {
  self.rt.check_owner()
  if self.is_closed() {
    raise Closed(message="session is closed")
  }
  let g = self.rt.global()
  if viewport is Some((w, h)) {
    let vp = self.rt.new_array(length=2)
    vp.set_index(0, finite_frame_num(w))
    vp.set_index(1, finite_frame_num(h))
    g.set("__holtPendingViewport", vp)
  }
  if wheel is Some((dx0, dy0)) {
    let mut dx = finite_frame_num(dx0)
    let mut dy = finite_frame_num(dy0)
    if g.has("__holtPendingWheel") {
      let prev = g.get("__holtPendingWheel")
      if prev.is_array() && prev.array_length() >= 2 {
        dx += prev.get_index(0).to_double() catch { _ => 0.0 }
        dy += prev.get_index(1).to_double() catch { _ => 0.0 }
      }
    }
    let wh = self.rt.new_array(length=2)
    wh.set_index(0, dx)
    wh.set_index(1, dy)
    g.set("__holtPendingWheel", wh)
  }
}

///|
/// Execute one typed guest frame (`holt` `GuestCalls::frame` exact hook order):
/// 1. `globalThis.frame(buttons_u32, analog_u32, touches_u32[..8], hits_i32[..8])`
///    (if `frame` throws, staged viewport/wheel remain intact for retry!)
/// 2. Consume `globalThis.__holtPendingViewport` -> `globalThis.__holtResizeViewport(w, h)`
/// 3. Consume `globalThis.__holtPendingWheel` -> `globalThis.__holtWheel(dx, dy)`
/// 4. Run `Session::tick()` (`queued_tasks` -> `drain_microtasks` -> `flush_hook`).
pub fn Session::frame(
  self : Session,
  buttons : UInt,
  analog : UInt,
  touches : Array[UInt],
  hits : Array[Int],
) -> Unit raise @HermesRuntime.HermesError {
  self.rt.check_owner()
  if self.is_closed() {
    raise Closed(message="session is closed")
  }
  let g = self.rt.global()
  if !g.has("frame") {
    raise InvalidArgument(message="globalThis.frame is not installed")
  }
  let frame_fn = g.get("frame")
  if !frame_fn.is_callable() {
    raise InvalidArgument(message="globalThis.frame is not callable")
  }
  let nt = if touches.length() > 8 { 8 } else { touches.length() }
  let nh = if hits.length() > 8 { 8 } else { hits.length() }
  let js_touches = self.rt.new_array(length=nt)
  for i = 0; i < nt; i = i + 1 {
    js_touches.set_index(i, touches[i].to_double())
  }
  let js_hits = self.rt.new_array(length=nh)
  for i = 0; i < nh; i = i + 1 {
    js_hits.set_index(i, hits[i])
  }
  let b_val = @HermesRuntime.Value::from_double(self.rt, buttons.to_double())
  let a_val = @HermesRuntime.Value::from_double(self.rt, analog.to_double())
  ignore(frame_fn.call(args=[b_val, a_val, js_touches, js_hits]))
  if self.is_closed() {
    raise Closed(message="session is closed")
  }
  if g.has("__holtPendingViewport") {
    let vp = g.get("__holtPendingViewport")
    if vp.is_array() && vp.array_length() >= 2 {
      let w = vp.get_index(0)
      let h = vp.get_index(1)
      g.set("__holtPendingViewport", @HermesRuntime.Value::null(self.rt))
      if g.has("__holtResizeViewport") {
        let rfn = g.get("__holtResizeViewport")
        if rfn.is_callable() {
          ignore(rfn.call(args=[w, h]))
        }
      }
    }
  }
  if self.is_closed() {
    raise Closed(message="session is closed")
  }
  if g.has("__holtPendingWheel") {
    let wh = g.get("__holtPendingWheel")
    if wh.is_array() && wh.array_length() >= 2 {
      let dx = wh.get_index(0)
      let dy = wh.get_index(1)
      g.set("__holtPendingWheel", @HermesRuntime.Value::null(self.rt))
      if g.has("__holtWheel") {
        let wfn = g.get("__holtWheel")
        if wfn.is_callable() {
          ignore(wfn.call(args=[dx, dy]))
        }
      }
    }
  }
  if self.is_closed() {
    raise Closed(message="session is closed")
  }
  ignore(self.tick())
}
