// Zero-copy `.hbc` slice/FD/foreign-pointer execution & single-file executable
// 48-byte Trailer bundle support (default 8-byte signature `MBTHBC01`, configurable per consumer).

///|
/// Default 8-byte trailer magic (`"MBTHBC01"`) written at the start of the 48-byte footer.
/// Downstream hosts may pass their own 8-byte `magic` to `pack_file` / `inspect_*`.
pub let default_trailer_magic : Bytes = b"MBTHBC01"

///|
/// Metadata of a 48-byte trailer appended to a prelinked executable
/// (`myapp.exe` on Windows, `myapp` ELF on Linux, or standalone Mach-O CLI).
#derive(Eq, Debug)
pub(all) struct TrailerBundle {
  path : String
  manifest_offset : Int64
  manifest_size : Int64
  hbc_offset : Int64
  hbc_size : Int64
}

///|
pub extend TrailerBundle with Eq::{equal, not_equal}

///|
pub extend TrailerBundle with @debug.Debug::{to_repr}

///|
/// Return the OS temporary directory (`GetTempPathW` on Windows, `TMPDIR` or `/tmp` on POSIX).
pub fn system_temp_dir() -> String {
  @utf8.decode_lossy(mbt_hermes_temp_dir()[:])
}

///|
/// Resolve the path of the running executable (`_NSGetExecutablePath` on Apple,
/// `/proc/self/exe` on Linux/Android, `GetModuleFileNameW` on Windows).
pub fn current_executable_path() -> String? {
  let raw = mbt_hermes_self_exe_path()
  if raw.length() == 0 {
    return None
  }
  Some(@utf8.decode_lossy(raw[:]))
}

///|
/// Page alignment (16KB = 16384 bytes) enforced on trailer `.hbc` offsets.
/// Satisfies Android 15+ 16KB page size requirements while remaining naturally
/// aligned on 4KB Linux/macOS/iOS and Windows (which rounds `MapViewOfFile` base
/// down to `dwAllocationGranularity` = 64KB internally).
pub const TRAILER_HBC_ALIGNMENT : Int64 = 16384L

///|
/// Inspect `[trailer_end - 48, trailer_end)` of `path` for a valid 48-byte
/// footer matching the 8-byte `magic` signature without reading the rest of the binary.
///
/// Useful on Windows Authenticode-signed PE executables (`signtool.exe`), where the
/// `IMAGE_DIRECTORY_ENTRY_SECURITY` certificate table is appended after `trailer_end`
/// (otherwise signed Windows runners should prefer sidecar `resources/app.hbc` via `FileMmap`).
pub fn TrailerBundle::inspect_file_at(
  path : String,
  trailer_end : Int64,
  magic? : Bytes = default_trailer_magic,
) -> TrailerBundle? {
  if magic.length() != 8 || trailer_end < 48L {
    return None
  }
  let offs : FixedArray[Int64] = [0L, 0L, 0L, 0L]
  let ok = mbt_hermes_inspect_trailer_fast(
    @utf8.encode(path),
    trailer_end,
    magic,
    offs,
  )
  if ok == 0 {
    return None
  }
  Some({
    path,
    manifest_offset: offs[0],
    manifest_size: offs[1],
    hbc_offset: offs[2],
    hbc_size: offs[3],
  })
}

///|
/// Inspect the last 48 bytes of `path` for a valid single-file runner trailer
/// without reading the rest of the binary into memory.
pub fn TrailerBundle::inspect_file(
  path : String,
  magic? : Bytes = default_trailer_magic,
) -> TrailerBundle? {
  if magic.length() != 8 {
    return None
  }
  let offs : FixedArray[Int64] = [0L, 0L, 0L, 0L]
  let ok = mbt_hermes_inspect_trailer_fast(
    @utf8.encode(path),
    -1L,
    magic,
    offs,
  )
  if ok == 0 {
    return None
  }
  Some({
    path,
    manifest_offset: offs[0],
    manifest_size: offs[1],
    hbc_offset: offs[2],
    hbc_size: offs[3],
  })
}

///|
/// Check whether the current process executable carries an appended trailer.
pub fn TrailerBundle::inspect_self(
  magic? : Bytes = default_trailer_magic,
) -> TrailerBundle? {
  match current_executable_path() {
    Some(exe) => TrailerBundle::inspect_file(exe, magic~)
    None => None
  }
}

///|
/// Read the embedded `BootManifest` payload from the trailer.
pub fn TrailerBundle::read_manifest(self : TrailerBundle) -> Bytes raise HermesError {
  if self.manifest_size <= 0L {
    return b""
  }
  let ok : FixedArray[Int] = [0]
  let out = mbt_hermes_pread_slice(
    @utf8.encode(self.path),
    self.manifest_offset,
    self.manifest_size.to_int(),
    ok,
  )
  if ok[0] == 0 {
    raise InvalidArgument(message="failed to read manifest from trailer: \{self.path}")
  }
  out
}

///|
/// Copy `base_path` to `output_path` and append `manifest` + 16384-byte (16KB, Android 15+
/// compatible) page-aligned `hbc` + 48-byte footer carrying the 8-byte `magic` signature.
pub fn TrailerBundle::pack_file(
  base_path~ : String,
  output_path~ : String,
  manifest~ : Bytes,
  hbc~ : Bytes,
  magic? : Bytes = default_trailer_magic,
) -> TrailerBundle raise HermesError {
  if magic.length() != 8 {
    raise InvalidArgument(message="trailer magic must be exactly 8 bytes")
  }
  let offs : FixedArray[Int64] = [0L, 0L, 0L, 0L]
  let rc = mbt_hermes_pack_trailer_file(
    @utf8.encode(base_path),
    @utf8.encode(output_path),
    manifest,
    hbc,
    magic,
    offs,
  )
  if rc != 0 {
    raise InvalidArgument(message="failed to pack trailer into \{output_path}")
  }
  {
    path: output_path,
    manifest_offset: offs[0],
    manifest_size: offs[1],
    hbc_offset: offs[2],
    hbc_size: offs[3],
  }
}

///|
/// Memory-map `[offset, offset + size)` of `path` (automatically page-aligning the OS
/// `mmap` base) and execute the `.hbc` slice zero-copy.
pub fn Runtime::eval_bytecode_file_slice_mmap(
  self : Runtime,
  path : String,
  offset~ : Int64,
  size~ : Int64,
  source_url? : String = "",
) -> Value raise HermesError {
  let st : FixedArray[Int] = [0]
  let path_bytes = @utf8.encode(path)
  let actual_url = if source_url == "" { path } else { source_url }
  let vbox = mbt_hermes_eval_hbc_file_slice_mmap(
    self.box,
    path_bytes,
    offset,
    size,
    @utf8.encode(actual_url),
    st,
  )
  check_status(self.box, st[0])
  keep_alive_rt(self.box)
  { rt: self.box, box: vbox }
}

///|
/// Memory-map `[offset, offset + size)` of an open file descriptor (e.g. Android
/// `AAsset_openFileDescriptor64` on a ZIP-STORED `app.jsbundle` inside an APK)
/// and execute the `.hbc` slice zero-copy.
pub fn Runtime::eval_bytecode_fd_mmap(
  self : Runtime,
  fd : Int,
  offset~ : Int64,
  size~ : Int64,
  close_fd? : Bool = false,
  source_url? : String = "<fd.hbc>",
) -> Value raise HermesError {
  let st : FixedArray[Int] = [0]
  let vbox = mbt_hermes_eval_hbc_fd_slice_mmap(
    self.box,
    fd,
    offset,
    size,
    if close_fd { 1 } else { 0 },
    @utf8.encode(source_url),
    st,
  )
  check_status(self.box, st[0])
  keep_alive_rt(self.box)
  { rt: self.box, box: vbox }
}

///|
/// Execute `.hbc` bytecode directly from a foreign memory pointer (`AAsset_getBuffer`,
/// custom `mmap`, or embedded binary section) zero-copy, running `on_release` under
/// the Scoped MoonBit GIL when Hermes releases the bytecode provider.
pub fn Runtime::eval_bytecode_foreign_ptr(
  self : Runtime,
  data_ptr : UInt64,
  byte_len : Int,
  on_release : () -> Unit,
  source_url? : String = "<foreign.hbc>",
) -> Value raise HermesError {
  let id = alloc_oneshot(on_release)
  let st : FixedArray[Int] = [0]
  let vbox = mbt_hermes_eval_hbc_foreign_ptr(
    self.box,
    data_ptr,
    byte_len,
    id,
    fn(i) { run_and_free_oneshot(i) },
    @utf8.encode(source_url),
    st,
  )
  check_status(self.box, st[0])
  keep_alive_rt(self.box)
  { rt: self.box, box: vbox }
}

///|
/// Execute the `.hbc` payload of a single-file trailer zero-copy via `mmap`.
pub fn Runtime::eval_trailer(
  self : Runtime,
  trailer : TrailerBundle,
  source_url? : String = "<trailer.hbc>",
) -> Value raise HermesError {
  self.eval_bytecode_file_slice_mmap(
    trailer.path,
    offset=trailer.hbc_offset,
    size=trailer.hbc_size,
    source_url~,
  )
}
