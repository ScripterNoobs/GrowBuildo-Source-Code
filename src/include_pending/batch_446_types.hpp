// Batch 446 (gt-0447) pending types.  Layouts observed in
// 0x14075d420..0x14075faed; field names by offset where meaning is unproven.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_enet.hpp>

namespace gt::batch446 {

using gt::enet::RawStdFunction;
using gt::enet::RawString;

// Element of the 0xf8-stride vector at TileVectorOwner+0x68, also the object
// passed to 0x14075c3c0 / 0x14075d420 / 0x14075d620.
struct Tile248 {
    std::uint8_t unknown_00[0x14];
    std::uint16_t value_14;           // +0x14 (compared with 0x1382)
    std::uint8_t unknown_16[2];
    std::uint16_t index_18;           // +0x18 index into the owner vector (0 = use owner+0xe8)
    std::uint8_t flags_1a;            // +0x1a (bit 0x80 tested)
    std::uint8_t unknown_1b[1];
    std::uint8_t kind_1c;             // +0x1c (3 = self, otherwise referenced element must be non-zero here)
    std::uint8_t unknown_1d[0xf8 - 0x1d];
};
static_assert(offsetof(Tile248, value_14) == 0x14);
static_assert(offsetof(Tile248, index_18) == 0x18);
static_assert(offsetof(Tile248, flags_1a) == 0x1a);
static_assert(offsetof(Tile248, kind_1c) == 0x1c);
static_assert(sizeof(Tile248) == 0xf8);

// Third argument of 0x14075d420: owner of the Tile248 vector.
struct TileVectorOwner {
    std::uint8_t unknown_00[0x68];
    Tile248* tiles_begin_68;          // +0x68
    Tile248* tiles_end_70;            // +0x70
    std::uint8_t unknown_78[0xe8 - 0x78];
    std::int32_t index_e8;            // +0xe8
};
static_assert(offsetof(TileVectorOwner, tiles_begin_68) == 0x68);
static_assert(offsetof(TileVectorOwner, tiles_end_70) == 0x70);
static_assert(offsetof(TileVectorOwner, index_e8) == 0xe8);

// Second argument of 0x14075d620 (only +0x24 is read).
struct IdHolder24 {
    std::uint8_t unknown_00[0x24];
    std::int32_t id_24;               // +0x24
};
static_assert(offsetof(IdHolder24, id_24) == 0x24);

// Result object filled by 0x14075c3c0 (constructed there, destroyed by the
// callers 0x14075d420 / 0x14075d620).  Size 0xd0 (last store at +0xce).
struct TileInfoD0 {
    std::uint8_t unknown_00[8];
    std::uint8_t kind_08;             // +0x08
    std::uint8_t flags_09;            // +0x09 (bit 0x40 tested)
    std::uint8_t value_0a;            // +0x0a
    std::uint8_t unknown_0b[1];
    std::int32_t id_0c;               // +0x0c
    RawString str_10;                 // +0x10
    RawString str_30;                 // +0x30
    RawString str_50;                 // +0x50
    std::int32_t* ids_begin_70;       // +0x70 std::vector<int32_t>
    std::int32_t* ids_end_78;         // +0x78
    std::int32_t* ids_cap_80;         // +0x80
    std::uint8_t unknown_88[0xd0 - 0x88];
};
static_assert(offsetof(TileInfoD0, kind_08) == 0x08);
static_assert(offsetof(TileInfoD0, flags_09) == 0x09);
static_assert(offsetof(TileInfoD0, id_0c) == 0x0c);
static_assert(offsetof(TileInfoD0, str_10) == 0x10);
static_assert(offsetof(TileInfoD0, str_30) == 0x30);
static_assert(offsetof(TileInfoD0, str_50) == 0x50);
static_assert(offsetof(TileInfoD0, ids_begin_70) == 0x70);
static_assert(offsetof(TileInfoD0, ids_end_78) == 0x78);
static_assert(offsetof(TileInfoD0, ids_cap_80) == 0x80);
static_assert(sizeof(TileInfoD0) == 0xd0);

// Random source used by 0x14075f4c0 / 0x14075f560 / 0x14075f610:
// optional int(int,int) and float(float,float) overrides and an optional
// int() generator; without them the global 48-bit LCG (*(0x140d04bc0)) is used.
struct RandomSource {
    RawStdFunction int_range_00;      // +0x00 std::function<int(int,int)>
    RawStdFunction float_range_20;    // +0x20 std::function<float(float,float)>
    RawStdFunction next_40;           // +0x40 std::function<int()>
};
static_assert(offsetof(RandomSource, int_range_00) == 0x00);
static_assert(offsetof(RandomSource, float_range_20) == 0x20);
static_assert(offsetof(RandomSource, next_40) == 0x40);

// 0xbc-byte state reset by 0x14075f610 and stepped by 0x14075f7b0.
struct MotionStateBC {
    std::uint8_t unknown_00[0x2c];
    std::int32_t value_2c;            // +0x2c (reset to -1)
    std::uint8_t unknown_30[0x18];
    float value_48;                   // +0x48 (random [0,1) on reset)
    float timer_4c;                   // +0x4c (kept on reset; decremented by dt)
    std::uint8_t unknown_50[1];
    std::uint8_t flag_51;             // +0x51
    std::uint8_t unknown_52[0x5c - 0x52];
    float value_5c;                   // +0x5c (clamped to [-2, 1])
    std::uint8_t unknown_60[4];
    float value_64;                   // +0x64 (clamped to [-2, 1])
    std::uint8_t unknown_68[4];
    float angle_6c;                   // +0x6c
    std::uint8_t unknown_70[4];
    std::uint8_t kind_74;             // +0x74
    std::uint8_t unknown_75[0x8c - 0x75];
    float value_8c;                   // +0x8c (reset to 3.0, clamped to [0, 3.9])
    std::uint8_t phase_90;            // +0x90
    std::uint8_t unknown_91[3];
    float value_94;                   // +0x94
    std::uint8_t unknown_98[0xac - 0x98];
    float scale_ac[4];                // +0xac (reset to 1.0)
};
static_assert(offsetof(MotionStateBC, value_2c) == 0x2c);
static_assert(offsetof(MotionStateBC, value_48) == 0x48);
static_assert(offsetof(MotionStateBC, timer_4c) == 0x4c);
static_assert(offsetof(MotionStateBC, flag_51) == 0x51);
static_assert(offsetof(MotionStateBC, value_5c) == 0x5c);
static_assert(offsetof(MotionStateBC, value_64) == 0x64);
static_assert(offsetof(MotionStateBC, angle_6c) == 0x6c);
static_assert(offsetof(MotionStateBC, kind_74) == 0x74);
static_assert(offsetof(MotionStateBC, value_8c) == 0x8c);
static_assert(offsetof(MotionStateBC, phase_90) == 0x90);
static_assert(offsetof(MotionStateBC, value_94) == 0x94);
static_assert(offsetof(MotionStateBC, scale_ac) == 0xac);
static_assert(sizeof(MotionStateBC) == 0xbc);

// Source object of 0x14075f120 (fields copied into / back from the request).
struct RequestSourceF120 {
    std::uint8_t unknown_00[0x28];
    std::uint64_t value_28;           // +0x28
    std::uint8_t unknown_30[0xd0 - 0x30];
    float value_d0;                   // +0xd0
    float value_d4;                   // +0xd4
    std::uint8_t unknown_d8[0x2c8 - 0xd8];
    std::uint8_t flag_2c8;            // +0x2c8
    std::uint8_t flag_2c9;            // +0x2c9
    std::uint8_t flag_2ca;            // +0x2ca
    std::uint8_t unknown_2cb[1];
    std::uint32_t value_2cc;          // +0x2cc
    std::uint8_t unknown_2d0[8];
    std::uint8_t flag_2d8;            // +0x2d8
    std::uint8_t unknown_2d9[7];
    std::uint32_t value_2e0;          // +0x2e0
    std::uint8_t unknown_2e4[0x33c - 0x2e4];
    std::uint32_t value_33c;          // +0x33c (copied back together with +0x340 as one qword)
    std::uint32_t value_340;          // +0x340
};
static_assert(offsetof(RequestSourceF120, value_28) == 0x28);
static_assert(offsetof(RequestSourceF120, value_d0) == 0xd0);
static_assert(offsetof(RequestSourceF120, value_d4) == 0xd4);
static_assert(offsetof(RequestSourceF120, flag_2c8) == 0x2c8);
static_assert(offsetof(RequestSourceF120, flag_2c9) == 0x2c9);
static_assert(offsetof(RequestSourceF120, flag_2ca) == 0x2ca);
static_assert(offsetof(RequestSourceF120, value_2cc) == 0x2cc);
static_assert(offsetof(RequestSourceF120, flag_2d8) == 0x2d8);
static_assert(offsetof(RequestSourceF120, value_2e0) == 0x2e0);
static_assert(offsetof(RequestSourceF120, value_33c) == 0x33c);
static_assert(offsetof(RequestSourceF120, value_340) == 0x340);

// Request built on the stack of 0x14075f120 and passed to 0x1407e1890.
struct RequestF120 {
    std::uint64_t value_00;           // +0x00
    RawString str_08;                 // +0x08
    std::uint64_t value_28;           // +0x28
    RawString str_30;                 // +0x30
    std::uint32_t value_50;           // +0x50
    std::uint16_t value_54;           // +0x54
    std::uint8_t value_56;            // +0x56
    std::uint8_t pad_57;
    std::uint32_t value_58;           // +0x58
    std::uint8_t value_5c[8];         // +0x5c
    std::uint8_t value_64[16];        // +0x64
    std::uint16_t value_74;           // +0x74
    std::uint8_t pad_76[2];
    std::uint64_t value_78;           // +0x78
    std::uint64_t value_80;           // +0x80
    float value_88;                   // +0x88
    std::uint32_t value_8c;           // +0x8c
    float value_90;                   // +0x90
    std::uint32_t value_94;           // +0x94
    std::uint64_t value_98;           // +0x98
    std::uint8_t flag_a0;             // +0xa0
    std::uint8_t flag_a1;             // +0xa1
    std::uint8_t flag_a2;             // +0xa2
    std::uint8_t flag_a3;             // +0xa3
    std::uint32_t value_a4;           // +0xa4
    std::uint32_t value_a8;           // +0xa8 (unaligned qword with +0xac on copy-back)
    std::uint32_t value_ac;           // +0xac
    std::uint32_t value_b0;           // +0xb0
    std::uint8_t pad_b4[4];
    std::uint8_t value_b8[16];        // +0xb8
    std::uint8_t value_c8[16];        // +0xc8
    std::uint32_t value_d8;           // +0xd8
    std::uint16_t value_dc;           // +0xdc
    std::uint8_t pad_de[2];
    std::uint64_t value_e0;           // +0xe0
};
static_assert(offsetof(RequestF120, str_08) == 0x08);
static_assert(offsetof(RequestF120, value_28) == 0x28);
static_assert(offsetof(RequestF120, str_30) == 0x30);
static_assert(offsetof(RequestF120, value_50) == 0x50);
static_assert(offsetof(RequestF120, value_54) == 0x54);
static_assert(offsetof(RequestF120, value_56) == 0x56);
static_assert(offsetof(RequestF120, value_58) == 0x58);
static_assert(offsetof(RequestF120, value_5c) == 0x5c);
static_assert(offsetof(RequestF120, value_64) == 0x64);
static_assert(offsetof(RequestF120, value_74) == 0x74);
static_assert(offsetof(RequestF120, value_78) == 0x78);
static_assert(offsetof(RequestF120, value_80) == 0x80);
static_assert(offsetof(RequestF120, value_88) == 0x88);
static_assert(offsetof(RequestF120, value_8c) == 0x8c);
static_assert(offsetof(RequestF120, value_90) == 0x90);
static_assert(offsetof(RequestF120, value_94) == 0x94);
static_assert(offsetof(RequestF120, value_98) == 0x98);
static_assert(offsetof(RequestF120, flag_a0) == 0xa0);
static_assert(offsetof(RequestF120, value_a4) == 0xa4);
static_assert(offsetof(RequestF120, value_a8) == 0xa8);
static_assert(offsetof(RequestF120, value_b0) == 0xb0);
static_assert(offsetof(RequestF120, value_b8) == 0xb8);
static_assert(offsetof(RequestF120, value_c8) == 0xc8);
static_assert(offsetof(RequestF120, value_d8) == 0xd8);
static_assert(offsetof(RequestF120, value_dc) == 0xdc);
static_assert(offsetof(RequestF120, value_e0) == 0xe0);
static_assert(sizeof(RequestF120) == 0xe8);

// Result returned (hidden pointer) by 0x14075f120; 0x58 bytes initialised
// there, then filled by 0x1407e1890.  +0x38 points back at the object.
struct ResultF120 {
    std::uint8_t value_00[0x30];      // +0x00 zeroed
    std::uint64_t value_30;           // +0x30
    ResultF120* self_38;              // +0x38
    std::uint8_t* vec_begin_40;       // +0x40 std::vector storage (freed on unwind)
    std::uint8_t* vec_end_48;         // +0x48
    std::uint8_t* vec_cap_50;         // +0x50
};
static_assert(offsetof(ResultF120, value_30) == 0x30);
static_assert(offsetof(ResultF120, self_38) == 0x38);
static_assert(offsetof(ResultF120, vec_begin_40) == 0x40);
static_assert(offsetof(ResultF120, vec_cap_50) == 0x50);

// Two packed floats passed by value in one integer register (0x14075f480).
struct Vec2fF480 {
    float x;
    float y;
};
static_assert(sizeof(Vec2fF480) == 8);

}  // namespace gt::batch446
