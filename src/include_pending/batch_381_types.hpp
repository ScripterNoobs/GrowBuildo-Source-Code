// Batch 381 (pr-0382) pending types: Proton Entity/EntityUtils.cpp,
// Button2DComponent.cpp, BlinkComponent.cpp, ArcadeInputComponent.cpp.
#pragma once
#include <cstddef>
#include <cstdint>

#include <gt/types_inventory.hpp>   // CxxString (std::__cxx11::string layout)

namespace b381 {

using Str = ::gt::inventory::CxxString;

// Proton Variant (stride 0x48).  Observed: m_type +0x00 (1 float, 3 vector2,
// 5 uint32, 6 entity, 8 rect), m_pVoid +0x08 (GetEntity), m_var +0x10 (16 bytes),
// m_string +0x20, m_pSig_onChanged +0x40 (boost::signal*, its impl at +0x08 is
// passed to 0x140088ca0 together with the Variant).
struct Variant {
    std::int32_t type;          // +0x00
    std::uint32_t pad_04;       // +0x04
    void* pvoid;                // +0x08
    std::uint8_t var[16];       // +0x10
    Str str;                    // +0x20
    void* sig_on_changed;       // +0x40
};
static_assert(offsetof(Variant, type) == 0x00);
static_assert(offsetof(Variant, pvoid) == 0x08);
static_assert(offsetof(Variant, var) == 0x10);
static_assert(offsetof(Variant, str) == 0x20);
static_assert(offsetof(Variant, sig_on_changed) == 0x40);
static_assert(sizeof(Variant) == 0x48);

// std::list<std::string> node as seen in ArcadeInputComponent (+0xd0):
// next/prev, then the string; node allocation size 0x40.
struct StrListNode {
    StrListNode* next;          // +0x00
    StrListNode* prev;          // +0x08
    Str value;                  // +0x10
};
static_assert(offsetof(StrListNode, value) == 0x10);
static_assert(sizeof(StrListNode) == 0x30);

// Itanium pointer-to-member-function bound to an object (boost::bind
// function_buffer as read by the invokers 0x1405f8c00..0x1405f8cd0).
struct BoundMemFn {
    std::uintptr_t ptr;         // +0x00 function pointer, or 1 + vtable offset
    std::intptr_t adj;          // +0x08 this adjustment
    char* obj;                  // +0x10 bound object
};
static_assert(offsetof(BoundMemFn, adj) == 0x08);
static_assert(offsetof(BoundMemFn, obj) == 0x10);

// Stack VariantList (8 Variants, 0x240 bytes).  The constructor does what
// the inlined Variant() constructors do (type 0, empty string, no signal);
// the destructor runs ~Variant (0x140622750) from the last element to the
// first, as the original normal path and landing pads do.
struct VList;

}  // namespace b381

extern "C" void sub_140622750(b381::Variant* v);   // Variant::~Variant

namespace b381 {

struct VList {
    Variant v[8];
    VList() {
        for (int i = 0; i < 8; ++i) {
            v[i].type = 0;
            v[i].str.ptr = v[i].str.buf;
            v[i].str.length = 0;
            v[i].str.buf[0] = 0;
            v[i].sig_on_changed = nullptr;
        }
    }
    ~VList() {
        for (int i = 7; i >= 0; --i) sub_140622750(&v[i]);
    }
    VList(const VList&) = delete;
    VList& operator=(const VList&) = delete;
};
static_assert(sizeof(VList) == 0x240);

}  // namespace b381
