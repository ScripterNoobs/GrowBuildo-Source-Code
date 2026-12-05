// pr-0066 (batch 65): proton-sdk-engine, menus / HUD / GUI components.
//
// 0x14011b8d0 (833 bytes): if self+0x38 is set and one of the entity pointers
//   at self+0x40/+0x50/+0x58/+0x60 equals the global entity at 0x140ded888
//   (read through the .refptr slot 0x140d09970), it builds an empty
//   VariantList (8 Variants of 0x48 bytes, inlined constructors) and calls
//     GetFunction(ent+0x78, "OnUpdate")->sig_function(&vlist);
//     GetFunction(sub_140116440(ent)+0x40, "CloseKeyboard")->sig_function(&vlist);
//     sub_1405c3fb0(0);
//   then destroys the Variants last to first.  No upstream Proton match for the
//   enclosing class (no RTTI); name kept as sub_<va>.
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
void sub_140acf650(RawStr* s);                         // string::_M_dispose (landing pads)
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
// Inlined constructor stores only these fields.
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

void sub_14011b8d0(void* self) {
    char* o = static_cast<char*>(self);
    if (GB_FIELD(void*, o, 0x38) == nullptr) return;
    void* ent = *GB_G(void**, 0x140d09970);
    if (GB_FIELD(void*, o, 0x40) != ent && GB_FIELD(void*, o, 0x50) != ent &&
        GB_FIELD(void*, o, 0x58) != ent && GB_FIELD(void*, o, 0x60) != ent)
        return;

    VariantList8 vlist;
    {
        LocalStr name;
        SetLit(&name.s, "OnUpdate", 8);
        char* node = static_cast<char*>(sub_1405cff00(static_cast<char*>(ent) + 0x78, &name.s));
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

GB_HOOK(0x14011b8d0, proton::sub_14011b8d0)
