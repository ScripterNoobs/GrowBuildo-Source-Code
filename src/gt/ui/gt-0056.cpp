// Batch gt-0056 (work/batches.json index 55): gt-app functions
// 0x1400f9450..0x1400fa227 ("menus / HUD / GUI components").
// Translated from the original disassembly (rebuild-asm/text/chunks/1400efb90.asm)
// with the ida-full Hex-Rays output as a guide.
//
//   0x1400f9450  refresh when the entity at +0x168 is set and +0x178, +0x51c,
//                +0x500 are clear: sub_140103f10, sub_1405f1340(entity),
//                then sub_1401098f0(self, !sub_140101df0(self).empty()).
//   0x1400f9500, 0x1400f9e70  (identical code) build
//                VariantList(Variant(vec2(0,0))) and call
//                sub_1405ec2b0(entity, "OnRender", &list, "pos2d").
//   0x1400f98c0  clears +0x73 of the owner, then for a non-null entity builds
//                VariantList(Variant(1.0f), Variant(vec2(-9999,-9999)), Variant(0u))
//                and calls sub_1405ec030(entity, "OnInput", &list, "pos2d");
//                afterwards resets two touch-slot fields of GetApp()+0x9b8.
//
// Proton Variant is 0x48 bytes: type, m_pVoid, 16 bytes m_var, std::string,
// onChanged signal pointer.  The VariantList here holds 8 Variants (0x240 bytes).
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace {

using u8 = std::uint8_t;
using u64 = std::uint64_t;

struct RawString {                // std::__cxx11::string
    char* ptr;
    u64 len;
    union {
        u64 cap;
        char buf[16];
    };
};
static_assert(sizeof(RawString) == 0x20);

struct VariantRaw {               // proton Variant
    std::int32_t type;            // +0x00
    u8 unknown_4[4];
    void* pvoid;                  // +0x08
    u8 data[16];                  // +0x10  m_var
    RawString str;                // +0x20
    void* sig;                    // +0x40  onChanged signal
};
static_assert(offsetof(VariantRaw, pvoid) == 0x08);
static_assert(offsetof(VariantRaw, data) == 0x10);
static_assert(offsetof(VariantRaw, str) == 0x20);
static_assert(offsetof(VariantRaw, sig) == 0x40);
static_assert(sizeof(VariantRaw) == 0x48);

}  // namespace

extern "C" {
void sub_140af1ff0(void* p, u64 size);              // operator delete(void*, size_t)
void sub_140acf650(void* str);                      // string::_M_dispose
void sub_140ad2440(void* dst, const void* src);     // string::_M_assign
void sub_140622750(void* variant);                  // Variant::~Variant
void sub_140088ca0(void* sig, void* variant);       // onChanged(variant)
void sub_140103f10(void* self, void* entity);
void sub_1405f1340(void* entity);
RawString* sub_140101df0(RawString* out, void* self);
void sub_1401098f0(void* self, bool flag);
void sub_1405ec2b0(void* entity, RawString* name, VariantRaw* list, RawString* var);
void sub_1405ec030(void* entity, RawString* name, VariantRaw* list, RawString* var);
char* sub_140008d50();                              // GetApp()
}

namespace {

inline void InitEmptyString(RawString& s) {
    s.ptr = s.buf;
    s.buf[0] = 0;
    s.len = 0;
}

inline void InitString(RawString& s, const char* text, u64 n) {
    s.ptr = s.buf;
    std::memcpy(s.buf, text, n + 1);
    s.len = n;
}

// Inlined std::string destructor (normal path).
inline void DestroyStringInline(RawString& s) {
    if (s.ptr != s.buf) sub_140af1ff0(s.ptr, s.cap + 1);
}

// Variant::operator= as inlined: type, pVoid, m_var, string assign, onChanged.
inline void AssignVariant(VariantRaw* dst, const VariantRaw* src) {
    dst->type = src->type;
    dst->pvoid = src->pvoid;
    std::memcpy(dst->data, src->data, 16);
    sub_140ad2440(&dst->str, &src->str);
    char* sig = static_cast<char*>(dst->sig);
    if (sig != nullptr) sub_140088ca0(GB_FIELD(void*, sig, 8), dst);
}

inline void InitList(VariantRaw* list) {
    for (int j = 0; j < 8; ++j) {
        InitEmptyString(list[j].str);
        list[j].sig = nullptr;
        if (j != 0) list[j].type = 0;
    }
}

struct ListGuard {                 // ~VariantList: destroys the 8 Variants backwards
    VariantRaw* l;
    ~ListGuard() {
        for (int j = 7; j >= 0; --j) sub_140622750(&l[j]);
    }
};

struct StringGuard {               // landing pad: string::_M_dispose
    RawString* s;
    bool armed;
    ~StringGuard() {
        if (armed) sub_140acf650(s);
    }
};

struct TempGuard {                 // landing pad: ~Variant of a temporary
    VariantRaw* t;
    bool armed;
    ~TempGuard() {
        if (armed) sub_140622750(t);
    }
};

struct TempsGuard {                // landing pad: ~Variant of three temporaries (c, b, a)
    VariantRaw* a;
    VariantRaw* b;
    VariantRaw* c;
    bool armed;
    ~TempsGuard() {
        if (armed) {
            sub_140622750(c);
            sub_140622750(b);
            sub_140622750(a);
        }
    }
};

// Shared body of 0x1400f9500 and 0x1400f9e70.
void SendOnRenderPos2d(void* entity) {
    VariantRaw temp;               // Variant(vec2(0,0)); pVoid / upper m_var uninitialised
    VariantRaw list[8];
    InitEmptyString(temp.str);
    temp.sig = nullptr;
    temp.type = 3;
    std::memset(temp.data, 0, 8);
    InitList(list);

    TempGuard tg{&temp, true};
    ListGuard lg{list};
    list[0].type = 3;
    list[0].pvoid = temp.pvoid;
    std::memcpy(list[0].data, temp.data, 16);
    sub_140ad2440(&list[0].str, &temp.str);
    if (list[0].sig != nullptr) sub_140088ca0(GB_FIELD(void*, list[0].sig, 8), &list[0]);
    tg.armed = false;
    sub_140622750(&temp);

    RawString var;
    RawString name;
    InitString(var, "pos2d", 5);
    InitString(name, "OnRender", 8);
    {
        StringGuard gv{&var, true};
        StringGuard gn{&name, true};
        sub_1405ec2b0(entity, &name, list, &var);
        gn.armed = false;
        gv.armed = false;
    }
    DestroyStringInline(name);
    DestroyStringInline(var);
}

}  // namespace

namespace gt::ui {

// 0x1400f9450
void sub_1400f9450(char* self) {
    void* entity = GB_FIELD(void*, self, 0x168);
    if (entity == nullptr) return;
    if (GB_FIELD(void*, self, 0x178) != nullptr) return;
    if (GB_FIELD(u8, self, 0x51c) != 0) return;
    if (GB_FIELD(void*, self, 0x500) != nullptr) return;
    sub_140103f10(self, entity);
    sub_1405f1340(GB_FIELD(void*, self, 0x168));
    RawString s;
    sub_140101df0(&s, self);
    {
        StringGuard g{&s, true};
        sub_1401098f0(self, s.len != 0);
        g.armed = false;
    }
    DestroyStringInline(s);
}

// 0x1400f9500
void sub_1400f9500(void* entity) {
    if (entity == nullptr) return;
    SendOnRenderPos2d(entity);
}

// 0x1400f9e70 (same code as 0x1400f9500)
void sub_1400f9e70(void* entity) {
    if (entity == nullptr) return;
    SendOnRenderPos2d(entity);
}

// 0x1400f98c0
void sub_1400f98c0(char* self, void* entity) {
    GB_FIELD(u8, self, 0x73) = 0;
    if (entity == nullptr) return;

    VariantRaw t0, t1, t2;
    VariantRaw list[8];
    InitEmptyString(t0.str);
    t0.sig = nullptr;
    t0.type = 1;
    GB_FIELD(std::uint32_t, &t0, 0x10) = 0x3f800000u;      // 1.0f
    InitEmptyString(t1.str);
    t1.sig = nullptr;
    t1.type = 3;
    GB_FIELD(u64, &t1, 0x10) = 0xc61c4000c61c4000ull;      // vec2(-9999,-9999)
    InitEmptyString(t2.str);
    t2.sig = nullptr;
    t2.type = 5;
    GB_FIELD(std::uint32_t, &t2, 0x10) = 0;                // 0u
    InitList(list);

    TempsGuard tg{&t0, &t1, &t2, true};
    ListGuard lg{list};
    list[0].type = 1;
    list[0].pvoid = t0.pvoid;
    std::memcpy(list[0].data, t0.data, 16);
    sub_140ad2440(&list[0].str, &t0.str);
    if (list[0].sig != nullptr) sub_140088ca0(GB_FIELD(void*, list[0].sig, 8), &list[0]);
    AssignVariant(&list[1], &t1);
    AssignVariant(&list[2], &t2);
    tg.armed = false;
    sub_140622750(&t2);
    sub_140622750(&t1);
    sub_140622750(&t0);

    RawString var;
    RawString name;
    InitString(var, "pos2d", 5);
    InitString(name, "OnInput", 7);
    {
        StringGuard gv{&var, true};
        StringGuard gn{&name, true};
        sub_1405ec030(entity, &name, list, &var);
        gn.armed = false;
        gv.armed = false;
    }
    DestroyStringInline(name);
    DestroyStringInline(var);

    char* touch = GB_FIELD(char*, sub_140008d50(), 0x9b8);
    GB_FIELD(u64, touch, 0x18) = 0;
    GB_FIELD(u8, touch, 0) = 0;
    touch = GB_FIELD(char*, sub_140008d50(), 0x9b8);
    GB_FIELD(u8, touch, 1) = 0;
    GB_FIELD(u64, touch, 0x20) = 0;
}

}  // namespace gt::ui

GB_HOOK(0x1400f9450, gt::ui::sub_1400f9450)
GB_HOOK(0x1400f9500, gt::ui::sub_1400f9500)
GB_HOOK(0x1400f98c0, gt::ui::sub_1400f98c0)
GB_HOOK(0x1400f9e70, gt::ui::sub_1400f9e70)
