// batch_546_types.hpp - pending layouts for gt-0547 (replica packet JSON maps).
// JsonValue: 0x38-byte std::variant-like JSON value (stride 0x38 proven by the
// array copy loop in 0x140988dd0).  Index byte at +0x30: 0 null, 1 bool,
// 2/3 8-byte scalar, 4 std::string, 5 std::vector<JsonValue>,
// 6 std::map<std::string, JsonValue>, 0xff (-1) valueless.
// sub_140633600 destroys the active alternative, sub_140634010 copy-constructs.
// JsonObjectNode: std::_Rb_tree_node<pair<const std::string, JsonValue>>,
// 0x78 bytes (allocation size proven by operator new(0x78)).
#pragma once
#include <cstddef>
#include <cstdint>
#include <gt/types_enet.hpp>

namespace gt::enet {

// std::_Rb_tree header part of a std::map (after the empty comparator).
struct JsonMapImpl {
    std::uint64_t unknown_00;        // +0x00 (empty std::less + padding)
    std::int32_t  color;             // +0x08 header _M_color
    std::uint32_t unknown_0c;
    void*         parent;            // +0x10 header _M_parent (root)
    void*         left;              // +0x18 header _M_left (leftmost)
    void*         right;             // +0x20 header _M_right (rightmost)
    std::uint64_t count;             // +0x28 _M_node_count
};
static_assert(offsetof(JsonMapImpl, color) == 0x08);
static_assert(offsetof(JsonMapImpl, parent) == 0x10);
static_assert(offsetof(JsonMapImpl, left) == 0x18);
static_assert(offsetof(JsonMapImpl, right) == 0x20);
static_assert(offsetof(JsonMapImpl, count) == 0x28);

struct JsonValue;
struct JsonArrayImpl {
    JsonValue* begin;                // +0x00
    JsonValue* end;                  // +0x08
    JsonValue* cap;                  // +0x10
};

struct JsonValue {
    union {
        std::uint8_t  b;             // index 1
        std::uint64_t u64;           // index 2/3 (copied as raw 8 bytes)
        RawString     str;           // index 4
        JsonArrayImpl arr;           // index 5
        JsonMapImpl   map;           // index 6
        std::uint8_t  raw[0x30];
    };
    std::int8_t   index;             // +0x30
    std::uint8_t  unknown_31[7];
};
static_assert(offsetof(JsonValue, index) == 0x30);
static_assert(sizeof(JsonValue) == 0x38);

struct JsonObjectNode {
    std::int32_t  color;             // +0x00
    std::uint32_t unknown_04;
    void*         parent;            // +0x08
    void*         left;              // +0x10
    void*         right;             // +0x18
    RawString     key;               // +0x20
    JsonValue     value;             // +0x40
};
static_assert(offsetof(JsonObjectNode, left) == 0x10);
static_assert(offsetof(JsonObjectNode, right) == 0x18);
static_assert(offsetof(JsonObjectNode, key) == 0x20);
static_assert(offsetof(JsonObjectNode, value) == 0x40);
static_assert(sizeof(JsonObjectNode) == 0x78);

}  // namespace gt::enet
