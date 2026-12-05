// batch_350_types.hpp - layouts observed by batch gt-0351 (index 350):
// lambdas of gt::ClientLuaDialogRenderComponent::OnAdd(Entity*) and the
// "Client Lua UI" GPU/test helpers next to them.  Pending: to be merged into
// the owning include/gt/types_<subsystem>.hpp by the coordinator.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_inventory.hpp>  // gt::inventory::CxxString

namespace gt::dialogs::b350 {

// Closure of the OnAdd(Entity*) {lambda(VariantList*)#3..#8}: a weak_ptr to
// the component plus a record index (24 bytes, stored in the
// boost::function small-object buffer; see the managers 0x14058cad0..).
struct OnAddClosure {
    std::uint8_t* owner;   // +0x00 ClientLuaDialogRenderComponent*
    std::uint8_t* ctrl;    // +0x08 _Sp_counted_base* (use +0x08, weak +0x0c)
    std::uint64_t index;   // +0x10 record index (owner+0x200, stride 0xb0)
};
static_assert(offsetof(OnAddClosure, ctrl) == 0x08);
static_assert(offsetof(OnAddClosure, index) == 0x10);
static_assert(sizeof(OnAddClosure) == 0x18);

// layout: Proton Variant, only the fields touched here
//   +0x00 m_type (5 = uint32), +0x10 m_var (uint32 value),
//   +0x40 m_sig_onChanged (fired as sub_140088ca0(*(sig + 8), variant)).
struct VariantU32View {
    std::int32_t type;               // +0x00
    std::uint8_t unknown_04[0x0c];   // +0x04
    std::uint32_t u32;               // +0x10
    std::uint8_t unknown_14[0x2c];   // +0x14
    std::uint8_t* sig;               // +0x40
};
static_assert(offsetof(VariantU32View, u32) == 0x10);
static_assert(offsetof(VariantU32View, sig) == 0x40);

// layout: per-image record of the component (owner+0x200, stride 0xb0).
struct DialogImageRecord {
    std::uint8_t unknown_00[0x90];
    std::uint64_t token;             // +0x90
    std::uint64_t pending;           // +0x98
    std::uint64_t ready;             // +0xa0
    std::int32_t finger;             // +0xa8 (compared with a uint32 Variant)
    std::uint8_t unknown_ac[0x04];
};
static_assert(offsetof(DialogImageRecord, token) == 0x90);
static_assert(offsetof(DialogImageRecord, pending) == 0x98);
static_assert(offsetof(DialogImageRecord, ready) == 0xa0);
static_assert(offsetof(DialogImageRecord, finger) == 0xa8);
static_assert(sizeof(DialogImageRecord) == 0xb0);

// layout: App+0x9b8 entries (stride 0x28, index clamped to 11).
struct AppTouchEntry {
    std::uint8_t active;             // +0x00
    std::uint8_t unknown_01[0x17];
    std::uint64_t token;             // +0x18
    std::uint8_t unknown_20[0x08];
};
static_assert(offsetof(AppTouchEntry, token) == 0x18);
static_assert(sizeof(AppTouchEntry) == 0x28);

// Element of the vector at +0x200 of the object deleted by 0x14058d090.
struct DisposedElem {
    std::uint8_t unknown_00[0x08];
    std::uint8_t* weak_ctrl;                 // +0x08 weak_ptr control block
    std::uint8_t unknown_10[0x20];
    gt::inventory::CxxString str30;          // +0x30
    gt::inventory::CxxString str50;          // +0x50
    std::uint8_t unknown_70[0x40];
};
static_assert(offsetof(DisposedElem, weak_ctrl) == 0x08);
static_assert(offsetof(DisposedElem, str30) == 0x30);
static_assert(offsetof(DisposedElem, str50) == 0x50);
static_assert(sizeof(DisposedElem) == 0xb0);

// std::vector<uint32_t> (begin / end / end_of_storage).
struct VecU32 {
    std::uint32_t* begin;
    std::uint32_t* end;
    std::uint32_t* cap;
};
static_assert(sizeof(VecU32) == 0x18);

}  // namespace gt::dialogs::b350
