// Pending types for batch gt-0495 (index 494). Merge into include/gt/ by the importer.
#pragma once
#include <cstddef>
#include <cstdint>
#include <string>

namespace gt::batch494 {

// Per-tile query result filled by 0x140842cc0 (std::function invoker
// "GetTileSafe(int x, int y, TileView&)") and zero-initialised on the stack by
// 0x14083ef80 (FindMusic). The std::string at +0x10 is the libstdc++ __cxx11
// string (destroyed via 0x140acf650 / sized operator delete in the original).
struct TileView {
    std::uint16_t item_00;     // +0x00  tile +0x14
    std::uint16_t item_02;     // +0x02  tile +0x16
    std::uint16_t value_04;    // +0x04  tile +0x02
    std::uint8_t has_extra_06; // +0x06
    std::uint8_t unknown_07[1];
    std::int32_t value_08;     // +0x08
    std::uint8_t unknown_0c[4];
    std::string text_10;       // +0x10
};
static_assert(offsetof(TileView, item_00) == 0x00);
static_assert(offsetof(TileView, item_02) == 0x02);
static_assert(offsetof(TileView, value_04) == 0x04);
static_assert(offsetof(TileView, has_extra_06) == 0x06);
static_assert(offsetof(TileView, value_08) == 0x08);
static_assert(offsetof(TileView, text_10) == 0x10);

}  // namespace gt::batch494
