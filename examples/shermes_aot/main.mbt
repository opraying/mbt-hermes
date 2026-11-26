///|
fn main {
  run_aot() catch {
    err => abort("shermes_aot failed: \{err}")
  }
}

///|
fn run_aot() -> Unit raise @HermesRuntime.HermesError {
  if !@HermesRuntime.has_sh_unit("aot_kernel") {
    abort(
      "expected MBT_HERMES_EXPORT_SH_UNIT(aot_kernel) static constructor to register 'aot_kernel'",
    )
  }
  // Use the JIT-disabled watchOS profile + zero-glue `StaticUnitName` to prove pure AOT SHUnit execution & reload!
  let sess = @HostSession.Session::new(config=@HermesRuntime.Config::watchos())
  let status1 = sess
    .boot_guest(StaticUnitName(name="aot_kernel"))
    .to_string_strict()
  if status1 != "aot_kernel_loaded" {
    abort("unexpected initial SHUnit status: \{status1}")
  }
  // Reload the same static `SHUnit` in-place via `Session::reload` (verifying old_rt closes before new_rt init)
  let status = sess.reload().to_string_strict()
  let rt = sess.runtime()
  let kernel = rt.global().get("aotKernel")
  let banner = kernel
    .get("banner")
    .call(args=[
      @HermesRuntime.Value::from_string(rt, "jit=off/watchOS-profile"),
    ])
    .to_string_strict()
  let steps = kernel
    .get("mandelbrot")
    .call(args=[
      @HermesRuntime.Value::from_double(rt, -0.75),
      @HermesRuntime.Value::from_double(rt, 0.1),
      @HermesRuntime.Value::from_int(rt, 200),
    ])
    .to_int()
  println(
    "[Static Hermes AOT] init=\{status} | \{banner} | mandelbrot(-0.75, 0.1) = \{steps} steps",
  )
  sess.close()
}
