///|
extern "C" fn aot_kernel_creator() -> UInt64 = "mbt_shermes_aot_kernel_creator"

///|
fn main {
  run_aot() catch {
    err => abort("shermes_aot failed: \{err}")
  }
}

///|
fn run_aot() -> Unit raise @HermesRuntime.HermesError {
  // Use the JIT-disabled watchOS profile to prove pure AOT SHUnit execution!
  let rt = @HermesRuntime.Runtime::new(config=@HermesRuntime.Config::watchos())
  let status = rt.eval_sh_unit_ptr(aot_kernel_creator()).to_string_strict()
  let kernel = rt.global().get("aotKernel")
  let banner = kernel
    .get("banner")
    .call(args=[@HermesRuntime.Value::from_string(rt, "jit=off/watchOS-profile")])
    .to_string_strict()
  let steps = kernel
    .get("mandelbrot")
    .call(args=[
      @HermesRuntime.Value::from_double(rt, -0.75),
      @HermesRuntime.Value::from_double(rt, 0.1),
      @HermesRuntime.Value::from_int(rt, 200),
    ])
    .to_int()
  println("[Static Hermes AOT] init=\{status} | \{banner} | mandelbrot(-0.75, 0.1) = \{steps} steps")
  rt.close()
}
