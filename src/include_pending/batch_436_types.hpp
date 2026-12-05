// Batch gt-0437 (index 436): layouts used by the converted functions at
// 0x14071fd60..0x1407284e0.  Offsets from the disassembly (out/cache/text.dis);
// object sizes from operator new / operator delete sizes and array strides.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::b436 {

// GCC __cxx11 std::string (32 bytes).
struct String {
    char* data;                 // +0x00
    std::uint64_t length;       // +0x08
    union {
        std::uint64_t capacity; // +0x10 (when heap allocated)
        char buf[16];           // +0x10 local buffer
    };
};
static_assert(offsetof(String, data) == 0x00);
static_assert(offsetof(String, length) == 0x08);
static_assert(offsetof(String, capacity) == 0x10);
static_assert(offsetof(String, buf) == 0x10);
static_assert(sizeof(String) == 0x20);

// basic_string<char16_t> (local capacity 7 code units).
struct U16String {
    char16_t* data;             // +0x00
    std::uint64_t length;       // +0x08
    union {
        std::uint64_t capacity; // +0x10
        char16_t buf[8];        // +0x10
    };
};
static_assert(offsetof(U16String, length) == 0x08);
static_assert(offsetof(U16String, capacity) == 0x10);
static_assert(sizeof(U16String) == 0x20);

// std::vector<std::uint8_t> (24 bytes, element of the vector at owner +0x1c0).
struct ByteVector {
    std::uint8_t* begin;        // +0x00
    std::uint8_t* end;          // +0x08
    std::uint8_t* cap;          // +0x10
};
static_assert(offsetof(ByteVector, cap) == 0x10);
static_assert(sizeof(ByteVector) == 0x18);  // stride 24 (0xaaaaaaaaaaaaaaab * (n >> 3))

// _Rb_tree_node_base.
struct RbNode {
    std::uint32_t color;        // +0x00
    std::uint8_t unknown_04[4];
    RbNode* parent;             // +0x08
    RbNode* left;               // +0x10
    RbNode* right;              // +0x18
};
static_assert(offsetof(RbNode, left) == 0x10);
static_assert(sizeof(RbNode) == 0x20);

// std::map<std::string, JsonValue> (object alternative of JsonValue).
struct JsonMap {
    std::uint8_t unknown_00[8];  // comparator
    RbNode header;               // +0x08 (leftmost = header.left at +0x18)
    std::uint64_t count;         // +0x28
};
static_assert(offsetof(JsonMap, header) == 0x08);
static_assert(offsetof(JsonMap, count) == 0x28);

// Variant/JSON value: 0x38 bytes, the active alternative index is the byte at
// +0x30 (2 = int64, 3 = double, 4 = string, 5 = array (vector<JsonValue>),
// 6 = object (JsonMap), 0xff = valueless).
struct JsonValue;
struct JsonVector {
    JsonValue* begin;           // +0x00
    JsonValue* end;             // +0x08
    JsonValue* cap;             // +0x10
};
struct JsonValue {
    union {
        double d;               // +0x00 (index 3)
        std::int64_t i;         // +0x00 (index 2)
        String str;             // +0x00 (index 4)
        JsonVector vec;         // +0x00 (index 5)
        JsonMap map;            // +0x00 (index 6)
        std::uint64_t words[6]; // +0x00
    };
    std::uint8_t index;         // +0x30
    std::uint8_t unknown_31[7];
};
static_assert(offsetof(JsonValue, map) == 0x00);
static_assert(offsetof(JsonValue, index) == 0x30);
static_assert(sizeof(JsonValue) == 0x38);  // array stride (0x6db6db6db6db6db7 * (n >> 3))

// Map node: key std::string at +0x20, mapped JsonValue at +0x40.
struct JsonMapNode {
    RbNode base;                // +0x00
    String key;                 // +0x20
    JsonValue value;            // +0x40
};
static_assert(offsetof(JsonMapNode, key) == 0x20);
static_assert(offsetof(JsonMapNode, value) == 0x40);

// Allowed-name list passed to the field validators: {size, data} pairs.
struct FieldName {
    std::uint64_t len;          // +0x00
    const char* ptr;            // +0x08
};
static_assert(offsetof(FieldName, ptr) == 0x08);
static_assert(sizeof(FieldName) == 0x10);
struct FieldNameSpan {
    const FieldName* data;      // +0x00
    std::uint64_t count;        // +0x08
};
static_assert(offsetof(FieldNameSpan, count) == 0x08);

// Store rectangle result of 0x140728100 (four doubles).
struct StoreRect {
    double x;                   // +0x00
    double y;                   // +0x08
    double width;               // +0x10
    double height;              // +0x18
};
static_assert(offsetof(StoreRect, height) == 0x18);

// Elements of the vector destroyed by 0x1407272d0.
struct Inner90 {                // stride 0x90
    std::uint8_t unknown_00[8];
    String s08;                 // +0x08
    String s28;                 // +0x28
    String s48;                 // +0x48
    std::uint8_t unknown_68[0x28];
};
static_assert(offsetof(Inner90, s48) == 0x48);
static_assert(sizeof(Inner90) == 0x90);
struct Inner40 {                // stride 0x40
    String s00;                 // +0x00
    String s20;                 // +0x20
};
static_assert(sizeof(Inner40) == 0x40);
struct Outer98 {                // stride 0x98
    String s00;                 // +0x00
    String s20;                 // +0x20
    std::uint8_t unknown_40[8];
    Inner40* v48_begin;         // +0x48
    Inner40* v48_end;           // +0x50
    Inner40* v48_cap;           // +0x58
    Inner90* v60_begin;         // +0x60
    Inner90* v60_end;           // +0x68
    Inner90* v60_cap;           // +0x70
    std::uint8_t unknown_78[0x20];
};
static_assert(offsetof(Outer98, v48_begin) == 0x48);
static_assert(offsetof(Outer98, v60_cap) == 0x70);
static_assert(sizeof(Outer98) == 0x98);
struct Outer98Vector {
    Outer98* begin;             // +0x00
    Outer98* end;               // +0x08
    Outer98* cap;               // +0x10
};

// Heap node freed by the 0x140726d40 / 0x140726e00 invokers (delete size
// 0x148): key std::string at +0x20, strings at +0x40 and +0xb8.
struct Node148 {
    std::uint8_t unknown_00[8];
    std::uint64_t id;           // +0x08
    std::uint8_t unknown_10[0x10];
    String s20;                 // +0x20 (key: data +0x20, length +0x28)
    String s40;                 // +0x40
    std::uint8_t unknown_60[0x58];
    String sb8;                 // +0xb8
    std::uint8_t unknown_d8[0x70];
};
static_assert(offsetof(Node148, id) == 0x08);
static_assert(offsetof(Node148, s20) == 0x20);
static_assert(offsetof(Node148, s40) == 0x40);
static_assert(offsetof(Node148, sb8) == 0xb8);
static_assert(sizeof(Node148) == 0x148);

// Capture of the 0x140726d40 / 0x140726e00 / 0x140727190 / 0x140727240
// lambdas: +0x00 pointer to a pointer to the slot, +0x10 key data,
// +0x18 key length.
struct SlotCapture {
    void** slot_ref;            // +0x00 (*slot_ref = slot or object)
    std::uint8_t unknown_08[8];
    const char* key;            // +0x10
    std::uint64_t key_len;      // +0x18
};
static_assert(offsetof(SlotCapture, key) == 0x10);
static_assert(offsetof(SlotCapture, key_len) == 0x18);

}  // namespace gt::b436
