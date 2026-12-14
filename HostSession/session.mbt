///|
/// - **Overlay**: raii-async
///
/// Guest argument / return values are the engine-neutral `opraying/host-value`
/// model, so capability handlers are portable across engines.
pub using @HostValue {
  type HostArg,
  type HostRet,
  type HostError,
  type HostErrorCode,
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
/// One capability namespace row mounted onto `globalThis.<root>.<ns>` (default `__host.<ns>`).
///
/// `outputs[op]` optionally marks argument `outputs[op]` as a writable JS output
/// buffer (`Uint8Array`/`ArrayBuffer`/`DataView`) that is **not** copied into `Bytes`
/// on entry (`args[out_idx]` arrives as `Undef`), allowing the handler to inspect
/// `ctx.arg_byte_length(out_idx)` and write in-place via `ctx.write_output_bytes(out_idx, data)`.
let empty_host_args : Array[HostArg] = []

///|
pub(all) struct CapService {
  ns : String
  ops : Array[String]
  kind : CapKind
  outputs : Array[Int32]
  dispatch : (String, Array[HostArg], @HermesRuntime.CallContext) -> Result[
    HostRet,
    String,
  ]
  dispatch_ord : (
    (Int32, Array[HostArg], @HermesRuntime.CallContext) -> Result[
      HostRet,
      String,
    ]
  )?
}

///|
pub fn CapService::system(
  ns : String,
  ops : ArrayView[String],
  outputs~ : ArrayView[Int32] = [],
  dispatch_ord~ : (
    (Int32, Array[HostArg], @HermesRuntime.CallContext) -> Result[
      HostRet,
      String,
    ]
  )? = None,
  dispatch : (String, Array[HostArg], @HermesRuntime.CallContext) -> Result[
    HostRet,
    String,
  ],
) -> CapService {
  {
    ns,
    ops: ops.to_owned(),
    kind: System,
    outputs: outputs.to_owned(),
    dispatch,
    dispatch_ord,
  }
}

///|
pub fn CapService::shell(
  ns : String,
  ops : ArrayView[String],
  outputs~ : ArrayView[Int32] = [],
  dispatch_ord~ : (
    (Int32, Array[HostArg], @HermesRuntime.CallContext) -> Result[
      HostRet,
      String,
    ]
  )? = None,
  dispatch : (String, Array[HostArg], @HermesRuntime.CallContext) -> Result[
    HostRet,
    String,
  ],
) -> CapService {
  {
    ns,
    ops: ops.to_owned(),
    kind: Shell,
    outputs: outputs.to_owned(),
    dispatch,
    dispatch_ord,
  }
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
  mut ops : Array[String]
  mut outputs : Array[Int32]
  mut state : RowState
  mut dispatch : (String, Array[HostArg], @HermesRuntime.CallContext) -> Result[
    HostRet,
    String,
  ]
  mut dispatch_ord : (
    (Int32, Array[HostArg], @HermesRuntime.CallContext) -> Result[
      HostRet,
      String,
    ]
  )?
}

///|
priv struct SavedCapSpec {
  service : CapService
  setup_js : String
  stop : () -> Unit
}

///|
priv struct SavedLazyCapSpec {
  ns : String
  factory : () -> (CapService, (() -> Unit)?) raise
  setup_js : String
  setup_fn : ((@HermesRuntime.Runtime) -> Unit raise)?
}

///|
priv struct SavedLazyGlobalSpec {
  name : String
  target_path : String
  enumerable : Bool
  init : (@HermesRuntime.Runtime) -> @HermesRuntime.Value raise
  stop : (() -> Unit)?
}

///|
priv struct SavedIntSpec {
  ns : String
  ops : Array[String]
  slot : Int32
  stop : () -> Unit
  handler : (Int32, Int32, Int32, Int32, Int32, Int32) -> Int32
}

///|
/// Guest bundle execution payload unifying Tier 1 zero-compiler `.hbc` runners
/// (file `mmap`, APK STORED FD `mmap`, PE/ELF/Mach-O 16KB-aligned self-trailer) and
/// Tier 2 Static Hermes AOT (`shermes -emit-c` `SHUnitCreator`) on iOS/visionOS/watchOS.
pub(all) enum GuestPayload {
  Bytecode(@HermesRuntime.Bytecode, source_url~ : String)
  BytecodeView(BytesView, source_url~ : String)
  FileMmap(path~ : String, source_url~ : String)
  FileSliceMmap(
    path~ : String,
    offset~ : Int64,
    size~ : Int64,
    source_url~ : String,
  )
  FdSliceMmap(
    fd~ : Int32,
    offset~ : Int64,
    size~ : Int64,
    close_fd~ : Bool,
    source_url~ : String,
  )
  ForeignPtr(
    data_ptr~ : UInt64,
    byte_len~ : Int32,
    on_release~ : () -> Unit,
    source_url~ : String,
  )
  Trailer(@HermesRuntime.TrailerBundle, source_url~ : String)
  StaticUnit(creator_ptr~ : UInt64)
  StaticUnitName(name~ : String)
  Source(code~ : String, source_url~ : String, typescript~ : Bool)
  Utf8Source(BytesView, source_url~ : String, typescript~ : Bool)
}

///|
priv enum NapiSpec {
  StaticInit(UInt64)
  DynamicAddon(String, ((String) -> Result[Unit, String])?)
}

///|
priv struct PendingReload {
  payload : GuestPayload?
  preserve_globals : Array[String]
}

///|
/// Multi-host session coordinating:
/// 1. Typed MoonBit host capabilities (`install_cap` with transactional `setup_js`, `replace=true` dev updates, revocation, and teardown hooks)
/// 2. Zero-allocation scalar integer lanes (`install_integers` + `call_int2`)
/// 3. Unified Tier 1 dynamic `.node` (`register_napi_addon` + `evict_napi_module`) & Tier 2 static (`register_napi_module`) N-API pipeline
/// 4. Deterministic turn orchestration (`enqueue_task` / `enqueue_for_generation` + `drain_platform_tasks` -> `drain_microtasks` -> `flush_hook`)
/// 5. Dual-track `GuestPayload` boot + **Transactional In-Place LiveReload / Engine Restart** (`reload`, `request_reload`, `reload_with_cdp`, `on_before_reload`)
/// 6. **In-Place Dev HMR Helpers** (`eval_hmr_patch` with `persistent=false` bytecode GC, `eval_hmr_source_map`, `clear_queued_tasks`)
/// 7. Retryable teardown (`set_before_close` + `try_close`) and generic guest global invocation (`has_function` / `call_json`)
pub struct Session {
  priv mut rt : @HermesRuntime.Runtime
  priv config : @HermesRuntime.Config
  priv root_name : String
  priv mut generation : UInt64
  priv mut rt_close_detached : Ref[Bool]
  priv mut rows : Map[String, RowCell]
  priv cap_order : Array[String]
  priv cap_specs : Map[String, SavedCapSpec]
  priv lazy_cap_specs : Map[String, SavedLazyCapSpec]
  priv lazy_global_specs : Array[SavedLazyGlobalSpec]
  priv prepare_runtime_hooks : Array[(@HermesRuntime.Runtime) -> Unit raise]
  priv int_specs : Array[SavedIntSpec]
  priv napi_specs : Map[String, NapiSpec]
  priv mut napi_loaded : Map[String, @HermesRuntime.Value]
  priv mut queued_tasks : Array[() -> Unit]
  priv mut stop_hooks : Array[() -> Unit]
  priv mut lazy_stop_hooks : Array[() -> Unit]
  priv before_reload_hooks : Array[() -> Unit]
  priv mut last_payload : GuestPayload?
  priv mut pending_reload : PendingReload?
  priv mut before_close : () -> Result[Unit, String]
  priv mut flush_hook : () -> Unit
  priv wakeup_hook : Ref[() -> Unit]
  priv mut console_hook : ((@HermesRuntime.ConsoleLevel, String) -> Unit)?
  priv mut attached_cdp : @HermesRuntime.CdpSession?
  priv mut attached_cdp_on_msg : ((String) -> Unit)?
  priv mut attached_cdp_context_id : Int32
  priv cdp_source_map_urls : Map[String, String]
  priv mut cdp_auto_hbc_map : Bool
  priv mut reloading : Bool
  priv mut wakeup_bridge_installed : Bool
  priv mut napi_require_installed : Bool
  priv mut closed : Bool
}

///|
fn Session::attach_rt_close_hook(
  self : Session,
  rt : @HermesRuntime.Runtime,
) -> Ref[Bool] raise @HermesRuntime.HermesError {
  let detached : Ref[Bool] = Ref(false)
  rt.set_close_hook(fn() {
    if detached.val {
      return
    }
    self.closed = true
    if self.attached_cdp is Some(c) {
      self.attached_cdp = None
      c.close()
    }
    while self.lazy_stop_hooks.pop() is Some(stop) {
      stop()
    }
    while self.stop_hooks.pop() is Some(stop) {
      stop()
    }
    for _k, v in self.napi_loaded {
      v.release() catch {
        _ => ()
      }
    }
    self.napi_loaded.clear()
    self.queued_tasks.clear()
    self.rows.clear()
  })
  detached
}

///|
pub fn Session::new(
  config~ : @HermesRuntime.Config = @HermesRuntime.Config::default(),
  root_name~ : String = "__host",
) -> Session raise @HermesRuntime.HermesError {
  let rt = @HermesRuntime.Runtime::new(config~)
  let dummy_detached : Ref[Bool] = Ref(false)
  let sess : Session = {
    rt,
    config,
    root_name,
    generation: 1UL,
    rt_close_detached: dummy_detached,
    rows: {},
    cap_order: [],
    cap_specs: {},
    lazy_cap_specs: {},
    lazy_global_specs: [],
    prepare_runtime_hooks: [],
    int_specs: [],
    napi_specs: {},
    napi_loaded: {},
    queued_tasks: [],
    stop_hooks: [],
    lazy_stop_hooks: [],
    before_reload_hooks: [],
    last_payload: None,
    pending_reload: None,
    before_close: fn() { Ok(()) },
    flush_hook: fn() { () },
    wakeup_hook: Ref(fn() { () }),
    console_hook: None,
    attached_cdp: None,
    attached_cdp_on_msg: None,
    attached_cdp_context_id: 1,
    cdp_source_map_urls: {},
    cdp_auto_hbc_map: true,
    reloading: false,
    wakeup_bridge_installed: false,
    napi_require_installed: false,
    closed: false,
  }
  sess.rt_close_detached = sess.attach_rt_close_hook(rt)
  sess
}

///|
pub fn Session::runtime(self : Session) -> @HermesRuntime.Runtime {
  self.rt
}

///|
/// Monotonic VM generation counter (`1UL` on initial `Session::new`, incremented on
/// each committed `Session::reload`). Pair with `Session::enqueue_for_generation` so
/// background I/O callbacks from a previous guest generation are automatically discarded.
pub fn Session::generation(self : Session) -> UInt64 {
  self.generation
}

///|
pub fn Session::is_closed(self : Session) -> Bool {
  self.closed || self.rt.is_closed()
}

///|
/// Register a host cleanup callback executed right before `Session::reload` swaps in
/// a newly prepared `Runtime` (e.g., to clear native UI node tables, GPU textures,
/// input queues, or guest error overlays while keeping the outer OS window intact).
pub fn Session::on_before_reload(self : Session, hook : () -> Unit) -> Unit {
  self.before_reload_hooks.push(hook)
}

///|
/// Register a fallible pre-close gate.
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
  guard !self.is_closed() else { return Ok(()) }
  self.rt.check_owner() catch {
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
  self.pending_reload = None
  if self.attached_cdp is Some(c) {
    self.attached_cdp = None
    c.close()
  }
  self.rt.close()
}

///|
/// Attach a persistent `console.{log, info, warn, error, debug, trace}` sink on this `Session`
/// that automatically replays onto every reloaded `Runtime` *before* evaluating the boot payload
/// (complementing `-dbg` `CDPDebugAPI`'s `Runtime.consoleAPICalled` InspectorConsole stream).
pub fn Session::set_console_hook(
  self : Session,
  hook : (@HermesRuntime.ConsoleLevel, String) -> Unit,
) -> Unit raise @HermesRuntime.HermesError {
  self.rt.check_owner()
  if self.is_closed() {
    raise Closed(message="session is closed")
  }
  self.console_hook = Some(hook)
  self.rt.set_console_hook(hook)
}

///|
/// Register a `script_url -> source_map_url` mapping on this `Session` that is applied to any
/// attached `CdpSession` (`Debugger.scriptParsed`) and automatically preserved across reloads.
pub fn Session::register_source_map_url(
  self : Session,
  script_url : String,
  source_map_url : String,
) -> Unit {
  self.cdp_source_map_urls.set(script_url, source_map_url)
  if self.attached_cdp is Some(c) && !c.is_closed() {
    c.register_source_map_url(script_url, source_map_url)
  }
}

///|
/// Configure whether attached `CdpSession`s automatically advertise `<url>.hbc.map` as
/// `sourceMapURL` on `Debugger.scriptParsed` for `.hbc` scripts (enabled by default).
pub fn Session::set_auto_hbc_source_map(self : Session, enabled : Bool) -> Unit {
  self.cdp_auto_hbc_map = enabled
  if self.attached_cdp is Some(c) && !c.is_closed() {
    c.set_auto_hbc_source_map(enabled)
  }
}

///|
/// Attach a managed `CdpSession` directly to this `Session` for `verx dev --inspect` WebSocket
/// debugging:
/// - Enables non-blocking outbound polling (`cdp_poll_outbound` / `cdp_drain_outbound`) plus
///   optional push `on_message`.
/// - Automatically migrates `CdpState` (active breakpoints & enabled domains), `source_map_urls`,
///   and queued outbound notifications across `Session::reload()` and `Session::request_reload()`!
pub fn Session::attach_cdp(
  self : Session,
  on_message? : (String) -> Unit,
  context_id~ : Int32 = 1,
  state? : @HermesRuntime.CdpState,
  auto_enable_domains~ : Bool = true,
  auto_hbc_source_map~ : Bool = true,
) -> @HermesRuntime.CdpSession raise @HermesRuntime.HermesError {
  self.rt.check_owner()
  if self.is_closed() {
    raise Closed(message="session is closed")
  }
  if self.attached_cdp is Some(prev) {
    self.attached_cdp = None
    prev.close()
  }
  self.cdp_auto_hbc_map = auto_hbc_source_map
  self.attached_cdp_on_msg = on_message
  self.attached_cdp_context_id = context_id
  let cdp = @HermesRuntime.CdpSession::new_buffered(
    self.rt,
    on_message?,
    context_id~,
    state?,
    auto_enable_domains~,
    auto_hbc_source_map~,
    source_map_urls=self.cdp_source_map_urls,
  )
  self.attached_cdp = Some(cdp)
  cdp
}

///|
/// Return the currently attached managed `CdpSession` (if active and open).
pub fn Session::cdp(self : Session) -> @HermesRuntime.CdpSession? {
  if self.attached_cdp is Some(c) {
    if !c.is_closed() {
      return Some(c)
    }
    self.attached_cdp = None
  }
  None
}

///|
/// Detach and close the managed `CdpSession` (e.g. when a DevTools WebSocket disconnects).
pub fn Session::detach_cdp(self : Session) -> Unit {
  if self.attached_cdp is Some(c) {
    self.attached_cdp = None
    c.close()
  }
  self.attached_cdp_on_msg = None
}

///|
/// Feed an inbound WebSocket JSON-RPC command into the attached `CdpSession`.
/// - Thread-safe from background WebSocket reader threads and safe while paused inside a
///   breakpoint (`active_call_depth() > 0`, waking `AsyncDebuggerAPI::didPause` immediately).
/// - When called on the owner thread while idle (`active_call_depth() == 0`), immediately drains
///   queued CDP tasks + microtasks so `cdp_drain_outbound()` has responses ready synchronously!
pub fn Session::cdp_handle_command(
  self : Session,
  json : String,
) -> Int32 raise @HermesRuntime.HermesError {
  guard self.cdp() is Some(c) else {
    raise Closed(message="no active CdpSession attached to Session")
  }
  c.handle_command(json)
  let on_owner = try {
    self.rt.check_owner()
    true
  } catch {
    _ => false
  }
  if on_owner &&
    !self.is_closed() &&
    !self.reloading &&
    self.rt.active_call_depth() == 0 {
    let ran = c.service_tasks()
    if !self.is_closed() {
      self.rt.drain_microtasks()
    }
    ran
  } else {
    0
  }
}

///|
/// Non-blocking pop of the oldest queued outbound CDP JSON frame from the attached `CdpSession`.
pub fn Session::cdp_poll_outbound(self : Session) -> String? {
  guard self.cdp() is Some(c) else { return None }
  c.poll_outbound()
}

///|
/// Non-blocking drain of all queued outbound CDP JSON frames from the attached `CdpSession`.
pub fn Session::cdp_drain_outbound(self : Session) -> Array[String] {
  guard self.cdp() is Some(c) else { return [] }
  c.drain_outbound()
}

///|
fn ensure_host_root_on(
  rt : @HermesRuntime.Runtime,
  root_name : String,
) -> @HermesRuntime.Value raise @HermesRuntime.HermesError {
  let g = rt.global()
  if g.has(root_name) {
    let existing = g.get(root_name)
    if existing.value_type() == Object {
      return existing
    }
  }
  let obj = rt.new_object()
  g.set(root_name, obj)
  obj
}

///|
fn decode_admitted_arg(
  ctx : @HermesRuntime.CallContext,
  index : Int32,
) -> HostArg raise @HermesRuntime.HermesError {
  if !ctx.arg_is_strict_value(index) {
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
    _ =>
      raise InvalidArgument(
        message="unsupported host argument at index \{index}",
      )
  }
}

///|
/// Write `ret` as the JS return value of the current host call.
pub fn encode_host_ret(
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
    Numbers(xs) => ctx.ret_number_array(FixedArray::from_array(xs))
  }
}

///|
fn error_to_hermes_error(err : Error) -> @HermesRuntime.HermesError {
  match err {
    @HermesRuntime.HermesError::JsException(message~) => JsException(message~)
    @HermesRuntime.HermesError::OwnerThreadViolation(message~) =>
      OwnerThreadViolation(message~)
    @HermesRuntime.HermesError::Closed(message~) => Closed(message~)
    @HermesRuntime.HermesError::InvalidBytecode(message~) =>
      InvalidBytecode(message~)
    @HermesRuntime.HermesError::TypeError(message~) => TypeError(message~)
    @HermesRuntime.HermesError::InvalidArgument(message~) =>
      InvalidArgument(message~)
    @HermesRuntime.HermesError::OutOfMemory(message~) => OutOfMemory(message~)
    @HermesRuntime.HermesError::Unsupported(message~) => Unsupported(message~)
    _ => @HermesRuntime.HermesError::JsException(message="\{err}")
  }
}

///|
fn ensure_target_path_on(
  rt : @HermesRuntime.Runtime,
  target_path : String,
) -> @HermesRuntime.Value? raise @HermesRuntime.HermesError {
  if target_path == "" {
    return None
  }
  let mut cur = rt.global()
  for seg_view in target_path.split(".") {
    let seg = seg_view.to_owned()
    if seg == "" {
      raise @HermesRuntime.HermesError::InvalidArgument(
        message="invalid target_path '\{target_path}': empty segment",
      )
    }
    let next = if cur.has(seg) {
      let existing = cur.get(seg)
      match existing.value_type() {
        Object | Function => existing
        _ => {
          let obj = rt.new_object()
          cur.set(seg, obj)
          obj
        }
      }
    } else {
      let obj = rt.new_object()
      cur.set(seg, obj)
      obj
    }
    cur = next
  }
  Some(cur)
}

///|
fn mount_cap_on_rt(
  rt : @HermesRuntime.Runtime,
  root_name : String,
  rows : Map[String, RowCell],
  stops : Array[() -> Unit],
  service : CapService,
  setup_js : String,
  stop : () -> Unit,
  rollback : () -> Unit,
  replace : Bool,
  setup_fn~ : ((@HermesRuntime.Runtime) -> Unit raise)? = None,
) -> Unit raise @HermesRuntime.HermesError {
  if service.outputs.length() > 0 &&
    service.outputs.length() != service.ops.length() {
    rollback()
    raise InvalidArgument(
      message="outputs length must be 0 or match ops.length()",
    )
  }

  let install_namespace_binding = fn(
    c : RowCell,
  ) -> Unit raise @HermesRuntime.HermesError {
    let root = ensure_host_root_on(rt, root_name)
    rt.install_namespace(service.ns, c.ops, target=root, (_slot, ord, ctx) => {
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
      let args : Array[HostArg] = if n == 0 {
        empty_host_args
      } else {
        let arr : Array[HostArg] = Array::makei(n, fn(_i) { Undef })
        for i in 0..<n {
          if i != out_idx {
            arr[i] = decode_admitted_arg(ctx, i)
          }
        }
        arr
      }
      let res = match c.dispatch_ord {
        Some(f) => f(ord, args, ctx)
        None => (c.dispatch)(c.ops[ord], args, ctx)
      }
      match res {
        Ok(ret) => encode_host_ret(ctx, ret)
        Err(msg) => raise @HermesRuntime.HermesError::JsException(message=msg)
      }
    })
  }

  let cell = match rows.get(service.ns) {
    Some(existing) => {
      if !replace &&
        (existing.ops != service.ops || existing.outputs != service.outputs) {
        rollback()
        raise InvalidArgument(
          message="capability '\{service.ns}' already installed with different ops/outputs",
        )
      }
      if existing.state == Live && !replace {
        return
      }
      let ops_changed = existing.ops != service.ops ||
        existing.outputs != service.outputs
      existing.ops = service.ops.copy()
      existing.outputs = service.outputs.copy()
      existing.dispatch = service.dispatch
      existing.dispatch_ord = service.dispatch_ord
      existing.state = Setup
      if ops_changed {
        errdefer {
          existing.state = Revoked
          rollback()
        }
        install_namespace_binding(existing)
      }
      existing
    }
    None => {
      let c : RowCell = {
        ns: service.ns,
        ops: service.ops.copy(),
        outputs: service.outputs.copy(),
        state: Setup,
        dispatch: service.dispatch,
        dispatch_ord: service.dispatch_ord,
      }
      errdefer {
        c.state = Revoked
        rollback()
      }
      install_namespace_binding(c)
      rows.set(service.ns, c)
      c
    }
  }

  if setup_fn is Some(fn_hook) {
    fn_hook(rt) catch {
      err => {
        cell.state = Revoked
        rollback()
        raise error_to_hermes_error(err)
      }
    }
  }

  if setup_js != "" {
    errdefer {
      cell.state = Revoked
      rollback()
    }
    ignore(rt.eval(setup_js, source_url="<cap:\{service.ns}>", typescript=true))
    rt.drain_microtasks()
  }

  if cell.state is Setup {
    cell.state = Live
  }
  stops.push(stop)
}

///|
fn arm_lazy_cap_on_rt(
  rt : @HermesRuntime.Runtime,
  root_name : String,
  rows : Map[String, RowCell],
  lazy_stops : Array[() -> Unit],
  spec : SavedLazyCapSpec,
) -> Unit raise @HermesRuntime.HermesError {
  let root = ensure_host_root_on(rt, root_name)
  rt.define_lazy_property(target=root, spec.ns, enumerable=true, call_rt => {
    let (service, stop_opt) = (spec.factory)()
    let stopped : Ref[Bool] = Ref(false)
    let run_stop = fn() {
      if !stopped.val {
        stopped.val = true
        if stop_opt is Some(s) {
          s()
        }
      }
    }
    if service.ns != spec.ns {
      run_stop()
      raise @HermesRuntime.HermesError::InvalidArgument(
        message="lazy capability factory returned '\{service.ns}', expected '\{spec.ns}'",
      )
    }
    let rollback = fn() {
      rows.remove(spec.ns)
      run_stop()
    }
    mount_cap_on_rt(
      call_rt,
      root_name,
      rows,
      lazy_stops,
      service,
      spec.setup_js,
      run_stop,
      rollback,
      true,
      setup_fn=spec.setup_fn,
    )
    ensure_host_root_on(call_rt, root_name).get(spec.ns)
  })
}

///|
fn arm_lazy_global_on_rt(
  rt : @HermesRuntime.Runtime,
  lazy_stops : Array[() -> Unit],
  spec : SavedLazyGlobalSpec,
) -> Unit raise @HermesRuntime.HermesError {
  let target_opt = ensure_target_path_on(rt, spec.target_path)
  rt.define_lazy_property(
    target?=target_opt,
    spec.name,
    enumerable=spec.enumerable,
    call_rt => {
      let v = (spec.init)(call_rt)
      if spec.stop is Some(s) {
        lazy_stops.push(s)
      }
      v
    },
  )
}

///|
/// Transactional capability installation:
/// - Installs `globalThis.<root>.<ns>.<op>` once; if `setup_js` or microtask drain
///   fails, marks the row `Revoked` (retained JS function references fail closed!)
///   and runs `rollback` immediately. A subsequent `install_cap` for the same `ns`
///   cleanly swaps in the new dispatcher and transitions to `Live`!
/// - Pass `replace = true` during dev HMR to hot-swap an already-`Live` dispatcher
///   (and optionally updated `ops`/`outputs`) in place, and automatically replay
///   the updated capability across future `Session::reload`s.
pub fn Session::install_cap(
  self : Session,
  service : CapService,
  setup_js~ : String = "",
  stop~ : () -> Unit = fn() { () },
  rollback~ : () -> Unit = fn() { () },
  replace~ : Bool = false,
) -> Unit raise @HermesRuntime.HermesError {
  self.rt.check_owner()
  if self.is_closed() {
    rollback()
    raise Closed(message="session is closed")
  }
  if !replace && self.lazy_cap_specs.contains(service.ns) {
    rollback()
    raise InvalidArgument(
      message="capability '\{service.ns}' is already registered as lazy; pass replace=true to replace",
    )
  }
  if replace && self.lazy_cap_specs.contains(service.ns) {
    self.lazy_cap_specs.remove(service.ns)
  }
  mount_cap_on_rt(
    self.rt,
    self.root_name,
    self.rows,
    self.stop_hooks,
    service,
    setup_js,
    stop,
    rollback,
    replace,
  )
  if !self.cap_order.contains(service.ns) {
    self.cap_order.push(service.ns)
  }
  self.cap_specs.set(service.ns, { service, setup_js, stop, })
}

///|
/// Register a lazy host capability namespace on `globalThis.<root>.<ns>` using native N-API
/// property accessors. Neither `factory`, `setup_fn`, `setup_js`, nor `rt.install_namespace`
/// runs until JS first reads `globalThis.<root>.<ns>`; untouched lazy caps incur zero teardown
/// cost across `Session::reload()` / `Session::close()` and re-arm automatically on reload.
pub fn Session::install_lazy_cap(
  self : Session,
  ns : String,
  factory : () -> (CapService, (() -> Unit)?) raise,
  setup_js~ : String = "",
  setup_fn? : (@HermesRuntime.Runtime) -> Unit raise,
  replace~ : Bool = false,
) -> Unit raise @HermesRuntime.HermesError {
  self.rt.check_owner()
  if self.is_closed() {
    raise Closed(message="session is closed")
  }
  if ns == "" {
    raise InvalidArgument(message="lazy capability name must not be empty")
  }
  if !replace &&
    (self.cap_specs.contains(ns) || self.lazy_cap_specs.contains(ns)) {
    raise InvalidArgument(message="capability '\{ns}' is already registered")
  }
  if replace {
    self.cap_specs.remove(ns)
    if self.rows.get(ns) is Some(prev) {
      prev.state = Revoked
      self.rows.remove(ns)
    }
  }
  let spec : SavedLazyCapSpec = { ns, factory, setup_js, setup_fn, }
  arm_lazy_cap_on_rt(
    self.rt,
    self.root_name,
    self.rows,
    self.lazy_stop_hooks,
    spec,
  )
  if !self.cap_order.contains(ns) {
    self.cap_order.push(ns)
  }
  self.lazy_cap_specs.set(ns, spec)
}

///|
/// Return `true` iff capability `ns` is currently materialized (`Live`) on the active `Runtime`.
/// Works for both eager `install_cap` and lazy `install_lazy_cap`.
pub fn Session::is_cap_materialized(self : Session, ns : String) -> Bool {
  match self.rows.get(ns) {
    Some(cell) => cell.state == Live
    None => false
  }
}

///|
/// Install a lazy JS global (or nested path property such as `navigator.gpu` / `crypto.subtle`)
/// backed by a native N-API accessor. Automatically re-arms on `Session::reload` and invokes
/// `stop` on reload/close only if initialized on that runtime generation.
pub fn Session::install_lazy_global(
  self : Session,
  name : String,
  target_path~ : String = "",
  enumerable~ : Bool = false,
  init : (@HermesRuntime.Runtime) -> @HermesRuntime.Value raise,
  stop? : () -> Unit,
) -> Unit raise @HermesRuntime.HermesError {
  self.rt.check_owner()
  if self.is_closed() {
    raise Closed(message="session is closed")
  }
  if name == "" {
    raise InvalidArgument(message="lazy global name must not be empty")
  }
  let spec : SavedLazyGlobalSpec = {
    name,
    target_path,
    enumerable,
    init,
    stop,
  }
  arm_lazy_global_on_rt(self.rt, self.lazy_stop_hooks, spec)
  let mut updated = false
  for i = 0; i < self.lazy_global_specs.length(); i = i + 1 {
    let cur = self.lazy_global_specs[i]
    if cur.name == name && cur.target_path == target_path {
      self.lazy_global_specs[i] = spec
      updated = true
      break
    }
  }
  if !updated {
    self.lazy_global_specs.push(spec)
  }
}

///|
/// Register a runtime preparation callback that executes immediately on the active `Runtime`
/// and replays automatically on every reloaded candidate `Runtime` before guest evaluation.
pub fn Session::on_prepare_runtime(
  self : Session,
  hook : (@HermesRuntime.Runtime) -> Unit raise,
) -> Unit raise @HermesRuntime.HermesError {
  self.rt.check_owner()
  if self.is_closed() {
    raise Closed(message="session is closed")
  }
  hook(self.rt) catch {
    err => raise error_to_hermes_error(err)
  }
  self.prepare_runtime_hooks.push(hook)
}

///|
/// Mount a zero-allocation scalar integer namespace `globalThis.<ns>.<op>(a0, a1, a2, a3) -> Int`
/// and record it for automatic re-installation on `Session::reload`.
pub fn Session::install_integers(
  self : Session,
  ns : String,
  ops : ArrayView[String],
  slot~ : Int32 = 0,
  stop~ : () -> Unit = fn() { () },
  handler : (Int32, Int32, Int32, Int32, Int32, Int32) -> Int32,
) -> Unit raise @HermesRuntime.HermesError {
  let ops_arr = ops.to_owned()
  self.rt.install_integers(ns, ops, slot~, handler)
  self.stop_hooks.push(stop)
  let spec : SavedIntSpec = { ns, ops: ops_arr, slot, stop, handler, }
  let mut replaced = false
  for i in 0..<self.int_specs.length() {
    if self.int_specs[i].ns == ns {
      self.int_specs[i] = spec
      replaced = true
      break
    }
  }
  if !replaced {
    self.int_specs.push(spec)
  }
}

///|
fn install_napi_require_on(
  rt : @HermesRuntime.Runtime,
  specs : Map[String, NapiSpec],
  loaded : Map[String, @HermesRuntime.Value],
) -> Unit raise @HermesRuntime.HermesError {
  let req_fn = rt.new_function("requireNativeModule", ctx => {
    let name = ctx.arg_string(0)
    match loaded.get(name) {
      Some(v) => ctx.ret_value(v)
      None => {
        let call_rt = ctx.runtime()
        match specs.get(name) {
          Some(StaticInit(addr)) => {
            let exports = call_rt.load_napi_module_ptr(addr)
            loaded.set(name, exports)
            ctx.ret_value(exports)
          }
          Some(DynamicAddon(path, verify)) => {
            if verify is Some(check) {
              match check(path) {
                Ok(_) => ()
                Err(msg) =>
                  raise @HermesRuntime.HermesError::InvalidArgument(
                    message="N-API addon verification failed for \{name}: \{msg}",
                  )
              }
            }
            let exports = call_rt.load_napi_addon(path)
            loaded.set(name, exports)
            ctx.ret_value(exports)
          }
          None =>
            raise @HermesRuntime.HermesError::InvalidArgument(
              message="Native N-API module not registered: \{name}",
            )
        }
      }
    }
  })
  rt.global().set("requireNativeModule", req_fn)
}

///|
fn Session::ensure_napi_require(
  self : Session,
) -> Unit raise @HermesRuntime.HermesError {
  if self.napi_require_installed {
    return
  }
  install_napi_require_on(self.rt, self.napi_specs, self.napi_loaded)
  self.napi_require_installed = true
}

let static_napi_symbols : Map[String, UInt64] = Map([])

///|
/// Register a process-linked AOT N-API module initializer under `symbol` so
/// plugin declarations referencing `static_symbol=symbol` resolve dynamically at
/// `Session::register_static_napi_module`.
/// Must be called during single-threaded process initialization before spawning
/// background Hermes worker threads; runtime lookups are read-only.
pub fn register_static_napi_symbol(
  symbol : String,
  init_fn_addr : UInt64,
) -> Unit {
  if symbol != "" && init_fn_addr != 0UL {
    static_napi_symbols[symbol] = init_fn_addr
  }
}

///|
/// Look up the init function pointer previously registered under `symbol`.
pub fn lookup_static_napi_symbol(symbol : String) -> UInt64? {
  static_napi_symbols.get(symbol)
}

///|
/// Register a Tier 2 static **Node-API (`N-API v10`)** module initializer (`init_fn_addr`)
/// for `requireNativeModule(name)` (automatically preserved across `Session::reload`).
pub fn Session::register_napi_module(
  self : Session,
  name : String,
  init_fn_addr : UInt64,
) -> Unit raise @HermesRuntime.HermesError {
  self.ensure_napi_require()
  if self.napi_loaded.get(name) is Some(old) {
    old.release()
    self.napi_loaded.remove(name)
  }
  self.napi_specs.set(name, StaticInit(init_fn_addr))
}

///|
/// Register a Tier 2 static **Node-API (`N-API v10`)** module by its linked
/// symbol name registered via `register_static_napi_symbol` (fail-closed if unknown).
pub fn Session::register_static_napi_module(
  self : Session,
  name : String,
  symbol : String,
) -> Unit raise @HermesRuntime.HermesError {
  match lookup_static_napi_symbol(symbol) {
    Some(addr) => self.register_napi_module(name, addr)
    None =>
      raise @HermesRuntime.HermesError::InvalidArgument(
        message="unknown static napi symbol: \{symbol}",
      )
  }
}

///|
/// Register a Tier 1 dynamic `.node` (`.dylib` / `.so` / `.dll`) addon for lazy
/// loading on `requireNativeModule(name)`. In dev mode, registering a newly built
/// versioned `.node` path (e.g. `plugin.v2.node`) automatically evicts the cached
/// `exports` so the next `requireNativeModule(name)` hot-loads the updated addon!
pub fn Session::register_napi_addon(
  self : Session,
  name : String,
  addon_path : String,
  verify~ : ((String) -> Result[Unit, String])? = None,
) -> Unit raise @HermesRuntime.HermesError {
  self.ensure_napi_require()
  if self.napi_loaded.get(name) is Some(old) {
    old.release()
    self.napi_loaded.remove(name)
  }
  self.napi_specs.set(name, DynamicAddon(addon_path, verify))
}

///|
/// Evict the cached JS `exports` instance of a registered N-API module so a
/// subsequent `requireNativeModule(name)` re-runs its module initializer during HMR.
pub fn Session::evict_napi_module(self : Session, name : String) -> Bool {
  match self.napi_loaded.get(name) {
    Some(old) => {
      old.release() catch {
        _ => ()
      }
      self.napi_loaded.remove(name)
      true
    }
    None => false
  }
}

///|
/// Dynamically load a `.node` / `.dylib` / `.so` / `.dll` Node-API Application Module
/// eagerly and optionally mount it on `globalThis.<mount_as>`.
pub fn Session::load_napi_addon(
  self : Session,
  path : String,
  mount_as~ : String = "",
  verify? : (String) -> Result[Unit, String],
) -> @HermesRuntime.Value raise @HermesRuntime.HermesError {
  match verify {
    Some(vf) =>
      match vf(path) {
        Ok(_) => ()
        Err(msg) =>
          raise @HermesRuntime.HermesError::InvalidArgument(
            message="napi addon verify failed: \{msg}",
          )
      }
    None => ()
  }
  let exports = self.rt.load_napi_addon(path)
  if mount_as != "" {
    self.rt.global().set(mount_as, exports)
  }
  exports
}

///|
/// Register the post-turn commit hook executed once at the end of every `Session::tick()`.
pub fn Session::set_flush_hook(self : Session, hook : () -> Unit) -> Unit {
  self.flush_hook = hook
}

///|
/// Register the OS RunLoop wakeup callback (`CFRunLoopSourceSignal` / `ALooper_wake` /
/// `g_main_context_invoke` / `PostMessageW`) triggered whenever tasks are queued via
/// `Session::enqueue_task`, `Session::request_reload`, background `napi_async_work` workers,
/// `napi_threadsafe_function`, or `CdpSession` debugger commands.
pub fn Session::set_wakeup_hook(self : Session, hook : () -> Unit) -> Unit {
  self.wakeup_hook.val = hook
  if !self.wakeup_bridge_installed && !self.is_closed() {
    let wake_ref = self.wakeup_hook
    self.rt.set_wakeup_hook(fn() { (wake_ref.val)() }) catch {
      _ => ()
    }
    self.wakeup_bridge_installed = true
  }
}

///|
/// Queue a callback for main-thread execution on the next `Session::tick()` and signal `wakeup_hook`.
pub fn Session::enqueue_task(self : Session, task : () -> Unit) -> Unit {
  if self.is_closed() {
    return
  }
  self.queued_tasks.push(task)
  (self.wakeup_hook.val)()
}

///|
/// Queue a generation-fenced main-thread callback: if `Session::reload` advances
/// `self.generation` before `Session::tick()` runs this callback, it is silently
/// dropped instead of mutating the newly reloaded guest VM!
pub fn Session::enqueue_for_generation(
  self : Session,
  expected_gen : UInt64,
  task : () -> Unit,
) -> Unit {
  if self.is_closed() || self.generation != expected_gen {
    return
  }
  self.queued_tasks.push(fn() {
    if !self.is_closed() && self.generation == expected_gen {
      task()
    }
  })
  (self.wakeup_hook.val)()
}

///|
/// Drop any pending main-thread `queued_tasks` (useful before applying a major HMR boundary reset).
pub fn Session::clear_queued_tasks(self : Session) -> Int32 {
  let n = self.queued_tasks.length()
  self.queued_tasks.clear()
  n
}

///|
/// Clear all armed built-in `setTimeout` / `setInterval` / `setImmediate` timers on the current VM.
pub fn Session::clear_timers(
  self : Session,
) -> Unit raise @HermesRuntime.HermesError {
  self.rt.clear_timers()
}

///|
/// Return `true` if main-thread session tasks, deferred reloads, background `napi_async_work`
/// jobs, `napi_threadsafe_function` handles, or Hermes event-loop sources are still pending.
pub fn Session::has_pending_work(self : Session) -> Bool {
  !self.is_closed() &&
  (
    self.queued_tasks.length() > 0 ||
    self.pending_reload is Some(_) ||
    self.rt.has_pending_async_work()
  )
}

///|
fn eval_payload_on(
  rt : @HermesRuntime.Runtime,
  payload : GuestPayload,
  persistent_bytecode : Bool,
) -> @HermesRuntime.Value raise @HermesRuntime.HermesError {
  match payload {
    Bytecode(bc, source_url~) =>
      rt.eval_bytecode(bc, source_url~, persistent=persistent_bytecode)
    BytecodeView(view, source_url~) =>
      rt.eval_bytecode_view(view, source_url~, persistent=persistent_bytecode)
    FileMmap(path~, source_url~) =>
      rt.eval_bytecode_file_mmap(path, source_url~)
    FileSliceMmap(path~, offset~, size~, source_url~) =>
      rt.eval_bytecode_file_slice_mmap(path, offset~, size~, source_url~)
    FdSliceMmap(fd~, offset~, size~, close_fd~, source_url~) =>
      rt.eval_bytecode_fd_mmap(fd, offset~, size~, close_fd~, source_url~)
    ForeignPtr(data_ptr~, byte_len~, on_release~, source_url~) =>
      rt.eval_bytecode_foreign_ptr(data_ptr, byte_len, on_release, source_url~)
    Trailer(trailer, source_url~) => rt.eval_trailer(trailer, source_url~)
    StaticUnit(creator_ptr~) => rt.eval_sh_unit_ptr(creator_ptr)
    StaticUnitName(name~) => rt.eval_sh_unit(name)
    Source(code~, source_url~, typescript~) =>
      rt.eval(code, source_url~, typescript~)
    Utf8Source(view, source_url~, typescript~) =>
      rt.eval_utf8_bytes(view, source_url~, typescript~)
  }
}

///|
/// Execute one deterministic host turn:
/// 1. If a guest callback requested a deferred reload (`request_reload`), execute it cleanly at stack depth 0
/// 2. Drain queued main-thread host callbacks (`queued_tasks`) AND completed
///    background N-API / Hermes / CDP platform tasks (`rt.drain_platform_tasks()`)
/// 3. Drain Hermes Promise microtask queue (`rt.drain_microtasks()`)
/// 4. Invoke `flush_hook` once before returning to the OS RunLoop!
pub fn Session::tick(self : Session) -> Int32 raise @HermesRuntime.HermesError {
  self.rt.check_owner()
  if self.is_closed() {
    raise Closed(message="session is closed")
  }
  let mut ran = 0
  let mut drained_microtasks = false
  while !self.closed {
    if self.pending_reload is Some(req) && self.rt.active_call_depth() == 0 {
      self.pending_reload = None
      ignore(
        self.reload(payload?=req.payload, preserve_globals=req.preserve_globals),
      )
      ran += 1
      drained_microtasks = true
    }
    let mut step = 0
    if self.queued_tasks.length() > 0 {
      let batch = self.queued_tasks
      self.queued_tasks = []
      let mut next_idx = 0
      defer (if !self.closed && next_idx < batch.length() {
        let remaining : Array[() -> Unit] = Array(
          capacity=batch.length() - next_idx + self.queued_tasks.length(),
        )
        for j in next_idx..<batch.length() {
          remaining.push(batch[j])
        }
        for queued in self.queued_tasks {
          remaining.push(queued)
        }
        self.queued_tasks = remaining
      })
      for i in 0..<batch.length() {
        next_idx = i + 1
        if !self.closed {
          batch[i]()
          step += 1
        } else {
          break
        }
      }
    }
    if !self.closed {
      step += self.rt.drain_platform_tasks()
    }
    if step == 0 && self.pending_reload is None {
      break
    }
    ran += step
    if !self.closed {
      self.rt.drain_microtasks()
      drained_microtasks = true
    } else {
      break
    }
  }
  if !self.closed && !self.rt.is_closed() {
    if !drained_microtasks {
      self.rt.drain_microtasks()
    }
    (self.flush_hook)()
  }
  ran
}

///|
/// Boot a guest bundle across Tier 1 (`.hbc` `mmap` / APK FD / Trailer)
/// or Tier 2 (`StaticUnit` AOT `SHUnitCreator`), recording `payload` as the baseline
/// bundle for subsequent `Session::reload()` calls, then run an initial `Session::tick()`.
pub fn Session::boot_guest(
  self : Session,
  payload : GuestPayload,
) -> @HermesRuntime.Value raise @HermesRuntime.HermesError {
  let res = eval_payload_on(self.rt, payload, true)
  self.last_payload = Some(payload)
  ignore(self.tick())
  res
}

///|
fn Session::validate_reload_target(
  self : Session,
  payload : GuestPayload?,
) -> GuestPayload raise @HermesRuntime.HermesError {
  if self.reloading || self.rt.active_call_depth() > 0 {
    raise InvalidArgument(
      message="cannot synchronously reload session from inside an active guest callback; use Session::request_reload()",
    )
  }
  let target_payload = match payload {
    Some(p) => p
    None =>
      match self.last_payload {
        Some(prev) => prev
        None =>
          raise InvalidArgument(
            message="Session::reload requires a payload when boot_guest has not run yet",
          )
      }
  }
  // Pre-validate named/pointer SHUnit before touching the live VM so typos never tear down `self.rt` or `cdp`.
  match target_payload {
    StaticUnitName(name~) =>
      if !@HermesRuntime.has_sh_unit(name) {
        raise InvalidArgument(message="SHUnit '\{name}' is not registered")
      }
    StaticUnit(creator_ptr~) =>
      if creator_ptr == 0UL {
        raise InvalidArgument(message="null SHUnitCreator")
      }
    _ => ()
  }
  target_payload
}

///|
fn Session::reload_internal(
  self : Session,
  payload : GuestPayload?,
  preserve_globals : ArrayView[String],
  attach_cdp_before_eval : ((@HermesRuntime.Runtime) -> Unit raise @HermesRuntime.HermesError)?,
  on_candidate_abort : (() -> Unit)?,
) -> @HermesRuntime.Value raise @HermesRuntime.HermesError {
  self.rt.check_owner()
  if self.is_closed() {
    raise Closed(message="session is closed")
  }
  let target_payload = self.validate_reload_target(payload)
  self.reloading = true
  defer {
    self.reloading = false
  }

  let target_is_shunit = match target_payload {
    StaticUnit(..) | StaticUnitName(..) => true
    _ => false
  }
  let prev_is_shunit = match self.last_payload {
    Some(StaticUnit(..)) | Some(StaticUnitName(..)) => true
    _ => false
  }
  let close_old_before_eval = target_is_shunit || prev_is_shunit

  // 1. Snapshot JSON-serializable state globals from the current VM before building the successor
  let snapshots : Array[(String, String)] = []
  if preserve_globals.length() > 0 {
    let old_g = self.rt.global()
    for key in preserve_globals {
      if old_g.has(key) {
        let v = old_g.get(key)
        match v.value_type() {
          Undefined | Function | Symbol | External => ()
          _ => {
            let encoded = v.json_stringify() catch { _ => "" }
            if encoded != "" {
              snapshots.push((key, encoded))
            }
          }
        }
      }
    }
  }

  // Static Hermes `SHUnit` carries a module-static `unit_index` (`static_h.h:98-101`) that
  // permits association with only one active `SHRuntime` at a time. When reloading from or to
  // `StaticUnit` / `StaticUnitName`, tear down `old_rt` cleanly FIRST before initializing `new_rt`.
  if close_old_before_eval {
    for h in self.before_reload_hooks {
      h()
    }
    let old_rt = self.rt
    let old_stops = self.stop_hooks
    let old_lazy_stops = self.lazy_stop_hooks
    let old_loaded = self.napi_loaded
    self.rt_close_detached.val = true
    self.queued_tasks.clear()
    while old_lazy_stops.pop() is Some(s) {
      s()
    }
    while old_stops.pop() is Some(s) {
      s()
    }
    for _k, ov in old_loaded {
      ov.release() catch {
        _ => ()
      }
    }
    old_rt.close()

    let new_rt = @HermesRuntime.Runtime::new(config=self.config)
    let new_rows : Map[String, RowCell] = Map([])
    let new_stops : Array[() -> Unit] = []
    let new_lazy_stops : Array[() -> Unit] = []
    let new_loaded : Map[String, @HermesRuntime.Value] = Map([])
    let new_has_napi = self.napi_specs.length() > 0 ||
      self.napi_require_installed

    self.rt = new_rt
    self.rows = new_rows
    self.stop_hooks = new_stops
    self.lazy_stop_hooks = new_lazy_stops
    self.napi_loaded = new_loaded
    self.napi_require_installed = new_has_napi
    self.rt_close_detached = self.attach_rt_close_hook(new_rt)
    if self.wakeup_bridge_installed {
      let wake_ref = self.wakeup_hook
      new_rt.set_wakeup_hook(fn() { (wake_ref.val)() }) catch {
        _ => ()
      }
    }
    if self.console_hook is Some(ch) {
      new_rt.set_console_hook(ch) catch {
        _ => ()
      }
    }

    let boot_val = {
      errdefer {
        while new_lazy_stops.pop() is Some(ls) {
          ls()
        }
        if on_candidate_abort is Some(abort_fn) {
          abort_fn()
        }
      }
      if new_has_napi {
        install_napi_require_on(new_rt, self.napi_specs, new_loaded)
      }
      for hook in self.prepare_runtime_hooks {
        hook(new_rt) catch {
          err => raise error_to_hermes_error(err)
        }
      }
      for item in self.int_specs {
        new_rt.install_integers(item.ns, item.ops, slot=item.slot, item.handler)
        new_stops.push(item.stop)
      }
      for ns in self.cap_order {
        if self.cap_specs.get(ns) is Some(spec) {
          mount_cap_on_rt(
            new_rt,
            self.root_name,
            new_rows,
            new_stops,
            spec.service,
            spec.setup_js,
            spec.stop,
            fn() { () },
            false,
          )
        } else if self.lazy_cap_specs.get(ns) is Some(lspec) {
          arm_lazy_cap_on_rt(
            new_rt,
            self.root_name,
            new_rows,
            new_lazy_stops,
            lspec,
          )
        }
      }
      for gspec in self.lazy_global_specs {
        arm_lazy_global_on_rt(new_rt, new_lazy_stops, gspec)
      }
      if snapshots.length() > 0 {
        let new_g = new_rt.global()
        for pair in snapshots {
          let (k, json_str) = pair
          let parsed = new_rt.json_parse(json_str)
          new_g.set(k, parsed)
        }
      }
      if attach_cdp_before_eval is Some(attach_fn) {
        attach_fn(new_rt)
      }
      let v = eval_payload_on(new_rt, target_payload, true)
      ignore(new_rt.drain_platform_tasks())
      new_rt.drain_microtasks()
      v
    }

    self.last_payload = Some(target_payload)
    self.generation += 1UL
    if self.queued_tasks.length() > 0 || self.pending_reload is Some(_) {
      ignore(self.tick())
    } else if !self.closed {
      (self.flush_hook)()
    }
    return boot_val
  }

  // 2. Build & boot candidate Runtime transactionally BEFORE tearing down the live VM!
  let new_rt = @HermesRuntime.Runtime::new(config=self.config)
  let new_rows : Map[String, RowCell] = Map([])
  let new_stops : Array[() -> Unit] = []
  let new_lazy_stops : Array[() -> Unit] = []
  let new_loaded : Map[String, @HermesRuntime.Value] = Map([])
  let new_has_napi = self.napi_specs.length() > 0 || self.napi_require_installed

  let boot_val = {
    errdefer {
      while new_lazy_stops.pop() is Some(ls) {
        ls()
      }
      if on_candidate_abort is Some(abort_fn) {
        abort_fn()
      }
      for _k, lv in new_loaded {
        lv.release() catch {
          _ => ()
        }
      }
      new_rt.close()
    }
    if new_has_napi {
      install_napi_require_on(new_rt, self.napi_specs, new_loaded)
    }
    if self.console_hook is Some(ch) {
      new_rt.set_console_hook(ch)
    }
    for hook in self.prepare_runtime_hooks {
      hook(new_rt) catch {
        err => raise error_to_hermes_error(err)
      }
    }
    for item in self.int_specs {
      new_rt.install_integers(item.ns, item.ops, slot=item.slot, item.handler)
      new_stops.push(item.stop)
    }
    for ns in self.cap_order {
      if self.cap_specs.get(ns) is Some(spec) {
        mount_cap_on_rt(
          new_rt,
          self.root_name,
          new_rows,
          new_stops,
          spec.service,
          spec.setup_js,
          spec.stop,
          fn() { () },
          false,
        )
      } else if self.lazy_cap_specs.get(ns) is Some(lspec) {
        arm_lazy_cap_on_rt(
          new_rt,
          self.root_name,
          new_rows,
          new_lazy_stops,
          lspec,
        )
      }
    }
    for gspec in self.lazy_global_specs {
      arm_lazy_global_on_rt(new_rt, new_lazy_stops, gspec)
    }
    if snapshots.length() > 0 {
      let new_g = new_rt.global()
      for pair in snapshots {
        let (k, json_str) = pair
        let parsed = new_rt.json_parse(json_str)
        new_g.set(k, parsed)
      }
    }
    if attach_cdp_before_eval is Some(attach_fn) {
      attach_fn(new_rt)
    }
    let v = eval_payload_on(new_rt, target_payload, true)
    ignore(new_rt.drain_platform_tasks())
    new_rt.drain_microtasks()
    v
  }

  // 3. Candidate succeeded! Notify host reload hooks, tear down old VM cleanly, and commit swap.
  for h in self.before_reload_hooks {
    h()
  }
  let old_rt = self.rt
  let old_stops = self.stop_hooks
  let old_lazy_stops = self.lazy_stop_hooks
  let old_loaded = self.napi_loaded
  self.rt_close_detached.val = true

  self.queued_tasks.clear()
  self.rt = new_rt
  self.rows = new_rows
  self.stop_hooks = new_stops
  self.lazy_stop_hooks = new_lazy_stops
  self.napi_loaded = new_loaded
  self.napi_require_installed = new_has_napi
  self.last_payload = Some(target_payload)
  self.generation += 1UL
  self.rt_close_detached = self.attach_rt_close_hook(new_rt)
  if self.wakeup_bridge_installed {
    let wake_ref = self.wakeup_hook
    new_rt.set_wakeup_hook(fn() { (wake_ref.val)() }) catch {
      _ => ()
    }
  }

  while old_lazy_stops.pop() is Some(s) {
    s()
  }
  while old_stops.pop() is Some(s) {
    s()
  }
  for _k, ov in old_loaded {
    ov.release() catch {
      _ => ()
    }
  }
  old_rt.close()

  if self.queued_tasks.length() > 0 || self.pending_reload is Some(_) {
    ignore(self.tick())
  } else if !self.closed {
    (self.flush_hook)()
  }
  boot_val
}

///|
/// Transactionally restart/reload the Hermes VM in place inside this `Session`:
/// - Keeps the same `Session` handle, `flush_hook`, `wakeup_hook`, `before_close`, and
///   automatically replays all registered `CapService`s, `install_integers`, and N-API modules.
/// - Optionally copies JSON-serializable `preserve_globals` (e.g. route/navigation/form state)
///   into the new VM *before* evaluating `payload` (or `last_payload` if `payload` is omitted).
/// - **Prepare-before-swap guarantee**: If `payload` has a syntax error or throws at boot,
///   the candidate VM is discarded and the **existing VM stays 100% live and unharmed**!
pub fn Session::reload(
  self : Session,
  payload? : GuestPayload,
  preserve_globals~ : ArrayView[String] = [],
) -> @HermesRuntime.Value raise @HermesRuntime.HermesError {
  if self.cdp() is Some(live_cdp) {
    match
      self.reload_with_cdp_internal(
        live_cdp,
        self.attached_cdp_on_msg,
        true,
        payload,
        preserve_globals,
        self.attached_cdp_context_id,
      ) {
      Ok((val, nc)) => {
        self.attached_cdp = Some(nc)
        return val
      }
      Err((err, recovered)) => {
        self.attached_cdp = Some(recovered)
        raise err
      }
    }
  }
  self.reload_internal(payload, preserve_globals, None, None)
}

///|
/// Schedule an asynchronous in-place `Session::reload` to execute safely at the start
/// of the next `Session::tick()` once any active guest -> host callback unwinds.
/// Safe to invoke *from inside* a guest JS host capability (e.g. DevTools reload button)!
pub fn Session::request_reload(
  self : Session,
  payload? : GuestPayload,
  preserve_globals~ : ArrayView[String] = [],
) -> Unit {
  if self.is_closed() {
    return
  }
  self.pending_reload = Some({
    payload,
    preserve_globals: preserve_globals.to_owned(),
  })
  (self.wakeup_hook.val)()
}

///|
/// Reload `Session` while seamlessly migrating an active Chrome DevTools `CdpSession`
/// (extracting `CdpState` breakpoints & enabled domains from `cdp` and attaching the
/// successor `CdpSession` to the new `Runtime` *before* evaluating `payload` so boot
/// breakpoints and `Debugger.scriptParsed` events fire without interruption!).
/// If `reload` fails before swap, re-attaches a `CdpSession` with the preserved state
/// onto the surviving `Runtime` before re-raising `(err)`? No — raises `HermesError`
/// after re-hydrating `reattached_out` if needed; for ergonomic functional flow,
/// returns `Result[(@HermesRuntime.Value, @HermesRuntime.CdpSession), (@HermesRuntime.HermesError, @HermesRuntime.CdpSession)]`.
fn Session::reload_with_cdp_internal(
  self : Session,
  cdp : @HermesRuntime.CdpSession,
  on_message : ((String) -> Unit)?,
  force_buffered : Bool,
  payload : GuestPayload?,
  preserve_globals : ArrayView[String],
  context_id : Int32,
) -> Result[
  (@HermesRuntime.Value, @HermesRuntime.CdpSession),
  (@HermesRuntime.HermesError, @HermesRuntime.CdpSession),
] raise @HermesRuntime.HermesError {
  self.rt.check_owner()
  if self.is_closed() {
    raise Closed(message="session is closed")
  }
  if cdp.is_closed() {
    raise Closed(message="CDP session is closed")
  }
  // Check reentrancy (`active_call_depth() > 0`), missing `last_payload`, and unregistered
  // `SHUnit` targets BEFORE extracting state or closing `cdp` so early rejection returns the
  // original live `CdpSession` untouched with zero lost breakpoints or domain state!
  let precheck_err : @HermesRuntime.HermesError? = try {
    ignore(self.validate_reload_target(payload))
    None
  } catch {
    err => Some(err)
  }
  if precheck_err is Some(err) {
    return Err((err, cdp))
  }

  let merged_maps = self.cdp_source_map_urls.copy()
  for k, v in cdp.source_map_urls() {
    merged_maps.set(k, v)
  }
  let auto_hbc = cdp.auto_hbc_source_map() && self.cdp_auto_hbc_map
  let prior_queued = cdp.drain_outbound()
  let saved_state = cdp.extract_state()
  cdp.close()

  let make_next_cdp = fn(
    target_rt : @HermesRuntime.Runtime,
    st_opt : @HermesRuntime.CdpState?,
    carry_outbound : Array[String],
  ) -> @HermesRuntime.CdpSession raise @HermesRuntime.HermesError {
    let created = if force_buffered || on_message is None {
      @HermesRuntime.CdpSession::new_buffered(
        target_rt,
        on_message?,
        context_id~,
        state?=st_opt,
        auto_hbc_source_map=auto_hbc,
        source_map_urls=merged_maps,
      )
    } else {
      guard on_message is Some(cb) else { abort("unreachable") }
      let c = @HermesRuntime.CdpSession::new(
        target_rt,
        cb,
        context_id~,
        state?=st_opt,
      )
      c.set_auto_hbc_source_map(auto_hbc)
      for k, v in merged_maps {
        c.register_source_map_url(k, v)
      }
      c
    }
    if carry_outbound.length() > 0 {
      created.prepend_outbound(carry_outbound)
    }
    created
  }

  let was_attached = self.attached_cdp is Some(_)
  let saved_state_consumed : Ref[Bool] = Ref(false)
  let next_cdp_slot : Ref[@HermesRuntime.CdpSession?] = Ref(None)
  let recovered_state_slot : Ref[@HermesRuntime.CdpState?] = Ref(None)
  try {
    let val = self.reload_internal(
      payload,
      preserve_globals,
      Some(fn(candidate_rt) raise @HermesRuntime.HermesError {
        saved_state_consumed.val = true
        let attached = make_next_cdp(
          candidate_rt,
          Some(saved_state),
          prior_queued,
        )
        next_cdp_slot.val = Some(attached)
        if was_attached {
          // Expose `attached` via `Session::cdp()` / `cdp_handle_command()` immediately so
          // boot-time breakpoints hit *during* `reload()` can be inspected and resumed live!
          self.attached_cdp = Some(attached)
        }
      }),
      Some(fn() {
        if was_attached {
          self.attached_cdp = None
        }
        if next_cdp_slot.val is Some(failed_cdp) {
          next_cdp_slot.val = None
          recovered_state_slot.val = Some(failed_cdp.extract_state()) catch {
            _ => None
          }
          failed_cdp.close()
        }
      }),
    )
    match next_cdp_slot.val {
      Some(nc) => {
        if was_attached {
          self.attached_cdp = Some(nc)
        }
        Ok((val, nc))
      }
      None =>
        raise @HermesRuntime.HermesError::InvalidArgument(
          message="internal error: CdpSession was not created during reload_with_cdp",
        )
    }
  } catch {
    err => {
      let fallback_state = if !saved_state_consumed.val {
        Some(saved_state)
      } else {
        recovered_state_slot.val
      }
      let recovered = make_next_cdp(self.rt, fallback_state, prior_queued)
      if was_attached {
        self.attached_cdp = Some(recovered)
      }
      Err((err, recovered))
    }
  }
}

///|
pub fn Session::reload_with_cdp(
  self : Session,
  cdp : @HermesRuntime.CdpSession,
  on_message : (String) -> Unit,
  payload? : GuestPayload,
  preserve_globals~ : ArrayView[String] = [],
  context_id~ : Int32 = 1,
) -> Result[
  (@HermesRuntime.Value, @HermesRuntime.CdpSession),
  (@HermesRuntime.HermesError, @HermesRuntime.CdpSession),
] raise @HermesRuntime.HermesError {
  let res = self.reload_with_cdp_internal(
    cdp,
    Some(on_message),
    false,
    payload,
    preserve_globals,
    context_id,
  )
  match res {
    Ok((_, nc)) =>
      if self.attached_cdp is Some(_) {
        self.attached_cdp = Some(nc)
        self.attached_cdp_on_msg = Some(on_message)
        self.attached_cdp_context_id = context_id
      }
    Err((_, rc)) =>
      if self.attached_cdp is Some(_) {
        self.attached_cdp = Some(rc)
      }
  }
  res
}

///|
/// Apply an in-place Dev HMR (Hot Module Replacement / Fast Refresh) update inside
/// the *existing* `Runtime` without restarting the VM:
/// - Evaluates `.hbc` patches with **`persistent = false`** so Hermes GC can reclaim
///   superseded module bytecode once old closures are replaced.
/// - Runs `Session::tick()` (`drain_platform_tasks` -> `drain_microtasks` -> `flush_hook`)
///   and optionally runs `collect_garbage(cause="hmr")` when `reclaim_garbage = true`.
/// - If the HMR patch throws, callers can fall back to `Session::reload()` cleanly.
pub fn Session::eval_hmr_patch(
  self : Session,
  payload : GuestPayload,
  reclaim_garbage~ : Bool = false,
) -> @HermesRuntime.Value raise @HermesRuntime.HermesError {
  self.rt.check_owner()
  if self.is_closed() {
    raise Closed(message="session is closed")
  }
  let res = eval_payload_on(self.rt, payload, false)
  ignore(self.tick())
  if reclaim_garbage && !self.is_closed() {
    self.rt.collect_garbage(cause="hmr")
  }
  res
}

///|
/// Apply an in-place Dev HMR UTF-8 JavaScript patch paired with a v3 SourceMap JSON
/// so `CdpSession` (`Debugger.scriptParsed`) and error stacks map directly to edited `.ts`/`.tsx` lines.
pub fn Session::eval_hmr_source_map(
  self : Session,
  source_utf8 : BytesView,
  source_map_utf8 : BytesView,
  source_url~ : String,
  reclaim_garbage~ : Bool = false,
) -> @HermesRuntime.Value raise @HermesRuntime.HermesError {
  self.rt.check_owner()
  if self.is_closed() {
    raise Closed(message="session is closed")
  }
  let res = self.rt.eval_with_source_map(
    source_utf8,
    source_map_utf8,
    source_url~,
  )
  ignore(self.tick())
  if reclaim_garbage && !self.is_closed() {
    self.rt.collect_garbage(cause="hmr")
  }
  res
}

///|
/// Check whether `globalThis[name]` exists and is callable.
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
/// Invoke `globalThis[name]` with a JSON-encoded argument array.
/// Returns `0` when called, `1` when `globalThis[name]` is missing/non-callable, or `-2` when
/// `args_json` is invalid JSON or not an Array. Raises `HermesError` if the guest function throws.
pub fn Session::call_json(
  self : Session,
  name : String,
  args_json : String,
) -> Int32 raise @HermesRuntime.HermesError {
  if self.closed {
    raise Closed(message="session is closed")
  }
  self.rt.call_global_json(name, args_json)
}
