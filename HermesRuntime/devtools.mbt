// Heap Telemetry, Statistical CPU Sampling Profiler, & Folly-Free Chrome DevTools Protocol (`CDPAgent`).

///|
/// Instantaneous Hermes GC & heap telemetry snapshot (`jsi::Instrumentation::getHeapInfo`).
#derive(Eq, Debug)
pub(all) struct HeapInfo {
  allocated_bytes : UInt64
  heap_size_bytes : UInt64
  total_allocated_bytes : UInt64
  peak_allocated_bytes : UInt64
  peak_live_after_gc_bytes : UInt64
  external_bytes : UInt64
  malloc_size_estimate : UInt64
  num_collections : UInt64
}

///|
pub extend HeapInfo with Eq::{equal, not_equal}

///|
pub extend HeapInfo with @debug.Debug::{to_repr}

///|
let persistent_hooks : Array[(() -> Unit)?] = []

///|
let free_persistent_ids : Array[Int] = []

///|
fn alloc_persistent_hook(f : () -> Unit) -> Int {
  match free_persistent_ids.pop() {
    Some(id) => {
      persistent_hooks[id] = Some(f)
      id
    }
    None => {
      let id = persistent_hooks.length()
      persistent_hooks.push(Some(f))
      id
    }
  }
}

///|
fn invoke_persistent_hook(id : Int) -> Unit {
  if id >= 0 && id < persistent_hooks.length() {
    if persistent_hooks[id] is Some(f) {
      f()
    }
  }
}

///|
fn drop_persistent_hook(id : Int) -> Unit {
  if id >= 0 && id < persistent_hooks.length() {
    if persistent_hooks[id] is Some(_) {
      persistent_hooks[id] = None
      free_persistent_ids.push(id)
    }
  }
}

///|
/// Register a thread-safe wakeup notification callback invoked whenever a background
/// `napi_async_work` worker, `napi_threadsafe_function`, Hermes `Worker`, built-in timer,
/// or `CdpSession` enqueues tasks for `Runtime::drain_platform_tasks()`.
pub fn Runtime::set_wakeup_hook(
  self : Runtime,
  hook : () -> Unit,
) -> Unit raise HermesError {
  let id = alloc_persistent_hook(hook)
  let rc = mbt_hermes_set_wakeup_hook(
    self.box,
    id,
    fn(i) { invoke_persistent_hook(i) },
    fn(i) { drop_persistent_hook(i) },
  )
  check_status(self.box, rc)
  keep_alive_rt(self.box)
}

///|
/// Clear all armed built-in `setTimeout` / `setInterval` / `setImmediate` timers on this `Runtime`
/// (ideal for Dev HMR boundary resets without restarting the VM!).
pub fn Runtime::clear_timers(self : Runtime) -> Unit raise HermesError {
  let rc = mbt_hermes_clear_timers(self.box)
  check_status(self.box, rc)
  keep_alive_rt(self.box)
}

///|
/// Severity level of a guest `console.*` call.
#derive(Eq, Debug)
pub(all) enum ConsoleLevel {
  Log
  Info
  Warn
  Error
  Debug
}

///|
pub extend ConsoleLevel with Eq::{equal, not_equal}

///|
pub extend ConsoleLevel with @debug.Debug::{to_repr}

///|
let console_hooks : Array[((ConsoleLevel, String) -> Unit)?] = []

///|
let free_console_ids : Array[Int] = []

///|
fn alloc_console_hook(f : (ConsoleLevel, String) -> Unit) -> Int {
  match free_console_ids.pop() {
    Some(id) => {
      console_hooks[id] = Some(f)
      id
    }
    None => {
      let id = console_hooks.length()
      console_hooks.push(Some(f))
      id
    }
  }
}

///|
fn invoke_console_hook(id : Int, level : Int, u16_ptr : UInt64, u16_len : Int) -> Unit {
  if id >= 0 && id < console_hooks.length() {
    if console_hooks[id] is Some(f) {
      let lv = match level {
        1 => Info
        2 => Warn
        3 => Error
        4 => Debug
        _ => Log
      }
      f(lv, mbt_hermes_string_from_u16_raw(u16_ptr, u16_len))
    }
  }
}

///|
fn drop_console_hook(id : Int) -> Unit {
  if id >= 0 && id < console_hooks.length() {
    if console_hooks[id] is Some(_) {
      console_hooks[id] = None
      free_console_ids.push(id)
    }
  }
}

///|
/// Attach a zero-transcode UTF-16LE sink for built-in `console.{log, info, warn, error, debug, trace}`.
pub fn Runtime::set_console_hook(
  self : Runtime,
  hook : (ConsoleLevel, String) -> Unit,
) -> Unit raise HermesError {
  let id = alloc_console_hook(hook)
  let rc = mbt_hermes_set_console_hook(
    self.box,
    id,
    fn(i, lv, p, n) { invoke_console_hook(i, lv, p, n) },
    fn(i) { drop_console_hook(i) },
  )
  check_status(self.box, rc)
  keep_alive_rt(self.box)
}

///|
/// Thread-safe, cross-Runtime structured-clone payload (`facebook::jsi::Serialized`).
/// - When created without `transfer`, can be deserialized **multiple times** across any
///   number of `Runtime`s / threads!
/// - When created with non-empty `transfer` (e.g. `ArrayBuffer`s), detaches those buffers
///   from the source `Runtime` zero-copy and transfers ownership once into the target `Runtime`!
pub struct SerializedValue {
  priv box : SerializedBox
}

///|
pub fn Runtime::serialize(
  self : Runtime,
  value : Value,
  transfer? : Array[Value] = [],
) -> SerializedValue raise HermesError {
  let n = transfer.length()
  let tr_boxes : FixedArray[ValueBox] = FixedArray::make(
    if n > 0 { n } else { 1 },
    value.box,
  )
  for i in 0..<n {
    tr_boxes[i] = transfer[i].box
  }
  let st : FixedArray[Int] = [0]
  let sbox = mbt_hermes_val_serialize(self.box, value.box, tr_boxes, n, st)
  keep_alive_val(value.box)
  keep_alive_vals(tr_boxes)
  check_status(self.box, st[0])
  keep_alive_rt(self.box)
  { box: sbox }
}

///|
pub fn Runtime::deserialize(
  self : Runtime,
  data : SerializedValue,
) -> Value raise HermesError {
  let st : FixedArray[Int] = [0]
  let vbox = mbt_hermes_val_deserialize(self.box, data.box, st)
  keep_alive_ser(data.box)
  check_status(self.box, st[0])
  keep_alive_rt(self.box)
  { rt: self.box, box: vbox }
}

///|
/// Read structured Hermes heap & GC counters (`include_expensive = true` also walks native `malloc` size estimates).
pub fn Runtime::heap_info(
  self : Runtime,
  include_expensive? : Bool = false,
) -> HeapInfo raise HermesError {
  let fields : FixedArray[UInt64] = [0UL, 0UL, 0UL, 0UL, 0UL, 0UL, 0UL, 0UL]
  let rc = mbt_hermes_heap_info(
    self.box,
    if include_expensive { 1 } else { 0 },
    fields,
  )
  check_status(self.box, rc)
  keep_alive_rt(self.box)
  {
    allocated_bytes: fields[0],
    heap_size_bytes: fields[1],
    total_allocated_bytes: fields[2],
    peak_allocated_bytes: fields[3],
    peak_live_after_gc_bytes: fields[4],
    external_bytes: fields[5],
    malloc_size_estimate: fields[6],
    num_collections: fields[7],
  }
}

///|
/// Return all Hermes `getHeapInfo` counters (including generation pause metrics) serialized as a JSON object string.
pub fn Runtime::heap_info_json(
  self : Runtime,
  include_expensive? : Bool = false,
) -> String raise HermesError {
  let st : FixedArray[Int] = [0]
  let raw = mbt_hermes_heap_info_json(
    self.box,
    if include_expensive { 1 } else { 0 },
    st,
  )
  check_status(self.box, st[0])
  keep_alive_rt(self.box)
  @utf8.decode_lossy(raw[:])
}

///|
/// Write a Chrome DevTools `.heapsnapshot` file directly to disk (requires `-dbg` memory-instrumented slice).
pub fn Runtime::create_heap_snapshot_file(
  self : Runtime,
  path : String,
  capture_numeric? : Bool = false,
) -> Unit raise HermesError {
  let rc = mbt_hermes_heap_snapshot_file(
    self.box,
    @utf8.encode(path),
    if capture_numeric { 1 } else { 0 },
  )
  check_status(self.box, rc)
  keep_alive_rt(self.box)
}

///|
/// Capture a Chrome DevTools `.heapsnapshot` JSON string in memory (requires `-dbg` memory-instrumented slice).
pub fn Runtime::create_heap_snapshot(
  self : Runtime,
  capture_numeric? : Bool = false,
) -> String raise HermesError {
  let st : FixedArray[Int] = [0]
  let raw = mbt_hermes_heap_snapshot_bytes(
    self.box,
    if capture_numeric { 1 } else { 0 },
    st,
  )
  check_status(self.box, st[0])
  keep_alive_rt(self.box)
  @utf8.decode_lossy(raw[:])
}

///|
/// Start Hermes's statistical CPU Sampling Profiler on this runtime (works in release & JIT builds!).
pub fn Runtime::enable_sampling_profiler(
  self : Runtime,
  mean_hz? : Double = 100.0,
) -> Unit raise HermesError {
  let rc = mbt_hermes_sampling_profiler_enable(self.box, mean_hz)
  check_status(self.box, rc)
  keep_alive_rt(self.box)
}

///|
/// Stop the statistical CPU Sampling Profiler and return a Chrome DevTools `Profiler.Profile` (`.cpuprofile`) JSON string.
pub fn Runtime::disable_sampling_profiler_and_dump(
  self : Runtime,
) -> String raise HermesError {
  let st : FixedArray[Int] = [0]
  let raw = mbt_hermes_sampling_profiler_disable_and_dump(self.box, st)
  check_status(self.box, st[0])
  keep_alive_rt(self.box)
  @utf8.decode_lossy(raw[:])
}

///|
let cdp_msg_hooks : Array[((String) -> Unit)?] = []

///|
let free_cdp_msg_ids : Array[Int] = []

///|
fn alloc_cdp_msg_hook(f : (String) -> Unit) -> Int {
  match free_cdp_msg_ids.pop() {
    Some(id) => {
      cdp_msg_hooks[id] = Some(f)
      id
    }
    None => {
      let id = cdp_msg_hooks.length()
      cdp_msg_hooks.push(Some(f))
      id
    }
  }
}

///|
fn invoke_cdp_msg_hook(id : Int, ptr : UInt64, len : Int) -> Unit {
  if id >= 0 && id < cdp_msg_hooks.length() {
    if cdp_msg_hooks[id] is Some(f) {
      let json_bytes = mbt_hermes_bytes_from_raw(ptr, len)
      f(@utf8.decode_lossy(json_bytes[:]))
    }
  }
}

///|
fn drop_cdp_msg_hook(id : Int) -> Unit {
  if id >= 0 && id < cdp_msg_hooks.length() {
    if cdp_msg_hooks[id] is Some(_) {
      cdp_msg_hooks[id] = None
      free_cdp_msg_ids.push(id)
    }
  }
}

///|
/// Serializable CDP session state (`facebook::hermes::cdp::State`) preserving breakpoints
/// and enabled domains across hot-reload `Runtime` recreation.
pub struct CdpState {
  priv box : CdpStateBox
}

///|
/// Zero-socket, Folly-free in-memory Chrome DevTools Protocol (`CDPAgent`) session
/// supporting the standard `Runtime`, `Debugger`, `Profiler`, and `HeapProfiler` domains.
///
/// Requires linking a `-dbg` slice (`HERMES_DEBUGGER=1`); raises `HermesError::Unsupported`
/// on release slices.
pub struct CdpSession {
  priv rt : RuntimeBox
  priv box : CdpBox
}

///|
/// Attach an in-memory `CDPAgent` to `rt`. Outbound CDP JSON responses and events are
/// delivered to `on_message`. Automatically triggers both `rt`'s wakeup hook (idle loop)
/// and `AsyncDebuggerAPI::triggerInterrupt_TS` (when paused inside a breakpoint!).
pub fn CdpSession::new(
  rt : Runtime,
  on_message : (String) -> Unit,
  context_id? : Int = 1,
  state? : CdpState,
  auto_enable_domains? : Bool = true,
) -> CdpSession raise HermesError {
  let cb_id = alloc_cdp_msg_hook(on_message)
  let st : FixedArray[Int] = [0]
  let dummy_state_st : FixedArray[Int] = [0]
  let (st_box, has_st) = match state {
    Some(s) => (s.box, 1)
    None => {
      // Obtain an empty CdpStateShell placeholder without allocating native state
      let empty = mbt_hermes_cdp_extract_state_null_helper(rt.box, dummy_state_st)
      (empty, 0)
    }
  }
  let cbox = mbt_hermes_cdp_new(
    rt.box,
    context_id,
    st_box,
    has_st,
    cb_id,
    fn(id, ptr, len) { invoke_cdp_msg_hook(id, ptr, len) },
    fn(id) { drop_cdp_msg_hook(id) },
    st,
  )
  if state is Some(s) {
    keep_alive_cdp_state(s.box)
  }
  check_status(rt.box, st[0])
  keep_alive_rt(rt.box)
  let sess : CdpSession = { rt: rt.box, box: cbox }
  if auto_enable_domains {
    sess.enable_runtime_domain()
    sess.enable_debugger_domain()
    ignore(sess.service_tasks())
  }
  sess
}

///|
fn mbt_hermes_cdp_extract_state_null_helper(
  _rt : RuntimeBox,
  st : FixedArray[Int],
) -> CdpStateBox {
  // Extracting from a closed dummy returns a safe NULL-wrapped CdpStateBox
  let null_cdp = mbt_hermes_cdp_null_box()
  let res = mbt_hermes_cdp_extract_state(null_cdp, st)
  keep_alive_cdp(null_cdp)
  res
}

///|
extern "C" fn mbt_hermes_cdp_null_box() -> CdpBox = "mbt_hermes_cdp_null_box"

///|
/// Feed a UTF-8 RFC-8259 CDP command JSON object (e.g. `{"id":1,"method":"Runtime.evaluate",...}`)
/// into the agent. Safe to call from any thread!
pub fn CdpSession::handle_command(
  self : CdpSession,
  json : String,
) -> Unit raise HermesError {
  let rc = mbt_hermes_cdp_handle_command(self.box, @utf8.encode(json))
  keep_alive_cdp(self.box)
  if rc != 0 {
    raise status_to_error(rc, "CDP handle_command failed")
  }
}

///|
pub fn CdpSession::enable_runtime_domain(self : CdpSession) -> Unit raise HermesError {
  let rc = mbt_hermes_cdp_enable_runtime(self.box)
  keep_alive_cdp(self.box)
  if rc != 0 {
    raise status_to_error(rc, "CDP enable_runtime_domain failed")
  }
}

///|
pub fn CdpSession::enable_debugger_domain(self : CdpSession) -> Unit raise HermesError {
  let rc = mbt_hermes_cdp_enable_debugger(self.box)
  keep_alive_cdp(self.box)
  if rc != 0 {
    raise status_to_error(rc, "CDP enable_debugger_domain failed")
  }
}

///|
/// Drain queued CDP runtime tasks on the owner thread (`Runtime::drain_platform_tasks`
/// and `HostSession::Session::tick` also service this automatically).
pub fn CdpSession::service_tasks(self : CdpSession) -> Int raise HermesError {
  let st : FixedArray[Int] = [0]
  let ran = mbt_hermes_cdp_service_tasks(self.box, st)
  keep_alive_cdp(self.box)
  check_status(self.rt, st[0])
  ran
}

///|
/// Extract persistent `CdpState` (active breakpoints & domain settings) before hot-reloading a `Runtime`.
pub fn CdpSession::extract_state(self : CdpSession) -> CdpState raise HermesError {
  let st : FixedArray[Int] = [0]
  let sbox = mbt_hermes_cdp_extract_state(self.box, st)
  keep_alive_cdp(self.box)
  if st[0] != 0 {
    raise status_to_error(st[0], "CDP extract_state failed")
  }
  { box: sbox }
}

///|
pub fn CdpSession::is_closed(self : CdpSession) -> Bool {
  let b = mbt_hermes_cdp_is_closed(self.box) != 0
  keep_alive_cdp(self.box)
  b
}

///|
pub fn CdpSession::close(self : CdpSession) -> Unit {
  mbt_hermes_cdp_close(self.box)
  keep_alive_cdp(self.box)
}
