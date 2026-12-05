// batch_311_types.hpp - layouts/helpers used by batch gt-0312 (index 311),
// 0x14049e950 .. 0x1404aa781 (world / tiles / rendering, menus / HUD).
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_enet.hpp>  // gt::enet::RawString (owner)

namespace gt::world::b311 {

using gt::enet::RawString;

// Raw field access by observed offset (objects are created by original code).
template <typename T>
inline T& F(void* base, std::uint64_t off) {
    return *reinterpret_cast<T*>(static_cast<std::uint8_t*>(base) + off);
}
template <typename T>
inline const T& F(const void* base, std::uint64_t off) {
    return *reinterpret_cast<const T*>(static_cast<const std::uint8_t*>(base) + off);
}

// Scope-exit action that runs only while armed: reproduces the original's
// cleanup landing pads (run on unwinding, _Unwind_Resume afterwards).
template <typename Fn>
struct Cleanup {
    Fn fn;
    bool armed;
    explicit Cleanup(Fn f) : fn(f), armed(true) {}
    ~Cleanup() {
        if (armed) fn();
    }
    Cleanup(const Cleanup&) = delete;
    Cleanup& operator=(const Cleanup&) = delete;
};
template <typename Fn>
Cleanup(Fn) -> Cleanup<Fn>;

// layout: Proton Variant (0x48 bytes; VariantList = 7 of them, stride 0x48 in
// 0x1404a7190's destructor loop).
struct ProtonVariantRaw {
    std::int32_t type;          // +0x00 eType (3 = TYPE_VECTOR2 here)
    std::uint8_t unknown_04[4];
    void* pVoid;                // +0x08
    std::uint8_t var[16];       // +0x10 m_var (float[4] union)
    RawString str;              // +0x20 m_string
    void* sig;                  // +0x40 m_pSig_onChanged (boost::signal*)
};
static_assert(offsetof(ProtonVariantRaw, type) == 0x0);
static_assert(offsetof(ProtonVariantRaw, pVoid) == 0x8);
static_assert(offsetof(ProtonVariantRaw, var) == 0x10);
static_assert(offsetof(ProtonVariantRaw, str) == 0x20);
static_assert(offsetof(ProtonVariantRaw, sig) == 0x40);
static_assert(sizeof(ProtonVariantRaw) == 0x48);

// pair<iterator, bool> returned through the hidden result pointer.
struct InsertResult {
    void* node;          // +0x00
    std::uint8_t ok;     // +0x08
};
static_assert(offsetof(InsertResult, ok) == 0x8);

}  // namespace gt::world::b311
