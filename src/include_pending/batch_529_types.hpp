// batch 529 (gt-0530) layouts.  Lua 5.4 internals as observed in the asm of
// 0x140918c70 / 0x14091aca0 / 0x14091af40 / 0x14091fbe0 (inlined
// lua_pushinteger / lua_pushboolean / lua_pushcclosure / index2value).
// Kept in a batch-local namespace; the importer may fold these into the
// lua_bridge owner header.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::lua_bridge::b529 {

// TValue: 8-byte value + 1-byte tag, stride 16.
struct TValue {
    std::uint64_t value;
    std::uint8_t tt;
    std::uint8_t unknown_9[7];
};
static_assert(offsetof(TValue, value) == 0x0);
static_assert(offsetof(TValue, tt) == 0x8);
static_assert(sizeof(TValue) == 0x10);

struct CallInfo {
    TValue* func;   // +0x00
};
static_assert(offsetof(CallInfo, func) == 0x0);

// global_State fields touched here.
struct GlobalState {
    std::uint8_t unknown_0[0x18];
    std::int64_t GCdebt;          // +0x18
    std::uint8_t unknown_20[0x30];
    TValue nilvalue;              // +0x50
    std::uint8_t unknown_60[0x4];
    std::uint8_t currentwhite;    // +0x64
    std::uint8_t unknown_65[0xb];
    void* allgc;                  // +0x70
};
static_assert(offsetof(GlobalState, GCdebt) == 0x18);
static_assert(offsetof(GlobalState, nilvalue) == 0x50);
static_assert(offsetof(GlobalState, currentwhite) == 0x64);
static_assert(offsetof(GlobalState, allgc) == 0x70);

// lua_State fields touched here.
struct State {
    std::uint8_t unknown_0[0x10];
    TValue* top;          // +0x10
    GlobalState* l_G;     // +0x18
    CallInfo* ci;         // +0x20
    std::uint8_t unknown_28[0x18];
    TValue* tbclist;      // +0x40
};
static_assert(offsetof(State, top) == 0x10);
static_assert(offsetof(State, l_G) == 0x18);
static_assert(offsetof(State, ci) == 0x20);
static_assert(offsetof(State, tbclist) == 0x40);

// CClosure with one upvalue (luaC_newobj(L, LUA_VCCL, 48)).
struct CClosure1 {
    void* next;              // +0x00
    std::uint8_t tt;         // +0x08
    std::uint8_t marked;     // +0x09
    std::uint8_t nupvalues;  // +0x0a
    std::uint8_t unknown_b[0xd];
    void* f;                 // +0x18
    std::uint64_t up_value;  // +0x20 upvalue[0].value
    std::uint8_t up_tt;      // +0x28 upvalue[0].tt
};
static_assert(offsetof(CClosure1, next) == 0x0);
static_assert(offsetof(CClosure1, tt) == 0x8);
static_assert(offsetof(CClosure1, marked) == 0x9);
static_assert(offsetof(CClosure1, nupvalues) == 0xa);
static_assert(offsetof(CClosure1, f) == 0x18);
static_assert(offsetof(CClosure1, up_value) == 0x20);
static_assert(offsetof(CClosure1, up_tt) == 0x28);

// luaL_Reg
struct LuaReg {
    const char* name;
    void* func;
};
static_assert(sizeof(LuaReg) == 0x10);

// std::__cxx11::basic_string<char> (GCC ABI) as written in place.
struct RawString {
    char* p;                 // +0x00
    std::uint64_t size;      // +0x08
    union {
        char local[16];      // +0x10
        std::uint64_t capacity;
    };
};
static_assert(offsetof(RawString, size) == 0x8);
static_assert(offsetof(RawString, local) == 0x10);

// Owner of the drop.watch service (lua extra-space object, `*(L - 8)`).
// Only accessed through GB_FIELD at the offsets used by 0x14091fbe0.

}  // namespace gt::lua_bridge::b529
