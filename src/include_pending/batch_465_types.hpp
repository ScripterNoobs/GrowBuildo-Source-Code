// batch_465_types.hpp - layouts observed by batch gt-0466 (index 465).
// Pending header; the importer merges it into include/gt/.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::world::b465 {

// Particle record updated by 0x1407b4640 (tick) and described by 0x1407b5310
// (plain draw descriptor).  Field names by offset; meaning only where the
// code proves it (type id at +0x00, position at +0x04/+0x08, velocity at
// +0x0c/+0x10 added scaled by dt, life at +0x20 decremented by dt).
struct ParticleRecord {
    std::int32_t type;            // +0x00  particle type id (27, 37, 41, ...); 0 = dead
    float pos_x;                  // +0x04
    float pos_y;                  // +0x08
    float vel_x;                  // +0x0c
    float vel_y;                  // +0x10
    float value_14;               // +0x14  (angle in degrees for some types)
    float value_18;               // +0x18
    float value_1c;               // +0x1c
    float life;                   // +0x20
    std::uint8_t unknown_24[8];   // +0x24
    std::int32_t value_2c;        // +0x2c
};
static_assert(offsetof(ParticleRecord, type) == 0x00);
static_assert(offsetof(ParticleRecord, pos_x) == 0x04);
static_assert(offsetof(ParticleRecord, pos_y) == 0x08);
static_assert(offsetof(ParticleRecord, vel_x) == 0x0c);
static_assert(offsetof(ParticleRecord, vel_y) == 0x10);
static_assert(offsetof(ParticleRecord, value_14) == 0x14);
static_assert(offsetof(ParticleRecord, value_18) == 0x18);
static_assert(offsetof(ParticleRecord, value_1c) == 0x1c);
static_assert(offsetof(ParticleRecord, life) == 0x20);
static_assert(offsetof(ParticleRecord, value_2c) == 0x2c);

// Output of 0x1407b5310 (plain image draw descriptor).
struct ParticleDrawDesc {
    std::int32_t frame;           // +0x00
    float value_04;               // +0x04
    float value_08;               // +0x08
    float value_0c;               // +0x0c
    float value_10;               // +0x10
    std::int32_t color_14;        // +0x14
    std::int32_t value_18;        // +0x18
    std::uint16_t value_1c;       // +0x1c
    std::uint8_t value_1e;        // +0x1e
    std::uint8_t pad_1f;          // +0x1f
    std::int32_t value_20;        // +0x20
    std::uint8_t value_24;        // +0x24
};
static_assert(offsetof(ParticleDrawDesc, value_04) == 0x04);
static_assert(offsetof(ParticleDrawDesc, value_0c) == 0x0c);
static_assert(offsetof(ParticleDrawDesc, value_10) == 0x10);
static_assert(offsetof(ParticleDrawDesc, color_14) == 0x14);
static_assert(offsetof(ParticleDrawDesc, value_18) == 0x18);
static_assert(offsetof(ParticleDrawDesc, value_1c) == 0x1c);
static_assert(offsetof(ParticleDrawDesc, value_1e) == 0x1e);
static_assert(offsetof(ParticleDrawDesc, value_20) == 0x20);
static_assert(offsetof(ParticleDrawDesc, value_24) == 0x24);

}  // namespace gt::world::b465
