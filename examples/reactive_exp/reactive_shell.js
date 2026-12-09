// The JS shell of the guest's native reactive graph (holt/reactive).
// Values, functions and equality stay here; tracking, scheduling, owners,
// cleanup order and context live in the native graph (reactive over
// `__holtReactiveOp`).
//
// Invariant for `writeVersion` memo/lazyMemo read fast-path:
//   ALL writes that can dirty any memo MUST go through `call(NOTIFY, ...)`
//   (which bumps `writeVersion`). If a future caller bypasses this shell to
//   notify the native graph directly, it MUST also bump `writeVersion`.
// Note: `runWithOwner` swaps the native listener without bumping `run`, so
//   `cell.seen === run` dedup applies per `run` (matching `signal` behavior).
(function () {
  "use strict";
  const op = globalThis.__holtReactiveOp;
  const SIGNAL = 1, READ = 2, NOTIFY = 3, MEMO = 4, EFFECT = 5, ROOT = 6;
  const DISPOSE = 7, CLEANUP = 8, SWAP_LISTENER = 9, OWNER = 11, GEN = 12;
  const LIVE = 13, WITH_OWNER = 14, DROP = 15, PROVIDE = 16, LOOKUP = 17;
  const BATCH = 18, RUNAWAY = 19, SLOTS = 20, LAZY_MEMO = 21, READ_SELECT = 22, STATS = 23;
  const SAME = 0, CHANGED = 1, FAILED = 2;
  const NONE = -1;

  // slot -> { run } (computation) | { fn, track } (call/cleanup) | { value }.
  const slots = new Map();
  let nextSlot = 1;
  // JS -> native calls in flight; the first error of a run is thrown when
  // the outermost returns (frame-host: a throwing effect throws from the write).
  let depth = 0;
  let pending = null;
  // A tracking computation runs: signal reads report to the graph. When
  // false the graph has no listener, and a signal read stays in JS.
  let listening = false;
  // The run of a computation now (bumped per run): a signal read twice in
  // one run reports once (the graph keeps one edge anyway).
  let run = 0;
  let runs = 0;
  // Monotonic counter bumped on every signal write; lets memo/lazyMemo skip
  // redundant READ FFI calls when !listening (or already subscribed in `run`)
  // and no signal has changed since the memo was last verified clean.
  let writeVersion = 0;

  const drops =
    typeof FinalizationRegistry === "function"
      ? new FinalizationRegistry((id) => op(DROP, id, 0))
      : null;

  function call(code, a, b) {
    if (code === NOTIFY) writeVersion++;
    depth++;
    let r;
    try {
      r = op(code, a, b);
    } finally {
      depth--;
    }
    if (depth === 0 && pending !== null) {
      const e = pending;
      pending = null;
      throw e;
    }
    return r;
  }

  function keep(e) {
    if (pending === null) pending = e;
  }

  globalThis.__holtReactiveHost = function (which, slot) {
    const s = slots.get(slot);
    if (s === undefined) return SAME;
    const prev = listening;
    switch (which) {
      case 1: { // run a computation
        const outer = run;
        run = ++runs;
        listening = true;
        try {
          return s.run();
        } catch (e) {
          keep(e);
          return FAILED;
        } finally {
          listening = prev;
          run = outer;
        }
      }
      case 2: // run a cleanup
        slots.delete(slot);
        listening = false;
        try {
          s.fn();
        } catch (e) {
          keep(e);
        } finally {
          listening = prev;
        }
        return SAME;
      case 3: // release (a computation went, a context value's owner went)
        slots.delete(slot);
        return SAME;
      case 4: // call a root / batch / runWithOwner body
        slots.delete(slot);
        if (s.track !== null) listening = s.track;
        try {
          s.result = s.fn();
          return SAME;
        } catch (e) {
          s.error = e;
          s.failed = true;
          return FAILED;
        } finally {
          listening = prev;
        }
      case 5: { // projection diff predicate (`select`)
        listening = false;
        const prevListener = op(SWAP_LISTENER, -1, 0);
        try {
          return s.differs() ? 1 : 0;
        } catch {
          return 1;
        } finally {
          op(SWAP_LISTENER, prevListener, 0);
          listening = prev;
        }
      }
    }
    return SAME;
  };

  function runCall(code, a, fn, track) {
    const slot = nextSlot++;
    const s = { fn, track, result: undefined, failed: false, error: undefined };
    slots.set(slot, s);
    call(code, slot, a);
    if (s.failed) throw s.error;
    return s.result;
  }

  function equalsOf(options) {
    if (options && options.equals !== undefined) {
      return options.equals === false ? null : options.equals;
    }
    return (a, b) => a === b;
  }

  const nodeMeta = new WeakMap();

  // frame-host `signal(v)`: a getter with `.set` / `.update`.
  function signal(value, options) {
    const equals = equalsOf(options);
    const id = op(SIGNAL, 0, 0);
    const cell = { value, seen: 0 };
    const read = function () {
      if (listening && cell.seen !== run) {
        cell.seen = run;
        call(READ, id, 0);
      }
      return cell.value;
    };
    read.set = function (next) {
      if (equals !== null && equals(cell.value, next)) return next;
      cell.value = next;
      call(NOTIFY, id, 0);
      return next;
    };
    read.update = (f) => read.set(f(cell.value));
    read.peek = () => cell.value;
    nodeMeta.set(read, { id, peek: () => cell.value, isMemo: false });
    if (drops) drops.register(read, id);
    return read;
  }

  function createSignal(value, options) {
    const s = signal(value, options);
    const set = (next) => s.set(typeof next === "function" ? next(s.peek()) : next);
    return [s, set];
  }

  function createMemo(fn, init, options) {
    const equals = equalsOf(options);
    const cell = { value: init, ran: false, seen: 0, cleanVer: -1 };
    const slot = nextSlot++;
    slots.set(slot, {
      run() {
        const v = writeVersion;
        const next = fn(cell.value);
        if (cell.ran && equals !== null && equals(cell.value, next)) {
          if (writeVersion === v) cell.cleanVer = v;
          return SAME;
        }
        cell.value = next;
        cell.ran = true;
        if (writeVersion === v) cell.cleanVer = v;
        return CHANGED;
      },
    });
    const id = call(MEMO, slot, 0);
    const read = function () {
      if (cell.ran && cell.cleanVer === writeVersion) {
        if (listening && cell.seen !== run) {
          cell.seen = run;
          call(READ, id, 0);
        }
        return cell.value;
      }
      const v = writeVersion;
      if (listening) cell.seen = run;
      call(READ, id, 0);
      if (writeVersion === v) cell.cleanVer = v;
      return cell.value;
    };
    nodeMeta.set(read, { id, peek: () => cell.value, isMemo: true });
    if (drops) drops.register(read, id);
    return read;
  }

  function createLazyMemo(fn, init, options) {
    const equals = equalsOf(options);
    const cell = { value: init, ran: false, seen: 0, cleanVer: -1 };
    const slot = nextSlot++;
    slots.set(slot, {
      run() {
        const v = writeVersion;
        const next = fn(cell.value);
        if (cell.ran && equals !== null && equals(cell.value, next)) {
          if (writeVersion === v) cell.cleanVer = v;
          return SAME;
        }
        cell.value = next;
        cell.ran = true;
        if (writeVersion === v) cell.cleanVer = v;
        return CHANGED;
      },
    });
    const id = call(LAZY_MEMO, slot, 0);
    const read = function () {
      if (cell.ran && cell.cleanVer === writeVersion) {
        if (listening && cell.seen !== run) {
          cell.seen = run;
          call(READ, id, 0);
        }
        return cell.value;
      }
      const v = writeVersion;
      if (listening) cell.seen = run;
      call(READ, id, 0);
      if (writeVersion === v) cell.cleanVer = v;
      return cell.value;
    };
    read.peek = () => cell.value;
    nodeMeta.set(read, { id, peek: () => cell.value, isMemo: true });
    if (drops) drops.register(read, id);
    return read;
  }

  function select(source, project, options) {
    const meta = nodeMeta.get(source);
    if (meta === undefined) return project(source());
    const equals = equalsOf(options);
    if (meta.isMemo) untrack(() => call(READ, meta.id, 0));
    const projected = untrack(() => project(meta.peek()));
    if (listening) {
      const slot = nextSlot++;
      slots.set(slot, {
        differs() {
          const cur = project(meta.peek());
          return equals === null ? true : !equals(cur, projected);
        },
      });
      onCleanup(() => slots.delete(slot));
      call(READ_SELECT, meta.id, slot);
    }
    return projected;
  }

  function __stats() {
    return {
      activeNodes: op(STATS, 0, 0),
      totalSlots: op(STATS, 1, 0),
      evaluations: op(STATS, 2, 0),
      cacheHits: op(STATS, 3, 0),
      dirtyings: op(STATS, 4, 0),
      cleanings: op(STATS, 5, 0),
      projectionPrunes: op(STATS, 6, 0),
      edgeReuses: op(STATS, 7, 0),
      edgeAllocs: op(STATS, 8, 0),
      disposals: op(STATS, 9, 0),
    };
  }

  function effect(user, fn, init) {
    let value = init;
    const slot = nextSlot++;
    slots.set(slot, {
      run() {
        value = fn(value);
        return SAME;
      },
    });
    call(EFFECT, slot, user);
  }

  const createEffect = (fn, init) => effect(1, fn, init);
  const createRenderEffect = (fn, init) => effect(0, fn, init);

  function owner() {
    const id = op(OWNER, 0, 0);
    if (id < 0) return null;
    return { id, gen: op(GEN, id, 0) };
  }

  function disposeOwner(o) {
    if (o !== null && op(LIVE, o.id, o.gen)) call(DISPOSE, o.id, 0);
  }

  // Solid `createRoot`: with a `dispose` parameter the root is an owner
  // under the current one; without, it is unowned (no context).
  function createRoot(fn) {
    if (fn.length === 0) return runCall(ROOT, 1, fn, false);
    return runCall(ROOT, 0, () => {
      const o = owner();
      return fn(() => disposeOwner(o));
    }, false);
  }

  function onCleanup(fn) {
    const slot = nextSlot++;
    slots.set(slot, { fn });
    if (!call(CLEANUP, slot, 0)) slots.delete(slot);
    return fn;
  }

  function untrack(fn) {
    if (!listening) return fn();
    const prev = op(SWAP_LISTENER, NONE, 0);
    listening = false;
    try {
      return fn();
    } finally {
      listening = true;
      op(SWAP_LISTENER, prev, 0);
    }
  }

  const batch = (fn) => runCall(BATCH, 0, fn, null);

  function runWithOwner(o, fn) {
    const id = o !== null && op(LIVE, o.id, o.gen) ? o.id : NONE;
    return runCall(WITH_OWNER, id, fn, false);
  }

  const keys = new Map();
  let nextKey = 1;
  function keyOf(key) {
    let id = keys.get(key);
    if (id === undefined) {
      id = nextKey++;
      keys.set(key, id);
    }
    return id;
  }

  function setContext(key, value) {
    const slot = nextSlot++;
    slots.set(slot, { value });
    if (!op(PROVIDE, keyOf(key), slot)) slots.delete(slot);
  }

  function lookup(key) {
    const slot = op(LOOKUP, keyOf(key), 0);
    const s = slot < 0 ? undefined : slots.get(slot);
    return s;
  }

  function createContext(defaultValue) {
    return { id: Symbol("context"), defaultValue };
  }

  function useContext(ctx) {
    if (ctx !== null && typeof ctx === "object" && "defaultValue" in ctx) {
      const s = lookup(ctx);
      return s === undefined ? ctx.defaultValue : s.value;
    }
    const s = lookup(ctx);
    return s === undefined ? undefined : s.value;
  }

  globalThis.__holtR = {
    signal,
    createSignal,
    createMemo,
    createLazyMemo,
    select,
    createEffect,
    createRenderEffect,
    createComputed: createRenderEffect,
    createRoot,
    onCleanup,
    untrack,
    batch,
    getOwner: owner,
    runWithOwner,
    createContext,
    useContext,
    setContext,
    __listening: () => listening,
    __runaway: () => op(RUNAWAY, 0, 0) === 1,
    __slots: () => op(SLOTS, 0, 0),
    __jsSlots: () => slots.size,
    __stats,
  };
})();
