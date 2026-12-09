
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
static SHLegacyValue _1_Array(SHRuntime *shr);
static SHLegacyValue _2_Array_1_(SHRuntime *shr);
static SHLegacyValue _3_Array_2_(SHRuntime *shr);
static SHLegacyValue _4_Array_3_(SHRuntime *shr);
static SHLegacyValue _5_markDownstream(SHRuntime *shr);
static SHLegacyValue _6_writeSig(SHRuntime *shr);
static SHLegacyValue _7_runTypedReactiveBench(SHRuntime *shr);
static SHLegacyValue _8_markDynDownstream(SHRuntime *shr);
static SHLegacyValue _9_createRootApi(SHRuntime *shr);
static SHLegacyValue _10_createSignalApi(SHRuntime *shr);
static SHLegacyValue _11_createMemoApi(SHRuntime *shr);
static SHLegacyValue _12_createRenderEffectApi(SHRuntime *shr);
static SHLegacyValue _13_dynOnCleanup(SHRuntime *shr);
static SHLegacyValue _14_Sig(SHRuntime *shr);
static SHLegacyValue _15_Comp(SHRuntime *shr);
static SHLegacyValue _16_DynSig(SHRuntime *shr);
static SHLegacyValue _17_DynComp(SHRuntime *shr);
static SHLegacyValue _18__3_(SHRuntime *shr);
static SHLegacyValue _19__4_(SHRuntime *shr);
static SHLegacyValue _20__5_(SHRuntime *shr);
static SHLegacyValue _21_leftFn(SHRuntime *shr);
static SHLegacyValue _22_rightFn(SHRuntime *shr);
static SHLegacyValue _23__6_(SHRuntime *shr);
static SHLegacyValue _24_dispose(SHRuntime *shr);
static SHLegacyValue _25_get(SHRuntime *shr);
static SHLegacyValue _26_set(SHRuntime *shr);
static SHLegacyValue _27__7_(SHRuntime *shr);
static SHLegacyValue _28__8_(SHRuntime *shr);
// examples/reactive_exp/typed_reactive.js:3:1
static SHLegacyValue _0_global(SHRuntime *shr) {
  _SH_MODEL();
  struct {
    SHLocals head;
    SHLegacyValue t0;
    SHLegacyValue t1;
    SHLegacyValue t2;
    SHLegacyValue t3;
    SHLegacyValue t4;
    SHLegacyValue t5;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 1);
  locals.head.count =6;
  SHUnit *shUnit = shr->units[unit_index];
  locals.t0 = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_undefined();
  locals.t2 = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();
  SHLegacyValue np1 = _sh_ljs_undefined();

L0:
  ;
  locals.t1 = _sh_ljs_create_environment(shr, NULL, 4);
  np1 = _sh_ljs_null();
  locals.t3 = _sh_ljs_new_object_with_parent(shr, &np1);
  _sh_ljs_store_to_env(shr, locals.t1,locals.t3, 0);
  locals.t0 = _sh_ljs_create_closure(shr, NULL, _1_Array, &s_function_info_table[1], shUnit);
  _sh_ljs_put_by_id_strict_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[13] /*prototype*/, &locals.t3, get_write_prop_cache(shUnit) + 0);
  locals.t2 = _sh_ljs_new_object_with_parent(shr, &np1);
  _sh_ljs_store_to_env(shr, locals.t1,locals.t2, 1);
  locals.t0 = _sh_ljs_create_closure(shr, NULL, _2_Array_1_, &s_function_info_table[2], shUnit);
  _sh_ljs_put_by_id_strict_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[13] /*prototype*/, &locals.t2, get_write_prop_cache(shUnit) + 1);
  locals.t0 = _sh_ljs_new_object_with_parent(shr, &np1);
  _sh_ljs_store_to_env(shr, locals.t1,locals.t0, 2);
  locals.t2 = _sh_ljs_create_closure(shr, NULL, _3_Array_2_, &s_function_info_table[3], shUnit);
  _sh_ljs_put_by_id_strict_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[13] /*prototype*/, &locals.t0, get_write_prop_cache(shUnit) + 2);
  locals.t4 = _sh_ljs_new_object_with_parent(shr, &np1);
  _sh_ljs_store_to_env(shr, locals.t1,locals.t4, 3);
  locals.t2 = _sh_ljs_create_closure(shr, NULL, _4_Array_3_, &s_function_info_table[4], shUnit);
  _sh_ljs_put_by_id_strict_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[13] /*prototype*/, &locals.t4, get_write_prop_cache(shUnit) + 3);
  locals.t2 = _sh_ljs_create_environment(shr, &locals.t1, 16);
  np0 = _sh_ljs_undefined();
  _sh_ljs_store_to_env(shr, locals.t2,np0, 0);
  _sh_ljs_store_to_env(shr, locals.t2,np0, 1);
  _sh_ljs_store_to_env(shr, locals.t2,np0, 2);
  _sh_ljs_store_to_env(shr, locals.t2,np0, 3);
  _sh_ljs_store_to_env(shr, locals.t2,np0, 6);
  _sh_ljs_store_to_env(shr, locals.t2,np0, 7);
  _sh_ljs_store_to_env(shr, locals.t2,np0, 8);
  _sh_ljs_store_to_env(shr, locals.t2,np0, 9);
  _sh_ljs_store_to_env(shr, locals.t2,np0, 10);
  locals.t4 = _sh_ljs_create_closure(shr, &locals.t2, _5_markDownstream, &s_function_info_table[5], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t4, 4);
  locals.t4 = _sh_ljs_create_closure(shr, &locals.t2, _6_writeSig, &s_function_info_table[6], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t4, 5);
  locals.t4 = _sh_ljs_create_closure(shr, &locals.t2, _8_markDynDownstream, &s_function_info_table[8], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t4, 11);
  locals.t5 = _sh_ljs_new_object_with_parent(shr, &np1);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t5, 12);
  locals.t4 = _sh_ljs_create_closure(shr, &locals.t1, _14_Sig, &s_function_info_table[14], shUnit);
  _sh_ljs_put_by_id_strict_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[13] /*prototype*/, &locals.t5, get_write_prop_cache(shUnit) + 4);
  locals.t5 = _sh_ljs_create_closure(shr, &locals.t1, _15_Comp, &s_function_info_table[15], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t5, 0);
  locals.t4 = _sh_ljs_new_object_with_parent(shr, &np1);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t4, 13);
  _sh_ljs_put_by_id_strict_rjs(shr, shUnit, &locals.t5, get_symbols(shUnit)[13] /*prototype*/, &locals.t4, get_write_prop_cache(shUnit) + 5);
  _sh_ljs_store_to_env(shr, locals.t2,np1, 1);
  locals.t4 = _sh_new_fastarray_with_proto(shr, &locals.t3, 0);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t4, 2);
  locals.t3 = _sh_new_fastarray_with_proto(shr, &locals.t3, 0);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t3, 3);
  locals.t4 = _sh_ljs_create_closure(shr, &locals.t1, _16_DynSig, &s_function_info_table[16], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t4, 6);
  locals.t3 = _sh_ljs_new_object_with_parent(shr, &np1);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t3, 14);
  _sh_ljs_put_by_id_strict_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[13] /*prototype*/, &locals.t3, get_write_prop_cache(shUnit) + 6);
  locals.t3 = _sh_ljs_create_closure(shr, &locals.t1, _17_DynComp, &s_function_info_table[17], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t3, 7);
  locals.t1 = _sh_ljs_new_object_with_parent(shr, &np1);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 15);
  _sh_ljs_put_by_id_strict_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[13] /*prototype*/, &locals.t1, get_write_prop_cache(shUnit) + 7);
  _sh_ljs_store_to_env(shr, locals.t2,np1, 8);
  locals.t0 = _sh_new_fastarray_with_proto(shr, &locals.t0, 0);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t0, 9);
  _sh_ljs_store_to_env(shr, locals.t2,np1, 10);
  locals.t0 = _sh_ljs_get_global_object(shr);
  locals.t3 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[14] /*globalThis*/, get_read_prop_cache(shUnit) + 0);
  locals.t1 = _sh_ljs_create_closure(shr, &locals.t2, _7_runTypedReactiveBench, &s_function_info_table[7], shUnit);
  _sh_ljs_put_by_id_strict_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[15] /*__typedReactiveBench*/, &locals.t1, get_write_prop_cache(shUnit) + 8);
  locals.t1 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[14] /*globalThis*/, get_read_prop_cache(shUnit) + 1);
  locals.t0 = _sh_ljs_new_object_with_buffer(shr, shUnit, 0, 0);
  locals.t3 = _sh_ljs_create_closure(shr, &locals.t2, _9_createRootApi, &s_function_info_table[9], shUnit);
  _sh_prstore_object(shr, &locals.t0, 0, &locals.t3);
  locals.t3 = _sh_ljs_create_closure(shr, &locals.t2, _10_createSignalApi, &s_function_info_table[10], shUnit);
  _sh_prstore_object(shr, &locals.t0, 1, &locals.t3);
  locals.t3 = _sh_ljs_create_closure(shr, &locals.t2, _11_createMemoApi, &s_function_info_table[11], shUnit);
  _sh_prstore_object(shr, &locals.t0, 2, &locals.t3);
  locals.t3 = _sh_ljs_create_closure(shr, &locals.t2, _12_createRenderEffectApi, &s_function_info_table[12], shUnit);
  _sh_prstore_object(shr, &locals.t0, 3, &locals.t3);
  locals.t2 = _sh_ljs_create_closure(shr, &locals.t2, _13_dynOnCleanup, &s_function_info_table[13], shUnit);
  _sh_prstore_object(shr, &locals.t0, 4, &locals.t2);
  _sh_ljs_put_by_id_strict_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[16] /*__typedR*/, &locals.t0, get_write_prop_cache(shUnit) + 9);
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// none:0,0
static SHLegacyValue _1_Array(SHRuntime *shr) {
  struct {
    SHLocals head;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 1);
  locals.head.count =0;
  SHUnit *shUnit = shr->units[unit_index];
  SHLegacyValue np0 = _sh_ljs_undefined();

L0:
  ;
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// none:0,0
static SHLegacyValue _2_Array_1_(SHRuntime *shr) {
  struct {
    SHLocals head;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 1);
  locals.head.count =0;
  SHUnit *shUnit = shr->units[unit_index];
  SHLegacyValue np0 = _sh_ljs_undefined();

L0:
  ;
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// none:0,0
static SHLegacyValue _3_Array_2_(SHRuntime *shr) {
  struct {
    SHLocals head;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 1);
  locals.head.count =0;
  SHUnit *shUnit = shr->units[unit_index];
  SHLegacyValue np0 = _sh_ljs_undefined();

L0:
  ;
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// none:0,0
static SHLegacyValue _4_Array_3_(SHRuntime *shr) {
  struct {
    SHLocals head;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 1);
  locals.head.count =0;
  SHUnit *shUnit = shr->units[unit_index];
  SHLegacyValue np0 = _sh_ljs_undefined();

L0:
  ;
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/typed_reactive.js:54:3
static SHLegacyValue _5_markDownstream(SHRuntime *shr) {
  struct {
    SHLocals head;
    SHLegacyValue t0;
    SHLegacyValue t1;
    SHLegacyValue t2;
    SHLegacyValue t3;
    SHLegacyValue t4;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 10);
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

L0:
  ;
  locals.t1 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t0 = _sh_ljs_param(frame, 1);
  np6 = _sh_fastarray_length(shr, &locals.t0);
  np5 = _sh_ljs_double(0);
  np1 = _sh_ljs_bool(_sh_ljs_get_double(np5) < _sh_ljs_get_double(np6));
  np4 = _sh_ljs_double(1);
  np0 = _sh_ljs_undefined();
  np3 = _sh_ljs_double(2);
  np2 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np1)) goto L1;
  goto L6;

L1:
  ;
  // PhiInst
  locals.t3 = _sh_fastarray_load(shr, &locals.t0, _sh_ljs_get_double(np2));
  np1 = _sh_prload(shr, locals.t3, 2);
  np1 = _sh_ljs_bool(_sh_ljs_get_double(np1) == _sh_ljs_get_double(np5));
  if(_sh_ljs_get_bool(np1)) goto L2;
  goto L5;

L2:
  ;
  _sh_prstore_number(shr, &locals.t3, 2, &np3);
  np1 = _sh_prload(shr, locals.t3, 0);
  np1 = _sh_ljs_bool(_sh_ljs_get_double(np1) == _sh_ljs_get_double(np4));
  if(_sh_ljs_get_bool(np1)) goto L4;
  goto L3;

L3:
  ;
  frame[3] = _sh_ljs_load_from_env(locals.t1, 4);
  locals.t2 = _sh_prload(shr, locals.t3, 5);
  if (!(_sh_ljs_is_object(locals.t2))) _sh_throw_empty(shr);
  frame[1] = locals.t2;
  frame[4] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_double(0);
  frame[9] = _sh_ljs_native_pointer(frame);
  frame[8] = _sh_ljs_native_pointer((void*)0);
  frame[7] = _sh_ljs_native_pointer((void*)0);
  frame[6] = _sh_ljs_native_pointer((void*)0);
  frame[5] = _sh_ljs_native_uint32(1);
  np1 = _5_markDownstream(shr);
  goto L5;
L4:
  ;
  locals.t2 = _sh_ljs_load_from_env(locals.t1, 3);
  if (!(_sh_ljs_is_object(locals.t2))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  _sh_fastarray_push(shr, &locals.t3, &locals.t2);
  goto L5;
L5:
  ;
  np2 = _sh_ljs_double(_sh_ljs_get_double(np2) + _sh_ljs_get_double(np4));
  np1 = _sh_ljs_bool(_sh_ljs_get_double(np2) < _sh_ljs_get_double(np6));
  if(_sh_ljs_get_bool(np1)) goto L1;
  goto L6;

L6:
  ;
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/typed_reactive.js:77:3
static SHLegacyValue _6_writeSig(SHRuntime *shr) {
  struct {
    SHLocals head;
    SHLegacyValue t0;
    SHLegacyValue t1;
    SHLegacyValue t2;
    SHLegacyValue t3;
    SHLegacyValue t4;
    SHLegacyValue t5;
    SHLegacyValue t6;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 10);
  locals.head.count =7;
  SHUnit *shUnit = shr->units[unit_index];
  locals.t0 = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_undefined();
  locals.t2 = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_undefined();
  locals.t6 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();
  SHLegacyValue np1 = _sh_ljs_undefined();
  SHLegacyValue np2 = _sh_ljs_undefined();
  SHLegacyValue np3 = _sh_ljs_undefined();
  SHLegacyValue np4 = _sh_ljs_undefined();
  SHLegacyValue np5 = _sh_ljs_undefined();
  SHLegacyValue np6 = _sh_ljs_undefined();
  SHLegacyValue np7 = _sh_ljs_undefined();
  SHLegacyValue np8 = _sh_ljs_undefined();

L0:
  ;
  locals.t0 = _sh_ljs_param(frame, 1);
  np0 = _sh_ljs_param(frame, 2);
  np1 = _sh_prload(shr, locals.t0, 0);
  np1 = _sh_ljs_bool(_sh_ljs_get_double(np1) == _sh_ljs_get_double(np0));
  if(_sh_ljs_get_bool(np1)) goto L21;
  goto L1;

L1:
  ;
  locals.t2 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  _sh_prstore_number(shr, &locals.t0, 0, &np0);
  locals.t0 = _sh_prload(shr, locals.t0, 1);
  if (!(_sh_ljs_is_object(locals.t0))) _sh_throw_empty(shr);
  np6 = _sh_fastarray_length(shr, &locals.t0);
  np5 = _sh_ljs_double(0);
  np1 = _sh_ljs_bool(_sh_ljs_get_double(np5) < _sh_ljs_get_double(np6));
  np4 = _sh_ljs_double(1);
  np0 = _sh_ljs_undefined();
  np3 = _sh_ljs_double(2);
  np2 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np1)) goto L2;
  goto L12;

L2:
  ;
  // PhiInst
  locals.t3 = _sh_fastarray_load(shr, &locals.t0, _sh_ljs_get_double(np2));
  np1 = _sh_prload(shr, locals.t3, 2);
  np1 = _sh_ljs_bool(_sh_ljs_get_double(np1) == _sh_ljs_get_double(np5));
  if(_sh_ljs_get_bool(np1)) goto L3;
  goto L11;

L3:
  ;
  _sh_prstore_number(shr, &locals.t3, 2, &np3);
  np1 = _sh_prload(shr, locals.t3, 0);
  np1 = _sh_ljs_bool(_sh_ljs_get_double(np1) == _sh_ljs_get_double(np4));
  if(_sh_ljs_get_bool(np1)) goto L10;
  goto L4;

L4:
  ;
  locals.t1 = _sh_prload(shr, locals.t3, 5);
  if (!(_sh_ljs_is_object(locals.t1))) _sh_throw_empty(shr);
  np8 = _sh_fastarray_length(shr, &locals.t1);
  np1 = _sh_ljs_bool(_sh_ljs_get_double(np5) < _sh_ljs_get_double(np8));
  np7 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np1)) goto L5;
  goto L11;

L5:
  ;
  // PhiInst
  locals.t5 = _sh_fastarray_load(shr, &locals.t1, _sh_ljs_get_double(np7));
  np1 = _sh_prload(shr, locals.t5, 2);
  np1 = _sh_ljs_bool(_sh_ljs_get_double(np1) == _sh_ljs_get_double(np5));
  if(_sh_ljs_get_bool(np1)) goto L6;
  goto L9;

L6:
  ;
  _sh_prstore_number(shr, &locals.t5, 2, &np3);
  np1 = _sh_prload(shr, locals.t5, 0);
  np1 = _sh_ljs_bool(_sh_ljs_get_double(np1) == _sh_ljs_get_double(np4));
  if(_sh_ljs_get_bool(np1)) goto L8;
  goto L7;

L7:
  ;
  frame[3] = _sh_ljs_load_from_env(locals.t2, 4);
  locals.t4 = _sh_prload(shr, locals.t5, 5);
  if (!(_sh_ljs_is_object(locals.t4))) _sh_throw_empty(shr);
  frame[1] = locals.t4;
  frame[4] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_double(0);
  frame[9] = _sh_ljs_native_pointer(frame);
  frame[8] = _sh_ljs_native_pointer((void*)0);
  frame[7] = _sh_ljs_native_pointer((void*)0);
  frame[6] = _sh_ljs_native_pointer((void*)0);
  frame[5] = _sh_ljs_native_uint32(1);
  np1 = _5_markDownstream(shr);
  goto L9;
L8:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t2, 3);
  if (!(_sh_ljs_is_object(locals.t4))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  _sh_fastarray_push(shr, &locals.t5, &locals.t4);
  goto L9;
L9:
  ;
  np7 = _sh_ljs_double(_sh_ljs_get_double(np7) + _sh_ljs_get_double(np4));
  np1 = _sh_ljs_bool(_sh_ljs_get_double(np7) < _sh_ljs_get_double(np8));
  if(_sh_ljs_get_bool(np1)) goto L5;
  goto L11;

L10:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t2, 3);
  if (!(_sh_ljs_is_object(locals.t1))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  _sh_fastarray_push(shr, &locals.t3, &locals.t1);
  goto L11;
L11:
  ;
  np2 = _sh_ljs_double(_sh_ljs_get_double(np2) + _sh_ljs_get_double(np4));
  np1 = _sh_ljs_bool(_sh_ljs_get_double(np2) < _sh_ljs_get_double(np6));
  if(_sh_ljs_get_bool(np1)) goto L2;
  goto L12;

L12:
  ;
  locals.t0 = _sh_ljs_load_from_env(locals.t2, 3);
  if (!(_sh_ljs_is_object(locals.t0))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  locals.t1 = locals.t0;
  locals.t0 = _sh_ljs_get_env(shr, locals.t2, 1);
  locals.t3 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t3 = _sh_new_fastarray_with_proto(shr, &locals.t3, 0);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t3, 3);
  np3 = _sh_fastarray_length(shr, &locals.t1);
  np1 = _sh_ljs_bool(_sh_ljs_get_double(np5) < _sh_ljs_get_double(np3));
  np2 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np1)) goto L13;
  goto L20;

L13:
  ;
  // PhiInst
  locals.t3 = _sh_fastarray_load(shr, &locals.t1, _sh_ljs_get_double(np2));
  np1 = _sh_prload(shr, locals.t3, 2);
  np1 = _sh_ljs_bool(_sh_ljs_get_double(np1) != _sh_ljs_get_double(np5));
  if(_sh_ljs_get_bool(np1)) goto L14;
  goto L19;

L14:
  ;
  locals.t4 = _sh_prload(shr, locals.t3, 6);
  if (!(_sh_ljs_is_object(locals.t4))) _sh_throw_empty(shr);
  np1 = _sh_fastarray_length(shr, &locals.t4);
  np6 = _sh_ljs_bool(_sh_ljs_get_double(np5) < _sh_ljs_get_double(np1));
  np7 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np6)) goto L15;
  goto L16;

L15:
  ;
  // PhiInst
  frame[3] = _sh_fastarray_load(shr, &locals.t4, _sh_ljs_get_double(np7));
  frame[4] = _sh_ljs_undefined();
  frame[2] = locals.t4;
  frame[9] = _sh_ljs_native_pointer(frame);
  frame[8] = _sh_ljs_native_pointer((void*)0);
  frame[7] = _sh_ljs_native_pointer((void*)0);
  frame[6] = _sh_ljs_native_pointer((void*)0);
  frame[5] = _sh_ljs_native_uint32(0);
  np6 = ((SHNativeJSFunction *)_sh_ljs_get_pointer(frame[3]))->functionPtr(shr);
  np7 = _sh_ljs_double(_sh_ljs_get_double(np7) + _sh_ljs_get_double(np4));
  np6 = _sh_ljs_bool(_sh_ljs_get_double(np7) < _sh_ljs_get_double(np1));
  if(_sh_ljs_get_bool(np6)) goto L15;
  goto L16;

L16:
  ;
  np1 = _sh_ljs_bool(_sh_ljs_get_double(np1) > _sh_ljs_get_double(np5));
  if(_sh_ljs_get_bool(np1)) goto L17;
  goto L18;

L17:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 1);
  locals.t4 = _sh_new_fastarray_with_proto(shr, &locals.t4, 0);
  _sh_prstore_object(shr, &locals.t3, 6, &locals.t4);
  goto L18;
L18:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t2, 1);
  if (_sh_ljs_is_undefined(locals.t4)) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  _sh_ljs_store_to_env(shr, locals.t2,locals.t3, 1);
  locals.t5 = _sh_prload(shr, locals.t3, 4);
  if (!(_sh_ljs_is_object(locals.t5))) _sh_throw_empty(shr);
  frame[3] = locals.t5;
  frame[4] = _sh_ljs_undefined();
  frame[2] = locals.t3;
  frame[9] = _sh_ljs_native_pointer(frame);
  frame[8] = _sh_ljs_native_pointer((void*)0);
  frame[7] = _sh_ljs_native_pointer((void*)0);
  frame[6] = _sh_ljs_native_pointer((void*)0);
  frame[5] = _sh_ljs_native_uint32(0);
  np1 = ((SHNativeJSFunction *)_sh_ljs_get_pointer(frame[3]))->functionPtr(shr);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t4, 1);
  _sh_prstore_number(shr, &locals.t3, 1, &np1);
  _sh_prstore_number(shr, &locals.t3, 2, &np5);
  goto L19;
L19:
  ;
  np2 = _sh_ljs_double(_sh_ljs_get_double(np2) + _sh_ljs_get_double(np4));
  np1 = _sh_ljs_bool(_sh_ljs_get_double(np2) < _sh_ljs_get_double(np3));
  if(_sh_ljs_get_bool(np1)) goto L13;
  goto L20;

L20:
  ;
  _sh_leave(shr, &locals.head, frame);
  return np0;

L21:
  ;
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/typed_reactive.js:118:3
static SHLegacyValue _7_runTypedReactiveBench(SHRuntime *shr) {
  struct {
    SHLocals head;
    SHLegacyValue t0;
    SHLegacyValue t1;
    SHLegacyValue t2;
    SHLegacyValue t3;
    SHLegacyValue t4;
    SHLegacyValue t5;
    SHLegacyValue t6;
    SHLegacyValue t7;
    SHLegacyValue t8;
    SHLegacyValue t9;
    SHLegacyValue t10;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 11);
  locals.head.count =11;
  SHUnit *shUnit = shr->units[unit_index];
  locals.t0 = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_undefined();
  locals.t2 = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_undefined();
  locals.t6 = _sh_ljs_undefined();
  locals.t7 = _sh_ljs_undefined();
  locals.t8 = _sh_ljs_undefined();
  locals.t9 = _sh_ljs_undefined();
  locals.t10 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();
  SHLegacyValue np1 = _sh_ljs_undefined();
  SHLegacyValue np2 = _sh_ljs_undefined();
  SHLegacyValue np3 = _sh_ljs_undefined();
  SHLegacyValue np4 = _sh_ljs_undefined();
  SHLegacyValue np5 = _sh_ljs_undefined();
  SHLegacyValue np6 = _sh_ljs_undefined();
  SHLegacyValue np7 = _sh_ljs_undefined();
  SHLegacyValue np8 = _sh_ljs_undefined();

L0:
  ;
  locals.t2 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t1 = _sh_ljs_create_environment(shr, &locals.t2, 7);
  locals.t0 = _sh_ljs_get_env(shr, locals.t2, 1);
  locals.t3 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t4 = _sh_new_fastarray_with_proto(shr, &locals.t3, 0);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t4, 2);
  locals.t4 = _sh_new_fastarray_with_proto(shr, &locals.t3, 0);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t4, 3);
  np5 = _sh_ljs_double(0);
  _sh_ljs_store_to_env(shr, locals.t1,np5, 0);
  _sh_ljs_store_to_env(shr, locals.t1,np5, 1);
  _sh_ljs_store_to_env(shr, locals.t1,np5, 2);
  locals.t4 = _sh_ljs_load_from_env(locals.t2, 12);
  locals.t4 = _sh_new_typed_object_with_buffer(shr, shUnit, &locals.t4, 1, 21);
  np4 = _sh_ljs_double(1);
  _sh_prstore_number(shr, &locals.t4, 0, &np4);
  locals.t3 = _sh_new_fastarray_with_proto(shr, &locals.t3, 0);
  _sh_prstore_object(shr, &locals.t4, 1, &locals.t3);
  _sh_ljs_store_to_env(shr, locals.t1,locals.t4, 3);
  np1 = _sh_ljs_undefined();
  np3 = _sh_ljs_double(1000);
  np8 = _sh_ljs_double(2);
  np2 = _sh_ljs_double(0);
  goto L1;
L1:
  ;
  // PhiInst
  locals.t3 = _sh_ljs_load_from_env(locals.t2, 0);
  if (!(_sh_ljs_is_object(locals.t3))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  locals.t3 = _sh_ljs_load_from_env(locals.t2, 13);
  locals.t3 = _sh_new_typed_object_with_buffer(shr, shUnit, &locals.t3, 2, 33);
  _sh_prstore_number(shr, &locals.t3, 0, &np4);
  _sh_prstore_number(shr, &locals.t3, 1, &np5);
  _sh_prstore_number(shr, &locals.t3, 2, &np8);
  _sh_prstore_number(shr, &locals.t3, 3, &np5);
  locals.t5 = _sh_ljs_create_closure(shr, &locals.t1, _20__5_, &s_function_info_table[20], shUnit);
  _sh_prstore_object(shr, &locals.t3, 4, &locals.t5);
  locals.t5 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t5 = _sh_new_fastarray_with_proto(shr, &locals.t5, 0);
  _sh_prstore_object(shr, &locals.t3, 5, &locals.t5);
  locals.t5 = _sh_ljs_load_from_env(locals.t0, 1);
  locals.t5 = _sh_new_fastarray_with_proto(shr, &locals.t5, 0);
  _sh_prstore_object(shr, &locals.t3, 6, &locals.t5);
  locals.t5 = _sh_ljs_load_from_env(locals.t2, 2);
  if (!(_sh_ljs_is_object(locals.t5))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  _sh_fastarray_push(shr, &locals.t3, &locals.t5);
  locals.t5 = _sh_prload(shr, locals.t3, 6);
  if (!(_sh_ljs_is_object(locals.t5))) _sh_throw_empty(shr);
  np0 = _sh_fastarray_length(shr, &locals.t5);
  np6 = _sh_ljs_bool(_sh_ljs_get_double(np5) < _sh_ljs_get_double(np0));
  np7 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np6)) goto L2;
  goto L3;

L2:
  ;
  // PhiInst
  frame[4] = _sh_fastarray_load(shr, &locals.t5, _sh_ljs_get_double(np7));
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t5;
  frame[10] = _sh_ljs_native_pointer(frame);
  frame[9] = _sh_ljs_native_pointer((void*)0);
  frame[8] = _sh_ljs_native_pointer((void*)0);
  frame[7] = _sh_ljs_native_pointer((void*)0);
  frame[6] = _sh_ljs_native_uint32(0);
  np6 = ((SHNativeJSFunction *)_sh_ljs_get_pointer(frame[4]))->functionPtr(shr);
  np7 = _sh_ljs_double(_sh_ljs_get_double(np7) + _sh_ljs_get_double(np4));
  np6 = _sh_ljs_bool(_sh_ljs_get_double(np7) < _sh_ljs_get_double(np0));
  if(_sh_ljs_get_bool(np6)) goto L2;
  goto L3;

L3:
  ;
  np0 = _sh_ljs_bool(_sh_ljs_get_double(np0) > _sh_ljs_get_double(np5));
  if(_sh_ljs_get_bool(np0)) goto L4;
  goto L5;

L4:
  ;
  locals.t5 = _sh_ljs_load_from_env(locals.t0, 1);
  locals.t5 = _sh_new_fastarray_with_proto(shr, &locals.t5, 0);
  _sh_prstore_object(shr, &locals.t3, 6, &locals.t5);
  goto L5;
L5:
  ;
  locals.t5 = _sh_ljs_load_from_env(locals.t2, 1);
  if (_sh_ljs_is_undefined(locals.t5)) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  _sh_ljs_store_to_env(shr, locals.t2,locals.t3, 1);
  locals.t6 = _sh_prload(shr, locals.t3, 4);
  if (!(_sh_ljs_is_object(locals.t6))) _sh_throw_empty(shr);
  frame[4] = locals.t6;
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t3;
  frame[10] = _sh_ljs_native_pointer(frame);
  frame[9] = _sh_ljs_native_pointer((void*)0);
  frame[8] = _sh_ljs_native_pointer((void*)0);
  frame[7] = _sh_ljs_native_pointer((void*)0);
  frame[6] = _sh_ljs_native_uint32(0);
  np0 = ((SHNativeJSFunction *)_sh_ljs_get_pointer(frame[4]))->functionPtr(shr);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t5, 1);
  _sh_prstore_number(shr, &locals.t3, 1, &np0);
  _sh_prstore_number(shr, &locals.t3, 2, &np5);
  np2 = _sh_ljs_double(_sh_ljs_get_double(np2) + _sh_ljs_get_double(np4));
  np0 = _sh_ljs_bool(_sh_ljs_get_double(np2) < _sh_ljs_get_double(np3));
  if(_sh_ljs_get_bool(np0)) goto L1;
  goto L6;

L6:
  ;
  locals.t3 = _sh_ljs_load_from_env(locals.t2, 12);
  locals.t3 = _sh_new_typed_object_with_buffer(shr, shUnit, &locals.t3, 1, 21);
  _sh_prstore_number(shr, &locals.t3, 0, &np4);
  locals.t5 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t5 = _sh_new_fastarray_with_proto(shr, &locals.t5, 0);
  _sh_prstore_object(shr, &locals.t3, 1, &locals.t5);
  _sh_ljs_store_to_env(shr, locals.t1,locals.t3, 4);
  locals.t6 = _sh_ljs_create_closure(shr, &locals.t1, _21_leftFn, &s_function_info_table[21], shUnit);
  _sh_ljs_store_to_env(shr, locals.t1,locals.t6, 5);
  locals.t5 = _sh_ljs_create_closure(shr, &locals.t1, _22_rightFn, &s_function_info_table[22], shUnit);
  _sh_ljs_store_to_env(shr, locals.t1,locals.t5, 6);
  np3 = _sh_ljs_double(20);
  np2 = _sh_ljs_double(0);
  goto L7;
L7:
  ;
  // PhiInst
  // PhiInst
  // PhiInst
  locals.t7 = _sh_ljs_create_environment(shr, &locals.t2, 2);
  _sh_ljs_store_to_env(shr, locals.t7,locals.t6, 0);
  locals.t8 = _sh_ljs_load_from_env(locals.t2, 0);
  if (!(_sh_ljs_is_object(locals.t8))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  locals.t8 = _sh_ljs_load_from_env(locals.t2, 13);
  locals.t8 = _sh_new_typed_object_with_buffer(shr, shUnit, &locals.t8, 2, 33);
  _sh_prstore_number(shr, &locals.t8, 0, &np5);
  _sh_prstore_number(shr, &locals.t8, 1, &np5);
  _sh_prstore_number(shr, &locals.t8, 2, &np8);
  _sh_prstore_number(shr, &locals.t8, 3, &np5);
  locals.t9 = _sh_ljs_create_closure(shr, &locals.t7, _18__3_, &s_function_info_table[18], shUnit);
  _sh_prstore_object(shr, &locals.t8, 4, &locals.t9);
  locals.t9 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t9 = _sh_new_fastarray_with_proto(shr, &locals.t9, 0);
  _sh_prstore_object(shr, &locals.t8, 5, &locals.t9);
  locals.t9 = _sh_ljs_load_from_env(locals.t0, 1);
  locals.t9 = _sh_new_fastarray_with_proto(shr, &locals.t9, 0);
  _sh_prstore_object(shr, &locals.t8, 6, &locals.t9);
  _sh_ljs_store_to_env(shr, locals.t7,locals.t8, 1);
  locals.t9 = _sh_ljs_load_from_env(locals.t2, 2);
  if (!(_sh_ljs_is_object(locals.t9))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  _sh_fastarray_push(shr, &locals.t8, &locals.t9);
  locals.t9 = _sh_prload(shr, locals.t8, 6);
  if (!(_sh_ljs_is_object(locals.t9))) _sh_throw_empty(shr);
  np0 = _sh_fastarray_length(shr, &locals.t9);
  np6 = _sh_ljs_bool(_sh_ljs_get_double(np5) < _sh_ljs_get_double(np0));
  np7 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np6)) goto L8;
  goto L9;

L8:
  ;
  // PhiInst
  frame[4] = _sh_fastarray_load(shr, &locals.t9, _sh_ljs_get_double(np7));
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t9;
  frame[10] = _sh_ljs_native_pointer(frame);
  frame[9] = _sh_ljs_native_pointer((void*)0);
  frame[8] = _sh_ljs_native_pointer((void*)0);
  frame[7] = _sh_ljs_native_pointer((void*)0);
  frame[6] = _sh_ljs_native_uint32(0);
  np6 = ((SHNativeJSFunction *)_sh_ljs_get_pointer(frame[4]))->functionPtr(shr);
  np7 = _sh_ljs_double(_sh_ljs_get_double(np7) + _sh_ljs_get_double(np4));
  np6 = _sh_ljs_bool(_sh_ljs_get_double(np7) < _sh_ljs_get_double(np0));
  if(_sh_ljs_get_bool(np6)) goto L8;
  goto L9;

L9:
  ;
  np0 = _sh_ljs_bool(_sh_ljs_get_double(np0) > _sh_ljs_get_double(np5));
  if(_sh_ljs_get_bool(np0)) goto L10;
  goto L11;

L10:
  ;
  locals.t9 = _sh_ljs_load_from_env(locals.t0, 1);
  locals.t9 = _sh_new_fastarray_with_proto(shr, &locals.t9, 0);
  _sh_prstore_object(shr, &locals.t8, 6, &locals.t9);
  goto L11;
L11:
  ;
  locals.t9 = _sh_ljs_load_from_env(locals.t2, 1);
  if (_sh_ljs_is_undefined(locals.t9)) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  _sh_ljs_store_to_env(shr, locals.t2,locals.t8, 1);
  locals.t10 = _sh_prload(shr, locals.t8, 4);
  if (!(_sh_ljs_is_object(locals.t10))) _sh_throw_empty(shr);
  frame[4] = locals.t10;
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t8;
  frame[10] = _sh_ljs_native_pointer(frame);
  frame[9] = _sh_ljs_native_pointer((void*)0);
  frame[8] = _sh_ljs_native_pointer((void*)0);
  frame[7] = _sh_ljs_native_pointer((void*)0);
  frame[6] = _sh_ljs_native_uint32(0);
  np0 = ((SHNativeJSFunction *)_sh_ljs_get_pointer(frame[4]))->functionPtr(shr);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t9, 1);
  _sh_prstore_number(shr, &locals.t8, 1, &np0);
  _sh_prstore_number(shr, &locals.t8, 2, &np5);
  locals.t6 = _sh_ljs_create_closure(shr, &locals.t7, _19__4_, &s_function_info_table[19], shUnit);
  _sh_ljs_store_to_env(shr, locals.t1,locals.t6, 5);
  locals.t7 = _sh_ljs_create_environment(shr, &locals.t2, 2);
  _sh_ljs_store_to_env(shr, locals.t7,locals.t5, 0);
  _sh_ljs_store_to_env(shr, locals.t7,np1, 1);
  locals.t8 = _sh_ljs_load_from_env(locals.t2, 0);
  if (!(_sh_ljs_is_object(locals.t8))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  locals.t8 = _sh_ljs_load_from_env(locals.t2, 13);
  locals.t8 = _sh_new_typed_object_with_buffer(shr, shUnit, &locals.t8, 2, 33);
  _sh_prstore_number(shr, &locals.t8, 0, &np5);
  _sh_prstore_number(shr, &locals.t8, 1, &np5);
  _sh_prstore_number(shr, &locals.t8, 2, &np8);
  _sh_prstore_number(shr, &locals.t8, 3, &np5);
  locals.t9 = _sh_ljs_create_closure(shr, &locals.t7, _18__3_, &s_function_info_table[18], shUnit);
  _sh_prstore_object(shr, &locals.t8, 4, &locals.t9);
  locals.t9 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t9 = _sh_new_fastarray_with_proto(shr, &locals.t9, 0);
  _sh_prstore_object(shr, &locals.t8, 5, &locals.t9);
  locals.t9 = _sh_ljs_load_from_env(locals.t0, 1);
  locals.t9 = _sh_new_fastarray_with_proto(shr, &locals.t9, 0);
  _sh_prstore_object(shr, &locals.t8, 6, &locals.t9);
  _sh_ljs_store_to_env(shr, locals.t7,locals.t8, 1);
  locals.t9 = _sh_ljs_load_from_env(locals.t2, 2);
  if (!(_sh_ljs_is_object(locals.t9))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  _sh_fastarray_push(shr, &locals.t8, &locals.t9);
  locals.t9 = _sh_prload(shr, locals.t8, 6);
  if (!(_sh_ljs_is_object(locals.t9))) _sh_throw_empty(shr);
  np0 = _sh_fastarray_length(shr, &locals.t9);
  np6 = _sh_ljs_bool(_sh_ljs_get_double(np5) < _sh_ljs_get_double(np0));
  np7 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np6)) goto L12;
  goto L13;

L12:
  ;
  // PhiInst
  frame[4] = _sh_fastarray_load(shr, &locals.t9, _sh_ljs_get_double(np7));
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t9;
  frame[10] = _sh_ljs_native_pointer(frame);
  frame[9] = _sh_ljs_native_pointer((void*)0);
  frame[8] = _sh_ljs_native_pointer((void*)0);
  frame[7] = _sh_ljs_native_pointer((void*)0);
  frame[6] = _sh_ljs_native_uint32(0);
  np6 = ((SHNativeJSFunction *)_sh_ljs_get_pointer(frame[4]))->functionPtr(shr);
  np7 = _sh_ljs_double(_sh_ljs_get_double(np7) + _sh_ljs_get_double(np4));
  np6 = _sh_ljs_bool(_sh_ljs_get_double(np7) < _sh_ljs_get_double(np0));
  if(_sh_ljs_get_bool(np6)) goto L12;
  goto L13;

L13:
  ;
  np0 = _sh_ljs_bool(_sh_ljs_get_double(np0) > _sh_ljs_get_double(np5));
  if(_sh_ljs_get_bool(np0)) goto L14;
  goto L15;

L14:
  ;
  locals.t9 = _sh_ljs_load_from_env(locals.t0, 1);
  locals.t9 = _sh_new_fastarray_with_proto(shr, &locals.t9, 0);
  _sh_prstore_object(shr, &locals.t8, 6, &locals.t9);
  goto L15;
L15:
  ;
  locals.t9 = _sh_ljs_load_from_env(locals.t2, 1);
  if (_sh_ljs_is_undefined(locals.t9)) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  _sh_ljs_store_to_env(shr, locals.t2,locals.t8, 1);
  locals.t10 = _sh_prload(shr, locals.t8, 4);
  if (!(_sh_ljs_is_object(locals.t10))) _sh_throw_empty(shr);
  frame[4] = locals.t10;
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t8;
  frame[10] = _sh_ljs_native_pointer(frame);
  frame[9] = _sh_ljs_native_pointer((void*)0);
  frame[8] = _sh_ljs_native_pointer((void*)0);
  frame[7] = _sh_ljs_native_pointer((void*)0);
  frame[6] = _sh_ljs_native_uint32(0);
  np0 = ((SHNativeJSFunction *)_sh_ljs_get_pointer(frame[4]))->functionPtr(shr);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t9, 1);
  _sh_prstore_number(shr, &locals.t8, 1, &np0);
  _sh_prstore_number(shr, &locals.t8, 2, &np5);
  locals.t5 = _sh_ljs_create_closure(shr, &locals.t7, _19__4_, &s_function_info_table[19], shUnit);
  _sh_ljs_store_to_env(shr, locals.t1,locals.t5, 6);
  np2 = _sh_ljs_double(_sh_ljs_get_double(np2) + _sh_ljs_get_double(np4));
  np0 = _sh_ljs_bool(_sh_ljs_get_double(np2) < _sh_ljs_get_double(np3));
  if(_sh_ljs_get_bool(np0)) goto L7;
  goto L16;

L16:
  ;
  locals.t5 = _sh_ljs_load_from_env(locals.t2, 0);
  if (!(_sh_ljs_is_object(locals.t5))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  locals.t5 = _sh_ljs_load_from_env(locals.t2, 13);
  locals.t5 = _sh_new_typed_object_with_buffer(shr, shUnit, &locals.t5, 2, 33);
  _sh_prstore_number(shr, &locals.t5, 0, &np4);
  _sh_prstore_number(shr, &locals.t5, 1, &np5);
  _sh_prstore_number(shr, &locals.t5, 2, &np8);
  _sh_prstore_number(shr, &locals.t5, 3, &np5);
  locals.t6 = _sh_ljs_create_closure(shr, &locals.t1, _23__6_, &s_function_info_table[23], shUnit);
  _sh_prstore_object(shr, &locals.t5, 4, &locals.t6);
  locals.t6 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t6 = _sh_new_fastarray_with_proto(shr, &locals.t6, 0);
  _sh_prstore_object(shr, &locals.t5, 5, &locals.t6);
  locals.t6 = _sh_ljs_load_from_env(locals.t0, 1);
  locals.t6 = _sh_new_fastarray_with_proto(shr, &locals.t6, 0);
  _sh_prstore_object(shr, &locals.t5, 6, &locals.t6);
  locals.t6 = _sh_ljs_load_from_env(locals.t2, 2);
  if (!(_sh_ljs_is_object(locals.t6))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  _sh_fastarray_push(shr, &locals.t5, &locals.t6);
  locals.t6 = _sh_prload(shr, locals.t5, 6);
  if (!(_sh_ljs_is_object(locals.t6))) _sh_throw_empty(shr);
  np0 = _sh_fastarray_length(shr, &locals.t6);
  np2 = _sh_ljs_bool(_sh_ljs_get_double(np5) < _sh_ljs_get_double(np0));
  np3 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np2)) goto L17;
  goto L18;

L17:
  ;
  // PhiInst
  frame[4] = _sh_fastarray_load(shr, &locals.t6, _sh_ljs_get_double(np3));
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t6;
  frame[10] = _sh_ljs_native_pointer(frame);
  frame[9] = _sh_ljs_native_pointer((void*)0);
  frame[8] = _sh_ljs_native_pointer((void*)0);
  frame[7] = _sh_ljs_native_pointer((void*)0);
  frame[6] = _sh_ljs_native_uint32(0);
  np2 = ((SHNativeJSFunction *)_sh_ljs_get_pointer(frame[4]))->functionPtr(shr);
  np3 = _sh_ljs_double(_sh_ljs_get_double(np3) + _sh_ljs_get_double(np4));
  np2 = _sh_ljs_bool(_sh_ljs_get_double(np3) < _sh_ljs_get_double(np0));
  if(_sh_ljs_get_bool(np2)) goto L17;
  goto L18;

L18:
  ;
  np0 = _sh_ljs_bool(_sh_ljs_get_double(np0) > _sh_ljs_get_double(np5));
  if(_sh_ljs_get_bool(np0)) goto L19;
  goto L20;

L19:
  ;
  locals.t6 = _sh_ljs_load_from_env(locals.t0, 1);
  locals.t6 = _sh_new_fastarray_with_proto(shr, &locals.t6, 0);
  _sh_prstore_object(shr, &locals.t5, 6, &locals.t6);
  goto L20;
L20:
  ;
  locals.t6 = _sh_ljs_load_from_env(locals.t2, 1);
  if (_sh_ljs_is_undefined(locals.t6)) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  _sh_ljs_store_to_env(shr, locals.t2,locals.t5, 1);
  locals.t7 = _sh_prload(shr, locals.t5, 4);
  if (!(_sh_ljs_is_object(locals.t7))) _sh_throw_empty(shr);
  frame[4] = locals.t7;
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t5;
  frame[10] = _sh_ljs_native_pointer(frame);
  frame[9] = _sh_ljs_native_pointer((void*)0);
  frame[8] = _sh_ljs_native_pointer((void*)0);
  frame[7] = _sh_ljs_native_pointer((void*)0);
  frame[6] = _sh_ljs_native_uint32(0);
  np0 = ((SHNativeJSFunction *)_sh_ljs_get_pointer(frame[4]))->functionPtr(shr);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t6, 1);
  _sh_prstore_number(shr, &locals.t5, 1, &np0);
  _sh_prstore_number(shr, &locals.t5, 2, &np5);
  np7 = _sh_ljs_double(11);
  np3 = _sh_ljs_double(50);
  np6 = _sh_ljs_double(2);
  goto L21;
L21:
  ;
  // PhiInst
  frame[4] = _sh_ljs_load_from_env(locals.t2, 5);
  frame[5] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_double(0);
  frame[2] = locals.t4;
  frame[1] = np6;
  frame[10] = _sh_ljs_native_pointer(frame);
  frame[9] = _sh_ljs_native_pointer((void*)0);
  frame[8] = _sh_ljs_native_pointer((void*)0);
  frame[7] = _sh_ljs_native_pointer((void*)0);
  frame[6] = _sh_ljs_native_uint32(2);
  np0 = _6_writeSig(shr);
  np6 = _sh_ljs_double(_sh_ljs_get_double(np6) + _sh_ljs_get_double(np4));
  np0 = _sh_ljs_bool(_sh_ljs_get_double(np6) <= _sh_ljs_get_double(np7));
  np2 = _sh_ljs_double(2);
  if(_sh_ljs_get_bool(np0)) goto L21;
  goto L22;

L22:
  ;
  // PhiInst
  frame[4] = _sh_ljs_load_from_env(locals.t2, 5);
  frame[5] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_double(0);
  frame[2] = locals.t3;
  frame[1] = np2;
  frame[10] = _sh_ljs_native_pointer(frame);
  frame[9] = _sh_ljs_native_pointer((void*)0);
  frame[8] = _sh_ljs_native_pointer((void*)0);
  frame[7] = _sh_ljs_native_pointer((void*)0);
  frame[6] = _sh_ljs_native_uint32(2);
  np0 = _6_writeSig(shr);
  np2 = _sh_ljs_double(_sh_ljs_get_double(np2) + _sh_ljs_get_double(np4));
  np0 = _sh_ljs_bool(_sh_ljs_get_double(np2) <= _sh_ljs_get_double(np3));
  if(_sh_ljs_get_bool(np0)) goto L22;
  goto L23;

L23:
  ;
  locals.t3 = _sh_ljs_load_from_env(locals.t2, 2);
  if (!(_sh_ljs_is_object(locals.t3))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  np3 = _sh_fastarray_length(shr, &locals.t3);
  np0 = _sh_ljs_bool(_sh_ljs_get_double(np5) < _sh_ljs_get_double(np3));
  np2 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np0)) goto L24;
  goto L27;

L24:
  ;
  // PhiInst
  locals.t3 = _sh_ljs_load_from_env(locals.t2, 2);
  if (!(_sh_ljs_is_object(locals.t3))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  locals.t3 = _sh_fastarray_load(shr, &locals.t3, _sh_ljs_get_double(np2));
  locals.t3 = _sh_prload(shr, locals.t3, 6);
  if (!(_sh_ljs_is_object(locals.t3))) _sh_throw_empty(shr);
  np7 = _sh_fastarray_length(shr, &locals.t3);
  np0 = _sh_ljs_bool(_sh_ljs_get_double(np5) < _sh_ljs_get_double(np7));
  np6 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np0)) goto L25;
  goto L26;

L25:
  ;
  // PhiInst
  frame[4] = _sh_fastarray_load(shr, &locals.t3, _sh_ljs_get_double(np6));
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t3;
  frame[10] = _sh_ljs_native_pointer(frame);
  frame[9] = _sh_ljs_native_pointer((void*)0);
  frame[8] = _sh_ljs_native_pointer((void*)0);
  frame[7] = _sh_ljs_native_pointer((void*)0);
  frame[6] = _sh_ljs_native_uint32(0);
  np0 = ((SHNativeJSFunction *)_sh_ljs_get_pointer(frame[4]))->functionPtr(shr);
  np6 = _sh_ljs_double(_sh_ljs_get_double(np6) + _sh_ljs_get_double(np4));
  np0 = _sh_ljs_bool(_sh_ljs_get_double(np6) < _sh_ljs_get_double(np7));
  if(_sh_ljs_get_bool(np0)) goto L25;
  goto L26;

L26:
  ;
  locals.t3 = _sh_ljs_load_from_env(locals.t2, 2);
  if (!(_sh_ljs_is_object(locals.t3))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  locals.t4 = _sh_fastarray_load(shr, &locals.t3, _sh_ljs_get_double(np2));
  locals.t3 = _sh_ljs_load_from_env(locals.t0, 1);
  locals.t3 = _sh_new_fastarray_with_proto(shr, &locals.t3, 0);
  _sh_prstore_object(shr, &locals.t4, 6, &locals.t3);
  np2 = _sh_ljs_double(_sh_ljs_get_double(np2) + _sh_ljs_get_double(np4));
  np0 = _sh_ljs_bool(_sh_ljs_get_double(np2) < _sh_ljs_get_double(np3));
  if(_sh_ljs_get_bool(np0)) goto L24;
  goto L27;

L27:
  ;
  locals.t0 = _sh_ljs_get_global_object(shr);
  frame[4] = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[17] /*String*/, get_read_prop_cache(shUnit) + 2);
  frame[2] = _sh_ljs_load_from_env(locals.t1, 0);
  frame[5] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_call(shr, frame, 1);
  locals.t2 = _sh_ljs_get_string(shr, get_symbols(shUnit)[18] /*glitch=*/);
  locals.t4 = _sh_ljs_add_rjs_inline(shr, &locals.t2, &locals.t3);
  frame[4] = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[17] /*String*/, get_read_prop_cache(shUnit) + 3);
  frame[2] = _sh_ljs_load_from_env(locals.t1, 1);
  frame[5] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_call(shr, frame, 1);
  locals.t2 = _sh_ljs_get_string(shr, get_symbols(shUnit)[19] /*,fanout=*/);
  locals.t2 = _sh_string_concat(shr, 2, &locals.t4, &locals.t2);
  locals.t2 = _sh_ljs_add_rjs_inline(shr, &locals.t2, &locals.t3);
  frame[4] = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[17] /*String*/, get_read_prop_cache(shUnit) + 4);
  frame[2] = _sh_ljs_load_from_env(locals.t1, 2);
  frame[5] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  locals.t0 = _sh_ljs_get_string(shr, get_symbols(shUnit)[20] /*,cleanups=*/);
  locals.t0 = _sh_string_concat(shr, 2, &locals.t2, &locals.t0);
  locals.t0 = _sh_ljs_add_rjs_inline(shr, &locals.t0, &locals.t1);
  _sh_leave(shr, &locals.head, frame);
  return locals.t0;
}
// examples/reactive_exp/typed_reactive.js:226:3
static SHLegacyValue _8_markDynDownstream(SHRuntime *shr) {
  struct {
    SHLocals head;
    SHLegacyValue t0;
    SHLegacyValue t1;
    SHLegacyValue t2;
    SHLegacyValue t3;
    SHLegacyValue t4;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 10);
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

L0:
  ;
  locals.t1 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t0 = _sh_ljs_param(frame, 1);
  np6 = _sh_fastarray_length(shr, &locals.t0);
  np5 = _sh_ljs_double(0);
  np1 = _sh_ljs_bool(_sh_ljs_get_double(np5) < _sh_ljs_get_double(np6));
  np4 = _sh_ljs_double(1);
  np0 = _sh_ljs_undefined();
  np3 = _sh_ljs_double(2);
  np2 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np1)) goto L1;
  goto L6;

L1:
  ;
  // PhiInst
  locals.t3 = _sh_fastarray_load(shr, &locals.t0, _sh_ljs_get_double(np2));
  np1 = _sh_prload(shr, locals.t3, 2);
  np1 = _sh_ljs_bool(_sh_ljs_get_double(np1) == _sh_ljs_get_double(np5));
  if(_sh_ljs_get_bool(np1)) goto L2;
  goto L5;

L2:
  ;
  _sh_prstore_number(shr, &locals.t3, 2, &np3);
  np1 = _sh_prload(shr, locals.t3, 0);
  np1 = _sh_ljs_bool(_sh_ljs_get_double(np1) == _sh_ljs_get_double(np4));
  if(_sh_ljs_get_bool(np1)) goto L4;
  goto L3;

L3:
  ;
  frame[3] = _sh_ljs_load_from_env(locals.t1, 11);
  locals.t2 = _sh_prload(shr, locals.t3, 4);
  if (!(_sh_ljs_is_object(locals.t2))) _sh_throw_empty(shr);
  frame[1] = locals.t2;
  frame[4] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_double(0);
  frame[9] = _sh_ljs_native_pointer(frame);
  frame[8] = _sh_ljs_native_pointer((void*)0);
  frame[7] = _sh_ljs_native_pointer((void*)0);
  frame[6] = _sh_ljs_native_pointer((void*)0);
  frame[5] = _sh_ljs_native_uint32(1);
  np1 = _8_markDynDownstream(shr);
  goto L5;
L4:
  ;
  locals.t2 = _sh_ljs_load_from_env(locals.t1, 9);
  if (!(_sh_ljs_is_object(locals.t2))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  _sh_fastarray_push(shr, &locals.t3, &locals.t2);
  goto L5;
L5:
  ;
  np2 = _sh_ljs_double(_sh_ljs_get_double(np2) + _sh_ljs_get_double(np4));
  np1 = _sh_ljs_bool(_sh_ljs_get_double(np2) < _sh_ljs_get_double(np6));
  if(_sh_ljs_get_bool(np1)) goto L1;
  goto L6;

L6:
  ;
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/typed_reactive.js:241:3
static SHLegacyValue _9_createRootApi(SHRuntime *shr) {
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
  locals.t2 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t3 = _sh_ljs_get_env(shr, locals.t2, 1);
  locals.t0 = _sh_ljs_create_environment(shr, &locals.t3, 1);
  locals.t1 = _sh_ljs_load_from_env(locals.t2, 10);
  if (_sh_ljs_is_undefined(locals.t1)) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  locals.t3 = _sh_ljs_load_from_env(locals.t3, 2);
  locals.t3 = _sh_new_fastarray_with_proto(shr, &locals.t3, 0);
  _sh_ljs_store_to_env(shr, locals.t0,locals.t3, 0);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t3, 10);
  np0 = _sh_ljs_undefined();
  frame[1] = _sh_ljs_create_closure(shr, &locals.t0, _24_dispose, &s_function_info_table[24], shUnit);
  frame[3] = _sh_ljs_param(frame, 1);
  frame[4] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t0 = _sh_ljs_call(shr, frame, 1);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 10);
  _sh_leave(shr, &locals.head, frame);
  return locals.t0;
}
// examples/reactive_exp/typed_reactive.js:261:3
static SHLegacyValue _10_createSignalApi(SHRuntime *shr) {
  struct {
    SHLocals head;
    SHLegacyValue t0;
    SHLegacyValue t1;
    SHLegacyValue t2;
    SHLegacyValue t3;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 11);
  locals.head.count =4;
  SHUnit *shUnit = shr->units[unit_index];
  locals.t0 = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_undefined();
  locals.t2 = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();

L0:
  ;
  locals.t2 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t0 = _sh_ljs_create_environment(shr, &locals.t2, 1);
  locals.t1 = _sh_ljs_load_from_env(locals.t2, 6);
  if (!(_sh_ljs_is_object(locals.t1))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  locals.t1 = _sh_ljs_load_from_env(locals.t2, 14);
  locals.t1 = _sh_new_typed_object_with_buffer(shr, shUnit, &locals.t1, 1, 51);
  locals.t3 = _sh_ljs_param(frame, 1);
  _sh_prstore(shr, &locals.t1, 0, &locals.t3);
  locals.t2 = _sh_ljs_get_env(shr, locals.t2, 1);
  locals.t2 = _sh_ljs_load_from_env(locals.t2, 2);
  locals.t2 = _sh_new_fastarray_with_proto(shr, &locals.t2, 0);
  _sh_prstore_object(shr, &locals.t1, 1, &locals.t2);
  _sh_ljs_store_to_env(shr, locals.t0,locals.t1, 0);
  locals.t1 = _sh_ljs_get_global_object(shr);
  locals.t3 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t1, get_symbols(shUnit)[14] /*globalThis*/, get_read_prop_cache(shUnit) + 5);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[21] /*Array*/, get_read_prop_cache(shUnit) + 6);
  np0 = _sh_ljs_undefined();
  frame[1] = _sh_ljs_create_closure(shr, &locals.t0, _26_set, &s_function_info_table[26], shUnit);
  frame[2] = _sh_ljs_create_closure(shr, &locals.t0, _25_get, &s_function_info_table[25], shUnit);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t3;
  locals.t0 = _sh_ljs_call(shr, frame, 2);
  _sh_leave(shr, &locals.head, frame);
  return locals.t0;
}
// examples/reactive_exp/typed_reactive.js:285:3
static SHLegacyValue _11_createMemoApi(SHRuntime *shr) {
  struct {
    SHLocals head;
    SHLegacyValue t0;
    SHLegacyValue t1;
    SHLegacyValue t2;
    SHLegacyValue t3;
    SHLegacyValue t4;
    SHLegacyValue t5;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 9);
  locals.head.count =6;
  SHUnit *shUnit = shr->units[unit_index];
  locals.t0 = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_undefined();
  locals.t2 = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();
  SHLegacyValue np1 = _sh_ljs_undefined();
  SHLegacyValue np2 = _sh_ljs_undefined();
  SHLegacyValue np3 = _sh_ljs_undefined();
  SHLegacyValue np4 = _sh_ljs_undefined();
  SHLegacyValue np5 = _sh_ljs_undefined();

L0:
  ;
  locals.t3 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t0 = _sh_ljs_create_environment(shr, &locals.t3, 1);
  locals.t1 = _sh_ljs_load_from_env(locals.t3, 7);
  if (!(_sh_ljs_is_object(locals.t1))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  locals.t1 = _sh_ljs_load_from_env(locals.t3, 15);
  locals.t1 = _sh_new_typed_object_with_buffer(shr, shUnit, &locals.t1, 3, 21);
  np0 = _sh_ljs_double(0);
  _sh_prstore_number(shr, &locals.t1, 0, &np0);
  np1 = _sh_ljs_undefined();
  _sh_prstore(shr, &locals.t1, 1, &np1);
  np2 = _sh_ljs_double(2);
  _sh_prstore_number(shr, &locals.t1, 2, &np2);
  locals.t2 = _sh_ljs_param(frame, 1);
  _sh_prstore(shr, &locals.t1, 3, &locals.t2);
  locals.t2 = _sh_ljs_get_env(shr, locals.t3, 1);
  locals.t4 = _sh_ljs_load_from_env(locals.t2, 2);
  locals.t4 = _sh_new_fastarray_with_proto(shr, &locals.t4, 0);
  _sh_prstore_object(shr, &locals.t1, 4, &locals.t4);
  locals.t4 = _sh_ljs_load_from_env(locals.t2, 3);
  locals.t4 = _sh_new_fastarray_with_proto(shr, &locals.t4, 0);
  _sh_prstore_object(shr, &locals.t1, 5, &locals.t4);
  _sh_ljs_store_to_env(shr, locals.t0,locals.t1, 0);
  locals.t4 = _sh_ljs_load_from_env(locals.t3, 10);
  if (_sh_ljs_is_undefined(locals.t4)) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  locals.t5 = locals.t4;
  np2 = _sh_ljs_null();
  np2 = _sh_ljs_bool(locals.t5.raw != np2.raw);
  if(_sh_ljs_get_bool(np2)) goto L1;
  goto L2;

L1:
  ;
  if (!(_sh_ljs_is_object(locals.t4))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  _sh_fastarray_push(shr, &locals.t1, &locals.t4);
  goto L2;
L2:
  ;
  locals.t4 = _sh_prload(shr, locals.t1, 5);
  if (!(_sh_ljs_is_object(locals.t4))) _sh_throw_empty(shr);
  np2 = _sh_fastarray_length(shr, &locals.t4);
  np3 = _sh_ljs_bool(_sh_ljs_get_double(np0) < _sh_ljs_get_double(np2));
  np5 = _sh_ljs_double(1);
  np4 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np3)) goto L3;
  goto L4;

L3:
  ;
  // PhiInst
  frame[2] = _sh_fastarray_load(shr, &locals.t4, _sh_ljs_get_double(np4));
  frame[3] = _sh_ljs_undefined();
  frame[1] = locals.t4;
  locals.t5 = _sh_ljs_call(shr, frame, 0);
  np4 = _sh_ljs_double(_sh_ljs_get_double(np4) + _sh_ljs_get_double(np5));
  np3 = _sh_ljs_bool(_sh_ljs_get_double(np4) < _sh_ljs_get_double(np2));
  if(_sh_ljs_get_bool(np3)) goto L3;
  goto L4;

L4:
  ;
  np2 = _sh_ljs_bool(_sh_ljs_get_double(np2) > _sh_ljs_get_double(np0));
  if(_sh_ljs_get_bool(np2)) goto L5;
  goto L6;

L5:
  ;
  locals.t2 = _sh_ljs_load_from_env(locals.t2, 3);
  locals.t2 = _sh_new_fastarray_with_proto(shr, &locals.t2, 0);
  _sh_prstore_object(shr, &locals.t1, 5, &locals.t2);
  goto L6;
L6:
  ;
  locals.t2 = _sh_ljs_load_from_env(locals.t3, 8);
  if (_sh_ljs_is_undefined(locals.t2)) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  _sh_ljs_store_to_env(shr, locals.t3,locals.t1, 8);
  frame[2] = _sh_prload(shr, locals.t1, 3);
  frame[3] = _sh_ljs_undefined();
  frame[1] = locals.t1;
  locals.t4 = _sh_ljs_call(shr, frame, 0);
  _sh_prstore(shr, &locals.t1, 1, &locals.t4);
  _sh_ljs_store_to_env(shr, locals.t3,locals.t2, 8);
  _sh_prstore_number(shr, &locals.t1, 2, &np0);
  locals.t0 = _sh_ljs_create_closure(shr, &locals.t0, _27__7_, &s_function_info_table[27], shUnit);
  _sh_leave(shr, &locals.head, frame);
  return locals.t0;
}
// examples/reactive_exp/typed_reactive.js:298:3
static SHLegacyValue _12_createRenderEffectApi(SHRuntime *shr) {
  struct {
    SHLocals head;
    SHLegacyValue t0;
    SHLegacyValue t1;
    SHLegacyValue t2;
    SHLegacyValue t3;
    SHLegacyValue t4;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 9);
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

L0:
  ;
  locals.t2 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t0 = _sh_ljs_load_from_env(locals.t2, 7);
  if (!(_sh_ljs_is_object(locals.t0))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  locals.t0 = _sh_ljs_load_from_env(locals.t2, 15);
  locals.t0 = _sh_new_typed_object_with_buffer(shr, shUnit, &locals.t0, 3, 21);
  np5 = _sh_ljs_double(1);
  _sh_prstore_number(shr, &locals.t0, 0, &np5);
  np0 = _sh_ljs_undefined();
  _sh_prstore(shr, &locals.t0, 1, &np0);
  np1 = _sh_ljs_double(2);
  _sh_prstore_number(shr, &locals.t0, 2, &np1);
  locals.t1 = _sh_ljs_param(frame, 1);
  _sh_prstore(shr, &locals.t0, 3, &locals.t1);
  locals.t1 = _sh_ljs_get_env(shr, locals.t2, 1);
  locals.t3 = _sh_ljs_load_from_env(locals.t1, 2);
  locals.t3 = _sh_new_fastarray_with_proto(shr, &locals.t3, 0);
  _sh_prstore_object(shr, &locals.t0, 4, &locals.t3);
  locals.t3 = _sh_ljs_load_from_env(locals.t1, 3);
  locals.t3 = _sh_new_fastarray_with_proto(shr, &locals.t3, 0);
  _sh_prstore_object(shr, &locals.t0, 5, &locals.t3);
  locals.t3 = _sh_ljs_load_from_env(locals.t2, 10);
  if (_sh_ljs_is_undefined(locals.t3)) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  locals.t4 = locals.t3;
  np1 = _sh_ljs_null();
  np1 = _sh_ljs_bool(locals.t4.raw != np1.raw);
  if(_sh_ljs_get_bool(np1)) goto L1;
  goto L2;

L1:
  ;
  if (!(_sh_ljs_is_object(locals.t3))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  _sh_fastarray_push(shr, &locals.t0, &locals.t3);
  goto L2;
L2:
  ;
  locals.t3 = _sh_prload(shr, locals.t0, 5);
  if (!(_sh_ljs_is_object(locals.t3))) _sh_throw_empty(shr);
  np2 = _sh_fastarray_length(shr, &locals.t3);
  np1 = _sh_ljs_double(0);
  np3 = _sh_ljs_bool(_sh_ljs_get_double(np1) < _sh_ljs_get_double(np2));
  np4 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np3)) goto L3;
  goto L4;

L3:
  ;
  // PhiInst
  frame[2] = _sh_fastarray_load(shr, &locals.t3, _sh_ljs_get_double(np4));
  frame[3] = _sh_ljs_undefined();
  frame[1] = locals.t3;
  locals.t4 = _sh_ljs_call(shr, frame, 0);
  np4 = _sh_ljs_double(_sh_ljs_get_double(np4) + _sh_ljs_get_double(np5));
  np3 = _sh_ljs_bool(_sh_ljs_get_double(np4) < _sh_ljs_get_double(np2));
  if(_sh_ljs_get_bool(np3)) goto L3;
  goto L4;

L4:
  ;
  np2 = _sh_ljs_bool(_sh_ljs_get_double(np2) > _sh_ljs_get_double(np1));
  if(_sh_ljs_get_bool(np2)) goto L5;
  goto L6;

L5:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t1, 3);
  locals.t1 = _sh_new_fastarray_with_proto(shr, &locals.t1, 0);
  _sh_prstore_object(shr, &locals.t0, 5, &locals.t1);
  goto L6;
L6:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t2, 8);
  if (_sh_ljs_is_undefined(locals.t1)) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  _sh_ljs_store_to_env(shr, locals.t2,locals.t0, 8);
  frame[2] = _sh_prload(shr, locals.t0, 3);
  frame[3] = _sh_ljs_undefined();
  frame[1] = locals.t0;
  locals.t3 = _sh_ljs_call(shr, frame, 0);
  _sh_prstore(shr, &locals.t0, 1, &locals.t3);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 8);
  _sh_prstore_number(shr, &locals.t0, 2, &np1);
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/typed_reactive.js:305:3
static SHLegacyValue _13_dynOnCleanup(SHRuntime *shr) {
  struct {
    SHLocals head;
    SHLegacyValue t0;
    SHLegacyValue t1;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 1);
  locals.head.count =2;
  SHUnit *shUnit = shr->units[unit_index];
  locals.t0 = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();

L0:
  ;
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t0 = _sh_ljs_load_from_env(locals.t0, 8);
  if (_sh_ljs_is_undefined(locals.t0)) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  locals.t1 = locals.t0;
  np0 = _sh_ljs_null();
  np0 = _sh_ljs_bool(locals.t1.raw != np0.raw);
  if(_sh_ljs_get_bool(np0)) goto L1;
  goto L2;

L1:
  ;
  locals.t1 = _sh_ljs_param(frame, 1);
  if (!(_sh_ljs_is_object(locals.t0))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  locals.t0 = _sh_prload(shr, locals.t0, 5);
  if (!(_sh_ljs_is_object(locals.t0))) _sh_throw_empty(shr);
  _sh_fastarray_push(shr, &locals.t1, &locals.t0);
  goto L2;
L2:
  ;
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/typed_reactive.js:7:16
static SHLegacyValue _14_Sig(SHRuntime *shr) {
  struct {
    SHLocals head;
    SHLegacyValue t0;
    SHLegacyValue t1;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 1);
  locals.head.count =2;
  SHUnit *shUnit = shr->units[unit_index];
  locals.t0 = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();
  if (_sh_ljs_is_undefined(frame[-6]))
    _sh_throw_type_error_ascii(shr, "Class constructor invoked without new");

L0:
  ;
  locals.t1 = frame[-8];
  np0 = _sh_ljs_param(frame, 1);
  _sh_prstore_number(shr, &locals.t1, 0, &np0);
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t0 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t0 = _sh_new_fastarray_with_proto(shr, &locals.t0, 0);
  _sh_prstore_object(shr, &locals.t1, 1, &locals.t0);
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/typed_reactive.js:21:16
static SHLegacyValue _15_Comp(SHRuntime *shr) {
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
  if (_sh_ljs_is_undefined(frame[-6]))
    _sh_throw_type_error_ascii(shr, "Class constructor invoked without new");

L0:
  ;
  locals.t1 = frame[-8];
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  np0 = _sh_ljs_param(frame, 1);
  _sh_prstore_number(shr, &locals.t1, 0, &np0);
  np0 = _sh_ljs_double(0);
  _sh_prstore_number(shr, &locals.t1, 1, &np0);
  np1 = _sh_ljs_double(2);
  _sh_prstore_number(shr, &locals.t1, 2, &np1);
  _sh_prstore_number(shr, &locals.t1, 3, &np0);
  locals.t2 = _sh_ljs_param(frame, 2);
  _sh_prstore_object(shr, &locals.t1, 4, &locals.t2);
  locals.t2 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_new_fastarray_with_proto(shr, &locals.t2, 0);
  _sh_prstore_object(shr, &locals.t1, 5, &locals.t2);
  locals.t0 = _sh_ljs_load_from_env(locals.t0, 1);
  locals.t0 = _sh_new_fastarray_with_proto(shr, &locals.t0, 0);
  _sh_prstore_object(shr, &locals.t1, 6, &locals.t0);
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/typed_reactive.js:185:16
static SHLegacyValue _16_DynSig(SHRuntime *shr) {
  struct {
    SHLocals head;
    SHLegacyValue t0;
    SHLegacyValue t1;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 1);
  locals.head.count =2;
  SHUnit *shUnit = shr->units[unit_index];
  locals.t0 = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();
  if (_sh_ljs_is_undefined(frame[-6]))
    _sh_throw_type_error_ascii(shr, "Class constructor invoked without new");

L0:
  ;
  locals.t1 = frame[-8];
  locals.t0 = _sh_ljs_param(frame, 1);
  _sh_prstore(shr, &locals.t1, 0, &locals.t0);
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t0 = _sh_ljs_load_from_env(locals.t0, 2);
  locals.t0 = _sh_new_fastarray_with_proto(shr, &locals.t0, 0);
  _sh_prstore_object(shr, &locals.t1, 1, &locals.t0);
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/typed_reactive.js:198:16
static SHLegacyValue _17_DynComp(SHRuntime *shr) {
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
  if (_sh_ljs_is_undefined(frame[-6]))
    _sh_throw_type_error_ascii(shr, "Class constructor invoked without new");

L0:
  ;
  locals.t1 = frame[-8];
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  np0 = _sh_ljs_param(frame, 1);
  _sh_prstore_number(shr, &locals.t1, 0, &np0);
  np0 = _sh_ljs_undefined();
  _sh_prstore(shr, &locals.t1, 1, &np0);
  np1 = _sh_ljs_double(2);
  _sh_prstore_number(shr, &locals.t1, 2, &np1);
  locals.t2 = _sh_ljs_param(frame, 2);
  _sh_prstore(shr, &locals.t1, 3, &locals.t2);
  locals.t2 = _sh_ljs_load_from_env(locals.t0, 2);
  locals.t2 = _sh_new_fastarray_with_proto(shr, &locals.t2, 0);
  _sh_prstore_object(shr, &locals.t1, 4, &locals.t2);
  locals.t0 = _sh_ljs_load_from_env(locals.t0, 3);
  locals.t0 = _sh_new_fastarray_with_proto(shr, &locals.t0, 0);
  _sh_prstore_object(shr, &locals.t1, 5, &locals.t0);
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/typed_reactive.js:112:33
static SHLegacyValue _18__3_(SHRuntime *shr) {
  struct {
    SHLocals head;
    SHLegacyValue t0;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 9);
  locals.head.count =1;
  SHUnit *shUnit = shr->units[unit_index];
  locals.t0 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();
  SHLegacyValue np1 = _sh_ljs_undefined();
  if (!_sh_ljs_is_undefined(frame[-6]))
    _sh_throw_type_error_ascii(shr, "Function is not a constructor");

L0:
  ;
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  frame[2] = _sh_ljs_load_from_env(locals.t0, 0);
  np0 = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  frame[8] = _sh_ljs_native_pointer(frame);
  frame[7] = _sh_ljs_native_pointer((void*)0);
  frame[6] = _sh_ljs_native_pointer((void*)0);
  frame[5] = _sh_ljs_native_pointer((void*)0);
  frame[4] = _sh_ljs_native_uint32(0);
  np1 = ((SHNativeJSFunction *)_sh_ljs_get_pointer(frame[2]))->functionPtr(shr);
  np0 = _sh_ljs_double(1);
  np0 = _sh_ljs_double(_sh_ljs_get_double(np1) + _sh_ljs_get_double(np0));
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/typed_reactive.js:115:12
static SHLegacyValue _19__4_(SHRuntime *shr) {
  struct {
    SHLocals head;
    SHLegacyValue t0;
    SHLegacyValue t1;
    SHLegacyValue t2;
    SHLegacyValue t3;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 9);
  locals.head.count =4;
  SHUnit *shUnit = shr->units[unit_index];
  locals.t0 = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_undefined();
  locals.t2 = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();
  SHLegacyValue np1 = _sh_ljs_undefined();
  SHLegacyValue np2 = _sh_ljs_undefined();
  SHLegacyValue np3 = _sh_ljs_undefined();
  SHLegacyValue np4 = _sh_ljs_undefined();
  SHLegacyValue np5 = _sh_ljs_undefined();
  if (!_sh_ljs_is_undefined(frame[-6]))
    _sh_throw_type_error_ascii(shr, "Function is not a constructor");

L0:
  ;
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t1 = _sh_ljs_get_env(shr, locals.t0, 1);
  locals.t0 = _sh_ljs_load_from_env(locals.t0, 1);
  if (!(_sh_ljs_is_object(locals.t0))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  np1 = _sh_prload(shr, locals.t0, 2);
  np0 = _sh_ljs_double(0);
  np1 = _sh_ljs_bool(_sh_ljs_get_double(np1) != _sh_ljs_get_double(np0));
  if(_sh_ljs_get_bool(np1)) goto L1;
  goto L6;

L1:
  ;
  locals.t2 = _sh_prload(shr, locals.t0, 6);
  if (!(_sh_ljs_is_object(locals.t2))) _sh_throw_empty(shr);
  np2 = _sh_fastarray_length(shr, &locals.t2);
  np3 = _sh_ljs_bool(_sh_ljs_get_double(np0) < _sh_ljs_get_double(np2));
  np1 = _sh_ljs_undefined();
  np5 = _sh_ljs_double(1);
  np4 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np3)) goto L2;
  goto L3;

L2:
  ;
  // PhiInst
  frame[2] = _sh_fastarray_load(shr, &locals.t2, _sh_ljs_get_double(np4));
  frame[3] = _sh_ljs_undefined();
  frame[1] = locals.t2;
  frame[8] = _sh_ljs_native_pointer(frame);
  frame[7] = _sh_ljs_native_pointer((void*)0);
  frame[6] = _sh_ljs_native_pointer((void*)0);
  frame[5] = _sh_ljs_native_pointer((void*)0);
  frame[4] = _sh_ljs_native_uint32(0);
  np3 = ((SHNativeJSFunction *)_sh_ljs_get_pointer(frame[2]))->functionPtr(shr);
  np4 = _sh_ljs_double(_sh_ljs_get_double(np4) + _sh_ljs_get_double(np5));
  np3 = _sh_ljs_bool(_sh_ljs_get_double(np4) < _sh_ljs_get_double(np2));
  if(_sh_ljs_get_bool(np3)) goto L2;
  goto L3;

L3:
  ;
  np2 = _sh_ljs_bool(_sh_ljs_get_double(np2) > _sh_ljs_get_double(np0));
  if(_sh_ljs_get_bool(np2)) goto L4;
  goto L5;

L4:
  ;
  locals.t2 = _sh_ljs_get_env(shr, locals.t1, 1);
  locals.t2 = _sh_ljs_load_from_env(locals.t2, 1);
  locals.t2 = _sh_new_fastarray_with_proto(shr, &locals.t2, 0);
  _sh_prstore_object(shr, &locals.t0, 6, &locals.t2);
  goto L5;
L5:
  ;
  locals.t2 = _sh_ljs_load_from_env(locals.t1, 1);
  if (_sh_ljs_is_undefined(locals.t2)) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  _sh_ljs_store_to_env(shr, locals.t1,locals.t0, 1);
  locals.t3 = _sh_prload(shr, locals.t0, 4);
  if (!(_sh_ljs_is_object(locals.t3))) _sh_throw_empty(shr);
  frame[2] = locals.t3;
  frame[3] = _sh_ljs_undefined();
  frame[1] = locals.t0;
  frame[8] = _sh_ljs_native_pointer(frame);
  frame[7] = _sh_ljs_native_pointer((void*)0);
  frame[6] = _sh_ljs_native_pointer((void*)0);
  frame[5] = _sh_ljs_native_pointer((void*)0);
  frame[4] = _sh_ljs_native_uint32(0);
  np1 = ((SHNativeJSFunction *)_sh_ljs_get_pointer(frame[2]))->functionPtr(shr);
  _sh_ljs_store_to_env(shr, locals.t1,locals.t2, 1);
  _sh_prstore_number(shr, &locals.t0, 1, &np1);
  _sh_prstore_number(shr, &locals.t0, 2, &np0);
  goto L6;
L6:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t1, 1);
  if (_sh_ljs_is_undefined(locals.t1)) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  locals.t2 = locals.t1;
  np0 = _sh_ljs_null();
  np0 = _sh_ljs_bool(locals.t2.raw != np0.raw);
  if(_sh_ljs_get_bool(np0)) goto L7;
  goto L8;

L7:
  ;
  locals.t1 = _sh_prload(shr, locals.t0, 5);
  if (!(_sh_ljs_is_object(locals.t1))) _sh_throw_empty(shr);
  _sh_fastarray_push(shr, &locals.t2, &locals.t1);
  goto L8;
L8:
  ;
  np0 = _sh_prload(shr, locals.t0, 1);
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/typed_reactive.js:128:37
static SHLegacyValue _20__5_(SHRuntime *shr) {
  struct {
    SHLocals head;
    SHLegacyValue t0;
    SHLegacyValue t1;
    SHLegacyValue t2;
    SHLegacyValue t3;
    SHLegacyValue t4;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 1);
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
  if (!_sh_ljs_is_undefined(frame[-6]))
    _sh_throw_type_error_ascii(shr, "Function is not a constructor");

L0:
  ;
  locals.t1 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  np2 = _sh_ljs_load_from_env(locals.t1, 1);
  locals.t0 = _sh_ljs_load_from_env(locals.t1, 3);
  locals.t2 = locals.t0;
  locals.t0 = _sh_ljs_get_env(shr, locals.t1, 1);
  locals.t0 = _sh_ljs_load_from_env(locals.t0, 1);
  if (_sh_ljs_is_undefined(locals.t0)) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  locals.t4 = locals.t0;
  np0 = _sh_ljs_null();
  np1 = _sh_ljs_bool(locals.t4.raw != np0.raw);
  if(_sh_ljs_get_bool(np1)) goto L1;
  goto L2;

L1:
  ;
  locals.t3 = _sh_prload(shr, locals.t2, 1);
  if (!(_sh_ljs_is_object(locals.t3))) _sh_throw_empty(shr);
  _sh_fastarray_push(shr, &locals.t4, &locals.t3);
  goto L2;
L2:
  ;
  np1 = _sh_prload(shr, locals.t2, 0);
  np1 = _sh_ljs_double(_sh_ljs_get_double(np2) + _sh_ljs_get_double(np1));
  _sh_ljs_store_to_env(shr, locals.t1,np1, 1);
  if (_sh_ljs_is_undefined(locals.t0)) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  locals.t2 = locals.t0;
  np0 = _sh_ljs_bool(locals.t2.raw != np0.raw);
  if(_sh_ljs_get_bool(np0)) goto L3;
  goto L4;

L3:
  ;
  locals.t1 = _sh_ljs_create_closure(shr, &locals.t1, _28__8_, &s_function_info_table[28], shUnit);
  if (!(_sh_ljs_is_object(locals.t0))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  locals.t0 = _sh_prload(shr, locals.t0, 6);
  if (!(_sh_ljs_is_object(locals.t0))) _sh_throw_empty(shr);
  _sh_fastarray_push(shr, &locals.t1, &locals.t0);
  goto L4;
L4:
  ;
  np0 = _sh_ljs_double(0);
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/typed_reactive.js:141:32
static SHLegacyValue _21_leftFn(SHRuntime *shr) {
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
  if (!_sh_ljs_is_undefined(frame[-6]))
    _sh_throw_type_error_ascii(shr, "Function is not a constructor");

L0:
  ;
  locals.t1 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t0 = _sh_ljs_load_from_env(locals.t1, 4);
  if (!(_sh_ljs_is_object(locals.t0))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  locals.t1 = _sh_ljs_get_env(shr, locals.t1, 1);
  locals.t1 = _sh_ljs_load_from_env(locals.t1, 1);
  if (_sh_ljs_is_undefined(locals.t1)) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  locals.t2 = locals.t1;
  np0 = _sh_ljs_null();
  np0 = _sh_ljs_bool(locals.t2.raw != np0.raw);
  if(_sh_ljs_get_bool(np0)) goto L1;
  goto L2;

L1:
  ;
  locals.t1 = _sh_prload(shr, locals.t0, 1);
  if (!(_sh_ljs_is_object(locals.t1))) _sh_throw_empty(shr);
  _sh_fastarray_push(shr, &locals.t2, &locals.t1);
  goto L2;
L2:
  ;
  np0 = _sh_prload(shr, locals.t0, 0);
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/typed_reactive.js:142:33
static SHLegacyValue _22_rightFn(SHRuntime *shr) {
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
  if (!_sh_ljs_is_undefined(frame[-6]))
    _sh_throw_type_error_ascii(shr, "Function is not a constructor");

L0:
  ;
  locals.t1 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t0 = _sh_ljs_load_from_env(locals.t1, 4);
  if (!(_sh_ljs_is_object(locals.t0))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  locals.t1 = _sh_ljs_get_env(shr, locals.t1, 1);
  locals.t1 = _sh_ljs_load_from_env(locals.t1, 1);
  if (_sh_ljs_is_undefined(locals.t1)) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  locals.t2 = locals.t1;
  np0 = _sh_ljs_null();
  np0 = _sh_ljs_bool(locals.t2.raw != np0.raw);
  if(_sh_ljs_get_bool(np0)) goto L1;
  goto L2;

L1:
  ;
  locals.t1 = _sh_prload(shr, locals.t0, 1);
  if (!(_sh_ljs_is_object(locals.t1))) _sh_throw_empty(shr);
  _sh_fastarray_push(shr, &locals.t2, &locals.t1);
  goto L2;
L2:
  ;
  np0 = _sh_prload(shr, locals.t0, 0);
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/typed_reactive.js:147:36
static SHLegacyValue _23__6_(SHRuntime *shr) {
  struct {
    SHLocals head;
    SHLegacyValue t0;
    SHLegacyValue t1;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 9);
  locals.head.count =2;
  SHUnit *shUnit = shr->units[unit_index];
  locals.t0 = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();
  SHLegacyValue np1 = _sh_ljs_undefined();
  if (!_sh_ljs_is_undefined(frame[-6]))
    _sh_throw_type_error_ascii(shr, "Function is not a constructor");

L0:
  ;
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t1 = _sh_ljs_load_from_env(locals.t0, 5);
  if (!(_sh_ljs_is_object(locals.t1))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  frame[2] = locals.t1;
  np0 = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  frame[8] = _sh_ljs_native_pointer(frame);
  frame[7] = _sh_ljs_native_pointer((void*)0);
  frame[6] = _sh_ljs_native_pointer((void*)0);
  frame[5] = _sh_ljs_native_pointer((void*)0);
  frame[4] = _sh_ljs_native_uint32(0);
  np1 = ((SHNativeJSFunction *)_sh_ljs_get_pointer(frame[2]))->functionPtr(shr);
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 6);
  if (!(_sh_ljs_is_object(locals.t1))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  frame[2] = locals.t1;
  frame[3] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  frame[8] = _sh_ljs_native_pointer(frame);
  frame[7] = _sh_ljs_native_pointer((void*)0);
  frame[6] = _sh_ljs_native_pointer((void*)0);
  frame[5] = _sh_ljs_native_pointer((void*)0);
  frame[4] = _sh_ljs_native_uint32(0);
  np0 = ((SHNativeJSFunction *)_sh_ljs_get_pointer(frame[2]))->functionPtr(shr);
  np0 = _sh_ljs_bool(_sh_ljs_get_double(np1) != _sh_ljs_get_double(np0));
  if(_sh_ljs_get_bool(np0)) goto L1;
  goto L2;

L1:
  ;
  np1 = _sh_ljs_load_from_env(locals.t0, 0);
  np0 = _sh_ljs_double(1);
  np0 = _sh_ljs_double(_sh_ljs_get_double(np1) + _sh_ljs_get_double(np0));
  _sh_ljs_store_to_env(shr, locals.t0,np0, 0);
  goto L2;
L2:
  ;
  np0 = _sh_ljs_double(0);
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/typed_reactive.js:245:21
static SHLegacyValue _24_dispose(SHRuntime *shr) {
  struct {
    SHLocals head;
    SHLegacyValue t0;
    SHLegacyValue t1;
    SHLegacyValue t2;
    SHLegacyValue t3;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 9);
  locals.head.count =4;
  SHUnit *shUnit = shr->units[unit_index];
  locals.t0 = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_undefined();
  locals.t2 = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_undefined();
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
  locals.t1 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t0 = _sh_ljs_load_from_env(locals.t1, 0);
  if (!(_sh_ljs_is_object(locals.t0))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  np5 = _sh_fastarray_length(shr, &locals.t0);
  np4 = _sh_ljs_double(0);
  np1 = _sh_ljs_bool(_sh_ljs_get_double(np4) < _sh_ljs_get_double(np5));
  locals.t0 = _sh_ljs_get_env(shr, locals.t1, 1);
  np3 = _sh_ljs_double(1);
  np0 = _sh_ljs_undefined();
  np2 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np1)) goto L1;
  goto L4;

L1:
  ;
  // PhiInst
  locals.t2 = _sh_ljs_load_from_env(locals.t1, 0);
  if (!(_sh_ljs_is_object(locals.t2))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  locals.t2 = _sh_fastarray_load(shr, &locals.t2, _sh_ljs_get_double(np2));
  locals.t2 = _sh_prload(shr, locals.t2, 5);
  if (!(_sh_ljs_is_object(locals.t2))) _sh_throw_empty(shr);
  np7 = _sh_fastarray_length(shr, &locals.t2);
  np1 = _sh_ljs_bool(_sh_ljs_get_double(np4) < _sh_ljs_get_double(np7));
  np6 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np1)) goto L2;
  goto L3;

L2:
  ;
  // PhiInst
  frame[2] = _sh_fastarray_load(shr, &locals.t2, _sh_ljs_get_double(np6));
  frame[3] = _sh_ljs_undefined();
  frame[1] = locals.t2;
  locals.t3 = _sh_ljs_call(shr, frame, 0);
  np6 = _sh_ljs_double(_sh_ljs_get_double(np6) + _sh_ljs_get_double(np3));
  np1 = _sh_ljs_bool(_sh_ljs_get_double(np6) < _sh_ljs_get_double(np7));
  if(_sh_ljs_get_bool(np1)) goto L2;
  goto L3;

L3:
  ;
  locals.t2 = _sh_ljs_load_from_env(locals.t1, 0);
  if (!(_sh_ljs_is_object(locals.t2))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  locals.t3 = _sh_fastarray_load(shr, &locals.t2, _sh_ljs_get_double(np2));
  locals.t2 = _sh_ljs_load_from_env(locals.t0, 3);
  locals.t2 = _sh_new_fastarray_with_proto(shr, &locals.t2, 0);
  _sh_prstore_object(shr, &locals.t3, 5, &locals.t2);
  np2 = _sh_ljs_double(_sh_ljs_get_double(np2) + _sh_ljs_get_double(np3));
  np1 = _sh_ljs_bool(_sh_ljs_get_double(np2) < _sh_ljs_get_double(np5));
  if(_sh_ljs_get_bool(np1)) goto L1;
  goto L4;

L4:
  ;
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/typed_reactive.js:263:17
static SHLegacyValue _25_get(SHRuntime *shr) {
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
  if (!_sh_ljs_is_undefined(frame[-6]))
    _sh_throw_type_error_ascii(shr, "Function is not a constructor");

L0:
  ;
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t1 = _sh_ljs_get_env(shr, locals.t0, 1);
  locals.t1 = _sh_ljs_load_from_env(locals.t1, 8);
  if (_sh_ljs_is_undefined(locals.t1)) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  locals.t2 = locals.t1;
  np0 = _sh_ljs_null();
  np0 = _sh_ljs_bool(locals.t2.raw != np0.raw);
  if(_sh_ljs_get_bool(np0)) goto L1;
  goto L2;

L1:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  if (!(_sh_ljs_is_object(locals.t1))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  locals.t1 = _sh_prload(shr, locals.t1, 1);
  if (!(_sh_ljs_is_object(locals.t1))) _sh_throw_empty(shr);
  _sh_fastarray_push(shr, &locals.t2, &locals.t1);
  goto L2;
L2:
  ;
  locals.t0 = _sh_ljs_load_from_env(locals.t0, 0);
  if (!(_sh_ljs_is_object(locals.t0))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  locals.t0 = _sh_prload(shr, locals.t0, 0);
  _sh_leave(shr, &locals.head, frame);
  return locals.t0;
}
// examples/reactive_exp/typed_reactive.js:268:17
static SHLegacyValue _26_set(SHRuntime *shr) {
  struct {
    SHLocals head;
    SHLegacyValue t0;
    SHLegacyValue t1;
    SHLegacyValue t2;
    SHLegacyValue t3;
    SHLegacyValue t4;
    SHLegacyValue t5;
    SHLegacyValue t6;
    SHLegacyValue t7;
    SHLegacyValue t8;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 10);
  locals.head.count =9;
  SHUnit *shUnit = shr->units[unit_index];
  locals.t0 = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_undefined();
  locals.t2 = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_undefined();
  locals.t6 = _sh_ljs_undefined();
  locals.t7 = _sh_ljs_undefined();
  locals.t8 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();
  SHLegacyValue np1 = _sh_ljs_undefined();
  SHLegacyValue np2 = _sh_ljs_undefined();
  SHLegacyValue np3 = _sh_ljs_undefined();
  SHLegacyValue np4 = _sh_ljs_undefined();
  SHLegacyValue np5 = _sh_ljs_undefined();
  SHLegacyValue np6 = _sh_ljs_undefined();
  SHLegacyValue np7 = _sh_ljs_undefined();
  SHLegacyValue np8 = _sh_ljs_undefined();
  if (!_sh_ljs_is_undefined(frame[-6]))
    _sh_throw_type_error_ascii(shr, "Function is not a constructor");

L0:
  ;
  locals.t1 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t0 = _sh_ljs_param(frame, 1);
  locals.t2 = _sh_ljs_load_from_env(locals.t1, 0);
  if (!(_sh_ljs_is_object(locals.t2))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  locals.t3 = locals.t2;
  locals.t3 = _sh_prload(shr, locals.t3, 0);
  np0 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t3, locals.t0));
  if(_sh_ljs_get_bool(np0)) goto L21;
  goto L1;

L1:
  ;
  if (!(_sh_ljs_is_object(locals.t2))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  locals.t3 = locals.t2;
  _sh_prstore(shr, &locals.t3, 0, &locals.t0);
  locals.t3 = _sh_ljs_get_env(shr, locals.t1, 1);
  if (!(_sh_ljs_is_object(locals.t2))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  locals.t2 = _sh_prload(shr, locals.t2, 1);
  if (!(_sh_ljs_is_object(locals.t2))) _sh_throw_empty(shr);
  np6 = _sh_fastarray_length(shr, &locals.t2);
  np5 = _sh_ljs_double(0);
  np0 = _sh_ljs_bool(_sh_ljs_get_double(np5) < _sh_ljs_get_double(np6));
  np4 = _sh_ljs_double(1);
  np3 = _sh_ljs_undefined();
  np2 = _sh_ljs_double(2);
  np1 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np0)) goto L2;
  goto L12;

L2:
  ;
  // PhiInst
  locals.t5 = _sh_fastarray_load(shr, &locals.t2, _sh_ljs_get_double(np1));
  np0 = _sh_prload(shr, locals.t5, 2);
  np0 = _sh_ljs_bool(_sh_ljs_get_double(np0) == _sh_ljs_get_double(np5));
  if(_sh_ljs_get_bool(np0)) goto L3;
  goto L11;

L3:
  ;
  _sh_prstore_number(shr, &locals.t5, 2, &np2);
  np0 = _sh_prload(shr, locals.t5, 0);
  np0 = _sh_ljs_bool(_sh_ljs_get_double(np0) == _sh_ljs_get_double(np4));
  if(_sh_ljs_get_bool(np0)) goto L10;
  goto L4;

L4:
  ;
  locals.t4 = _sh_prload(shr, locals.t5, 4);
  if (!(_sh_ljs_is_object(locals.t4))) _sh_throw_empty(shr);
  np8 = _sh_fastarray_length(shr, &locals.t4);
  np0 = _sh_ljs_bool(_sh_ljs_get_double(np5) < _sh_ljs_get_double(np8));
  np7 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np0)) goto L5;
  goto L11;

L5:
  ;
  // PhiInst
  locals.t7 = _sh_fastarray_load(shr, &locals.t4, _sh_ljs_get_double(np7));
  np0 = _sh_prload(shr, locals.t7, 2);
  np0 = _sh_ljs_bool(_sh_ljs_get_double(np0) == _sh_ljs_get_double(np5));
  if(_sh_ljs_get_bool(np0)) goto L6;
  goto L9;

L6:
  ;
  _sh_prstore_number(shr, &locals.t7, 2, &np2);
  np0 = _sh_prload(shr, locals.t7, 0);
  np0 = _sh_ljs_bool(_sh_ljs_get_double(np0) == _sh_ljs_get_double(np4));
  if(_sh_ljs_get_bool(np0)) goto L8;
  goto L7;

L7:
  ;
  frame[3] = _sh_ljs_load_from_env(locals.t3, 11);
  locals.t6 = _sh_prload(shr, locals.t7, 4);
  if (!(_sh_ljs_is_object(locals.t6))) _sh_throw_empty(shr);
  frame[1] = locals.t6;
  frame[4] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_double(0);
  frame[9] = _sh_ljs_native_pointer(frame);
  frame[8] = _sh_ljs_native_pointer((void*)0);
  frame[7] = _sh_ljs_native_pointer((void*)0);
  frame[6] = _sh_ljs_native_pointer((void*)0);
  frame[5] = _sh_ljs_native_uint32(1);
  np0 = _8_markDynDownstream(shr);
  goto L9;
L8:
  ;
  locals.t6 = _sh_ljs_load_from_env(locals.t3, 9);
  if (!(_sh_ljs_is_object(locals.t6))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  _sh_fastarray_push(shr, &locals.t7, &locals.t6);
  goto L9;
L9:
  ;
  np7 = _sh_ljs_double(_sh_ljs_get_double(np7) + _sh_ljs_get_double(np4));
  np0 = _sh_ljs_bool(_sh_ljs_get_double(np7) < _sh_ljs_get_double(np8));
  if(_sh_ljs_get_bool(np0)) goto L5;
  goto L11;

L10:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t3, 9);
  if (!(_sh_ljs_is_object(locals.t4))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  _sh_fastarray_push(shr, &locals.t5, &locals.t4);
  goto L11;
L11:
  ;
  np1 = _sh_ljs_double(_sh_ljs_get_double(np1) + _sh_ljs_get_double(np4));
  np0 = _sh_ljs_bool(_sh_ljs_get_double(np1) < _sh_ljs_get_double(np6));
  if(_sh_ljs_get_bool(np0)) goto L2;
  goto L12;

L12:
  ;
  locals.t2 = _sh_ljs_load_from_env(locals.t3, 9);
  if (!(_sh_ljs_is_object(locals.t2))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  locals.t1 = _sh_ljs_get_env(shr, locals.t1, 2);
  locals.t1 = _sh_ljs_load_from_env(locals.t1, 2);
  locals.t1 = _sh_new_fastarray_with_proto(shr, &locals.t1, 0);
  _sh_ljs_store_to_env(shr, locals.t3,locals.t1, 9);
  np2 = _sh_fastarray_length(shr, &locals.t2);
  np0 = _sh_ljs_bool(_sh_ljs_get_double(np5) < _sh_ljs_get_double(np2));
  locals.t1 = _sh_ljs_get_env(shr, locals.t3, 1);
  np1 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np0)) goto L13;
  goto L20;

L13:
  ;
  // PhiInst
  locals.t4 = _sh_fastarray_load(shr, &locals.t2, _sh_ljs_get_double(np1));
  np0 = _sh_prload(shr, locals.t4, 2);
  np0 = _sh_ljs_bool(_sh_ljs_get_double(np0) != _sh_ljs_get_double(np5));
  if(_sh_ljs_get_bool(np0)) goto L14;
  goto L19;

L14:
  ;
  locals.t5 = _sh_prload(shr, locals.t4, 5);
  if (!(_sh_ljs_is_object(locals.t5))) _sh_throw_empty(shr);
  np0 = _sh_fastarray_length(shr, &locals.t5);
  np6 = _sh_ljs_bool(_sh_ljs_get_double(np5) < _sh_ljs_get_double(np0));
  np7 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np6)) goto L15;
  goto L16;

L15:
  ;
  // PhiInst
  frame[3] = _sh_fastarray_load(shr, &locals.t5, _sh_ljs_get_double(np7));
  frame[4] = _sh_ljs_undefined();
  frame[2] = locals.t5;
  locals.t6 = _sh_ljs_call(shr, frame, 0);
  np7 = _sh_ljs_double(_sh_ljs_get_double(np7) + _sh_ljs_get_double(np4));
  np6 = _sh_ljs_bool(_sh_ljs_get_double(np7) < _sh_ljs_get_double(np0));
  if(_sh_ljs_get_bool(np6)) goto L15;
  goto L16;

L16:
  ;
  np0 = _sh_ljs_bool(_sh_ljs_get_double(np0) > _sh_ljs_get_double(np5));
  if(_sh_ljs_get_bool(np0)) goto L17;
  goto L18;

L17:
  ;
  locals.t5 = _sh_ljs_load_from_env(locals.t1, 3);
  locals.t5 = _sh_new_fastarray_with_proto(shr, &locals.t5, 0);
  _sh_prstore_object(shr, &locals.t4, 5, &locals.t5);
  goto L18;
L18:
  ;
  locals.t5 = _sh_ljs_load_from_env(locals.t3, 8);
  if (_sh_ljs_is_undefined(locals.t5)) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  _sh_ljs_store_to_env(shr, locals.t3,locals.t4, 8);
  frame[3] = _sh_prload(shr, locals.t4, 3);
  frame[4] = _sh_ljs_undefined();
  frame[2] = locals.t4;
  locals.t6 = _sh_ljs_call(shr, frame, 0);
  _sh_prstore(shr, &locals.t4, 1, &locals.t6);
  _sh_ljs_store_to_env(shr, locals.t3,locals.t5, 8);
  _sh_prstore_number(shr, &locals.t4, 2, &np5);
  goto L19;
L19:
  ;
  np1 = _sh_ljs_double(_sh_ljs_get_double(np1) + _sh_ljs_get_double(np4));
  np0 = _sh_ljs_bool(_sh_ljs_get_double(np1) < _sh_ljs_get_double(np2));
  if(_sh_ljs_get_bool(np0)) goto L13;
  goto L20;

L20:
  ;
  _sh_leave(shr, &locals.head, frame);
  return locals.t0;

L21:
  ;
  _sh_leave(shr, &locals.head, frame);
  return locals.t0;
}
// examples/reactive_exp/typed_reactive.js:290:12
static SHLegacyValue _27__7_(SHRuntime *shr) {
  struct {
    SHLocals head;
    SHLegacyValue t0;
    SHLegacyValue t1;
    SHLegacyValue t2;
    SHLegacyValue t3;
    SHLegacyValue t4;
    SHLegacyValue t5;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 9);
  locals.head.count =6;
  SHUnit *shUnit = shr->units[unit_index];
  locals.t0 = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_undefined();
  locals.t2 = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();
  SHLegacyValue np1 = _sh_ljs_undefined();
  SHLegacyValue np2 = _sh_ljs_undefined();
  SHLegacyValue np3 = _sh_ljs_undefined();
  SHLegacyValue np4 = _sh_ljs_undefined();
  SHLegacyValue np5 = _sh_ljs_undefined();
  if (!_sh_ljs_is_undefined(frame[-6]))
    _sh_throw_type_error_ascii(shr, "Function is not a constructor");

L0:
  ;
  locals.t1 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t0 = _sh_ljs_load_from_env(locals.t1, 0);
  if (!(_sh_ljs_is_object(locals.t0))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  locals.t2 = locals.t0;
  np1 = _sh_prload(shr, locals.t2, 2);
  np0 = _sh_ljs_double(0);
  np1 = _sh_ljs_bool(_sh_ljs_get_double(np1) != _sh_ljs_get_double(np0));
  if(_sh_ljs_get_bool(np1)) goto L1;
  goto L6;

L1:
  ;
  if (!(_sh_ljs_is_object(locals.t0))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  locals.t2 = locals.t0;
  locals.t3 = _sh_prload(shr, locals.t2, 5);
  if (!(_sh_ljs_is_object(locals.t3))) _sh_throw_empty(shr);
  np2 = _sh_fastarray_length(shr, &locals.t3);
  np3 = _sh_ljs_bool(_sh_ljs_get_double(np0) < _sh_ljs_get_double(np2));
  np1 = _sh_ljs_undefined();
  np5 = _sh_ljs_double(1);
  np4 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np3)) goto L2;
  goto L3;

L2:
  ;
  // PhiInst
  frame[2] = _sh_fastarray_load(shr, &locals.t3, _sh_ljs_get_double(np4));
  frame[3] = _sh_ljs_undefined();
  frame[1] = locals.t3;
  locals.t4 = _sh_ljs_call(shr, frame, 0);
  np4 = _sh_ljs_double(_sh_ljs_get_double(np4) + _sh_ljs_get_double(np5));
  np3 = _sh_ljs_bool(_sh_ljs_get_double(np4) < _sh_ljs_get_double(np2));
  if(_sh_ljs_get_bool(np3)) goto L2;
  goto L3;

L3:
  ;
  locals.t4 = _sh_ljs_get_env(shr, locals.t1, 1);
  np2 = _sh_ljs_bool(_sh_ljs_get_double(np2) > _sh_ljs_get_double(np0));
  if(_sh_ljs_get_bool(np2)) goto L4;
  goto L5;

L4:
  ;
  locals.t3 = _sh_ljs_get_env(shr, locals.t4, 1);
  locals.t3 = _sh_ljs_load_from_env(locals.t3, 3);
  locals.t3 = _sh_new_fastarray_with_proto(shr, &locals.t3, 0);
  _sh_prstore_object(shr, &locals.t2, 5, &locals.t3);
  goto L5;
L5:
  ;
  locals.t3 = _sh_ljs_load_from_env(locals.t4, 8);
  if (_sh_ljs_is_undefined(locals.t3)) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  _sh_ljs_store_to_env(shr, locals.t4,locals.t2, 8);
  frame[2] = _sh_prload(shr, locals.t2, 3);
  frame[3] = _sh_ljs_undefined();
  frame[1] = locals.t2;
  locals.t5 = _sh_ljs_call(shr, frame, 0);
  _sh_prstore(shr, &locals.t2, 1, &locals.t5);
  _sh_ljs_store_to_env(shr, locals.t4,locals.t3, 8);
  _sh_prstore_number(shr, &locals.t2, 2, &np0);
  goto L6;
L6:
  ;
  locals.t1 = _sh_ljs_get_env(shr, locals.t1, 1);
  locals.t1 = _sh_ljs_load_from_env(locals.t1, 8);
  if (_sh_ljs_is_undefined(locals.t1)) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  locals.t2 = locals.t1;
  np0 = _sh_ljs_null();
  np0 = _sh_ljs_bool(locals.t2.raw != np0.raw);
  if(_sh_ljs_get_bool(np0)) goto L7;
  goto L8;

L7:
  ;
  if (!(_sh_ljs_is_object(locals.t0))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  locals.t1 = locals.t0;
  locals.t1 = _sh_prload(shr, locals.t1, 4);
  if (!(_sh_ljs_is_object(locals.t1))) _sh_throw_empty(shr);
  _sh_fastarray_push(shr, &locals.t2, &locals.t1);
  goto L8;
L8:
  ;
  if (!(_sh_ljs_is_object(locals.t0))) _sh_throw_type_error_ascii(shr, "Checked cast failed");
  locals.t0 = _sh_prload(shr, locals.t0, 1);
  _sh_leave(shr, &locals.head, frame);
  return locals.t0;
}
// examples/reactive_exp/typed_reactive.js:130:19
static SHLegacyValue _28__8_(SHRuntime *shr) {
  struct {
    SHLocals head;
    SHLegacyValue t0;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 1);
  locals.head.count =1;
  SHUnit *shUnit = shr->units[unit_index];
  locals.t0 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();
  SHLegacyValue np1 = _sh_ljs_undefined();
  if (!_sh_ljs_is_undefined(frame[-6]))
    _sh_throw_type_error_ascii(shr, "Function is not a constructor");

L0:
  ;
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  np1 = _sh_ljs_load_from_env(locals.t0, 2);
  np0 = _sh_ljs_double(1);
  np0 = _sh_ljs_double(_sh_ljs_get_double(np1) + _sh_ljs_get_double(np0));
  _sh_ljs_store_to_env(shr, locals.t0,np0, 2);
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
static unsigned char s_literal_val_buffer[52] = {117,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,113,0,0,0,0,97,113,0,0,0,0,99,116,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,99,98,};
static unsigned char s_obj_key_buffer[44] = {85,0,0,1,0,2,0,3,0,4,0,82,5,0,6,0,87,7,0,5,0,8,0,9,0,10,0,6,0,11,0,86,7,0,5,0,8,0,10,0,6,0,11,0,};
static const SHShapeTableEntry s_obj_shape_table[] = {
  { .key_buffer_offset = 0, .num_props = 5 },
  { .key_buffer_offset = 11, .num_props = 2 },
  { .key_buffer_offset = 16, .num_props = 7 },
  { .key_buffer_offset = 31, .num_props = 6 },
};

static const SHSrcLoc s_source_locations[] = {
  { .filename_idx = 12, .line = 0, .column = 0 },
};

static SHNativeFuncInfo s_function_info_table[] = {
  { .name_index = 22, .arg_count = 0, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 21, .arg_count = 0, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 21, .arg_count = 0, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 21, .arg_count = 0, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 21, .arg_count = 0, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 23, .arg_count = 1, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 24, .arg_count = 2, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 25, .arg_count = 0, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 26, .arg_count = 1, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 27, .arg_count = 1, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 28, .arg_count = 1, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 29, .arg_count = 1, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 30, .arg_count = 1, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 31, .arg_count = 1, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 32, .arg_count = 1, .prohibit_invoke = 0, .kind = 0 },
  { .name_index = 33, .arg_count = 2, .prohibit_invoke = 0, .kind = 0 },
  { .name_index = 34, .arg_count = 1, .prohibit_invoke = 0, .kind = 0 },
  { .name_index = 35, .arg_count = 2, .prohibit_invoke = 0, .kind = 0 },
  { .name_index = 12, .arg_count = 0, .prohibit_invoke = 1, .kind = 0 },
  { .name_index = 12, .arg_count = 0, .prohibit_invoke = 1, .kind = 0 },
  { .name_index = 12, .arg_count = 0, .prohibit_invoke = 1, .kind = 0 },
  { .name_index = 36, .arg_count = 0, .prohibit_invoke = 1, .kind = 0 },
  { .name_index = 37, .arg_count = 0, .prohibit_invoke = 1, .kind = 0 },
  { .name_index = 12, .arg_count = 0, .prohibit_invoke = 1, .kind = 0 },
  { .name_index = 38, .arg_count = 0, .prohibit_invoke = 1, .kind = 0 },
  { .name_index = 39, .arg_count = 0, .prohibit_invoke = 1, .kind = 0 },
  { .name_index = 40, .arg_count = 1, .prohibit_invoke = 1, .kind = 0 },
  { .name_index = 12, .arg_count = 0, .prohibit_invoke = 1, .kind = 0 },
  { .name_index = 12, .arg_count = 0, .prohibit_invoke = 1, .kind = 0 },
};
static const char s_ascii_pool[] = {
  'c', 'r', 'e', 'a', 't', 'e', 'R', 'o', 'o', 't', '\0',
  'c', 'r', 'e', 'a', 't', 'e', 'S', 'i', 'g', 'n', 'a', 'l', '\0',
  'c', 'r', 'e', 'a', 't', 'e', 'M', 'e', 'm', 'o', '\0',
  'c', 'r', 'e', 'a', 't', 'e', 'R', 'e', 'n', 'd', 'e', 'r', 'E', 'f', 'f', 'e', 'c', 't', '\0',
  'o', 'n', 'C', 'l', 'e', 'a', 'n', 'u', 'p', '\0',
  'v', 'a', 'l', '\0',
  's', 'u', 'b', 's', '\0',
  'k', 'i', 'n', 'd', '\0',
  'd', 'i', 'r', 't', 'y', '\0',
  'l', 'e', 'v', 'e', 'l', '\0',
  'f', 'n', '\0',
  'c', 'l', 'e', 'a', 'n', 'u', 'p', 's', '\0',
  '\0',
  'p', 'r', 'o', 't', 'o', 't', 'y', 'p', 'e', '\0',
  'g', 'l', 'o', 'b', 'a', 'l', 'T', 'h', 'i', 's', '\0',
  '_', '_', 't', 'y', 'p', 'e', 'd', 'R', 'e', 'a', 'c', 't', 'i', 'v', 'e', 'B', 'e', 'n', 'c', 'h', '\0',
  '_', '_', 't', 'y', 'p', 'e', 'd', 'R', '\0',
  'S', 't', 'r', 'i', 'n', 'g', '\0',
  'g', 'l', 'i', 't', 'c', 'h', '=', '\0',
  ',', 'f', 'a', 'n', 'o', 'u', 't', '=', '\0',
  ',', 'c', 'l', 'e', 'a', 'n', 'u', 'p', 's', '=', '\0',
  'A', 'r', 'r', 'a', 'y', '\0',
  'g', 'l', 'o', 'b', 'a', 'l', '\0',
  'm', 'a', 'r', 'k', 'D', 'o', 'w', 'n', 's', 't', 'r', 'e', 'a', 'm', '\0',
  'w', 'r', 'i', 't', 'e', 'S', 'i', 'g', '\0',
  'r', 'u', 'n', 'T', 'y', 'p', 'e', 'd', 'R', 'e', 'a', 'c', 't', 'i', 'v', 'e', 'B', 'e', 'n', 'c', 'h', '\0',
  'm', 'a', 'r', 'k', 'D', 'y', 'n', 'D', 'o', 'w', 'n', 's', 't', 'r', 'e', 'a', 'm', '\0',
  'c', 'r', 'e', 'a', 't', 'e', 'R', 'o', 'o', 't', 'A', 'p', 'i', '\0',
  'c', 'r', 'e', 'a', 't', 'e', 'S', 'i', 'g', 'n', 'a', 'l', 'A', 'p', 'i', '\0',
  'c', 'r', 'e', 'a', 't', 'e', 'M', 'e', 'm', 'o', 'A', 'p', 'i', '\0',
  'c', 'r', 'e', 'a', 't', 'e', 'R', 'e', 'n', 'd', 'e', 'r', 'E', 'f', 'f', 'e', 'c', 't', 'A', 'p', 'i', '\0',
  'd', 'y', 'n', 'O', 'n', 'C', 'l', 'e', 'a', 'n', 'u', 'p', '\0',
  'S', 'i', 'g', '\0',
  'C', 'o', 'm', 'p', '\0',
  'D', 'y', 'n', 'S', 'i', 'g', '\0',
  'D', 'y', 'n', 'C', 'o', 'm', 'p', '\0',
  'l', 'e', 'f', 't', 'F', 'n', '\0',
  'r', 'i', 'g', 'h', 't', 'F', 'n', '\0',
  'd', 'i', 's', 'p', 'o', 's', 'e', '\0',
  'g', 'e', 't', '\0',
  's', 'e', 't', '\0',
};
static const char16_t s_u16_pool[] = {
};
static const uint32_t s_strings[] = {0,10,4001546627,11,12,3108398411,24,10,1310377829,35,18,3942609460,54,9,2711363349,64,3,2452336102,68,4,1100011057,73,4,2973449445,78,5,3380362774,84,5,2193531276,90,2,107126716,93,8,2587689674,102,0,0,103,9,2155634493,113,10,4077459857,124,20,2118349946,145,8,3442745320,154,6,3375710952,161,7,1577382998,169,8,18125166,178,10,2177870284,189,5,3111565995,195,6,615793799,202,14,1598359119,217,8,319572810,226,21,665524176,248,17,2935127915,266,13,1162675112,280,15,694745957,296,13,958609452,310,21,1065606255,332,12,581237070,345,3,4218215169,349,4,1728012396,354,6,655947477,361,7,1878706397,369,6,3988358700,376,7,3935861921,384,7,2852975540,392,3,3425294037,396,3,3139454919,};
#define CREATE_THIS_UNIT sh_export_typed_reactive
static const unsigned char s_binary_data[1] = {0};
struct UnitData {
  SHUnit unit;
  SHSymbolID symbol_data[41];
  SHWritePropertyCacheEntry write_prop_cache_data[10];
  SHReadPropertyCacheEntry read_prop_cache_data[7];
  SHPrivateNameCacheEntry private_name_cache_data[0];
  SHCompressedPointer object_literal_class_cache[4];
};
SHUnit *CREATE_THIS_UNIT(void) {
  struct UnitData *unit_data = calloc(sizeof(struct UnitData), 1);
  *unit_data = (struct UnitData){.unit = {.index = &unit_index,.num_symbols =41, .num_write_prop_cache_entries = 10, .num_read_prop_cache_entries = 7, .ascii_pool = s_ascii_pool, .u16_pool = s_u16_pool,.strings = s_strings, .symbols = unit_data->symbol_data,.write_prop_cache = unit_data->write_prop_cache_data,.read_prop_cache = unit_data->read_prop_cache_data, .private_name_cache = unit_data->private_name_cache_data, .obj_key_buffer = s_obj_key_buffer, .obj_key_buffer_size = 44, .literal_val_buffer = s_literal_val_buffer, .literal_val_buffer_size = 52, .obj_shape_table = s_obj_shape_table, .obj_shape_table_count = 4, .object_literal_class_cache = unit_data->object_literal_class_cache, .source_locations = s_source_locations, .source_locations_size = 1, .unit_main = _0_global, .unit_main_info = &s_function_info_table[0], .unit_name = "sh_compiled", .binary_data = s_binary_data, .binary_data_size = 0 }};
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
MBT_HERMES_EXPORT_SH_UNIT(typed_reactive)
