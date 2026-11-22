// Source TypeScript compiled ahead-of-time to native C via:
//   shermes -O -parse-ts -transform-ts -Xes6-block-scoping -Xasync-generators \
//     -exported-unit=aot_kernel -emit-c -o aot_kernel.generated.c aot_kernel.ts
//
// Runs on JIT-disabled platforms (iOS, visionOS, watchOS) at native C speed.

function aotMandelbrotSteps(cr: number, ci: number, maxIter: number): number {
  let zr: number = 0.0;
  let zi: number = 0.0;
  for (let i: number = 0; i < maxIter; i++) {
    const zr2: number = zr * zr - zi * zi + cr;
    zi = 2.0 * zr * zi + ci;
    zr = zr2;
    if (zr * zr + zi * zi > 4.0) {
      return i;
    }
  }
  return maxIter;
}

globalThis.aotKernel = {
  mandelbrot: aotMandelbrotSteps,
  banner: (tag: string): string => `SHUnit-AOT[${tag}]`,
};

"aot_kernel_loaded";
