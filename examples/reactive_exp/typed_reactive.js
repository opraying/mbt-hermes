// Experiment C: Minimal Static Hermes `-typed` reactive kernel (compiled with `shermes -typed -O -g0 -emit-c -exported-unit=typed_reactive`)
// Implements the exact same 1k fanout x 10 + depth-20 glitch-free diamond workload with typed classes & arrays.
(function () {
  class Sig {
    val: number;
    subs: Comp[];
    constructor(v: number) {
      this.val = v;
      this.subs = [];
    }
  }

  class Comp {
    kind: number; // 0 = memo, 1 = effect
    val: number;
    dirty: number; // 0 = clean, 1 = check, 2 = dirty
    level: number;
    fn: () => number;
    subs: Comp[];
    cleanups: (() => void)[];
    constructor(kind: number, fn: () => number) {
      this.kind = kind;
      this.val = 0;
      this.dirty = 2;
      this.level = 0;
      this.fn = fn;
      this.subs = [];
      this.cleanups = [];
    }
  }

  let currentComp: Comp | null = null;
  let allComps: Comp[] = [];
  let dirtyEffects: Comp[] = [];

  function runComp(c: Comp): boolean {
    const cl = c.cleanups;
    const clLen: number = cl.length;
    for (let i: number = 0; i < clLen; i++) {
      cl[i]();
    }
    if (clLen > 0) c.cleanups = [];

    const prev: Comp | null = currentComp;
    currentComp = c;
    const next: number = c.fn();
    currentComp = prev;
    const changed: boolean = next !== c.val;
    c.val = next;
    c.dirty = 0;
    return changed;
  }

  function markDownstream(subs: Comp[]): void {
    const n: number = subs.length;
    for (let i: number = 0; i < n; i++) {
      const c: Comp = subs[i];
      if (c.dirty === 0) {
        c.dirty = 2;
        if (c.kind === 1) {
          dirtyEffects.push(c);
        } else {
          markDownstream(c.subs);
        }
      }
    }
  }

  function readSig(s: Sig): number {
    const cur: Comp | null = currentComp;
    if (cur !== null) {
      s.subs.push(cur);
    }
    return s.val;
  }

  function writeSig(s: Sig, v: number): void {
    if (s.val === v) return;
    s.val = v;
    markDownstream(s.subs);
    // Flush effects (memos pull lazily when read by effects -> 0 glitches!)
    const q: Comp[] = dirtyEffects;
    dirtyEffects = [];
    const n: number = q.length;
    for (let i: number = 0; i < n; i++) {
      const e: Comp = q[i];
      if (e.dirty !== 0) {
        runComp(e);
      }
    }
  }

  function readMemo(m: Comp): number {
    if (m.dirty !== 0) {
      runComp(m);
    }
    const cur: Comp | null = currentComp;
    if (cur !== null) {
      m.subs.push(cur);
    }
    return m.val;
  }

  function onCleanup(fn: () => void): void {
    const cur: Comp | null = currentComp;
    if (cur !== null) {
      cur.cleanups.push(fn);
    }
  }

  function makeChainMemo(prev: () => number): () => number {
    const m: Comp = new Comp(0, (): number => prev() + 1);
    allComps.push(m);
    runComp(m);
    return (): number => readMemo(m);
  }

  function runTypedReactiveBench(): string {
    allComps = [];
    dirtyEffects = [];
    let glitchCount: number = 0;
    let fanoutSum: number = 0;
    let cleanedUp: number = 0;

    // 1. Build 1 -> 1000 fanout
    const src: Sig = new Sig(1);
    for (let i: number = 0; i < 1000; i++) {
      const eff: Comp = new Comp(1, (): number => {
        fanoutSum = fanoutSum + readSig(src);
        onCleanup((): void => {
          cleanedUp = cleanedUp + 1;
        });
        return 0;
      });
      allComps.push(eff);
      runComp(eff);
    }

    // 2. Build depth-20 diamond
    const base: Sig = new Sig(1);
    let leftFn: () => number = (): number => readSig(base);
    let rightFn: () => number = (): number => readSig(base);
    for (let i: number = 0; i < 20; i++) {
      leftFn = makeChainMemo(leftFn);
      rightFn = makeChainMemo(rightFn);
    }
    const dEff: Comp = new Comp(1, (): number => {
      if (leftFn() !== rightFn()) {
        glitchCount = glitchCount + 1;
      }
      return 0;
    });
    allComps.push(dEff);
    runComp(dEff);

    // 3. 10x fanout writes
    for (let k: number = 2; k <= 11; k++) {
      writeSig(src, k);
    }

    // 4. 49x diamond writes
    for (let k: number = 2; k <= 50; k++) {
      writeSig(base, k);
    }

    // 5. Dispose all
    const total: number = allComps.length;
    for (let i: number = 0; i < total; i++) {
      const cl = allComps[i].cleanups;
      const clLen: number = cl.length;
      for (let j: number = 0; j < clLen; j++) {
        cl[j]();
      }
      allComps[i].cleanups = [];
    }

    return "glitch=" + String(glitchCount) + ",fanout=" + String(fanoutSum) + ",cleanups=" + String(cleanedUp);
  }

  // Variant 5: untyped HBC App calling a `-typed` reactive graph kernel
  // (Boundary callbacks MUST be `any` so shermes emits dynamic call for untyped HBC closures!)
  class DynSig {
    val: any;
    subs: DynComp[];
    constructor(v: any) {
      this.val = v;
      this.subs = [];
    }
  }

  class DynComp {
    kind: number;
    val: any;
    dirty: number;
    fn: any;
    subs: DynComp[];
    cleanups: any[];
    constructor(kind: number, fn: any) {
      this.kind = kind;
      this.val = undefined;
      this.dirty = 2;
      this.fn = fn;
      this.subs = [];
      this.cleanups = [];
    }
  }

  let curDyn: DynComp | null = null;
  let dynDirtyEffects: DynComp[] = [];
  let activeRootComps: DynComp[] | null = null;

  function runDynComp(c: DynComp): void {
    const cl: any[] = c.cleanups;
    const clLen: number = cl.length;
    for (let i: number = 0; i < clLen; i++) {
      cl[i]();
    }
    if (clLen > 0) c.cleanups = [];
    const prev: DynComp | null = curDyn;
    curDyn = c;
    c.val = c.fn();
    curDyn = prev;
    c.dirty = 0;
  }

  function markDynDownstream(subs: DynComp[]): void {
    const n: number = subs.length;
    for (let i: number = 0; i < n; i++) {
      const c: DynComp = subs[i];
      if (c.dirty === 0) {
        c.dirty = 2;
        if (c.kind === 1) {
          dynDirtyEffects.push(c);
        } else {
          markDynDownstream(c.subs);
        }
      }
    }
  }

  function createRootApi(fn: any): any {
    const prevRoot: DynComp[] | null = activeRootComps;
    const owned: DynComp[] = [];
    activeRootComps = owned;
    const dispose = (): void => {
      const n: number = owned.length;
      for (let i: number = 0; i < n; i++) {
        const cl: any[] = owned[i].cleanups;
        const clLen: number = cl.length;
        for (let j: number = 0; j < clLen; j++) {
          cl[j]();
        }
        owned[i].cleanups = [];
      }
    };
    const res: any = fn(dispose);
    activeRootComps = prevRoot;
    return res;
  }

  function createSignalApi(initial: any): any {
    const s: DynSig = new DynSig(initial);
    const get = (): any => {
      const cur: DynComp | null = curDyn;
      if (cur !== null) s.subs.push(cur);
      return s.val;
    };
    const set = (v: any): any => {
      if (s.val === v) return v;
      s.val = v;
      markDynDownstream(s.subs);
      const q: DynComp[] = dynDirtyEffects;
      dynDirtyEffects = [];
      const n: number = q.length;
      for (let i: number = 0; i < n; i++) {
        const e: DynComp = q[i];
        if (e.dirty !== 0) runDynComp(e);
      }
      return v;
    };
    const pair: any = globalThis.Array(get, set);
    return pair;
  }

  function createMemoApi(fn: any): any {
    const m: DynComp = new DynComp(0, fn);
    const owned: DynComp[] | null = activeRootComps;
    if (owned !== null) owned.push(m);
    runDynComp(m);
    return (): any => {
      if (m.dirty !== 0) runDynComp(m);
      const cur: DynComp | null = curDyn;
      if (cur !== null) m.subs.push(cur);
      return m.val;
    };
  }

  function createRenderEffectApi(fn: any): void {
    const e: DynComp = new DynComp(1, fn);
    const owned: DynComp[] | null = activeRootComps;
    if (owned !== null) owned.push(e);
    runDynComp(e);
  }

  function dynOnCleanup(fn: any): void {
    const cur: DynComp | null = curDyn;
    if (cur !== null) cur.cleanups.push(fn);
  }

  globalThis.__typedReactiveBench = runTypedReactiveBench;
  globalThis.__typedR = {
    createRoot: createRootApi,
    createSignal: createSignalApi,
    createMemo: createMemoApi,
    createRenderEffect: createRenderEffectApi,
    onCleanup: dynOnCleanup,
  };
})();
