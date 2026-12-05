// Pending shared layouts for batch index 495 (gt-0496), world / tiles and
// the test/verification harness.  To be merged into include/gt/types_world.hpp
// by the importer.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::batch495 {

// std::vector<std::uint8_t> storage (GCC layout).
struct ByteVec {
    std::uint8_t* begin;  // +0x00
    std::uint8_t* end;    // +0x08
    std::uint8_t* cap;    // +0x10
};
static_assert(offsetof(ByteVec, begin) == 0x00);
static_assert(offsetof(ByteVec, end) == 0x08);
static_assert(offsetof(ByteVec, cap) == 0x10);

// Tile (de)serializer context used by the 0x140843190..0x140843ec0 family
// ("Tile serialization output overrun" / "Truncated tile serialization").
//   writing != 0: append little-endian bytes at *offset, growing the buffer
//   (vector::_M_default_append, 0x14016d2e0) only when growable != 0.
//   writing == 0: read little-endian bytes at *offset.
struct TileSerializer {
    ByteVec* buf;            // +0x00
    std::uint32_t* offset;   // +0x08
    bool writing;            // +0x10
    bool growable;           // +0x11
};
static_assert(offsetof(TileSerializer, buf) == 0x00);
static_assert(offsetof(TileSerializer, offset) == 0x08);
static_assert(offsetof(TileSerializer, writing) == 0x10);
static_assert(offsetof(TileSerializer, growable) == 0x11);

// std::function<...> storage (GCC layout): functor (16 bytes), manager,
// invoker.  The invoker takes the functor storage address first.
struct StdFunction {
    std::uint8_t functor[16];  // +0x00
    void* manager;             // +0x10
    void* invoker;             // +0x18
};
static_assert(offsetof(StdFunction, manager) == 0x10);
static_assert(offsetof(StdFunction, invoker) == 0x18);
static_assert(sizeof(StdFunction) == 0x20);

}  // namespace gt::batch495
