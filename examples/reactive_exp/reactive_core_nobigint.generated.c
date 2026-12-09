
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
static SHLegacyValue _1__M0TPB13StringBuilder(SHRuntime *shr);
static SHLegacyValue _2__M0TPC16string10StringView(SHRuntime *shr);
static SHLegacyValue _3__M0TPB4IterGiE(SHRuntime *shr);
static SHLegacyValue _4__M0TPB8MutLocalGiE(SHRuntime *shr);
static SHLegacyValue _5__M0TPB9ArrayViewGiE(SHRuntime *shr);
static SHLegacyValue _6__M0TPB5ArrayGiE(SHRuntime *shr);
static SHLegacyValue _7__M0TPB5ArrayGOWEbE(SHRuntime *shr);
static SHLegacyValue _8__M0TPB3MapGiuE(SHRuntime *shr);
static SHLegacyValue _9__M0TPB5EntryGiuE(SHRuntime *shr);
static SHLegacyValue _10__M0TP38opraying8reactive16ReactiveTopology4Node(SHRuntime *shr);
static SHLegacyValue _11__M0TPB5ArrayGUiiEE(SHRuntime *shr);
static SHLegacyValue _12__M0TPB5ArrayGWEuE(SHRuntime *shr);
static SHLegacyValue _13__M0TP38opraying8reactive16ReactiveTopology8Topology(SHRuntime *shr);
static SHLegacyValue _14__M0TPB5ArrayGRP38opraying8reactive16ReactiveTopology4NodeE(SHRuntime *shr);
static SHLegacyValue _15__M0TPB5ArrayGUiRPC15error5ErrorEE(SHRuntime *shr);
static SHLegacyValue _16__M0TPB5ArrayGRPB5ArrayGUiiEEE(SHRuntime *shr);
static SHLegacyValue _17__M0TP38opraying8reactive16ReactiveTopology5Frame(SHRuntime *shr);
static SHLegacyValue _18__M0TP38opraying8reactive16ReactiveTopology10SavedOwner(SHRuntime *shr);
static SHLegacyValue _19__M0TP38opraying8reactive16ReactiveTopology5Stats(SHRuntime *shr);
static SHLegacyValue _20__M0TPB5ArrayGRP38opraying8reactive16ReactiveTopology8NodeInfoE(SHRuntime *shr);
static SHLegacyValue _21__M0TP38opraying8reactive16ReactiveTopology8NodeInfo(SHRuntime *shr);
static SHLegacyValue _22__M0TPB9ArrayViewGUiuEE(SHRuntime *shr);
static SHLegacyValue _23__M0DTP38opraying8reactive16ReactiveTopology7Outcome7Changed(SHRuntime *shr);
static SHLegacyValue _24__M0DTP38opraying8reactive16ReactiveTopology7Outcome4Same(SHRuntime *shr);
static SHLegacyValue _25__M0DTP38opraying8reactive16ReactiveTopology7Outcome6Failed(SHRuntime *shr);
static SHLegacyValue _26__M0DTPC15error5Error69holt_2fengine_2fops_2eGuestComputationFailed_2eGuestComputationFailed(SHRuntime *shr);
static SHLegacyValue _27__M0TP34holt6engine3ops13ReactiveGuest(SHRuntime *shr);
static SHLegacyValue _28__M0MPC15array10FixedArray12unsafe__blitGRPB17UnsafeMaybeUninitGiEE(SHRuntime *shr);
static SHLegacyValue _29__M0MPB13StringBuilder13write__objectGRPB5ArrayGiEE(SHRuntime *shr);
static SHLegacyValue _30__M0IPB13StringBuilderPB6Logger11write__char(SHRuntime *shr);
static SHLegacyValue _31__M0IPB13StringBuilderPB6Logger13write__string(SHRuntime *shr);
static SHLegacyValue _32__M0IP016_24default__implPB6Logger28write__string__interpolationGRPB13StringBuilderE(SHRuntime *shr);
static SHLegacyValue _33__M0IP016_24default__implPB6Logger5writeGRPB13StringBuilderE(SHRuntime *shr);
static SHLegacyValue _34__M0IP016_24default__implPB6Logger16write__substringGRPB13StringBuilderE(SHRuntime *shr);
static SHLegacyValue _35__M0IPB13StringBuilderPB6Logger11write__view(SHRuntime *shr);
static SHLegacyValue _36__M0MPC15array5Array4pushGUiiEE(SHRuntime *shr);
static SHLegacyValue _37__M0MPC15array5Array4pushGiE(SHRuntime *shr);
static SHLegacyValue _38__M0MPC15array5Array4pushGOWEbE(SHRuntime *shr);
static SHLegacyValue _39__M0FPB21capacity__for__length(SHRuntime *shr);
static SHLegacyValue _40__M0MPB3Map10push__awayGiuE(SHRuntime *shr);
static SHLegacyValue _41__M0MPB3Map4growGiuE(SHRuntime *shr);
static SHLegacyValue _42__M0MPB3Map3setGiuE(SHRuntime *shr);
static SHLegacyValue _43__M0MP38opraying8reactive16ReactiveTopology8Topology5alloc(SHRuntime *shr);
static SHLegacyValue _44__M0MP38opraying8reactive16ReactiveTopology8Topology7release(SHRuntime *shr);
static SHLegacyValue _45__M0MP38opraying8reactive16ReactiveTopology8Topology11computation(SHRuntime *shr);
static SHLegacyValue _46__M0MP38opraying8reactive16ReactiveTopology8Topology4live(SHRuntime *shr);
static SHLegacyValue _47__M0MP38opraying8reactive16ReactiveTopology8Topology17truncate__sources(SHRuntime *shr);
static SHLegacyValue _48__M0MP38opraying8reactive16ReactiveTopology8Topology17unlink__observers(SHRuntime *shr);
static SHLegacyValue _49__M0MP38opraying8reactive16ReactiveTopology8Topology7dispose(SHRuntime *shr);
static SHLegacyValue _50__M0MP38opraying8reactive16ReactiveTopology8Topology12run__updatesGuE(SHRuntime *shr);
static SHLegacyValue _51__M0MP38opraying8reactive16ReactiveTopology8Topology20run__queued__updates(SHRuntime *shr);
static SHLegacyValue _52__M0MP38opraying8reactive16ReactiveTopology8Topology8run__top(SHRuntime *shr);
static SHLegacyValue _53__M0MP38opraying8reactive16ReactiveTopology8Topology14look__upstream(SHRuntime *shr);
static SHLegacyValue _54__M0MP38opraying8reactive16ReactiveTopology8Topology19update__computation(SHRuntime *shr);
static SHLegacyValue _55__M0MP38opraying8reactive16ReactiveTopology8Topology12ensure__memo(SHRuntime *shr);
static SHLegacyValue _56__M0MP38opraying8reactive16ReactiveTopology4Node29has__confirmed__plain__source(SHRuntime *shr);
static SHLegacyValue _57__M0MP38opraying8reactive16ReactiveTopology4Node32record__confirmed__plain__source(SHRuntime *shr);
static SHLegacyValue _58__M0MP38opraying8reactive16ReactiveTopology8Topology16swap__src__slots(SHRuntime *shr);
static SHLegacyValue _59__M0MP38opraying8reactive16ReactiveTopology8Topology11with__ownerGuE(SHRuntime *shr);
static SHLegacyValue _60__PanicError(SHRuntime *shr);
static SHLegacyValue _61__M0FPB12random__seed(SHRuntime *shr);
static SHLegacyValue _62__M0FPB19int__to__string__js(SHRuntime *shr);
static SHLegacyValue _63__M0FPB21int64__to__string__js(SHRuntime *shr);
static SHLegacyValue _64__M0FP44holt6engine3ops11js__prelude24js__call__reactive__host(SHRuntime *shr);
static SHLegacyValue _65__2_(SHRuntime *shr);
static SHLegacyValue _66__3_(SHRuntime *shr);
static SHLegacyValue _67__4_(SHRuntime *shr);
static SHLegacyValue _68__5_(SHRuntime *shr);
static SHLegacyValue _69__6_(SHRuntime *shr);
static SHLegacyValue _70__7_(SHRuntime *shr);
static SHLegacyValue _71__9_(SHRuntime *shr);
static SHLegacyValue _72__10_(SHRuntime *shr);
static SHLegacyValue _73__11_(SHRuntime *shr);
static SHLegacyValue _74__12_(SHRuntime *shr);
static SHLegacyValue _75__13_(SHRuntime *shr);
static SHLegacyValue _76__14_(SHRuntime *shr);
static SHLegacyValue _77__15_(SHRuntime *shr);
// examples/reactive_exp/reactive_core_nobigint.js:1:1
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
    SHLegacyValue t6;
    SHLegacyValue t7;
    SHLegacyValue t8;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 9);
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

L0:
  ;
  locals.t2 = _sh_ljs_create_environment(shr, NULL, 57);
  locals.t0 = _sh_ljs_create_closure(shr, NULL, _1__M0TPB13StringBuilder, &s_function_info_table[1], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t0, 1);
  locals.t0 = _sh_ljs_create_closure(shr, NULL, _2__M0TPC16string10StringView, &s_function_info_table[2], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t0, 2);
  locals.t0 = _sh_ljs_create_closure(shr, NULL, _3__M0TPB4IterGiE, &s_function_info_table[3], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t0, 5);
  locals.t0 = _sh_ljs_create_closure(shr, NULL, _4__M0TPB8MutLocalGiE, &s_function_info_table[4], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t0, 6);
  locals.t0 = _sh_ljs_create_closure(shr, NULL, _5__M0TPB9ArrayViewGiE, &s_function_info_table[5], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t0, 7);
  locals.t0 = _sh_ljs_create_closure(shr, NULL, _6__M0TPB5ArrayGiE, &s_function_info_table[6], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t0, 8);
  locals.t1 = _sh_ljs_create_closure(shr, NULL, _7__M0TPB5ArrayGOWEbE, &s_function_info_table[7], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 9);
  locals.t1 = _sh_ljs_create_closure(shr, NULL, _8__M0TPB3MapGiuE, &s_function_info_table[8], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 10);
  locals.t1 = _sh_ljs_create_closure(shr, NULL, _9__M0TPB5EntryGiuE, &s_function_info_table[9], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 11);
  locals.t1 = _sh_ljs_create_closure(shr, NULL, _10__M0TP38opraying8reactive16ReactiveTopology4Node, &s_function_info_table[10], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 12);
  locals.t1 = _sh_ljs_create_closure(shr, NULL, _11__M0TPB5ArrayGUiiEE, &s_function_info_table[11], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 13);
  locals.t1 = _sh_ljs_create_closure(shr, NULL, _12__M0TPB5ArrayGWEuE, &s_function_info_table[12], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 14);
  locals.t1 = _sh_ljs_create_closure(shr, NULL, _17__M0TP38opraying8reactive16ReactiveTopology5Frame, &s_function_info_table[17], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 15);
  locals.t1 = _sh_ljs_create_closure(shr, NULL, _18__M0TP38opraying8reactive16ReactiveTopology10SavedOwner, &s_function_info_table[18], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 16);
  locals.t1 = _sh_ljs_create_closure(shr, NULL, _19__M0TP38opraying8reactive16ReactiveTopology5Stats, &s_function_info_table[19], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 17);
  locals.t1 = _sh_ljs_create_closure(shr, NULL, _20__M0TPB5ArrayGRP38opraying8reactive16ReactiveTopology8NodeInfoE, &s_function_info_table[20], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 18);
  locals.t1 = _sh_ljs_create_closure(shr, NULL, _21__M0TP38opraying8reactive16ReactiveTopology8NodeInfo, &s_function_info_table[21], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 19);
  locals.t1 = _sh_ljs_create_closure(shr, NULL, _22__M0TPB9ArrayViewGUiuEE, &s_function_info_table[22], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 20);
  locals.t6 = _sh_ljs_create_closure(shr, NULL, _23__M0DTP38opraying8reactive16ReactiveTopology7Outcome7Changed, &s_function_info_table[23], shUnit);
  locals.t5 = _sh_ljs_create_closure(shr, NULL, _24__M0DTP38opraying8reactive16ReactiveTopology7Outcome4Same, &s_function_info_table[24], shUnit);
  locals.t4 = _sh_ljs_create_closure(shr, NULL, _25__M0DTP38opraying8reactive16ReactiveTopology7Outcome6Failed, &s_function_info_table[25], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t4, 23);
  locals.t3 = _sh_ljs_create_closure(shr, NULL, _26__M0DTPC15error5Error69holt_2fengine_2fops_2eGuestComputationFailed_2eGuestComputationFailed, &s_function_info_table[26], shUnit);
  locals.t1 = _sh_ljs_create_closure(shr, NULL, _28__M0MPC15array10FixedArray12unsafe__blitGRPB17UnsafeMaybeUninitGiEE, &s_function_info_table[28], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 30);
  locals.t1 = _sh_ljs_create_closure(shr, &locals.t2, _29__M0MPB13StringBuilder13write__objectGRPB5ArrayGiEE, &s_function_info_table[29], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 31);
  locals.t1 = _sh_ljs_create_closure(shr, &locals.t2, _36__M0MPC15array5Array4pushGUiiEE, &s_function_info_table[36], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 32);
  locals.t1 = _sh_ljs_create_closure(shr, &locals.t2, _37__M0MPC15array5Array4pushGiE, &s_function_info_table[37], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 33);
  locals.t1 = _sh_ljs_create_closure(shr, &locals.t2, _38__M0MPC15array5Array4pushGOWEbE, &s_function_info_table[38], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 34);
  locals.t1 = _sh_ljs_create_closure(shr, &locals.t2, _39__M0FPB21capacity__for__length, &s_function_info_table[39], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 35);
  locals.t1 = _sh_ljs_create_closure(shr, NULL, _40__M0MPB3Map10push__awayGiuE, &s_function_info_table[40], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 36);
  locals.t1 = _sh_ljs_create_closure(shr, &locals.t2, _41__M0MPB3Map4growGiuE, &s_function_info_table[41], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 37);
  locals.t1 = _sh_ljs_create_closure(shr, &locals.t2, _42__M0MPB3Map3setGiuE, &s_function_info_table[42], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 38);
  locals.t1 = _sh_ljs_create_closure(shr, &locals.t2, _43__M0MP38opraying8reactive16ReactiveTopology8Topology5alloc, &s_function_info_table[43], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 39);
  locals.t1 = _sh_ljs_create_closure(shr, &locals.t2, _44__M0MP38opraying8reactive16ReactiveTopology8Topology7release, &s_function_info_table[44], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 40);
  locals.t1 = _sh_ljs_create_closure(shr, &locals.t2, _45__M0MP38opraying8reactive16ReactiveTopology8Topology11computation, &s_function_info_table[45], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 41);
  locals.t1 = _sh_ljs_create_closure(shr, &locals.t2, _46__M0MP38opraying8reactive16ReactiveTopology8Topology4live, &s_function_info_table[46], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 42);
  locals.t1 = _sh_ljs_create_closure(shr, &locals.t2, _47__M0MP38opraying8reactive16ReactiveTopology8Topology17truncate__sources, &s_function_info_table[47], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 43);
  locals.t1 = _sh_ljs_create_closure(shr, &locals.t2, _48__M0MP38opraying8reactive16ReactiveTopology8Topology17unlink__observers, &s_function_info_table[48], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 44);
  locals.t1 = _sh_ljs_create_closure(shr, &locals.t2, _49__M0MP38opraying8reactive16ReactiveTopology8Topology7dispose, &s_function_info_table[49], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 45);
  locals.t1 = _sh_ljs_create_closure(shr, &locals.t2, _50__M0MP38opraying8reactive16ReactiveTopology8Topology12run__updatesGuE, &s_function_info_table[50], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 46);
  locals.t1 = _sh_ljs_create_closure(shr, &locals.t2, _51__M0MP38opraying8reactive16ReactiveTopology8Topology20run__queued__updates, &s_function_info_table[51], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 47);
  locals.t1 = _sh_ljs_create_closure(shr, &locals.t2, _52__M0MP38opraying8reactive16ReactiveTopology8Topology8run__top, &s_function_info_table[52], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 48);
  locals.t1 = _sh_ljs_create_closure(shr, &locals.t2, _53__M0MP38opraying8reactive16ReactiveTopology8Topology14look__upstream, &s_function_info_table[53], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 49);
  locals.t1 = _sh_ljs_create_closure(shr, &locals.t2, _54__M0MP38opraying8reactive16ReactiveTopology8Topology19update__computation, &s_function_info_table[54], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 50);
  locals.t1 = _sh_ljs_create_closure(shr, &locals.t2, _55__M0MP38opraying8reactive16ReactiveTopology8Topology12ensure__memo, &s_function_info_table[55], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 51);
  locals.t1 = _sh_ljs_create_closure(shr, &locals.t2, _56__M0MP38opraying8reactive16ReactiveTopology4Node29has__confirmed__plain__source, &s_function_info_table[56], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 52);
  locals.t1 = _sh_ljs_create_closure(shr, &locals.t2, _57__M0MP38opraying8reactive16ReactiveTopology4Node32record__confirmed__plain__source, &s_function_info_table[57], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 53);
  locals.t1 = _sh_ljs_create_closure(shr, &locals.t2, _58__M0MP38opraying8reactive16ReactiveTopology8Topology16swap__src__slots, &s_function_info_table[58], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 54);
  locals.t1 = _sh_ljs_create_closure(shr, &locals.t2, _59__M0MP38opraying8reactive16ReactiveTopology8Topology11with__ownerGuE, &s_function_info_table[59], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t1, 55);
  locals.t1 = _sh_ljs_get_global_object(shr);
  locals.t8 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t1, get_symbols(shUnit)[11] /*Error*/, get_read_prop_cache(shUnit) + 0);
  // AllocStackInst
  locals.t7 = _sh_ljs_create_class(shr,&locals.t2, _60__PanicError, &s_function_info_table[60], (SHUnit *)shUnit, &locals.t7, &locals.t8);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t7, 56);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t7, 0);
  locals.t7 = _sh_ljs_create_closure(shr, NULL, _62__M0FPB19int__to__string__js, &s_function_info_table[62], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t7, 3);
  locals.t7 = _sh_ljs_create_closure(shr, NULL, _63__M0FPB21int64__to__string__js, &s_function_info_table[63], shUnit);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t7, 4);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 1);
  np2 = _sh_ljs_double(0);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[13] /*$tag*/, &np2, get_write_prop_cache(shUnit) + 0);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 2);
  locals.t6 = _sh_ljs_new_object_with_parent(shr, &locals.t6);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t6, 21);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 3);
  np0 = _sh_ljs_double(1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t6, get_symbols(shUnit)[13] /*$tag*/, &np0, get_write_prop_cache(shUnit) + 1);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 4);
  locals.t5 = _sh_ljs_new_object_with_parent(shr, &locals.t5);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t5, 22);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 5);
  np0 = _sh_ljs_double(2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[13] /*$tag*/, &np0, get_write_prop_cache(shUnit) + 2);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 6);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[13] /*$tag*/, &np2, get_write_prop_cache(shUnit) + 3);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 7);
  locals.t3 = _sh_ljs_new_object_with_parent(shr, &locals.t3);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t3, 24);
  locals.t3 = _sh_ljs_new_object_with_buffer(shr, shUnit, 0, 0);
  locals.t4 = _sh_ljs_create_closure(shr, NULL, _31__M0IPB13StringBuilderPB6Logger13write__string, &s_function_info_table[31], shUnit);
  _sh_prstore_object(shr, &locals.t3, 0, &locals.t4);
  locals.t4 = _sh_ljs_create_closure(shr, &locals.t2, _34__M0IP016_24default__implPB6Logger16write__substringGRPB13StringBuilderE, &s_function_info_table[34], shUnit);
  _sh_prstore_object(shr, &locals.t3, 1, &locals.t4);
  locals.t4 = _sh_ljs_create_closure(shr, NULL, _35__M0IPB13StringBuilderPB6Logger11write__view, &s_function_info_table[35], shUnit);
  _sh_prstore_object(shr, &locals.t3, 2, &locals.t4);
  locals.t4 = _sh_ljs_create_closure(shr, NULL, _30__M0IPB13StringBuilderPB6Logger11write__char, &s_function_info_table[30], shUnit);
  _sh_prstore_object(shr, &locals.t3, 3, &locals.t4);
  locals.t4 = _sh_ljs_create_closure(shr, &locals.t2, _32__M0IP016_24default__implPB6Logger28write__string__interpolationGRPB13StringBuilderE, &s_function_info_table[32], shUnit);
  _sh_prstore_object(shr, &locals.t3, 4, &locals.t4);
  locals.t4 = _sh_ljs_create_closure(shr, &locals.t2, _33__M0IP016_24default__implPB6Logger5writeGRPB13StringBuilderE, &s_function_info_table[33], shUnit);
  _sh_prstore_object(shr, &locals.t3, 5, &locals.t4);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t3, 25);
  _sh_ljs_store_to_env(shr, locals.t2,np2, 26);
  _sh_ljs_store_to_env(shr, locals.t2,np2, 27);
  _sh_ljs_store_to_env(shr, locals.t2,np2, 28);
  np0 = _sh_ljs_undefined();
  frame[2] = _sh_ljs_create_closure(shr, NULL, _61__M0FPB12random__seed, &s_function_info_table[61], shUnit);
  frame[3] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  np1 = _sh_ljs_call(shr, frame, 0);
  _sh_ljs_store_to_env(shr, locals.t2,np1, 29);
  locals.t2 = _sh_ljs_create_environment(shr, &locals.t2, 1);
  _sh_ljs_store_to_env(shr, locals.t2,np0, 0);
  locals.t3 = _sh_ljs_create_closure(shr, NULL, _14__M0TPB5ArrayGRP38opraying8reactive16ReactiveTopology4NodeE, &s_function_info_table[14], shUnit);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 8);
  locals.t8 = _sh_ljs_new_object_with_parent(shr, &locals.t3);
  locals.t3 = _sh_ljs_new_array(shr, 0);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t8, get_symbols(shUnit)[14] /*buf*/, &locals.t3, get_write_prop_cache(shUnit) + 4);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t8, get_symbols(shUnit)[15] /*len*/, &np2, get_write_prop_cache(shUnit) + 5);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 9);
  locals.t7 = _sh_ljs_new_object_with_parent(shr, &locals.t3);
  locals.t3 = _sh_ljs_new_array(shr, 0);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[14] /*buf*/, &locals.t3, get_write_prop_cache(shUnit) + 6);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[15] /*len*/, &np2, get_write_prop_cache(shUnit) + 7);
  locals.t3 = _sh_ljs_create_closure(shr, NULL, _15__M0TPB5ArrayGUiRPC15error5ErrorEE, &s_function_info_table[15], shUnit);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 10);
  locals.t6 = _sh_ljs_new_object_with_parent(shr, &locals.t3);
  locals.t3 = _sh_ljs_new_array(shr, 0);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t6, get_symbols(shUnit)[14] /*buf*/, &locals.t3, get_write_prop_cache(shUnit) + 8);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t6, get_symbols(shUnit)[15] /*len*/, &np2, get_write_prop_cache(shUnit) + 9);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 11);
  locals.t5 = _sh_ljs_new_object_with_parent(shr, &locals.t3);
  locals.t3 = _sh_ljs_new_array(shr, 0);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t5, get_symbols(shUnit)[14] /*buf*/, &locals.t3, get_write_prop_cache(shUnit) + 10);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t5, get_symbols(shUnit)[15] /*len*/, &np2, get_write_prop_cache(shUnit) + 11);
  locals.t0 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 12);
  locals.t4 = _sh_ljs_new_object_with_parent(shr, &locals.t0);
  locals.t0 = _sh_ljs_new_array(shr, 0);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[14] /*buf*/, &locals.t0, get_write_prop_cache(shUnit) + 12);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[15] /*len*/, &np2, get_write_prop_cache(shUnit) + 13);
  locals.t0 = _sh_ljs_create_closure(shr, NULL, _16__M0TPB5ArrayGRPB5ArrayGUiiEEE, &s_function_info_table[16], shUnit);
  locals.t0 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 13);
  locals.t0 = _sh_ljs_new_object_with_parent(shr, &locals.t0);
  locals.t3 = _sh_ljs_new_array(shr, 0);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[14] /*buf*/, &locals.t3, get_write_prop_cache(shUnit) + 14);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[15] /*len*/, &np2, get_write_prop_cache(shUnit) + 15);
  locals.t3 = _sh_ljs_create_closure(shr, NULL, _13__M0TP38opraying8reactive16ReactiveTopology8Topology, &s_function_info_table[13], shUnit);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 14);
  locals.t3 = _sh_ljs_new_object_with_parent(shr, &locals.t3);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[16] /*nodes*/, &locals.t8, get_write_prop_cache(shUnit) + 16);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[17] /*free*/, &locals.t7, get_write_prop_cache(shUnit) + 17);
  np1 = _sh_ljs_double(-1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[18] /*listener*/, &np1, get_write_prop_cache(shUnit) + 18);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[19] /*owner*/, &np1, get_write_prop_cache(shUnit) + 19);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[20] /*updates*/, &np0, get_write_prop_cache(shUnit) + 20);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[21] /*effects*/, &np0, get_write_prop_cache(shUnit) + 21);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[22] /*exec*/, &np2, get_write_prop_cache(shUnit) + 22);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[23] /*runs*/, &np2, get_write_prop_cache(shUnit) + 23);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[24] /*failures*/, &locals.t6, get_write_prop_cache(shUnit) + 24);
  np1 = _sh_ljs_bool(false);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[25] /*runaway*/, &np1, get_write_prop_cache(shUnit) + 25);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[26] /*parked_count*/, &np2, get_write_prop_cache(shUnit) + 26);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[27] /*dirty_stack*/, &locals.t5, get_write_prop_cache(shUnit) + 27);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[28] /*ancestors_buf*/, &locals.t4, get_write_prop_cache(shUnit) + 28);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[29] /*queue_pool*/, &locals.t0, get_write_prop_cache(shUnit) + 29);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[30] /*on_schedule*/, &np0, get_write_prop_cache(shUnit) + 30);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[31] /*notified_in_round*/, &np1, get_write_prop_cache(shUnit) + 31);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[32] /*stats_evaluations*/, &np2, get_write_prop_cache(shUnit) + 32);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[33] /*stats_cache_hits*/, &np2, get_write_prop_cache(shUnit) + 33);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[34] /*stats_dirtyings*/, &np2, get_write_prop_cache(shUnit) + 34);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[35] /*stats_cleanings*/, &np2, get_write_prop_cache(shUnit) + 35);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[36] /*stats_projection_pru...*/, &np2, get_write_prop_cache(shUnit) + 36);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[37] /*stats_edge_reuses*/, &np2, get_write_prop_cache(shUnit) + 37);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[38] /*stats_edge_allocs*/, &np2, get_write_prop_cache(shUnit) + 38);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[39] /*stats_disposals*/, &np2, get_write_prop_cache(shUnit) + 39);
  locals.t0 = _sh_ljs_create_closure(shr, NULL, _27__M0TP34holt6engine3ops13ReactiveGuest, &s_function_info_table[27], shUnit);
  locals.t0 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 15);
  locals.t0 = _sh_ljs_new_object_with_parent(shr, &locals.t0);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[40] /*graph*/, &locals.t3, get_write_prop_cache(shUnit) + 40);
  locals.t3 = _sh_ljs_create_closure(shr, NULL, _64__M0FP44holt6engine3ops11js__prelude24js__call__reactive__host, &s_function_info_table[64], shUnit);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[41] /*call_host*/, &locals.t3, get_write_prop_cache(shUnit) + 41);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[42] /*profile*/, &np1, get_write_prop_cache(shUnit) + 42);
  _sh_ljs_store_to_env(shr, locals.t2,locals.t0, 0);
  locals.t0 = _sh_ljs_create_environment(shr, NULL, 1);
  locals.t2 = _sh_ljs_create_closure(shr, &locals.t2, _77__15_, &s_function_info_table[77], shUnit);
  _sh_ljs_store_to_env(shr, locals.t0,locals.t2, 0);
  locals.t1 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t1, get_symbols(shUnit)[43] /*globalThis*/, get_read_prop_cache(shUnit) + 16);
  locals.t0 = _sh_ljs_create_closure(shr, &locals.t0, _76__14_, &s_function_info_table[76], shUnit);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[44] /*__holtReactiveOp*/, &locals.t0, get_write_prop_cache(shUnit) + 43);
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:9:1
static SHLegacyValue _1__M0TPB13StringBuilder(SHRuntime *shr) {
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
  locals.t1 = _sh_ljs_param(frame, 1);
  locals.t0 = _sh_ljs_coerce_this_ns(shr, frame[-8]);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[45] /*val*/, &locals.t1, get_write_prop_cache(shUnit) + 44);
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:25:1
static SHLegacyValue _2__M0TPC16string10StringView(SHRuntime *shr) {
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
  locals.t1 = _sh_ljs_coerce_this_ns(shr, frame[-8]);
  locals.t0 = _sh_ljs_param(frame, 1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[46] /*str*/, &locals.t0, get_write_prop_cache(shUnit) + 45);
  locals.t0 = _sh_ljs_param(frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[47] /*start*/, &locals.t0, get_write_prop_cache(shUnit) + 46);
  locals.t0 = _sh_ljs_param(frame, 3);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[48] /*end*/, &locals.t0, get_write_prop_cache(shUnit) + 47);
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:34:1
static SHLegacyValue _3__M0TPB4IterGiE(SHRuntime *shr) {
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
  locals.t1 = _sh_ljs_coerce_this_ns(shr, frame[-8]);
  locals.t0 = _sh_ljs_param(frame, 1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[49] /*f*/, &locals.t0, get_write_prop_cache(shUnit) + 48);
  locals.t0 = _sh_ljs_param(frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[50] /*size_hint*/, &locals.t0, get_write_prop_cache(shUnit) + 49);
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:38:1
static SHLegacyValue _4__M0TPB8MutLocalGiE(SHRuntime *shr) {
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
  locals.t1 = _sh_ljs_param(frame, 1);
  locals.t0 = _sh_ljs_coerce_this_ns(shr, frame[-8]);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[45] /*val*/, &locals.t1, get_write_prop_cache(shUnit) + 50);
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:41:1
static SHLegacyValue _5__M0TPB9ArrayViewGiE(SHRuntime *shr) {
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
  locals.t1 = _sh_ljs_coerce_this_ns(shr, frame[-8]);
  locals.t0 = _sh_ljs_param(frame, 1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[14] /*buf*/, &locals.t0, get_write_prop_cache(shUnit) + 51);
  locals.t0 = _sh_ljs_param(frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[47] /*start*/, &locals.t0, get_write_prop_cache(shUnit) + 52);
  locals.t0 = _sh_ljs_param(frame, 3);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[48] /*end*/, &locals.t0, get_write_prop_cache(shUnit) + 53);
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:46:1
static SHLegacyValue _6__M0TPB5ArrayGiE(SHRuntime *shr) {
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
  locals.t1 = _sh_ljs_coerce_this_ns(shr, frame[-8]);
  locals.t0 = _sh_ljs_param(frame, 1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[14] /*buf*/, &locals.t0, get_write_prop_cache(shUnit) + 54);
  locals.t0 = _sh_ljs_param(frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[15] /*len*/, &locals.t0, get_write_prop_cache(shUnit) + 55);
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:50:1
static SHLegacyValue _7__M0TPB5ArrayGOWEbE(SHRuntime *shr) {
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
  locals.t1 = _sh_ljs_coerce_this_ns(shr, frame[-8]);
  locals.t0 = _sh_ljs_param(frame, 1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[14] /*buf*/, &locals.t0, get_write_prop_cache(shUnit) + 56);
  locals.t0 = _sh_ljs_param(frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[15] /*len*/, &locals.t0, get_write_prop_cache(shUnit) + 57);
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:59:1
static SHLegacyValue _8__M0TPB3MapGiuE(SHRuntime *shr) {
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
  locals.t1 = _sh_ljs_coerce_this_ns(shr, frame[-8]);
  locals.t0 = _sh_ljs_param(frame, 1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[51] /*entries*/, &locals.t0, get_write_prop_cache(shUnit) + 58);
  locals.t0 = _sh_ljs_param(frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[52] /*size*/, &locals.t0, get_write_prop_cache(shUnit) + 59);
  locals.t0 = _sh_ljs_param(frame, 3);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[53] /*capacity*/, &locals.t0, get_write_prop_cache(shUnit) + 60);
  locals.t0 = _sh_ljs_param(frame, 4);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[54] /*capacity_mask*/, &locals.t0, get_write_prop_cache(shUnit) + 61);
  locals.t0 = _sh_ljs_param(frame, 5);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[55] /*grow_at*/, &locals.t0, get_write_prop_cache(shUnit) + 62);
  locals.t0 = _sh_ljs_param(frame, 6);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[56] /*head*/, &locals.t0, get_write_prop_cache(shUnit) + 63);
  locals.t0 = _sh_ljs_param(frame, 7);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[57] /*tail*/, &locals.t0, get_write_prop_cache(shUnit) + 64);
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:68:1
static SHLegacyValue _9__M0TPB5EntryGiuE(SHRuntime *shr) {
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
  locals.t1 = _sh_ljs_coerce_this_ns(shr, frame[-8]);
  locals.t0 = _sh_ljs_param(frame, 1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[58] /*prev*/, &locals.t0, get_write_prop_cache(shUnit) + 65);
  locals.t0 = _sh_ljs_param(frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[59] /*next*/, &locals.t0, get_write_prop_cache(shUnit) + 66);
  locals.t0 = _sh_ljs_param(frame, 3);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[60] /*psl*/, &locals.t0, get_write_prop_cache(shUnit) + 67);
  locals.t0 = _sh_ljs_param(frame, 4);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[61] /*hash*/, &locals.t0, get_write_prop_cache(shUnit) + 68);
  locals.t0 = _sh_ljs_param(frame, 5);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[62] /*key*/, &locals.t0, get_write_prop_cache(shUnit) + 69);
  locals.t0 = _sh_ljs_param(frame, 6);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[63] /*value*/, &locals.t0, get_write_prop_cache(shUnit) + 70);
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:76:1
static SHLegacyValue _10__M0TP38opraying8reactive16ReactiveTopology4Node(SHRuntime *shr) {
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
  locals.t1 = _sh_ljs_coerce_this_ns(shr, frame[-8]);
  locals.t0 = _sh_ljs_param(frame, 1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[64] /*kind*/, &locals.t0, get_write_prop_cache(shUnit) + 71);
  locals.t0 = _sh_ljs_param(frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[65] /*generation*/, &locals.t0, get_write_prop_cache(shUnit) + 72);
  locals.t0 = _sh_ljs_param(frame, 3);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[66] /*state*/, &locals.t0, get_write_prop_cache(shUnit) + 73);
  locals.t0 = _sh_ljs_param(frame, 4);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[67] /*lazy_eval*/, &locals.t0, get_write_prop_cache(shUnit) + 74);
  locals.t0 = _sh_ljs_param(frame, 5);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[68] /*running*/, &locals.t0, get_write_prop_cache(shUnit) + 75);
  locals.t0 = _sh_ljs_param(frame, 6);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[69] /*track_cursor*/, &locals.t0, get_write_prop_cache(shUnit) + 76);
  locals.t0 = _sh_ljs_param(frame, 7);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[70] /*run*/, &locals.t0, get_write_prop_cache(shUnit) + 77);
  locals.t0 = _sh_ljs_param(frame, 8);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[71] /*on_release*/, &locals.t0, get_write_prop_cache(shUnit) + 78);
  locals.t0 = _sh_ljs_param(frame, 9);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[72] /*updated_at*/, &locals.t0, get_write_prop_cache(shUnit) + 79);
  locals.t0 = _sh_ljs_param(frame, 10);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[73] /*src_id*/, &locals.t0, get_write_prop_cache(shUnit) + 80);
  locals.t0 = _sh_ljs_param(frame, 11);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[74] /*src_slot*/, &locals.t0, get_write_prop_cache(shUnit) + 81);
  locals.t0 = _sh_ljs_param(frame, 12);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[75] /*src_proj*/, &locals.t0, get_write_prop_cache(shUnit) + 82);
  locals.t0 = _sh_ljs_param(frame, 13);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[76] /*src_seen*/, &locals.t0, get_write_prop_cache(shUnit) + 83);
  locals.t0 = _sh_ljs_param(frame, 14);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[77] /*obs_id*/, &locals.t0, get_write_prop_cache(shUnit) + 84);
  locals.t0 = _sh_ljs_param(frame, 15);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[78] /*obs_slot*/, &locals.t0, get_write_prop_cache(shUnit) + 85);
  locals.t0 = _sh_ljs_param(frame, 16);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[79] /*obs_proj*/, &locals.t0, get_write_prop_cache(shUnit) + 86);
  locals.t0 = _sh_ljs_param(frame, 17);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[19] /*owner*/, &locals.t0, get_write_prop_cache(shUnit) + 87);
  locals.t0 = _sh_ljs_param(frame, 18);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[80] /*owner_slot*/, &locals.t0, get_write_prop_cache(shUnit) + 88);
  locals.t0 = _sh_ljs_param(frame, 19);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[81] /*owned*/, &locals.t0, get_write_prop_cache(shUnit) + 89);
  locals.t0 = _sh_ljs_param(frame, 20);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[82] /*cleanups*/, &locals.t0, get_write_prop_cache(shUnit) + 90);
  locals.t0 = _sh_ljs_param(frame, 21);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[83] /*context*/, &locals.t0, get_write_prop_cache(shUnit) + 91);
  locals.t0 = _sh_ljs_param(frame, 22);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[84] /*parking*/, &locals.t0, get_write_prop_cache(shUnit) + 92);
  locals.t0 = _sh_ljs_param(frame, 23);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[85] /*handle*/, &locals.t0, get_write_prop_cache(shUnit) + 93);
  locals.t0 = _sh_ljs_param(frame, 24);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[86] /*disposed*/, &locals.t0, get_write_prop_cache(shUnit) + 94);
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:102:1
static SHLegacyValue _11__M0TPB5ArrayGUiiEE(SHRuntime *shr) {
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
  locals.t1 = _sh_ljs_coerce_this_ns(shr, frame[-8]);
  locals.t0 = _sh_ljs_param(frame, 1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[14] /*buf*/, &locals.t0, get_write_prop_cache(shUnit) + 95);
  locals.t0 = _sh_ljs_param(frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[15] /*len*/, &locals.t0, get_write_prop_cache(shUnit) + 96);
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:106:1
static SHLegacyValue _12__M0TPB5ArrayGWEuE(SHRuntime *shr) {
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
  locals.t1 = _sh_ljs_coerce_this_ns(shr, frame[-8]);
  locals.t0 = _sh_ljs_param(frame, 1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[14] /*buf*/, &locals.t0, get_write_prop_cache(shUnit) + 97);
  locals.t0 = _sh_ljs_param(frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[15] /*len*/, &locals.t0, get_write_prop_cache(shUnit) + 98);
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:110:1
static SHLegacyValue _13__M0TP38opraying8reactive16ReactiveTopology8Topology(SHRuntime *shr) {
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
  locals.t1 = _sh_ljs_coerce_this_ns(shr, frame[-8]);
  locals.t0 = _sh_ljs_param(frame, 1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[16] /*nodes*/, &locals.t0, get_write_prop_cache(shUnit) + 99);
  locals.t0 = _sh_ljs_param(frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[17] /*free*/, &locals.t0, get_write_prop_cache(shUnit) + 100);
  locals.t0 = _sh_ljs_param(frame, 3);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[18] /*listener*/, &locals.t0, get_write_prop_cache(shUnit) + 101);
  locals.t0 = _sh_ljs_param(frame, 4);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[19] /*owner*/, &locals.t0, get_write_prop_cache(shUnit) + 102);
  locals.t0 = _sh_ljs_param(frame, 5);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[20] /*updates*/, &locals.t0, get_write_prop_cache(shUnit) + 103);
  locals.t0 = _sh_ljs_param(frame, 6);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[21] /*effects*/, &locals.t0, get_write_prop_cache(shUnit) + 104);
  locals.t0 = _sh_ljs_param(frame, 7);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[22] /*exec*/, &locals.t0, get_write_prop_cache(shUnit) + 105);
  locals.t0 = _sh_ljs_param(frame, 8);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[23] /*runs*/, &locals.t0, get_write_prop_cache(shUnit) + 106);
  locals.t0 = _sh_ljs_param(frame, 9);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[24] /*failures*/, &locals.t0, get_write_prop_cache(shUnit) + 107);
  locals.t0 = _sh_ljs_param(frame, 10);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[25] /*runaway*/, &locals.t0, get_write_prop_cache(shUnit) + 108);
  locals.t0 = _sh_ljs_param(frame, 11);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[26] /*parked_count*/, &locals.t0, get_write_prop_cache(shUnit) + 109);
  locals.t0 = _sh_ljs_param(frame, 12);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[27] /*dirty_stack*/, &locals.t0, get_write_prop_cache(shUnit) + 110);
  locals.t0 = _sh_ljs_param(frame, 13);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[28] /*ancestors_buf*/, &locals.t0, get_write_prop_cache(shUnit) + 111);
  locals.t0 = _sh_ljs_param(frame, 14);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[29] /*queue_pool*/, &locals.t0, get_write_prop_cache(shUnit) + 112);
  locals.t0 = _sh_ljs_param(frame, 15);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[30] /*on_schedule*/, &locals.t0, get_write_prop_cache(shUnit) + 113);
  locals.t0 = _sh_ljs_param(frame, 16);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[31] /*notified_in_round*/, &locals.t0, get_write_prop_cache(shUnit) + 114);
  locals.t0 = _sh_ljs_param(frame, 17);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[32] /*stats_evaluations*/, &locals.t0, get_write_prop_cache(shUnit) + 115);
  locals.t0 = _sh_ljs_param(frame, 18);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[33] /*stats_cache_hits*/, &locals.t0, get_write_prop_cache(shUnit) + 116);
  locals.t0 = _sh_ljs_param(frame, 19);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[34] /*stats_dirtyings*/, &locals.t0, get_write_prop_cache(shUnit) + 117);
  locals.t0 = _sh_ljs_param(frame, 20);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[35] /*stats_cleanings*/, &locals.t0, get_write_prop_cache(shUnit) + 118);
  locals.t0 = _sh_ljs_param(frame, 21);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[36] /*stats_projection_pru...*/, &locals.t0, get_write_prop_cache(shUnit) + 119);
  locals.t0 = _sh_ljs_param(frame, 22);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[37] /*stats_edge_reuses*/, &locals.t0, get_write_prop_cache(shUnit) + 120);
  locals.t0 = _sh_ljs_param(frame, 23);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[38] /*stats_edge_allocs*/, &locals.t0, get_write_prop_cache(shUnit) + 121);
  locals.t0 = _sh_ljs_param(frame, 24);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[39] /*stats_disposals*/, &locals.t0, get_write_prop_cache(shUnit) + 122);
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:136:1
static SHLegacyValue _14__M0TPB5ArrayGRP38opraying8reactive16ReactiveTopology4NodeE(SHRuntime *shr) {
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
  locals.t1 = _sh_ljs_coerce_this_ns(shr, frame[-8]);
  locals.t0 = _sh_ljs_param(frame, 1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[14] /*buf*/, &locals.t0, get_write_prop_cache(shUnit) + 123);
  locals.t0 = _sh_ljs_param(frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[15] /*len*/, &locals.t0, get_write_prop_cache(shUnit) + 124);
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:140:1
static SHLegacyValue _15__M0TPB5ArrayGUiRPC15error5ErrorEE(SHRuntime *shr) {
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
  locals.t1 = _sh_ljs_coerce_this_ns(shr, frame[-8]);
  locals.t0 = _sh_ljs_param(frame, 1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[14] /*buf*/, &locals.t0, get_write_prop_cache(shUnit) + 125);
  locals.t0 = _sh_ljs_param(frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[15] /*len*/, &locals.t0, get_write_prop_cache(shUnit) + 126);
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:144:1
static SHLegacyValue _16__M0TPB5ArrayGRPB5ArrayGUiiEEE(SHRuntime *shr) {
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
  locals.t1 = _sh_ljs_coerce_this_ns(shr, frame[-8]);
  locals.t0 = _sh_ljs_param(frame, 1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[14] /*buf*/, &locals.t0, get_write_prop_cache(shUnit) + 127);
  locals.t0 = _sh_ljs_param(frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[15] /*len*/, &locals.t0, get_write_prop_cache(shUnit) + 128);
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:148:1
static SHLegacyValue _17__M0TP38opraying8reactive16ReactiveTopology5Frame(SHRuntime *shr) {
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
  locals.t1 = _sh_ljs_coerce_this_ns(shr, frame[-8]);
  locals.t0 = _sh_ljs_param(frame, 1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[87] /*parent*/, &locals.t0, get_write_prop_cache(shUnit) + 129);
  locals.t0 = _sh_ljs_param(frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[62] /*key*/, &locals.t0, get_write_prop_cache(shUnit) + 130);
  locals.t0 = _sh_ljs_param(frame, 3);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[88] /*slot*/, &locals.t0, get_write_prop_cache(shUnit) + 131);
  locals.t0 = _sh_ljs_param(frame, 4);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[89] /*origin*/, &locals.t0, get_write_prop_cache(shUnit) + 132);
  locals.t0 = _sh_ljs_param(frame, 5);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[90] /*release*/, &locals.t0, get_write_prop_cache(shUnit) + 133);
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:155:1
static SHLegacyValue _18__M0TP38opraying8reactive16ReactiveTopology10SavedOwner(SHRuntime *shr) {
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
  locals.t1 = _sh_ljs_coerce_this_ns(shr, frame[-8]);
  locals.t0 = _sh_ljs_param(frame, 1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[91] /*id*/, &locals.t0, get_write_prop_cache(shUnit) + 134);
  locals.t0 = _sh_ljs_param(frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[65] /*generation*/, &locals.t0, get_write_prop_cache(shUnit) + 135);
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:159:1
static SHLegacyValue _19__M0TP38opraying8reactive16ReactiveTopology5Stats(SHRuntime *shr) {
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
  locals.t1 = _sh_ljs_coerce_this_ns(shr, frame[-8]);
  locals.t0 = _sh_ljs_param(frame, 1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[92] /*active_nodes*/, &locals.t0, get_write_prop_cache(shUnit) + 136);
  locals.t0 = _sh_ljs_param(frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[93] /*total_slots*/, &locals.t0, get_write_prop_cache(shUnit) + 137);
  locals.t0 = _sh_ljs_param(frame, 3);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[94] /*evaluations*/, &locals.t0, get_write_prop_cache(shUnit) + 138);
  locals.t0 = _sh_ljs_param(frame, 4);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[95] /*cache_hits*/, &locals.t0, get_write_prop_cache(shUnit) + 139);
  locals.t0 = _sh_ljs_param(frame, 5);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[96] /*dirtyings*/, &locals.t0, get_write_prop_cache(shUnit) + 140);
  locals.t0 = _sh_ljs_param(frame, 6);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[97] /*cleanings*/, &locals.t0, get_write_prop_cache(shUnit) + 141);
  locals.t0 = _sh_ljs_param(frame, 7);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[98] /*projection_prunes*/, &locals.t0, get_write_prop_cache(shUnit) + 142);
  locals.t0 = _sh_ljs_param(frame, 8);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[99] /*edge_reuses*/, &locals.t0, get_write_prop_cache(shUnit) + 143);
  locals.t0 = _sh_ljs_param(frame, 9);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[100] /*edge_allocs*/, &locals.t0, get_write_prop_cache(shUnit) + 144);
  locals.t0 = _sh_ljs_param(frame, 10);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[101] /*disposals*/, &locals.t0, get_write_prop_cache(shUnit) + 145);
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:171:1
static SHLegacyValue _20__M0TPB5ArrayGRP38opraying8reactive16ReactiveTopology8NodeInfoE(SHRuntime *shr) {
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
  locals.t1 = _sh_ljs_coerce_this_ns(shr, frame[-8]);
  locals.t0 = _sh_ljs_param(frame, 1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[14] /*buf*/, &locals.t0, get_write_prop_cache(shUnit) + 146);
  locals.t0 = _sh_ljs_param(frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[15] /*len*/, &locals.t0, get_write_prop_cache(shUnit) + 147);
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:175:1
static SHLegacyValue _21__M0TP38opraying8reactive16ReactiveTopology8NodeInfo(SHRuntime *shr) {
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
  locals.t1 = _sh_ljs_coerce_this_ns(shr, frame[-8]);
  locals.t0 = _sh_ljs_param(frame, 1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[91] /*id*/, &locals.t0, get_write_prop_cache(shUnit) + 148);
  locals.t0 = _sh_ljs_param(frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[64] /*kind*/, &locals.t0, get_write_prop_cache(shUnit) + 149);
  locals.t0 = _sh_ljs_param(frame, 3);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[67] /*lazy_eval*/, &locals.t0, get_write_prop_cache(shUnit) + 150);
  locals.t0 = _sh_ljs_param(frame, 4);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[66] /*state*/, &locals.t0, get_write_prop_cache(shUnit) + 151);
  locals.t0 = _sh_ljs_param(frame, 5);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[19] /*owner*/, &locals.t0, get_write_prop_cache(shUnit) + 152);
  locals.t0 = _sh_ljs_param(frame, 6);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[102] /*observer_count*/, &locals.t0, get_write_prop_cache(shUnit) + 153);
  locals.t0 = _sh_ljs_param(frame, 7);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[103] /*dependencies*/, &locals.t0, get_write_prop_cache(shUnit) + 154);
  locals.t0 = _sh_ljs_param(frame, 8);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[86] /*disposed*/, &locals.t0, get_write_prop_cache(shUnit) + 155);
  locals.t0 = _sh_ljs_param(frame, 9);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[104] /*parked*/, &locals.t0, get_write_prop_cache(shUnit) + 156);
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:186:1
static SHLegacyValue _22__M0TPB9ArrayViewGUiuEE(SHRuntime *shr) {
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
  locals.t1 = _sh_ljs_coerce_this_ns(shr, frame[-8]);
  locals.t0 = _sh_ljs_param(frame, 1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[14] /*buf*/, &locals.t0, get_write_prop_cache(shUnit) + 157);
  locals.t0 = _sh_ljs_param(frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[47] /*start*/, &locals.t0, get_write_prop_cache(shUnit) + 158);
  locals.t0 = _sh_ljs_param(frame, 3);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[48] /*end*/, &locals.t0, get_write_prop_cache(shUnit) + 159);
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:191:1
static SHLegacyValue _23__M0DTP38opraying8reactive16ReactiveTopology7Outcome7Changed(SHRuntime *shr) {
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
// examples/reactive_exp/reactive_core_nobigint.js:194:1
static SHLegacyValue _24__M0DTP38opraying8reactive16ReactiveTopology7Outcome4Same(SHRuntime *shr) {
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
// examples/reactive_exp/reactive_core_nobigint.js:197:1
static SHLegacyValue _25__M0DTP38opraying8reactive16ReactiveTopology7Outcome6Failed(SHRuntime *shr) {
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
  locals.t1 = _sh_ljs_param(frame, 1);
  locals.t0 = _sh_ljs_coerce_this_ns(shr, frame[-8]);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[8] /*_0*/, &locals.t1, get_write_prop_cache(shUnit) + 160);
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:201:1
static SHLegacyValue _26__M0DTPC15error5Error69holt_2fengine_2fops_2eGuestComputationFailed_2eGuestComputationFailed(SHRuntime *shr) {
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
// examples/reactive_exp/reactive_core_nobigint.js:204:1
static SHLegacyValue _27__M0TP34holt6engine3ops13ReactiveGuest(SHRuntime *shr) {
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
  locals.t1 = _sh_ljs_coerce_this_ns(shr, frame[-8]);
  locals.t0 = _sh_ljs_param(frame, 1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[40] /*graph*/, &locals.t0, get_write_prop_cache(shUnit) + 161);
  locals.t0 = _sh_ljs_param(frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[41] /*call_host*/, &locals.t0, get_write_prop_cache(shUnit) + 162);
  locals.t0 = _sh_ljs_param(frame, 3);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[42] /*profile*/, &locals.t0, get_write_prop_cache(shUnit) + 163);
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:234:1
static SHLegacyValue _28__M0MPC15array10FixedArray12unsafe__blitGRPB17UnsafeMaybeUninitGiEE(SHRuntime *shr) {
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

L0:
  ;
  locals.t4 = _sh_ljs_param(frame, 1);
  locals.t3 = _sh_ljs_param(frame, 2);
  locals.t2 = _sh_ljs_param(frame, 3);
  locals.t1 = _sh_ljs_param(frame, 4);
  locals.t0 = _sh_ljs_param(frame, 5);
  np0 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t4, locals.t2));
  if(_sh_ljs_get_bool(np0)) goto L1;
  goto L2;

L1:
  ;
  np2 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t3, &locals.t1));
  np0 = _sh_ljs_double(1);
  np1 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np2)) goto L10;
  goto L2;

L2:
  ;
  np5 = _sh_ljs_double(1);
  np2 = _sh_ljs_sub_rjs_inline(shr, &locals.t0, &np5);
  np4 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np2)));
  np3 = _sh_ljs_double(0);
  np2 = _sh_ljs_bool(_sh_ljs_greater_rjs_inline(shr, &locals.t0, &np3));
  goto L3;
L3:
  ;
  // PhiInst
  // PhiInst
  if(_sh_ljs_get_bool(np2)) goto L5;
  goto L4;

L4:
  ;
  np6 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np6;

L5:
  ;
  locals.t5 = _sh_ljs_add_rjs_inline(shr, &locals.t3, &np4);
  np6 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t5));
  locals.t5 = _sh_ljs_add_rjs_inline(shr, &locals.t1, &np4);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[105] /*length*/, get_read_prop_cache(shUnit) + 17);
  np7 = _sh_ljs_double((double)_sh_to_uint32_double(_sh_ljs_get_double(np6)));
  np7 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np7, &locals.t6));
  if(_sh_ljs_get_bool(np7)) goto L7;
  goto L6;

L6:
  ;
  locals.t6 = _sh_ljs_get_global_object(shr);
  locals.t8 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t6, get_symbols(shUnit)[11] /*Error*/, get_read_prop_cache(shUnit) + 18);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t8, &locals.t8, get_read_prop_cache(shUnit) + 19);
  frame[1] = _sh_ljs_get_string(shr, get_symbols(shUnit)[106] /*Index out of bounds*/);
  frame[4] = locals.t8;
  frame[3] = locals.t8;
  frame[2] = locals.t7;
  locals.t6 = _sh_ljs_call(shr, frame, 1);
  locals.t6 = _sh_ljs_is_object(locals.t6) ? locals.t6 : locals.t7;
  _sh_throw(shr, locals.t6);

L7:
  ;
  np7 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t5));
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[105] /*length*/, get_read_prop_cache(shUnit) + 20);
  np8 = _sh_ljs_double((double)_sh_to_uint32_double(_sh_ljs_get_double(np7)));
  np8 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np8, &locals.t5));
  if(_sh_ljs_get_bool(np8)) goto L9;
  goto L8;

L8:
  ;
  locals.t5 = _sh_ljs_get_global_object(shr);
  locals.t7 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t5, get_symbols(shUnit)[11] /*Error*/, get_read_prop_cache(shUnit) + 21);
  locals.t6 = _sh_ljs_create_this(shr, &locals.t7, &locals.t7, get_read_prop_cache(shUnit) + 22);
  frame[1] = _sh_ljs_get_string(shr, get_symbols(shUnit)[106] /*Index out of bounds*/);
  frame[4] = locals.t7;
  frame[3] = locals.t7;
  frame[2] = locals.t6;
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  locals.t5 = _sh_ljs_is_object(locals.t5) ? locals.t5 : locals.t6;
  _sh_throw(shr, locals.t5);

L9:
  ;
  locals.t5 = _sh_ljs_get_by_val_rjs(shr,&locals.t2, &np7);
  _sh_ljs_put_by_val_numeric_loose_rjs(shr,&locals.t4, np6, &locals.t5);
  np6 = _sh_ljs_double(_sh_ljs_get_double(np4) - _sh_ljs_get_double(np5));
  np6 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np6)));
  np2 = _sh_ljs_bool(_sh_ljs_get_double(np4) > _sh_ljs_get_double(np3));
  np4 = np6;
  goto L3;
L10:
  ;
  // PhiInst
  np2 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np1, &locals.t0));
  if(_sh_ljs_get_bool(np2)) goto L12;
  goto L11;

L11:
  ;
  np2 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np2;

L12:
  ;
  locals.t5 = _sh_ljs_add_rjs_inline(shr, &locals.t3, &np1);
  np2 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t5));
  locals.t5 = _sh_ljs_add_rjs_inline(shr, &locals.t1, &np1);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[105] /*length*/, get_read_prop_cache(shUnit) + 23);
  np3 = _sh_ljs_double((double)_sh_to_uint32_double(_sh_ljs_get_double(np2)));
  np3 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np3, &locals.t6));
  if(_sh_ljs_get_bool(np3)) goto L14;
  goto L13;

L13:
  ;
  locals.t6 = _sh_ljs_get_global_object(shr);
  locals.t8 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t6, get_symbols(shUnit)[11] /*Error*/, get_read_prop_cache(shUnit) + 24);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t8, &locals.t8, get_read_prop_cache(shUnit) + 25);
  frame[1] = _sh_ljs_get_string(shr, get_symbols(shUnit)[106] /*Index out of bounds*/);
  frame[4] = locals.t8;
  frame[3] = locals.t8;
  frame[2] = locals.t7;
  locals.t6 = _sh_ljs_call(shr, frame, 1);
  locals.t6 = _sh_ljs_is_object(locals.t6) ? locals.t6 : locals.t7;
  _sh_throw(shr, locals.t6);

L14:
  ;
  np3 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t5));
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[105] /*length*/, get_read_prop_cache(shUnit) + 26);
  np4 = _sh_ljs_double((double)_sh_to_uint32_double(_sh_ljs_get_double(np3)));
  np4 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np4, &locals.t5));
  if(_sh_ljs_get_bool(np4)) goto L16;
  goto L15;

L15:
  ;
  locals.t5 = _sh_ljs_get_global_object(shr);
  locals.t7 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t5, get_symbols(shUnit)[11] /*Error*/, get_read_prop_cache(shUnit) + 27);
  locals.t6 = _sh_ljs_create_this(shr, &locals.t7, &locals.t7, get_read_prop_cache(shUnit) + 28);
  frame[1] = _sh_ljs_get_string(shr, get_symbols(shUnit)[106] /*Index out of bounds*/);
  frame[4] = locals.t7;
  frame[3] = locals.t7;
  frame[2] = locals.t6;
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  locals.t5 = _sh_ljs_is_object(locals.t5) ? locals.t5 : locals.t6;
  _sh_throw(shr, locals.t5);

L16:
  ;
  locals.t5 = _sh_ljs_get_by_val_rjs(shr,&locals.t2, &np3);
  _sh_ljs_put_by_val_numeric_loose_rjs(shr,&locals.t4, np2, &locals.t5);
  np2 = _sh_ljs_double(_sh_ljs_get_double(np1) + _sh_ljs_get_double(np0));
  np1 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np2)));
  goto L10;}
// examples/reactive_exp/reactive_core_nobigint.js:390:1
static SHLegacyValue _29__M0MPB13StringBuilder13write__objectGRPB5ArrayGiEE(SHRuntime *shr) {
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
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 11);
  locals.head.count =8;
  SHUnit *shUnit = shr->units[unit_index];
  locals.t0 = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_undefined();
  locals.t2 = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_undefined();
  locals.t6 = _sh_ljs_undefined();
  locals.t7 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();
  SHLegacyValue np1 = _sh_ljs_undefined();
  SHLegacyValue np2 = _sh_ljs_undefined();
  SHLegacyValue np3 = _sh_ljs_undefined();
  SHLegacyValue np4 = _sh_ljs_undefined();
  SHLegacyValue np5 = _sh_ljs_undefined();
  SHLegacyValue np6 = _sh_ljs_undefined();

L0:
  ;
  locals.t4 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t0 = _sh_ljs_param(frame, 2);
  locals.t3 = _sh_ljs_load_from_env(locals.t4, 25);
  locals.t1 = _sh_ljs_load_from_env(locals.t4, 7);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 29);
  locals.t0 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 30);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 31);
  locals.t1 = _sh_ljs_new_object_with_parent(shr, &locals.t1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[14] /*buf*/, &locals.t2, get_write_prop_cache(shUnit) + 164);
  np3 = _sh_ljs_double(0);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[47] /*start*/, &np3, get_write_prop_cache(shUnit) + 165);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[48] /*end*/, &locals.t0, get_write_prop_cache(shUnit) + 166);
  locals.t0 = _sh_ljs_create_environment(shr, NULL, 3);
  _sh_ljs_store_to_env(shr, locals.t0,locals.t1, 0);
  np0 = _sh_ljs_undefined();
  _sh_ljs_store_to_env(shr, locals.t0,np0, 1);
  _sh_ljs_store_to_env(shr, locals.t0,np0, 2);
  locals.t2 = _sh_ljs_load_from_env(locals.t4, 6);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 32);
  locals.t2 = _sh_ljs_new_object_with_parent(shr, &locals.t2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[45] /*val*/, &np3, get_write_prop_cache(shUnit) + 167);
  _sh_ljs_store_to_env(shr, locals.t0,locals.t2, 1);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[48] /*end*/, get_read_prop_cache(shUnit) + 33);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[47] /*start*/, get_read_prop_cache(shUnit) + 34);
  locals.t1 = _sh_ljs_sub_rjs_inline(shr, &locals.t2, &locals.t1);
  np1 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t1));
  _sh_ljs_store_to_env(shr, locals.t0,np1, 2);
  np2 = _sh_ljs_bool(_sh_ljs_get_double(np1) > _sh_ljs_get_double(np3));
  if(_sh_ljs_get_bool(np2)) goto L2;
  goto L1;

L1:
  ;
  np1 = _sh_ljs_load_from_env(locals.t4, 28);
  goto L2;
L2:
  ;
  // PhiInst
  locals.t2 = _sh_ljs_param(frame, 1);
  locals.t0 = _sh_ljs_create_closure(shr, &locals.t0, _65__2_, &s_function_info_table[65], shUnit);
  locals.t1 = _sh_ljs_load_from_env(locals.t4, 5);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 35);
  locals.t1 = _sh_ljs_new_object_with_parent(shr, &locals.t1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[49] /*f*/, &locals.t0, get_write_prop_cache(shUnit) + 168);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[50] /*size_hint*/, &np1, get_write_prop_cache(shUnit) + 169);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[0] /*method_0*/, get_read_prop_cache(shUnit) + 36);
  frame[1] = _sh_ljs_get_string(shr, get_symbols(shUnit)[107] /*[*/);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t3;
  frame[2] = locals.t2;
  locals.t0 = _sh_ljs_call(shr, frame, 2);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[49] /*f*/, get_read_prop_cache(shUnit) + 37);
  frame[5] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t6 = _sh_ljs_call(shr, frame, 0);
  locals.t0 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[50] /*size_hint*/, get_read_prop_cache(shUnit) + 38);
  np1 = _sh_ljs_bool(locals.t6.raw == np0.raw);
  if(_sh_ljs_get_bool(np1)) goto L8;
  goto L3;

L3:
  ;
  np2 = _sh_ljs_bool(locals.t0.raw == np0.raw);
  if(_sh_ljs_get_bool(np2)) goto L9;
  goto L4;

L4:
  ;
  np2 = _sh_ljs_bool(_sh_ljs_greater_rjs_inline(shr, &locals.t0, &np3));
  if(_sh_ljs_get_bool(np2)) goto L6;
  goto L5;

L5:
  ;
  np2 = _sh_ljs_load_from_env(locals.t4, 26);
  goto L7;
L6:
  ;
  np4 = _sh_ljs_double(1);
  np4 = _sh_ljs_sub_rjs_inline(shr, &locals.t0, &np4);
  np2 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np4)));
  goto L7;
L7:
  ;
  // PhiInst
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[50] /*size_hint*/, &np2, get_write_prop_cache(shUnit) + 170);
  goto L9;
L8:
  ;
  np2 = _sh_ljs_load_from_env(locals.t4, 27);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[50] /*size_hint*/, &np2, get_write_prop_cache(shUnit) + 171);
  goto L9;
L9:
  ;
  if(_sh_ljs_get_bool(np1)) goto L24;
  goto L10;

L10:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[0] /*method_0*/, get_read_prop_cache(shUnit) + 39);
  locals.t0 = _sh_ljs_load_from_env(locals.t4, 3);
  np1 = _sh_ljs_bool(_sh_ljs_typeof_is(locals.t0, 128));
  if(_sh_ljs_get_bool(np1)) goto L12;
  goto L11;

L11:
  ;
  locals.t0 = _sh_ljs_get_string(shr, get_symbols(shUnit)[108] /*Trying to call a non...*/);
  _sh_throw_type_error(shr, &locals.t0);

L12:
  ;
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[109] /*toString*/, get_read_prop_cache(shUnit) + 40);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t6;
  frame[2] = _sh_ljs_double(10);
  frame[1] = _sh_ljs_call(shr, frame, 1);
  frame[5] = _sh_ljs_undefined();
  frame[4] = locals.t5;
  frame[3] = locals.t3;
  frame[2] = locals.t2;
  locals.t0 = _sh_ljs_call(shr, frame, 2);
  locals.t0 = _sh_ljs_get_string(shr, get_symbols(shUnit)[110] /*, */);
  np1 = _sh_ljs_double(1);
  goto L13;
L13:
  ;
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[49] /*f*/, get_read_prop_cache(shUnit) + 41);
  frame[5] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t7 = _sh_ljs_call(shr, frame, 0);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[50] /*size_hint*/, get_read_prop_cache(shUnit) + 42);
  np4 = _sh_ljs_bool(locals.t7.raw == np0.raw);
  if(_sh_ljs_get_bool(np4)) goto L19;
  goto L14;

L14:
  ;
  np5 = _sh_ljs_bool(locals.t5.raw == np0.raw);
  if(_sh_ljs_get_bool(np5)) goto L20;
  goto L15;

L15:
  ;
  np5 = _sh_ljs_bool(_sh_ljs_greater_rjs_inline(shr, &locals.t5, &np3));
  if(_sh_ljs_get_bool(np5)) goto L17;
  goto L16;

L16:
  ;
  np5 = _sh_ljs_load_from_env(locals.t4, 26);
  goto L18;
L17:
  ;
  np6 = _sh_ljs_sub_rjs_inline(shr, &locals.t5, &np1);
  np5 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np6)));
  goto L18;
L18:
  ;
  // PhiInst
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[50] /*size_hint*/, &np5, get_write_prop_cache(shUnit) + 172);
  goto L20;
L19:
  ;
  np5 = _sh_ljs_load_from_env(locals.t4, 27);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[50] /*size_hint*/, &np5, get_write_prop_cache(shUnit) + 173);
  goto L20;
L20:
  ;
  if(_sh_ljs_get_bool(np4)) goto L24;
  goto L21;

L21:
  ;
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[0] /*method_0*/, get_read_prop_cache(shUnit) + 43);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t3;
  frame[2] = locals.t2;
  frame[1] = locals.t0;
  locals.t5 = _sh_ljs_call(shr, frame, 2);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[0] /*method_0*/, get_read_prop_cache(shUnit) + 44);
  locals.t5 = _sh_ljs_load_from_env(locals.t4, 3);
  np4 = _sh_ljs_bool(_sh_ljs_typeof_is(locals.t5, 128));
  if(_sh_ljs_get_bool(np4)) goto L23;
  goto L22;

L22:
  ;
  locals.t5 = _sh_ljs_get_string(shr, get_symbols(shUnit)[108] /*Trying to call a non...*/);
  _sh_throw_type_error(shr, &locals.t5);

L23:
  ;
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[109] /*toString*/, get_read_prop_cache(shUnit) + 45);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t7;
  frame[2] = _sh_ljs_double(10);
  frame[1] = _sh_ljs_call(shr, frame, 1);
  frame[5] = _sh_ljs_undefined();
  frame[4] = locals.t6;
  frame[3] = locals.t3;
  frame[2] = locals.t2;
  locals.t5 = _sh_ljs_call(shr, frame, 2);
  goto L13;
L24:
  ;
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[0] /*method_0*/, get_read_prop_cache(shUnit) + 46);
  frame[1] = _sh_ljs_get_string(shr, get_symbols(shUnit)[111] /*]*/);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t3;
  frame[2] = locals.t2;
  locals.t0 = _sh_ljs_call(shr, frame, 2);
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:522:1
static SHLegacyValue _30__M0IPB13StringBuilderPB6Logger11write__char(SHRuntime *shr) {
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
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 11);
  locals.head.count =6;
  SHUnit *shUnit = shr->units[unit_index];
  locals.t0 = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_undefined();
  locals.t2 = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();

L0:
  ;
  locals.t1 = _sh_ljs_param(frame, 1);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 47);
  locals.t0 = _sh_ljs_get_global_object(shr);
  locals.t5 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[112] /*String*/, get_read_prop_cache(shUnit) + 48);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[113] /*fromCodePoint*/, get_read_prop_cache(shUnit) + 49);
  np0 = _sh_ljs_undefined();
  frame[2] = _sh_ljs_param(frame, 2);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t5;
  frame[1] = _sh_ljs_call(shr, frame, 1);
  locals.t0 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[114] /*HermesInternal*/, get_read_prop_cache(shUnit) + 50);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[115] /*concat*/, get_read_prop_cache(shUnit) + 51);
  frame[3] = _sh_ljs_get_string(shr, get_symbols(shUnit)[10] /**/);
  frame[5] = _sh_ljs_undefined();
  frame[2] = locals.t4;
  locals.t0 = _sh_ljs_call(shr, frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[45] /*val*/, &locals.t0, get_write_prop_cache(shUnit) + 174);
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:525:1
static SHLegacyValue _31__M0IPB13StringBuilderPB6Logger13write__string(SHRuntime *shr) {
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

L0:
  ;
  locals.t1 = _sh_ljs_param(frame, 1);
  frame[2] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 52);
  locals.t0 = _sh_ljs_get_global_object(shr);
  locals.t0 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[114] /*HermesInternal*/, get_read_prop_cache(shUnit) + 53);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[115] /*concat*/, get_read_prop_cache(shUnit) + 54);
  frame[3] = _sh_ljs_get_string(shr, get_symbols(shUnit)[10] /**/);
  np0 = _sh_ljs_undefined();
  frame[1] = _sh_ljs_param(frame, 2);
  frame[5] = _sh_ljs_undefined();
  locals.t0 = _sh_ljs_call(shr, frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[45] /*val*/, &locals.t0, get_write_prop_cache(shUnit) + 175);
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:543:1
static SHLegacyValue _32__M0IP016_24default__implPB6Logger28write__string__interpolationGRPB13StringBuilderE(SHRuntime *shr) {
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

L0:
  ;
  locals.t0 = _sh_ljs_param(frame, 2);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[7] /*method_table*/, get_read_prop_cache(shUnit) + 55);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[0] /*method_0*/, get_read_prop_cache(shUnit) + 56);
  frame[2] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[6] /*self*/, get_read_prop_cache(shUnit) + 57);
  locals.t0 = _sh_ljs_new_object_with_buffer(shr, shUnit, 1, 1);
  locals.t4 = _sh_ljs_param(frame, 1);
  _sh_prstore(shr, &locals.t0, 0, &locals.t4);
  locals.t4 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t4 = _sh_ljs_load_from_env(locals.t4, 25);
  _sh_prstore(shr, &locals.t0, 1, &locals.t4);
  np0 = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t3;
  frame[1] = locals.t0;
  locals.t0 = _sh_ljs_call(shr, frame, 2);
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:546:1
static SHLegacyValue _33__M0IP016_24default__implPB6Logger5writeGRPB13StringBuilderE(SHRuntime *shr) {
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

L0:
  ;
  locals.t0 = _sh_ljs_param(frame, 2);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[7] /*method_table*/, get_read_prop_cache(shUnit) + 58);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[0] /*method_0*/, get_read_prop_cache(shUnit) + 59);
  frame[2] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[6] /*self*/, get_read_prop_cache(shUnit) + 60);
  locals.t0 = _sh_ljs_new_object_with_buffer(shr, shUnit, 1, 1);
  locals.t4 = _sh_ljs_param(frame, 1);
  _sh_prstore(shr, &locals.t0, 0, &locals.t4);
  locals.t4 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t4 = _sh_ljs_load_from_env(locals.t4, 25);
  _sh_prstore(shr, &locals.t0, 1, &locals.t4);
  np0 = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t3;
  frame[1] = locals.t0;
  locals.t0 = _sh_ljs_call(shr, frame, 2);
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:603:1
static SHLegacyValue _34__M0IP016_24default__implPB6Logger16write__substringGRPB13StringBuilderE(SHRuntime *shr) {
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
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 11);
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

L0:
  ;
  locals.t3 = _sh_ljs_param(frame, 2);
  locals.t4 = _sh_ljs_param(frame, 3);
  locals.t0 = _sh_ljs_param(frame, 4);
  locals.t0 = _sh_ljs_add_rjs_inline(shr, &locals.t4, &locals.t0);
  np1 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t0));
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[105] /*length*/, get_read_prop_cache(shUnit) + 61);
  locals.t0 = _sh_ljs_double(0);
  np0 = _sh_ljs_bool(_sh_ljs_less_equal_rjs_inline(shr, &locals.t4, &locals.t0));
  locals.t2 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np0)) goto L9;
  goto L1;

L1:
  ;
  np0 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t4, &locals.t1));
  locals.t2 = locals.t1;
  if(_sh_ljs_get_bool(np0)) goto L9;
  goto L2;

L2:
  ;
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[116] /*charCodeAt*/, get_read_prop_cache(shUnit) + 62);
  np3 = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t3;
  frame[2] = locals.t4;
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  np0 = _sh_ljs_double(56320);
  np2 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t5, &np0));
  np0 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np2)) goto L3;
  goto L7;

L3:
  ;
  np2 = _sh_ljs_double(57343);
  np2 = _sh_ljs_bool(_sh_ljs_less_equal_rjs_inline(shr, &locals.t5, &np2));
  np0 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np2)) goto L4;
  goto L7;

L4:
  ;
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[116] /*charCodeAt*/, get_read_prop_cache(shUnit) + 63);
  np2 = _sh_ljs_double(1);
  np2 = _sh_ljs_sub_rjs_inline(shr, &locals.t4, &np2);
  frame[2] = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np2)));
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t3;
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  np2 = _sh_ljs_double(55296);
  np2 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t5, &np2));
  if(_sh_ljs_get_bool(np2)) goto L5;
  goto L6;

L5:
  ;
  np3 = _sh_ljs_double(56319);
  np2 = _sh_ljs_bool(_sh_ljs_less_equal_rjs_inline(shr, &locals.t5, &np3));
  goto L6;
L6:
  ;
  // PhiInst
  np0 = np2;
  goto L7;
L7:
  ;
  // PhiInst
  locals.t2 = locals.t4;
  if(_sh_ljs_get_bool(np0)) goto L8;
  goto L9;

L8:
  ;
  np0 = _sh_ljs_double(1);
  locals.t4 = _sh_ljs_add_rjs_inline(shr, &locals.t4, &np0);
  locals.t2 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t4));
  goto L9;
L9:
  ;
  // PhiInst
  np0 = _sh_ljs_bool(_sh_ljs_get_double(np1) <= _sh_ljs_get_double(locals.t0));
  locals.t0 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np0)) goto L18;
  goto L10;

L10:
  ;
  np0 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &np1, &locals.t1));
  locals.t0 = locals.t1;
  if(_sh_ljs_get_bool(np0)) goto L18;
  goto L11;

L11:
  ;
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[116] /*charCodeAt*/, get_read_prop_cache(shUnit) + 64);
  np3 = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t3;
  frame[2] = np1;
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  np0 = _sh_ljs_double(56320);
  np2 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t1, &np0));
  np0 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np2)) goto L12;
  goto L16;

L12:
  ;
  np2 = _sh_ljs_double(57343);
  np2 = _sh_ljs_bool(_sh_ljs_less_equal_rjs_inline(shr, &locals.t1, &np2));
  np0 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np2)) goto L13;
  goto L16;

L13:
  ;
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[116] /*charCodeAt*/, get_read_prop_cache(shUnit) + 65);
  np2 = _sh_ljs_double(1);
  np2 = _sh_ljs_double(_sh_ljs_get_double(np1) - _sh_ljs_get_double(np2));
  frame[2] = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np2)));
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t3;
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  np2 = _sh_ljs_double(55296);
  np2 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t1, &np2));
  if(_sh_ljs_get_bool(np2)) goto L14;
  goto L15;

L14:
  ;
  np3 = _sh_ljs_double(56319);
  np2 = _sh_ljs_bool(_sh_ljs_less_equal_rjs_inline(shr, &locals.t1, &np3));
  goto L15;
L15:
  ;
  // PhiInst
  np0 = np2;
  goto L16;
L16:
  ;
  // PhiInst
  locals.t0 = np1;
  if(_sh_ljs_get_bool(np0)) goto L17;
  goto L18;

L17:
  ;
  np0 = _sh_ljs_double(1);
  np0 = _sh_ljs_double(_sh_ljs_get_double(np1) - _sh_ljs_get_double(np0));
  locals.t0 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np0)));
  goto L18;
L18:
  ;
  // PhiInst
  locals.t1 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  np0 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t0));
  locals.t1 = _sh_ljs_load_from_env(locals.t1, 2);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 66);
  locals.t1 = _sh_ljs_new_object_with_parent(shr, &locals.t1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[46] /*str*/, &locals.t3, get_write_prop_cache(shUnit) + 176);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[47] /*start*/, &locals.t2, get_write_prop_cache(shUnit) + 177);
  if(_sh_ljs_get_bool(np0)) goto L20;
  goto L19;

L19:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[48] /*end*/, &locals.t0, get_write_prop_cache(shUnit) + 178);
  locals.t0 = locals.t1;
  goto L21;
L20:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[48] /*end*/, &locals.t2, get_write_prop_cache(shUnit) + 179);
  locals.t0 = locals.t1;
  goto L21;
L21:
  ;
  // PhiInst
  locals.t1 = _sh_ljs_param(frame, 1);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 67);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[46] /*str*/, get_read_prop_cache(shUnit) + 68);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[117] /*substring*/, get_read_prop_cache(shUnit) + 69);
  frame[2] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[47] /*start*/, get_read_prop_cache(shUnit) + 70);
  frame[1] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[48] /*end*/, get_read_prop_cache(shUnit) + 71);
  np0 = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t5;
  frame[1] = _sh_ljs_call(shr, frame, 2);
  locals.t0 = _sh_ljs_get_global_object(shr);
  locals.t0 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[114] /*HermesInternal*/, get_read_prop_cache(shUnit) + 72);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[115] /*concat*/, get_read_prop_cache(shUnit) + 73);
  frame[3] = _sh_ljs_get_string(shr, get_symbols(shUnit)[10] /**/);
  frame[5] = _sh_ljs_undefined();
  frame[2] = locals.t4;
  locals.t0 = _sh_ljs_call(shr, frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[45] /*val*/, &locals.t0, get_write_prop_cache(shUnit) + 180);
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:686:1
static SHLegacyValue _35__M0IPB13StringBuilderPB6Logger11write__view(SHRuntime *shr) {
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
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 11);
  locals.head.count =6;
  SHUnit *shUnit = shr->units[unit_index];
  locals.t0 = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_undefined();
  locals.t2 = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();

L0:
  ;
  locals.t1 = _sh_ljs_param(frame, 1);
  locals.t0 = _sh_ljs_param(frame, 2);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 74);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[46] /*str*/, get_read_prop_cache(shUnit) + 75);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[117] /*substring*/, get_read_prop_cache(shUnit) + 76);
  frame[2] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[47] /*start*/, get_read_prop_cache(shUnit) + 77);
  frame[1] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[48] /*end*/, get_read_prop_cache(shUnit) + 78);
  np0 = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t5;
  frame[1] = _sh_ljs_call(shr, frame, 2);
  locals.t0 = _sh_ljs_get_global_object(shr);
  locals.t0 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[114] /*HermesInternal*/, get_read_prop_cache(shUnit) + 79);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[115] /*concat*/, get_read_prop_cache(shUnit) + 80);
  frame[3] = _sh_ljs_get_string(shr, get_symbols(shUnit)[10] /**/);
  frame[5] = _sh_ljs_undefined();
  frame[2] = locals.t4;
  locals.t0 = _sh_ljs_call(shr, frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[45] /*val*/, &locals.t0, get_write_prop_cache(shUnit) + 181);
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:757:1
static SHLegacyValue _36__M0MPC15array5Array4pushGUiiEE(SHRuntime *shr) {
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
    SHLegacyValue t11;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 11);
  locals.head.count =12;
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
  locals.t11 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();
  SHLegacyValue np1 = _sh_ljs_undefined();
  SHLegacyValue np2 = _sh_ljs_undefined();
  SHLegacyValue np3 = _sh_ljs_undefined();
  SHLegacyValue np4 = _sh_ljs_undefined();
  SHLegacyValue np5 = _sh_ljs_undefined();
  SHLegacyValue np6 = _sh_ljs_undefined();

L0:
  ;
  locals.t4 = _sh_ljs_param(frame, 1);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 81);
  locals.t0 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 82);
  locals.t0 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[105] /*length*/, get_read_prop_cache(shUnit) + 83);
  np0 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t1, locals.t0));
  if(_sh_ljs_get_bool(np0)) goto L1;
  goto L30;

L1:
  ;
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 84);
  np3 = _sh_ljs_double(1);
  locals.t1 = _sh_ljs_add_rjs_inline(shr, &locals.t1, &np3);
  np5 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t1));
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 85);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[105] /*length*/, get_read_prop_cache(shUnit) + 86);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 87);
  np0 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np5, &locals.t1));
  if(_sh_ljs_get_bool(np0)) goto L36;
  goto L2;

L2:
  ;
  np2 = _sh_ljs_double(0);
  np0 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t2, np2));
  locals.t1 = _sh_ljs_double(8);
  if(_sh_ljs_get_bool(np0)) goto L4;
  goto L3;

L3:
  ;
  locals.t1 = locals.t2;
  goto L4;
L4:
  ;
  // PhiInst
  locals.t3 = _sh_ljs_get_global_object(shr);
  np0 = _sh_ljs_undefined();
  goto L5;
L5:
  ;
  // PhiInst
  np1 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t1, &np5));
  locals.t7 = locals.t1;
  if(_sh_ljs_get_bool(np1)) goto L6;
  goto L7;

L6:
  ;
  locals.t5 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t3, get_symbols(shUnit)[118] /*Math*/, get_read_prop_cache(shUnit) + 88);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[119] /*imul*/, get_read_prop_cache(shUnit) + 89);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t5;
  frame[2] = locals.t1;
  frame[1] = _sh_ljs_double(2);
  locals.t2 = _sh_ljs_call(shr, frame, 2);
  np6 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t2));
  np1 = _sh_ljs_bool(_sh_ljs_less_equal_rjs_inline(shr, &np6, &locals.t1));
  locals.t1 = np6;
  locals.t7 = np5;
  if(_sh_ljs_get_bool(np1)) goto L7;
  goto L5;

L7:
  ;
  // PhiInst
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 90);
  locals.t1 = _sh_ljs_new_array(shr, 0);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[14] /*buf*/, &locals.t1, get_write_prop_cache(shUnit) + 182);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 91);
  np1 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t1, &locals.t7));
  locals.t5 = locals.t7;
  if(_sh_ljs_get_bool(np1)) goto L8;
  goto L9;

L8:
  ;
  locals.t5 = locals.t1;
  goto L9;
L9:
  ;
  // PhiInst
  np4 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t7, &np2));
  np1 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np4)) goto L10;
  goto L15;

L10:
  ;
  np6 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t5, &np2));
  np4 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np6)) goto L11;
  goto L14;

L11:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[105] /*length*/, get_read_prop_cache(shUnit) + 92);
  locals.t1 = _sh_ljs_sub_rjs_inline(shr, &locals.t1, &locals.t5);
  np6 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t1));
  np6 = _sh_ljs_bool(_sh_ljs_get_double(np2) <= _sh_ljs_get_double(np6));
  np5 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np6)) goto L12;
  goto L13;

L12:
  ;
  locals.t1 = _sh_ljs_sub_rjs_inline(shr, &locals.t7, &locals.t5);
  np6 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t1));
  np5 = _sh_ljs_bool(_sh_ljs_get_double(np2) <= _sh_ljs_get_double(np6));
  goto L13;
L13:
  ;
  // PhiInst
  np4 = np5;
  goto L14;
L14:
  ;
  // PhiInst
  np1 = np4;
  goto L15;
L15:
  ;
  // PhiInst
  if(_sh_ljs_get_bool(np1)) goto L27;
  goto L16;

L16:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 1);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 93);
  locals.t1 = _sh_ljs_new_object_with_parent(shr, &locals.t1);
  locals.t11 = _sh_ljs_get_string(shr, get_symbols(shUnit)[10] /**/);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[45] /*val*/, &locals.t11, get_write_prop_cache(shUnit) + 183);
  frame[2] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 94);
  locals.t6 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t3, get_symbols(shUnit)[114] /*HermesInternal*/, get_read_prop_cache(shUnit) + 95);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[115] /*concat*/, get_read_prop_cache(shUnit) + 96);
  frame[1] = _sh_ljs_get_string(shr, get_symbols(shUnit)[120] /*bounds check failed:...*/);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t11;
  locals.t6 = _sh_ljs_call(shr, frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[45] /*val*/, &locals.t6, get_write_prop_cache(shUnit) + 184);
  locals.t9 = _sh_ljs_load_from_env(locals.t0, 25);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[0] /*method_0*/, get_read_prop_cache(shUnit) + 97);
  locals.t6 = _sh_ljs_load_from_env(locals.t0, 3);
  np4 = _sh_ljs_bool(_sh_ljs_typeof_is(locals.t6, 128));
  if(_sh_ljs_get_bool(np4)) goto L18;
  goto L17;

L17:
  ;
  locals.t6 = _sh_ljs_get_string(shr, get_symbols(shUnit)[108] /*Trying to call a non...*/);
  _sh_throw_type_error(shr, &locals.t6);

L18:
  ;
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[109] /*toString*/, get_read_prop_cache(shUnit) + 98);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t7;
  frame[2] = _sh_ljs_double(10);
  frame[1] = _sh_ljs_call(shr, frame, 1);
  frame[5] = _sh_ljs_undefined();
  frame[4] = locals.t8;
  frame[3] = locals.t9;
  frame[2] = locals.t1;
  locals.t6 = _sh_ljs_call(shr, frame, 2);
  frame[2] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 99);
  locals.t6 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t3, get_symbols(shUnit)[114] /*HermesInternal*/, get_read_prop_cache(shUnit) + 100);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[115] /*concat*/, get_read_prop_cache(shUnit) + 101);
  frame[1] = _sh_ljs_get_string(shr, get_symbols(shUnit)[121] /*, src_offset = */);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t11;
  locals.t6 = _sh_ljs_call(shr, frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[45] /*val*/, &locals.t6, get_write_prop_cache(shUnit) + 185);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[0] /*method_0*/, get_read_prop_cache(shUnit) + 102);
  if(_sh_ljs_get_bool(np4)) goto L20;
  goto L19;

L19:
  ;
  locals.t6 = _sh_ljs_get_string(shr, get_symbols(shUnit)[108] /*Trying to call a non...*/);
  _sh_throw_type_error(shr, &locals.t6);

L20:
  ;
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&np2,get_symbols(shUnit)[109] /*toString*/, get_read_prop_cache(shUnit) + 103);
  frame[5] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_double(0);
  frame[2] = _sh_ljs_double(10);
  frame[1] = _sh_ljs_call(shr, frame, 1);
  frame[5] = _sh_ljs_undefined();
  frame[4] = locals.t8;
  frame[3] = locals.t9;
  frame[2] = locals.t1;
  locals.t6 = _sh_ljs_call(shr, frame, 2);
  frame[2] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 104);
  locals.t6 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t3, get_symbols(shUnit)[114] /*HermesInternal*/, get_read_prop_cache(shUnit) + 105);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[115] /*concat*/, get_read_prop_cache(shUnit) + 106);
  frame[1] = _sh_ljs_get_string(shr, get_symbols(shUnit)[122] /*, dst_offset = */);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t11;
  locals.t6 = _sh_ljs_call(shr, frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[45] /*val*/, &locals.t6, get_write_prop_cache(shUnit) + 186);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[0] /*method_0*/, get_read_prop_cache(shUnit) + 107);
  if(_sh_ljs_get_bool(np4)) goto L22;
  goto L21;

L21:
  ;
  locals.t6 = _sh_ljs_get_string(shr, get_symbols(shUnit)[108] /*Trying to call a non...*/);
  _sh_throw_type_error(shr, &locals.t6);

L22:
  ;
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&np2,get_symbols(shUnit)[109] /*toString*/, get_read_prop_cache(shUnit) + 108);
  frame[5] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_double(0);
  frame[2] = _sh_ljs_double(10);
  frame[1] = _sh_ljs_call(shr, frame, 1);
  frame[5] = _sh_ljs_undefined();
  frame[4] = locals.t8;
  frame[3] = locals.t9;
  frame[2] = locals.t1;
  locals.t6 = _sh_ljs_call(shr, frame, 2);
  frame[2] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 109);
  locals.t6 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t3, get_symbols(shUnit)[114] /*HermesInternal*/, get_read_prop_cache(shUnit) + 110);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[115] /*concat*/, get_read_prop_cache(shUnit) + 111);
  frame[1] = _sh_ljs_get_string(shr, get_symbols(shUnit)[123] /*, len = */);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t11;
  locals.t6 = _sh_ljs_call(shr, frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[45] /*val*/, &locals.t6, get_write_prop_cache(shUnit) + 187);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[0] /*method_0*/, get_read_prop_cache(shUnit) + 112);
  if(_sh_ljs_get_bool(np4)) goto L24;
  goto L23;

L23:
  ;
  locals.t6 = _sh_ljs_get_string(shr, get_symbols(shUnit)[108] /*Trying to call a non...*/);
  _sh_throw_type_error(shr, &locals.t6);

L24:
  ;
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[109] /*toString*/, get_read_prop_cache(shUnit) + 113);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t5;
  frame[2] = _sh_ljs_double(10);
  frame[1] = _sh_ljs_call(shr, frame, 1);
  frame[5] = _sh_ljs_undefined();
  frame[4] = locals.t8;
  frame[3] = locals.t9;
  frame[2] = locals.t1;
  locals.t6 = _sh_ljs_call(shr, frame, 2);
  frame[2] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 114);
  locals.t6 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t3, get_symbols(shUnit)[114] /*HermesInternal*/, get_read_prop_cache(shUnit) + 115);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[115] /*concat*/, get_read_prop_cache(shUnit) + 116);
  frame[1] = _sh_ljs_get_string(shr, get_symbols(shUnit)[124] /*, src.length = */);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t11;
  locals.t6 = _sh_ljs_call(shr, frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[45] /*val*/, &locals.t6, get_write_prop_cache(shUnit) + 188);
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[105] /*length*/, get_read_prop_cache(shUnit) + 117);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[0] /*method_0*/, get_read_prop_cache(shUnit) + 118);
  if(_sh_ljs_get_bool(np4)) goto L26;
  goto L25;

L25:
  ;
  locals.t6 = _sh_ljs_get_string(shr, get_symbols(shUnit)[108] /*Trying to call a non...*/);
  _sh_throw_type_error(shr, &locals.t6);

L26:
  ;
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t10,get_symbols(shUnit)[109] /*toString*/, get_read_prop_cache(shUnit) + 119);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t10;
  frame[2] = _sh_ljs_double(10);
  frame[1] = _sh_ljs_call(shr, frame, 1);
  frame[5] = _sh_ljs_undefined();
  frame[4] = locals.t8;
  frame[3] = locals.t9;
  frame[2] = locals.t1;
  locals.t6 = _sh_ljs_call(shr, frame, 2);
  frame[2] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 120);
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t8 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 121);
  frame[5] = locals.t1;
  frame[4] = locals.t1;
  frame[3] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L27:
  ;
  locals.t1 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t3, get_symbols(shUnit)[125] /*Array*/, get_read_prop_cache(shUnit) + 122);
  locals.t6 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 123);
  frame[5] = locals.t1;
  frame[4] = locals.t1;
  frame[3] = locals.t6;
  frame[2] = locals.t7;
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  locals.t1 = _sh_ljs_is_object(locals.t1) ? locals.t1 : locals.t6;
  np0 = _sh_ljs_sub_rjs_inline(shr, &locals.t5, &np3);
  np1 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np0)));
  np0 = _sh_ljs_bool(_sh_ljs_greater_rjs_inline(shr, &locals.t5, &np2));
  goto L28;
L28:
  ;
  // PhiInst
  // PhiInst
  if(_sh_ljs_get_bool(np0)) goto L31;
  goto L29;

L29:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[14] /*buf*/, &locals.t1, get_write_prop_cache(shUnit) + 189);
  goto L30;
L30:
  ;
  locals.t7 = _sh_ljs_param(frame, 2);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 124);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 125);
  _sh_ljs_put_by_val_loose_rjs(shr,&locals.t6, &locals.t5, &locals.t7);
  np4 = _sh_ljs_double(1);
  locals.t5 = _sh_ljs_add_rjs_inline(shr, &locals.t5, &np4);
  np4 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t5));
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[15] /*len*/, &np4, get_write_prop_cache(shUnit) + 190);
  np4 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np4;

L31:
  ;
  np4 = _sh_ljs_double(_sh_ljs_get_double(np2) + _sh_ljs_get_double(np1));
  np4 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np4)));
  np5 = _sh_ljs_double((double)_sh_to_uint32_double(_sh_ljs_get_double(np4)));
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[105] /*length*/, get_read_prop_cache(shUnit) + 126);
  np6 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np5, &locals.t5));
  if(_sh_ljs_get_bool(np6)) goto L33;
  goto L32;

L32:
  ;
  locals.t7 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t3, get_symbols(shUnit)[11] /*Error*/, get_read_prop_cache(shUnit) + 127);
  locals.t6 = _sh_ljs_create_this(shr, &locals.t7, &locals.t7, get_read_prop_cache(shUnit) + 128);
  frame[2] = _sh_ljs_get_string(shr, get_symbols(shUnit)[106] /*Index out of bounds*/);
  frame[5] = locals.t7;
  frame[4] = locals.t7;
  frame[3] = locals.t6;
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  locals.t5 = _sh_ljs_is_object(locals.t5) ? locals.t5 : locals.t6;
  _sh_throw(shr, locals.t5);

L33:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[105] /*length*/, get_read_prop_cache(shUnit) + 129);
  np5 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np5, &locals.t5));
  if(_sh_ljs_get_bool(np5)) goto L35;
  goto L34;

L34:
  ;
  locals.t7 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t3, get_symbols(shUnit)[11] /*Error*/, get_read_prop_cache(shUnit) + 130);
  locals.t6 = _sh_ljs_create_this(shr, &locals.t7, &locals.t7, get_read_prop_cache(shUnit) + 131);
  frame[2] = _sh_ljs_get_string(shr, get_symbols(shUnit)[106] /*Index out of bounds*/);
  frame[5] = locals.t7;
  frame[4] = locals.t7;
  frame[3] = locals.t6;
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  locals.t5 = _sh_ljs_is_object(locals.t5) ? locals.t5 : locals.t6;
  _sh_throw(shr, locals.t5);

L35:
  ;
  locals.t5 = _sh_ljs_get_by_val_rjs(shr,&locals.t2, &np4);
  _sh_ljs_put_by_val_numeric_loose_rjs(shr,&locals.t1, np4, &locals.t5);
  np4 = _sh_ljs_double(_sh_ljs_get_double(np1) - _sh_ljs_get_double(np3));
  np4 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np4)));
  np0 = _sh_ljs_bool(_sh_ljs_get_double(np1) > _sh_ljs_get_double(np2));
  np1 = np4;
  goto L28;
L36:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t0 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 132);
  frame[2] = _sh_ljs_get_string(shr, get_symbols(shUnit)[126] /*Array capacity overf...*/);
  frame[3] = _sh_ljs_undefined();
  frame[5] = locals.t1;
  frame[4] = locals.t1;
  locals.t0 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t0);
}
// examples/reactive_exp/reactive_core_nobigint.js:765:1
static SHLegacyValue _37__M0MPC15array5Array4pushGiE(SHRuntime *shr) {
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
    SHLegacyValue t11;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 14);
  locals.head.count =12;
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
  locals.t11 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();
  SHLegacyValue np1 = _sh_ljs_undefined();
  SHLegacyValue np2 = _sh_ljs_undefined();
  SHLegacyValue np3 = _sh_ljs_undefined();
  SHLegacyValue np4 = _sh_ljs_undefined();
  SHLegacyValue np5 = _sh_ljs_undefined();

L0:
  ;
  locals.t1 = _sh_ljs_param(frame, 1);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 133);
  locals.t0 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 134);
  locals.t0 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[105] /*length*/, get_read_prop_cache(shUnit) + 135);
  np0 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t2, locals.t0));
  if(_sh_ljs_get_bool(np0)) goto L1;
  goto L28;

L1:
  ;
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 136);
  np0 = _sh_ljs_double(1);
  locals.t2 = _sh_ljs_add_rjs_inline(shr, &locals.t2, &np0);
  np4 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t2));
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 137);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[105] /*length*/, get_read_prop_cache(shUnit) + 138);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 139);
  np0 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np4, &locals.t3));
  if(_sh_ljs_get_bool(np0)) goto L29;
  goto L2;

L2:
  ;
  np1 = _sh_ljs_double(0);
  np0 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t2, np1));
  locals.t3 = _sh_ljs_double(8);
  if(_sh_ljs_get_bool(np0)) goto L4;
  goto L3;

L3:
  ;
  locals.t3 = locals.t2;
  goto L4;
L4:
  ;
  // PhiInst
  locals.t2 = _sh_ljs_get_global_object(shr);
  np0 = _sh_ljs_undefined();
  goto L5;
L5:
  ;
  // PhiInst
  np2 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t3, &np4));
  locals.t6 = locals.t3;
  if(_sh_ljs_get_bool(np2)) goto L6;
  goto L7;

L6:
  ;
  locals.t5 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t2, get_symbols(shUnit)[118] /*Math*/, get_read_prop_cache(shUnit) + 140);
  frame[7] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[119] /*imul*/, get_read_prop_cache(shUnit) + 141);
  frame[8] = _sh_ljs_undefined();
  frame[6] = locals.t5;
  frame[5] = locals.t3;
  frame[4] = _sh_ljs_double(2);
  locals.t4 = _sh_ljs_call(shr, frame, 2);
  np5 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t4));
  np2 = _sh_ljs_bool(_sh_ljs_less_equal_rjs_inline(shr, &np5, &locals.t3));
  locals.t3 = np5;
  locals.t6 = np4;
  if(_sh_ljs_get_bool(np2)) goto L7;
  goto L5;

L7:
  ;
  // PhiInst
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 142);
  locals.t3 = _sh_ljs_new_array(shr, 0);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[14] /*buf*/, &locals.t3, get_write_prop_cache(shUnit) + 191);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 143);
  np2 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t3, &locals.t6));
  locals.t4 = locals.t6;
  if(_sh_ljs_get_bool(np2)) goto L8;
  goto L9;

L8:
  ;
  locals.t4 = locals.t3;
  goto L9;
L9:
  ;
  // PhiInst
  np3 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t6, &np1));
  np2 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np3)) goto L10;
  goto L15;

L10:
  ;
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t4, &np1));
  np3 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np5)) goto L11;
  goto L14;

L11:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[105] /*length*/, get_read_prop_cache(shUnit) + 144);
  locals.t3 = _sh_ljs_sub_rjs_inline(shr, &locals.t3, &locals.t4);
  np5 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t3));
  np5 = _sh_ljs_bool(_sh_ljs_get_double(np1) <= _sh_ljs_get_double(np5));
  np4 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np5)) goto L12;
  goto L13;

L12:
  ;
  locals.t3 = _sh_ljs_sub_rjs_inline(shr, &locals.t6, &locals.t4);
  np5 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t3));
  np4 = _sh_ljs_bool(_sh_ljs_get_double(np1) <= _sh_ljs_get_double(np5));
  goto L13;
L13:
  ;
  // PhiInst
  np3 = np4;
  goto L14;
L14:
  ;
  // PhiInst
  np2 = np3;
  goto L15;
L15:
  ;
  // PhiInst
  if(_sh_ljs_get_bool(np2)) goto L27;
  goto L16;

L16:
  ;
  locals.t3 = _sh_ljs_load_from_env(locals.t0, 1);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 145);
  locals.t3 = _sh_ljs_new_object_with_parent(shr, &locals.t3);
  locals.t11 = _sh_ljs_get_string(shr, get_symbols(shUnit)[10] /**/);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[45] /*val*/, &locals.t11, get_write_prop_cache(shUnit) + 192);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 146);
  locals.t7 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t2, get_symbols(shUnit)[114] /*HermesInternal*/, get_read_prop_cache(shUnit) + 147);
  frame[7] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[115] /*concat*/, get_read_prop_cache(shUnit) + 148);
  frame[4] = _sh_ljs_get_string(shr, get_symbols(shUnit)[120] /*bounds check failed:...*/);
  frame[8] = _sh_ljs_undefined();
  frame[6] = locals.t11;
  locals.t7 = _sh_ljs_call(shr, frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[45] /*val*/, &locals.t7, get_write_prop_cache(shUnit) + 193);
  locals.t9 = _sh_ljs_load_from_env(locals.t0, 25);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[0] /*method_0*/, get_read_prop_cache(shUnit) + 149);
  locals.t7 = _sh_ljs_load_from_env(locals.t0, 3);
  np3 = _sh_ljs_bool(_sh_ljs_typeof_is(locals.t7, 128));
  if(_sh_ljs_get_bool(np3)) goto L18;
  goto L17;

L17:
  ;
  locals.t7 = _sh_ljs_get_string(shr, get_symbols(shUnit)[108] /*Trying to call a non...*/);
  _sh_throw_type_error(shr, &locals.t7);

L18:
  ;
  frame[7] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[109] /*toString*/, get_read_prop_cache(shUnit) + 150);
  frame[8] = _sh_ljs_undefined();
  frame[6] = locals.t6;
  frame[5] = _sh_ljs_double(10);
  frame[4] = _sh_ljs_call(shr, frame, 1);
  frame[8] = _sh_ljs_undefined();
  frame[7] = locals.t8;
  frame[6] = locals.t9;
  frame[5] = locals.t3;
  locals.t7 = _sh_ljs_call(shr, frame, 2);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 151);
  locals.t7 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t2, get_symbols(shUnit)[114] /*HermesInternal*/, get_read_prop_cache(shUnit) + 152);
  frame[7] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[115] /*concat*/, get_read_prop_cache(shUnit) + 153);
  frame[4] = _sh_ljs_get_string(shr, get_symbols(shUnit)[121] /*, src_offset = */);
  frame[8] = _sh_ljs_undefined();
  frame[6] = locals.t11;
  locals.t7 = _sh_ljs_call(shr, frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[45] /*val*/, &locals.t7, get_write_prop_cache(shUnit) + 194);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[0] /*method_0*/, get_read_prop_cache(shUnit) + 154);
  if(_sh_ljs_get_bool(np3)) goto L20;
  goto L19;

L19:
  ;
  locals.t7 = _sh_ljs_get_string(shr, get_symbols(shUnit)[108] /*Trying to call a non...*/);
  _sh_throw_type_error(shr, &locals.t7);

L20:
  ;
  frame[7] = _sh_ljs_get_by_id_rjs_inline(shr,&np1,get_symbols(shUnit)[109] /*toString*/, get_read_prop_cache(shUnit) + 155);
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_double(0);
  frame[5] = _sh_ljs_double(10);
  frame[4] = _sh_ljs_call(shr, frame, 1);
  frame[8] = _sh_ljs_undefined();
  frame[7] = locals.t8;
  frame[6] = locals.t9;
  frame[5] = locals.t3;
  locals.t7 = _sh_ljs_call(shr, frame, 2);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 156);
  locals.t7 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t2, get_symbols(shUnit)[114] /*HermesInternal*/, get_read_prop_cache(shUnit) + 157);
  frame[7] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[115] /*concat*/, get_read_prop_cache(shUnit) + 158);
  frame[4] = _sh_ljs_get_string(shr, get_symbols(shUnit)[122] /*, dst_offset = */);
  frame[8] = _sh_ljs_undefined();
  frame[6] = locals.t11;
  locals.t7 = _sh_ljs_call(shr, frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[45] /*val*/, &locals.t7, get_write_prop_cache(shUnit) + 195);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[0] /*method_0*/, get_read_prop_cache(shUnit) + 159);
  if(_sh_ljs_get_bool(np3)) goto L22;
  goto L21;

L21:
  ;
  locals.t7 = _sh_ljs_get_string(shr, get_symbols(shUnit)[108] /*Trying to call a non...*/);
  _sh_throw_type_error(shr, &locals.t7);

L22:
  ;
  frame[7] = _sh_ljs_get_by_id_rjs_inline(shr,&np1,get_symbols(shUnit)[109] /*toString*/, get_read_prop_cache(shUnit) + 160);
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_double(0);
  frame[5] = _sh_ljs_double(10);
  frame[4] = _sh_ljs_call(shr, frame, 1);
  frame[8] = _sh_ljs_undefined();
  frame[7] = locals.t8;
  frame[6] = locals.t9;
  frame[5] = locals.t3;
  locals.t7 = _sh_ljs_call(shr, frame, 2);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 161);
  locals.t7 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t2, get_symbols(shUnit)[114] /*HermesInternal*/, get_read_prop_cache(shUnit) + 162);
  frame[7] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[115] /*concat*/, get_read_prop_cache(shUnit) + 163);
  frame[4] = _sh_ljs_get_string(shr, get_symbols(shUnit)[123] /*, len = */);
  frame[8] = _sh_ljs_undefined();
  frame[6] = locals.t11;
  locals.t7 = _sh_ljs_call(shr, frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[45] /*val*/, &locals.t7, get_write_prop_cache(shUnit) + 196);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[0] /*method_0*/, get_read_prop_cache(shUnit) + 164);
  if(_sh_ljs_get_bool(np3)) goto L24;
  goto L23;

L23:
  ;
  locals.t7 = _sh_ljs_get_string(shr, get_symbols(shUnit)[108] /*Trying to call a non...*/);
  _sh_throw_type_error(shr, &locals.t7);

L24:
  ;
  frame[7] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[109] /*toString*/, get_read_prop_cache(shUnit) + 165);
  frame[8] = _sh_ljs_undefined();
  frame[6] = locals.t4;
  frame[5] = _sh_ljs_double(10);
  frame[4] = _sh_ljs_call(shr, frame, 1);
  frame[8] = _sh_ljs_undefined();
  frame[7] = locals.t8;
  frame[6] = locals.t9;
  frame[5] = locals.t3;
  locals.t7 = _sh_ljs_call(shr, frame, 2);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 166);
  locals.t7 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t2, get_symbols(shUnit)[114] /*HermesInternal*/, get_read_prop_cache(shUnit) + 167);
  frame[7] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[115] /*concat*/, get_read_prop_cache(shUnit) + 168);
  frame[4] = _sh_ljs_get_string(shr, get_symbols(shUnit)[124] /*, src.length = */);
  frame[8] = _sh_ljs_undefined();
  frame[6] = locals.t11;
  locals.t7 = _sh_ljs_call(shr, frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[45] /*val*/, &locals.t7, get_write_prop_cache(shUnit) + 197);
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[105] /*length*/, get_read_prop_cache(shUnit) + 169);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[0] /*method_0*/, get_read_prop_cache(shUnit) + 170);
  if(_sh_ljs_get_bool(np3)) goto L26;
  goto L25;

L25:
  ;
  locals.t7 = _sh_ljs_get_string(shr, get_symbols(shUnit)[108] /*Trying to call a non...*/);
  _sh_throw_type_error(shr, &locals.t7);

L26:
  ;
  frame[7] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t10,get_symbols(shUnit)[109] /*toString*/, get_read_prop_cache(shUnit) + 171);
  frame[8] = _sh_ljs_undefined();
  frame[6] = locals.t10;
  frame[5] = _sh_ljs_double(10);
  frame[4] = _sh_ljs_call(shr, frame, 1);
  frame[8] = _sh_ljs_undefined();
  frame[7] = locals.t8;
  frame[6] = locals.t9;
  frame[5] = locals.t3;
  locals.t7 = _sh_ljs_call(shr, frame, 2);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 172);
  locals.t3 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t8 = _sh_ljs_create_this(shr, &locals.t3, &locals.t3, get_read_prop_cache(shUnit) + 173);
  frame[8] = locals.t3;
  frame[7] = locals.t3;
  frame[6] = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t3);

L27:
  ;
  locals.t2 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t2, get_symbols(shUnit)[125] /*Array*/, get_read_prop_cache(shUnit) + 174);
  locals.t3 = _sh_ljs_create_this(shr, &locals.t2, &locals.t2, get_read_prop_cache(shUnit) + 175);
  frame[8] = locals.t2;
  frame[7] = locals.t2;
  frame[6] = locals.t3;
  frame[5] = locals.t6;
  locals.t2 = _sh_ljs_call(shr, frame, 1);
  locals.t2 = _sh_ljs_is_object(locals.t2) ? locals.t2 : locals.t3;
  frame[7] = _sh_ljs_load_from_env(locals.t0, 30);
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t2;
  frame[4] = _sh_ljs_double(0);
  frame[3] = locals.t5;
  frame[2] = _sh_ljs_double(0);
  frame[1] = locals.t4;
  np0 = _sh_ljs_call(shr, frame, 5);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[14] /*buf*/, &locals.t2, get_write_prop_cache(shUnit) + 198);
  goto L28;
L28:
  ;
  locals.t4 = _sh_ljs_param(frame, 2);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 176);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 177);
  _sh_ljs_put_by_val_loose_rjs(shr,&locals.t3, &locals.t2, &locals.t4);
  np0 = _sh_ljs_double(1);
  locals.t2 = _sh_ljs_add_rjs_inline(shr, &locals.t2, &np0);
  np0 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t2));
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[15] /*len*/, &np0, get_write_prop_cache(shUnit) + 199);
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;

L29:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t0 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 178);
  frame[5] = _sh_ljs_get_string(shr, get_symbols(shUnit)[126] /*Array capacity overf...*/);
  frame[6] = _sh_ljs_undefined();
  frame[8] = locals.t1;
  frame[7] = locals.t1;
  locals.t0 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t0);
}
// examples/reactive_exp/reactive_core_nobigint.js:773:1
static SHLegacyValue _38__M0MPC15array5Array4pushGOWEbE(SHRuntime *shr) {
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
    SHLegacyValue t11;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 11);
  locals.head.count =12;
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
  locals.t11 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();
  SHLegacyValue np1 = _sh_ljs_undefined();
  SHLegacyValue np2 = _sh_ljs_undefined();
  SHLegacyValue np3 = _sh_ljs_undefined();
  SHLegacyValue np4 = _sh_ljs_undefined();
  SHLegacyValue np5 = _sh_ljs_undefined();
  SHLegacyValue np6 = _sh_ljs_undefined();

L0:
  ;
  locals.t4 = _sh_ljs_param(frame, 1);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 179);
  locals.t0 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 180);
  locals.t0 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[105] /*length*/, get_read_prop_cache(shUnit) + 181);
  np0 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t1, locals.t0));
  if(_sh_ljs_get_bool(np0)) goto L1;
  goto L30;

L1:
  ;
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 182);
  np3 = _sh_ljs_double(1);
  locals.t1 = _sh_ljs_add_rjs_inline(shr, &locals.t1, &np3);
  np5 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t1));
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 183);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[105] /*length*/, get_read_prop_cache(shUnit) + 184);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 185);
  np0 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np5, &locals.t1));
  if(_sh_ljs_get_bool(np0)) goto L36;
  goto L2;

L2:
  ;
  np2 = _sh_ljs_double(0);
  np0 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t2, np2));
  locals.t1 = _sh_ljs_double(8);
  if(_sh_ljs_get_bool(np0)) goto L4;
  goto L3;

L3:
  ;
  locals.t1 = locals.t2;
  goto L4;
L4:
  ;
  // PhiInst
  locals.t3 = _sh_ljs_get_global_object(shr);
  np0 = _sh_ljs_undefined();
  goto L5;
L5:
  ;
  // PhiInst
  np1 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t1, &np5));
  locals.t7 = locals.t1;
  if(_sh_ljs_get_bool(np1)) goto L6;
  goto L7;

L6:
  ;
  locals.t5 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t3, get_symbols(shUnit)[118] /*Math*/, get_read_prop_cache(shUnit) + 186);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[119] /*imul*/, get_read_prop_cache(shUnit) + 187);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t5;
  frame[2] = locals.t1;
  frame[1] = _sh_ljs_double(2);
  locals.t2 = _sh_ljs_call(shr, frame, 2);
  np6 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t2));
  np1 = _sh_ljs_bool(_sh_ljs_less_equal_rjs_inline(shr, &np6, &locals.t1));
  locals.t1 = np6;
  locals.t7 = np5;
  if(_sh_ljs_get_bool(np1)) goto L7;
  goto L5;

L7:
  ;
  // PhiInst
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 188);
  locals.t1 = _sh_ljs_new_array(shr, 0);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[14] /*buf*/, &locals.t1, get_write_prop_cache(shUnit) + 200);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 189);
  np1 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t1, &locals.t7));
  locals.t5 = locals.t7;
  if(_sh_ljs_get_bool(np1)) goto L8;
  goto L9;

L8:
  ;
  locals.t5 = locals.t1;
  goto L9;
L9:
  ;
  // PhiInst
  np4 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t7, &np2));
  np1 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np4)) goto L10;
  goto L15;

L10:
  ;
  np6 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t5, &np2));
  np4 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np6)) goto L11;
  goto L14;

L11:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[105] /*length*/, get_read_prop_cache(shUnit) + 190);
  locals.t1 = _sh_ljs_sub_rjs_inline(shr, &locals.t1, &locals.t5);
  np6 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t1));
  np6 = _sh_ljs_bool(_sh_ljs_get_double(np2) <= _sh_ljs_get_double(np6));
  np5 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np6)) goto L12;
  goto L13;

L12:
  ;
  locals.t1 = _sh_ljs_sub_rjs_inline(shr, &locals.t7, &locals.t5);
  np6 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t1));
  np5 = _sh_ljs_bool(_sh_ljs_get_double(np2) <= _sh_ljs_get_double(np6));
  goto L13;
L13:
  ;
  // PhiInst
  np4 = np5;
  goto L14;
L14:
  ;
  // PhiInst
  np1 = np4;
  goto L15;
L15:
  ;
  // PhiInst
  if(_sh_ljs_get_bool(np1)) goto L27;
  goto L16;

L16:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 1);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 191);
  locals.t1 = _sh_ljs_new_object_with_parent(shr, &locals.t1);
  locals.t11 = _sh_ljs_get_string(shr, get_symbols(shUnit)[10] /**/);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[45] /*val*/, &locals.t11, get_write_prop_cache(shUnit) + 201);
  frame[2] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 192);
  locals.t6 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t3, get_symbols(shUnit)[114] /*HermesInternal*/, get_read_prop_cache(shUnit) + 193);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[115] /*concat*/, get_read_prop_cache(shUnit) + 194);
  frame[1] = _sh_ljs_get_string(shr, get_symbols(shUnit)[120] /*bounds check failed:...*/);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t11;
  locals.t6 = _sh_ljs_call(shr, frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[45] /*val*/, &locals.t6, get_write_prop_cache(shUnit) + 202);
  locals.t9 = _sh_ljs_load_from_env(locals.t0, 25);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[0] /*method_0*/, get_read_prop_cache(shUnit) + 195);
  locals.t6 = _sh_ljs_load_from_env(locals.t0, 3);
  np4 = _sh_ljs_bool(_sh_ljs_typeof_is(locals.t6, 128));
  if(_sh_ljs_get_bool(np4)) goto L18;
  goto L17;

L17:
  ;
  locals.t6 = _sh_ljs_get_string(shr, get_symbols(shUnit)[108] /*Trying to call a non...*/);
  _sh_throw_type_error(shr, &locals.t6);

L18:
  ;
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[109] /*toString*/, get_read_prop_cache(shUnit) + 196);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t7;
  frame[2] = _sh_ljs_double(10);
  frame[1] = _sh_ljs_call(shr, frame, 1);
  frame[5] = _sh_ljs_undefined();
  frame[4] = locals.t8;
  frame[3] = locals.t9;
  frame[2] = locals.t1;
  locals.t6 = _sh_ljs_call(shr, frame, 2);
  frame[2] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 197);
  locals.t6 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t3, get_symbols(shUnit)[114] /*HermesInternal*/, get_read_prop_cache(shUnit) + 198);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[115] /*concat*/, get_read_prop_cache(shUnit) + 199);
  frame[1] = _sh_ljs_get_string(shr, get_symbols(shUnit)[121] /*, src_offset = */);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t11;
  locals.t6 = _sh_ljs_call(shr, frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[45] /*val*/, &locals.t6, get_write_prop_cache(shUnit) + 203);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[0] /*method_0*/, get_read_prop_cache(shUnit) + 200);
  if(_sh_ljs_get_bool(np4)) goto L20;
  goto L19;

L19:
  ;
  locals.t6 = _sh_ljs_get_string(shr, get_symbols(shUnit)[108] /*Trying to call a non...*/);
  _sh_throw_type_error(shr, &locals.t6);

L20:
  ;
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&np2,get_symbols(shUnit)[109] /*toString*/, get_read_prop_cache(shUnit) + 201);
  frame[5] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_double(0);
  frame[2] = _sh_ljs_double(10);
  frame[1] = _sh_ljs_call(shr, frame, 1);
  frame[5] = _sh_ljs_undefined();
  frame[4] = locals.t8;
  frame[3] = locals.t9;
  frame[2] = locals.t1;
  locals.t6 = _sh_ljs_call(shr, frame, 2);
  frame[2] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 202);
  locals.t6 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t3, get_symbols(shUnit)[114] /*HermesInternal*/, get_read_prop_cache(shUnit) + 203);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[115] /*concat*/, get_read_prop_cache(shUnit) + 204);
  frame[1] = _sh_ljs_get_string(shr, get_symbols(shUnit)[122] /*, dst_offset = */);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t11;
  locals.t6 = _sh_ljs_call(shr, frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[45] /*val*/, &locals.t6, get_write_prop_cache(shUnit) + 204);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[0] /*method_0*/, get_read_prop_cache(shUnit) + 205);
  if(_sh_ljs_get_bool(np4)) goto L22;
  goto L21;

L21:
  ;
  locals.t6 = _sh_ljs_get_string(shr, get_symbols(shUnit)[108] /*Trying to call a non...*/);
  _sh_throw_type_error(shr, &locals.t6);

L22:
  ;
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&np2,get_symbols(shUnit)[109] /*toString*/, get_read_prop_cache(shUnit) + 206);
  frame[5] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_double(0);
  frame[2] = _sh_ljs_double(10);
  frame[1] = _sh_ljs_call(shr, frame, 1);
  frame[5] = _sh_ljs_undefined();
  frame[4] = locals.t8;
  frame[3] = locals.t9;
  frame[2] = locals.t1;
  locals.t6 = _sh_ljs_call(shr, frame, 2);
  frame[2] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 207);
  locals.t6 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t3, get_symbols(shUnit)[114] /*HermesInternal*/, get_read_prop_cache(shUnit) + 208);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[115] /*concat*/, get_read_prop_cache(shUnit) + 209);
  frame[1] = _sh_ljs_get_string(shr, get_symbols(shUnit)[123] /*, len = */);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t11;
  locals.t6 = _sh_ljs_call(shr, frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[45] /*val*/, &locals.t6, get_write_prop_cache(shUnit) + 205);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[0] /*method_0*/, get_read_prop_cache(shUnit) + 210);
  if(_sh_ljs_get_bool(np4)) goto L24;
  goto L23;

L23:
  ;
  locals.t6 = _sh_ljs_get_string(shr, get_symbols(shUnit)[108] /*Trying to call a non...*/);
  _sh_throw_type_error(shr, &locals.t6);

L24:
  ;
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[109] /*toString*/, get_read_prop_cache(shUnit) + 211);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t5;
  frame[2] = _sh_ljs_double(10);
  frame[1] = _sh_ljs_call(shr, frame, 1);
  frame[5] = _sh_ljs_undefined();
  frame[4] = locals.t8;
  frame[3] = locals.t9;
  frame[2] = locals.t1;
  locals.t6 = _sh_ljs_call(shr, frame, 2);
  frame[2] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 212);
  locals.t6 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t3, get_symbols(shUnit)[114] /*HermesInternal*/, get_read_prop_cache(shUnit) + 213);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[115] /*concat*/, get_read_prop_cache(shUnit) + 214);
  frame[1] = _sh_ljs_get_string(shr, get_symbols(shUnit)[124] /*, src.length = */);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t11;
  locals.t6 = _sh_ljs_call(shr, frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[45] /*val*/, &locals.t6, get_write_prop_cache(shUnit) + 206);
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[105] /*length*/, get_read_prop_cache(shUnit) + 215);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[0] /*method_0*/, get_read_prop_cache(shUnit) + 216);
  if(_sh_ljs_get_bool(np4)) goto L26;
  goto L25;

L25:
  ;
  locals.t6 = _sh_ljs_get_string(shr, get_symbols(shUnit)[108] /*Trying to call a non...*/);
  _sh_throw_type_error(shr, &locals.t6);

L26:
  ;
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t10,get_symbols(shUnit)[109] /*toString*/, get_read_prop_cache(shUnit) + 217);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t10;
  frame[2] = _sh_ljs_double(10);
  frame[1] = _sh_ljs_call(shr, frame, 1);
  frame[5] = _sh_ljs_undefined();
  frame[4] = locals.t8;
  frame[3] = locals.t9;
  frame[2] = locals.t1;
  locals.t6 = _sh_ljs_call(shr, frame, 2);
  frame[2] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 218);
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t8 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 219);
  frame[5] = locals.t1;
  frame[4] = locals.t1;
  frame[3] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L27:
  ;
  locals.t1 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t3, get_symbols(shUnit)[125] /*Array*/, get_read_prop_cache(shUnit) + 220);
  locals.t6 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 221);
  frame[5] = locals.t1;
  frame[4] = locals.t1;
  frame[3] = locals.t6;
  frame[2] = locals.t7;
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  locals.t1 = _sh_ljs_is_object(locals.t1) ? locals.t1 : locals.t6;
  np0 = _sh_ljs_sub_rjs_inline(shr, &locals.t5, &np3);
  np1 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np0)));
  np0 = _sh_ljs_bool(_sh_ljs_greater_rjs_inline(shr, &locals.t5, &np2));
  goto L28;
L28:
  ;
  // PhiInst
  // PhiInst
  if(_sh_ljs_get_bool(np0)) goto L31;
  goto L29;

L29:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[14] /*buf*/, &locals.t1, get_write_prop_cache(shUnit) + 207);
  goto L30;
L30:
  ;
  locals.t7 = _sh_ljs_param(frame, 2);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 222);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 223);
  _sh_ljs_put_by_val_loose_rjs(shr,&locals.t6, &locals.t5, &locals.t7);
  np4 = _sh_ljs_double(1);
  locals.t5 = _sh_ljs_add_rjs_inline(shr, &locals.t5, &np4);
  np4 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t5));
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[15] /*len*/, &np4, get_write_prop_cache(shUnit) + 208);
  np4 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np4;

L31:
  ;
  np4 = _sh_ljs_double(_sh_ljs_get_double(np2) + _sh_ljs_get_double(np1));
  np4 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np4)));
  np5 = _sh_ljs_double((double)_sh_to_uint32_double(_sh_ljs_get_double(np4)));
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[105] /*length*/, get_read_prop_cache(shUnit) + 224);
  np6 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np5, &locals.t5));
  if(_sh_ljs_get_bool(np6)) goto L33;
  goto L32;

L32:
  ;
  locals.t7 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t3, get_symbols(shUnit)[11] /*Error*/, get_read_prop_cache(shUnit) + 225);
  locals.t6 = _sh_ljs_create_this(shr, &locals.t7, &locals.t7, get_read_prop_cache(shUnit) + 226);
  frame[2] = _sh_ljs_get_string(shr, get_symbols(shUnit)[106] /*Index out of bounds*/);
  frame[5] = locals.t7;
  frame[4] = locals.t7;
  frame[3] = locals.t6;
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  locals.t5 = _sh_ljs_is_object(locals.t5) ? locals.t5 : locals.t6;
  _sh_throw(shr, locals.t5);

L33:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[105] /*length*/, get_read_prop_cache(shUnit) + 227);
  np5 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np5, &locals.t5));
  if(_sh_ljs_get_bool(np5)) goto L35;
  goto L34;

L34:
  ;
  locals.t7 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t3, get_symbols(shUnit)[11] /*Error*/, get_read_prop_cache(shUnit) + 228);
  locals.t6 = _sh_ljs_create_this(shr, &locals.t7, &locals.t7, get_read_prop_cache(shUnit) + 229);
  frame[2] = _sh_ljs_get_string(shr, get_symbols(shUnit)[106] /*Index out of bounds*/);
  frame[5] = locals.t7;
  frame[4] = locals.t7;
  frame[3] = locals.t6;
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  locals.t5 = _sh_ljs_is_object(locals.t5) ? locals.t5 : locals.t6;
  _sh_throw(shr, locals.t5);

L35:
  ;
  locals.t5 = _sh_ljs_get_by_val_rjs(shr,&locals.t2, &np4);
  _sh_ljs_put_by_val_numeric_loose_rjs(shr,&locals.t1, np4, &locals.t5);
  np4 = _sh_ljs_double(_sh_ljs_get_double(np1) - _sh_ljs_get_double(np3));
  np4 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np4)));
  np0 = _sh_ljs_bool(_sh_ljs_get_double(np1) > _sh_ljs_get_double(np2));
  np1 = np4;
  goto L28;
L36:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t0 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 230);
  frame[2] = _sh_ljs_get_string(shr, get_symbols(shUnit)[126] /*Array capacity overf...*/);
  frame[3] = _sh_ljs_undefined();
  frame[5] = locals.t1;
  frame[4] = locals.t1;
  locals.t0 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t0);
}
// examples/reactive_exp/reactive_core_nobigint.js:836:1
static SHLegacyValue _39__M0FPB21capacity__for__length(SHRuntime *shr) {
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

L0:
  ;
  locals.t2 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t1 = _sh_ljs_param(frame, 1);
  locals.t0 = _sh_ljs_get_global_object(shr);
  locals.t4 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[118] /*Math*/, get_read_prop_cache(shUnit) + 231);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[119] /*imul*/, get_read_prop_cache(shUnit) + 232);
  frame[2] = _sh_ljs_double(67108864);
  np3 = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t4;
  frame[1] = _sh_ljs_double(13);
  locals.t3 = _sh_ljs_call(shr, frame, 2);
  np2 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t3));
  locals.t4 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[118] /*Math*/, get_read_prop_cache(shUnit) + 233);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[119] /*imul*/, get_read_prop_cache(shUnit) + 234);
  np0 = _sh_ljs_double(0);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t4;
  frame[2] = _sh_ljs_double(0);
  frame[1] = _sh_ljs_double(13);
  locals.t3 = _sh_ljs_call(shr, frame, 2);
  np1 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t3));
  np4 = _sh_ljs_double(16);
  np1 = _sh_ljs_double(_sh_ljs_get_double(np1) / _sh_ljs_get_double(np4));
  np1 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np1)));
  np1 = _sh_ljs_double(_sh_ljs_get_double(np2) + _sh_ljs_get_double(np1));
  np1 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np1)));
  np1 = _sh_ljs_bool(_sh_ljs_less_equal_rjs_inline(shr, &locals.t1, &np1));
  if(_sh_ljs_get_bool(np1)) goto L2;
  goto L1;

L1:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t2, 0);
  locals.t3 = _sh_ljs_create_this(shr, &locals.t4, &locals.t4, get_read_prop_cache(shUnit) + 235);
  frame[2] = _sh_ljs_get_string(shr, get_symbols(shUnit)[127] /*Map capacity overflo...*/);
  frame[5] = locals.t4;
  frame[4] = locals.t4;
  frame[3] = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t3);

L2:
  ;
  np0 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t1, &np0));
  if(_sh_ljs_get_bool(np0)) goto L4;
  goto L3;

L3:
  ;
  locals.t2 = _sh_ljs_load_from_env(locals.t2, 0);
  locals.t3 = _sh_ljs_create_this(shr, &locals.t2, &locals.t2, get_read_prop_cache(shUnit) + 236);
  frame[5] = locals.t2;
  frame[4] = locals.t2;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t2 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t2);

L4:
  ;
  np1 = _sh_ljs_double(1);
  np0 = _sh_ljs_bool(_sh_ljs_less_equal_rjs_inline(shr, &locals.t1, &np1));
  np2 = _sh_ljs_double(1);
  if(_sh_ljs_get_bool(np0)) goto L7;
  goto L5;

L5:
  ;
  np6 = _sh_ljs_double(1073741824);
  np0 = _sh_ljs_bool(_sh_ljs_greater_rjs_inline(shr, &locals.t1, &np6));
  np2 = _sh_ljs_double(1073741824);
  if(_sh_ljs_get_bool(np0)) goto L7;
  goto L6;

L6:
  ;
  locals.t3 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[118] /*Math*/, get_read_prop_cache(shUnit) + 237);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[128] /*clz32*/, get_read_prop_cache(shUnit) + 238);
  np0 = _sh_ljs_sub_rjs_inline(shr, &locals.t1, &np1);
  frame[2] = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np0)));
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t3;
  locals.t2 = _sh_ljs_call(shr, frame, 1);
  np0 = _sh_ljs_sub_rjs_inline(shr, &locals.t2, &np1);
  np6 = _sh_ljs_double(2147483647);
  np0 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np0)));
  np0 = _sh_ljs_right_shift_rjs_inline(shr, &np6, &np0);
  np0 = _sh_ljs_double(_sh_ljs_get_double(np0) + _sh_ljs_get_double(np1));
  np2 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np0)));
  goto L7;
L7:
  ;
  // PhiInst
  locals.t3 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[118] /*Math*/, get_read_prop_cache(shUnit) + 239);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[119] /*imul*/, get_read_prop_cache(shUnit) + 240);
  np0 = _sh_ljs_double(_sh_ljs_get_double(np2) / _sh_ljs_get_double(np4));
  frame[2] = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np0)));
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t3;
  frame[1] = _sh_ljs_double(13);
  locals.t2 = _sh_ljs_call(shr, frame, 2);
  np1 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t2));
  locals.t3 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[118] /*Math*/, get_read_prop_cache(shUnit) + 241);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[119] /*imul*/, get_read_prop_cache(shUnit) + 242);
  np0 = _sh_ljs_double(_sh_mod_double(_sh_ljs_get_double(np2), _sh_ljs_get_double(np4)));
  frame[2] = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np0)));
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t3;
  frame[1] = _sh_ljs_double(13);
  locals.t2 = _sh_ljs_call(shr, frame, 2);
  np0 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t2));
  np0 = _sh_ljs_double(_sh_ljs_get_double(np0) / _sh_ljs_get_double(np4));
  np0 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np0)));
  np0 = _sh_ljs_double(_sh_ljs_get_double(np1) + _sh_ljs_get_double(np0));
  np0 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np0)));
  np1 = _sh_ljs_bool(_sh_ljs_greater_rjs_inline(shr, &locals.t1, &np0));
  np0 = np2;
  if(_sh_ljs_get_bool(np1)) goto L8;
  goto L9;

L8:
  ;
  locals.t1 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[118] /*Math*/, get_read_prop_cache(shUnit) + 243);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[119] /*imul*/, get_read_prop_cache(shUnit) + 244);
  frame[1] = _sh_ljs_double(2);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t1;
  frame[2] = np2;
  locals.t0 = _sh_ljs_call(shr, frame, 2);
  np0 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t0));
  goto L9;
L9:
  ;
  // PhiInst
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:878:1
static SHLegacyValue _40__M0MPB3Map10push__awayGiuE(SHRuntime *shr) {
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
  SHLegacyValue np3 = _sh_ljs_undefined();
  SHLegacyValue np4 = _sh_ljs_undefined();
  SHLegacyValue np5 = _sh_ljs_undefined();
  SHLegacyValue np6 = _sh_ljs_undefined();

L0:
  ;
  locals.t0 = _sh_ljs_param(frame, 1);
  locals.t2 = _sh_ljs_param(frame, 3);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[60] /*psl*/, get_read_prop_cache(shUnit) + 245);
  np5 = _sh_ljs_double(1);
  locals.t1 = _sh_ljs_add_rjs_inline(shr, &locals.t1, &np5);
  np4 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t1));
  locals.t1 = _sh_ljs_param(frame, 2);
  locals.t3 = _sh_ljs_add_rjs_inline(shr, &locals.t1, &np5);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[54] /*capacity_mask*/, get_read_prop_cache(shUnit) + 246);
  np3 = _sh_ljs_bit_and_rjs_inline(shr, &locals.t3, &locals.t1);
  np0 = _sh_ljs_undefined();
  goto L1;
L1:
  ;
  // PhiInst
  // PhiInst
  // PhiInst
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[51] /*entries*/, get_read_prop_cache(shUnit) + 247);
  locals.t3 = _sh_ljs_get_by_val_rjs(shr,&locals.t1, &np3);
  np6 = _sh_ljs_bool(locals.t3.raw == np0.raw);
  locals.t1 = locals.t2;
  np1 = np3;
  np2 = np4;
  if(_sh_ljs_get_bool(np6)) goto L8;
  goto L2;

L2:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[60] /*psl*/, get_read_prop_cache(shUnit) + 248);
  np6 = _sh_ljs_bool(_sh_ljs_greater_rjs_inline(shr, &np2, &locals.t4));
  if(_sh_ljs_get_bool(np6)) goto L4;
  goto L3;

L3:
  ;
  np6 = _sh_ljs_double(_sh_ljs_get_double(np2) + _sh_ljs_get_double(np5));
  np4 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np6)));
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[54] /*capacity_mask*/, get_read_prop_cache(shUnit) + 249);
  np6 = _sh_ljs_double(_sh_ljs_get_double(np1) + _sh_ljs_get_double(np5));
  np3 = _sh_ljs_bit_and_rjs_inline(shr, &np6, &locals.t4);
  locals.t2 = locals.t1;
  goto L1;
L4:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[60] /*psl*/, &np2, get_write_prop_cache(shUnit) + 209);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[59] /*next*/, get_read_prop_cache(shUnit) + 250);
  np6 = _sh_ljs_bool(locals.t4.raw == np0.raw);
  if(_sh_ljs_get_bool(np6)) goto L6;
  goto L5;

L5:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[58] /*prev*/, &np1, get_write_prop_cache(shUnit) + 210);
  goto L7;
L6:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[57] /*tail*/, &np1, get_write_prop_cache(shUnit) + 211);
  goto L7;
L7:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[51] /*entries*/, get_read_prop_cache(shUnit) + 251);
  _sh_ljs_put_by_val_numeric_loose_rjs(shr,&locals.t4, np1, &locals.t1);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[60] /*psl*/, get_read_prop_cache(shUnit) + 252);
  locals.t4 = _sh_ljs_add_rjs_inline(shr, &locals.t4, &np5);
  np4 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t4));
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[54] /*capacity_mask*/, get_read_prop_cache(shUnit) + 253);
  np6 = _sh_ljs_double(_sh_ljs_get_double(np1) + _sh_ljs_get_double(np5));
  np3 = _sh_ljs_bit_and_rjs_inline(shr, &np6, &locals.t4);
  locals.t2 = locals.t3;
  goto L1;
L8:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[60] /*psl*/, &np2, get_write_prop_cache(shUnit) + 212);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[59] /*next*/, get_read_prop_cache(shUnit) + 254);
  np2 = _sh_ljs_bool(locals.t2.raw == np0.raw);
  if(_sh_ljs_get_bool(np2)) goto L10;
  goto L9;

L9:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[58] /*prev*/, &np1, get_write_prop_cache(shUnit) + 213);
  goto L11;
L10:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[57] /*tail*/, &np1, get_write_prop_cache(shUnit) + 214);
  goto L11;
L11:
  ;
  locals.t0 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[51] /*entries*/, get_read_prop_cache(shUnit) + 255);
  _sh_ljs_put_by_val_numeric_loose_rjs(shr,&locals.t0, np1, &locals.t1);
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:939:1
static SHLegacyValue _41__M0MPB3Map4growGiuE(SHRuntime *shr) {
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
    SHLegacyValue t11;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 12);
  locals.head.count =12;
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
  locals.t11 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();
  SHLegacyValue np1 = _sh_ljs_undefined();
  SHLegacyValue np2 = _sh_ljs_undefined();
  SHLegacyValue np3 = _sh_ljs_undefined();
  SHLegacyValue np4 = _sh_ljs_undefined();
  SHLegacyValue np5 = _sh_ljs_undefined();
  SHLegacyValue np6 = _sh_ljs_undefined();

L0:
  ;
  locals.t3 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t2 = _sh_ljs_param(frame, 1);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[56] /*head*/, get_read_prop_cache(shUnit) + 256);
  locals.t0 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[53] /*capacity*/, get_read_prop_cache(shUnit) + 257);
  np3 = _sh_ljs_double(1);
  np1 = _sh_ljs_left_shift_rjs_inline(shr, &locals.t0, &np3);
  locals.t0 = _sh_ljs_get_global_object(shr);
  locals.t4 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[125] /*Array*/, get_read_prop_cache(shUnit) + 258);
  locals.t5 = _sh_ljs_create_this(shr, &locals.t4, &locals.t4, get_read_prop_cache(shUnit) + 259);
  frame[6] = locals.t4;
  frame[5] = locals.t4;
  frame[4] = locals.t5;
  frame[3] = np1;
  locals.t4 = _sh_ljs_call(shr, frame, 1);
  locals.t4 = _sh_ljs_is_object(locals.t4) ? locals.t4 : locals.t5;
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[129] /*fill*/, get_read_prop_cache(shUnit) + 260);
  np0 = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[4] = locals.t4;
  frame[3] = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[51] /*entries*/, &locals.t4, get_write_prop_cache(shUnit) + 215);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[53] /*capacity*/, &np1, get_write_prop_cache(shUnit) + 216);
  np1 = _sh_ljs_double(_sh_ljs_get_double(np1) - _sh_ljs_get_double(np3));
  np1 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np1)));
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[54] /*capacity_mask*/, &np1, get_write_prop_cache(shUnit) + 217);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[53] /*capacity*/, get_read_prop_cache(shUnit) + 261);
  locals.t5 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[118] /*Math*/, get_read_prop_cache(shUnit) + 262);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[119] /*imul*/, get_read_prop_cache(shUnit) + 263);
  np4 = _sh_ljs_double(16);
  np1 = _sh_ljs_div_rjs_inline(shr, &locals.t6, &np4);
  frame[3] = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np1)));
  frame[6] = _sh_ljs_undefined();
  frame[4] = locals.t5;
  frame[2] = _sh_ljs_double(13);
  locals.t4 = _sh_ljs_call(shr, frame, 2);
  np2 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t4));
  locals.t5 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[118] /*Math*/, get_read_prop_cache(shUnit) + 264);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[119] /*imul*/, get_read_prop_cache(shUnit) + 265);
  np1 = _sh_ljs_mod_rjs_inline(shr, &locals.t6, &np4);
  frame[3] = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np1)));
  frame[6] = _sh_ljs_undefined();
  frame[4] = locals.t5;
  frame[2] = _sh_ljs_double(13);
  locals.t4 = _sh_ljs_call(shr, frame, 2);
  np1 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t4));
  np1 = _sh_ljs_double(_sh_ljs_get_double(np1) / _sh_ljs_get_double(np4));
  np1 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np1)));
  np1 = _sh_ljs_double(_sh_ljs_get_double(np2) + _sh_ljs_get_double(np1));
  np1 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np1)));
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[55] /*grow_at*/, &np1, get_write_prop_cache(shUnit) + 218);
  np2 = _sh_ljs_double(0);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[52] /*size*/, &np2, get_write_prop_cache(shUnit) + 219);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[56] /*head*/, &np0, get_write_prop_cache(shUnit) + 220);
  np1 = _sh_ljs_double(-1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[57] /*tail*/, &np1, get_write_prop_cache(shUnit) + 221);
  goto L1;
L1:
  ;
  // PhiInst
  np4 = _sh_ljs_bool(locals.t1.raw == np0.raw);
  locals.t7 = locals.t1;
  if(_sh_ljs_get_bool(np4)) goto L22;
  goto L2;

L2:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[59] /*next*/, get_read_prop_cache(shUnit) + 266);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[59] /*next*/, &np0, get_write_prop_cache(shUnit) + 222);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[61] /*hash*/, get_read_prop_cache(shUnit) + 267);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[54] /*capacity_mask*/, get_read_prop_cache(shUnit) + 268);
  locals.t5 = _sh_ljs_bit_and_rjs_inline(shr, &locals.t6, &locals.t5);
  np5 = _sh_ljs_double(0);
  goto L3;
L3:
  ;
  // PhiInst
  // PhiInst
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[51] /*entries*/, get_read_prop_cache(shUnit) + 269);
  locals.t8 = _sh_ljs_get_by_val_rjs(shr,&locals.t6, &locals.t5);
  np6 = _sh_ljs_bool(locals.t8.raw == np0.raw);
  locals.t6 = locals.t5;
  np4 = np5;
  if(_sh_ljs_get_bool(np6)) goto L14;
  goto L4;

L4:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[60] /*psl*/, get_read_prop_cache(shUnit) + 270);
  np6 = _sh_ljs_bool(_sh_ljs_greater_rjs_inline(shr, &np4, &locals.t9));
  if(_sh_ljs_get_bool(np6)) goto L6;
  goto L5;

L5:
  ;
  np6 = _sh_ljs_double(_sh_ljs_get_double(np4) + _sh_ljs_get_double(np3));
  np5 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np6)));
  np6 = _sh_ljs_add_rjs_inline(shr, &locals.t6, &np3);
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[54] /*capacity_mask*/, get_read_prop_cache(shUnit) + 271);
  locals.t5 = _sh_ljs_bit_and_rjs_inline(shr, &np6, &locals.t9);
  goto L3;
L6:
  ;
  frame[5] = _sh_ljs_load_from_env(locals.t3, 36);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t2;
  frame[2] = locals.t6;
  frame[1] = locals.t8;
  np5 = _sh_ljs_call(shr, frame, 3);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[60] /*psl*/, &np4, get_write_prop_cache(shUnit) + 223);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[57] /*tail*/, get_read_prop_cache(shUnit) + 272);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[58] /*prev*/, &locals.t5, get_write_prop_cache(shUnit) + 224);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[57] /*tail*/, get_read_prop_cache(shUnit) + 273);
  np5 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t8, np1));
  if(_sh_ljs_get_bool(np5)) goto L12;
  goto L7;

L7:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[51] /*entries*/, get_read_prop_cache(shUnit) + 274);
  np5 = _sh_ljs_double(_sh_ljs_to_uint32_rjs_inline(shr, &locals.t8));
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[105] /*length*/, get_read_prop_cache(shUnit) + 275);
  np5 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np5, &locals.t9));
  if(_sh_ljs_get_bool(np5)) goto L9;
  goto L8;

L8:
  ;
  locals.t11 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[11] /*Error*/, get_read_prop_cache(shUnit) + 276);
  locals.t10 = _sh_ljs_create_this(shr, &locals.t11, &locals.t11, get_read_prop_cache(shUnit) + 277);
  frame[3] = _sh_ljs_get_string(shr, get_symbols(shUnit)[106] /*Index out of bounds*/);
  frame[6] = locals.t11;
  frame[5] = locals.t11;
  frame[4] = locals.t10;
  locals.t9 = _sh_ljs_call(shr, frame, 1);
  locals.t9 = _sh_ljs_is_object(locals.t9) ? locals.t9 : locals.t10;
  _sh_throw(shr, locals.t9);

L9:
  ;
  locals.t5 = _sh_ljs_get_by_val_rjs(shr,&locals.t5, &locals.t8);
  np5 = _sh_ljs_bool(locals.t5.raw == np0.raw);
  if(_sh_ljs_get_bool(np5)) goto L11;
  goto L10;

L10:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t5, get_symbols(shUnit)[59] /*next*/, &locals.t7, get_write_prop_cache(shUnit) + 225);
  goto L13;
L11:
  ;
  locals.t5 = _sh_ljs_load_from_env(locals.t3, 0);
  locals.t8 = _sh_ljs_create_this(shr, &locals.t5, &locals.t5, get_read_prop_cache(shUnit) + 278);
  frame[6] = locals.t5;
  frame[5] = locals.t5;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t5);

L12:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[56] /*head*/, &locals.t7, get_write_prop_cache(shUnit) + 226);
  goto L13;
L13:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[57] /*tail*/, &locals.t6, get_write_prop_cache(shUnit) + 227);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[51] /*entries*/, get_read_prop_cache(shUnit) + 279);
  _sh_ljs_put_by_val_loose_rjs(shr,&locals.t5, &locals.t6, &locals.t7);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[52] /*size*/, get_read_prop_cache(shUnit) + 280);
  locals.t5 = _sh_ljs_add_rjs_inline(shr, &locals.t5, &np3);
  np5 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t5));
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[52] /*size*/, &np5, get_write_prop_cache(shUnit) + 228);
  locals.t1 = locals.t4;
  goto L1;
L14:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[60] /*psl*/, &np4, get_write_prop_cache(shUnit) + 229);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[57] /*tail*/, get_read_prop_cache(shUnit) + 281);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[58] /*prev*/, &locals.t5, get_write_prop_cache(shUnit) + 230);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[57] /*tail*/, get_read_prop_cache(shUnit) + 282);
  np4 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t8, np1));
  if(_sh_ljs_get_bool(np4)) goto L20;
  goto L15;

L15:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[51] /*entries*/, get_read_prop_cache(shUnit) + 283);
  np4 = _sh_ljs_double(_sh_ljs_to_uint32_rjs_inline(shr, &locals.t8));
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[105] /*length*/, get_read_prop_cache(shUnit) + 284);
  np4 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np4, &locals.t9));
  if(_sh_ljs_get_bool(np4)) goto L17;
  goto L16;

L16:
  ;
  locals.t11 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[11] /*Error*/, get_read_prop_cache(shUnit) + 285);
  locals.t10 = _sh_ljs_create_this(shr, &locals.t11, &locals.t11, get_read_prop_cache(shUnit) + 286);
  frame[3] = _sh_ljs_get_string(shr, get_symbols(shUnit)[106] /*Index out of bounds*/);
  frame[6] = locals.t11;
  frame[5] = locals.t11;
  frame[4] = locals.t10;
  locals.t9 = _sh_ljs_call(shr, frame, 1);
  locals.t9 = _sh_ljs_is_object(locals.t9) ? locals.t9 : locals.t10;
  _sh_throw(shr, locals.t9);

L17:
  ;
  locals.t5 = _sh_ljs_get_by_val_rjs(shr,&locals.t5, &locals.t8);
  np4 = _sh_ljs_bool(locals.t5.raw == np0.raw);
  if(_sh_ljs_get_bool(np4)) goto L19;
  goto L18;

L18:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t5, get_symbols(shUnit)[59] /*next*/, &locals.t7, get_write_prop_cache(shUnit) + 231);
  goto L21;
L19:
  ;
  locals.t5 = _sh_ljs_load_from_env(locals.t3, 0);
  locals.t8 = _sh_ljs_create_this(shr, &locals.t5, &locals.t5, get_read_prop_cache(shUnit) + 287);
  frame[6] = locals.t5;
  frame[5] = locals.t5;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t5);

L20:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[56] /*head*/, &locals.t7, get_write_prop_cache(shUnit) + 232);
  goto L21;
L21:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[57] /*tail*/, &locals.t6, get_write_prop_cache(shUnit) + 233);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[51] /*entries*/, get_read_prop_cache(shUnit) + 288);
  _sh_ljs_put_by_val_loose_rjs(shr,&locals.t5, &locals.t6, &locals.t7);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[52] /*size*/, get_read_prop_cache(shUnit) + 289);
  locals.t5 = _sh_ljs_add_rjs_inline(shr, &locals.t5, &np3);
  np4 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t5));
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[52] /*size*/, &np4, get_write_prop_cache(shUnit) + 234);
  locals.t1 = locals.t4;
  goto L1;
L22:
  ;
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:1011:1
static SHLegacyValue _42__M0MPB3Map3setGiuE(SHRuntime *shr) {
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
    SHLegacyValue t11;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 12);
  locals.head.count =12;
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
  locals.t11 = _sh_ljs_undefined();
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
  locals.t4 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t3 = _sh_ljs_param(frame, 1);
  locals.t2 = _sh_ljs_param(frame, 2);
  locals.t1 = _sh_ljs_param(frame, 3);
  np0 = _sh_ljs_load_from_env(locals.t4, 29);
  locals.t0 = _sh_ljs_get_global_object(shr);
  locals.t6 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[118] /*Math*/, get_read_prop_cache(shUnit) + 290);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[119] /*imul*/, get_read_prop_cache(shUnit) + 291);
  np5 = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[4] = locals.t6;
  frame[3] = locals.t2;
  frame[2] = _sh_ljs_double(-1028477379);
  locals.t5 = _sh_ljs_call(shr, frame, 2);
  np2 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t5));
  np2 = _sh_ljs_double((double)_sh_to_uint32_double(_sh_ljs_get_double(np2)));
  np3 = _sh_ljs_double(4);
  np4 = _sh_ljs_double(374761393);
  np0 = _sh_ljs_double(_sh_ljs_to_uint32_rjs_inline(shr, &np0));
  np0 = _sh_ljs_double(_sh_ljs_get_double(np0) + _sh_ljs_get_double(np4));
  np0 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np0)));
  np0 = _sh_ljs_double((double)_sh_to_uint32_double(_sh_ljs_get_double(np0)));
  np0 = _sh_ljs_double(_sh_ljs_get_double(np0) + _sh_ljs_get_double(np3));
  np0 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np0)));
  np0 = _sh_ljs_double((double)_sh_to_uint32_double(_sh_ljs_get_double(np0)));
  np0 = _sh_ljs_double(_sh_ljs_get_double(np0) + _sh_ljs_get_double(np2));
  np6 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np0)));
  locals.t6 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[118] /*Math*/, get_read_prop_cache(shUnit) + 292);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[119] /*imul*/, get_read_prop_cache(shUnit) + 293);
  frame[2] = _sh_ljs_double(668265263);
  np0 = _sh_ljs_double(15);
  np2 = _sh_ljs_unsigned_right_shift_rjs_inline(shr, &np6, &np0);
  np4 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np2)));
  np2 = _sh_ljs_double(17);
  np2 = _sh_ljs_left_shift_rjs_inline(shr, &np6, &np2);
  frame[3] = _sh_ljs_bit_or_rjs_inline(shr, &np2, &np4);
  frame[6] = _sh_ljs_undefined();
  frame[4] = locals.t6;
  locals.t5 = _sh_ljs_call(shr, frame, 2);
  np3 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t5));
  locals.t6 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[118] /*Math*/, get_read_prop_cache(shUnit) + 294);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[119] /*imul*/, get_read_prop_cache(shUnit) + 295);
  frame[2] = _sh_ljs_double(-2048144777);
  np0 = _sh_ljs_unsigned_right_shift_rjs_inline(shr, &np3, &np0);
  np0 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np0)));
  frame[3] = _sh_ljs_bit_xor_rjs_inline(shr, &np3, &np0);
  frame[6] = _sh_ljs_undefined();
  frame[4] = locals.t6;
  locals.t5 = _sh_ljs_call(shr, frame, 2);
  np2 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t5));
  locals.t6 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[118] /*Math*/, get_read_prop_cache(shUnit) + 296);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[119] /*imul*/, get_read_prop_cache(shUnit) + 297);
  np0 = _sh_ljs_double(13);
  np0 = _sh_ljs_unsigned_right_shift_rjs_inline(shr, &np2, &np0);
  np0 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np0)));
  frame[3] = _sh_ljs_bit_xor_rjs_inline(shr, &np2, &np0);
  frame[6] = _sh_ljs_undefined();
  frame[4] = locals.t6;
  frame[2] = _sh_ljs_double(-1028477379);
  locals.t5 = _sh_ljs_call(shr, frame, 2);
  np1 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t5));
  np0 = _sh_ljs_double(16);
  np0 = _sh_ljs_unsigned_right_shift_rjs_inline(shr, &np1, &np0);
  np0 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np0)));
  np4 = _sh_ljs_bit_xor_rjs_inline(shr, &np1, &np0);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[54] /*capacity_mask*/, get_read_prop_cache(shUnit) + 298);
  np3 = _sh_ljs_bit_and_rjs_inline(shr, &np4, &locals.t5);
  np1 = _sh_ljs_double(1);
  np0 = _sh_ljs_double(0);
  goto L1;
L1:
  ;
  // PhiInst
  // PhiInst
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[51] /*entries*/, get_read_prop_cache(shUnit) + 299);
  locals.t5 = _sh_ljs_get_by_val_rjs(shr,&locals.t5, &np3);
  np8 = _sh_ljs_bool(locals.t5.raw == np5.raw);
  np6 = np3;
  np7 = np0;
  if(_sh_ljs_get_bool(np8)) goto L17;
  goto L2;

L2:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[61] /*hash*/, get_read_prop_cache(shUnit) + 300);
  np8 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t6, np4));
  if(_sh_ljs_get_bool(np8)) goto L3;
  goto L4;

L3:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[62] /*key*/, get_read_prop_cache(shUnit) + 301);
  np8 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t6, locals.t2));
  if(_sh_ljs_get_bool(np8)) goto L16;
  goto L4;

L4:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[60] /*psl*/, get_read_prop_cache(shUnit) + 302);
  np8 = _sh_ljs_bool(_sh_ljs_greater_rjs_inline(shr, &np7, &locals.t6));
  if(_sh_ljs_get_bool(np8)) goto L6;
  goto L5;

L5:
  ;
  np8 = _sh_ljs_double(_sh_ljs_get_double(np7) + _sh_ljs_get_double(np1));
  np0 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np8)));
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[54] /*capacity_mask*/, get_read_prop_cache(shUnit) + 303);
  np8 = _sh_ljs_double(_sh_ljs_get_double(np6) + _sh_ljs_get_double(np1));
  np3 = _sh_ljs_bit_and_rjs_inline(shr, &np8, &locals.t6);
  goto L1;
L6:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[52] /*size*/, get_read_prop_cache(shUnit) + 304);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[55] /*grow_at*/, get_read_prop_cache(shUnit) + 305);
  np8 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t7, &locals.t6));
  if(_sh_ljs_get_bool(np8)) goto L15;
  goto L7;

L7:
  ;
  frame[5] = _sh_ljs_load_from_env(locals.t4, 36);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t3;
  frame[2] = np6;
  frame[1] = locals.t5;
  np8 = _sh_ljs_call(shr, frame, 3);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[57] /*tail*/, get_read_prop_cache(shUnit) + 306);
  locals.t7 = _sh_ljs_load_from_env(locals.t4, 11);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 307);
  locals.t7 = _sh_ljs_new_object_with_parent(shr, &locals.t7);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[58] /*prev*/, &locals.t6, get_write_prop_cache(shUnit) + 235);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[59] /*next*/, &np5, get_write_prop_cache(shUnit) + 236);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[60] /*psl*/, &np7, get_write_prop_cache(shUnit) + 237);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[61] /*hash*/, &np4, get_write_prop_cache(shUnit) + 238);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[62] /*key*/, &locals.t2, get_write_prop_cache(shUnit) + 239);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[63] /*value*/, &locals.t1, get_write_prop_cache(shUnit) + 240);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[57] /*tail*/, get_read_prop_cache(shUnit) + 308);
  np8 = _sh_ljs_double(-1);
  np8 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t8, np8));
  if(_sh_ljs_get_bool(np8)) goto L13;
  goto L8;

L8:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[51] /*entries*/, get_read_prop_cache(shUnit) + 309);
  np8 = _sh_ljs_double(_sh_ljs_to_uint32_rjs_inline(shr, &locals.t8));
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[105] /*length*/, get_read_prop_cache(shUnit) + 310);
  np8 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np8, &locals.t9));
  if(_sh_ljs_get_bool(np8)) goto L10;
  goto L9;

L9:
  ;
  locals.t11 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[11] /*Error*/, get_read_prop_cache(shUnit) + 311);
  locals.t10 = _sh_ljs_create_this(shr, &locals.t11, &locals.t11, get_read_prop_cache(shUnit) + 312);
  frame[3] = _sh_ljs_get_string(shr, get_symbols(shUnit)[106] /*Index out of bounds*/);
  frame[6] = locals.t11;
  frame[5] = locals.t11;
  frame[4] = locals.t10;
  locals.t9 = _sh_ljs_call(shr, frame, 1);
  locals.t9 = _sh_ljs_is_object(locals.t9) ? locals.t9 : locals.t10;
  _sh_throw(shr, locals.t9);

L10:
  ;
  locals.t6 = _sh_ljs_get_by_val_rjs(shr,&locals.t6, &locals.t8);
  np8 = _sh_ljs_bool(locals.t6.raw == np5.raw);
  if(_sh_ljs_get_bool(np8)) goto L12;
  goto L11;

L11:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t6, get_symbols(shUnit)[59] /*next*/, &locals.t7, get_write_prop_cache(shUnit) + 241);
  goto L14;
L12:
  ;
  locals.t6 = _sh_ljs_load_from_env(locals.t4, 0);
  locals.t8 = _sh_ljs_create_this(shr, &locals.t6, &locals.t6, get_read_prop_cache(shUnit) + 313);
  frame[6] = locals.t6;
  frame[5] = locals.t6;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t6 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t6);

L13:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[56] /*head*/, &locals.t7, get_write_prop_cache(shUnit) + 242);
  goto L14;
L14:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[57] /*tail*/, &np6, get_write_prop_cache(shUnit) + 243);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[51] /*entries*/, get_read_prop_cache(shUnit) + 314);
  _sh_ljs_put_by_val_numeric_loose_rjs(shr,&locals.t6, np6, &locals.t7);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[52] /*size*/, get_read_prop_cache(shUnit) + 315);
  locals.t6 = _sh_ljs_add_rjs_inline(shr, &locals.t6, &np1);
  np8 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t6));
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[52] /*size*/, &np8, get_write_prop_cache(shUnit) + 244);
  goto L26;
L15:
  ;
  frame[5] = _sh_ljs_load_from_env(locals.t4, 37);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t3;
  np8 = _sh_ljs_call(shr, frame, 1);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[54] /*capacity_mask*/, get_read_prop_cache(shUnit) + 316);
  np3 = _sh_ljs_bit_and_rjs_inline(shr, &np4, &locals.t6);
  np0 = _sh_ljs_double(0);
  goto L1;
L16:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t5, get_symbols(shUnit)[63] /*value*/, &locals.t1, get_write_prop_cache(shUnit) + 245);
  goto L26;
L17:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[52] /*size*/, get_read_prop_cache(shUnit) + 317);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[55] /*grow_at*/, get_read_prop_cache(shUnit) + 318);
  np8 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t6, &locals.t5));
  if(_sh_ljs_get_bool(np8)) goto L27;
  goto L18;

L18:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[57] /*tail*/, get_read_prop_cache(shUnit) + 319);
  locals.t6 = _sh_ljs_load_from_env(locals.t4, 11);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 320);
  locals.t6 = _sh_ljs_new_object_with_parent(shr, &locals.t6);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t6, get_symbols(shUnit)[58] /*prev*/, &locals.t5, get_write_prop_cache(shUnit) + 246);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t6, get_symbols(shUnit)[59] /*next*/, &np5, get_write_prop_cache(shUnit) + 247);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t6, get_symbols(shUnit)[60] /*psl*/, &np7, get_write_prop_cache(shUnit) + 248);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t6, get_symbols(shUnit)[61] /*hash*/, &np4, get_write_prop_cache(shUnit) + 249);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t6, get_symbols(shUnit)[62] /*key*/, &locals.t2, get_write_prop_cache(shUnit) + 250);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t6, get_symbols(shUnit)[63] /*value*/, &locals.t1, get_write_prop_cache(shUnit) + 251);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[57] /*tail*/, get_read_prop_cache(shUnit) + 321);
  np7 = _sh_ljs_double(-1);
  np7 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t7, np7));
  if(_sh_ljs_get_bool(np7)) goto L24;
  goto L19;

L19:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[51] /*entries*/, get_read_prop_cache(shUnit) + 322);
  np7 = _sh_ljs_double(_sh_ljs_to_uint32_rjs_inline(shr, &locals.t7));
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[105] /*length*/, get_read_prop_cache(shUnit) + 323);
  np7 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np7, &locals.t8));
  if(_sh_ljs_get_bool(np7)) goto L21;
  goto L20;

L20:
  ;
  locals.t10 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[11] /*Error*/, get_read_prop_cache(shUnit) + 324);
  locals.t9 = _sh_ljs_create_this(shr, &locals.t10, &locals.t10, get_read_prop_cache(shUnit) + 325);
  frame[3] = _sh_ljs_get_string(shr, get_symbols(shUnit)[106] /*Index out of bounds*/);
  frame[6] = locals.t10;
  frame[5] = locals.t10;
  frame[4] = locals.t9;
  locals.t8 = _sh_ljs_call(shr, frame, 1);
  locals.t8 = _sh_ljs_is_object(locals.t8) ? locals.t8 : locals.t9;
  _sh_throw(shr, locals.t8);

L21:
  ;
  locals.t5 = _sh_ljs_get_by_val_rjs(shr,&locals.t5, &locals.t7);
  np7 = _sh_ljs_bool(locals.t5.raw == np5.raw);
  if(_sh_ljs_get_bool(np7)) goto L23;
  goto L22;

L22:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t5, get_symbols(shUnit)[59] /*next*/, &locals.t6, get_write_prop_cache(shUnit) + 252);
  goto L25;
L23:
  ;
  locals.t5 = _sh_ljs_load_from_env(locals.t4, 0);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t5, &locals.t5, get_read_prop_cache(shUnit) + 326);
  frame[6] = locals.t5;
  frame[5] = locals.t5;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t5);

L24:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[56] /*head*/, &locals.t6, get_write_prop_cache(shUnit) + 253);
  goto L25;
L25:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[57] /*tail*/, &np6, get_write_prop_cache(shUnit) + 254);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[51] /*entries*/, get_read_prop_cache(shUnit) + 327);
  _sh_ljs_put_by_val_numeric_loose_rjs(shr,&locals.t5, np6, &locals.t6);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[52] /*size*/, get_read_prop_cache(shUnit) + 328);
  locals.t5 = _sh_ljs_add_rjs_inline(shr, &locals.t5, &np1);
  np6 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t5));
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[52] /*size*/, &np6, get_write_prop_cache(shUnit) + 255);
  goto L26;
L26:
  ;
  _sh_leave(shr, &locals.head, frame);
  return np5;

L27:
  ;
  frame[5] = _sh_ljs_load_from_env(locals.t4, 37);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t3;
  np6 = _sh_ljs_call(shr, frame, 1);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[54] /*capacity_mask*/, get_read_prop_cache(shUnit) + 329);
  np3 = _sh_ljs_bit_and_rjs_inline(shr, &np4, &locals.t5);
  np0 = _sh_ljs_double(0);
  goto L1;}
// examples/reactive_exp/reactive_core_nobigint.js:1445:1
static SHLegacyValue _43__M0MP38opraying8reactive16ReactiveTopology8Topology5alloc(SHRuntime *shr) {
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
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 11);
  locals.head.count =10;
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
  SHLegacyValue np0 = _sh_ljs_undefined();
  SHLegacyValue np1 = _sh_ljs_undefined();
  SHLegacyValue np2 = _sh_ljs_undefined();
  SHLegacyValue np3 = _sh_ljs_undefined();
  SHLegacyValue np4 = _sh_ljs_undefined();

L0:
  ;
  locals.t0 = _sh_ljs_param(frame, 1);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[17] /*free*/, get_read_prop_cache(shUnit) + 330);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 331);
  np1 = _sh_ljs_undefined();
  np3 = _sh_ljs_double(0);
  np0 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t2, np3));
  locals.t1 = _sh_ljs_undefined();
  if(_sh_ljs_get_bool(np0)) goto L2;
  goto L1;

L1:
  ;
  np0 = _sh_ljs_double(1);
  np0 = _sh_ljs_sub_rjs_inline(shr, &locals.t2, &np0);
  np0 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np0)));
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 332);
  locals.t1 = _sh_ljs_get_by_val_rjs(shr,&locals.t2, &np0);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[15] /*len*/, &np0, get_write_prop_cache(shUnit) + 256);
  goto L2;
L2:
  ;
  // PhiInst
  locals.t4 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t8 = _sh_ljs_param(frame, 2);
  np0 = _sh_ljs_bool(locals.t1.raw == np1.raw);
  if(_sh_ljs_get_bool(np0)) goto L21;
  goto L3;

L3:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 333);
  np0 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t1, &np3));
  if(_sh_ljs_get_bool(np0)) goto L20;
  goto L4;

L4:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 334);
  np0 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t1, &locals.t3));
  if(_sh_ljs_get_bool(np0)) goto L20;
  goto L5;

L5:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 335);
  locals.t2 = _sh_ljs_get_by_val_rjs(shr,&locals.t2, &locals.t1);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[65] /*generation*/, get_read_prop_cache(shUnit) + 336);
  np0 = _sh_ljs_double(1);
  locals.t3 = _sh_ljs_add_rjs_inline(shr, &locals.t3, &np0);
  np2 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t3));
  np4 = _sh_ljs_bool(_sh_ljs_get_double(np2) <= _sh_ljs_get_double(np3));
  np0 = _sh_ljs_double(1);
  if(_sh_ljs_get_bool(np4)) goto L7;
  goto L6;

L6:
  ;
  np0 = np2;
  goto L7;
L7:
  ;
  // PhiInst
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[64] /*kind*/, &locals.t8, get_write_prop_cache(shUnit) + 257);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[65] /*generation*/, &np0, get_write_prop_cache(shUnit) + 258);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[66] /*state*/, &np3, get_write_prop_cache(shUnit) + 259);
  np0 = _sh_ljs_bool(false);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[67] /*lazy_eval*/, &np0, get_write_prop_cache(shUnit) + 260);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[68] /*running*/, &np0, get_write_prop_cache(shUnit) + 261);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[69] /*track_cursor*/, &np3, get_write_prop_cache(shUnit) + 262);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[70] /*run*/, &np1, get_write_prop_cache(shUnit) + 263);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[71] /*on_release*/, &np1, get_write_prop_cache(shUnit) + 264);
  np2 = _sh_ljs_double(-1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[72] /*updated_at*/, &np2, get_write_prop_cache(shUnit) + 265);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[73] /*src_id*/, get_read_prop_cache(shUnit) + 337);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 338);
  np4 = _sh_ljs_bool(_sh_ljs_less_equal_rjs_inline(shr, &np3, &locals.t5));
  if(_sh_ljs_get_bool(np4)) goto L9;
  goto L8;

L8:
  ;
  locals.t5 = _sh_ljs_load_from_env(locals.t4, 0);
  locals.t6 = _sh_ljs_create_this(shr, &locals.t5, &locals.t5, get_read_prop_cache(shUnit) + 339);
  frame[5] = locals.t5;
  frame[4] = locals.t5;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t5);

L9:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[15] /*len*/, &np3, get_write_prop_cache(shUnit) + 266);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[74] /*src_slot*/, get_read_prop_cache(shUnit) + 340);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 341);
  np4 = _sh_ljs_bool(_sh_ljs_less_equal_rjs_inline(shr, &np3, &locals.t5));
  if(_sh_ljs_get_bool(np4)) goto L11;
  goto L10;

L10:
  ;
  locals.t5 = _sh_ljs_load_from_env(locals.t4, 0);
  locals.t6 = _sh_ljs_create_this(shr, &locals.t5, &locals.t5, get_read_prop_cache(shUnit) + 342);
  frame[5] = locals.t5;
  frame[4] = locals.t5;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t5);

L11:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[15] /*len*/, &np3, get_write_prop_cache(shUnit) + 267);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[75] /*src_proj*/, &np1, get_write_prop_cache(shUnit) + 268);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[76] /*src_seen*/, &np1, get_write_prop_cache(shUnit) + 269);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[77] /*obs_id*/, get_read_prop_cache(shUnit) + 343);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 344);
  np4 = _sh_ljs_bool(_sh_ljs_less_equal_rjs_inline(shr, &np3, &locals.t5));
  if(_sh_ljs_get_bool(np4)) goto L13;
  goto L12;

L12:
  ;
  locals.t5 = _sh_ljs_load_from_env(locals.t4, 0);
  locals.t6 = _sh_ljs_create_this(shr, &locals.t5, &locals.t5, get_read_prop_cache(shUnit) + 345);
  frame[5] = locals.t5;
  frame[4] = locals.t5;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t5);

L13:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[15] /*len*/, &np3, get_write_prop_cache(shUnit) + 270);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[78] /*obs_slot*/, get_read_prop_cache(shUnit) + 346);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 347);
  np4 = _sh_ljs_bool(_sh_ljs_less_equal_rjs_inline(shr, &np3, &locals.t5));
  if(_sh_ljs_get_bool(np4)) goto L15;
  goto L14;

L14:
  ;
  locals.t5 = _sh_ljs_load_from_env(locals.t4, 0);
  locals.t6 = _sh_ljs_create_this(shr, &locals.t5, &locals.t5, get_read_prop_cache(shUnit) + 348);
  frame[5] = locals.t5;
  frame[4] = locals.t5;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t5);

L15:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[15] /*len*/, &np3, get_write_prop_cache(shUnit) + 271);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[79] /*obs_proj*/, &np1, get_write_prop_cache(shUnit) + 272);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[19] /*owner*/, &np2, get_write_prop_cache(shUnit) + 273);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[80] /*owner_slot*/, &np2, get_write_prop_cache(shUnit) + 274);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[81] /*owned*/, get_read_prop_cache(shUnit) + 349);
  np2 = _sh_ljs_bool(locals.t3.raw == np1.raw);
  if(_sh_ljs_get_bool(np2)) goto L19;
  goto L16;

L16:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 350);
  np2 = _sh_ljs_bool(_sh_ljs_less_equal_rjs_inline(shr, &np3, &locals.t5));
  if(_sh_ljs_get_bool(np2)) goto L18;
  goto L17;

L17:
  ;
  locals.t5 = _sh_ljs_load_from_env(locals.t4, 0);
  locals.t6 = _sh_ljs_create_this(shr, &locals.t5, &locals.t5, get_read_prop_cache(shUnit) + 351);
  frame[5] = locals.t5;
  frame[4] = locals.t5;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t5);

L18:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[15] /*len*/, &np3, get_write_prop_cache(shUnit) + 275);
  goto L19;
L19:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[82] /*cleanups*/, &np1, get_write_prop_cache(shUnit) + 276);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[83] /*context*/, &np1, get_write_prop_cache(shUnit) + 277);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[84] /*parking*/, &np1, get_write_prop_cache(shUnit) + 278);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[85] /*handle*/, &np0, get_write_prop_cache(shUnit) + 279);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[86] /*disposed*/, &np0, get_write_prop_cache(shUnit) + 280);
  _sh_leave(shr, &locals.head, frame);
  return locals.t1;

L20:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t4, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 352);
  frame[5] = locals.t1;
  frame[4] = locals.t1;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L21:
  ;
  frame[4] = _sh_ljs_load_from_env(locals.t4, 32);
  frame[2] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 353);
  locals.t1 = _sh_ljs_load_from_env(locals.t4, 12);
  locals.t4 = _sh_ljs_load_from_env(locals.t4, 8);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 354);
  locals.t7 = _sh_ljs_new_object_with_parent(shr, &locals.t5);
  locals.t5 = _sh_ljs_new_array(shr, 0);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[14] /*buf*/, &locals.t5, get_write_prop_cache(shUnit) + 281);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[15] /*len*/, &np3, get_write_prop_cache(shUnit) + 282);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 355);
  locals.t6 = _sh_ljs_new_object_with_parent(shr, &locals.t5);
  locals.t5 = _sh_ljs_new_array(shr, 0);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t6, get_symbols(shUnit)[14] /*buf*/, &locals.t5, get_write_prop_cache(shUnit) + 283);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t6, get_symbols(shUnit)[15] /*len*/, &np3, get_write_prop_cache(shUnit) + 284);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 356);
  locals.t5 = _sh_ljs_new_object_with_parent(shr, &locals.t5);
  locals.t9 = _sh_ljs_new_array(shr, 0);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t5, get_symbols(shUnit)[14] /*buf*/, &locals.t9, get_write_prop_cache(shUnit) + 285);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t5, get_symbols(shUnit)[15] /*len*/, &np3, get_write_prop_cache(shUnit) + 286);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 357);
  locals.t4 = _sh_ljs_new_object_with_parent(shr, &locals.t4);
  locals.t9 = _sh_ljs_new_array(shr, 0);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[14] /*buf*/, &locals.t9, get_write_prop_cache(shUnit) + 287);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[15] /*len*/, &np3, get_write_prop_cache(shUnit) + 288);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 358);
  locals.t1 = _sh_ljs_new_object_with_parent(shr, &locals.t1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[64] /*kind*/, &locals.t8, get_write_prop_cache(shUnit) + 289);
  np0 = _sh_ljs_double(1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[65] /*generation*/, &np0, get_write_prop_cache(shUnit) + 290);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[66] /*state*/, &np3, get_write_prop_cache(shUnit) + 291);
  np2 = _sh_ljs_bool(false);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[67] /*lazy_eval*/, &np2, get_write_prop_cache(shUnit) + 292);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[68] /*running*/, &np2, get_write_prop_cache(shUnit) + 293);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[69] /*track_cursor*/, &np3, get_write_prop_cache(shUnit) + 294);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[70] /*run*/, &np1, get_write_prop_cache(shUnit) + 295);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[71] /*on_release*/, &np1, get_write_prop_cache(shUnit) + 296);
  np3 = _sh_ljs_double(-1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[72] /*updated_at*/, &np3, get_write_prop_cache(shUnit) + 297);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[73] /*src_id*/, &locals.t7, get_write_prop_cache(shUnit) + 298);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[74] /*src_slot*/, &locals.t6, get_write_prop_cache(shUnit) + 299);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[75] /*src_proj*/, &np1, get_write_prop_cache(shUnit) + 300);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[76] /*src_seen*/, &np1, get_write_prop_cache(shUnit) + 301);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[77] /*obs_id*/, &locals.t5, get_write_prop_cache(shUnit) + 302);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[78] /*obs_slot*/, &locals.t4, get_write_prop_cache(shUnit) + 303);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[79] /*obs_proj*/, &np1, get_write_prop_cache(shUnit) + 304);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[19] /*owner*/, &np3, get_write_prop_cache(shUnit) + 305);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[80] /*owner_slot*/, &np3, get_write_prop_cache(shUnit) + 306);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[81] /*owned*/, &np1, get_write_prop_cache(shUnit) + 307);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[82] /*cleanups*/, &np1, get_write_prop_cache(shUnit) + 308);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[83] /*context*/, &np1, get_write_prop_cache(shUnit) + 309);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[84] /*parking*/, &np1, get_write_prop_cache(shUnit) + 310);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[85] /*handle*/, &np2, get_write_prop_cache(shUnit) + 311);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[86] /*disposed*/, &np2, get_write_prop_cache(shUnit) + 312);
  frame[5] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  frame[1] = locals.t1;
  np1 = _sh_ljs_call(shr, frame, 2);
  locals.t0 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 359);
  locals.t0 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 360);
  np0 = _sh_ljs_sub_rjs_inline(shr, &locals.t0, &np0);
  np0 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np0)));
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:1571:1
static SHLegacyValue _44__M0MP38opraying8reactive16ReactiveTopology8Topology7release(SHRuntime *shr) {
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
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 11);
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

L0:
  ;
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t1 = _sh_ljs_param(frame, 1);
  locals.t3 = _sh_ljs_param(frame, 2);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 361);
  np1 = _sh_ljs_double(0);
  np0 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t3, &np1));
  if(_sh_ljs_get_bool(np0)) goto L30;
  goto L1;

L1:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 362);
  np0 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t3, &locals.t4));
  if(_sh_ljs_get_bool(np0)) goto L30;
  goto L2;

L2:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 363);
  locals.t2 = _sh_ljs_get_by_val_rjs(shr,&locals.t2, &locals.t3);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[84] /*parking*/, get_read_prop_cache(shUnit) + 364);
  np0 = _sh_ljs_undefined();
  np2 = _sh_ljs_bool(locals.t2.raw == np0.raw);
  if(_sh_ljs_get_bool(np2)) goto L11;
  goto L3;

L3:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[104] /*parked*/, get_read_prop_cache(shUnit) + 365);
  if(_sh_ljs_to_boolean(locals.t4)) goto L4;
  goto L5;

L4:
  ;
  np2 = _sh_ljs_bool(false);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[104] /*parked*/, &np2, get_write_prop_cache(shUnit) + 313);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[26] /*parked_count*/, get_read_prop_cache(shUnit) + 366);
  np2 = _sh_ljs_double(1);
  np2 = _sh_ljs_sub_rjs_inline(shr, &locals.t4, &np2);
  np2 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np2)));
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[26] /*parked_count*/, &np2, get_write_prop_cache(shUnit) + 314);
  goto L5;
L5:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[130] /*deferred*/, get_read_prop_cache(shUnit) + 367);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 368);
  np2 = _sh_ljs_bool(_sh_ljs_less_equal_rjs_inline(shr, &np1, &locals.t4));
  if(_sh_ljs_get_bool(np2)) goto L7;
  goto L6;

L6:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t5 = _sh_ljs_create_this(shr, &locals.t4, &locals.t4, get_read_prop_cache(shUnit) + 369);
  frame[5] = locals.t4;
  frame[4] = locals.t4;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t4);

L7:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[15] /*len*/, &np1, get_write_prop_cache(shUnit) + 315);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 370);
  np2 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t3, &np1));
  if(_sh_ljs_get_bool(np2)) goto L10;
  goto L8;

L8:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 371);
  np2 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t3, &locals.t4));
  if(_sh_ljs_get_bool(np2)) goto L10;
  goto L9;

L9:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 372);
  locals.t2 = _sh_ljs_get_by_val_rjs(shr,&locals.t2, &locals.t3);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[84] /*parking*/, &np0, get_write_prop_cache(shUnit) + 316);
  goto L11;
L10:
  ;
  locals.t2 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t4 = _sh_ljs_create_this(shr, &locals.t2, &locals.t2, get_read_prop_cache(shUnit) + 373);
  frame[5] = locals.t2;
  frame[4] = locals.t2;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t2 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t2);

L11:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 374);
  np2 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t3, &np1));
  if(_sh_ljs_get_bool(np2)) goto L29;
  goto L12;

L12:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 375);
  np2 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t3, &locals.t4));
  if(_sh_ljs_get_bool(np2)) goto L29;
  goto L13;

L13:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 376);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t2, &locals.t3);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[83] /*context*/, get_read_prop_cache(shUnit) + 377);
  goto L14;
L14:
  ;
  // PhiInst
  np2 = _sh_ljs_bool(locals.t5.raw == np0.raw);
  locals.t2 = locals.t5;
  if(_sh_ljs_get_bool(np2)) goto L17;
  goto L15;

L15:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[89] /*origin*/, get_read_prop_cache(shUnit) + 378);
  np2 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t6, locals.t3));
  if(_sh_ljs_get_bool(np2)) goto L16;
  goto L17;

L16:
  ;
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[90] /*release*/, get_read_prop_cache(shUnit) + 379);
  frame[5] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t6 = _sh_ljs_call(shr, frame, 0);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[87] /*parent*/, get_read_prop_cache(shUnit) + 380);
  goto L14;
L17:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[83] /*context*/, &locals.t2, get_write_prop_cache(shUnit) + 317);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 381);
  np2 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t3, &np1));
  if(_sh_ljs_get_bool(np2)) goto L28;
  goto L18;

L18:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 382);
  np2 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t3, &locals.t4));
  if(_sh_ljs_get_bool(np2)) goto L28;
  goto L19;

L19:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 383);
  locals.t2 = _sh_ljs_get_by_val_rjs(shr,&locals.t2, &locals.t3);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[83] /*context*/, &np0, get_write_prop_cache(shUnit) + 318);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 384);
  np2 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t3, &np1));
  if(_sh_ljs_get_bool(np2)) goto L27;
  goto L20;

L20:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 385);
  np2 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t3, &locals.t4));
  if(_sh_ljs_get_bool(np2)) goto L27;
  goto L21;

L21:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 386);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t2, &locals.t3);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[70] /*run*/, &np0, get_write_prop_cache(shUnit) + 319);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[71] /*on_release*/, get_read_prop_cache(shUnit) + 387);
  np2 = _sh_ljs_bool(locals.t2.raw == np0.raw);
  if(_sh_ljs_get_bool(np2)) goto L23;
  goto L22;

L22:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[71] /*on_release*/, &np0, get_write_prop_cache(shUnit) + 320);
  frame[5] = _sh_ljs_undefined();
  frame[4] = locals.t2;
  frame[3] = _sh_ljs_undefined();
  locals.t2 = _sh_ljs_call(shr, frame, 0);
  goto L23;
L23:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 388);
  np1 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t3, &np1));
  if(_sh_ljs_get_bool(np1)) goto L26;
  goto L24;

L24:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 389);
  np1 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t3, &locals.t4));
  if(_sh_ljs_get_bool(np1)) goto L26;
  goto L25;

L25:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 390);
  locals.t2 = _sh_ljs_get_by_val_rjs(shr,&locals.t2, &locals.t3);
  np1 = _sh_ljs_double(5);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[64] /*kind*/, &np1, get_write_prop_cache(shUnit) + 321);
  np1 = _sh_ljs_bool(false);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[85] /*handle*/, &np1, get_write_prop_cache(shUnit) + 322);
  np1 = _sh_ljs_bool(true);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[86] /*disposed*/, &np1, get_write_prop_cache(shUnit) + 323);
  frame[4] = _sh_ljs_load_from_env(locals.t0, 33);
  frame[2] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[17] /*free*/, get_read_prop_cache(shUnit) + 391);
  frame[5] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  frame[1] = locals.t3;
  np1 = _sh_ljs_call(shr, frame, 2);
  _sh_leave(shr, &locals.head, frame);
  return np0;

L26:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 392);
  frame[5] = locals.t1;
  frame[4] = locals.t1;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L27:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 393);
  frame[5] = locals.t1;
  frame[4] = locals.t1;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L28:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 394);
  frame[5] = locals.t1;
  frame[4] = locals.t1;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L29:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 395);
  frame[5] = locals.t1;
  frame[4] = locals.t1;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L30:
  ;
  locals.t0 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t1 = _sh_ljs_create_this(shr, &locals.t0, &locals.t0, get_read_prop_cache(shUnit) + 396);
  frame[5] = locals.t0;
  frame[4] = locals.t0;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t0 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t0);
}
// examples/reactive_exp/reactive_core_nobigint.js:1595:1
static SHLegacyValue _45__M0MP38opraying8reactive16ReactiveTopology8Topology11computation(SHRuntime *shr) {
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
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 11);
  locals.head.count =8;
  SHUnit *shUnit = shr->units[unit_index];
  locals.t0 = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_undefined();
  locals.t2 = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_undefined();
  locals.t6 = _sh_ljs_undefined();
  locals.t7 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();
  SHLegacyValue np1 = _sh_ljs_undefined();
  SHLegacyValue np2 = _sh_ljs_undefined();
  SHLegacyValue np3 = _sh_ljs_undefined();
  SHLegacyValue np4 = _sh_ljs_undefined();
  SHLegacyValue np5 = _sh_ljs_undefined();

L0:
  ;
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t3 = _sh_ljs_param(frame, 1);
  frame[4] = _sh_ljs_load_from_env(locals.t0, 39);
  np0 = _sh_ljs_undefined();
  frame[1] = _sh_ljs_param(frame, 2);
  frame[5] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  frame[2] = locals.t3;
  locals.t1 = _sh_ljs_call(shr, frame, 2);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[19] /*owner*/, get_read_prop_cache(shUnit) + 397);
  np2 = _sh_ljs_double(0);
  np3 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t4, &np2));
  np1 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np3)) goto L1;
  goto L6;

L1:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 398);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 399);
  np5 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t4, &locals.t2));
  np3 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np5)) goto L2;
  goto L5;

L2:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 400);
  np5 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t4, &np2));
  if(_sh_ljs_get_bool(np5)) goto L32;
  goto L3;

L3:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 401);
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t4, &locals.t5));
  if(_sh_ljs_get_bool(np5)) goto L32;
  goto L4;

L4:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 402);
  locals.t2 = _sh_ljs_get_by_val_rjs(shr,&locals.t2, &locals.t4);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[86] /*disposed*/, get_read_prop_cache(shUnit) + 403);
  np3 = _sh_ljs_bool(!_sh_ljs_to_boolean(locals.t2));
  goto L5;
L5:
  ;
  // PhiInst
  np1 = np3;
  goto L6;
L6:
  ;
  // PhiInst
  locals.t5 = _sh_ljs_undefined();
  if(_sh_ljs_get_bool(np1)) goto L7;
  goto L10;

L7:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 404);
  np1 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t4, &np2));
  if(_sh_ljs_get_bool(np1)) goto L31;
  goto L8;

L8:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 405);
  np1 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t4, &locals.t6));
  if(_sh_ljs_get_bool(np1)) goto L31;
  goto L9;

L9:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 406);
  locals.t2 = _sh_ljs_get_by_val_rjs(shr,&locals.t2, &locals.t4);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[83] /*context*/, get_read_prop_cache(shUnit) + 407);
  goto L10;
L10:
  ;
  // PhiInst
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 408);
  np1 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t1, &np2));
  if(_sh_ljs_get_bool(np1)) goto L30;
  goto L11;

L11:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 409);
  np1 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t1, &locals.t6));
  if(_sh_ljs_get_bool(np1)) goto L30;
  goto L12;

L12:
  ;
  locals.t7 = _sh_ljs_param(frame, 3);
  locals.t6 = _sh_ljs_param(frame, 4);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 410);
  locals.t2 = _sh_ljs_get_by_val_rjs(shr,&locals.t2, &locals.t1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[70] /*run*/, &locals.t7, get_write_prop_cache(shUnit) + 324);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[71] /*on_release*/, &locals.t6, get_write_prop_cache(shUnit) + 325);
  np3 = _sh_ljs_double(1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[66] /*state*/, &np3, get_write_prop_cache(shUnit) + 326);
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t4, &np2));
  np1 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np5)) goto L13;
  goto L18;

L13:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 411);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 412);
  np5 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t4, &locals.t6));
  np4 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np5)) goto L14;
  goto L17;

L14:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 413);
  np5 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t4, &np2));
  if(_sh_ljs_get_bool(np5)) goto L29;
  goto L15;

L15:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 414);
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t4, &locals.t7));
  if(_sh_ljs_get_bool(np5)) goto L29;
  goto L16;

L16:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 415);
  locals.t6 = _sh_ljs_get_by_val_rjs(shr,&locals.t6, &locals.t4);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[86] /*disposed*/, get_read_prop_cache(shUnit) + 416);
  np4 = _sh_ljs_bool(!_sh_ljs_to_boolean(locals.t6));
  goto L17;
L17:
  ;
  // PhiInst
  np1 = np4;
  goto L18;
L18:
  ;
  // PhiInst
  locals.t6 = _sh_ljs_double(-1);
  if(_sh_ljs_get_bool(np1)) goto L19;
  goto L20;

L19:
  ;
  locals.t6 = locals.t4;
  goto L20;
L20:
  ;
  // PhiInst
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[19] /*owner*/, &locals.t6, get_write_prop_cache(shUnit) + 327);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[83] /*context*/, &locals.t5, get_write_prop_cache(shUnit) + 328);
  if(_sh_ljs_get_bool(np1)) goto L21;
  goto L27;

L21:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 417);
  np1 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t4, &np2));
  if(_sh_ljs_get_bool(np1)) goto L28;
  goto L22;

L22:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 418);
  np1 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t4, &locals.t5));
  if(_sh_ljs_get_bool(np1)) goto L28;
  goto L23;

L23:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 419);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t3, &locals.t4);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[65] /*generation*/, get_read_prop_cache(shUnit) + 420);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[81] /*owned*/, get_read_prop_cache(shUnit) + 421);
  np1 = _sh_ljs_bool(locals.t3.raw == np0.raw);
  if(_sh_ljs_get_bool(np1)) goto L25;
  goto L24;

L24:
  ;
  frame[4] = _sh_ljs_load_from_env(locals.t0, 32);
  locals.t6 = _sh_ljs_new_object_with_buffer(shr, shUnit, 2, 1);
  _sh_prstore(shr, &locals.t6, 0, &locals.t1);
  _sh_prstore(shr, &locals.t6, 1, &locals.t5);
  frame[5] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  frame[2] = locals.t3;
  frame[1] = locals.t6;
  np1 = _sh_ljs_call(shr, frame, 2);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 422);
  np1 = _sh_ljs_sub_rjs_inline(shr, &locals.t3, &np3);
  np1 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np1)));
  goto L26;
L25:
  ;
  locals.t3 = _sh_ljs_load_from_env(locals.t0, 13);
  locals.t6 = _sh_ljs_new_object_with_buffer(shr, shUnit, 2, 1);
  _sh_prstore(shr, &locals.t6, 0, &locals.t1);
  _sh_prstore(shr, &locals.t6, 1, &locals.t5);
  locals.t5 = _sh_ljs_new_array(shr, 1);
  _sh_ljs_define_own_in_dense_array(shr, &locals.t5, &locals.t6, 0);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 423);
  locals.t3 = _sh_ljs_new_object_with_parent(shr, &locals.t3);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[14] /*buf*/, &locals.t5, get_write_prop_cache(shUnit) + 329);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[15] /*len*/, &np3, get_write_prop_cache(shUnit) + 330);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[81] /*owned*/, &locals.t3, get_write_prop_cache(shUnit) + 331);
  np1 = _sh_ljs_double(0);
  goto L26;
L26:
  ;
  // PhiInst
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[80] /*owner_slot*/, &np1, get_write_prop_cache(shUnit) + 332);
  goto L27;
L27:
  ;
  _sh_leave(shr, &locals.head, frame);
  return locals.t1;

L28:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 424);
  frame[5] = locals.t1;
  frame[4] = locals.t1;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L29:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 425);
  frame[5] = locals.t1;
  frame[4] = locals.t1;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L30:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 426);
  frame[5] = locals.t1;
  frame[4] = locals.t1;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L31:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 427);
  frame[5] = locals.t1;
  frame[4] = locals.t1;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L32:
  ;
  locals.t0 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t1 = _sh_ljs_create_this(shr, &locals.t0, &locals.t0, get_read_prop_cache(shUnit) + 428);
  frame[5] = locals.t0;
  frame[4] = locals.t0;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t0 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t0);
}
// examples/reactive_exp/reactive_core_nobigint.js:1679:1
static SHLegacyValue _46__M0MP38opraying8reactive16ReactiveTopology8Topology4live(SHRuntime *shr) {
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

L0:
  ;
  locals.t2 = _sh_ljs_param(frame, 2);
  np2 = _sh_ljs_double(0);
  np0 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &np2));
  np4 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np0)) goto L2;
  goto L1;

L1:
  ;
  _sh_leave(shr, &locals.head, frame);
  return np4;

L2:
  ;
  locals.t1 = _sh_ljs_param(frame, 1);
  locals.t0 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 429);
  locals.t0 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 430);
  np1 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &locals.t0));
  np0 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np1)) goto L3;
  goto L17;

L3:
  ;
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 431);
  np1 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np2));
  if(_sh_ljs_get_bool(np1)) goto L19;
  goto L4;

L4:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 432);
  np1 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t4));
  if(_sh_ljs_get_bool(np1)) goto L19;
  goto L5;

L5:
  ;
  locals.t4 = _sh_ljs_param(frame, 3);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 433);
  locals.t3 = _sh_ljs_get_by_val_rjs(shr,&locals.t3, &locals.t2);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[65] /*generation*/, get_read_prop_cache(shUnit) + 434);
  np3 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t3, locals.t4));
  np1 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np3)) goto L6;
  goto L16;

L6:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 435);
  np3 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np2));
  if(_sh_ljs_get_bool(np3)) goto L18;
  goto L7;

L7:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 436);
  np3 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t3));
  if(_sh_ljs_get_bool(np3)) goto L18;
  goto L8;

L8:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 437);
  locals.t1 = _sh_ljs_get_by_val_rjs(shr,&locals.t1, &locals.t2);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[64] /*kind*/, get_read_prop_cache(shUnit) + 438);
  goto L9;
L9:
  ;
  np3 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np2, locals.t1));
  np2 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np3)) goto L15;
  goto L10;

L10:
  ;
  np3 = _sh_ljs_double(1);
  np3 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np3, locals.t1));
  np2 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np3)) goto L15;
  goto L11;

L11:
  ;
  np3 = _sh_ljs_double(2);
  np3 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np3, locals.t1));
  np2 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np3)) goto L15;
  goto L12;

L12:
  ;
  np3 = _sh_ljs_double(3);
  np3 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np3, locals.t1));
  np2 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np3)) goto L15;
  goto L13;

L13:
  ;
  np3 = _sh_ljs_double(4);
  np3 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np3, locals.t1));
  np2 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np3)) goto L15;
  goto L14;

L14:
  ;
  np2 = _sh_ljs_bool(true);
  goto L15;
L15:
  ;
  // PhiInst
  np1 = _sh_ljs_bool(!_sh_ljs_to_boolean(np2));
  goto L16;
L16:
  ;
  // PhiInst
  np0 = np1;
  goto L17;
L17:
  ;
  // PhiInst
  _sh_leave(shr, &locals.head, frame);
  return np0;

L18:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 439);
  frame[4] = locals.t1;
  frame[3] = locals.t1;
  frame[2] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L19:
  ;
  locals.t0 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t1 = _sh_ljs_create_this(shr, &locals.t0, &locals.t0, get_read_prop_cache(shUnit) + 440);
  frame[4] = locals.t0;
  frame[3] = locals.t0;
  frame[2] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  locals.t0 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t0);
}
// examples/reactive_exp/reactive_core_nobigint.js:1709:1
static SHLegacyValue _47__M0MP38opraying8reactive16ReactiveTopology8Topology17truncate__sources(SHRuntime *shr) {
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
    SHLegacyValue t11;
    SHLegacyValue t12;
    SHLegacyValue t13;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 10);
  locals.head.count =14;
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
  locals.t11 = _sh_ljs_undefined();
  locals.t12 = _sh_ljs_undefined();
  locals.t13 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();
  SHLegacyValue np1 = _sh_ljs_undefined();
  SHLegacyValue np2 = _sh_ljs_undefined();
  SHLegacyValue np3 = _sh_ljs_undefined();
  SHLegacyValue np4 = _sh_ljs_undefined();
  SHLegacyValue np5 = _sh_ljs_undefined();

L0:
  ;
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t3 = _sh_ljs_param(frame, 1);
  locals.t4 = _sh_ljs_param(frame, 2);
  locals.t2 = _sh_ljs_param(frame, 3);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 441);
  np2 = _sh_ljs_double(0);
  np0 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t4, &np2));
  if(_sh_ljs_get_bool(np0)) goto L57;
  goto L1;

L1:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 442);
  np0 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t4, &locals.t5));
  if(_sh_ljs_get_bool(np0)) goto L57;
  goto L2;

L2:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 443);
  locals.t1 = _sh_ljs_get_by_val_rjs(shr,&locals.t1, &locals.t4);
  np0 = _sh_ljs_undefined();
  np1 = _sh_ljs_double(1);
  goto L3;
L3:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[73] /*src_id*/, get_read_prop_cache(shUnit) + 444);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 445);
  np3 = _sh_ljs_bool(_sh_ljs_greater_rjs_inline(shr, &locals.t4, &locals.t2));
  if(_sh_ljs_get_bool(np3)) goto L7;
  goto L4;

L4:
  ;
  np3 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t2, np2));
  if(_sh_ljs_get_bool(np3)) goto L5;
  goto L6;

L5:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[75] /*src_proj*/, &np0, get_write_prop_cache(shUnit) + 333);
  goto L6;
L6:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[73] /*src_id*/, get_read_prop_cache(shUnit) + 446);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 447);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[69] /*track_cursor*/, &locals.t4, get_write_prop_cache(shUnit) + 334);
  _sh_leave(shr, &locals.head, frame);
  return np0;

L7:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[73] /*src_id*/, get_read_prop_cache(shUnit) + 448);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 449);
  np3 = _sh_ljs_bool(!_sh_ljs_strict_equal_inline(locals.t5, np2));
  if(_sh_ljs_get_bool(np3)) goto L9;
  goto L8;

L8:
  ;
  locals.t6 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t6, &locals.t6, get_read_prop_cache(shUnit) + 450);
  frame[4] = locals.t6;
  frame[3] = locals.t6;
  frame[2] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  locals.t6 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t6);

L9:
  ;
  np3 = _sh_ljs_sub_rjs_inline(shr, &locals.t5, &np1);
  np3 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np3)));
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 451);
  locals.t5 = _sh_ljs_get_by_val_rjs(shr,&locals.t5, &np3);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[15] /*len*/, &np3, get_write_prop_cache(shUnit) + 335);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[74] /*src_slot*/, get_read_prop_cache(shUnit) + 452);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 453);
  np3 = _sh_ljs_bool(!_sh_ljs_strict_equal_inline(locals.t6, np2));
  if(_sh_ljs_get_bool(np3)) goto L11;
  goto L10;

L10:
  ;
  locals.t7 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t8 = _sh_ljs_create_this(shr, &locals.t7, &locals.t7, get_read_prop_cache(shUnit) + 454);
  frame[4] = locals.t7;
  frame[3] = locals.t7;
  frame[2] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  locals.t7 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t7);

L11:
  ;
  np3 = _sh_ljs_sub_rjs_inline(shr, &locals.t6, &np1);
  np3 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np3)));
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 455);
  locals.t7 = _sh_ljs_get_by_val_rjs(shr,&locals.t6, &np3);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[15] /*len*/, &np3, get_write_prop_cache(shUnit) + 336);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[75] /*src_proj*/, get_read_prop_cache(shUnit) + 456);
  np3 = _sh_ljs_bool(locals.t4.raw == np0.raw);
  if(_sh_ljs_get_bool(np3)) goto L18;
  goto L12;

L12:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 457);
  np3 = _sh_ljs_sub_rjs_inline(shr, &locals.t6, &np1);
  np3 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np3)));
  np4 = _sh_ljs_bool(_sh_ljs_get_double(np3) < _sh_ljs_get_double(np2));
  if(_sh_ljs_get_bool(np4)) goto L17;
  goto L13;

L13:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 458);
  np4 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &np3, &locals.t6));
  if(_sh_ljs_get_bool(np4)) goto L17;
  goto L14;

L14:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 459);
  _sh_ljs_put_by_val_numeric_loose_rjs(shr,&locals.t6, np3, &np0);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 460);
  np3 = _sh_ljs_bool(!_sh_ljs_strict_equal_inline(locals.t6, np2));
  if(_sh_ljs_get_bool(np3)) goto L16;
  goto L15;

L15:
  ;
  locals.t8 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t9 = _sh_ljs_create_this(shr, &locals.t8, &locals.t8, get_read_prop_cache(shUnit) + 461);
  frame[4] = locals.t8;
  frame[3] = locals.t8;
  frame[2] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  locals.t8 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t8);

L16:
  ;
  np3 = _sh_ljs_sub_rjs_inline(shr, &locals.t6, &np1);
  np3 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np3)));
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 462);
  locals.t6 = _sh_ljs_get_by_val_rjs(shr,&locals.t6, &np3);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[15] /*len*/, &np3, get_write_prop_cache(shUnit) + 337);
  goto L18;
L17:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t6 = _sh_ljs_create_this(shr, &locals.t4, &locals.t4, get_read_prop_cache(shUnit) + 463);
  frame[4] = locals.t4;
  frame[3] = locals.t4;
  frame[2] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t4);

L18:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 464);
  np3 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t5, &np2));
  if(_sh_ljs_get_bool(np3)) goto L56;
  goto L19;

L19:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 465);
  np3 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t5, &locals.t6));
  if(_sh_ljs_get_bool(np3)) goto L56;
  goto L20;

L20:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 466);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &locals.t5);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[77] /*obs_id*/, get_read_prop_cache(shUnit) + 467);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 468);
  np3 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t5, np2));
  if(_sh_ljs_get_bool(np3)) goto L3;
  goto L21;

L21:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[77] /*obs_id*/, get_read_prop_cache(shUnit) + 469);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 470);
  np3 = _sh_ljs_bool(!_sh_ljs_strict_equal_inline(locals.t6, np2));
  if(_sh_ljs_get_bool(np3)) goto L23;
  goto L22;

L22:
  ;
  locals.t8 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t9 = _sh_ljs_create_this(shr, &locals.t8, &locals.t8, get_read_prop_cache(shUnit) + 471);
  frame[4] = locals.t8;
  frame[3] = locals.t8;
  frame[2] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  locals.t8 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t8);

L23:
  ;
  np3 = _sh_ljs_sub_rjs_inline(shr, &locals.t6, &np1);
  np3 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np3)));
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 472);
  locals.t8 = _sh_ljs_get_by_val_rjs(shr,&locals.t6, &np3);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t5, get_symbols(shUnit)[15] /*len*/, &np3, get_write_prop_cache(shUnit) + 338);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[78] /*obs_slot*/, get_read_prop_cache(shUnit) + 473);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 474);
  np3 = _sh_ljs_bool(!_sh_ljs_strict_equal_inline(locals.t6, np2));
  if(_sh_ljs_get_bool(np3)) goto L25;
  goto L24;

L24:
  ;
  locals.t9 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t10 = _sh_ljs_create_this(shr, &locals.t9, &locals.t9, get_read_prop_cache(shUnit) + 475);
  frame[4] = locals.t9;
  frame[3] = locals.t9;
  frame[2] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  locals.t9 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t9);

L25:
  ;
  np3 = _sh_ljs_sub_rjs_inline(shr, &locals.t6, &np1);
  np3 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np3)));
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 476);
  locals.t6 = _sh_ljs_get_by_val_rjs(shr,&locals.t6, &np3);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t5, get_symbols(shUnit)[15] /*len*/, &np3, get_write_prop_cache(shUnit) + 339);
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[79] /*obs_proj*/, get_read_prop_cache(shUnit) + 477);
  np3 = _sh_ljs_bool(locals.t10.raw == np0.raw);
  locals.t9 = _sh_ljs_undefined();
  if(_sh_ljs_get_bool(np3)) goto L35;
  goto L26;

L26:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t10,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 478);
  np3 = _sh_ljs_sub_rjs_inline(shr, &locals.t5, &np1);
  np3 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np3)));
  np4 = _sh_ljs_bool(_sh_ljs_get_double(np3) < _sh_ljs_get_double(np2));
  if(_sh_ljs_get_bool(np4)) goto L34;
  goto L27;

L27:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t10,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 479);
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &np3, &locals.t5));
  if(_sh_ljs_get_bool(np5)) goto L34;
  goto L28;

L28:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t10,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 480);
  locals.t5 = _sh_ljs_get_by_val_rjs(shr,&locals.t5, &np3);
  if(_sh_ljs_get_bool(np4)) goto L33;
  goto L29;

L29:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t10,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 481);
  np4 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &np3, &locals.t11));
  if(_sh_ljs_get_bool(np4)) goto L33;
  goto L30;

L30:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t10,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 482);
  _sh_ljs_put_by_val_numeric_loose_rjs(shr,&locals.t11, np3, &np0);
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t10,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 483);
  np3 = _sh_ljs_bool(!_sh_ljs_strict_equal_inline(locals.t11, np2));
  if(_sh_ljs_get_bool(np3)) goto L32;
  goto L31;

L31:
  ;
  locals.t12 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t13 = _sh_ljs_create_this(shr, &locals.t12, &locals.t12, get_read_prop_cache(shUnit) + 484);
  frame[4] = locals.t12;
  frame[3] = locals.t12;
  frame[2] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  locals.t12 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t12);

L32:
  ;
  np3 = _sh_ljs_sub_rjs_inline(shr, &locals.t11, &np1);
  np3 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np3)));
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t10,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 485);
  locals.t11 = _sh_ljs_get_by_val_rjs(shr,&locals.t11, &np3);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t10, get_symbols(shUnit)[15] /*len*/, &np3, get_write_prop_cache(shUnit) + 340);
  locals.t9 = locals.t5;
  goto L35;
L33:
  ;
  locals.t5 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t10 = _sh_ljs_create_this(shr, &locals.t5, &locals.t5, get_read_prop_cache(shUnit) + 486);
  frame[4] = locals.t5;
  frame[3] = locals.t5;
  frame[2] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t5);

L34:
  ;
  locals.t5 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t10 = _sh_ljs_create_this(shr, &locals.t5, &locals.t5, get_read_prop_cache(shUnit) + 487);
  frame[4] = locals.t5;
  frame[3] = locals.t5;
  frame[2] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t5);

L35:
  ;
  // PhiInst
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[77] /*obs_id*/, get_read_prop_cache(shUnit) + 488);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 489);
  np3 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t7, &locals.t5));
  if(_sh_ljs_get_bool(np3)) goto L36;
  goto L50;

L36:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[77] /*obs_id*/, get_read_prop_cache(shUnit) + 490);
  np3 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t7, &np2));
  if(_sh_ljs_get_bool(np3)) goto L55;
  goto L37;

L37:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 491);
  np3 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t7, &locals.t10));
  if(_sh_ljs_get_bool(np3)) goto L55;
  goto L38;

L38:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 492);
  _sh_ljs_put_by_val_loose_rjs(shr,&locals.t5, &locals.t7, &locals.t8);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[78] /*obs_slot*/, get_read_prop_cache(shUnit) + 493);
  np3 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t7, &np2));
  if(_sh_ljs_get_bool(np3)) goto L54;
  goto L39;

L39:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 494);
  np3 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t7, &locals.t10));
  if(_sh_ljs_get_bool(np3)) goto L54;
  goto L40;

L40:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 495);
  _sh_ljs_put_by_val_loose_rjs(shr,&locals.t5, &locals.t7, &locals.t6);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[79] /*obs_proj*/, get_read_prop_cache(shUnit) + 496);
  np3 = _sh_ljs_bool(locals.t5.raw == np0.raw);
  if(_sh_ljs_get_bool(np3)) goto L45;
  goto L41;

L41:
  ;
  np3 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t7, &np2));
  if(_sh_ljs_get_bool(np3)) goto L44;
  goto L42;

L42:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 497);
  np3 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t7, &locals.t10));
  if(_sh_ljs_get_bool(np3)) goto L44;
  goto L43;

L43:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 498);
  _sh_ljs_put_by_val_loose_rjs(shr,&locals.t5, &locals.t7, &locals.t9);
  goto L45;
L44:
  ;
  locals.t5 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t9 = _sh_ljs_create_this(shr, &locals.t5, &locals.t5, get_read_prop_cache(shUnit) + 499);
  frame[4] = locals.t5;
  frame[3] = locals.t5;
  frame[2] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t5);

L45:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 500);
  np3 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t8, &np2));
  if(_sh_ljs_get_bool(np3)) goto L53;
  goto L46;

L46:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 501);
  np3 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t8, &locals.t9));
  if(_sh_ljs_get_bool(np3)) goto L53;
  goto L47;

L47:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 502);
  locals.t5 = _sh_ljs_get_by_val_rjs(shr,&locals.t5, &locals.t8);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[74] /*src_slot*/, get_read_prop_cache(shUnit) + 503);
  np3 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t6, &np2));
  if(_sh_ljs_get_bool(np3)) goto L52;
  goto L48;

L48:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 504);
  np3 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t6, &locals.t8));
  if(_sh_ljs_get_bool(np3)) goto L52;
  goto L49;

L49:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 505);
  _sh_ljs_put_by_val_loose_rjs(shr,&locals.t5, &locals.t6, &locals.t7);
  goto L50;
L50:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[77] /*obs_id*/, get_read_prop_cache(shUnit) + 506);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 507);
  np3 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t5, np2));
  if(_sh_ljs_get_bool(np3)) goto L51;
  goto L3;

L51:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[79] /*obs_proj*/, &np0, get_write_prop_cache(shUnit) + 341);
  goto L3;
L52:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 508);
  frame[4] = locals.t1;
  frame[3] = locals.t1;
  frame[2] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L53:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 509);
  frame[4] = locals.t1;
  frame[3] = locals.t1;
  frame[2] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L54:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 510);
  frame[4] = locals.t1;
  frame[3] = locals.t1;
  frame[2] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L55:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 511);
  frame[4] = locals.t1;
  frame[3] = locals.t1;
  frame[2] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L56:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 512);
  frame[4] = locals.t1;
  frame[3] = locals.t1;
  frame[2] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L57:
  ;
  locals.t0 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t1 = _sh_ljs_create_this(shr, &locals.t0, &locals.t0, get_read_prop_cache(shUnit) + 513);
  frame[4] = locals.t0;
  frame[3] = locals.t0;
  frame[2] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  locals.t0 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t0);
}
// examples/reactive_exp/reactive_core_nobigint.js:1865:1
static SHLegacyValue _48__M0MP38opraying8reactive16ReactiveTopology8Topology17unlink__observers(SHRuntime *shr) {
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
    SHLegacyValue t11;
    SHLegacyValue t12;
    SHLegacyValue t13;
    SHLegacyValue t14;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 11);
  locals.head.count =15;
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
  locals.t11 = _sh_ljs_undefined();
  locals.t12 = _sh_ljs_undefined();
  locals.t13 = _sh_ljs_undefined();
  locals.t14 = _sh_ljs_undefined();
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
  SHLegacyValue np16 = _sh_ljs_undefined();
  SHLegacyValue np17 = _sh_ljs_undefined();
  SHLegacyValue np18 = _sh_ljs_undefined();

L0:
  ;
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t4 = _sh_ljs_param(frame, 1);
  locals.t3 = _sh_ljs_param(frame, 2);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 514);
  np12 = _sh_ljs_double(0);
  np0 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t3, &np12));
  if(_sh_ljs_get_bool(np0)) goto L111;
  goto L1;

L1:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 515);
  np0 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t3, &locals.t2));
  if(_sh_ljs_get_bool(np0)) goto L111;
  goto L2;

L2:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 516);
  locals.t2 = _sh_ljs_get_by_val_rjs(shr,&locals.t1, &locals.t3);
  np0 = _sh_ljs_undefined();
  np11 = _sh_ljs_double(1);
  np10 = _sh_ljs_double(-1);
  locals.t1 = _sh_ljs_get_global_object(shr);
  np8 = _sh_ljs_double(4);
  np7 = _sh_ljs_double(374761393);
  np5 = _sh_ljs_double(15);
  np4 = _sh_ljs_double(17);
  np2 = _sh_ljs_double(13);
  np1 = _sh_ljs_double(16);
  goto L3;
L3:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[77] /*obs_id*/, get_read_prop_cache(shUnit) + 517);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 518);
  np13 = _sh_ljs_bool(_sh_ljs_greater_rjs_inline(shr, &locals.t5, &np12));
  if(_sh_ljs_get_bool(np13)) goto L5;
  goto L4;

L4:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[79] /*obs_proj*/, &np0, get_write_prop_cache(shUnit) + 342);
  _sh_leave(shr, &locals.head, frame);
  return np0;

L5:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[77] /*obs_id*/, get_read_prop_cache(shUnit) + 519);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 520);
  np13 = _sh_ljs_bool(!_sh_ljs_strict_equal_inline(locals.t6, np12));
  if(_sh_ljs_get_bool(np13)) goto L7;
  goto L6;

L6:
  ;
  locals.t7 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t8 = _sh_ljs_create_this(shr, &locals.t7, &locals.t7, get_read_prop_cache(shUnit) + 521);
  frame[5] = locals.t7;
  frame[4] = locals.t7;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t7 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t7);

L7:
  ;
  np13 = _sh_ljs_sub_rjs_inline(shr, &locals.t6, &np11);
  np13 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np13)));
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 522);
  locals.t6 = _sh_ljs_get_by_val_rjs(shr,&locals.t6, &np13);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t5, get_symbols(shUnit)[15] /*len*/, &np13, get_write_prop_cache(shUnit) + 343);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[78] /*obs_slot*/, get_read_prop_cache(shUnit) + 523);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 524);
  np13 = _sh_ljs_bool(!_sh_ljs_strict_equal_inline(locals.t7, np12));
  if(_sh_ljs_get_bool(np13)) goto L9;
  goto L8;

L8:
  ;
  locals.t8 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t9 = _sh_ljs_create_this(shr, &locals.t8, &locals.t8, get_read_prop_cache(shUnit) + 525);
  frame[5] = locals.t8;
  frame[4] = locals.t8;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t8 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t8);

L9:
  ;
  np13 = _sh_ljs_sub_rjs_inline(shr, &locals.t7, &np11);
  np13 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np13)));
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 526);
  locals.t9 = _sh_ljs_get_by_val_rjs(shr,&locals.t7, &np13);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t5, get_symbols(shUnit)[15] /*len*/, &np13, get_write_prop_cache(shUnit) + 344);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[79] /*obs_proj*/, get_read_prop_cache(shUnit) + 527);
  np13 = _sh_ljs_bool(locals.t5.raw == np0.raw);
  if(_sh_ljs_get_bool(np13)) goto L16;
  goto L10;

L10:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 528);
  np13 = _sh_ljs_sub_rjs_inline(shr, &locals.t7, &np11);
  np13 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np13)));
  np14 = _sh_ljs_bool(_sh_ljs_get_double(np13) < _sh_ljs_get_double(np12));
  if(_sh_ljs_get_bool(np14)) goto L15;
  goto L11;

L11:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 529);
  np14 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &np13, &locals.t7));
  if(_sh_ljs_get_bool(np14)) goto L15;
  goto L12;

L12:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 530);
  _sh_ljs_put_by_val_numeric_loose_rjs(shr,&locals.t7, np13, &np0);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 531);
  np13 = _sh_ljs_bool(!_sh_ljs_strict_equal_inline(locals.t7, np12));
  if(_sh_ljs_get_bool(np13)) goto L14;
  goto L13;

L13:
  ;
  locals.t8 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t10 = _sh_ljs_create_this(shr, &locals.t8, &locals.t8, get_read_prop_cache(shUnit) + 532);
  frame[5] = locals.t8;
  frame[4] = locals.t8;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t8 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t8);

L14:
  ;
  np13 = _sh_ljs_sub_rjs_inline(shr, &locals.t7, &np11);
  np13 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np13)));
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 533);
  locals.t7 = _sh_ljs_get_by_val_rjs(shr,&locals.t7, &np13);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t5, get_symbols(shUnit)[15] /*len*/, &np13, get_write_prop_cache(shUnit) + 345);
  goto L16;
L15:
  ;
  locals.t5 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t5, &locals.t5, get_read_prop_cache(shUnit) + 534);
  frame[5] = locals.t5;
  frame[4] = locals.t5;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t5);

L16:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 535);
  np13 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t6, &np12));
  if(_sh_ljs_get_bool(np13)) goto L110;
  goto L17;

L17:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 536);
  np13 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t6, &locals.t7));
  if(_sh_ljs_get_bool(np13)) goto L110;
  goto L18;

L18:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 537);
  locals.t6 = _sh_ljs_get_by_val_rjs(shr,&locals.t5, &locals.t6);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[73] /*src_id*/, get_read_prop_cache(shUnit) + 538);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 539);
  np13 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t5, np12));
  if(_sh_ljs_get_bool(np13)) goto L3;
  goto L19;

L19:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[68] /*running*/, get_read_prop_cache(shUnit) + 540);
  locals.t8 = locals.t9;
  if(_sh_ljs_to_boolean(locals.t5)) goto L20;
  goto L67;

L20:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[69] /*track_cursor*/, get_read_prop_cache(shUnit) + 541);
  np13 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t9, &locals.t5));
  locals.t8 = locals.t9;
  if(_sh_ljs_get_bool(np13)) goto L21;
  goto L67;

L21:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[69] /*track_cursor*/, get_read_prop_cache(shUnit) + 542);
  np13 = _sh_ljs_sub_rjs_inline(shr, &locals.t5, &np11);
  np13 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np13)));
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t6, get_symbols(shUnit)[69] /*track_cursor*/, &np13, get_write_prop_cache(shUnit) + 346);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[76] /*src_seen*/, get_read_prop_cache(shUnit) + 543);
  np14 = _sh_ljs_bool(locals.t5.raw == np0.raw);
  if(_sh_ljs_get_bool(np14)) goto L45;
  goto L22;

L22:
  ;
  np14 = _sh_ljs_load_from_env(locals.t0, 29);
  locals.t10 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t1, get_symbols(shUnit)[118] /*Math*/, get_read_prop_cache(shUnit) + 544);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t10,get_symbols(shUnit)[119] /*imul*/, get_read_prop_cache(shUnit) + 545);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t10;
  frame[2] = locals.t3;
  frame[1] = _sh_ljs_double(-1028477379);
  locals.t7 = _sh_ljs_call(shr, frame, 2);
  np15 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t7));
  np15 = _sh_ljs_double((double)_sh_to_uint32_double(_sh_ljs_get_double(np15)));
  np14 = _sh_ljs_double(_sh_ljs_to_uint32_rjs_inline(shr, &np14));
  np14 = _sh_ljs_double(_sh_ljs_get_double(np14) + _sh_ljs_get_double(np7));
  np14 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np14)));
  np14 = _sh_ljs_double((double)_sh_to_uint32_double(_sh_ljs_get_double(np14)));
  np14 = _sh_ljs_double(_sh_ljs_get_double(np14) + _sh_ljs_get_double(np8));
  np14 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np14)));
  np14 = _sh_ljs_double((double)_sh_to_uint32_double(_sh_ljs_get_double(np14)));
  np14 = _sh_ljs_double(_sh_ljs_get_double(np14) + _sh_ljs_get_double(np15));
  np14 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np14)));
  locals.t10 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t1, get_symbols(shUnit)[118] /*Math*/, get_read_prop_cache(shUnit) + 546);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t10,get_symbols(shUnit)[119] /*imul*/, get_read_prop_cache(shUnit) + 547);
  np15 = _sh_ljs_unsigned_right_shift_rjs_inline(shr, &np14, &np5);
  np15 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np15)));
  np14 = _sh_ljs_left_shift_rjs_inline(shr, &np14, &np4);
  frame[2] = _sh_ljs_bit_or_rjs_inline(shr, &np14, &np15);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t10;
  frame[1] = _sh_ljs_double(668265263);
  locals.t7 = _sh_ljs_call(shr, frame, 2);
  np15 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t7));
  locals.t10 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t1, get_symbols(shUnit)[118] /*Math*/, get_read_prop_cache(shUnit) + 548);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t10,get_symbols(shUnit)[119] /*imul*/, get_read_prop_cache(shUnit) + 549);
  np14 = _sh_ljs_unsigned_right_shift_rjs_inline(shr, &np15, &np5);
  np14 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np14)));
  frame[2] = _sh_ljs_bit_xor_rjs_inline(shr, &np15, &np14);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t10;
  frame[1] = _sh_ljs_double(-2048144777);
  locals.t7 = _sh_ljs_call(shr, frame, 2);
  np15 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t7));
  locals.t10 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t1, get_symbols(shUnit)[118] /*Math*/, get_read_prop_cache(shUnit) + 550);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t10,get_symbols(shUnit)[119] /*imul*/, get_read_prop_cache(shUnit) + 551);
  np14 = _sh_ljs_unsigned_right_shift_rjs_inline(shr, &np15, &np2);
  np14 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np14)));
  frame[2] = _sh_ljs_bit_xor_rjs_inline(shr, &np15, &np14);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t10;
  frame[1] = _sh_ljs_double(-1028477379);
  locals.t7 = _sh_ljs_call(shr, frame, 2);
  np15 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t7));
  np14 = _sh_ljs_unsigned_right_shift_rjs_inline(shr, &np15, &np1);
  np14 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np14)));
  np17 = _sh_ljs_bit_xor_rjs_inline(shr, &np15, &np14);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[54] /*capacity_mask*/, get_read_prop_cache(shUnit) + 552);
  np16 = _sh_ljs_bit_and_rjs_inline(shr, &np17, &locals.t7);
  np15 = _sh_ljs_double(0);
  goto L23;
L23:
  ;
  // PhiInst
  // PhiInst
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[51] /*entries*/, get_read_prop_cache(shUnit) + 553);
  locals.t7 = _sh_ljs_get_by_val_rjs(shr,&locals.t7, &np16);
  np18 = _sh_ljs_bool(locals.t7.raw == np0.raw);
  np14 = np16;
  if(_sh_ljs_get_bool(np18)) goto L45;
  goto L24;

L24:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[61] /*hash*/, get_read_prop_cache(shUnit) + 554);
  np18 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t10, np17));
  if(_sh_ljs_get_bool(np18)) goto L25;
  goto L26;

L25:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[62] /*key*/, get_read_prop_cache(shUnit) + 555);
  np18 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t10, locals.t3));
  if(_sh_ljs_get_bool(np18)) goto L28;
  goto L26;

L26:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[60] /*psl*/, get_read_prop_cache(shUnit) + 556);
  np18 = _sh_ljs_bool(_sh_ljs_greater_rjs_inline(shr, &np15, &locals.t10));
  if(_sh_ljs_get_bool(np18)) goto L45;
  goto L27;

L27:
  ;
  np18 = _sh_ljs_double(_sh_ljs_get_double(np15) + _sh_ljs_get_double(np11));
  np15 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np18)));
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[54] /*capacity_mask*/, get_read_prop_cache(shUnit) + 557);
  np18 = _sh_ljs_double(_sh_ljs_get_double(np14) + _sh_ljs_get_double(np11));
  np16 = _sh_ljs_bit_and_rjs_inline(shr, &np18, &locals.t10);
  goto L23;
L28:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[58] /*prev*/, get_read_prop_cache(shUnit) + 558);
  np15 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t11, np10));
  if(_sh_ljs_get_bool(np15)) goto L34;
  goto L29;

L29:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[51] /*entries*/, get_read_prop_cache(shUnit) + 559);
  np15 = _sh_ljs_double(_sh_ljs_to_uint32_rjs_inline(shr, &locals.t11));
  locals.t12 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t10,get_symbols(shUnit)[105] /*length*/, get_read_prop_cache(shUnit) + 560);
  np15 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np15, &locals.t12));
  if(_sh_ljs_get_bool(np15)) goto L31;
  goto L30;

L30:
  ;
  locals.t14 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t1, get_symbols(shUnit)[11] /*Error*/, get_read_prop_cache(shUnit) + 561);
  locals.t13 = _sh_ljs_create_this(shr, &locals.t14, &locals.t14, get_read_prop_cache(shUnit) + 562);
  frame[2] = _sh_ljs_get_string(shr, get_symbols(shUnit)[106] /*Index out of bounds*/);
  frame[5] = locals.t14;
  frame[4] = locals.t14;
  frame[3] = locals.t13;
  locals.t12 = _sh_ljs_call(shr, frame, 1);
  locals.t12 = _sh_ljs_is_object(locals.t12) ? locals.t12 : locals.t13;
  _sh_throw(shr, locals.t12);

L31:
  ;
  locals.t11 = _sh_ljs_get_by_val_rjs(shr,&locals.t10, &locals.t11);
  np15 = _sh_ljs_bool(locals.t11.raw == np0.raw);
  if(_sh_ljs_get_bool(np15)) goto L33;
  goto L32;

L32:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[59] /*next*/, get_read_prop_cache(shUnit) + 563);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t11, get_symbols(shUnit)[59] /*next*/, &locals.t10, get_write_prop_cache(shUnit) + 347);
  goto L35;
L33:
  ;
  locals.t10 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t11 = _sh_ljs_create_this(shr, &locals.t10, &locals.t10, get_read_prop_cache(shUnit) + 564);
  frame[5] = locals.t10;
  frame[4] = locals.t10;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t10 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t10);

L34:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[59] /*next*/, get_read_prop_cache(shUnit) + 565);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t5, get_symbols(shUnit)[56] /*head*/, &locals.t10, get_write_prop_cache(shUnit) + 348);
  goto L35;
L35:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[59] /*next*/, get_read_prop_cache(shUnit) + 566);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[58] /*prev*/, get_read_prop_cache(shUnit) + 567);
  np15 = _sh_ljs_bool(locals.t10.raw == np0.raw);
  if(_sh_ljs_get_bool(np15)) goto L37;
  goto L36;

L36:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t10, get_symbols(shUnit)[58] /*prev*/, &locals.t7, get_write_prop_cache(shUnit) + 349);
  np15 = np14;
  goto L38;
L37:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t5, get_symbols(shUnit)[57] /*tail*/, &locals.t7, get_write_prop_cache(shUnit) + 350);
  np15 = np14;
  goto L38;
L38:
  ;
  // PhiInst
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[54] /*capacity_mask*/, get_read_prop_cache(shUnit) + 568);
  np14 = _sh_ljs_double(_sh_ljs_get_double(np15) + _sh_ljs_get_double(np11));
  np16 = _sh_ljs_bit_and_rjs_inline(shr, &np14, &locals.t7);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[51] /*entries*/, get_read_prop_cache(shUnit) + 569);
  locals.t10 = _sh_ljs_get_by_val_rjs(shr,&locals.t7, &np16);
  np17 = _sh_ljs_bool(locals.t10.raw == np0.raw);
  np14 = np15;
  if(_sh_ljs_get_bool(np17)) goto L44;
  goto L39;

L39:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t10,get_symbols(shUnit)[60] /*psl*/, get_read_prop_cache(shUnit) + 570);
  np17 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t7, np12));
  if(_sh_ljs_get_bool(np17)) goto L44;
  goto L40;

L40:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t10,get_symbols(shUnit)[60] /*psl*/, get_read_prop_cache(shUnit) + 571);
  np17 = _sh_ljs_sub_rjs_inline(shr, &locals.t7, &np11);
  np17 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np17)));
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t10, get_symbols(shUnit)[60] /*psl*/, &np17, get_write_prop_cache(shUnit) + 351);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t10,get_symbols(shUnit)[59] /*next*/, get_read_prop_cache(shUnit) + 572);
  np17 = _sh_ljs_bool(locals.t7.raw == np0.raw);
  if(_sh_ljs_get_bool(np17)) goto L42;
  goto L41;

L41:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[58] /*prev*/, &np14, get_write_prop_cache(shUnit) + 352);
  goto L43;
L42:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t5, get_symbols(shUnit)[57] /*tail*/, &np14, get_write_prop_cache(shUnit) + 353);
  goto L43;
L43:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[51] /*entries*/, get_read_prop_cache(shUnit) + 573);
  _sh_ljs_put_by_val_numeric_loose_rjs(shr,&locals.t7, np14, &locals.t10);
  np15 = np16;
  goto L38;
L44:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[51] /*entries*/, get_read_prop_cache(shUnit) + 574);
  _sh_ljs_put_by_val_numeric_loose_rjs(shr,&locals.t7, np14, &np0);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[52] /*size*/, get_read_prop_cache(shUnit) + 575);
  np14 = _sh_ljs_sub_rjs_inline(shr, &locals.t7, &np11);
  np14 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np14)));
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t5, get_symbols(shUnit)[52] /*size*/, &np14, get_write_prop_cache(shUnit) + 354);
  goto L45;
L45:
  ;
  np14 = _sh_ljs_bool(!_sh_ljs_strict_equal_inline(locals.t9, np13));
  locals.t8 = locals.t9;
  if(_sh_ljs_get_bool(np14)) goto L46;
  goto L67;

L46:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[73] /*src_id*/, get_read_prop_cache(shUnit) + 576);
  np14 = _sh_ljs_bool(_sh_ljs_get_double(np13) < _sh_ljs_get_double(np12));
  if(_sh_ljs_get_bool(np14)) goto L109;
  goto L47;

L47:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 577);
  np15 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &np13, &locals.t7));
  if(_sh_ljs_get_bool(np15)) goto L109;
  goto L48;

L48:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 578);
  locals.t10 = _sh_ljs_get_by_val_rjs(shr,&locals.t5, &np13);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[74] /*src_slot*/, get_read_prop_cache(shUnit) + 579);
  if(_sh_ljs_get_bool(np14)) goto L108;
  goto L49;

L49:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 580);
  np15 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &np13, &locals.t7));
  if(_sh_ljs_get_bool(np15)) goto L108;
  goto L50;

L50:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 581);
  locals.t7 = _sh_ljs_get_by_val_rjs(shr,&locals.t5, &np13);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[73] /*src_id*/, get_read_prop_cache(shUnit) + 582);
  np15 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t9, &np12));
  if(_sh_ljs_get_bool(np15)) goto L107;
  goto L51;

L51:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 583);
  np15 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t9, &locals.t11));
  if(_sh_ljs_get_bool(np15)) goto L107;
  goto L52;

L52:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 584);
  _sh_ljs_put_by_val_loose_rjs(shr,&locals.t5, &locals.t9, &locals.t10);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[74] /*src_slot*/, get_read_prop_cache(shUnit) + 585);
  np15 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t9, &np12));
  if(_sh_ljs_get_bool(np15)) goto L106;
  goto L53;

L53:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 586);
  np15 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t9, &locals.t11));
  if(_sh_ljs_get_bool(np15)) goto L106;
  goto L54;

L54:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 587);
  _sh_ljs_put_by_val_loose_rjs(shr,&locals.t5, &locals.t9, &locals.t7);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[75] /*src_proj*/, get_read_prop_cache(shUnit) + 588);
  np15 = _sh_ljs_bool(locals.t5.raw == np0.raw);
  if(_sh_ljs_get_bool(np15)) goto L62;
  goto L55;

L55:
  ;
  if(_sh_ljs_get_bool(np14)) goto L61;
  goto L56;

L56:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 589);
  np14 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &np13, &locals.t11));
  if(_sh_ljs_get_bool(np14)) goto L61;
  goto L57;

L57:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 590);
  locals.t11 = _sh_ljs_get_by_val_rjs(shr,&locals.t11, &np13);
  np14 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t9, &np12));
  if(_sh_ljs_get_bool(np14)) goto L60;
  goto L58;

L58:
  ;
  locals.t12 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 591);
  np14 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t9, &locals.t12));
  if(_sh_ljs_get_bool(np14)) goto L60;
  goto L59;

L59:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 592);
  _sh_ljs_put_by_val_loose_rjs(shr,&locals.t5, &locals.t9, &locals.t11);
  goto L62;
L60:
  ;
  locals.t5 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t11 = _sh_ljs_create_this(shr, &locals.t5, &locals.t5, get_read_prop_cache(shUnit) + 593);
  frame[5] = locals.t5;
  frame[4] = locals.t5;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t5);

L61:
  ;
  locals.t5 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t11 = _sh_ljs_create_this(shr, &locals.t5, &locals.t5, get_read_prop_cache(shUnit) + 594);
  frame[5] = locals.t5;
  frame[4] = locals.t5;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t5);

L62:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 595);
  np14 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t10, &np12));
  if(_sh_ljs_get_bool(np14)) goto L105;
  goto L63;

L63:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 596);
  np14 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t10, &locals.t11));
  if(_sh_ljs_get_bool(np14)) goto L105;
  goto L64;

L64:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 597);
  locals.t5 = _sh_ljs_get_by_val_rjs(shr,&locals.t5, &locals.t10);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[78] /*obs_slot*/, get_read_prop_cache(shUnit) + 598);
  np14 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t7, &np12));
  if(_sh_ljs_get_bool(np14)) goto L104;
  goto L65;

L65:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 599);
  np14 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t7, &locals.t10));
  if(_sh_ljs_get_bool(np14)) goto L104;
  goto L66;

L66:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 600);
  _sh_ljs_put_by_val_loose_rjs(shr,&locals.t5, &locals.t7, &locals.t9);
  locals.t8 = np13;
  goto L67;
L67:
  ;
  // PhiInst
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[73] /*src_id*/, get_read_prop_cache(shUnit) + 601);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 602);
  np13 = _sh_ljs_bool(!_sh_ljs_strict_equal_inline(locals.t7, np12));
  if(_sh_ljs_get_bool(np13)) goto L69;
  goto L68;

L68:
  ;
  locals.t9 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t10 = _sh_ljs_create_this(shr, &locals.t9, &locals.t9, get_read_prop_cache(shUnit) + 603);
  frame[5] = locals.t9;
  frame[4] = locals.t9;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t9 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t9);

L69:
  ;
  np13 = _sh_ljs_sub_rjs_inline(shr, &locals.t7, &np11);
  np13 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np13)));
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 604);
  locals.t9 = _sh_ljs_get_by_val_rjs(shr,&locals.t7, &np13);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t5, get_symbols(shUnit)[15] /*len*/, &np13, get_write_prop_cache(shUnit) + 355);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[74] /*src_slot*/, get_read_prop_cache(shUnit) + 605);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 606);
  np13 = _sh_ljs_bool(!_sh_ljs_strict_equal_inline(locals.t7, np12));
  if(_sh_ljs_get_bool(np13)) goto L71;
  goto L70;

L70:
  ;
  locals.t10 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t11 = _sh_ljs_create_this(shr, &locals.t10, &locals.t10, get_read_prop_cache(shUnit) + 607);
  frame[5] = locals.t10;
  frame[4] = locals.t10;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t10 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t10);

L71:
  ;
  np13 = _sh_ljs_sub_rjs_inline(shr, &locals.t7, &np11);
  np13 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np13)));
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 608);
  locals.t7 = _sh_ljs_get_by_val_rjs(shr,&locals.t7, &np13);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t5, get_symbols(shUnit)[15] /*len*/, &np13, get_write_prop_cache(shUnit) + 356);
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[75] /*src_proj*/, get_read_prop_cache(shUnit) + 609);
  np13 = _sh_ljs_bool(locals.t11.raw == np0.raw);
  locals.t10 = _sh_ljs_undefined();
  if(_sh_ljs_get_bool(np13)) goto L81;
  goto L72;

L72:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 610);
  np13 = _sh_ljs_sub_rjs_inline(shr, &locals.t5, &np11);
  np13 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np13)));
  np14 = _sh_ljs_bool(_sh_ljs_get_double(np13) < _sh_ljs_get_double(np12));
  if(_sh_ljs_get_bool(np14)) goto L80;
  goto L73;

L73:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 611);
  np15 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &np13, &locals.t5));
  if(_sh_ljs_get_bool(np15)) goto L80;
  goto L74;

L74:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 612);
  locals.t5 = _sh_ljs_get_by_val_rjs(shr,&locals.t5, &np13);
  if(_sh_ljs_get_bool(np14)) goto L79;
  goto L75;

L75:
  ;
  locals.t12 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 613);
  np14 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &np13, &locals.t12));
  if(_sh_ljs_get_bool(np14)) goto L79;
  goto L76;

L76:
  ;
  locals.t12 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 614);
  _sh_ljs_put_by_val_numeric_loose_rjs(shr,&locals.t12, np13, &np0);
  locals.t12 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 615);
  np13 = _sh_ljs_bool(!_sh_ljs_strict_equal_inline(locals.t12, np12));
  if(_sh_ljs_get_bool(np13)) goto L78;
  goto L77;

L77:
  ;
  locals.t13 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t14 = _sh_ljs_create_this(shr, &locals.t13, &locals.t13, get_read_prop_cache(shUnit) + 616);
  frame[5] = locals.t13;
  frame[4] = locals.t13;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t13 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t13);

L78:
  ;
  np13 = _sh_ljs_sub_rjs_inline(shr, &locals.t12, &np11);
  np13 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np13)));
  locals.t12 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 617);
  locals.t12 = _sh_ljs_get_by_val_rjs(shr,&locals.t12, &np13);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t11, get_symbols(shUnit)[15] /*len*/, &np13, get_write_prop_cache(shUnit) + 357);
  locals.t10 = locals.t5;
  goto L81;
L79:
  ;
  locals.t5 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t11 = _sh_ljs_create_this(shr, &locals.t5, &locals.t5, get_read_prop_cache(shUnit) + 618);
  frame[5] = locals.t5;
  frame[4] = locals.t5;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t5);

L80:
  ;
  locals.t5 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t11 = _sh_ljs_create_this(shr, &locals.t5, &locals.t5, get_read_prop_cache(shUnit) + 619);
  frame[5] = locals.t5;
  frame[4] = locals.t5;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t5);

L81:
  ;
  // PhiInst
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[73] /*src_id*/, get_read_prop_cache(shUnit) + 620);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 621);
  np13 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t8, &locals.t5));
  if(_sh_ljs_get_bool(np13)) goto L82;
  goto L96;

L82:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[73] /*src_id*/, get_read_prop_cache(shUnit) + 622);
  np13 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t8, &np12));
  if(_sh_ljs_get_bool(np13)) goto L103;
  goto L83;

L83:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 623);
  np13 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t8, &locals.t11));
  if(_sh_ljs_get_bool(np13)) goto L103;
  goto L84;

L84:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 624);
  _sh_ljs_put_by_val_loose_rjs(shr,&locals.t5, &locals.t8, &locals.t9);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[74] /*src_slot*/, get_read_prop_cache(shUnit) + 625);
  np13 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t8, &np12));
  if(_sh_ljs_get_bool(np13)) goto L102;
  goto L85;

L85:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 626);
  np13 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t8, &locals.t11));
  if(_sh_ljs_get_bool(np13)) goto L102;
  goto L86;

L86:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 627);
  _sh_ljs_put_by_val_loose_rjs(shr,&locals.t5, &locals.t8, &locals.t7);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[75] /*src_proj*/, get_read_prop_cache(shUnit) + 628);
  np13 = _sh_ljs_bool(locals.t5.raw == np0.raw);
  if(_sh_ljs_get_bool(np13)) goto L91;
  goto L87;

L87:
  ;
  np13 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t8, &np12));
  if(_sh_ljs_get_bool(np13)) goto L90;
  goto L88;

L88:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 629);
  np13 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t8, &locals.t11));
  if(_sh_ljs_get_bool(np13)) goto L90;
  goto L89;

L89:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 630);
  _sh_ljs_put_by_val_loose_rjs(shr,&locals.t5, &locals.t8, &locals.t10);
  goto L91;
L90:
  ;
  locals.t5 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t10 = _sh_ljs_create_this(shr, &locals.t5, &locals.t5, get_read_prop_cache(shUnit) + 631);
  frame[5] = locals.t5;
  frame[4] = locals.t5;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t5);

L91:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 632);
  np13 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t9, &np12));
  if(_sh_ljs_get_bool(np13)) goto L101;
  goto L92;

L92:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 633);
  np13 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t9, &locals.t10));
  if(_sh_ljs_get_bool(np13)) goto L101;
  goto L93;

L93:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 634);
  locals.t5 = _sh_ljs_get_by_val_rjs(shr,&locals.t5, &locals.t9);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[78] /*obs_slot*/, get_read_prop_cache(shUnit) + 635);
  np13 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t7, &np12));
  if(_sh_ljs_get_bool(np13)) goto L100;
  goto L94;

L94:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 636);
  np13 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t7, &locals.t9));
  if(_sh_ljs_get_bool(np13)) goto L100;
  goto L95;

L95:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 637);
  _sh_ljs_put_by_val_loose_rjs(shr,&locals.t5, &locals.t7, &locals.t8);
  goto L96;
L96:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[73] /*src_id*/, get_read_prop_cache(shUnit) + 638);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 639);
  np13 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t5, np12));
  if(_sh_ljs_get_bool(np13)) goto L97;
  goto L98;

L97:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t6, get_symbols(shUnit)[75] /*src_proj*/, &np0, get_write_prop_cache(shUnit) + 358);
  goto L98;
L98:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[68] /*running*/, get_read_prop_cache(shUnit) + 640);
  if(_sh_ljs_to_boolean(locals.t5)) goto L3;
  goto L99;

L99:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[73] /*src_id*/, get_read_prop_cache(shUnit) + 641);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 642);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t6, get_symbols(shUnit)[69] /*track_cursor*/, &locals.t5, get_write_prop_cache(shUnit) + 359);
  goto L3;
L100:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 643);
  frame[5] = locals.t1;
  frame[4] = locals.t1;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L101:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 644);
  frame[5] = locals.t1;
  frame[4] = locals.t1;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L102:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 645);
  frame[5] = locals.t1;
  frame[4] = locals.t1;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L103:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 646);
  frame[5] = locals.t1;
  frame[4] = locals.t1;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L104:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 647);
  frame[5] = locals.t1;
  frame[4] = locals.t1;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L105:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 648);
  frame[5] = locals.t1;
  frame[4] = locals.t1;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L106:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 649);
  frame[5] = locals.t1;
  frame[4] = locals.t1;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L107:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 650);
  frame[5] = locals.t1;
  frame[4] = locals.t1;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L108:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 651);
  frame[5] = locals.t1;
  frame[4] = locals.t1;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L109:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 652);
  frame[5] = locals.t1;
  frame[4] = locals.t1;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L110:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 653);
  frame[5] = locals.t1;
  frame[4] = locals.t1;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L111:
  ;
  locals.t0 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t1 = _sh_ljs_create_this(shr, &locals.t0, &locals.t0, get_read_prop_cache(shUnit) + 654);
  frame[5] = locals.t0;
  frame[4] = locals.t0;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t0 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t0);
}
// examples/reactive_exp/reactive_core_nobigint.js:2028:1
static SHLegacyValue _49__M0MP38opraying8reactive16ReactiveTopology8Topology7dispose(SHRuntime *shr) {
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
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 12);
  locals.head.count =8;
  SHUnit *shUnit = shr->units[unit_index];
  locals.t0 = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_undefined();
  locals.t2 = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_undefined();
  locals.t6 = _sh_ljs_undefined();
  locals.t7 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();
  SHLegacyValue np1 = _sh_ljs_undefined();
  SHLegacyValue np2 = _sh_ljs_undefined();
  SHLegacyValue np3 = _sh_ljs_undefined();
  SHLegacyValue np4 = _sh_ljs_undefined();
  SHLegacyValue np5 = _sh_ljs_undefined();

L0:
  ;
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t1 = _sh_ljs_param(frame, 1);
  locals.t2 = _sh_ljs_param(frame, 2);
  np1 = _sh_ljs_double(0);
  np2 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &np1));
  np0 = _sh_ljs_bool(true);
  locals.t3 = _sh_ljs_bool(true);
  if(_sh_ljs_get_bool(np2)) goto L1;
  goto L4;

L1:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 655);
  np2 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np1));
  if(_sh_ljs_get_bool(np2)) goto L100;
  goto L2;

L2:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 656);
  np2 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t5));
  if(_sh_ljs_get_bool(np2)) goto L100;
  goto L3;

L3:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 657);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &locals.t2);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[86] /*disposed*/, get_read_prop_cache(shUnit) + 658);
  goto L4;
L4:
  ;
  // PhiInst
  if(_sh_ljs_to_boolean(locals.t3)) goto L99;
  goto L5;

L5:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 659);
  np2 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np1));
  if(_sh_ljs_get_bool(np2)) goto L98;
  goto L6;

L6:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 660);
  np2 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t4));
  if(_sh_ljs_get_bool(np2)) goto L98;
  goto L7;

L7:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 661);
  locals.t3 = _sh_ljs_get_by_val_rjs(shr,&locals.t3, &locals.t2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[86] /*disposed*/, &np0, get_write_prop_cache(shUnit) + 360);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[39] /*stats_disposals*/, get_read_prop_cache(shUnit) + 662);
  np0 = _sh_ljs_double(((struct HermesValueBase){.raw = 4845873199050653695u}).f64);
  np0 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t4, np0));
  locals.t3 = locals.t4;
  if(_sh_ljs_get_bool(np0)) goto L9;
  goto L8;

L8:
  ;
  np0 = _sh_ljs_double(1);
  locals.t3 = _sh_ljs_add_rjs_inline(shr, &locals.t4, &np0);
  goto L9;
L9:
  ;
  // PhiInst
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[39] /*stats_disposals*/, &locals.t3, get_write_prop_cache(shUnit) + 361);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 663);
  np0 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np1));
  if(_sh_ljs_get_bool(np0)) goto L97;
  goto L10;

L10:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 664);
  np0 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t4));
  if(_sh_ljs_get_bool(np0)) goto L97;
  goto L11;

L11:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 665);
  locals.t3 = _sh_ljs_get_by_val_rjs(shr,&locals.t3, &locals.t2);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[19] /*owner*/, get_read_prop_cache(shUnit) + 666);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[80] /*owner_slot*/, get_read_prop_cache(shUnit) + 667);
  np4 = _sh_ljs_double(-1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[19] /*owner*/, &np4, get_write_prop_cache(shUnit) + 362);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[80] /*owner_slot*/, &np4, get_write_prop_cache(shUnit) + 363);
  np0 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t5, &np1));
  if(_sh_ljs_get_bool(np0)) goto L12;
  goto L29;

L12:
  ;
  np0 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t4, &np1));
  if(_sh_ljs_get_bool(np0)) goto L29;
  goto L13;

L13:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 668);
  np0 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t5, &np1));
  if(_sh_ljs_get_bool(np0)) goto L28;
  goto L14;

L14:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 669);
  np0 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t5, &locals.t6));
  if(_sh_ljs_get_bool(np0)) goto L28;
  goto L15;

L15:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 670);
  locals.t3 = _sh_ljs_get_by_val_rjs(shr,&locals.t3, &locals.t5);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[81] /*owned*/, get_read_prop_cache(shUnit) + 671);
  np0 = _sh_ljs_undefined();
  np2 = _sh_ljs_bool(locals.t5.raw == np0.raw);
  if(_sh_ljs_get_bool(np2)) goto L29;
  goto L16;

L16:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 672);
  np2 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t4, &locals.t3));
  if(_sh_ljs_get_bool(np2)) goto L17;
  goto L29;

L17:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 673);
  np2 = _sh_ljs_bool(!_sh_ljs_strict_equal_inline(locals.t3, np1));
  if(_sh_ljs_get_bool(np2)) goto L19;
  goto L18;

L18:
  ;
  locals.t6 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t6, &locals.t6, get_read_prop_cache(shUnit) + 674);
  frame[6] = locals.t6;
  frame[5] = locals.t6;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t6 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t6);

L19:
  ;
  np2 = _sh_ljs_double(1);
  np2 = _sh_ljs_sub_rjs_inline(shr, &locals.t3, &np2);
  np2 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np2)));
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 675);
  locals.t3 = _sh_ljs_get_by_val_rjs(shr,&locals.t3, &np2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t5, get_symbols(shUnit)[15] /*len*/, &np2, get_write_prop_cache(shUnit) + 364);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 676);
  np2 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t4, &locals.t6));
  if(_sh_ljs_get_bool(np2)) goto L20;
  goto L29;

L20:
  ;
  np2 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t4, &np1));
  if(_sh_ljs_get_bool(np2)) goto L27;
  goto L21;

L21:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 677);
  np2 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t4, &locals.t6));
  if(_sh_ljs_get_bool(np2)) goto L27;
  goto L22;

L22:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 678);
  _sh_ljs_put_by_val_loose_rjs(shr,&locals.t5, &locals.t4, &locals.t3);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[8] /*_0*/, get_read_prop_cache(shUnit) + 679);
  frame[1] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[9] /*_1*/, get_read_prop_cache(shUnit) + 680);
  frame[5] = _sh_ljs_load_from_env(locals.t0, 42);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t1;
  frame[2] = locals.t5;
  np2 = _sh_ljs_call(shr, frame, 3);
  if(_sh_ljs_get_bool(np2)) goto L23;
  goto L29;

L23:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 681);
  np2 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t5, &np1));
  if(_sh_ljs_get_bool(np2)) goto L26;
  goto L24;

L24:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 682);
  np2 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t5, &locals.t6));
  if(_sh_ljs_get_bool(np2)) goto L26;
  goto L25;

L25:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 683);
  locals.t3 = _sh_ljs_get_by_val_rjs(shr,&locals.t3, &locals.t5);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[80] /*owner_slot*/, &locals.t4, get_write_prop_cache(shUnit) + 365);
  goto L29;
L26:
  ;
  locals.t3 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t4 = _sh_ljs_create_this(shr, &locals.t3, &locals.t3, get_read_prop_cache(shUnit) + 684);
  frame[6] = locals.t3;
  frame[5] = locals.t3;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t3);

L27:
  ;
  locals.t3 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t4 = _sh_ljs_create_this(shr, &locals.t3, &locals.t3, get_read_prop_cache(shUnit) + 685);
  frame[6] = locals.t3;
  frame[5] = locals.t3;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t3);

L28:
  ;
  locals.t3 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t4 = _sh_ljs_create_this(shr, &locals.t3, &locals.t3, get_read_prop_cache(shUnit) + 686);
  frame[6] = locals.t3;
  frame[5] = locals.t3;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t3);

L29:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[19] /*owner*/, get_read_prop_cache(shUnit) + 687);
  np0 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t3, locals.t2));
  if(_sh_ljs_get_bool(np0)) goto L30;
  goto L31;

L30:
  ;
  np0 = _sh_ljs_double(-3);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[19] /*owner*/, &np0, get_write_prop_cache(shUnit) + 366);
  goto L31;
L31:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 688);
  np0 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np1));
  if(_sh_ljs_get_bool(np0)) goto L96;
  goto L32;

L32:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 689);
  np0 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t4));
  if(_sh_ljs_get_bool(np0)) goto L96;
  goto L33;

L33:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 690);
  locals.t3 = _sh_ljs_get_by_val_rjs(shr,&locals.t3, &locals.t2);
  np3 = _sh_ljs_bool(false);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[68] /*running*/, &np3, get_write_prop_cache(shUnit) + 367);
  frame[5] = _sh_ljs_load_from_env(locals.t0, 43);
  np0 = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t1;
  frame[2] = locals.t2;
  frame[1] = _sh_ljs_double(0);
  np2 = _sh_ljs_call(shr, frame, 3);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 691);
  np2 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np1));
  if(_sh_ljs_get_bool(np2)) goto L95;
  goto L34;

L34:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 692);
  np2 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t4));
  if(_sh_ljs_get_bool(np2)) goto L95;
  goto L35;

L35:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 693);
  locals.t3 = _sh_ljs_get_by_val_rjs(shr,&locals.t3, &locals.t2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[76] /*src_seen*/, &np0, get_write_prop_cache(shUnit) + 368);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 694);
  np2 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np1));
  if(_sh_ljs_get_bool(np2)) goto L94;
  goto L36;

L36:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 695);
  np2 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t4));
  if(_sh_ljs_get_bool(np2)) goto L94;
  goto L37;

L37:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 696);
  locals.t3 = _sh_ljs_get_by_val_rjs(shr,&locals.t3, &locals.t2);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[81] /*owned*/, get_read_prop_cache(shUnit) + 697);
  np5 = _sh_ljs_bool(locals.t3.raw == np0.raw);
  np2 = _sh_ljs_double(1);
  if(_sh_ljs_get_bool(np5)) goto L46;
  goto L38;

L38:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 698);
  np5 = _sh_ljs_bool(_sh_ljs_greater_rjs_inline(shr, &locals.t4, &np1));
  if(_sh_ljs_get_bool(np5)) goto L39;
  goto L46;

L39:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 699);
  np5 = _sh_ljs_bool(!_sh_ljs_strict_equal_inline(locals.t4, np1));
  if(_sh_ljs_get_bool(np5)) goto L41;
  goto L40;

L40:
  ;
  locals.t5 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t6 = _sh_ljs_create_this(shr, &locals.t5, &locals.t5, get_read_prop_cache(shUnit) + 700);
  frame[6] = locals.t5;
  frame[5] = locals.t5;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t5);

L41:
  ;
  np5 = _sh_ljs_sub_rjs_inline(shr, &locals.t4, &np2);
  np5 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np5)));
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 701);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &np5);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[15] /*len*/, &np5, get_write_prop_cache(shUnit) + 369);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[8] /*_0*/, get_read_prop_cache(shUnit) + 702);
  frame[1] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[9] /*_1*/, get_read_prop_cache(shUnit) + 703);
  frame[5] = _sh_ljs_load_from_env(locals.t0, 42);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t1;
  frame[2] = locals.t5;
  np5 = _sh_ljs_call(shr, frame, 3);
  if(_sh_ljs_get_bool(np5)) goto L42;
  goto L38;

L42:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 704);
  np5 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t5, &np1));
  if(_sh_ljs_get_bool(np5)) goto L45;
  goto L43;

L43:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 705);
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t5, &locals.t6));
  if(_sh_ljs_get_bool(np5)) goto L45;
  goto L44;

L44:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 706);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &locals.t5);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[80] /*owner_slot*/, &np4, get_write_prop_cache(shUnit) + 370);
  frame[5] = _sh_ljs_load_from_env(locals.t0, 45);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t1;
  frame[2] = locals.t5;
  np5 = _sh_ljs_call(shr, frame, 2);
  goto L38;
L45:
  ;
  locals.t3 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t4 = _sh_ljs_create_this(shr, &locals.t3, &locals.t3, get_read_prop_cache(shUnit) + 707);
  frame[6] = locals.t3;
  frame[5] = locals.t3;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t3);

L46:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 708);
  np4 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np1));
  if(_sh_ljs_get_bool(np4)) goto L93;
  goto L47;

L47:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 709);
  np4 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t4));
  if(_sh_ljs_get_bool(np4)) goto L93;
  goto L48;

L48:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 710);
  locals.t3 = _sh_ljs_get_by_val_rjs(shr,&locals.t3, &locals.t2);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[82] /*cleanups*/, get_read_prop_cache(shUnit) + 711);
  np4 = _sh_ljs_bool(locals.t3.raw == np0.raw);
  if(_sh_ljs_get_bool(np4)) goto L57;
  goto L49;

L49:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 712);
  np4 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np1));
  if(_sh_ljs_get_bool(np4)) goto L56;
  goto L50;

L50:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 713);
  np4 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t5));
  if(_sh_ljs_get_bool(np4)) goto L56;
  goto L51;

L51:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 714);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &locals.t2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[82] /*cleanups*/, &np0, get_write_prop_cache(shUnit) + 371);
  goto L52;
L52:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 715);
  np4 = _sh_ljs_bool(_sh_ljs_greater_rjs_inline(shr, &locals.t4, &np1));
  if(_sh_ljs_get_bool(np4)) goto L53;
  goto L57;

L53:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 716);
  np4 = _sh_ljs_bool(!_sh_ljs_strict_equal_inline(locals.t4, np1));
  if(_sh_ljs_get_bool(np4)) goto L55;
  goto L54;

L54:
  ;
  locals.t5 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t6 = _sh_ljs_create_this(shr, &locals.t5, &locals.t5, get_read_prop_cache(shUnit) + 717);
  frame[6] = locals.t5;
  frame[5] = locals.t5;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t5);

L55:
  ;
  np4 = _sh_ljs_sub_rjs_inline(shr, &locals.t4, &np2);
  np4 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np4)));
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 718);
  frame[5] = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &np4);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[15] /*len*/, &np4, get_write_prop_cache(shUnit) + 372);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_call(shr, frame, 0);
  goto L52;
L56:
  ;
  locals.t3 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t4 = _sh_ljs_create_this(shr, &locals.t3, &locals.t3, get_read_prop_cache(shUnit) + 719);
  frame[6] = locals.t3;
  frame[5] = locals.t3;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t3);

L57:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 720);
  np4 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np1));
  if(_sh_ljs_get_bool(np4)) goto L92;
  goto L58;

L58:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 721);
  np4 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t4));
  if(_sh_ljs_get_bool(np4)) goto L92;
  goto L59;

L59:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 722);
  locals.t3 = _sh_ljs_get_by_val_rjs(shr,&locals.t3, &locals.t2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[66] /*state*/, &np1, get_write_prop_cache(shUnit) + 373);
  frame[5] = _sh_ljs_load_from_env(locals.t0, 44);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t1;
  frame[2] = locals.t2;
  np4 = _sh_ljs_call(shr, frame, 2);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 723);
  np4 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np1));
  if(_sh_ljs_get_bool(np4)) goto L91;
  goto L60;

L60:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 724);
  np4 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t4));
  if(_sh_ljs_get_bool(np4)) goto L91;
  goto L61;

L61:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 725);
  locals.t3 = _sh_ljs_get_by_val_rjs(shr,&locals.t3, &locals.t2);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[84] /*parking*/, get_read_prop_cache(shUnit) + 726);
  np4 = _sh_ljs_bool(locals.t3.raw == np0.raw);
  if(_sh_ljs_get_bool(np4)) goto L70;
  goto L62;

L62:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[104] /*parked*/, get_read_prop_cache(shUnit) + 727);
  if(_sh_ljs_to_boolean(locals.t4)) goto L63;
  goto L64;

L63:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[104] /*parked*/, &np3, get_write_prop_cache(shUnit) + 374);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[26] /*parked_count*/, get_read_prop_cache(shUnit) + 728);
  np2 = _sh_ljs_sub_rjs_inline(shr, &locals.t4, &np2);
  np2 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np2)));
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[26] /*parked_count*/, &np2, get_write_prop_cache(shUnit) + 375);
  goto L64;
L64:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[130] /*deferred*/, get_read_prop_cache(shUnit) + 729);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 730);
  np2 = _sh_ljs_bool(_sh_ljs_less_equal_rjs_inline(shr, &np1, &locals.t4));
  if(_sh_ljs_get_bool(np2)) goto L66;
  goto L65;

L65:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t5 = _sh_ljs_create_this(shr, &locals.t4, &locals.t4, get_read_prop_cache(shUnit) + 731);
  frame[6] = locals.t4;
  frame[5] = locals.t4;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t4);

L66:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[15] /*len*/, &np1, get_write_prop_cache(shUnit) + 376);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 732);
  np2 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np1));
  if(_sh_ljs_get_bool(np2)) goto L69;
  goto L67;

L67:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 733);
  np2 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t4));
  if(_sh_ljs_get_bool(np2)) goto L69;
  goto L68;

L68:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 734);
  locals.t3 = _sh_ljs_get_by_val_rjs(shr,&locals.t3, &locals.t2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[84] /*parking*/, &np0, get_write_prop_cache(shUnit) + 377);
  goto L70;
L69:
  ;
  locals.t3 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t4 = _sh_ljs_create_this(shr, &locals.t3, &locals.t3, get_read_prop_cache(shUnit) + 735);
  frame[6] = locals.t3;
  frame[5] = locals.t3;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t3);

L70:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 736);
  np2 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np1));
  if(_sh_ljs_get_bool(np2)) goto L90;
  goto L71;

L71:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 737);
  np2 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t4));
  if(_sh_ljs_get_bool(np2)) goto L90;
  goto L72;

L72:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 738);
  locals.t3 = _sh_ljs_get_by_val_rjs(shr,&locals.t3, &locals.t2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[66] /*state*/, &np1, get_write_prop_cache(shUnit) + 378);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[85] /*handle*/, get_read_prop_cache(shUnit) + 739);
  if(_sh_ljs_to_boolean(locals.t3)) goto L74;
  goto L73;

L73:
  ;
  frame[5] = _sh_ljs_load_from_env(locals.t0, 40);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t1;
  frame[2] = locals.t2;
  np2 = _sh_ljs_call(shr, frame, 2);
  _sh_leave(shr, &locals.head, frame);
  return np0;

L74:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 740);
  np2 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np1));
  if(_sh_ljs_get_bool(np2)) goto L89;
  goto L75;

L75:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 741);
  np2 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t4));
  if(_sh_ljs_get_bool(np2)) goto L89;
  goto L76;

L76:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 742);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t3, &locals.t2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[70] /*run*/, &np0, get_write_prop_cache(shUnit) + 379);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[71] /*on_release*/, get_read_prop_cache(shUnit) + 743);
  np2 = _sh_ljs_bool(locals.t3.raw == np0.raw);
  if(_sh_ljs_get_bool(np2)) goto L78;
  goto L77;

L77:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[71] /*on_release*/, &np0, get_write_prop_cache(shUnit) + 380);
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t3;
  frame[4] = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_call(shr, frame, 0);
  goto L78;
L78:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 744);
  np2 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np1));
  if(_sh_ljs_get_bool(np2)) goto L88;
  goto L79;

L79:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 745);
  np2 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t4));
  if(_sh_ljs_get_bool(np2)) goto L88;
  goto L80;

L80:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 746);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t3, &locals.t2);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[83] /*context*/, get_read_prop_cache(shUnit) + 747);
  goto L81;
L81:
  ;
  // PhiInst
  np2 = _sh_ljs_bool(locals.t5.raw == np0.raw);
  locals.t3 = locals.t5;
  if(_sh_ljs_get_bool(np2)) goto L84;
  goto L82;

L82:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[89] /*origin*/, get_read_prop_cache(shUnit) + 748);
  np2 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t6, locals.t2));
  if(_sh_ljs_get_bool(np2)) goto L83;
  goto L84;

L83:
  ;
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[90] /*release*/, get_read_prop_cache(shUnit) + 749);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  locals.t6 = _sh_ljs_call(shr, frame, 0);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[87] /*parent*/, get_read_prop_cache(shUnit) + 750);
  goto L81;
L84:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[83] /*context*/, &locals.t3, get_write_prop_cache(shUnit) + 381);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 751);
  np1 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np1));
  if(_sh_ljs_get_bool(np1)) goto L87;
  goto L85;

L85:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 752);
  np1 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t3));
  if(_sh_ljs_get_bool(np1)) goto L87;
  goto L86;

L86:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 753);
  locals.t1 = _sh_ljs_get_by_val_rjs(shr,&locals.t1, &locals.t2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[83] /*context*/, &np0, get_write_prop_cache(shUnit) + 382);
  _sh_leave(shr, &locals.head, frame);
  return np0;

L87:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 754);
  frame[6] = locals.t1;
  frame[5] = locals.t1;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L88:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 755);
  frame[6] = locals.t1;
  frame[5] = locals.t1;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L89:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 756);
  frame[6] = locals.t1;
  frame[5] = locals.t1;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L90:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 757);
  frame[6] = locals.t1;
  frame[5] = locals.t1;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L91:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 758);
  frame[6] = locals.t1;
  frame[5] = locals.t1;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L92:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 759);
  frame[6] = locals.t1;
  frame[5] = locals.t1;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L93:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 760);
  frame[6] = locals.t1;
  frame[5] = locals.t1;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L94:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 761);
  frame[6] = locals.t1;
  frame[5] = locals.t1;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L95:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 762);
  frame[6] = locals.t1;
  frame[5] = locals.t1;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L96:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 763);
  frame[6] = locals.t1;
  frame[5] = locals.t1;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L97:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 764);
  frame[6] = locals.t1;
  frame[5] = locals.t1;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L98:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 765);
  frame[6] = locals.t1;
  frame[5] = locals.t1;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L99:
  ;
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;

L100:
  ;
  locals.t0 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t1 = _sh_ljs_create_this(shr, &locals.t0, &locals.t0, get_read_prop_cache(shUnit) + 766);
  frame[6] = locals.t0;
  frame[5] = locals.t0;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t0 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t0);
}
// examples/reactive_exp/reactive_core_nobigint.js:2556:1
static SHLegacyValue _50__M0MP38opraying8reactive16ReactiveTopology8Topology12run__updatesGuE(SHRuntime *shr) {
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
    SHLegacyValue t11;
    SHLegacyValue t12;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 12);
  locals.head.count =13;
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
  locals.t11 = _sh_ljs_undefined();
  locals.t12 = _sh_ljs_undefined();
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

L0:
  ;
  locals.t0 = _sh_ljs_param(frame, 1);
  locals.t2 = _sh_ljs_param(frame, 3);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[20] /*updates*/, get_read_prop_cache(shUnit) + 767);
  np0 = _sh_ljs_undefined();
  np1 = _sh_ljs_bool(locals.t1.raw == np0.raw);
  if(_sh_ljs_get_bool(np1)) goto L2;
  goto L1;

L1:
  ;
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t2;
  frame[4] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 0);
  _sh_leave(shr, &locals.head, frame);
  return locals.t1;

L2:
  ;
  locals.t1 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t3 = _sh_ljs_param(frame, 2);
  if(_sh_ljs_to_boolean(locals.t3)) goto L8;
  goto L3;

L3:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[29] /*queue_pool*/, get_read_prop_cache(shUnit) + 768);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 769);
  np1 = _sh_ljs_double(0);
  np2 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t4, np1));
  locals.t3 = _sh_ljs_undefined();
  if(_sh_ljs_get_bool(np2)) goto L5;
  goto L4;

L4:
  ;
  np2 = _sh_ljs_double(1);
  np2 = _sh_ljs_sub_rjs_inline(shr, &locals.t4, &np2);
  np2 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np2)));
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 770);
  locals.t3 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &np2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t5, get_symbols(shUnit)[15] /*len*/, &np2, get_write_prop_cache(shUnit) + 383);
  goto L5;
L5:
  ;
  // PhiInst
  np2 = _sh_ljs_bool(locals.t3.raw == np0.raw);
  if(_sh_ljs_get_bool(np2)) goto L6;
  goto L7;

L6:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t1, 13);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 771);
  locals.t4 = _sh_ljs_new_object_with_parent(shr, &locals.t4);
  locals.t5 = _sh_ljs_new_array(shr, 0);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[14] /*buf*/, &locals.t5, get_write_prop_cache(shUnit) + 384);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[15] /*len*/, &np1, get_write_prop_cache(shUnit) + 385);
  locals.t3 = locals.t4;
  goto L7;
L7:
  ;
  // PhiInst
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[20] /*updates*/, &locals.t3, get_write_prop_cache(shUnit) + 386);
  goto L8;
L8:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[21] /*effects*/, get_read_prop_cache(shUnit) + 772);
  np11 = _sh_ljs_bool(true);
  np2 = _sh_ljs_bool(locals.t3.raw == np0.raw);
  np1 = _sh_ljs_bool(true);
  if(_sh_ljs_get_bool(np2)) goto L9;
  goto L14;

L9:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[29] /*queue_pool*/, get_read_prop_cache(shUnit) + 773);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 774);
  np2 = _sh_ljs_double(0);
  np3 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t4, np2));
  locals.t3 = _sh_ljs_undefined();
  if(_sh_ljs_get_bool(np3)) goto L11;
  goto L10;

L10:
  ;
  np3 = _sh_ljs_double(1);
  np3 = _sh_ljs_sub_rjs_inline(shr, &locals.t4, &np3);
  np3 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np3)));
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 775);
  locals.t3 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &np3);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t5, get_symbols(shUnit)[15] /*len*/, &np3, get_write_prop_cache(shUnit) + 387);
  goto L11;
L11:
  ;
  // PhiInst
  np3 = _sh_ljs_bool(locals.t3.raw == np0.raw);
  if(_sh_ljs_get_bool(np3)) goto L12;
  goto L13;

L12:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t1, 13);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 776);
  locals.t4 = _sh_ljs_new_object_with_parent(shr, &locals.t4);
  locals.t5 = _sh_ljs_new_array(shr, 0);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[14] /*buf*/, &locals.t5, get_write_prop_cache(shUnit) + 388);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[15] /*len*/, &np2, get_write_prop_cache(shUnit) + 389);
  locals.t3 = locals.t4;
  goto L13;
L13:
  ;
  // PhiInst
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[21] /*effects*/, &locals.t3, get_write_prop_cache(shUnit) + 390);
  np1 = _sh_ljs_bool(false);
  goto L14;
L14:
  ;
  // PhiInst
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[22] /*exec*/, get_read_prop_cache(shUnit) + 777);
  np10 = _sh_ljs_double(1);
  locals.t3 = _sh_ljs_add_rjs_inline(shr, &locals.t3, &np10);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[22] /*exec*/, &locals.t3, get_write_prop_cache(shUnit) + 391);
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t2;
  frame[4] = _sh_ljs_undefined();
  locals.t2 = _sh_ljs_call(shr, frame, 0);
  frame[5] = _sh_ljs_load_from_env(locals.t1, 47);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t0;
  np2 = _sh_ljs_call(shr, frame, 1);
  if(_sh_ljs_get_bool(np1)) goto L117;
  goto L15;

L15:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[29] /*queue_pool*/, get_read_prop_cache(shUnit) + 778);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 779);
  np2 = _sh_ljs_double(0);
  np3 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t2, np2));
  locals.t5 = _sh_ljs_undefined();
  if(_sh_ljs_get_bool(np3)) goto L17;
  goto L16;

L16:
  ;
  np3 = _sh_ljs_sub_rjs_inline(shr, &locals.t2, &np10);
  np3 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np3)));
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 780);
  locals.t5 = _sh_ljs_get_by_val_rjs(shr,&locals.t2, &np3);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[15] /*len*/, &np3, get_write_prop_cache(shUnit) + 392);
  goto L17;
L17:
  ;
  // PhiInst
  np3 = _sh_ljs_bool(locals.t5.raw == np0.raw);
  if(_sh_ljs_get_bool(np3)) goto L18;
  goto L19;

L18:
  ;
  locals.t2 = _sh_ljs_load_from_env(locals.t1, 13);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 781);
  locals.t2 = _sh_ljs_new_object_with_parent(shr, &locals.t2);
  locals.t3 = _sh_ljs_new_array(shr, 0);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[14] /*buf*/, &locals.t3, get_write_prop_cache(shUnit) + 393);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[15] /*len*/, &np2, get_write_prop_cache(shUnit) + 394);
  locals.t5 = locals.t2;
  goto L19;
L19:
  ;
  // PhiInst
  np3 = _sh_ljs_double(8);
  np8 = _sh_ljs_double(1000000);
  np7 = _sh_ljs_double(4);
  np6 = _sh_ljs_double(3);
  np5 = _sh_ljs_double(2);
  goto L20;
L20:
  ;
  // PhiInst
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[21] /*effects*/, get_read_prop_cache(shUnit) + 782);
  np4 = _sh_ljs_bool(locals.t6.raw == np0.raw);
  locals.t3 = locals.t5;
  if(_sh_ljs_get_bool(np4)) goto L113;
  goto L21;

L21:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[21] /*effects*/, &np0, get_write_prop_cache(shUnit) + 395);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 783);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[29] /*queue_pool*/, get_read_prop_cache(shUnit) + 784);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 785);
  np4 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t4, np2));
  if(_sh_ljs_get_bool(np4)) goto L63;
  goto L22;

L22:
  ;
  np4 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t2, np2));
  locals.t4 = _sh_ljs_undefined();
  if(_sh_ljs_get_bool(np4)) goto L24;
  goto L23;

L23:
  ;
  np4 = _sh_ljs_sub_rjs_inline(shr, &locals.t2, &np10);
  np4 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np4)));
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 786);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t7, &np4);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t8, get_symbols(shUnit)[15] /*len*/, &np4, get_write_prop_cache(shUnit) + 396);
  goto L24;
L24:
  ;
  // PhiInst
  np4 = _sh_ljs_bool(locals.t4.raw == np0.raw);
  if(_sh_ljs_get_bool(np4)) goto L25;
  goto L26;

L25:
  ;
  locals.t7 = _sh_ljs_load_from_env(locals.t1, 13);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 787);
  locals.t7 = _sh_ljs_new_object_with_parent(shr, &locals.t7);
  locals.t8 = _sh_ljs_new_array(shr, 0);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[14] /*buf*/, &locals.t8, get_write_prop_cache(shUnit) + 397);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[15] /*len*/, &np2, get_write_prop_cache(shUnit) + 398);
  locals.t4 = locals.t7;
  goto L26;
L26:
  ;
  // PhiInst
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[20] /*updates*/, &locals.t4, get_write_prop_cache(shUnit) + 399);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[29] /*queue_pool*/, get_read_prop_cache(shUnit) + 788);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 789);
  np4 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t7, np2));
  locals.t4 = _sh_ljs_undefined();
  if(_sh_ljs_get_bool(np4)) goto L28;
  goto L27;

L27:
  ;
  np4 = _sh_ljs_sub_rjs_inline(shr, &locals.t7, &np10);
  np4 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np4)));
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 790);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t7, &np4);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t8, get_symbols(shUnit)[15] /*len*/, &np4, get_write_prop_cache(shUnit) + 400);
  goto L28;
L28:
  ;
  // PhiInst
  np4 = _sh_ljs_bool(locals.t4.raw == np0.raw);
  if(_sh_ljs_get_bool(np4)) goto L29;
  goto L30;

L29:
  ;
  locals.t7 = _sh_ljs_load_from_env(locals.t1, 13);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 791);
  locals.t7 = _sh_ljs_new_object_with_parent(shr, &locals.t7);
  locals.t8 = _sh_ljs_new_array(shr, 0);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[14] /*buf*/, &locals.t8, get_write_prop_cache(shUnit) + 401);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[15] /*len*/, &np2, get_write_prop_cache(shUnit) + 402);
  locals.t4 = locals.t7;
  goto L30;
L30:
  ;
  // PhiInst
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[21] /*effects*/, &locals.t4, get_write_prop_cache(shUnit) + 403);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[22] /*exec*/, get_read_prop_cache(shUnit) + 792);
  locals.t4 = _sh_ljs_add_rjs_inline(shr, &locals.t4, &np10);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[22] /*exec*/, &locals.t4, get_write_prop_cache(shUnit) + 404);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 793);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 794);
  np4 = _sh_ljs_double(0);
  goto L31;
L31:
  ;
  // PhiInst
  np12 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np4, &locals.t7));
  if(_sh_ljs_get_bool(np12)) goto L32;
  goto L54;

L32:
  ;
  locals.t9 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &np4);
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[8] /*_0*/, get_read_prop_cache(shUnit) + 795);
  frame[1] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[9] /*_1*/, get_read_prop_cache(shUnit) + 796);
  frame[5] = _sh_ljs_load_from_env(locals.t1, 42);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t0;
  frame[2] = locals.t10;
  np12 = _sh_ljs_call(shr, frame, 3);
  if(_sh_ljs_get_bool(np12)) goto L33;
  goto L61;

L33:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 797);
  np12 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t10, &np2));
  if(_sh_ljs_get_bool(np12)) goto L62;
  goto L34;

L34:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 798);
  np12 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t10, &locals.t11));
  if(_sh_ljs_get_bool(np12)) goto L62;
  goto L35;

L35:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 799);
  locals.t8 = _sh_ljs_get_by_val_rjs(shr,&locals.t8, &locals.t10);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[64] /*kind*/, get_read_prop_cache(shUnit) + 800);
  goto L36;
L36:
  ;
  np13 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np2, locals.t8));
  np12 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np13)) goto L42;
  goto L37;

L37:
  ;
  np13 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np10, locals.t8));
  np12 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np13)) goto L42;
  goto L38;

L38:
  ;
  np13 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np5, locals.t8));
  np12 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np13)) goto L42;
  goto L39;

L39:
  ;
  np13 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np6, locals.t8));
  if(_sh_ljs_get_bool(np13)) goto L41;
  goto L40;

L40:
  ;
  np13 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np7, locals.t8));
  np12 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np13)) goto L42;
  goto L42;

L41:
  ;
  np12 = _sh_ljs_bool(true);
  goto L42;
L42:
  ;
  // PhiInst
  if(_sh_ljs_get_bool(np12)) goto L60;
  goto L43;

L43:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[23] /*runs*/, get_read_prop_cache(shUnit) + 801);
  locals.t8 = _sh_ljs_add_rjs_inline(shr, &locals.t8, &np10);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[23] /*runs*/, &locals.t8, get_write_prop_cache(shUnit) + 405);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[23] /*runs*/, get_read_prop_cache(shUnit) + 802);
  np13 = _sh_ljs_bool(_sh_ljs_less_equal_rjs_inline(shr, &locals.t8, &np8));
  np12 = _sh_ljs_bool(true);
  if(_sh_ljs_get_bool(np13)) goto L53;
  goto L44;

L44:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[20] /*updates*/, get_read_prop_cache(shUnit) + 803);
  np13 = _sh_ljs_bool(locals.t8.raw == np0.raw);
  if(_sh_ljs_get_bool(np13)) goto L48;
  goto L45;

L45:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 804);
  np13 = _sh_ljs_bool(_sh_ljs_less_equal_rjs_inline(shr, &np2, &locals.t11));
  if(_sh_ljs_get_bool(np13)) goto L47;
  goto L46;

L46:
  ;
  locals.t11 = _sh_ljs_load_from_env(locals.t1, 0);
  locals.t12 = _sh_ljs_create_this(shr, &locals.t11, &locals.t11, get_read_prop_cache(shUnit) + 805);
  frame[6] = locals.t11;
  frame[5] = locals.t11;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t11 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t11);

L47:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t8, get_symbols(shUnit)[15] /*len*/, &np2, get_write_prop_cache(shUnit) + 406);
  goto L48;
L48:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[21] /*effects*/, get_read_prop_cache(shUnit) + 806);
  np13 = _sh_ljs_bool(locals.t8.raw == np0.raw);
  if(_sh_ljs_get_bool(np13)) goto L52;
  goto L49;

L49:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 807);
  np13 = _sh_ljs_bool(_sh_ljs_less_equal_rjs_inline(shr, &np2, &locals.t11));
  if(_sh_ljs_get_bool(np13)) goto L51;
  goto L50;

L50:
  ;
  locals.t11 = _sh_ljs_load_from_env(locals.t1, 0);
  locals.t12 = _sh_ljs_create_this(shr, &locals.t11, &locals.t11, get_read_prop_cache(shUnit) + 808);
  frame[6] = locals.t11;
  frame[5] = locals.t11;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t11 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t11);

L51:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t8, get_symbols(shUnit)[15] /*len*/, &np2, get_write_prop_cache(shUnit) + 407);
  goto L52;
L52:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[25] /*runaway*/, &np11, get_write_prop_cache(shUnit) + 408);
  np12 = _sh_ljs_bool(false);
  goto L53;
L53:
  ;
  // PhiInst
  if(_sh_ljs_get_bool(np12)) goto L59;
  goto L54;

L54:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[29] /*queue_pool*/, get_read_prop_cache(shUnit) + 809);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 810);
  np12 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t8, &np3));
  if(_sh_ljs_get_bool(np12)) goto L55;
  goto L58;

L55:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 811);
  np12 = _sh_ljs_bool(_sh_ljs_less_equal_rjs_inline(shr, &np2, &locals.t8));
  if(_sh_ljs_get_bool(np12)) goto L57;
  goto L56;

L56:
  ;
  locals.t8 = _sh_ljs_load_from_env(locals.t1, 0);
  locals.t11 = _sh_ljs_create_this(shr, &locals.t8, &locals.t8, get_read_prop_cache(shUnit) + 812);
  frame[6] = locals.t8;
  frame[5] = locals.t8;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t8 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t8);

L57:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t6, get_symbols(shUnit)[15] /*len*/, &np2, get_write_prop_cache(shUnit) + 409);
  frame[5] = _sh_ljs_load_from_env(locals.t1, 32);
  frame[3] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[29] /*queue_pool*/, get_read_prop_cache(shUnit) + 813);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[2] = locals.t6;
  np12 = _sh_ljs_call(shr, frame, 2);
  goto L58;
L58:
  ;
  frame[5] = _sh_ljs_load_from_env(locals.t1, 47);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t0;
  np12 = _sh_ljs_call(shr, frame, 1);
  locals.t5 = locals.t3;
  goto L20;
L59:
  ;
  frame[5] = _sh_ljs_load_from_env(locals.t1, 48);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t0;
  frame[2] = locals.t10;
  np12 = _sh_ljs_call(shr, frame, 2);
  goto L61;
L60:
  ;
  frame[5] = _sh_ljs_load_from_env(locals.t1, 32);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t3;
  frame[2] = locals.t9;
  np12 = _sh_ljs_call(shr, frame, 2);
  goto L61;
L61:
  ;
  np12 = _sh_ljs_double(_sh_ljs_get_double(np4) + _sh_ljs_get_double(np10));
  np4 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np12)));
  goto L31;
L62:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t1, 0);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t4, &locals.t4, get_read_prop_cache(shUnit) + 814);
  frame[6] = locals.t4;
  frame[5] = locals.t4;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t4);

L63:
  ;
  np4 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np3));
  if(_sh_ljs_get_bool(np4)) goto L64;
  goto L67;

L64:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 815);
  np4 = _sh_ljs_bool(_sh_ljs_less_equal_rjs_inline(shr, &np2, &locals.t2));
  if(_sh_ljs_get_bool(np4)) goto L66;
  goto L65;

L65:
  ;
  locals.t2 = _sh_ljs_load_from_env(locals.t1, 0);
  locals.t4 = _sh_ljs_create_this(shr, &locals.t2, &locals.t2, get_read_prop_cache(shUnit) + 816);
  frame[6] = locals.t2;
  frame[5] = locals.t2;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t2 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t2);

L66:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t6, get_symbols(shUnit)[15] /*len*/, &np2, get_write_prop_cache(shUnit) + 410);
  frame[5] = _sh_ljs_load_from_env(locals.t1, 32);
  frame[3] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[29] /*queue_pool*/, get_read_prop_cache(shUnit) + 817);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[2] = locals.t6;
  np4 = _sh_ljs_call(shr, frame, 2);
  goto L67;
L67:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 818);
  np4 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t2, np2));
  if(_sh_ljs_get_bool(np4)) goto L113;
  goto L68;

L68:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[29] /*queue_pool*/, get_read_prop_cache(shUnit) + 819);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 820);
  np4 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t2, np2));
  locals.t5 = _sh_ljs_undefined();
  if(_sh_ljs_get_bool(np4)) goto L70;
  goto L69;

L69:
  ;
  np4 = _sh_ljs_sub_rjs_inline(shr, &locals.t2, &np10);
  np4 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np4)));
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 821);
  locals.t5 = _sh_ljs_get_by_val_rjs(shr,&locals.t2, &np4);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[15] /*len*/, &np4, get_write_prop_cache(shUnit) + 411);
  goto L70;
L70:
  ;
  // PhiInst
  np4 = _sh_ljs_bool(locals.t5.raw == np0.raw);
  if(_sh_ljs_get_bool(np4)) goto L71;
  goto L72;

L71:
  ;
  locals.t2 = _sh_ljs_load_from_env(locals.t1, 13);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 822);
  locals.t2 = _sh_ljs_new_object_with_parent(shr, &locals.t2);
  locals.t4 = _sh_ljs_new_array(shr, 0);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[14] /*buf*/, &locals.t4, get_write_prop_cache(shUnit) + 412);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[15] /*len*/, &np2, get_write_prop_cache(shUnit) + 413);
  locals.t5 = locals.t2;
  goto L72;
L72:
  ;
  // PhiInst
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[29] /*queue_pool*/, get_read_prop_cache(shUnit) + 823);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 824);
  np4 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t4, np2));
  locals.t2 = _sh_ljs_undefined();
  if(_sh_ljs_get_bool(np4)) goto L74;
  goto L73;

L73:
  ;
  np4 = _sh_ljs_sub_rjs_inline(shr, &locals.t4, &np10);
  np4 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np4)));
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 825);
  locals.t2 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &np4);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t6, get_symbols(shUnit)[15] /*len*/, &np4, get_write_prop_cache(shUnit) + 414);
  goto L74;
L74:
  ;
  // PhiInst
  np4 = _sh_ljs_bool(locals.t2.raw == np0.raw);
  if(_sh_ljs_get_bool(np4)) goto L75;
  goto L76;

L75:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t1, 13);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 826);
  locals.t4 = _sh_ljs_new_object_with_parent(shr, &locals.t4);
  locals.t6 = _sh_ljs_new_array(shr, 0);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[14] /*buf*/, &locals.t6, get_write_prop_cache(shUnit) + 415);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[15] /*len*/, &np2, get_write_prop_cache(shUnit) + 416);
  locals.t2 = locals.t4;
  goto L76;
L76:
  ;
  // PhiInst
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[20] /*updates*/, &locals.t2, get_write_prop_cache(shUnit) + 417);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[29] /*queue_pool*/, get_read_prop_cache(shUnit) + 827);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 828);
  np4 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t4, np2));
  locals.t2 = _sh_ljs_undefined();
  if(_sh_ljs_get_bool(np4)) goto L78;
  goto L77;

L77:
  ;
  np4 = _sh_ljs_sub_rjs_inline(shr, &locals.t4, &np10);
  np4 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np4)));
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 829);
  locals.t2 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &np4);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t6, get_symbols(shUnit)[15] /*len*/, &np4, get_write_prop_cache(shUnit) + 418);
  goto L78;
L78:
  ;
  // PhiInst
  np4 = _sh_ljs_bool(locals.t2.raw == np0.raw);
  if(_sh_ljs_get_bool(np4)) goto L79;
  goto L80;

L79:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t1, 13);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 830);
  locals.t4 = _sh_ljs_new_object_with_parent(shr, &locals.t4);
  locals.t6 = _sh_ljs_new_array(shr, 0);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[14] /*buf*/, &locals.t6, get_write_prop_cache(shUnit) + 419);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[15] /*len*/, &np2, get_write_prop_cache(shUnit) + 420);
  locals.t2 = locals.t4;
  goto L80;
L80:
  ;
  // PhiInst
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[21] /*effects*/, &locals.t2, get_write_prop_cache(shUnit) + 421);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[22] /*exec*/, get_read_prop_cache(shUnit) + 831);
  locals.t2 = _sh_ljs_add_rjs_inline(shr, &locals.t2, &np10);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[22] /*exec*/, &locals.t2, get_write_prop_cache(shUnit) + 422);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 832);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 833);
  np4 = _sh_ljs_double(0);
  goto L81;
L81:
  ;
  // PhiInst
  np12 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np4, &locals.t4));
  if(_sh_ljs_get_bool(np12)) goto L82;
  goto L105;

L82:
  ;
  locals.t6 = _sh_ljs_get_by_val_rjs(shr,&locals.t2, &np4);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[8] /*_0*/, get_read_prop_cache(shUnit) + 834);
  frame[1] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[9] /*_1*/, get_read_prop_cache(shUnit) + 835);
  frame[5] = _sh_ljs_load_from_env(locals.t1, 42);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t0;
  frame[2] = locals.t7;
  np13 = _sh_ljs_call(shr, frame, 3);
  np12 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np13)) goto L83;
  goto L93;

L83:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 836);
  np13 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t7, &np2));
  if(_sh_ljs_get_bool(np13)) goto L112;
  goto L84;

L84:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 837);
  np13 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t7, &locals.t8));
  if(_sh_ljs_get_bool(np13)) goto L112;
  goto L85;

L85:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 838);
  locals.t6 = _sh_ljs_get_by_val_rjs(shr,&locals.t6, &locals.t7);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[64] /*kind*/, get_read_prop_cache(shUnit) + 839);
  goto L86;
L86:
  ;
  np14 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np2, locals.t6));
  np13 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np14)) goto L92;
  goto L87;

L87:
  ;
  np14 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np10, locals.t6));
  np13 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np14)) goto L92;
  goto L88;

L88:
  ;
  np14 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np5, locals.t6));
  np13 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np14)) goto L92;
  goto L89;

L89:
  ;
  np14 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np6, locals.t6));
  if(_sh_ljs_get_bool(np14)) goto L91;
  goto L90;

L90:
  ;
  np14 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np7, locals.t6));
  np13 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np14)) goto L92;
  goto L92;

L91:
  ;
  np13 = _sh_ljs_bool(true);
  goto L92;
L92:
  ;
  // PhiInst
  np12 = np13;
  goto L93;
L93:
  ;
  // PhiInst
  if(_sh_ljs_get_bool(np12)) goto L94;
  goto L111;

L94:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[23] /*runs*/, get_read_prop_cache(shUnit) + 840);
  locals.t6 = _sh_ljs_add_rjs_inline(shr, &locals.t6, &np10);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[23] /*runs*/, &locals.t6, get_write_prop_cache(shUnit) + 423);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[23] /*runs*/, get_read_prop_cache(shUnit) + 841);
  np13 = _sh_ljs_bool(_sh_ljs_less_equal_rjs_inline(shr, &locals.t6, &np8));
  np12 = _sh_ljs_bool(true);
  if(_sh_ljs_get_bool(np13)) goto L104;
  goto L95;

L95:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[20] /*updates*/, get_read_prop_cache(shUnit) + 842);
  np13 = _sh_ljs_bool(locals.t6.raw == np0.raw);
  if(_sh_ljs_get_bool(np13)) goto L99;
  goto L96;

L96:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 843);
  np13 = _sh_ljs_bool(_sh_ljs_less_equal_rjs_inline(shr, &np2, &locals.t8));
  if(_sh_ljs_get_bool(np13)) goto L98;
  goto L97;

L97:
  ;
  locals.t8 = _sh_ljs_load_from_env(locals.t1, 0);
  locals.t9 = _sh_ljs_create_this(shr, &locals.t8, &locals.t8, get_read_prop_cache(shUnit) + 844);
  frame[6] = locals.t8;
  frame[5] = locals.t8;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t8 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t8);

L98:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t6, get_symbols(shUnit)[15] /*len*/, &np2, get_write_prop_cache(shUnit) + 424);
  goto L99;
L99:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[21] /*effects*/, get_read_prop_cache(shUnit) + 845);
  np13 = _sh_ljs_bool(locals.t6.raw == np0.raw);
  if(_sh_ljs_get_bool(np13)) goto L103;
  goto L100;

L100:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 846);
  np13 = _sh_ljs_bool(_sh_ljs_less_equal_rjs_inline(shr, &np2, &locals.t8));
  if(_sh_ljs_get_bool(np13)) goto L102;
  goto L101;

L101:
  ;
  locals.t8 = _sh_ljs_load_from_env(locals.t1, 0);
  locals.t9 = _sh_ljs_create_this(shr, &locals.t8, &locals.t8, get_read_prop_cache(shUnit) + 847);
  frame[6] = locals.t8;
  frame[5] = locals.t8;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t8 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t8);

L102:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t6, get_symbols(shUnit)[15] /*len*/, &np2, get_write_prop_cache(shUnit) + 425);
  goto L103;
L103:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[25] /*runaway*/, &np11, get_write_prop_cache(shUnit) + 426);
  np12 = _sh_ljs_bool(false);
  goto L104;
L104:
  ;
  // PhiInst
  if(_sh_ljs_get_bool(np12)) goto L110;
  goto L105;

L105:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[29] /*queue_pool*/, get_read_prop_cache(shUnit) + 848);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 849);
  np12 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t6, &np3));
  if(_sh_ljs_get_bool(np12)) goto L106;
  goto L109;

L106:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 850);
  np12 = _sh_ljs_bool(_sh_ljs_less_equal_rjs_inline(shr, &np2, &locals.t6));
  if(_sh_ljs_get_bool(np12)) goto L108;
  goto L107;

L107:
  ;
  locals.t6 = _sh_ljs_load_from_env(locals.t1, 0);
  locals.t8 = _sh_ljs_create_this(shr, &locals.t6, &locals.t6, get_read_prop_cache(shUnit) + 851);
  frame[6] = locals.t6;
  frame[5] = locals.t6;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t6 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t6);

L108:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[15] /*len*/, &np2, get_write_prop_cache(shUnit) + 427);
  frame[5] = _sh_ljs_load_from_env(locals.t1, 32);
  frame[3] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[29] /*queue_pool*/, get_read_prop_cache(shUnit) + 852);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[2] = locals.t3;
  np12 = _sh_ljs_call(shr, frame, 2);
  goto L109;
L109:
  ;
  frame[5] = _sh_ljs_load_from_env(locals.t1, 47);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t0;
  np12 = _sh_ljs_call(shr, frame, 1);
  goto L20;
L110:
  ;
  frame[5] = _sh_ljs_load_from_env(locals.t1, 48);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t0;
  frame[2] = locals.t7;
  np12 = _sh_ljs_call(shr, frame, 2);
  goto L111;
L111:
  ;
  np12 = _sh_ljs_double(_sh_ljs_get_double(np4) + _sh_ljs_get_double(np10));
  np4 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np12)));
  goto L81;
L112:
  ;
  locals.t2 = _sh_ljs_load_from_env(locals.t1, 0);
  locals.t4 = _sh_ljs_create_this(shr, &locals.t2, &locals.t2, get_read_prop_cache(shUnit) + 853);
  frame[6] = locals.t2;
  frame[5] = locals.t2;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t2 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t2);

L113:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[29] /*queue_pool*/, get_read_prop_cache(shUnit) + 854);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 855);
  np3 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np3));
  if(_sh_ljs_get_bool(np3)) goto L114;
  goto L117;

L114:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 856);
  np3 = _sh_ljs_bool(_sh_ljs_less_equal_rjs_inline(shr, &np2, &locals.t2));
  if(_sh_ljs_get_bool(np3)) goto L116;
  goto L115;

L115:
  ;
  locals.t2 = _sh_ljs_load_from_env(locals.t1, 0);
  locals.t4 = _sh_ljs_create_this(shr, &locals.t2, &locals.t2, get_read_prop_cache(shUnit) + 857);
  frame[6] = locals.t2;
  frame[5] = locals.t2;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t2 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t2);

L116:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[15] /*len*/, &np2, get_write_prop_cache(shUnit) + 428);
  frame[5] = _sh_ljs_load_from_env(locals.t1, 32);
  frame[3] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[29] /*queue_pool*/, get_read_prop_cache(shUnit) + 858);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[2] = locals.t3;
  np2 = _sh_ljs_call(shr, frame, 2);
  goto L117;
L117:
  ;
  if(_sh_ljs_get_bool(np1)) goto L121;
  goto L118;

L118:
  ;
  np1 = _sh_ljs_double(0);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[23] /*runs*/, &np1, get_write_prop_cache(shUnit) + 429);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[31] /*notified_in_round*/, get_read_prop_cache(shUnit) + 859);
  if(_sh_ljs_to_boolean(locals.t1)) goto L119;
  goto L121;

L119:
  ;
  np1 = _sh_ljs_bool(false);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[31] /*notified_in_round*/, &np1, get_write_prop_cache(shUnit) + 430);
  locals.t0 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[30] /*on_schedule*/, get_read_prop_cache(shUnit) + 860);
  np1 = _sh_ljs_bool(locals.t0.raw == np0.raw);
  if(_sh_ljs_get_bool(np1)) goto L121;
  goto L120;

L120:
  ;
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t0;
  frame[4] = _sh_ljs_undefined();
  locals.t0 = _sh_ljs_call(shr, frame, 0);
  goto L121;
L121:
  ;
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:2649:1
static SHLegacyValue _51__M0MP38opraying8reactive16ReactiveTopology8Topology20run__queued__updates(SHRuntime *shr) {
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
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 12);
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
  SHLegacyValue np6 = _sh_ljs_undefined();
  SHLegacyValue np7 = _sh_ljs_undefined();
  SHLegacyValue np8 = _sh_ljs_undefined();
  SHLegacyValue np9 = _sh_ljs_undefined();

L0:
  ;
  locals.t1 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t0 = _sh_ljs_param(frame, 1);
  np1 = _sh_ljs_double(0);
  np0 = _sh_ljs_undefined();
  np6 = _sh_ljs_bool(true);
  np4 = _sh_ljs_double(1);
  np3 = _sh_ljs_double(1000000);
  np2 = _sh_ljs_double(0);
  goto L1;
L1:
  ;
  // PhiInst
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[20] /*updates*/, get_read_prop_cache(shUnit) + 861);
  np7 = _sh_ljs_bool(locals.t2.raw == np0.raw);
  if(_sh_ljs_get_bool(np7)) goto L19;
  goto L2;

L2:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 862);
  np7 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np2, &locals.t3));
  if(_sh_ljs_get_bool(np7)) goto L3;
  goto L19;

L3:
  ;
  np7 = _sh_ljs_bool(_sh_ljs_get_double(np2) < _sh_ljs_get_double(np1));
  if(_sh_ljs_get_bool(np7)) goto L18;
  goto L4;

L4:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 863);
  np7 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &np2, &locals.t3));
  if(_sh_ljs_get_bool(np7)) goto L18;
  goto L5;

L5:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 864);
  locals.t2 = _sh_ljs_get_by_val_rjs(shr,&locals.t2, &np2);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[8] /*_0*/, get_read_prop_cache(shUnit) + 865);
  frame[1] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[9] /*_1*/, get_read_prop_cache(shUnit) + 866);
  np7 = _sh_ljs_double(_sh_ljs_get_double(np2) + _sh_ljs_get_double(np4));
  np7 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np7)));
  frame[5] = _sh_ljs_load_from_env(locals.t1, 42);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t0;
  frame[2] = locals.t3;
  np8 = _sh_ljs_call(shr, frame, 3);
  np2 = np7;
  if(_sh_ljs_get_bool(np8)) goto L6;
  goto L1;

L6:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[23] /*runs*/, get_read_prop_cache(shUnit) + 867);
  locals.t2 = _sh_ljs_add_rjs_inline(shr, &locals.t2, &np4);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[23] /*runs*/, &locals.t2, get_write_prop_cache(shUnit) + 431);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[23] /*runs*/, get_read_prop_cache(shUnit) + 868);
  np9 = _sh_ljs_bool(_sh_ljs_less_equal_rjs_inline(shr, &locals.t2, &np3));
  np8 = _sh_ljs_bool(true);
  if(_sh_ljs_get_bool(np9)) goto L16;
  goto L7;

L7:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[20] /*updates*/, get_read_prop_cache(shUnit) + 869);
  np9 = _sh_ljs_bool(locals.t2.raw == np0.raw);
  if(_sh_ljs_get_bool(np9)) goto L11;
  goto L8;

L8:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 870);
  np9 = _sh_ljs_bool(_sh_ljs_less_equal_rjs_inline(shr, &np1, &locals.t4));
  if(_sh_ljs_get_bool(np9)) goto L10;
  goto L9;

L9:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t1, 0);
  locals.t5 = _sh_ljs_create_this(shr, &locals.t4, &locals.t4, get_read_prop_cache(shUnit) + 871);
  frame[6] = locals.t4;
  frame[5] = locals.t4;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t4);

L10:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[15] /*len*/, &np1, get_write_prop_cache(shUnit) + 432);
  goto L11;
L11:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[21] /*effects*/, get_read_prop_cache(shUnit) + 872);
  np9 = _sh_ljs_bool(locals.t2.raw == np0.raw);
  if(_sh_ljs_get_bool(np9)) goto L15;
  goto L12;

L12:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 873);
  np9 = _sh_ljs_bool(_sh_ljs_less_equal_rjs_inline(shr, &np1, &locals.t4));
  if(_sh_ljs_get_bool(np9)) goto L14;
  goto L13;

L13:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t1, 0);
  locals.t5 = _sh_ljs_create_this(shr, &locals.t4, &locals.t4, get_read_prop_cache(shUnit) + 874);
  frame[6] = locals.t4;
  frame[5] = locals.t4;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t4);

L14:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[15] /*len*/, &np1, get_write_prop_cache(shUnit) + 433);
  goto L15;
L15:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[25] /*runaway*/, &np6, get_write_prop_cache(shUnit) + 434);
  np8 = _sh_ljs_bool(false);
  goto L16;
L16:
  ;
  // PhiInst
  if(_sh_ljs_get_bool(np8)) goto L17;
  goto L19;

L17:
  ;
  frame[5] = _sh_ljs_load_from_env(locals.t1, 48);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t0;
  frame[2] = locals.t3;
  np8 = _sh_ljs_call(shr, frame, 2);
  np2 = np7;
  goto L1;
L18:
  ;
  locals.t2 = _sh_ljs_load_from_env(locals.t1, 0);
  locals.t3 = _sh_ljs_create_this(shr, &locals.t2, &locals.t2, get_read_prop_cache(shUnit) + 875);
  frame[6] = locals.t2;
  frame[5] = locals.t2;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t2 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t2);

L19:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[20] /*updates*/, get_read_prop_cache(shUnit) + 876);
  np2 = _sh_ljs_bool(locals.t2.raw == np0.raw);
  if(_sh_ljs_get_bool(np2)) goto L25;
  goto L20;

L20:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[20] /*updates*/, &np0, get_write_prop_cache(shUnit) + 435);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[29] /*queue_pool*/, get_read_prop_cache(shUnit) + 877);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 878);
  np2 = _sh_ljs_double(8);
  np2 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t3, &np2));
  if(_sh_ljs_get_bool(np2)) goto L21;
  goto L24;

L21:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 879);
  np2 = _sh_ljs_bool(_sh_ljs_less_equal_rjs_inline(shr, &np1, &locals.t3));
  if(_sh_ljs_get_bool(np2)) goto L23;
  goto L22;

L22:
  ;
  locals.t3 = _sh_ljs_load_from_env(locals.t1, 0);
  locals.t4 = _sh_ljs_create_this(shr, &locals.t3, &locals.t3, get_read_prop_cache(shUnit) + 880);
  frame[6] = locals.t3;
  frame[5] = locals.t3;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t3);

L23:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[15] /*len*/, &np1, get_write_prop_cache(shUnit) + 436);
  frame[5] = _sh_ljs_load_from_env(locals.t1, 32);
  frame[3] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[29] /*queue_pool*/, get_read_prop_cache(shUnit) + 881);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[2] = locals.t2;
  np1 = _sh_ljs_call(shr, frame, 2);
  goto L24;
L24:
  ;
  _sh_leave(shr, &locals.head, frame);
  return np0;

L25:
  ;
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:2709:1
static SHLegacyValue _52__M0MP38opraying8reactive16ReactiveTopology8Topology8run__top(SHRuntime *shr) {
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
    SHLegacyValue t11;
    SHLegacyValue t12;
    SHLegacyValue t13;
    SHLegacyValue t14;
    SHLegacyValue t15;
    SHLegacyValue t16;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 12);
  locals.head.count =17;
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
  locals.t11 = _sh_ljs_undefined();
  locals.t12 = _sh_ljs_undefined();
  locals.t13 = _sh_ljs_undefined();
  locals.t14 = _sh_ljs_undefined();
  locals.t15 = _sh_ljs_undefined();
  locals.t16 = _sh_ljs_undefined();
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

L0:
  ;
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t3 = _sh_ljs_create_environment(shr, &locals.t0, 3);
  locals.t2 = _sh_ljs_param(frame, 1);
  _sh_ljs_store_to_env(shr, locals.t3,locals.t2, 0);
  locals.t1 = _sh_ljs_param(frame, 2);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 882);
  np6 = _sh_ljs_double(0);
  np0 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t1, &np6));
  if(_sh_ljs_get_bool(np0)) goto L134;
  goto L1;

L1:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 883);
  np0 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t1, &locals.t5));
  if(_sh_ljs_get_bool(np0)) goto L134;
  goto L2;

L2:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 884);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &locals.t1);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[66] /*state*/, get_read_prop_cache(shUnit) + 885);
  np0 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t5, np6));
  if(_sh_ljs_get_bool(np0)) goto L133;
  goto L3;

L3:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[86] /*disposed*/, get_read_prop_cache(shUnit) + 886);
  if(_sh_ljs_to_boolean(locals.t5)) goto L133;
  goto L4;

L4:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[64] /*kind*/, get_read_prop_cache(shUnit) + 887);
  goto L5;
L5:
  ;
  np4 = _sh_ljs_double(1);
  np0 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np4, locals.t4));
  np7 = _sh_ljs_bool(true);
  if(_sh_ljs_get_bool(np0)) goto L9;
  goto L6;

L6:
  ;
  np0 = _sh_ljs_double(2);
  np0 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np0, locals.t4));
  np7 = _sh_ljs_bool(true);
  if(_sh_ljs_get_bool(np0)) goto L9;
  goto L7;

L7:
  ;
  np0 = _sh_ljs_double(3);
  np0 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np0, locals.t4));
  np7 = _sh_ljs_bool(true);
  if(_sh_ljs_get_bool(np0)) goto L9;
  goto L8;

L8:
  ;
  np7 = _sh_ljs_bool(false);
  goto L9;
L9:
  ;
  // PhiInst
  np0 = _sh_ljs_undefined();
  np1 = _sh_ljs_double(2);
  if(_sh_ljs_get_bool(np7)) goto L10;
  goto L133;

L10:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 888);
  np7 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t1, &np6));
  if(_sh_ljs_get_bool(np7)) goto L132;
  goto L11;

L11:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 889);
  np7 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t1, &locals.t5));
  if(_sh_ljs_get_bool(np7)) goto L132;
  goto L12;

L12:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 890);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &locals.t1);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[66] /*state*/, get_read_prop_cache(shUnit) + 891);
  np8 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t4, np1));
  np7 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np8)) goto L13;
  goto L16;

L13:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 892);
  np8 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t1, &np6));
  if(_sh_ljs_get_bool(np8)) goto L131;
  goto L14;

L14:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 893);
  np8 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t1, &locals.t5));
  if(_sh_ljs_get_bool(np8)) goto L131;
  goto L15;

L15:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 894);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &locals.t1);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[86] /*disposed*/, get_read_prop_cache(shUnit) + 895);
  np7 = _sh_ljs_bool(!_sh_ljs_to_boolean(locals.t4));
  goto L16;
L16:
  ;
  // PhiInst
  if(_sh_ljs_get_bool(np7)) goto L130;
  goto L17;

L17:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 896);
  np7 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t1, &np6));
  if(_sh_ljs_get_bool(np7)) goto L129;
  goto L18;

L18:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 897);
  np7 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t1, &locals.t5));
  if(_sh_ljs_get_bool(np7)) goto L129;
  goto L19;

L19:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 898);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &locals.t1);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[66] /*state*/, get_read_prop_cache(shUnit) + 899);
  np7 = _sh_ljs_bool(!_sh_ljs_strict_equal_inline(locals.t4, np4));
  locals.t4 = _sh_ljs_bool(true);
  if(_sh_ljs_get_bool(np7)) goto L24;
  goto L20;

L20:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 900);
  np7 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t1, &np6));
  if(_sh_ljs_get_bool(np7)) goto L23;
  goto L21;

L21:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 901);
  np7 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t1, &locals.t6));
  if(_sh_ljs_get_bool(np7)) goto L23;
  goto L22;

L22:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 902);
  locals.t5 = _sh_ljs_get_by_val_rjs(shr,&locals.t5, &locals.t1);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[86] /*disposed*/, get_read_prop_cache(shUnit) + 903);
  goto L24;
L23:
  ;
  locals.t5 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t6 = _sh_ljs_create_this(shr, &locals.t5, &locals.t5, get_read_prop_cache(shUnit) + 904);
  frame[6] = locals.t5;
  frame[5] = locals.t5;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t5);

L24:
  ;
  // PhiInst
  if(_sh_ljs_to_boolean(locals.t4)) goto L128;
  goto L25;

L25:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 905);
  np7 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t1, &np6));
  if(_sh_ljs_get_bool(np7)) goto L127;
  goto L26;

L26:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 906);
  np7 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t1, &locals.t5));
  if(_sh_ljs_get_bool(np7)) goto L127;
  goto L27;

L27:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 907);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &locals.t1);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[19] /*owner*/, get_read_prop_cache(shUnit) + 908);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[84] /*parking*/, get_read_prop_cache(shUnit) + 909);
  np7 = _sh_ljs_bool(locals.t4.raw == np0.raw);
  if(_sh_ljs_get_bool(np7)) goto L28;
  goto L43;

L28:
  ;
  np7 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t6, &np6));
  if(_sh_ljs_get_bool(np7)) goto L30;
  goto L29;

L29:
  ;
  frame[5] = _sh_ljs_load_from_env(locals.t0, 50);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t2;
  frame[2] = locals.t1;
  np7 = _sh_ljs_call(shr, frame, 2);
  _sh_leave(shr, &locals.head, frame);
  return np0;

L30:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 910);
  np7 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t6, &np6));
  if(_sh_ljs_get_bool(np7)) goto L126;
  goto L31;

L31:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 911);
  np7 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t6, &locals.t5));
  if(_sh_ljs_get_bool(np7)) goto L126;
  goto L32;

L32:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 912);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &locals.t6);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[84] /*parking*/, get_read_prop_cache(shUnit) + 913);
  np7 = _sh_ljs_bool(locals.t5.raw == np0.raw);
  if(_sh_ljs_get_bool(np7)) goto L33;
  goto L43;

L33:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[19] /*owner*/, get_read_prop_cache(shUnit) + 914);
  np7 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t5, &np6));
  if(_sh_ljs_get_bool(np7)) goto L43;
  goto L34;

L34:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[64] /*kind*/, get_read_prop_cache(shUnit) + 915);
  goto L35;
L35:
  ;
  np8 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np4, locals.t5));
  np7 = _sh_ljs_bool(true);
  if(_sh_ljs_get_bool(np8)) goto L39;
  goto L36;

L36:
  ;
  np8 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np1, locals.t5));
  np7 = _sh_ljs_bool(true);
  if(_sh_ljs_get_bool(np8)) goto L39;
  goto L37;

L37:
  ;
  np8 = _sh_ljs_double(3);
  np8 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np8, locals.t5));
  np7 = _sh_ljs_bool(true);
  if(_sh_ljs_get_bool(np8)) goto L39;
  goto L38;

L38:
  ;
  np7 = _sh_ljs_bool(false);
  goto L39;
L39:
  ;
  // PhiInst
  if(_sh_ljs_get_bool(np7)) goto L40;
  goto L42;

L40:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[66] /*state*/, get_read_prop_cache(shUnit) + 916);
  np7 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t5, np6));
  if(_sh_ljs_get_bool(np7)) goto L41;
  goto L43;

L41:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[72] /*updated_at*/, get_read_prop_cache(shUnit) + 917);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[22] /*exec*/, get_read_prop_cache(shUnit) + 918);
  np7 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t5, &locals.t4));
  if(_sh_ljs_get_bool(np7)) goto L42;
  goto L43;

L42:
  ;
  frame[5] = _sh_ljs_load_from_env(locals.t0, 50);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t2;
  frame[2] = locals.t1;
  np7 = _sh_ljs_call(shr, frame, 2);
  _sh_leave(shr, &locals.head, frame);
  return np0;

L43:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[28] /*ancestors_buf*/, get_read_prop_cache(shUnit) + 919);
  _sh_ljs_store_to_env(shr, locals.t3,locals.t5, 1);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 920);
  _sh_ljs_store_to_env(shr, locals.t3,locals.t4, 2);
  frame[5] = _sh_ljs_load_from_env(locals.t0, 33);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t5;
  frame[2] = locals.t1;
  np7 = _sh_ljs_call(shr, frame, 2);
  np7 = _sh_ljs_double(3);
  goto L44;
L44:
  ;
  // PhiInst
  np8 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t6, &np6));
  if(_sh_ljs_get_bool(np8)) goto L113;
  goto L45;

L45:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 921);
  np8 = _sh_ljs_sub_rjs_inline(shr, &locals.t7, &np4);
  np8 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np8)));
  goto L46;
L46:
  ;
  // PhiInst
  np9 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &np8, &locals.t4));
  if(_sh_ljs_get_bool(np9)) goto L52;
  goto L47;

L47:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 922);
  np9 = _sh_ljs_bool(_sh_ljs_greater_rjs_inline(shr, &locals.t7, &locals.t4));
  if(_sh_ljs_get_bool(np9)) goto L49;
  goto L48;

L48:
  ;
  _sh_leave(shr, &locals.head, frame);
  return np0;

L49:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 923);
  np9 = _sh_ljs_bool(!_sh_ljs_strict_equal_inline(locals.t7, np6));
  if(_sh_ljs_get_bool(np9)) goto L51;
  goto L50;

L50:
  ;
  locals.t8 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t9 = _sh_ljs_create_this(shr, &locals.t8, &locals.t8, get_read_prop_cache(shUnit) + 924);
  frame[6] = locals.t8;
  frame[5] = locals.t8;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t8 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t8);

L51:
  ;
  np9 = _sh_ljs_sub_rjs_inline(shr, &locals.t7, &np4);
  np9 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np9)));
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 925);
  locals.t7 = _sh_ljs_get_by_val_rjs(shr,&locals.t7, &np9);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t5, get_symbols(shUnit)[15] /*len*/, &np9, get_write_prop_cache(shUnit) + 437);
  goto L47;
L52:
  ;
  locals.t9 = _sh_ljs_create_environment(shr, &locals.t3, 1);
  _sh_ljs_store_to_env(shr, locals.t9,np0, 0);
  np9 = _sh_ljs_bool(_sh_ljs_get_double(np8) < _sh_ljs_get_double(np6));
  if(_sh_ljs_get_bool(np9)) goto L112;
  goto L53;

L53:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 926);
  np9 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &np8, &locals.t7));
  if(_sh_ljs_get_bool(np9)) goto L112;
  goto L54;

L54:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 927);
  locals.t8 = _sh_ljs_get_by_val_rjs(shr,&locals.t7, &np8);
  _sh_ljs_store_to_env(shr, locals.t9,locals.t8, 0);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 928);
  np9 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t8, &np6));
  if(_sh_ljs_get_bool(np9)) goto L111;
  goto L55;

L55:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 929);
  np9 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t8, &locals.t10));
  if(_sh_ljs_get_bool(np9)) goto L111;
  goto L56;

L56:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 930);
  locals.t7 = _sh_ljs_get_by_val_rjs(shr,&locals.t7, &locals.t8);
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[86] /*disposed*/, get_read_prop_cache(shUnit) + 931);
  if(_sh_ljs_to_boolean(locals.t10)) goto L110;
  goto L57;

L57:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[84] /*parking*/, get_read_prop_cache(shUnit) + 932);
  np9 = _sh_ljs_bool(locals.t10.raw == np0.raw);
  if(_sh_ljs_get_bool(np9)) goto L100;
  goto L58;

L58:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t10,get_symbols(shUnit)[131] /*guard_id*/, get_read_prop_cache(shUnit) + 933);
  np9 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t11, &np6));
  if(_sh_ljs_get_bool(np9)) goto L59;
  goto L70;

L59:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 934);
  locals.t12 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t10,get_symbols(shUnit)[131] /*guard_id*/, get_read_prop_cache(shUnit) + 935);
  np9 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t12, &np6));
  if(_sh_ljs_get_bool(np9)) goto L99;
  goto L60;

L60:
  ;
  locals.t13 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 936);
  np9 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t12, &locals.t13));
  if(_sh_ljs_get_bool(np9)) goto L99;
  goto L61;

L61:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 937);
  locals.t11 = _sh_ljs_get_by_val_rjs(shr,&locals.t11, &locals.t12);
  locals.t12 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[86] /*disposed*/, get_read_prop_cache(shUnit) + 938);
  if(_sh_ljs_to_boolean(locals.t12)) goto L70;
  goto L62;

L62:
  ;
  locals.t12 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[66] /*state*/, get_read_prop_cache(shUnit) + 939);
  np9 = _sh_ljs_bool(!_sh_ljs_strict_equal_inline(locals.t12, np6));
  if(_sh_ljs_get_bool(np9)) goto L63;
  goto L70;

L63:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[64] /*kind*/, get_read_prop_cache(shUnit) + 940);
  goto L64;
L64:
  ;
  np10 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np4, locals.t11));
  np9 = _sh_ljs_bool(true);
  if(_sh_ljs_get_bool(np10)) goto L68;
  goto L65;

L65:
  ;
  np10 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np1, locals.t11));
  np9 = _sh_ljs_bool(true);
  if(_sh_ljs_get_bool(np10)) goto L68;
  goto L66;

L66:
  ;
  np10 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np7, locals.t11));
  np9 = _sh_ljs_bool(true);
  if(_sh_ljs_get_bool(np10)) goto L68;
  goto L67;

L67:
  ;
  np9 = _sh_ljs_bool(false);
  goto L68;
L68:
  ;
  // PhiInst
  if(_sh_ljs_get_bool(np9)) goto L69;
  goto L70;

L69:
  ;
  frame[5] = _sh_ljs_load_from_env(locals.t0, 48);
  frame[2] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t10,get_symbols(shUnit)[131] /*guard_id*/, get_read_prop_cache(shUnit) + 941);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t2;
  np9 = _sh_ljs_call(shr, frame, 2);
  goto L70;
L70:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 942);
  np9 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t1, &np6));
  if(_sh_ljs_get_bool(np9)) goto L98;
  goto L71;

L71:
  ;
  locals.t12 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 943);
  np9 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t1, &locals.t12));
  if(_sh_ljs_get_bool(np9)) goto L98;
  goto L72;

L72:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 944);
  locals.t11 = _sh_ljs_get_by_val_rjs(shr,&locals.t11, &locals.t1);
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[86] /*disposed*/, get_read_prop_cache(shUnit) + 945);
  if(_sh_ljs_to_boolean(locals.t11)) goto L93;
  goto L73;

L73:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t10,get_symbols(shUnit)[104] /*parked*/, get_read_prop_cache(shUnit) + 946);
  if(_sh_ljs_to_boolean(locals.t11)) goto L74;
  goto L100;

L74:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 947);
  np9 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t1, &np6));
  if(_sh_ljs_get_bool(np9)) goto L92;
  goto L75;

L75:
  ;
  locals.t12 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 948);
  np9 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t1, &locals.t12));
  if(_sh_ljs_get_bool(np9)) goto L92;
  goto L76;

L76:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 949);
  locals.t11 = _sh_ljs_get_by_val_rjs(shr,&locals.t11, &locals.t1);
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[66] /*state*/, get_read_prop_cache(shUnit) + 950);
  np9 = _sh_ljs_bool(!_sh_ljs_strict_equal_inline(locals.t11, np6));
  if(_sh_ljs_get_bool(np9)) goto L77;
  goto L86;

L77:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 951);
  np9 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t1, &np6));
  if(_sh_ljs_get_bool(np9)) goto L91;
  goto L78;

L78:
  ;
  locals.t12 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 952);
  np9 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t1, &locals.t12));
  if(_sh_ljs_get_bool(np9)) goto L91;
  goto L79;

L79:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 953);
  locals.t11 = _sh_ljs_get_by_val_rjs(shr,&locals.t11, &locals.t1);
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[65] /*generation*/, get_read_prop_cache(shUnit) + 954);
  locals.t12 = _sh_ljs_new_object_with_buffer(shr, shUnit, 2, 1);
  _sh_prstore(shr, &locals.t12, 0, &locals.t1);
  _sh_prstore(shr, &locals.t12, 1, &locals.t11);
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t10,get_symbols(shUnit)[130] /*deferred*/, get_read_prop_cache(shUnit) + 955);
  locals.t13 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 956);
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 957);
  np10 = _sh_ljs_double(0);
  goto L80;
L80:
  ;
  // PhiInst
  np11 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np10, &locals.t13));
  np9 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np11)) goto L81;
  goto L84;

L81:
  ;
  locals.t14 = _sh_ljs_get_by_val_rjs(shr,&locals.t11, &np10);
  locals.t16 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t14,get_symbols(shUnit)[8] /*_0*/, get_read_prop_cache(shUnit) + 958);
  locals.t15 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t12,get_symbols(shUnit)[8] /*_0*/, get_read_prop_cache(shUnit) + 959);
  np11 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t16, locals.t15));
  if(_sh_ljs_get_bool(np11)) goto L82;
  goto L83;

L82:
  ;
  locals.t15 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t14,get_symbols(shUnit)[9] /*_1*/, get_read_prop_cache(shUnit) + 960);
  locals.t14 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t12,get_symbols(shUnit)[9] /*_1*/, get_read_prop_cache(shUnit) + 961);
  np11 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t15, locals.t14));
  np9 = _sh_ljs_bool(true);
  if(_sh_ljs_get_bool(np11)) goto L84;
  goto L83;

L83:
  ;
  np11 = _sh_ljs_double(_sh_ljs_get_double(np10) + _sh_ljs_get_double(np4));
  np10 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np11)));
  goto L80;
L84:
  ;
  // PhiInst
  if(_sh_ljs_get_bool(np9)) goto L86;
  goto L85;

L85:
  ;
  frame[5] = _sh_ljs_load_from_env(locals.t0, 32);
  frame[3] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t10,get_symbols(shUnit)[130] /*deferred*/, get_read_prop_cache(shUnit) + 962);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[2] = locals.t12;
  np9 = _sh_ljs_call(shr, frame, 2);
  goto L86;
L86:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 963);
  np9 = _sh_ljs_bool(_sh_ljs_greater_rjs_inline(shr, &locals.t10, &locals.t4));
  if(_sh_ljs_get_bool(np9)) goto L88;
  goto L87;

L87:
  ;
  _sh_leave(shr, &locals.head, frame);
  return np0;

L88:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 964);
  np9 = _sh_ljs_bool(!_sh_ljs_strict_equal_inline(locals.t10, np6));
  if(_sh_ljs_get_bool(np9)) goto L90;
  goto L89;

L89:
  ;
  locals.t11 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t12 = _sh_ljs_create_this(shr, &locals.t11, &locals.t11, get_read_prop_cache(shUnit) + 965);
  frame[6] = locals.t11;
  frame[5] = locals.t11;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t11 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t11);

L90:
  ;
  np9 = _sh_ljs_sub_rjs_inline(shr, &locals.t10, &np4);
  np9 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np9)));
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 966);
  locals.t10 = _sh_ljs_get_by_val_rjs(shr,&locals.t10, &np9);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t5, get_symbols(shUnit)[15] /*len*/, &np9, get_write_prop_cache(shUnit) + 438);
  goto L86;
L91:
  ;
  locals.t10 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t11 = _sh_ljs_create_this(shr, &locals.t10, &locals.t10, get_read_prop_cache(shUnit) + 967);
  frame[6] = locals.t10;
  frame[5] = locals.t10;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t10 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t10);

L92:
  ;
  locals.t10 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t11 = _sh_ljs_create_this(shr, &locals.t10, &locals.t10, get_read_prop_cache(shUnit) + 968);
  frame[6] = locals.t10;
  frame[5] = locals.t10;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t10 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t10);

L93:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 969);
  np9 = _sh_ljs_bool(_sh_ljs_greater_rjs_inline(shr, &locals.t10, &locals.t4));
  if(_sh_ljs_get_bool(np9)) goto L95;
  goto L94;

L94:
  ;
  _sh_leave(shr, &locals.head, frame);
  return np0;

L95:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 970);
  np9 = _sh_ljs_bool(!_sh_ljs_strict_equal_inline(locals.t10, np6));
  if(_sh_ljs_get_bool(np9)) goto L97;
  goto L96;

L96:
  ;
  locals.t11 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t12 = _sh_ljs_create_this(shr, &locals.t11, &locals.t11, get_read_prop_cache(shUnit) + 971);
  frame[6] = locals.t11;
  frame[5] = locals.t11;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t11 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t11);

L97:
  ;
  np9 = _sh_ljs_sub_rjs_inline(shr, &locals.t10, &np4);
  np9 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np9)));
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 972);
  locals.t10 = _sh_ljs_get_by_val_rjs(shr,&locals.t10, &np9);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t5, get_symbols(shUnit)[15] /*len*/, &np9, get_write_prop_cache(shUnit) + 439);
  goto L93;
L98:
  ;
  locals.t10 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t11 = _sh_ljs_create_this(shr, &locals.t10, &locals.t10, get_read_prop_cache(shUnit) + 973);
  frame[6] = locals.t10;
  frame[5] = locals.t10;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t10 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t10);

L99:
  ;
  locals.t10 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t11 = _sh_ljs_create_this(shr, &locals.t10, &locals.t10, get_read_prop_cache(shUnit) + 974);
  frame[6] = locals.t10;
  frame[5] = locals.t10;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t10 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t10);

L100:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[64] /*kind*/, get_read_prop_cache(shUnit) + 975);
  goto L101;
L101:
  ;
  np10 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np4, locals.t10));
  np9 = _sh_ljs_bool(true);
  if(_sh_ljs_get_bool(np10)) goto L105;
  goto L102;

L102:
  ;
  np10 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np1, locals.t10));
  np9 = _sh_ljs_bool(true);
  if(_sh_ljs_get_bool(np10)) goto L105;
  goto L103;

L103:
  ;
  np10 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np7, locals.t10));
  np9 = _sh_ljs_bool(true);
  if(_sh_ljs_get_bool(np10)) goto L105;
  goto L104;

L104:
  ;
  np9 = _sh_ljs_bool(false);
  goto L105;
L105:
  ;
  // PhiInst
  if(_sh_ljs_get_bool(np9)) goto L106;
  goto L110;

L106:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[66] /*state*/, get_read_prop_cache(shUnit) + 976);
  np9 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t10, np4));
  if(_sh_ljs_get_bool(np9)) goto L109;
  goto L107;

L107:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[66] /*state*/, get_read_prop_cache(shUnit) + 977);
  np9 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t7, np1));
  if(_sh_ljs_get_bool(np9)) goto L108;
  goto L110;

L108:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[20] /*updates*/, get_read_prop_cache(shUnit) + 978);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[20] /*updates*/, &np0, get_write_prop_cache(shUnit) + 440);
  frame[5] = _sh_ljs_load_from_env(locals.t0, 46);
  frame[1] = _sh_ljs_create_closure(shr, &locals.t9, _66__3_, &s_function_info_table[66], shUnit);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t2;
  frame[2] = _sh_ljs_bool(false);
  locals.t9 = _sh_ljs_call(shr, frame, 3);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[20] /*updates*/, &locals.t7, get_write_prop_cache(shUnit) + 441);
  goto L110;
L109:
  ;
  frame[5] = _sh_ljs_load_from_env(locals.t0, 50);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t2;
  frame[2] = locals.t8;
  np9 = _sh_ljs_call(shr, frame, 2);
  goto L110;
L110:
  ;
  np9 = _sh_ljs_double(_sh_ljs_get_double(np8) - _sh_ljs_get_double(np4));
  np8 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np9)));
  goto L46;
L111:
  ;
  locals.t7 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t8 = _sh_ljs_create_this(shr, &locals.t7, &locals.t7, get_read_prop_cache(shUnit) + 979);
  frame[6] = locals.t7;
  frame[5] = locals.t7;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t7 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t7);

L112:
  ;
  locals.t7 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t8 = _sh_ljs_create_this(shr, &locals.t7, &locals.t7, get_read_prop_cache(shUnit) + 980);
  frame[6] = locals.t7;
  frame[5] = locals.t7;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t7 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t7);

L113:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 981);
  np8 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t6, &np6));
  if(_sh_ljs_get_bool(np8)) goto L125;
  goto L114;

L114:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 982);
  np8 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t6, &locals.t8));
  if(_sh_ljs_get_bool(np8)) goto L125;
  goto L115;

L115:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 983);
  locals.t7 = _sh_ljs_get_by_val_rjs(shr,&locals.t7, &locals.t6);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[66] /*state*/, get_read_prop_cache(shUnit) + 984);
  np8 = _sh_ljs_bool(!_sh_ljs_strict_equal_inline(locals.t8, np6));
  if(_sh_ljs_get_bool(np8)) goto L116;
  goto L122;

L116:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[64] /*kind*/, get_read_prop_cache(shUnit) + 985);
  goto L117;
L117:
  ;
  np9 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np4, locals.t8));
  np8 = _sh_ljs_bool(true);
  if(_sh_ljs_get_bool(np9)) goto L121;
  goto L118;

L118:
  ;
  np9 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np1, locals.t8));
  np8 = _sh_ljs_bool(true);
  if(_sh_ljs_get_bool(np9)) goto L121;
  goto L119;

L119:
  ;
  np9 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np7, locals.t8));
  np8 = _sh_ljs_bool(true);
  if(_sh_ljs_get_bool(np9)) goto L121;
  goto L120;

L120:
  ;
  np8 = _sh_ljs_bool(false);
  goto L121;
L121:
  ;
  // PhiInst
  if(_sh_ljs_get_bool(np8)) goto L123;
  goto L122;

L122:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[84] /*parking*/, get_read_prop_cache(shUnit) + 986);
  np8 = _sh_ljs_bool(locals.t8.raw == np0.raw);
  if(_sh_ljs_get_bool(np8)) goto L124;
  goto L123;

L123:
  ;
  frame[5] = _sh_ljs_load_from_env(locals.t0, 33);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t5;
  frame[2] = locals.t6;
  np8 = _sh_ljs_call(shr, frame, 2);
  goto L124;
L124:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[19] /*owner*/, get_read_prop_cache(shUnit) + 987);
  goto L44;
L125:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t5 = _sh_ljs_create_this(shr, &locals.t4, &locals.t4, get_read_prop_cache(shUnit) + 988);
  frame[6] = locals.t4;
  frame[5] = locals.t4;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t4);

L126:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t5 = _sh_ljs_create_this(shr, &locals.t4, &locals.t4, get_read_prop_cache(shUnit) + 989);
  frame[6] = locals.t4;
  frame[5] = locals.t4;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t4);

L127:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t5 = _sh_ljs_create_this(shr, &locals.t4, &locals.t4, get_read_prop_cache(shUnit) + 990);
  frame[6] = locals.t4;
  frame[5] = locals.t4;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t4);

L128:
  ;
  _sh_leave(shr, &locals.head, frame);
  return np0;

L129:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t5 = _sh_ljs_create_this(shr, &locals.t4, &locals.t4, get_read_prop_cache(shUnit) + 991);
  frame[6] = locals.t4;
  frame[5] = locals.t4;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t4);

L130:
  ;
  frame[5] = _sh_ljs_load_from_env(locals.t0, 49);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t2;
  frame[2] = locals.t1;
  frame[1] = _sh_ljs_double(-1);
  np7 = _sh_ljs_call(shr, frame, 3);
  goto L10;
L131:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 992);
  frame[6] = locals.t1;
  frame[5] = locals.t1;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L132:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 993);
  frame[6] = locals.t1;
  frame[5] = locals.t1;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L133:
  ;
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;

L134:
  ;
  locals.t0 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t1 = _sh_ljs_create_this(shr, &locals.t0, &locals.t0, get_read_prop_cache(shUnit) + 994);
  frame[6] = locals.t0;
  frame[5] = locals.t0;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t0 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t0);
}
// examples/reactive_exp/reactive_core_nobigint.js:2926:1
static SHLegacyValue _53__M0MP38opraying8reactive16ReactiveTopology8Topology14look__upstream(SHRuntime *shr) {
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
    SHLegacyValue t11;
    SHLegacyValue t12;
    SHLegacyValue t13;
    SHLegacyValue t14;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 12);
  locals.head.count =15;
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
  locals.t11 = _sh_ljs_undefined();
  locals.t12 = _sh_ljs_undefined();
  locals.t13 = _sh_ljs_undefined();
  locals.t14 = _sh_ljs_undefined();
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

L0:
  ;
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t6 = _sh_ljs_param(frame, 1);
  locals.t5 = _sh_ljs_param(frame, 2);
  locals.t4 = _sh_ljs_param(frame, 3);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 995);
  np8 = _sh_ljs_double(0);
  np0 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t5, &np8));
  if(_sh_ljs_get_bool(np0)) goto L76;
  goto L1;

L1:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 996);
  np0 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t5, &locals.t2));
  if(_sh_ljs_get_bool(np0)) goto L76;
  goto L2;

L2:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 997);
  locals.t1 = _sh_ljs_get_by_val_rjs(shr,&locals.t1, &locals.t5);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[66] /*state*/, &np8, get_write_prop_cache(shUnit) + 442);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[35] /*stats_cleanings*/, get_read_prop_cache(shUnit) + 998);
  np0 = _sh_ljs_double(((struct HermesValueBase){.raw = 4845873199050653695u}).f64);
  np0 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t2, np0));
  locals.t1 = locals.t2;
  if(_sh_ljs_get_bool(np0)) goto L4;
  goto L3;

L3:
  ;
  np0 = _sh_ljs_double(1);
  locals.t1 = _sh_ljs_add_rjs_inline(shr, &locals.t2, &np0);
  goto L4;
L4:
  ;
  // PhiInst
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t6, get_symbols(shUnit)[35] /*stats_cleanings*/, &locals.t1, get_write_prop_cache(shUnit) + 443);
  np0 = _sh_ljs_undefined();
  np6 = _sh_ljs_double(1);
  np5 = _sh_ljs_double(2);
  np3 = _sh_ljs_double(4);
  np2 = _sh_ljs_double(3);
  np9 = _sh_ljs_double(0);
  goto L5;
L5:
  ;
  // PhiInst
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 999);
  np1 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t5, &np8));
  if(_sh_ljs_get_bool(np1)) goto L75;
  goto L6;

L6:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1000);
  np1 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t5, &locals.t2));
  if(_sh_ljs_get_bool(np1)) goto L75;
  goto L7;

L7:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1001);
  locals.t1 = _sh_ljs_get_by_val_rjs(shr,&locals.t1, &locals.t5);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[86] /*disposed*/, get_read_prop_cache(shUnit) + 1002);
  if(_sh_ljs_to_boolean(locals.t2)) goto L74;
  goto L8;

L8:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[66] /*state*/, get_read_prop_cache(shUnit) + 1003);
  np1 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t2, np6));
  if(_sh_ljs_get_bool(np1)) goto L74;
  goto L9;

L9:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[73] /*src_id*/, get_read_prop_cache(shUnit) + 1004);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1005);
  np1 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &np9, &locals.t2));
  if(_sh_ljs_get_bool(np1)) goto L74;
  goto L10;

L10:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[73] /*src_id*/, get_read_prop_cache(shUnit) + 1006);
  np1 = _sh_ljs_bool(_sh_ljs_get_double(np9) < _sh_ljs_get_double(np8));
  if(_sh_ljs_get_bool(np1)) goto L73;
  goto L11;

L11:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1007);
  np1 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &np9, &locals.t2));
  if(_sh_ljs_get_bool(np1)) goto L73;
  goto L12;

L12:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1008);
  locals.t3 = _sh_ljs_get_by_val_rjs(shr,&locals.t1, &np9);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1009);
  np1 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t3, &np8));
  if(_sh_ljs_get_bool(np1)) goto L72;
  goto L13;

L13:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1010);
  np1 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t3, &locals.t2));
  if(_sh_ljs_get_bool(np1)) goto L72;
  goto L14;

L14:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1011);
  locals.t2 = _sh_ljs_get_by_val_rjs(shr,&locals.t1, &locals.t3);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[64] /*kind*/, get_read_prop_cache(shUnit) + 1012);
  goto L15;
L15:
  ;
  np1 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np8, locals.t1));
  np10 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np1)) goto L21;
  goto L16;

L16:
  ;
  np1 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np6, locals.t1));
  if(_sh_ljs_get_bool(np1)) goto L20;
  goto L17;

L17:
  ;
  np1 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np5, locals.t1));
  np10 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np1)) goto L21;
  goto L18;

L18:
  ;
  np1 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np2, locals.t1));
  np10 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np1)) goto L21;
  goto L19;

L19:
  ;
  np1 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np3, locals.t1));
  np10 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np1)) goto L21;
  goto L21;

L20:
  ;
  np10 = _sh_ljs_bool(true);
  goto L21;
L21:
  ;
  // PhiInst
  np1 = _sh_ljs_double(_sh_ljs_get_double(np9) + _sh_ljs_get_double(np6));
  np1 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np1)));
  np10 = _sh_ljs_bool(!_sh_ljs_to_boolean(np10));
  np9 = np1;
  if(_sh_ljs_get_bool(np10)) goto L5;
  goto L22;

L22:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[66] /*state*/, get_read_prop_cache(shUnit) + 1013);
  np10 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t1, np6));
  if(_sh_ljs_get_bool(np10)) goto L24;
  goto L23;

L23:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[66] /*state*/, get_read_prop_cache(shUnit) + 1014);
  np10 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t1, np5));
  if(_sh_ljs_get_bool(np10)) goto L24;
  goto L38;

L24:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[26] /*parked_count*/, get_read_prop_cache(shUnit) + 1015);
  np10 = _sh_ljs_bool(_sh_ljs_greater_rjs_inline(shr, &locals.t1, &np8));
  locals.t1 = locals.t3;
  if(_sh_ljs_get_bool(np10)) goto L25;
  goto L38;

L25:
  ;
  // PhiInst
  np10 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t1, &np8));
  locals.t8 = _sh_ljs_undefined();
  if(_sh_ljs_get_bool(np10)) goto L26;
  goto L30;

L26:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1016);
  np10 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t1, &np8));
  if(_sh_ljs_get_bool(np10)) goto L71;
  goto L27;

L27:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1017);
  np10 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t1, &locals.t9));
  if(_sh_ljs_get_bool(np10)) goto L71;
  goto L28;

L28:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1018);
  locals.t7 = _sh_ljs_get_by_val_rjs(shr,&locals.t7, &locals.t1);
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[84] /*parking*/, get_read_prop_cache(shUnit) + 1019);
  np10 = _sh_ljs_bool(locals.t10.raw == np0.raw);
  if(_sh_ljs_get_bool(np10)) goto L70;
  goto L29;

L29:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t10,get_symbols(shUnit)[104] /*parked*/, get_read_prop_cache(shUnit) + 1020);
  locals.t8 = locals.t10;
  if(_sh_ljs_to_boolean(locals.t9)) goto L30;
  goto L70;

L30:
  ;
  // PhiInst
  np10 = _sh_ljs_bool(locals.t8.raw == np0.raw);
  if(_sh_ljs_get_bool(np10)) goto L38;
  goto L31;

L31:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[65] /*generation*/, get_read_prop_cache(shUnit) + 1021);
  locals.t10 = _sh_ljs_new_object_with_buffer(shr, shUnit, 2, 1);
  _sh_prstore(shr, &locals.t10, 0, &locals.t3);
  _sh_prstore(shr, &locals.t10, 1, &locals.t9);
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[130] /*deferred*/, get_read_prop_cache(shUnit) + 1022);
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1023);
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1024);
  np11 = _sh_ljs_double(0);
  goto L32;
L32:
  ;
  // PhiInst
  np12 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np11, &locals.t11));
  np10 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np12)) goto L33;
  goto L36;

L33:
  ;
  locals.t12 = _sh_ljs_get_by_val_rjs(shr,&locals.t9, &np11);
  locals.t14 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t12,get_symbols(shUnit)[8] /*_0*/, get_read_prop_cache(shUnit) + 1025);
  locals.t13 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t10,get_symbols(shUnit)[8] /*_0*/, get_read_prop_cache(shUnit) + 1026);
  np12 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t14, locals.t13));
  if(_sh_ljs_get_bool(np12)) goto L34;
  goto L35;

L34:
  ;
  locals.t13 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t12,get_symbols(shUnit)[9] /*_1*/, get_read_prop_cache(shUnit) + 1027);
  locals.t12 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t10,get_symbols(shUnit)[9] /*_1*/, get_read_prop_cache(shUnit) + 1028);
  np12 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t13, locals.t12));
  np10 = _sh_ljs_bool(true);
  if(_sh_ljs_get_bool(np12)) goto L36;
  goto L35;

L35:
  ;
  np12 = _sh_ljs_double(_sh_ljs_get_double(np11) + _sh_ljs_get_double(np6));
  np11 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np12)));
  goto L32;
L36:
  ;
  // PhiInst
  np9 = np1;
  if(_sh_ljs_get_bool(np10)) goto L5;
  goto L37;

L37:
  ;
  frame[5] = _sh_ljs_load_from_env(locals.t0, 32);
  frame[3] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[130] /*deferred*/, get_read_prop_cache(shUnit) + 1029);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[2] = locals.t10;
  np10 = _sh_ljs_call(shr, frame, 2);
  np9 = np1;
  goto L5;
L38:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[66] /*state*/, get_read_prop_cache(shUnit) + 1030);
  np10 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t8, np6));
  if(_sh_ljs_get_bool(np10)) goto L67;
  goto L39;

L39:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[66] /*state*/, get_read_prop_cache(shUnit) + 1031);
  np10 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t8, np5));
  np9 = np1;
  if(_sh_ljs_get_bool(np10)) goto L40;
  goto L5;

L40:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1032);
  np10 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t3, &np8));
  if(_sh_ljs_get_bool(np10)) goto L66;
  goto L41;

L41:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1033);
  np10 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t3, &locals.t9));
  if(_sh_ljs_get_bool(np10)) goto L66;
  goto L42;

L42:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1034);
  locals.t8 = _sh_ljs_get_by_val_rjs(shr,&locals.t8, &locals.t3);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[66] /*state*/, get_read_prop_cache(shUnit) + 1035);
  np11 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t8, np5));
  np10 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np11)) goto L43;
  goto L46;

L43:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1036);
  np11 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t3, &np8));
  if(_sh_ljs_get_bool(np11)) goto L65;
  goto L44;

L44:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1037);
  np11 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t3, &locals.t9));
  if(_sh_ljs_get_bool(np11)) goto L65;
  goto L45;

L45:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1038);
  locals.t8 = _sh_ljs_get_by_val_rjs(shr,&locals.t8, &locals.t3);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[86] /*disposed*/, get_read_prop_cache(shUnit) + 1039);
  np10 = _sh_ljs_bool(!_sh_ljs_to_boolean(locals.t8));
  goto L46;
L46:
  ;
  // PhiInst
  if(_sh_ljs_get_bool(np10)) goto L64;
  goto L47;

L47:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1040);
  np10 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t3, &np8));
  if(_sh_ljs_get_bool(np10)) goto L63;
  goto L48;

L48:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1041);
  np10 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t3, &locals.t9));
  if(_sh_ljs_get_bool(np10)) goto L63;
  goto L49;

L49:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1042);
  locals.t8 = _sh_ljs_get_by_val_rjs(shr,&locals.t8, &locals.t3);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[66] /*state*/, get_read_prop_cache(shUnit) + 1043);
  np11 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t8, np6));
  np10 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np11)) goto L50;
  goto L60;

L50:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1044);
  np11 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t3, &np8));
  if(_sh_ljs_get_bool(np11)) goto L62;
  goto L51;

L51:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1045);
  np11 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t3, &locals.t9));
  if(_sh_ljs_get_bool(np11)) goto L62;
  goto L52;

L52:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1046);
  locals.t8 = _sh_ljs_get_by_val_rjs(shr,&locals.t8, &locals.t3);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[86] /*disposed*/, get_read_prop_cache(shUnit) + 1047);
  np11 = _sh_ljs_bool(false);
  if(_sh_ljs_to_boolean(locals.t8)) goto L59;
  goto L53;

L53:
  ;
  np13 = _sh_ljs_bool(!_sh_ljs_strict_equal_inline(locals.t3, locals.t4));
  np12 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np13)) goto L54;
  goto L57;

L54:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1048);
  np13 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t3, &np8));
  if(_sh_ljs_get_bool(np13)) goto L58;
  goto L55;

L55:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1049);
  np13 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t3, &locals.t9));
  if(_sh_ljs_get_bool(np13)) goto L58;
  goto L56;

L56:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1050);
  locals.t8 = _sh_ljs_get_by_val_rjs(shr,&locals.t8, &locals.t3);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[68] /*running*/, get_read_prop_cache(shUnit) + 1051);
  np12 = _sh_ljs_bool(!_sh_ljs_to_boolean(locals.t8));
  goto L57;
L57:
  ;
  // PhiInst
  np11 = np12;
  goto L59;
L58:
  ;
  locals.t8 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t9 = _sh_ljs_create_this(shr, &locals.t8, &locals.t8, get_read_prop_cache(shUnit) + 1052);
  frame[6] = locals.t8;
  frame[5] = locals.t8;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t8 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t8);

L59:
  ;
  // PhiInst
  np10 = np11;
  goto L60;
L60:
  ;
  // PhiInst
  np9 = np1;
  if(_sh_ljs_get_bool(np10)) goto L61;
  goto L5;

L61:
  ;
  frame[5] = _sh_ljs_load_from_env(locals.t0, 48);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t6;
  frame[2] = locals.t3;
  np10 = _sh_ljs_call(shr, frame, 2);
  np9 = np1;
  goto L5;
L62:
  ;
  locals.t8 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t9 = _sh_ljs_create_this(shr, &locals.t8, &locals.t8, get_read_prop_cache(shUnit) + 1053);
  frame[6] = locals.t8;
  frame[5] = locals.t8;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t8 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t8);

L63:
  ;
  locals.t8 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t9 = _sh_ljs_create_this(shr, &locals.t8, &locals.t8, get_read_prop_cache(shUnit) + 1054);
  frame[6] = locals.t8;
  frame[5] = locals.t8;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t8 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t8);

L64:
  ;
  frame[5] = _sh_ljs_load_from_env(locals.t0, 49);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t6;
  frame[2] = locals.t3;
  frame[1] = locals.t4;
  np10 = _sh_ljs_call(shr, frame, 3);
  goto L40;
L65:
  ;
  locals.t8 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t9 = _sh_ljs_create_this(shr, &locals.t8, &locals.t8, get_read_prop_cache(shUnit) + 1055);
  frame[6] = locals.t8;
  frame[5] = locals.t8;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t8 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t8);

L66:
  ;
  locals.t8 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t9 = _sh_ljs_create_this(shr, &locals.t8, &locals.t8, get_read_prop_cache(shUnit) + 1056);
  frame[6] = locals.t8;
  frame[5] = locals.t8;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t8 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t8);

L67:
  ;
  np10 = _sh_ljs_bool(!_sh_ljs_strict_equal_inline(locals.t3, locals.t4));
  np9 = np1;
  if(_sh_ljs_get_bool(np10)) goto L68;
  goto L5;

L68:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[68] /*running*/, get_read_prop_cache(shUnit) + 1057);
  np9 = np1;
  if(_sh_ljs_to_boolean(locals.t8)) goto L5;
  goto L69;

L69:
  ;
  frame[5] = _sh_ljs_load_from_env(locals.t0, 48);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t6;
  frame[2] = locals.t3;
  np10 = _sh_ljs_call(shr, frame, 2);
  np9 = np1;
  goto L5;
L70:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[19] /*owner*/, get_read_prop_cache(shUnit) + 1058);
  goto L25;
L71:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1059);
  frame[6] = locals.t1;
  frame[5] = locals.t1;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L72:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1060);
  frame[6] = locals.t1;
  frame[5] = locals.t1;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L73:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1061);
  frame[6] = locals.t1;
  frame[5] = locals.t1;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L74:
  ;
  _sh_leave(shr, &locals.head, frame);
  return np0;

L75:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1062);
  frame[6] = locals.t1;
  frame[5] = locals.t1;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L76:
  ;
  locals.t0 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t1 = _sh_ljs_create_this(shr, &locals.t0, &locals.t0, get_read_prop_cache(shUnit) + 1063);
  frame[6] = locals.t0;
  frame[5] = locals.t0;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t0 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t0);
}
// examples/reactive_exp/reactive_core_nobigint.js:3035:1
static SHLegacyValue _54__M0MP38opraying8reactive16ReactiveTopology8Topology19update__computation(SHRuntime *shr) {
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
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 12);
  locals.head.count =10;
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

L0:
  ;
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t1 = _sh_ljs_param(frame, 1);
  locals.t2 = _sh_ljs_param(frame, 2);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1064);
  np2 = _sh_ljs_double(0);
  np0 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np2));
  if(_sh_ljs_get_bool(np0)) goto L156;
  goto L1;

L1:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1065);
  np0 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t4));
  if(_sh_ljs_get_bool(np0)) goto L156;
  goto L2;

L2:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1066);
  locals.t3 = _sh_ljs_get_by_val_rjs(shr,&locals.t3, &locals.t2);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[86] /*disposed*/, get_read_prop_cache(shUnit) + 1067);
  if(_sh_ljs_to_boolean(locals.t4)) goto L155;
  goto L3;

L3:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[64] /*kind*/, get_read_prop_cache(shUnit) + 1068);
  goto L4;
L4:
  ;
  np1 = _sh_ljs_bool(false);
  np3 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np2, locals.t3));
  np0 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np3)) goto L10;
  goto L5;

L5:
  ;
  np3 = _sh_ljs_double(1);
  np3 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np3, locals.t3));
  np0 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np3)) goto L10;
  goto L6;

L6:
  ;
  np3 = _sh_ljs_double(2);
  np3 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np3, locals.t3));
  np0 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np3)) goto L10;
  goto L7;

L7:
  ;
  np3 = _sh_ljs_double(3);
  np3 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np3, locals.t3));
  np0 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np3)) goto L10;
  goto L8;

L8:
  ;
  np3 = _sh_ljs_double(4);
  np3 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np3, locals.t3));
  np0 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np3)) goto L10;
  goto L9;

L9:
  ;
  np0 = _sh_ljs_bool(true);
  goto L10;
L10:
  ;
  // PhiInst
  if(_sh_ljs_get_bool(np0)) goto L155;
  goto L11;

L11:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1069);
  np0 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np2));
  if(_sh_ljs_get_bool(np0)) goto L154;
  goto L12;

L12:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1070);
  np0 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t4));
  if(_sh_ljs_get_bool(np0)) goto L154;
  goto L13;

L13:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1071);
  locals.t3 = _sh_ljs_get_by_val_rjs(shr,&locals.t3, &locals.t2);
  np6 = _sh_ljs_bool(true);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[68] /*running*/, &np6, get_write_prop_cache(shUnit) + 444);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[69] /*track_cursor*/, &np2, get_write_prop_cache(shUnit) + 445);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[76] /*src_seen*/, get_read_prop_cache(shUnit) + 1072);
  np0 = _sh_ljs_undefined();
  np3 = _sh_ljs_bool(locals.t3.raw == np0.raw);
  if(_sh_ljs_get_bool(np3)) goto L19;
  goto L14;

L14:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[51] /*entries*/, get_read_prop_cache(shUnit) + 1073);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[105] /*length*/, get_read_prop_cache(shUnit) + 1074);
  np3 = _sh_ljs_bool(_sh_ljs_greater_rjs_inline(shr, &locals.t4, &np2));
  if(_sh_ljs_get_bool(np3)) goto L15;
  goto L18;

L15:
  ;
  np3 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np2, &locals.t4));
  if(_sh_ljs_get_bool(np3)) goto L17;
  goto L16;

L16:
  ;
  locals.t6 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t6, &locals.t6, get_read_prop_cache(shUnit) + 1075);
  frame[6] = locals.t6;
  frame[5] = locals.t6;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t6 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t6);

L17:
  ;
  np3 = _sh_ljs_sub_rjs_inline(shr, &locals.t4, &np2);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[129] /*fill*/, get_read_prop_cache(shUnit) + 1076);
  np3 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np3)));
  frame[1] = _sh_ljs_double(_sh_ljs_get_double(np2) + _sh_ljs_get_double(np3));
  frame[6] = _sh_ljs_undefined();
  frame[4] = locals.t5;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_double(0);
  locals.t4 = _sh_ljs_call(shr, frame, 3);
  goto L18;
L18:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[52] /*size*/, &np2, get_write_prop_cache(shUnit) + 446);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[56] /*head*/, &np0, get_write_prop_cache(shUnit) + 447);
  np3 = _sh_ljs_double(-1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[57] /*tail*/, &np3, get_write_prop_cache(shUnit) + 448);
  goto L19;
L19:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1077);
  np3 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np2));
  if(_sh_ljs_get_bool(np3)) goto L153;
  goto L20;

L20:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1078);
  np3 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t4));
  if(_sh_ljs_get_bool(np3)) goto L153;
  goto L21;

L21:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1079);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t3, &locals.t2);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[83] /*context*/, get_read_prop_cache(shUnit) + 1080);
  goto L22;
L22:
  ;
  // PhiInst
  np3 = _sh_ljs_bool(locals.t5.raw == np0.raw);
  locals.t3 = locals.t5;
  if(_sh_ljs_get_bool(np3)) goto L25;
  goto L23;

L23:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[89] /*origin*/, get_read_prop_cache(shUnit) + 1081);
  np3 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t6, locals.t2));
  if(_sh_ljs_get_bool(np3)) goto L24;
  goto L25;

L24:
  ;
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[90] /*release*/, get_read_prop_cache(shUnit) + 1082);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  locals.t6 = _sh_ljs_call(shr, frame, 0);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[87] /*parent*/, get_read_prop_cache(shUnit) + 1083);
  goto L22;
L25:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[83] /*context*/, &locals.t3, get_write_prop_cache(shUnit) + 449);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1084);
  np3 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np2));
  if(_sh_ljs_get_bool(np3)) goto L152;
  goto L26;

L26:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1085);
  np3 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t4));
  if(_sh_ljs_get_bool(np3)) goto L152;
  goto L27;

L27:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1086);
  locals.t3 = _sh_ljs_get_by_val_rjs(shr,&locals.t3, &locals.t2);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[81] /*owned*/, get_read_prop_cache(shUnit) + 1087);
  np5 = _sh_ljs_bool(locals.t3.raw == np0.raw);
  np4 = _sh_ljs_double(-1);
  np3 = _sh_ljs_double(1);
  if(_sh_ljs_get_bool(np5)) goto L36;
  goto L28;

L28:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1088);
  np5 = _sh_ljs_bool(_sh_ljs_greater_rjs_inline(shr, &locals.t4, &np2));
  if(_sh_ljs_get_bool(np5)) goto L29;
  goto L36;

L29:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1089);
  np5 = _sh_ljs_bool(!_sh_ljs_strict_equal_inline(locals.t4, np2));
  if(_sh_ljs_get_bool(np5)) goto L31;
  goto L30;

L30:
  ;
  locals.t5 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t6 = _sh_ljs_create_this(shr, &locals.t5, &locals.t5, get_read_prop_cache(shUnit) + 1090);
  frame[6] = locals.t5;
  frame[5] = locals.t5;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t5);

L31:
  ;
  np5 = _sh_ljs_sub_rjs_inline(shr, &locals.t4, &np3);
  np5 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np5)));
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1091);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &np5);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[15] /*len*/, &np5, get_write_prop_cache(shUnit) + 450);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[8] /*_0*/, get_read_prop_cache(shUnit) + 1092);
  frame[1] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[9] /*_1*/, get_read_prop_cache(shUnit) + 1093);
  frame[5] = _sh_ljs_load_from_env(locals.t0, 42);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t1;
  frame[2] = locals.t5;
  np5 = _sh_ljs_call(shr, frame, 3);
  if(_sh_ljs_get_bool(np5)) goto L32;
  goto L28;

L32:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1094);
  np5 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t5, &np2));
  if(_sh_ljs_get_bool(np5)) goto L35;
  goto L33;

L33:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1095);
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t5, &locals.t6));
  if(_sh_ljs_get_bool(np5)) goto L35;
  goto L34;

L34:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1096);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &locals.t5);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[80] /*owner_slot*/, &np4, get_write_prop_cache(shUnit) + 451);
  frame[5] = _sh_ljs_load_from_env(locals.t0, 45);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t1;
  frame[2] = locals.t5;
  np5 = _sh_ljs_call(shr, frame, 2);
  goto L28;
L35:
  ;
  locals.t3 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t4 = _sh_ljs_create_this(shr, &locals.t3, &locals.t3, get_read_prop_cache(shUnit) + 1097);
  frame[6] = locals.t3;
  frame[5] = locals.t3;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t3);

L36:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1098);
  np5 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np2));
  if(_sh_ljs_get_bool(np5)) goto L151;
  goto L37;

L37:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1099);
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t4));
  if(_sh_ljs_get_bool(np5)) goto L151;
  goto L38;

L38:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1100);
  locals.t3 = _sh_ljs_get_by_val_rjs(shr,&locals.t3, &locals.t2);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[82] /*cleanups*/, get_read_prop_cache(shUnit) + 1101);
  np5 = _sh_ljs_bool(locals.t3.raw == np0.raw);
  if(_sh_ljs_get_bool(np5)) goto L47;
  goto L39;

L39:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1102);
  np5 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np2));
  if(_sh_ljs_get_bool(np5)) goto L46;
  goto L40;

L40:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1103);
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t5));
  if(_sh_ljs_get_bool(np5)) goto L46;
  goto L41;

L41:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1104);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &locals.t2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[82] /*cleanups*/, &np0, get_write_prop_cache(shUnit) + 452);
  goto L42;
L42:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1105);
  np5 = _sh_ljs_bool(_sh_ljs_greater_rjs_inline(shr, &locals.t4, &np2));
  if(_sh_ljs_get_bool(np5)) goto L43;
  goto L47;

L43:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1106);
  np5 = _sh_ljs_bool(!_sh_ljs_strict_equal_inline(locals.t4, np2));
  if(_sh_ljs_get_bool(np5)) goto L45;
  goto L44;

L44:
  ;
  locals.t5 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t6 = _sh_ljs_create_this(shr, &locals.t5, &locals.t5, get_read_prop_cache(shUnit) + 1107);
  frame[6] = locals.t5;
  frame[5] = locals.t5;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t5);

L45:
  ;
  np5 = _sh_ljs_sub_rjs_inline(shr, &locals.t4, &np3);
  np5 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np5)));
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1108);
  frame[5] = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &np5);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[15] /*len*/, &np5, get_write_prop_cache(shUnit) + 453);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_call(shr, frame, 0);
  goto L42;
L46:
  ;
  locals.t3 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t4 = _sh_ljs_create_this(shr, &locals.t3, &locals.t3, get_read_prop_cache(shUnit) + 1109);
  frame[6] = locals.t3;
  frame[5] = locals.t3;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t3);

L47:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1110);
  np5 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np2));
  if(_sh_ljs_get_bool(np5)) goto L150;
  goto L48;

L48:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1111);
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t4));
  if(_sh_ljs_get_bool(np5)) goto L150;
  goto L49;

L49:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1112);
  locals.t3 = _sh_ljs_get_by_val_rjs(shr,&locals.t3, &locals.t2);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[86] /*disposed*/, get_read_prop_cache(shUnit) + 1113);
  if(_sh_ljs_to_boolean(locals.t3)) goto L54;
  goto L50;

L50:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1114);
  np5 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np2));
  if(_sh_ljs_get_bool(np5)) goto L53;
  goto L51;

L51:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1115);
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t4));
  if(_sh_ljs_get_bool(np5)) goto L53;
  goto L52;

L52:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1116);
  locals.t3 = _sh_ljs_get_by_val_rjs(shr,&locals.t3, &locals.t2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t3, get_symbols(shUnit)[66] /*state*/, &np2, get_write_prop_cache(shUnit) + 454);
  goto L54;
L53:
  ;
  locals.t3 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t4 = _sh_ljs_create_this(shr, &locals.t3, &locals.t3, get_read_prop_cache(shUnit) + 1117);
  frame[6] = locals.t3;
  frame[5] = locals.t3;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t3);

L54:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1118);
  np5 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np2));
  if(_sh_ljs_get_bool(np5)) goto L149;
  goto L55;

L55:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1119);
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t4));
  if(_sh_ljs_get_bool(np5)) goto L149;
  goto L56;

L56:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1120);
  locals.t3 = _sh_ljs_get_by_val_rjs(shr,&locals.t3, &locals.t2);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[86] /*disposed*/, get_read_prop_cache(shUnit) + 1121);
  np5 = _sh_ljs_bool(true);
  if(_sh_ljs_to_boolean(locals.t3)) goto L68;
  goto L57;

L57:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1122);
  np7 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np2));
  if(_sh_ljs_get_bool(np7)) goto L67;
  goto L58;

L58:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1123);
  np7 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t4));
  if(_sh_ljs_get_bool(np7)) goto L67;
  goto L59;

L59:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1124);
  locals.t3 = _sh_ljs_get_by_val_rjs(shr,&locals.t3, &locals.t2);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[64] /*kind*/, get_read_prop_cache(shUnit) + 1125);
  goto L60;
L60:
  ;
  np8 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np2, locals.t3));
  np7 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np8)) goto L66;
  goto L61;

L61:
  ;
  np8 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np3, locals.t3));
  np7 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np8)) goto L66;
  goto L62;

L62:
  ;
  np8 = _sh_ljs_double(2);
  np8 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np8, locals.t3));
  np7 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np8)) goto L66;
  goto L63;

L63:
  ;
  np8 = _sh_ljs_double(3);
  np8 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np8, locals.t3));
  np7 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np8)) goto L66;
  goto L64;

L64:
  ;
  np8 = _sh_ljs_double(4);
  np8 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np8, locals.t3));
  np7 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np8)) goto L66;
  goto L65;

L65:
  ;
  np7 = _sh_ljs_bool(true);
  goto L66;
L66:
  ;
  // PhiInst
  np5 = np7;
  goto L68;
L67:
  ;
  locals.t3 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t4 = _sh_ljs_create_this(shr, &locals.t3, &locals.t3, get_read_prop_cache(shUnit) + 1126);
  frame[6] = locals.t3;
  frame[5] = locals.t3;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t3);

L68:
  ;
  // PhiInst
  if(_sh_ljs_get_bool(np5)) goto L148;
  goto L69;

L69:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[22] /*exec*/, get_read_prop_cache(shUnit) + 1127);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1128);
  np5 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np2));
  if(_sh_ljs_get_bool(np5)) goto L147;
  goto L70;

L70:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1129);
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t5));
  if(_sh_ljs_get_bool(np5)) goto L147;
  goto L71;

L71:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1130);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &locals.t2);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[70] /*run*/, get_read_prop_cache(shUnit) + 1131);
  np5 = _sh_ljs_bool(locals.t5.raw == np0.raw);
  if(_sh_ljs_get_bool(np5)) goto L142;
  goto L72;

L72:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[32] /*stats_evaluations*/, get_read_prop_cache(shUnit) + 1132);
  np5 = _sh_ljs_double(((struct HermesValueBase){.raw = 4845873199050653695u}).f64);
  np5 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t6, np5));
  locals.t4 = locals.t6;
  if(_sh_ljs_get_bool(np5)) goto L74;
  goto L73;

L73:
  ;
  locals.t4 = _sh_ljs_add_rjs_inline(shr, &locals.t6, &np3);
  goto L74;
L74:
  ;
  // PhiInst
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[32] /*stats_evaluations*/, &locals.t4, get_write_prop_cache(shUnit) + 455);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[18] /*listener*/, get_read_prop_cache(shUnit) + 1133);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[18] /*listener*/, &locals.t2, get_write_prop_cache(shUnit) + 456);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[19] /*owner*/, get_read_prop_cache(shUnit) + 1134);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[19] /*owner*/, &locals.t2, get_write_prop_cache(shUnit) + 457);
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t8, &np2));
  locals.t6 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np5)) goto L75;
  goto L78;

L75:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1135);
  np5 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t8, &np2));
  if(_sh_ljs_get_bool(np5)) goto L141;
  goto L76;

L76:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1136);
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t8, &locals.t9));
  if(_sh_ljs_get_bool(np5)) goto L141;
  goto L77;

L77:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1137);
  locals.t7 = _sh_ljs_get_by_val_rjs(shr,&locals.t7, &locals.t8);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[65] /*generation*/, get_read_prop_cache(shUnit) + 1138);
  goto L78;
L78:
  ;
  // PhiInst
  locals.t7 = _sh_ljs_load_from_env(locals.t0, 16);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 1139);
  locals.t7 = _sh_ljs_new_object_with_parent(shr, &locals.t7);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[91] /*id*/, &locals.t8, get_write_prop_cache(shUnit) + 458);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[65] /*generation*/, &locals.t6, get_write_prop_cache(shUnit) + 459);
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t5;
  frame[4] = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_call(shr, frame, 0);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[18] /*listener*/, &locals.t4, get_write_prop_cache(shUnit) + 460);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[91] /*id*/, get_read_prop_cache(shUnit) + 1140);
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t4, &np2));
  if(_sh_ljs_get_bool(np5)) goto L80;
  goto L79;

L79:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[91] /*id*/, get_read_prop_cache(shUnit) + 1141);
  goto L86;
L80:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1142);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[91] /*id*/, get_read_prop_cache(shUnit) + 1143);
  np5 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t8, &np2));
  if(_sh_ljs_get_bool(np5)) goto L140;
  goto L81;

L81:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1144);
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t8, &locals.t9));
  if(_sh_ljs_get_bool(np5)) goto L140;
  goto L82;

L82:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1145);
  locals.t8 = _sh_ljs_get_by_val_rjs(shr,&locals.t6, &locals.t8);
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[65] /*generation*/, get_read_prop_cache(shUnit) + 1146);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[65] /*generation*/, get_read_prop_cache(shUnit) + 1147);
  np7 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t9, locals.t6));
  locals.t6 = _sh_ljs_double(-3);
  if(_sh_ljs_get_bool(np7)) goto L83;
  goto L85;

L83:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[86] /*disposed*/, get_read_prop_cache(shUnit) + 1148);
  locals.t6 = _sh_ljs_double(-3);
  if(_sh_ljs_to_boolean(locals.t8)) goto L85;
  goto L84;

L84:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[91] /*id*/, get_read_prop_cache(shUnit) + 1149);
  goto L85;
L85:
  ;
  // PhiInst
  locals.t4 = locals.t6;
  goto L86;
L86:
  ;
  // PhiInst
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[19] /*owner*/, &locals.t4, get_write_prop_cache(shUnit) + 461);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1150);
  np5 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np2));
  if(_sh_ljs_get_bool(np5)) goto L139;
  goto L87;

L87:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1151);
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t6));
  if(_sh_ljs_get_bool(np5)) goto L139;
  goto L88;

L88:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1152);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &locals.t2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[68] /*running*/, &np1, get_write_prop_cache(shUnit) + 462);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[76] /*src_seen*/, get_read_prop_cache(shUnit) + 1153);
  np5 = _sh_ljs_bool(locals.t4.raw == np0.raw);
  if(_sh_ljs_get_bool(np5)) goto L94;
  goto L89;

L89:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[51] /*entries*/, get_read_prop_cache(shUnit) + 1154);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[105] /*length*/, get_read_prop_cache(shUnit) + 1155);
  np5 = _sh_ljs_bool(_sh_ljs_greater_rjs_inline(shr, &locals.t6, &np2));
  if(_sh_ljs_get_bool(np5)) goto L90;
  goto L93;

L90:
  ;
  np5 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np2, &locals.t6));
  if(_sh_ljs_get_bool(np5)) goto L92;
  goto L91;

L91:
  ;
  locals.t8 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t9 = _sh_ljs_create_this(shr, &locals.t8, &locals.t8, get_read_prop_cache(shUnit) + 1156);
  frame[6] = locals.t8;
  frame[5] = locals.t8;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t8 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t8);

L92:
  ;
  np5 = _sh_ljs_sub_rjs_inline(shr, &locals.t6, &np2);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[129] /*fill*/, get_read_prop_cache(shUnit) + 1157);
  np5 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np5)));
  frame[1] = _sh_ljs_double(_sh_ljs_get_double(np2) + _sh_ljs_get_double(np5));
  frame[6] = _sh_ljs_undefined();
  frame[4] = locals.t7;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_double(0);
  locals.t6 = _sh_ljs_call(shr, frame, 3);
  goto L93;
L93:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[52] /*size*/, &np2, get_write_prop_cache(shUnit) + 463);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[56] /*head*/, &np0, get_write_prop_cache(shUnit) + 464);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[57] /*tail*/, &np4, get_write_prop_cache(shUnit) + 465);
  goto L94;
L94:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1158);
  np5 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np2));
  if(_sh_ljs_get_bool(np5)) goto L138;
  goto L95;

L95:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1159);
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t6));
  if(_sh_ljs_get_bool(np5)) goto L138;
  goto L96;

L96:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1160);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &locals.t2);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[86] /*disposed*/, get_read_prop_cache(shUnit) + 1161);
  if(_sh_ljs_to_boolean(locals.t6)) goto L98;
  goto L97;

L97:
  ;
  frame[5] = _sh_ljs_load_from_env(locals.t0, 43);
  frame[1] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[69] /*track_cursor*/, get_read_prop_cache(shUnit) + 1162);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t1;
  frame[2] = locals.t2;
  np5 = _sh_ljs_call(shr, frame, 3);
  goto L98;
L98:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[13] /*$tag*/, get_read_prop_cache(shUnit) + 1163);
  np7 = _sh_ljs_double(2);
  np5 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t6, np7));
  if(_sh_ljs_get_bool(np5)) goto L117;
  goto L99;

L99:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[86] /*disposed*/, get_read_prop_cache(shUnit) + 1164);
  if(_sh_ljs_to_boolean(locals.t6)) goto L145;
  goto L100;

L100:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[72] /*updated_at*/, get_read_prop_cache(shUnit) + 1165);
  np5 = _sh_ljs_bool(_sh_ljs_less_equal_rjs_inline(shr, &locals.t6, &locals.t3));
  if(_sh_ljs_get_bool(np5)) goto L101;
  goto L145;

L101:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[72] /*updated_at*/, get_read_prop_cache(shUnit) + 1166);
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t6, &np2));
  if(_sh_ljs_get_bool(np5)) goto L102;
  goto L110;

L102:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[64] /*kind*/, get_read_prop_cache(shUnit) + 1167);
  goto L103;
L103:
  ;
  np9 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np2, locals.t6));
  np8 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np9)) goto L109;
  goto L104;

L104:
  ;
  np9 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np3, locals.t6));
  if(_sh_ljs_get_bool(np9)) goto L108;
  goto L105;

L105:
  ;
  np9 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np7, locals.t6));
  np8 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np9)) goto L109;
  goto L106;

L106:
  ;
  np9 = _sh_ljs_double(3);
  np9 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np9, locals.t6));
  np8 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np9)) goto L109;
  goto L107;

L107:
  ;
  np9 = _sh_ljs_double(4);
  np9 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np9, locals.t6));
  np8 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np9)) goto L109;
  goto L109;

L108:
  ;
  np8 = _sh_ljs_bool(true);
  goto L109;
L109:
  ;
  // PhiInst
  np5 = np8;
  goto L110;
L110:
  ;
  // PhiInst
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[72] /*updated_at*/, &locals.t3, get_write_prop_cache(shUnit) + 466);
  if(_sh_ljs_get_bool(np5)) goto L111;
  goto L145;

L111:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[13] /*$tag*/, get_read_prop_cache(shUnit) + 1168);
  np5 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t6, np2));
  if(_sh_ljs_get_bool(np5)) goto L112;
  goto L145;

L112:
  ;
  locals.t6 = _sh_ljs_create_environment(shr, &locals.t0, 2);
  _sh_ljs_store_to_env(shr, locals.t6,locals.t1, 0);
  _sh_ljs_store_to_env(shr, locals.t6,locals.t2, 1);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1169);
  np5 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np2));
  if(_sh_ljs_get_bool(np5)) goto L116;
  goto L113;

L113:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1170);
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t8));
  if(_sh_ljs_get_bool(np5)) goto L116;
  goto L114;

L114:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1171);
  locals.t7 = _sh_ljs_get_by_val_rjs(shr,&locals.t7, &locals.t2);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[77] /*obs_id*/, get_read_prop_cache(shUnit) + 1172);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1173);
  np5 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t7, np2));
  if(_sh_ljs_get_bool(np5)) goto L145;
  goto L115;

L115:
  ;
  frame[5] = _sh_ljs_load_from_env(locals.t0, 46);
  frame[1] = _sh_ljs_create_closure(shr, &locals.t6, _67__4_, &s_function_info_table[67], shUnit);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t1;
  frame[2] = _sh_ljs_bool(false);
  locals.t6 = _sh_ljs_call(shr, frame, 3);
  goto L145;
L116:
  ;
  locals.t6 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t6, &locals.t6, get_read_prop_cache(shUnit) + 1174);
  frame[6] = locals.t6;
  frame[5] = locals.t6;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t6 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t6);

L117:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[8] /*_0*/, get_read_prop_cache(shUnit) + 1175);
  frame[5] = _sh_ljs_load_from_env(locals.t0, 32);
  frame[3] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[24] /*failures*/, get_read_prop_cache(shUnit) + 1176);
  locals.t5 = _sh_ljs_new_object_with_buffer(shr, shUnit, 2, 1);
  _sh_prstore(shr, &locals.t5, 0, &locals.t2);
  _sh_prstore(shr, &locals.t5, 1, &locals.t8);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[2] = locals.t5;
  np5 = _sh_ljs_call(shr, frame, 2);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[64] /*kind*/, get_read_prop_cache(shUnit) + 1177);
  goto L118;
L118:
  ;
  np8 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np2, locals.t5));
  np5 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np8)) goto L124;
  goto L119;

L119:
  ;
  np8 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np3, locals.t5));
  if(_sh_ljs_get_bool(np8)) goto L123;
  goto L120;

L120:
  ;
  np7 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np7, locals.t5));
  np5 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np7)) goto L124;
  goto L121;

L121:
  ;
  np7 = _sh_ljs_double(3);
  np7 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np7, locals.t5));
  np5 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np7)) goto L124;
  goto L122;

L122:
  ;
  np7 = _sh_ljs_double(4);
  np7 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np7, locals.t5));
  np5 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np7)) goto L124;
  goto L124;

L123:
  ;
  np5 = _sh_ljs_bool(true);
  goto L124;
L124:
  ;
  // PhiInst
  if(_sh_ljs_get_bool(np5)) goto L125;
  goto L134;

L125:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[66] /*state*/, &np3, get_write_prop_cache(shUnit) + 467);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[81] /*owned*/, get_read_prop_cache(shUnit) + 1178);
  np5 = _sh_ljs_bool(locals.t4.raw == np0.raw);
  if(_sh_ljs_get_bool(np5)) goto L134;
  goto L126;

L126:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1179);
  np5 = _sh_ljs_bool(_sh_ljs_greater_rjs_inline(shr, &locals.t5, &np2));
  if(_sh_ljs_get_bool(np5)) goto L127;
  goto L134;

L127:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1180);
  np5 = _sh_ljs_bool(!_sh_ljs_strict_equal_inline(locals.t5, np2));
  if(_sh_ljs_get_bool(np5)) goto L129;
  goto L128;

L128:
  ;
  locals.t6 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t6, &locals.t6, get_read_prop_cache(shUnit) + 1181);
  frame[6] = locals.t6;
  frame[5] = locals.t6;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t6 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t6);

L129:
  ;
  np5 = _sh_ljs_sub_rjs_inline(shr, &locals.t5, &np3);
  np5 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np5)));
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1182);
  locals.t5 = _sh_ljs_get_by_val_rjs(shr,&locals.t5, &np5);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[15] /*len*/, &np5, get_write_prop_cache(shUnit) + 468);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[8] /*_0*/, get_read_prop_cache(shUnit) + 1183);
  frame[1] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[9] /*_1*/, get_read_prop_cache(shUnit) + 1184);
  frame[5] = _sh_ljs_load_from_env(locals.t0, 42);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t1;
  frame[2] = locals.t6;
  np5 = _sh_ljs_call(shr, frame, 3);
  if(_sh_ljs_get_bool(np5)) goto L130;
  goto L126;

L130:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1185);
  np5 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t6, &np2));
  if(_sh_ljs_get_bool(np5)) goto L133;
  goto L131;

L131:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1186);
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t6, &locals.t7));
  if(_sh_ljs_get_bool(np5)) goto L133;
  goto L132;

L132:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1187);
  locals.t5 = _sh_ljs_get_by_val_rjs(shr,&locals.t5, &locals.t6);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t5, get_symbols(shUnit)[80] /*owner_slot*/, &np4, get_write_prop_cache(shUnit) + 469);
  frame[5] = _sh_ljs_load_from_env(locals.t0, 45);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t1;
  frame[2] = locals.t6;
  np5 = _sh_ljs_call(shr, frame, 2);
  goto L126;
L133:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t5 = _sh_ljs_create_this(shr, &locals.t4, &locals.t4, get_read_prop_cache(shUnit) + 1188);
  frame[6] = locals.t4;
  frame[5] = locals.t4;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t4);

L134:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1189);
  np4 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np2));
  if(_sh_ljs_get_bool(np4)) goto L137;
  goto L135;

L135:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1190);
  np4 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t5));
  if(_sh_ljs_get_bool(np4)) goto L137;
  goto L136;

L136:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1191);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &locals.t2);
  locals.t3 = _sh_ljs_add_rjs_inline(shr, &locals.t3, &np3);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[72] /*updated_at*/, &locals.t3, get_write_prop_cache(shUnit) + 470);
  goto L145;
L137:
  ;
  locals.t3 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t4 = _sh_ljs_create_this(shr, &locals.t3, &locals.t3, get_read_prop_cache(shUnit) + 1192);
  frame[6] = locals.t3;
  frame[5] = locals.t3;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t3);

L138:
  ;
  locals.t3 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t4 = _sh_ljs_create_this(shr, &locals.t3, &locals.t3, get_read_prop_cache(shUnit) + 1193);
  frame[6] = locals.t3;
  frame[5] = locals.t3;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t3);

L139:
  ;
  locals.t3 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t4 = _sh_ljs_create_this(shr, &locals.t3, &locals.t3, get_read_prop_cache(shUnit) + 1194);
  frame[6] = locals.t3;
  frame[5] = locals.t3;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t3);

L140:
  ;
  locals.t3 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t4 = _sh_ljs_create_this(shr, &locals.t3, &locals.t3, get_read_prop_cache(shUnit) + 1195);
  frame[6] = locals.t3;
  frame[5] = locals.t3;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t3);

L141:
  ;
  locals.t3 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t4 = _sh_ljs_create_this(shr, &locals.t3, &locals.t3, get_read_prop_cache(shUnit) + 1196);
  frame[6] = locals.t3;
  frame[5] = locals.t3;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t3);

L142:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1197);
  np2 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np2));
  if(_sh_ljs_get_bool(np2)) goto L146;
  goto L143;

L143:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1198);
  np2 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t3));
  if(_sh_ljs_get_bool(np2)) goto L146;
  goto L144;

L144:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1199);
  locals.t1 = _sh_ljs_get_by_val_rjs(shr,&locals.t1, &locals.t2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[68] /*running*/, &np1, get_write_prop_cache(shUnit) + 471);
  goto L145;
L145:
  ;
  _sh_leave(shr, &locals.head, frame);
  return np0;

L146:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1200);
  frame[6] = locals.t1;
  frame[5] = locals.t1;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L147:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1201);
  frame[6] = locals.t1;
  frame[5] = locals.t1;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L148:
  ;
  _sh_leave(shr, &locals.head, frame);
  return np0;

L149:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1202);
  frame[6] = locals.t1;
  frame[5] = locals.t1;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L150:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1203);
  frame[6] = locals.t1;
  frame[5] = locals.t1;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L151:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1204);
  frame[6] = locals.t1;
  frame[5] = locals.t1;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L152:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1205);
  frame[6] = locals.t1;
  frame[5] = locals.t1;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L153:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1206);
  frame[6] = locals.t1;
  frame[5] = locals.t1;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L154:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1207);
  frame[6] = locals.t1;
  frame[5] = locals.t1;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L155:
  ;
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;

L156:
  ;
  locals.t0 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t1 = _sh_ljs_create_this(shr, &locals.t0, &locals.t0, get_read_prop_cache(shUnit) + 1208);
  frame[6] = locals.t0;
  frame[5] = locals.t0;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t0 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t0);
}
// examples/reactive_exp/reactive_core_nobigint.js:3296:1
static SHLegacyValue _55__M0MP38opraying8reactive16ReactiveTopology8Topology12ensure__memo(SHRuntime *shr) {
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
    SHLegacyValue t11;
    SHLegacyValue t12;
    SHLegacyValue t13;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 12);
  locals.head.count =14;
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
  locals.t11 = _sh_ljs_undefined();
  locals.t12 = _sh_ljs_undefined();
  locals.t13 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();
  SHLegacyValue np1 = _sh_ljs_undefined();
  SHLegacyValue np2 = _sh_ljs_undefined();
  SHLegacyValue np3 = _sh_ljs_undefined();
  SHLegacyValue np4 = _sh_ljs_undefined();
  SHLegacyValue np5 = _sh_ljs_undefined();
  SHLegacyValue np6 = _sh_ljs_undefined();
  SHLegacyValue np7 = _sh_ljs_undefined();

L0:
  ;
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t5 = _sh_ljs_create_environment(shr, &locals.t0, 2);
  locals.t2 = _sh_ljs_param(frame, 1);
  _sh_ljs_store_to_env(shr, locals.t5,locals.t2, 0);
  locals.t4 = _sh_ljs_param(frame, 2);
  _sh_ljs_store_to_env(shr, locals.t5,locals.t4, 1);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1209);
  np2 = _sh_ljs_double(0);
  np0 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t4, &np2));
  if(_sh_ljs_get_bool(np0)) goto L60;
  goto L1;

L1:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1210);
  np0 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t4, &locals.t3));
  if(_sh_ljs_get_bool(np0)) goto L60;
  goto L2;

L2:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1211);
  locals.t3 = _sh_ljs_get_by_val_rjs(shr,&locals.t1, &locals.t4);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[64] /*kind*/, get_read_prop_cache(shUnit) + 1212);
  goto L3;
L3:
  ;
  np0 = _sh_ljs_bool(false);
  np3 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np2, locals.t1));
  np1 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np3)) goto L9;
  goto L4;

L4:
  ;
  np3 = _sh_ljs_double(1);
  np3 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np3, locals.t1));
  if(_sh_ljs_get_bool(np3)) goto L8;
  goto L5;

L5:
  ;
  np3 = _sh_ljs_double(2);
  np3 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np3, locals.t1));
  np1 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np3)) goto L9;
  goto L6;

L6:
  ;
  np3 = _sh_ljs_double(3);
  np3 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np3, locals.t1));
  np1 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np3)) goto L9;
  goto L7;

L7:
  ;
  np3 = _sh_ljs_double(4);
  np3 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np3, locals.t1));
  np1 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np3)) goto L9;
  goto L9;

L8:
  ;
  np1 = _sh_ljs_bool(true);
  goto L9;
L9:
  ;
  // PhiInst
  if(_sh_ljs_get_bool(np1)) goto L10;
  goto L59;

L10:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[86] /*disposed*/, get_read_prop_cache(shUnit) + 1213);
  if(_sh_ljs_to_boolean(locals.t1)) goto L59;
  goto L11;

L11:
  ;
  locals.t1 = _sh_ljs_param(frame, 3);
  if(_sh_ljs_to_boolean(locals.t1)) goto L12;
  goto L13;

L12:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[68] /*running*/, get_read_prop_cache(shUnit) + 1214);
  if(_sh_ljs_to_boolean(locals.t1)) goto L58;
  goto L13;

L13:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[66] /*state*/, get_read_prop_cache(shUnit) + 1215);
  np1 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t1, np2));
  if(_sh_ljs_get_bool(np1)) goto L55;
  goto L14;

L14:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[26] /*parked_count*/, get_read_prop_cache(shUnit) + 1216);
  np3 = _sh_ljs_bool(_sh_ljs_greater_rjs_inline(shr, &locals.t1, &np2));
  np1 = _sh_ljs_undefined();
  locals.t1 = locals.t4;
  if(_sh_ljs_get_bool(np3)) goto L15;
  goto L29;

L15:
  ;
  // PhiInst
  np3 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t1, &np2));
  locals.t7 = _sh_ljs_undefined();
  if(_sh_ljs_get_bool(np3)) goto L16;
  goto L20;

L16:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1217);
  np3 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t1, &np2));
  if(_sh_ljs_get_bool(np3)) goto L54;
  goto L17;

L17:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1218);
  np3 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t1, &locals.t8));
  if(_sh_ljs_get_bool(np3)) goto L54;
  goto L18;

L18:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1219);
  locals.t6 = _sh_ljs_get_by_val_rjs(shr,&locals.t6, &locals.t1);
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[84] /*parking*/, get_read_prop_cache(shUnit) + 1220);
  np3 = _sh_ljs_bool(locals.t9.raw == np1.raw);
  if(_sh_ljs_get_bool(np3)) goto L53;
  goto L19;

L19:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[104] /*parked*/, get_read_prop_cache(shUnit) + 1221);
  locals.t7 = locals.t9;
  if(_sh_ljs_to_boolean(locals.t8)) goto L20;
  goto L53;

L20:
  ;
  // PhiInst
  np3 = _sh_ljs_bool(locals.t7.raw == np1.raw);
  if(_sh_ljs_get_bool(np3)) goto L29;
  goto L21;

L21:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[65] /*generation*/, get_read_prop_cache(shUnit) + 1222);
  locals.t9 = _sh_ljs_new_object_with_buffer(shr, shUnit, 2, 1);
  _sh_prstore(shr, &locals.t9, 0, &locals.t4);
  _sh_prstore(shr, &locals.t9, 1, &locals.t8);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[130] /*deferred*/, get_read_prop_cache(shUnit) + 1223);
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1224);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1225);
  np6 = _sh_ljs_double(1);
  np3 = _sh_ljs_bool(true);
  np5 = _sh_ljs_double(0);
  goto L22;
L22:
  ;
  // PhiInst
  np7 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np5, &locals.t10));
  np4 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np7)) goto L23;
  goto L26;

L23:
  ;
  locals.t11 = _sh_ljs_get_by_val_rjs(shr,&locals.t8, &np5);
  locals.t13 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[8] /*_0*/, get_read_prop_cache(shUnit) + 1226);
  locals.t12 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[8] /*_0*/, get_read_prop_cache(shUnit) + 1227);
  np7 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t13, locals.t12));
  if(_sh_ljs_get_bool(np7)) goto L24;
  goto L25;

L24:
  ;
  locals.t12 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[9] /*_1*/, get_read_prop_cache(shUnit) + 1228);
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[9] /*_1*/, get_read_prop_cache(shUnit) + 1229);
  np7 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t12, locals.t11));
  np4 = _sh_ljs_bool(true);
  if(_sh_ljs_get_bool(np7)) goto L26;
  goto L25;

L25:
  ;
  np7 = _sh_ljs_double(_sh_ljs_get_double(np5) + _sh_ljs_get_double(np6));
  np5 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np7)));
  goto L22;
L26:
  ;
  // PhiInst
  if(_sh_ljs_get_bool(np4)) goto L28;
  goto L27;

L27:
  ;
  frame[5] = _sh_ljs_load_from_env(locals.t0, 32);
  frame[3] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[130] /*deferred*/, get_read_prop_cache(shUnit) + 1230);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[2] = locals.t9;
  np4 = _sh_ljs_call(shr, frame, 2);
  goto L28;
L28:
  ;
  _sh_leave(shr, &locals.head, frame);
  return np3;

L29:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[66] /*state*/, get_read_prop_cache(shUnit) + 1231);
  np3 = _sh_ljs_double(1);
  np4 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t7, np3));
  if(_sh_ljs_get_bool(np4)) goto L52;
  goto L30;

L30:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[20] /*updates*/, get_read_prop_cache(shUnit) + 1232);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[20] /*updates*/, &np1, get_write_prop_cache(shUnit) + 472);
  locals.t8 = _sh_ljs_load_from_env(locals.t0, 46);
  frame[1] = _sh_ljs_create_closure(shr, &locals.t5, _69__6_, &s_function_info_table[69], shUnit);
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t8;
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t2;
  frame[2] = _sh_ljs_bool(false);
  locals.t9 = _sh_ljs_call(shr, frame, 3);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[20] /*updates*/, &locals.t7, get_write_prop_cache(shUnit) + 473);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1233);
  np4 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t4, &np2));
  if(_sh_ljs_get_bool(np4)) goto L51;
  goto L31;

L31:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1234);
  np4 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t4, &locals.t9));
  if(_sh_ljs_get_bool(np4)) goto L51;
  goto L32;

L32:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1235);
  locals.t7 = _sh_ljs_get_by_val_rjs(shr,&locals.t7, &locals.t4);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[66] /*state*/, get_read_prop_cache(shUnit) + 1236);
  np5 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t7, np3));
  np4 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np5)) goto L33;
  goto L36;

L33:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1237);
  np5 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t4, &np2));
  if(_sh_ljs_get_bool(np5)) goto L50;
  goto L34;

L34:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1238);
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t4, &locals.t9));
  if(_sh_ljs_get_bool(np5)) goto L50;
  goto L35;

L35:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1239);
  locals.t7 = _sh_ljs_get_by_val_rjs(shr,&locals.t7, &locals.t4);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[86] /*disposed*/, get_read_prop_cache(shUnit) + 1240);
  np4 = _sh_ljs_bool(!_sh_ljs_to_boolean(locals.t7));
  goto L36;
L36:
  ;
  // PhiInst
  if(_sh_ljs_get_bool(np4)) goto L49;
  goto L37;

L37:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1241);
  np4 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t4, &np2));
  if(_sh_ljs_get_bool(np4)) goto L48;
  goto L38;

L38:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1242);
  np4 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t4, &locals.t9));
  if(_sh_ljs_get_bool(np4)) goto L48;
  goto L39;

L39:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1243);
  locals.t7 = _sh_ljs_get_by_val_rjs(shr,&locals.t7, &locals.t4);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[86] /*disposed*/, get_read_prop_cache(shUnit) + 1244);
  np4 = _sh_ljs_bool(false);
  if(_sh_ljs_to_boolean(locals.t7)) goto L44;
  goto L40;

L40:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1245);
  np5 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t4, &np2));
  if(_sh_ljs_get_bool(np5)) goto L43;
  goto L41;

L41:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1246);
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t4, &locals.t9));
  if(_sh_ljs_get_bool(np5)) goto L43;
  goto L42;

L42:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1247);
  locals.t7 = _sh_ljs_get_by_val_rjs(shr,&locals.t7, &locals.t4);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[66] /*state*/, get_read_prop_cache(shUnit) + 1248);
  np4 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t7, np2));
  goto L44;
L43:
  ;
  locals.t7 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t9 = _sh_ljs_create_this(shr, &locals.t7, &locals.t7, get_read_prop_cache(shUnit) + 1249);
  frame[6] = locals.t7;
  frame[5] = locals.t7;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t7 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t7);

L44:
  ;
  // PhiInst
  if(_sh_ljs_get_bool(np4)) goto L45;
  goto L59;

L45:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[33] /*stats_cache_hits*/, get_read_prop_cache(shUnit) + 1250);
  np4 = _sh_ljs_double(((struct HermesValueBase){.raw = 4845873199050653695u}).f64);
  np4 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t9, np4));
  locals.t7 = locals.t9;
  if(_sh_ljs_get_bool(np4)) goto L47;
  goto L46;

L46:
  ;
  locals.t7 = _sh_ljs_add_rjs_inline(shr, &locals.t9, &np3);
  goto L47;
L47:
  ;
  // PhiInst
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[33] /*stats_cache_hits*/, &locals.t7, get_write_prop_cache(shUnit) + 474);
  goto L59;
L48:
  ;
  locals.t7 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t9 = _sh_ljs_create_this(shr, &locals.t7, &locals.t7, get_read_prop_cache(shUnit) + 1251);
  frame[6] = locals.t7;
  frame[5] = locals.t7;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t7 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t7);

L49:
  ;
  frame[1] = _sh_ljs_create_closure(shr, &locals.t5, _70__7_, &s_function_info_table[70], shUnit);
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t8;
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t2;
  frame[2] = _sh_ljs_bool(false);
  locals.t7 = _sh_ljs_call(shr, frame, 3);
  goto L59;
L50:
  ;
  locals.t7 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t8 = _sh_ljs_create_this(shr, &locals.t7, &locals.t7, get_read_prop_cache(shUnit) + 1252);
  frame[6] = locals.t7;
  frame[5] = locals.t7;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t7 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t7);

L51:
  ;
  locals.t7 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t8 = _sh_ljs_create_this(shr, &locals.t7, &locals.t7, get_read_prop_cache(shUnit) + 1253);
  frame[6] = locals.t7;
  frame[5] = locals.t7;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t7 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t7);

L52:
  ;
  frame[5] = _sh_ljs_load_from_env(locals.t0, 46);
  frame[1] = _sh_ljs_create_closure(shr, &locals.t5, _68__5_, &s_function_info_table[68], shUnit);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t2;
  frame[2] = _sh_ljs_bool(false);
  locals.t7 = _sh_ljs_call(shr, frame, 3);
  goto L59;
L53:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[19] /*owner*/, get_read_prop_cache(shUnit) + 1254);
  goto L15;
L54:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t3 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1255);
  frame[6] = locals.t1;
  frame[5] = locals.t1;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L55:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[33] /*stats_cache_hits*/, get_read_prop_cache(shUnit) + 1256);
  np1 = _sh_ljs_double(((struct HermesValueBase){.raw = 4845873199050653695u}).f64);
  np1 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t3, np1));
  locals.t1 = locals.t3;
  if(_sh_ljs_get_bool(np1)) goto L57;
  goto L56;

L56:
  ;
  np1 = _sh_ljs_double(1);
  locals.t1 = _sh_ljs_add_rjs_inline(shr, &locals.t3, &np1);
  goto L57;
L57:
  ;
  // PhiInst
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[33] /*stats_cache_hits*/, &locals.t1, get_write_prop_cache(shUnit) + 475);
  np1 = _sh_ljs_bool(true);
  _sh_leave(shr, &locals.head, frame);
  return np1;

L58:
  ;
  _sh_leave(shr, &locals.head, frame);
  return np0;

L59:
  ;
  np0 = _sh_ljs_bool(true);
  _sh_leave(shr, &locals.head, frame);
  return np0;

L60:
  ;
  locals.t0 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t1 = _sh_ljs_create_this(shr, &locals.t0, &locals.t0, get_read_prop_cache(shUnit) + 1257);
  frame[6] = locals.t0;
  frame[5] = locals.t0;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t0 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t0);
}
// examples/reactive_exp/reactive_core_nobigint.js:3395:1
static SHLegacyValue _56__M0MP38opraying8reactive16ReactiveTopology4Node29has__confirmed__plain__source(SHRuntime *shr) {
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
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 11);
  locals.head.count =10;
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

L0:
  ;
  locals.t3 = _sh_ljs_param(frame, 3);
  np4 = _sh_ljs_double(0);
  np0 = _sh_ljs_bool(_sh_ljs_less_equal_rjs_inline(shr, &locals.t3, &np4));
  if(_sh_ljs_get_bool(np0)) goto L56;
  goto L1;

L1:
  ;
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t2 = _sh_ljs_param(frame, 1);
  locals.t1 = _sh_ljs_param(frame, 2);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[75] /*src_proj*/, get_read_prop_cache(shUnit) + 1258);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[73] /*src_id*/, get_read_prop_cache(shUnit) + 1259);
  np3 = _sh_ljs_double(1);
  np0 = _sh_ljs_sub_rjs_inline(shr, &locals.t3, &np3);
  np1 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np0)));
  np2 = _sh_ljs_bool(_sh_ljs_get_double(np1) < _sh_ljs_get_double(np4));
  np0 = _sh_ljs_undefined();
  np5 = _sh_ljs_bool(locals.t5.raw == np0.raw);
  if(_sh_ljs_get_bool(np5)) goto L33;
  goto L2;

L2:
  ;
  if(_sh_ljs_get_bool(np2)) goto L32;
  goto L3;

L3:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1260);
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &np1, &locals.t6));
  if(_sh_ljs_get_bool(np5)) goto L32;
  goto L4;

L4:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1261);
  locals.t6 = _sh_ljs_get_by_val_rjs(shr,&locals.t6, &np1);
  np5 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t6, locals.t1));
  if(_sh_ljs_get_bool(np5)) goto L5;
  goto L8;

L5:
  ;
  np5 = _sh_ljs_sub_rjs_inline(shr, &locals.t3, &np3);
  np5 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np5)));
  np6 = _sh_ljs_bool(_sh_ljs_get_double(np5) < _sh_ljs_get_double(np4));
  if(_sh_ljs_get_bool(np6)) goto L31;
  goto L6;

L6:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1262);
  np6 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &np5, &locals.t6));
  if(_sh_ljs_get_bool(np6)) goto L31;
  goto L7;

L7:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1263);
  locals.t6 = _sh_ljs_get_by_val_rjs(shr,&locals.t6, &np5);
  np5 = _sh_ljs_bool(locals.t6.raw == np0.raw);
  if(_sh_ljs_get_bool(np5)) goto L30;
  goto L8;

L8:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[76] /*src_seen*/, get_read_prop_cache(shUnit) + 1264);
  np5 = _sh_ljs_bool(locals.t6.raw == np0.raw);
  if(_sh_ljs_get_bool(np5)) goto L17;
  goto L9;

L9:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[52] /*size*/, get_read_prop_cache(shUnit) + 1265);
  np5 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t7, np4));
  if(_sh_ljs_get_bool(np5)) goto L17;
  goto L10;

L10:
  ;
  np5 = _sh_ljs_load_from_env(locals.t0, 29);
  locals.t7 = _sh_ljs_get_global_object(shr);
  locals.t9 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t7, get_symbols(shUnit)[118] /*Math*/, get_read_prop_cache(shUnit) + 1266);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[119] /*imul*/, get_read_prop_cache(shUnit) + 1267);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t9;
  frame[2] = locals.t1;
  frame[1] = _sh_ljs_double(-1028477379);
  locals.t8 = _sh_ljs_call(shr, frame, 2);
  np7 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t8));
  np7 = _sh_ljs_double((double)_sh_to_uint32_double(_sh_ljs_get_double(np7)));
  np8 = _sh_ljs_double(4);
  np9 = _sh_ljs_double(374761393);
  np5 = _sh_ljs_double(_sh_ljs_to_uint32_rjs_inline(shr, &np5));
  np5 = _sh_ljs_double(_sh_ljs_get_double(np5) + _sh_ljs_get_double(np9));
  np5 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np5)));
  np5 = _sh_ljs_double((double)_sh_to_uint32_double(_sh_ljs_get_double(np5)));
  np5 = _sh_ljs_double(_sh_ljs_get_double(np5) + _sh_ljs_get_double(np8));
  np5 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np5)));
  np5 = _sh_ljs_double((double)_sh_to_uint32_double(_sh_ljs_get_double(np5)));
  np5 = _sh_ljs_double(_sh_ljs_get_double(np5) + _sh_ljs_get_double(np7));
  np10 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np5)));
  locals.t9 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t7, get_symbols(shUnit)[118] /*Math*/, get_read_prop_cache(shUnit) + 1268);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[119] /*imul*/, get_read_prop_cache(shUnit) + 1269);
  frame[1] = _sh_ljs_double(668265263);
  np5 = _sh_ljs_double(15);
  np7 = _sh_ljs_unsigned_right_shift_rjs_inline(shr, &np10, &np5);
  np9 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np7)));
  np7 = _sh_ljs_double(17);
  np7 = _sh_ljs_left_shift_rjs_inline(shr, &np10, &np7);
  frame[2] = _sh_ljs_bit_or_rjs_inline(shr, &np7, &np9);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t9;
  locals.t8 = _sh_ljs_call(shr, frame, 2);
  np8 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t8));
  locals.t9 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t7, get_symbols(shUnit)[118] /*Math*/, get_read_prop_cache(shUnit) + 1270);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[119] /*imul*/, get_read_prop_cache(shUnit) + 1271);
  frame[1] = _sh_ljs_double(-2048144777);
  np5 = _sh_ljs_unsigned_right_shift_rjs_inline(shr, &np8, &np5);
  np5 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np5)));
  frame[2] = _sh_ljs_bit_xor_rjs_inline(shr, &np8, &np5);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t9;
  locals.t8 = _sh_ljs_call(shr, frame, 2);
  np7 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t8));
  locals.t8 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t7, get_symbols(shUnit)[118] /*Math*/, get_read_prop_cache(shUnit) + 1272);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[119] /*imul*/, get_read_prop_cache(shUnit) + 1273);
  np5 = _sh_ljs_double(13);
  np5 = _sh_ljs_unsigned_right_shift_rjs_inline(shr, &np7, &np5);
  np5 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np5)));
  frame[2] = _sh_ljs_bit_xor_rjs_inline(shr, &np7, &np5);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t8;
  frame[1] = _sh_ljs_double(-1028477379);
  locals.t7 = _sh_ljs_call(shr, frame, 2);
  np6 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t7));
  np5 = _sh_ljs_double(16);
  np5 = _sh_ljs_unsigned_right_shift_rjs_inline(shr, &np6, &np5);
  np5 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np5)));
  np10 = _sh_ljs_bit_xor_rjs_inline(shr, &np6, &np5);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[54] /*capacity_mask*/, get_read_prop_cache(shUnit) + 1274);
  np9 = _sh_ljs_bit_and_rjs_inline(shr, &np10, &locals.t7);
  np6 = _sh_ljs_double(0);
  goto L11;
L11:
  ;
  // PhiInst
  // PhiInst
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[51] /*entries*/, get_read_prop_cache(shUnit) + 1275);
  locals.t7 = _sh_ljs_get_by_val_rjs(shr,&locals.t7, &np9);
  np11 = _sh_ljs_bool(locals.t7.raw == np0.raw);
  np5 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np11)) goto L16;
  goto L12;

L12:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[61] /*hash*/, get_read_prop_cache(shUnit) + 1276);
  np11 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t8, np10));
  if(_sh_ljs_get_bool(np11)) goto L13;
  goto L14;

L13:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[62] /*key*/, get_read_prop_cache(shUnit) + 1277);
  np11 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t8, locals.t1));
  np5 = _sh_ljs_bool(true);
  if(_sh_ljs_get_bool(np11)) goto L16;
  goto L14;

L14:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[60] /*psl*/, get_read_prop_cache(shUnit) + 1278);
  np11 = _sh_ljs_bool(_sh_ljs_greater_rjs_inline(shr, &np6, &locals.t7));
  np5 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np11)) goto L16;
  goto L15;

L15:
  ;
  np11 = _sh_ljs_double(_sh_ljs_get_double(np6) + _sh_ljs_get_double(np3));
  np6 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np11)));
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[54] /*capacity_mask*/, get_read_prop_cache(shUnit) + 1279);
  np11 = _sh_ljs_double(_sh_ljs_get_double(np9) + _sh_ljs_get_double(np3));
  np9 = _sh_ljs_bit_and_rjs_inline(shr, &np11, &locals.t7);
  goto L11;
L16:
  ;
  // PhiInst
  _sh_leave(shr, &locals.head, frame);
  return np5;

L17:
  ;
  np5 = _sh_ljs_sub_rjs_inline(shr, &locals.t3, &np3);
  np6 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np5)));
  np5 = _sh_ljs_double(0);
  goto L18;
L18:
  ;
  // PhiInst
  np7 = _sh_ljs_bool(_sh_ljs_get_double(np5) < _sh_ljs_get_double(np6));
  if(_sh_ljs_get_bool(np7)) goto L20;
  goto L19;

L19:
  ;
  np7 = _sh_ljs_bool(false);
  _sh_leave(shr, &locals.head, frame);
  return np7;

L20:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[73] /*src_id*/, get_read_prop_cache(shUnit) + 1280);
  np7 = _sh_ljs_bool(_sh_ljs_get_double(np5) < _sh_ljs_get_double(np4));
  if(_sh_ljs_get_bool(np7)) goto L29;
  goto L21;

L21:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1281);
  np8 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &np5, &locals.t7));
  if(_sh_ljs_get_bool(np8)) goto L29;
  goto L22;

L22:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1282);
  locals.t6 = _sh_ljs_get_by_val_rjs(shr,&locals.t6, &np5);
  np8 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t6, locals.t1));
  if(_sh_ljs_get_bool(np8)) goto L23;
  goto L26;

L23:
  ;
  if(_sh_ljs_get_bool(np7)) goto L28;
  goto L24;

L24:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1283);
  np7 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &np5, &locals.t6));
  if(_sh_ljs_get_bool(np7)) goto L28;
  goto L25;

L25:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1284);
  locals.t6 = _sh_ljs_get_by_val_rjs(shr,&locals.t6, &np5);
  np7 = _sh_ljs_bool(locals.t6.raw == np0.raw);
  if(_sh_ljs_get_bool(np7)) goto L27;
  goto L26;

L26:
  ;
  np7 = _sh_ljs_double(_sh_ljs_get_double(np5) + _sh_ljs_get_double(np3));
  np5 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np7)));
  goto L18;
L27:
  ;
  np5 = _sh_ljs_bool(true);
  _sh_leave(shr, &locals.head, frame);
  return np5;

L28:
  ;
  locals.t5 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t6 = _sh_ljs_create_this(shr, &locals.t5, &locals.t5, get_read_prop_cache(shUnit) + 1285);
  frame[5] = locals.t5;
  frame[4] = locals.t5;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t5);

L29:
  ;
  locals.t5 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t6 = _sh_ljs_create_this(shr, &locals.t5, &locals.t5, get_read_prop_cache(shUnit) + 1286);
  frame[5] = locals.t5;
  frame[4] = locals.t5;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t5);

L30:
  ;
  np5 = _sh_ljs_bool(true);
  _sh_leave(shr, &locals.head, frame);
  return np5;

L31:
  ;
  locals.t5 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t6 = _sh_ljs_create_this(shr, &locals.t5, &locals.t5, get_read_prop_cache(shUnit) + 1287);
  frame[5] = locals.t5;
  frame[4] = locals.t5;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t5);

L32:
  ;
  locals.t5 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t6 = _sh_ljs_create_this(shr, &locals.t5, &locals.t5, get_read_prop_cache(shUnit) + 1288);
  frame[5] = locals.t5;
  frame[4] = locals.t5;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t5);

L33:
  ;
  if(_sh_ljs_get_bool(np2)) goto L55;
  goto L34;

L34:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1289);
  np2 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &np1, &locals.t5));
  if(_sh_ljs_get_bool(np2)) goto L55;
  goto L35;

L35:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1290);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &np1);
  np1 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t4, locals.t1));
  if(_sh_ljs_get_bool(np1)) goto L54;
  goto L36;

L36:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[76] /*src_seen*/, get_read_prop_cache(shUnit) + 1291);
  np1 = _sh_ljs_bool(locals.t4.raw == np0.raw);
  if(_sh_ljs_get_bool(np1)) goto L45;
  goto L37;

L37:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[52] /*size*/, get_read_prop_cache(shUnit) + 1292);
  np1 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t5, np4));
  if(_sh_ljs_get_bool(np1)) goto L45;
  goto L38;

L38:
  ;
  np1 = _sh_ljs_load_from_env(locals.t0, 29);
  locals.t5 = _sh_ljs_get_global_object(shr);
  locals.t7 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t5, get_symbols(shUnit)[118] /*Math*/, get_read_prop_cache(shUnit) + 1293);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[119] /*imul*/, get_read_prop_cache(shUnit) + 1294);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t7;
  frame[2] = locals.t1;
  frame[1] = _sh_ljs_double(-1028477379);
  locals.t6 = _sh_ljs_call(shr, frame, 2);
  np5 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t6));
  np5 = _sh_ljs_double((double)_sh_to_uint32_double(_sh_ljs_get_double(np5)));
  np6 = _sh_ljs_double(4);
  np7 = _sh_ljs_double(374761393);
  np1 = _sh_ljs_double(_sh_ljs_to_uint32_rjs_inline(shr, &np1));
  np1 = _sh_ljs_double(_sh_ljs_get_double(np1) + _sh_ljs_get_double(np7));
  np1 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np1)));
  np1 = _sh_ljs_double((double)_sh_to_uint32_double(_sh_ljs_get_double(np1)));
  np1 = _sh_ljs_double(_sh_ljs_get_double(np1) + _sh_ljs_get_double(np6));
  np1 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np1)));
  np1 = _sh_ljs_double((double)_sh_to_uint32_double(_sh_ljs_get_double(np1)));
  np1 = _sh_ljs_double(_sh_ljs_get_double(np1) + _sh_ljs_get_double(np5));
  np8 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np1)));
  locals.t7 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t5, get_symbols(shUnit)[118] /*Math*/, get_read_prop_cache(shUnit) + 1295);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[119] /*imul*/, get_read_prop_cache(shUnit) + 1296);
  frame[1] = _sh_ljs_double(668265263);
  np1 = _sh_ljs_double(15);
  np5 = _sh_ljs_unsigned_right_shift_rjs_inline(shr, &np8, &np1);
  np7 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np5)));
  np5 = _sh_ljs_double(17);
  np5 = _sh_ljs_left_shift_rjs_inline(shr, &np8, &np5);
  frame[2] = _sh_ljs_bit_or_rjs_inline(shr, &np5, &np7);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t7;
  locals.t6 = _sh_ljs_call(shr, frame, 2);
  np6 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t6));
  locals.t7 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t5, get_symbols(shUnit)[118] /*Math*/, get_read_prop_cache(shUnit) + 1297);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[119] /*imul*/, get_read_prop_cache(shUnit) + 1298);
  frame[1] = _sh_ljs_double(-2048144777);
  np1 = _sh_ljs_unsigned_right_shift_rjs_inline(shr, &np6, &np1);
  np1 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np1)));
  frame[2] = _sh_ljs_bit_xor_rjs_inline(shr, &np6, &np1);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t7;
  locals.t6 = _sh_ljs_call(shr, frame, 2);
  np5 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t6));
  locals.t6 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t5, get_symbols(shUnit)[118] /*Math*/, get_read_prop_cache(shUnit) + 1299);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[119] /*imul*/, get_read_prop_cache(shUnit) + 1300);
  np1 = _sh_ljs_double(13);
  np1 = _sh_ljs_unsigned_right_shift_rjs_inline(shr, &np5, &np1);
  np1 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np1)));
  frame[2] = _sh_ljs_bit_xor_rjs_inline(shr, &np5, &np1);
  frame[5] = _sh_ljs_undefined();
  frame[3] = locals.t6;
  frame[1] = _sh_ljs_double(-1028477379);
  locals.t5 = _sh_ljs_call(shr, frame, 2);
  np2 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t5));
  np1 = _sh_ljs_double(16);
  np1 = _sh_ljs_unsigned_right_shift_rjs_inline(shr, &np2, &np1);
  np1 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np1)));
  np8 = _sh_ljs_bit_xor_rjs_inline(shr, &np2, &np1);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[54] /*capacity_mask*/, get_read_prop_cache(shUnit) + 1301);
  np7 = _sh_ljs_bit_and_rjs_inline(shr, &np8, &locals.t5);
  np2 = _sh_ljs_double(0);
  goto L39;
L39:
  ;
  // PhiInst
  // PhiInst
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[51] /*entries*/, get_read_prop_cache(shUnit) + 1302);
  locals.t5 = _sh_ljs_get_by_val_rjs(shr,&locals.t5, &np7);
  np9 = _sh_ljs_bool(locals.t5.raw == np0.raw);
  np1 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np9)) goto L44;
  goto L40;

L40:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[61] /*hash*/, get_read_prop_cache(shUnit) + 1303);
  np9 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t6, np8));
  if(_sh_ljs_get_bool(np9)) goto L41;
  goto L42;

L41:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[62] /*key*/, get_read_prop_cache(shUnit) + 1304);
  np9 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t6, locals.t1));
  np1 = _sh_ljs_bool(true);
  if(_sh_ljs_get_bool(np9)) goto L44;
  goto L42;

L42:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[60] /*psl*/, get_read_prop_cache(shUnit) + 1305);
  np9 = _sh_ljs_bool(_sh_ljs_greater_rjs_inline(shr, &np2, &locals.t5));
  np1 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np9)) goto L44;
  goto L43;

L43:
  ;
  np9 = _sh_ljs_double(_sh_ljs_get_double(np2) + _sh_ljs_get_double(np3));
  np2 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np9)));
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[54] /*capacity_mask*/, get_read_prop_cache(shUnit) + 1306);
  np9 = _sh_ljs_double(_sh_ljs_get_double(np7) + _sh_ljs_get_double(np3));
  np7 = _sh_ljs_bit_and_rjs_inline(shr, &np9, &locals.t5);
  goto L39;
L44:
  ;
  // PhiInst
  _sh_leave(shr, &locals.head, frame);
  return np1;

L45:
  ;
  np1 = _sh_ljs_sub_rjs_inline(shr, &locals.t3, &np3);
  np2 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np1)));
  np1 = _sh_ljs_double(0);
  goto L46;
L46:
  ;
  // PhiInst
  np5 = _sh_ljs_bool(_sh_ljs_get_double(np1) < _sh_ljs_get_double(np2));
  if(_sh_ljs_get_bool(np5)) goto L48;
  goto L47;

L47:
  ;
  np5 = _sh_ljs_bool(false);
  _sh_leave(shr, &locals.head, frame);
  return np5;

L48:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[73] /*src_id*/, get_read_prop_cache(shUnit) + 1307);
  np5 = _sh_ljs_bool(_sh_ljs_get_double(np1) < _sh_ljs_get_double(np4));
  if(_sh_ljs_get_bool(np5)) goto L53;
  goto L49;

L49:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1308);
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &np1, &locals.t4));
  if(_sh_ljs_get_bool(np5)) goto L53;
  goto L50;

L50:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1309);
  locals.t3 = _sh_ljs_get_by_val_rjs(shr,&locals.t3, &np1);
  np5 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t3, locals.t1));
  if(_sh_ljs_get_bool(np5)) goto L52;
  goto L51;

L51:
  ;
  np5 = _sh_ljs_double(_sh_ljs_get_double(np1) + _sh_ljs_get_double(np3));
  np1 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np5)));
  goto L46;
L52:
  ;
  np1 = _sh_ljs_bool(true);
  _sh_leave(shr, &locals.head, frame);
  return np1;

L53:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1310);
  frame[5] = locals.t1;
  frame[4] = locals.t1;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L54:
  ;
  np1 = _sh_ljs_bool(true);
  _sh_leave(shr, &locals.head, frame);
  return np1;

L55:
  ;
  locals.t0 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t1 = _sh_ljs_create_this(shr, &locals.t0, &locals.t0, get_read_prop_cache(shUnit) + 1311);
  frame[5] = locals.t0;
  frame[4] = locals.t0;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t0 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t0);

L56:
  ;
  np0 = _sh_ljs_bool(false);
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:3501:1
static SHLegacyValue _57__M0MP38opraying8reactive16ReactiveTopology4Node32record__confirmed__plain__source(SHRuntime *shr) {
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
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 12);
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
  SHLegacyValue np9 = _sh_ljs_undefined();

L0:
  ;
  locals.t3 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t2 = _sh_ljs_param(frame, 1);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[76] /*src_seen*/, get_read_prop_cache(shUnit) + 1312);
  np3 = _sh_ljs_undefined();
  np0 = _sh_ljs_bool(locals.t4.raw == np3.raw);
  if(_sh_ljs_get_bool(np0)) goto L3;
  goto L1;

L1:
  ;
  locals.t0 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[52] /*size*/, get_read_prop_cache(shUnit) + 1313);
  np0 = _sh_ljs_double(0);
  np0 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t0, np0));
  locals.t5 = locals.t4;
  if(_sh_ljs_get_bool(np0)) goto L13;
  goto L2;

L2:
  ;
  frame[2] = _sh_ljs_param(frame, 2);
  frame[5] = _sh_ljs_load_from_env(locals.t3, 38);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t4;
  frame[1] = _sh_ljs_undefined();
  np0 = _sh_ljs_call(shr, frame, 3);
  _sh_leave(shr, &locals.head, frame);
  return np3;

L3:
  ;
  locals.t0 = _sh_ljs_load_from_env(locals.t3, 20);
  locals.t0 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 1314);
  locals.t1 = _sh_ljs_new_object_with_parent(shr, &locals.t0);
  locals.t0 = _sh_ljs_new_array(shr, 0);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[14] /*buf*/, &locals.t0, get_write_prop_cache(shUnit) + 476);
  np2 = _sh_ljs_double(0);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[47] /*start*/, &np2, get_write_prop_cache(shUnit) + 477);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[48] /*end*/, &np2, get_write_prop_cache(shUnit) + 478);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[48] /*end*/, get_read_prop_cache(shUnit) + 1315);
  locals.t0 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[47] /*start*/, get_read_prop_cache(shUnit) + 1316);
  locals.t0 = _sh_ljs_sub_rjs_inline(shr, &locals.t4, &locals.t0);
  np1 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t0));
  np4 = _sh_ljs_bool(_sh_ljs_get_double(np1) == _sh_ljs_get_double(np2));
  np0 = _sh_ljs_double(8);
  if(_sh_ljs_get_bool(np4)) goto L5;
  goto L4;

L4:
  ;
  frame[5] = _sh_ljs_load_from_env(locals.t3, 35);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = np1;
  np0 = _sh_ljs_call(shr, frame, 1);
  goto L5;
L5:
  ;
  // PhiInst
  np1 = _sh_ljs_bool(_sh_ljs_get_double(np0) >= _sh_ljs_get_double(np2));
  if(_sh_ljs_get_bool(np1)) goto L7;
  goto L6;

L6:
  ;
  locals.t0 = _sh_ljs_load_from_env(locals.t3, 0);
  locals.t4 = _sh_ljs_create_this(shr, &locals.t0, &locals.t0, get_read_prop_cache(shUnit) + 1317);
  frame[6] = locals.t0;
  frame[5] = locals.t0;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t0 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t0);

L7:
  ;
  np1 = _sh_ljs_double(1);
  np4 = _sh_ljs_bool(_sh_ljs_get_double(np0) <= _sh_ljs_get_double(np1));
  np6 = _sh_ljs_double(1);
  if(_sh_ljs_get_bool(np4)) goto L10;
  goto L8;

L8:
  ;
  np5 = _sh_ljs_double(1073741824);
  np4 = _sh_ljs_bool(_sh_ljs_get_double(np0) > _sh_ljs_get_double(np5));
  np6 = _sh_ljs_double(1073741824);
  if(_sh_ljs_get_bool(np4)) goto L10;
  goto L9;

L9:
  ;
  locals.t0 = _sh_ljs_get_global_object(shr);
  locals.t4 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[118] /*Math*/, get_read_prop_cache(shUnit) + 1318);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[128] /*clz32*/, get_read_prop_cache(shUnit) + 1319);
  np0 = _sh_ljs_double(_sh_ljs_get_double(np0) - _sh_ljs_get_double(np1));
  frame[3] = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np0)));
  frame[6] = _sh_ljs_undefined();
  frame[4] = locals.t4;
  locals.t0 = _sh_ljs_call(shr, frame, 1);
  np0 = _sh_ljs_sub_rjs_inline(shr, &locals.t0, &np1);
  np4 = _sh_ljs_double(2147483647);
  np0 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np0)));
  np0 = _sh_ljs_right_shift_rjs_inline(shr, &np4, &np0);
  np0 = _sh_ljs_double(_sh_ljs_get_double(np0) + _sh_ljs_get_double(np1));
  np6 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np0)));
  goto L10;
L10:
  ;
  // PhiInst
  locals.t0 = _sh_ljs_get_global_object(shr);
  locals.t6 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[118] /*Math*/, get_read_prop_cache(shUnit) + 1320);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[119] /*imul*/, get_read_prop_cache(shUnit) + 1321);
  np5 = _sh_ljs_double(16);
  np0 = _sh_ljs_double(_sh_ljs_get_double(np6) / _sh_ljs_get_double(np5));
  frame[3] = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np0)));
  frame[6] = _sh_ljs_undefined();
  frame[4] = locals.t6;
  frame[2] = _sh_ljs_double(13);
  locals.t4 = _sh_ljs_call(shr, frame, 2);
  np4 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t4));
  locals.t6 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[118] /*Math*/, get_read_prop_cache(shUnit) + 1322);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[119] /*imul*/, get_read_prop_cache(shUnit) + 1323);
  np0 = _sh_ljs_double(_sh_mod_double(_sh_ljs_get_double(np6), _sh_ljs_get_double(np5)));
  frame[3] = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np0)));
  frame[6] = _sh_ljs_undefined();
  frame[4] = locals.t6;
  frame[2] = _sh_ljs_double(13);
  locals.t4 = _sh_ljs_call(shr, frame, 2);
  np0 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t4));
  locals.t0 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[125] /*Array*/, get_read_prop_cache(shUnit) + 1324);
  locals.t4 = _sh_ljs_create_this(shr, &locals.t0, &locals.t0, get_read_prop_cache(shUnit) + 1325);
  frame[6] = locals.t0;
  frame[5] = locals.t0;
  frame[4] = locals.t4;
  frame[3] = np6;
  locals.t0 = _sh_ljs_call(shr, frame, 1);
  locals.t4 = _sh_ljs_is_object(locals.t0) ? locals.t0 : locals.t4;
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[129] /*fill*/, get_read_prop_cache(shUnit) + 1326);
  frame[6] = _sh_ljs_undefined();
  frame[4] = locals.t4;
  frame[3] = _sh_ljs_undefined();
  locals.t0 = _sh_ljs_call(shr, frame, 1);
  locals.t0 = _sh_ljs_load_from_env(locals.t3, 10);
  locals.t0 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 1327);
  locals.t0 = _sh_ljs_new_object_with_parent(shr, &locals.t0);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[51] /*entries*/, &locals.t4, get_write_prop_cache(shUnit) + 479);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[52] /*size*/, &np2, get_write_prop_cache(shUnit) + 480);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[53] /*capacity*/, &np6, get_write_prop_cache(shUnit) + 481);
  np6 = _sh_ljs_double(_sh_ljs_get_double(np6) - _sh_ljs_get_double(np1));
  np6 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np6)));
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[54] /*capacity_mask*/, &np6, get_write_prop_cache(shUnit) + 482);
  np0 = _sh_ljs_double(_sh_ljs_get_double(np0) / _sh_ljs_get_double(np5));
  np0 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np0)));
  np0 = _sh_ljs_double(_sh_ljs_get_double(np4) + _sh_ljs_get_double(np0));
  np0 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np0)));
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[55] /*grow_at*/, &np0, get_write_prop_cache(shUnit) + 483);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[56] /*head*/, &np3, get_write_prop_cache(shUnit) + 484);
  np0 = _sh_ljs_double(-1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t0, get_symbols(shUnit)[57] /*tail*/, &np0, get_write_prop_cache(shUnit) + 485);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[48] /*end*/, get_read_prop_cache(shUnit) + 1328);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[47] /*start*/, get_read_prop_cache(shUnit) + 1329);
  locals.t4 = _sh_ljs_sub_rjs_inline(shr, &locals.t6, &locals.t4);
  np0 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t4));
  np2 = _sh_ljs_double(0);
  goto L11;
L11:
  ;
  // PhiInst
  np4 = _sh_ljs_bool(_sh_ljs_get_double(np2) < _sh_ljs_get_double(np0));
  if(_sh_ljs_get_bool(np4)) goto L31;
  goto L12;

L12:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[76] /*src_seen*/, &locals.t0, get_write_prop_cache(shUnit) + 486);
  locals.t5 = locals.t0;
  goto L13;
L13:
  ;
  // PhiInst
  locals.t4 = _sh_ljs_param(frame, 3);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[75] /*src_proj*/, get_read_prop_cache(shUnit) + 1330);
  np6 = _sh_ljs_double(0);
  np8 = _sh_ljs_bool(locals.t6.raw == np3.raw);
  np5 = _sh_ljs_double(1);
  np7 = _sh_ljs_double(0);
  np4 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np8)) goto L25;
  goto L14;

L14:
  ;
  // PhiInst
  np8 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np7, &locals.t4));
  if(_sh_ljs_get_bool(np8)) goto L16;
  goto L15;

L15:
  ;
  _sh_leave(shr, &locals.head, frame);
  return np3;

L16:
  ;
  np8 = _sh_ljs_bool(_sh_ljs_get_double(np7) < _sh_ljs_get_double(np6));
  if(_sh_ljs_get_bool(np8)) goto L24;
  goto L17;

L17:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1331);
  np9 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &np7, &locals.t7));
  if(_sh_ljs_get_bool(np9)) goto L24;
  goto L18;

L18:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1332);
  locals.t7 = _sh_ljs_get_by_val_rjs(shr,&locals.t7, &np7);
  np9 = _sh_ljs_bool(locals.t7.raw == np3.raw);
  if(_sh_ljs_get_bool(np9)) goto L19;
  goto L22;

L19:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[73] /*src_id*/, get_read_prop_cache(shUnit) + 1333);
  if(_sh_ljs_get_bool(np8)) goto L23;
  goto L20;

L20:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1334);
  np8 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &np7, &locals.t8));
  if(_sh_ljs_get_bool(np8)) goto L23;
  goto L21;

L21:
  ;
  frame[5] = _sh_ljs_load_from_env(locals.t3, 38);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1335);
  frame[2] = _sh_ljs_get_by_val_rjs(shr,&locals.t7, &np7);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t5;
  frame[1] = _sh_ljs_undefined();
  np8 = _sh_ljs_call(shr, frame, 3);
  goto L22;
L22:
  ;
  np8 = _sh_ljs_double(_sh_ljs_get_double(np7) + _sh_ljs_get_double(np5));
  np7 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np8)));
  goto L14;
L23:
  ;
  locals.t6 = _sh_ljs_load_from_env(locals.t3, 0);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t6, &locals.t6, get_read_prop_cache(shUnit) + 1336);
  frame[6] = locals.t6;
  frame[5] = locals.t6;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t6 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t6);

L24:
  ;
  locals.t6 = _sh_ljs_load_from_env(locals.t3, 0);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t6, &locals.t6, get_read_prop_cache(shUnit) + 1337);
  frame[6] = locals.t6;
  frame[5] = locals.t6;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t6 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t6);

L25:
  ;
  // PhiInst
  np7 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np4, &locals.t4));
  if(_sh_ljs_get_bool(np7)) goto L27;
  goto L26;

L26:
  ;
  _sh_leave(shr, &locals.head, frame);
  return np3;

L27:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[73] /*src_id*/, get_read_prop_cache(shUnit) + 1338);
  np7 = _sh_ljs_bool(_sh_ljs_get_double(np4) < _sh_ljs_get_double(np6));
  if(_sh_ljs_get_bool(np7)) goto L30;
  goto L28;

L28:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1339);
  np7 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &np4, &locals.t7));
  if(_sh_ljs_get_bool(np7)) goto L30;
  goto L29;

L29:
  ;
  frame[5] = _sh_ljs_load_from_env(locals.t3, 38);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1340);
  frame[2] = _sh_ljs_get_by_val_rjs(shr,&locals.t6, &np4);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t5;
  frame[1] = _sh_ljs_undefined();
  np7 = _sh_ljs_call(shr, frame, 3);
  np7 = _sh_ljs_double(_sh_ljs_get_double(np4) + _sh_ljs_get_double(np5));
  np4 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np7)));
  goto L25;
L30:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t3, 0);
  locals.t5 = _sh_ljs_create_this(shr, &locals.t4, &locals.t4, get_read_prop_cache(shUnit) + 1341);
  frame[6] = locals.t4;
  frame[5] = locals.t4;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t4);

L31:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1342);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[47] /*start*/, get_read_prop_cache(shUnit) + 1343);
  locals.t5 = _sh_ljs_add_rjs_inline(shr, &locals.t5, &np2);
  np4 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t5));
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &np4);
  frame[5] = _sh_ljs_load_from_env(locals.t3, 38);
  frame[2] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[8] /*_0*/, get_read_prop_cache(shUnit) + 1344);
  frame[1] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[9] /*_1*/, get_read_prop_cache(shUnit) + 1345);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t0;
  np4 = _sh_ljs_call(shr, frame, 3);
  np4 = _sh_ljs_double(_sh_ljs_get_double(np2) + _sh_ljs_get_double(np1));
  np2 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np4)));
  goto L11;}
// examples/reactive_exp/reactive_core_nobigint.js:3562:1
static SHLegacyValue _58__M0MP38opraying8reactive16ReactiveTopology8Topology16swap__src__slots(SHRuntime *shr) {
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
    SHLegacyValue t11;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 10);
  locals.head.count =12;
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
  locals.t11 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();
  SHLegacyValue np1 = _sh_ljs_undefined();
  SHLegacyValue np2 = _sh_ljs_undefined();

L0:
  ;
  locals.t7 = _sh_ljs_param(frame, 3);
  locals.t3 = _sh_ljs_param(frame, 4);
  np0 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t7, locals.t3));
  if(_sh_ljs_get_bool(np0)) goto L55;
  goto L1;

L1:
  ;
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t1 = _sh_ljs_param(frame, 1);
  locals.t4 = _sh_ljs_param(frame, 2);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1346);
  np1 = _sh_ljs_double(0);
  np0 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t4, &np1));
  if(_sh_ljs_get_bool(np0)) goto L54;
  goto L2;

L2:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1347);
  np0 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t4, &locals.t5));
  if(_sh_ljs_get_bool(np0)) goto L54;
  goto L3;

L3:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1348);
  locals.t5 = _sh_ljs_get_by_val_rjs(shr,&locals.t2, &locals.t4);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[73] /*src_id*/, get_read_prop_cache(shUnit) + 1349);
  np0 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t7, &np1));
  if(_sh_ljs_get_bool(np0)) goto L53;
  goto L4;

L4:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1350);
  np0 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t7, &locals.t4));
  if(_sh_ljs_get_bool(np0)) goto L53;
  goto L5;

L5:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1351);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t2, &locals.t7);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[74] /*src_slot*/, get_read_prop_cache(shUnit) + 1352);
  np0 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t7, &np1));
  if(_sh_ljs_get_bool(np0)) goto L52;
  goto L6;

L6:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1353);
  np0 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t7, &locals.t6));
  if(_sh_ljs_get_bool(np0)) goto L52;
  goto L7;

L7:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1354);
  locals.t2 = _sh_ljs_get_by_val_rjs(shr,&locals.t2, &locals.t7);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[73] /*src_id*/, get_read_prop_cache(shUnit) + 1355);
  np0 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t3, &np1));
  if(_sh_ljs_get_bool(np0)) goto L51;
  goto L8;

L8:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1356);
  np0 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t3, &locals.t8));
  if(_sh_ljs_get_bool(np0)) goto L51;
  goto L9;

L9:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1357);
  locals.t8 = _sh_ljs_get_by_val_rjs(shr,&locals.t6, &locals.t3);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[74] /*src_slot*/, get_read_prop_cache(shUnit) + 1358);
  np0 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t3, &np1));
  if(_sh_ljs_get_bool(np0)) goto L50;
  goto L10;

L10:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1359);
  np0 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t3, &locals.t9));
  if(_sh_ljs_get_bool(np0)) goto L50;
  goto L11;

L11:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1360);
  locals.t6 = _sh_ljs_get_by_val_rjs(shr,&locals.t6, &locals.t3);
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[73] /*src_id*/, get_read_prop_cache(shUnit) + 1361);
  np0 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t7, &np1));
  if(_sh_ljs_get_bool(np0)) goto L49;
  goto L12;

L12:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1362);
  np0 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t7, &locals.t10));
  if(_sh_ljs_get_bool(np0)) goto L49;
  goto L13;

L13:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1363);
  _sh_ljs_put_by_val_loose_rjs(shr,&locals.t9, &locals.t7, &locals.t8);
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[74] /*src_slot*/, get_read_prop_cache(shUnit) + 1364);
  np0 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t7, &np1));
  if(_sh_ljs_get_bool(np0)) goto L48;
  goto L14;

L14:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1365);
  np0 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t7, &locals.t10));
  if(_sh_ljs_get_bool(np0)) goto L48;
  goto L15;

L15:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1366);
  _sh_ljs_put_by_val_loose_rjs(shr,&locals.t9, &locals.t7, &locals.t6);
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[73] /*src_id*/, get_read_prop_cache(shUnit) + 1367);
  np0 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t3, &np1));
  if(_sh_ljs_get_bool(np0)) goto L47;
  goto L16;

L16:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1368);
  np0 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t3, &locals.t10));
  if(_sh_ljs_get_bool(np0)) goto L47;
  goto L17;

L17:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1369);
  _sh_ljs_put_by_val_loose_rjs(shr,&locals.t9, &locals.t3, &locals.t4);
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[74] /*src_slot*/, get_read_prop_cache(shUnit) + 1370);
  np0 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t3, &np1));
  if(_sh_ljs_get_bool(np0)) goto L46;
  goto L18;

L18:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1371);
  np0 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t3, &locals.t10));
  if(_sh_ljs_get_bool(np0)) goto L46;
  goto L19;

L19:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1372);
  _sh_ljs_put_by_val_loose_rjs(shr,&locals.t9, &locals.t3, &locals.t2);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[75] /*src_proj*/, get_read_prop_cache(shUnit) + 1373);
  np0 = _sh_ljs_undefined();
  np2 = _sh_ljs_bool(locals.t5.raw == np0.raw);
  if(_sh_ljs_get_bool(np2)) goto L33;
  goto L20;

L20:
  ;
  np2 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t7, &np1));
  if(_sh_ljs_get_bool(np2)) goto L32;
  goto L21;

L21:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1374);
  np2 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t7, &locals.t9));
  if(_sh_ljs_get_bool(np2)) goto L32;
  goto L22;

L22:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1375);
  locals.t9 = _sh_ljs_get_by_val_rjs(shr,&locals.t9, &locals.t7);
  np2 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t3, &np1));
  if(_sh_ljs_get_bool(np2)) goto L31;
  goto L23;

L23:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1376);
  np2 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t3, &locals.t10));
  if(_sh_ljs_get_bool(np2)) goto L31;
  goto L24;

L24:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1377);
  locals.t11 = _sh_ljs_get_by_val_rjs(shr,&locals.t10, &locals.t3);
  np2 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t7, &np1));
  if(_sh_ljs_get_bool(np2)) goto L30;
  goto L25;

L25:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1378);
  np2 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t7, &locals.t10));
  if(_sh_ljs_get_bool(np2)) goto L30;
  goto L26;

L26:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1379);
  _sh_ljs_put_by_val_loose_rjs(shr,&locals.t10, &locals.t7, &locals.t11);
  np2 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t3, &np1));
  if(_sh_ljs_get_bool(np2)) goto L29;
  goto L27;

L27:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1380);
  np2 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t3, &locals.t10));
  if(_sh_ljs_get_bool(np2)) goto L29;
  goto L28;

L28:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1381);
  _sh_ljs_put_by_val_loose_rjs(shr,&locals.t5, &locals.t3, &locals.t9);
  goto L33;
L29:
  ;
  locals.t5 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t9 = _sh_ljs_create_this(shr, &locals.t5, &locals.t5, get_read_prop_cache(shUnit) + 1382);
  frame[4] = locals.t5;
  frame[3] = locals.t5;
  frame[2] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t5);

L30:
  ;
  locals.t5 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t9 = _sh_ljs_create_this(shr, &locals.t5, &locals.t5, get_read_prop_cache(shUnit) + 1383);
  frame[4] = locals.t5;
  frame[3] = locals.t5;
  frame[2] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t5);

L31:
  ;
  locals.t5 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t9 = _sh_ljs_create_this(shr, &locals.t5, &locals.t5, get_read_prop_cache(shUnit) + 1384);
  frame[4] = locals.t5;
  frame[3] = locals.t5;
  frame[2] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t5);

L32:
  ;
  locals.t5 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t9 = _sh_ljs_create_this(shr, &locals.t5, &locals.t5, get_read_prop_cache(shUnit) + 1385);
  frame[4] = locals.t5;
  frame[3] = locals.t5;
  frame[2] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t5);

L33:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1386);
  np2 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t8, &np1));
  if(_sh_ljs_get_bool(np2)) goto L45;
  goto L34;

L34:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1387);
  np2 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t8, &locals.t9));
  if(_sh_ljs_get_bool(np2)) goto L45;
  goto L35;

L35:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1388);
  locals.t5 = _sh_ljs_get_by_val_rjs(shr,&locals.t5, &locals.t8);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[78] /*obs_slot*/, get_read_prop_cache(shUnit) + 1389);
  np2 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t6, &np1));
  if(_sh_ljs_get_bool(np2)) goto L44;
  goto L36;

L36:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1390);
  np2 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t6, &locals.t8));
  if(_sh_ljs_get_bool(np2)) goto L44;
  goto L37;

L37:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1391);
  _sh_ljs_put_by_val_loose_rjs(shr,&locals.t5, &locals.t6, &locals.t7);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1392);
  np2 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t4, &np1));
  if(_sh_ljs_get_bool(np2)) goto L43;
  goto L38;

L38:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1393);
  np2 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t4, &locals.t5));
  if(_sh_ljs_get_bool(np2)) goto L43;
  goto L39;

L39:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1394);
  locals.t1 = _sh_ljs_get_by_val_rjs(shr,&locals.t1, &locals.t4);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[78] /*obs_slot*/, get_read_prop_cache(shUnit) + 1395);
  np1 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np1));
  if(_sh_ljs_get_bool(np1)) goto L42;
  goto L40;

L40:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1396);
  np1 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t4));
  if(_sh_ljs_get_bool(np1)) goto L42;
  goto L41;

L41:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1397);
  _sh_ljs_put_by_val_loose_rjs(shr,&locals.t1, &locals.t2, &locals.t3);
  _sh_leave(shr, &locals.head, frame);
  return np0;

L42:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1398);
  frame[4] = locals.t1;
  frame[3] = locals.t1;
  frame[2] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L43:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1399);
  frame[4] = locals.t1;
  frame[3] = locals.t1;
  frame[2] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L44:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1400);
  frame[4] = locals.t1;
  frame[3] = locals.t1;
  frame[2] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L45:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1401);
  frame[4] = locals.t1;
  frame[3] = locals.t1;
  frame[2] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L46:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1402);
  frame[4] = locals.t1;
  frame[3] = locals.t1;
  frame[2] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L47:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1403);
  frame[4] = locals.t1;
  frame[3] = locals.t1;
  frame[2] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L48:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1404);
  frame[4] = locals.t1;
  frame[3] = locals.t1;
  frame[2] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L49:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1405);
  frame[4] = locals.t1;
  frame[3] = locals.t1;
  frame[2] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L50:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1406);
  frame[4] = locals.t1;
  frame[3] = locals.t1;
  frame[2] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L51:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1407);
  frame[4] = locals.t1;
  frame[3] = locals.t1;
  frame[2] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L52:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1408);
  frame[4] = locals.t1;
  frame[3] = locals.t1;
  frame[2] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L53:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1409);
  frame[4] = locals.t1;
  frame[3] = locals.t1;
  frame[2] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L54:
  ;
  locals.t0 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t1 = _sh_ljs_create_this(shr, &locals.t0, &locals.t0, get_read_prop_cache(shUnit) + 1410);
  frame[4] = locals.t0;
  frame[3] = locals.t0;
  frame[2] = _sh_ljs_undefined();
  frame[1] = _sh_ljs_undefined();
  locals.t0 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t0);

L55:
  ;
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:4021:1
static SHLegacyValue _59__M0MP38opraying8reactive16ReactiveTopology8Topology11with__ownerGuE(SHRuntime *shr) {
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
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 12);
  locals.head.count =8;
  SHUnit *shUnit = shr->units[unit_index];
  locals.t0 = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_undefined();
  locals.t2 = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_undefined();
  locals.t6 = _sh_ljs_undefined();
  locals.t7 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();
  SHLegacyValue np1 = _sh_ljs_undefined();
  SHLegacyValue np2 = _sh_ljs_undefined();
  SHLegacyValue np3 = _sh_ljs_undefined();

L0:
  ;
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t2 = _sh_ljs_param(frame, 1);
  locals.t3 = _sh_ljs_param(frame, 2);
  np1 = _sh_ljs_double(0);
  np0 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t3, &np1));
  if(_sh_ljs_get_bool(np0)) goto L1;
  goto L8;

L1:
  ;
  np3 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t3, &np1));
  np0 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np3)) goto L2;
  goto L7;

L2:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1411);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1412);
  np3 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t3, &locals.t1));
  np2 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np3)) goto L3;
  goto L6;

L3:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1413);
  np3 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t3, &np1));
  if(_sh_ljs_get_bool(np3)) goto L24;
  goto L4;

L4:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1414);
  np3 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t3, &locals.t4));
  if(_sh_ljs_get_bool(np3)) goto L24;
  goto L5;

L5:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1415);
  locals.t1 = _sh_ljs_get_by_val_rjs(shr,&locals.t1, &locals.t3);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[86] /*disposed*/, get_read_prop_cache(shUnit) + 1416);
  np2 = _sh_ljs_bool(!_sh_ljs_to_boolean(locals.t1));
  goto L6;
L6:
  ;
  // PhiInst
  np0 = np2;
  goto L7;
L7:
  ;
  // PhiInst
  locals.t1 = _sh_ljs_double(-3);
  if(_sh_ljs_get_bool(np0)) goto L8;
  goto L9;

L8:
  ;
  locals.t1 = locals.t3;
  goto L9;
L9:
  ;
  // PhiInst
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[19] /*owner*/, get_read_prop_cache(shUnit) + 1417);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[19] /*owner*/, &locals.t1, get_write_prop_cache(shUnit) + 487);
  np0 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t3, &np1));
  locals.t1 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np0)) goto L10;
  goto L13;

L10:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1418);
  np0 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t3, &np1));
  if(_sh_ljs_get_bool(np0)) goto L23;
  goto L11;

L11:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1419);
  np0 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t3, &locals.t5));
  if(_sh_ljs_get_bool(np0)) goto L23;
  goto L12;

L12:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1420);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &locals.t3);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[65] /*generation*/, get_read_prop_cache(shUnit) + 1421);
  goto L13;
L13:
  ;
  // PhiInst
  frame[1] = _sh_ljs_param(frame, 3);
  locals.t5 = _sh_ljs_load_from_env(locals.t0, 16);
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 1422);
  locals.t5 = _sh_ljs_new_object_with_parent(shr, &locals.t5);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t5, get_symbols(shUnit)[91] /*id*/, &locals.t3, get_write_prop_cache(shUnit) + 488);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t5, get_symbols(shUnit)[65] /*generation*/, &locals.t1, get_write_prop_cache(shUnit) + 489);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[18] /*listener*/, get_read_prop_cache(shUnit) + 1423);
  np0 = _sh_ljs_double(-1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[18] /*listener*/, &np0, get_write_prop_cache(shUnit) + 490);
  frame[5] = _sh_ljs_load_from_env(locals.t0, 46);
  frame[2] = _sh_ljs_bool(true);
  np0 = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t2;
  locals.t3 = _sh_ljs_call(shr, frame, 3);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[91] /*id*/, get_read_prop_cache(shUnit) + 1424);
  np2 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t3, &np1));
  if(_sh_ljs_get_bool(np2)) goto L15;
  goto L14;

L14:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[91] /*id*/, get_read_prop_cache(shUnit) + 1425);
  goto L21;
L15:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1426);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[91] /*id*/, get_read_prop_cache(shUnit) + 1427);
  np1 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t6, &np1));
  if(_sh_ljs_get_bool(np1)) goto L22;
  goto L16;

L16:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1428);
  np1 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t6, &locals.t7));
  if(_sh_ljs_get_bool(np1)) goto L22;
  goto L17;

L17:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1429);
  locals.t6 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &locals.t6);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[65] /*generation*/, get_read_prop_cache(shUnit) + 1430);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[65] /*generation*/, get_read_prop_cache(shUnit) + 1431);
  np2 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t7, locals.t4));
  locals.t4 = _sh_ljs_double(-3);
  if(_sh_ljs_get_bool(np2)) goto L18;
  goto L20;

L18:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[86] /*disposed*/, get_read_prop_cache(shUnit) + 1432);
  locals.t4 = _sh_ljs_double(-3);
  if(_sh_ljs_to_boolean(locals.t6)) goto L20;
  goto L19;

L19:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[91] /*id*/, get_read_prop_cache(shUnit) + 1433);
  goto L20;
L20:
  ;
  // PhiInst
  locals.t3 = locals.t4;
  goto L21;
L21:
  ;
  // PhiInst
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[19] /*owner*/, &locals.t3, get_write_prop_cache(shUnit) + 491);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[18] /*listener*/, &locals.t1, get_write_prop_cache(shUnit) + 492);
  _sh_leave(shr, &locals.head, frame);
  return np0;

L22:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1434);
  frame[6] = locals.t1;
  frame[5] = locals.t1;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L23:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1435);
  frame[6] = locals.t1;
  frame[5] = locals.t1;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L24:
  ;
  locals.t0 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t1 = _sh_ljs_create_this(shr, &locals.t0, &locals.t0, get_read_prop_cache(shUnit) + 1436);
  frame[6] = locals.t0;
  frame[5] = locals.t0;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t0 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t0);
}
// examples/reactive_exp/reactive_core_nobigint.js:5:1
static SHLegacyValue _60__PanicError(SHRuntime *shr) {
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
  if (_sh_ljs_is_undefined(frame[-6]))
    _sh_throw_type_error_ascii(shr, "Class constructor invoked without new");

L0:
  ;
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t0 = _sh_ljs_load_from_env(locals.t0, 56);
  locals.t2 = _sh_ljs_load_parent_no_traps(shr, locals.t0);
  locals.t1 = frame[-6];
  frame[2] = _sh_ljs_create_this(shr, &locals.t2, &locals.t1, get_read_prop_cache(shUnit) + 1437);
  // ImplicitMovInst
  // ImplicitMovInst
  // ImplicitMovInst
  frame[3] = locals.t2;
  frame[1] = locals.t1;
  locals.t0 = _sh_ljs_call_builtin(shr, frame, 3, 69);
  _sh_leave(shr, &locals.head, frame);
  return locals.t0;
}
// examples/reactive_exp/reactive_core_nobigint.js:12:28
static SHLegacyValue _61__M0FPB12random__seed(SHRuntime *shr) {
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
  if (!_sh_ljs_is_undefined(frame[-6]))
    _sh_throw_type_error_ascii(shr, "Function is not a constructor");

  SHJmpBuf jmpBuf;
  volatile uint32_t tryState = 0;
  if (__builtin_expect(_sh_try(shr, &jmpBuf), 0) != 0) goto L_catch;

L0:
  ;
  locals.t0 = _sh_ljs_get_global_object(shr);
  locals.t1 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[43] /*globalThis*/, get_read_prop_cache(shUnit) + 1438);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[132] /*crypto*/, get_read_prop_cache(shUnit) + 1439);
  locals.t1 = _sh_ljs_null();
  locals.t1 = _sh_ljs_bool(!_sh_ljs_equal_rjs_inline(shr, &locals.t4, &locals.t1));
  if(_sh_ljs_get_bool(locals.t1)) goto L1;
  goto L6;

L1:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[133] /*getRandomValues*/, get_read_prop_cache(shUnit) + 1440);
  locals.t1 = _sh_ljs_bool(_sh_ljs_typeof_is(locals.t1, 128));
  if(_sh_ljs_get_bool(locals.t1)) goto L2;
  goto L6;

L2:
  ;
  tryState = 1;
  goto L3;

L3:
  ;
  locals.t3 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[134] /*Uint32Array*/, get_read_prop_cache(shUnit) + 1441);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t3, &locals.t3, get_read_prop_cache(shUnit) + 1442);
  frame[1] = _sh_ljs_double(1);
  frame[4] = locals.t3;
  frame[3] = locals.t3;
  frame[2] = locals.t2;
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  locals.t1 = _sh_ljs_is_object(locals.t1) ? locals.t1 : locals.t2;
  frame[3] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[133] /*getRandomValues*/, get_read_prop_cache(shUnit) + 1443);
  locals.t2 = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[2] = locals.t4;
  frame[1] = locals.t1;
  locals.t2 = _sh_ljs_call(shr, frame, 1);
  locals.t1 = _sh_ljs_get_by_index_rjs(shr,&locals.t1, 0);
  locals.t1 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t1));
  tryState = 0;
  goto L4;

L4:
  ;
  _sh_end_try(shr, &jmpBuf);
  _sh_leave(shr, &locals.head, frame);
  return locals.t1;

L5:
  ;
  tryState = 0;
  locals.t1 = _sh_get_clear_thrown_value(shr);
  goto L6;
L6:
  ;
  locals.t3 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[118] /*Math*/, get_read_prop_cache(shUnit) + 1444);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[135] /*floor*/, get_read_prop_cache(shUnit) + 1445);
  locals.t4 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[118] /*Math*/, get_read_prop_cache(shUnit) + 1446);
  frame[3] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[136] /*random*/, get_read_prop_cache(shUnit) + 1447);
  locals.t1 = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[2] = locals.t4;
  locals.t4 = _sh_ljs_call(shr, frame, 0);
  locals.t0 = _sh_ljs_double(((struct HermesValueBase){.raw = 4751297606875873280u}).f64);
  frame[1] = _sh_ljs_mul_rjs_inline(shr, &locals.t4, &locals.t0);
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t2;
  frame[2] = locals.t3;
  locals.t0 = _sh_ljs_call(shr, frame, 1);
  locals.t0 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t0));
  _sh_end_try(shr, &jmpBuf);
  _sh_leave(shr, &locals.head, frame);
  return locals.t0;

L_catch:
  if (tryState == 0) {
    _sh_end_try(shr, &jmpBuf);
    _sh_throw_current(shr);
  }
  _sh_catch_no_pop(shr, (SHLocals*)&locals, frame, 10);

  switch (tryState) {
    default:
      abort();
    case 1:
      goto L5;
  }
}
// examples/reactive_exp/reactive_core_nobigint.js:30:35
static SHLegacyValue _62__M0FPB19int__to__string__js(SHRuntime *shr) {
  struct {
    SHLocals head;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 1);
  locals.head.count =0;
  SHUnit *shUnit = shr->units[unit_index];
  if (!_sh_ljs_is_undefined(frame[-6]))
    _sh_throw_type_error_ascii(shr, "Function is not a constructor");

L0:
  ;
  _sh_unreachable();
}
// examples/reactive_exp/reactive_core_nobigint.js:33:37
static SHLegacyValue _63__M0FPB21int64__to__string__js(SHRuntime *shr) {
  struct {
    SHLocals head;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 1);
  locals.head.count =0;
  SHUnit *shUnit = shr->units[unit_index];
  if (!_sh_ljs_is_undefined(frame[-6]))
    _sh_throw_type_error_ascii(shr, "Function is not a constructor");

L0:
  ;
  _sh_unreachable();
}
// examples/reactive_exp/reactive_core_nobigint.js:209:69
static SHLegacyValue _64__M0FP44holt6engine3ops11js__prelude24js__call__reactive__host(SHRuntime *shr) {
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
  if (!_sh_ljs_is_undefined(frame[-6]))
    _sh_throw_type_error_ascii(shr, "Function is not a constructor");

  SHJmpBuf jmpBuf;
  volatile uint32_t tryState = 0;
  if (__builtin_expect(_sh_try(shr, &jmpBuf), 0) != 0) goto L_catch;

L0:
  ;
  locals.t0 = _sh_ljs_get_global_object(shr);
  locals.t0 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[43] /*globalThis*/, get_read_prop_cache(shUnit) + 1448);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[137] /*__holtReactiveHost*/, get_read_prop_cache(shUnit) + 1449);
  locals.t0 = _sh_ljs_bool(_sh_ljs_typeof_is(locals.t3, 383));
  if(_sh_ljs_get_bool(locals.t0)) goto L7;
  goto L1;

L1:
  ;
  tryState = 1;
  goto L2;

L2:
  ;
  frame[2] = _sh_ljs_param(frame, 1);
  frame[1] = _sh_ljs_param(frame, 2);
  locals.t0 = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  frame[4] = locals.t3;
  frame[3] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 2);
  locals.t2 = _sh_ljs_bool(_sh_ljs_typeof_is(locals.t1, 32));
  locals.t0 = _sh_ljs_double(2);
  if(_sh_ljs_get_bool(locals.t2)) goto L3;
  goto L4;

L3:
  ;
  locals.t0 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t1));
  goto L4;
L4:
  ;
  // PhiInst
  tryState = 0;
  goto L5;

L5:
  ;
  _sh_end_try(shr, &jmpBuf);
  _sh_leave(shr, &locals.head, frame);
  return locals.t0;

L6:
  ;
  tryState = 0;
  locals.t0 = _sh_get_clear_thrown_value(shr);
  locals.t0 = _sh_ljs_double(2);
  _sh_end_try(shr, &jmpBuf);
  _sh_leave(shr, &locals.head, frame);
  return locals.t0;

L7:
  ;
  locals.t0 = _sh_ljs_double(2);
  _sh_end_try(shr, &jmpBuf);
  _sh_leave(shr, &locals.head, frame);
  return locals.t0;

L_catch:
  if (tryState == 0) {
    _sh_end_try(shr, &jmpBuf);
    _sh_throw_current(shr);
  }
  _sh_catch_no_pop(shr, (SHLocals*)&locals, frame, 11);

  switch (tryState) {
    default:
      abort();
    case 1:
      goto L6;
  }
}
// examples/reactive_exp/reactive_core_nobigint.js:790:30
static SHLegacyValue _65__2_(SHRuntime *shr) {
  struct {
    SHLocals head;
    SHLegacyValue t0;
    SHLegacyValue t1;
    SHLegacyValue t2;
    SHLegacyValue t3;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 1);
  locals.head.count =4;
  SHUnit *shUnit = shr->units[unit_index];
  locals.t0 = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_undefined();
  locals.t2 = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();
  if (!_sh_ljs_is_undefined(frame[-6]))
    _sh_throw_type_error_ascii(shr, "Function is not a constructor");

L0:
  ;
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t1 = _sh_ljs_load_from_env(locals.t0, 1);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 1450);
  np0 = _sh_ljs_load_from_env(locals.t0, 2);
  np0 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np0));
  if(_sh_ljs_get_bool(np0)) goto L2;
  goto L1;

L1:
  ;
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;

L2:
  ;
  locals.t2 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t0 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1451);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[47] /*start*/, get_read_prop_cache(shUnit) + 1452);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 1453);
  locals.t2 = _sh_ljs_add_rjs_inline(shr, &locals.t3, &locals.t2);
  np0 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t2));
  locals.t0 = _sh_ljs_get_by_val_rjs(shr,&locals.t0, &np0);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 1454);
  np0 = _sh_ljs_double(1);
  locals.t2 = _sh_ljs_add_rjs_inline(shr, &locals.t2, &np0);
  np0 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t2));
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[45] /*val*/, &np0, get_write_prop_cache(shUnit) + 493);
  _sh_leave(shr, &locals.head, frame);
  return locals.t0;
}
// examples/reactive_exp/reactive_core_nobigint.js:2907:95
static SHLegacyValue _66__3_(SHRuntime *shr) {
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
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 12);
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
  if (!_sh_ljs_is_undefined(frame[-6]))
    _sh_throw_type_error_ascii(shr, "Function is not a constructor");

L0:
  ;
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t2 = _sh_ljs_get_env(shr, locals.t0, 1);
  locals.t5 = _sh_ljs_load_from_env(locals.t2, 2);
  np0 = _sh_ljs_double(0);
  np0 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t5, &np0));
  if(_sh_ljs_get_bool(np0)) goto L3;
  goto L1;

L1:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t2, 1);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1455);
  np0 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t5, &locals.t3));
  if(_sh_ljs_get_bool(np0)) goto L3;
  goto L2;

L2:
  ;
  locals.t3 = _sh_ljs_get_env(shr, locals.t0, 2);
  frame[5] = _sh_ljs_load_from_env(locals.t3, 49);
  frame[3] = _sh_ljs_load_from_env(locals.t2, 0);
  frame[2] = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1456);
  frame[1] = _sh_ljs_get_by_val_rjs(shr,&locals.t1, &locals.t5);
  np0 = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  np1 = _sh_ljs_call(shr, frame, 3);
  _sh_leave(shr, &locals.head, frame);
  return np0;

L3:
  ;
  locals.t0 = _sh_ljs_get_env(shr, locals.t0, 2);
  locals.t0 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t1 = _sh_ljs_create_this(shr, &locals.t0, &locals.t0, get_read_prop_cache(shUnit) + 1457);
  frame[6] = locals.t0;
  frame[5] = locals.t0;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t0 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t0);
}
// examples/reactive_exp/reactive_core_nobigint.js:3178:85
static SHLegacyValue _67__4_(SHRuntime *shr) {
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
    SHLegacyValue t11;
    SHLegacyValue t12;
    SHLegacyValue t13;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 11);
  locals.head.count =14;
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
  locals.t11 = _sh_ljs_undefined();
  locals.t12 = _sh_ljs_undefined();
  locals.t13 = _sh_ljs_undefined();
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
  if (!_sh_ljs_is_undefined(frame[-6]))
    _sh_throw_type_error_ascii(shr, "Function is not a constructor");

L0:
  ;
  locals.t8 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  np10 = _sh_ljs_double(0);
  np9 = _sh_ljs_double(1);
  locals.t0 = _sh_ljs_get_env(shr, locals.t8, 1);
  np0 = _sh_ljs_undefined();
  np6 = _sh_ljs_double(4);
  np5 = _sh_ljs_double(3);
  np4 = _sh_ljs_double(2);
  np3 = _sh_ljs_double(((struct HermesValueBase){.raw = 4845873199050653695u}).f64);
  np1 = _sh_ljs_double(0);
  goto L1;
L1:
  ;
  // PhiInst
  locals.t7 = _sh_ljs_load_from_env(locals.t8, 0);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1458);
  locals.t2 = _sh_ljs_load_from_env(locals.t8, 1);
  np2 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np10));
  if(_sh_ljs_get_bool(np2)) goto L121;
  goto L2;

L2:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1459);
  np2 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t3));
  if(_sh_ljs_get_bool(np2)) goto L121;
  goto L3;

L3:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1460);
  locals.t1 = _sh_ljs_get_by_val_rjs(shr,&locals.t1, &locals.t2);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[77] /*obs_id*/, get_read_prop_cache(shUnit) + 1461);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1462);
  np2 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np1, &locals.t1));
  if(_sh_ljs_get_bool(np2)) goto L5;
  goto L4;

L4:
  ;
  _sh_leave(shr, &locals.head, frame);
  return np0;

L5:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1463);
  np2 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np10));
  if(_sh_ljs_get_bool(np2)) goto L120;
  goto L6;

L6:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1464);
  np2 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t3));
  if(_sh_ljs_get_bool(np2)) goto L120;
  goto L7;

L7:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1465);
  locals.t1 = _sh_ljs_get_by_val_rjs(shr,&locals.t1, &locals.t2);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[77] /*obs_id*/, get_read_prop_cache(shUnit) + 1466);
  np2 = _sh_ljs_bool(_sh_ljs_get_double(np1) < _sh_ljs_get_double(np10));
  if(_sh_ljs_get_bool(np2)) goto L119;
  goto L8;

L8:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1467);
  np11 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &np1, &locals.t3));
  if(_sh_ljs_get_bool(np11)) goto L119;
  goto L9;

L9:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1468);
  locals.t2 = _sh_ljs_get_by_val_rjs(shr,&locals.t2, &np1);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[78] /*obs_slot*/, get_read_prop_cache(shUnit) + 1469);
  if(_sh_ljs_get_bool(np2)) goto L118;
  goto L10;

L10:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1470);
  np11 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &np1, &locals.t4));
  if(_sh_ljs_get_bool(np11)) goto L118;
  goto L11;

L11:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1471);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t3, &np1);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[79] /*obs_proj*/, get_read_prop_cache(shUnit) + 1472);
  np11 = _sh_ljs_bool(locals.t3.raw == np0.raw);
  locals.t1 = _sh_ljs_undefined();
  if(_sh_ljs_get_bool(np11)) goto L16;
  goto L12;

L12:
  ;
  if(_sh_ljs_get_bool(np2)) goto L15;
  goto L13;

L13:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1473);
  np2 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &np1, &locals.t5));
  if(_sh_ljs_get_bool(np2)) goto L15;
  goto L14;

L14:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1474);
  locals.t1 = _sh_ljs_get_by_val_rjs(shr,&locals.t3, &np1);
  goto L16;
L15:
  ;
  locals.t3 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t5 = _sh_ljs_create_this(shr, &locals.t3, &locals.t3, get_read_prop_cache(shUnit) + 1475);
  frame[5] = locals.t3;
  frame[4] = locals.t3;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t3);

L16:
  ;
  // PhiInst
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1476);
  np2 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np10));
  if(_sh_ljs_get_bool(np2)) goto L117;
  goto L17;

L17:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1477);
  np2 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t5));
  if(_sh_ljs_get_bool(np2)) goto L117;
  goto L18;

L18:
  ;
  np2 = _sh_ljs_double(_sh_ljs_get_double(np1) + _sh_ljs_get_double(np9));
  np2 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np2)));
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1478);
  locals.t6 = _sh_ljs_get_by_val_rjs(shr,&locals.t3, &locals.t2);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[86] /*disposed*/, get_read_prop_cache(shUnit) + 1479);
  np1 = np2;
  if(_sh_ljs_to_boolean(locals.t3)) goto L1;
  goto L19;

L19:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[66] /*state*/, get_read_prop_cache(shUnit) + 1480);
  np11 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t3, np9));
  np1 = np2;
  if(_sh_ljs_get_bool(np11)) goto L1;
  goto L20;

L20:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[68] /*running*/, get_read_prop_cache(shUnit) + 1481);
  if(_sh_ljs_to_boolean(locals.t3)) goto L21;
  goto L22;

L21:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[69] /*track_cursor*/, get_read_prop_cache(shUnit) + 1482);
  np11 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t4, &locals.t3));
  np1 = np2;
  if(_sh_ljs_get_bool(np11)) goto L1;
  goto L22;

L22:
  ;
  np11 = _sh_ljs_bool(locals.t1.raw == np0.raw);
  if(_sh_ljs_get_bool(np11)) goto L27;
  goto L23;

L23:
  ;
  frame[5] = _sh_ljs_undefined();
  frame[4] = locals.t1;
  frame[3] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 0);
  if(_sh_ljs_to_boolean(locals.t1)) goto L27;
  goto L24;

L24:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[36] /*stats_projection_pru...*/, get_read_prop_cache(shUnit) + 1483);
  np11 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t3, np3));
  locals.t1 = locals.t3;
  if(_sh_ljs_get_bool(np11)) goto L26;
  goto L25;

L25:
  ;
  locals.t1 = _sh_ljs_add_rjs_inline(shr, &locals.t3, &np9);
  goto L26;
L26:
  ;
  // PhiInst
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[36] /*stats_projection_pru...*/, &locals.t1, get_write_prop_cache(shUnit) + 494);
  np1 = np2;
  goto L1;
L27:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[66] /*state*/, get_read_prop_cache(shUnit) + 1484);
  np11 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t1, np10));
  if(_sh_ljs_get_bool(np11)) goto L28;
  goto L54;

L28:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[34] /*stats_dirtyings*/, get_read_prop_cache(shUnit) + 1485);
  np11 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t3, np3));
  locals.t1 = locals.t3;
  if(_sh_ljs_get_bool(np11)) goto L30;
  goto L29;

L29:
  ;
  locals.t1 = _sh_ljs_add_rjs_inline(shr, &locals.t3, &np9);
  goto L30;
L30:
  ;
  // PhiInst
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[34] /*stats_dirtyings*/, &locals.t1, get_write_prop_cache(shUnit) + 495);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[64] /*kind*/, get_read_prop_cache(shUnit) + 1486);
  goto L31;
L31:
  ;
  np12 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np10, locals.t1));
  np11 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np12)) goto L37;
  goto L32;

L32:
  ;
  np12 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np9, locals.t1));
  if(_sh_ljs_get_bool(np12)) goto L36;
  goto L33;

L33:
  ;
  np12 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np4, locals.t1));
  np11 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np12)) goto L37;
  goto L34;

L34:
  ;
  np12 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np5, locals.t1));
  np11 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np12)) goto L37;
  goto L35;

L35:
  ;
  np12 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np6, locals.t1));
  np11 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np12)) goto L37;
  goto L37;

L36:
  ;
  np11 = _sh_ljs_bool(true);
  goto L37;
L37:
  ;
  // PhiInst
  if(_sh_ljs_get_bool(np11)) goto L44;
  goto L38;

L38:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1487);
  np11 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np10));
  if(_sh_ljs_get_bool(np11)) goto L43;
  goto L39;

L39:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1488);
  np11 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t3));
  if(_sh_ljs_get_bool(np11)) goto L43;
  goto L40;

L40:
  ;
  locals.t4 = _sh_ljs_new_object_with_buffer(shr, shUnit, 2, 1);
  _sh_prstore(shr, &locals.t4, 0, &locals.t2);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1489);
  locals.t1 = _sh_ljs_get_by_val_rjs(shr,&locals.t1, &locals.t2);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[65] /*generation*/, get_read_prop_cache(shUnit) + 1490);
  _sh_prstore(shr, &locals.t4, 1, &locals.t1);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[21] /*effects*/, get_read_prop_cache(shUnit) + 1491);
  np11 = _sh_ljs_bool(locals.t3.raw == np0.raw);
  if(_sh_ljs_get_bool(np11)) goto L42;
  goto L41;

L41:
  ;
  frame[4] = _sh_ljs_load_from_env(locals.t0, 32);
  frame[5] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  frame[2] = locals.t3;
  frame[1] = locals.t4;
  np11 = _sh_ljs_call(shr, frame, 2);
  goto L51;
L42:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 13);
  locals.t3 = _sh_ljs_new_array(shr, 1);
  _sh_ljs_define_own_in_dense_array(shr, &locals.t3, &locals.t4, 0);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 1492);
  locals.t1 = _sh_ljs_new_object_with_parent(shr, &locals.t1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[14] /*buf*/, &locals.t3, get_write_prop_cache(shUnit) + 496);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[15] /*len*/, &np9, get_write_prop_cache(shUnit) + 497);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[21] /*effects*/, &locals.t1, get_write_prop_cache(shUnit) + 498);
  goto L51;
L43:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t3 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1493);
  frame[5] = locals.t1;
  frame[4] = locals.t1;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L44:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[67] /*lazy_eval*/, get_read_prop_cache(shUnit) + 1494);
  if(_sh_ljs_to_boolean(locals.t1)) goto L51;
  goto L45;

L45:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1495);
  np11 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np10));
  if(_sh_ljs_get_bool(np11)) goto L50;
  goto L46;

L46:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1496);
  np11 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t3));
  if(_sh_ljs_get_bool(np11)) goto L50;
  goto L47;

L47:
  ;
  locals.t4 = _sh_ljs_new_object_with_buffer(shr, shUnit, 2, 1);
  _sh_prstore(shr, &locals.t4, 0, &locals.t2);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1497);
  locals.t1 = _sh_ljs_get_by_val_rjs(shr,&locals.t1, &locals.t2);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[65] /*generation*/, get_read_prop_cache(shUnit) + 1498);
  _sh_prstore(shr, &locals.t4, 1, &locals.t1);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[20] /*updates*/, get_read_prop_cache(shUnit) + 1499);
  np11 = _sh_ljs_bool(locals.t3.raw == np0.raw);
  if(_sh_ljs_get_bool(np11)) goto L49;
  goto L48;

L48:
  ;
  frame[4] = _sh_ljs_load_from_env(locals.t0, 32);
  frame[5] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  frame[2] = locals.t3;
  frame[1] = locals.t4;
  np11 = _sh_ljs_call(shr, frame, 2);
  goto L51;
L49:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 13);
  locals.t3 = _sh_ljs_new_array(shr, 1);
  _sh_ljs_define_own_in_dense_array(shr, &locals.t3, &locals.t4, 0);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 1500);
  locals.t1 = _sh_ljs_new_object_with_parent(shr, &locals.t1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[14] /*buf*/, &locals.t3, get_write_prop_cache(shUnit) + 499);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[15] /*len*/, &np9, get_write_prop_cache(shUnit) + 500);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[20] /*updates*/, &locals.t1, get_write_prop_cache(shUnit) + 501);
  goto L51;
L50:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t3 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1501);
  frame[5] = locals.t1;
  frame[4] = locals.t1;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L51:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[77] /*obs_id*/, get_read_prop_cache(shUnit) + 1502);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1503);
  np11 = _sh_ljs_bool(_sh_ljs_greater_rjs_inline(shr, &locals.t1, &np10));
  if(_sh_ljs_get_bool(np11)) goto L52;
  goto L54;

L52:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[27] /*dirty_stack*/, get_read_prop_cache(shUnit) + 1504);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1505);
  frame[4] = _sh_ljs_load_from_env(locals.t0, 33);
  frame[5] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  frame[2] = locals.t5;
  frame[1] = locals.t2;
  np11 = _sh_ljs_call(shr, frame, 2);
  goto L53;
L53:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1506);
  np11 = _sh_ljs_bool(_sh_ljs_greater_rjs_inline(shr, &locals.t1, &locals.t4));
  if(_sh_ljs_get_bool(np11)) goto L55;
  goto L54;

L54:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t6, get_symbols(shUnit)[66] /*state*/, &np9, get_write_prop_cache(shUnit) + 502);
  np1 = np2;
  goto L1;
L55:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1507);
  np1 = _sh_ljs_bool(!_sh_ljs_strict_equal_inline(locals.t1, np10));
  if(_sh_ljs_get_bool(np1)) goto L57;
  goto L56;

L56:
  ;
  locals.t2 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t3 = _sh_ljs_create_this(shr, &locals.t2, &locals.t2, get_read_prop_cache(shUnit) + 1508);
  frame[5] = locals.t2;
  frame[4] = locals.t2;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t2 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t2);

L57:
  ;
  np1 = _sh_ljs_sub_rjs_inline(shr, &locals.t1, &np9);
  np1 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np1)));
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1509);
  locals.t2 = _sh_ljs_get_by_val_rjs(shr,&locals.t1, &np1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t5, get_symbols(shUnit)[15] /*len*/, &np1, get_write_prop_cache(shUnit) + 503);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1510);
  np1 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t2, &np10));
  if(_sh_ljs_get_bool(np1)) goto L116;
  goto L58;

L58:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1511);
  np1 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t2, &locals.t3));
  if(_sh_ljs_get_bool(np1)) goto L116;
  goto L59;

L59:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1512);
  locals.t3 = _sh_ljs_get_by_val_rjs(shr,&locals.t1, &locals.t2);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[77] /*obs_id*/, get_read_prop_cache(shUnit) + 1513);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1514);
  np1 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t2, np10));
  if(_sh_ljs_get_bool(np1)) goto L53;
  goto L60;

L60:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1515);
  np1 = _sh_ljs_double(0);
  goto L61;
L61:
  ;
  // PhiInst
  np11 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np1, &locals.t2));
  if(_sh_ljs_get_bool(np11)) goto L77;
  goto L62;

L62:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1516);
  np11 = _sh_ljs_sub_rjs_inline(shr, &locals.t9, &np9);
  np11 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np11)));
  np12 = _sh_ljs_bool(_sh_ljs_greater_rjs_inline(shr, &np11, &locals.t1));
  if(_sh_ljs_get_bool(np12)) goto L63;
  goto L53;

L63:
  ;
  // PhiInst
  // PhiInst
  np12 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t1, &np11));
  if(_sh_ljs_get_bool(np12)) goto L64;
  goto L53;

L64:
  ;
  np12 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t1, &np10));
  if(_sh_ljs_get_bool(np12)) goto L76;
  goto L65;

L65:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1517);
  np12 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t1, &locals.t9));
  if(_sh_ljs_get_bool(np12)) goto L76;
  goto L66;

L66:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1518);
  locals.t10 = _sh_ljs_get_by_val_rjs(shr,&locals.t9, &locals.t1);
  np12 = _sh_ljs_bool(_sh_ljs_get_double(np11) < _sh_ljs_get_double(np10));
  if(_sh_ljs_get_bool(np12)) goto L75;
  goto L67;

L67:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1519);
  np13 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &np11, &locals.t9));
  if(_sh_ljs_get_bool(np13)) goto L75;
  goto L68;

L68:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1520);
  locals.t11 = _sh_ljs_get_by_val_rjs(shr,&locals.t9, &np11);
  np13 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t1, &np10));
  if(_sh_ljs_get_bool(np13)) goto L74;
  goto L69;

L69:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1521);
  np13 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t1, &locals.t9));
  if(_sh_ljs_get_bool(np13)) goto L74;
  goto L70;

L70:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1522);
  _sh_ljs_put_by_val_loose_rjs(shr,&locals.t9, &locals.t1, &locals.t11);
  if(_sh_ljs_get_bool(np12)) goto L73;
  goto L71;

L71:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1523);
  np12 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &np11, &locals.t9));
  if(_sh_ljs_get_bool(np12)) goto L73;
  goto L72;

L72:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1524);
  _sh_ljs_put_by_val_numeric_loose_rjs(shr,&locals.t9, np11, &locals.t10);
  locals.t9 = _sh_ljs_add_rjs_inline(shr, &locals.t1, &np9);
  locals.t1 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t9));
  np12 = _sh_ljs_double(_sh_ljs_get_double(np11) - _sh_ljs_get_double(np9));
  np11 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np12)));
  goto L63;
L73:
  ;
  locals.t9 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t10 = _sh_ljs_create_this(shr, &locals.t9, &locals.t9, get_read_prop_cache(shUnit) + 1525);
  frame[5] = locals.t9;
  frame[4] = locals.t9;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t9 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t9);

L74:
  ;
  locals.t9 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t10 = _sh_ljs_create_this(shr, &locals.t9, &locals.t9, get_read_prop_cache(shUnit) + 1526);
  frame[5] = locals.t9;
  frame[4] = locals.t9;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t9 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t9);

L75:
  ;
  locals.t9 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t10 = _sh_ljs_create_this(shr, &locals.t9, &locals.t9, get_read_prop_cache(shUnit) + 1527);
  frame[5] = locals.t9;
  frame[4] = locals.t9;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t9 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t9);

L76:
  ;
  locals.t9 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t10 = _sh_ljs_create_this(shr, &locals.t9, &locals.t9, get_read_prop_cache(shUnit) + 1528);
  frame[5] = locals.t9;
  frame[4] = locals.t9;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t9 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t9);

L77:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[77] /*obs_id*/, get_read_prop_cache(shUnit) + 1529);
  np11 = _sh_ljs_bool(_sh_ljs_get_double(np1) < _sh_ljs_get_double(np10));
  if(_sh_ljs_get_bool(np11)) goto L115;
  goto L78;

L78:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1530);
  np12 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &np1, &locals.t10));
  if(_sh_ljs_get_bool(np12)) goto L115;
  goto L79;

L79:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1531);
  locals.t10 = _sh_ljs_get_by_val_rjs(shr,&locals.t9, &np1);
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[78] /*obs_slot*/, get_read_prop_cache(shUnit) + 1532);
  if(_sh_ljs_get_bool(np11)) goto L114;
  goto L80;

L80:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1533);
  np11 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &np1, &locals.t11));
  if(_sh_ljs_get_bool(np11)) goto L114;
  goto L81;

L81:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1534);
  locals.t12 = _sh_ljs_get_by_val_rjs(shr,&locals.t9, &np1);
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1535);
  np11 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t10, &np10));
  if(_sh_ljs_get_bool(np11)) goto L113;
  goto L82;

L82:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1536);
  np11 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t10, &locals.t11));
  if(_sh_ljs_get_bool(np11)) goto L113;
  goto L83;

L83:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1537);
  locals.t9 = _sh_ljs_get_by_val_rjs(shr,&locals.t9, &locals.t10);
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[66] /*state*/, get_read_prop_cache(shUnit) + 1538);
  np11 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t11, np10));
  if(_sh_ljs_get_bool(np11)) goto L84;
  goto L112;

L84:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[86] /*disposed*/, get_read_prop_cache(shUnit) + 1539);
  if(_sh_ljs_to_boolean(locals.t11)) goto L112;
  goto L85;

L85:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[68] /*running*/, get_read_prop_cache(shUnit) + 1540);
  if(_sh_ljs_to_boolean(locals.t11)) goto L86;
  goto L87;

L86:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[69] /*track_cursor*/, get_read_prop_cache(shUnit) + 1541);
  np11 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t12, &locals.t11));
  if(_sh_ljs_get_bool(np11)) goto L112;
  goto L87;

L87:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t9, get_symbols(shUnit)[66] /*state*/, &np4, get_write_prop_cache(shUnit) + 504);
  locals.t12 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[34] /*stats_dirtyings*/, get_read_prop_cache(shUnit) + 1542);
  np11 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t12, np3));
  locals.t11 = locals.t12;
  if(_sh_ljs_get_bool(np11)) goto L89;
  goto L88;

L88:
  ;
  locals.t11 = _sh_ljs_add_rjs_inline(shr, &locals.t12, &np9);
  goto L89;
L89:
  ;
  // PhiInst
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[34] /*stats_dirtyings*/, &locals.t11, get_write_prop_cache(shUnit) + 505);
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[64] /*kind*/, get_read_prop_cache(shUnit) + 1543);
  goto L90;
L90:
  ;
  np12 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np10, locals.t11));
  np11 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np12)) goto L96;
  goto L91;

L91:
  ;
  np12 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np9, locals.t11));
  if(_sh_ljs_get_bool(np12)) goto L95;
  goto L92;

L92:
  ;
  np12 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np4, locals.t11));
  np11 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np12)) goto L96;
  goto L93;

L93:
  ;
  np12 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np5, locals.t11));
  np11 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np12)) goto L96;
  goto L94;

L94:
  ;
  np12 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np6, locals.t11));
  np11 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np12)) goto L96;
  goto L96;

L95:
  ;
  np11 = _sh_ljs_bool(true);
  goto L96;
L96:
  ;
  // PhiInst
  if(_sh_ljs_get_bool(np11)) goto L103;
  goto L97;

L97:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1544);
  np11 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t10, &np10));
  if(_sh_ljs_get_bool(np11)) goto L102;
  goto L98;

L98:
  ;
  locals.t12 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1545);
  np11 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t10, &locals.t12));
  if(_sh_ljs_get_bool(np11)) goto L102;
  goto L99;

L99:
  ;
  locals.t13 = _sh_ljs_new_object_with_buffer(shr, shUnit, 2, 1);
  _sh_prstore(shr, &locals.t13, 0, &locals.t10);
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1546);
  locals.t11 = _sh_ljs_get_by_val_rjs(shr,&locals.t11, &locals.t10);
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[65] /*generation*/, get_read_prop_cache(shUnit) + 1547);
  _sh_prstore(shr, &locals.t13, 1, &locals.t11);
  locals.t12 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[21] /*effects*/, get_read_prop_cache(shUnit) + 1548);
  np11 = _sh_ljs_bool(locals.t12.raw == np0.raw);
  if(_sh_ljs_get_bool(np11)) goto L101;
  goto L100;

L100:
  ;
  frame[4] = _sh_ljs_load_from_env(locals.t0, 32);
  frame[5] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  frame[2] = locals.t12;
  frame[1] = locals.t13;
  np11 = _sh_ljs_call(shr, frame, 2);
  goto L110;
L101:
  ;
  locals.t11 = _sh_ljs_load_from_env(locals.t0, 13);
  locals.t12 = _sh_ljs_new_array(shr, 1);
  _sh_ljs_define_own_in_dense_array(shr, &locals.t12, &locals.t13, 0);
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 1549);
  locals.t11 = _sh_ljs_new_object_with_parent(shr, &locals.t11);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t11, get_symbols(shUnit)[14] /*buf*/, &locals.t12, get_write_prop_cache(shUnit) + 506);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t11, get_symbols(shUnit)[15] /*len*/, &np9, get_write_prop_cache(shUnit) + 507);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[21] /*effects*/, &locals.t11, get_write_prop_cache(shUnit) + 508);
  goto L110;
L102:
  ;
  locals.t11 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t12 = _sh_ljs_create_this(shr, &locals.t11, &locals.t11, get_read_prop_cache(shUnit) + 1550);
  frame[5] = locals.t11;
  frame[4] = locals.t11;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t11 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t11);

L103:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[67] /*lazy_eval*/, get_read_prop_cache(shUnit) + 1551);
  if(_sh_ljs_to_boolean(locals.t11)) goto L110;
  goto L104;

L104:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1552);
  np11 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t10, &np10));
  if(_sh_ljs_get_bool(np11)) goto L109;
  goto L105;

L105:
  ;
  locals.t12 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1553);
  np11 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t10, &locals.t12));
  if(_sh_ljs_get_bool(np11)) goto L109;
  goto L106;

L106:
  ;
  locals.t13 = _sh_ljs_new_object_with_buffer(shr, shUnit, 2, 1);
  _sh_prstore(shr, &locals.t13, 0, &locals.t10);
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1554);
  locals.t11 = _sh_ljs_get_by_val_rjs(shr,&locals.t11, &locals.t10);
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[65] /*generation*/, get_read_prop_cache(shUnit) + 1555);
  _sh_prstore(shr, &locals.t13, 1, &locals.t11);
  locals.t12 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[20] /*updates*/, get_read_prop_cache(shUnit) + 1556);
  np11 = _sh_ljs_bool(locals.t12.raw == np0.raw);
  if(_sh_ljs_get_bool(np11)) goto L108;
  goto L107;

L107:
  ;
  frame[4] = _sh_ljs_load_from_env(locals.t0, 32);
  frame[5] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  frame[2] = locals.t12;
  frame[1] = locals.t13;
  np11 = _sh_ljs_call(shr, frame, 2);
  goto L110;
L108:
  ;
  locals.t11 = _sh_ljs_load_from_env(locals.t0, 13);
  locals.t12 = _sh_ljs_new_array(shr, 1);
  _sh_ljs_define_own_in_dense_array(shr, &locals.t12, &locals.t13, 0);
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 1557);
  locals.t11 = _sh_ljs_new_object_with_parent(shr, &locals.t11);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t11, get_symbols(shUnit)[14] /*buf*/, &locals.t12, get_write_prop_cache(shUnit) + 509);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t11, get_symbols(shUnit)[15] /*len*/, &np9, get_write_prop_cache(shUnit) + 510);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[20] /*updates*/, &locals.t11, get_write_prop_cache(shUnit) + 511);
  goto L110;
L109:
  ;
  locals.t11 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t12 = _sh_ljs_create_this(shr, &locals.t11, &locals.t11, get_read_prop_cache(shUnit) + 1558);
  frame[5] = locals.t11;
  frame[4] = locals.t11;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t11 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t11);

L110:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[77] /*obs_id*/, get_read_prop_cache(shUnit) + 1559);
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1560);
  np11 = _sh_ljs_bool(_sh_ljs_greater_rjs_inline(shr, &locals.t9, &np10));
  if(_sh_ljs_get_bool(np11)) goto L111;
  goto L112;

L111:
  ;
  frame[4] = _sh_ljs_load_from_env(locals.t0, 33);
  frame[5] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  frame[2] = locals.t5;
  frame[1] = locals.t10;
  np11 = _sh_ljs_call(shr, frame, 2);
  goto L112;
L112:
  ;
  np11 = _sh_ljs_double(_sh_ljs_get_double(np1) + _sh_ljs_get_double(np9));
  np1 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np11)));
  goto L61;
L113:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1561);
  frame[5] = locals.t1;
  frame[4] = locals.t1;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L114:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1562);
  frame[5] = locals.t1;
  frame[4] = locals.t1;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L115:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1563);
  frame[5] = locals.t1;
  frame[4] = locals.t1;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L116:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1564);
  frame[5] = locals.t1;
  frame[4] = locals.t1;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L117:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1565);
  frame[5] = locals.t1;
  frame[4] = locals.t1;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L118:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1566);
  frame[5] = locals.t1;
  frame[4] = locals.t1;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L119:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1567);
  frame[5] = locals.t1;
  frame[4] = locals.t1;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L120:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1568);
  frame[5] = locals.t1;
  frame[4] = locals.t1;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L121:
  ;
  locals.t0 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t1 = _sh_ljs_create_this(shr, &locals.t0, &locals.t0, get_read_prop_cache(shUnit) + 1569);
  frame[5] = locals.t0;
  frame[4] = locals.t0;
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_undefined();
  locals.t0 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t0);
}
// examples/reactive_exp/reactive_core_nobigint.js:3322:89
static SHLegacyValue _68__5_(SHRuntime *shr) {
  struct {
    SHLocals head;
    SHLegacyValue t0;
    SHLegacyValue t1;
    SHLegacyValue t2;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 11);
  locals.head.count =3;
  SHUnit *shUnit = shr->units[unit_index];
  locals.t0 = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_undefined();
  locals.t2 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();
  SHLegacyValue np1 = _sh_ljs_undefined();
  if (!_sh_ljs_is_undefined(frame[-6]))
    _sh_throw_type_error_ascii(shr, "Function is not a constructor");

L0:
  ;
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t1 = _sh_ljs_get_env(shr, locals.t0, 1);
  frame[4] = _sh_ljs_load_from_env(locals.t1, 50);
  frame[2] = _sh_ljs_load_from_env(locals.t0, 0);
  frame[1] = _sh_ljs_load_from_env(locals.t0, 1);
  np0 = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  np1 = _sh_ljs_call(shr, frame, 2);
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:3328:89
static SHLegacyValue _69__6_(SHRuntime *shr) {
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
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 12);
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
  SHLegacyValue np6 = _sh_ljs_undefined();
  if (!_sh_ljs_is_undefined(frame[-6]))
    _sh_throw_type_error_ascii(shr, "Function is not a constructor");

L0:
  ;
  locals.t1 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t0 = _sh_ljs_get_env(shr, locals.t1, 1);
  np0 = _sh_ljs_undefined();
  np3 = _sh_ljs_double(0);
  np1 = _sh_ljs_double(2);
  goto L1;
L1:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t1, 0);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1570);
  locals.t3 = _sh_ljs_load_from_env(locals.t1, 1);
  np5 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t3, &np3));
  if(_sh_ljs_get_bool(np5)) goto L11;
  goto L2;

L2:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1571);
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t3, &locals.t5));
  if(_sh_ljs_get_bool(np5)) goto L11;
  goto L3;

L3:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1572);
  locals.t2 = _sh_ljs_get_by_val_rjs(shr,&locals.t2, &locals.t3);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[66] /*state*/, get_read_prop_cache(shUnit) + 1573);
  np6 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t2, np1));
  np5 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np6)) goto L4;
  goto L7;

L4:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1574);
  np6 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t3, &np3));
  if(_sh_ljs_get_bool(np6)) goto L10;
  goto L5;

L5:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1575);
  np6 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t3, &locals.t5));
  if(_sh_ljs_get_bool(np6)) goto L10;
  goto L6;

L6:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1576);
  locals.t2 = _sh_ljs_get_by_val_rjs(shr,&locals.t2, &locals.t3);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[86] /*disposed*/, get_read_prop_cache(shUnit) + 1577);
  np5 = _sh_ljs_bool(!_sh_ljs_to_boolean(locals.t2));
  goto L7;
L7:
  ;
  // PhiInst
  if(_sh_ljs_get_bool(np5)) goto L9;
  goto L8;

L8:
  ;
  _sh_leave(shr, &locals.head, frame);
  return np0;

L9:
  ;
  frame[5] = _sh_ljs_load_from_env(locals.t0, 49);
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  frame[3] = locals.t4;
  frame[2] = locals.t3;
  frame[1] = _sh_ljs_double(-1);
  np5 = _sh_ljs_call(shr, frame, 3);
  goto L1;
L10:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t2 = _sh_ljs_create_this(shr, &locals.t1, &locals.t1, get_read_prop_cache(shUnit) + 1578);
  frame[6] = locals.t1;
  frame[5] = locals.t1;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t1);

L11:
  ;
  locals.t0 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t1 = _sh_ljs_create_this(shr, &locals.t0, &locals.t0, get_read_prop_cache(shUnit) + 1579);
  frame[6] = locals.t0;
  frame[5] = locals.t0;
  frame[4] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t0 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t0);
}
// examples/reactive_exp/reactive_core_nobigint.js:3368:91
static SHLegacyValue _70__7_(SHRuntime *shr) {
  struct {
    SHLocals head;
    SHLegacyValue t0;
    SHLegacyValue t1;
    SHLegacyValue t2;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 11);
  locals.head.count =3;
  SHUnit *shUnit = shr->units[unit_index];
  locals.t0 = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_undefined();
  locals.t2 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();
  SHLegacyValue np1 = _sh_ljs_undefined();
  if (!_sh_ljs_is_undefined(frame[-6]))
    _sh_throw_type_error_ascii(shr, "Function is not a constructor");

L0:
  ;
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t1 = _sh_ljs_get_env(shr, locals.t0, 1);
  frame[4] = _sh_ljs_load_from_env(locals.t1, 50);
  frame[2] = _sh_ljs_load_from_env(locals.t0, 0);
  frame[1] = _sh_ljs_load_from_env(locals.t0, 1);
  np0 = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  np1 = _sh_ljs_call(shr, frame, 2);
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:4042:10
static SHLegacyValue _71__9_(SHRuntime *shr) {
  struct {
    SHLocals head;
    SHLegacyValue t0;
    SHLegacyValue t1;
    SHLegacyValue t2;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 11);
  locals.head.count =3;
  SHUnit *shUnit = shr->units[unit_index];
  locals.t0 = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_undefined();
  locals.t2 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();
  SHLegacyValue np1 = _sh_ljs_undefined();
  if (!_sh_ljs_is_undefined(frame[-6]))
    _sh_throw_type_error_ascii(shr, "Function is not a constructor");

L0:
  ;
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  frame[4] = _sh_ljs_load_from_env(locals.t0, 1);
  frame[1] = _sh_ljs_load_from_env(locals.t0, 0);
  np0 = _sh_ljs_double(1);
  np1 = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  frame[2] = _sh_ljs_double(1);
  locals.t1 = _sh_ljs_call(shr, frame, 2);
  goto L1;
L1:
  ;
  locals.t0 = _sh_ljs_get_env(shr, locals.t0, 1);
  np1 = _sh_ljs_double(0);
  np1 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np1, locals.t1));
  if(_sh_ljs_get_bool(np1)) goto L5;
  goto L2;

L2:
  ;
  np0 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np0, locals.t1));
  if(_sh_ljs_get_bool(np0)) goto L4;
  goto L3;

L3:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 23);
  locals.t2 = _sh_ljs_load_from_env(locals.t0, 24);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t1,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 1580);
  locals.t1 = _sh_ljs_new_object_with_parent(shr, &locals.t1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[8] /*_0*/, &locals.t2, get_write_prop_cache(shUnit) + 512);
  _sh_leave(shr, &locals.head, frame);
  return locals.t1;

L4:
  ;
  locals.t1 = _sh_ljs_load_from_env(locals.t0, 21);
  _sh_leave(shr, &locals.head, frame);
  return locals.t1;

L5:
  ;
  locals.t0 = _sh_ljs_load_from_env(locals.t0, 22);
  _sh_leave(shr, &locals.head, frame);
  return locals.t0;
}
// examples/reactive_exp/reactive_core_nobigint.js:4059:10
static SHLegacyValue _72__10_(SHRuntime *shr) {
  struct {
    SHLocals head;
    SHLegacyValue t0;
    SHLegacyValue t1;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 11);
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
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  frame[4] = _sh_ljs_load_from_env(locals.t0, 1);
  frame[1] = _sh_ljs_load_from_env(locals.t0, 0);
  frame[2] = _sh_ljs_double(3);
  np0 = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t0 = _sh_ljs_call(shr, frame, 2);
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:4065:10
static SHLegacyValue _73__11_(SHRuntime *shr) {
  struct {
    SHLocals head;
    SHLegacyValue t0;
    SHLegacyValue t1;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 11);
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
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  frame[4] = _sh_ljs_load_from_env(locals.t0, 1);
  frame[1] = _sh_ljs_load_from_env(locals.t0, 0);
  frame[2] = _sh_ljs_double(4);
  np0 = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t0 = _sh_ljs_call(shr, frame, 2);
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:4071:10
static SHLegacyValue _74__12_(SHRuntime *shr) {
  struct {
    SHLocals head;
    SHLegacyValue t0;
    SHLegacyValue t1;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 11);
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
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  frame[4] = _sh_ljs_load_from_env(locals.t0, 1);
  frame[1] = _sh_ljs_load_from_env(locals.t0, 0);
  frame[2] = _sh_ljs_double(5);
  np0 = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t0 = _sh_ljs_call(shr, frame, 2);
  np0 = _sh_ljs_double(0);
  np0 = _sh_ljs_bool(!_sh_ljs_strict_equal_inline(locals.t0, np0));
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:4199:79
static SHLegacyValue _75__13_(SHRuntime *shr) {
  struct {
    SHLocals head;
    SHLegacyValue t0;
    SHLegacyValue t1;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 11);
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
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  frame[4] = _sh_ljs_load_from_env(locals.t0, 1);
  frame[1] = _sh_ljs_load_from_env(locals.t0, 0);
  frame[2] = _sh_ljs_double(2);
  np0 = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  frame[3] = _sh_ljs_undefined();
  locals.t0 = _sh_ljs_call(shr, frame, 2);
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/reactive_exp/reactive_core_nobigint.js:220:33
static SHLegacyValue _76__14_(SHRuntime *shr) {
  struct {
    SHLocals head;
    SHLegacyValue t0;
    SHLegacyValue t1;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 12);
  locals.head.count =2;
  SHUnit *shUnit = shr->units[unit_index];
  locals.t0 = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();
  SHLegacyValue np1 = _sh_ljs_undefined();
  SHLegacyValue np2 = _sh_ljs_undefined();
  SHLegacyValue np3 = _sh_ljs_undefined();
  if (!_sh_ljs_is_undefined(frame[-6]))
    _sh_throw_type_error_ascii(shr, "Function is not a constructor");

L0:
  ;
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  frame[5] = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t1 = _sh_ljs_param(frame, 1);
  frame[3] = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t1));
  locals.t1 = _sh_ljs_param(frame, 2);
  frame[2] = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t1));
  locals.t1 = _sh_ljs_param(frame, 3);
  frame[1] = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t1));
  np0 = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_undefined();
  locals.t0 = _sh_ljs_call(shr, frame, 3);
  _sh_leave(shr, &locals.head, frame);
  return locals.t0;
}
// examples/reactive_exp/reactive_core_nobigint.js:4399:66
static SHLegacyValue _77__15_(SHRuntime *shr) {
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
    SHLegacyValue t11;
    SHLegacyValue t12;
    SHLegacyValue t13;
    SHLegacyValue t14;
    SHLegacyValue t15;
    SHLegacyValue t16;
    SHLegacyValue t17;
    SHLegacyValue t18;
    SHLegacyValue t19;
    SHLegacyValue t20;
    SHLegacyValue t21;
    SHLegacyValue t22;
    SHLegacyValue t23;
    SHLegacyValue t24;
    SHLegacyValue t25;
    SHLegacyValue t26;
    SHLegacyValue t27;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 14);
  locals.head.count =28;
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
  locals.t11 = _sh_ljs_undefined();
  locals.t12 = _sh_ljs_undefined();
  locals.t13 = _sh_ljs_undefined();
  locals.t14 = _sh_ljs_undefined();
  locals.t15 = _sh_ljs_undefined();
  locals.t16 = _sh_ljs_undefined();
  locals.t17 = _sh_ljs_undefined();
  locals.t18 = _sh_ljs_undefined();
  locals.t19 = _sh_ljs_undefined();
  locals.t20 = _sh_ljs_undefined();
  locals.t21 = _sh_ljs_undefined();
  locals.t22 = _sh_ljs_undefined();
  locals.t23 = _sh_ljs_undefined();
  locals.t24 = _sh_ljs_undefined();
  locals.t25 = _sh_ljs_undefined();
  locals.t26 = _sh_ljs_undefined();
  locals.t27 = _sh_ljs_undefined();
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
  if (!_sh_ljs_is_undefined(frame[-6]))
    _sh_throw_type_error_ascii(shr, "Function is not a constructor");

L0:
  ;
  locals.t0 = _sh_ljs_get_env_from_closure(shr, frame[-7]);  locals.t5 = _sh_ljs_param(frame, 2);
  locals.t6 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t9 = _sh_ljs_create_environment(shr, NULL, 2);
  _sh_ljs_store_to_env(shr, locals.t9,locals.t5, 0);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[40] /*graph*/, get_read_prop_cache(shUnit) + 1581);
  goto L1;
L1:
  ;
  locals.t1 = _sh_ljs_param(frame, 1);
  locals.t0 = _sh_ljs_get_env(shr, locals.t0, 1);
  np2 = _sh_ljs_double(1);
  np0 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np2, locals.t1));
  if(_sh_ljs_get_bool(np0)) goto L452;
  goto L2;

L2:
  ;
  np1 = _sh_ljs_double(2);
  np0 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np1, locals.t1));
  if(_sh_ljs_get_bool(np0)) goto L383;
  goto L3;

L3:
  ;
  np7 = _sh_ljs_double(3);
  np0 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np7, locals.t1));
  if(_sh_ljs_get_bool(np0)) goto L378;
  goto L4;

L4:
  ;
  np6 = _sh_ljs_double(4);
  np0 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np6, locals.t1));
  if(_sh_ljs_get_bool(np0)) goto L372;
  goto L5;

L5:
  ;
  locals.t3 = _sh_ljs_param(frame, 3);
  np9 = _sh_ljs_double(5);
  np0 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np9, locals.t1));
  if(_sh_ljs_get_bool(np0)) goto L348;
  goto L6;

L6:
  ;
  np0 = _sh_ljs_double(6);
  np3 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np0, locals.t1));
  if(_sh_ljs_get_bool(np3)) goto L319;
  goto L7;

L7:
  ;
  np8 = _sh_ljs_double(7);
  np3 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np8, locals.t1));
  if(_sh_ljs_get_bool(np3)) goto L318;
  goto L8;

L8:
  ;
  np5 = _sh_ljs_double(8);
  np3 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np5, locals.t1));
  if(_sh_ljs_get_bool(np3)) goto L299;
  goto L9;

L9:
  ;
  np3 = _sh_ljs_double(9);
  np4 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np3, locals.t1));
  if(_sh_ljs_get_bool(np4)) goto L298;
  goto L10;

L10:
  ;
  np4 = _sh_ljs_double(11);
  np4 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np4, locals.t1));
  if(_sh_ljs_get_bool(np4)) goto L297;
  goto L11;

L11:
  ;
  np4 = _sh_ljs_double(12);
  np4 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np4, locals.t1));
  if(_sh_ljs_get_bool(np4)) goto L291;
  goto L12;

L12:
  ;
  np4 = _sh_ljs_double(13);
  np4 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np4, locals.t1));
  if(_sh_ljs_get_bool(np4)) goto L284;
  goto L13;

L13:
  ;
  np4 = _sh_ljs_double(14);
  np4 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np4, locals.t1));
  if(_sh_ljs_get_bool(np4)) goto L283;
  goto L14;

L14:
  ;
  np4 = _sh_ljs_double(15);
  np4 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np4, locals.t1));
  if(_sh_ljs_get_bool(np4)) goto L213;
  goto L15;

L15:
  ;
  np4 = _sh_ljs_double(16);
  np4 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np4, locals.t1));
  if(_sh_ljs_get_bool(np4)) goto L194;
  goto L16;

L16:
  ;
  np4 = _sh_ljs_double(17);
  np4 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np4, locals.t1));
  if(_sh_ljs_get_bool(np4)) goto L175;
  goto L17;

L17:
  ;
  np4 = _sh_ljs_double(18);
  np4 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np4, locals.t1));
  if(_sh_ljs_get_bool(np4)) goto L174;
  goto L18;

L18:
  ;
  np4 = _sh_ljs_double(19);
  np4 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np4, locals.t1));
  if(_sh_ljs_get_bool(np4)) goto L172;
  goto L19;

L19:
  ;
  np4 = _sh_ljs_double(20);
  np4 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np4, locals.t1));
  if(_sh_ljs_get_bool(np4)) goto L115;
  goto L20;

L20:
  ;
  np4 = _sh_ljs_double(21);
  np4 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np4, locals.t1));
  if(_sh_ljs_get_bool(np4)) goto L110;
  goto L21;

L21:
  ;
  np4 = _sh_ljs_double(22);
  np4 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np4, locals.t1));
  if(_sh_ljs_get_bool(np4)) goto L44;
  goto L22;

L22:
  ;
  np10 = _sh_ljs_double(23);
  np10 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np10, locals.t1));
  locals.t1 = _sh_ljs_double(-1);
  if(_sh_ljs_get_bool(np10)) goto L23;
  goto L455;

L23:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1582);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1583);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[17] /*free*/, get_read_prop_cache(shUnit) + 1584);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1585);
  locals.t4 = _sh_ljs_sub_rjs_inline(shr, &locals.t7, &locals.t4);
  np10 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t4));
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1586);
  locals.t16 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1587);
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 17);
  locals.t15 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[32] /*stats_evaluations*/, get_read_prop_cache(shUnit) + 1588);
  locals.t14 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[33] /*stats_cache_hits*/, get_read_prop_cache(shUnit) + 1589);
  locals.t13 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[34] /*stats_dirtyings*/, get_read_prop_cache(shUnit) + 1590);
  locals.t12 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[35] /*stats_cleanings*/, get_read_prop_cache(shUnit) + 1591);
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[36] /*stats_projection_pru...*/, get_read_prop_cache(shUnit) + 1592);
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[37] /*stats_edge_reuses*/, get_read_prop_cache(shUnit) + 1593);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[38] /*stats_edge_allocs*/, get_read_prop_cache(shUnit) + 1594);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[39] /*stats_disposals*/, get_read_prop_cache(shUnit) + 1595);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 1596);
  locals.t4 = _sh_ljs_new_object_with_parent(shr, &locals.t4);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[92] /*active_nodes*/, &np10, get_write_prop_cache(shUnit) + 513);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[93] /*total_slots*/, &locals.t16, get_write_prop_cache(shUnit) + 514);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[94] /*evaluations*/, &locals.t15, get_write_prop_cache(shUnit) + 515);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[95] /*cache_hits*/, &locals.t14, get_write_prop_cache(shUnit) + 516);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[96] /*dirtyings*/, &locals.t13, get_write_prop_cache(shUnit) + 517);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[97] /*cleanings*/, &locals.t12, get_write_prop_cache(shUnit) + 518);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[98] /*projection_prunes*/, &locals.t11, get_write_prop_cache(shUnit) + 519);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[99] /*edge_reuses*/, &locals.t10, get_write_prop_cache(shUnit) + 520);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[100] /*edge_allocs*/, &locals.t8, get_write_prop_cache(shUnit) + 521);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[101] /*disposals*/, &locals.t7, get_write_prop_cache(shUnit) + 522);
  goto L24;
L24:
  ;
  np10 = _sh_ljs_double(0);
  np10 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np10, locals.t5));
  if(_sh_ljs_get_bool(np10)) goto L43;
  goto L25;

L25:
  ;
  np10 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np2, locals.t5));
  if(_sh_ljs_get_bool(np10)) goto L42;
  goto L26;

L26:
  ;
  np10 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np1, locals.t5));
  if(_sh_ljs_get_bool(np10)) goto L41;
  goto L27;

L27:
  ;
  np10 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np7, locals.t5));
  if(_sh_ljs_get_bool(np10)) goto L40;
  goto L28;

L28:
  ;
  np10 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np6, locals.t5));
  if(_sh_ljs_get_bool(np10)) goto L39;
  goto L29;

L29:
  ;
  np10 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np9, locals.t5));
  if(_sh_ljs_get_bool(np10)) goto L38;
  goto L30;

L30:
  ;
  np10 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np0, locals.t5));
  if(_sh_ljs_get_bool(np10)) goto L37;
  goto L31;

L31:
  ;
  np8 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np8, locals.t5));
  if(_sh_ljs_get_bool(np8)) goto L36;
  goto L32;

L32:
  ;
  np5 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np5, locals.t5));
  if(_sh_ljs_get_bool(np5)) goto L35;
  goto L33;

L33:
  ;
  np3 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np3, locals.t5));
  locals.t1 = _sh_ljs_double(-1);
  if(_sh_ljs_get_bool(np3)) goto L34;
  goto L455;

L34:
  ;
  locals.t7 = _sh_ljs_get_global_object(shr);
  frame[7] = _sh_ljs_try_get_by_id_rjs(shr,&locals.t7, get_symbols(shUnit)[138] /*Number*/, get_read_prop_cache(shUnit) + 1597);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[101] /*disposals*/, get_read_prop_cache(shUnit) + 1598);
  np3 = _sh_ljs_undefined();
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  locals.t7 = _sh_ljs_call(shr, frame, 1);
  locals.t1 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t7));
  goto L455;
L35:
  ;
  locals.t7 = _sh_ljs_get_global_object(shr);
  frame[7] = _sh_ljs_try_get_by_id_rjs(shr,&locals.t7, get_symbols(shUnit)[138] /*Number*/, get_read_prop_cache(shUnit) + 1599);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[100] /*edge_allocs*/, get_read_prop_cache(shUnit) + 1600);
  np3 = _sh_ljs_undefined();
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  locals.t7 = _sh_ljs_call(shr, frame, 1);
  locals.t1 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t7));
  goto L455;
L36:
  ;
  locals.t7 = _sh_ljs_get_global_object(shr);
  frame[7] = _sh_ljs_try_get_by_id_rjs(shr,&locals.t7, get_symbols(shUnit)[138] /*Number*/, get_read_prop_cache(shUnit) + 1601);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[99] /*edge_reuses*/, get_read_prop_cache(shUnit) + 1602);
  np3 = _sh_ljs_undefined();
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  locals.t7 = _sh_ljs_call(shr, frame, 1);
  locals.t1 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t7));
  goto L455;
L37:
  ;
  locals.t7 = _sh_ljs_get_global_object(shr);
  frame[7] = _sh_ljs_try_get_by_id_rjs(shr,&locals.t7, get_symbols(shUnit)[138] /*Number*/, get_read_prop_cache(shUnit) + 1603);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[98] /*projection_prunes*/, get_read_prop_cache(shUnit) + 1604);
  np3 = _sh_ljs_undefined();
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  locals.t7 = _sh_ljs_call(shr, frame, 1);
  locals.t1 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t7));
  goto L455;
L38:
  ;
  locals.t7 = _sh_ljs_get_global_object(shr);
  frame[7] = _sh_ljs_try_get_by_id_rjs(shr,&locals.t7, get_symbols(shUnit)[138] /*Number*/, get_read_prop_cache(shUnit) + 1605);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[97] /*cleanings*/, get_read_prop_cache(shUnit) + 1606);
  np3 = _sh_ljs_undefined();
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  locals.t7 = _sh_ljs_call(shr, frame, 1);
  locals.t1 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t7));
  goto L455;
L39:
  ;
  locals.t7 = _sh_ljs_get_global_object(shr);
  frame[7] = _sh_ljs_try_get_by_id_rjs(shr,&locals.t7, get_symbols(shUnit)[138] /*Number*/, get_read_prop_cache(shUnit) + 1607);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[96] /*dirtyings*/, get_read_prop_cache(shUnit) + 1608);
  np3 = _sh_ljs_undefined();
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  locals.t7 = _sh_ljs_call(shr, frame, 1);
  locals.t1 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t7));
  goto L455;
L40:
  ;
  locals.t7 = _sh_ljs_get_global_object(shr);
  frame[7] = _sh_ljs_try_get_by_id_rjs(shr,&locals.t7, get_symbols(shUnit)[138] /*Number*/, get_read_prop_cache(shUnit) + 1609);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[95] /*cache_hits*/, get_read_prop_cache(shUnit) + 1610);
  np3 = _sh_ljs_undefined();
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  locals.t7 = _sh_ljs_call(shr, frame, 1);
  locals.t1 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t7));
  goto L455;
L41:
  ;
  locals.t7 = _sh_ljs_get_global_object(shr);
  frame[7] = _sh_ljs_try_get_by_id_rjs(shr,&locals.t7, get_symbols(shUnit)[138] /*Number*/, get_read_prop_cache(shUnit) + 1611);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[94] /*evaluations*/, get_read_prop_cache(shUnit) + 1612);
  np3 = _sh_ljs_undefined();
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  locals.t7 = _sh_ljs_call(shr, frame, 1);
  locals.t1 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t7));
  goto L455;
L42:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[93] /*total_slots*/, get_read_prop_cache(shUnit) + 1613);
  goto L455;
L43:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[92] /*active_nodes*/, get_read_prop_cache(shUnit) + 1614);
  goto L455;
L44:
  ;
  locals.t4 = _sh_ljs_create_environment(shr, NULL, 2);
  _sh_ljs_store_to_env(shr, locals.t4,locals.t3, 0);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[41] /*call_host*/, get_read_prop_cache(shUnit) + 1615);
  _sh_ljs_store_to_env(shr, locals.t4,locals.t7, 1);
  frame[7] = _sh_ljs_load_from_env(locals.t0, 51);
  np3 = _sh_ljs_undefined();
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t2;
  frame[4] = locals.t5;
  frame[3] = _sh_ljs_bool(false);
  np5 = _sh_ljs_call(shr, frame, 3);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1616);
  np5 = _sh_ljs_double(0);
  np8 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t5, &np5));
  if(_sh_ljs_get_bool(np8)) goto L109;
  goto L45;

L45:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1617);
  np8 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t5, &locals.t8));
  if(_sh_ljs_get_bool(np8)) goto L109;
  goto L46;

L46:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1618);
  locals.t7 = _sh_ljs_get_by_val_rjs(shr,&locals.t7, &locals.t5);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[86] /*disposed*/, get_read_prop_cache(shUnit) + 1619);
  locals.t1 = _sh_ljs_double(0);
  if(_sh_ljs_to_boolean(locals.t7)) goto L455;
  goto L47;

L47:
  ;
  locals.t14 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[18] /*listener*/, get_read_prop_cache(shUnit) + 1620);
  np8 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t14, &np5));
  locals.t7 = _sh_ljs_bool(true);
  if(_sh_ljs_get_bool(np8)) goto L48;
  goto L51;

L48:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1621);
  np8 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t14, &np5));
  if(_sh_ljs_get_bool(np8)) goto L108;
  goto L49;

L49:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1622);
  np8 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t14, &locals.t10));
  if(_sh_ljs_get_bool(np8)) goto L108;
  goto L50;

L50:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1623);
  locals.t8 = _sh_ljs_get_by_val_rjs(shr,&locals.t8, &locals.t14);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[86] /*disposed*/, get_read_prop_cache(shUnit) + 1624);
  goto L51;
L51:
  ;
  // PhiInst
  locals.t1 = _sh_ljs_double(0);
  if(_sh_ljs_to_boolean(locals.t7)) goto L455;
  goto L52;

L52:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1625);
  np8 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t14, &np5));
  if(_sh_ljs_get_bool(np8)) goto L107;
  goto L53;

L53:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1626);
  np8 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t14, &locals.t8));
  if(_sh_ljs_get_bool(np8)) goto L107;
  goto L54;

L54:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1627);
  locals.t13 = _sh_ljs_get_by_val_rjs(shr,&locals.t7, &locals.t14);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t13,get_symbols(shUnit)[68] /*running*/, get_read_prop_cache(shUnit) + 1628);
  if(_sh_ljs_to_boolean(locals.t7)) goto L56;
  goto L55;

L55:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t13,get_symbols(shUnit)[73] /*src_id*/, get_read_prop_cache(shUnit) + 1629);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1630);
  goto L57;
L56:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t13,get_symbols(shUnit)[69] /*track_cursor*/, get_read_prop_cache(shUnit) + 1631);
  goto L57;
L57:
  ;
  // PhiInst
  frame[7] = _sh_ljs_load_from_env(locals.t0, 52);
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t13;
  frame[4] = locals.t5;
  frame[3] = locals.t7;
  np8 = _sh_ljs_call(shr, frame, 3);
  locals.t12 = locals.t7;
  locals.t1 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np8)) goto L455;
  goto L58;

L58:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t13,get_symbols(shUnit)[73] /*src_id*/, get_read_prop_cache(shUnit) + 1632);
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1633);
  np8 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t12, &locals.t11));
  np4 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np8)) goto L59;
  goto L62;

L59:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t13,get_symbols(shUnit)[73] /*src_id*/, get_read_prop_cache(shUnit) + 1634);
  np8 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t12, &np5));
  if(_sh_ljs_get_bool(np8)) goto L106;
  goto L60;

L60:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1635);
  np8 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t12, &locals.t8));
  if(_sh_ljs_get_bool(np8)) goto L106;
  goto L61;

L61:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1636);
  locals.t7 = _sh_ljs_get_by_val_rjs(shr,&locals.t7, &locals.t12);
  np4 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t7, locals.t5));
  goto L62;
L62:
  ;
  // PhiInst
  locals.t10 = _sh_ljs_create_closure(shr, &locals.t4, _74__12_, &s_function_info_table[74], shUnit);
  if(_sh_ljs_get_bool(np4)) goto L63;
  goto L88;

L63:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t13,get_symbols(shUnit)[75] /*src_proj*/, get_read_prop_cache(shUnit) + 1637);
  np4 = _sh_ljs_bool(locals.t4.raw == np3.raw);
  if(_sh_ljs_get_bool(np4)) goto L88;
  goto L64;

L64:
  ;
  np4 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t12, &np5));
  if(_sh_ljs_get_bool(np4)) goto L87;
  goto L65;

L65:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1638);
  np4 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t12, &locals.t7));
  if(_sh_ljs_get_bool(np4)) goto L87;
  goto L66;

L66:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1639);
  locals.t7 = _sh_ljs_get_by_val_rjs(shr,&locals.t7, &locals.t12);
  np4 = _sh_ljs_bool(locals.t7.raw == np3.raw);
  if(_sh_ljs_get_bool(np4)) goto L88;
  goto L67;

L67:
  ;
  np4 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t12, &np5));
  if(_sh_ljs_get_bool(np4)) goto L86;
  goto L68;

L68:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1640);
  np4 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t12, &locals.t7));
  if(_sh_ljs_get_bool(np4)) goto L86;
  goto L69;

L69:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1641);
  _sh_ljs_put_by_val_loose_rjs(shr,&locals.t4, &locals.t12, &locals.t10);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1642);
  np4 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t5, &np5));
  if(_sh_ljs_get_bool(np4)) goto L85;
  goto L70;

L70:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1643);
  np4 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t5, &locals.t7));
  if(_sh_ljs_get_bool(np4)) goto L85;
  goto L71;

L71:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1644);
  locals.t15 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &locals.t5);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t13,get_symbols(shUnit)[74] /*src_slot*/, get_read_prop_cache(shUnit) + 1645);
  np4 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t12, &np5));
  if(_sh_ljs_get_bool(np4)) goto L84;
  goto L72;

L72:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1646);
  np4 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t12, &locals.t7));
  if(_sh_ljs_get_bool(np4)) goto L84;
  goto L73;

L73:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1647);
  locals.t8 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &locals.t12);
  locals.t16 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t15,get_symbols(shUnit)[79] /*obs_proj*/, get_read_prop_cache(shUnit) + 1648);
  np4 = _sh_ljs_bool(locals.t16.raw == np3.raw);
  if(_sh_ljs_get_bool(np4)) goto L74;
  goto L77;

L74:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t15,get_symbols(shUnit)[77] /*obs_id*/, get_read_prop_cache(shUnit) + 1649);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1650);
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 9);
  locals.t17 = _sh_ljs_get_global_object(shr);
  locals.t17 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t17, get_symbols(shUnit)[125] /*Array*/, get_read_prop_cache(shUnit) + 1651);
  locals.t18 = _sh_ljs_create_this(shr, &locals.t17, &locals.t17, get_read_prop_cache(shUnit) + 1652);
  frame[8] = locals.t17;
  frame[7] = locals.t17;
  frame[6] = locals.t18;
  frame[5] = locals.t7;
  locals.t17 = _sh_ljs_call(shr, frame, 1);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 1653);
  locals.t4 = _sh_ljs_new_object_with_parent(shr, &locals.t4);
  locals.t17 = _sh_ljs_is_object(locals.t17) ? locals.t17 : locals.t18;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[14] /*buf*/, &locals.t17, get_write_prop_cache(shUnit) + 523);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[15] /*len*/, &locals.t7, get_write_prop_cache(shUnit) + 524);
  np4 = _sh_ljs_double(0);
  goto L75;
L75:
  ;
  // PhiInst
  np8 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np4, &locals.t7));
  if(_sh_ljs_get_bool(np8)) goto L83;
  goto L76;

L76:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t15, get_symbols(shUnit)[79] /*obs_proj*/, &locals.t4, get_write_prop_cache(shUnit) + 525);
  locals.t16 = locals.t4;
  goto L77;
L77:
  ;
  // PhiInst
  np8 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t8, &np5));
  if(_sh_ljs_get_bool(np8)) goto L82;
  goto L78;

L78:
  ;
  locals.t17 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t16,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1654);
  np8 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t8, &locals.t17));
  if(_sh_ljs_get_bool(np8)) goto L82;
  goto L79;

L79:
  ;
  locals.t16 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t16,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1655);
  _sh_ljs_put_by_val_loose_rjs(shr,&locals.t16, &locals.t8, &locals.t10);
  locals.t16 = _sh_ljs_add_rjs_inline(shr, &locals.t12, &np2);
  np8 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t16));
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t13, get_symbols(shUnit)[69] /*track_cursor*/, &np8, get_write_prop_cache(shUnit) + 526);
  locals.t17 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[37] /*stats_edge_reuses*/, get_read_prop_cache(shUnit) + 1656);
  np8 = _sh_ljs_double(((struct HermesValueBase){.raw = 4845873199050653695u}).f64);
  np8 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t17, np8));
  locals.t16 = locals.t17;
  if(_sh_ljs_get_bool(np8)) goto L81;
  goto L80;

L80:
  ;
  locals.t16 = _sh_ljs_add_rjs_inline(shr, &locals.t17, &np2);
  goto L81;
L81:
  ;
  // PhiInst
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[37] /*stats_edge_reuses*/, &locals.t16, get_write_prop_cache(shUnit) + 527);
  locals.t1 = _sh_ljs_double(0);
  goto L455;
L82:
  ;
  locals.t16 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t17 = _sh_ljs_create_this(shr, &locals.t16, &locals.t16, get_read_prop_cache(shUnit) + 1657);
  frame[8] = locals.t16;
  frame[7] = locals.t16;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t16 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t16);

L83:
  ;
  locals.t16 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1658);
  _sh_ljs_put_by_val_numeric_loose_rjs(shr,&locals.t16, np4, &np3);
  np8 = _sh_ljs_double(_sh_ljs_get_double(np4) + _sh_ljs_get_double(np2));
  np4 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np8)));
  goto L75;
L84:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t4, &locals.t4, get_read_prop_cache(shUnit) + 1659);
  frame[8] = locals.t4;
  frame[7] = locals.t4;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t4);

L85:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t4, &locals.t4, get_read_prop_cache(shUnit) + 1660);
  frame[8] = locals.t4;
  frame[7] = locals.t4;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t4);

L86:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t4, &locals.t4, get_read_prop_cache(shUnit) + 1661);
  frame[8] = locals.t4;
  frame[7] = locals.t4;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t4);

L87:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t4, &locals.t4, get_read_prop_cache(shUnit) + 1662);
  frame[8] = locals.t4;
  frame[7] = locals.t4;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t4);

L88:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1663);
  np4 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t5, &np5));
  if(_sh_ljs_get_bool(np4)) goto L105;
  goto L89;

L89:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1664);
  np4 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t5, &locals.t7));
  if(_sh_ljs_get_bool(np4)) goto L105;
  goto L90;

L90:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1665);
  locals.t8 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &locals.t5);
  locals.t17 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t13,get_symbols(shUnit)[75] /*src_proj*/, get_read_prop_cache(shUnit) + 1666);
  np4 = _sh_ljs_bool(locals.t17.raw == np3.raw);
  if(_sh_ljs_get_bool(np4)) goto L91;
  goto L94;

L91:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t13,get_symbols(shUnit)[73] /*src_id*/, get_read_prop_cache(shUnit) + 1667);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1668);
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 9);
  locals.t15 = _sh_ljs_get_global_object(shr);
  locals.t15 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t15, get_symbols(shUnit)[125] /*Array*/, get_read_prop_cache(shUnit) + 1669);
  locals.t16 = _sh_ljs_create_this(shr, &locals.t15, &locals.t15, get_read_prop_cache(shUnit) + 1670);
  frame[8] = locals.t15;
  frame[7] = locals.t15;
  frame[6] = locals.t16;
  frame[5] = locals.t7;
  locals.t15 = _sh_ljs_call(shr, frame, 1);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 1671);
  locals.t4 = _sh_ljs_new_object_with_parent(shr, &locals.t4);
  locals.t15 = _sh_ljs_is_object(locals.t15) ? locals.t15 : locals.t16;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[14] /*buf*/, &locals.t15, get_write_prop_cache(shUnit) + 528);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[15] /*len*/, &locals.t7, get_write_prop_cache(shUnit) + 529);
  np4 = _sh_ljs_double(0);
  goto L92;
L92:
  ;
  // PhiInst
  np8 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np4, &locals.t7));
  if(_sh_ljs_get_bool(np8)) goto L104;
  goto L93;

L93:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t13, get_symbols(shUnit)[75] /*src_proj*/, &locals.t4, get_write_prop_cache(shUnit) + 530);
  locals.t17 = locals.t4;
  goto L94;
L94:
  ;
  // PhiInst
  locals.t19 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[79] /*obs_proj*/, get_read_prop_cache(shUnit) + 1672);
  np8 = _sh_ljs_bool(locals.t19.raw == np3.raw);
  if(_sh_ljs_get_bool(np8)) goto L95;
  goto L98;

L95:
  ;
  locals.t15 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[77] /*obs_id*/, get_read_prop_cache(shUnit) + 1673);
  locals.t16 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t15,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1674);
  locals.t15 = _sh_ljs_load_from_env(locals.t0, 9);
  locals.t18 = _sh_ljs_get_global_object(shr);
  locals.t18 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t18, get_symbols(shUnit)[125] /*Array*/, get_read_prop_cache(shUnit) + 1675);
  locals.t20 = _sh_ljs_create_this(shr, &locals.t18, &locals.t18, get_read_prop_cache(shUnit) + 1676);
  frame[8] = locals.t18;
  frame[7] = locals.t18;
  frame[6] = locals.t20;
  frame[5] = locals.t16;
  locals.t18 = _sh_ljs_call(shr, frame, 1);
  locals.t15 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t15,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 1677);
  locals.t15 = _sh_ljs_new_object_with_parent(shr, &locals.t15);
  locals.t18 = _sh_ljs_is_object(locals.t18) ? locals.t18 : locals.t20;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t15, get_symbols(shUnit)[14] /*buf*/, &locals.t18, get_write_prop_cache(shUnit) + 531);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t15, get_symbols(shUnit)[15] /*len*/, &locals.t16, get_write_prop_cache(shUnit) + 532);
  np8 = _sh_ljs_double(0);
  goto L96;
L96:
  ;
  // PhiInst
  np10 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np8, &locals.t16));
  if(_sh_ljs_get_bool(np10)) goto L103;
  goto L97;

L97:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t8, get_symbols(shUnit)[79] /*obs_proj*/, &locals.t15, get_write_prop_cache(shUnit) + 533);
  locals.t19 = locals.t15;
  goto L98;
L98:
  ;
  // PhiInst
  locals.t18 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[77] /*obs_id*/, get_read_prop_cache(shUnit) + 1678);
  locals.t20 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t18,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1679);
  locals.t21 = _sh_ljs_load_from_env(locals.t0, 33);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t13,get_symbols(shUnit)[73] /*src_id*/, get_read_prop_cache(shUnit) + 1680);
  frame[8] = _sh_ljs_undefined();
  frame[7] = locals.t21;
  frame[6] = _sh_ljs_undefined();
  frame[4] = locals.t5;
  np10 = _sh_ljs_call(shr, frame, 2);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t13,get_symbols(shUnit)[74] /*src_slot*/, get_read_prop_cache(shUnit) + 1681);
  frame[8] = _sh_ljs_undefined();
  frame[7] = locals.t21;
  frame[6] = _sh_ljs_undefined();
  frame[4] = locals.t20;
  np10 = _sh_ljs_call(shr, frame, 2);
  locals.t18 = _sh_ljs_load_from_env(locals.t0, 34);
  frame[8] = _sh_ljs_undefined();
  frame[7] = locals.t18;
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t17;
  frame[4] = locals.t10;
  np10 = _sh_ljs_call(shr, frame, 2);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[77] /*obs_id*/, get_read_prop_cache(shUnit) + 1682);
  frame[8] = _sh_ljs_undefined();
  frame[7] = locals.t21;
  frame[6] = _sh_ljs_undefined();
  frame[4] = locals.t14;
  np10 = _sh_ljs_call(shr, frame, 2);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[78] /*obs_slot*/, get_read_prop_cache(shUnit) + 1683);
  frame[8] = _sh_ljs_undefined();
  frame[7] = locals.t21;
  frame[6] = _sh_ljs_undefined();
  frame[4] = locals.t11;
  np10 = _sh_ljs_call(shr, frame, 2);
  frame[8] = _sh_ljs_undefined();
  frame[7] = locals.t18;
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t19;
  frame[4] = locals.t10;
  np10 = _sh_ljs_call(shr, frame, 2);
  np10 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t12, &locals.t11));
  if(_sh_ljs_get_bool(np10)) goto L99;
  goto L100;

L99:
  ;
  frame[7] = _sh_ljs_load_from_env(locals.t0, 54);
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t2;
  frame[4] = locals.t14;
  frame[3] = locals.t12;
  frame[2] = locals.t11;
  np10 = _sh_ljs_call(shr, frame, 4);
  goto L100;
L100:
  ;
  locals.t18 = _sh_ljs_add_rjs_inline(shr, &locals.t12, &np2);
  np10 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t18));
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t13, get_symbols(shUnit)[69] /*track_cursor*/, &np10, get_write_prop_cache(shUnit) + 534);
  locals.t19 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[38] /*stats_edge_allocs*/, get_read_prop_cache(shUnit) + 1684);
  np10 = _sh_ljs_double(((struct HermesValueBase){.raw = 4845873199050653695u}).f64);
  np10 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t19, np10));
  locals.t18 = locals.t19;
  if(_sh_ljs_get_bool(np10)) goto L102;
  goto L101;

L101:
  ;
  locals.t18 = _sh_ljs_add_rjs_inline(shr, &locals.t19, &np2);
  goto L102;
L102:
  ;
  // PhiInst
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[38] /*stats_edge_allocs*/, &locals.t18, get_write_prop_cache(shUnit) + 535);
  locals.t1 = _sh_ljs_double(0);
  goto L455;
L103:
  ;
  locals.t18 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t15,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1685);
  _sh_ljs_put_by_val_numeric_loose_rjs(shr,&locals.t18, np8, &np3);
  np10 = _sh_ljs_double(_sh_ljs_get_double(np8) + _sh_ljs_get_double(np2));
  np8 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np10)));
  goto L96;
L104:
  ;
  locals.t15 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1686);
  _sh_ljs_put_by_val_numeric_loose_rjs(shr,&locals.t15, np4, &np3);
  np8 = _sh_ljs_double(_sh_ljs_get_double(np4) + _sh_ljs_get_double(np2));
  np4 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np8)));
  goto L92;
L105:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t4, &locals.t4, get_read_prop_cache(shUnit) + 1687);
  frame[8] = locals.t4;
  frame[7] = locals.t4;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t4);

L106:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t4, &locals.t4, get_read_prop_cache(shUnit) + 1688);
  frame[8] = locals.t4;
  frame[7] = locals.t4;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t4);

L107:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t4, &locals.t4, get_read_prop_cache(shUnit) + 1689);
  frame[8] = locals.t4;
  frame[7] = locals.t4;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t4);

L108:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t4, &locals.t4, get_read_prop_cache(shUnit) + 1690);
  frame[8] = locals.t4;
  frame[7] = locals.t4;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t4);

L109:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t4, &locals.t4, get_read_prop_cache(shUnit) + 1691);
  frame[8] = locals.t4;
  frame[7] = locals.t4;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t4);

L110:
  ;
  locals.t4 = _sh_ljs_create_environment(shr, &locals.t0, 2);
  _sh_ljs_store_to_env(shr, locals.t4,locals.t5, 0);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[41] /*call_host*/, get_read_prop_cache(shUnit) + 1692);
  _sh_ljs_store_to_env(shr, locals.t4,locals.t7, 1);
  locals.t7 = _sh_ljs_create_environment(shr, NULL, 2);
  _sh_ljs_store_to_env(shr, locals.t7,locals.t5, 0);
  np3 = _sh_ljs_undefined();
  _sh_ljs_store_to_env(shr, locals.t7,np3, 1);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[41] /*call_host*/, get_read_prop_cache(shUnit) + 1693);
  _sh_ljs_store_to_env(shr, locals.t7,locals.t8, 1);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[19] /*owner*/, get_read_prop_cache(shUnit) + 1694);
  frame[7] = _sh_ljs_load_from_env(locals.t0, 41);
  frame[2] = _sh_ljs_create_closure(shr, &locals.t7, _72__10_, &s_function_info_table[72], shUnit);
  frame[3] = _sh_ljs_create_closure(shr, &locals.t4, _71__9_, &s_function_info_table[71], shUnit);
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t2;
  frame[4] = _sh_ljs_double(1);
  locals.t4 = _sh_ljs_call(shr, frame, 4);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1695);
  np4 = _sh_ljs_double(0);
  np4 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t4, &np4));
  if(_sh_ljs_get_bool(np4)) goto L114;
  goto L111;

L111:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1696);
  np4 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t4, &locals.t10));
  if(_sh_ljs_get_bool(np4)) goto L114;
  goto L112;

L112:
  ;
  np4 = _sh_ljs_double(-3);
  np4 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t8, np4));
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1697);
  locals.t7 = _sh_ljs_get_by_val_rjs(shr,&locals.t7, &locals.t4);
  np5 = _sh_ljs_bool(true);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[67] /*lazy_eval*/, &np5, get_write_prop_cache(shUnit) + 536);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[85] /*handle*/, &np5, get_write_prop_cache(shUnit) + 537);
  locals.t1 = locals.t4;
  if(_sh_ljs_get_bool(np4)) goto L113;
  goto L455;

L113:
  ;
  frame[7] = _sh_ljs_load_from_env(locals.t0, 45);
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t2;
  frame[4] = locals.t4;
  np4 = _sh_ljs_call(shr, frame, 2);
  locals.t1 = locals.t4;
  goto L455;
L114:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t4, &locals.t4, get_read_prop_cache(shUnit) + 1698);
  frame[8] = locals.t4;
  frame[7] = locals.t4;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t4);

L115:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[42] /*profile*/, get_read_prop_cache(shUnit) + 1699);
  if(_sh_ljs_to_boolean(locals.t4)) goto L116;
  goto L131;

L116:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 8);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 1700);
  locals.t12 = _sh_ljs_new_object_with_parent(shr, &locals.t7);
  locals.t7 = _sh_ljs_new_array_with_buffer(shr, shUnit, 6, 6, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t12, get_symbols(shUnit)[14] /*buf*/, &locals.t7, get_write_prop_cache(shUnit) + 538);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t12, get_symbols(shUnit)[15] /*len*/, &np0, get_write_prop_cache(shUnit) + 539);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 1701);
  locals.t11 = _sh_ljs_new_object_with_parent(shr, &locals.t7);
  locals.t7 = _sh_ljs_new_array(shr, 0);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t11, get_symbols(shUnit)[14] /*buf*/, &locals.t7, get_write_prop_cache(shUnit) + 540);
  np8 = _sh_ljs_double(0);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t11, get_symbols(shUnit)[15] /*len*/, &np8, get_write_prop_cache(shUnit) + 541);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 1702);
  locals.t10 = _sh_ljs_new_object_with_parent(shr, &locals.t4);
  locals.t4 = _sh_ljs_new_array(shr, 0);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t10, get_symbols(shUnit)[14] /*buf*/, &locals.t4, get_write_prop_cache(shUnit) + 542);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t10, get_symbols(shUnit)[15] /*len*/, &np8, get_write_prop_cache(shUnit) + 543);
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 18);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 1703);
  locals.t8 = _sh_ljs_new_object_with_parent(shr, &locals.t4);
  locals.t4 = _sh_ljs_new_array(shr, 0);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t8, get_symbols(shUnit)[14] /*buf*/, &locals.t4, get_write_prop_cache(shUnit) + 544);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t8, get_symbols(shUnit)[15] /*len*/, &np8, get_write_prop_cache(shUnit) + 545);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1704);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1705);
  np0 = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_get_global_object(shr);
  np3 = _sh_ljs_double(0);
  goto L117;
L117:
  ;
  // PhiInst
  np10 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np3, &locals.t7));
  if(_sh_ljs_get_bool(np10)) goto L154;
  goto L118;

L118:
  ;
  locals.t14 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1706);
  locals.t13 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1707);
  np10 = _sh_ljs_double(0);
  goto L119;
L119:
  ;
  // PhiInst
  np11 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np10, &locals.t14));
  if(_sh_ljs_get_bool(np11)) goto L132;
  goto L120;

L120:
  ;
  locals.t15 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1708);
  locals.t16 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t15,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1709);
  locals.t15 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[17] /*free*/, get_read_prop_cache(shUnit) + 1710);
  locals.t15 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t15,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1711);
  locals.t15 = _sh_ljs_sub_rjs_inline(shr, &locals.t16, &locals.t15);
  np11 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t15));
  locals.t15 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1712);
  locals.t24 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t15,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1713);
  locals.t17 = _sh_ljs_load_from_env(locals.t0, 17);
  locals.t23 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[32] /*stats_evaluations*/, get_read_prop_cache(shUnit) + 1714);
  locals.t22 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[33] /*stats_cache_hits*/, get_read_prop_cache(shUnit) + 1715);
  locals.t21 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[34] /*stats_dirtyings*/, get_read_prop_cache(shUnit) + 1716);
  locals.t20 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[35] /*stats_cleanings*/, get_read_prop_cache(shUnit) + 1717);
  locals.t19 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[36] /*stats_projection_pru...*/, get_read_prop_cache(shUnit) + 1718);
  locals.t18 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[37] /*stats_edge_reuses*/, get_read_prop_cache(shUnit) + 1719);
  locals.t16 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[38] /*stats_edge_allocs*/, get_read_prop_cache(shUnit) + 1720);
  locals.t15 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[39] /*stats_disposals*/, get_read_prop_cache(shUnit) + 1721);
  locals.t17 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t17,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 1722);
  locals.t17 = _sh_ljs_new_object_with_parent(shr, &locals.t17);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t17, get_symbols(shUnit)[92] /*active_nodes*/, &np11, get_write_prop_cache(shUnit) + 546);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t17, get_symbols(shUnit)[93] /*total_slots*/, &locals.t24, get_write_prop_cache(shUnit) + 547);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t17, get_symbols(shUnit)[94] /*evaluations*/, &locals.t23, get_write_prop_cache(shUnit) + 548);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t17, get_symbols(shUnit)[95] /*cache_hits*/, &locals.t22, get_write_prop_cache(shUnit) + 549);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t17, get_symbols(shUnit)[96] /*dirtyings*/, &locals.t21, get_write_prop_cache(shUnit) + 550);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t17, get_symbols(shUnit)[97] /*cleanings*/, &locals.t20, get_write_prop_cache(shUnit) + 551);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t17, get_symbols(shUnit)[98] /*projection_prunes*/, &locals.t19, get_write_prop_cache(shUnit) + 552);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t17, get_symbols(shUnit)[99] /*edge_reuses*/, &locals.t18, get_write_prop_cache(shUnit) + 553);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t17, get_symbols(shUnit)[100] /*edge_allocs*/, &locals.t16, get_write_prop_cache(shUnit) + 554);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t17, get_symbols(shUnit)[101] /*disposals*/, &locals.t15, get_write_prop_cache(shUnit) + 555);
  locals.t15 = _sh_ljs_load_from_env(locals.t0, 1);
  locals.t15 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t15,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 1723);
  locals.t15 = _sh_ljs_new_object_with_parent(shr, &locals.t15);
  locals.t20 = _sh_ljs_get_string(shr, get_symbols(shUnit)[10] /**/);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t15, get_symbols(shUnit)[45] /*val*/, &locals.t20, get_write_prop_cache(shUnit) + 556);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t15,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 1724);
  locals.t16 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t4, get_symbols(shUnit)[114] /*HermesInternal*/, get_read_prop_cache(shUnit) + 1725);
  frame[7] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t16,get_symbols(shUnit)[115] /*concat*/, get_read_prop_cache(shUnit) + 1726);
  frame[4] = _sh_ljs_get_string(shr, get_symbols(shUnit)[139] /*lorca-graph kinds=*/);
  frame[8] = _sh_ljs_undefined();
  frame[6] = locals.t20;
  locals.t16 = _sh_ljs_call(shr, frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t15, get_symbols(shUnit)[45] /*val*/, &locals.t16, get_write_prop_cache(shUnit) + 557);
  locals.t16 = _sh_ljs_load_from_env(locals.t0, 31);
  frame[8] = _sh_ljs_undefined();
  frame[7] = locals.t16;
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t15;
  frame[4] = locals.t12;
  np11 = _sh_ljs_call(shr, frame, 2);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t15,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 1727);
  locals.t18 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t4, get_symbols(shUnit)[114] /*HermesInternal*/, get_read_prop_cache(shUnit) + 1728);
  frame[7] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t18,get_symbols(shUnit)[115] /*concat*/, get_read_prop_cache(shUnit) + 1729);
  frame[4] = _sh_ljs_get_string(shr, get_symbols(shUnit)[140] /* evals=*/);
  frame[8] = _sh_ljs_undefined();
  frame[6] = locals.t20;
  locals.t18 = _sh_ljs_call(shr, frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t15, get_symbols(shUnit)[45] /*val*/, &locals.t18, get_write_prop_cache(shUnit) + 558);
  locals.t22 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t17,get_symbols(shUnit)[94] /*evaluations*/, get_read_prop_cache(shUnit) + 1730);
  locals.t19 = _sh_ljs_load_from_env(locals.t0, 25);
  locals.t21 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t19,get_symbols(shUnit)[0] /*method_0*/, get_read_prop_cache(shUnit) + 1731);
  locals.t18 = _sh_ljs_load_from_env(locals.t0, 4);
  np12 = _sh_ljs_bool(_sh_ljs_typeof_is(locals.t18, 128));
  if(_sh_ljs_get_bool(np12)) goto L122;
  goto L121;

L121:
  ;
  locals.t18 = _sh_ljs_get_string(shr, get_symbols(shUnit)[108] /*Trying to call a non...*/);
  _sh_throw_type_error(shr, &locals.t18);

L122:
  ;
  frame[7] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t22,get_symbols(shUnit)[109] /*toString*/, get_read_prop_cache(shUnit) + 1732);
  frame[8] = _sh_ljs_undefined();
  frame[6] = locals.t22;
  frame[5] = _sh_ljs_double(10);
  frame[4] = _sh_ljs_call(shr, frame, 1);
  frame[8] = _sh_ljs_undefined();
  frame[7] = locals.t21;
  frame[6] = locals.t19;
  frame[5] = locals.t15;
  locals.t18 = _sh_ljs_call(shr, frame, 2);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t15,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 1733);
  locals.t18 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t4, get_symbols(shUnit)[114] /*HermesInternal*/, get_read_prop_cache(shUnit) + 1734);
  frame[7] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t18,get_symbols(shUnit)[115] /*concat*/, get_read_prop_cache(shUnit) + 1735);
  frame[4] = _sh_ljs_get_string(shr, get_symbols(shUnit)[141] /* hits=*/);
  frame[8] = _sh_ljs_undefined();
  frame[6] = locals.t20;
  locals.t18 = _sh_ljs_call(shr, frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t15, get_symbols(shUnit)[45] /*val*/, &locals.t18, get_write_prop_cache(shUnit) + 559);
  locals.t22 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t17,get_symbols(shUnit)[95] /*cache_hits*/, get_read_prop_cache(shUnit) + 1736);
  locals.t21 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t19,get_symbols(shUnit)[0] /*method_0*/, get_read_prop_cache(shUnit) + 1737);
  if(_sh_ljs_get_bool(np12)) goto L124;
  goto L123;

L123:
  ;
  locals.t18 = _sh_ljs_get_string(shr, get_symbols(shUnit)[108] /*Trying to call a non...*/);
  _sh_throw_type_error(shr, &locals.t18);

L124:
  ;
  frame[7] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t22,get_symbols(shUnit)[109] /*toString*/, get_read_prop_cache(shUnit) + 1738);
  frame[8] = _sh_ljs_undefined();
  frame[6] = locals.t22;
  frame[5] = _sh_ljs_double(10);
  frame[4] = _sh_ljs_call(shr, frame, 1);
  frame[8] = _sh_ljs_undefined();
  frame[7] = locals.t21;
  frame[6] = locals.t19;
  frame[5] = locals.t15;
  locals.t18 = _sh_ljs_call(shr, frame, 2);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t15,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 1739);
  locals.t18 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t4, get_symbols(shUnit)[114] /*HermesInternal*/, get_read_prop_cache(shUnit) + 1740);
  frame[7] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t18,get_symbols(shUnit)[115] /*concat*/, get_read_prop_cache(shUnit) + 1741);
  frame[4] = _sh_ljs_get_string(shr, get_symbols(shUnit)[142] /* prunes=*/);
  frame[8] = _sh_ljs_undefined();
  frame[6] = locals.t20;
  locals.t18 = _sh_ljs_call(shr, frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t15, get_symbols(shUnit)[45] /*val*/, &locals.t18, get_write_prop_cache(shUnit) + 560);
  locals.t22 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t17,get_symbols(shUnit)[98] /*projection_prunes*/, get_read_prop_cache(shUnit) + 1742);
  locals.t21 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t19,get_symbols(shUnit)[0] /*method_0*/, get_read_prop_cache(shUnit) + 1743);
  if(_sh_ljs_get_bool(np12)) goto L126;
  goto L125;

L125:
  ;
  locals.t18 = _sh_ljs_get_string(shr, get_symbols(shUnit)[108] /*Trying to call a non...*/);
  _sh_throw_type_error(shr, &locals.t18);

L126:
  ;
  frame[7] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t22,get_symbols(shUnit)[109] /*toString*/, get_read_prop_cache(shUnit) + 1744);
  frame[8] = _sh_ljs_undefined();
  frame[6] = locals.t22;
  frame[5] = _sh_ljs_double(10);
  frame[4] = _sh_ljs_call(shr, frame, 1);
  frame[8] = _sh_ljs_undefined();
  frame[7] = locals.t21;
  frame[6] = locals.t19;
  frame[5] = locals.t15;
  locals.t18 = _sh_ljs_call(shr, frame, 2);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t15,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 1745);
  locals.t18 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t4, get_symbols(shUnit)[114] /*HermesInternal*/, get_read_prop_cache(shUnit) + 1746);
  frame[7] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t18,get_symbols(shUnit)[115] /*concat*/, get_read_prop_cache(shUnit) + 1747);
  frame[4] = _sh_ljs_get_string(shr, get_symbols(shUnit)[143] /* reuses=*/);
  frame[8] = _sh_ljs_undefined();
  frame[6] = locals.t20;
  locals.t18 = _sh_ljs_call(shr, frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t15, get_symbols(shUnit)[45] /*val*/, &locals.t18, get_write_prop_cache(shUnit) + 561);
  locals.t22 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t17,get_symbols(shUnit)[99] /*edge_reuses*/, get_read_prop_cache(shUnit) + 1748);
  locals.t21 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t19,get_symbols(shUnit)[0] /*method_0*/, get_read_prop_cache(shUnit) + 1749);
  if(_sh_ljs_get_bool(np12)) goto L128;
  goto L127;

L127:
  ;
  locals.t18 = _sh_ljs_get_string(shr, get_symbols(shUnit)[108] /*Trying to call a non...*/);
  _sh_throw_type_error(shr, &locals.t18);

L128:
  ;
  frame[7] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t22,get_symbols(shUnit)[109] /*toString*/, get_read_prop_cache(shUnit) + 1750);
  frame[8] = _sh_ljs_undefined();
  frame[6] = locals.t22;
  frame[5] = _sh_ljs_double(10);
  frame[4] = _sh_ljs_call(shr, frame, 1);
  frame[8] = _sh_ljs_undefined();
  frame[7] = locals.t21;
  frame[6] = locals.t19;
  frame[5] = locals.t15;
  locals.t18 = _sh_ljs_call(shr, frame, 2);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t15,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 1751);
  locals.t18 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t4, get_symbols(shUnit)[114] /*HermesInternal*/, get_read_prop_cache(shUnit) + 1752);
  frame[7] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t18,get_symbols(shUnit)[115] /*concat*/, get_read_prop_cache(shUnit) + 1753);
  frame[4] = _sh_ljs_get_string(shr, get_symbols(shUnit)[144] /* allocs=*/);
  frame[8] = _sh_ljs_undefined();
  frame[6] = locals.t20;
  locals.t18 = _sh_ljs_call(shr, frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t15, get_symbols(shUnit)[45] /*val*/, &locals.t18, get_write_prop_cache(shUnit) + 562);
  locals.t21 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t17,get_symbols(shUnit)[100] /*edge_allocs*/, get_read_prop_cache(shUnit) + 1754);
  locals.t18 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t19,get_symbols(shUnit)[0] /*method_0*/, get_read_prop_cache(shUnit) + 1755);
  if(_sh_ljs_get_bool(np12)) goto L130;
  goto L129;

L129:
  ;
  locals.t17 = _sh_ljs_get_string(shr, get_symbols(shUnit)[108] /*Trying to call a non...*/);
  _sh_throw_type_error(shr, &locals.t17);

L130:
  ;
  frame[7] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t21,get_symbols(shUnit)[109] /*toString*/, get_read_prop_cache(shUnit) + 1756);
  frame[8] = _sh_ljs_undefined();
  frame[6] = locals.t21;
  frame[5] = _sh_ljs_double(10);
  frame[4] = _sh_ljs_call(shr, frame, 1);
  frame[8] = _sh_ljs_undefined();
  frame[7] = locals.t18;
  frame[6] = locals.t19;
  frame[5] = locals.t15;
  locals.t17 = _sh_ljs_call(shr, frame, 2);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t15,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 1757);
  locals.t17 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t4, get_symbols(shUnit)[114] /*HermesInternal*/, get_read_prop_cache(shUnit) + 1758);
  frame[7] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t17,get_symbols(shUnit)[115] /*concat*/, get_read_prop_cache(shUnit) + 1759);
  frame[4] = _sh_ljs_get_string(shr, get_symbols(shUnit)[145] /* observed_signals=*/);
  frame[8] = _sh_ljs_undefined();
  frame[6] = locals.t20;
  locals.t17 = _sh_ljs_call(shr, frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t15, get_symbols(shUnit)[45] /*val*/, &locals.t17, get_write_prop_cache(shUnit) + 563);
  frame[8] = _sh_ljs_undefined();
  frame[7] = locals.t16;
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t15;
  frame[4] = locals.t11;
  np11 = _sh_ljs_call(shr, frame, 2);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t15,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 1760);
  locals.t17 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t4, get_symbols(shUnit)[114] /*HermesInternal*/, get_read_prop_cache(shUnit) + 1761);
  frame[7] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t17,get_symbols(shUnit)[115] /*concat*/, get_read_prop_cache(shUnit) + 1762);
  frame[4] = _sh_ljs_get_string(shr, get_symbols(shUnit)[146] /* unobserved_signals=*/);
  frame[8] = _sh_ljs_undefined();
  frame[6] = locals.t20;
  locals.t17 = _sh_ljs_call(shr, frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t15, get_symbols(shUnit)[45] /*val*/, &locals.t17, get_write_prop_cache(shUnit) + 564);
  frame[8] = _sh_ljs_undefined();
  frame[7] = locals.t16;
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t15;
  frame[4] = locals.t10;
  np11 = _sh_ljs_call(shr, frame, 2);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t15,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 1763);
  locals.t16 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t4, get_symbols(shUnit)[147] /*console*/, get_read_prop_cache(shUnit) + 1764);
  frame[7] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t16,get_symbols(shUnit)[148] /*log*/, get_read_prop_cache(shUnit) + 1765);
  frame[8] = _sh_ljs_undefined();
  frame[6] = locals.t16;
  locals.t15 = _sh_ljs_call(shr, frame, 1);
  goto L131;
L131:
  ;
  locals.t15 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1766);
  locals.t16 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t15,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1767);
  locals.t15 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[17] /*free*/, get_read_prop_cache(shUnit) + 1768);
  locals.t15 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t15,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1769);
  locals.t15 = _sh_ljs_sub_rjs_inline(shr, &locals.t16, &locals.t15);
  locals.t1 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t15));
  locals.t15 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1770);
  locals.t15 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t15,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1771);
  goto L455;
L132:
  ;
  locals.t15 = _sh_ljs_get_by_val_rjs(shr,&locals.t13, &np10);
  locals.t16 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t15,get_symbols(shUnit)[64] /*kind*/, get_read_prop_cache(shUnit) + 1772);
  goto L133;
L133:
  ;
  np11 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np8, locals.t16));
  if(_sh_ljs_get_bool(np11)) goto L142;
  goto L134;

L134:
  ;
  np11 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np2, locals.t16));
  if(_sh_ljs_get_bool(np11)) goto L141;
  goto L135;

L135:
  ;
  np11 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np1, locals.t16));
  if(_sh_ljs_get_bool(np11)) goto L140;
  goto L136;

L136:
  ;
  np11 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np7, locals.t16));
  if(_sh_ljs_get_bool(np11)) goto L139;
  goto L137;

L137:
  ;
  np12 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np6, locals.t16));
  np11 = _sh_ljs_double(4);
  if(_sh_ljs_get_bool(np12)) goto L143;
  goto L138;

L138:
  ;
  np11 = _sh_ljs_double(5);
  goto L143;
L139:
  ;
  np11 = _sh_ljs_double(3);
  goto L143;
L140:
  ;
  np11 = _sh_ljs_double(2);
  goto L143;
L141:
  ;
  np11 = _sh_ljs_double(1);
  goto L143;
L142:
  ;
  np11 = _sh_ljs_double(0);
  goto L143;
L143:
  ;
  // PhiInst
  np12 = _sh_ljs_bool(_sh_ljs_get_double(np11) < _sh_ljs_get_double(np8));
  if(_sh_ljs_get_bool(np12)) goto L153;
  goto L144;

L144:
  ;
  locals.t16 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t12,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1773);
  np13 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &np11, &locals.t16));
  if(_sh_ljs_get_bool(np13)) goto L153;
  goto L145;

L145:
  ;
  locals.t16 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t12,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1774);
  locals.t16 = _sh_ljs_get_by_val_rjs(shr,&locals.t16, &np11);
  locals.t16 = _sh_ljs_add_rjs_inline(shr, &locals.t16, &np2);
  if(_sh_ljs_get_bool(np12)) goto L152;
  goto L146;

L146:
  ;
  locals.t17 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t12,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1775);
  np12 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &np11, &locals.t17));
  if(_sh_ljs_get_bool(np12)) goto L152;
  goto L147;

L147:
  ;
  np12 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t16));
  locals.t16 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t12,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1776);
  _sh_ljs_put_by_val_numeric_loose_rjs(shr,&locals.t16, np11, &np12);
  np11 = _sh_ljs_bool(_sh_ljs_get_double(np11) == _sh_ljs_get_double(np8));
  if(_sh_ljs_get_bool(np11)) goto L148;
  goto L151;

L148:
  ;
  locals.t17 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t15,get_symbols(shUnit)[102] /*observer_count*/, get_read_prop_cache(shUnit) + 1777);
  locals.t16 = _sh_ljs_load_from_env(locals.t0, 33);
  locals.t15 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t15,get_symbols(shUnit)[91] /*id*/, get_read_prop_cache(shUnit) + 1778);
  np11 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t17, np8));
  if(_sh_ljs_get_bool(np11)) goto L150;
  goto L149;

L149:
  ;
  frame[8] = _sh_ljs_undefined();
  frame[7] = locals.t16;
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t11;
  frame[4] = locals.t15;
  np11 = _sh_ljs_call(shr, frame, 2);
  goto L151;
L150:
  ;
  frame[8] = _sh_ljs_undefined();
  frame[7] = locals.t16;
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t10;
  frame[4] = locals.t15;
  np11 = _sh_ljs_call(shr, frame, 2);
  goto L151;
L151:
  ;
  np11 = _sh_ljs_double(_sh_ljs_get_double(np10) + _sh_ljs_get_double(np2));
  np10 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np11)));
  goto L119;
L152:
  ;
  locals.t13 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t14 = _sh_ljs_create_this(shr, &locals.t13, &locals.t13, get_read_prop_cache(shUnit) + 1779);
  frame[8] = locals.t13;
  frame[7] = locals.t13;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t13 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t13);

L153:
  ;
  locals.t13 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t14 = _sh_ljs_create_this(shr, &locals.t13, &locals.t13, get_read_prop_cache(shUnit) + 1780);
  frame[8] = locals.t13;
  frame[7] = locals.t13;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t13 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t13);

L154:
  ;
  locals.t13 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1781);
  np10 = _sh_ljs_bool(_sh_ljs_get_double(np3) < _sh_ljs_get_double(np8));
  if(_sh_ljs_get_bool(np10)) goto L171;
  goto L155;

L155:
  ;
  locals.t14 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t13,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1782);
  np10 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &np3, &locals.t14));
  if(_sh_ljs_get_bool(np10)) goto L171;
  goto L156;

L156:
  ;
  locals.t13 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t13,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1783);
  locals.t16 = _sh_ljs_get_by_val_rjs(shr,&locals.t13, &np3);
  locals.t13 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t16,get_symbols(shUnit)[64] /*kind*/, get_read_prop_cache(shUnit) + 1784);
  goto L157;
L157:
  ;
  np11 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np8, locals.t13));
  np10 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np11)) goto L163;
  goto L158;

L158:
  ;
  np11 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np2, locals.t13));
  np10 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np11)) goto L163;
  goto L159;

L159:
  ;
  np11 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np1, locals.t13));
  np10 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np11)) goto L163;
  goto L160;

L160:
  ;
  np11 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np7, locals.t13));
  np10 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np11)) goto L163;
  goto L161;

L161:
  ;
  np11 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np6, locals.t13));
  np10 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np11)) goto L163;
  goto L162;

L162:
  ;
  np10 = _sh_ljs_bool(true);
  goto L163;
L163:
  ;
  // PhiInst
  if(_sh_ljs_get_bool(np10)) goto L170;
  goto L164;

L164:
  ;
  locals.t13 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t16,get_symbols(shUnit)[84] /*parking*/, get_read_prop_cache(shUnit) + 1785);
  np10 = _sh_ljs_bool(locals.t13.raw == np0.raw);
  locals.t15 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np10)) goto L166;
  goto L165;

L165:
  ;
  locals.t15 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t13,get_symbols(shUnit)[104] /*parked*/, get_read_prop_cache(shUnit) + 1786);
  goto L166;
L166:
  ;
  // PhiInst
  locals.t14 = _sh_ljs_load_from_env(locals.t0, 32);
  locals.t13 = _sh_ljs_load_from_env(locals.t0, 19);
  locals.t22 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t16,get_symbols(shUnit)[64] /*kind*/, get_read_prop_cache(shUnit) + 1787);
  locals.t21 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t16,get_symbols(shUnit)[67] /*lazy_eval*/, get_read_prop_cache(shUnit) + 1788);
  locals.t20 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t16,get_symbols(shUnit)[66] /*state*/, get_read_prop_cache(shUnit) + 1789);
  locals.t19 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t16,get_symbols(shUnit)[19] /*owner*/, get_read_prop_cache(shUnit) + 1790);
  locals.t17 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t16,get_symbols(shUnit)[77] /*obs_id*/, get_read_prop_cache(shUnit) + 1791);
  locals.t18 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t17,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1792);
  locals.t24 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t16,get_symbols(shUnit)[73] /*src_id*/, get_read_prop_cache(shUnit) + 1793);
  locals.t27 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t24,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1794);
  locals.t23 = _sh_ljs_load_from_env(locals.t0, 8);
  np10 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t27, np8));
  if(_sh_ljs_get_bool(np10)) goto L168;
  goto L167;

L167:
  ;
  locals.t17 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t4, get_symbols(shUnit)[125] /*Array*/, get_read_prop_cache(shUnit) + 1795);
  locals.t26 = _sh_ljs_create_this(shr, &locals.t17, &locals.t17, get_read_prop_cache(shUnit) + 1796);
  frame[8] = locals.t17;
  frame[7] = locals.t17;
  frame[6] = locals.t26;
  frame[5] = locals.t27;
  locals.t25 = _sh_ljs_call(shr, frame, 1);
  locals.t17 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t23,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 1797);
  locals.t17 = _sh_ljs_new_object_with_parent(shr, &locals.t17);
  locals.t25 = _sh_ljs_is_object(locals.t25) ? locals.t25 : locals.t26;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t17, get_symbols(shUnit)[14] /*buf*/, &locals.t25, get_write_prop_cache(shUnit) + 565);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t17, get_symbols(shUnit)[15] /*len*/, &locals.t27, get_write_prop_cache(shUnit) + 566);
  frame[7] = _sh_ljs_load_from_env(locals.t0, 30);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t17,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1798);
  frame[3] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t24,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1799);
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[4] = _sh_ljs_double(0);
  frame[2] = _sh_ljs_double(0);
  frame[1] = locals.t27;
  np10 = _sh_ljs_call(shr, frame, 5);
  goto L169;
L168:
  ;
  locals.t23 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t23,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 1800);
  locals.t23 = _sh_ljs_new_object_with_parent(shr, &locals.t23);
  locals.t24 = _sh_ljs_new_array(shr, 0);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t23, get_symbols(shUnit)[14] /*buf*/, &locals.t24, get_write_prop_cache(shUnit) + 567);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t23, get_symbols(shUnit)[15] /*len*/, &np8, get_write_prop_cache(shUnit) + 568);
  locals.t17 = locals.t23;
  goto L169;
L169:
  ;
  // PhiInst
  locals.t16 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t16,get_symbols(shUnit)[86] /*disposed*/, get_read_prop_cache(shUnit) + 1801);
  locals.t13 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t13,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 1802);
  locals.t13 = _sh_ljs_new_object_with_parent(shr, &locals.t13);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t13, get_symbols(shUnit)[91] /*id*/, &np3, get_write_prop_cache(shUnit) + 569);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t13, get_symbols(shUnit)[64] /*kind*/, &locals.t22, get_write_prop_cache(shUnit) + 570);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t13, get_symbols(shUnit)[67] /*lazy_eval*/, &locals.t21, get_write_prop_cache(shUnit) + 571);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t13, get_symbols(shUnit)[66] /*state*/, &locals.t20, get_write_prop_cache(shUnit) + 572);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t13, get_symbols(shUnit)[19] /*owner*/, &locals.t19, get_write_prop_cache(shUnit) + 573);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t13, get_symbols(shUnit)[102] /*observer_count*/, &locals.t18, get_write_prop_cache(shUnit) + 574);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t13, get_symbols(shUnit)[103] /*dependencies*/, &locals.t17, get_write_prop_cache(shUnit) + 575);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t13, get_symbols(shUnit)[86] /*disposed*/, &locals.t16, get_write_prop_cache(shUnit) + 576);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t13, get_symbols(shUnit)[104] /*parked*/, &locals.t15, get_write_prop_cache(shUnit) + 577);
  frame[8] = _sh_ljs_undefined();
  frame[7] = locals.t14;
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t8;
  frame[4] = locals.t13;
  np10 = _sh_ljs_call(shr, frame, 2);
  goto L170;
L170:
  ;
  np10 = _sh_ljs_double(_sh_ljs_get_double(np3) + _sh_ljs_get_double(np2));
  np3 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np10)));
  goto L117;
L171:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t4, &locals.t4, get_read_prop_cache(shUnit) + 1803);
  frame[8] = locals.t4;
  frame[7] = locals.t4;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t4);

L172:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[25] /*runaway*/, get_read_prop_cache(shUnit) + 1804);
  np0 = _sh_ljs_bool(false);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[25] /*runaway*/, &np0, get_write_prop_cache(shUnit) + 578);
  locals.t1 = _sh_ljs_double(0);
  if(_sh_ljs_to_boolean(locals.t4)) goto L173;
  goto L455;

L173:
  ;
  locals.t1 = _sh_ljs_double(1);
  goto L455;
L174:
  ;
  locals.t4 = _sh_ljs_create_environment(shr, NULL, 2);
  _sh_ljs_store_to_env(shr, locals.t4,locals.t5, 0);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[41] /*call_host*/, get_read_prop_cache(shUnit) + 1805);
  _sh_ljs_store_to_env(shr, locals.t4,locals.t7, 1);
  frame[7] = _sh_ljs_load_from_env(locals.t0, 46);
  frame[4] = _sh_ljs_bool(false);
  np0 = _sh_ljs_undefined();
  frame[3] = _sh_ljs_create_closure(shr, &locals.t4, _73__11_, &s_function_info_table[73], shUnit);
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t2;
  locals.t4 = _sh_ljs_call(shr, frame, 3);
  locals.t1 = _sh_ljs_double(0);
  goto L455;
L175:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[19] /*owner*/, get_read_prop_cache(shUnit) + 1806);
  np3 = _sh_ljs_double(0);
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t7, &np3));
  np4 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np5)) goto L176;
  goto L181;

L176:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1807);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1808);
  np5 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t7, &locals.t4));
  np0 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np5)) goto L177;
  goto L180;

L177:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1809);
  np5 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t7, &np3));
  if(_sh_ljs_get_bool(np5)) goto L193;
  goto L178;

L178:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1810);
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t7, &locals.t8));
  if(_sh_ljs_get_bool(np5)) goto L193;
  goto L179;

L179:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1811);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &locals.t7);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[86] /*disposed*/, get_read_prop_cache(shUnit) + 1812);
  np0 = _sh_ljs_bool(!_sh_ljs_to_boolean(locals.t4));
  goto L180;
L180:
  ;
  // PhiInst
  np4 = np0;
  goto L181;
L181:
  ;
  // PhiInst
  np0 = _sh_ljs_undefined();
  locals.t8 = _sh_ljs_undefined();
  if(_sh_ljs_get_bool(np4)) goto L182;
  goto L185;

L182:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1813);
  np3 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t7, &np3));
  if(_sh_ljs_get_bool(np3)) goto L192;
  goto L183;

L183:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1814);
  np3 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t7, &locals.t10));
  if(_sh_ljs_get_bool(np3)) goto L192;
  goto L184;

L184:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1815);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &locals.t7);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[83] /*context*/, get_read_prop_cache(shUnit) + 1816);
  goto L185;
L185:
  ;
  // PhiInst
  goto L186;
L186:
  ;
  // PhiInst
  np3 = _sh_ljs_bool(locals.t8.raw == np0.raw);
  locals.t7 = locals.t8;
  locals.t4 = _sh_ljs_undefined();
  if(_sh_ljs_get_bool(np3)) goto L190;
  goto L187;

L187:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[62] /*key*/, get_read_prop_cache(shUnit) + 1817);
  np3 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t10, locals.t5));
  if(_sh_ljs_get_bool(np3)) goto L189;
  goto L188;

L188:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[87] /*parent*/, get_read_prop_cache(shUnit) + 1818);
  goto L186;
L189:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[88] /*slot*/, get_read_prop_cache(shUnit) + 1819);
  goto L190;
L190:
  ;
  // PhiInst
  np3 = _sh_ljs_bool(locals.t4.raw == np0.raw);
  locals.t1 = locals.t4;
  if(_sh_ljs_get_bool(np3)) goto L191;
  goto L455;

L191:
  ;
  locals.t1 = _sh_ljs_double(-1);
  goto L455;
L192:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t4, &locals.t4, get_read_prop_cache(shUnit) + 1820);
  frame[8] = locals.t4;
  frame[7] = locals.t4;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t4);

L193:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t4, &locals.t4, get_read_prop_cache(shUnit) + 1821);
  frame[8] = locals.t4;
  frame[7] = locals.t4;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t4);

L194:
  ;
  locals.t7 = _sh_ljs_create_environment(shr, NULL, 2);
  _sh_ljs_store_to_env(shr, locals.t7,locals.t3, 0);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[41] /*call_host*/, get_read_prop_cache(shUnit) + 1822);
  _sh_ljs_store_to_env(shr, locals.t7,locals.t4, 1);
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[19] /*owner*/, get_read_prop_cache(shUnit) + 1823);
  np0 = _sh_ljs_double(0);
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t10, &np0));
  np4 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np5)) goto L195;
  goto L200;

L195:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1824);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1825);
  np8 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t10, &locals.t8));
  np5 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np8)) goto L196;
  goto L199;

L196:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1826);
  np8 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t10, &np0));
  if(_sh_ljs_get_bool(np8)) goto L212;
  goto L197;

L197:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1827);
  np8 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t10, &locals.t11));
  if(_sh_ljs_get_bool(np8)) goto L212;
  goto L198;

L198:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1828);
  locals.t8 = _sh_ljs_get_by_val_rjs(shr,&locals.t8, &locals.t10);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[86] /*disposed*/, get_read_prop_cache(shUnit) + 1829);
  np5 = _sh_ljs_bool(!_sh_ljs_to_boolean(locals.t8));
  goto L199;
L199:
  ;
  // PhiInst
  np4 = np5;
  goto L200;
L200:
  ;
  // PhiInst
  if(_sh_ljs_get_bool(np4)) goto L202;
  goto L201;

L201:
  ;
  np4 = _sh_ljs_undefined();
  frame[8] = _sh_ljs_undefined();
  frame[7] = locals.t4;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_double(3);
  frame[4] = locals.t3;
  locals.t4 = _sh_ljs_call(shr, frame, 2);
  np3 = _sh_ljs_bool(false);
  goto L207;
L202:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1830);
  np4 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t10, &np0));
  if(_sh_ljs_get_bool(np4)) goto L211;
  goto L203;

L203:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1831);
  np4 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t10, &locals.t8));
  if(_sh_ljs_get_bool(np4)) goto L211;
  goto L204;

L204:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1832);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &locals.t10);
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[83] /*context*/, get_read_prop_cache(shUnit) + 1833);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1834);
  np4 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t10, &np0));
  if(_sh_ljs_get_bool(np4)) goto L210;
  goto L205;

L205:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1835);
  np4 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t10, &locals.t8));
  if(_sh_ljs_get_bool(np4)) goto L210;
  goto L206;

L206:
  ;
  locals.t8 = _sh_ljs_create_closure(shr, &locals.t7, _72__10_, &s_function_info_table[72], shUnit);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1836);
  locals.t7 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &locals.t10);
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 15);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 1837);
  locals.t4 = _sh_ljs_new_object_with_parent(shr, &locals.t4);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[87] /*parent*/, &locals.t11, get_write_prop_cache(shUnit) + 579);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[62] /*key*/, &locals.t5, get_write_prop_cache(shUnit) + 580);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[88] /*slot*/, &locals.t3, get_write_prop_cache(shUnit) + 581);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[89] /*origin*/, &locals.t10, get_write_prop_cache(shUnit) + 582);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[90] /*release*/, &locals.t8, get_write_prop_cache(shUnit) + 583);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[83] /*context*/, &locals.t4, get_write_prop_cache(shUnit) + 584);
  np3 = _sh_ljs_bool(true);
  goto L207;
L207:
  ;
  // PhiInst
  np0 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np3)) goto L208;
  goto L209;

L208:
  ;
  np0 = _sh_ljs_double(1);
  goto L209;
L209:
  ;
  // PhiInst
  locals.t1 = np0;
  goto L455;
L210:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t4, &locals.t4, get_read_prop_cache(shUnit) + 1838);
  frame[8] = locals.t4;
  frame[7] = locals.t4;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t4);

L211:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t4, &locals.t4, get_read_prop_cache(shUnit) + 1839);
  frame[8] = locals.t4;
  frame[7] = locals.t4;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t4);

L212:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t4, &locals.t4, get_read_prop_cache(shUnit) + 1840);
  frame[8] = locals.t4;
  frame[7] = locals.t4;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t4);

L213:
  ;
  np4 = _sh_ljs_double(0);
  np0 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t5, &np4));
  locals.t1 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np0)) goto L214;
  goto L455;

L214:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1841);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1842);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[17] /*free*/, get_read_prop_cache(shUnit) + 1843);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1844);
  locals.t4 = _sh_ljs_sub_rjs_inline(shr, &locals.t7, &locals.t4);
  np0 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t4));
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1845);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1846);
  np0 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t5, &locals.t4));
  locals.t1 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np0)) goto L215;
  goto L455;

L215:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[42] /*profile*/, get_read_prop_cache(shUnit) + 1847);
  if(_sh_ljs_to_boolean(locals.t4)) goto L216;
  goto L242;

L216:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 1);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 1848);
  locals.t7 = _sh_ljs_new_object_with_parent(shr, &locals.t4);
  locals.t13 = _sh_ljs_get_string(shr, get_symbols(shUnit)[10] /**/);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[45] /*val*/, &locals.t13, get_write_prop_cache(shUnit) + 585);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 1849);
  locals.t4 = _sh_ljs_get_global_object(shr);
  locals.t8 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t4, get_symbols(shUnit)[114] /*HermesInternal*/, get_read_prop_cache(shUnit) + 1850);
  frame[7] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[115] /*concat*/, get_read_prop_cache(shUnit) + 1851);
  frame[4] = _sh_ljs_get_string(shr, get_symbols(shUnit)[149] /*lorca-graph-drop id=*/);
  np0 = _sh_ljs_undefined();
  frame[8] = _sh_ljs_undefined();
  frame[6] = locals.t13;
  locals.t8 = _sh_ljs_call(shr, frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[45] /*val*/, &locals.t8, get_write_prop_cache(shUnit) + 586);
  locals.t11 = _sh_ljs_load_from_env(locals.t0, 25);
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[0] /*method_0*/, get_read_prop_cache(shUnit) + 1852);
  locals.t8 = _sh_ljs_load_from_env(locals.t0, 3);
  np5 = _sh_ljs_bool(_sh_ljs_typeof_is(locals.t8, 128));
  if(_sh_ljs_get_bool(np5)) goto L218;
  goto L217;

L217:
  ;
  locals.t8 = _sh_ljs_get_string(shr, get_symbols(shUnit)[108] /*Trying to call a non...*/);
  _sh_throw_type_error(shr, &locals.t8);

L218:
  ;
  frame[7] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t5,get_symbols(shUnit)[109] /*toString*/, get_read_prop_cache(shUnit) + 1853);
  frame[8] = _sh_ljs_undefined();
  frame[6] = locals.t5;
  frame[5] = _sh_ljs_double(10);
  frame[4] = _sh_ljs_call(shr, frame, 1);
  frame[8] = _sh_ljs_undefined();
  frame[7] = locals.t10;
  frame[6] = locals.t11;
  frame[5] = locals.t7;
  locals.t8 = _sh_ljs_call(shr, frame, 2);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 1854);
  locals.t8 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t4, get_symbols(shUnit)[114] /*HermesInternal*/, get_read_prop_cache(shUnit) + 1855);
  frame[7] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[115] /*concat*/, get_read_prop_cache(shUnit) + 1856);
  frame[4] = _sh_ljs_get_string(shr, get_symbols(shUnit)[150] /* kind=*/);
  frame[8] = _sh_ljs_undefined();
  frame[6] = locals.t13;
  locals.t8 = _sh_ljs_call(shr, frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[45] /*val*/, &locals.t8, get_write_prop_cache(shUnit) + 587);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1857);
  np8 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t5, &np4));
  if(_sh_ljs_get_bool(np8)) goto L282;
  goto L219;

L219:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1858);
  np8 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t5, &locals.t10));
  if(_sh_ljs_get_bool(np8)) goto L282;
  goto L220;

L220:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1859);
  locals.t8 = _sh_ljs_get_by_val_rjs(shr,&locals.t8, &locals.t5);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[64] /*kind*/, get_read_prop_cache(shUnit) + 1860);
  goto L221;
L221:
  ;
  np8 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np4, locals.t8));
  if(_sh_ljs_get_bool(np8)) goto L230;
  goto L222;

L222:
  ;
  np8 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np2, locals.t8));
  if(_sh_ljs_get_bool(np8)) goto L229;
  goto L223;

L223:
  ;
  np8 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np1, locals.t8));
  if(_sh_ljs_get_bool(np8)) goto L228;
  goto L224;

L224:
  ;
  np8 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np7, locals.t8));
  if(_sh_ljs_get_bool(np8)) goto L227;
  goto L225;

L225:
  ;
  np10 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np6, locals.t8));
  np8 = _sh_ljs_double(4);
  if(_sh_ljs_get_bool(np10)) goto L231;
  goto L226;

L226:
  ;
  np8 = _sh_ljs_double(5);
  goto L231;
L227:
  ;
  np8 = _sh_ljs_double(3);
  goto L231;
L228:
  ;
  np8 = _sh_ljs_double(2);
  goto L231;
L229:
  ;
  np8 = _sh_ljs_double(1);
  goto L231;
L230:
  ;
  np8 = _sh_ljs_double(0);
  goto L231;
L231:
  ;
  // PhiInst
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[0] /*method_0*/, get_read_prop_cache(shUnit) + 1861);
  if(_sh_ljs_get_bool(np5)) goto L233;
  goto L232;

L232:
  ;
  locals.t8 = _sh_ljs_get_string(shr, get_symbols(shUnit)[108] /*Trying to call a non...*/);
  _sh_throw_type_error(shr, &locals.t8);

L233:
  ;
  frame[7] = _sh_ljs_get_by_id_rjs_inline(shr,&np8,get_symbols(shUnit)[109] /*toString*/, get_read_prop_cache(shUnit) + 1862);
  frame[8] = _sh_ljs_undefined();
  frame[6] = np8;
  frame[5] = _sh_ljs_double(10);
  frame[4] = _sh_ljs_call(shr, frame, 1);
  frame[8] = _sh_ljs_undefined();
  frame[7] = locals.t10;
  frame[6] = locals.t11;
  frame[5] = locals.t7;
  locals.t8 = _sh_ljs_call(shr, frame, 2);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 1863);
  locals.t8 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t4, get_symbols(shUnit)[114] /*HermesInternal*/, get_read_prop_cache(shUnit) + 1864);
  frame[7] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[115] /*concat*/, get_read_prop_cache(shUnit) + 1865);
  frame[4] = _sh_ljs_get_string(shr, get_symbols(shUnit)[151] /* observers=*/);
  frame[8] = _sh_ljs_undefined();
  frame[6] = locals.t13;
  locals.t8 = _sh_ljs_call(shr, frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[45] /*val*/, &locals.t8, get_write_prop_cache(shUnit) + 588);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1866);
  np8 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t5, &np4));
  if(_sh_ljs_get_bool(np8)) goto L281;
  goto L234;

L234:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1867);
  np8 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t5, &locals.t10));
  if(_sh_ljs_get_bool(np8)) goto L281;
  goto L235;

L235:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1868);
  locals.t8 = _sh_ljs_get_by_val_rjs(shr,&locals.t8, &locals.t5);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[77] /*obs_id*/, get_read_prop_cache(shUnit) + 1869);
  locals.t12 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1870);
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[0] /*method_0*/, get_read_prop_cache(shUnit) + 1871);
  if(_sh_ljs_get_bool(np5)) goto L237;
  goto L236;

L236:
  ;
  locals.t8 = _sh_ljs_get_string(shr, get_symbols(shUnit)[108] /*Trying to call a non...*/);
  _sh_throw_type_error(shr, &locals.t8);

L237:
  ;
  frame[7] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t12,get_symbols(shUnit)[109] /*toString*/, get_read_prop_cache(shUnit) + 1872);
  frame[8] = _sh_ljs_undefined();
  frame[6] = locals.t12;
  frame[5] = _sh_ljs_double(10);
  frame[4] = _sh_ljs_call(shr, frame, 1);
  frame[8] = _sh_ljs_undefined();
  frame[7] = locals.t10;
  frame[6] = locals.t11;
  frame[5] = locals.t7;
  locals.t8 = _sh_ljs_call(shr, frame, 2);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 1873);
  locals.t8 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t4, get_symbols(shUnit)[114] /*HermesInternal*/, get_read_prop_cache(shUnit) + 1874);
  frame[7] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[115] /*concat*/, get_read_prop_cache(shUnit) + 1875);
  frame[4] = _sh_ljs_get_string(shr, get_symbols(shUnit)[152] /* parent=*/);
  frame[8] = _sh_ljs_undefined();
  frame[6] = locals.t13;
  locals.t8 = _sh_ljs_call(shr, frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[45] /*val*/, &locals.t8, get_write_prop_cache(shUnit) + 589);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1876);
  np8 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t5, &np4));
  if(_sh_ljs_get_bool(np8)) goto L280;
  goto L238;

L238:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1877);
  np8 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t5, &locals.t10));
  if(_sh_ljs_get_bool(np8)) goto L280;
  goto L239;

L239:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1878);
  locals.t8 = _sh_ljs_get_by_val_rjs(shr,&locals.t8, &locals.t5);
  locals.t12 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[19] /*owner*/, get_read_prop_cache(shUnit) + 1879);
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[0] /*method_0*/, get_read_prop_cache(shUnit) + 1880);
  if(_sh_ljs_get_bool(np5)) goto L241;
  goto L240;

L240:
  ;
  locals.t8 = _sh_ljs_get_string(shr, get_symbols(shUnit)[108] /*Trying to call a non...*/);
  _sh_throw_type_error(shr, &locals.t8);

L241:
  ;
  frame[7] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t12,get_symbols(shUnit)[109] /*toString*/, get_read_prop_cache(shUnit) + 1881);
  frame[8] = _sh_ljs_undefined();
  frame[6] = locals.t12;
  frame[5] = _sh_ljs_double(10);
  frame[4] = _sh_ljs_call(shr, frame, 1);
  frame[8] = _sh_ljs_undefined();
  frame[7] = locals.t10;
  frame[6] = locals.t11;
  frame[5] = locals.t7;
  locals.t8 = _sh_ljs_call(shr, frame, 2);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[45] /*val*/, get_read_prop_cache(shUnit) + 1882);
  locals.t7 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t4, get_symbols(shUnit)[147] /*console*/, get_read_prop_cache(shUnit) + 1883);
  frame[7] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[148] /*log*/, get_read_prop_cache(shUnit) + 1884);
  frame[8] = _sh_ljs_undefined();
  frame[6] = locals.t7;
  locals.t4 = _sh_ljs_call(shr, frame, 1);
  goto L242;
L242:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1885);
  np3 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t5, &np4));
  if(_sh_ljs_get_bool(np3)) goto L279;
  goto L243;

L243:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1886);
  np3 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t5, &locals.t7));
  if(_sh_ljs_get_bool(np3)) goto L279;
  goto L244;

L244:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1887);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &locals.t5);
  frame[3] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[65] /*generation*/, get_read_prop_cache(shUnit) + 1888);
  frame[7] = _sh_ljs_load_from_env(locals.t0, 42);
  np3 = _sh_ljs_undefined();
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t2;
  frame[4] = locals.t5;
  np5 = _sh_ljs_call(shr, frame, 3);
  locals.t1 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np5)) goto L245;
  goto L455;

L245:
  ;
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t5, &np4));
  locals.t1 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np5)) goto L246;
  goto L455;

L246:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1889);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1890);
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t5, &locals.t4));
  locals.t1 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np5)) goto L455;
  goto L247;

L247:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1891);
  np5 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t5, &np4));
  if(_sh_ljs_get_bool(np5)) goto L278;
  goto L248;

L248:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1892);
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t5, &locals.t7));
  if(_sh_ljs_get_bool(np5)) goto L278;
  goto L249;

L249:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1893);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &locals.t5);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[64] /*kind*/, get_read_prop_cache(shUnit) + 1894);
  goto L250;
L250:
  ;
  np9 = _sh_ljs_bool(false);
  np8 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np4, locals.t7));
  np5 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np8)) goto L256;
  goto L251;

L251:
  ;
  np8 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np2, locals.t7));
  np5 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np8)) goto L256;
  goto L252;

L252:
  ;
  np8 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np1, locals.t7));
  np5 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np8)) goto L256;
  goto L253;

L253:
  ;
  np8 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np7, locals.t7));
  np5 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np8)) goto L256;
  goto L254;

L254:
  ;
  np8 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np6, locals.t7));
  np5 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np8)) goto L256;
  goto L255;

L255:
  ;
  np5 = _sh_ljs_bool(true);
  goto L256;
L256:
  ;
  // PhiInst
  locals.t1 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np5)) goto L455;
  goto L257;

L257:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[85] /*handle*/, &np9, get_write_prop_cache(shUnit) + 590);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[64] /*kind*/, get_read_prop_cache(shUnit) + 1895);
  goto L258;
L258:
  ;
  np5 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np4, locals.t7));
  if(_sh_ljs_get_bool(np5)) goto L263;
  goto L259;

L259:
  ;
  np8 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np2, locals.t7));
  np5 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np8)) goto L264;
  goto L260;

L260:
  ;
  np8 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np1, locals.t7));
  np5 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np8)) goto L264;
  goto L261;

L261:
  ;
  np8 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np7, locals.t7));
  np5 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np8)) goto L264;
  goto L262;

L262:
  ;
  np8 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np6, locals.t7));
  np5 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np8)) goto L264;
  goto L264;

L263:
  ;
  np5 = _sh_ljs_bool(true);
  goto L264;
L264:
  ;
  // PhiInst
  if(_sh_ljs_get_bool(np5)) goto L277;
  goto L265;

L265:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[86] /*disposed*/, get_read_prop_cache(shUnit) + 1896);
  if(_sh_ljs_to_boolean(locals.t7)) goto L277;
  goto L266;

L266:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[19] /*owner*/, get_read_prop_cache(shUnit) + 1897);
  np5 = _sh_ljs_double(-1);
  np5 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t7, np5));
  locals.t1 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np5)) goto L267;
  goto L455;

L267:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[64] /*kind*/, get_read_prop_cache(shUnit) + 1898);
  goto L268;
L268:
  ;
  np8 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np4, locals.t7));
  np5 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np8)) goto L274;
  goto L269;

L269:
  ;
  np8 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np2, locals.t7));
  if(_sh_ljs_get_bool(np8)) goto L273;
  goto L270;

L270:
  ;
  np8 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np1, locals.t7));
  np5 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np8)) goto L274;
  goto L271;

L271:
  ;
  np8 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np7, locals.t7));
  np5 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np8)) goto L274;
  goto L272;

L272:
  ;
  np8 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(np6, locals.t7));
  np5 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np8)) goto L274;
  goto L274;

L273:
  ;
  np5 = _sh_ljs_bool(true);
  goto L274;
L274:
  ;
  // PhiInst
  locals.t1 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np5)) goto L275;
  goto L455;

L275:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[77] /*obs_id*/, get_read_prop_cache(shUnit) + 1899);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1900);
  np5 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t4, np4));
  locals.t1 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np5)) goto L276;
  goto L455;

L276:
  ;
  frame[7] = _sh_ljs_load_from_env(locals.t0, 45);
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t2;
  frame[4] = locals.t5;
  np5 = _sh_ljs_call(shr, frame, 2);
  locals.t1 = _sh_ljs_double(0);
  goto L455;
L277:
  ;
  frame[7] = _sh_ljs_load_from_env(locals.t0, 44);
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t2;
  frame[4] = locals.t5;
  np5 = _sh_ljs_call(shr, frame, 2);
  frame[7] = _sh_ljs_load_from_env(locals.t0, 40);
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t2;
  frame[4] = locals.t5;
  np5 = _sh_ljs_call(shr, frame, 2);
  locals.t1 = _sh_ljs_double(0);
  goto L455;
L278:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t4, &locals.t4, get_read_prop_cache(shUnit) + 1901);
  frame[8] = locals.t4;
  frame[7] = locals.t4;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t4);

L279:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t4, &locals.t4, get_read_prop_cache(shUnit) + 1902);
  frame[8] = locals.t4;
  frame[7] = locals.t4;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t4);

L280:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t4, &locals.t4, get_read_prop_cache(shUnit) + 1903);
  frame[8] = locals.t4;
  frame[7] = locals.t4;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t4);

L281:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t4, &locals.t4, get_read_prop_cache(shUnit) + 1904);
  frame[8] = locals.t4;
  frame[7] = locals.t4;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t4);

L282:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t4, &locals.t4, get_read_prop_cache(shUnit) + 1905);
  frame[8] = locals.t4;
  frame[7] = locals.t4;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t4);

L283:
  ;
  frame[7] = _sh_ljs_load_from_env(locals.t0, 55);
  locals.t4 = _sh_ljs_create_environment(shr, NULL, 2);
  _sh_ljs_store_to_env(shr, locals.t4,locals.t5, 0);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[41] /*call_host*/, get_read_prop_cache(shUnit) + 1906);
  _sh_ljs_store_to_env(shr, locals.t4,locals.t8, 1);
  np0 = _sh_ljs_undefined();
  frame[3] = _sh_ljs_create_closure(shr, &locals.t4, _73__11_, &s_function_info_table[73], shUnit);
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t2;
  frame[4] = locals.t3;
  np0 = _sh_ljs_call(shr, frame, 3);
  locals.t1 = _sh_ljs_double(0);
  goto L455;
L284:
  ;
  frame[7] = _sh_ljs_load_from_env(locals.t0, 42);
  np0 = _sh_ljs_undefined();
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t2;
  frame[4] = locals.t5;
  frame[3] = locals.t3;
  np4 = _sh_ljs_call(shr, frame, 3);
  np3 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np4)) goto L285;
  goto L288;

L285:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1907);
  np4 = _sh_ljs_double(0);
  np4 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t5, &np4));
  if(_sh_ljs_get_bool(np4)) goto L290;
  goto L286;

L286:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1908);
  np4 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t5, &locals.t7));
  if(_sh_ljs_get_bool(np4)) goto L290;
  goto L287;

L287:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1909);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &locals.t5);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[86] /*disposed*/, get_read_prop_cache(shUnit) + 1910);
  np3 = _sh_ljs_bool(!_sh_ljs_to_boolean(locals.t4));
  goto L288;
L288:
  ;
  // PhiInst
  locals.t1 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np3)) goto L289;
  goto L455;

L289:
  ;
  locals.t1 = _sh_ljs_double(1);
  goto L455;
L290:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t4, &locals.t4, get_read_prop_cache(shUnit) + 1911);
  frame[8] = locals.t4;
  frame[7] = locals.t4;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t4);

L291:
  ;
  np0 = _sh_ljs_double(0);
  np3 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t5, &np0));
  locals.t1 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np3)) goto L292;
  goto L455;

L292:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1912);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1913);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[17] /*free*/, get_read_prop_cache(shUnit) + 1914);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1915);
  locals.t4 = _sh_ljs_sub_rjs_inline(shr, &locals.t7, &locals.t4);
  np3 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t4));
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1916);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1917);
  np3 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t5, &locals.t4));
  locals.t1 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np3)) goto L293;
  goto L455;

L293:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1918);
  np0 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t5, &np0));
  if(_sh_ljs_get_bool(np0)) goto L296;
  goto L294;

L294:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1919);
  np0 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t5, &locals.t7));
  if(_sh_ljs_get_bool(np0)) goto L296;
  goto L295;

L295:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1920);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &locals.t5);
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[65] /*generation*/, get_read_prop_cache(shUnit) + 1921);
  goto L455;
L296:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t4, &locals.t4, get_read_prop_cache(shUnit) + 1922);
  frame[8] = locals.t4;
  frame[7] = locals.t4;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t4);

L297:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[19] /*owner*/, get_read_prop_cache(shUnit) + 1923);
  goto L455;
L298:
  ;
  locals.t1 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[18] /*listener*/, get_read_prop_cache(shUnit) + 1924);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[18] /*listener*/, &locals.t5, get_write_prop_cache(shUnit) + 591);
  goto L455;
L299:
  ;
  np0 = _sh_ljs_undefined();
  _sh_ljs_store_to_env(shr, locals.t9,np0, 1);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[41] /*call_host*/, get_read_prop_cache(shUnit) + 1925);
  _sh_ljs_store_to_env(shr, locals.t9,locals.t4, 1);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[19] /*owner*/, get_read_prop_cache(shUnit) + 1926);
  np3 = _sh_ljs_double(-3);
  np3 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t7, np3));
  if(_sh_ljs_get_bool(np3)) goto L314;
  goto L300;

L300:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[19] /*owner*/, get_read_prop_cache(shUnit) + 1927);
  np4 = _sh_ljs_double(0);
  np8 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t8, &np4));
  np5 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np8)) goto L301;
  goto L306;

L301:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1928);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1929);
  np9 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t8, &locals.t7));
  np8 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np9)) goto L302;
  goto L305;

L302:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1930);
  np9 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t8, &np4));
  if(_sh_ljs_get_bool(np9)) goto L313;
  goto L303;

L303:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1931);
  np9 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t8, &locals.t10));
  if(_sh_ljs_get_bool(np9)) goto L313;
  goto L304;

L304:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1932);
  locals.t7 = _sh_ljs_get_by_val_rjs(shr,&locals.t7, &locals.t8);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[86] /*disposed*/, get_read_prop_cache(shUnit) + 1933);
  np8 = _sh_ljs_bool(!_sh_ljs_to_boolean(locals.t7));
  goto L305;
L305:
  ;
  // PhiInst
  np5 = np8;
  goto L306;
L306:
  ;
  // PhiInst
  np3 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np5)) goto L307;
  goto L315;

L307:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1934);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[19] /*owner*/, get_read_prop_cache(shUnit) + 1935);
  np4 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t8, &np4));
  if(_sh_ljs_get_bool(np4)) goto L312;
  goto L308;

L308:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1936);
  np4 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t8, &locals.t10));
  if(_sh_ljs_get_bool(np4)) goto L312;
  goto L309;

L309:
  ;
  locals.t10 = _sh_ljs_create_closure(shr, &locals.t9, _75__13_, &s_function_info_table[75], shUnit);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1937);
  locals.t8 = _sh_ljs_get_by_val_rjs(shr,&locals.t7, &locals.t8);
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t8,get_symbols(shUnit)[82] /*cleanups*/, get_read_prop_cache(shUnit) + 1938);
  np4 = _sh_ljs_bool(locals.t9.raw == np0.raw);
  if(_sh_ljs_get_bool(np4)) goto L311;
  goto L310;

L310:
  ;
  frame[7] = _sh_ljs_load_from_env(locals.t0, 32);
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t9;
  frame[4] = locals.t10;
  np4 = _sh_ljs_call(shr, frame, 2);
  np3 = _sh_ljs_bool(true);
  goto L315;
L311:
  ;
  locals.t7 = _sh_ljs_load_from_env(locals.t0, 14);
  locals.t9 = _sh_ljs_new_array(shr, 1);
  _sh_ljs_define_own_in_dense_array(shr, &locals.t9, &locals.t10, 0);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t7,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 1939);
  locals.t7 = _sh_ljs_new_object_with_parent(shr, &locals.t7);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[14] /*buf*/, &locals.t9, get_write_prop_cache(shUnit) + 592);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t7, get_symbols(shUnit)[15] /*len*/, &np2, get_write_prop_cache(shUnit) + 593);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t8, get_symbols(shUnit)[82] /*cleanups*/, &locals.t7, get_write_prop_cache(shUnit) + 594);
  np3 = _sh_ljs_bool(true);
  goto L315;
L312:
  ;
  locals.t7 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t8 = _sh_ljs_create_this(shr, &locals.t7, &locals.t7, get_read_prop_cache(shUnit) + 1940);
  frame[8] = locals.t7;
  frame[7] = locals.t7;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t7 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t7);

L313:
  ;
  locals.t7 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t8 = _sh_ljs_create_this(shr, &locals.t7, &locals.t7, get_read_prop_cache(shUnit) + 1941);
  frame[8] = locals.t7;
  frame[7] = locals.t7;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t7 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t7);

L314:
  ;
  frame[8] = _sh_ljs_undefined();
  frame[7] = locals.t4;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_double(2);
  frame[4] = locals.t5;
  locals.t4 = _sh_ljs_call(shr, frame, 2);
  np3 = _sh_ljs_bool(false);
  goto L315;
L315:
  ;
  // PhiInst
  np0 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np3)) goto L316;
  goto L317;

L316:
  ;
  np0 = _sh_ljs_double(1);
  goto L317;
L317:
  ;
  // PhiInst
  locals.t1 = np0;
  goto L455;
L318:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[18] /*listener*/, get_read_prop_cache(shUnit) + 1942);
  np0 = _sh_ljs_double(-1);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[18] /*listener*/, &np0, get_write_prop_cache(shUnit) + 595);
  frame[7] = _sh_ljs_load_from_env(locals.t0, 45);
  np0 = _sh_ljs_undefined();
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t2;
  frame[4] = locals.t5;
  np0 = _sh_ljs_call(shr, frame, 2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[18] /*listener*/, &locals.t4, get_write_prop_cache(shUnit) + 596);
  locals.t1 = _sh_ljs_double(0);
  goto L455;
L319:
  ;
  locals.t4 = _sh_ljs_create_environment(shr, NULL, 2);
  np0 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t3, np2));
  if(_sh_ljs_get_bool(np0)) goto L347;
  goto L320;

L320:
  ;
  _sh_ljs_store_to_env(shr, locals.t4,locals.t5, 0);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[41] /*call_host*/, get_read_prop_cache(shUnit) + 1943);
  _sh_ljs_store_to_env(shr, locals.t4,locals.t7, 1);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[19] /*owner*/, get_read_prop_cache(shUnit) + 1944);
  locals.t7 = _sh_ljs_double(-3);
  np0 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t8, locals.t7));
  locals.t7 = _sh_ljs_double(-3);
  if(_sh_ljs_get_bool(np0)) goto L346;
  goto L321;

L321:
  ;
  locals.t12 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[19] /*owner*/, get_read_prop_cache(shUnit) + 1945);
  frame[7] = _sh_ljs_load_from_env(locals.t0, 39);
  np0 = _sh_ljs_undefined();
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t2;
  frame[4] = _sh_ljs_double(4);
  locals.t8 = _sh_ljs_call(shr, frame, 2);
  np5 = _sh_ljs_double(0);
  np8 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t12, &np5));
  np3 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np8)) goto L322;
  goto L327;

L322:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1946);
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1947);
  np9 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t12, &locals.t9));
  np8 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np9)) goto L323;
  goto L326;

L323:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1948);
  np9 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t12, &np5));
  if(_sh_ljs_get_bool(np9)) goto L345;
  goto L324;

L324:
  ;
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1949);
  np9 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t12, &locals.t10));
  if(_sh_ljs_get_bool(np9)) goto L345;
  goto L325;

L325:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1950);
  locals.t9 = _sh_ljs_get_by_val_rjs(shr,&locals.t9, &locals.t12);
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[86] /*disposed*/, get_read_prop_cache(shUnit) + 1951);
  np8 = _sh_ljs_bool(!_sh_ljs_to_boolean(locals.t9));
  goto L326;
L326:
  ;
  // PhiInst
  np3 = np8;
  goto L327;
L327:
  ;
  // PhiInst
  locals.t10 = _sh_ljs_undefined();
  if(_sh_ljs_get_bool(np3)) goto L328;
  goto L331;

L328:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1952);
  np3 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t12, &np5));
  if(_sh_ljs_get_bool(np3)) goto L344;
  goto L329;

L329:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1953);
  np3 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t12, &locals.t11));
  if(_sh_ljs_get_bool(np3)) goto L344;
  goto L330;

L330:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1954);
  locals.t9 = _sh_ljs_get_by_val_rjs(shr,&locals.t9, &locals.t12);
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[83] /*context*/, get_read_prop_cache(shUnit) + 1955);
  goto L331;
L331:
  ;
  // PhiInst
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1956);
  np3 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t8, &np5));
  if(_sh_ljs_get_bool(np3)) goto L343;
  goto L332;

L332:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1957);
  np3 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t8, &locals.t11));
  if(_sh_ljs_get_bool(np3)) goto L343;
  goto L333;

L333:
  ;
  locals.t9 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t9,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1958);
  locals.t9 = _sh_ljs_get_by_val_rjs(shr,&locals.t9, &locals.t8);
  np8 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t12, &np5));
  np3 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np8)) goto L334;
  goto L339;

L334:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1959);
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1960);
  np8 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t12, &locals.t11));
  np4 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np8)) goto L335;
  goto L338;

L335:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1961);
  np5 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t12, &np5));
  if(_sh_ljs_get_bool(np5)) goto L342;
  goto L336;

L336:
  ;
  locals.t13 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1962);
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t12, &locals.t13));
  if(_sh_ljs_get_bool(np5)) goto L342;
  goto L337;

L337:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1963);
  locals.t11 = _sh_ljs_get_by_val_rjs(shr,&locals.t11, &locals.t12);
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[86] /*disposed*/, get_read_prop_cache(shUnit) + 1964);
  np4 = _sh_ljs_bool(!_sh_ljs_to_boolean(locals.t11));
  goto L338;
L338:
  ;
  // PhiInst
  np3 = np4;
  goto L339;
L339:
  ;
  // PhiInst
  locals.t11 = _sh_ljs_double(-1);
  if(_sh_ljs_get_bool(np3)) goto L340;
  goto L341;

L340:
  ;
  locals.t11 = locals.t12;
  goto L341;
L341:
  ;
  // PhiInst
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t9, get_symbols(shUnit)[19] /*owner*/, &locals.t11, get_write_prop_cache(shUnit) + 597);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t9, get_symbols(shUnit)[83] /*context*/, &locals.t10, get_write_prop_cache(shUnit) + 598);
  locals.t7 = locals.t8;
  goto L346;
L342:
  ;
  locals.t8 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t9 = _sh_ljs_create_this(shr, &locals.t8, &locals.t8, get_read_prop_cache(shUnit) + 1965);
  frame[8] = locals.t8;
  frame[7] = locals.t8;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t8 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t8);

L343:
  ;
  locals.t8 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t9 = _sh_ljs_create_this(shr, &locals.t8, &locals.t8, get_read_prop_cache(shUnit) + 1966);
  frame[8] = locals.t8;
  frame[7] = locals.t8;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t8 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t8);

L344:
  ;
  locals.t8 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t9 = _sh_ljs_create_this(shr, &locals.t8, &locals.t8, get_read_prop_cache(shUnit) + 1967);
  frame[8] = locals.t8;
  frame[7] = locals.t8;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t8 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t8);

L345:
  ;
  locals.t8 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t9 = _sh_ljs_create_this(shr, &locals.t8, &locals.t8, get_read_prop_cache(shUnit) + 1968);
  frame[8] = locals.t8;
  frame[7] = locals.t8;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t8 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t8);

L346:
  ;
  // PhiInst
  frame[3] = _sh_ljs_create_closure(shr, &locals.t4, _73__11_, &s_function_info_table[73], shUnit);
  frame[7] = _sh_ljs_load_from_env(locals.t0, 55);
  np0 = _sh_ljs_undefined();
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t2;
  frame[4] = locals.t7;
  np0 = _sh_ljs_call(shr, frame, 3);
  locals.t1 = locals.t7;
  goto L455;
L347:
  ;
  frame[7] = _sh_ljs_load_from_env(locals.t0, 55);
  _sh_ljs_store_to_env(shr, locals.t4,locals.t5, 0);
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[41] /*call_host*/, get_read_prop_cache(shUnit) + 1969);
  _sh_ljs_store_to_env(shr, locals.t4,locals.t8, 1);
  np3 = _sh_ljs_undefined();
  frame[3] = _sh_ljs_create_closure(shr, &locals.t4, _73__11_, &s_function_info_table[73], shUnit);
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t2;
  frame[4] = _sh_ljs_double(-2);
  np3 = _sh_ljs_call(shr, frame, 3);
  locals.t1 = _sh_ljs_double(-2);
  goto L455;
L348:
  ;
  np0 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t3, np2));
  np4 = _sh_ljs_double(2);
  if(_sh_ljs_get_bool(np0)) goto L349;
  goto L350;

L349:
  ;
  np4 = _sh_ljs_double(3);
  goto L350;
L350:
  ;
  // PhiInst
  locals.t4 = _sh_ljs_create_environment(shr, &locals.t0, 2);
  _sh_ljs_store_to_env(shr, locals.t4,locals.t5, 0);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[41] /*call_host*/, get_read_prop_cache(shUnit) + 1970);
  _sh_ljs_store_to_env(shr, locals.t4,locals.t3, 1);
  locals.t3 = _sh_ljs_create_environment(shr, NULL, 2);
  _sh_ljs_store_to_env(shr, locals.t3,locals.t5, 0);
  np0 = _sh_ljs_undefined();
  _sh_ljs_store_to_env(shr, locals.t3,np0, 1);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[41] /*call_host*/, get_read_prop_cache(shUnit) + 1971);
  _sh_ljs_store_to_env(shr, locals.t3,locals.t7, 1);
  goto L351;
L351:
  ;
  np8 = _sh_ljs_bool(_sh_ljs_get_double(np1) == _sh_ljs_get_double(np4));
  if(_sh_ljs_get_bool(np8)) goto L354;
  goto L352;

L352:
  ;
  np1 = _sh_ljs_bool(_sh_ljs_get_double(np7) == _sh_ljs_get_double(np4));
  if(_sh_ljs_get_bool(np1)) goto L354;
  goto L353;

L353:
  ;
  locals.t8 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t8, &locals.t8, get_read_prop_cache(shUnit) + 1972);
  frame[5] = _sh_ljs_get_string(shr, get_symbols(shUnit)[153] /*effect_node: kind mu...*/);
  frame[8] = locals.t8;
  frame[7] = locals.t8;
  frame[6] = _sh_ljs_undefined();
  locals.t7 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t7);

L354:
  ;
  frame[3] = _sh_ljs_create_closure(shr, &locals.t4, _71__9_, &s_function_info_table[71], shUnit);
  frame[2] = _sh_ljs_create_closure(shr, &locals.t3, _72__10_, &s_function_info_table[72], shUnit);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[19] /*owner*/, get_read_prop_cache(shUnit) + 1973);
  frame[7] = _sh_ljs_load_from_env(locals.t0, 41);
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t2;
  frame[4] = np4;
  locals.t3 = _sh_ljs_call(shr, frame, 4);
  np1 = _sh_ljs_double(-3);
  np1 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t4, np1));
  if(_sh_ljs_get_bool(np1)) goto L371;
  goto L355;

L355:
  ;
  goto L356;
L356:
  ;
  np1 = _sh_ljs_double(0);
  np9 = _sh_ljs_bool(_sh_ljs_get_double(np1) == _sh_ljs_get_double(np4));
  np3 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np9)) goto L362;
  goto L357;

L357:
  ;
  np9 = _sh_ljs_bool(_sh_ljs_get_double(np2) == _sh_ljs_get_double(np4));
  np3 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np9)) goto L362;
  goto L358;

L358:
  ;
  np3 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np8)) goto L362;
  goto L359;

L359:
  ;
  np7 = _sh_ljs_bool(_sh_ljs_get_double(np7) == _sh_ljs_get_double(np4));
  if(_sh_ljs_get_bool(np7)) goto L361;
  goto L360;

L360:
  ;
  np4 = _sh_ljs_bool(_sh_ljs_get_double(np6) == _sh_ljs_get_double(np4));
  np3 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np4)) goto L362;
  goto L362;

L361:
  ;
  np3 = _sh_ljs_bool(true);
  goto L362;
L362:
  ;
  // PhiInst
  if(_sh_ljs_get_bool(np3)) goto L363;
  goto L370;

L363:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[21] /*effects*/, get_read_prop_cache(shUnit) + 1974);
  np3 = _sh_ljs_bool(locals.t4.raw == np0.raw);
  if(_sh_ljs_get_bool(np3)) goto L370;
  goto L364;

L364:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1975);
  np1 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t3, &np1));
  if(_sh_ljs_get_bool(np1)) goto L369;
  goto L365;

L365:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1976);
  np1 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t3, &locals.t7));
  if(_sh_ljs_get_bool(np1)) goto L369;
  goto L366;

L366:
  ;
  locals.t8 = _sh_ljs_new_object_with_buffer(shr, shUnit, 2, 1);
  _sh_prstore(shr, &locals.t8, 0, &locals.t3);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1977);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &locals.t3);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[65] /*generation*/, get_read_prop_cache(shUnit) + 1978);
  _sh_prstore(shr, &locals.t8, 1, &locals.t4);
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[21] /*effects*/, get_read_prop_cache(shUnit) + 1979);
  np1 = _sh_ljs_bool(locals.t7.raw == np0.raw);
  if(_sh_ljs_get_bool(np1)) goto L368;
  goto L367;

L367:
  ;
  frame[7] = _sh_ljs_load_from_env(locals.t0, 32);
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t7;
  frame[4] = locals.t8;
  np1 = _sh_ljs_call(shr, frame, 2);
  locals.t1 = locals.t3;
  goto L455;
L368:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 13);
  locals.t7 = _sh_ljs_new_array(shr, 1);
  _sh_ljs_define_own_in_dense_array(shr, &locals.t7, &locals.t8, 0);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[12] /*prototype*/, get_read_prop_cache(shUnit) + 1980);
  locals.t4 = _sh_ljs_new_object_with_parent(shr, &locals.t4);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[14] /*buf*/, &locals.t7, get_write_prop_cache(shUnit) + 599);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[15] /*len*/, &np2, get_write_prop_cache(shUnit) + 600);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[21] /*effects*/, &locals.t4, get_write_prop_cache(shUnit) + 601);
  locals.t1 = locals.t3;
  goto L455;
L369:
  ;
  locals.t4 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t4, &locals.t4, get_read_prop_cache(shUnit) + 1981);
  frame[8] = locals.t4;
  frame[7] = locals.t4;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t4);

L370:
  ;
  frame[7] = _sh_ljs_load_from_env(locals.t0, 50);
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t2;
  frame[4] = locals.t3;
  np1 = _sh_ljs_call(shr, frame, 2);
  locals.t1 = locals.t3;
  goto L455;
L371:
  ;
  frame[7] = _sh_ljs_load_from_env(locals.t0, 45);
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t2;
  frame[4] = locals.t3;
  np0 = _sh_ljs_call(shr, frame, 2);
  locals.t1 = locals.t3;
  goto L455;
L372:
  ;
  locals.t3 = _sh_ljs_create_environment(shr, &locals.t0, 2);
  _sh_ljs_store_to_env(shr, locals.t3,locals.t5, 0);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[41] /*call_host*/, get_read_prop_cache(shUnit) + 1982);
  _sh_ljs_store_to_env(shr, locals.t3,locals.t4, 1);
  locals.t4 = _sh_ljs_create_environment(shr, NULL, 2);
  _sh_ljs_store_to_env(shr, locals.t4,locals.t5, 0);
  np0 = _sh_ljs_undefined();
  _sh_ljs_store_to_env(shr, locals.t4,np0, 1);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[41] /*call_host*/, get_read_prop_cache(shUnit) + 1983);
  _sh_ljs_store_to_env(shr, locals.t4,locals.t6, 1);
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[19] /*owner*/, get_read_prop_cache(shUnit) + 1984);
  frame[7] = _sh_ljs_load_from_env(locals.t0, 41);
  frame[2] = _sh_ljs_create_closure(shr, &locals.t4, _72__10_, &s_function_info_table[72], shUnit);
  frame[3] = _sh_ljs_create_closure(shr, &locals.t3, _71__9_, &s_function_info_table[71], shUnit);
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t2;
  frame[4] = _sh_ljs_double(1);
  locals.t3 = _sh_ljs_call(shr, frame, 4);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1985);
  np1 = _sh_ljs_double(0);
  np1 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t3, &np1));
  if(_sh_ljs_get_bool(np1)) goto L377;
  goto L373;

L373:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1986);
  np1 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t3, &locals.t7));
  if(_sh_ljs_get_bool(np1)) goto L377;
  goto L374;

L374:
  ;
  np1 = _sh_ljs_double(-3);
  np1 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t6, np1));
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1987);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &locals.t3);
  np3 = _sh_ljs_bool(true);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[85] /*handle*/, &np3, get_write_prop_cache(shUnit) + 602);
  if(_sh_ljs_get_bool(np1)) goto L376;
  goto L375;

L375:
  ;
  frame[7] = _sh_ljs_load_from_env(locals.t0, 50);
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t2;
  frame[4] = locals.t3;
  np1 = _sh_ljs_call(shr, frame, 2);
  locals.t1 = locals.t3;
  goto L455;
L376:
  ;
  frame[7] = _sh_ljs_load_from_env(locals.t0, 45);
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t2;
  frame[4] = locals.t3;
  np1 = _sh_ljs_call(shr, frame, 2);
  locals.t1 = locals.t3;
  goto L455;
L377:
  ;
  locals.t3 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t4 = _sh_ljs_create_this(shr, &locals.t3, &locals.t3, get_read_prop_cache(shUnit) + 1988);
  frame[8] = locals.t3;
  frame[7] = locals.t3;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t3);

L378:
  ;
  locals.t3 = _sh_ljs_create_environment(shr, &locals.t0, 2);
  _sh_ljs_store_to_env(shr, locals.t3,locals.t2, 0);
  _sh_ljs_store_to_env(shr, locals.t3,locals.t5, 1);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1989);
  np0 = _sh_ljs_double(0);
  np1 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t5, &np0));
  if(_sh_ljs_get_bool(np1)) goto L382;
  goto L379;

L379:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1990);
  np1 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t5, &locals.t6));
  if(_sh_ljs_get_bool(np1)) goto L382;
  goto L380;

L380:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1991);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &locals.t5);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[77] /*obs_id*/, get_read_prop_cache(shUnit) + 1992);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1993);
  np1 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t4, np0));
  locals.t1 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np1)) goto L455;
  goto L381;

L381:
  ;
  frame[7] = _sh_ljs_load_from_env(locals.t0, 46);
  frame[4] = _sh_ljs_bool(false);
  np1 = _sh_ljs_undefined();
  frame[3] = _sh_ljs_create_closure(shr, &locals.t3, _67__4_, &s_function_info_table[67], shUnit);
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t2;
  locals.t3 = _sh_ljs_call(shr, frame, 3);
  locals.t1 = _sh_ljs_double(0);
  goto L455;
L382:
  ;
  locals.t3 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t4 = _sh_ljs_create_this(shr, &locals.t3, &locals.t3, get_read_prop_cache(shUnit) + 1994);
  frame[8] = locals.t3;
  frame[7] = locals.t3;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t3);

L383:
  ;
  frame[7] = _sh_ljs_load_from_env(locals.t0, 51);
  np0 = _sh_ljs_undefined();
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t2;
  frame[4] = locals.t5;
  frame[3] = _sh_ljs_bool(false);
  np1 = _sh_ljs_call(shr, frame, 3);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 1995);
  np1 = _sh_ljs_double(0);
  np3 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t5, &np1));
  if(_sh_ljs_get_bool(np3)) goto L451;
  goto L384;

L384:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 1996);
  np3 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t5, &locals.t4));
  if(_sh_ljs_get_bool(np3)) goto L451;
  goto L385;

L385:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 1997);
  locals.t3 = _sh_ljs_get_by_val_rjs(shr,&locals.t3, &locals.t5);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[86] /*disposed*/, get_read_prop_cache(shUnit) + 1998);
  locals.t1 = _sh_ljs_double(0);
  if(_sh_ljs_to_boolean(locals.t3)) goto L455;
  goto L386;

L386:
  ;
  locals.t8 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[18] /*listener*/, get_read_prop_cache(shUnit) + 1999);
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t8, &np1));
  locals.t3 = _sh_ljs_bool(true);
  if(_sh_ljs_get_bool(np5)) goto L387;
  goto L390;

L387:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 2000);
  np5 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t8, &np1));
  if(_sh_ljs_get_bool(np5)) goto L450;
  goto L388;

L388:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 2001);
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t8, &locals.t6));
  if(_sh_ljs_get_bool(np5)) goto L450;
  goto L389;

L389:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 2002);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &locals.t8);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[86] /*disposed*/, get_read_prop_cache(shUnit) + 2003);
  goto L390;
L390:
  ;
  // PhiInst
  locals.t1 = _sh_ljs_double(0);
  if(_sh_ljs_to_boolean(locals.t3)) goto L455;
  goto L391;

L391:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 2004);
  np5 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t8, &np1));
  if(_sh_ljs_get_bool(np5)) goto L449;
  goto L392;

L392:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 2005);
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t8, &locals.t4));
  if(_sh_ljs_get_bool(np5)) goto L449;
  goto L393;

L393:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 2006);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t3, &locals.t8);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[68] /*running*/, get_read_prop_cache(shUnit) + 2007);
  if(_sh_ljs_to_boolean(locals.t3)) goto L395;
  goto L394;

L394:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[73] /*src_id*/, get_read_prop_cache(shUnit) + 2008);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 2009);
  goto L396;
L395:
  ;
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[69] /*track_cursor*/, get_read_prop_cache(shUnit) + 2010);
  goto L396;
L396:
  ;
  // PhiInst
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[73] /*src_id*/, get_read_prop_cache(shUnit) + 2011);
  locals.t10 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 2012);
  np5 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t3, &locals.t10));
  np4 = _sh_ljs_bool(false);
  if(_sh_ljs_get_bool(np5)) goto L397;
  goto L400;

L397:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[73] /*src_id*/, get_read_prop_cache(shUnit) + 2013);
  np5 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t3, &np1));
  if(_sh_ljs_get_bool(np5)) goto L448;
  goto L398;

L398:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 2014);
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t3, &locals.t7));
  if(_sh_ljs_get_bool(np5)) goto L448;
  goto L399;

L399:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 2015);
  locals.t6 = _sh_ljs_get_by_val_rjs(shr,&locals.t6, &locals.t3);
  np4 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t6, locals.t5));
  goto L400;
L400:
  ;
  // PhiInst
  if(_sh_ljs_get_bool(np4)) goto L401;
  goto L407;

L401:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[75] /*src_proj*/, get_read_prop_cache(shUnit) + 2016);
  np5 = _sh_ljs_bool(locals.t6.raw == np0.raw);
  np4 = _sh_ljs_bool(true);
  if(_sh_ljs_get_bool(np5)) goto L406;
  goto L402;

L402:
  ;
  np5 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t3, &np1));
  if(_sh_ljs_get_bool(np5)) goto L405;
  goto L403;

L403:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 2017);
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t3, &locals.t7));
  if(_sh_ljs_get_bool(np5)) goto L405;
  goto L404;

L404:
  ;
  locals.t6 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t6,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 2018);
  locals.t6 = _sh_ljs_get_by_val_rjs(shr,&locals.t6, &locals.t3);
  np4 = _sh_ljs_bool(locals.t6.raw == np0.raw);
  goto L406;
L405:
  ;
  locals.t6 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t6, &locals.t6, get_read_prop_cache(shUnit) + 2019);
  frame[8] = locals.t6;
  frame[7] = locals.t6;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t6 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t6);

L406:
  ;
  // PhiInst
  if(_sh_ljs_get_bool(np4)) goto L443;
  goto L407;

L407:
  ;
  frame[7] = _sh_ljs_load_from_env(locals.t0, 52);
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t4;
  frame[4] = locals.t5;
  frame[3] = locals.t3;
  np4 = _sh_ljs_call(shr, frame, 3);
  locals.t1 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np4)) goto L455;
  goto L408;

L408:
  ;
  np4 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t3, &locals.t10));
  if(_sh_ljs_get_bool(np4)) goto L409;
  goto L413;

L409:
  ;
  locals.t6 = _sh_ljs_sub_rjs_inline(shr, &locals.t10, &locals.t3);
  np5 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t6));
  np4 = _sh_ljs_double(8);
  np5 = _sh_ljs_bool(_sh_ljs_get_double(np5) <= _sh_ljs_get_double(np4));
  locals.t9 = locals.t10;
  if(_sh_ljs_get_bool(np5)) goto L411;
  goto L410;

L410:
  ;
  locals.t6 = _sh_ljs_add_rjs_inline(shr, &locals.t3, &np4);
  locals.t9 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t6));
  goto L411;
L411:
  ;
  // PhiInst
  locals.t6 = locals.t3;
  goto L412;
L412:
  ;
  // PhiInst
  np4 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t6, &locals.t9));
  locals.t7 = locals.t6;
  if(_sh_ljs_get_bool(np4)) goto L427;
  goto L413;

L413:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 2020);
  np4 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t5, &np1));
  if(_sh_ljs_get_bool(np4)) goto L426;
  goto L414;

L414:
  ;
  locals.t12 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 2021);
  np4 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t5, &locals.t12));
  if(_sh_ljs_get_bool(np4)) goto L426;
  goto L415;

L415:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 2022);
  locals.t11 = _sh_ljs_get_by_val_rjs(shr,&locals.t11, &locals.t5);
  locals.t12 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[77] /*obs_id*/, get_read_prop_cache(shUnit) + 2023);
  locals.t14 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t12,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 2024);
  locals.t13 = _sh_ljs_load_from_env(locals.t0, 33);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[73] /*src_id*/, get_read_prop_cache(shUnit) + 2025);
  frame[8] = _sh_ljs_undefined();
  frame[7] = locals.t13;
  frame[6] = _sh_ljs_undefined();
  frame[4] = locals.t5;
  np4 = _sh_ljs_call(shr, frame, 2);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[74] /*src_slot*/, get_read_prop_cache(shUnit) + 2026);
  frame[8] = _sh_ljs_undefined();
  frame[7] = locals.t13;
  frame[6] = _sh_ljs_undefined();
  frame[4] = locals.t14;
  np4 = _sh_ljs_call(shr, frame, 2);
  locals.t14 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[75] /*src_proj*/, get_read_prop_cache(shUnit) + 2027);
  np4 = _sh_ljs_bool(locals.t14.raw == np0.raw);
  if(_sh_ljs_get_bool(np4)) goto L417;
  goto L416;

L416:
  ;
  frame[7] = _sh_ljs_load_from_env(locals.t0, 34);
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t14;
  frame[4] = _sh_ljs_undefined();
  np4 = _sh_ljs_call(shr, frame, 2);
  goto L417;
L417:
  ;
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[77] /*obs_id*/, get_read_prop_cache(shUnit) + 2028);
  frame[8] = _sh_ljs_undefined();
  frame[7] = locals.t13;
  frame[6] = _sh_ljs_undefined();
  frame[4] = locals.t8;
  np4 = _sh_ljs_call(shr, frame, 2);
  frame[5] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[78] /*obs_slot*/, get_read_prop_cache(shUnit) + 2029);
  frame[8] = _sh_ljs_undefined();
  frame[7] = locals.t13;
  frame[6] = _sh_ljs_undefined();
  frame[4] = locals.t10;
  np4 = _sh_ljs_call(shr, frame, 2);
  locals.t12 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[79] /*obs_proj*/, get_read_prop_cache(shUnit) + 2030);
  np4 = _sh_ljs_bool(locals.t12.raw == np0.raw);
  if(_sh_ljs_get_bool(np4)) goto L419;
  goto L418;

L418:
  ;
  frame[7] = _sh_ljs_load_from_env(locals.t0, 34);
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t12;
  frame[4] = _sh_ljs_undefined();
  np4 = _sh_ljs_call(shr, frame, 2);
  goto L419;
L419:
  ;
  np4 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t3, &locals.t10));
  if(_sh_ljs_get_bool(np4)) goto L420;
  goto L421;

L420:
  ;
  frame[7] = _sh_ljs_load_from_env(locals.t0, 54);
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t2;
  frame[4] = locals.t8;
  frame[3] = locals.t3;
  frame[2] = locals.t10;
  np4 = _sh_ljs_call(shr, frame, 4);
  goto L421;
L421:
  ;
  locals.t11 = _sh_ljs_add_rjs_inline(shr, &locals.t3, &np2);
  np4 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t11));
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[69] /*track_cursor*/, &np4, get_write_prop_cache(shUnit) + 603);
  np5 = _sh_ljs_double(16);
  np5 = _sh_ljs_bool(_sh_ljs_get_double(np4) > _sh_ljs_get_double(np5));
  if(_sh_ljs_get_bool(np5)) goto L422;
  goto L423;

L422:
  ;
  frame[7] = _sh_ljs_load_from_env(locals.t0, 53);
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t4;
  frame[4] = locals.t5;
  frame[3] = np4;
  np4 = _sh_ljs_call(shr, frame, 3);
  goto L423;
L423:
  ;
  locals.t12 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[38] /*stats_edge_allocs*/, get_read_prop_cache(shUnit) + 2031);
  np4 = _sh_ljs_double(((struct HermesValueBase){.raw = 4845873199050653695u}).f64);
  np4 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t12, np4));
  locals.t11 = locals.t12;
  if(_sh_ljs_get_bool(np4)) goto L425;
  goto L424;

L424:
  ;
  locals.t11 = _sh_ljs_add_rjs_inline(shr, &locals.t12, &np2);
  goto L425;
L425:
  ;
  // PhiInst
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[38] /*stats_edge_allocs*/, &locals.t11, get_write_prop_cache(shUnit) + 604);
  locals.t1 = _sh_ljs_double(0);
  goto L455;
L426:
  ;
  locals.t11 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t12 = _sh_ljs_create_this(shr, &locals.t11, &locals.t11, get_read_prop_cache(shUnit) + 2032);
  frame[8] = locals.t11;
  frame[7] = locals.t11;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t11 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t11);

L427:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[73] /*src_id*/, get_read_prop_cache(shUnit) + 2033);
  np4 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t7, &np1));
  if(_sh_ljs_get_bool(np4)) goto L442;
  goto L428;

L428:
  ;
  locals.t12 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 2034);
  np4 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t7, &locals.t12));
  if(_sh_ljs_get_bool(np4)) goto L442;
  goto L429;

L429:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 2035);
  locals.t11 = _sh_ljs_get_by_val_rjs(shr,&locals.t11, &locals.t7);
  np4 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t11, locals.t5));
  if(_sh_ljs_get_bool(np4)) goto L430;
  goto L436;

L430:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[75] /*src_proj*/, get_read_prop_cache(shUnit) + 2036);
  np5 = _sh_ljs_bool(locals.t11.raw == np0.raw);
  np4 = _sh_ljs_bool(true);
  if(_sh_ljs_get_bool(np5)) goto L435;
  goto L431;

L431:
  ;
  np5 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t7, &np1));
  if(_sh_ljs_get_bool(np5)) goto L434;
  goto L432;

L432:
  ;
  locals.t12 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 2037);
  np5 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t7, &locals.t12));
  if(_sh_ljs_get_bool(np5)) goto L434;
  goto L433;

L433:
  ;
  locals.t11 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t11,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 2038);
  locals.t11 = _sh_ljs_get_by_val_rjs(shr,&locals.t11, &locals.t7);
  np4 = _sh_ljs_bool(locals.t11.raw == np0.raw);
  goto L435;
L434:
  ;
  locals.t11 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t12 = _sh_ljs_create_this(shr, &locals.t11, &locals.t11, get_read_prop_cache(shUnit) + 2039);
  frame[8] = locals.t11;
  frame[7] = locals.t11;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t11 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t11);

L435:
  ;
  // PhiInst
  if(_sh_ljs_get_bool(np4)) goto L437;
  goto L436;

L436:
  ;
  locals.t11 = _sh_ljs_add_rjs_inline(shr, &locals.t7, &np2);
  locals.t6 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t11));
  goto L412;
L437:
  ;
  frame[7] = _sh_ljs_load_from_env(locals.t0, 54);
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t2;
  frame[4] = locals.t8;
  frame[3] = locals.t3;
  frame[2] = locals.t7;
  np3 = _sh_ljs_call(shr, frame, 4);
  locals.t6 = _sh_ljs_add_rjs_inline(shr, &locals.t3, &np2);
  np3 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t6));
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[69] /*track_cursor*/, &np3, get_write_prop_cache(shUnit) + 605);
  np4 = _sh_ljs_double(16);
  np4 = _sh_ljs_bool(_sh_ljs_get_double(np3) > _sh_ljs_get_double(np4));
  if(_sh_ljs_get_bool(np4)) goto L438;
  goto L439;

L438:
  ;
  frame[7] = _sh_ljs_load_from_env(locals.t0, 53);
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t4;
  frame[4] = locals.t5;
  frame[3] = np3;
  np3 = _sh_ljs_call(shr, frame, 3);
  goto L439;
L439:
  ;
  locals.t7 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[37] /*stats_edge_reuses*/, get_read_prop_cache(shUnit) + 2040);
  np3 = _sh_ljs_double(((struct HermesValueBase){.raw = 4845873199050653695u}).f64);
  np3 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t7, np3));
  locals.t6 = locals.t7;
  if(_sh_ljs_get_bool(np3)) goto L441;
  goto L440;

L440:
  ;
  locals.t6 = _sh_ljs_add_rjs_inline(shr, &locals.t7, &np2);
  goto L441;
L441:
  ;
  // PhiInst
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[37] /*stats_edge_reuses*/, &locals.t6, get_write_prop_cache(shUnit) + 606);
  locals.t1 = _sh_ljs_double(0);
  goto L455;
L442:
  ;
  locals.t6 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t7 = _sh_ljs_create_this(shr, &locals.t6, &locals.t6, get_read_prop_cache(shUnit) + 2041);
  frame[8] = locals.t6;
  frame[7] = locals.t6;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t6 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t6);

L443:
  ;
  locals.t3 = _sh_ljs_add_rjs_inline(shr, &locals.t3, &np2);
  np3 = _sh_ljs_double(_sh_ljs_to_int32_rjs_inline(shr, &locals.t3));
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[69] /*track_cursor*/, &np3, get_write_prop_cache(shUnit) + 607);
  np4 = _sh_ljs_double(16);
  np4 = _sh_ljs_bool(_sh_ljs_get_double(np3) > _sh_ljs_get_double(np4));
  if(_sh_ljs_get_bool(np4)) goto L444;
  goto L445;

L444:
  ;
  frame[7] = _sh_ljs_load_from_env(locals.t0, 53);
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t4;
  frame[4] = locals.t5;
  frame[3] = np3;
  np3 = _sh_ljs_call(shr, frame, 3);
  goto L445;
L445:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[37] /*stats_edge_reuses*/, get_read_prop_cache(shUnit) + 2042);
  np3 = _sh_ljs_double(((struct HermesValueBase){.raw = 4845873199050653695u}).f64);
  np3 = _sh_ljs_bool(_sh_ljs_strict_equal_inline(locals.t4, np3));
  locals.t3 = locals.t4;
  if(_sh_ljs_get_bool(np3)) goto L447;
  goto L446;

L446:
  ;
  locals.t3 = _sh_ljs_add_rjs_inline(shr, &locals.t4, &np2);
  goto L447;
L447:
  ;
  // PhiInst
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[37] /*stats_edge_reuses*/, &locals.t3, get_write_prop_cache(shUnit) + 608);
  locals.t1 = _sh_ljs_double(0);
  goto L455;
L448:
  ;
  locals.t3 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t4 = _sh_ljs_create_this(shr, &locals.t3, &locals.t3, get_read_prop_cache(shUnit) + 2043);
  frame[8] = locals.t3;
  frame[7] = locals.t3;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t3);

L449:
  ;
  locals.t3 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t4 = _sh_ljs_create_this(shr, &locals.t3, &locals.t3, get_read_prop_cache(shUnit) + 2044);
  frame[8] = locals.t3;
  frame[7] = locals.t3;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t3);

L450:
  ;
  locals.t3 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t4 = _sh_ljs_create_this(shr, &locals.t3, &locals.t3, get_read_prop_cache(shUnit) + 2045);
  frame[8] = locals.t3;
  frame[7] = locals.t3;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t3);

L451:
  ;
  locals.t3 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t4 = _sh_ljs_create_this(shr, &locals.t3, &locals.t3, get_read_prop_cache(shUnit) + 2046);
  frame[8] = locals.t3;
  frame[7] = locals.t3;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t3);

L452:
  ;
  frame[7] = _sh_ljs_load_from_env(locals.t0, 39);
  np1 = _sh_ljs_double(0);
  np0 = _sh_ljs_undefined();
  frame[8] = _sh_ljs_undefined();
  frame[6] = _sh_ljs_undefined();
  frame[5] = locals.t2;
  frame[4] = _sh_ljs_double(0);
  locals.t3 = _sh_ljs_call(shr, frame, 2);
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[16] /*nodes*/, get_read_prop_cache(shUnit) + 2047);
  np1 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &locals.t3, &np1));
  if(_sh_ljs_get_bool(np1)) goto L460;
  goto L453;

L453:
  ;
  locals.t5 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 2048);
  np1 = _sh_ljs_bool(_sh_ljs_greater_equal_rjs_inline(shr, &locals.t3, &locals.t5));
  if(_sh_ljs_get_bool(np1)) goto L460;
  goto L454;

L454:
  ;
  locals.t4 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t4,get_symbols(shUnit)[14] /*buf*/, get_read_prop_cache(shUnit) + 2049);
  locals.t4 = _sh_ljs_get_by_val_rjs(shr,&locals.t4, &locals.t3);
  np1 = _sh_ljs_bool(true);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t4, get_symbols(shUnit)[85] /*handle*/, &np1, get_write_prop_cache(shUnit) + 609);
  locals.t1 = locals.t3;
  goto L455;
L455:
  ;
  // PhiInst
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[24] /*failures*/, get_read_prop_cache(shUnit) + 2050);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t3,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 2051);
  np1 = _sh_ljs_double(0);
  np2 = _sh_ljs_bool(_sh_ljs_greater_rjs_inline(shr, &locals.t3, &np1));
  if(_sh_ljs_get_bool(np2)) goto L456;
  goto L459;

L456:
  ;
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[24] /*failures*/, get_read_prop_cache(shUnit) + 2052);
  locals.t3 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[15] /*len*/, get_read_prop_cache(shUnit) + 2053);
  np2 = _sh_ljs_bool(_sh_ljs_less_equal_rjs_inline(shr, &np1, &locals.t3));
  if(_sh_ljs_get_bool(np2)) goto L458;
  goto L457;

L457:
  ;
  locals.t3 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t4 = _sh_ljs_create_this(shr, &locals.t3, &locals.t3, get_read_prop_cache(shUnit) + 2054);
  frame[8] = locals.t3;
  frame[7] = locals.t3;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t3);

L458:
  ;
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[15] /*len*/, &np1, get_write_prop_cache(shUnit) + 610);
  goto L459;
L459:
  ;
  _sh_leave(shr, &locals.head, frame);
  return locals.t1;

L460:
  ;
  locals.t0 = _sh_ljs_load_from_env(locals.t0, 0);
  locals.t1 = _sh_ljs_create_this(shr, &locals.t0, &locals.t0, get_read_prop_cache(shUnit) + 2055);
  frame[8] = locals.t0;
  frame[7] = locals.t0;
  frame[6] = _sh_ljs_undefined();
  frame[5] = _sh_ljs_undefined();
  locals.t0 = _sh_ljs_call(shr, frame, 1);
  _sh_throw(shr, locals.t0);
}
static unsigned char s_literal_val_buffer[27] = {6,2,118,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,};
static unsigned char s_obj_key_buffer[23] = {86,0,0,1,0,2,0,3,0,4,0,5,0,82,6,0,7,0,82,8,0,9,0,};
static const SHShapeTableEntry s_obj_shape_table[] = {
  { .key_buffer_offset = 0, .num_props = 6 },
  { .key_buffer_offset = 13, .num_props = 2 },
  { .key_buffer_offset = 18, .num_props = 2 },
};

static const SHSrcLoc s_source_locations[] = {
  { .filename_idx = 10, .line = 0, .column = 0 },
};

static SHNativeFuncInfo s_function_info_table[] = {
  { .name_index = 154, .arg_count = 0, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 155, .arg_count = 1, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 156, .arg_count = 3, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 157, .arg_count = 2, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 158, .arg_count = 1, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 159, .arg_count = 3, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 160, .arg_count = 2, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 161, .arg_count = 2, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 162, .arg_count = 7, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 163, .arg_count = 6, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 164, .arg_count = 24, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 165, .arg_count = 2, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 166, .arg_count = 2, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 167, .arg_count = 24, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 168, .arg_count = 2, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 169, .arg_count = 2, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 170, .arg_count = 2, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 171, .arg_count = 5, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 172, .arg_count = 2, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 173, .arg_count = 10, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 174, .arg_count = 2, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 175, .arg_count = 9, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 176, .arg_count = 3, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 177, .arg_count = 0, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 178, .arg_count = 0, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 179, .arg_count = 1, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 180, .arg_count = 0, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 181, .arg_count = 3, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 182, .arg_count = 5, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 183, .arg_count = 2, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 184, .arg_count = 2, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 185, .arg_count = 2, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 186, .arg_count = 2, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 187, .arg_count = 2, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 188, .arg_count = 4, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 189, .arg_count = 2, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 190, .arg_count = 2, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 191, .arg_count = 2, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 192, .arg_count = 2, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 193, .arg_count = 1, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 194, .arg_count = 3, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 195, .arg_count = 1, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 196, .arg_count = 3, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 197, .arg_count = 2, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 198, .arg_count = 2, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 199, .arg_count = 4, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 200, .arg_count = 3, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 201, .arg_count = 3, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 202, .arg_count = 2, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 203, .arg_count = 2, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 204, .arg_count = 3, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 205, .arg_count = 1, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 206, .arg_count = 2, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 207, .arg_count = 3, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 208, .arg_count = 2, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 209, .arg_count = 3, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 210, .arg_count = 3, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 211, .arg_count = 3, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 212, .arg_count = 4, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 213, .arg_count = 3, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 214, .arg_count = 0, .prohibit_invoke = 0, .kind = 0 },
  { .name_index = 215, .arg_count = 0, .prohibit_invoke = 1, .kind = 0 },
  { .name_index = 216, .arg_count = 2, .prohibit_invoke = 1, .kind = 0 },
  { .name_index = 217, .arg_count = 2, .prohibit_invoke = 1, .kind = 0 },
  { .name_index = 218, .arg_count = 2, .prohibit_invoke = 1, .kind = 0 },
  { .name_index = 10, .arg_count = 0, .prohibit_invoke = 1, .kind = 0 },
  { .name_index = 10, .arg_count = 0, .prohibit_invoke = 1, .kind = 0 },
  { .name_index = 10, .arg_count = 0, .prohibit_invoke = 1, .kind = 0 },
  { .name_index = 10, .arg_count = 0, .prohibit_invoke = 1, .kind = 0 },
  { .name_index = 10, .arg_count = 0, .prohibit_invoke = 1, .kind = 0 },
  { .name_index = 10, .arg_count = 0, .prohibit_invoke = 1, .kind = 0 },
  { .name_index = 10, .arg_count = 0, .prohibit_invoke = 1, .kind = 0 },
  { .name_index = 10, .arg_count = 0, .prohibit_invoke = 1, .kind = 0 },
  { .name_index = 10, .arg_count = 0, .prohibit_invoke = 1, .kind = 0 },
  { .name_index = 10, .arg_count = 0, .prohibit_invoke = 1, .kind = 0 },
  { .name_index = 10, .arg_count = 0, .prohibit_invoke = 1, .kind = 0 },
  { .name_index = 10, .arg_count = 3, .prohibit_invoke = 1, .kind = 0 },
  { .name_index = 10, .arg_count = 3, .prohibit_invoke = 1, .kind = 0 },
};
static const char s_ascii_pool[] = {
  'm', 'e', 't', 'h', 'o', 'd', '_', '0', '\0',
  'm', 'e', 't', 'h', 'o', 'd', '_', '1', '\0',
  'm', 'e', 't', 'h', 'o', 'd', '_', '2', '\0',
  'm', 'e', 't', 'h', 'o', 'd', '_', '3', '\0',
  'm', 'e', 't', 'h', 'o', 'd', '_', '4', '\0',
  'm', 'e', 't', 'h', 'o', 'd', '_', '5', '\0',
  's', 'e', 'l', 'f', '\0',
  'm', 'e', 't', 'h', 'o', 'd', '_', 't', 'a', 'b', 'l', 'e', '\0',
  '_', '0', '\0',
  '_', '1', '\0',
  '\0',
  'E', 'r', 'r', 'o', 'r', '\0',
  'p', 'r', 'o', 't', 'o', 't', 'y', 'p', 'e', '\0',
  '$', 't', 'a', 'g', '\0',
  'b', 'u', 'f', '\0',
  'l', 'e', 'n', '\0',
  'n', 'o', 'd', 'e', 's', '\0',
  'f', 'r', 'e', 'e', '\0',
  'l', 'i', 's', 't', 'e', 'n', 'e', 'r', '\0',
  'o', 'w', 'n', 'e', 'r', '\0',
  'u', 'p', 'd', 'a', 't', 'e', 's', '\0',
  'e', 'f', 'f', 'e', 'c', 't', 's', '\0',
  'e', 'x', 'e', 'c', '\0',
  'r', 'u', 'n', 's', '\0',
  'f', 'a', 'i', 'l', 'u', 'r', 'e', 's', '\0',
  'r', 'u', 'n', 'a', 'w', 'a', 'y', '\0',
  'p', 'a', 'r', 'k', 'e', 'd', '_', 'c', 'o', 'u', 'n', 't', '\0',
  'd', 'i', 'r', 't', 'y', '_', 's', 't', 'a', 'c', 'k', '\0',
  'a', 'n', 'c', 'e', 's', 't', 'o', 'r', 's', '_', 'b', 'u', 'f', '\0',
  'q', 'u', 'e', 'u', 'e', '_', 'p', 'o', 'o', 'l', '\0',
  'o', 'n', '_', 's', 'c', 'h', 'e', 'd', 'u', 'l', 'e', '\0',
  'n', 'o', 't', 'i', 'f', 'i', 'e', 'd', '_', 'i', 'n', '_', 'r', 'o', 'u', 'n', 'd', '\0',
  's', 't', 'a', 't', 's', '_', 'e', 'v', 'a', 'l', 'u', 'a', 't', 'i', 'o', 'n', 's', '\0',
  's', 't', 'a', 't', 's', '_', 'c', 'a', 'c', 'h', 'e', '_', 'h', 'i', 't', 's', '\0',
  's', 't', 'a', 't', 's', '_', 'd', 'i', 'r', 't', 'y', 'i', 'n', 'g', 's', '\0',
  's', 't', 'a', 't', 's', '_', 'c', 'l', 'e', 'a', 'n', 'i', 'n', 'g', 's', '\0',
  's', 't', 'a', 't', 's', '_', 'p', 'r', 'o', 'j', 'e', 'c', 't', 'i', 'o', 'n', '_', 'p', 'r', 'u', 'n', 'e', 's', '\0',
  's', 't', 'a', 't', 's', '_', 'e', 'd', 'g', 'e', '_', 'r', 'e', 'u', 's', 'e', 's', '\0',
  's', 't', 'a', 't', 's', '_', 'e', 'd', 'g', 'e', '_', 'a', 'l', 'l', 'o', 'c', 's', '\0',
  's', 't', 'a', 't', 's', '_', 'd', 'i', 's', 'p', 'o', 's', 'a', 'l', 's', '\0',
  'g', 'r', 'a', 'p', 'h', '\0',
  'c', 'a', 'l', 'l', '_', 'h', 'o', 's', 't', '\0',
  'p', 'r', 'o', 'f', 'i', 'l', 'e', '\0',
  'g', 'l', 'o', 'b', 'a', 'l', 'T', 'h', 'i', 's', '\0',
  '_', '_', 'h', 'o', 'l', 't', 'R', 'e', 'a', 'c', 't', 'i', 'v', 'e', 'O', 'p', '\0',
  'v', 'a', 'l', '\0',
  's', 't', 'r', '\0',
  's', 't', 'a', 'r', 't', '\0',
  'e', 'n', 'd', '\0',
  'f', '\0',
  's', 'i', 'z', 'e', '_', 'h', 'i', 'n', 't', '\0',
  'e', 'n', 't', 'r', 'i', 'e', 's', '\0',
  's', 'i', 'z', 'e', '\0',
  'c', 'a', 'p', 'a', 'c', 'i', 't', 'y', '\0',
  'c', 'a', 'p', 'a', 'c', 'i', 't', 'y', '_', 'm', 'a', 's', 'k', '\0',
  'g', 'r', 'o', 'w', '_', 'a', 't', '\0',
  'h', 'e', 'a', 'd', '\0',
  't', 'a', 'i', 'l', '\0',
  'p', 'r', 'e', 'v', '\0',
  'n', 'e', 'x', 't', '\0',
  'p', 's', 'l', '\0',
  'h', 'a', 's', 'h', '\0',
  'k', 'e', 'y', '\0',
  'v', 'a', 'l', 'u', 'e', '\0',
  'k', 'i', 'n', 'd', '\0',
  'g', 'e', 'n', 'e', 'r', 'a', 't', 'i', 'o', 'n', '\0',
  's', 't', 'a', 't', 'e', '\0',
  'l', 'a', 'z', 'y', '_', 'e', 'v', 'a', 'l', '\0',
  'r', 'u', 'n', 'n', 'i', 'n', 'g', '\0',
  't', 'r', 'a', 'c', 'k', '_', 'c', 'u', 'r', 's', 'o', 'r', '\0',
  'r', 'u', 'n', '\0',
  'o', 'n', '_', 'r', 'e', 'l', 'e', 'a', 's', 'e', '\0',
  'u', 'p', 'd', 'a', 't', 'e', 'd', '_', 'a', 't', '\0',
  's', 'r', 'c', '_', 'i', 'd', '\0',
  's', 'r', 'c', '_', 's', 'l', 'o', 't', '\0',
  's', 'r', 'c', '_', 'p', 'r', 'o', 'j', '\0',
  's', 'r', 'c', '_', 's', 'e', 'e', 'n', '\0',
  'o', 'b', 's', '_', 'i', 'd', '\0',
  'o', 'b', 's', '_', 's', 'l', 'o', 't', '\0',
  'o', 'b', 's', '_', 'p', 'r', 'o', 'j', '\0',
  'o', 'w', 'n', 'e', 'r', '_', 's', 'l', 'o', 't', '\0',
  'o', 'w', 'n', 'e', 'd', '\0',
  'c', 'l', 'e', 'a', 'n', 'u', 'p', 's', '\0',
  'c', 'o', 'n', 't', 'e', 'x', 't', '\0',
  'p', 'a', 'r', 'k', 'i', 'n', 'g', '\0',
  'h', 'a', 'n', 'd', 'l', 'e', '\0',
  'd', 'i', 's', 'p', 'o', 's', 'e', 'd', '\0',
  'p', 'a', 'r', 'e', 'n', 't', '\0',
  's', 'l', 'o', 't', '\0',
  'o', 'r', 'i', 'g', 'i', 'n', '\0',
  'r', 'e', 'l', 'e', 'a', 's', 'e', '\0',
  'i', 'd', '\0',
  'a', 'c', 't', 'i', 'v', 'e', '_', 'n', 'o', 'd', 'e', 's', '\0',
  't', 'o', 't', 'a', 'l', '_', 's', 'l', 'o', 't', 's', '\0',
  'e', 'v', 'a', 'l', 'u', 'a', 't', 'i', 'o', 'n', 's', '\0',
  'c', 'a', 'c', 'h', 'e', '_', 'h', 'i', 't', 's', '\0',
  'd', 'i', 'r', 't', 'y', 'i', 'n', 'g', 's', '\0',
  'c', 'l', 'e', 'a', 'n', 'i', 'n', 'g', 's', '\0',
  'p', 'r', 'o', 'j', 'e', 'c', 't', 'i', 'o', 'n', '_', 'p', 'r', 'u', 'n', 'e', 's', '\0',
  'e', 'd', 'g', 'e', '_', 'r', 'e', 'u', 's', 'e', 's', '\0',
  'e', 'd', 'g', 'e', '_', 'a', 'l', 'l', 'o', 'c', 's', '\0',
  'd', 'i', 's', 'p', 'o', 's', 'a', 'l', 's', '\0',
  'o', 'b', 's', 'e', 'r', 'v', 'e', 'r', '_', 'c', 'o', 'u', 'n', 't', '\0',
  'd', 'e', 'p', 'e', 'n', 'd', 'e', 'n', 'c', 'i', 'e', 's', '\0',
  'p', 'a', 'r', 'k', 'e', 'd', '\0',
  'l', 'e', 'n', 'g', 't', 'h', '\0',
  'I', 'n', 'd', 'e', 'x', ' ', 'o', 'u', 't', ' ', 'o', 'f', ' ', 'b', 'o', 'u', 'n', 'd', 's', '\0',
  '[', '\0',
  'T', 'r', 'y', 'i', 'n', 'g', ' ', 't', 'o', ' ', 'c', 'a', 'l', 'l', ' ', 'a', ' ', 'n', 'o', 'n', '-', 'f', 'u', 'n', 'c', 't', 'i', 'o', 'n', '\0',
  't', 'o', 'S', 't', 'r', 'i', 'n', 'g', '\0',
  ',', ' ', '\0',
  ']', '\0',
  'S', 't', 'r', 'i', 'n', 'g', '\0',
  'f', 'r', 'o', 'm', 'C', 'o', 'd', 'e', 'P', 'o', 'i', 'n', 't', '\0',
  'H', 'e', 'r', 'm', 'e', 's', 'I', 'n', 't', 'e', 'r', 'n', 'a', 'l', '\0',
  'c', 'o', 'n', 'c', 'a', 't', '\0',
  'c', 'h', 'a', 'r', 'C', 'o', 'd', 'e', 'A', 't', '\0',
  's', 'u', 'b', 's', 't', 'r', 'i', 'n', 'g', '\0',
  'M', 'a', 't', 'h', '\0',
  'i', 'm', 'u', 'l', '\0',
  'b', 'o', 'u', 'n', 'd', 's', ' ', 'c', 'h', 'e', 'c', 'k', ' ', 'f', 'a', 'i', 'l', 'e', 'd', ':', ' ', 'a', 'l', 'l', 'o', 'c', 'a', 't', 'e', '_', 'l', 'e', 'n', ' ', '=', ' ', '\0',
  ',', ' ', 's', 'r', 'c', '_', 'o', 'f', 'f', 's', 'e', 't', ' ', '=', ' ', '\0',
  ',', ' ', 'd', 's', 't', '_', 'o', 'f', 'f', 's', 'e', 't', ' ', '=', ' ', '\0',
  ',', ' ', 'l', 'e', 'n', ' ', '=', ' ', '\0',
  ',', ' ', 's', 'r', 'c', '.', 'l', 'e', 'n', 'g', 't', 'h', ' ', '=', ' ', '\0',
  'A', 'r', 'r', 'a', 'y', '\0',
  'A', 'r', 'r', 'a', 'y', ' ', 'c', 'a', 'p', 'a', 'c', 'i', 't', 'y', ' ', 'o', 'v', 'e', 'r', 'f', 'l', 'o', 'w', '\0',
  'M', 'a', 'p', ' ', 'c', 'a', 'p', 'a', 'c', 'i', 't', 'y', ' ', 'o', 'v', 'e', 'r', 'f', 'l', 'o', 'w', '\0',
  'c', 'l', 'z', '3', '2', '\0',
  'f', 'i', 'l', 'l', '\0',
  'd', 'e', 'f', 'e', 'r', 'r', 'e', 'd', '\0',
  'g', 'u', 'a', 'r', 'd', '_', 'i', 'd', '\0',
  'c', 'r', 'y', 'p', 't', 'o', '\0',
  'g', 'e', 't', 'R', 'a', 'n', 'd', 'o', 'm', 'V', 'a', 'l', 'u', 'e', 's', '\0',
  'U', 'i', 'n', 't', '3', '2', 'A', 'r', 'r', 'a', 'y', '\0',
  'f', 'l', 'o', 'o', 'r', '\0',
  'r', 'a', 'n', 'd', 'o', 'm', '\0',
  '_', '_', 'h', 'o', 'l', 't', 'R', 'e', 'a', 'c', 't', 'i', 'v', 'e', 'H', 'o', 's', 't', '\0',
  'N', 'u', 'm', 'b', 'e', 'r', '\0',
  'l', 'o', 'r', 'c', 'a', '-', 'g', 'r', 'a', 'p', 'h', ' ', 'k', 'i', 'n', 'd', 's', '=', '\0',
  ' ', 'e', 'v', 'a', 'l', 's', '=', '\0',
  ' ', 'h', 'i', 't', 's', '=', '\0',
  ' ', 'p', 'r', 'u', 'n', 'e', 's', '=', '\0',
  ' ', 'r', 'e', 'u', 's', 'e', 's', '=', '\0',
  ' ', 'a', 'l', 'l', 'o', 'c', 's', '=', '\0',
  ' ', 'o', 'b', 's', 'e', 'r', 'v', 'e', 'd', '_', 's', 'i', 'g', 'n', 'a', 'l', 's', '=', '\0',
  ' ', 'u', 'n', 'o', 'b', 's', 'e', 'r', 'v', 'e', 'd', '_', 's', 'i', 'g', 'n', 'a', 'l', 's', '=', '\0',
  'c', 'o', 'n', 's', 'o', 'l', 'e', '\0',
  'l', 'o', 'g', '\0',
  'l', 'o', 'r', 'c', 'a', '-', 'g', 'r', 'a', 'p', 'h', '-', 'd', 'r', 'o', 'p', ' ', 'i', 'd', '=', '\0',
  ' ', 'k', 'i', 'n', 'd', '=', '\0',
  ' ', 'o', 'b', 's', 'e', 'r', 'v', 'e', 'r', 's', '=', '\0',
  ' ', 'p', 'a', 'r', 'e', 'n', 't', '=', '\0',
  'e', 'f', 'f', 'e', 'c', 't', '_', 'n', 'o', 'd', 'e', ':', ' ', 'k', 'i', 'n', 'd', ' ', 'm', 'u', 's', 't', ' ', 'b', 'e', ' ', 'E', 'f', 'f', 'e', 'c', 't', ' ', 'o', 'r', ' ', 'U', 's', 'e', 'r', 'E', 'f', 'f', 'e', 'c', 't', '\0',
  'g', 'l', 'o', 'b', 'a', 'l', '\0',
  '_', 'M', '0', 'T', 'P', 'B', '1', '3', 'S', 't', 'r', 'i', 'n', 'g', 'B', 'u', 'i', 'l', 'd', 'e', 'r', '\0',
  '_', 'M', '0', 'T', 'P', 'C', '1', '6', 's', 't', 'r', 'i', 'n', 'g', '1', '0', 'S', 't', 'r', 'i', 'n', 'g', 'V', 'i', 'e', 'w', '\0',
  '_', 'M', '0', 'T', 'P', 'B', '4', 'I', 't', 'e', 'r', 'G', 'i', 'E', '\0',
  '_', 'M', '0', 'T', 'P', 'B', '8', 'M', 'u', 't', 'L', 'o', 'c', 'a', 'l', 'G', 'i', 'E', '\0',
  '_', 'M', '0', 'T', 'P', 'B', '9', 'A', 'r', 'r', 'a', 'y', 'V', 'i', 'e', 'w', 'G', 'i', 'E', '\0',
  '_', 'M', '0', 'T', 'P', 'B', '5', 'A', 'r', 'r', 'a', 'y', 'G', 'i', 'E', '\0',
  '_', 'M', '0', 'T', 'P', 'B', '5', 'A', 'r', 'r', 'a', 'y', 'G', 'O', 'W', 'E', 'b', 'E', '\0',
  '_', 'M', '0', 'T', 'P', 'B', '3', 'M', 'a', 'p', 'G', 'i', 'u', 'E', '\0',
  '_', 'M', '0', 'T', 'P', 'B', '5', 'E', 'n', 't', 'r', 'y', 'G', 'i', 'u', 'E', '\0',
  '_', 'M', '0', 'T', 'P', '3', '8', 'o', 'p', 'r', 'a', 'y', 'i', 'n', 'g', '8', 'r', 'e', 'a', 'c', 't', 'i', 'v', 'e', '1', '6', 'R', 'e', 'a', 'c', 't', 'i', 'v', 'e', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '4', 'N', 'o', 'd', 'e', '\0',
  '_', 'M', '0', 'T', 'P', 'B', '5', 'A', 'r', 'r', 'a', 'y', 'G', 'U', 'i', 'i', 'E', 'E', '\0',
  '_', 'M', '0', 'T', 'P', 'B', '5', 'A', 'r', 'r', 'a', 'y', 'G', 'W', 'E', 'u', 'E', '\0',
  '_', 'M', '0', 'T', 'P', '3', '8', 'o', 'p', 'r', 'a', 'y', 'i', 'n', 'g', '8', 'r', 'e', 'a', 'c', 't', 'i', 'v', 'e', '1', '6', 'R', 'e', 'a', 'c', 't', 'i', 'v', 'e', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '8', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '\0',
  '_', 'M', '0', 'T', 'P', 'B', '5', 'A', 'r', 'r', 'a', 'y', 'G', 'R', 'P', '3', '8', 'o', 'p', 'r', 'a', 'y', 'i', 'n', 'g', '8', 'r', 'e', 'a', 'c', 't', 'i', 'v', 'e', '1', '6', 'R', 'e', 'a', 'c', 't', 'i', 'v', 'e', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '4', 'N', 'o', 'd', 'e', 'E', '\0',
  '_', 'M', '0', 'T', 'P', 'B', '5', 'A', 'r', 'r', 'a', 'y', 'G', 'U', 'i', 'R', 'P', 'C', '1', '5', 'e', 'r', 'r', 'o', 'r', '5', 'E', 'r', 'r', 'o', 'r', 'E', 'E', '\0',
  '_', 'M', '0', 'T', 'P', 'B', '5', 'A', 'r', 'r', 'a', 'y', 'G', 'R', 'P', 'B', '5', 'A', 'r', 'r', 'a', 'y', 'G', 'U', 'i', 'i', 'E', 'E', 'E', '\0',
  '_', 'M', '0', 'T', 'P', '3', '8', 'o', 'p', 'r', 'a', 'y', 'i', 'n', 'g', '8', 'r', 'e', 'a', 'c', 't', 'i', 'v', 'e', '1', '6', 'R', 'e', 'a', 'c', 't', 'i', 'v', 'e', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '5', 'F', 'r', 'a', 'm', 'e', '\0',
  '_', 'M', '0', 'T', 'P', '3', '8', 'o', 'p', 'r', 'a', 'y', 'i', 'n', 'g', '8', 'r', 'e', 'a', 'c', 't', 'i', 'v', 'e', '1', '6', 'R', 'e', 'a', 'c', 't', 'i', 'v', 'e', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '1', '0', 'S', 'a', 'v', 'e', 'd', 'O', 'w', 'n', 'e', 'r', '\0',
  '_', 'M', '0', 'T', 'P', '3', '8', 'o', 'p', 'r', 'a', 'y', 'i', 'n', 'g', '8', 'r', 'e', 'a', 'c', 't', 'i', 'v', 'e', '1', '6', 'R', 'e', 'a', 'c', 't', 'i', 'v', 'e', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '5', 'S', 't', 'a', 't', 's', '\0',
  '_', 'M', '0', 'T', 'P', 'B', '5', 'A', 'r', 'r', 'a', 'y', 'G', 'R', 'P', '3', '8', 'o', 'p', 'r', 'a', 'y', 'i', 'n', 'g', '8', 'r', 'e', 'a', 'c', 't', 'i', 'v', 'e', '1', '6', 'R', 'e', 'a', 'c', 't', 'i', 'v', 'e', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '8', 'N', 'o', 'd', 'e', 'I', 'n', 'f', 'o', 'E', '\0',
  '_', 'M', '0', 'T', 'P', '3', '8', 'o', 'p', 'r', 'a', 'y', 'i', 'n', 'g', '8', 'r', 'e', 'a', 'c', 't', 'i', 'v', 'e', '1', '6', 'R', 'e', 'a', 'c', 't', 'i', 'v', 'e', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '8', 'N', 'o', 'd', 'e', 'I', 'n', 'f', 'o', '\0',
  '_', 'M', '0', 'T', 'P', 'B', '9', 'A', 'r', 'r', 'a', 'y', 'V', 'i', 'e', 'w', 'G', 'U', 'i', 'u', 'E', 'E', '\0',
  '_', 'M', '0', 'D', 'T', 'P', '3', '8', 'o', 'p', 'r', 'a', 'y', 'i', 'n', 'g', '8', 'r', 'e', 'a', 'c', 't', 'i', 'v', 'e', '1', '6', 'R', 'e', 'a', 'c', 't', 'i', 'v', 'e', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '7', 'O', 'u', 't', 'c', 'o', 'm', 'e', '7', 'C', 'h', 'a', 'n', 'g', 'e', 'd', '\0',
  '_', 'M', '0', 'D', 'T', 'P', '3', '8', 'o', 'p', 'r', 'a', 'y', 'i', 'n', 'g', '8', 'r', 'e', 'a', 'c', 't', 'i', 'v', 'e', '1', '6', 'R', 'e', 'a', 'c', 't', 'i', 'v', 'e', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '7', 'O', 'u', 't', 'c', 'o', 'm', 'e', '4', 'S', 'a', 'm', 'e', '\0',
  '_', 'M', '0', 'D', 'T', 'P', '3', '8', 'o', 'p', 'r', 'a', 'y', 'i', 'n', 'g', '8', 'r', 'e', 'a', 'c', 't', 'i', 'v', 'e', '1', '6', 'R', 'e', 'a', 'c', 't', 'i', 'v', 'e', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '7', 'O', 'u', 't', 'c', 'o', 'm', 'e', '6', 'F', 'a', 'i', 'l', 'e', 'd', '\0',
  '_', 'M', '0', 'D', 'T', 'P', 'C', '1', '5', 'e', 'r', 'r', 'o', 'r', '5', 'E', 'r', 'r', 'o', 'r', '6', '9', 'h', 'o', 'l', 't', '_', '2', 'f', 'e', 'n', 'g', 'i', 'n', 'e', '_', '2', 'f', 'o', 'p', 's', '_', '2', 'e', 'G', 'u', 'e', 's', 't', 'C', 'o', 'm', 'p', 'u', 't', 'a', 't', 'i', 'o', 'n', 'F', 'a', 'i', 'l', 'e', 'd', '_', '2', 'e', 'G', 'u', 'e', 's', 't', 'C', 'o', 'm', 'p', 'u', 't', 'a', 't', 'i', 'o', 'n', 'F', 'a', 'i', 'l', 'e', 'd', '\0',
  '_', 'M', '0', 'T', 'P', '3', '4', 'h', 'o', 'l', 't', '6', 'e', 'n', 'g', 'i', 'n', 'e', '3', 'o', 'p', 's', '1', '3', 'R', 'e', 'a', 'c', 't', 'i', 'v', 'e', 'G', 'u', 'e', 's', 't', '\0',
  '_', 'M', '0', 'M', 'P', 'C', '1', '5', 'a', 'r', 'r', 'a', 'y', '1', '0', 'F', 'i', 'x', 'e', 'd', 'A', 'r', 'r', 'a', 'y', '1', '2', 'u', 'n', 's', 'a', 'f', 'e', '_', '_', 'b', 'l', 'i', 't', 'G', 'R', 'P', 'B', '1', '7', 'U', 'n', 's', 'a', 'f', 'e', 'M', 'a', 'y', 'b', 'e', 'U', 'n', 'i', 'n', 'i', 't', 'G', 'i', 'E', 'E', '\0',
  '_', 'M', '0', 'M', 'P', 'B', '1', '3', 'S', 't', 'r', 'i', 'n', 'g', 'B', 'u', 'i', 'l', 'd', 'e', 'r', '1', '3', 'w', 'r', 'i', 't', 'e', '_', '_', 'o', 'b', 'j', 'e', 'c', 't', 'G', 'R', 'P', 'B', '5', 'A', 'r', 'r', 'a', 'y', 'G', 'i', 'E', 'E', '\0',
  '_', 'M', '0', 'I', 'P', 'B', '1', '3', 'S', 't', 'r', 'i', 'n', 'g', 'B', 'u', 'i', 'l', 'd', 'e', 'r', 'P', 'B', '6', 'L', 'o', 'g', 'g', 'e', 'r', '1', '1', 'w', 'r', 'i', 't', 'e', '_', '_', 'c', 'h', 'a', 'r', '\0',
  '_', 'M', '0', 'I', 'P', 'B', '1', '3', 'S', 't', 'r', 'i', 'n', 'g', 'B', 'u', 'i', 'l', 'd', 'e', 'r', 'P', 'B', '6', 'L', 'o', 'g', 'g', 'e', 'r', '1', '3', 'w', 'r', 'i', 't', 'e', '_', '_', 's', 't', 'r', 'i', 'n', 'g', '\0',
  '_', 'M', '0', 'I', 'P', '0', '1', '6', '_', '2', '4', 'd', 'e', 'f', 'a', 'u', 'l', 't', '_', '_', 'i', 'm', 'p', 'l', 'P', 'B', '6', 'L', 'o', 'g', 'g', 'e', 'r', '2', '8', 'w', 'r', 'i', 't', 'e', '_', '_', 's', 't', 'r', 'i', 'n', 'g', '_', '_', 'i', 'n', 't', 'e', 'r', 'p', 'o', 'l', 'a', 't', 'i', 'o', 'n', 'G', 'R', 'P', 'B', '1', '3', 'S', 't', 'r', 'i', 'n', 'g', 'B', 'u', 'i', 'l', 'd', 'e', 'r', 'E', '\0',
  '_', 'M', '0', 'I', 'P', '0', '1', '6', '_', '2', '4', 'd', 'e', 'f', 'a', 'u', 'l', 't', '_', '_', 'i', 'm', 'p', 'l', 'P', 'B', '6', 'L', 'o', 'g', 'g', 'e', 'r', '5', 'w', 'r', 'i', 't', 'e', 'G', 'R', 'P', 'B', '1', '3', 'S', 't', 'r', 'i', 'n', 'g', 'B', 'u', 'i', 'l', 'd', 'e', 'r', 'E', '\0',
  '_', 'M', '0', 'I', 'P', '0', '1', '6', '_', '2', '4', 'd', 'e', 'f', 'a', 'u', 'l', 't', '_', '_', 'i', 'm', 'p', 'l', 'P', 'B', '6', 'L', 'o', 'g', 'g', 'e', 'r', '1', '6', 'w', 'r', 'i', 't', 'e', '_', '_', 's', 'u', 'b', 's', 't', 'r', 'i', 'n', 'g', 'G', 'R', 'P', 'B', '1', '3', 'S', 't', 'r', 'i', 'n', 'g', 'B', 'u', 'i', 'l', 'd', 'e', 'r', 'E', '\0',
  '_', 'M', '0', 'I', 'P', 'B', '1', '3', 'S', 't', 'r', 'i', 'n', 'g', 'B', 'u', 'i', 'l', 'd', 'e', 'r', 'P', 'B', '6', 'L', 'o', 'g', 'g', 'e', 'r', '1', '1', 'w', 'r', 'i', 't', 'e', '_', '_', 'v', 'i', 'e', 'w', '\0',
  '_', 'M', '0', 'M', 'P', 'C', '1', '5', 'a', 'r', 'r', 'a', 'y', '5', 'A', 'r', 'r', 'a', 'y', '4', 'p', 'u', 's', 'h', 'G', 'U', 'i', 'i', 'E', 'E', '\0',
  '_', 'M', '0', 'M', 'P', 'C', '1', '5', 'a', 'r', 'r', 'a', 'y', '5', 'A', 'r', 'r', 'a', 'y', '4', 'p', 'u', 's', 'h', 'G', 'i', 'E', '\0',
  '_', 'M', '0', 'M', 'P', 'C', '1', '5', 'a', 'r', 'r', 'a', 'y', '5', 'A', 'r', 'r', 'a', 'y', '4', 'p', 'u', 's', 'h', 'G', 'O', 'W', 'E', 'b', 'E', '\0',
  '_', 'M', '0', 'F', 'P', 'B', '2', '1', 'c', 'a', 'p', 'a', 'c', 'i', 't', 'y', '_', '_', 'f', 'o', 'r', '_', '_', 'l', 'e', 'n', 'g', 't', 'h', '\0',
  '_', 'M', '0', 'M', 'P', 'B', '3', 'M', 'a', 'p', '1', '0', 'p', 'u', 's', 'h', '_', '_', 'a', 'w', 'a', 'y', 'G', 'i', 'u', 'E', '\0',
  '_', 'M', '0', 'M', 'P', 'B', '3', 'M', 'a', 'p', '4', 'g', 'r', 'o', 'w', 'G', 'i', 'u', 'E', '\0',
  '_', 'M', '0', 'M', 'P', 'B', '3', 'M', 'a', 'p', '3', 's', 'e', 't', 'G', 'i', 'u', 'E', '\0',
  '_', 'M', '0', 'M', 'P', '3', '8', 'o', 'p', 'r', 'a', 'y', 'i', 'n', 'g', '8', 'r', 'e', 'a', 'c', 't', 'i', 'v', 'e', '1', '6', 'R', 'e', 'a', 'c', 't', 'i', 'v', 'e', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '8', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '5', 'a', 'l', 'l', 'o', 'c', '\0',
  '_', 'M', '0', 'M', 'P', '3', '8', 'o', 'p', 'r', 'a', 'y', 'i', 'n', 'g', '8', 'r', 'e', 'a', 'c', 't', 'i', 'v', 'e', '1', '6', 'R', 'e', 'a', 'c', 't', 'i', 'v', 'e', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '8', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '7', 'r', 'e', 'l', 'e', 'a', 's', 'e', '\0',
  '_', 'M', '0', 'M', 'P', '3', '8', 'o', 'p', 'r', 'a', 'y', 'i', 'n', 'g', '8', 'r', 'e', 'a', 'c', 't', 'i', 'v', 'e', '1', '6', 'R', 'e', 'a', 'c', 't', 'i', 'v', 'e', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '8', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '1', '1', 'c', 'o', 'm', 'p', 'u', 't', 'a', 't', 'i', 'o', 'n', '\0',
  '_', 'M', '0', 'M', 'P', '3', '8', 'o', 'p', 'r', 'a', 'y', 'i', 'n', 'g', '8', 'r', 'e', 'a', 'c', 't', 'i', 'v', 'e', '1', '6', 'R', 'e', 'a', 'c', 't', 'i', 'v', 'e', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '8', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '4', 'l', 'i', 'v', 'e', '\0',
  '_', 'M', '0', 'M', 'P', '3', '8', 'o', 'p', 'r', 'a', 'y', 'i', 'n', 'g', '8', 'r', 'e', 'a', 'c', 't', 'i', 'v', 'e', '1', '6', 'R', 'e', 'a', 'c', 't', 'i', 'v', 'e', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '8', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '1', '7', 't', 'r', 'u', 'n', 'c', 'a', 't', 'e', '_', '_', 's', 'o', 'u', 'r', 'c', 'e', 's', '\0',
  '_', 'M', '0', 'M', 'P', '3', '8', 'o', 'p', 'r', 'a', 'y', 'i', 'n', 'g', '8', 'r', 'e', 'a', 'c', 't', 'i', 'v', 'e', '1', '6', 'R', 'e', 'a', 'c', 't', 'i', 'v', 'e', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '8', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '1', '7', 'u', 'n', 'l', 'i', 'n', 'k', '_', '_', 'o', 'b', 's', 'e', 'r', 'v', 'e', 'r', 's', '\0',
  '_', 'M', '0', 'M', 'P', '3', '8', 'o', 'p', 'r', 'a', 'y', 'i', 'n', 'g', '8', 'r', 'e', 'a', 'c', 't', 'i', 'v', 'e', '1', '6', 'R', 'e', 'a', 'c', 't', 'i', 'v', 'e', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '8', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '7', 'd', 'i', 's', 'p', 'o', 's', 'e', '\0',
  '_', 'M', '0', 'M', 'P', '3', '8', 'o', 'p', 'r', 'a', 'y', 'i', 'n', 'g', '8', 'r', 'e', 'a', 'c', 't', 'i', 'v', 'e', '1', '6', 'R', 'e', 'a', 'c', 't', 'i', 'v', 'e', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '8', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '1', '2', 'r', 'u', 'n', '_', '_', 'u', 'p', 'd', 'a', 't', 'e', 's', 'G', 'u', 'E', '\0',
  '_', 'M', '0', 'M', 'P', '3', '8', 'o', 'p', 'r', 'a', 'y', 'i', 'n', 'g', '8', 'r', 'e', 'a', 'c', 't', 'i', 'v', 'e', '1', '6', 'R', 'e', 'a', 'c', 't', 'i', 'v', 'e', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '8', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '2', '0', 'r', 'u', 'n', '_', '_', 'q', 'u', 'e', 'u', 'e', 'd', '_', '_', 'u', 'p', 'd', 'a', 't', 'e', 's', '\0',
  '_', 'M', '0', 'M', 'P', '3', '8', 'o', 'p', 'r', 'a', 'y', 'i', 'n', 'g', '8', 'r', 'e', 'a', 'c', 't', 'i', 'v', 'e', '1', '6', 'R', 'e', 'a', 'c', 't', 'i', 'v', 'e', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '8', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '8', 'r', 'u', 'n', '_', '_', 't', 'o', 'p', '\0',
  '_', 'M', '0', 'M', 'P', '3', '8', 'o', 'p', 'r', 'a', 'y', 'i', 'n', 'g', '8', 'r', 'e', 'a', 'c', 't', 'i', 'v', 'e', '1', '6', 'R', 'e', 'a', 'c', 't', 'i', 'v', 'e', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '8', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '1', '4', 'l', 'o', 'o', 'k', '_', '_', 'u', 'p', 's', 't', 'r', 'e', 'a', 'm', '\0',
  '_', 'M', '0', 'M', 'P', '3', '8', 'o', 'p', 'r', 'a', 'y', 'i', 'n', 'g', '8', 'r', 'e', 'a', 'c', 't', 'i', 'v', 'e', '1', '6', 'R', 'e', 'a', 'c', 't', 'i', 'v', 'e', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '8', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '1', '9', 'u', 'p', 'd', 'a', 't', 'e', '_', '_', 'c', 'o', 'm', 'p', 'u', 't', 'a', 't', 'i', 'o', 'n', '\0',
  '_', 'M', '0', 'M', 'P', '3', '8', 'o', 'p', 'r', 'a', 'y', 'i', 'n', 'g', '8', 'r', 'e', 'a', 'c', 't', 'i', 'v', 'e', '1', '6', 'R', 'e', 'a', 'c', 't', 'i', 'v', 'e', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '8', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '1', '2', 'e', 'n', 's', 'u', 'r', 'e', '_', '_', 'm', 'e', 'm', 'o', '\0',
  '_', 'M', '0', 'M', 'P', '3', '8', 'o', 'p', 'r', 'a', 'y', 'i', 'n', 'g', '8', 'r', 'e', 'a', 'c', 't', 'i', 'v', 'e', '1', '6', 'R', 'e', 'a', 'c', 't', 'i', 'v', 'e', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '4', 'N', 'o', 'd', 'e', '2', '9', 'h', 'a', 's', '_', '_', 'c', 'o', 'n', 'f', 'i', 'r', 'm', 'e', 'd', '_', '_', 'p', 'l', 'a', 'i', 'n', '_', '_', 's', 'o', 'u', 'r', 'c', 'e', '\0',
  '_', 'M', '0', 'M', 'P', '3', '8', 'o', 'p', 'r', 'a', 'y', 'i', 'n', 'g', '8', 'r', 'e', 'a', 'c', 't', 'i', 'v', 'e', '1', '6', 'R', 'e', 'a', 'c', 't', 'i', 'v', 'e', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '4', 'N', 'o', 'd', 'e', '3', '2', 'r', 'e', 'c', 'o', 'r', 'd', '_', '_', 'c', 'o', 'n', 'f', 'i', 'r', 'm', 'e', 'd', '_', '_', 'p', 'l', 'a', 'i', 'n', '_', '_', 's', 'o', 'u', 'r', 'c', 'e', '\0',
  '_', 'M', '0', 'M', 'P', '3', '8', 'o', 'p', 'r', 'a', 'y', 'i', 'n', 'g', '8', 'r', 'e', 'a', 'c', 't', 'i', 'v', 'e', '1', '6', 'R', 'e', 'a', 'c', 't', 'i', 'v', 'e', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '8', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '1', '6', 's', 'w', 'a', 'p', '_', '_', 's', 'r', 'c', '_', '_', 's', 'l', 'o', 't', 's', '\0',
  '_', 'M', '0', 'M', 'P', '3', '8', 'o', 'p', 'r', 'a', 'y', 'i', 'n', 'g', '8', 'r', 'e', 'a', 'c', 't', 'i', 'v', 'e', '1', '6', 'R', 'e', 'a', 'c', 't', 'i', 'v', 'e', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '8', 'T', 'o', 'p', 'o', 'l', 'o', 'g', 'y', '1', '1', 'w', 'i', 't', 'h', '_', '_', 'o', 'w', 'n', 'e', 'r', 'G', 'u', 'E', '\0',
  '$', 'P', 'a', 'n', 'i', 'c', 'E', 'r', 'r', 'o', 'r', '\0',
  '_', 'M', '0', 'F', 'P', 'B', '1', '2', 'r', 'a', 'n', 'd', 'o', 'm', '_', '_', 's', 'e', 'e', 'd', '\0',
  '_', 'M', '0', 'F', 'P', 'B', '1', '9', 'i', 'n', 't', '_', '_', 't', 'o', '_', '_', 's', 't', 'r', 'i', 'n', 'g', '_', '_', 'j', 's', '\0',
  '_', 'M', '0', 'F', 'P', 'B', '2', '1', 'i', 'n', 't', '6', '4', '_', '_', 't', 'o', '_', '_', 's', 't', 'r', 'i', 'n', 'g', '_', '_', 'j', 's', '\0',
  '_', 'M', '0', 'F', 'P', '4', '4', 'h', 'o', 'l', 't', '6', 'e', 'n', 'g', 'i', 'n', 'e', '3', 'o', 'p', 's', '1', '1', 'j', 's', '_', '_', 'p', 'r', 'e', 'l', 'u', 'd', 'e', '2', '4', 'j', 's', '_', '_', 'c', 'a', 'l', 'l', '_', '_', 'r', 'e', 'a', 'c', 't', 'i', 'v', 'e', '_', '_', 'h', 'o', 's', 't', '\0',
};
static const char16_t s_u16_pool[] = {
};
static const uint32_t s_strings[] = {0,8,529634904,9,8,529631791,18,8,529632830,27,8,529629709,36,8,529630748,45,8,529660899,54,4,995365215,59,12,2169411139,72,2,100618777,75,2,100619784,78,0,0,79,5,2432869328,85,9,2155634493,95,4,1205193704,100,3,2596321173,104,3,543708857,108,5,2095003989,114,4,3943980587,119,8,358631784,128,5,3600339701,134,7,1156548128,142,7,756930400,150,4,2969054549,155,4,919799796,160,8,2391425891,169,7,4036480344,177,12,3592585656,190,11,3083399212,202,13,250503300,216,10,2269164307,227,11,4172474582,239,17,2830938008,257,17,2394414236,275,16,267778566,292,15,1762306463,308,15,1230218916,324,23,4217267913,348,17,4101548862,366,17,4002129047,384,15,1507457943,400,5,4151866549,406,9,661515020,416,7,3349506655,424,10,4077459857,435,16,2106037830,452,3,2452336102,456,3,3125921164,460,5,2477978462,466,3,1517149248,470,1,105991,472,9,1934283830,482,7,1696643977,490,4,986107479,495,8,1411951764,504,13,1879353762,518,7,120757628,526,4,3886125812,531,4,169775592,536,4,2127363852,541,4,3324119240,546,3,4251993755,550,4,235771657,555,3,3564125220,559,5,3746588989,565,4,2973449445,570,10,1132387230,581,5,2422025787,587,9,3200945054,597,7,3769847724,605,12,1805867717,618,3,2129512166,622,10,3394919549,633,10,3400378319,644,6,1329659636,651,8,3939355797,660,8,746993428,669,8,1267298913,678,6,1384183521,685,8,2355046311,694,8,1586714357,703,10,3077685387,714,5,3600321510,720,8,2587689674,729,7,1339575956,737,7,3186658149,745,6,597231068,752,8,3735691592,761,6,4187626928,768,4,228590874,773,6,3091649265,780,7,1406954277,788,2,110440209,791,12,852877812,804,11,1339300618,816,11,3034523145,828,10,3069542319,839,9,3480293880,849,9,3604947941,859,17,794441285,877,11,1053815902,889,11,735266968,901,9,2145755868,911,14,1075335799,926,12,2610273396,939,6,1679083763,946,6,363462486,953,19,4286630249,973,1,92650,975,29,2185678664,1005,8,503420192,1014,2,46649472,1017,1,94604,1019,6,3375710952,1026,13,558367606,1040,14,2243688185,1055,6,3415079525,1062,10,360288817,1073,9,3950372574,1083,4,471344224,1088,4,391188343,1093,36,3999996479,1130,15,1841443112,1146,15,2703657053,1162,8,3308111873,1171,15,3060703623,1187,5,3111565995,1193,23,3961728491,1217,21,2230782550,1239,5,2304602060,1245,4,1696185219,1250,8,1590597012,1259,8,3320731046,1268,6,1539082594,1275,15,838762766,1291,11,213352376,1303,5,1110891740,1309,6,1344420634,1316,18,2817159539,1335,6,2833134064,1342,18,2348671109,1361,7,817199764,1369,6,3617583049,1376,8,3232415245,1385,8,669271691,1394,8,3001241186,1403,18,3517320052,1422,20,2923704458,1443,7,1654270973,1451,3,473294856,1455,20,2097233905,1476,6,397123740,1483,11,1933332358,1495,8,3471985675,1504,46,4105812636,1551,6,615793799,1558,21,3813566441,1580,26,1410385018,1607,14,2876230408,1622,18,3978533023,1641,19,2942319959,1661,15,1418565135,1677,18,92294199,1696,14,123670610,1711,16,2086879470,1728,47,2827857316,1776,18,19141842,1795,17,697218282,1813,51,3913386171,1865,58,4243583737,1924,33,3663997494,1958,29,2145778304,1988,48,1253356210,2037,54,1008981484,2092,48,1675893158,2141,62,2110026441,2204,51,608243318,2256,22,1491060457,2279,59,507511816,2339,56,2218672528,2396,58,2921253202,2455,91,3751715281,2547,37,1326985253,2585,66,866220106,2652,50,4169760827,2703,43,2706424643,2747,45,2299777070,2793,83,1574618407,2877,59,2025205287,2937,71,1917755286,3009,43,1131053528,3053,30,3486026383,3084,27,2951129399,3112,30,2150302964,3143,29,59000399,3173,26,168860196,3200,19,4272549318,3220,18,4000225757,3239,57,150902254,3297,59,2119745327,3357,64,3525738102,3422,56,1236606330,3479,70,145297312,3550,70,238276139,3621,59,457170734,3681,68,2035471757,3750,73,76294191,3824,60,530577043,3885,67,2270953952,3953,72,1997276908,4026,65,717044989,4092,78,3860328533,4171,81,3355984305,4253,69,1592164049,4323,67,221515964,4391,11,2700106379,4403,20,1137284718,4424,27,2936960082,4452,29,2929764554,4482,61,580952433,};
#define CREATE_THIS_UNIT sh_export_reactive_core_nobigint
static const unsigned char s_binary_data[1] = {0};
struct UnitData {
  SHUnit unit;
  SHSymbolID symbol_data[219];
  SHWritePropertyCacheEntry write_prop_cache_data[611];
  SHReadPropertyCacheEntry read_prop_cache_data[2056];
  SHPrivateNameCacheEntry private_name_cache_data[0];
  SHCompressedPointer object_literal_class_cache[3];
};
SHUnit *CREATE_THIS_UNIT(void) {
  struct UnitData *unit_data = calloc(sizeof(struct UnitData), 1);
  *unit_data = (struct UnitData){.unit = {.index = &unit_index,.num_symbols =219, .num_write_prop_cache_entries = 611, .num_read_prop_cache_entries = 2056, .ascii_pool = s_ascii_pool, .u16_pool = s_u16_pool,.strings = s_strings, .symbols = unit_data->symbol_data,.write_prop_cache = unit_data->write_prop_cache_data,.read_prop_cache = unit_data->read_prop_cache_data, .private_name_cache = unit_data->private_name_cache_data, .obj_key_buffer = s_obj_key_buffer, .obj_key_buffer_size = 23, .literal_val_buffer = s_literal_val_buffer, .literal_val_buffer_size = 27, .obj_shape_table = s_obj_shape_table, .obj_shape_table_count = 3, .object_literal_class_cache = unit_data->object_literal_class_cache, .source_locations = s_source_locations, .source_locations_size = 1, .unit_main = _0_global, .unit_main_info = &s_function_info_table[0], .unit_name = "sh_compiled", .binary_data = s_binary_data, .binary_data_size = 0 }};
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
MBT_HERMES_EXPORT_SH_UNIT(reactive_core_nobigint)
