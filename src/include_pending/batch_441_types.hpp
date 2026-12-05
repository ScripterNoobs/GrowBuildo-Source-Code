// batch 441 (gt-0442) layouts. Kept local to this batch (namespace b441);
// they mirror the libstdc++ objects the two functions touch.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::lua_bridge::b441 {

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

// std::map impl: empty comparator (+padding), header, node count.
struct RbTree {
    std::uint64_t unknown_00;  // +0x00
    RbNode header;             // +0x08
    std::uint64_t count;       // +0x28
};
static_assert(offsetof(RbTree, header) == 0x08);
static_assert(offsetof(RbTree, count) == 0x28);

struct Value;

// 0x38-byte value variant; index at +0x30: 0 nil, 1 bool, 2 int64,
// 3 double, 4 std::string, 5 std::vector<Value>, 6 std::map<string, Value>,
// 0xff valueless.  0x140634010 copy-constructs, 0x140633600 destroys.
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

// 0x68-byte vector element (stride proven by the /104 size computation).
struct NamedValue {
    std::uint8_t head_00[0x10];  // +0x00 copied as one 16-byte block
    RawStr name;                 // +0x10
    Value value;                 // +0x30 (index at +0x60)
};
static_assert(offsetof(NamedValue, name) == 0x10);
static_assert(offsetof(NamedValue, value) == 0x30);
static_assert(sizeof(NamedValue) == 0x68);

// Owner of a std::vector<NamedValue> at +0x30.
struct NamedValueOwner {
    std::uint8_t unknown_00[0x30];
    NamedValue* begin;   // +0x30
    NamedValue* end;     // +0x38
    NamedValue* cap;     // +0x40
};
static_assert(offsetof(NamedValueOwner, begin) == 0x30);
static_assert(offsetof(NamedValueOwner, end) == 0x38);
static_assert(offsetof(NamedValueOwner, cap) == 0x40);

// Node of std::map<std::uint32_t, std::string>.
struct UIntStrNode {
    RbNode base;          // +0x00
    std::uint32_t key;    // +0x20
    std::uint32_t unknown_24;
    RawStr value;         // +0x28
};
static_assert(offsetof(UIntStrNode, key) == 0x20);
static_assert(offsetof(UIntStrNode, value) == 0x28);

// Object holding a std::map<std::uint32_t, std::string> at +0xe8
// (header at +0xf0, root at +0xf8).
struct UIntStrMapOwner {
    std::uint8_t unknown_00[0xe8];
    RbTree map;           // +0xe8
};
static_assert(offsetof(UIntStrMapOwner, map) == 0xe8);
static_assert(offsetof(UIntStrMapOwner, map.header) == 0xf0);
static_assert(offsetof(UIntStrMapOwner, map.header.parent) == 0xf8);

}  // namespace gt::lua_bridge::b441
