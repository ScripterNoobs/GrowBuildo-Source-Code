// batch_351_types.hpp - layouts observed by batch gt-0352 (index 351):
// gt::ClientLuaDialogRenderComponent (RTTI, vtable 0x140c84198) and the
// "LuaNativeFixture" render/input helpers next to it.  Pending: to be merged
// into the owning include/gt/types_<subsystem>.hpp by the coordinator.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_inventory.hpp>  // gt::inventory::CxxString

namespace gt::dialogs::b351 {

// layout: Proton Variant (0x48 bytes; VariantList stride observed 0x48).
//   +0x00 m_type (1 float, 3 vec2, 5 uint32), +0x08 m_pVoid, +0x10 m_var[16],
//   +0x20 m_string (std::string), +0x40 m_sig_onChanged (FunctionObject*;
//   fired as sub_140088ca0(*(sig + 8), variant)).
struct ProtonVariant {
    std::int32_t type;                 // +0x00
    std::uint8_t unknown_04[4];        // +0x04
    void* pvoid;                       // +0x08
    std::uint8_t var[16];              // +0x10
    gt::inventory::CxxString str;      // +0x20
    void* sig;                         // +0x40
};
static_assert(offsetof(ProtonVariant, pvoid) == 0x08);
static_assert(offsetof(ProtonVariant, var) == 0x10);
static_assert(offsetof(ProtonVariant, str) == 0x20);
static_assert(offsetof(ProtonVariant, sig) == 0x40);
static_assert(sizeof(ProtonVariant) == 0x48);

// Local VariantList built by 0x14058fcb0 / 0x140590220 / 0x1405907f0
// (eight Variants, destroyed back to front).
struct VariantList8 {
    ProtonVariant v[8];
};
static_assert(sizeof(VariantList8) == 0x240);

// layout: std::vector<unsigned char> (begin / end / end_of_storage).
struct VecU8 {
    std::uint8_t* begin;   // +0x00
    std::uint8_t* end;     // +0x08
    std::uint8_t* cap;     // +0x10
};
static_assert(offsetof(VecU8, end) == 0x08);
static_assert(offsetof(VecU8, cap) == 0x10);

// Closure of the lambda at 0x14058f2f0: {component*, weak_ptr control block,
// record index}.
struct DialogImageClosure {
    std::uint8_t* owner;   // +0x00 ClientLuaDialogRenderComponent*
    std::uint8_t* ctrl;    // +0x08 _Sp_counted_base* (use count +0x08, weak +0x0c)
    std::uint64_t index;   // +0x10 index into owner+0x200 (stride 0xb0)
};
static_assert(offsetof(DialogImageClosure, ctrl) == 0x08);
static_assert(offsetof(DialogImageClosure, index) == 0x10);

}  // namespace gt::dialogs::b351
