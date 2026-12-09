(function () {
function $oob() {
  throw new Error("Index out of bounds");
}
class $PanicError extends Error {}
function $panic(message) {
  throw new $PanicError(message);
}
function _M0TPB13StringBuilder(param0) {
  this.val = param0;
}
var _M0FPB12random__seed = () => {
  const cryptoObj = globalThis.crypto;
  if (cryptoObj != null && typeof cryptoObj.getRandomValues === "function") {
    try {
      const array = new Uint32Array(1);
      cryptoObj.getRandomValues(array);
      return array[0] | 0; // Convert to signed 32
    } catch (_) {
      // The host refuses Web Crypto here, e.g. Workers at module load
    }
  }
  return Math.floor(Math.random() * 0x100000000) | 0; // Fallback to Math.random
};
function _M0TPC16string10StringView(param0, param1, param2) {
  this.str = param0;
  this.start = param1;
  this.end = param2;
}
var _M0FPB19int__to__string__js = (x, radix) => {
  return x.toString(radix);
};
var _M0FPB21int64__to__string__js = (num, radix) => BigInt.asIntN(64, num).toString(radix);
function _M0TPB4IterGiE(param0, param1) {
  this.f = param0;
  this.size_hint = param1;
}
function _M0TPB8MutLocalGiE(param0) {
  this.val = param0;
}
function _M0TPB9ArrayViewGiE(param0, param1, param2) {
  this.buf = param0;
  this.start = param1;
  this.end = param2;
}
function _M0TPB5ArrayGiE(param0, param1) {
  this.buf = param0;
  this.len = param1;
}
function _M0TPB5ArrayGOWEbE(param0, param1) {
  this.buf = param0;
  this.len = param1;
}
function $make_array_len_and_init(a, b) {
  const arr = new Array(a);
  arr.fill(b);
  return arr;
}
function _M0TPB3MapGiuE(param0, param1, param2, param3, param4, param5, param6) {
  this.entries = param0;
  this.size = param1;
  this.capacity = param2;
  this.capacity_mask = param3;
  this.grow_at = param4;
  this.head = param5;
  this.tail = param6;
}
function _M0TPB5EntryGiuE(param0, param1, param2, param3, param4, param5) {
  this.prev = param0;
  this.next = param1;
  this.psl = param2;
  this.hash = param3;
  this.key = param4;
  this.value = param5;
}
function _M0TP38opraying8reactive16ReactiveTopology4Node(param0, param1, param2, param3, param4, param5, param6, param7, param8, param9, param10, param11, param12, param13, param14, param15, param16, param17, param18, param19, param20, param21, param22, param23) {
  this.kind = param0;
  this.generation = param1;
  this.state = param2;
  this.lazy_eval = param3;
  this.running = param4;
  this.track_cursor = param5;
  this.run = param6;
  this.on_release = param7;
  this.updated_at = param8;
  this.src_id = param9;
  this.src_slot = param10;
  this.src_proj = param11;
  this.src_seen = param12;
  this.obs_id = param13;
  this.obs_slot = param14;
  this.obs_proj = param15;
  this.owner = param16;
  this.owner_slot = param17;
  this.owned = param18;
  this.cleanups = param19;
  this.context = param20;
  this.parking = param21;
  this.handle = param22;
  this.disposed = param23;
}
function _M0TPB5ArrayGUiiEE(param0, param1) {
  this.buf = param0;
  this.len = param1;
}
function _M0TPB5ArrayGWEuE(param0, param1) {
  this.buf = param0;
  this.len = param1;
}
function _M0TP38opraying8reactive16ReactiveTopology8Topology(param0, param1, param2, param3, param4, param5, param6, param7, param8, param9, param10, param11, param12, param13, param14, param15, param16, param17, param18, param19, param20, param21, param22, param23) {
  this.nodes = param0;
  this.free = param1;
  this.listener = param2;
  this.owner = param3;
  this.updates = param4;
  this.effects = param5;
  this.exec = param6;
  this.runs = param7;
  this.failures = param8;
  this.runaway = param9;
  this.parked_count = param10;
  this.dirty_stack = param11;
  this.ancestors_buf = param12;
  this.queue_pool = param13;
  this.on_schedule = param14;
  this.notified_in_round = param15;
  this.stats_evaluations = param16;
  this.stats_cache_hits = param17;
  this.stats_dirtyings = param18;
  this.stats_cleanings = param19;
  this.stats_projection_prunes = param20;
  this.stats_edge_reuses = param21;
  this.stats_edge_allocs = param22;
  this.stats_disposals = param23;
}
function _M0TPB5ArrayGRP38opraying8reactive16ReactiveTopology4NodeE(param0, param1) {
  this.buf = param0;
  this.len = param1;
}
function _M0TPB5ArrayGUiRPC15error5ErrorEE(param0, param1) {
  this.buf = param0;
  this.len = param1;
}
function _M0TPB5ArrayGRPB5ArrayGUiiEEE(param0, param1) {
  this.buf = param0;
  this.len = param1;
}
function _M0TP38opraying8reactive16ReactiveTopology5Frame(param0, param1, param2, param3, param4) {
  this.parent = param0;
  this.key = param1;
  this.slot = param2;
  this.origin = param3;
  this.release = param4;
}
function _M0TP38opraying8reactive16ReactiveTopology10SavedOwner(param0, param1) {
  this.id = param0;
  this.generation = param1;
}
function _M0TP38opraying8reactive16ReactiveTopology5Stats(param0, param1, param2, param3, param4, param5, param6, param7, param8, param9) {
  this.active_nodes = param0;
  this.total_slots = param1;
  this.evaluations = param2;
  this.cache_hits = param3;
  this.dirtyings = param4;
  this.cleanings = param5;
  this.projection_prunes = param6;
  this.edge_reuses = param7;
  this.edge_allocs = param8;
  this.disposals = param9;
}
function _M0TPB5ArrayGRP38opraying8reactive16ReactiveTopology8NodeInfoE(param0, param1) {
  this.buf = param0;
  this.len = param1;
}
function _M0TP38opraying8reactive16ReactiveTopology8NodeInfo(param0, param1, param2, param3, param4, param5, param6, param7, param8) {
  this.id = param0;
  this.kind = param1;
  this.lazy_eval = param2;
  this.state = param3;
  this.owner = param4;
  this.observer_count = param5;
  this.dependencies = param6;
  this.disposed = param7;
  this.parked = param8;
}
function _M0TPB9ArrayViewGUiuEE(param0, param1, param2) {
  this.buf = param0;
  this.start = param1;
  this.end = param2;
}
function _M0DTP38opraying8reactive16ReactiveTopology7Outcome7Changed() {}
_M0DTP38opraying8reactive16ReactiveTopology7Outcome7Changed.prototype.$tag = 0;
var _M0DTP38opraying8reactive16ReactiveTopology7Outcome7Changed__ = new _M0DTP38opraying8reactive16ReactiveTopology7Outcome7Changed();
function _M0DTP38opraying8reactive16ReactiveTopology7Outcome4Same() {}
_M0DTP38opraying8reactive16ReactiveTopology7Outcome4Same.prototype.$tag = 1;
var _M0DTP38opraying8reactive16ReactiveTopology7Outcome4Same__ = new _M0DTP38opraying8reactive16ReactiveTopology7Outcome4Same();
function _M0DTP38opraying8reactive16ReactiveTopology7Outcome6Failed(param0) {
  this._0 = param0;
}
_M0DTP38opraying8reactive16ReactiveTopology7Outcome6Failed.prototype.$tag = 2;
function _M0DTPC15error5Error69holt_2fengine_2fops_2eGuestComputationFailed_2eGuestComputationFailed() {}
_M0DTPC15error5Error69holt_2fengine_2fops_2eGuestComputationFailed_2eGuestComputationFailed.prototype.$tag = 0;
var _M0DTPC15error5Error69holt_2fengine_2fops_2eGuestComputationFailed_2eGuestComputationFailed__ = new _M0DTPC15error5Error69holt_2fengine_2fops_2eGuestComputationFailed_2eGuestComputationFailed();
function _M0TP34holt6engine3ops13ReactiveGuest(param0, param1, param2) {
  this.graph = param0;
  this.call_host = param1;
  this.profile = param2;
}
var _M0FP44holt6engine3ops11js__prelude24js__call__reactive__host = (which, slot) => {
  const cb = globalThis.__holtReactiveHost;
  if (typeof cb !== "function") return 2;
  try {
    const r = cb(which, slot);
    return typeof r === "number" ? (r | 0) : 2;
  } catch {
    return 2;
  }
};
var _M0FP44holt6engine3ops11js__prelude25js__install__reactive__op = (dispatch) => {
  globalThis.__holtReactiveOp = (op, a, b) => dispatch(op | 0, a | 0, b | 0);
};
var _M0FP092moonbitlang_2fcore_2fbuiltin_2fStringBuilder_24as_24_40moonbitlang_2fcore_2fbuiltin_2eLogger = { method_0: _M0IPB13StringBuilderPB6Logger13write__string, method_1: _M0IP016_24default__implPB6Logger16write__substringGRPB13StringBuilderE, method_2: _M0IPB13StringBuilderPB6Logger11write__view, method_3: _M0IPB13StringBuilderPB6Logger11write__char, method_4: _M0IP016_24default__implPB6Logger28write__string__interpolationGRPB13StringBuilderE, method_5: _M0IP016_24default__implPB6Logger5writeGRPB13StringBuilderE };
var _M0MPB4Iter4nextN6constrS285GiE = 0;
var _M0MPB4Iter4nextN6constrS286GiE = 0;
var _M0MPB4Iter4IterN6constrS314GiE = 0;
var _M0FPB4seed = _M0FPB12random__seed();
function _M0MPB6Logger13write__objectGiE(self, obj) {
  _M0IP016_24default__implPB4Show6outputGiE(obj, self);
}
function _M0FPB13consume4__acc(acc, input) {
  const _p = (acc >>> 0) + ((Math.imul(input, -1028477379) | 0) >>> 0) | 0;
  return Math.imul(_p << 17 | (_p >>> 15 | 0), 668265263) | 0;
}
function _M0MPC15array10FixedArray12unsafe__blitGRPB17UnsafeMaybeUninitGiEE(dst, dst_offset, src, src_offset, len) {
  if (dst === src && dst_offset < src_offset) {
    let _tmp = 0;
    while (true) {
      const i = _tmp;
      if (i < len) {
        const _tmp$2 = dst_offset + i | 0;
        const _tmp$3 = src_offset + i | 0;
        if (_tmp$2 >>> 0 < dst.length) {
          dst[_tmp$2] = _tmp$3 >>> 0 < src.length ? src[_tmp$3] : $oob();
        } else {
          $oob();
        }
        _tmp = i + 1 | 0;
        continue;
      } else {
        return;
      }
    }
  } else {
    let _tmp = len - 1 | 0;
    let _tmp$2 = len > 0;
    while (true) {
      const i = _tmp;
      const _more = _tmp$2;
      if (_more) {
        const _tmp$3 = dst_offset + i | 0;
        const _tmp$4 = src_offset + i | 0;
        if (_tmp$3 >>> 0 < dst.length) {
          dst[_tmp$3] = _tmp$4 >>> 0 < src.length ? src[_tmp$4] : $oob();
        } else {
          $oob();
        }
        _tmp = i - 1 | 0;
        _tmp$2 = i > 0;
        continue;
      } else {
        return;
      }
    }
  }
}
function _M0MPC15array10FixedArray12unsafe__blitGRPB17UnsafeMaybeUninitGRP38opraying8reactive16ReactiveTopology4NodeEE(dst, dst_offset, src, src_offset, len) {
  if (dst === src && dst_offset < src_offset) {
    let _tmp = 0;
    while (true) {
      const i = _tmp;
      if (i < len) {
        const _tmp$2 = dst_offset + i | 0;
        const _tmp$3 = src_offset + i | 0;
        if (_tmp$2 >>> 0 < dst.length) {
          dst[_tmp$2] = _tmp$3 >>> 0 < src.length ? src[_tmp$3] : $oob();
        } else {
          $oob();
        }
        _tmp = i + 1 | 0;
        continue;
      } else {
        return;
      }
    }
  } else {
    let _tmp = len - 1 | 0;
    let _tmp$2 = len > 0;
    while (true) {
      const i = _tmp;
      const _more = _tmp$2;
      if (_more) {
        const _tmp$3 = dst_offset + i | 0;
        const _tmp$4 = src_offset + i | 0;
        if (_tmp$3 >>> 0 < dst.length) {
          dst[_tmp$3] = _tmp$4 >>> 0 < src.length ? src[_tmp$4] : $oob();
        } else {
          $oob();
        }
        _tmp = i - 1 | 0;
        _tmp$2 = i > 0;
        continue;
      } else {
        return;
      }
    }
  }
}
function _M0MPC15array10FixedArray12unsafe__blitGRPB17UnsafeMaybeUninitGOWEbEE(dst, dst_offset, src, src_offset, len) {
  if (dst === src && dst_offset < src_offset) {
    let _tmp = 0;
    while (true) {
      const i = _tmp;
      if (i < len) {
        const _tmp$2 = dst_offset + i | 0;
        const _tmp$3 = src_offset + i | 0;
        if (_tmp$2 >>> 0 < dst.length) {
          dst[_tmp$2] = _tmp$3 >>> 0 < src.length ? src[_tmp$3] : $oob();
        } else {
          $oob();
        }
        _tmp = i + 1 | 0;
        continue;
      } else {
        return;
      }
    }
  } else {
    let _tmp = len - 1 | 0;
    let _tmp$2 = len > 0;
    while (true) {
      const i = _tmp;
      const _more = _tmp$2;
      if (_more) {
        const _tmp$3 = dst_offset + i | 0;
        const _tmp$4 = src_offset + i | 0;
        if (_tmp$3 >>> 0 < dst.length) {
          dst[_tmp$3] = _tmp$4 >>> 0 < src.length ? src[_tmp$4] : $oob();
        } else {
          $oob();
        }
        _tmp = i - 1 | 0;
        _tmp$2 = i > 0;
        continue;
      } else {
        return;
      }
    }
  }
}
function _M0MPB18UninitializedArray12unsafe__blitGUiiEE(dst, dst_offset, src, src_offset, len) {
  _M0MPC15array10FixedArray12unsafe__blitGRPB17UnsafeMaybeUninitGRP38opraying8reactive16ReactiveTopology4NodeEE(dst, dst_offset, src, src_offset, len);
}
function _M0MPB18UninitializedArray12unsafe__blitGiE(dst, dst_offset, src, src_offset, len) {
  _M0MPC15array10FixedArray12unsafe__blitGRPB17UnsafeMaybeUninitGiEE(dst, dst_offset, src, src_offset, len);
}
function _M0MPB18UninitializedArray12unsafe__blitGOWEbE(dst, dst_offset, src, src_offset, len) {
  _M0MPC15array10FixedArray12unsafe__blitGRPB17UnsafeMaybeUninitGOWEbEE(dst, dst_offset, src, src_offset, len);
}
function _M0MPB18UninitializedArray23unsafe__make__and__blitGUiiEE(src, allocate_len, src_offset, dst_offset, blit_len) {
  const dst = new Array(allocate_len);
  _M0MPB18UninitializedArray12unsafe__blitGUiiEE(dst, dst_offset, src, src_offset, blit_len);
  return dst;
}
function _M0MPB18UninitializedArray23unsafe__make__and__blitGiE(src, allocate_len, src_offset, dst_offset, blit_len) {
  const dst = new Array(allocate_len);
  _M0MPB18UninitializedArray12unsafe__blitGiE(dst, dst_offset, src, src_offset, blit_len);
  return dst;
}
function _M0MPB18UninitializedArray23unsafe__make__and__blitGOWEbE(src, allocate_len, src_offset, dst_offset, blit_len) {
  const dst = new Array(allocate_len);
  _M0MPB18UninitializedArray12unsafe__blitGOWEbE(dst, dst_offset, src, src_offset, blit_len);
  return dst;
}
function _M0MPB13StringBuilder13write__objectGlE(self, obj) {
  _M0IP016_24default__implPB4Show6outputGlE(obj, { self: self, method_table: _M0FP092moonbitlang_2fcore_2fbuiltin_2fStringBuilder_24as_24_40moonbitlang_2fcore_2fbuiltin_2eLogger });
}
function _M0MPB13StringBuilder13write__objectGiE(self, obj) {
  _M0IP016_24default__implPB4Show6outputGiE(obj, { self: self, method_table: _M0FP092moonbitlang_2fcore_2fbuiltin_2fStringBuilder_24as_24_40moonbitlang_2fcore_2fbuiltin_2eLogger });
}
function _M0MPB13StringBuilder13write__objectGRPB5ArrayGiEE(self, obj) {
  _M0IPC15array5ArrayPB4Show6outputGiE(obj, { self: self, method_table: _M0FP092moonbitlang_2fcore_2fbuiltin_2fStringBuilder_24as_24_40moonbitlang_2fcore_2fbuiltin_2eLogger });
}
function _M0MPB18UninitializedArray23make__and__blit_2einnerGUiiEE(src, allocate_len, len, src_offset, dst_offset) {
  let _tmp;
  if (allocate_len >= 0) {
    let _tmp$2;
    if (len >= 0) {
      let _tmp$3;
      const _p = src.length;
      if (src_offset >= 0 && src_offset <= (_p - len | 0)) {
        _tmp$3 = dst_offset >= 0 && dst_offset <= (allocate_len - len | 0);
      } else {
        _tmp$3 = false;
      }
      _tmp$2 = _tmp$3;
    } else {
      _tmp$2 = false;
    }
    _tmp = _tmp$2;
  } else {
    _tmp = false;
  }
  if (_tmp) {
    return _M0MPB18UninitializedArray23unsafe__make__and__blitGUiiEE(src, allocate_len, src_offset, dst_offset, len);
  } else {
    const _string_builder = _M0MPB13StringBuilder21StringBuilder_2einner(8);
    const _p = "bounds check failed: allocate_len = ";
    _string_builder.val = `${_string_builder.val}${_p}`;
    _M0MPB13StringBuilder13write__objectGiE(_string_builder, allocate_len);
    const _p$2 = ", src_offset = ";
    _string_builder.val = `${_string_builder.val}${_p$2}`;
    _M0MPB13StringBuilder13write__objectGiE(_string_builder, src_offset);
    const _p$3 = ", dst_offset = ";
    _string_builder.val = `${_string_builder.val}${_p$3}`;
    _M0MPB13StringBuilder13write__objectGiE(_string_builder, dst_offset);
    const _p$4 = ", len = ";
    _string_builder.val = `${_string_builder.val}${_p$4}`;
    _M0MPB13StringBuilder13write__objectGiE(_string_builder, len);
    const _p$5 = ", src.length = ";
    _string_builder.val = `${_string_builder.val}${_p$5}`;
    _M0MPB13StringBuilder13write__objectGiE(_string_builder, src.length);
    return $panic(_string_builder.val);
  }
}
function _M0MPB18UninitializedArray23make__and__blit_2einnerGiE(src, allocate_len, len, src_offset, dst_offset) {
  let _tmp;
  if (allocate_len >= 0) {
    let _tmp$2;
    if (len >= 0) {
      let _tmp$3;
      const _p = src.length;
      if (src_offset >= 0 && src_offset <= (_p - len | 0)) {
        _tmp$3 = dst_offset >= 0 && dst_offset <= (allocate_len - len | 0);
      } else {
        _tmp$3 = false;
      }
      _tmp$2 = _tmp$3;
    } else {
      _tmp$2 = false;
    }
    _tmp = _tmp$2;
  } else {
    _tmp = false;
  }
  if (_tmp) {
    return _M0MPB18UninitializedArray23unsafe__make__and__blitGiE(src, allocate_len, src_offset, dst_offset, len);
  } else {
    const _string_builder = _M0MPB13StringBuilder21StringBuilder_2einner(8);
    const _p = "bounds check failed: allocate_len = ";
    _string_builder.val = `${_string_builder.val}${_p}`;
    _M0MPB13StringBuilder13write__objectGiE(_string_builder, allocate_len);
    const _p$2 = ", src_offset = ";
    _string_builder.val = `${_string_builder.val}${_p$2}`;
    _M0MPB13StringBuilder13write__objectGiE(_string_builder, src_offset);
    const _p$3 = ", dst_offset = ";
    _string_builder.val = `${_string_builder.val}${_p$3}`;
    _M0MPB13StringBuilder13write__objectGiE(_string_builder, dst_offset);
    const _p$4 = ", len = ";
    _string_builder.val = `${_string_builder.val}${_p$4}`;
    _M0MPB13StringBuilder13write__objectGiE(_string_builder, len);
    const _p$5 = ", src.length = ";
    _string_builder.val = `${_string_builder.val}${_p$5}`;
    _M0MPB13StringBuilder13write__objectGiE(_string_builder, src.length);
    return $panic(_string_builder.val);
  }
}
function _M0MPB18UninitializedArray23make__and__blit_2einnerGOWEbE(src, allocate_len, len, src_offset, dst_offset) {
  let _tmp;
  if (allocate_len >= 0) {
    let _tmp$2;
    if (len >= 0) {
      let _tmp$3;
      const _p = src.length;
      if (src_offset >= 0 && src_offset <= (_p - len | 0)) {
        _tmp$3 = dst_offset >= 0 && dst_offset <= (allocate_len - len | 0);
      } else {
        _tmp$3 = false;
      }
      _tmp$2 = _tmp$3;
    } else {
      _tmp$2 = false;
    }
    _tmp = _tmp$2;
  } else {
    _tmp = false;
  }
  if (_tmp) {
    return _M0MPB18UninitializedArray23unsafe__make__and__blitGOWEbE(src, allocate_len, src_offset, dst_offset, len);
  } else {
    const _string_builder = _M0MPB13StringBuilder21StringBuilder_2einner(8);
    const _p = "bounds check failed: allocate_len = ";
    _string_builder.val = `${_string_builder.val}${_p}`;
    _M0MPB13StringBuilder13write__objectGiE(_string_builder, allocate_len);
    const _p$2 = ", src_offset = ";
    _string_builder.val = `${_string_builder.val}${_p$2}`;
    _M0MPB13StringBuilder13write__objectGiE(_string_builder, src_offset);
    const _p$3 = ", dst_offset = ";
    _string_builder.val = `${_string_builder.val}${_p$3}`;
    _M0MPB13StringBuilder13write__objectGiE(_string_builder, dst_offset);
    const _p$4 = ", len = ";
    _string_builder.val = `${_string_builder.val}${_p$4}`;
    _M0MPB13StringBuilder13write__objectGiE(_string_builder, len);
    const _p$5 = ", src.length = ";
    _string_builder.val = `${_string_builder.val}${_p$5}`;
    _M0MPB13StringBuilder13write__objectGiE(_string_builder, src.length);
    return $panic(_string_builder.val);
  }
}
function _M0MPB13StringBuilder21StringBuilder_2einner(capacity) {
  return capacity >= 0 ? new _M0TPB13StringBuilder("") : $panic("capacity must be non-negative");
}
function _M0IPB13StringBuilderPB6Logger11write__char(self, ch) {
  self.val = `${self.val}${String.fromCodePoint(ch)}`;
}
function _M0IPB13StringBuilderPB6Logger13write__string(self, str) {
  self.val = `${self.val}${str}`;
}
function _M0IP016_24default__implPB2Eq10not__equalGRP38opraying8reactive16ReactiveTopology4KindE(x, y) {
  return !_M0IP38opraying8reactive16ReactiveTopology4KindPB2Eq5equal(x, y);
}
function _M0FPB14avalanche__acc(acc) {
  let acc$2 = acc;
  acc$2 = acc$2 ^ (acc$2 >>> 15 | 0);
  acc$2 = Math.imul(acc$2, -2048144777) | 0;
  acc$2 = acc$2 ^ (acc$2 >>> 13 | 0);
  acc$2 = Math.imul(acc$2, -1028477379) | 0;
  acc$2 = acc$2 ^ (acc$2 >>> 16 | 0);
  return acc$2;
}
function _M0FPB13finalize__acc(acc) {
  return _M0FPB14avalanche__acc(acc);
}
function _M0IP016_24default__implPB6Logger28write__string__interpolationGRPB13StringBuilderE(self, show) {
  show.method_table.method_0(show.self, { self: self, method_table: _M0FP092moonbitlang_2fcore_2fbuiltin_2fStringBuilder_24as_24_40moonbitlang_2fcore_2fbuiltin_2eLogger });
}
function _M0IP016_24default__implPB6Logger5writeGRPB13StringBuilderE(self, show) {
  show.method_table.method_0(show.self, { self: self, method_table: _M0FP092moonbitlang_2fcore_2fbuiltin_2fStringBuilder_24as_24_40moonbitlang_2fcore_2fbuiltin_2eLogger });
}
function _M0MPC16string6String21clamped__view_2einner(self, start, end) {
  const len = self.length;
  let lo;
  if (start <= 0) {
    lo = 0;
  } else {
    if (start >= len) {
      lo = len;
    } else {
      let _tmp;
      const _p = self.charCodeAt(start);
      if (_p >= 56320 && _p <= 57343) {
        const _p$2 = self.charCodeAt(start - 1 | 0);
        _tmp = _p$2 >= 55296 && _p$2 <= 56319;
      } else {
        _tmp = false;
      }
      if (_tmp) {
        lo = start + 1 | 0;
      } else {
        lo = start;
      }
    }
  }
  let hi;
  if (end === undefined) {
    hi = len;
  } else {
    const _Some = end;
    const _e = _Some;
    if (_e <= 0) {
      hi = 0;
    } else {
      if (_e >= len) {
        hi = len;
      } else {
        let _tmp;
        const _p = self.charCodeAt(_e);
        if (_p >= 56320 && _p <= 57343) {
          const _p$2 = self.charCodeAt(_e - 1 | 0);
          _tmp = _p$2 >= 55296 && _p$2 <= 56319;
        } else {
          _tmp = false;
        }
        if (_tmp) {
          hi = _e - 1 | 0;
        } else {
          hi = _e;
        }
      }
    }
  }
  return lo >= hi ? new _M0TPC16string10StringView(self, lo, lo) : new _M0TPC16string10StringView(self, lo, hi);
}
function _M0IP016_24default__implPB6Logger16write__substringGRPB13StringBuilderE(self, value, start, len) {
  _M0IPB13StringBuilderPB6Logger11write__view(self, _M0MPC16string6String21clamped__view_2einner(value, start, start + len | 0));
}
function _M0IP016_24default__implPB4Show6outputGlE(self, logger) {
  logger.method_table.method_0(logger.self, _M0IPC15int645Int64PB4Show10to__string(self));
}
function _M0IP016_24default__implPB4Show6outputGiE(self, logger) {
  logger.method_table.method_0(logger.self, _M0IPC13int3IntPB4Show10to__string(self));
}
function _M0MPB4Iter4nextGiE(self) {
  const _func = self.f;
  const result = _func();
  const _bind = self.size_hint;
  if (result === undefined) {
    self.size_hint = _M0MPB4Iter4nextN6constrS286GiE;
  } else {
    if (_bind === undefined) {
    } else {
      const _Some = _bind;
      const _n = _Some;
      self.size_hint = _n > 0 ? _n - 1 | 0 : _M0MPB4Iter4nextN6constrS285GiE;
    }
  }
  return result;
}
function _M0MPB6Logger19write__iter_2einnerGiE(self, iter, prefix, suffix, sep, trailing) {
  self.method_table.method_0(self.self, prefix);
  if (trailing) {
    while (true) {
      const _bind = _M0MPB4Iter4nextGiE(iter);
      if (_bind === undefined) {
        break;
      } else {
        const _Some = _bind;
        const _x = _Some;
        _M0MPB6Logger13write__objectGiE(self, _x);
        self.method_table.method_0(self.self, sep);
        continue;
      }
    }
  } else {
    const _bind = _M0MPB4Iter4nextGiE(iter);
    if (_bind === undefined) {
    } else {
      const _Some = _bind;
      const _x = _Some;
      _M0MPB6Logger13write__objectGiE(self, _x);
      while (true) {
        const _bind$2 = _M0MPB4Iter4nextGiE(iter);
        if (_bind$2 === undefined) {
          break;
        } else {
          const _Some$2 = _bind$2;
          const _x$2 = _Some$2;
          self.method_table.method_0(self.self, sep);
          _M0MPB6Logger13write__objectGiE(self, _x$2);
          continue;
        }
      }
    }
  }
  self.method_table.method_0(self.self, suffix);
}
function _M0MPC13int3Int18to__string_2einner(self, radix) {
  return _M0FPB19int__to__string__js(self, radix);
}
function _M0MPC15int645Int6418to__string_2einner(self, radix) {
  return _M0FPB21int64__to__string__js(self, radix);
}
function _M0MPB4Iter4IterGiE(f, size_hint) {
  let size_hint$2;
  if (size_hint === undefined) {
    size_hint$2 = undefined;
  } else {
    const _Some = size_hint;
    const _n = _Some;
    size_hint$2 = _n > 0 ? _n : _M0MPB4Iter4IterN6constrS314GiE;
  }
  return new _M0TPB4IterGiE(f, size_hint$2);
}
function _M0MPC16string10StringView9to__owned(self) {
  return self.str.substring(self.start, self.end);
}
function _M0IPB13StringBuilderPB6Logger11write__view(self, str) {
  self.val = `${self.val}${_M0MPC16string10StringView9to__owned(str)}`;
}
function _M0FPB23array__growth__capacity(current, len, required) {
  if (required < len) {
    $panic("Array capacity overflow");
  }
  const start = current === 0 ? 8 : current;
  let _tmp = start;
  while (true) {
    const space = _tmp;
    if (space < required) {
      const next = Math.imul(space, 2) | 0;
      if (next <= space) {
        return required;
      }
      _tmp = next;
      continue;
    } else {
      return space;
    }
  }
}
function _M0MPC15array5Array8capacityGUiiEE(self) {
  return self.buf.length;
}
function _M0MPC15array5Array8capacityGiE(self) {
  return self.buf.length;
}
function _M0MPC15array5Array8capacityGOWEbE(self) {
  return self.buf.length;
}
function _M0MPC15array5Array14resize__bufferGUiiEE(self, new_capacity) {
  const old_buf = self.buf;
  self.buf = [];
  const len = self.len;
  const copy_len = len < new_capacity ? len : new_capacity;
  const new_buf = _M0MPB18UninitializedArray23make__and__blit_2einnerGUiiEE(old_buf, new_capacity, copy_len, 0, 0);
  self.buf = new_buf;
}
function _M0MPC15array5Array14resize__bufferGiE(self, new_capacity) {
  const old_buf = self.buf;
  self.buf = [];
  const len = self.len;
  const copy_len = len < new_capacity ? len : new_capacity;
  const new_buf = _M0MPB18UninitializedArray23make__and__blit_2einnerGiE(old_buf, new_capacity, copy_len, 0, 0);
  self.buf = new_buf;
}
function _M0MPC15array5Array14resize__bufferGOWEbE(self, new_capacity) {
  const old_buf = self.buf;
  self.buf = [];
  const len = self.len;
  const copy_len = len < new_capacity ? len : new_capacity;
  const new_buf = _M0MPB18UninitializedArray23make__and__blit_2einnerGOWEbE(old_buf, new_capacity, copy_len, 0, 0);
  self.buf = new_buf;
}
function _M0MPC15array5Array7reallocGUiiEE(self, required) {
  const old_cap = _M0MPC15array5Array8capacityGUiiEE(self);
  const new_cap = _M0FPB23array__growth__capacity(old_cap, self.len, required);
  _M0MPC15array5Array14resize__bufferGUiiEE(self, new_cap);
}
function _M0MPC15array5Array7reallocGiE(self, required) {
  const old_cap = _M0MPC15array5Array8capacityGiE(self);
  const new_cap = _M0FPB23array__growth__capacity(old_cap, self.len, required);
  _M0MPC15array5Array14resize__bufferGiE(self, new_cap);
}
function _M0MPC15array5Array7reallocGOWEbE(self, required) {
  const old_cap = _M0MPC15array5Array8capacityGOWEbE(self);
  const new_cap = _M0FPB23array__growth__capacity(old_cap, self.len, required);
  _M0MPC15array5Array14resize__bufferGOWEbE(self, new_cap);
}
function _M0MPC15array5Array4pushGUiiEE(self, value) {
  if (self.len === self.buf.length) {
    _M0MPC15array5Array7reallocGUiiEE(self, self.len + 1 | 0);
  }
  const length = self.len;
  self.buf[length] = value;
  self.len = length + 1 | 0;
}
function _M0MPC15array5Array4pushGiE(self, value) {
  if (self.len === self.buf.length) {
    _M0MPC15array5Array7reallocGiE(self, self.len + 1 | 0);
  }
  const length = self.len;
  self.buf[length] = value;
  self.len = length + 1 | 0;
}
function _M0MPC15array5Array4pushGOWEbE(self, value) {
  if (self.len === self.buf.length) {
    _M0MPC15array5Array7reallocGOWEbE(self, self.len + 1 | 0);
  }
  const length = self.len;
  self.buf[length] = value;
  self.len = length + 1 | 0;
}
function _M0IPC13int3IntPB4Show10to__string(self) {
  return _M0MPC13int3Int18to__string_2einner(self, 10);
}
function _M0IPC15int645Int64PB4Show10to__string(self) {
  return _M0MPC15int645Int6418to__string_2einner(self, 10);
}
function _M0MPC15array9ArrayView4iterGiE(self) {
  const i = new _M0TPB8MutLocalGiE(0);
  const len = self.end - self.start | 0;
  return _M0MPB4Iter4IterGiE(() => {
    if (i.val < len) {
      const elem = self.buf[self.start + i.val | 0];
      i.val = i.val + 1 | 0;
      return elem;
    } else {
      return undefined;
    }
  }, len);
}
function _M0MPC15array5Array4iterGiE(self) {
  return _M0MPC15array9ArrayView4iterGiE(new _M0TPB9ArrayViewGiE(self.buf, 0, self.len));
}
function _M0IPC15array5ArrayPB4Show6outputGiE(self, logger) {
  _M0MPB6Logger19write__iter_2einnerGiE(logger, _M0MPC15array5Array4iterGiE(self), "[", "]", ", ", false);
}
function _M0MPC15array5Array20unsafe__make__uninitGiE(len) {
  return new _M0TPB5ArrayGiE(new Array(len), len);
}
function _M0MPC15array5Array20unsafe__make__uninitGOWEbE(len) {
  return new _M0TPB5ArrayGOWEbE(new Array(len), len);
}
function _M0FPB21calc__grow__threshold(capacity) {
  return (Math.imul(capacity / 16 | 0, 13) | 0) + ((Math.imul(capacity % 16 | 0, 13) | 0) / 16 | 0) | 0;
}
function _M0MPC13int3Int20next__power__of__two(self) {
  if (self >= 0) {
    if (self <= 1) {
      return 1;
    }
    if (self > 1073741824) {
      return 1073741824;
    }
    return (2147483647 >> (Math.clz32(self - 1 | 0) - 1 | 0)) + 1 | 0;
  } else {
    return $panic();
  }
}
function _M0FPB8new__mapGiuE(capacity) {
  const capacity$2 = _M0MPC13int3Int20next__power__of__two(capacity);
  const _bind = capacity$2 - 1 | 0;
  const _bind$2 = _M0FPB21calc__grow__threshold(capacity$2);
  const _bind$3 = $make_array_len_and_init(capacity$2, undefined);
  const _bind$4 = undefined;
  return new _M0TPB3MapGiuE(_bind$3, 0, capacity$2, _bind, _bind$2, _bind$4, -1);
}
function _M0FPB21capacity__for__length(length) {
  if (length <= _M0FPB21calc__grow__threshold(1073741824)) {
    let capacity = _M0MPC13int3Int20next__power__of__two(length);
    if (length > _M0FPB21calc__grow__threshold(capacity)) {
      capacity = Math.imul(capacity, 2) | 0;
    }
    return capacity;
  } else {
    return $panic("Map capacity overflow");
  }
}
function _M0MPB3Map20add__entry__to__tailGiuE(self, idx, entry) {
  const _bind = self.tail;
  if (_bind === -1) {
    self.head = entry;
  } else {
    const _tmp = self.entries;
    const _p = _bind >>> 0 < _tmp.length ? _tmp[_bind] : $oob();
    let _tmp$2;
    if (_p === undefined) {
      _tmp$2 = $panic();
    } else {
      const _p$2 = _p;
      _tmp$2 = _p$2;
    }
    _tmp$2.next = entry;
  }
  self.tail = idx;
  self.entries[idx] = entry;
  self.size = self.size + 1 | 0;
}
function _M0MPB3Map10set__entryGiuE(self, entry, new_idx) {
  const _bind = entry.next;
  if (_bind === undefined) {
    self.tail = new_idx;
  } else {
    const _Some = _bind;
    const _next = _Some;
    _next.prev = new_idx;
  }
  self.entries[new_idx] = entry;
}
function _M0MPB3Map10push__awayGiuE(self, idx, entry) {
  let _tmp = entry.psl + 1 | 0;
  let _tmp$2 = idx + 1 & self.capacity_mask;
  let _tmp$3 = entry;
  while (true) {
    const psl = _tmp;
    const idx$2 = _tmp$2;
    const entry$2 = _tmp$3;
    const _bind = self.entries[idx$2];
    if (_bind === undefined) {
      entry$2.psl = psl;
      _M0MPB3Map10set__entryGiuE(self, entry$2, idx$2);
      return;
    } else {
      const _Some = _bind;
      const _curr_entry = _Some;
      if (psl > _curr_entry.psl) {
        entry$2.psl = psl;
        _M0MPB3Map10set__entryGiuE(self, entry$2, idx$2);
        _tmp = _curr_entry.psl + 1 | 0;
        _tmp$2 = idx$2 + 1 & self.capacity_mask;
        _tmp$3 = _curr_entry;
        continue;
      } else {
        _tmp = psl + 1 | 0;
        _tmp$2 = idx$2 + 1 & self.capacity_mask;
        continue;
      }
    }
  }
}
function _M0MPB3Map20rehash__place__entryGiuE(self, outer) {
  const hash = outer.hash;
  let _tmp = 0;
  let _tmp$2 = hash & self.capacity_mask;
  while (true) {
    const psl = _tmp;
    const idx = _tmp$2;
    const _bind = self.entries[idx];
    if (_bind === undefined) {
      outer.psl = psl;
      outer.prev = self.tail;
      _M0MPB3Map20add__entry__to__tailGiuE(self, idx, outer);
      return undefined;
    } else {
      const _Some = _bind;
      const _curr = _Some;
      if (psl > _curr.psl) {
        _M0MPB3Map10push__awayGiuE(self, idx, _curr);
        outer.psl = psl;
        outer.prev = self.tail;
        _M0MPB3Map20add__entry__to__tailGiuE(self, idx, outer);
        return undefined;
      } else {
        _tmp = psl + 1 | 0;
        _tmp$2 = idx + 1 & self.capacity_mask;
        continue;
      }
    }
  }
}
function _M0MPB3Map4growGiuE(self) {
  const old_head = self.head;
  const new_capacity = self.capacity << 1;
  self.entries = $make_array_len_and_init(new_capacity, undefined);
  self.capacity = new_capacity;
  self.capacity_mask = new_capacity - 1 | 0;
  self.grow_at = _M0FPB21calc__grow__threshold(self.capacity);
  self.size = 0;
  self.head = undefined;
  self.tail = -1;
  let _tmp = old_head;
  while (true) {
    const x = _tmp;
    if (x === undefined) {
      return;
    } else {
      const _Some = x;
      const _e = _Some;
      const next_in_chain = _e.next;
      _e.next = undefined;
      _M0MPB3Map20rehash__place__entryGiuE(self, _e);
      _tmp = next_in_chain;
      continue;
    }
  }
}
function _M0MPB3Map15set__with__hashGiuE(self, key, value, hash) {
  let _tmp = 0;
  let _tmp$2 = hash & self.capacity_mask;
  while (true) {
    const psl = _tmp;
    const idx = _tmp$2;
    const _bind = self.entries[idx];
    if (_bind === undefined) {
      if (self.size >= self.grow_at) {
        _M0MPB3Map4growGiuE(self);
        _tmp = 0;
        _tmp$2 = hash & self.capacity_mask;
        continue;
      }
      const _bind$2 = self.tail;
      const _bind$3 = undefined;
      const entry = new _M0TPB5EntryGiuE(_bind$2, _bind$3, psl, hash, key, value);
      _M0MPB3Map20add__entry__to__tailGiuE(self, idx, entry);
      return undefined;
    } else {
      const _Some = _bind;
      const _curr_entry = _Some;
      if (_curr_entry.hash === hash && _curr_entry.key === key) {
        _curr_entry.value = value;
        return undefined;
      }
      if (psl > _curr_entry.psl) {
        if (self.size >= self.grow_at) {
          _M0MPB3Map4growGiuE(self);
          _tmp = 0;
          _tmp$2 = hash & self.capacity_mask;
          continue;
        }
        _M0MPB3Map10push__awayGiuE(self, idx, _curr_entry);
        const _bind$2 = self.tail;
        const _bind$3 = undefined;
        const entry = new _M0TPB5EntryGiuE(_bind$2, _bind$3, psl, hash, key, value);
        _M0MPB3Map20add__entry__to__tailGiuE(self, idx, entry);
        return undefined;
      }
      _tmp = psl + 1 | 0;
      _tmp$2 = idx + 1 & self.capacity_mask;
      continue;
    }
  }
}
function _M0MPB3Map3setGiuE(self, key, value) {
  _M0MPB3Map15set__with__hashGiuE(self, key, value, _M0IPC13int3IntPB4Hash4hash(key));
}
function _M0MPB3Map3MapGiuE(arr, capacity) {
  const length = arr.end - arr.start | 0;
  let capacity$2;
  if (capacity === undefined) {
    capacity$2 = length === 0 ? 8 : _M0FPB21capacity__for__length(length);
  } else {
    const _Some = capacity;
    const _capacity = _Some;
    capacity$2 = _capacity >= 0 ? _M0FPB21capacity__for__length(_capacity > length ? _capacity : length) : $panic("capacity must be non-negative");
  }
  const m = _M0FPB8new__mapGiuE(capacity$2);
  const _bind = arr.end - arr.start | 0;
  let _tmp = 0;
  while (true) {
    const _ = _tmp;
    if (_ < _bind) {
      const e = arr.buf[arr.start + _ | 0];
      _M0MPB3Map3setGiuE(m, e._0, e._1);
      _tmp = _ + 1 | 0;
      continue;
    } else {
      break;
    }
  }
  return m;
}
function _M0MPB3Map8containsGiuE(self, key) {
  const hash = _M0IPC13int3IntPB4Hash4hash(key);
  let _tmp = 0;
  let _tmp$2 = hash & self.capacity_mask;
  while (true) {
    const i = _tmp;
    const idx = _tmp$2;
    const _bind = self.entries[idx];
    if (_bind === undefined) {
      return false;
    } else {
      const _Some = _bind;
      const _entry = _Some;
      if (_entry.hash === hash && _entry.key === key) {
        return true;
      }
      if (i > _entry.psl) {
        return false;
      }
      _tmp = i + 1 | 0;
      _tmp$2 = idx + 1 & self.capacity_mask;
      continue;
    }
  }
}
function _M0MPB3Map13remove__entryGiuE(self, entry) {
  const _bind = entry.prev;
  if (_bind === -1) {
    self.head = entry.next;
  } else {
    const _tmp = self.entries;
    const _p = _bind >>> 0 < _tmp.length ? _tmp[_bind] : $oob();
    let _tmp$2;
    if (_p === undefined) {
      _tmp$2 = $panic();
    } else {
      const _p$2 = _p;
      _tmp$2 = _p$2;
    }
    _tmp$2.next = entry.next;
  }
  const _bind$2 = entry.next;
  if (_bind$2 === undefined) {
    self.tail = entry.prev;
    return;
  } else {
    const _Some = _bind$2;
    const _next = _Some;
    _next.prev = entry.prev;
    return;
  }
}
function _M0MPB3Map11shift__backGiuE(self, idx) {
  let _tmp = idx;
  while (true) {
    const cur = _tmp;
    const next = cur + 1 & self.capacity_mask;
    _L: {
      const _bind = self.entries[next];
      if (_bind === undefined) {
        break _L;
      } else {
        const _Some = _bind;
        const _x = _Some;
        const _x$2 = _x.psl;
        if (_x$2 === 0) {
          break _L;
        } else {
          _x.psl = _x.psl - 1 | 0;
          _M0MPB3Map10set__entryGiuE(self, _x, cur);
          _tmp = next;
          continue;
        }
      }
    }
    self.entries[cur] = undefined;
    return;
  }
}
function _M0MPB3Map18remove__with__hashGiuE(self, key, hash) {
  let _tmp = 0;
  let _tmp$2 = hash & self.capacity_mask;
  while (true) {
    const i = _tmp;
    const idx = _tmp$2;
    const _bind = self.entries[idx];
    if (_bind === undefined) {
      return;
    } else {
      const _Some = _bind;
      const _entry = _Some;
      if (_entry.hash === hash && _entry.key === key) {
        _M0MPB3Map13remove__entryGiuE(self, _entry);
        _M0MPB3Map11shift__backGiuE(self, idx);
        self.size = self.size - 1 | 0;
        return;
      }
      if (i > _entry.psl) {
        return;
      }
      _tmp = i + 1 | 0;
      _tmp$2 = idx + 1 & self.capacity_mask;
      continue;
    }
  }
}
function _M0MPB3Map6removeGiuE(self, key) {
  _M0MPB3Map18remove__with__hashGiuE(self, key, _M0IPC13int3IntPB4Hash4hash(key));
}
function _M0MPC15array10FixedArray12fill_2einnerGORPB5EntryGiuEE(self, value, start, end) {
  const array_length = self.length;
  if (array_length > 0) {
    if (start >= 0 && start < array_length) {
      let length;
      if (end === undefined) {
        length = array_length - start | 0;
      } else {
        const _Some = end;
        const _e = _Some;
        length = _e >= start && _e <= array_length ? _e - start | 0 : $panic();
      }
      self.fill(value, start, start + length);
      return;
    } else {
      $panic();
      return;
    }
  } else {
    return;
  }
}
function _M0MPB3Map5clearGiuE(self) {
  _M0MPC15array10FixedArray12fill_2einnerGORPB5EntryGiuEE(self.entries, undefined, 0, undefined);
  self.size = 0;
  self.head = undefined;
  self.tail = -1;
}
function _M0IPC13int3IntPB4Hash4hash(self) {
  const acc = (((_M0FPB4seed >>> 0) + (374761393 >>> 0) | 0) >>> 0) + (4 >>> 0) | 0;
  return _M0FPB13finalize__acc(_M0FPB13consume4__acc(acc, self));
}
function _M0FPB7printlnGsE(input) {
  console.log(input);
}
function _M0MPC15array5Array12unsafe__blitGiE(dst, dst_offset, src, src_offset, len) {
  _M0MPC15array10FixedArray12unsafe__blitGRPB17UnsafeMaybeUninitGiEE(dst.buf, dst_offset, src.buf, src_offset, len);
}
function _M0MPC15array5Array4makeGOWEbE(len, elem) {
  const arr = _M0MPC15array5Array20unsafe__make__uninitGOWEbE(len);
  let _tmp = 0;
  while (true) {
    const i = _tmp;
    if (i < len) {
      arr.buf[i] = elem;
      _tmp = i + 1 | 0;
      continue;
    } else {
      break;
    }
  }
  return arr;
}
function _M0MPC15array5Array3popGiE(self) {
  const len = self.len;
  if (len === 0) {
    return undefined;
  } else {
    const index = len - 1 | 0;
    const v = self.buf[index];
    self.len = index;
    return v;
  }
}
function _M0MPC15array5Array3popGRPB5ArrayGUiiEEE(self) {
  const len = self.len;
  if (len === 0) {
    return undefined;
  } else {
    const index = len - 1 | 0;
    const v = self.buf[index];
    self.len = index;
    return v;
  }
}
function _M0MPC15array5Array11unsafe__popGUiiEE(self) {
  const len = self.len;
  if (len !== 0) {
    const index = len - 1 | 0;
    const v = self.buf[index];
    self.len = index;
    return v;
  } else {
    return $panic();
  }
}
function _M0MPC15array5Array11unsafe__popGiE(self) {
  const len = self.len;
  if (len !== 0) {
    const index = len - 1 | 0;
    const v = self.buf[index];
    self.len = index;
    return v;
  } else {
    return $panic();
  }
}
function _M0MPC15array5Array11unsafe__popGOWEbE(self) {
  const len = self.len;
  if (len !== 0) {
    const index = len - 1 | 0;
    const v = self.buf[index];
    self.len = index;
    return v;
  } else {
    return $panic();
  }
}
function _M0MPC15array5Array4copyGiE(self) {
  const len = self.len;
  if (len === 0) {
    return new _M0TPB5ArrayGiE([], 0);
  }
  const arr = _M0MPC15array5Array20unsafe__make__uninitGiE(len);
  _M0MPC15array5Array12unsafe__blitGiE(arr, 0, self, 0, len);
  return arr;
}
function _M0MPC15array5Array5clearGUiiEE(self) {
  if (0 <= self.len) {
    self.len = 0;
    return;
  } else {
    $panic();
    return;
  }
}
function _M0MPC15array5Array5clearGiE(self) {
  if (0 <= self.len) {
    self.len = 0;
    return;
  } else {
    $panic();
    return;
  }
}
function _M0MPC15array5Array8containsGUiiEE(self, value) {
  const _bind = self.len;
  const _bind$2 = self.buf;
  let _tmp = 0;
  while (true) {
    const _ = _tmp;
    if (_ < _bind) {
      const v = _bind$2[_];
      if (v._0 === value._0 && v._1 === value._1) {
        return true;
      }
      _tmp = _ + 1 | 0;
      continue;
    } else {
      return false;
    }
  }
}
function _M0IP38opraying8reactive16ReactiveTopology4KindPB2Eq5equal(_x_488, _x_489) {
  switch (_x_488) {
    case 0: {
      if (_x_489 === 0) {
        return true;
      } else {
        return false;
      }
    }
    case 1: {
      if (_x_489 === 1) {
        return true;
      } else {
        return false;
      }
    }
    case 2: {
      if (_x_489 === 2) {
        return true;
      } else {
        return false;
      }
    }
    case 3: {
      if (_x_489 === 3) {
        return true;
      } else {
        return false;
      }
    }
    case 4: {
      if (_x_489 === 4) {
        return true;
      } else {
        return false;
      }
    }
    default: {
      if (_x_489 === 5) {
        return true;
      } else {
        return false;
      }
    }
  }
}
function _M0MP38opraying8reactive16ReactiveTopology4Node3new(kind, generation) {
  return new _M0TP38opraying8reactive16ReactiveTopology4Node(kind, generation, 0, false, false, 0, undefined, undefined, 18446744073709551615n, new _M0TPB5ArrayGiE([], 0), new _M0TPB5ArrayGiE([], 0), undefined, undefined, new _M0TPB5ArrayGiE([], 0), new _M0TPB5ArrayGiE([], 0), undefined, -1, -1, undefined, undefined, undefined, undefined, false, false);
}
function _M0MP38opraying8reactive16ReactiveTopology4Node5reset(self, kind, generation) {
  self.kind = kind;
  self.generation = generation;
  self.state = 0;
  self.lazy_eval = false;
  self.running = false;
  self.track_cursor = 0;
  self.run = undefined;
  self.on_release = undefined;
  self.updated_at = 18446744073709551615n;
  _M0MPC15array5Array5clearGiE(self.src_id);
  _M0MPC15array5Array5clearGiE(self.src_slot);
  self.src_proj = undefined;
  self.src_seen = undefined;
  _M0MPC15array5Array5clearGiE(self.obs_id);
  _M0MPC15array5Array5clearGiE(self.obs_slot);
  self.obs_proj = undefined;
  self.owner = -1;
  self.owner_slot = -1;
  const _bind = self.owned;
  if (_bind === undefined) {
  } else {
    const _Some = _bind;
    const _o = _Some;
    _M0MPC15array5Array5clearGUiiEE(_o);
  }
  self.cleanups = undefined;
  self.context = undefined;
  self.parking = undefined;
  self.handle = false;
  self.disposed = false;
}
function _M0MP38opraying8reactive16ReactiveTopology4Node15is__computation(self) {
  const _bind = self.kind;
  switch (_bind) {
    case 1: {
      return true;
    }
    case 2: {
      return true;
    }
    case 3: {
      return true;
    }
    default: {
      return false;
    }
  }
}
function _M0MP38opraying8reactive16ReactiveTopology4Node11push__owned(self, child, gen) {
  const _bind = self.owned;
  if (_bind === undefined) {
    self.owned = new _M0TPB5ArrayGUiiEE([{ _0: child, _1: gen }], 1);
    return 0;
  } else {
    const _Some = _bind;
    const _o = _Some;
    _M0MPC15array5Array4pushGUiiEE(_o, { _0: child, _1: gen });
    return _o.len - 1 | 0;
  }
}
function _M0MP38opraying8reactive16ReactiveTopology4Node13push__cleanup(self, f) {
  const _bind = self.cleanups;
  if (_bind === undefined) {
    self.cleanups = new _M0TPB5ArrayGWEuE([f], 1);
    return;
  } else {
    const _Some = _bind;
    const _cs = _Some;
    _M0MPC15array5Array4pushGUiiEE(_cs, f);
    return;
  }
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology3new() {
  return new _M0TP38opraying8reactive16ReactiveTopology8Topology(new _M0TPB5ArrayGRP38opraying8reactive16ReactiveTopology4NodeE([], 0), new _M0TPB5ArrayGiE([], 0), -1, -1, undefined, undefined, 0n, 0n, new _M0TPB5ArrayGUiRPC15error5ErrorEE([], 0), false, 0, new _M0TPB5ArrayGiE([], 0), new _M0TPB5ArrayGiE([], 0), new _M0TPB5ArrayGRPB5ArrayGUiiEEE([], 0), undefined, false, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n);
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology11take__queue(self) {
  const _bind = _M0MPC15array5Array3popGRPB5ArrayGUiiEEE(self.queue_pool);
  if (_bind === undefined) {
    return new _M0TPB5ArrayGUiiEE([], 0);
  } else {
    const _Some = _bind;
    return _Some;
  }
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology14recycle__queue(self, q) {
  if (self.queue_pool.len < 8) {
    _M0MPC15array5Array5clearGUiiEE(q);
    _M0MPC15array5Array4pushGUiiEE(self.queue_pool, q);
    return;
  } else {
    return;
  }
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology5alloc(self, kind) {
  const _bind = _M0MPC15array5Array3popGiE(self.free);
  if (_bind === undefined) {
    _M0MPC15array5Array4pushGUiiEE(self.nodes, _M0MP38opraying8reactive16ReactiveTopology4Node3new(kind, 1));
    return self.nodes.len - 1 | 0;
  } else {
    const _Some = _bind;
    const _id = _Some;
    const _bind$2 = self.nodes;
    if (_id < 0 || _id >= _bind$2.len) {
      $panic();
    }
    const n = _bind$2.buf[_id];
    const generation = n.generation + 1 | 0;
    _M0MP38opraying8reactive16ReactiveTopology4Node5reset(n, kind, generation <= 0 ? 1 : generation);
    return _id;
  }
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology12signal__node(self) {
  const id = _M0MP38opraying8reactive16ReactiveTopology8Topology5alloc(self, 0);
  const _bind = self.nodes;
  if (id < 0 || id >= _bind.len) {
    $panic();
  }
  _bind.buf[id].handle = true;
  return id;
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology15is__live__owner(self, id) {
  if (id >= 0) {
    let _tmp;
    if (id < self.nodes.len) {
      const _bind = self.nodes;
      if (id < 0 || id >= _bind.len) {
        $panic();
      }
      _tmp = !_bind.buf[id].disposed;
    } else {
      _tmp = false;
    }
    return _tmp;
  } else {
    return false;
  }
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology14clear__parking(self, id) {
  const _bind = self.nodes;
  if (id < 0 || id >= _bind.len) {
    $panic();
  }
  const _bind$2 = _bind.buf[id].parking;
  if (_bind$2 === undefined) {
    return;
  } else {
    const _Some = _bind$2;
    const _p = _Some;
    if (_p.parked) {
      _p.parked = false;
      self.parked_count = self.parked_count - 1 | 0;
    }
    _M0MPC15array5Array5clearGUiiEE(_p.deferred);
    const _bind$3 = self.nodes;
    if (id < 0 || id >= _bind$3.len) {
      $panic();
    }
    _bind$3.buf[id].parking = undefined;
    return;
  }
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology18drop__own__context(self, id) {
  const _bind = self.nodes;
  if (id < 0 || id >= _bind.len) {
    $panic();
  }
  const n = _bind.buf[id];
  let cur = n.context;
  while (true) {
    _L: {
      _L$2: {
        const _bind$2 = cur;
        if (_bind$2 === undefined) {
          break _L$2;
        } else {
          const _Some = _bind$2;
          const _f = _Some;
          if (_f.origin === id) {
            const _func = _f.release;
            _func();
            cur = _f.parent;
          } else {
            break _L$2;
          }
        }
        break _L;
      }
      break;
    }
    continue;
  }
  n.context = cur;
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology13drop__context(self, id) {
  _M0MP38opraying8reactive16ReactiveTopology8Topology18drop__own__context(self, id);
  const _bind = self.nodes;
  if (id < 0 || id >= _bind.len) {
    $panic();
  }
  _bind.buf[id].context = undefined;
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology9drop__run(self, id) {
  const _bind = self.nodes;
  if (id < 0 || id >= _bind.len) {
    $panic();
  }
  const n = _bind.buf[id];
  n.run = undefined;
  const _bind$2 = n.on_release;
  if (_bind$2 === undefined) {
    return;
  } else {
    const _Some = _bind$2;
    const _f = _Some;
    n.on_release = undefined;
    _f();
    return;
  }
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology7release(self, id) {
  _M0MP38opraying8reactive16ReactiveTopology8Topology14clear__parking(self, id);
  _M0MP38opraying8reactive16ReactiveTopology8Topology13drop__context(self, id);
  _M0MP38opraying8reactive16ReactiveTopology8Topology9drop__run(self, id);
  const _bind = self.nodes;
  if (id < 0 || id >= _bind.len) {
    $panic();
  }
  const n = _bind.buf[id];
  n.kind = 5;
  n.handle = false;
  n.disposed = true;
  _M0MPC15array5Array4pushGiE(self.free, id);
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology11context__of(self, owner) {
  if (!_M0MP38opraying8reactive16ReactiveTopology8Topology15is__live__owner(self, owner)) {
    return undefined;
  }
  const _bind = self.nodes;
  if (owner < 0 || owner >= _bind.len) {
    $panic();
  }
  return _bind.buf[owner].context;
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology11computation(self, kind, run, on_release) {
  const id = _M0MP38opraying8reactive16ReactiveTopology8Topology5alloc(self, kind);
  const owner = self.owner;
  const context = _M0MP38opraying8reactive16ReactiveTopology8Topology11context__of(self, owner);
  const _bind = self.nodes;
  if (id < 0 || id >= _bind.len) {
    $panic();
  }
  const n = _bind.buf[id];
  n.run = run;
  n.on_release = on_release;
  n.state = 1;
  const live_owner = _M0MP38opraying8reactive16ReactiveTopology8Topology15is__live__owner(self, owner);
  n.owner = live_owner ? owner : -1;
  n.context = context;
  if (live_owner) {
    const _bind$2 = self.nodes;
    if (owner < 0 || owner >= _bind$2.len) {
      $panic();
    }
    n.owner_slot = _M0MP38opraying8reactive16ReactiveTopology4Node11push__owned(_bind$2.buf[owner], id, n.generation);
  }
  return id;
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology10root__node(self, owned_by_parent) {
  const current = self.owner;
  const id = _M0MP38opraying8reactive16ReactiveTopology8Topology5alloc(self, 4);
  const context = _M0MP38opraying8reactive16ReactiveTopology8Topology11context__of(self, current);
  const _bind = self.nodes;
  if (id < 0 || id >= _bind.len) {
    $panic();
  }
  const n = _bind.buf[id];
  const live_owner = _M0MP38opraying8reactive16ReactiveTopology8Topology15is__live__owner(self, current);
  n.owner = live_owner ? current : -1;
  n.context = context;
  if (owned_by_parent && live_owner) {
    const _bind$2 = self.nodes;
    if (current < 0 || current >= _bind$2.len) {
      $panic();
    }
    n.owner_slot = _M0MP38opraying8reactive16ReactiveTopology4Node11push__owned(_bind$2.buf[current], id, n.generation);
  }
  return id;
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology7context(self) {
  return _M0MP38opraying8reactive16ReactiveTopology8Topology11context__of(self, self.owner);
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology14provide__frame(self, key, slot, release) {
  const owner = self.owner;
  if (!_M0MP38opraying8reactive16ReactiveTopology8Topology15is__live__owner(self, owner)) {
    release();
    return false;
  }
  const _bind = self.nodes;
  if (owner < 0 || owner >= _bind.len) {
    $panic();
  }
  const parent = _bind.buf[owner].context;
  const _bind$2 = self.nodes;
  if (owner < 0 || owner >= _bind$2.len) {
    $panic();
  }
  _bind$2.buf[owner].context = new _M0TP38opraying8reactive16ReactiveTopology5Frame(parent, key, slot, owner, release);
  return true;
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology13lookup__frame(self, key) {
  let _tmp = _M0MP38opraying8reactive16ReactiveTopology8Topology7context(self);
  while (true) {
    const frame = _tmp;
    if (frame === undefined) {
      return undefined;
    } else {
      const _Some = frame;
      const _f = _Some;
      if (_f.key === key) {
        return _f.slot;
      } else {
        _tmp = _f.parent;
        continue;
      }
    }
  }
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology4live(self, id, generation) {
  if (id >= 0) {
    let _tmp;
    if (id < self.nodes.len) {
      let _tmp$2;
      const _bind = self.nodes;
      if (id < 0 || id >= _bind.len) {
        $panic();
      }
      if (_bind.buf[id].generation === generation) {
        const _bind$2 = self.nodes;
        if (id < 0 || id >= _bind$2.len) {
          $panic();
        }
        _tmp$2 = _M0IP016_24default__implPB2Eq10not__equalGRP38opraying8reactive16ReactiveTopology4KindE(_bind$2.buf[id].kind, 5);
      } else {
        _tmp$2 = false;
      }
      _tmp = _tmp$2;
    } else {
      _tmp = false;
    }
    return _tmp;
  } else {
    return false;
  }
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology5slots(self) {
  return { _0: self.nodes.len - self.free.len | 0, _1: self.nodes.len };
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology17truncate__sources(self, id, keep_len) {
  const _bind = self.nodes;
  if (id < 0 || id >= _bind.len) {
    $panic();
  }
  const n = _bind.buf[id];
  while (true) {
    if (n.src_id.len > keep_len) {
      const src = _M0MPC15array5Array11unsafe__popGiE(n.src_id);
      const slot = _M0MPC15array5Array11unsafe__popGiE(n.src_slot);
      const _bind$2 = n.src_proj;
      if (_bind$2 === undefined) {
      } else {
        const _Some = _bind$2;
        const _sp = _Some;
        const _bind$3 = _sp.len - 1 | 0;
        const _bind$4 = undefined;
        if (_bind$3 < 0 || _bind$3 >= _sp.len) {
          $panic();
        }
        _sp.buf[_bind$3] = _bind$4;
        _M0MPC15array5Array11unsafe__popGOWEbE(_sp);
      }
      const _bind$3 = self.nodes;
      if (src < 0 || src >= _bind$3.len) {
        $panic();
      }
      const s = _bind$3.buf[src];
      if (s.obs_id.len === 0) {
        continue;
      }
      const last = _M0MPC15array5Array11unsafe__popGiE(s.obs_id);
      const last_back = _M0MPC15array5Array11unsafe__popGiE(s.obs_slot);
      const _bind$4 = s.obs_proj;
      let last_proj;
      if (_bind$4 === undefined) {
        last_proj = undefined;
      } else {
        const _Some = _bind$4;
        const _op = _Some;
        const last_idx = _op.len - 1 | 0;
        if (last_idx < 0 || last_idx >= _op.len) {
          $panic();
        }
        const p = _op.buf[last_idx];
        const _bind$5 = undefined;
        if (last_idx < 0 || last_idx >= _op.len) {
          $panic();
        }
        _op.buf[last_idx] = _bind$5;
        _M0MPC15array5Array11unsafe__popGOWEbE(_op);
        last_proj = p;
      }
      if (slot < s.obs_id.len) {
        const _bind$5 = s.obs_id;
        if (slot < 0 || slot >= _bind$5.len) {
          $panic();
        }
        _bind$5.buf[slot] = last;
        const _bind$6 = s.obs_slot;
        if (slot < 0 || slot >= _bind$6.len) {
          $panic();
        }
        _bind$6.buf[slot] = last_back;
        const _bind$7 = s.obs_proj;
        if (_bind$7 === undefined) {
        } else {
          const _Some = _bind$7;
          const _op = _Some;
          if (slot < 0 || slot >= _op.len) {
            $panic();
          }
          _op.buf[slot] = last_proj;
        }
        const _bind$8 = self.nodes;
        if (last < 0 || last >= _bind$8.len) {
          $panic();
        }
        const _bind$9 = _bind$8.buf[last].src_slot;
        if (last_back < 0 || last_back >= _bind$9.len) {
          $panic();
        }
        _bind$9.buf[last_back] = slot;
      }
      const _p = s.obs_id;
      if (_p.len === 0) {
        s.obs_proj = undefined;
      }
      continue;
    } else {
      break;
    }
  }
  if (keep_len === 0) {
    n.src_proj = undefined;
  }
  n.track_cursor = n.src_id.len;
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology15unlink__sources(self, id) {
  _M0MP38opraying8reactive16ReactiveTopology8Topology17truncate__sources(self, id, 0);
  const _bind = self.nodes;
  if (id < 0 || id >= _bind.len) {
    $panic();
  }
  _bind.buf[id].src_seen = undefined;
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology19detach__from__owner(self, id) {
  const _bind = self.nodes;
  if (id < 0 || id >= _bind.len) {
    $panic();
  }
  const n = _bind.buf[id];
  const owner = n.owner;
  const slot = n.owner_slot;
  n.owner = -1;
  n.owner_slot = -1;
  if (!(owner >= 0) || slot < 0) {
    return undefined;
  }
  const _bind$2 = self.nodes;
  if (owner < 0 || owner >= _bind$2.len) {
    $panic();
  }
  const _bind$3 = _bind$2.buf[owner].owned;
  if (_bind$3 === undefined) {
    return;
  } else {
    const _Some = _bind$3;
    const _owned = _Some;
    if (slot < _owned.len) {
      const last = _M0MPC15array5Array11unsafe__popGUiiEE(_owned);
      if (slot < _owned.len) {
        if (slot < 0 || slot >= _owned.len) {
          $panic();
        }
        _owned.buf[slot] = last;
        const _lid = last._0;
        const _lgen = last._1;
        if (_M0MP38opraying8reactive16ReactiveTopology8Topology4live(self, _lid, _lgen)) {
          const _bind$4 = self.nodes;
          if (_lid < 0 || _lid >= _bind$4.len) {
            $panic();
          }
          _bind$4.buf[_lid].owner_slot = slot;
          return;
        } else {
          return;
        }
      } else {
        return;
      }
    } else {
      return;
    }
  }
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology17unlink__observers(self, id) {
  const _bind = self.nodes;
  if (id < 0 || id >= _bind.len) {
    $panic();
  }
  const n = _bind.buf[id];
  while (true) {
    if (n.obs_id.len > 0) {
      const o = _M0MPC15array5Array11unsafe__popGiE(n.obs_id);
      let slot = _M0MPC15array5Array11unsafe__popGiE(n.obs_slot);
      const _bind$2 = n.obs_proj;
      if (_bind$2 === undefined) {
      } else {
        const _Some = _bind$2;
        const _op = _Some;
        const _bind$3 = _op.len - 1 | 0;
        const _bind$4 = undefined;
        if (_bind$3 < 0 || _bind$3 >= _op.len) {
          $panic();
        }
        _op.buf[_bind$3] = _bind$4;
        _M0MPC15array5Array11unsafe__popGOWEbE(_op);
      }
      const _bind$3 = self.nodes;
      if (o < 0 || o >= _bind$3.len) {
        $panic();
      }
      const on = _bind$3.buf[o];
      if (on.src_id.len === 0) {
        continue;
      }
      if (on.running && slot < on.track_cursor) {
        const boundary = on.track_cursor - 1 | 0;
        on.track_cursor = boundary;
        const _bind$4 = on.src_seen;
        if (_bind$4 === undefined) {
        } else {
          const _Some = _bind$4;
          const _seen = _Some;
          _M0MPB3Map6removeGiuE(_seen, id);
        }
        if (slot !== boundary) {
          const _bind$5 = on.src_id;
          if (boundary < 0 || boundary >= _bind$5.len) {
            $panic();
          }
          const b_src = _bind$5.buf[boundary];
          const _bind$6 = on.src_slot;
          if (boundary < 0 || boundary >= _bind$6.len) {
            $panic();
          }
          const b_slot = _bind$6.buf[boundary];
          const _bind$7 = on.src_id;
          const _bind$8 = slot;
          if (_bind$8 < 0 || _bind$8 >= _bind$7.len) {
            $panic();
          }
          _bind$7.buf[_bind$8] = b_src;
          const _bind$9 = on.src_slot;
          const _bind$10 = slot;
          if (_bind$10 < 0 || _bind$10 >= _bind$9.len) {
            $panic();
          }
          _bind$9.buf[_bind$10] = b_slot;
          const _bind$11 = on.src_proj;
          if (_bind$11 === undefined) {
          } else {
            const _Some = _bind$11;
            const _sp = _Some;
            const _bind$12 = slot;
            if (boundary < 0 || boundary >= _sp.len) {
              $panic();
            }
            const _bind$13 = _sp.buf[boundary];
            if (_bind$12 < 0 || _bind$12 >= _sp.len) {
              $panic();
            }
            _sp.buf[_bind$12] = _bind$13;
          }
          const _bind$12 = self.nodes;
          if (b_src < 0 || b_src >= _bind$12.len) {
            $panic();
          }
          const _bind$13 = _bind$12.buf[b_src].obs_slot;
          const _bind$14 = slot;
          if (b_slot < 0 || b_slot >= _bind$13.len) {
            $panic();
          }
          _bind$13.buf[b_slot] = _bind$14;
          slot = boundary;
        }
      }
      const last = _M0MPC15array5Array11unsafe__popGiE(on.src_id);
      const last_back = _M0MPC15array5Array11unsafe__popGiE(on.src_slot);
      const _bind$4 = on.src_proj;
      let last_proj;
      if (_bind$4 === undefined) {
        last_proj = undefined;
      } else {
        const _Some = _bind$4;
        const _sp = _Some;
        const last_idx = _sp.len - 1 | 0;
        if (last_idx < 0 || last_idx >= _sp.len) {
          $panic();
        }
        const p = _sp.buf[last_idx];
        const _bind$5 = undefined;
        if (last_idx < 0 || last_idx >= _sp.len) {
          $panic();
        }
        _sp.buf[last_idx] = _bind$5;
        _M0MPC15array5Array11unsafe__popGOWEbE(_sp);
        last_proj = p;
      }
      if (slot < on.src_id.len) {
        const _bind$5 = on.src_id;
        const _bind$6 = slot;
        if (_bind$6 < 0 || _bind$6 >= _bind$5.len) {
          $panic();
        }
        _bind$5.buf[_bind$6] = last;
        const _bind$7 = on.src_slot;
        const _bind$8 = slot;
        if (_bind$8 < 0 || _bind$8 >= _bind$7.len) {
          $panic();
        }
        _bind$7.buf[_bind$8] = last_back;
        const _bind$9 = on.src_proj;
        if (_bind$9 === undefined) {
        } else {
          const _Some = _bind$9;
          const _sp = _Some;
          const _bind$10 = slot;
          if (_bind$10 < 0 || _bind$10 >= _sp.len) {
            $panic();
          }
          _sp.buf[_bind$10] = last_proj;
        }
        const _bind$10 = self.nodes;
        if (last < 0 || last >= _bind$10.len) {
          $panic();
        }
        const _bind$11 = _bind$10.buf[last].obs_slot;
        const _bind$12 = slot;
        if (last_back < 0 || last_back >= _bind$11.len) {
          $panic();
        }
        _bind$11.buf[last_back] = _bind$12;
      }
      const _p = on.src_id;
      if (_p.len === 0) {
        on.src_proj = undefined;
      }
      if (!on.running) {
        on.track_cursor = on.src_id.len;
      }
      continue;
    } else {
      break;
    }
  }
  n.obs_proj = undefined;
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology7dispose(self, id) {
  let _tmp;
  if (!(id >= 0)) {
    _tmp = true;
  } else {
    const _bind = self.nodes;
    if (id < 0 || id >= _bind.len) {
      $panic();
    }
    _tmp = _bind.buf[id].disposed;
  }
  if (_tmp) {
    return undefined;
  }
  const _bind = self.nodes;
  if (id < 0 || id >= _bind.len) {
    $panic();
  }
  _bind.buf[id].disposed = true;
  const _p = self.stats_disposals;
  self.stats_disposals = BigInt.asUintN(64, _p) === BigInt.asUintN(64, 9223372036854775807n) ? _p : BigInt.asUintN(64, _p + 1n);
  _M0MP38opraying8reactive16ReactiveTopology8Topology19detach__from__owner(self, id);
  if (self.owner === id) {
    self.owner = -3;
  }
  const _bind$2 = self.nodes;
  if (id < 0 || id >= _bind$2.len) {
    $panic();
  }
  _bind$2.buf[id].running = false;
  _M0MP38opraying8reactive16ReactiveTopology8Topology11clean__node(self, id);
  _M0MP38opraying8reactive16ReactiveTopology8Topology17unlink__observers(self, id);
  _M0MP38opraying8reactive16ReactiveTopology8Topology14clear__parking(self, id);
  const _bind$3 = self.nodes;
  if (id < 0 || id >= _bind$3.len) {
    $panic();
  }
  const n = _bind$3.buf[id];
  n.state = 0;
  if (n.handle) {
    _M0MP38opraying8reactive16ReactiveTopology8Topology9drop__run(self, id);
    _M0MP38opraying8reactive16ReactiveTopology8Topology13drop__context(self, id);
    return;
  } else {
    _M0MP38opraying8reactive16ReactiveTopology8Topology7release(self, id);
    return;
  }
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology11clean__node(self, id) {
  _M0MP38opraying8reactive16ReactiveTopology8Topology15unlink__sources(self, id);
  const _bind = self.nodes;
  if (id < 0 || id >= _bind.len) {
    $panic();
  }
  const _bind$2 = _bind.buf[id].owned;
  if (_bind$2 === undefined) {
  } else {
    const _Some = _bind$2;
    const _owned = _Some;
    while (true) {
      if (_owned.len > 0) {
        const _bind$3 = _M0MPC15array5Array11unsafe__popGUiiEE(_owned);
        const _c = _bind$3._0;
        const _gen = _bind$3._1;
        if (_M0MP38opraying8reactive16ReactiveTopology8Topology4live(self, _c, _gen)) {
          const _bind$4 = self.nodes;
          if (_c < 0 || _c >= _bind$4.len) {
            $panic();
          }
          _bind$4.buf[_c].owner_slot = -1;
          _M0MP38opraying8reactive16ReactiveTopology8Topology7dispose(self, _c);
        }
        continue;
      } else {
        break;
      }
    }
  }
  const _bind$3 = self.nodes;
  if (id < 0 || id >= _bind$3.len) {
    $panic();
  }
  const _bind$4 = _bind$3.buf[id].cleanups;
  if (_bind$4 === undefined) {
  } else {
    const _Some = _bind$4;
    const _cleanups = _Some;
    const _bind$5 = self.nodes;
    if (id < 0 || id >= _bind$5.len) {
      $panic();
    }
    _bind$5.buf[id].cleanups = undefined;
    while (true) {
      if (_cleanups.len > 0) {
        const f = _M0MPC15array5Array11unsafe__popGUiiEE(_cleanups);
        f();
        continue;
      } else {
        break;
      }
    }
  }
  const _bind$5 = self.nodes;
  if (id < 0 || id >= _bind$5.len) {
    $panic();
  }
  _bind$5.buf[id].state = 0;
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology12drop__handle(self, id) {
  if (!(id >= 0) || id >= self.nodes.len) {
    return undefined;
  }
  const _bind = self.nodes;
  if (id < 0 || id >= _bind.len) {
    $panic();
  }
  const n = _bind.buf[id];
  if (_M0IP38opraying8reactive16ReactiveTopology4KindPB2Eq5equal(n.kind, 5)) {
    return undefined;
  }
  n.handle = false;
  if (_M0IP38opraying8reactive16ReactiveTopology4KindPB2Eq5equal(n.kind, 0) || n.disposed) {
    _M0MP38opraying8reactive16ReactiveTopology8Topology17unlink__observers(self, id);
    _M0MP38opraying8reactive16ReactiveTopology8Topology7release(self, id);
    return;
  } else {
    if (n.owner === -1 && (_M0IP38opraying8reactive16ReactiveTopology4KindPB2Eq5equal(n.kind, 1) && n.obs_id.len === 0)) {
      _M0MP38opraying8reactive16ReactiveTopology8Topology7dispose(self, id);
      return;
    } else {
      return;
    }
  }
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology12enter__owner(self, owner) {
  const previous = self.owner;
  self.owner = owner;
  let _tmp;
  if (previous >= 0) {
    const _bind = self.nodes;
    if (previous < 0 || previous >= _bind.len) {
      $panic();
    }
    _tmp = _bind.buf[previous].generation;
  } else {
    _tmp = 0;
  }
  return new _M0TP38opraying8reactive16ReactiveTopology10SavedOwner(previous, _tmp);
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology12leave__owner(self, saved) {
  let _tmp;
  const _p = saved.id;
  if (_p >= 0) {
    const _bind = self.nodes;
    const _bind$2 = saved.id;
    if (_bind$2 < 0 || _bind$2 >= _bind.len) {
      $panic();
    }
    const n = _bind.buf[_bind$2];
    _tmp = n.generation === saved.generation && !n.disposed ? saved.id : -3;
  } else {
    _tmp = saved.id;
  }
  self.owner = _tmp;
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology11on__cleanup(self, f) {
  if (self.owner === -3) {
    f();
    return false;
  }
  if (!_M0MP38opraying8reactive16ReactiveTopology8Topology15is__live__owner(self, self.owner)) {
    return false;
  }
  const _bind = self.nodes;
  const _bind$2 = self.owner;
  if (_bind$2 < 0 || _bind$2 >= _bind.len) {
    $panic();
  }
  _M0MP38opraying8reactive16ReactiveTopology4Node13push__cleanup(_bind.buf[_bind$2], f);
  return true;
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology15clear__failures(self) {
  _M0MPC15array5Array5clearGUiiEE(self.failures);
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology13queue__effect(self, id) {
  const _bind = self.nodes;
  if (id < 0 || id >= _bind.len) {
    $panic();
  }
  const entry = { _0: id, _1: _bind.buf[id].generation };
  const _bind$2 = self.effects;
  if (_bind$2 === undefined) {
    self.effects = new _M0TPB5ArrayGUiiEE([entry], 1);
    return;
  } else {
    const _Some = _bind$2;
    const _q = _Some;
    _M0MPC15array5Array4pushGUiiEE(_q, entry);
    return;
  }
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology13queue__update(self, id) {
  const _bind = self.nodes;
  if (id < 0 || id >= _bind.len) {
    $panic();
  }
  const entry = { _0: id, _1: _bind.buf[id].generation };
  const _bind$2 = self.updates;
  if (_bind$2 === undefined) {
    self.updates = new _M0TPB5ArrayGUiiEE([entry], 1);
    return;
  } else {
    const _Some = _bind$2;
    const _q = _Some;
    _M0MPC15array5Array4pushGUiiEE(_q, entry);
    return;
  }
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology5stats(self) {
  const _bind = _M0MP38opraying8reactive16ReactiveTopology8Topology5slots(self);
  const _active_nodes = _bind._0;
  const _total_slots = _bind._1;
  return new _M0TP38opraying8reactive16ReactiveTopology5Stats(_active_nodes, _total_slots, self.stats_evaluations, self.stats_cache_hits, self.stats_dirtyings, self.stats_cleanings, self.stats_projection_prunes, self.stats_edge_reuses, self.stats_edge_allocs, self.stats_disposals);
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology8snapshot(self) {
  const out = new _M0TPB5ArrayGRP38opraying8reactive16ReactiveTopology8NodeInfoE([], 0);
  const _bind = self.nodes.len;
  let _tmp = 0;
  while (true) {
    const id = _tmp;
    if (id < _bind) {
      _L: {
        const _bind$2 = self.nodes;
        if (id < 0 || id >= _bind$2.len) {
          $panic();
        }
        const n = _bind$2.buf[id];
        if (_M0IP38opraying8reactive16ReactiveTopology4KindPB2Eq5equal(n.kind, 5)) {
          break _L;
        }
        const _bind$3 = n.parking;
        let parked;
        if (_bind$3 === undefined) {
          parked = false;
        } else {
          const _Some = _bind$3;
          const _p = _Some;
          parked = _p.parked;
        }
        _M0MPC15array5Array4pushGUiiEE(out, new _M0TP38opraying8reactive16ReactiveTopology8NodeInfo(id, n.kind, n.lazy_eval, n.state, n.owner, n.obs_id.len, _M0MPC15array5Array4copyGiE(n.src_id), n.disposed, parked));
        break _L;
      }
      _tmp = id + 1 | 0;
      continue;
    } else {
      break;
    }
  }
  return out;
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology10count__run(self) {
  self.runs = BigInt.asUintN(64, self.runs + 1n);
  if (BigInt.asIntN(64, self.runs) <= BigInt.asIntN(64, 1000000n)) {
    return true;
  }
  const _bind = self.updates;
  if (_bind === undefined) {
  } else {
    const _Some = _bind;
    const _q = _Some;
    _M0MPC15array5Array5clearGUiiEE(_q);
  }
  const _bind$2 = self.effects;
  if (_bind$2 === undefined) {
  } else {
    const _Some = _bind$2;
    const _q = _Some;
    _M0MPC15array5Array5clearGUiiEE(_q);
  }
  self.runaway = true;
  return false;
}
function _M0FP38opraying8reactive16ReactiveTopology18defer__to__parking(p, id, gen) {
  const entry = { _0: id, _1: gen };
  if (!_M0MPC15array5Array8containsGUiiEE(p.deferred, entry)) {
    _M0MPC15array5Array4pushGUiiEE(p.deferred, entry);
    return;
  } else {
    return;
  }
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology10held__back(self, id) {
  let at = id;
  while (true) {
    const _p = at;
    if (_p >= 0) {
      const _bind = self.nodes;
      const _bind$2 = at;
      if (_bind$2 < 0 || _bind$2 >= _bind.len) {
        $panic();
      }
      const n = _bind.buf[_bind$2];
      const _bind$3 = n.parking;
      if (_bind$3 === undefined) {
      } else {
        const _Some = _bind$3;
        const _p$2 = _Some;
        if (_p$2.parked) {
          return _p$2;
        }
      }
      at = n.owner;
      continue;
    } else {
      break;
    }
  }
  return undefined;
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology23clean__node__for__rerun(self, id) {
  const _bind = self.nodes;
  if (id < 0 || id >= _bind.len) {
    $panic();
  }
  const n = _bind.buf[id];
  n.running = true;
  n.track_cursor = 0;
  const _bind$2 = n.src_seen;
  if (_bind$2 === undefined) {
  } else {
    const _Some = _bind$2;
    const _seen = _Some;
    _M0MPB3Map5clearGiuE(_seen);
  }
  _M0MP38opraying8reactive16ReactiveTopology8Topology18drop__own__context(self, id);
  const _bind$3 = self.nodes;
  if (id < 0 || id >= _bind$3.len) {
    $panic();
  }
  const _bind$4 = _bind$3.buf[id].owned;
  if (_bind$4 === undefined) {
  } else {
    const _Some = _bind$4;
    const _owned = _Some;
    while (true) {
      if (_owned.len > 0) {
        const _bind$5 = _M0MPC15array5Array11unsafe__popGUiiEE(_owned);
        const _c = _bind$5._0;
        const _gen = _bind$5._1;
        if (_M0MP38opraying8reactive16ReactiveTopology8Topology4live(self, _c, _gen)) {
          const _bind$6 = self.nodes;
          if (_c < 0 || _c >= _bind$6.len) {
            $panic();
          }
          _bind$6.buf[_c].owner_slot = -1;
          _M0MP38opraying8reactive16ReactiveTopology8Topology7dispose(self, _c);
        }
        continue;
      } else {
        break;
      }
    }
  }
  const _bind$5 = self.nodes;
  if (id < 0 || id >= _bind$5.len) {
    $panic();
  }
  const _bind$6 = _bind$5.buf[id].cleanups;
  if (_bind$6 === undefined) {
  } else {
    const _Some = _bind$6;
    const _cleanups = _Some;
    const _bind$7 = self.nodes;
    if (id < 0 || id >= _bind$7.len) {
      $panic();
    }
    _bind$7.buf[id].cleanups = undefined;
    while (true) {
      if (_cleanups.len > 0) {
        const f = _M0MPC15array5Array11unsafe__popGUiiEE(_cleanups);
        f();
        continue;
      } else {
        break;
      }
    }
  }
  const _bind$7 = self.nodes;
  if (id < 0 || id >= _bind$7.len) {
    $panic();
  }
  if (!_bind$7.buf[id].disposed) {
    const _bind$8 = self.nodes;
    if (id < 0 || id >= _bind$8.len) {
      $panic();
    }
    _bind$8.buf[id].state = 0;
    return;
  } else {
    return;
  }
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology16mark__downstream(self, id) {
  const stack = self.dirty_stack;
  const base = stack.len;
  _M0MPC15array5Array4pushGiE(stack, id);
  while (true) {
    if (stack.len > base) {
      const cur = _M0MPC15array5Array11unsafe__popGiE(stack);
      const _bind = self.nodes;
      if (cur < 0 || cur >= _bind.len) {
        $panic();
      }
      const cn = _bind.buf[cur];
      const len = cn.obs_id.len;
      if (len === 0) {
        continue;
      }
      const queued_base = stack.len;
      let _tmp = 0;
      while (true) {
        const i = _tmp;
        if (i < len) {
          _L: {
            const _bind$2 = cn.obs_id;
            if (i < 0 || i >= _bind$2.len) {
              $panic();
            }
            const o = _bind$2.buf[i];
            const _bind$3 = cn.obs_slot;
            if (i < 0 || i >= _bind$3.len) {
              $panic();
            }
            const back_slot = _bind$3.buf[i];
            const _bind$4 = self.nodes;
            if (o < 0 || o >= _bind$4.len) {
              $panic();
            }
            const on = _bind$4.buf[o];
            if (on.state === 0 && !on.disposed) {
              if (on.running && back_slot >= on.track_cursor) {
                break _L;
              }
              on.state = 2;
              const _p = self.stats_dirtyings;
              self.stats_dirtyings = BigInt.asUintN(64, _p) === BigInt.asUintN(64, 9223372036854775807n) ? _p : BigInt.asUintN(64, _p + 1n);
              if (_M0IP38opraying8reactive16ReactiveTopology4KindPB2Eq5equal(on.kind, 1)) {
                if (!on.lazy_eval) {
                  _M0MP38opraying8reactive16ReactiveTopology8Topology13queue__update(self, o);
                }
              } else {
                _M0MP38opraying8reactive16ReactiveTopology8Topology13queue__effect(self, o);
              }
              if (on.obs_id.len > 0) {
                _M0MPC15array5Array4pushGiE(stack, o);
              }
            }
            break _L;
          }
          _tmp = i + 1 | 0;
          continue;
        } else {
          break;
        }
      }
      let hi = stack.len - 1 | 0;
      if (hi > queued_base) {
        let lo = queued_base;
        while (true) {
          if (lo < hi) {
            const _bind$2 = lo;
            if (_bind$2 < 0 || _bind$2 >= stack.len) {
              $panic();
            }
            const tmp = stack.buf[_bind$2];
            const _bind$3 = lo;
            const _bind$4 = hi;
            if (_bind$4 < 0 || _bind$4 >= stack.len) {
              $panic();
            }
            const _bind$5 = stack.buf[_bind$4];
            if (_bind$3 < 0 || _bind$3 >= stack.len) {
              $panic();
            }
            stack.buf[_bind$3] = _bind$5;
            const _bind$6 = hi;
            if (_bind$6 < 0 || _bind$6 >= stack.len) {
              $panic();
            }
            stack.buf[_bind$6] = tmp;
            lo = lo + 1 | 0;
            hi = hi - 1 | 0;
            continue;
          } else {
            break;
          }
        }
      }
      continue;
    } else {
      return;
    }
  }
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology12run__updatesN8_2adeferS1061GuE(_env) {
  const wait = _env._1;
  const self = _env._0;
  _M0MP38opraying8reactive16ReactiveTopology8Topology17complete__updates(self, wait);
  if (!wait) {
    self.runs = 0n;
    if (self.notified_in_round) {
      self.notified_in_round = false;
      const _bind = self.on_schedule;
      if (_bind === undefined) {
        return;
      } else {
        const _Some = _bind;
        const _cb = _Some;
        _cb();
        return;
      }
    } else {
      return;
    }
  } else {
    return;
  }
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology12run__updatesGuE(self, init, f) {
  const _bind = self.updates;
  if (_bind === undefined) {
  } else {
    return f();
  }
  if (!init) {
    self.updates = _M0MP38opraying8reactive16ReactiveTopology8Topology11take__queue(self);
  }
  const _bind$2 = self.effects;
  let wait;
  if (_bind$2 === undefined) {
    self.effects = _M0MP38opraying8reactive16ReactiveTopology8Topology11take__queue(self);
    wait = false;
  } else {
    wait = true;
  }
  self.exec = BigInt.asUintN(64, self.exec + 1n);
  const _env = { _0: self, _1: wait };
  f();
  _M0MP38opraying8reactive16ReactiveTopology8Topology12run__updatesN8_2adeferS1061GuE(_env);
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology17complete__updates(self, wait) {
  _M0MP38opraying8reactive16ReactiveTopology8Topology20run__queued__updates(self);
  if (wait) {
    return undefined;
  }
  let deferred_user = _M0MP38opraying8reactive16ReactiveTopology8Topology11take__queue(self);
  while (true) {
    const _bind = self.effects;
    let effects;
    if (_bind === undefined) {
      break;
    } else {
      const _Some = _bind;
      effects = _Some;
    }
    self.effects = undefined;
    if (effects.len === 0) {
      _M0MP38opraying8reactive16ReactiveTopology8Topology14recycle__queue(self, effects);
      if (deferred_user.len === 0) {
        break;
      }
      const user_batch = deferred_user;
      deferred_user = _M0MP38opraying8reactive16ReactiveTopology8Topology11take__queue(self);
      self.updates = _M0MP38opraying8reactive16ReactiveTopology8Topology11take__queue(self);
      self.effects = _M0MP38opraying8reactive16ReactiveTopology8Topology11take__queue(self);
      self.exec = BigInt.asUintN(64, self.exec + 1n);
      const _bind$2 = user_batch.len;
      const _bind$3 = user_batch.buf;
      let _tmp = 0;
      while (true) {
        const _ = _tmp;
        if (_ < _bind$2) {
          const pair = _bind$3[_];
          const _e = pair._0;
          const _gen = pair._1;
          let _tmp$2;
          if (_M0MP38opraying8reactive16ReactiveTopology8Topology4live(self, _e, _gen)) {
            const _bind$4 = self.nodes;
            if (_e < 0 || _e >= _bind$4.len) {
              $panic();
            }
            _tmp$2 = _M0IP38opraying8reactive16ReactiveTopology4KindPB2Eq5equal(_bind$4.buf[_e].kind, 3);
          } else {
            _tmp$2 = false;
          }
          if (_tmp$2) {
            if (!_M0MP38opraying8reactive16ReactiveTopology8Topology10count__run(self)) {
              break;
            }
            _M0MP38opraying8reactive16ReactiveTopology8Topology8run__top(self, _e);
          }
          _tmp = _ + 1 | 0;
          continue;
        } else {
          break;
        }
      }
      _M0MP38opraying8reactive16ReactiveTopology8Topology14recycle__queue(self, user_batch);
      _M0MP38opraying8reactive16ReactiveTopology8Topology20run__queued__updates(self);
      continue;
    }
    self.updates = _M0MP38opraying8reactive16ReactiveTopology8Topology11take__queue(self);
    self.effects = _M0MP38opraying8reactive16ReactiveTopology8Topology11take__queue(self);
    self.exec = BigInt.asUintN(64, self.exec + 1n);
    _M0MP38opraying8reactive16ReactiveTopology8Topology20run__render__effects(self, effects, deferred_user);
    _M0MP38opraying8reactive16ReactiveTopology8Topology14recycle__queue(self, effects);
    _M0MP38opraying8reactive16ReactiveTopology8Topology20run__queued__updates(self);
    continue;
  }
  _M0MP38opraying8reactive16ReactiveTopology8Topology14recycle__queue(self, deferred_user);
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology20run__queued__updates(self) {
  let i = 0;
  while (true) {
    _L: {
      _L$2: {
        const _bind = self.updates;
        if (_bind === undefined) {
          break _L$2;
        } else {
          const _Some = _bind;
          const _q = _Some;
          if (i < _q.len) {
            const _bind$2 = i;
            if (_bind$2 < 0 || _bind$2 >= _q.len) {
              $panic();
            }
            const _bind$3 = _q.buf[_bind$2];
            const _next = _bind$3._0;
            const _gen = _bind$3._1;
            i = i + 1 | 0;
            if (!_M0MP38opraying8reactive16ReactiveTopology8Topology4live(self, _next, _gen)) {
              continue;
            }
            if (!_M0MP38opraying8reactive16ReactiveTopology8Topology10count__run(self)) {
              break;
            }
            _M0MP38opraying8reactive16ReactiveTopology8Topology8run__top(self, _next);
          } else {
            break _L$2;
          }
        }
        break _L;
      }
      break;
    }
    continue;
  }
  const _bind = self.updates;
  if (_bind === undefined) {
    return;
  } else {
    const _Some = _bind;
    const _q = _Some;
    self.updates = undefined;
    _M0MP38opraying8reactive16ReactiveTopology8Topology14recycle__queue(self, _q);
    return;
  }
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology8run__topN8_2adeferS1108(_env) {
  const buf = _env._1;
  const base = _env._0;
  while (true) {
    if (buf.len > base) {
      _M0MPC15array5Array11unsafe__popGiE(buf);
      continue;
    } else {
      return;
    }
  }
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology8run__top(self, id) {
  const _bind = self.nodes;
  if (id < 0 || id >= _bind.len) {
    $panic();
  }
  const node = _bind.buf[id];
  if (node.state === 0 || (node.disposed || !_M0MP38opraying8reactive16ReactiveTopology4Node15is__computation(node))) {
    return undefined;
  }
  while (true) {
    let _tmp;
    const _bind$2 = self.nodes;
    if (id < 0 || id >= _bind$2.len) {
      $panic();
    }
    if (_bind$2.buf[id].state === 2) {
      const _bind$3 = self.nodes;
      if (id < 0 || id >= _bind$3.len) {
        $panic();
      }
      _tmp = !_bind$3.buf[id].disposed;
    } else {
      _tmp = false;
    }
    if (_tmp) {
      _M0MP38opraying8reactive16ReactiveTopology8Topology14look__upstream(self, id, -1);
      continue;
    } else {
      break;
    }
  }
  let _tmp;
  const _bind$2 = self.nodes;
  if (id < 0 || id >= _bind$2.len) {
    $panic();
  }
  if (_bind$2.buf[id].state !== 1) {
    _tmp = true;
  } else {
    const _bind$3 = self.nodes;
    if (id < 0 || id >= _bind$3.len) {
      $panic();
    }
    _tmp = _bind$3.buf[id].disposed;
  }
  if (_tmp) {
    return undefined;
  }
  const _bind$3 = self.nodes;
  if (id < 0 || id >= _bind$3.len) {
    $panic();
  }
  const n0 = _bind$3.buf[id];
  const owner = n0.owner;
  const _bind$4 = n0.parking;
  if (_bind$4 === undefined) {
    if (!(owner >= 0)) {
      _M0MP38opraying8reactive16ReactiveTopology8Topology19update__computation(self, id);
      return undefined;
    }
    const _bind$5 = self.nodes;
    if (owner < 0 || owner >= _bind$5.len) {
      $panic();
    }
    const pn = _bind$5.buf[owner];
    const _bind$6 = pn.parking;
    if (_bind$6 === undefined) {
      const _p = pn.owner;
      if (!(_p >= 0)) {
        _L: {
          _L$2: {
            if (!_M0MP38opraying8reactive16ReactiveTopology4Node15is__computation(pn)) {
              break _L$2;
            } else {
              if (pn.state === 0) {
                if (BigInt.asIntN(64, pn.updated_at) >= BigInt.asIntN(64, self.exec)) {
                  break _L$2;
                }
              }
            }
            break _L;
          }
          _M0MP38opraying8reactive16ReactiveTopology8Topology19update__computation(self, id);
          return undefined;
        }
      }
    }
  }
  const buf = self.ancestors_buf;
  const base = buf.len;
  const _env = { _0: base, _1: buf };
  _M0MPC15array5Array4pushGiE(buf, id);
  let at = owner;
  while (true) {
    const _p = at;
    if (_p >= 0) {
      const _bind$5 = self.nodes;
      const _bind$6 = at;
      if (_bind$6 < 0 || _bind$6 >= _bind$5.len) {
        $panic();
      }
      const n = _bind$5.buf[_bind$6];
      _L: {
        _L$2: {
          _L$3: {
            if (n.state !== 0) {
              if (_M0MP38opraying8reactive16ReactiveTopology4Node15is__computation(n)) {
                break _L$2;
              } else {
                break _L$3;
              }
            } else {
              break _L$3;
            }
          }
          const _bind$7 = n.parking;
          if (_bind$7 === undefined) {
          } else {
            break _L$2;
          }
          break _L;
        }
        _M0MPC15array5Array4pushGiE(buf, at);
      }
      at = n.owner;
      continue;
    } else {
      break;
    }
  }
  const top = buf.len - 1 | 0;
  let _tmp$2 = top;
  while (true) {
    const i = _tmp$2;
    if (i >= base) {
      _L: {
        if (i < 0 || i >= buf.len) {
          $panic();
        }
        const a = buf.buf[i];
        const _bind$5 = self.nodes;
        if (a < 0 || a >= _bind$5.len) {
          $panic();
        }
        const n = _bind$5.buf[a];
        if (n.disposed) {
          break _L;
        }
        const _bind$6 = n.parking;
        if (_bind$6 === undefined) {
        } else {
          const _Some = _bind$6;
          const _p = _Some;
          const _p$2 = _p.guard_id;
          if (_p$2 >= 0) {
            const _bind$7 = self.nodes;
            const _bind$8 = _p.guard_id;
            if (_bind$8 < 0 || _bind$8 >= _bind$7.len) {
              $panic();
            }
            const gn = _bind$7.buf[_bind$8];
            if (!gn.disposed && (gn.state !== 0 && _M0MP38opraying8reactive16ReactiveTopology4Node15is__computation(gn))) {
              _M0MP38opraying8reactive16ReactiveTopology8Topology8run__top(self, _p.guard_id);
            }
          }
          const _bind$7 = self.nodes;
          if (id < 0 || id >= _bind$7.len) {
            $panic();
          }
          if (_bind$7.buf[id].disposed) {
            _M0MP38opraying8reactive16ReactiveTopology8Topology8run__topN8_2adeferS1108(_env);
            return undefined;
          }
          if (_p.parked) {
            const _bind$8 = self.nodes;
            if (id < 0 || id >= _bind$8.len) {
              $panic();
            }
            if (_bind$8.buf[id].state !== 0) {
              const _bind$9 = self.nodes;
              if (id < 0 || id >= _bind$9.len) {
                $panic();
              }
              _M0FP38opraying8reactive16ReactiveTopology18defer__to__parking(_p, id, _bind$9.buf[id].generation);
            }
            _M0MP38opraying8reactive16ReactiveTopology8Topology8run__topN8_2adeferS1108(_env);
            return undefined;
          }
        }
        if (!_M0MP38opraying8reactive16ReactiveTopology4Node15is__computation(n)) {
          break _L;
        }
        if (n.state === 1) {
          _M0MP38opraying8reactive16ReactiveTopology8Topology19update__computation(self, a);
        } else {
          if (n.state === 2) {
            const updates = self.updates;
            self.updates = undefined;
            _M0MP38opraying8reactive16ReactiveTopology8Topology12run__updatesGuE(self, false, () => {
              if (base < 0 || base >= buf.len) {
                $panic();
              }
              _M0MP38opraying8reactive16ReactiveTopology8Topology14look__upstream(self, a, buf.buf[base]);
            });
            self.updates = updates;
          }
        }
        break _L;
      }
      _tmp$2 = i - 1 | 0;
      continue;
    } else {
      break;
    }
  }
  _M0MP38opraying8reactive16ReactiveTopology8Topology8run__topN8_2adeferS1108(_env);
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology14look__upstream(self, id, ignore_id) {
  const _bind = self.nodes;
  if (id < 0 || id >= _bind.len) {
    $panic();
  }
  _bind.buf[id].state = 0;
  const _p = self.stats_cleanings;
  self.stats_cleanings = BigInt.asUintN(64, _p) === BigInt.asUintN(64, 9223372036854775807n) ? _p : BigInt.asUintN(64, _p + 1n);
  let i = 0;
  while (true) {
    const _bind$2 = self.nodes;
    if (id < 0 || id >= _bind$2.len) {
      $panic();
    }
    const n = _bind$2.buf[id];
    if (n.disposed || (n.state === 1 || i >= n.src_id.len)) {
      return;
    }
    const _bind$3 = n.src_id;
    const _bind$4 = i;
    if (_bind$4 < 0 || _bind$4 >= _bind$3.len) {
      $panic();
    }
    const source = _bind$3.buf[_bind$4];
    i = i + 1 | 0;
    const _bind$5 = self.nodes;
    if (source < 0 || source >= _bind$5.len) {
      $panic();
    }
    const s = _bind$5.buf[source];
    if (_M0IP016_24default__implPB2Eq10not__equalGRP38opraying8reactive16ReactiveTopology4KindE(s.kind, 1)) {
      continue;
    }
    if ((s.state === 1 || s.state === 2) && self.parked_count > 0) {
      const _bind$6 = _M0MP38opraying8reactive16ReactiveTopology8Topology10held__back(self, source);
      if (_bind$6 === undefined) {
      } else {
        const _Some = _bind$6;
        const _p$2 = _Some;
        _M0FP38opraying8reactive16ReactiveTopology18defer__to__parking(_p$2, source, s.generation);
        continue;
      }
    }
    if (s.state === 1) {
      if (source !== ignore_id && !s.running) {
        _M0MP38opraying8reactive16ReactiveTopology8Topology8run__top(self, source);
      }
    } else {
      if (s.state === 2) {
        while (true) {
          let _tmp;
          const _bind$6 = self.nodes;
          if (source < 0 || source >= _bind$6.len) {
            $panic();
          }
          if (_bind$6.buf[source].state === 2) {
            const _bind$7 = self.nodes;
            if (source < 0 || source >= _bind$7.len) {
              $panic();
            }
            _tmp = !_bind$7.buf[source].disposed;
          } else {
            _tmp = false;
          }
          if (_tmp) {
            _M0MP38opraying8reactive16ReactiveTopology8Topology14look__upstream(self, source, ignore_id);
            continue;
          } else {
            break;
          }
        }
        let _tmp;
        const _bind$6 = self.nodes;
        if (source < 0 || source >= _bind$6.len) {
          $panic();
        }
        if (_bind$6.buf[source].state === 1) {
          let _tmp$2;
          const _bind$7 = self.nodes;
          if (source < 0 || source >= _bind$7.len) {
            $panic();
          }
          if (!_bind$7.buf[source].disposed) {
            let _tmp$3;
            if (source !== ignore_id) {
              const _bind$8 = self.nodes;
              if (source < 0 || source >= _bind$8.len) {
                $panic();
              }
              _tmp$3 = !_bind$8.buf[source].running;
            } else {
              _tmp$3 = false;
            }
            _tmp$2 = _tmp$3;
          } else {
            _tmp$2 = false;
          }
          _tmp = _tmp$2;
        } else {
          _tmp = false;
        }
        if (_tmp) {
          _M0MP38opraying8reactive16ReactiveTopology8Topology8run__top(self, source);
        }
      }
    }
    continue;
  }
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology19update__computation(self, id) {
  const _bind = self.nodes;
  if (id < 0 || id >= _bind.len) {
    $panic();
  }
  const n = _bind.buf[id];
  if (n.disposed || _M0IP38opraying8reactive16ReactiveTopology4KindPB2Eq5equal(n.kind, 5)) {
    return undefined;
  }
  _M0MP38opraying8reactive16ReactiveTopology8Topology23clean__node__for__rerun(self, id);
  let _tmp;
  const _bind$2 = self.nodes;
  if (id < 0 || id >= _bind$2.len) {
    $panic();
  }
  if (_bind$2.buf[id].disposed) {
    _tmp = true;
  } else {
    const _bind$3 = self.nodes;
    if (id < 0 || id >= _bind$3.len) {
      $panic();
    }
    _tmp = _M0IP38opraying8reactive16ReactiveTopology4KindPB2Eq5equal(_bind$3.buf[id].kind, 5);
  }
  if (_tmp) {
    return undefined;
  }
  _M0MP38opraying8reactive16ReactiveTopology8Topology16run__computation(self, id, self.exec);
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology16run__computation(self, id, time) {
  const _bind = self.nodes;
  if (id < 0 || id >= _bind.len) {
    $panic();
  }
  const _bind$2 = _bind.buf[id].run;
  if (_bind$2 === undefined) {
    const _bind$3 = self.nodes;
    if (id < 0 || id >= _bind$3.len) {
      $panic();
    }
    _bind$3.buf[id].running = false;
    return;
  } else {
    const _Some = _bind$2;
    const _run = _Some;
    const _p = self.stats_evaluations;
    self.stats_evaluations = BigInt.asUintN(64, _p) === BigInt.asUintN(64, 9223372036854775807n) ? _p : BigInt.asUintN(64, _p + 1n);
    const listener = self.listener;
    self.listener = id;
    const saved = _M0MP38opraying8reactive16ReactiveTopology8Topology12enter__owner(self, id);
    const _defer_result = _run();
    self.listener = listener;
    _M0MP38opraying8reactive16ReactiveTopology8Topology12leave__owner(self, saved);
    const _bind$3 = self.nodes;
    if (id < 0 || id >= _bind$3.len) {
      $panic();
    }
    const n = _bind$3.buf[id];
    n.running = false;
    const _bind$4 = n.src_seen;
    if (_bind$4 === undefined) {
    } else {
      const _Some$2 = _bind$4;
      const _seen = _Some$2;
      _M0MPB3Map5clearGiuE(_seen);
    }
    const _bind$5 = self.nodes;
    if (id < 0 || id >= _bind$5.len) {
      $panic();
    }
    const n$2 = _bind$5.buf[id];
    if (!n$2.disposed) {
      _M0MP38opraying8reactive16ReactiveTopology8Topology17truncate__sources(self, id, n$2.track_cursor);
    }
    if (_defer_result.$tag === 2) {
      const _Failed = _defer_result;
      const _e = _Failed._0;
      _M0MPC15array5Array4pushGUiiEE(self.failures, { _0: id, _1: _e });
      if (_M0IP38opraying8reactive16ReactiveTopology4KindPB2Eq5equal(n$2.kind, 1)) {
        n$2.state = 1;
        const _bind$6 = n$2.owned;
        if (_bind$6 === undefined) {
        } else {
          const _Some$2 = _bind$6;
          const _owned = _Some$2;
          while (true) {
            if (_owned.len > 0) {
              const _bind$7 = _M0MPC15array5Array11unsafe__popGUiiEE(_owned);
              const _c = _bind$7._0;
              const _gen = _bind$7._1;
              if (_M0MP38opraying8reactive16ReactiveTopology8Topology4live(self, _c, _gen)) {
                const _bind$8 = self.nodes;
                if (_c < 0 || _c >= _bind$8.len) {
                  $panic();
                }
                _bind$8.buf[_c].owner_slot = -1;
                _M0MP38opraying8reactive16ReactiveTopology8Topology7dispose(self, _c);
              }
              continue;
            } else {
              break;
            }
          }
        }
      }
      const _bind$6 = self.nodes;
      if (id < 0 || id >= _bind$6.len) {
        $panic();
      }
      _bind$6.buf[id].updated_at = BigInt.asUintN(64, time + 1n);
      return;
    } else {
      if (n$2.disposed) {
        return;
      } else {
        if (BigInt.asIntN(64, n$2.updated_at) <= BigInt.asIntN(64, time)) {
          const notify = BigInt.asIntN(64, n$2.updated_at) >= BigInt.asIntN(64, 0n) && _M0IP38opraying8reactive16ReactiveTopology4KindPB2Eq5equal(n$2.kind, 1);
          n$2.updated_at = time;
          if (notify) {
            if (_defer_result.$tag === 0) {
              _M0MP38opraying8reactive16ReactiveTopology8Topology6notify(self, id);
              return;
            } else {
              return;
            }
          } else {
            return;
          }
        } else {
          return;
        }
      }
    }
  }
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology6notify(self, id) {
  const _bind = self.nodes;
  if (id < 0 || id >= _bind.len) {
    $panic();
  }
  if (_bind.buf[id].obs_id.len === 0) {
    return undefined;
  }
  _M0MP38opraying8reactive16ReactiveTopology8Topology12run__updatesGuE(self, false, () => {
    let i = 0;
    while (true) {
      const _tmp = i;
      const _bind$2 = self.nodes;
      if (id < 0 || id >= _bind$2.len) {
        $panic();
      }
      if (_tmp < _bind$2.buf[id].obs_id.len) {
        const _bind$3 = self.nodes;
        if (id < 0 || id >= _bind$3.len) {
          $panic();
        }
        const s = _bind$3.buf[id];
        const _bind$4 = s.obs_id;
        const _bind$5 = i;
        if (_bind$5 < 0 || _bind$5 >= _bind$4.len) {
          $panic();
        }
        const o = _bind$4.buf[_bind$5];
        const _bind$6 = s.obs_slot;
        const _bind$7 = i;
        if (_bind$7 < 0 || _bind$7 >= _bind$6.len) {
          $panic();
        }
        const back_slot = _bind$6.buf[_bind$7];
        const _bind$8 = s.obs_proj;
        let proj;
        if (_bind$8 === undefined) {
          proj = undefined;
        } else {
          const _Some = _bind$8;
          const _op = _Some;
          const _bind$9 = i;
          if (_bind$9 < 0 || _bind$9 >= _op.len) {
            $panic();
          }
          proj = _op.buf[_bind$9];
        }
        i = i + 1 | 0;
        const _bind$9 = self.nodes;
        if (o < 0 || o >= _bind$9.len) {
          $panic();
        }
        const on = _bind$9.buf[o];
        if (on.disposed || on.state === 1) {
          continue;
        }
        if (on.running && back_slot >= on.track_cursor) {
          continue;
        }
        if (proj === undefined) {
        } else {
          const _Some = proj;
          const _differs = _Some;
          if (!_differs()) {
            const _p = self.stats_projection_prunes;
            self.stats_projection_prunes = BigInt.asUintN(64, _p) === BigInt.asUintN(64, 9223372036854775807n) ? _p : BigInt.asUintN(64, _p + 1n);
            continue;
          }
        }
        if (on.state === 0) {
          const _p = self.stats_dirtyings;
          self.stats_dirtyings = BigInt.asUintN(64, _p) === BigInt.asUintN(64, 9223372036854775807n) ? _p : BigInt.asUintN(64, _p + 1n);
          if (_M0IP38opraying8reactive16ReactiveTopology4KindPB2Eq5equal(on.kind, 1)) {
            if (!on.lazy_eval) {
              _M0MP38opraying8reactive16ReactiveTopology8Topology13queue__update(self, o);
            }
          } else {
            _M0MP38opraying8reactive16ReactiveTopology8Topology13queue__effect(self, o);
          }
          if (on.obs_id.len > 0) {
            _M0MP38opraying8reactive16ReactiveTopology8Topology16mark__downstream(self, o);
          }
        }
        on.state = 1;
        continue;
      } else {
        return;
      }
    }
  });
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology20run__render__effects(self, effects, deferred_user) {
  const _bind = effects.len;
  const _bind$2 = effects.buf;
  let _tmp = 0;
  while (true) {
    const _ = _tmp;
    if (_ < _bind) {
      const pair = _bind$2[_];
      _L: {
        const _e = pair._0;
        const _gen = pair._1;
        if (!_M0MP38opraying8reactive16ReactiveTopology8Topology4live(self, _e, _gen)) {
          break _L;
        }
        const _bind$3 = self.nodes;
        if (_e < 0 || _e >= _bind$3.len) {
          $panic();
        }
        if (_M0IP38opraying8reactive16ReactiveTopology4KindPB2Eq5equal(_bind$3.buf[_e].kind, 3)) {
          _M0MPC15array5Array4pushGUiiEE(deferred_user, pair);
        } else {
          if (!_M0MP38opraying8reactive16ReactiveTopology8Topology10count__run(self)) {
            return;
          }
          _M0MP38opraying8reactive16ReactiveTopology8Topology8run__top(self, _e);
        }
        break _L;
      }
      _tmp = _ + 1 | 0;
      continue;
    } else {
      return;
    }
  }
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology12ensure__memo(self, id, check_cycle) {
  const _bind = self.nodes;
  if (id < 0 || id >= _bind.len) {
    $panic();
  }
  const n = _bind.buf[id];
  if (_M0IP38opraying8reactive16ReactiveTopology4KindPB2Eq5equal(n.kind, 1) && !n.disposed) {
    if (check_cycle && n.running) {
      return false;
    }
    if (n.state === 0) {
      const _p = self.stats_cache_hits;
      self.stats_cache_hits = BigInt.asUintN(64, _p) === BigInt.asUintN(64, 9223372036854775807n) ? _p : BigInt.asUintN(64, _p + 1n);
      return true;
    }
    if (self.parked_count > 0) {
      const _bind$2 = _M0MP38opraying8reactive16ReactiveTopology8Topology10held__back(self, id);
      if (_bind$2 === undefined) {
      } else {
        const _Some = _bind$2;
        const _p = _Some;
        _M0FP38opraying8reactive16ReactiveTopology18defer__to__parking(_p, id, n.generation);
        return true;
      }
    }
    if (n.state === 1) {
      _M0MP38opraying8reactive16ReactiveTopology8Topology12run__updatesGuE(self, false, () => {
        _M0MP38opraying8reactive16ReactiveTopology8Topology19update__computation(self, id);
      });
    } else {
      const updates = self.updates;
      self.updates = undefined;
      _M0MP38opraying8reactive16ReactiveTopology8Topology12run__updatesGuE(self, false, () => {
        while (true) {
          let _tmp;
          const _bind$2 = self.nodes;
          if (id < 0 || id >= _bind$2.len) {
            $panic();
          }
          if (_bind$2.buf[id].state === 2) {
            const _bind$3 = self.nodes;
            if (id < 0 || id >= _bind$3.len) {
              $panic();
            }
            _tmp = !_bind$3.buf[id].disposed;
          } else {
            _tmp = false;
          }
          if (_tmp) {
            _M0MP38opraying8reactive16ReactiveTopology8Topology14look__upstream(self, id, -1);
            continue;
          } else {
            return;
          }
        }
      });
      self.updates = updates;
      let _tmp;
      const _bind$2 = self.nodes;
      if (id < 0 || id >= _bind$2.len) {
        $panic();
      }
      if (_bind$2.buf[id].state === 1) {
        const _bind$3 = self.nodes;
        if (id < 0 || id >= _bind$3.len) {
          $panic();
        }
        _tmp = !_bind$3.buf[id].disposed;
      } else {
        _tmp = false;
      }
      if (_tmp) {
        _M0MP38opraying8reactive16ReactiveTopology8Topology12run__updatesGuE(self, false, () => {
          _M0MP38opraying8reactive16ReactiveTopology8Topology19update__computation(self, id);
        });
      } else {
        let _tmp$2;
        const _bind$3 = self.nodes;
        if (id < 0 || id >= _bind$3.len) {
          $panic();
        }
        if (!_bind$3.buf[id].disposed) {
          const _bind$4 = self.nodes;
          if (id < 0 || id >= _bind$4.len) {
            $panic();
          }
          _tmp$2 = _bind$4.buf[id].state === 0;
        } else {
          _tmp$2 = false;
        }
        if (_tmp$2) {
          const _p = self.stats_cache_hits;
          self.stats_cache_hits = BigInt.asUintN(64, _p) === BigInt.asUintN(64, 9223372036854775807n) ? _p : BigInt.asUintN(64, _p + 1n);
        }
      }
    }
  }
  return true;
}
function _M0MP38opraying8reactive16ReactiveTopology4Node29has__confirmed__plain__source(self, id, cursor) {
  if (cursor <= 0) {
    return false;
  }
  const _bind = self.src_proj;
  if (_bind === undefined) {
    const _bind$2 = self.src_id;
    const _bind$3 = cursor - 1 | 0;
    if (_bind$3 < 0 || _bind$3 >= _bind$2.len) {
      $panic();
    }
    if (_bind$2.buf[_bind$3] === id) {
      return true;
    }
    _L: {
      const _bind$4 = self.src_seen;
      if (_bind$4 === undefined) {
        break _L;
      } else {
        const _Some = _bind$4;
        const _seen = _Some;
        if (!(_seen.size === 0)) {
          return _M0MPB3Map8containsGiuE(_seen, id);
        } else {
          break _L;
        }
      }
    }
    const _bind$4 = cursor - 1 | 0;
    let _tmp = 0;
    while (true) {
      const i = _tmp;
      if (i < _bind$4) {
        const _bind$5 = self.src_id;
        if (i < 0 || i >= _bind$5.len) {
          $panic();
        }
        if (_bind$5.buf[i] === id) {
          return true;
        }
        _tmp = i + 1 | 0;
        continue;
      } else {
        break;
      }
    }
    return false;
  } else {
    const _Some = _bind;
    const _sp = _Some;
    const _bind$2 = self.src_id;
    const _bind$3 = cursor - 1 | 0;
    if (_bind$3 < 0 || _bind$3 >= _bind$2.len) {
      $panic();
    }
    if (_bind$2.buf[_bind$3] === id) {
      const _bind$4 = cursor - 1 | 0;
      if (_bind$4 < 0 || _bind$4 >= _sp.len) {
        $panic();
      }
      const _bind$5 = _sp.buf[_bind$4];
      if (_bind$5 === undefined) {
        return true;
      }
    }
    _L: {
      const _bind$4 = self.src_seen;
      if (_bind$4 === undefined) {
        break _L;
      } else {
        const _Some$2 = _bind$4;
        const _seen = _Some$2;
        if (!(_seen.size === 0)) {
          return _M0MPB3Map8containsGiuE(_seen, id);
        } else {
          break _L;
        }
      }
    }
    const _bind$4 = cursor - 1 | 0;
    let _tmp = 0;
    while (true) {
      const i = _tmp;
      if (i < _bind$4) {
        const _bind$5 = self.src_id;
        if (i < 0 || i >= _bind$5.len) {
          $panic();
        }
        if (_bind$5.buf[i] === id) {
          if (i < 0 || i >= _sp.len) {
            $panic();
          }
          const _bind$6 = _sp.buf[i];
          if (_bind$6 === undefined) {
            return true;
          }
        }
        _tmp = i + 1 | 0;
        continue;
      } else {
        break;
      }
    }
    return false;
  }
}
function _M0MP38opraying8reactive16ReactiveTopology4Node32record__confirmed__plain__source(self, id, new_cursor) {
  const _bind = self.src_seen;
  let seen;
  if (_bind === undefined) {
    const _bind$2 = [];
    const seen$2 = _M0MPB3Map3MapGiuE(new _M0TPB9ArrayViewGUiuEE(_bind$2, 0, 0), undefined);
    self.src_seen = seen$2;
    seen = seen$2;
  } else {
    const _Some = _bind;
    const _seen = _Some;
    if (!(_seen.size === 0)) {
      _M0MPB3Map3setGiuE(_seen, id, undefined);
      return undefined;
    } else {
      seen = _seen;
    }
  }
  const _bind$2 = self.src_proj;
  if (_bind$2 === undefined) {
    let _tmp = 0;
    while (true) {
      const i = _tmp;
      if (i < new_cursor) {
        const _bind$3 = self.src_id;
        if (i < 0 || i >= _bind$3.len) {
          $panic();
        }
        _M0MPB3Map3setGiuE(seen, _bind$3.buf[i], undefined);
        _tmp = i + 1 | 0;
        continue;
      } else {
        return;
      }
    }
  } else {
    const _Some = _bind$2;
    const _sp = _Some;
    let _tmp = 0;
    while (true) {
      const i = _tmp;
      if (i < new_cursor) {
        if (i < 0 || i >= _sp.len) {
          $panic();
        }
        const _bind$3 = _sp.buf[i];
        if (_bind$3 === undefined) {
          const _bind$4 = self.src_id;
          if (i < 0 || i >= _bind$4.len) {
            $panic();
          }
          _M0MPB3Map3setGiuE(seen, _bind$4.buf[i], undefined);
        }
        _tmp = i + 1 | 0;
        continue;
      } else {
        return;
      }
    }
  }
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology16swap__src__slots(self, l, a, b) {
  if (a === b) {
    return undefined;
  }
  const _bind = self.nodes;
  if (l < 0 || l >= _bind.len) {
    $panic();
  }
  const ln = _bind.buf[l];
  const _bind$2 = ln.src_id;
  if (a < 0 || a >= _bind$2.len) {
    $panic();
  }
  const id_a = _bind$2.buf[a];
  const _bind$3 = ln.src_slot;
  if (a < 0 || a >= _bind$3.len) {
    $panic();
  }
  const slot_a = _bind$3.buf[a];
  const _bind$4 = ln.src_id;
  if (b < 0 || b >= _bind$4.len) {
    $panic();
  }
  const id_b = _bind$4.buf[b];
  const _bind$5 = ln.src_slot;
  if (b < 0 || b >= _bind$5.len) {
    $panic();
  }
  const slot_b = _bind$5.buf[b];
  const _bind$6 = ln.src_id;
  if (a < 0 || a >= _bind$6.len) {
    $panic();
  }
  _bind$6.buf[a] = id_b;
  const _bind$7 = ln.src_slot;
  if (a < 0 || a >= _bind$7.len) {
    $panic();
  }
  _bind$7.buf[a] = slot_b;
  const _bind$8 = ln.src_id;
  if (b < 0 || b >= _bind$8.len) {
    $panic();
  }
  _bind$8.buf[b] = id_a;
  const _bind$9 = ln.src_slot;
  if (b < 0 || b >= _bind$9.len) {
    $panic();
  }
  _bind$9.buf[b] = slot_a;
  const _bind$10 = ln.src_proj;
  if (_bind$10 === undefined) {
  } else {
    const _Some = _bind$10;
    const _sp = _Some;
    if (a < 0 || a >= _sp.len) {
      $panic();
    }
    const pa = _sp.buf[a];
    if (b < 0 || b >= _sp.len) {
      $panic();
    }
    const _bind$11 = _sp.buf[b];
    if (a < 0 || a >= _sp.len) {
      $panic();
    }
    _sp.buf[a] = _bind$11;
    if (b < 0 || b >= _sp.len) {
      $panic();
    }
    _sp.buf[b] = pa;
  }
  const _bind$11 = self.nodes;
  if (id_b < 0 || id_b >= _bind$11.len) {
    $panic();
  }
  const _bind$12 = _bind$11.buf[id_b].obs_slot;
  if (slot_b < 0 || slot_b >= _bind$12.len) {
    $panic();
  }
  _bind$12.buf[slot_b] = a;
  const _bind$13 = self.nodes;
  if (id_a < 0 || id_a >= _bind$13.len) {
    $panic();
  }
  const _bind$14 = _bind$13.buf[id_a].obs_slot;
  if (slot_a < 0 || slot_a >= _bind$14.len) {
    $panic();
  }
  _bind$14.buf[slot_a] = b;
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology5track(self, id) {
  const l = self.listener;
  let _tmp;
  if (!(l >= 0)) {
    _tmp = true;
  } else {
    const _bind = self.nodes;
    if (l < 0 || l >= _bind.len) {
      $panic();
    }
    _tmp = _bind.buf[l].disposed;
  }
  if (_tmp) {
    return undefined;
  }
  const _bind = self.nodes;
  if (l < 0 || l >= _bind.len) {
    $panic();
  }
  const ln = _bind.buf[l];
  const cursor = ln.running ? ln.track_cursor : ln.src_id.len;
  const len = ln.src_id.len;
  let _tmp$2;
  if (cursor < len) {
    const _bind$2 = ln.src_id;
    if (cursor < 0 || cursor >= _bind$2.len) {
      $panic();
    }
    _tmp$2 = _bind$2.buf[cursor] === id;
  } else {
    _tmp$2 = false;
  }
  if (_tmp$2) {
    const _bind$2 = ln.src_proj;
    let is_plain;
    if (_bind$2 === undefined) {
      is_plain = true;
    } else {
      const _Some = _bind$2;
      const _sp = _Some;
      if (cursor < 0 || cursor >= _sp.len) {
        $panic();
      }
      const _bind$3 = _sp.buf[cursor];
      is_plain = _bind$3 === undefined;
    }
    if (is_plain) {
      const next_cursor = cursor + 1 | 0;
      ln.track_cursor = next_cursor;
      if (next_cursor > 16) {
        _M0MP38opraying8reactive16ReactiveTopology4Node32record__confirmed__plain__source(ln, id, next_cursor);
      }
      const _p = self.stats_edge_reuses;
      self.stats_edge_reuses = BigInt.asUintN(64, _p) === BigInt.asUintN(64, 9223372036854775807n) ? _p : BigInt.asUintN(64, _p + 1n);
      return undefined;
    }
  }
  if (_M0MP38opraying8reactive16ReactiveTopology4Node29has__confirmed__plain__source(ln, id, cursor)) {
    return undefined;
  }
  if (cursor < len) {
    const tail_scan_end = (len - cursor | 0) <= 8 ? len : cursor + 8 | 0;
    let _tmp$3 = cursor;
    while (true) {
      const k = _tmp$3;
      if (k < tail_scan_end) {
        const _bind$2 = ln.src_id;
        if (k < 0 || k >= _bind$2.len) {
          $panic();
        }
        if (_bind$2.buf[k] === id) {
          const _bind$3 = ln.src_proj;
          let is_plain;
          if (_bind$3 === undefined) {
            is_plain = true;
          } else {
            const _Some = _bind$3;
            const _sp = _Some;
            if (k < 0 || k >= _sp.len) {
              $panic();
            }
            const _bind$4 = _sp.buf[k];
            is_plain = _bind$4 === undefined;
          }
          if (is_plain) {
            _M0MP38opraying8reactive16ReactiveTopology8Topology16swap__src__slots(self, l, cursor, k);
            const next_cursor = cursor + 1 | 0;
            ln.track_cursor = next_cursor;
            if (next_cursor > 16) {
              _M0MP38opraying8reactive16ReactiveTopology4Node32record__confirmed__plain__source(ln, id, next_cursor);
            }
            const _p = self.stats_edge_reuses;
            self.stats_edge_reuses = BigInt.asUintN(64, _p) === BigInt.asUintN(64, 9223372036854775807n) ? _p : BigInt.asUintN(64, _p + 1n);
            return undefined;
          }
        }
        _tmp$3 = k + 1 | 0;
        continue;
      } else {
        break;
      }
    }
  }
  const _bind$2 = self.nodes;
  if (id < 0 || id >= _bind$2.len) {
    $panic();
  }
  const src = _bind$2.buf[id];
  const slot = src.obs_id.len;
  _M0MPC15array5Array4pushGiE(ln.src_id, id);
  _M0MPC15array5Array4pushGiE(ln.src_slot, slot);
  const _bind$3 = ln.src_proj;
  if (_bind$3 === undefined) {
  } else {
    const _Some = _bind$3;
    const _sp = _Some;
    _M0MPC15array5Array4pushGOWEbE(_sp, undefined);
  }
  _M0MPC15array5Array4pushGiE(src.obs_id, l);
  _M0MPC15array5Array4pushGiE(src.obs_slot, len);
  const _bind$4 = src.obs_proj;
  if (_bind$4 === undefined) {
  } else {
    const _Some = _bind$4;
    const _op = _Some;
    _M0MPC15array5Array4pushGOWEbE(_op, undefined);
  }
  if (cursor < len) {
    _M0MP38opraying8reactive16ReactiveTopology8Topology16swap__src__slots(self, l, cursor, len);
  }
  const next_cursor = cursor + 1 | 0;
  ln.track_cursor = next_cursor;
  if (next_cursor > 16) {
    _M0MP38opraying8reactive16ReactiveTopology4Node32record__confirmed__plain__source(ln, id, next_cursor);
  }
  const _p = self.stats_edge_allocs;
  self.stats_edge_allocs = BigInt.asUintN(64, _p) === BigInt.asUintN(64, 9223372036854775807n) ? _p : BigInt.asUintN(64, _p + 1n);
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology4read(self, id) {
  _M0MP38opraying8reactive16ReactiveTopology8Topology12ensure__memo(self, id, false);
  const _bind = self.nodes;
  if (id < 0 || id >= _bind.len) {
    $panic();
  }
  if (!_bind.buf[id].disposed) {
    _M0MP38opraying8reactive16ReactiveTopology8Topology5track(self, id);
    return;
  } else {
    return;
  }
}
function _M0MP38opraying8reactive16ReactiveTopology4Node17ensure__obs__proj(self) {
  const _bind = self.obs_proj;
  if (_bind === undefined) {
    const arr = _M0MPC15array5Array4makeGOWEbE(self.obs_id.len, undefined);
    self.obs_proj = arr;
    return arr;
  } else {
    const _Some = _bind;
    return _Some;
  }
}
function _M0MP38opraying8reactive16ReactiveTopology4Node17ensure__src__proj(self) {
  const _bind = self.src_proj;
  if (_bind === undefined) {
    const arr = _M0MPC15array5Array4makeGOWEbE(self.src_id.len, undefined);
    self.src_proj = arr;
    return arr;
  } else {
    const _Some = _bind;
    return _Some;
  }
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology16track__projected(self, id, differs) {
  const l = self.listener;
  let _tmp;
  if (!(l >= 0)) {
    _tmp = true;
  } else {
    const _bind = self.nodes;
    if (l < 0 || l >= _bind.len) {
      $panic();
    }
    _tmp = _bind.buf[l].disposed;
  }
  if (_tmp) {
    return undefined;
  }
  const _bind = self.nodes;
  if (l < 0 || l >= _bind.len) {
    $panic();
  }
  const ln = _bind.buf[l];
  const cursor = ln.running ? ln.track_cursor : ln.src_id.len;
  if (_M0MP38opraying8reactive16ReactiveTopology4Node29has__confirmed__plain__source(ln, id, cursor)) {
    return undefined;
  }
  const len = ln.src_id.len;
  const proj = differs;
  let _tmp$2;
  if (cursor < len) {
    const _bind$2 = ln.src_id;
    if (cursor < 0 || cursor >= _bind$2.len) {
      $panic();
    }
    _tmp$2 = _bind$2.buf[cursor] === id;
  } else {
    _tmp$2 = false;
  }
  if (_tmp$2) {
    const _bind$2 = ln.src_proj;
    if (_bind$2 === undefined) {
    } else {
      const _Some = _bind$2;
      const _sp = _Some;
      if (cursor < 0 || cursor >= _sp.len) {
        $panic();
      }
      const _bind$3 = _sp.buf[cursor];
      if (_bind$3 === undefined) {
      } else {
        if (cursor < 0 || cursor >= _sp.len) {
          $panic();
        }
        _sp.buf[cursor] = proj;
        const _bind$4 = self.nodes;
        if (id < 0 || id >= _bind$4.len) {
          $panic();
        }
        const src = _bind$4.buf[id];
        const _bind$5 = ln.src_slot;
        if (cursor < 0 || cursor >= _bind$5.len) {
          $panic();
        }
        const slot = _bind$5.buf[cursor];
        const op = _M0MP38opraying8reactive16ReactiveTopology4Node17ensure__obs__proj(src);
        if (slot < 0 || slot >= op.len) {
          $panic();
        }
        op.buf[slot] = proj;
        ln.track_cursor = cursor + 1 | 0;
        const _p = self.stats_edge_reuses;
        self.stats_edge_reuses = BigInt.asUintN(64, _p) === BigInt.asUintN(64, 9223372036854775807n) ? _p : BigInt.asUintN(64, _p + 1n);
        return undefined;
      }
    }
  }
  const _bind$2 = self.nodes;
  if (id < 0 || id >= _bind$2.len) {
    $panic();
  }
  const src = _bind$2.buf[id];
  const sp = _M0MP38opraying8reactive16ReactiveTopology4Node17ensure__src__proj(ln);
  const op = _M0MP38opraying8reactive16ReactiveTopology4Node17ensure__obs__proj(src);
  const slot = src.obs_id.len;
  _M0MPC15array5Array4pushGiE(ln.src_id, id);
  _M0MPC15array5Array4pushGiE(ln.src_slot, slot);
  _M0MPC15array5Array4pushGOWEbE(sp, proj);
  _M0MPC15array5Array4pushGiE(src.obs_id, l);
  _M0MPC15array5Array4pushGiE(src.obs_slot, len);
  _M0MPC15array5Array4pushGOWEbE(op, proj);
  if (cursor < len) {
    _M0MP38opraying8reactive16ReactiveTopology8Topology16swap__src__slots(self, l, cursor, len);
  }
  ln.track_cursor = cursor + 1 | 0;
  const _p = self.stats_edge_allocs;
  self.stats_edge_allocs = BigInt.asUintN(64, _p) === BigInt.asUintN(64, 9223372036854775807n) ? _p : BigInt.asUintN(64, _p + 1n);
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology12read__select(self, id, differs) {
  _M0MP38opraying8reactive16ReactiveTopology8Topology12ensure__memo(self, id, false);
  const _bind = self.nodes;
  if (id < 0 || id >= _bind.len) {
    $panic();
  }
  if (!_bind.buf[id].disposed) {
    _M0MP38opraying8reactive16ReactiveTopology8Topology16track__projected(self, id, differs);
    return;
  } else {
    return;
  }
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology24lazy__memo__node_2einner(self, run, handle, on_release) {
  const gone = self.owner === -3;
  const id = _M0MP38opraying8reactive16ReactiveTopology8Topology11computation(self, 1, run, on_release);
  const _bind = self.nodes;
  if (id < 0 || id >= _bind.len) {
    $panic();
  }
  const n = _bind.buf[id];
  n.lazy_eval = true;
  n.handle = handle;
  if (gone) {
    _M0MP38opraying8reactive16ReactiveTopology8Topology7dispose(self, id);
  }
  return id;
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology18memo__node_2einner(self, run, handle, on_release) {
  const gone = self.owner === -3;
  const id = _M0MP38opraying8reactive16ReactiveTopology8Topology11computation(self, 1, run, on_release);
  const _bind = self.nodes;
  if (id < 0 || id >= _bind.len) {
    $panic();
  }
  _bind.buf[id].handle = handle;
  if (gone) {
    _M0MP38opraying8reactive16ReactiveTopology8Topology7dispose(self, id);
  } else {
    _M0MP38opraying8reactive16ReactiveTopology8Topology19update__computation(self, id);
  }
  return id;
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology12effect__node(self, kind, run, on_release) {
  _L: {
    switch (kind) {
      case 2: {
        break _L;
      }
      case 3: {
        break _L;
      }
      default: {
        return $panic("effect_node: kind must be Effect or UserEffect");
      }
    }
  }
  const gone = self.owner === -3;
  const id = _M0MP38opraying8reactive16ReactiveTopology8Topology11computation(self, kind, run, on_release);
  if (gone) {
    _M0MP38opraying8reactive16ReactiveTopology8Topology7dispose(self, id);
  } else {
    _L$2: {
      _L$3: {
        if (_M0IP38opraying8reactive16ReactiveTopology4KindPB2Eq5equal(kind, 3)) {
          const _bind = self.effects;
          if (_bind === undefined) {
            break _L$3;
          } else {
            _M0MP38opraying8reactive16ReactiveTopology8Topology13queue__effect(self, id);
          }
        } else {
          break _L$3;
        }
        break _L$2;
      }
      _M0MP38opraying8reactive16ReactiveTopology8Topology19update__computation(self, id);
    }
  }
  return id;
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology7untrackGuE(self, f) {
  const _p = self.listener;
  self.listener = -1;
  const listener = _p;
  const _env = { _0: listener, _1: self };
  f();
  const _p$2 = _env._1;
  const _p$3 = _env._0;
  _p$2.listener = _p$3;
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology5batchGuE(self, f) {
  _M0MP38opraying8reactive16ReactiveTopology8Topology12run__updatesGuE(self, false, f);
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology11with__ownerN8_2adeferS1457GuE(_env) {
  const saved = _env._2;
  const listener = _env._1;
  const self = _env._0;
  _M0MP38opraying8reactive16ReactiveTopology8Topology12leave__owner(self, saved);
  self.listener = listener;
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology11with__ownerGuE(self, owner, f) {
  const effective = owner >= 0 && !_M0MP38opraying8reactive16ReactiveTopology8Topology15is__live__owner(self, owner) ? -3 : owner;
  const saved = _M0MP38opraying8reactive16ReactiveTopology8Topology12enter__owner(self, effective);
  const _p = self.listener;
  self.listener = -1;
  const listener = _p;
  const _env = { _0: self, _1: listener, _2: saved };
  _M0MP38opraying8reactive16ReactiveTopology8Topology12run__updatesGuE(self, true, f);
  _M0MP38opraying8reactive16ReactiveTopology8Topology11with__ownerN8_2adeferS1457GuE(_env);
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology10with__rootGuE(self, f) {
  const id = self.owner === -3 ? -3 : _M0MP38opraying8reactive16ReactiveTopology8Topology10root__node(self, false);
  return { _0: id, _1: _M0MP38opraying8reactive16ReactiveTopology8Topology11with__ownerGuE(self, id, f) };
}
function _M0MP38opraying8reactive16ReactiveTopology8Topology14dispose__owner(self, id) {
  _M0MP38opraying8reactive16ReactiveTopology8Topology7untrackGuE(self, () => {
    _M0MP38opraying8reactive16ReactiveTopology8Topology7dispose(self, id);
  });
}
function _M0MP34holt6engine3ops13ReactiveGuest9run__slot(self, slot) {
  const call_host = self.call_host;
  return () => {
    const _bind = call_host(1, slot);
    switch (_bind) {
      case 0: {
        return _M0DTP38opraying8reactive16ReactiveTopology7Outcome4Same__;
      }
      case 1: {
        return _M0DTP38opraying8reactive16ReactiveTopology7Outcome7Changed__;
      }
      default: {
        return new _M0DTP38opraying8reactive16ReactiveTopology7Outcome6Failed(_M0DTPC15error5Error69holt_2fengine_2fops_2eGuestComputationFailed_2eGuestComputationFailed__);
      }
    }
  };
}
function _M0MP34holt6engine3ops13ReactiveGuest13release__slot(self, slot) {
  const call_host = self.call_host;
  return () => {
    call_host(3, slot);
  };
}
function _M0MP34holt6engine3ops13ReactiveGuest10call__slot(self, slot) {
  const call_host = self.call_host;
  return () => {
    call_host(4, slot);
  };
}
function _M0MP34holt6engine3ops13ReactiveGuest16proj__diff__slot(self, slot) {
  const call_host = self.call_host;
  return () => call_host(5, slot) !== 0;
}
function _M0FP34holt6engine3ops30reactive__graph__profile__kind(k) {
  switch (k) {
    case 0: {
      return 0;
    }
    case 1: {
      return 1;
    }
    case 2: {
      return 2;
    }
    case 3: {
      return 3;
    }
    case 4: {
      return 4;
    }
    default: {
      return 5;
    }
  }
}
function _M0FP34holt6engine3ops24reactive__graph__profile(g) {
  const counts = new _M0TPB5ArrayGiE([0, 0, 0, 0, 0, 0], 6);
  const observed = new _M0TPB5ArrayGiE([], 0);
  const unobserved = new _M0TPB5ArrayGiE([], 0);
  const _bind = _M0MP38opraying8reactive16ReactiveTopology8Topology8snapshot(g);
  const _bind$2 = _bind.len;
  const _bind$3 = _bind.buf;
  let _tmp = 0;
  while (true) {
    const _ = _tmp;
    if (_ < _bind$2) {
      const node = _bind$3[_];
      const index = _M0FP34holt6engine3ops30reactive__graph__profile__kind(node.kind);
      if (index < 0 || index >= counts.len) {
        $panic();
      }
      const _bind$4 = counts.buf[index] + 1 | 0;
      if (index < 0 || index >= counts.len) {
        $panic();
      }
      counts.buf[index] = _bind$4;
      if (index === 0) {
        if (node.observer_count === 0) {
          _M0MPC15array5Array4pushGiE(unobserved, node.id);
        } else {
          _M0MPC15array5Array4pushGiE(observed, node.id);
        }
      }
      _tmp = _ + 1 | 0;
      continue;
    } else {
      break;
    }
  }
  const s = _M0MP38opraying8reactive16ReactiveTopology8Topology5stats(g);
  const _string_builder = _M0MPB13StringBuilder21StringBuilder_2einner(8);
  const _p = "lorca-graph kinds=";
  _string_builder.val = `${_string_builder.val}${_p}`;
  _M0MPB13StringBuilder13write__objectGRPB5ArrayGiEE(_string_builder, counts);
  const _p$2 = " evals=";
  _string_builder.val = `${_string_builder.val}${_p$2}`;
  _M0MPB13StringBuilder13write__objectGlE(_string_builder, s.evaluations);
  const _p$3 = " hits=";
  _string_builder.val = `${_string_builder.val}${_p$3}`;
  _M0MPB13StringBuilder13write__objectGlE(_string_builder, s.cache_hits);
  const _p$4 = " prunes=";
  _string_builder.val = `${_string_builder.val}${_p$4}`;
  _M0MPB13StringBuilder13write__objectGlE(_string_builder, s.projection_prunes);
  const _p$5 = " reuses=";
  _string_builder.val = `${_string_builder.val}${_p$5}`;
  _M0MPB13StringBuilder13write__objectGlE(_string_builder, s.edge_reuses);
  const _p$6 = " allocs=";
  _string_builder.val = `${_string_builder.val}${_p$6}`;
  _M0MPB13StringBuilder13write__objectGlE(_string_builder, s.edge_allocs);
  const _p$7 = " observed_signals=";
  _string_builder.val = `${_string_builder.val}${_p$7}`;
  _M0MPB13StringBuilder13write__objectGRPB5ArrayGiEE(_string_builder, observed);
  const _p$8 = " unobserved_signals=";
  _string_builder.val = `${_string_builder.val}${_p$8}`;
  _M0MPB13StringBuilder13write__objectGRPB5ArrayGiEE(_string_builder, unobserved);
  _M0FPB7printlnGsE(_string_builder.val);
}
function _M0MP34holt6engine3ops13ReactiveGuest2op(self, op, a, b) {
  const g = self.graph;
  let r;
  switch (op) {
    case 1: {
      r = _M0MP38opraying8reactive16ReactiveTopology8Topology12signal__node(g);
      break;
    }
    case 2: {
      _M0MP38opraying8reactive16ReactiveTopology8Topology4read(g, a);
      r = 0;
      break;
    }
    case 3: {
      _M0MP38opraying8reactive16ReactiveTopology8Topology6notify(g, a);
      r = 0;
      break;
    }
    case 4: {
      r = _M0MP38opraying8reactive16ReactiveTopology8Topology18memo__node_2einner(g, _M0MP34holt6engine3ops13ReactiveGuest9run__slot(self, a), true, _M0MP34holt6engine3ops13ReactiveGuest13release__slot(self, a));
      break;
    }
    case 5: {
      r = _M0MP38opraying8reactive16ReactiveTopology8Topology12effect__node(g, b === 1 ? 3 : 2, _M0MP34holt6engine3ops13ReactiveGuest9run__slot(self, a), _M0MP34holt6engine3ops13ReactiveGuest13release__slot(self, a));
      break;
    }
    case 6: {
      if (b === 1) {
        _M0MP38opraying8reactive16ReactiveTopology8Topology11with__ownerGuE(g, -2, _M0MP34holt6engine3ops13ReactiveGuest10call__slot(self, a));
        r = -2;
      } else {
        r = _M0MP38opraying8reactive16ReactiveTopology8Topology10with__rootGuE(g, _M0MP34holt6engine3ops13ReactiveGuest10call__slot(self, a))._0;
      }
      break;
    }
    case 7: {
      _M0MP38opraying8reactive16ReactiveTopology8Topology14dispose__owner(g, a);
      r = 0;
      break;
    }
    case 8: {
      const call_host = self.call_host;
      r = _M0MP38opraying8reactive16ReactiveTopology8Topology11on__cleanup(g, () => {
        call_host(2, a);
      }) ? 1 : 0;
      break;
    }
    case 9: {
      const _p = g.listener;
      g.listener = a;
      r = _p;
      break;
    }
    case 11: {
      r = g.owner;
      break;
    }
    case 12: {
      if (a >= 0 && a < _M0MP38opraying8reactive16ReactiveTopology8Topology5slots(g)._1) {
        const _p$2 = g.nodes;
        if (a < 0 || a >= _p$2.len) {
          $panic();
        }
        r = _p$2.buf[a].generation;
      } else {
        r = 0;
      }
      break;
    }
    case 13: {
      let _tmp;
      if (_M0MP38opraying8reactive16ReactiveTopology8Topology4live(g, a, b)) {
        const _p$2 = g.nodes;
        if (a < 0 || a >= _p$2.len) {
          $panic();
        }
        _tmp = !_p$2.buf[a].disposed;
      } else {
        _tmp = false;
      }
      if (_tmp) {
        r = 1;
      } else {
        r = 0;
      }
      break;
    }
    case 14: {
      _M0MP38opraying8reactive16ReactiveTopology8Topology11with__ownerGuE(g, b, _M0MP34holt6engine3ops13ReactiveGuest10call__slot(self, a));
      r = 0;
      break;
    }
    case 15: {
      if (a >= 0 && a < _M0MP38opraying8reactive16ReactiveTopology8Topology5slots(g)._1) {
        if (self.profile) {
          const _string_builder = _M0MPB13StringBuilder21StringBuilder_2einner(8);
          const _p$2 = "lorca-graph-drop id=";
          _string_builder.val = `${_string_builder.val}${_p$2}`;
          _M0MPB13StringBuilder13write__objectGiE(_string_builder, a);
          const _p$3 = " kind=";
          _string_builder.val = `${_string_builder.val}${_p$3}`;
          const _p$4 = g.nodes;
          if (a < 0 || a >= _p$4.len) {
            $panic();
          }
          _M0MPB13StringBuilder13write__objectGiE(_string_builder, _M0FP34holt6engine3ops30reactive__graph__profile__kind(_p$4.buf[a].kind));
          const _p$5 = " observers=";
          _string_builder.val = `${_string_builder.val}${_p$5}`;
          const _p$6 = g.nodes;
          if (a < 0 || a >= _p$6.len) {
            $panic();
          }
          _M0MPB13StringBuilder13write__objectGiE(_string_builder, _p$6.buf[a].obs_id.len);
          const _p$7 = " parent=";
          _string_builder.val = `${_string_builder.val}${_p$7}`;
          const _p$8 = g.nodes;
          if (a < 0 || a >= _p$8.len) {
            $panic();
          }
          _M0MPB13StringBuilder13write__objectGiE(_string_builder, _p$8.buf[a].owner);
          _M0FPB7printlnGsE(_string_builder.val);
        }
        const _p$2 = g.nodes;
        if (a < 0 || a >= _p$2.len) {
          $panic();
        }
        const gen = _p$2.buf[a].generation;
        if (_M0MP38opraying8reactive16ReactiveTopology8Topology4live(g, a, gen)) {
          _M0MP38opraying8reactive16ReactiveTopology8Topology12drop__handle(g, a);
        }
      }
      r = 0;
      break;
    }
    case 16: {
      r = _M0MP38opraying8reactive16ReactiveTopology8Topology14provide__frame(g, a, b, _M0MP34holt6engine3ops13ReactiveGuest13release__slot(self, b)) ? 1 : 0;
      break;
    }
    case 17: {
      const _bind = _M0MP38opraying8reactive16ReactiveTopology8Topology13lookup__frame(g, a);
      if (_bind === undefined) {
        r = -1;
      } else {
        const _Some = _bind;
        r = _Some;
      }
      break;
    }
    case 18: {
      _M0MP38opraying8reactive16ReactiveTopology8Topology5batchGuE(g, _M0MP34holt6engine3ops13ReactiveGuest10call__slot(self, a));
      r = 0;
      break;
    }
    case 19: {
      const _p$2 = g.runaway;
      g.runaway = false;
      if (_p$2) {
        r = 1;
      } else {
        r = 0;
      }
      break;
    }
    case 20: {
      if (self.profile) {
        _M0FP34holt6engine3ops24reactive__graph__profile(g);
      }
      r = _M0MP38opraying8reactive16ReactiveTopology8Topology5slots(g)._0;
      break;
    }
    case 21: {
      r = _M0MP38opraying8reactive16ReactiveTopology8Topology24lazy__memo__node_2einner(g, _M0MP34holt6engine3ops13ReactiveGuest9run__slot(self, a), true, _M0MP34holt6engine3ops13ReactiveGuest13release__slot(self, a));
      break;
    }
    case 22: {
      _M0MP38opraying8reactive16ReactiveTopology8Topology12read__select(g, a, _M0MP34holt6engine3ops13ReactiveGuest16proj__diff__slot(self, b));
      r = 0;
      break;
    }
    case 23: {
      const s = _M0MP38opraying8reactive16ReactiveTopology8Topology5stats(g);
      switch (a) {
        case 0: {
          r = s.active_nodes;
          break;
        }
        case 1: {
          r = s.total_slots;
          break;
        }
        case 2: {
          r = Number(BigInt.asIntN(32, s.evaluations)) | 0;
          break;
        }
        case 3: {
          r = Number(BigInt.asIntN(32, s.cache_hits)) | 0;
          break;
        }
        case 4: {
          r = Number(BigInt.asIntN(32, s.dirtyings)) | 0;
          break;
        }
        case 5: {
          r = Number(BigInt.asIntN(32, s.cleanings)) | 0;
          break;
        }
        case 6: {
          r = Number(BigInt.asIntN(32, s.projection_prunes)) | 0;
          break;
        }
        case 7: {
          r = Number(BigInt.asIntN(32, s.edge_reuses)) | 0;
          break;
        }
        case 8: {
          r = Number(BigInt.asIntN(32, s.edge_allocs)) | 0;
          break;
        }
        case 9: {
          r = Number(BigInt.asIntN(32, s.disposals)) | 0;
          break;
        }
        default: {
          r = -1;
        }
      }
      break;
    }
    default: {
      r = -1;
    }
  }
  if (g.failures.len > 0) {
    _M0MP38opraying8reactive16ReactiveTopology8Topology15clear__failures(g);
  }
  return r;
}
function _M0MP34holt6engine3ops13ReactiveGuest11new_2einner(call_host, profile) {
  return new _M0TP34holt6engine3ops13ReactiveGuest(_M0MP38opraying8reactive16ReactiveTopology8Topology3new(), call_host, profile);
}
(() => {
  const guest = _M0MP34holt6engine3ops13ReactiveGuest11new_2einner(_M0FP44holt6engine3ops11js__prelude24js__call__reactive__host, false);
  _M0FP44holt6engine3ops11js__prelude25js__install__reactive__op((op, a, b) => _M0MP34holt6engine3ops13ReactiveGuest2op(guest, op, a, b));
})();

})();
