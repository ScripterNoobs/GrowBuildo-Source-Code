// batch_445_types.hpp - local layouts for src_pending/gt/world/gt-0446.cpp
// (batch index 445, gt-0446, 0x140753cd0 .. 0x140757530).
//
// Only helper layouts; game objects are reached by observed offsets.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::world::b445 {

// libstdc++ std::function<...> object: _Any_data (16 bytes), _M_manager,
// _M_invoker.
struct RawFunction {
    std::uint8_t any_data[16];
    void* manager;   // +0x10
    void* invoker;   // +0x18
};
static_assert(sizeof(RawFunction) == 0x20);
static_assert(offsetof(RawFunction, manager) == 0x10);
static_assert(offsetof(RawFunction, invoker) == 0x18);

// 48-byte element of the std::vector filled by 0x140755400 /
// _M_realloc_append 0x140755290.
struct Rec48 {
    std::int32_t a5;          // +0x00
    std::int32_t a6;          // +0x04
    std::int32_t a7;          // +0x08
    float x;                  // +0x0c (*a1)
    float y;                  // +0x10 (*a2)
    float a8;                 // +0x14
    std::int32_t a9;          // +0x18
    std::uint8_t flag_1c;     // +0x1c = 0
    std::uint8_t pad_1d[3];
    std::int32_t one_20;      // +0x20 = 1
    std::uint8_t nonneg_24;   // +0x24 = (a5 >= 0)
    std::uint8_t pad_25[3];
    float z;                  // +0x28 (*a3)
    std::uint8_t flag_2c;     // +0x2c = 0
    std::uint8_t pad_2d[3];
};
static_assert(sizeof(Rec48) == 0x30);
static_assert(offsetof(Rec48, x) == 0x0c);
static_assert(offsetof(Rec48, a9) == 0x18);
static_assert(offsetof(Rec48, one_20) == 0x20);
static_assert(offsetof(Rec48, z) == 0x28);

// std::vector<Rec48>: begin, end, end_of_storage.
struct Rec48Vec {
    Rec48* begin;
    Rec48* end;
    Rec48* cap;
};
static_assert(sizeof(Rec48Vec) == 0x18);

}  // namespace gt::world::b445
