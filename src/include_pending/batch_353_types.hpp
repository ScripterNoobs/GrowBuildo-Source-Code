// Batch 353 (gt-0354) pending types.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_enet.hpp>

namespace gt::dialogs {

// Proton Variant as laid out in the original (stride 0x48 inside VariantList).
struct VariantRaw353 {
    std::int32_t type;               // +0x00 eType (1 float, 3 vector2, 5 uint32, ...)
    std::uint32_t pad_04;            // +0x04
    void* pvoid;                     // +0x08 m_pVoid
    std::uint8_t var[16];            // +0x10 m_var
    gt::enet::RawString str;         // +0x20 m_string
    void* sig_on_changed;            // +0x40 m_pSig_onChanged
};
static_assert(offsetof(VariantRaw353, type) == 0x00);
static_assert(offsetof(VariantRaw353, pvoid) == 0x08);
static_assert(offsetof(VariantRaw353, var) == 0x10);
static_assert(offsetof(VariantRaw353, str) == 0x20);
static_assert(offsetof(VariantRaw353, sig_on_changed) == 0x40);
static_assert(sizeof(VariantRaw353) == 0x48);

// Proton VariantList: 8 Variants (0x240 bytes, observed stack frame).
struct VariantListRaw353 {
    VariantRaw353 v[8];
};
static_assert(sizeof(VariantListRaw353) == 0x240);

}  // namespace gt::dialogs
