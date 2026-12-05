// pr-0095 (batch 94): proton-sdk-engine, menus / HUD / GUI components.
//
// 0x140183450 (849 bytes): picks an entity pointer (self+0x298 when
//   self+0x288 is set, otherwise self+0xf8); if self+0x88 is set, the entity
//   is non-null and equals the global entity at 0x140ded888 (read through the
//   .refptr slot 0x140d09970), it builds an empty VariantList (8 Variants of
//   0x48 bytes, inlined constructors) and calls
//     GetFunction(ent+0x78, "OnUpdate")->sig_function(&vlist);
//     GetFunction(sub_140116440(ent)+0x40, "CloseKeyboard")->sig_function(&vlist);
//     sub_1405c3fb0(0);
//   then destroys the Variants last to first.  Same body as 0x14011b8d0
//   (pr-0066) with a different entity selection.  No RTTI for the enclosing
//   class; name kept as sub_<va>.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace {

// libstdc++ __cxx11::basic_string<char> layout (GCC 16).
struct RawStr {
    char* p;
    std::uint64_t len;
    union {
        char buf[16];
        std::uint64_t cap;
    };
};
static_assert(sizeof(RawStr) == 0x20, "std::string layout");

}  // namespace

extern "C" {
void sub_140acf650(RawStr* s);                         // string::_M_dispose (landing pad)
void sub_140af1ff0(void* p, std::uint64_t n);          // operator delete(void*, size_t)
void* sub_1405cff00(void* varDb, RawStr* name);        // VariantDB::GetFunction (map node)
void sub_14008d190(void* sig, void* variantList);      // FunctionObject signal call
void* sub_140116440(void* ent);
void sub_1405c3fb0(std::int32_t v);
void sub_140622750(void* variant);                     // Variant::~Variant
}

namespace proton {

namespace {

// Variant (0x48): +0x00 type (int32), +0x20 std::string, +0x40 signal ptr.
// The inlined constructor stores only these fields.
inline void VariantInit(unsigned char* v) {
    RawStr* s = reinterpret_cast<RawStr*>(v + 0x20);
    s->buf[0] = 0;
    s->p = s->buf;
    s->len = 0;
    *reinterpret_cast<std::int32_t*>(v) = 0;
    *reinterpret_cast<void**>(v + 0x40) = nullptr;
}

struct VariantList8 {
    alignas(16) unsigned char b[8 * 0x48];
    VariantList8() {
        for (int i = 0; i < 8; ++i) VariantInit(b + i * 0x48);
    }
    ~VariantList8() {
        unsigned char* v = b + 8 * 0x48;
        do {
            v -= 0x48;
            sub_140622750(v);
        } while (v != b);
    }
};

// Local std::string: freed inline on the normal path, by _M_dispose when
// unwinding (as the original landing pad does).
struct LocalStr {
    RawStr s;
    bool live = true;
    ~LocalStr() {
        if (live) sub_140acf650(&s);
    }
    void Release() {
        live = false;
        if (s.p != s.buf) sub_140af1ff0(s.p, s.cap + 1);
    }
};

inline void SetLit(RawStr* s, const char* lit, std::uint64_t n) {
    s->p = s->buf;
    for (std::uint64_t i = 0; i < n; ++i) s->buf[i] = lit[i];
    s->buf[n] = 0;
    s->len = n;
}

}  // namespace

void sub_140183450(void* self) {
    char* o = static_cast<char*>(self);
    char* ent;
    if (GB_FIELD(void*, o, 0x288) != nullptr)
        ent = GB_FIELD(char*, o, 0x298);
    else
        ent = GB_FIELD(char*, o, 0xf8);
    if (GB_FIELD(void*, o, 0x88) == nullptr || ent == nullptr) return;
    if (ent != *GB_G(char**, 0x140d09970)) return;

    VariantList8 vlist;
    {
        LocalStr name;
        SetLit(&name.s, "OnUpdate", 8);
        char* node = static_cast<char*>(sub_1405cff00(ent + 0x78, &name.s));
        sub_14008d190(GB_FIELD(void*, node, 0x18), vlist.b);
        name.Release();
    }
    char* mgr = static_cast<char*>(sub_140116440(ent));
    {
        LocalStr name;
        SetLit(&name.s, "CloseKeyboard", 13);
        char* node = static_cast<char*>(sub_1405cff00(mgr + 0x40, &name.s));
        sub_14008d190(GB_FIELD(void*, node, 0x18), vlist.b);
        name.Release();
    }
    sub_1405c3fb0(0);
}

}  // namespace proton

GB_HOOK(0x140183450, proton::sub_140183450)
