// Pristine Lua 5.4.8 (third_party/lua/lua-5.4.8, LOCK.json) built as ONE C++
// translation unit, plus the hook glue that routes every external entry into
// the original (LTO-inlined) Lua code of Growbuildo.exe to this build.
// Full rationale, evidence and the VA map: third_party/lua-SWAP.md.
//
// Why C++: the original compiled Lua as C++ - LUAI_THROW is a C++ throw of a
// `lua_longjmp*` (original luaD_throw @0x140995fd0 calls __cxa_throw with
// typeinfo P11lua_longjmp @0x140cdaf28) and luaD_rawrunprotected is a
// try/catch(...) (inlined into app code such as 0x140935bd0).  Errors raised
// here therefore unwind through original app frames into original catch(...)
// blocks and vice versa, exactly as in the original image.
//
// Why one TU: the original image calls a few *static* Lua functions directly
// (index2value, auxsetstr, f_call, getS, unroll, close_state - LTO exposed
// them to app code); including the .c files here makes them addressable
// without touching the pristine sources.
//
// Configuration: everything is the stock luaconf.h of 5.4.8 (on _WIN32 that
// means LUA_USE_C89: sprintf-based l_sprintf and Lua's own hex-float reader,
// as the original).  The only addition is lua_writestringerror below, used
// solely by luaL_newstate's panic/warning functions, which the original image
// does not contain (the client creates its states with lua_newstate and its
// own allocator, 0x140936460); it is routed to the UCRT printf core because
// the image has no __mingw_fprintf.
#include <gb/libswap.h>
#if GB_LUA_SWAP

// A C++ header first, as in the original C++ TUs: libstdc++'s os_defines.h
// sets __USE_MINGW_ANSI_STDIO, so sprintf/strtod bind to __mingw_sprintf /
// __mingw_strtod exactly like the original Lua code (0x1409d5860, 0x1409d2140).
#include <cstddef>
#include <stdarg.h>
#include <stdio.h>
extern "C" int __stdio_common_vfprintf(unsigned long long options, FILE* stream, const char* format,
                                       _locale_t locale, va_list arglist);
static void gb_lua_writestringerror(const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    __stdio_common_vfprintf(0, stderr, fmt, nullptr, ap);
    va_end(ap);
    fflush(stderr);
}
#define lua_writestringerror(s, p) gb_lua_writestringerror((s), (p))

// --- pristine sources (core + the libraries present in the original image:
// base, math, string, table, utf8 + lauxlib; no io/os/package/debug and no
// coroutine library - the image has none of lcorolib's strings such as
// "cannot resume dead coroutine"; lua_resume/lua_yield (ldo.c) are used
// directly by the client's task functions, lua_growbuildo.c)
#include "lapi.c"
#include "lcode.c"
#include "lctype.c"
#include "ldebug.c"
#include "ldo.c"
#include "ldump.c"
#include "lfunc.c"
#include "lgc.c"
#include "llex.c"
#include "lmem.c"
#include "lobject.c"
#include "lopcodes.c"
#include "lparser.c"
#include "lstate.c"
#include "lstring.c"
#include "ltable.c"
#include "ltm.c"
#include "lundump.c"
#include "lvm.c"
#include "lzio.c"
#include "lauxlib.c"
#include "lbaselib.c"
#include "lmathlib.c"
#include "lstrlib.c"
#include "ltablib.c"
#include "lutf8lib.c"

#include <cstddef>
#include <gb/hook.hpp>

// --- layout identity with the original (offsets read from the original code;
// original app code with inlined Lua internals keeps touching these objects).
static_assert(offsetof(lua_State, top) == 0x10, "L->top (0x14097fe50)");
static_assert(offsetof(lua_State, l_G) == 0x18, "L->l_G");
static_assert(offsetof(lua_State, ci) == 0x20, "L->ci");
static_assert(offsetof(lua_State, stack_last) == 0x28, "L->stack_last (0x14097fdc0)");
static_assert(offsetof(lua_State, stack) == 0x30, "L->stack");
static_assert(offsetof(lua_State, tbclist) == 0x40, "L->tbclist (0x14097fe70)");
static_assert(offsetof(lua_State, errorJmp) == 0x58, "L->errorJmp (0x140935cfa)");
static_assert(offsetof(lua_State, base_ci) == 0x60, "L->base_ci (0x140983470)");
static_assert(offsetof(lua_State, nCcalls) == 0xb0, "L->nCcalls (0x1409818bb)");
static_assert(offsetof(global_State, GCdebt) == 0x18, "g->GCdebt (0x140980a68)");
static_assert(offsetof(global_State, l_registry) == 0x40, "g->l_registry (0x140980bba)");
static_assert(offsetof(global_State, nilvalue) == 0x50, "g->nilvalue (0x14097fd40)");
static_assert(offsetof(global_State, seed) == 0x60, "g->seed (0x1409aab80)");
static_assert(offsetof(global_State, currentwhite) == 0x64, "g->currentwhite (0x140980fb0)");
static_assert(offsetof(global_State, allgc) == 0x70, "g->allgc (0x140980fc2)");
static_assert(offsetof(global_State, memerrmsg) == 0x110, "g->memerrmsg (0x140982eb6)");
static_assert(offsetof(global_State, strcache) == 0x228, "g->strcache (0x14099daa0)");
static_assert(sizeof(LG) == 1624, "sizeof(LG): original lua_newstate allocates 1624 (0x1409a37f0)");
static_assert(sizeof(Table) == 56, "sizeof(Table): original lua_createtable allocates 56 (0x140980fa3)");
static_assert(offsetof(CallInfo, nresults) == 60, "ci->nresults (0x140997160)");
static_assert(sizeof(lua_longjmp) == 16 && offsetof(lua_longjmp, status) == 12,
              "struct lua_longjmp: app frames (0x140935cf5) build it at rsp+0x60 with status at +0xc");

// --- adapters for LTO clones whose ABI differs from the upstream function
// (constant-propagated or dropped arguments).  Each comment names the
// original clone and the evidence.
namespace gb_lua {

// 0x14097fe50 lua_gettop: the clone leaves the 64-bit quotient in rax; the
// value is never negative, so returning the sign-extended int is identical.
static long long gettop64(lua_State* L) { return lua_gettop(L); }
// 0x14097ff40 lua_settop(L, -2) (lua_pop(L, 1)): top-0x10, luaF_close if tbclist >= newtop.
static void settop_m2(lua_State* L) { lua_settop(L, -2); }
// 0x140980210 lua_isinteger(L, 3): reads ci->func + 3*16.
static int isinteger_3(lua_State* L) { return lua_isinteger(L, 3); }
// 0x140980240 lua_tonumberx(L, idx, NULL).
static lua_Number tonumberx_null(lua_State* L, int idx) { return lua_tonumberx(L, idx, NULL); }
// 0x140980380 lua_tointegerx(L, idx, NULL).
static lua_Integer tointegerx_null(lua_State* L, int idx) { return lua_tointegerx(L, idx, NULL); }
// 0x140980720 lua_tolstring(L, -2, len): works on top-0x20.
static const char* tolstring_m2(lua_State* L, size_t* len) { return lua_tolstring(L, -2, len); }
// 0x1409807b0 lua_tolstring(L, idx, NULL): r9 zeroed internally, two arguments.
static const char* tolstring_nolen(lua_State* L, int idx) { return lua_tolstring(L, idx, NULL); }
// 0x140980f90 lua_createtable(L, 0, nrec): luaH_resize(L, t, 0, edx) (0x140981040).
static void createtable_0(lua_State* L, int nrec) { lua_createtable(L, 0, nrec); }
// 0x1409812d0 lua_setfield(L, -2, k): table read at top-0x20.
static void setfield_m2(lua_State* L, const char* k) { lua_setfield(L, -2, k); }
// 0x140987120 luaL_ref(L, LUA_REGISTRYINDEX): rawgeti(-1001000, freelist=3).
static int ref_registry(lua_State* L) { return luaL_ref(L, LUA_REGISTRYINDEX); }
// 0x1409872f0 luaL_unref(L, LUA_REGISTRYINDEX, ref).
static void unref_registry(lua_State* L, int ref) { luaL_unref(L, LUA_REGISTRYINDEX, ref); }
// 0x140987bc0 luaL_setfuncs(L, l, 0): checkstack(0, "too many upvalues"), no upvalue copies.
static void setfuncs_0(lua_State* L, const luaL_Reg* l) { luaL_setfuncs(L, l, 0); }
// 0x140987d80 luaL_requiref(L, modname, openf, 1): every call site (0x14092bfb0) sets the global.
static void requiref_glb(lua_State* L, const char* modname, lua_CFunction openf) {
    luaL_requiref(L, modname, openf, 1);
}
// 0x140988640 luaL_traceback(L, L1, msg, 1): limit2show test is "last >= 23" (LEVELS1+LEVELS2+level).
static void traceback_1(lua_State* L, lua_State* L1, const char* msg) { luaL_traceback(L, L1, msg, 1); }
// 0x140996e20 luaF_close(L, level, CLOSEKTOP, yy): r8d selects luaD_call vs luaD_callnoyield.
static StkId close_ktop(lua_State* L, StkId level, int yy) { return luaF_close(L, level, CLOSEKTOP, yy); }
// 0x14099b340 first branch of luaE_checkcstack: luaG_runerror(L, "C stack overflow") (string @0x140cdb177).
static void cstack_overflow(lua_State* L) { luaG_runerror(L, "C stack overflow"); }

}  // namespace gb_lua

// --- the 67 external entry points of the original Lua code (every function of
// the Lua region referenced by code outside it; see lua-SWAP.md, table E).
GB_HOOK(0x14097f2c0, getS)
GB_HOOK(0x14097fd40, index2value)
GB_HOOK(0x14097fdc0, lua_checkstack)
GB_HOOK(0x14097fe50, gb_lua::gettop64)
GB_HOOK(0x14097fe70, lua_settop)
GB_HOOK(0x14097ff40, gb_lua::settop_m2)
GB_HOOK(0x1409800b0, lua_pushvalue)
GB_HOOK(0x140980160, lua_type)
GB_HOOK(0x140980210, gb_lua::isinteger_3)
GB_HOOK(0x140980240, gb_lua::tonumberx_null)
GB_HOOK(0x140980380, gb_lua::tointegerx_null)
GB_HOOK(0x140980550, lua_toboolean)
GB_HOOK(0x1409805f0, lua_tolstring)
GB_HOOK(0x140980720, gb_lua::tolstring_m2)
GB_HOOK(0x1409807b0, gb_lua::tolstring_nolen)
GB_HOOK(0x140980990, lua_pushnil)
GB_HOOK(0x1409809b0, lua_pushinteger)
GB_HOOK(0x1409809d0, lua_pushlstring)
GB_HOOK(0x140980a30, lua_pushstring)
GB_HOOK(0x140980bb0, lua_getglobal)
GB_HOOK(0x140980db0, lua_rawget)
GB_HOOK(0x140980eb0, lua_rawgeti)
GB_HOOK(0x140980f90, gb_lua::createtable_0)
GB_HOOK(0x140981060, lua_getmetatable)
GB_HOOK(0x140981160, auxsetstr)
GB_HOOK(0x1409812d0, gb_lua::setfield_m2)
GB_HOOK(0x140981650, lua_rawseti)
GB_HOOK(0x1409818b0, f_call)
GB_HOOK(0x140981c90, lua_load)
GB_HOOK(0x140982ea0, lua_error)
GB_HOOK(0x140983050, lua_next)
GB_HOOK(0x140983470, luaL_error)
GB_HOOK(0x1409839f0, luaL_typeerror)
GB_HOOK(0x140987120, gb_lua::ref_registry)
GB_HOOK(0x1409872f0, gb_lua::unref_registry)
GB_HOOK(0x140987bc0, gb_lua::setfuncs_0)
GB_HOOK(0x140987c90, luaopen_base)
GB_HOOK(0x140987d80, gb_lua::requiref_glb)
GB_HOOK(0x140988640, gb_lua::traceback_1)
GB_HOOK(0x1409924a0, luaC_barrierback_)
GB_HOOK(0x140992840, luaM_malloc_)
GB_HOOK(0x1409928e0, luaD_errerr)
GB_HOOK(0x140994050, luaD_shrinkstack)
GB_HOOK(0x140995210, luaC_step)
GB_HOOK(0x140995a00, luaD_precall)
GB_HOOK(0x140995c40, luaF_close)
GB_HOOK(0x140995fd0, luaD_throw)
GB_HOOK(0x140996270, luaG_runerror)
GB_HOOK(0x140996610, luaD_growstack)
GB_HOOK(0x140996e20, gb_lua::close_ktop)
GB_HOOK(0x140997160, luaD_poscall)
GB_HOOK(0x140998450, unroll)
GB_HOOK(0x1409988e0, luaopen_math)
GB_HOOK(0x14099a650, luaO_str2num)
GB_HOOK(0x14099b1b0, close_state)
GB_HOOK(0x14099b340, gb_lua::cstack_overflow)
GB_HOOK(0x14099baa0, luaS_newlstr)
GB_HOOK(0x14099daa0, luaS_new)
GB_HOOK(0x1409a37f0, lua_newstate)
GB_HOOK(0x1409a9210, luaopen_table)
GB_HOOK(0x1409a9240, luaopen_string)
GB_HOOK(0x1409aab80, luaopen_utf8)
GB_HOOK(0x1409aaff0, luaH_getint)
GB_HOOK(0x1409ab110, luaH_get)
GB_HOOK(0x1409ab680, luaH_newkey)
GB_HOOK(0x1409ac040, luaH_getn)
GB_HOOK(0x1409b1180, luaV_execute)

// --- library functions registered through luaL_Reg tables (address-taken, so
// their ABI is the standard lua_CFunction one); generated list.
#include "lua_cfunction_hooks.inl"

// --- Growbuildo-specific code that lived in the original Lua region.
#define GB_LUA_UNITY 1
#include "lua_growbuildo.c"

#endif  // GB_LUA_SWAP
