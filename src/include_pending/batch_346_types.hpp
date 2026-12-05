// batch_346_types.hpp - layouts observed by batch gt-0347 (index 346):
// App::VerifyLuaBoss / gt::ClientLuaUINative::Implementation helpers.
// Pending: to be merged into the owning include/gt/types_<subsystem>.hpp by
// the coordinator.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_inventory.hpp>  // gt::inventory::CxxString

namespace gt::lua_bridge::b346 {

// layout: boost::detail::sp_counted_base / std::_Sp_counted_base
//   +0x00 vtable (slot 0x08 dtor, 0x10 dispose, 0x18 destroy), +0x08 use, +0x0c weak
struct SpCounted {
    void** vtable;          // +0x00
    std::int32_t use;       // +0x08
    std::int32_t weak;      // +0x0c
};
static_assert(offsetof(SpCounted, use) == 0x08);
static_assert(offsetof(SpCounted, weak) == 0x0c);

// layout: Proton Variant (m_type +0x00, m_var +0x10, m_pSig_onChanged +0x40)
struct Variant {
    std::int32_t type;                 // +0x00
    std::uint8_t unknown_04[0xc];      // +0x04
    std::uint32_t var_u32;             // +0x10
    std::uint8_t unknown_14[0xc];      // +0x14
    gt::inventory::CxxString str;      // +0x20
    void* sig;                         // +0x40
};
static_assert(offsetof(Variant, var_u32) == 0x10);
static_assert(offsetof(Variant, str) == 0x20);
static_assert(offsetof(Variant, sig) == 0x40);

// Locals of 0x14056df90 at [rsp+0x40]: out parameter of 0x140674890
// (two zeroed qwords, a zeroed qword and a std::string).
struct LookupResult40 {
    std::uint64_t q00;                 // +0x00
    std::uint64_t q08;                 // +0x08 (compared with owner +0x38)
    std::uint64_t q10;                 // +0x10
    gt::inventory::CxxString str;      // +0x18
};
static_assert(offsetof(LookupResult40, q08) == 0x08);
static_assert(offsetof(LookupResult40, str) == 0x18);

}  // namespace gt::lua_bridge::b346
