// Batch gt-0435 (index 434): layouts used by the gt::lua::ClientLuaHost
// helpers at 0x14071ac40..0x14071cfb2.  Offsets from the disassembly
// (chunk 140712cc0.asm); node and object sizes from the operator delete
// sizes (0x58, 0x8, 0xe8, 0x130, 0x40, 0x50).
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::b434 {

// GCC __cxx11 std::string (32 bytes).
struct String {
    char* data;                 // +0x00
    std::uint64_t length;       // +0x08
    std::uint64_t capacity;     // +0x10 (local buffer, first 8 bytes)
    std::uint8_t local_tail[8]; // +0x18
};
static_assert(offsetof(String, data) == 0x00);
static_assert(offsetof(String, length) == 0x08);
static_assert(offsetof(String, capacity) == 0x10);
static_assert(sizeof(String) == 0x20);

// std::string_view as passed by pointer to the invokers: {size, data}.
struct StringView {
    std::uint64_t length;       // +0x00
    const char* data;           // +0x08
};
static_assert(offsetof(StringView, length) == 0x00);
static_assert(offsetof(StringView, data) == 0x08);

// _Rb_tree_node_base.
struct RbNode {
    std::uint32_t color;        // +0x00
    std::uint8_t unknown_04[4];
    RbNode* parent;             // +0x08
    RbNode* left;               // +0x10
    RbNode* right;              // +0x18
};
static_assert(offsetof(RbNode, parent) == 0x08);
static_assert(offsetof(RbNode, left) == 0x10);
static_assert(offsetof(RbNode, right) == 0x18);

// _Rb_tree header (+ node count), 0x28 bytes.
struct RbHeader {
    std::uint32_t color;        // +0x00
    std::uint8_t unknown_04[4];
    RbNode* root;               // +0x08
    RbNode* leftmost;           // +0x10
    RbNode* rightmost;          // +0x18
    std::uint64_t count;        // +0x20
};
static_assert(offsetof(RbHeader, root) == 0x08);
static_assert(offsetof(RbHeader, leftmost) == 0x10);
static_assert(offsetof(RbHeader, rightmost) == 0x18);
static_assert(offsetof(RbHeader, count) == 0x20);
static_assert(sizeof(RbHeader) == 0x28);

// gt::lua::Value-like variant: 0x30 bytes of storage + index byte.
// index 0xff = valueless; 0..3 trivial; 5 -> sub_140633530(&storage);
// 6 -> sub_1406336a0(words[2]); otherwise std::string in the storage.
struct Value {
    std::uint64_t words[6];     // +0x00 storage
    std::uint8_t index;         // +0x30
};
static_assert(offsetof(Value, words) == 0x00);
static_assert(offsetof(Value, index) == 0x30);

// Record destroyed by 0x14071cc10 (lives at value-node +0x28).
struct Record {
    std::uint8_t unknown_00[0x28];
    String name;                // +0x28
    std::uint8_t unknown_48[0x50];
    Value value;                // +0x98 (index at +0xc8)
};
static_assert(offsetof(Record, name) == 0x28);
static_assert(offsetof(Record, value) == 0x98);
static_assert(offsetof(Record, value) + offsetof(Value, index) == 0xc8);

// Node of the two per-entry maps (operator delete size 0x130).
struct ValueNode {
    RbNode base;                // +0x00
    std::uint8_t unknown_20[8];
    Record record;              // +0x28 (name +0x50, value +0xc0, index +0xf0)
};
static_assert(offsetof(ValueNode, record) == 0x28);
static_assert(offsetof(ValueNode, record) + offsetof(Record, name) == 0x50);
static_assert(offsetof(ValueNode, record) + offsetof(Record, value) == 0xc0);

// Entry owned through a heap holder (holder 8 bytes, entry 0xe8 bytes).
struct Entry {
    std::uint8_t unknown_00[0x20];
    String str_20;              // +0x20
    String str_40;              // +0x40
    std::uint8_t unknown_60[0x18];
    std::uint8_t flag_78;       // +0x78
    std::uint8_t unknown_79[0x0f];
    RbHeader map_88;            // +0x88 (root +0x90)
    std::uint8_t unknown_b0[8];
    RbHeader map_b8;            // +0xb8 (root +0xc0)
    std::uint16_t state_e0;     // +0xe0
    std::uint8_t unknown_e2[6];
};
static_assert(offsetof(Entry, str_20) == 0x20);
static_assert(offsetof(Entry, str_40) == 0x40);
static_assert(offsetof(Entry, flag_78) == 0x78);
static_assert(offsetof(Entry, map_88) == 0x88);
static_assert(offsetof(Entry, map_b8) == 0xb8);
static_assert(offsetof(Entry, state_e0) == 0xe0);
static_assert(sizeof(Entry) == 0xe8);

struct EntryHolder {
    Entry* entry;               // +0x00
};
static_assert(sizeof(EntryHolder) == 0x8);

// Node of the container map, keyed by uint64 (operator delete size 0x58).
struct EntryNode {
    RbNode base;                // +0x00
    std::uint64_t key;          // +0x20
    EntryHolder* holder;        // +0x28
    std::uint64_t value_30;     // +0x30
    std::uint8_t unknown_38[0x20];
};
static_assert(offsetof(EntryNode, key) == 0x20);
static_assert(offsetof(EntryNode, holder) == 0x28);
static_assert(offsetof(EntryNode, value_30) == 0x30);
static_assert(sizeof(EntryNode) == 0x58);

// Container: std::map<uint64_t, holder> + one uint64 (0x38 bytes; stored
// in a 0x50-byte _Sp_counted_ptr_inplace at +0x10).
struct Container {
    std::uint8_t compare_00[8]; // +0x00
    RbHeader header;            // +0x08 (root +0x10, leftmost +0x18, count +0x28)
    std::uint64_t current_30;   // +0x30
};
static_assert(offsetof(Container, header) == 0x08);
static_assert(offsetof(Container, current_30) == 0x30);

struct ContainerInplace {
    void* vtable;               // +0x00
    std::uint8_t counts_08[8];  // +0x08
    Container object;           // +0x10 (tree root at +0x20)
};
static_assert(offsetof(ContainerInplace, object) == 0x10);

// Capture of the remove lambda (0x14071b310).
struct RemoveCapture {
    void* owner;                // +0x00 first argument of sub_140706fa0
    Container* container;       // +0x08
    std::uint8_t unknown_10[8];
    String name;                // +0x18
};
static_assert(offsetof(RemoveCapture, container) == 0x08);
static_assert(offsetof(RemoveCapture, name) == 0x18);

// Capture of the callback-forwarding lambda (0x14071ade0).
struct ForwardCapture {
    void* host;                 // +0x00 (std::function at +0x90)
    String str_08;              // +0x08
    String str_28;              // +0x28
};
static_assert(offsetof(ForwardCapture, str_08) == 0x08);
static_assert(offsetof(ForwardCapture, str_28) == 0x28);

// Key node of the recursive string map erased by 0x14071cce0 (0x40 bytes).
struct StringNode {
    RbNode base;                // +0x00
    String key;                 // +0x20
};
static_assert(offsetof(StringNode, key) == 0x20);
static_assert(sizeof(StringNode) == 0x40);

// Result of _M_get_insert_unique_pos: {x, y}.
struct InsertPos {
    RbNode* first;              // +0x00
    RbNode* second;             // +0x08
};
static_assert(offsetof(InsertPos, second) == 0x08);

}  // namespace gt::b434
