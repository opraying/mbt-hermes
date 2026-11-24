///|
extern "C" fn c_bench_mono_ns() -> Int64 = "mbt_bench_mono_ns"

///|
extern "C" fn c_bench_temp_dir() -> String = "mbt_bench_temp_dir"

///|
extern "C" fn c_bench_lean_dir() -> String = "mbt_bench_lean_dir"

///|
#borrow(path_u8)
extern "C" fn c_bench_read_file_ascii(path_u8 : Bytes) -> Bytes = "mbt_bench_read_file_ascii"

///|
#borrow(path_u8)
extern "C" fn c_bench_remove_ascii(path_u8 : Bytes) -> Unit = "mbt_bench_remove_ascii"

///|
extern "C" fn c_bench_napi_init_ptr() -> UInt64 = "mbt_bench_napi_init_ptr"

///|
pub fn mono_ns() -> Int64 {
  c_bench_mono_ns()
}

///|
pub fn temp_dir() -> String {
  c_bench_temp_dir()
}

///|
pub fn lean_dir() -> String {
  c_bench_lean_dir()
}

///|
pub fn read_file_ascii(path_u8 : Bytes) -> Bytes {
  c_bench_read_file_ascii(path_u8)
}

///|
pub fn remove_ascii(path_u8 : Bytes) -> Unit {
  c_bench_remove_ascii(path_u8)
}

///|
pub fn napi_init_ptr() -> UInt64 {
  c_bench_napi_init_ptr()
}
