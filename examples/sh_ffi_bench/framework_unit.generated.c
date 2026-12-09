
#include "hermes/VM/static_h.h"

#include <stdlib.h>


static uint32_t unit_index;
static inline SHSymbolID* get_symbols(SHUnit *);
static inline SHWritePropertyCacheEntry* get_write_prop_cache(SHUnit *);
static inline SHReadPropertyCacheEntry* get_read_prop_cache(SHUnit *);
static inline SHPrivateNameCacheEntry* get_private_name_cache(SHUnit *);
static const SHSrcLoc s_source_locations[];
static SHNativeFuncInfo s_function_info_table[];
static SHLegacyValue _0_global(SHRuntime *shr);
static SHLegacyValue _1_untypedLocalOp(SHRuntime *shr);
static SHLegacyValue _2_runNapiLoop(SHRuntime *shr);
static SHLegacyValue _3_runShFfiLoop(SHRuntime *shr);
static SHLegacyValue _4_runUntypedToUntyped(SHRuntime *shr);
static SHLegacyValue _5_runCmdBufLoop(SHRuntime *shr);
// examples/sh_ffi_bench/framework_unit.js:2:1
static SHLegacyValue _0_global(SHRuntime *shr) {
  _SH_MODEL();
  struct {
    SHLocals head;
    SHLegacyValue t0;
    SHLegacyValue t1;
    SHLegacyValue t2;
    SHLegacyValue t3;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 10);
  locals.head.count =4;
  SHUnit *shUnit = shr->units[unit_index];
  locals.t0 = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_undefined();
  locals.t2 = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();

L0:
  ;
  locals.t2 = _sh_ljs_create_environment(shr, NULL, 1);
  _sh_ljs_declare_global_var(shr, get_symbols(shUnit)[5] /*untypedLocalOp*/);
  np0 = _sh_ljs_undefined();
  _sh_ljs_store_to_env(shr, locals.t2,np0, 0);
  locals.t0 = _sh_ljs_get_global_object(shr);
  locals.t1 = _sh_ljs_create_closure(shr, NULL, _1_untypedLocalOp, &s_function_info_table[1], shUnit);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[5] /*untypedLocalOp*/, &locals.t1, get_write_prop_cache(shUnit) + 0);
  locals.t1 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[6] /*Int32Array*/, get_read_prop_cache(shUnit) + 0);
  locals.t3 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1);
  frame[1] = _sh_ljs_double(16384);
  frame[4] = locals.t1;
  frame[3] = locals.t1;
  frame[2] = locals.t3;
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  locals.t1 = _sh_ljs_is_object(locals.t1) ? locals.t1 : locals.t3;
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 0);
  locals.t1 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[7] /*globalThis*/, get_read_prop_cache(shUnit) + 2);
  locals.t0 = _sh_ljs_new_object_with_buffer(shr, shUnit, 0, 0);
  locals.t3 = _sh_ljs_create_closure(shr, NULL, _2_runNapiLoop, &s_function_info_table[2], shUnit);
  _sh_prstore_object(shr, &locals.t0, 0, &locals.t3);
  locals.t3 = _sh_ljs_create_closure(shr, NULL, _3_runShFfiLoop, &s_function_info_table[3], shUnit);
  _sh_prstore_object(shr, &locals.t0, 1, &locals.t3);
  locals.t3 = _sh_ljs_create_closure(shr, NULL, _4_runUntypedToUntyped, &s_function_info_table[4], shUnit);
  _sh_prstore_object(shr, &locals.t0, 2, &locals.t3);
  locals.t2 = _sh_ljs_create_closure(shr, &locals.t2, _5_runCmdBufLoop, &s_function_info_table[5], shUnit);
  _sh_prstore_object(shr, &locals.t0, 3, &locals.t2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[8] /*__benchFramework*/, &locals.t0, get_write_prop_cache(shUnit) + 1);
  _sh_leave(shr, &locals.head, frame);
  return locals.t0;
}
// examples/sh_ffi_bench/framework_unit.js:2:1
static SHLegacyValue _1_untypedLocalOp(SHRuntime *shr) {
  struct {
    SHLocals head;
    SHLegacyValue t0;
    SHLegacyValue t1;
    SHLegacyValue t2;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 1);
  locals.head.count =3;
  SHUnit *shUnit = shr->units[unit_index];
  locals.t0 = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_undefined();
  locals.t2 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();
  SHLegacyValue np1 = _sh_ljs_undefined();

L0:
  ;
  locals.t1 = _sh_ljs_param(frame, 3);
  np0 = _sh_ljs_double(0);
  np0 = _sh_ljs_bool(_sh_ljs_less_equal_rjs_inline(shr, &locals.t1, &np0));
  locals.t0 = _sh_ljs_double(-1);
  if(_sh_ljs_get_bool(np0)) goto L2;
  goto L1;

L1:
  ;
  locals.t0 = locals.t1;
  goto L2;
L2:
  ;
  // PhiInst
  locals.t2 = _sh_ljs_param(frame, 1);
  locals.t1 = _sh_ljs_param(frame, 2);
  np0 = _sh_ljs_double(31);
  np1 = _sh_ljs_mul_rjs_inline(shr, &locals.t2, &np0);
  np0 = _sh_ljs_double(17);
  np0 = _sh_ljs_mul_rjs_inline(shr, &locals.t1, &np0);
  np0 = _sh_ljs_double(_sh_ljs_get_double(np1) + _sh_ljs_get_double(np0));
  locals.t0 = _sh_ljs_add_rjs_inline(shr, &np0, &locals.t0);
  np0 = _sh_ljs_double(2147483647);
  np0 = _sh_ljs_bit_and_rjs_inline(shr, &locals.t0, &np0);
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/sh_ffi_bench/framework_unit.js:10:3
static SHLegacyValue _2_runNapiLoop(SHRuntime *shr) {
  struct {
    SHLocals head;
    SHLegacyValue t0;
    SHLegacyValue t1;
    SHLegacyValue t2;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 12);
  locals.head.count =3;
  SHUnit *shUnit = shr->units[unit_index];
  locals.t0 = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_undefined();
  locals.t2 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();
  SHLegacyValue np1 = _sh_ljs_undefined();
  SHLegacyValue np2 = _sh_ljs_undefined();
  SHLegacyValue np3 = _sh_ljs_undefined();
  SHLegacyValue np4 = _sh_ljs_undefined();
  SHLegacyValue np5 = _sh_ljs_undefined();
  SHLegacyValue np6 = _sh_ljs_undefined();
  SHLegacyValue np7 = _sh_ljs_undefined();
  if (!_sh_ljs_is_undefined(frame[-6]))
    _sh_throw_type_error_ascii(shr, "Function is not a constructor");

L0:
  ;
  locals.t1 = _sh_ljs_param(frame, 1);
  locals.t0 = _sh_ljs_get_global_object(shr);
  locals.t0 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[7] /*globalThis*/, get_read_prop_cache(shUnit) + 3);
  locals.t0 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[9] /*$uiInt*/, get_read_prop_cache(shUnit) + 4);
  locals.t0 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[10] /*insertBefore*/, get_read_prop_cache(shUnit) + 5);
  np0 = _sh_ljs_double(0);
  np1 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np0, &locals.t1));
  np5 = _sh_ljs_double(1);
  np4 = _sh_ljs_undefined();
  np3 = _sh_ljs_double(0);
  np2 = _sh_ljs_double(0);
  np0 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np1)) goto L1;
  goto L2;

L1:
  ;
  // PhiInst
  // PhiInst
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t0;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_double(1);
  frame[2] = np3;
  frame[1] = _sh_ljs_double(-1);
  locals.t2 = _sh_ljs_call(shr, frame, 3);
  locals.t2 = _sh_ljs_add_rjs_inline(shr, &np2, &locals.t2);
  np2 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t2));
  np3 = _sh_ljs_double(_sh_ljs_get_double(np3) + _sh_ljs_get_double(np5));
  np1 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np3, &locals.t1));
  np0 = np2;
  if(_sh_ljs_get_bool(np1)) goto L1;
  goto L2;

L2:
  ;
  // PhiInst
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/sh_ffi_bench/framework_unit.js:18:3
static SHLegacyValue _3_runShFfiLoop(SHRuntime *shr) {
  struct {
    SHLocals head;
    SHLegacyValue t0;
    SHLegacyValue t1;
    SHLegacyValue t2;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 12);
  locals.head.count =3;
  SHUnit *shUnit = shr->units[unit_index];
  locals.t0 = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_undefined();
  locals.t2 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();
  SHLegacyValue np1 = _sh_ljs_undefined();
  SHLegacyValue np2 = _sh_ljs_undefined();
  SHLegacyValue np3 = _sh_ljs_undefined();
  SHLegacyValue np4 = _sh_ljs_undefined();
  SHLegacyValue np5 = _sh_ljs_undefined();
  SHLegacyValue np6 = _sh_ljs_undefined();
  SHLegacyValue np7 = _sh_ljs_undefined();
  if (!_sh_ljs_is_undefined(frame[-6]))
    _sh_throw_type_error_ascii(shr, "Function is not a constructor");

L0:
  ;
  locals.t1 = _sh_ljs_param(frame, 1);
  locals.t0 = _sh_ljs_get_global_object(shr);
  locals.t0 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[7] /*globalThis*/, get_read_prop_cache(shUnit) + 6);
  locals.t0 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[11] /*__benchUiFFI*/, get_read_prop_cache(shUnit) + 7);
  locals.t0 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[10] /*insertBefore*/, get_read_prop_cache(shUnit) + 8);
  np0 = _sh_ljs_double(0);
  np1 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np0, &locals.t1));
  np5 = _sh_ljs_double(1);
  np4 = _sh_ljs_undefined();
  np3 = _sh_ljs_double(0);
  np2 = _sh_ljs_double(0);
  np0 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np1)) goto L1;
  goto L2;

L1:
  ;
  // PhiInst
  // PhiInst
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t0;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_double(1);
  frame[2] = np3;
  frame[1] = _sh_ljs_double(-1);
  locals.t2 = _sh_ljs_call(shr, frame, 3);
  locals.t2 = _sh_ljs_add_rjs_inline(shr, &np2, &locals.t2);
  np2 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t2));
  np3 = _sh_ljs_double(_sh_ljs_get_double(np3) + _sh_ljs_get_double(np5));
  np1 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np3, &locals.t1));
  np0 = np2;
  if(_sh_ljs_get_bool(np1)) goto L1;
  goto L2;

L2:
  ;
  // PhiInst
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/sh_ffi_bench/framework_unit.js:26:3
static SHLegacyValue _4_runUntypedToUntyped(SHRuntime *shr) {
  struct {
    SHLocals head;
    SHLegacyValue t0;
    SHLegacyValue t1;
    SHLegacyValue t2;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 12);
  locals.head.count =3;
  SHUnit *shUnit = shr->units[unit_index];
  locals.t0 = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_undefined();
  locals.t2 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();
  SHLegacyValue np1 = _sh_ljs_undefined();
  SHLegacyValue np2 = _sh_ljs_undefined();
  SHLegacyValue np3 = _sh_ljs_undefined();
  SHLegacyValue np4 = _sh_ljs_undefined();
  SHLegacyValue np5 = _sh_ljs_undefined();
  SHLegacyValue np6 = _sh_ljs_undefined();
  SHLegacyValue np7 = _sh_ljs_undefined();
  if (!_sh_ljs_is_undefined(frame[-6]))
    _sh_throw_type_error_ascii(shr, "Function is not a constructor");

L0:
  ;
  locals.t1 = _sh_ljs_param(frame, 1);
  np0 = _sh_ljs_double(0);
  np1 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np0, &locals.t1));
  locals.t0 = _sh_ljs_get_global_object(shr);
  np5 = _sh_ljs_double(1);
  np4 = _sh_ljs_undefined();
  np3 = _sh_ljs_double(0);
  np2 = _sh_ljs_double(0);
  np0 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np1)) goto L1;
  goto L2;

L1:
  ;
  // PhiInst
  // PhiInst
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[5] /*untypedLocalOp*/, get_read_prop_cache(shUnit) + 9);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_double(1);
  frame[2] = np3;
  frame[1] = _sh_ljs_double(-1);
  locals.t2 = _sh_ljs_call(shr, frame, 3);
  locals.t2 = _sh_ljs_add_rjs_inline(shr, &np2, &locals.t2);
  np2 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t2));
  np3 = _sh_ljs_double(_sh_ljs_get_double(np3) + _sh_ljs_get_double(np5));
  np1 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np3, &locals.t1));
  np0 = np2;
  if(_sh_ljs_get_bool(np1)) goto L1;
  goto L2;

L2:
  ;
  // PhiInst
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/sh_ffi_bench/framework_unit.js:33:3
static SHLegacyValue _5_runCmdBufLoop(SHRuntime *shr) {
  struct {
    SHLocals head;
    SHLegacyValue t0;
    SHLegacyValue t1;
    SHLegacyValue t2;
    SHLegacyValue t3;
    SHLegacyValue t4;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 11);
  locals.head.count =5;
  SHUnit *shUnit = shr->units[unit_index];
  locals.t0 = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_undefined();
  locals.t2 = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();
  SHLegacyValue np1 = _sh_ljs_undefined();
  SHLegacyValue np2 = _sh_ljs_undefined();
  SHLegacyValue np3 = _sh_ljs_undefined();
  SHLegacyValue np4 = _sh_ljs_undefined();
  SHLegacyValue np5 = _sh_ljs_undefined();
  SHLegacyValue np6 = _sh_ljs_undefined();
  SHLegacyValue np7 = _sh_ljs_undefined();
  SHLegacyValue np8 = _sh_ljs_undefined();
  SHLegacyValue np9 = _sh_ljs_undefined();
  SHLegacyValue np10 = _sh_ljs_undefined();
  SHLegacyValue np11 = _sh_ljs_undefined();
  SHLegacyValue np12 = _sh_ljs_undefined();
  SHLegacyValue np13 = _sh_ljs_undefined();
  SHLegacyValue np14 = _sh_ljs_undefined();
  SHLegacyValue np15 = _sh_ljs_undefined();
  if (!_sh_ljs_is_undefined(frame[-6]))
    _sh_throw_type_error_ascii(shr, "Function is not a constructor");

L0:
  ;
  locals.t3 = _sh_ljs_param(frame, 1);
  locals.t0 = _sh_ljs_get_global_object(shr);
  locals.t0 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[7] /*globalThis*/, get_read_prop_cache(shUnit) + 10);
  locals.t0 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[12] /*$uiCmd*/, get_read_prop_cache(shUnit) + 11);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[13] /*flush*/, get_read_prop_cache(shUnit) + 12);
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t0 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[14] /*length*/, get_read_prop_cache(shUnit) + 13);
  np0 = _sh_ljs_double(0);
  np4 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np0, &locals.t3));
  np12 = _sh_ljs_double(1);
  np3 = _sh_ljs_undefined();
  np11 = _sh_ljs_double(2);
  np10 = _sh_ljs_double(-1);
  np9 = _sh_ljs_double(3);
  np8 = _sh_ljs_double(4);
  np7 = _sh_ljs_double(0);
  np6 = _sh_ljs_double(0);
  np5 = _sh_ljs_double(0);
  np1 = _sh_ljs_double(0);
  np2 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np4)) goto L1;
  goto L4;

L1:
  ;
  // PhiInst
  // PhiInst
  // PhiInst
  _sh_ljs_put_by_val_numeric_loose_rjs(shr,&locals.t0, np5, &np12);
  np4 = _sh_ljs_double(_sh_ljs_get_double(np5) + _sh_ljs_get_double(np12));
  _sh_ljs_put_by_val_numeric_loose_rjs(shr,&locals.t0, np4, &np12);
  np4 = _sh_ljs_double(_sh_ljs_get_double(np5) + _sh_ljs_get_double(np11));
  _sh_ljs_put_by_val_numeric_loose_rjs(shr,&locals.t0, np4, &np7);
  np4 = _sh_ljs_double(_sh_ljs_get_double(np5) + _sh_ljs_get_double(np9));
  _sh_ljs_put_by_val_numeric_loose_rjs(shr,&locals.t0, np4, &np10);
  np4 = _sh_ljs_double(_sh_ljs_get_double(np5) + _sh_ljs_get_double(np8));
  np15 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np4, locals.t2));
  np14 = np6;
  np13 = np4;
  if(_sh_ljs_get_bool(np15)) goto L2;
  goto L3;

L2:
  ;
  frame[5] = _sh_ljs_undefined();
  frame[4] = locals.t1;
  frame[3] = _sh_ljs_undefined();
  frame[2] = locals.t0;
  frame[1] = np4;
  locals.t4 = _sh_ljs_call(shr, frame, 2);
  locals.t4 = _sh_ljs_add_rjs_inline(shr, &np6, &locals.t4);
  np14 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t4));
  np13 = _sh_ljs_double(0);
  goto L3;
L3:
  ;
  // PhiInst
  // PhiInst
  np7 = _sh_ljs_double(_sh_ljs_get_double(np7) + _sh_ljs_get_double(np12));
  np4 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np7, &locals.t3));
  np6 = np14;
  np5 = np13;
  np1 = np6;
  np2 = np5;
  if(_sh_ljs_get_bool(np4)) goto L1;
  goto L4;

L4:
  ;
  // PhiInst
  // PhiInst
  np4 = _sh_ljs_bool(_sh_ljs_get_double(np2) > _sh_ljs_get_double(np0));
  np0 = np1;
  if(_sh_ljs_get_bool(np4)) goto L5;
  goto L6;

L5:
  ;
  frame[5] = _sh_ljs_undefined();
  frame[4] = locals.t1;
  frame[3] = _sh_ljs_undefined();
  frame[2] = locals.t0;
  frame[1] = np2;
  locals.t0 = _sh_ljs_call(shr, frame, 2);
  locals.t0 = _sh_ljs_add_rjs_inline(shr, &np1, &locals.t0);
  np0 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t0));
  goto L6;
L6:
  ;
  // PhiInst
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
static unsigned char s_literal_val_buffer[1] = {4,};
static unsigned char s_obj_key_buffer[9] = {84,0,0,1,0,2,0,3,0,};
static const SHShapeTableEntry s_obj_shape_table[] = {
  { .key_buffer_offset = 0, .num_props = 4 },
};

static const SHSrcLoc s_source_locations[] = {
  { .filename_idx = 4, .line = 0, .column = 0 },
};

static SHNativeFuncInfo s_function_info_table[] = {
  { .name_index = 15, .arg_count = 0, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 5, .arg_count = 3, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 0, .arg_count = 1, .prohibit_invoke = 1, .kind = 0 },
  { .name_index = 1, .arg_count = 1, .prohibit_invoke = 1, .kind = 0 },
  { .name_index = 2, .arg_count = 1, .prohibit_invoke = 1, .kind = 0 },
  { .name_index = 3, .arg_count = 1, .prohibit_invoke = 1, .kind = 0 },
};
static const char s_ascii_pool[] = {
  'r', 'u', 'n', 'N', 'a', 'p', 'i', 'L', 'o', 'o', 'p', '\0',
  'r', 'u', 'n', 'S', 'h', 'F', 'f', 'i', 'L', 'o', 'o', 'p', '\0',
  'r', 'u', 'n', 'U', 'n', 't', 'y', 'p', 'e', 'd', 'T', 'o', 'U', 'n', 't', 'y', 'p', 'e', 'd', '\0',
  'r', 'u', 'n', 'C', 'm', 'd', 'B', 'u', 'f', 'L', 'o', 'o', 'p', '\0',
  '\0',
  'u', 'n', 't', 'y', 'p', 'e', 'd', 'L', 'o', 'c', 'a', 'l', 'O', 'p', '\0',
  'I', 'n', 't', '3', '2', 'A', 'r', 'r', 'a', 'y', '\0',
  'g', 'l', 'o', 'b', 'a', 'l', 'T', 'h', 'i', 's', '\0',
  '_', '_', 'b', 'e', 'n', 'c', 'h', 'F', 'r', 'a', 'm', 'e', 'w', 'o', 'r', 'k', '\0',
  '$', 'u', 'i', 'I', 'n', 't', '\0',
  'i', 'n', 's', 'e', 'r', 't', 'B', 'e', 'f', 'o', 'r', 'e', '\0',
  '_', '_', 'b', 'e', 'n', 'c', 'h', 'U', 'i', 'F', 'F', 'I', '\0',
  '$', 'u', 'i', 'C', 'm', 'd', '\0',
  'f', 'l', 'u', 's', 'h', '\0',
  'l', 'e', 'n', 'g', 't', 'h', '\0',
  'g', 'l', 'o', 'b', 'a', 'l', '\0',
};
static const char16_t s_u16_pool[] = {
};
static const uint32_t s_strings[] = {0,11,2599158518,12,12,3862355929,25,19,3116080395,45,13,1720115595,59,0,0,60,14,4143094406,75,10,2024505036,86,10,4077459857,97,16,3288611087,114,6,3604114571,121,12,2657636971,134,12,1345367808,147,6,1248074661,154,5,4111664327,160,6,363462486,167,6,615793799,};
#define CREATE_THIS_UNIT sh_export_bench_framework
static const unsigned char s_binary_data[1] = {0};
struct UnitData {
  SHUnit unit;
  SHSymbolID symbol_data[16];
  SHWritePropertyCacheEntry write_prop_cache_data[2];
  SHReadPropertyCacheEntry read_prop_cache_data[14];
  SHPrivateNameCacheEntry private_name_cache_data[0];
  SHCompressedPointer object_literal_class_cache[1];
};
SHUnit *CREATE_THIS_UNIT(void) {
  struct UnitData *unit_data = calloc(sizeof(struct UnitData), 1);
  *unit_data = (struct UnitData){.unit = {.index = &unit_index,.num_symbols =16, .num_write_prop_cache_entries = 2, .num_read_prop_cache_entries = 14, .ascii_pool = s_ascii_pool, .u16_pool = s_u16_pool,.strings = s_strings, .symbols = unit_data->symbol_data,.write_prop_cache = unit_data->write_prop_cache_data,.read_prop_cache = unit_data->read_prop_cache_data, .private_name_cache = unit_data->private_name_cache_data, .obj_key_buffer = s_obj_key_buffer, .obj_key_buffer_size = 9, .literal_val_buffer = s_literal_val_buffer, .literal_val_buffer_size = 1, .obj_shape_table = s_obj_shape_table, .obj_shape_table_count = 1, .object_literal_class_cache = unit_data->object_literal_class_cache, .source_locations = s_source_locations, .source_locations_size = 1, .unit_main = _0_global, .unit_main_info = &s_function_info_table[0], .unit_name = "sh_compiled", .binary_data = s_binary_data, .binary_data_size = 0 }};
  return (SHUnit *)unit_data;
}

SHSymbolID *get_symbols(SHUnit *unit) {
  return ((struct UnitData *)unit)->symbol_data;
}

SHWritePropertyCacheEntry *get_write_prop_cache(SHUnit *unit) {
  return ((struct UnitData *)unit)->write_prop_cache_data;
}
SHReadPropertyCacheEntry *get_read_prop_cache(SHUnit *unit) {
  return ((struct UnitData *)unit)->read_prop_cache_data;
}
SHPrivateNameCacheEntry *get_private_name_cache(SHUnit *unit) {
  return ((struct UnitData *)unit)->private_name_cache_data;
}

#include "mbt_shunit.h"
MBT_HERMES_EXPORT_SH_UNIT(bench_framework)
