// Typed Static Hermes FFI unit (compiled with `shermes -typed -O -g0 -emit-c -exported-unit=bench_ui_ffi`)
(function() {
  const _insertBefore = $SHBuiltin.extern_c(
    { include: "ffi_ops.h" },
    function holt_bench_insert_before(parent: c_int, child: c_int, before: c_int): c_int {
      throw 0;
    }
  );
  const _insertBeforeLocked = $SHBuiltin.extern_c(
    { include: "ffi_ops.h" },
    function holt_bench_insert_before_locked(parent: c_int, child: c_int, before: c_int): c_int {
      throw 0;
    }
  );

  function insertBefore(parent: number, child: number, before: number): number {
    return _insertBefore(parent | 0, child | 0, before | 0);
  }

  function insertBeforeLocked(parent: number, child: number, before: number): number {
    return _insertBeforeLocked(parent | 0, child | 0, before | 0);
  }

  function runTypedLoop(n: number): number {
    let acc: number = 0;
    for (let i: number = 0; i < n; i++) {
      acc = (acc + _insertBefore(1, i, -1)) | 0;
    }
    return acc;
  }

  globalThis.__benchUiFFI = {
    insertBefore: insertBefore,
    insertBeforeLocked: insertBeforeLocked,
    runTypedLoop: runTypedLoop,
  };
})();
