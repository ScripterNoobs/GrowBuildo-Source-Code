// batch_517_types.hpp - layouts used by batch gt-0518 (index 517), pending merge.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::world {

// Haze layer parameters filled by sub_1408c4590 / sub_1408c49c0 and consumed
// by sub_1408c4dd0. Field names by offset (no stronger evidence).
struct HazeLayer {
    float color[4];            // +0x00 r,g,b (from owner words) / +0x0c alpha-ish word
    float value_10;            // +0x10
    float value_14;            // +0x14
    float value_18;            // +0x18
    float value_1c;            // +0x1c
    float value_20;            // +0x20
    float value_24;            // +0x24
    std::uint8_t flag_28;      // +0x28
    std::uint8_t flag_29;      // +0x29
    std::uint8_t unknown_2a[2];
    std::int32_t id_2c;        // +0x2c
};
static_assert(offsetof(HazeLayer, color) == 0x00);
static_assert(offsetof(HazeLayer, value_10) == 0x10);
static_assert(offsetof(HazeLayer, value_14) == 0x14);
static_assert(offsetof(HazeLayer, value_18) == 0x18);
static_assert(offsetof(HazeLayer, value_1c) == 0x1c);
static_assert(offsetof(HazeLayer, value_20) == 0x20);
static_assert(offsetof(HazeLayer, value_24) == 0x24);
static_assert(offsetof(HazeLayer, flag_28) == 0x28);
static_assert(offsetof(HazeLayer, flag_29) == 0x29);
static_assert(offsetof(HazeLayer, id_2c) == 0x2c);

// Record passed by pointer to the emit callback (std::function at gen+0x160).
struct HazeEmitRecord {
    std::uint64_t key_00;      // (u32)(layer->id_2c + 0x7c)
    std::uint64_t zero_08;
    float pos_10;
    float pos_14;
    float scale_18;
    float scale_1c;
    std::uint32_t zero_20;
    std::uint32_t color_24;    // packed (c2<<24)+(c1<<16)+(c0<<8)+c3
    std::uint64_t zero_28;
    std::uint32_t zero_30;
    std::uint32_t flag_34;     // layer->flag_28
    std::uint32_t zero_38;
};
static_assert(offsetof(HazeEmitRecord, zero_08) == 0x08);
static_assert(offsetof(HazeEmitRecord, pos_10) == 0x10);
static_assert(offsetof(HazeEmitRecord, scale_1c) == 0x1c);
static_assert(offsetof(HazeEmitRecord, color_24) == 0x24);
static_assert(offsetof(HazeEmitRecord, zero_28) == 0x28);
static_assert(offsetof(HazeEmitRecord, flag_34) == 0x34);
static_assert(offsetof(HazeEmitRecord, zero_38) == 0x38);

}  // namespace gt::world
