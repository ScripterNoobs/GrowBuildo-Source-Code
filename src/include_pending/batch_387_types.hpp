// batch_387_types.hpp - layouts observed by batch pr-0388 (index 387):
// Proton Button2D/Filter/Focus/LogDisplay component pieces.  Pending: to be
// merged into the owning include/gt/types_<subsystem>.hpp by the coordinator.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_inventory.hpp>  // gt::inventory::CxxString

namespace proton::b387 {

// layout: Proton Variant (VariantList stride 0x48).
//   +0x00 m_type (3 vec2, 5 uint32), +0x10 m_var, +0x40 m_pSig_onChanged.
struct Variant {
    std::int32_t type;                 // +0x00
    std::uint8_t unknown_04[0x0c];     // +0x04
    std::uint8_t var[16];              // +0x10
    std::uint8_t unknown_20[0x20];     // +0x20 (m_string)
    void* sig;                         // +0x40
};
static_assert(offsetof(Variant, var) == 0x10);
static_assert(offsetof(Variant, sig) == 0x40);
static_assert(sizeof(Variant) == 0x48);

// layout: Proton VariantList (m_variant[], stride 0x48); [0..3] used here.
struct VariantList {
    Variant v[4];
};

// layout: touch slot inside the Button2D-like component (stride 12):
//   +0x00 active flag, +0x04 finger/touch index.
struct TouchSlot {
    std::uint8_t active;               // +0x00
    std::uint8_t unknown_01[3];
    std::uint32_t index;               // +0x04
    std::uint8_t unknown_08[4];
};
static_assert(offsetof(TouchSlot, index) == 0x04);
static_assert(sizeof(TouchSlot) == 0x0c);

// layout: std::deque<std::string> (libstdc++), node buffer 0x200 = 16 strings.
struct StringDeque {
    gt::inventory::CxxString** map;    // +0x00
    std::uint64_t map_size;            // +0x08
    gt::inventory::CxxString* start_cur;    // +0x10
    gt::inventory::CxxString* start_first;  // +0x18
    gt::inventory::CxxString* start_last;   // +0x20
    gt::inventory::CxxString** start_node;  // +0x28
    gt::inventory::CxxString* finish_cur;   // +0x30
    gt::inventory::CxxString* finish_first; // +0x38
    gt::inventory::CxxString* finish_last;  // +0x40
    gt::inventory::CxxString** finish_node; // +0x48
};
static_assert(offsetof(StringDeque, start_cur) == 0x10);
static_assert(offsetof(StringDeque, start_last) == 0x20);
static_assert(offsetof(StringDeque, start_node) == 0x28);
static_assert(offsetof(StringDeque, finish_cur) == 0x30);
static_assert(offsetof(StringDeque, finish_first) == 0x38);
static_assert(offsetof(StringDeque, finish_node) == 0x48);
static_assert(sizeof(StringDeque) == 0x50);

}  // namespace proton::b387
