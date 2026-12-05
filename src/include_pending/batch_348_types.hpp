// batch_348_types.hpp - layouts observed by batch gt-0349 (index 348):
// gt::ClientLuaUINative::Implementation helpers and the
// gt::ClientLuaDialogRenderComponent boost::function managers.
// Pending: to be merged into the owning include/gt/types_<subsystem>.hpp by
// the coordinator.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_inventory.hpp>  // gt::inventory::CxxString, Vec2f

namespace gt::ui::b348 {

// layout: Proton Variant (0x48 bytes; VariantList stride observed 0x48).
//   +0x00 m_type (3 = vec2, 5 = uint32), +0x08 m_pVoid, +0x10 m_var[16],
//   +0x20 m_string, +0x40 m_sig_onChanged (fired as sub_140088ca0(*(sig + 8), v)).
struct Variant48 {
    std::int32_t type;                 // +0x00
    std::uint8_t unknown_04[4];        // +0x04
    void* pvoid;                       // +0x08
    std::uint8_t var[16];              // +0x10
    gt::inventory::CxxString str;      // +0x20
    void* sig;                         // +0x40
};
static_assert(offsetof(Variant48, pvoid) == 0x08);
static_assert(offsetof(Variant48, var) == 0x10);
static_assert(offsetof(Variant48, str) == 0x20);
static_assert(offsetof(Variant48, sig) == 0x40);
static_assert(sizeof(Variant48) == 0x48);

// Local VariantList of 0x14057e010 (eight Variants, 0x240 bytes, destroyed back
// to front).
struct VariantList8 {
    Variant48 v[8];
};
static_assert(sizeof(VariantList8) == 0x240);

// boost::signals2::detail::garbage_collecting_lock<connection_body_base> as
// laid out on the stack of 0x14057fbc0: auto_buffer<shared_ptr<void>,
// store_n_objects<10>> (inline storage 10 * 16 bytes, capacity, buffer, size)
// followed by the locked mutex pointer.
struct GcLock {
    std::uint8_t storage[0xa0];  // +0x00
    std::uint64_t capacity;      // +0xa0 (10 = inline)
    std::uint8_t* buffer;        // +0xa8
    std::uint64_t size;          // +0xb0
    void* mutex;                 // +0xb8
};
static_assert(offsetof(GcLock, capacity) == 0xa0);
static_assert(offsetof(GcLock, buffer) == 0xa8);
static_assert(offsetof(GcLock, size) == 0xb0);
static_assert(offsetof(GcLock, mutex) == 0xb8);

// Request block built on the stack by 0x14057ff00 and passed to 0x14047b340.
struct Request47b340 {
    std::uint64_t zero_00;              // +0x00
    double xy[2];                       // +0x08 (double)a1, (double)a2
    double zz[2];                       // +0x18 (double)a3, (double)a3
    std::uint8_t zero_28[0x40];         // +0x28
    std::uint64_t zero_68;              // +0x68
    std::uint64_t raw_70[2];            // +0x70 low qword of xmm3, 0
    std::uint32_t flag_80;              // +0x80
    std::uint32_t flag_84;              // +0x84
    std::uint64_t zero_88;              // +0x88
    std::uint64_t zero_90;              // +0x90
    std::uint64_t zero_98;              // +0x98
    gt::inventory::CxxString str_a0;    // +0xa0
    gt::inventory::CxxString str_c0;    // +0xc0
};
static_assert(offsetof(Request47b340, xy) == 0x08);
static_assert(offsetof(Request47b340, zz) == 0x18);
static_assert(offsetof(Request47b340, zero_68) == 0x68);
static_assert(offsetof(Request47b340, raw_70) == 0x70);
static_assert(offsetof(Request47b340, flag_80) == 0x80);
static_assert(offsetof(Request47b340, flag_84) == 0x84);
static_assert(offsetof(Request47b340, zero_88) == 0x88);
static_assert(offsetof(Request47b340, str_a0) == 0xa0);
static_assert(offsetof(Request47b340, str_c0) == 0xc0);
static_assert(sizeof(Request47b340) == 0xe0);

}  // namespace gt::ui::b348
