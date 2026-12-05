// Batch gt-0528 (index 527): Lua 5.4 C-API sequence inlined by LTO:
//   lua_pushinteger(L, (lua_Unsigned)id); lua_pushcclosure(L, sub_140903d40, 1);
//   then sub_140981160(L, L->top - 2, arg)  (callee consumes the slot below the closure).
#include <cstdint>
#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" void* sub_140992840(void* L, std::uint64_t size, std::int32_t tt);   // luaC_newobj
extern "C" void sub_140995210(void* L);                                           // luaC_step
extern "C" std::int64_t sub_140981160(void* L, std::uint8_t* slot, void* arg);
extern "C" void sub_140903d40();                                                   // lua_CFunction

namespace gt::avatar {

// layout: lua_State +0x10 top (StkId, 16-byte TValue), +0x18 l_G (global_State*)
// layout: global_State +0x18 GCdebt, +0x64 currentwhite, +0x70 allgc
// layout: CClosure +0x00 next, +0x08 tt, +0x09 marked, +0x0a nupvalues,
//         +0x18 f, +0x20 upvalue[0].value, +0x28 upvalue[0].tt
std::int64_t sub_14090b500(std::uint8_t* L, void* arg, std::uint32_t value)
{
    std::uint8_t* top = *reinterpret_cast<std::uint8_t**>(L + 0x10);
    top[8] = 3;                                                     // LUA_VNUMINT
    *reinterpret_cast<std::uint64_t*>(top) = static_cast<std::uint64_t>(value);
    std::uint8_t* g = *reinterpret_cast<std::uint8_t**>(L + 0x18);
    *reinterpret_cast<std::uint8_t**>(L + 0x10) = top + 0x10;

    std::uint8_t* cl = static_cast<std::uint8_t*>(sub_140992840(L, 0x30, 6));
    std::uint8_t white = g[0x64];
    cl[8] = 0x26;                                                   // LUA_VCCL
    cl[9] = static_cast<std::uint8_t>(white & 0x18);
    *reinterpret_cast<void**>(cl) = *reinterpret_cast<void**>(g + 0x70);
    *reinterpret_cast<void**>(g + 0x70) = cl;
    cl[0xa] = 1;
    std::uint8_t* t = *reinterpret_cast<std::uint8_t**>(L + 0x10);
    *reinterpret_cast<void**>(cl + 0x18) = reinterpret_cast<void*>(&sub_140903d40);
    *reinterpret_cast<std::uint64_t*>(cl + 0x20) = *reinterpret_cast<std::uint64_t*>(t - 0x10);
    cl[0x28] = t[-8];
    *reinterpret_cast<std::uint8_t**>(t - 0x10) = cl;
    t[-8] = 0x66;                                                   // ctb(LUA_VCCL)
    std::uint8_t* g2 = *reinterpret_cast<std::uint8_t**>(L + 0x18);
    *reinterpret_cast<std::uint8_t**>(L + 0x10) = t;
    if (*reinterpret_cast<std::int64_t*>(g2 + 0x18) > 0) {
        sub_140995210(L);
        t = *reinterpret_cast<std::uint8_t**>(L + 0x10);
    }
    return sub_140981160(L, t - 0x20, arg);
}

} // namespace gt::avatar

GB_HOOK(0x14090b500, gt::avatar::sub_14090b500)
