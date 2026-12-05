// batch_452_types.hpp - layouts used by batch 452 (gt-0453) pending conversions.
// Owner: src_pending/gt/dialogs/gt-0453.cpp.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_inventory.hpp>  // gt::inventory::CxxString

namespace gt::b452 {

// layout: std::function<...> (GCC 16 ABI): _Any_data (16 bytes), _M_manager, _M_invoker.
using FnManager = bool (*)(void* dst, const void* src, int op);
struct StdFunction {
    std::uint64_t storage[2];  // +0x00 _Any_data
    FnManager manager;         // +0x10 _M_manager
    void* invoker;             // +0x18 _M_invoker
};
static_assert(offsetof(StdFunction, manager) == 0x10);
static_assert(offsetof(StdFunction, invoker) == 0x18);
static_assert(sizeof(StdFunction) == 0x20);

// Hidden-result struct of 0x14077d3c0: packed position + side flag.
struct DialogArrowPos {
    float x;            // +0x0
    float y;            // +0x4
    std::uint8_t flag;  // +0x8
};
static_assert(offsetof(DialogArrowPos, y) == 0x4);
static_assert(offsetof(DialogArrowPos, flag) == 0x8);

// Result of 0x14077d410: emoticon mood id + float factor (0x8 bytes written).
struct EmoteMood {
    std::int32_t mood;  // +0x0
    float factor;       // +0x4
};
static_assert(offsetof(EmoteMood, factor) == 0x4);

// Struct-return of 0x14077dec0: (element type name, int64 extra).
struct DialogElementKind {
    const char* kind;      // +0x0
    std::uint64_t extra;   // +0x8
};
static_assert(offsetof(DialogElementKind, extra) == 0x8);
static_assert(sizeof(DialogElementKind) == 0x10);

// Result object of 0x140781170 (picker name parse).
struct PickerName {
    std::uint8_t is_player_picker;     // +0x00
    std::uint8_t is_item_picker;       // +0x01
    std::uint8_t unknown_02[6];
    gt::inventory::CxxString name;     // +0x08
    std::uint64_t value_28;            // +0x28 (0x100000190)
    std::uint8_t flag_30;              // +0x30
};
static_assert(offsetof(PickerName, name) == 0x08);
static_assert(offsetof(PickerName, value_28) == 0x28);
static_assert(offsetof(PickerName, flag_30) == 0x30);

// std::vector<std::string>
struct StringVector {
    gt::inventory::CxxString* begin;  // +0x00
    gt::inventory::CxxString* end;    // +0x08
    gt::inventory::CxxString* cap;    // +0x10
};
static_assert(offsetof(StringVector, cap) == 0x10);

// 4-byte element rotated by 0x1407862c0 (two 16-bit halves, swapped as a whole).
struct Pair16 {
    std::int16_t a;  // +0
    std::int16_t b;  // +2
};
static_assert(sizeof(Pair16) == 4);

}  // namespace gt::b452
