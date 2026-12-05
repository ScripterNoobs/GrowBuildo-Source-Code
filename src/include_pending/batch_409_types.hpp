// Layouts observed in batch gt-0410 (work/batches.json index 409).
// Only fields touched by the converted code are named; everything else stays
// opaque and is reached through GB_FIELD with a "// layout:" comment.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::ui::b409 {

// Raw GCC __cxx11::basic_string<char> layout (32 bytes).
struct RawStr {
    char* ptr;                 // +0x00
    std::uint64_t len;         // +0x08
    union {
        char buf[16];          // +0x10 local buffer
        std::uint64_t cap;     // +0x10 capacity when heap allocated
    };
};
static_assert(offsetof(RawStr, ptr) == 0x00);
static_assert(offsetof(RawStr, len) == 0x08);
static_assert(offsetof(RawStr, buf) == 0x10);
static_assert(sizeof(RawStr) == 0x20);

// (const char*, size) view as read by the callers (first two words of a
// std::string or of a string_view).
struct StrRef {
    const char* ptr;           // +0x00
    std::uint64_t len;         // +0x08
};
static_assert(offsetof(StrRef, len) == 0x08);

// Client-UI JSON value (tagged union, tag byte at +0x30):
// 1 = bool, 2 = int64, 3 = double, 4 = string, 6 = object.
struct UiValue {
    union {
        std::uint8_t b;        // tag 1
        std::int64_t i;        // tag 2
        double d;              // tag 3
        RawStr s;              // tag 4
        std::uint8_t raw[0x30];
    };
    std::uint8_t tag;          // +0x30
};
static_assert(offsetof(UiValue, tag) == 0x30);

// 96-byte deque element: two strings followed by four 8-byte words.
struct UiDequeElem {
    RawStr s0;                 // +0x00
    RawStr s1;                 // +0x20
    std::uint64_t w40;         // +0x40
    std::uint64_t w48;         // +0x48
    std::uint64_t w50;         // +0x50
    std::uint64_t w58;         // +0x58
};
static_assert(offsetof(UiDequeElem, s1) == 0x20);
static_assert(offsetof(UiDequeElem, w40) == 0x40);
static_assert(offsetof(UiDequeElem, w58) == 0x58);
static_assert(sizeof(UiDequeElem) == 0x60);  // stride 96 (0xAAAB.. * (x >> 5))

// std::deque<UiDequeElem>::iterator (5 elements per 480-byte node).
struct UiDequeIter {
    UiDequeElem* cur;          // +0x00
    UiDequeElem* first;        // +0x08
    UiDequeElem* last;         // +0x10
    UiDequeElem** node;        // +0x18
};
static_assert(offsetof(UiDequeIter, last) == 0x10);
static_assert(offsetof(UiDequeIter, node) == 0x18);
static_assert(sizeof(UiDequeIter) == 0x20);

// 32-byte result built by 0x14067dc70 (written through the hidden result pointer).
struct UiFlagsResult {
    std::uint8_t flags[8];     // +0x00
    std::uint8_t blob[16];     // +0x08 copied from model +0x160
    std::uint64_t id;          // +0x18
};
static_assert(offsetof(UiFlagsResult, blob) == 0x08);
static_assert(offsetof(UiFlagsResult, id) == 0x18);
static_assert(sizeof(UiFlagsResult) == 0x20);

// Red-black tree node header (std::_Rb_tree_node_base) and key word at +0x20.
struct RbNode {
    std::uint32_t color;       // +0x00
    std::uint32_t pad_04;
    RbNode* parent;            // +0x08
    RbNode* left;              // +0x10
    RbNode* right;             // +0x18
    std::uint64_t key;         // +0x20
};
static_assert(offsetof(RbNode, left) == 0x10);
static_assert(offsetof(RbNode, right) == 0x18);
static_assert(offsetof(RbNode, key) == 0x20);

}  // namespace gt::ui::b409
