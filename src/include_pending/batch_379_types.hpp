// Batch 379 (pr-0380) pending types and inline helpers: Proton Entity,
// EntityComponent and EntityUtils (shared/Entity/*.cpp) as laid out in the
// original image.  Layouts are proven by the code of this batch (offsets used
// by the original instructions); unknown gaps stay opaque.
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

extern "C" {
void* sub_140af2030(std::uint64_t n);                                   // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t n);                           // operator delete(void*, size_t)
void sub_140acf650(gt::enet::RawString* s);                             // basic_string::_M_dispose
void sub_140075c40(gt::enet::RawString* s, const char* lit, void* alloc);  // basic_string(const char*)
void sub_140ad2440(gt::enet::RawString* dst, const gt::enet::RawString* src);  // basic_string::_M_assign
char* sub_140ad2550(gt::enet::RawString* s, std::uint64_t* cap, std::uint64_t old_cap);  // _M_create
void sub_140088ca0(void* sig_impl, void* variant);                      // Variant onChanged signal call
void sub_140622750(void* variant);                                      // Variant::~Variant
void* sub_1405cfad0(void* db, gt::enet::RawString* name);                // VariantDB::GetVar
}

namespace proton {

using gt::enet::RawString;

// Proton Variant (0x48 bytes, VariantList stride).
struct Variant379 {
    std::int32_t type;               // +0x00 eType (1 float, 3 vector2, 5 uint32, 6 entity, 8 rect, 9 int32)
    std::uint32_t pad_04;            // +0x04
    void* pvoid;                     // +0x08 m_pVoid
    alignas(8) std::uint8_t var[16]; // +0x10 m_var
    RawString str;                   // +0x20 m_string
    void* sig_on_changed;            // +0x40 m_pSig_onChanged
};
static_assert(offsetof(Variant379, type) == 0x00);
static_assert(offsetof(Variant379, pvoid) == 0x08);
static_assert(offsetof(Variant379, var) == 0x10);
static_assert(offsetof(Variant379, str) == 0x20);
static_assert(offsetof(Variant379, sig_on_changed) == 0x40);
static_assert(sizeof(Variant379) == 0x48);

struct Vec2f379 {
    float x;
    float y;
};
static_assert(sizeof(Vec2f379) == 8);

// CL_Rectf
struct Rectf379 {
    float left;    // +0x0
    float top;     // +0x4
    float right;   // +0x8
    float bottom;  // +0xc
};
static_assert(sizeof(Rectf379) == 16);

// std::list node / header (libstdc++)
struct ListNode379 {
    ListNode379* next;  // +0x00
    ListNode379* prev;  // +0x08
    void* value;        // +0x10 (Entity* / EntityComponent*)
};
static_assert(offsetof(ListNode379, value) == 0x10);

struct ListHead379 {
    ListNode379* next;   // +0x00
    ListNode379* prev;   // +0x08
    std::uint64_t size;  // +0x10
};
static_assert(sizeof(ListHead379) == 0x18);

// boost::detail::sp_counted_base: vtable (+0x08 destroy-delete, +0x10 dispose,
// +0x18 destroy), use_count +0x08, weak_count +0x0c.
struct SpCounted379 {
    void* vtbl;
    std::int32_t use_count;
    std::int32_t weak_count;
};
static_assert(offsetof(SpCounted379, use_count) == 0x8);
static_assert(offsetof(SpCounted379, weak_count) == 0xc);

// Entity (operator new(0xf8) in CreateOverlayEntity, delete(p, 0xf8)).
// boost::signals2::trackable base: shared_ptr<trackable_pointee> at +0x00.
struct Entity379 {
    void* tracked_px;            // +0x00
    SpCounted379* tracked_pn;    // +0x08
    void* sig_on_removed_vtbl;   // +0x10 boost::signals2::signal<void(Entity*)>
    void* sig_on_removed_impl;   // +0x18 signal pimpl (shared_ptr px)
    SpCounted379* sig_on_removed_pn;  // +0x20 signal pimpl (shared_ptr pn)
    RawString name;              // +0x28 m_name
    ListHead379 children;        // +0x48 m_children
    ListHead379 components;      // +0x60 m_components
    std::uint8_t shared_db[0x58];  // +0x78 VariantDB m_sharedDB
    Entity379* parent;           // +0xd0 m_pParent
    std::uint8_t unknown_d8[0x20];
};
static_assert(offsetof(Entity379, tracked_pn) == 0x08);
static_assert(offsetof(Entity379, sig_on_removed_vtbl) == 0x10);
static_assert(offsetof(Entity379, sig_on_removed_impl) == 0x18);
static_assert(offsetof(Entity379, sig_on_removed_pn) == 0x20);
static_assert(offsetof(Entity379, name) == 0x28);
static_assert(offsetof(Entity379, children) == 0x48);
static_assert(offsetof(Entity379, components) == 0x60);
static_assert(offsetof(Entity379, shared_db) == 0x78);
static_assert(offsetof(Entity379, parent) == 0xd0);
static_assert(sizeof(Entity379) == 0xf8);

// EntityComponent (base size 0x98, deleting dtor frees 0x98).
struct EntityComponent379 {
    void* vtbl;                 // +0x00
    void* tracked_px;           // +0x08 trackable
    SpCounted379* tracked_pn;   // +0x10
    RawString name;             // +0x18 m_name
    void* parent;               // +0x38 m_parent
    std::uint8_t shared_db[0x58];  // +0x40 VariantDB m_sharedDB
};
static_assert(offsetof(EntityComponent379, tracked_pn) == 0x10);
static_assert(offsetof(EntityComponent379, name) == 0x18);
static_assert(offsetof(EntityComponent379, parent) == 0x38);
static_assert(offsetof(EntityComponent379, shared_db) == 0x40);
static_assert(sizeof(EntityComponent379) == 0x98);

namespace b379 {

// std::string local: starts as the SSO buffer; freed with the sized operator
// delete at scope end like the inlined original (the original landing pads use
// _M_dispose, which frees the same way).
struct LStr {
    RawString s;
    LStr() { s.p = s.buf; }
    ~LStr() {
        if (s.p != s.buf) sub_140af1ff0(s.p, s.cap + 1);
    }
    LStr(const LStr&) = delete;
    LStr& operator=(const LStr&) = delete;
};

// Inlined SSO construction of a short literal (n < 16).
inline void Short(LStr& l, const char* text, std::uint64_t n) {
    l.s.p = l.s.buf;
    std::memcpy(l.s.buf, text, n);
    l.s.buf[n] = 0;
    l.s.n = n;
}

// Empty std::string (inlined default construction).
inline void Empty(LStr& l) {
    l.s.p = l.s.buf;
    l.s.buf[0] = 0;
    l.s.n = 0;
}

// std::string(const char*) through the original constructor, original literal.
inline void FromLit(LStr& l, std::uint64_t lit_va) {
    std::uint8_t alloc;
    sub_140075c40(&l.s, GB_GP(const char, lit_va), &alloc);
}

// Inlined heap construction of a literal with n > 15 (_M_create + copy).
inline void Long(LStr& l, const char* text, std::uint64_t n) {
    l.s.p = l.s.buf;
    std::uint64_t cap = n;
    char* p = sub_140ad2550(&l.s, &cap, 0);
    l.s.p = p;
    l.s.cap = cap;
    std::memcpy(p, text, n);
    l.s.p[cap] = 0;
    l.s.n = cap;
}

// Inlined basic_string(const char* p, size_t n) copy where the source is the
// data of another string (copies n + 1 bytes including the terminator).
inline void CopyFrom(LStr& l, const char* src, std::uint64_t n) {
    l.s.p = l.s.buf;
    std::uint64_t cap = n;
    char* d = l.s.buf;
    if (n > 15) {
        d = sub_140ad2550(&l.s, &cap, 0);
        l.s.p = d;
        l.s.cap = cap;
    }
    if (cap == 0) {
        *d = *src;
    } else {
        std::memcpy(d, src, cap + 1);
    }
    l.s.n = cap;
}

inline void Signal(Variant379* v) {
    void* sig = v->sig_on_changed;
    if (sig != nullptr) sub_140088ca0(*reinterpret_cast<void**>(static_cast<char*>(sig) + 8), v);
}

inline Variant379* GetVar(void* db, LStr& name) {
    return static_cast<Variant379*>(sub_1405cfad0(db, &name.s));
}

inline void SetU32(Variant379* v, std::uint32_t x) {
    v->type = 5;
    std::memcpy(v->var, &x, 4);
    Signal(v);
}

inline void SetI32(Variant379* v, std::int32_t x) {
    v->type = 9;
    std::memcpy(v->var, &x, 4);
    Signal(v);
}

inline void SetFloat(Variant379* v, float x) {
    v->type = 1;
    std::memcpy(v->var, &x, 4);
    Signal(v);
}

inline void SetVec2(Variant379* v, Vec2f379 x) {
    v->type = 3;
    std::memcpy(v->var, &x, 8);
    Signal(v);
}

// Variant::GetVector2(): an unused Variant becomes (0,0) first.
inline Vec2f379 GetVec2(Variant379* v) {
    if (v->type == 0) {
        v->type = 3;
        std::memset(v->var, 0, 8);
        Signal(v);
    }
    Vec2f379 r;
    std::memcpy(&r, v->var, 8);
    return r;
}

// Variant::GetUINT32(): an unused Variant becomes uint32(0) first.
inline std::uint32_t GetU32(Variant379* v) {
    if (v->type == 0) {
        v->type = 5;
        std::memset(v->var, 0, 4);
        Signal(v);
    }
    std::uint32_t r;
    std::memcpy(&r, v->var, 4);
    return r;
}

// Local Variant(type) as inlined by the original (m_pVoid left untouched),
// destroyed with the original ~Variant.
struct LVar {
    Variant379 v;
    explicit LVar(std::int32_t type) {
        v.type = type;
        v.str.p = v.str.buf;
        v.str.buf[0] = 0;
        v.str.n = 0;
        v.sig_on_changed = nullptr;
    }
    ~LVar() { sub_140622750(&v); }
    LVar(const LVar&) = delete;
    LVar& operator=(const LVar&) = delete;
};

// boost::detail::sp_counted_base::release() as inlined (destroy() devirtualized
// when it is the default one at 0x1400014a0).
inline void SpRelease(SpCounted379* pn) {
    if (pn == nullptr) return;
    if (__atomic_sub_fetch(&pn->use_count, 1, __ATOMIC_ACQ_REL) != 0) return;
    GB_VCALL(void(void*), pn, 0x10)(pn);  // dispose()
    if (__atomic_sub_fetch(&pn->weak_count, 1, __ATOMIC_ACQ_REL) != 0) return;
    void* destroy = *reinterpret_cast<void* const*>(*reinterpret_cast<const std::uintptr_t*>(pn) + 0x18);
    if (destroy == static_cast<void*>(GB_GP(char, 0x1400014a0))) {
        GB_VCALL(void(void*), pn, 0x08)(pn);  // delete this
    } else {
        reinterpret_cast<void (*)(void*)>(destroy)(pn);
    }
}

// Frees a raw allocation during unwinding until released.
struct AllocGuard {
    void* p;
    std::uint64_t size;
    ~AllocGuard() {
        if (p != nullptr) sub_140af1ff0(p, size);
    }
};

}  // namespace b379
}  // namespace proton
