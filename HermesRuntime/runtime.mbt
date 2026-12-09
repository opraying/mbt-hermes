///|
/// Hermes VM configuration options.
///
/// On platforms compiled without baseline JIT (`ios`, `visionos`, `watchos`),
/// `enable_jit = true` is safely ignored by the VM.
/// Policy controlling when Hermes GC returns unused virtual pages to the OS.
#derive(Eq, Debug)
pub(all) enum ReleaseUnusedMode {
  /// Return unused old-generation pages on full collections (recommended default).
  Old
  /// Never release unused pages back to the OS.
  None
  /// Release both old- and young-generation unused pages on full collections.
  YoungOnFull
  /// Aggressively release unused pages on every young- and old-generation collection.
  YoungAlways
}

///|
pub extend ReleaseUnusedMode with Eq::{equal, not_equal}

///|
pub extend ReleaseUnusedMode with @debug.Debug::{to_repr}

///|
fn release_unused_code(mode : ReleaseUnusedMode) -> UInt32 {
  match mode {
    Old => 0U
    None => 1U
    YoungOnFull => 2U
    YoungAlways => 3U
  }
}

///|
/// Hermes VM configuration options.
///
/// On platforms compiled without baseline JIT (`ios`, `visionos`, `watchos`),
/// `enable_jit = true` is safely ignored by the VM.
#derive(Eq, Debug)
pub(all) struct Config {
  enable_jit : Bool
  jit_threshold : UInt32
  enable_async_generators : Bool
  enable_microtask_queue : Bool
  enable_block_scoping : Bool
  init_heap_bytes : UInt64
  max_heap_bytes : UInt64
  jit_memory_limit_bytes : UInt64
  release_unused : ReleaseUnusedMode
  hardened : Bool
  enable_eval : Bool
  bytecode_warmup_percent : UInt32
}

///|
pub extend Config with Eq::{equal, not_equal}

///|
pub extend Config with @debug.Debug::{to_repr}

///|
pub impl Show for Config with fn output(self, logger) {
  logger.write_string(
    "Config(enable_jit=\{self.enable_jit}, jit_threshold=\{self.jit_threshold}, max_heap_bytes=\{self.max_heap_bytes}, hardened=\{self.hardened})",
  )
}

///|
pub extend Config with Show::{output, to_string}

///|
/// Default production configuration (JIT enabled when compiled in, 32 MiB initial / 512 MiB max heap).
pub fn Config::default() -> Config {
  {
    enable_jit: true,
    jit_threshold: 32U,
    enable_async_generators: true,
    enable_microtask_queue: true,
    enable_block_scoping: true,
    init_heap_bytes: 33554432UL,
    max_heap_bytes: 536870912UL,
    jit_memory_limit_bytes: 33554432UL,
    release_unused: Old,
    hardened: false,
    enable_eval: true,
    bytecode_warmup_percent: 0U,
  }
}

///|
/// Compact memory profile suitable for constrained devices such as Apple watchOS (4 MiB initial / 48 MiB max heap, JIT off).
pub fn Config::watchos() -> Config {
  {
    enable_jit: false,
    jit_threshold: 0U,
    enable_async_generators: true,
    enable_microtask_queue: true,
    enable_block_scoping: true,
    init_heap_bytes: 4194304UL,
    max_heap_bytes: 50331648UL,
    jit_memory_limit_bytes: 0UL,
    release_unused: YoungOnFull,
    hardened: false,
    enable_eval: true,
    bytecode_warmup_percent: 0U,
  }
}

///|
/// Security-hardened profile for untrusted third-party scripts (`eval`/`Function` and `Proxy` disabled, JIT off).
pub fn Config::hardened(max_heap_bytes~ : UInt64 = 67108864UL) -> Config {
  {
    enable_jit: false,
    jit_threshold: 0U,
    enable_async_generators: false,
    enable_microtask_queue: true,
    enable_block_scoping: true,
    init_heap_bytes: 8388608UL,
    max_heap_bytes,
    jit_memory_limit_bytes: 0UL,
    release_unused: Old,
    hardened: true,
    enable_eval: false,
    bytecode_warmup_percent: 0U,
  }
}

///|
/// Owned Hermes JavaScript / TypeScript / HBC / Static-Hermes VM instance.
///
/// Managed by MoonBit Perceus RC via `moonbit_make_external_object`, with
/// deterministic `Runtime::close()` for immediate VM teardown.
struct Runtime(RuntimeBox)

///|
/// Precompiled Hermes Bytecode (`.hbc`) buffer with atomic reference counting
/// so multiple `eval_bytecode` runs share the buffer zero-copy.
struct Bytecode(HbcBox)

///|
/// Return the pure-C99 ABI version of the linked `hermes-kit`.
pub fn abi_version() -> UInt32 {
  mbt_hermes_abi_version()
}

///|
/// Return the plain-C11 `_Static_assert` struct probe size (`sizeof(hk_config) == 64`).
pub fn c_abi_probe_size() -> Int32 {
  mbt_hermes_c_abi_probe_size()
}

///|
/// Return the Hermes Bytecode (`.hbc`) format version supported by this kit.
pub fn hbc_bytecode_version() -> UInt32 {
  mbt_hermes_hbc_version()
}

///|
/// Return `true` if baseline native JIT (`arm64` / `x86_64` SysV) is compiled into the linked kit.
pub fn is_jit_available() -> Bool {
  mbt_hermes_jit_compiled_in() != 0
}

///|
/// Return `true` if Chrome DevTools Protocol (`CDPAgent` + `HERMES_ENABLE_DEBUGGER`)
/// is compiled into the linked kit (`-dbg` / `HERMES_DEBUGGER=1` slice).
pub fn is_debugger_available() -> Bool {
  mbt_hermes_debugger_compiled_in() != 0
}

///|
/// Return `true` if Hermes's statistical CPU Sampling Profiler is available on this platform.
pub fn is_sampling_profiler_available() -> Bool {
  mbt_hermes_sampling_profiler_compiled_in() != 0
}

///|
fn check_status(rt : RuntimeBox, rc : Int32) -> Unit raise HermesError {
  if rc != 0 {
    let code = if mbt_hermes_last_error_code(rt) != 0 {
      mbt_hermes_last_error_code(rt)
    } else {
      rc
    }
    let msg = mbt_hermes_last_error_string(rt)
    keep_alive_rt(rt)
    raise status_to_error(
      code,
      if msg == "" {
        "Hermes status \{rc}"
      } else {
        msg
      },
    )
  }
}

///|
fn eval_flags(
  typescript : Bool,
  strict : Bool,
  optimize : Bool,
  async_break : Bool,
) -> UInt32 {
  let mut f = 0U
  if typescript {
    f = f | 1U
  }
  if strict {
    f = f | 2U
  }
  if optimize {
    f = f | 4U
  }
  if async_break {
    f = f | 8U
  }
  f
}

///|
/// Create a new isolated Hermes VM + Node-API v10 environment on the calling thread.
pub fn Runtime::new(
  config~ : Config = Config::default(),
) -> Runtime raise HermesError {
  let box = mbt_hermes_runtime_new(
    if config.enable_jit {
      1
    } else {
      0
    },
    config.jit_threshold,
    if config.enable_async_generators {
      1
    } else {
      0
    },
    if config.enable_microtask_queue {
      1
    } else {
      0
    },
    if config.enable_block_scoping {
      1
    } else {
      0
    },
    config.init_heap_bytes,
    config.max_heap_bytes,
    config.jit_memory_limit_bytes,
    release_unused_code(config.release_unused),
    if config.hardened {
      1
    } else {
      0
    },
    if config.enable_eval {
      1
    } else {
      0
    },
    config.bytecode_warmup_percent,
  )
  if mbt_hermes_runtime_valid(box) == 0 {
    raise OutOfMemory(message="failed to initialize Hermes runtime")
  }
  Runtime(box)
}

///|
/// Deterministically destroy the Hermes VM and invalidate all live `Value` handles.
/// Safe to call multiple times (idempotent).
pub fn Runtime::close(self : Runtime) -> Unit {
  mbt_hermes_runtime_close(self.0)
  keep_alive_rt(self.0)
}

///|
pub fn Runtime::is_closed(self : Runtime) -> Bool {
  let closed = mbt_hermes_runtime_is_closed(self.0) != 0
  keep_alive_rt(self.0)
  closed
}

///|
/// Current JS <-> Host reentrancy depth (`> 0` while executing inside `eval`, `call`,
/// `drain_microtasks`, or a guest -> MoonBit host callback). Synchronous VM replacement
/// (`Session::reload`) checks `active_call_depth() == 0` so a guest never destroys its own active stack.
pub fn Runtime::active_call_depth(self : Runtime) -> Int32 {
  let d = mbt_hermes_active_calls(self.0)
  keep_alive_rt(self.0)
  d
}

///|
/// Return the underlying Node-API `napi_env` pointer (`0UL` if closed) so
/// native C / Swift / JNI bridges can attach directly to this VM.
pub fn Runtime::raw_napi_env(self : Runtime) -> UInt64 {
  let p = mbt_hermes_raw_napi_env(self.0)
  keep_alive_rt(self.0)
  p
}

///|
/// Verify the caller is on the thread that created this `Runtime`.
pub fn Runtime::check_owner(self : Runtime) -> Unit raise HermesError {
  defer keep_alive_rt(self.0)
  let rc = mbt_hermes_runtime_check_owner(self.0)
  if rc != 0 {
    raise status_to_error(rc, "Hermes runtime accessed from non-owner thread")
  }
}

///|
/// Drain queued Promise microtasks. Pass `-1` (default) to drain until empty.
pub fn Runtime::drain_microtasks(
  self : Runtime,
  max_hint~ : Int32 = -1,
) -> Unit raise HermesError {
  defer keep_alive_rt(self.0)
  let rc = mbt_hermes_drain_microtasks(self.0, max_hint)
  check_status(self.0, rc)
}

///|
/// Drain main-thread tasks queued by Node-API `napi_async_work`, `napi_threadsafe_function`,
/// Hermes `IEventLoopControl` (`Worker` / idle GC), and attached `CdpSession` tasks.
pub fn Runtime::drain_platform_tasks(
  self : Runtime,
  max_tasks~ : Int32 = 1024,
) -> Int32 raise HermesError {
  defer keep_alive_rt(self.0)
  let ran = mbt_hermes_drain_platform_tasks(self.0, max_tasks)
  check_status(self.0, mbt_hermes_last_status(self.0))
  ran
}

///|
/// Return `true` if background `napi_async_work` items, referenced `napi_threadsafe_function`s,
/// or Hermes `Worker` task sources are currently active or waiting to be drained.
pub fn Runtime::has_pending_async_work(self : Runtime) -> Bool {
  defer keep_alive_rt(self.0)
  mbt_hermes_has_pending_async_work(self.0) != 0
}

///|
/// Request a full synchronous garbage collection cycle inside the Hermes VM.
pub fn Runtime::collect_garbage(
  self : Runtime,
  cause~ : String = "explicit",
) -> Unit raise HermesError {
  defer keep_alive_rt(self.0)
  let rc = if cause == "explicit" {
    mbt_hermes_collect_garbage(self.0)
  } else {
    mbt_hermes_collect_garbage_cause(self.0, @utf8.encode(cause))
  }
  check_status(self.0, rc)
}

///|
/// Register this runtime with Hermes's background execution time-limit watcher.
pub fn Runtime::watch_time_limit(self : Runtime, timeout_ms : UInt32) -> Unit {
  defer keep_alive_rt(self.0)
  mbt_hermes_watch_time_limit(self.0, timeout_ms)
}

///|
pub fn Runtime::unwatch_time_limit(self : Runtime) -> Unit {
  defer keep_alive_rt(self.0)
  mbt_hermes_unwatch_time_limit(self.0)
}

///|
/// Run `f` under a temporary execution `timeout_ms` limit (`watch_time_limit` + `defer unwatch_time_limit`).
pub fn[R] Runtime::with_time_limit(
  self : Runtime,
  timeout_ms : UInt32,
  f : () -> R raise?,
) -> R raise? {
  self.watch_time_limit(timeout_ms)
  defer self.unwatch_time_limit()
  f()
}

///|
/// Thread-safe asynchronous execution interrupt trigger (`IHermes::asyncTriggerTimeout`).
pub fn Runtime::trigger_async_timeout(self : Runtime) -> Unit {
  defer keep_alive_rt(self.0)
  mbt_hermes_trigger_async_timeout(self.0)
}

///|
/// Cancel a pending, not-yet-observed `trigger_async_timeout()` on the owner thread
/// (`ICancelAsyncTimeout::asyncCancelTimeout`, analogous to V8 `CancelTerminateExecution`).
pub fn Runtime::cancel_async_timeout(self : Runtime) -> Bool raise HermesError {
  defer keep_alive_rt(self.0)
  let c = mbt_hermes_cancel_async_timeout(self.0)
  check_status(self.0, mbt_hermes_last_status(self.0))
  c != 0
}

///|
/// Invalidate Hermes's cached local timezone offset after an OS timezone or DST change.
pub fn Runtime::reset_timezone_cache(self : Runtime) -> Unit {
  defer keep_alive_rt(self.0)
  mbt_hermes_reset_timezone_cache(self.0)
}

///|
/// Number of currently live, un-released `Value` handles rooted in this `Runtime`.
pub fn Runtime::live_value_count(self : Runtime) -> UInt64 {
  defer keep_alive_rt(self.0)
  mbt_hermes_live_values(self.0)
}

///|
/// Compile JavaScript or TypeScript source into reusable `.hbc` Hermes Bytecode in-process.
pub fn Runtime::compile_bytecode(
  self : Runtime,
  source : String,
  source_url~ : String = "<eval>",
  typescript~ : Bool = false,
  strict~ : Bool = false,
  optimize~ : Bool = true,
  async_break~ : Bool = false,
) -> Bytecode raise HermesError {
  let src_bytes = @utf8.encode(source)
  let url_bytes = @utf8.encode(source_url)
  let flags = eval_flags(typescript, strict, optimize, async_break)
  defer keep_alive_rt(self.0)
  let hbc = mbt_hermes_compile_hbc(self.0, src_bytes, url_bytes, flags)
  check_status(self.0, mbt_hermes_last_status(self.0))
  Bytecode(hbc)
}

///|
/// Wrap raw `.hbc` bytes (e.g. produced offline by `hermesc -emit-binary`) zero-copy as a `Bytecode` buffer.
pub fn Bytecode::from_bytes(bytes : Bytes) -> Bytecode {
  Bytecode(mbt_hermes_hbc_from_bytes(bytes))
}

///|
/// Wrap a `.hbc` `BytesView` slice (e.g. a bytecode section inside a multi-section bundle)
/// without slicing into a separate `Bytes` allocation. When `view.start_offset()` is 8-byte aligned
/// on a release slice, `view.data()` is pinned zero-copy via Perceus RC until Hermes releases it.
pub fn Bytecode::from_bytes_view(view : BytesView) -> Bytecode {
  Bytecode(
    mbt_hermes_hbc_from_bytes_slice(
      view.data(),
      view.start_offset(),
      view.length(),
    ),
  )
}

///|
/// Check whether `view` begins with a valid Hermes `.hbc` bytecode header (`IHermesRootAPI::isHermesBytecode`).
pub fn Bytecode::is_bytecode(view : BytesView) -> Bool {
  mbt_hermes_is_hbc_slice(view.data(), view.start_offset(), view.length()) != 0
}

///|
/// Perform extensive header, version, and structure sanity checks on `.hbc` bytes before execution
/// (`IHermesRootAPI::hermesBytecodeSanityCheck`), returning `Err(reason)` when invalid.
pub fn Bytecode::sanity_check(view : BytesView) -> Result[Unit, String] {
  let err_bytes = mbt_hermes_hbc_sanity_check_slice(
    view.data(),
    view.start_offset(),
    view.length(),
  )
  if mbt_hermes_tls_aux_status() != 0 {
    Ok(())
  } else {
    Err(@utf8.decode_lossy(err_bytes[:]))
  }
}

///|
/// Advise the OS virtual-memory subsystem (`madvise`) to prefetch critical `.hbc` pages
/// ahead of cold-start evaluation (`IHermesRootAPI::prefetchHermesBytecode`).
pub fn Bytecode::prefetch(view : BytesView) -> Unit {
  mbt_hermes_prefetch_hbc_slice(view.data(), view.start_offset(), view.length())
}

///|
/// Return the trailing metadata epilogue slice appended to a valid `.hbc` buffer
/// (`IHermesRootAPI::getBytecodeEpilogue`), or an empty view if none is present.
pub fn Bytecode::epilogue(view : BytesView) -> BytesView raise HermesError {
  let packed = mbt_hermes_hbc_epilogue_slice(
    view.data(),
    view.start_offset(),
    view.length(),
  )
  if packed < 0L {
    let rc = mbt_hermes_tls_aux_status()
    raise status_to_error(
      rc, "invalid Hermes bytecode buffer when reading epilogue",
    )
  }
  let ep_off = (packed >> 32).to_int()
  let ep_len = (packed & 0xFFFF_FFFFL).to_int()
  if ep_len <= 0 {
    return b""[:]
  }
  view.data()[ep_off:ep_off + ep_len]
}

///|
/// Copy the `.hbc` bytecode payload into a MoonBit `Bytes` buffer.
pub fn Bytecode::to_bytes(self : Bytecode) -> Bytes {
  mbt_hermes_hbc_to_bytes(self.0)
}

///|
/// Size in bytes of the `.hbc` bytecode payload.
pub fn Bytecode::byte_length(self : Bytecode) -> Int32 {
  mbt_hermes_hbc_size(self.0)
}

///|
/// Write the `.hbc` bytecode payload directly to a file path on disk.
pub fn Bytecode::save_to_file(
  self : Bytecode,
  path : String,
) -> Unit raise HermesError {
  defer keep_alive_hbc(self.0)
  let rc = mbt_hermes_hbc_write_file(self.0, @utf8.encode(path))
  if rc != 0 {
    raise InvalidArgument(message="failed to write bytecode file: \{path}")
  }
}

///|
/// Evaluate JavaScript or TypeScript source code directly (`typescript = true` strips TS types natively in Hermes).
pub fn Runtime::eval(
  self : Runtime,
  source : String,
  source_url~ : String = "<eval>",
  typescript~ : Bool = false,
  strict~ : Bool = false,
) -> Value raise HermesError {
  let src_bytes = @utf8.encode(source)
  let url_bytes = @utf8.encode(source_url)
  let flags = eval_flags(typescript, strict, false, false)
  defer keep_alive_rt(self.0)
  let vbox = mbt_hermes_eval_utf8(self.0, src_bytes, url_bytes, flags)
  check_status(self.0, mbt_hermes_last_status(self.0))
  { rt: self.0, box: vbox, }
}

///|
/// Evaluate a UTF-8 JavaScript or TypeScript `BytesView` slice directly
/// with zero `Bytes` copy and zero UTF-8 -> UTF-16 `String` -> UTF-8 double transcoding.
pub fn Runtime::eval_utf8_bytes(
  self : Runtime,
  source_utf8 : BytesView,
  source_url~ : String = "<eval>",
  typescript~ : Bool = false,
  strict~ : Bool = false,
) -> Value raise HermesError {
  let url_bytes = @utf8.encode(source_url)
  let flags = eval_flags(typescript, strict, false, false)
  let data = source_utf8.data()
  defer keep_alive_rt(self.0)
  defer keep_alive_bytes(data)
  let vbox = mbt_hermes_eval_utf8_slice(
    self.0,
    data,
    source_utf8.start_offset(),
    source_utf8.length(),
    url_bytes,
    flags,
  )
  check_status(self.0, mbt_hermes_last_status(self.0))
  { rt: self.0, box: vbox, }
}

///|
/// Compile a plain-JS or TypeScript (`typescript = true`) module body into a scoped
/// JS factory function `(module, exports, require, hot) => void` with **zero line-number shift**
/// (line `2..N` matches the file on disk 1:1, trailing `//` comments are safe, and Hermes marks
/// source-compiled `RuntimeModule`s non-persistent so superseded HMR factories are GC-reclaimed!).
///
/// Isolating module bodies inside a factory function avoids ES6 global lexical `let`/`const`/`class`
/// redeclaration `SyntaxError`s across repeated pure-JS HMR updates in the same VM, and works even
/// when guest `eval`/`new Function` is disabled (`Config::hardened()`).
pub fn Runtime::compile_module_function_utf8(
  self : Runtime,
  source_utf8 : BytesView,
  source_url~ : String = "<module>",
  typescript~ : Bool = false,
  strict~ : Bool = true,
) -> Value raise HermesError {
  let flags = eval_flags(typescript, strict, false, false)
  defer keep_alive_rt(self.0)
  let vbox = mbt_hermes_compile_module_func_slice(
    self.0,
    source_utf8.data(),
    source_utf8.start_offset(),
    source_utf8.length(),
    @utf8.encode(source_url),
    flags,
  )
  check_status(self.0, mbt_hermes_last_status(self.0))
  { rt: self.0, box: vbox, }
}

///|
/// `String` convenience wrapper around `Runtime::compile_module_function_utf8`.
pub fn Runtime::compile_module_function(
  self : Runtime,
  source : String,
  source_url~ : String = "<module>",
  typescript~ : Bool = false,
  strict~ : Bool = true,
) -> Value raise HermesError {
  let src_bytes = @utf8.encode(source)
  self.compile_module_function_utf8(
    src_bytes[:],
    source_url~,
    typescript~,
    strict~,
  )
}

///|
/// Evaluate UTF-8 JavaScript alongside a v3 SourceMap JSON buffer so stack traces and
/// `CdpSession` debugger coordinates map directly back to original source lines.
pub fn Runtime::eval_with_source_map(
  self : Runtime,
  source_utf8 : BytesView,
  source_map_utf8 : BytesView,
  source_url~ : String = "<eval>",
) -> Value raise HermesError {
  defer keep_alive_rt(self.0)
  let vbox = mbt_hermes_eval_utf8_with_source_map(
    self.0,
    source_utf8.data(),
    source_utf8.start_offset(),
    source_utf8.length(),
    source_map_utf8.data(),
    source_map_utf8.start_offset(),
    source_map_utf8.length(),
    @utf8.encode(source_url),
  )
  check_status(self.0, mbt_hermes_last_status(self.0))
  { rt: self.0, box: vbox, }
}

///|
/// Execute precompiled `.hbc` bytecode zero-copy without reparsing JS/TS source.
pub fn Runtime::eval_bytecode(
  self : Runtime,
  bytecode : Bytecode,
  source_url~ : String = "<bytecode>",
  persistent~ : Bool = true,
) -> Value raise HermesError {
  let url_bytes = @utf8.encode(source_url)
  defer keep_alive_rt(self.0)
  defer keep_alive_hbc(bytecode.0)
  let vbox = mbt_hermes_eval_hbc(
    self.0,
    bytecode.0,
    url_bytes,
    if persistent {
      1
    } else {
      0
    },
  )
  check_status(self.0, mbt_hermes_last_status(self.0))
  { rt: self.0, box: vbox, }
}

///|
/// Execute a `.hbc` `BytesView` slice directly without copying into an intermediate `Bytes` buffer.
pub fn Runtime::eval_bytecode_view(
  self : Runtime,
  view : BytesView,
  source_url~ : String = "<bytecode>",
  persistent~ : Bool = true,
) -> Value raise HermesError {
  let url_bytes = @utf8.encode(source_url)
  defer keep_alive_rt(self.0)
  let vbox = mbt_hermes_eval_hbc_bytes_slice(
    self.0,
    view.data(),
    view.start_offset(),
    view.length(),
    url_bytes,
    if persistent {
      1
    } else {
      0
    },
  )
  check_status(self.0, mbt_hermes_last_status(self.0))
  { rt: self.0, box: vbox, }
}

///|
/// Memory-map (`mmap`) an `.hbc` file read-only and execute it zero-copy.
/// Useful on mobile (`ios`, `watchos`, `visionos`, `android`) so bytecode pages stay clean/pageable.
pub fn Runtime::eval_bytecode_file_mmap(
  self : Runtime,
  path : String,
  source_url~ : String = "",
) -> Value raise HermesError {
  let path_bytes = @utf8.encode(path)
  let actual_url = if source_url == "" { path } else { source_url }
  let url_bytes = @utf8.encode(actual_url)
  defer keep_alive_rt(self.0)
  let vbox = mbt_hermes_eval_hbc_file_mmap(self.0, path_bytes, url_bytes)
  check_status(self.0, mbt_hermes_last_status(self.0))
  { rt: self.0, box: vbox, }
}

///|
/// Invoke `globalThis[name]` with a JSON-encoded argument array in a single C FFI call
/// without allocating intermediate MoonBit `Value` handles.
/// Returns `0` when called, `1` when `globalThis[name]` is missing or non-callable,
/// or `-2` when `args_json` is invalid JSON or not an Array.
pub fn Runtime::call_global_json(
  self : Runtime,
  name : String,
  args_json : String,
) -> Int32 raise HermesError {
  defer keep_alive_rt(self.0)
  let code = mbt_hermes_call_global_json(self.0, name, args_json)
  check_status(self.0, mbt_hermes_last_status(self.0))
  code
}

///|
/// Register a Static Hermes (`shermes -emit-c`) `SHUnitCreator` function pointer under `name`
/// in the process-wide thread-safe `SHUnit` registry (mirroring C `MBT_HERMES_EXPORT_SH_UNIT`).
pub fn register_sh_unit_ptr(name : String, creator_addr : UInt64) -> Unit {
  if name != "" && creator_addr != 0UL {
    mbt_hermes_register_sh_unit_utf8(@utf8.encode(name), creator_addr)
  }
}

///|
/// Return `true` if a Static Hermes AOT `SHUnit` is registered under `name`.
pub fn has_sh_unit(name : String) -> Bool {
  if name == "" {
    false
  } else {
    mbt_hermes_has_sh_unit_utf8(@utf8.encode(name)) != 0
  }
}

///|
/// Snapshot the names of all currently registered Static Hermes AOT `SHUnit`s in registration order.
pub fn registered_sh_units() -> Array[String] {
  let count = mbt_hermes_sh_unit_count()
  let out : Array[String] = []
  for i in 0..<count {
    let raw = mbt_hermes_sh_unit_name_at(i)
    if raw.length() > 0 {
      out.push(@utf8.decode_lossy(raw[:]))
    }
  }
  out
}

///|
/// Initialize and execute a Static Hermes (`shermes -emit-c`) AOT native unit (`SHUnitCreator` function pointer).
/// Provides native C execution speed on JIT-less platforms (`iOS`, `visionOS`, `watchOS`).
pub fn Runtime::eval_sh_unit_ptr(
  self : Runtime,
  creator_addr : UInt64,
) -> Value raise HermesError {
  defer keep_alive_rt(self.0)
  let vbox = mbt_hermes_eval_sh_unit_ptr(self.0, creator_addr)
  check_status(self.0, mbt_hermes_last_status(self.0))
  { rt: self.0, box: vbox, }
}

///|
/// Initialize and execute a named Static Hermes AOT `SHUnit` registered via
/// `MBT_HERMES_EXPORT_SH_UNIT(name)` or `register_sh_unit_ptr(name, ptr)`.
pub fn Runtime::eval_sh_unit(
  self : Runtime,
  name : String,
) -> Value raise HermesError {
  if !has_sh_unit(name) {
    raise InvalidArgument(message="SHUnit '\{name}' is not registered")
  }
  defer keep_alive_rt(self.0)
  let vbox = mbt_hermes_eval_sh_unit_utf8(self.0, @utf8.encode(name))
  check_status(self.0, mbt_hermes_last_status(self.0))
  { rt: self.0, box: vbox, }
}

///|
/// Register a pure-C wakeup callback (`void (*fn)(void *user_data)`) directly with
/// `hermes-kit` without acquiring a MoonBit GIL source (`g_gil_sources` stays 0).
///
/// SAFETY:
/// - `fn_ptr` MUST be a pure C/OS wakeup function (e.g. `CFRunLoopWakeUp`,
///   `eventfd`, `PostMessage`, `ALooper_wake`) that NEVER touches the MoonBit heap
///   or invokes any MoonBit closure.
/// - Set the wakeup handler ONCE before starting any timers/background work, and
///   do NOT replace it while external threads may call `notify_runtime_wakeup`
///   (in 0.1.8, `notify_runtime_wakeup` invokes the copied function pointer outside
///   the kit wake mutex; in-flight reference counting lands in 0.1.9).
/// - Retain `user_data` (e.g. OS waker handle) BEFORE calling `set_wakeup_raw`, and
///   only release it AFTER `Runtime::close()` returns.
pub fn Runtime::set_wakeup_raw(
  self : Runtime,
  fn_ptr : UInt64,
  user_data : UInt64,
) -> Unit raise HermesError {
  defer keep_alive_rt(self.0)
  let rc = mbt_hermes_set_wakeup_raw(self.0, fn_ptr, user_data)
  if rc != 0 {
    check_status(self.0, rc)
  }
}

///|
/// Return the current process-wide `g_gil_sources` count (0 means zero-GIL fast path active).
pub fn gil_sources_count() -> Int64 {
  mbt_hermes_gil_sources_count()
}

///|
/// Process-wide MoonBit GIL counters for performance diagnostics and regression gates.
#derive(Debug, Eq)
pub(all) struct GilStats {
  locks : Int64
  unlocks : Int64
  releases : Int64
  leaf_releases : Int64
  contentions : Int64
}

///|
/// Read the current process-wide GIL lock/release counters.
pub fn gil_stats() -> GilStats {
  {
    locks: mbt_hermes_gil_stat_locks(),
    unlocks: mbt_hermes_gil_stat_unlocks(),
    releases: mbt_hermes_gil_stat_releases(),
    leaf_releases: mbt_hermes_gil_stat_leaf_releases(),
    contentions: mbt_hermes_gil_stat_contentions(),
  }
}

///|
/// Reset process-wide GIL counters to zero.
pub fn reset_gil_stats() -> Unit {
  mbt_hermes_gil_stats_reset()
}

///|
/// Return the number of deferred safepoint items waiting to be drained.
pub fn safepoint_queued() -> Int64 {
  mbt_hermes_safepoint_queued()
}

///|
/// Enter a re-entrant home-thread frame scope. Must be paired with `frame_exit()`.
/// On outermost exit (`frame_depth` 1 -> 0), forces a deferred safepoint drain.
pub fn frame_enter() -> Unit {
  mbt_hermes_frame_enter()
}

///|
/// Exit a re-entrant home-thread frame scope previously entered via `frame_enter()`.
pub fn frame_exit() -> Unit {
  mbt_hermes_frame_exit()
}

///|
/// Execute `f` inside a re-entrant `frame_enter()`/`frame_exit()` scope, guaranteeing
/// cleanup and safepoint drain even if `f` raises.
pub fn[T] with_frame(f : () -> T raise) -> T raise {
  frame_enter()
  defer frame_exit()
  f()
}

///|
/// Release the MoonBit GIL on the home thread before blocking in an idle runloop wait.
/// Returns an opaque restore token that MUST be passed to `gil_unpark(tok)`.
pub fn gil_park() -> Int32 {
  mbt_hermes_gil_park()
}

///|
/// Re-acquire the MoonBit GIL on the home thread using the token returned by `gil_park()`.
pub fn gil_unpark(tok : Int32) -> Unit {
  mbt_hermes_gil_unpark(tok)
}

///|
/// Execute `f` (typically a blocking native runloop wait) with the MoonBit GIL parked,
/// so background timer/CDP/worker wakeup hooks are never stalled while idle.
pub fn[T] with_gil_parked(f : () -> T raise) -> T raise {
  let tok = gil_park()
  defer gil_unpark(tok)
  f()
}

///|
/// Park the MoonBit GIL and run `f` ONLY if no background wakeup is already pending.
///
/// Contract:
/// - Returns `true` if `f` ran (GIL was parked and restored).
/// - Returns `false` if a background wakeup was already pending (GIL was NOT left parked,
///   `f` was NOT called, the process-wide pending flag was consumed, and registered wakeup
///   hooks were invoked on the home thread). In this case the caller MUST immediately run
///   a full frame/tick (draining timers, microtasks, and platform tasks) instead of sleeping.
/// - Process-wide pending flag: all wakeup hooks in the process must wake the same
///   home-thread runloop.
pub fn try_with_gil_parked(f : () -> Unit raise) -> Bool raise {
  let tok = gil_park()
  if tok < 0 {
    return false
  }
  defer gil_unpark(tok)
  f()
  true
}

///|
/// Return `true` if an external thread recorded a pending wakeup while the home thread
/// held the MoonBit GIL.
pub fn has_pending_wake() -> Bool {
  mbt_hermes_has_pending_wake() != 0
}

///|
/// Atomically read and clear the pending wakeup flag.
pub fn consume_pending_wake() -> Bool {
  mbt_hermes_consume_pending_wake() != 0
}
