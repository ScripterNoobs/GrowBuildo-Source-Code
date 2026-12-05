// Types for batch gt-0418 (index 417). Pending; owner: this batch.
//
// Particle model (test/verification harness, "particle model is not
// reentrant").  The model is reached through a holder (`model** holder`) and
// accessed by observed offsets (GB_FIELD):
//   model +0x008  std::map<u64, ParticleEmitter> header (+0x10 root,
//                 +0x18 leftmost, +0x20 rightmost, +0x28 node count)
//   model +0x030  pointer to a holder of the settings object (*p): settings
//                 +0x00 u64 (non-zero = present), +0x18 u8 enabled,
//                 +0x18..+0x70 parameter block copied by Advance,
//                 +0x80 u64 (non-zero = active)
//   model +0x040  i64 world id, +0x048 u64 clock (ms)
//   model +0x060..+0x090  counters copied into ParticleStats (+0x88 = number
//                 of clamped (>100 ms) clock steps)
//   model +0x090  u8 busy (reentrancy guard)
// Map node (0x200 bytes): +0x10 left, +0x18 right, +0x20 u64 key,
//   +0x28 emitter value (passed to 0x1406a75f0 / 0x1406a84d0):
//   +0x30 u64 tag, +0x40 std::string name (SSO buffer +0x50),
//   +0xf0 u32 counter, +0xf9 u8 visible, +0x114 u32 needs-settings flag,
//   +0x190 std::vector<Particle 0xa0>, +0x1a8 std::vector<?>,
//   +0x1d8 std::map header (root +0x1e0) of 0x40-byte nodes.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::testharness::b417 {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

// libstdc++ __cxx11::basic_string<char> representation (only ptr/len read).
struct RawStr {
    char* ptr;
    u64 len;
    union {
        u64 cap;
        char buf[16];
    };
};
static_assert(offsetof(RawStr, len) == 0x08);
static_assert(sizeof(RawStr) == 0x20);

// std::vector<T> representation.
struct RawVec {
    u8* begin;
    u8* end;
    u8* cap;
};
static_assert(offsetof(RawVec, cap) == 0x10);

// Element of the std::vector produced by 0x1406aa960 (stride 0x58 proven by
// the 0x2e8ba2e8ba2e8ba3 / 0x58 arithmetic).  Bytes 0x52..0x57 are padding
// that the original never writes for a new element.
struct ParticleDrawRec {
    u64 owner;        // +0x00 first qword of the emitter value
    double v08;       // +0x08 particle +0x68
    double v10;       // +0x10 particle +0x70
    double v18;       // +0x18 particle +0x78
    double v20;       // +0x20 particle +0x80
    double lerp28;    // +0x28 lerp(particle +0x30, +0x38, t)
    double v30;       // +0x30 particle +0x40
    double v38;       // +0x38 particle +0x48
    double v40;       // +0x40 particle +0x50
    u32 color;        // +0x48 interpolated RGBA
    u32 v4c;          // +0x4c particle +0x60
    u8 v50;           // +0x50 particle +0x64
    u8 v51;           // +0x51 particle +0x90
    u8 pad_52[6];
};
static_assert(offsetof(ParticleDrawRec, lerp28) == 0x28);
static_assert(offsetof(ParticleDrawRec, color) == 0x48);
static_assert(offsetof(ParticleDrawRec, v4c) == 0x4c);
static_assert(offsetof(ParticleDrawRec, v50) == 0x50);
static_assert(offsetof(ParticleDrawRec, v51) == 0x51);
static_assert(sizeof(ParticleDrawRec) == 0x58);

// Result of 0x1406aa860 (hidden result pointer, 0x40 bytes written).
struct ParticleStats {
    u64 emitters;       // +0x00 model +0x28
    u64 particles;      // +0x08 sum of particle vector sizes
    u64 counter_sum;    // +0x10 sum of emitter +0xf0 (u32)
    u64 model_68;       // +0x18 model +0x68
    u8 model_70[16];    // +0x20 model +0x70..+0x80
    u8 model_80[16];    // +0x30 model +0x80..+0x90
};
static_assert(offsetof(ParticleStats, particles) == 0x08);
static_assert(offsetof(ParticleStats, counter_sum) == 0x10);
static_assert(offsetof(ParticleStats, model_68) == 0x18);
static_assert(offsetof(ParticleStats, model_70) == 0x20);
static_assert(offsetof(ParticleStats, model_80) == 0x30);

// Settings block copied by 0x1406ab3a0 (settings +0x18..+0x70); default has
// +0x38 = 1.0 and everything else zero.
struct ParticleParams {
    u8 raw[0x58];
};
static_assert(sizeof(ParticleParams) == 0x58);

}  // namespace gt::testharness::b417
