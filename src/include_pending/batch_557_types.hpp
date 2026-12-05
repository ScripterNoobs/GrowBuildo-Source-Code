// batch_557_types.hpp - pending layouts for batch gt-0558 (index 557).
// Importer: merge into include/gt/types_audio.hpp.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::audio {

// Element of the global std::vector at 0x140dedbc0 (begin/end/cap), filled by
// sub_140b83700. Stride 0x128 proven by the element loops in 0x140b84d00 and
// 0x140b834f0 (seven std::string members at +0x08,+0x28,+0x48,+0x68,+0x88,
// +0xe0,+0x100 destroyed by 0x140b834f0).
struct VecEntry_140dedbc0 {
    std::int32_t id_00;            // a1 of sub_140b83700
    std::int32_t value_04;         // summed when flag_120 is set
    std::uint8_t unknown_08[0x118];
    bool flag_120;
    std::uint8_t unknown_121[7];
};
static_assert(offsetof(VecEntry_140dedbc0, id_00) == 0x00);
static_assert(offsetof(VecEntry_140dedbc0, value_04) == 0x04);
static_assert(offsetof(VecEntry_140dedbc0, flag_120) == 0x120);
static_assert(sizeof(VecEntry_140dedbc0) == 0x128);

struct Vec_140dedbc0 {
    VecEntry_140dedbc0* begin;
    VecEntry_140dedbc0* end;
    VecEntry_140dedbc0* cap;
};
static_assert(offsetof(Vec_140dedbc0, end) == 0x08);
static_assert(offsetof(Vec_140dedbc0, cap) == 0x10);

}  // namespace gt::audio
