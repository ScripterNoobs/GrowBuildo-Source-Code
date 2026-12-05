// gt-0405 (batch index 404): 0x14065a8c0 .. 0x140664610.
//
// Native sprite model and presentation request parsing (test/verification
// harness presentation layer):
//   0x14065ef50  erase the sprite with key == id whose name matches
//   0x14065f1b0  erase every sprite whose name and scope match
//   0x14065f3b0  erase every sprite whose name matches
//   0x14065f5a0  sprite map _M_erase (subtree)
//   0x14065f690  release every sprite handle and clear the model
//   0x14065f880  count sprites by name (whole map when the name is empty)
//   0x14065f970  reject unknown presentation fields (field list)
//   0x14065fa40  reject unknown presentation fields (4-entry constprop)
//   0x14065fcc0  required presentation field lookup
//   0x14065fe40  "clip_rect" parser
//   0x140660080  bounded presentation string (std::string result)
//   0x140662c90  presentation clip name (<= 48 chars of [a-z0-9._-])
//   0x140662e50  "scope" field check against the runtime scope
//
// Translated from the disassembly (rebuild-asm chunk 14065a8c0.asm) with the
// ida-full Hex-Rays output as a guide. The reentrancy guard of the mutating
// model operations is a guard object: on reentry it sets the fault flag and
// throws std::logic_error before taking ownership; the cleanup pad of the
// guarded body resets the busy byte. Exception objects are freed when their
// constructor throws.
//
// Not converted here (see manifest): the large sprite model update/insert
// routines and the sprite/tween request parsers.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_404_types.hpp"

using namespace gt::testharness::b404;

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2120(std::uint64_t size);                              // __cxa_allocate_exception
void sub_140af2410(void* exc);                                        // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);  // __cxa_throw
void sub_140af1ff0(void* p, std::uint64_t size);                      // operator delete(void*, size_t)
void* sub_140aec260(void* node);                                      // _Rb_tree_increment
void* sub_140aec890(void* node, void* header);                        // _Rb_tree_rebalance_for_erase
void sub_140aa5ba0(void* self, const char* msg);                      // std::logic_error(const char*)
void sub_140aa5e20(void* self);                                       // ~logic_error
void sub_140ac6080(void* self, const char* msg);                      // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                                       // ~invalid_argument
void sub_140acf650(void* str);                                        // basic_string::_M_dispose
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // basic_string::_M_create
std::uint64_t sub_140a3ad40(const void* str, char c, std::uint64_t pos);    // basic_string::find(char, pos)
int memcmp(const void* a, const void* b, std::size_t n);              // import (thunk 0x1409e1468)
void* memcpy(void* dst, const void* src, std::size_t n);              // import (thunk 0x1409e1470)
std::size_t strlen(const char* s);                                    // import (thunk 0x1409e1260)

// original code
std::uint64_t sub_1406474b0(void* backend, void* name, std::uint64_t handle);
std::uint64_t sub_140645fe0(void* backend, void* name, std::uint64_t handle);
void sub_140493710(int ok, const char* what);               // presentation check (throws when !ok)
double sub_140651c80(const void* value);                    // presentation number -> double
char* sub_140666100(void* map, const char* key, std::uint64_t len);  // map<string, Value>::find
void sub_14065f5a0(u8* node);
void sub_14065fa40(void* map, const FieldNameList* names);
void* sub_14065fcc0(void* map, const char* key);
}

namespace {

template <class T>
inline T& F(const void* p, std::uintptr_t off) {
    return GB_FIELD(T, p, off);
}

// Frees an allocated exception if its constructor throws (cleanup pad).
struct ExcFreeGuard {
    void* e;
    ~ExcFreeGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

// Disposes a constructed std::string result while an exception unwinds.
struct StrDisposeGuard {
    void* s;
    ~StrDisposeGuard() { sub_140acf650(s); }
};

[[noreturn]] void ThrowLogicError(const char* msg) {
    void* ex = sub_140af2120(0x10);
    {
        ExcFreeGuard g{ex};
        sub_140aa5ba0(ex, msg);
        g.e = nullptr;
    }
    sub_140af2760(ex, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

[[noreturn]] void ThrowInvalidArgument(const char* msg) {
    void* ex = sub_140af2120(0x10);
    {
        ExcFreeGuard g{ex};
        sub_140ac6080(ex, msg);
        g.e = nullptr;
    }
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// Reentrancy guard of the mutating sprite model operations.
struct ModelGuard {
    u8* m;
    explicit ModelGuard(u8* model) : m(model) {
        if (m[0x88] != 0) {
            m[0x89] = 1;
            ThrowLogicError("sprite model is not reentrant");
        }
        F<u16>(m, 0x88) = 1;  // busy = 1, reentered = 0
    }
    ~ModelGuard() { m[0x88] = 0; }
};

inline void FreeStr(u8* s) {  // ~std::string at s
    char* d = F<char*>(s, 0);
    if (d != reinterpret_cast<char*>(s + 0x10)) sub_140af1ff0(d, F<u64>(s, 0x10) + 1);
}

// Destroys a sprite node (std::string members in reverse order) and frees it.
inline void DestroyNode(u8* n) {
    FreeStr(n + 0x1b8);
    FreeStr(n + 0x158);
    FreeStr(n + 0x138);
    FreeStr(n + 0x88);
    FreeStr(n + 0x50);
    sub_140af1ff0(n, 0x1f0);
}

inline void ReleaseHandle(u8* model, u8* node) {
    u64 h = F<u64>(node, 0x130);
    if (h != 0) {
        if (F<i32>(node, 0x70) != 0)
            sub_1406474b0(F<void*>(model, 0), node + 0x50, h);
        else
            sub_140645fe0(F<void*>(model, 0), node + 0x50, h);
        F<u64>(node, 0x130) = 0;
    }
}

inline bool NameEquals(const u8* node, const RawStr* name) {
    u64 n = F<u64>(node, 0x58);
    return n == name->len && (n == 0 || memcmp(F<char*>(node, 0x50), name->ptr, n) == 0);
}

// Field name matches one of the entries (first length match then memcmp, in order).
inline bool FieldListed(const FieldName* first, const FieldName* last, const char* key, u64 len) {
    for (const FieldName* e = first; e != last; ++e) {
        if (len == e->len && (len == 0 || memcmp(e->ptr, key, len) == 0)) return true;
    }
    return false;
}

// Builds the std::string result of a validated presentation string value.
inline void CopyValueString(RawStr* out, const RawStr* src, u64 npos_result) {
    u64 len = src->len;
    out->ptr = out->buf;
    const char* s = src->ptr;
    if (len <= 0xf) {
        if (len != 0)
            memcpy(out->buf, s, len + 1);
        else
            out->buf[0] = s[0];
        out->len = len;
        return;
    }
    char* p = sub_140ad2550(out, &len, 0);
    out->ptr = p;
    out->cap = len;
    if (len == 0) {
        p[0] = s[0];
        out->len = len;
        return;
    }
    if (len + 1 != 0) {
        memcpy(p, s, len + 1);
        out->len = len;
        return;
    }
    out->len = npos_result;  // unreachable: _M_create cannot return SIZE_MAX
}

}  // namespace

namespace gt::testharness {

// 0x14065ef50
u64 SpriteModel_EraseById(u8** holder, const RawStr* name, u64 id) {
    u8* m = *holder;
    ModelGuard guard(m);
    u8* header = m + 0x48;
    u8* x = F<u8*>(m, 0x50);
    if (x == nullptr) return 0;
    u8* y = header;
    while (x != nullptr) {
        if (F<u64>(x, 0x20) < id) {
            x = F<u8*>(x, 0x18);
        } else {
            y = x;
            x = F<u8*>(x, 0x10);
        }
    }
    if (header == y) return 0;
    if (id < F<u64>(y, 0x20)) return 0;
    if (!NameEquals(y, name)) return 0;
    ReleaseHandle(m, y);
    u8* n = static_cast<u8*>(sub_140aec890(y, header));
    DestroyNode(n);
    F<u64>(m, 0x68) -= 1;
    return 1;
}

// 0x14065f1b0
void SpriteModel_EraseByNameScope(u8** holder, const RawStr* name, u64 scope) {
    u8* m = *holder;
    ModelGuard guard(m);
    u8* header = m + 0x48;
    u8* it = F<u8*>(m, 0x58);
    while (it != header) {
        if (!(NameEquals(it, name) && F<u64>(it, 0x30) == scope)) {
            it = static_cast<u8*>(sub_140aec260(it));
            continue;
        }
        ReleaseHandle(m, it);
        u8* next = static_cast<u8*>(sub_140aec260(it));
        u8* n = static_cast<u8*>(sub_140aec890(it, header));
        DestroyNode(n);
        it = next;
        F<u64>(m, 0x68) -= 1;
    }
}

// 0x14065f3b0
void SpriteModel_EraseByName(u8** holder, const RawStr* name) {
    u8* m = *holder;
    ModelGuard guard(m);
    u8* header = m + 0x48;
    u8* it = F<u8*>(m, 0x58);
    while (it != header) {
        if (!NameEquals(it, name)) {
            it = static_cast<u8*>(sub_140aec260(it));
            continue;
        }
        ReleaseHandle(m, it);
        u8* next = static_cast<u8*>(sub_140aec260(it));
        u8* n = static_cast<u8*>(sub_140aec890(it, header));
        DestroyNode(n);
        it = next;
        F<u64>(m, 0x68) -= 1;
    }
}

// 0x14065f5a0  std::_Rb_tree<u64, SpriteEntry>::_M_erase
void SpriteMap_Erase(u8* x) {
    while (x != nullptr) {
        sub_14065f5a0(F<u8*>(x, 0x18));
        u8* left = F<u8*>(x, 0x10);
        DestroyNode(x);
        x = left;
    }
}

// 0x14065f690
void SpriteModel_Clear(u8** holder) {
    u8* m = *holder;
    ModelGuard guard(m);
    u8* header = m + 0x48;
    for (u8* it = F<u8*>(m, 0x58); header != it; it = static_cast<u8*>(sub_140aec260(it))) {
        ReleaseHandle(m, it);
    }
    u8* x = F<u8*>(m, 0x50);
    while (x != nullptr) {
        sub_14065f5a0(F<u8*>(x, 0x18));
        u8* left = F<u8*>(x, 0x10);
        DestroyNode(x);
        x = left;
    }
    F<u8*>(m, 0x50) = nullptr;
    F<u8*>(m, 0x58) = header;
    F<u8*>(m, 0x60) = header;
    m[0x88] = 0;
    F<u64>(m, 0x68) = 0;
    F<u64>(m, 0x70) = 0;
    F<u64>(m, 0x78) = 0;
    F<u64>(m, 0x80) = 0;
}

// 0x14065f880
u64 SpriteModel_CountByName(u8** holder, const RawStr* name) {
    u8* m = *holder;
    if (m[0x88] != 0) {
        m[0x89] = 1;
        ThrowLogicError("sprite model is not reentrant");
    }
    u64 len = name->len;
    if (len == 0) return F<u64>(m, 0x68);
    u8* header = m + 0x48;
    u8* it = F<u8*>(m, 0x58);
    if (header == it) return 0;
    u64 count = 0;
    do {
        if (len == F<u64>(it, 0x58)) count += memcmp(F<char*>(it, 0x50), name->ptr, len) == 0 ? 1 : 0;
        it = static_cast<u8*>(sub_140aec260(it));
    } while (header != it);
    return count;
}

// 0x14065f970
void Presentation_RejectUnknownFields(u8* map, const FieldNameList* names) {
    u8* header = map + 0x08;
    const FieldName* first = names->items;
    const FieldName* last = first + names->count;
    for (u8* it = F<u8*>(map, 0x18); header != it; it = static_cast<u8*>(sub_140aec260(it))) {
        if (!FieldListed(first, last, F<char*>(it, 0x20), F<u64>(it, 0x28)))
            ThrowInvalidArgument("unknown presentation field");
    }
}

// 0x14065fa40  (constprop: exactly four allowed names)
void Presentation_RejectUnknownFields4(u8* map, const FieldNameList* names) {
    u8* header = map + 0x08;
    for (u8* it = F<u8*>(map, 0x18); it != header; it = static_cast<u8*>(sub_140aec260(it))) {
        const FieldName* first = names->items;
        if (!FieldListed(first, first + 4, F<char*>(it, 0x20), F<u64>(it, 0x28)))
            ThrowInvalidArgument("unknown presentation field");
    }
}

// 0x14065fcc0
u8* Presentation_RequiredField(u8* map, const char* key) {
    RawStr tmp;
    tmp.ptr = tmp.buf;
    u64 n = strlen(key);
    u64 cap = n;
    char* found;
    if (n > 0xf) {
        char* p = sub_140ad2550(&tmp, &cap, 0);
        tmp.ptr = p;
        tmp.cap = cap;
        memcpy(p, key, n);
    } else if (n == 1) {
        tmp.buf[1] = 0;
        tmp.buf[0] = key[0];
        tmp.len = 1;
        found = sub_140666100(map, tmp.buf, 1);
        goto check;
    } else if (n == 0) {
        tmp.buf[0] = 0;
        tmp.len = 0;
        found = sub_140666100(map, tmp.buf, 0);
        goto check;
    } else {
        memcpy(tmp.buf, key, n);
    }
    {
        u64 len = cap;
        tmp.ptr[len] = 0;
        char* p = tmp.ptr;
        tmp.len = len;
        found = sub_140666100(map, p, len);
        if (p != tmp.buf) sub_140af1ff0(p, tmp.cap + 1);
    }
check:
    if (found == reinterpret_cast<char*>(map + 0x08)) ThrowInvalidArgument("missing presentation field");
    return reinterpret_cast<u8*>(found) + 0x40;
}

// 0x14065fe40
ClipRect* Presentation_ParseClipRect(ClipRect* out, u8* value) {
    u8 kind = value[0x30];
    if (kind == 1) {
        sub_140493710(static_cast<u8>(value[0] ^ 1), "clip_rect accepts false or a rectangle");
        out->enabled = 0;
        out->x = 0.0;
        out->y = 0.0;
        out->width = 1.0;
        out->height = 1.0;
        return out;
    }
    u8* obj = (kind == 6) ? value : nullptr;
    sub_140493710(kind == 6, "presentation request must be an object");
    FieldName names[4] = {{1, "x"}, {1, "y"}, {5, "width"}, {6, "height"}};
    FieldNameList list{names, 4};
    sub_14065fa40(obj, &list);
    double x = sub_140651c80(sub_14065fcc0(obj, "x"));
    double y = sub_140651c80(sub_14065fcc0(obj, "y"));
    double w = sub_140651c80(sub_14065fcc0(obj, "width"));
    double h = sub_140651c80(sub_14065fcc0(obj, "height"));
    bool ok = x >= 0.0 && y >= 0.0 && w > 0.0 && h > 0.0 && w <= 1.0 && h <= 1.0 && 1.0 - w >= x &&
              1.0 - h >= y;
    sub_140493710(ok, "presentation clip rectangle must fit viewport");
    out->enabled = 1;
    out->x = x;
    out->y = y;
    out->width = w;
    out->height = h;
    return out;
}

// 0x140660080
RawStr* Presentation_BoundedString(RawStr* out, const RawStr* value, u64 max_len) {
    u64 npos_result = 0;
    if (F<u8>(value, 0x30) != 4 || value->len == 0 || max_len < value->len ||
        (npos_result = sub_140a3ad40(value, 0, 0)) != static_cast<u64>(-1))
        ThrowInvalidArgument("presentation string type/length invalid");
    CopyValueString(out, value, npos_result);
    return out;
}

// 0x140662c90
RawStr* Presentation_ClipName(RawStr* out, const RawStr* value) {
    u64 npos_result = 0;
    if (F<u8>(value, 0x30) != 4 || value->len == 0 || value->len > 0x30 ||
        (npos_result = sub_140a3ad40(value, 0, 0)) != static_cast<u64>(-1))
        ThrowInvalidArgument("presentation string type/length invalid");
    CopyValueString(out, value, npos_result);
    if (out->len == static_cast<u64>(-1)) return out;  // unreachable (see CopyValueString)
    char* p = out->ptr;
    char* end = p + out->len;
    constexpr u64 kMask = 0x4000000001ffbULL;  // '-', '.', '0'-'9', '_' relative to '-'
    for (; end != p; ++p) {
        signed char c = static_cast<signed char>(*p);
        bool ok;
        if (c <= 0x5f)
            ok = c > 0x2c && ((kMask >> ((static_cast<u32>(static_cast<u8>(c)) - 0x2d) & 63)) & 1) != 0;
        else
            ok = static_cast<u8>(c - 0x61) <= 0x19;
        if (!ok) {
            StrDisposeGuard g{out};
            ThrowInvalidArgument("presentation clip name invalid");
        }
    }
    return out;
}

// 0x140662e50
u64 Presentation_CheckScope(u8* map, i64 scope) {
    if (scope < 0) ThrowInvalidArgument("presentation scope invalid");
    char key[8] = {'s', 'c', 'o', 'p', 'e', 0};
    char* node = sub_140666100(map, key, 5);
    if (node == reinterpret_cast<char*>(map + 0x08)) return reinterpret_cast<u64>(node);
    if (F<u8>(node, 0x70) != 2 || F<i64>(node, 0x40) < 0)
        ThrowInvalidArgument("presentation integer type/range invalid");
    i64 v = F<i64>(node, 0x40);
    if (v != scope) ThrowInvalidArgument("presentation scope differs from runtime scope");
    return static_cast<u64>(v);
}

}  // namespace gt::testharness

GB_HOOK(0x14065ef50, gt::testharness::SpriteModel_EraseById)
GB_HOOK(0x14065f1b0, gt::testharness::SpriteModel_EraseByNameScope)
GB_HOOK(0x14065f3b0, gt::testharness::SpriteModel_EraseByName)
GB_HOOK(0x14065f5a0, gt::testharness::SpriteMap_Erase)
GB_HOOK(0x14065f690, gt::testharness::SpriteModel_Clear)
GB_HOOK(0x14065f880, gt::testharness::SpriteModel_CountByName)
GB_HOOK(0x14065f970, gt::testharness::Presentation_RejectUnknownFields)
GB_HOOK(0x14065fa40, gt::testharness::Presentation_RejectUnknownFields4)
GB_HOOK(0x14065fcc0, gt::testharness::Presentation_RequiredField)
GB_HOOK(0x14065fe40, gt::testharness::Presentation_ParseClipRect)
GB_HOOK(0x140660080, gt::testharness::Presentation_BoundedString)
GB_HOOK(0x140662c90, gt::testharness::Presentation_ClipName)
GB_HOOK(0x140662e50, gt::testharness::Presentation_CheckScope)
