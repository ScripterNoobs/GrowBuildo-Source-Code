// Batch pr-0202 (index 201): proton-sdk-engine function 0x1402b6b50
// ("menus / HUD / GUI components").
//
//   0x1402b6b50  If the pointer at self+0x1f8 is non-null and points at a
//                non-zero qword:
//                  - if the entity with native UI focus (g_pGUIWithGUIFocus,
//                    read through the refptr at 0x140d09970) exists: call its
//                    "OnUpdate" function and the "CloseKeyboard" function of
//                    its "InputTextRender" component with an empty VariantList,
//                    then SetIsUsingNativeUI(false);
//                  - otherwise: if sub_140780b00(self+0x3f0) returns true,
//                    append "buttonClicked|button_cancel\n\n" to the
//                    std::string at self+0x410; then tail-call
//                    sub_1402af2d0(self, 1, 1, 1).
//                Not an upstream Proton function (GT-specific caller of the
//                Proton API); no RTTI name.
//
// Translated from the disassembly (rebuild-asm chunks/1402ab130.asm line 9765);
// Hex-Rays had 9 warnings.  The original builds the std::strings with the
// out-of-line const char* constructor (sub_140075c40), called here with the
// original literal addresses.  Landing pads: dispose the live std::strings
// (_M_dispose, inner first) and destroy the 8 Variants in reverse order before
// _Unwind_Resume; reproduced with RAII guards.
//
// rax: the original returns whatever is in rax (field value on the early
// exit, last Variant destructor's rax, or sub_1402af2d0's result on the tail
// call); reproduced as a void* return.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_inventory.hpp>

using gt::inventory::CxxString;

extern "C" void sub_140af1ff0(void* p, std::uint64_t size);           // operator delete(void*, size_t)
extern "C" void* sub_140622750(void* variant);                         // Variant::~Variant
extern "C" void sub_140075c40(CxxString* s, const char* lit, void* alloc);  // basic_string(const char*, const allocator&)
extern "C" void* sub_1405cff00(void* db, CxxString* name);             // VariantDB::GetFunction
extern "C" void sub_14008d190(void* sig, void* vlist);                 // signal<void(VariantList*)>::operator()
extern "C" void* sub_1405e98f0(void* entity, CxxString* name);         // Entity::GetComponentByName
extern "C" void sub_1405c3fb0(bool b);                                 // SetIsUsingNativeUI
extern "C" bool sub_140780b00(void* p);
extern "C" void* sub_140ad0ee0(void* str, const char* s);              // basic_string::append(const char*)
extern "C" void* sub_1402af2d0(void* self, int a, int b, int c);

namespace proton {
namespace {

// Variant layout (0x48 bytes) as initialised inline by the original.
struct VariantRaw0202 {
    std::int32_t type;           // +0x00
    std::uint8_t unknown_4[0x1c];
    CxxString str;               // +0x20
    void* sig;                   // +0x40
};
static_assert(offsetof(VariantRaw0202, str) == 0x20);
static_assert(offsetof(VariantRaw0202, sig) == 0x40);
static_assert(sizeof(VariantRaw0202) == 0x48);

struct VariantList0202Guard {
    VariantRaw0202* v;
    void** out_rax;
    ~VariantList0202Guard() {
        VariantRaw0202* p = v + 8;
        void* r;
        do {
            --p;
            r = sub_140622750(p);
        } while (p != v);
        *out_rax = r;
    }
};

struct Str0202Guard {
    CxxString* s;
    ~Str0202Guard() {
        if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->capacity + 1);
    }
};

}  // namespace

void* sub_1402b6b50(std::uint8_t* self) {
    void** field = GB_FIELD(void**, self, 0x1f8);
    if (field == nullptr || *field == nullptr) return field;

    void* focus = **GB_G(void***, 0x140d09970);  // g_pGUIWithGUIFocus
    if (focus == nullptr) {
        if (sub_140780b00(self + 0x3f0))
            sub_140ad0ee0(self + 0x410, GB_GP(const char, 0x140c16197));  // "buttonClicked|button_cancel\n\n"
        return sub_1402af2d0(self, 1, 1, 1);
    }

    void* result = nullptr;
    {
        VariantRaw0202 vlist[8];
        for (int i = 0; i < 8; ++i) {
            vlist[i].str.buf[0] = 0;
            vlist[i].str.ptr = vlist[i].str.buf;
            vlist[i].str.length = 0;
            vlist[i].type = 0;
            vlist[i].sig = nullptr;
        }
        VariantList0202Guard vg{vlist, &result};
        {
            std::uint8_t alloc0;
            CxxString name;
            sub_140075c40(&name, GB_GP(const char, 0x140c16126), &alloc0);  // "OnUpdate"
            Str0202Guard g{&name};
            std::uint8_t* fo = static_cast<std::uint8_t*>(
                sub_1405cff00(static_cast<std::uint8_t*>(focus) + 0x78, &name));
            sub_14008d190(GB_FIELD(void*, fo, 0x18), vlist);
        }
        {
            std::uint8_t alloc1, alloc2;
            CxxString comp_name;
            sub_140075c40(&comp_name, GB_GP(const char, 0x140c16179), &alloc1);  // "InputTextRender"
            Str0202Guard g1{&comp_name};
            std::uint8_t* comp = static_cast<std::uint8_t*>(sub_1405e98f0(focus, &comp_name));
            CxxString fn_name;
            sub_140075c40(&fn_name, GB_GP(const char, 0x140c16189), &alloc2);  // "CloseKeyboard"
            Str0202Guard g2{&fn_name};
            std::uint8_t* fo = static_cast<std::uint8_t*>(sub_1405cff00(comp + 0x40, &fn_name));
            sub_14008d190(GB_FIELD(void*, fo, 0x18), vlist);
        }
        sub_1405c3fb0(false);
    }  // ~vg: 8 Variant destructors, reverse order
    return result;
}

}  // namespace proton

GB_HOOK(0x1402b6b50, proton::sub_1402b6b50)
