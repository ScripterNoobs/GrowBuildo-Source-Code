// batch_543 (gt-0544) pending shared types; the importer merges this into include/.
// Everything lives in gt::lua_bridge::b543 so it cannot collide with the
// pending layouts of other batches (batch_545 LuaState, batch_546 JsonValue,
// batch_559 StrView) until the importer unifies them.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::lua_bridge::b543 {

// std::string_view as laid out by libstdc++ (length first, then data).
// Passed by hidden reference to the error-throw builders 0x140b979f8 /
// 0x140b97ad4 and as array elements of KeyList.
struct ErrText {
    std::uint64_t len;  // +0x00
    const char* ptr;    // +0x08
};
static_assert(offsetof(ErrText, len) == 0x0);
static_assert(offsetof(ErrText, ptr) == 0x8);
static_assert(sizeof(ErrText) == 0x10);

// std::span<const std::string_view> passed by hidden reference to the
// allowed-keys checks 0x14096c750 / 0x14096c580.
struct KeyList {
    const ErrText* data;  // +0x00
    std::uint64_t count;  // +0x08
};
static_assert(offsetof(KeyList, count) == 0x8);

// Lua 5.4 TValue (16 bytes): value, then type tag byte.
struct TValue {
    std::uint64_t value;  // +0x00
    std::uint8_t tt;      // +0x08
    std::uint8_t unknown_09[7];
};
static_assert(offsetof(TValue, tt) == 0x8);
static_assert(sizeof(TValue) == 0x10);

// Lua 5.4 global_State: only GCdebt is touched (luaC_checkGC).
struct GlobalState {
    std::uint8_t unknown_00[0x18];
    std::int64_t gc_debt;  // +0x18
};
static_assert(offsetof(GlobalState, gc_debt) == 0x18);

// Lua 5.4 lua_State: fields touched by the inlined API macros.
struct LuaState {
    std::uint8_t unknown_00[0x10];
    TValue* top;          // +0x10
    GlobalState* l_G;     // +0x18
    std::uint8_t unknown_20[0x20];
    TValue* tbclist;      // +0x40
};
static_assert(offsetof(LuaState, top) == 0x10);
static_assert(offsetof(LuaState, l_G) == 0x18);
static_assert(offsetof(LuaState, tbclist) == 0x40);

// Header of a GCObject (TString etc.): tt byte at +8.
struct GCHeader {
    void* next;        // +0x00
    std::uint8_t tt;   // +0x08
};
static_assert(offsetof(GCHeader, tt) == 0x8);

// libstdc++ __cxx11::basic_string (32 bytes).
struct RawStr {
    char* p;             // +0x00
    std::uint64_t len;   // +0x08
    union {
        char buf[16];    // +0x10
        std::uint64_t cap;
    };
};
static_assert(offsetof(RawStr, len) == 0x8);
static_assert(offsetof(RawStr, buf) == 0x10);
static_assert(sizeof(RawStr) == 0x20);

// std::_Rb_tree_node_base.
struct RbNode {
    std::int32_t color;     // +0x00
    std::uint32_t unknown_04;
    RbNode* parent;         // +0x08
    RbNode* left;           // +0x10
    RbNode* right;          // +0x18
};
static_assert(offsetof(RbNode, parent) == 0x08);
static_assert(offsetof(RbNode, left) == 0x10);
static_assert(offsetof(RbNode, right) == 0x18);

// std::map impl (empty comparator, then header, then node count).
struct RbTree {
    std::uint64_t unknown_00;  // +0x00 comparator + padding
    RbNode header;             // +0x08 (color, root, leftmost, rightmost)
    std::uint64_t count;       // +0x28
};
static_assert(offsetof(RbTree, header) == 0x08);
static_assert(offsetof(RbTree, count) == 0x28);

struct Value;

// 0x38-byte JSON-like value variant (same layout as batch_546 JsonValue):
// index at +0x30: 0 nil, 1 bool, 2 int64, 3 double, 4 std::string,
// 5 std::vector<Value>, 6 std::map<std::string, Value>, 0xff valueless.
// 0x140633600 destroys the active alternative.
struct Value {
    union {
        std::uint8_t b;
        std::int64_t i64;
        double f64;
        RawStr str;
        struct {
            Value* begin;
            Value* end;
            Value* cap;
        } arr;
        RbTree map;
        std::uint8_t raw[0x30];
    };
    std::int8_t index;  // +0x30
    std::uint8_t unknown_31[7];
};
static_assert(offsetof(Value, index) == 0x30);
static_assert(sizeof(Value) == 0x38);

// Node of std::map<std::int64_t, Value> (allocation size 0x60 proven by
// operator new(0x60) in 0x140972fb0).
struct IntValueNode {
    RbNode base;          // +0x00
    std::int64_t key;     // +0x20
    Value value;          // +0x28 (index at +0x58)
};
static_assert(offsetof(IntValueNode, key) == 0x20);
static_assert(offsetof(IntValueNode, value) == 0x28);
static_assert(sizeof(IntValueNode) == 0x60);

// Node of std::map<std::string, Value> (key length read at +0x28).
struct StrValueNode {
    RbNode base;          // +0x00
    RawStr key;           // +0x20
    Value value;          // +0x40 (index at +0x70)
};
static_assert(offsetof(StrValueNode, key) == 0x20);
static_assert(offsetof(StrValueNode, value) == 0x40);

// Limits read by 0x140974d80 (all must be nonzero).
struct ValueLimits {
    std::uint64_t max_depth;         // +0x00
    std::uint64_t max_nodes;         // +0x08
    std::uint64_t max_string_bytes;  // +0x10
    std::uint64_t max_total_bytes;   // +0x18
};
static_assert(offsetof(ValueLimits, max_total_bytes) == 0x18);

// Target context filled by 0x1409735e0 (data scope parsing).
struct ScopeTarget {
    std::int64_t player_owner;     // +0x00
    std::int64_t player_session;   // +0x08
    std::uint8_t unknown_10[8];
    std::uint8_t has_player;       // +0x18
    std::uint8_t unknown_19[7];
    std::int64_t world_owner;      // +0x20
    std::int64_t world_id;         // +0x28
    std::uint8_t has_world;        // +0x30
};
static_assert(offsetof(ScopeTarget, player_session) == 0x08);
static_assert(offsetof(ScopeTarget, has_player) == 0x18);
static_assert(offsetof(ScopeTarget, world_owner) == 0x20);
static_assert(offsetof(ScopeTarget, world_id) == 0x28);
static_assert(offsetof(ScopeTarget, has_world) == 0x30);

}  // namespace gt::lua_bridge::b543
