// Batch gt-0438 (index 437), avatar part: costume helpers at
// 0x140729540, 0x140729580, 0x1407298a0.
// Translated from text/chunks/14071eae0.asm (lines 9607..10014) and the
// ida-full Hex-Rays output.  The exception thrown here is the type whose
// typeinfo pointer is stored at 0x140d06aa0 (std::invalid_argument per
// Hex-Rays), destructor 0x140ac61e0.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_inventory.hpp>

#include "../../include_pending/batch_437_types.hpp"

extern "C" {
void* sub_140af2120(std::uint64_t size);                              // __cxa_allocate_exception
void sub_140af2410(void* e);                                          // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);       // __cxa_throw
void sub_140ac61e0(void* e);                                          // exception dtor
void sub_140ac60b0(void* exc, const void* what);                      // ctor(const std::string&)
void sub_140ac6080(void* self, const char* msg);                      // ctor(const char*)
void sub_140085a30(void* out, const char* lhs, const void* rhs);      // operator+(const char*, const string&)
void sub_140acf650(void* str);                                        // string::~string
void* sub_140aec260(void* node);                                      // _Rb_tree_increment
std::uint64_t sub_140a3ad40(const void* s, char c, std::uint64_t pos);  // string::find(char, pos)
int sub_1409e1468(const void* a, const void* b, std::uint64_t n) __asm__("memcmp");  // memcmp import thunk
void sub_140728b60(void* a1, void* first, void* second, void* v16, void* a4v, void* a5);
}

namespace gt::avatar {
namespace {

using gt::inventory::CxxString;
using gt::b437::LenPtr;

struct ExcGuard {
    void* e;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(e);
    }
};

struct StrGuard {
    CxxString s;
    ~StrGuard() { sub_140acf650(&s); }
};

// throw <type at 0x140d06aa0>(lhs + rhs)
[[noreturn]] void ThrowConcat(const char* lhs, const void* rhs) {
    ExcGuard g{sub_140af2120(16), true};
    {
        StrGuard msg;
        sub_140085a30(&msg.s, lhs, rhs);
        sub_140ac60b0(g.e, &msg.s);
    }
    g.armed = false;
    sub_140af2760(g.e, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// Linear search (the original unrolls it 4x): first element whose length
// equals `len` and (len == 0 or memcmp(elem.ptr, data, len) == 0).
inline const LenPtr* FindLenPtr(const LenPtr* b, const LenPtr* e, const char* data, std::uint64_t len) {
    const LenPtr* p = b;
    if (len != 0) {
        for (; p != e; ++p) {
            if (p->len == len && sub_1409e1468(p->ptr, data, len) == 0) break;
        }
    } else {
        for (; p != e; ++p) {
            if (p->len == 0) break;
        }
    }
    return p;
}

}  // namespace

// 0x140729540: forwards to 0x140728b60 with (begin, begin + 16) of *a2, a
// stack copy of the 16 bytes at a3, *a4 and a5; returns a1.
void* sub_140729540(void* a1, void** a2, const gt::b437::Opaque16* a3, void** a4, void* a5) {
    char* first = static_cast<char*>(*a2);
    gt::b437::Opaque16 copy = *a3;
    sub_140728b60(a1, first, first + 0x10, &copy, *a4, a5);
    return a1;
}

// 0x140729580: every key of the std::map<std::string, ...> at `map` (header
// +0x08, leftmost +0x18, node key string at +0x20) must appear in `fields`;
// otherwise throws "unknown costume field: " + key.
void ValidateCostumeFields(char* map, const gt::b437::LenPtrSpan* fields) {
    char* node = GB_FIELD(char*, map, 0x18);
    const LenPtr* b = fields->data;
    char* header = map + 0x8;
    if (header == node) return;
    const LenPtr* e = b + fields->count;
    for (;;) {
        if (e == b) ThrowConcat(GB_GP(const char, 0x140ca0541), node + 0x20);  // "unknown costume field: "
        const CxxString* key = reinterpret_cast<const CxxString*>(node + 0x20);
        const LenPtr* hit = FindLenPtr(b, e, key->ptr, key->length);
        if (e == hit) ThrowConcat(GB_GP(const char, 0x140ca0541), node + 0x20);
        node = static_cast<char*>(sub_140aec260(node));
        if (header == node) return;
    }
}

// 0x1407298a0: index of a costume anchor name.  `name` is a std::string
// followed by a type byte at +0x30 that must be 4; 1..48 chars, no NUL.
std::int64_t CostumeAnchorIndex(CxxString* name) {
    LenPtr table[8];
    table[0].len = 5; table[0].ptr = GB_GP(const char, 0x140ca0559);  // "torso"
    table[1].len = 8; table[1].ptr = GB_GP(const char, 0x140ca03ef);  // "back_arm"
    table[2].len = 9; table[2].ptr = GB_GP(const char, 0x140ca0427);  // "front_arm"
    table[3].len = 8; table[3].ptr = GB_GP(const char, 0x140ca041e);  // "back_leg"
    table[4].len = 9; table[4].ptr = GB_GP(const char, 0x140ca0414);  // "front_leg"
    table[5].len = 9; table[5].ptr = GB_GP(const char, 0x140ca055f);  // "face_item"
    table[6].len = 9; table[6].ptr = GB_GP(const char, 0x140ca0569);  // "held_item"
    table[7].len = 4; table[7].ptr = GB_GP(const char, 0x140ca0573);  // "head"
    std::uint64_t n;
    if (GB_FIELD(std::uint8_t, name, 0x30) != 4 || (n = name->length) == 0 || n > 0x30 ||
        sub_140a3ad40(name, 0, 0) != static_cast<std::uint64_t>(-1)) {
        ExcGuard g{sub_140af2120(16), true};
        sub_140ac6080(g.e, GB_GP(const char, 0x140ca0578));  // "invalid costume name"
        g.armed = false;
        sub_140af2760(g.e, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
    }
    std::uint64_t len = name->length;
    const LenPtr* hit = FindLenPtr(table, table + 8, name->ptr, len);
    if (hit == table + 8) ThrowConcat(GB_GP(const char, 0x140ca058d), name);  // "unknown costume anchor: "
    return (reinterpret_cast<const char*>(hit) - reinterpret_cast<const char*>(table)) >> 4;
}

}  // namespace gt::avatar

GB_HOOK(0x140729540, gt::avatar::sub_140729540)
GB_HOOK(0x140729580, gt::avatar::ValidateCostumeFields)
GB_HOOK(0x1407298a0, gt::avatar::CostumeAnchorIndex)
