// Batch gt-0347 (work/batches.json index 346): App::VerifyLuaBoss lambda
// managers, gt::ClientLuaUINative::Implementation helpers, a static
// destructor, a UTF-8 code point decoder and small destructors.
// Translated from rebuild-asm/text/chunks/14056d345.asm (Hex-Rays used as a
// hint only; every function was cross-checked against the disassembly).
//
// Typeinfo addresses of the std::function stored functors (lea in asm):
//   0x140c82d38 VerifyLuaBoss lambda(VariantList*)#1   (0x14056d350)
//   0x140c82d28 VerifyLuaBoss lambda(VariantList*)#2   (0x14056d430)
//   0x140c82d18 VerifyLuaBoss lambda(Entity*)#1        (0x14056d510)
//   0x140c82d08 VerifyLuaBoss lambda(VariantList*)#3   (0x14056d5f0)
//   0x140c82cf8 VerifyLuaBoss lambda(VariantList*)#4   (0x14056d6d0)
//   0x140c82ce8 VerifyLuaBoss lambda(VariantList*)#5   (0x14056d7b0)
//   0x140c82cd8 VerifyLuaBoss lambda(VariantList*)#6   (0x14056d890)
//   0x140c83990 ClientLuaUINative::Implementation::Attach lambda(Entity*)#1 (0x1405759d0)
//   0x140c83980 ClientLuaUINative::Implementation::Attach lambda(Entity*)#2 (0x140575ab0)
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include "../../include_pending/batch_346_types.hpp"

using gt::inventory::CxxString;
using gt::lua_bridge::b346::LookupResult40;
using gt::lua_bridge::b346::SpCounted;
using gt::lua_bridge::b346::Variant;

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);                             // operator delete(void*, size_t)
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
void sub_140acf650(void* str);                                               // string::_M_dispose
std::uint8_t sub_140a847f0(const void* self, const void* other);             // std::type_info::operator==
void sub_1400057b0(void* ctrl);                                              // _Sp_counted_base::_M_release
void sub_140077ce0(void* ctrl);                                              // _M_release_last_use_cold
void sub_1400014a0(void* ctrl);                                              // sp_counted_base::destroy (default)
void sub_14008c2e0(void* ctrl);                                              // weak release
void sub_140ae9920(void* self);                                              // exception base dtor (empty)
// imports
void* memcpy(void* d, const void* s, std::uint64_t n);
int memcmp(const void* a, const void* b, std::uint64_t n);
// original code
void sub_140006e40(void* conn);                                // signals2 connection::disconnect
void sub_14015df20(void* node);                                // _Rb_tree::_M_erase (map<string,string>)
void sub_14008c280(void* node);                                // _Rb_tree::_M_erase
void* sub_140008d50();                                         // GetApp
void sub_140088ca0(void* sig, void* variant);                  // Variant changed signal
void sub_1403d12d0(void* obj);
void sub_1403d7940(void* obj);
std::uint8_t sub_140674890(void* a, void* b, void* c, void* out);
std::uint64_t sub_1400eeb20(void* p);
std::uint8_t sub_1406796c0(void* a, void* b, void* c, void* d);
void* sub_1405e98f0(void* ent, void* name);                     // child entity/component by name
Variant* sub_1405cfad0(void* vardb, void* name);                // VariantDB::GetVar
void sub_140627e00(Variant* v, void* str);                     // Variant::Set(string)
}

namespace gt::lua_bridge {

namespace {

template <class T>
inline T& F(void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

// boost::function / std::function in-place manager for a functor holding a
// std::shared_ptr (use count at +0x08 of the control block).
inline void ManagerSharedPtr(void* in, void* out, std::uint32_t op, const void* ti) {
    if (op != 4) {
        if (op <= 1) {
            std::uint64_t lo = F<std::uint64_t>(in, 0);
            SpCounted* ctrl = F<SpCounted*>(in, 8);
            F<std::uint64_t>(out, 0) = lo;
            F<SpCounted*>(out, 8) = ctrl;
            if (ctrl != nullptr) {
                if (__atomic_fetch_add(&ctrl->use, 1, __ATOMIC_SEQ_CST) == 0x7fffffff) __builtin_trap();
            }
            if (op != 1) return;
            void* c = F<void*>(in, 8);
            if (c == nullptr) return;
            sub_1400057b0(c);
            return;
        }
        if (op == 2) {
            void* c = F<void*>(out, 8);
            if (c == nullptr) return;
            sub_1400057b0(c);
            return;
        }
        if (op == 3) {
            std::uint8_t eq = sub_140a847f0(F<void*>(out, 0), ti);
            F<void*>(out, 0) = eq != 0 ? in : nullptr;
            return;
        }
    }
    F<const void*>(out, 0) = ti;
    F<std::uint16_t>(out, 8) = 0;
}

// Same for a functor holding a weak_ptr (weak count at +0x0c).
inline void ManagerWeakPtr(void* in, void* out, std::uint32_t op, const void* ti) {
    if (op != 4) {
        if (op <= 1) {
            std::uint64_t lo = F<std::uint64_t>(in, 0);
            SpCounted* ctrl = F<SpCounted*>(in, 8);
            F<std::uint64_t>(out, 0) = lo;
            F<SpCounted*>(out, 8) = ctrl;
            if (ctrl != nullptr) {
                if (__atomic_add_fetch(&ctrl->weak, 1, __ATOMIC_SEQ_CST) == 0) __builtin_trap();
            }
            if (op != 1) return;
            void* c = F<void*>(in, 8);
            if (c == nullptr) return;
            sub_14008c2e0(c);
            return;
        }
        if (op == 2) {
            SpCounted* c = F<SpCounted*>(out, 8);
            if (c == nullptr) return;
            if (__atomic_sub_fetch(&c->weak, 1, __ATOMIC_SEQ_CST) != 0) return;
            GB_VCALL(void(void*), c, 0x18)(c);
            return;
        }
        if (op == 3) {
            std::uint8_t eq = sub_140a847f0(F<void*>(out, 0), ti);
            F<void*>(out, 0) = eq != 0 ? in : nullptr;
            return;
        }
    }
    F<const void*>(out, 0) = ti;
    F<std::uint16_t>(out, 8) = 0;
}

// inlined std::shared_ptr release (GCC _M_release with the 0x100000001 fast path)
inline void ReleaseShared(SpCounted* cb) {
    if (cb == nullptr) return;
    if (*reinterpret_cast<volatile std::uint64_t*>(&cb->use) == 0x100000001ULL) {
        *reinterpret_cast<volatile std::uint64_t*>(&cb->use) = 0;
        GB_VCALL(void(void*), cb, 0x10)(cb);
        GB_VCALL(void(void*), cb, 0x18)(cb);
        return;
    }
    if (__atomic_sub_fetch(&cb->use, 1, __ATOMIC_SEQ_CST) == 0) sub_140077ce0(cb);
}

// inlined weak_ptr release (no devirtualisation)
inline void ReleaseWeak(SpCounted* cb) {
    if (cb == nullptr) return;
    if (__atomic_sub_fetch(&cb->weak, 1, __ATOMIC_SEQ_CST) != 0) return;
    GB_VCALL(void(void*), cb, 0x18)(cb);
}

// inlined boost weak release with devirtualised default destroy()
inline void ReleaseWeakDevirt(SpCounted* cb) {
    if (cb == nullptr) return;
    if (__atomic_sub_fetch(&cb->weak, 1, __ATOMIC_SEQ_CST) != 0) return;
    auto destroy = GB_VCALL(void(void*), cb, 0x18);
    if (reinterpret_cast<void*>(destroy) == reinterpret_cast<void*>(&sub_1400014a0))
        GB_VCALL(void(void*), cb, 0x8)(cb);
    else
        destroy(cb);
}

// inline ~basic_string at base+off (local buffer at off+0x10)
inline void FreeStringAt(std::uint8_t* base, std::uintptr_t off) {
    char* p = F<char*>(base, off);
    if (p != reinterpret_cast<char*>(base + off + 0x10))
        sub_140af1ff0(p, F<std::uint64_t>(base, off + 0x10) + 1);
}

inline void StrFreeInline(CxxString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->capacity + 1);
}

inline void StrSetLiteral(CxxString* s, const char* lit, std::uint64_t n) {
    s->ptr = s->buf;
    for (std::uint64_t i = 0; i < n; ++i) s->buf[i] = lit[i];
    s->buf[n] = 0;
    s->length = n;
}

// landing pad: string::_M_dispose on unwind only
struct StrUnwindGuard {
    CxxString* s;
    bool armed;
    ~StrUnwindGuard() {
        if (armed) sub_140acf650(s);
    }
};

inline void SigFire(Variant* v) {
    void* sig = v->sig;
    if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), v);
}

}  // namespace

// ---------------------------------------------------------------------------
// std::function managers (VerifyLuaBoss lambdas capturing a shared_ptr)
void VerifyLuaBoss_Manager_VL1(void* in, void* out, std::uint32_t op) {
    ManagerSharedPtr(in, out, op, GB_GP(const std::uint8_t, 0x140c82d38));
}
void VerifyLuaBoss_Manager_VL2(void* in, void* out, std::uint32_t op) {
    ManagerSharedPtr(in, out, op, GB_GP(const std::uint8_t, 0x140c82d28));
}
void VerifyLuaBoss_Manager_E1(void* in, void* out, std::uint32_t op) {
    ManagerSharedPtr(in, out, op, GB_GP(const std::uint8_t, 0x140c82d18));
}
void VerifyLuaBoss_Manager_VL3(void* in, void* out, std::uint32_t op) {
    ManagerSharedPtr(in, out, op, GB_GP(const std::uint8_t, 0x140c82d08));
}
void VerifyLuaBoss_Manager_VL4(void* in, void* out, std::uint32_t op) {
    ManagerSharedPtr(in, out, op, GB_GP(const std::uint8_t, 0x140c82cf8));
}
void VerifyLuaBoss_Manager_VL5(void* in, void* out, std::uint32_t op) {
    ManagerSharedPtr(in, out, op, GB_GP(const std::uint8_t, 0x140c82ce8));
}
void VerifyLuaBoss_Manager_VL6(void* in, void* out, std::uint32_t op) {
    ManagerSharedPtr(in, out, op, GB_GP(const std::uint8_t, 0x140c82cd8));
}

// std::function managers (ClientLuaUINative::Implementation::Attach lambdas capturing a weak_ptr)
void UINativeAttach_Manager_E1(void* in, void* out, std::uint32_t op) {
    ManagerWeakPtr(in, out, op, GB_GP(const std::uint8_t, 0x140c83990));
}
void UINativeAttach_Manager_E2(void* in, void* out, std::uint32_t op) {
    ManagerWeakPtr(in, out, op, GB_GP(const std::uint8_t, 0x140c83980));
}

// ---------------------------------------------------------------------------
// 0x14056d970: atexit destructor of a static object reached through the
// pointer stored at 0x140d04a90 (signals2 connections, strings, maps).
void StaticDtor_14056d970() {
    std::uint8_t* base = GB_G(std::uint8_t*, 0x140d04a90);
    for (std::uintptr_t off = 0x4e8; off >= 0x448; off -= 0x10) {
        sub_140006e40(base + off);
        ReleaseWeakDevirt(F<SpCounted*>(base, off + 8));
    }
    void* c = F<void*>(base, 0x440);
    if (c != nullptr) sub_1400057b0(c);
    static constexpr std::uintptr_t kStrA[] = {0x3d0, 0x2b0, 0x290, 0x270, 0x250, 0x230, 0x210};
    for (std::uintptr_t off : kStrA) FreeStringAt(base, off);
    std::uint8_t* node = F<std::uint8_t*>(base, 0x1f0);
    while (node != nullptr) {
        std::uint8_t* cur = node;
        sub_14015df20(F<void*>(node, 0x18));
        node = F<std::uint8_t*>(node, 0x10);
        FreeStringAt(cur, 0x40);
        FreeStringAt(cur, 0x20);
        sub_140af1ff0(cur, 0x60);
    }
    sub_14008c280(F<void*>(base, 0x1c0));
    sub_14008c280(F<void*>(base, 0x190));
    sub_14008c280(F<void*>(base, 0x160));
    static constexpr std::uintptr_t kStrB[] = {0x130, 0x110, 0xf0, 0xd0, 0xb0, 0x90, 0x70, 0x50, 0x30, 0x10};
    for (std::uintptr_t off : kStrB) FreeStringAt(base, off);
}

// ---------------------------------------------------------------------------
// 0x14056df90: locks the weak_ptr at self+0x00/+0x08 and updates an App
// entry and a smoothed value (owner +0x48) when the lookup still matches.
void sub_14056df90(std::uint8_t* self, std::uint8_t* a2) {
    SpCounted* cb = F<SpCounted*>(self, 8);
    if (cb == nullptr) return;
    std::int32_t old = cb->use;
    for (;;) {
        if (old == 0) return;
        if (__atomic_compare_exchange_n(&cb->use, &old, old + 1, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST))
            break;
    }
    if (old == 0x7fffffff) __builtin_trap();

    struct SpGuard {
        SpCounted* c;
        ~SpGuard() { sub_1400057b0(c); }
    } sp_guard{cb};

    if (cb->use == 0) return;
    std::uint8_t* owner = F<std::uint8_t*>(self, 0);
    if (owner == nullptr || a2 == nullptr || F<void*>(owner, 0x30) == nullptr ||
        F<void*>(owner, 0x38) == nullptr || F<std::uint8_t>(owner, 0xb0) == 0 ||
        F<std::uint64_t>(owner, 0x40) != F<std::uint64_t>(self, 0x40))
        return;

    LookupResult40 res;
    res.q00 = 0;
    res.q08 = 0;
    res.q10 = 0;
    res.str.ptr = res.str.buf;
    res.str.buf[0] = 0;
    res.str.length = 0;
    struct StrGuard {
        CxxString* s;
        ~StrGuard() { sub_140acf650(s); }
    } str_guard{&res.str};

    alignas(8) std::uint8_t obj[0x170];
    sub_1403d12d0(obj);
    struct ObjGuard {
        void* o;
        ~ObjGuard() { sub_1403d7940(o); }
    } obj_guard{obj};

    if (sub_140674890(F<void*>(owner, 0x20), self + 0x10, F<void*>(self, 0x30), &res) == 0) return;
    if (res.q08 != F<std::uint64_t>(self, 0x38)) return;
    if (obj[0x124] == 0 || obj[0x125] == 0) return;

    std::uint8_t* app = static_cast<std::uint8_t*>(sub_140008d50());
    std::uint8_t* entry;
    bool have_entry = false;
    if (F<std::int32_t>(a2, 0x90) == 0) {
        void* sig = F<void*>(a2, 0xd0);
        F<std::int32_t>(a2, 0x90) = 5;
        F<std::int32_t>(a2, 0xa0) = 0;
        if (sig == nullptr) {
            entry = F<std::uint8_t*>(app, 0x9b8) + 0;
            have_entry = true;
        } else {
            sub_140088ca0(F<void*>(sig, 8), a2 + 0x90);
        }
    }
    if (!have_entry) {
        std::int64_t index = F<std::int32_t>(a2, 0xa0);
        if (index > 11)
            entry = F<std::uint8_t*>(app, 0x9b8) + 0x1b8;
        else
            entry = F<std::uint8_t*>(app, 0x9b8) + index * 40;
    }
    {
        if (entry[0] != 0) return;
        std::uint64_t t = sub_1400eeb20(a2 + 0x48);
        F<std::uint64_t>(entry, 0x18) = t;
        entry[0] = 1;
        if (sub_1406796c0(F<void*>(owner, 0x20), F<void*>(self, 0x30), F<void*>(self, 0x40),
                          F<void*>(self, 0x38)) == 0)
            return;
        std::uint8_t* v = F<std::uint8_t*>(self, 0x48);
        if (v == nullptr) return;
        std::uint8_t* app2 = static_cast<std::uint8_t*>(sub_140008d50());
        std::uint32_t now = F<std::uint32_t>(app2, 0x1cc);
        std::uint32_t diff = now - F<std::uint32_t>(v, 8);
        float base = F<float>(v, 4);
        F<std::uint32_t>(v, 8) = now;
        float q = static_cast<float>(static_cast<std::int64_t>(static_cast<std::uint64_t>(diff))) /
                  GB_G(float, 0x140c82d98);
        float one = GB_G(float, 0x140c82d9c);
        float m = q < one ? q : one;  // minss
        float cur = F<float>(v, 0);
        F<std::uint32_t>(v, 4) = 0x3f666666u;
        F<std::uint8_t>(v, 0x10) = 0;
        float t1 = one - m;
        float r = (cur - base) * t1;
        r = r * t1;
        r = r + base;
        F<float>(v, 0) = r;
    }
}

// ---------------------------------------------------------------------------
// std::shared_ptr / std::function holder destructors
void Dtor_14056f540(std::uint8_t* self) {
    auto mgr = F<void (*)(void*, void*, std::int32_t)>(self, 0x28);
    if (mgr != nullptr) mgr(self + 0x18, self + 0x18, 3);
    ReleaseShared(F<SpCounted*>(self, 0x10));
}

void Dtor_14056f5d0(std::uint8_t* self) {
    ReleaseShared(F<SpCounted*>(self, 0x50));
    FreeStringAt(self, 0x10);
    ReleaseWeak(F<SpCounted*>(self, 0x8));
}

void Dtor_14056f670(std::uint8_t* self) {
    ReleaseShared(F<SpCounted*>(self, 0x30));
    ReleaseWeak(F<SpCounted*>(self, 0x8));
}

void Dtor_14056f710(std::uint8_t* self) {
    auto mgr = F<void (*)(void*, void*, std::int32_t)>(self, 0x48);
    if (mgr != nullptr) mgr(self + 0x38, self + 0x38, 3);
    ReleaseShared(F<SpCounted*>(self, 0x30));
    ReleaseWeak(F<SpCounted*>(self, 0x8));
}

// ---------------------------------------------------------------------------
// 0x140575240: decode one UTF-8 code point at *it (end = `end`).
// Returns 0 ok (advances *it, writes *out), 1 incomplete, 2 invalid lead,
// 3 bad continuation, 4 overlong, 5 surrogate / out of range.
std::uint32_t Utf8Decode(char** it, char* end, std::uint32_t* out) {
    char* p = *it;
    std::uint32_t c = static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<signed char>(*p)));
    std::uint8_t lead = static_cast<std::uint8_t>(c);
    std::uint32_t r;
    if (static_cast<signed char>(lead) >= 0) {
        if (p == end) goto incomplete;
        goto ok;
    }
    if ((lead >> 5) == 6) {
        if (p == end) goto incomplete;
        *it = p + 1;
        if (p + 1 == end) goto incomplete;
        std::uint8_t b1 = static_cast<std::uint8_t>(p[1]);
        if ((b1 >> 6) != 2) goto bad_cont;
        c = ((c << 6) & 0x7c0) + (b1 & 0x3f);
        if (c > 0x7f) {
            p += 1;
            goto ok;
        }
        goto overlong;
    }
    if ((lead >> 4) == 0xe) {
        if (p == end) goto incomplete;
        *it = p + 1;
        if (p + 1 == end) goto incomplete;
        std::uint32_t b1 = static_cast<std::uint8_t>(p[1]);
        if ((static_cast<std::uint8_t>(b1) >> 6) != 2) goto bad_cont;
        *it = p + 2;
        if (p + 2 == end) goto incomplete;
        std::uint32_t b2 = static_cast<std::uint8_t>(p[2]);
        if ((static_cast<std::uint8_t>(b2) >> 6) != 2) goto bad_cont;
        c = ((c << 12) & 0xf000) + ((b1 << 6) & 0xfc0) + (b2 & 0x3f);
        if (c - 0xd800 <= 0x7ff) goto surrogate;
        if (c > 0x7ff) {
            p += 2;
            goto ok;
        }
        goto overlong;
    }
    if ((lead >> 3) != 0x1e) return 2;
    {
        if (p == end) goto incomplete;
        *it = p + 1;
        if (p + 1 == end) goto incomplete;
        std::uint32_t b1 = static_cast<std::uint8_t>(p[1]);
        if ((static_cast<std::uint8_t>(b1) >> 6) != 2) goto bad_cont;
        *it = p + 2;
        if (p + 2 == end) goto incomplete;
        std::uint32_t b2 = static_cast<std::uint8_t>(p[2]);
        if ((static_cast<std::uint8_t>(b2) >> 6) != 2) goto bad_cont;
        *it = p + 3;
        if (p + 3 == end) goto incomplete;
        std::uint32_t b3 = static_cast<std::uint8_t>(p[3]);
        if ((static_cast<std::uint8_t>(b3) >> 6) != 2) goto bad_cont;
        c = ((c << 18) & 0x1c0000) + ((b1 << 12) & 0x3f000) + (b3 & 0x3f) + ((b2 << 6) & 0xfc0);
        if (c > 0x10ffff) goto surrogate;
        if (c - 0xd800 <= 0x7ff) goto surrogate;
        if (c > 0xffff) {
            p += 3;
            goto ok;
        }
        goto overlong;
    }
ok:
    *out = c;
    *it = p + 1;
    return 0;
incomplete:
    r = 1;
    goto fail;
bad_cont:
    r = 3;
    goto fail;
overlong:
    r = 4;
    goto fail;
surrogate:
    r = 5;
fail:
    *it = p;
    return r;
}

// ---------------------------------------------------------------------------

// sized operator delete thunks (deleting destructors / _M_destroy of control blocks)
void Delete28_1405754d0(void* p) { sub_140af1ff0(p, 0x28); }
void Delete28_1405754e0(void* p) { sub_140af1ff0(p, 0x28); }
void Delete78_1405754f0(void* p) { sub_140af1ff0(p, 0x78); }
void Delete78_140575500(void* p) { sub_140af1ff0(p, 0x78); }
void Delete118_140575510(void* p) { sub_140af1ff0(p, 0x118); }
void Delete118_140575520(void* p) { sub_140af1ff0(p, 0x118); }
void Delete28_140575530(void* p) { sub_140af1ff0(p, 0x28); }

// exception-derived destructors: vtable = *(0x140d082e0) + 0x10, then base dtor
namespace {
inline void ExcDtorBody(void* self) {
    F<std::uint8_t*>(self, 0) = GB_G(std::uint8_t*, 0x140d082e0) + 0x10;
    sub_140ae9920(self);
}
}  // namespace
void ExcDtor_140575540(void* self) { ExcDtorBody(self); }
void ExcDtor_140575560(void* self) { ExcDtorBody(self); }
void ExcDtor_140575580(void* self) { ExcDtorBody(self); }
void ExcDeletingDtor_1405755a0(void* self) {
    ExcDtorBody(self);
    sub_140af1ff0(self, 8);
}
void ExcDeletingDtor_1405755d0(void* self) {
    ExcDtorBody(self);
    sub_140af1ff0(self, 0x10);
}
void ExcDeletingDtor_140575600(void* self) {
    ExcDtorBody(self);
    sub_140af1ff0(self, 0x10);
}

// ---------------------------------------------------------------------------
// 0x140575630: copy constructor of {weak_ptr +0x00, std::string +0x10,
// 24 bytes +0x30, shared_ptr +0x48}.
void CopyCtor_140575630(std::uint8_t* dst, const std::uint8_t* src) {
    std::uint8_t* s = const_cast<std::uint8_t*>(src);
    std::uint64_t lo = F<std::uint64_t>(s, 0);
    SpCounted* wc = F<SpCounted*>(s, 8);
    F<std::uint64_t>(dst, 0) = lo;
    F<SpCounted*>(dst, 8) = wc;
    if (wc != nullptr) {
        if (__atomic_add_fetch(&wc->weak, 1, __ATOMIC_SEQ_CST) == 0) __builtin_trap();
    }
    struct WeakGuard {
        std::uint8_t* d;
        bool armed;
        ~WeakGuard() {
            if (armed) {
                void* c = F<void*>(d, 8);
                if (c != nullptr) sub_14008c2e0(c);
            }
        }
    } guard{dst, true};

    CxxString* ds = reinterpret_cast<CxxString*>(dst + 0x10);
    std::uint64_t len = F<std::uint64_t>(s, 0x18);
    char* sp = F<char*>(s, 0x10);
    ds->ptr = ds->buf;
    char* d = ds->buf;
    if (len > 0xf) {
        d = sub_140ad2550(ds, &len, 0);
        ds->ptr = d;
        ds->capacity = len;
    }
    if (len == 0)
        d[0] = sp[0];
    else
        memcpy(d, sp, len + 1);
    guard.armed = false;
    ds->length = len;

    std::uint64_t m0 = F<std::uint64_t>(s, 0x30);
    std::uint64_t m1 = F<std::uint64_t>(s, 0x38);
    std::uint64_t m2 = F<std::uint64_t>(s, 0x40);
    F<std::uint64_t>(dst, 0x30) = m0;
    F<std::uint64_t>(dst, 0x38) = m1;
    F<std::uint64_t>(dst, 0x40) = m2;
    std::uint64_t p48 = F<std::uint64_t>(s, 0x48);
    SpCounted* sc = F<SpCounted*>(s, 0x50);
    F<std::uint64_t>(dst, 0x48) = p48;
    F<SpCounted*>(dst, 0x50) = sc;
    if (sc != nullptr) {
        if (__atomic_fetch_add(&sc->use, 1, __ATOMIC_SEQ_CST) == 0x7fffffff) __builtin_trap();
    }
}

// ---------------------------------------------------------------------------
// 0x140575750: ClientLuaUINative::Implementation (self+0xa0) teardown: restores
// the TextRender "text" and the "color" variant, then disconnects +0x58.
void sub_140575750(std::uint8_t* self) {
    std::uint8_t* impl = F<std::uint8_t*>(self, 0xa0);
    void* ent = F<void*>(impl, 0);
    if (ent != nullptr) {
        CxxString s;
        StrUnwindGuard g{&s, false};
        StrSetLiteral(&s, "TextRender", 10);
        g.armed = true;
        std::uint8_t* comp = static_cast<std::uint8_t*>(sub_1405e98f0(ent, &s));
        g.armed = false;
        StrFreeInline(&s);
        if (comp != nullptr) {
            std::uint8_t* impl2 = F<std::uint8_t*>(self, 0xa0);
            void* vdb = comp + 0x40;
            StrSetLiteral(&s, "text", 4);
            g.armed = true;
            Variant* v = sub_1405cfad0(vdb, &s);
            std::uint64_t len = v->str.length;
            bool same = false;
            if (len == F<std::uint64_t>(impl2, 0x38)) {
                same = true;
                if (len != 0 && memcmp(v->str.ptr, F<void*>(impl2, 0x30), len) != 0) same = false;
            }
            g.armed = false;
            StrFreeInline(&s);
            if (same) {
                StrSetLiteral(&s, "text", 4);
                g.armed = true;
                Variant* v2 = sub_1405cfad0(vdb, &s);
                sub_140627e00(v2, F<std::uint8_t*>(self, 0xa0) + 0x10);
                g.armed = false;
                StrFreeInline(&s);
            }
        }
        std::uint8_t* impl3 = F<std::uint8_t*>(self, 0xa0);
        StrSetLiteral(&s, "color", 5);
        g.armed = true;
        Variant* c = sub_1405cfad0(F<std::uint8_t*>(impl3, 0) + 0x78, &s);
        g.armed = false;
        StrFreeInline(&s);
        std::uint32_t val;
        if (c->type == 0) {
            void* sig = c->sig;
            c->type = 5;
            c->var_u32 = 0;
            if (sig != nullptr) {
                sub_140088ca0(F<void*>(sig, 8), c);
                val = c->var_u32;
            } else {
                val = 0;
            }
        } else {
            val = c->var_u32;
        }
        impl = F<std::uint8_t*>(self, 0xa0);
        if (F<std::uint32_t>(impl, 0x54) == val) {
            c->type = 5;
            c->var_u32 = F<std::uint32_t>(impl, 0x50);
            if (c->sig != nullptr) {
                SigFire(c);
                impl = F<std::uint8_t*>(self, 0xa0);
            }
        }
    }
    sub_140006e40(impl + 0x58);
    std::uint8_t* last = F<std::uint8_t*>(self, 0xa0);
    F<std::uint64_t>(last, 0) = 0;
    F<std::uint64_t>(last, 8) = 0;
}

}  // namespace gt::lua_bridge

GB_HOOK(0x14056d350, gt::lua_bridge::VerifyLuaBoss_Manager_VL1)
GB_HOOK(0x14056d430, gt::lua_bridge::VerifyLuaBoss_Manager_VL2)
GB_HOOK(0x14056d510, gt::lua_bridge::VerifyLuaBoss_Manager_E1)
GB_HOOK(0x14056d5f0, gt::lua_bridge::VerifyLuaBoss_Manager_VL3)
GB_HOOK(0x14056d6d0, gt::lua_bridge::VerifyLuaBoss_Manager_VL4)
GB_HOOK(0x14056d7b0, gt::lua_bridge::VerifyLuaBoss_Manager_VL5)
GB_HOOK(0x14056d890, gt::lua_bridge::VerifyLuaBoss_Manager_VL6)
GB_HOOK(0x14056d970, gt::lua_bridge::StaticDtor_14056d970)
GB_HOOK(0x14056df90, gt::lua_bridge::sub_14056df90)
GB_HOOK(0x14056f540, gt::lua_bridge::Dtor_14056f540)
GB_HOOK(0x14056f5d0, gt::lua_bridge::Dtor_14056f5d0)
GB_HOOK(0x14056f670, gt::lua_bridge::Dtor_14056f670)
GB_HOOK(0x14056f710, gt::lua_bridge::Dtor_14056f710)
GB_HOOK(0x140575240, gt::lua_bridge::Utf8Decode)
GB_HOOK(0x1405754d0, gt::lua_bridge::Delete28_1405754d0)
GB_HOOK(0x1405754e0, gt::lua_bridge::Delete28_1405754e0)
GB_HOOK(0x1405754f0, gt::lua_bridge::Delete78_1405754f0)
GB_HOOK(0x140575500, gt::lua_bridge::Delete78_140575500)
GB_HOOK(0x140575510, gt::lua_bridge::Delete118_140575510)
GB_HOOK(0x140575520, gt::lua_bridge::Delete118_140575520)
GB_HOOK(0x140575530, gt::lua_bridge::Delete28_140575530)
GB_HOOK(0x140575540, gt::lua_bridge::ExcDtor_140575540)
GB_HOOK(0x140575560, gt::lua_bridge::ExcDtor_140575560)
GB_HOOK(0x140575580, gt::lua_bridge::ExcDtor_140575580)
GB_HOOK(0x1405755a0, gt::lua_bridge::ExcDeletingDtor_1405755a0)
GB_HOOK(0x1405755d0, gt::lua_bridge::ExcDeletingDtor_1405755d0)
GB_HOOK(0x140575600, gt::lua_bridge::ExcDeletingDtor_140575600)
GB_HOOK(0x140575630, gt::lua_bridge::CopyCtor_140575630)
GB_HOOK(0x140575750, gt::lua_bridge::sub_140575750)
GB_HOOK(0x1405759d0, gt::lua_bridge::UINativeAttach_Manager_E1)
GB_HOOK(0x140575ab0, gt::lua_bridge::UINativeAttach_Manager_E2)
