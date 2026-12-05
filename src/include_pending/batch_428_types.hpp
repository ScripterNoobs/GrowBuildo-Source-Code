// Batch 428 (gt-0429) pending types.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::lua_bridge {

// gt::lua::Value: std::variant<monostate, bool, int64, double, std::string,
// std::vector<Value>, std::map<...>> -- 0x30 bytes storage, index byte at
// +0x30 (0xff = valueless), stride 0x38 (vector loops step 0x38).
// sub_140633600 destroys the active alternative, sub_140634010 copy-constructs.
struct LuaValue428 {
    std::uint8_t storage[0x30];   // +0x00
    std::uint8_t index;           // +0x30
    std::uint8_t unknown_31[7];
};
static_assert(offsetof(LuaValue428, index) == 0x30);
static_assert(sizeof(LuaValue428) == 0x38);

// std::vector<Value> as stored in the variant (+0x00 begin, +0x08 end, +0x10 cap).
struct LuaValueVec428 {
    LuaValue428* begin;           // +0x00
    LuaValue428* end;             // +0x08
    LuaValue428* cap;             // +0x10
};
static_assert(offsetof(LuaValueVec428, cap) == 0x10);

// std::_Rb_tree node base.
struct RbNode428 {
    std::int32_t color;           // +0x00
    std::uint8_t unknown_04[4];
    RbNode428* parent;            // +0x08
    RbNode428* left;              // +0x10
    RbNode428* right;             // +0x18
};
static_assert(offsetof(RbNode428, parent) == 0x08);
static_assert(offsetof(RbNode428, left) == 0x10);
static_assert(offsetof(RbNode428, right) == 0x18);

// std::map<...> as stored in the variant: +0x00 (empty compare), header +0x08,
// node count +0x28.
struct LuaValueMap428 {
    std::uint8_t compare[8];      // +0x00
    RbNode428 header;             // +0x08
    std::uint64_t count;          // +0x28
};
static_assert(offsetof(LuaValueMap428, header) == 0x08);
static_assert(offsetof(LuaValueMap428, count) == 0x28);
static_assert(sizeof(LuaValueMap428) == 0x30);

// std::_Rb_tree<...>::_Reuse_or_alloc_node
struct RbReuseOrAlloc428 {
    RbNode428* root;              // +0x00
    RbNode428* nodes;             // +0x08
    LuaValueMap428* tree;         // +0x10
};
static_assert(sizeof(RbReuseOrAlloc428) == 0x18);

// std::function<...> (GCC): functor storage, manager, invoker.
struct StdFunction428 {
    void* functor[2];             // +0x00
    void* manager;                // +0x10  int(*)(Any_data&, const Any_data&, op)
    void* invoker;                // +0x18
};
static_assert(offsetof(StdFunction428, manager) == 0x10);
static_assert(sizeof(StdFunction428) == 0x20);

// libstdc++ __cxx11 std::string as laid out in the original.
struct Str428 {
    char* p;                      // +0x00
    std::uint64_t n;              // +0x08
    union {
        char buf[16];             // +0x10 SSO buffer
        std::uint64_t cap;        // +0x10 capacity when heap-allocated
    };
};
static_assert(offsetof(Str428, n) == 0x08);
static_assert(sizeof(Str428) == 0x20);

// Client Lua event (name + gt::lua::Value payload + two 16-byte constant
// blocks + one qword), as built by 0x1406ef510.  The optional<> wrapper
// stores the engaged flag at +0x80 (result object is 0x88 bytes, zeroed when
// disengaged).
struct LuaEvent428 {
    Str428 name;                  // +0x00
    LuaValue428 payload;          // +0x20 (index at +0x50)
    std::uint8_t const_58[16];    // +0x58  copied from 0x140c9d890
    std::uint8_t const_68[16];    // +0x68  copied from 0x140c9d8a0 / 0x140c9d8b0
    std::uint64_t value_78;       // +0x78
};
static_assert(offsetof(LuaEvent428, payload) == 0x20);
static_assert(offsetof(LuaEvent428, const_58) == 0x58);
static_assert(offsetof(LuaEvent428, value_78) == 0x78);
static_assert(sizeof(LuaEvent428) == 0x80);

struct OptLuaEvent428 {
    LuaEvent428 ev;               // +0x00
    std::uint8_t engaged;         // +0x80
    std::uint8_t unknown_81[7];
};
static_assert(offsetof(OptLuaEvent428, engaged) == 0x80);
static_assert(sizeof(OptLuaEvent428) == 0x88);

// std::pair<const std::string, gt::lua::Value> (0x58 bytes).
struct LuaPair428 {
    Str428 key;                   // +0x00
    LuaValue428 value;            // +0x20
};
static_assert(sizeof(LuaPair428) == 0x58);

}  // namespace gt::lua_bridge
