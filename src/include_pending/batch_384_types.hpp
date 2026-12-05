// Batch 384 (gt-0385) pending types: Proton CreateCheckbox (EntityUtils.cpp).
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_enet.hpp>

namespace gt::world {

// Proton Variant as laid out in the original (stride 0x48 inside VariantList).
struct VariantRaw384 {
    std::int32_t type;               // +0x00 eType (3 vector2, 5 uint32)
    std::uint32_t pad_04;            // +0x04
    void* pvoid;                     // +0x08 m_pVoid
    alignas(8) std::uint8_t var[16]; // +0x10 m_var (floats / uint32s)
    gt::enet::RawString str;         // +0x20 m_string
    void* sig_on_changed;            // +0x40 m_pSig_onChanged (+0x8 = signal impl)
};
static_assert(offsetof(VariantRaw384, type) == 0x00);
static_assert(offsetof(VariantRaw384, pvoid) == 0x08);
static_assert(offsetof(VariantRaw384, var) == 0x10);
static_assert(offsetof(VariantRaw384, str) == 0x20);
static_assert(offsetof(VariantRaw384, sig_on_changed) == 0x40);
static_assert(sizeof(VariantRaw384) == 0x48);

// Proton VariantList: C_MAX_VARIANT_LIST_PARMS == 8 (0x240 bytes on the stack).
struct VariantListRaw384 {
    VariantRaw384 v[8];
};
static_assert(sizeof(VariantListRaw384) == 0x240);

// boost::function<void(VariantList*)> as built on the stack: tagged vtable
// pointer (bit 0 = trivially copyable functor) followed by the functor buffer.
struct BoostFunctionRaw384 {
    std::uintptr_t vtable;           // +0x00
    void* functor[2];                // +0x08
};
static_assert(offsetof(BoostFunctionRaw384, functor) == 0x08);

// boost::signals2 slot as built on the stack: tracked-object vector
// (begin/end/cap) followed by the boost::function.
struct SlotRaw384 {
    void* tracked[3];                // +0x00
    std::uintptr_t fn_vtable;        // +0x18
    void* fn_functor[4];             // +0x20
};
static_assert(offsetof(SlotRaw384, fn_vtable) == 0x18);
static_assert(offsetof(SlotRaw384, fn_functor) == 0x20);

// boost::signals2::connection (weak_ptr: px, pn).
struct ConnectionRaw384 {
    void* px;                        // +0x00
    void* pn;                        // +0x08
};

// FunctionObject: boost::signal* at +0x18.
// Entity: VariantDB at +0x78 (GetVar / GetFunction).
// EntityComponent: VariantDB at +0x40.

}  // namespace gt::world
