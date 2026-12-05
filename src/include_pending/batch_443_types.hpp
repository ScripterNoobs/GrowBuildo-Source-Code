// Pending types for batch gt-0444 (index 443). Layouts observed in
// src_pending/gt/world/gt-0444.cpp; move to include/gt/types_world.hpp when
// merged.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::world::b443 {

// std::string (GCC __cxx11 ABI) as laid out in the original frames/objects.
struct LStr {
    char* p;
    std::uint64_t n;
    union {
        std::uint64_t cap;
        char buf[16];
    };
};
static_assert(offsetof(LStr, p) == 0x0);
static_assert(offsetof(LStr, n) == 0x8);
static_assert(offsetof(LStr, buf) == 0x10);
static_assert(sizeof(LStr) == 0x20);

// std::vector<std::uint8_t>
struct ByteVec {
    std::uint8_t* begin;
    std::uint8_t* end;
    std::uint8_t* cap;
};
static_assert(offsetof(ByteVec, end) == 0x8);
static_assert(offsetof(ByteVec, cap) == 0x10);

// Byte reader used by the world parser (0x14074b200 skip, 0x14074b280 string).
struct Reader {
    ByteVec* vec;
    std::uint64_t pos;
};
static_assert(offsetof(Reader, vec) == 0x0);
static_assert(offsetof(Reader, pos) == 0x8);

// std::function<...> (GCC): _Any_data +0x00, _M_manager +0x10, _M_invoker +0x18
struct StdFunction {
    std::uint8_t storage[16];
    void* manager;
    void* invoker;
};
static_assert(offsetof(StdFunction, manager) == 0x10);
static_assert(offsetof(StdFunction, invoker) == 0x18);

// 0xd0-byte object (vtable from cell 0x140d082a0, destroyed by 0x1401d0260,
// filled by 0x140796f10 / 0x1407953a0 / 0x1407cd330).
struct ExtraD0 {
    void* vtable;                 // +0x00  [0x140d082a0] + 0x10
    std::uint16_t w08;            // +0x08  low byte = kind
    std::uint8_t b0a;             // +0x0a
    std::uint8_t unknown_0b[1];
    std::int32_t i0c;             // +0x0c  -1
    LStr s10;                     // +0x10
    LStr s30;                     // +0x30
    LStr s50;                     // +0x50
    std::uint8_t* v70_begin;      // +0x70  vector
    std::uint8_t* v70_end;        // +0x78
    std::uint8_t* v70_cap;        // +0x80
    std::uint32_t u88;            // +0x88
    std::uint32_t u8c;            // +0x8c
    std::uint32_t u90;            // +0x90
    std::uint16_t w94;            // +0x94  high byte (+0x95) tested
    std::uint8_t unknown_96[2];
    std::uint8_t x98[16];         // +0x98
    std::uint32_t ua8;            // +0xa8
    std::uint8_t bac;             // +0xac
    std::uint8_t unknown_ad[3];
    void* vtable_b0;              // +0xb0  [0x140d07ff0] + 0x10
    std::int32_t ib8;             // +0xb8  -1
    std::uint8_t xbc[16];         // +0xbc
    std::uint16_t wcc;            // +0xcc
    std::uint16_t wce;            // +0xce
};
static_assert(offsetof(ExtraD0, w08) == 0x08);
static_assert(offsetof(ExtraD0, b0a) == 0x0a);
static_assert(offsetof(ExtraD0, i0c) == 0x0c);
static_assert(offsetof(ExtraD0, s10) == 0x10);
static_assert(offsetof(ExtraD0, s30) == 0x30);
static_assert(offsetof(ExtraD0, s50) == 0x50);
static_assert(offsetof(ExtraD0, v70_begin) == 0x70);
static_assert(offsetof(ExtraD0, v70_end) == 0x78);
static_assert(offsetof(ExtraD0, v70_cap) == 0x80);
static_assert(offsetof(ExtraD0, u88) == 0x88);
static_assert(offsetof(ExtraD0, u8c) == 0x8c);
static_assert(offsetof(ExtraD0, u90) == 0x90);
static_assert(offsetof(ExtraD0, w94) == 0x94);
static_assert(offsetof(ExtraD0, x98) == 0x98);
static_assert(offsetof(ExtraD0, ua8) == 0xa8);
static_assert(offsetof(ExtraD0, bac) == 0xac);
static_assert(offsetof(ExtraD0, vtable_b0) == 0xb0);
static_assert(offsetof(ExtraD0, ib8) == 0xb8);
static_assert(offsetof(ExtraD0, xbc) == 0xbc);
static_assert(offsetof(ExtraD0, wcc) == 0xcc);
static_assert(offsetof(ExtraD0, wce) == 0xce);
static_assert(sizeof(ExtraD0) == 0xd0);

// std::_Sp_counted_ptr_inplace<ExtraD0> (operator new(0xe0), vtable 0x140ca3e38)
struct SpInplaceD0 {
    void* vtable;
    std::uint64_t counts;  // use/weak = 1/1
    ExtraD0 obj;
};
static_assert(offsetof(SpInplaceD0, counts) == 0x8);
static_assert(offsetof(SpInplaceD0, obj) == 0x10);
static_assert(sizeof(SpInplaceD0) == 0xe0);

}  // namespace gt::world::b443
