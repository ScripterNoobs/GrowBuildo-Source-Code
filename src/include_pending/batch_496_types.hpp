// Pending shared layouts for batch index 496 (gt-0497), world / tiles.
// To be merged into include/gt/types_world.hpp by the importer.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::batch496 {

// std::vector<Tile> storage (GCC layout: begin, end, end_of_storage).
// Element stride 248 (0xf8) proven by `imul r9,r9,0xf8` and the size
// computation ((end-begin)>>3) * 0xef7bdef7bdef7bdf (exact /31 after >>3).
struct TileVector {
    std::uint8_t* begin;  // +0x00
    std::uint8_t* end;    // +0x08
    std::uint8_t* cap;    // +0x10
};
static_assert(offsetof(TileVector, begin) == 0x00);
static_assert(offsetof(TileVector, end) == 0x08);

// "WorldTileMap": width/height and a pointer to the tile vector
// (null -> std::logic_error "WorldTileMap tile storage unavailable").
struct WorldTileMap {
    std::int32_t width;    // +0x00
    std::int32_t height;   // +0x04
    TileVector* storage;   // +0x08
};
static_assert(offsetof(WorldTileMap, width) == 0x00);
static_assert(offsetof(WorldTileMap, height) == 0x04);
static_assert(offsetof(WorldTileMap, storage) == 0x08);

constexpr std::uint64_t kTileStride = 0xf8;

// Tile (248 bytes): fields touched by this batch.
//   +0x14 u16 foreground item id, +0x16 u16 background item id,
//   +0x1a u8 flags (bit 5 tested), +0x1b u8 flags (bit 2 / bit 3 tested).
struct Tile {
    std::uint8_t unknown_00[0x14];
    std::uint16_t fg_14;      // +0x14
    std::uint16_t bg_16;      // +0x16
    std::uint8_t unknown_18[2];
    std::uint8_t flags_1a;    // +0x1a
    std::uint8_t flags_1b;    // +0x1b
    std::uint8_t unknown_1c[0xf8 - 0x1c];
};
static_assert(offsetof(Tile, fg_14) == 0x14);
static_assert(offsetof(Tile, bg_16) == 0x16);
static_assert(offsetof(Tile, flags_1a) == 0x1a);
static_assert(offsetof(Tile, flags_1b) == 0x1b);
static_assert(sizeof(Tile) == 0xf8);

}  // namespace gt::batch496
