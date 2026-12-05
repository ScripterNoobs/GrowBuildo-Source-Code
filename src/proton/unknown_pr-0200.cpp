// Batch pr-0200 (index 199): proton-sdk-engine function 0x1402b5330
// ("menus / HUD / GUI components").
//
//   0x1402b5330  Key handler of a GT dialog (self+0x1f8 = dialog entity
//                pointer holder).  key 27 (Escape): if an entity has native
//                UI focus (g_pGUIWithGUIFocus, read through the refptr at
//                0x140d09970) fire its "OnUpdate" and the "CloseKeyboard"
//                function of its "InputTextRender" component with an empty
//                VariantList, then SetIsUsingNativeUI(false); otherwise
//                optionally append "buttonClicked|button_cancel\n\n" to the
//                string at +0x410 and tail-call sub_1402af2d0(self,1,1,1).
//                key 13 (Enter, only when +0x2b8 == 0): when +0x48c is set and
//                the child "button_ok" exists under +0x248, fire the focus
//                "OnUpdate" (if any focus) and forward VariantList(6.0f,
//                vec2(0,0), 13u) to sub_1402acce0; otherwise tail-call
//                sub_140294e90(self).  key 8 (Backspace, only when +0x2b8 ==
//                0 and a focus exists): fire focus "OnUpdate", then forward
//                VariantList(6.0f, vec2(0,0), 8u) to sub_1402acce0.
//                Not an upstream Proton function; no RTTI name.
//
// Translated from the disassembly (rebuild-asm chunks/1402ab130.asm line 8665);
// Hex-Rays had 13 warnings and mislabelled the temporaries of the Enter path.
// Landing pads (strings disposed via sub_140acf650, Variants destroyed in
// reverse order, then _Unwind_Resume) are reproduced with RAII guards.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_inventory.hpp>

using gt::inventory::CxxString;

extern "C" void sub_140075c40(CxxString* dst, const char* s, void* alloc);  // std::string(const char*, alloc)
extern "C" void sub_140acf650(CxxString* s);                               // std::string::~string
extern "C" void sub_140622750(void* variant);                              // Variant::~Variant
extern "C" void* sub_1405cff00(void* db, CxxString* name);                 // VariantDB::GetFunction
extern "C" void sub_14008d190(void* sig, void* vlist);                     // signal<void(VariantList*)>::operator()
extern "C" void* sub_1405e98f0(void* entity, CxxString* name);             // Entity::GetComponentByName
extern "C" void* sub_1405e9310(void* entity, CxxString* name);             // Entity::GetEntityByName
extern "C" void sub_1405c3fb0(bool b);                                     // SetIsUsingNativeUI
extern "C" void sub_1400072b0(void* list, void* v0, void* v1, void* v2);   // VariantList(Variant, Variant, Variant)
extern "C" void sub_1402acce0(void* self, void* vlist);
extern "C" void sub_140294e90(void* self);
extern "C" void sub_1402af2d0(void* self, int a, int b, int c);
extern "C" std::uint8_t sub_140780b00(void* p);
extern "C" void* sub_140ad0ee0(void* str, const char* s);                  // std::string::append(const char*)

namespace proton {
namespace {

// Variant layout (0x48 bytes) as initialised inline by the original.
struct VariantRaw0200 {
    std::int32_t type;           // +0x00
    std::uint8_t unknown_4[0xc];
    std::uint8_t data[0x10];     // +0x10 value
    CxxString str;               // +0x20
    void* sig;                   // +0x40
};
static_assert(offsetof(VariantRaw0200, data) == 0x10);
static_assert(offsetof(VariantRaw0200, str) == 0x20);
static_assert(offsetof(VariantRaw0200, sig) == 0x40);
static_assert(sizeof(VariantRaw0200) == 0x48);

inline void InitVariant(VariantRaw0200& v, std::int32_t type) {
    v.str.ptr = v.str.buf;
    v.str.buf[0] = 0;
    v.str.length = 0;
    v.sig = nullptr;
    v.type = type;
}

inline void InitList(VariantRaw0200* l) {
    for (int i = 0; i < 8; ++i) InitVariant(l[i], 0);
}

inline void DestroyList(VariantRaw0200* l) {
    VariantRaw0200* p = l + 8;
    do {
        --p;
        sub_140622750(p);
    } while (p != l);
}

struct ListGuard {
    VariantRaw0200* l;
    bool armed = true;
    ~ListGuard() {
        if (armed) DestroyList(l);
    }
    void release() {
        armed = false;
        DestroyList(l);
    }
};

struct StrGuard {
    CxxString* s;
    bool armed = true;
    ~StrGuard() {
        if (armed) sub_140acf650(s);
    }
    void release() {
        armed = false;
        sub_140acf650(s);
    }
};

// Three by-value Variant temporaries of the VariantList ctor; destroyed in
// reverse order after the call (or on unwind).
struct TempsGuard {
    VariantRaw0200* a;
    VariantRaw0200* b;
    VariantRaw0200* c;
    bool armed = true;
    ~TempsGuard() {
        if (armed) Destroy();
    }
    void Destroy() {
        sub_140622750(c);
        sub_140622750(b);
        sub_140622750(a);
    }
    void release() {
        armed = false;
        Destroy();
    }
};

// Fires focus->GetFunction("OnUpdate")->sig(list).
void FireOnUpdate(std::uint8_t* focus, VariantRaw0200* list) {
    CxxString name;
    std::uint8_t alloc;
    sub_140075c40(&name, "OnUpdate", &alloc);
    StrGuard g{&name};
    std::uint8_t* fn = static_cast<std::uint8_t*>(sub_1405cff00(focus + 0x78, &name));
    sub_14008d190(GB_FIELD(void*, fn, 0x18), list);
}

// Builds VariantList(6.0f, vec2(0,0), key) into `out` (the caller then
// passes it to sub_1402acce0 and owns its destruction).
void BuildList(VariantRaw0200* out, std::uint32_t key) {
    VariantRaw0200 a, b, c;
    InitVariant(a, 1);
    GB_FIELD(std::uint32_t, &a, 0x10) = 0x40c00000u;  // 6.0f
    InitVariant(b, 3);
    GB_FIELD(std::uint64_t, &b, 0x10) = 0;          // vec2(0,0)
    InitVariant(c, 5);
    GB_FIELD(std::uint32_t, &c, 0x10) = key;
    {
        TempsGuard tg{&a, &b, &c};
        sub_1400072b0(out, &a, &b, &c);
        tg.release();
    }
}

}  // namespace

void DialogOnKey(std::uint8_t* self, int key) {
    void** holder = GB_FIELD(void**, self, 0x1f8);
    if (holder == nullptr || *holder == nullptr) return;

    if (key == 27) {
        std::uint8_t* focus = static_cast<std::uint8_t*>(**GB_G(void***, 0x140d09970));
        if (focus == nullptr) {
            if (sub_140780b00(self + 0x3f0) != 0)
                sub_140ad0ee0(self + 0x410, "buttonClicked|button_cancel\n\n");
            sub_1402af2d0(self, 1, 1, 1);
            return;
        }
        VariantRaw0200 list[8];
        InitList(list);
        ListGuard lg{list};
        FireOnUpdate(focus, list);
        {
            CxxString comp_name;
            std::uint8_t alloc1;
            sub_140075c40(&comp_name, "InputTextRender", &alloc1);
            StrGuard g1{&comp_name};
            std::uint8_t* comp = static_cast<std::uint8_t*>(sub_1405e98f0(focus, &comp_name));
            CxxString fn_name;
            std::uint8_t alloc2;
            sub_140075c40(&fn_name, "CloseKeyboard", &alloc2);
            StrGuard g2{&fn_name};
            std::uint8_t* fn = static_cast<std::uint8_t*>(sub_1405cff00(comp + 0x40, &fn_name));
            sub_14008d190(GB_FIELD(void*, fn, 0x18), list);
            g2.release();
            g1.release();
        }
        sub_1405c3fb0(false);
        lg.release();
        return;
    }

    if (GB_FIELD(void*, self, 0x2b8) != nullptr) return;

    if (key == 13) {
        if (GB_FIELD(std::uint8_t, self, 0x48c) == 0) {
            sub_140294e90(self);
            return;
        }
        void* parent = GB_FIELD(void*, self, 0x248);
        void* found;
        {
            CxxString name;
            std::uint8_t alloc;
            sub_140075c40(&name, "button_ok", &alloc);
            StrGuard g{&name};
            found = sub_1405e9310(parent, &name);
        }
        if (found == nullptr) {
            sub_140294e90(self);
            return;
        }
        std::uint8_t* focus = static_cast<std::uint8_t*>(**GB_G(void***, 0x140d09970));
        VariantRaw0200 list[8];
        if (focus != nullptr) {
            InitList(list);
            ListGuard lg{list};
            FireOnUpdate(focus, list);
            lg.release();
        }
        BuildList(list, 13);
        ListGuard lg2{list};
        sub_1402acce0(self, list);
        return;
    }

    if (key == 8) {
        std::uint8_t* focus = static_cast<std::uint8_t*>(**GB_G(void***, 0x140d09970));
        if (focus == nullptr) return;
        VariantRaw0200 list[8];
        InitList(list);
        ListGuard lg{list};
        FireOnUpdate(focus, list);
        VariantRaw0200 list2[8];
        BuildList(list2, 8);
        ListGuard lg2{list2};
        sub_1402acce0(self, list2);
        return;  // list2 then list destroyed
    }
}

}  // namespace proton

GB_HOOK(0x1402b5330, proton::DialogOnKey)
