// Batch 391 (pr-0392) pending types: Proton GUI components at
// 0x14060f480..0x140615cef (ScrollComponent, OverlayRenderComponent,
// RectRenderComponent, RenderScissorComponent, ScrollBarRenderComponent,
// SelectButtonWithCustomInputComponent, SliderComponent, TouchDragComponent,
// TouchHandlerComponent, TouchHandlerArcadeComponent).
// Layouts observed in rebuild-asm/text/chunks/14060bdd0.asm.
#pragma once
#include <cstddef>
#include <cstdint>

namespace proton::b391 {

// libstdc++ __cxx11 std::string as laid out in the original.
struct RawStr {
    char* p;                 // +0x00
    std::uint64_t n;         // +0x08
    union {
        char buf[16];        // +0x10 SSO buffer
        std::uint64_t cap;   // +0x10 capacity when heap-allocated
    };
};
static_assert(offsetof(RawStr, p) == 0x00);
static_assert(offsetof(RawStr, n) == 0x08);
static_assert(offsetof(RawStr, buf) == 0x10);
static_assert(sizeof(RawStr) == 0x20);

// Proton Variant (stride 0x48 in a VariantList).  Types used here:
// 1 float, 3 vector2, 5 uint32, 6 entity, 8 rect.
struct Variant {
    std::int32_t type;               // +0x00 m_type
    std::uint32_t pad_04;            // +0x04
    void* pvoid;                     // +0x08 m_pVoid (entity / component pointer)
    alignas(8) std::uint8_t var[16]; // +0x10 m_var
    RawStr str;                      // +0x20 m_string
    void* sig_on_changed;            // +0x40 m_pSig_onChanged (impl pointer at +0x8)
};
static_assert(offsetof(Variant, type) == 0x00);
static_assert(offsetof(Variant, pvoid) == 0x08);
static_assert(offsetof(Variant, var) == 0x10);
static_assert(offsetof(Variant, str) == 0x20);
static_assert(offsetof(Variant, sig_on_changed) == 0x40);
static_assert(sizeof(Variant) == 0x48);

// VariantList (8 Variants, 0x240 bytes on the stack of 0x140612af0).
struct VariantList8 {
    Variant v[8];
};
static_assert(sizeof(VariantList8) == 0x240);

// boost::function<...> holding a boost::_bi::bind_t<void, mf1<...>,
// list2<value<T*>, arg<1>>> on the stack: vtable pointer (| 1 = trivially
// copyable) followed by the 24-byte functor {member fn ptr, this adjust, T*}.
struct BoundFunction {
    std::uint64_t vt;        // +0x00
    std::uint64_t mf;        // +0x08 Itanium member function pointer (ptr)
    std::int64_t adj;        // +0x10 Itanium member function pointer (adj)
    std::uint8_t* obj;       // +0x18 bound object
};
static_assert(offsetof(BoundFunction, mf) == 0x08);
static_assert(offsetof(BoundFunction, adj) == 0x10);
static_assert(offsetof(BoundFunction, obj) == 0x18);

// The bind_t functor alone (function_buffer of the invokers/managers).
struct BindFunctor {
    std::uint64_t mf;        // +0x00
    std::int64_t adj;        // +0x08
    std::uint8_t* obj;       // +0x10
};
static_assert(offsetof(BindFunctor, adj) == 0x08);
static_assert(offsetof(BindFunctor, obj) == 0x10);

// boost::signals2::slot<...> on the stack: tracked vector (begin/end/cap)
// followed by the boost::function (vtable + 24-byte functor).
struct Slot {
    void* tracked_begin;        // +0x00
    void* tracked_end;          // +0x08
    void* tracked_cap;          // +0x10
    std::uint64_t fn_vt;        // +0x18
    std::uint64_t fn_functor[3];  // +0x20
};
static_assert(offsetof(Slot, fn_vt) == 0x18);
static_assert(offsetof(Slot, fn_functor) == 0x20);
static_assert(sizeof(Slot) == 0x38);

// boost::signals2::connection result (weak_ptr<connection_body_base>).
struct Connection {
    void* px;   // +0x00
    void* pn;   // +0x08 sp_counted_base*
};

// void_weak_ptr_variant on the stack: which + weak_ptr<void> storage.
struct TrackedVariant {
    std::int32_t which;     // +0x00
    std::uint32_t pad_04;
    void* px;               // +0x08
    void* pn;               // +0x10
};
static_assert(offsetof(TrackedVariant, px) == 0x08);
static_assert(offsetof(TrackedVariant, pn) == 0x10);

}  // namespace proton::b391
