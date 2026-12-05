// Batch 317 (gt-0318) pending types.
//
// Proton Variant (0x48 bytes) as observed in the stack frames of 0x1404c4a40
// (eight contiguous Variants forming a VariantList at rsp+0x110..0x350, three
// temporaries at rsp+0x20/0x70/0xc0) and in the 0x310-byte message object
// built by 0x1404c5080 / 0x1404c5410 (Variants at +0x30 stride 0x48).
// Destroyed by the original Variant destructor sub_140622750.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_enet.hpp>

namespace gt::b317 {

using gt::enet::RawString;

struct Variant {
    std::int32_t type;           // +0x00 (1 = float, 3 = vec2, 5 = uint32)
    std::uint8_t unknown_4[4];   // +0x04
    std::uint64_t value_8;       // +0x08 (copied as one qword)
    std::uint8_t value_10[16];   // +0x10 (copied as one oword)
    RawString str;               // +0x20 string value
    void* sig_on_changed;        // +0x40 (signal; its +0x8 is passed to sub_140088ca0)
};
static_assert(offsetof(Variant, type) == 0x00);
static_assert(offsetof(Variant, value_8) == 0x08);
static_assert(offsetof(Variant, value_10) == 0x10);
static_assert(offsetof(Variant, str) == 0x20);
static_assert(offsetof(Variant, sig_on_changed) == 0x40);
static_assert(sizeof(Variant) == 0x48);  // proven by the 0x48 stride of the list loops

}  // namespace gt::b317
