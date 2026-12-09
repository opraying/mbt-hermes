// Untyped Static Hermes Framework SHUnit (compiled with `shermes -O -g0 -Xes6-block-scoping -Xasync-generators -w -emit-c -exported-unit=bench_framework`)
function untypedLocalOp(parent, child, before) {
  const eff = before <= 0 ? -1 : before;
  return (parent * 31 + child * 17 + eff) & 0x7fffffff;
}

const shCmdBuf = new Int32Array(4096 * 4);

globalThis.__benchFramework = {
  runNapiLoop(n) {
    const fn = globalThis.$uiInt.insertBefore;
    let acc = 0;
    for (let i = 0; i < n; i++) {
      acc = (acc + fn(1, i, -1)) | 0;
    }
    return acc;
  },
  runShFfiLoop(n) {
    const fn = globalThis.__benchUiFFI.insertBefore;
    let acc = 0;
    for (let i = 0; i < n; i++) {
      acc = (acc + fn(1, i, -1)) | 0;
    }
    return acc;
  },
  runUntypedToUntyped(n) {
    let acc = 0;
    for (let i = 0; i < n; i++) {
      acc = (acc + untypedLocalOp(1, i, -1)) | 0;
    }
    return acc;
  },
  runCmdBufLoop(n) {
    const flush = globalThis.$uiCmd.flush;
    const buf = shCmdBuf;
    const cap = buf.length;
    let pos = 0;
    let acc = 0;
    for (let i = 0; i < n; i++) {
      buf[pos] = 1;
      buf[pos + 1] = 1;
      buf[pos + 2] = i;
      buf[pos + 3] = -1;
      pos += 4;
      if (pos === cap) {
        acc = (acc + flush(buf, pos)) | 0;
        pos = 0;
      }
    }
    if (pos > 0) {
      acc = (acc + flush(buf, pos)) | 0;
    }
    return acc;
  },
};
