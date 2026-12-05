// Batch pr-0195 (index 194): proton-sdk-engine function 0x140294e90
// ("menus / HUD / GUI components").
//
//   0x140294e90  If the entity with native UI focus (g_pGUIWithGUIFocus,
//                RenderUtils.cpp, read through the refptr at 0x140d09970) is
//                contained in the Entity* vector at self+0x250..+0x258, call
//                its "OnUpdate" function and the "CloseKeyboard" function of
//                its "InputTextRender" component with an empty VariantList,
//                then SetIsUsingNativeUI(false).  Not an upstream Proton
//                function (GT-specific caller of the Proton API); no RTTI name.
//
// Translated from the disassembly (rebuild-asm chunks/1402899c0.asm line 9836);
// Hex-Rays had 6 warnings.  Landing pads: the original disposes the live
// std::strings (_M_dispose) and destroys the 8 Variants (reverse order) before
// _Unwind_Resume; reproduced with RAII guards.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_inventory.hpp>

using gt::inventory::CxxString;

extern "C" void sub_140af1ff0(void* p, std::uint64_t size);           // operator delete(void*, size_t)
extern "C" void sub_140622750(void* variant);                          // Variant::~Variant
extern "C" void* sub_1405cff00(void* db, CxxString* name);             // VariantDB::GetFunction
extern "C" void sub_14008d190(void* sig, void* vlist);                 // signal<void(VariantList*)>::operator()
extern "C" void* sub_1405e98f0(void* entity, CxxString* name);         // Entity::GetComponentByName
extern "C" void sub_1405c3fb0(bool b);                                 // SetIsUsingNativeUI

namespace proton {
namespace {

// Variant layout (0x48 bytes) as initialised inline by the original.
struct VariantRaw0195 {
    std::int32_t type;           // +0x00
    std::uint8_t unknown_4[0x1c];
    CxxString str;               // +0x20
    void* sig;                   // +0x40
};
static_assert(offsetof(VariantRaw0195, str) == 0x20);
static_assert(offsetof(VariantRaw0195, sig) == 0x40);
static_assert(sizeof(VariantRaw0195) == 0x48);

struct VariantList0195Guard {
    VariantRaw0195* v;
    ~VariantList0195Guard() {
        VariantRaw0195* p = v + 8;
        do {
            --p;
            sub_140622750(p);
        } while (p != v);
    }
};

struct Str0195Guard {
    CxxString* s;
    ~Str0195Guard() {
        if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->capacity + 1);
    }
};

inline void StrSet(CxxString& s, const char* lit, std::uint64_t n) {
    s.ptr = s.buf;
    std::memcpy(s.buf, lit, n);
    s.buf[n] = 0;
    s.length = n;
}

}  // namespace

void CloseFocusedKeyboardIfOwned(std::uint8_t* self) {
    void* focus = *GB_G(void**, 0x140d09970);  // [refptr] -> g_pGUIWithGUIFocus (two loads, as original)
    if (focus == nullptr) return;
    void** end = GB_FIELD(void**, self, 0x258);
    void** it = GB_FIELD(void**, self, 0x250);
    for (; it != end; ++it) {
        if (*it == focus) break;
    }
    if (it == end) return;

    VariantRaw0195 vlist[8];
    for (int i = 0; i < 8; ++i) {
        vlist[i].type = 0;
        vlist[i].str.ptr = vlist[i].str.buf;
        vlist[i].str.length = 0;
        vlist[i].str.buf[0] = 0;
        vlist[i].sig = nullptr;
    }
    VariantList0195Guard vg{vlist};
    {
        CxxString name;
        StrSet(name, "OnUpdate", 8);
        Str0195Guard g{&name};
        std::uint8_t* fo = static_cast<std::uint8_t*>(
            sub_1405cff00(static_cast<std::uint8_t*>(focus) + 0x78, &name));
        sub_14008d190(GB_FIELD(void*, fo, 0x18), vlist);
    }
    {
        CxxString comp_name;
        StrSet(comp_name, "InputTextRender", 15);
        Str0195Guard g1{&comp_name};
        std::uint8_t* comp = static_cast<std::uint8_t*>(sub_1405e98f0(focus, &comp_name));
        CxxString fn_name;
        StrSet(fn_name, "CloseKeyboard", 13);
        Str0195Guard g2{&fn_name};
        std::uint8_t* fo = static_cast<std::uint8_t*>(sub_1405cff00(comp + 0x40, &fn_name));
        sub_14008d190(GB_FIELD(void*, fo, 0x18), vlist);
    }
    sub_1405c3fb0(false);
}

}  // namespace proton

GB_HOOK(0x140294e90, proton::CloseFocusedKeyboardIfOwned)
