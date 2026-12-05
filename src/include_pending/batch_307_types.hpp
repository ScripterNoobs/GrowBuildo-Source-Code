// batch_307_types.hpp - layouts used by src_pending/gt/store/gt-0308.cpp
// (batch index 307, gt-0308, 0x140486eb0 .. 0x14048dc40).
//
// Local helper layouts only (custom-store self-test harness); game objects
// are reached through GB_FIELD by observed offset.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::store::b307 {

// libstdc++ __cxx11::basic_string<char>: data pointer, length, SSO buffer / capacity.
struct RawStr {
    char* p;
    std::uint64_t len;
    union {
        std::uint64_t cap;
        char buf[16];
    };
};
static_assert(sizeof(RawStr) == 0x20);
static_assert(offsetof(RawStr, len) == 0x8);
static_assert(offsetof(RawStr, cap) == 0x10);

// Proton Variant (0x48 bytes): type, m_pVoid, 16-byte value, string,
// onChanged signal pointer.
struct Variant48 {
    std::int32_t type;
    std::uint8_t unknown_4[4];
    std::uint64_t ptr8;
    std::uint8_t data10[16];
    RawStr str;
    void* sig;
};
static_assert(sizeof(Variant48) == 0x48);
static_assert(offsetof(Variant48, ptr8) == 0x8);
static_assert(offsetof(Variant48, data10) == 0x10);
static_assert(offsetof(Variant48, str) == 0x20);
static_assert(offsetof(Variant48, sig) == 0x40);

// 0xe0-byte vector element (0x140486eb0: vector<ElemE0>::_M_realloc_append(&&)).
struct ElemE0 {
    std::int32_t i0;
    std::uint8_t unknown_4[4];
    std::uint8_t b8[0x60];      // +0x08 .. +0x68, copied as six 16-byte blocks
    std::uint8_t b68;
    std::uint8_t unknown_69[7];
    std::uint8_t b70[16];
    std::uint64_t q80;
    std::int32_t i88;
    std::int32_t i8c;
    std::uint64_t q90;
    std::int32_t i98;
    std::uint8_t unknown_9c[4];
    RawStr sa0;
    RawStr sc0;
};
static_assert(sizeof(ElemE0) == 0xe0);  // vector stride (imul 0xe0)
static_assert(offsetof(ElemE0, b8) == 0x8);
static_assert(offsetof(ElemE0, b68) == 0x68);
static_assert(offsetof(ElemE0, b70) == 0x70);
static_assert(offsetof(ElemE0, q80) == 0x80);
static_assert(offsetof(ElemE0, i88) == 0x88);
static_assert(offsetof(ElemE0, i8c) == 0x8c);
static_assert(offsetof(ElemE0, q90) == 0x90);
static_assert(offsetof(ElemE0, i98) == 0x98);
static_assert(offsetof(ElemE0, sa0) == 0xa0);
static_assert(offsetof(ElemE0, sc0) == 0xc0);

struct VecE0 {
    ElemE0* begin;
    ElemE0* end;
    ElemE0* cap;
};

// 0x80-byte record copied by 0x140487840 (std::__uninitialized_copy).
struct Rec80 {
    std::uint64_t q0;
    RawStr s8;
    RawStr s28;
    RawStr s48;
    std::int32_t i68;
    std::uint8_t unknown_6c[4];
    std::uint64_t q70;
    std::int32_t i78;
    std::uint8_t unknown_7c[4];
};
static_assert(sizeof(Rec80) == 0x80);  // element stride
static_assert(offsetof(Rec80, s8) == 0x8);
static_assert(offsetof(Rec80, s28) == 0x28);
static_assert(offsetof(Rec80, s48) == 0x48);
static_assert(offsetof(Rec80, i68) == 0x68);
static_assert(offsetof(Rec80, q70) == 0x70);
static_assert(offsetof(Rec80, i78) == 0x78);

// 0x98-byte element of the vector at Obj158 +0x128 (four strings).
struct Elem98 {
    RawStr s0;
    RawStr s20;
    std::uint8_t unknown_40[0x18];
    RawStr s58;
    RawStr s78;
};
static_assert(sizeof(Elem98) == 0x98);  // element stride (add 0x98)
static_assert(offsetof(Elem98, s20) == 0x20);
static_assert(offsetof(Elem98, s58) == 0x58);
static_assert(offsetof(Elem98, s78) == 0x78);

struct RawVec {
    std::uint8_t* begin;
    std::uint8_t* end;
    std::uint8_t* cap;
};
static_assert(sizeof(RawVec) == 0x18);

// Object move-assigned by 0x14048a710.
struct Obj158 {
    std::uint8_t head[0x98];   // +0x00 .. +0x98 trivially copied
    RawVec v98;
    std::uint8_t bb0;
    std::uint8_t unknown_b1[7];
    RawStr sb8;
    std::uint64_t qd8;
    std::uint64_t qe0;
    std::uint64_t qe8;
    std::uint64_t qf0;
    RawVec vf8;
    RawVec v110;
    Elem98* v128_begin;
    Elem98* v128_end;
    Elem98* v128_cap;
    std::int32_t i140;
    std::int32_t i144;
    void* sp148;
    void* ctrl150;
};
static_assert(offsetof(Obj158, v98) == 0x98);
static_assert(offsetof(Obj158, bb0) == 0xb0);
static_assert(offsetof(Obj158, sb8) == 0xb8);
static_assert(offsetof(Obj158, qd8) == 0xd8);
static_assert(offsetof(Obj158, qf0) == 0xf0);
static_assert(offsetof(Obj158, vf8) == 0xf8);
static_assert(offsetof(Obj158, v110) == 0x110);
static_assert(offsetof(Obj158, v128_begin) == 0x128);
static_assert(offsetof(Obj158, i140) == 0x140);
static_assert(offsetof(Obj158, i144) == 0x144);
static_assert(offsetof(Obj158, sp148) == 0x148);
static_assert(offsetof(Obj158, ctrl150) == 0x150);

}  // namespace gt::store::b307
