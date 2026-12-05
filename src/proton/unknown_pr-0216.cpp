// Batch pr-0216 (index 215): proton-sdk-engine function 0x1402fa1e0
// ("menus / HUD / GUI components").
//
//   0x1402fa1e0  If the entity pointer at self+0x130 is non-null and equals the
//                entity with native UI focus (read through the refptr at
//                0x140d09970, as in pr-0195), call 0x1402f9f30(self), set the
//                byte at self+0x1fe, invoke the "CloseKeyboard" function of the
//                object returned by 0x140116440(entity) (its VariantDB at +0x40)
//                with an empty VariantList, clear self+0x1fe and call
//                SetIsUsingNativeUI(false).  No RTTI name.
//
// Translated from the disassembly (rebuild-asm chunks/1402f0310.asm line 8002);
// Hex-Rays had 6 warnings.  rax at return is not used by any of the five
// callers, so the function is void.  Landing pads: the original disposes the
// live std::string (_M_dispose) and destroys the 8 Variants (reverse order)
// before _Unwind_Resume; reproduced with RAII guards.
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
extern "C" void sub_1405c3fb0(bool b);                                 // SetIsUsingNativeUI
extern "C" void sub_1402f9f30(void* self);
extern "C" void* sub_140116440(void* entity);

namespace proton {
namespace {

// Variant layout (0x48 bytes) as initialised inline by the original.
struct VariantRaw0216 {
    std::int32_t type;           // +0x00
    std::uint8_t unknown_4[0x1c];
    CxxString str;               // +0x20
    void* sig;                   // +0x40
};
static_assert(offsetof(VariantRaw0216, str) == 0x20);
static_assert(offsetof(VariantRaw0216, sig) == 0x40);
static_assert(sizeof(VariantRaw0216) == 0x48);

struct VariantList0216Guard {
    VariantRaw0216* v;
    ~VariantList0216Guard() {
        VariantRaw0216* p = v + 8;
        do {
            --p;
            sub_140622750(p);
        } while (p != v);
    }
};

struct Str0216Guard {
    CxxString* s;
    ~Str0216Guard() {
        if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->capacity + 1);
    }
};

}  // namespace

void CloseKeyboardIfNativeFocus(std::uint8_t* self) {
    void* ent = GB_FIELD(void*, self, 0x130);
    if (ent == nullptr) return;
    // 0x140d09970 is a .refptr: load it, then read the focus pointer it points to.
    if (ent != *GB_G(void**, 0x140d09970)) return;

    sub_1402f9f30(self);
    GB_FIELD(std::uint8_t, self, 0x1fe) = 1;

    VariantRaw0216 vlist[8];
    for (int i = 0; i < 8; ++i) {
        vlist[i].type = 0;
        vlist[i].str.ptr = vlist[i].str.buf;
        vlist[i].str.length = 0;
        vlist[i].str.buf[0] = 0;
        vlist[i].sig = nullptr;
    }
    VariantList0216Guard vg{vlist};
    {
        std::uint8_t* obj = static_cast<std::uint8_t*>(
            sub_140116440(GB_FIELD(void*, self, 0x130)));
        CxxString name;
        name.ptr = name.buf;
        std::memcpy(name.buf, "CloseKeyboard", 13);
        name.buf[13] = 0;
        name.length = 13;
        Str0216Guard g{&name};
        std::uint8_t* fo = static_cast<std::uint8_t*>(sub_1405cff00(obj + 0x40, &name));
        sub_14008d190(GB_FIELD(void*, fo, 0x18), vlist);
    }
    GB_FIELD(std::uint8_t, self, 0x1fe) = 0;
    sub_1405c3fb0(false);
}

}  // namespace proton

GB_HOOK(0x1402fa1e0, proton::CloseKeyboardIfNativeFocus)
