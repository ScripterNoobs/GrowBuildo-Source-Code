// batch 545 (gt-0546) layouts.  Lua 5.4.8 internals as compiled into the
// original (lua_State / TValue / CClosure offsets observed in the asm of the
// lua_* API clones in this batch) plus the local std::set<int> used by
// 0x14097f980.  To be merged by the importer.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::lua_bridge {

// TValue: 8-byte value + 1-byte tag, stride 16.
struct LuaTValue {
    std::uint64_t value;
    std::uint8_t tt;
    std::uint8_t unknown_9[7];
};
static_assert(offsetof(LuaTValue, value) == 0x0);
static_assert(offsetof(LuaTValue, tt) == 0x8);
static_assert(sizeof(LuaTValue) == 0x10);

// CallInfo: func (StkId) at +0, top at +8.
struct LuaCallInfo {
    LuaTValue* func;
    LuaTValue* top;
};
static_assert(offsetof(LuaCallInfo, func) == 0x0);
static_assert(offsetof(LuaCallInfo, top) == 0x8);

// lua_State (only the fields touched here).
struct LuaState {
    std::uint8_t unknown_0[0x10];
    LuaTValue* top;          // +0x10
    std::uint8_t* l_G;       // +0x18 global_State (+0x18 GCdebt, +0x40 l_registry, +0x50 nilvalue)
    LuaCallInfo* ci;         // +0x20
    LuaTValue* stack_last;   // +0x28
};
static_assert(offsetof(LuaState, top) == 0x10);
static_assert(offsetof(LuaState, l_G) == 0x18);
static_assert(offsetof(LuaState, ci) == 0x20);
static_assert(offsetof(LuaState, stack_last) == 0x28);

// std::set<int> as laid out on the stack of 0x14097f980 (rsp+0x40).
struct LocalIntSet {
    std::uint8_t compare_0[8];
    std::int32_t header_color;   // +0x08
    std::uint8_t unknown_c[4];
    void* root;                  // +0x10
    void* leftmost;              // +0x18
    void* rightmost;             // +0x20
    std::uint64_t count;         // +0x28
};
static_assert(offsetof(LocalIntSet, header_color) == 0x8);
static_assert(offsetof(LocalIntSet, root) == 0x10);
static_assert(offsetof(LocalIntSet, leftmost) == 0x18);
static_assert(offsetof(LocalIntSet, rightmost) == 0x20);
static_assert(offsetof(LocalIntSet, count) == 0x28);
static_assert(sizeof(LocalIntSet) == 0x30);

}  // namespace gt::lua_bridge
