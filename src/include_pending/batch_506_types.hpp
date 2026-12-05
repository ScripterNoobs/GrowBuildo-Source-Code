// Batch gt-0507 (index 506): shared helper layouts used by
// src_pending/gt/avatar/gt-0507.cpp.  Only views of storage that the original
// code builds on its own stack; no original object is redefined here.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::avatar::b506 {

// libstdc++ (__cxx11) std::string as laid out in the original (32 bytes).
struct OrigString {
    char* ptr;
    std::uint64_t len;
    union {
        char buf[16];
        std::uint64_t cap;
    };
};
static_assert(offsetof(OrigString, ptr) == 0x0);
static_assert(offsetof(OrigString, len) == 0x8);
static_assert(offsetof(OrigString, buf) == 0x10);
static_assert(sizeof(OrigString) == 0x20);

// Argument block that 0x140887e10 hands to "PetRenderData::SetActionExtended"
// (built at rsp+0x20 in the original).  The two 8-byte values at +0xc/+0x14
// are unaligned, so the first 0x20 bytes are kept as raw storage.
struct PetActionArgs {
    std::uint8_t head[0x20];   // +0 a2, +4 a3, +8 float a4, +0xc a5 (8), +0x14 a6 (8), +0x1c a7
    OrigString name;           // +0x20 copy of the string at (*cap0)+0xe0
    std::int32_t value_40;     // +0x40 *(int*)cap1
    std::uint8_t unknown_44[4];
    OrigString text;           // +0x48 copy of *(std::string*)cap2
    std::uint64_t value_68;    // +0x68 *(uint32*)(*cap3 + 0xd4), zero-extended
};
static_assert(offsetof(PetActionArgs, name) == 0x20);
static_assert(offsetof(PetActionArgs, value_40) == 0x40);
static_assert(offsetof(PetActionArgs, text) == 0x48);
static_assert(offsetof(PetActionArgs, value_68) == 0x68);

// Argument block that 0x1408888c0 hands to "RTFont draw" (rsp+0x20).
struct FontDrawArgs {
    std::int32_t font_id;      // +0x00 292 * *(int*)*ctx + a2 + 504
    float x;                   // +0x04
    float y;                   // +0x08
    float scale;               // +0x0c
    std::int32_t value_10;     // +0x10
    std::int32_t value_14;     // +0x14
    std::uint8_t flag_18;      // +0x18
    std::uint8_t flag_19;      // +0x19 always 0
    std::uint8_t unknown_1a[6];
    OrigString text;           // +0x20
};
static_assert(offsetof(FontDrawArgs, scale) == 0x0c);
static_assert(offsetof(FontDrawArgs, value_10) == 0x10);
static_assert(offsetof(FontDrawArgs, value_14) == 0x14);
static_assert(offsetof(FontDrawArgs, flag_18) == 0x18);
static_assert(offsetof(FontDrawArgs, flag_19) == 0x19);
static_assert(offsetof(FontDrawArgs, text) == 0x20);

// Result block for GetProperPetPos (0x140886820, rsp+0x50).
struct PetPosOut {
    std::uint64_t* result;     // +0x00 -> caller's 8-byte result slot
    std::uint64_t zero_08;     // +0x08
    std::int32_t zero_10;      // +0x10
    std::uint8_t unknown_14[4];
};
static_assert(offsetof(PetPosOut, zero_10) == 0x10);

// Object built by 0x14075c3c0 on the stack of 0x140886910 (rsp+0x30).
struct WorldLockExtra {
    std::uint8_t unknown_00[0xc];
    std::int32_t owner_0c;     // +0x0c
    OrigString str_10;         // +0x10
    OrigString str_30;         // +0x30
    OrigString str_50;         // +0x50
    std::int32_t* ids_begin;   // +0x70 std::vector<int32_t>
    std::int32_t* ids_end;     // +0x78
    std::int32_t* ids_cap;     // +0x80
};
static_assert(offsetof(WorldLockExtra, owner_0c) == 0x0c);
static_assert(offsetof(WorldLockExtra, str_10) == 0x10);
static_assert(offsetof(WorldLockExtra, str_30) == 0x30);
static_assert(offsetof(WorldLockExtra, str_50) == 0x50);
static_assert(offsetof(WorldLockExtra, ids_begin) == 0x70);
static_assert(offsetof(WorldLockExtra, ids_cap) == 0x80);

}  // namespace gt::avatar::b506
