// Batch gt-0523 (index 522): batch-local layouts (pending; importer merges).
#pragma once
#include <cstddef>
#include <cstdint>
#include <string>

namespace gt::adventure::b522 {

// layout: object read by 0x1408e9080 (second argument). Only the touched
// fields are named; the rest are gaps.
struct GridOwner {
    std::uint8_t unknown_0[0x68];
    double* values_begin;          // +0x68  std::vector<double> begin
    double* values_end;            // +0x70  std::vector<double> end
    std::uint8_t unknown_78[0x1aa - 0x78];
    std::uint8_t flag_1aa;         // +0x1aa
    std::uint8_t flag_1ab;         // +0x1ab
    std::uint8_t unknown_1ac[4];
    std::int32_t mode_1b0;         // +0x1b0
    std::uint8_t unknown_1b4[4];
    std::uint64_t index_1b8;       // +0x1b8
};
static_assert(offsetof(GridOwner, values_begin) == 0x68, "values_begin");
static_assert(offsetof(GridOwner, values_end) == 0x70, "values_end");
static_assert(offsetof(GridOwner, flag_1aa) == 0x1aa, "flag_1aa");
static_assert(offsetof(GridOwner, flag_1ab) == 0x1ab, "flag_1ab");
static_assert(offsetof(GridOwner, mode_1b0) == 0x1b0, "mode_1b0");
static_assert(offsetof(GridOwner, index_1b8) == 0x1b8, "index_1b8");

// layout: grid configuration read by 0x1408e9080 (fifth argument).
struct GridConfig {
    std::uint8_t unknown_0[8];
    double spacing_08;             // +0x08
    double cell_w_10;              // +0x10
    double cell_h_18;              // +0x18
    double origin_y_20;            // +0x20
    std::uint8_t unknown_28[8];
    std::uint32_t columns_30;      // +0x30
    std::uint8_t unknown_34[0x60 - 0x34];
    double origin_x_60;            // +0x60
};
static_assert(offsetof(GridConfig, spacing_08) == 0x08, "spacing");
static_assert(offsetof(GridConfig, cell_w_10) == 0x10, "cell_w");
static_assert(offsetof(GridConfig, cell_h_18) == 0x18, "cell_h");
static_assert(offsetof(GridConfig, origin_y_20) == 0x20, "origin_y");
static_assert(offsetof(GridConfig, columns_30) == 0x30, "columns");
static_assert(offsetof(GridConfig, origin_x_60) == 0x60, "origin_x");

// Returned by hidden pointer (32 bytes, two double pairs).
struct RectD {
    double x;   // +0x00
    double y;   // +0x08
    double w;   // +0x10
    double h;   // +0x18
};
static_assert(sizeof(RectD) == 32, "RectD");

// 0x28-byte sort element {std::string name; uint64_t key;} (stride 40 proven
// by the 40*i / 80*(i+1) indexing of the heap and insertion-sort instances).
struct NamedKey {
    std::string name;              // +0x00
    std::uint64_t key;             // +0x20
};
static_assert(sizeof(NamedKey) == 0x28, "NamedKey");
static_assert(offsetof(NamedKey, key) == 0x20, "key");

}  // namespace gt::adventure::b522
