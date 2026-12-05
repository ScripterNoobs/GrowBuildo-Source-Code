// batch_320_types.hpp - layouts used by src_pending/gt/ui/gt-0321.cpp
// (batch index 320, gt-0321, 0x1404d7750 .. 0x1404d89c0).
//
// Only local helper layouts (libstdc++ containers as laid out by the GCC
// __cxx11 ABI and the element types of the containers these functions
// operate on). Game objects are still reached through GB_FIELD.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::ui::b320 {

// libstdc++ __cxx11::basic_string<char>: data pointer, length, SSO buffer /
// allocated capacity.
struct RawStr {
    char* p;
    std::uint64_t len;
    union {
        std::uint64_t cap;
        char buf[16];
    };
};
static_assert(offsetof(RawStr, p) == 0x00);
static_assert(offsetof(RawStr, len) == 0x08);
static_assert(offsetof(RawStr, cap) == 0x10);
static_assert(sizeof(RawStr) == 0x20);

// std::vector<T> storage triple.
struct RawVec {
    char* begin;
    char* end;
    char* cap;
};
static_assert(sizeof(RawVec) == 0x18);

// _Rb_tree node of a map<string, string> (node allocation size 0x60,
// operator delete(node, 0x60) in 0x1404d7790).
struct StrStrNode {
    std::int32_t color;
    std::uint8_t unknown_04[4];
    StrStrNode* parent;
    StrStrNode* left;
    StrStrNode* right;
    RawStr key;
    RawStr value;
};
static_assert(offsetof(StrStrNode, left) == 0x10);
static_assert(offsetof(StrStrNode, right) == 0x18);
static_assert(offsetof(StrStrNode, key) == 0x20);
static_assert(offsetof(StrStrNode, value) == 0x40);
static_assert(sizeof(StrStrNode) == 0x60);

// Element of the vector copied by 0x1404d7ca0 (stride 0x40):
// string, vector<uint8_t>, int at +0x38, byte at +0x3c.
struct StrBytesElem {
    RawStr name;
    RawVec bytes;
    std::int32_t value_38;
    std::uint8_t flag_3c;
    std::uint8_t unknown_3d[3];
};
static_assert(offsetof(StrBytesElem, bytes) == 0x20);
static_assert(offsetof(StrBytesElem, value_38) == 0x38);
static_assert(offsetof(StrBytesElem, flag_3c) == 0x3c);
static_assert(sizeof(StrBytesElem) == 0x40);

// Element of the vector grown by 0x1404d7e10 (stride 0x48, max_size
// 0x1c71c71c71c71c7): two strings and an int.
struct StrStrIntElem {
    RawStr s0;
    RawStr s1;
    std::int32_t value_40;
    std::uint8_t unknown_44[4];
};
static_assert(offsetof(StrStrIntElem, s1) == 0x20);
static_assert(offsetof(StrStrIntElem, value_40) == 0x40);
static_assert(sizeof(StrStrIntElem) == 0x48);

// Object swapped by 0x1404d89c0: two strings and four 32-bit fields
// (+0x4c is moved through an xmm register as a float).
struct StrStrQuad {
    RawStr s0;
    RawStr s1;
    std::int32_t i40;
    std::int32_t i44;
    std::int32_t i48;
    float f4c;
};
static_assert(offsetof(StrStrQuad, s1) == 0x20);
static_assert(offsetof(StrStrQuad, i40) == 0x40);
static_assert(offsetof(StrStrQuad, i44) == 0x44);
static_assert(offsetof(StrStrQuad, i48) == 0x48);
static_assert(offsetof(StrStrQuad, f4c) == 0x4c);
static_assert(sizeof(StrStrQuad) == 0x50);

}  // namespace gt::ui::b320
