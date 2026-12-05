// Batch 460 (gt-0461) pending types.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::world::b460 {

// Raw layout of a libstdc++ std::function<...>: 0x20 bytes.
struct StdFunctionRaw {
    void* any_data[2];                                   // +0x00 _M_functor
    void (*manager)(void* dst, void* src, int op);       // +0x10 _M_manager
    void* invoker;                                       // +0x18 _M_invoker
};
static_assert(offsetof(StdFunctionRaw, manager) == 0x10);
static_assert(offsetof(StdFunctionRaw, invoker) == 0x18);
static_assert(sizeof(StdFunctionRaw) == 0x20);

// Raw layout of a libstdc++ std::vector<T>: begin/end/end-of-storage.
struct StdVectorRaw {
    std::uint8_t* begin;   // +0x00
    std::uint8_t* end;     // +0x08
    std::uint8_t* cap;     // +0x10
};
static_assert(sizeof(StdVectorRaw) == 0x18);

// Raw layout of a libstdc++ (__cxx11 ABI) std::string: 0x20 bytes.
struct StdStringRaw {
    char* p;                 // +0x00
    std::uint64_t length;    // +0x08
    char local_buf[16];      // +0x10
};
static_assert(sizeof(StdStringRaw) == 0x20);

// WorldTileMap tile grid as read by 0x14079fea0.
// layout: +0x00 u32 width, +0x04 u32 height, +0x08 owned storage
// (std::vector of 0xf8-byte tiles, reached through a pointer).
struct TileGridRaw {
    std::uint32_t width;          // +0x00
    std::uint32_t height;         // +0x04
    StdVectorRaw* storage;        // +0x08
    void* owner_10;               // +0x10 (checked by 0x1407a01b0)
};
static_assert(offsetof(TileGridRaw, width) == 0x00);
static_assert(offsetof(TileGridRaw, height) == 0x04);
static_assert(offsetof(TileGridRaw, storage) == 0x08);
static_assert(offsetof(TileGridRaw, owner_10) == 0x10);

// Tile (stride 0xf8 in the owned storage).
struct TileRaw {
    std::uint8_t x;                  // +0x00
    std::uint8_t y;                  // +0x01
    std::uint8_t unknown_2[0xc6];
    std::int32_t kind_c8;            // +0xc8
};
static_assert(offsetof(TileRaw, x) == 0x00);
static_assert(offsetof(TileRaw, y) == 0x01);
static_assert(offsetof(TileRaw, kind_c8) == 0xc8);

// Callback bundle passed to 0x1407a01b0 (7th argument).
struct CollideCallbacksRaw {
    StdFunctionRaw get_world;        // +0x00  () -> world
    StdFunctionRaw get_tile_map;     // +0x20  (world) -> TileGridRaw-owning map
    void* value_40;                  // +0x40
};
static_assert(offsetof(CollideCallbacksRaw, get_world) == 0x00);
static_assert(offsetof(CollideCallbacksRaw, get_tile_map) == 0x20);
static_assert(offsetof(CollideCallbacksRaw, value_40) == 0x40);

}  // namespace gt::world::b460
