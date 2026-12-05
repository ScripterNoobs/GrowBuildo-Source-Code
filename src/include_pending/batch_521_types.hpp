// Pending types for batch gt-0522 (index 521); to be merged into include/gt/types_avatar.hpp.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::avatar {

// std::_Rb_tree node of a map whose value_type is 16 trivially copyable bytes
// (node size 0x30, allocated with operator new(0x30) in 0x1408decd0).
struct RbNode16 {
    std::int32_t color;          // +0x00 _M_color
    std::uint8_t unknown_04[4];  // +0x04
    RbNode16* parent;            // +0x08
    RbNode16* left;              // +0x10
    RbNode16* right;             // +0x18
    std::uint8_t value[16];      // +0x20
};
static_assert(offsetof(RbNode16, color) == 0x00);
static_assert(offsetof(RbNode16, parent) == 0x08);
static_assert(offsetof(RbNode16, left) == 0x10);
static_assert(offsetof(RbNode16, right) == 0x18);
static_assert(offsetof(RbNode16, value) == 0x20);
static_assert(sizeof(RbNode16) == 0x30);

// std::_Rb_tree<...>::_Reuse_or_alloc_node
struct RbReuseOrAlloc16 {
    RbNode16* root;   // +0x00 _M_root
    RbNode16* nodes;  // +0x08 _M_nodes
};
static_assert(offsetof(RbReuseOrAlloc16, root) == 0x00);
static_assert(offsetof(RbReuseOrAlloc16, nodes) == 0x08);

// Vector of 0x118-byte metadata records: begin at +0x08, end at +0x10
// (0x1408dea00, 0x1408dea90, 0x1408e6630).
struct MetaRecordVec {
    std::uint8_t unknown_00[8];
    std::uint8_t* begin;  // +0x08
    std::uint8_t* end;    // +0x10
};
static_assert(offsetof(MetaRecordVec, begin) == 0x08);
static_assert(offsetof(MetaRecordVec, end) == 0x10);

// {vector*, cached begin, index} cursor used by 0x1408dea90.
struct MetaRecordCursor {
    MetaRecordVec* vec;       // +0x00
    std::uint8_t* begin;      // +0x08
    std::uint32_t index;      // +0x10
};
static_assert(offsetof(MetaRecordCursor, vec) == 0x00);
static_assert(offsetof(MetaRecordCursor, begin) == 0x08);
static_assert(offsetof(MetaRecordCursor, index) == 0x10);

// Body-capture context of a curl write callback (0x1408df520): a std::string
// body at +0x00, flags at +0x20..+0x22, size limit at +0x28.
struct BodyCapture {
    char* data;                  // +0x00 std::string _M_p
    std::uint64_t size;          // +0x08 std::string _M_string_length
    std::uint8_t sso[16];        // +0x10
    std::uint8_t overflow;       // +0x20 set when the limit would be exceeded
    std::uint8_t saw_nul;        // +0x21 set when a NUL byte is seen
    std::uint8_t allow_binary;   // +0x22 skip the NUL scan
    std::uint8_t unknown_23[5];
    std::uint64_t limit;         // +0x28
};
static_assert(offsetof(BodyCapture, size) == 0x08);
static_assert(offsetof(BodyCapture, overflow) == 0x20);
static_assert(offsetof(BodyCapture, saw_nul) == 0x21);
static_assert(offsetof(BodyCapture, allow_binary) == 0x22);
static_assert(offsetof(BodyCapture, limit) == 0x28);

}  // namespace gt::avatar
