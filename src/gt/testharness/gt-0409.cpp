// gt-0409 (batch index 408): 0x140672250 .. 0x14067a730.
//
// Native HUD model (test/verification harness UI layer). Converted here:
//   0x140672250  release a pressed element: erase the id from the pressed
//                set (+0x128) and emit a "release" event for it
//   0x140674890  copy an element's description out of the element map
//                (when the name matches)
//   0x140675440  remove one element (guarded, "HUD model is not reentrant")
//   0x140675960  remove the focused element (id must equal +0x2c8)
//   0x140675990  "is the current element enabled" (true without focus)
//   0x140675a20  flag byte (+0x184) of the hovered element (+0x2d0)
//   0x140675aa0  register / reuse a native UI alias
//   0x140676340  clear the focus name (guarded)
//   0x140677860  "world_menu.screen" element focused and flagged
//   0x140678e00  count elements with a given name (all when the name is empty)
//   0x1406796c0  "press" event for an element, remembers the id when emitted
//   0x140679a50  "click" event for an element
//   0x14067a5b0  replace the UI font owner (shared_ptr move, revision bump)
//
// Translated from text/chunks/140672250.asm with the ida-full Hex-Rays output
// as a guide. The large model routines of this batch are listed as skipped in
// the manifest. Cleanup pads of the event builders destroy the local
// std::string objects (RAII here); exception objects are freed when their
// constructor throws.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_408_types.hpp"

using namespace gt::testharness::b408;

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
void sub_140ac6080(void* self, const char* msg);                      // exception ctor (typeinfo *0x140d06aa0)
void sub_140ac61e0(void* self);                                       // its destructor
void sub_140ac2970(void* self, const char* msg);                      // exception ctor (typeinfo *0x140d06a90)
void sub_140ac2ad0(void* self);                                       // its destructor
void sub_140acf650(void* str);                                        // basic_string::_M_dispose
void sub_140ad2440(void* dst, const void* src);                       // basic_string::_M_assign
void sub_1400057b0(void* ctrl);                                       // _Sp_counted_base::_M_release
void sub_140077ce0(void* ctrl);                                       // _Sp_counted_base::_M_release_last_use_cold
int memcmp(const void* a, const void* b, std::size_t n);              // import (thunk 0x1409e1468)

// string construction from (ptr, len)
void sub_1400883a0(GStr* str, const char* p, u64 len);

// original code
void sub_14066c4c0(void* model);
void sub_14066c540(void* name);
void sub_14066cb50(void* desc);
void sub_14066df40(void* model, int v);
void sub_1406707a0(void* model);
u32 sub_140670220(void* model, HudEvent* ev);
u32 sub_140670b20(void* model, HudEvent* ev);
u64 sub_140673900(void** holder, GStr* name, u64 scope, void* desc);
u64 sub_140674b00(void** holder, GStr* name, u64 id, void* desc);
u64 sub_140675440(void** holder, GStr* name, u64 id);
void sub_1403d7940(void* p);
void* sub_14067e9c0(void* map, const char* key, u64 len);   // map<std::string, V>::find
void sub_1403a24b0(void* result, void* set, u64* key);      // set<u64>::insert (pair result)
}

namespace {

template <class T>
inline T& F(const void* p, std::uintptr_t off) {
    return GB_FIELD(T, p, off);
}

inline u8* P(const void* p, std::uintptr_t off) {
    return F<u8*>(p, off);
}

// Frees an allocated exception if its constructor throws (cleanup pad).
struct ExcFreeGuard {
    void* e;
    ~ExcFreeGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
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

[[noreturn]] void ThrowNotReentrant() {
    ThrowLogicError(GB_GP(const char, 0x140c96a00));  // "HUD model is not reentrant"
}

// std::map<u64, ...>::lower_bound over a tree header (+0x08 root, key at
// node +0x20, unsigned compare).
inline u8* LowerBound(u8* header, u64 key) {
    u8* x = P(header, 0x08);
    u8* y = header;
    while (x != nullptr) {
        if (F<u64>(x, 0x20) < key) {
            x = P(x, 0x18);
        } else {
            y = x;
            x = P(x, 0x10);
        }
    }
    return y;
}

inline u8* Find(u8* header, u64 key) {
    u8* y = LowerBound(header, key);
    if (y == header || key < F<u64>(y, 0x20)) return nullptr;
    return y;
}

inline bool StrEq(const u8* data, u64 len, const GStr* s) {
    if (len != s->len) return false;
    return len == 0 || memcmp(data, s->p, len) == 0;
}

// Local std::string handling (libstdc++ inline code of the original).
inline void StrInit(GStr* s) {
    s->p = s->buf;
    s->len = 0;
    s->buf[0] = 0;
}

inline void StrDispose(GStr* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

struct StrGuard {
    GStr* s;
    ~StrGuard() { StrDispose(s); }
};

inline void StrSetLiteral(GStr* s, const char* lit, u64 len) {
    s->p = s->buf;
    for (u64 i = 0; i < len; ++i) s->buf[i] = lit[i];
    s->buf[len] = 0;
    s->len = len;
}

inline void StrMove(GStr* dst, GStr* src) {
    dst->p = dst->buf;
    u64 len = src->len;
    if (src->p == src->buf) {
        u32 n = static_cast<u32>(len + 1) & 0x3f;
        for (u32 i = 0; i < n; ++i) dst->buf[i] = src->buf[i];
    } else {
        dst->p = src->p;
        dst->cap = src->cap;
    }
    dst->len = len;
    src->p = src->buf;
    src->buf[0] = 0;
    src->len = 0;
}


}  // namespace

namespace gt::testharness {

// 0x140672250
u64 HudModel_ReleasePressed(u8* model, u64 id) {
    u8* set_header = model + 0x130;
    u8* s = Find(set_header, id);
    if (s == nullptr) return 0;
    sub_140af1ff0(sub_140aec890(s, set_header), 0x28);
    F<u64>(model, 0x150) -= 1;

    u8* n = Find(model + 0x80, id);
    if (n != nullptr) {
        u8* it = static_cast<u8*>(sub_14067e9c0(model + 0xa8, F<const char*>(n, 0x80), F<u64>(n, 0x88)));
        HudEvent ev;
        ev.target.p = ev.target.buf;
        sub_1400883a0(&ev.target, F<const char*>(n, 0x40), F<u64>(n, 0x48));
        StrGuard g0{&ev.target};
        StrSetLiteral(&ev.kind, "release", 7);
        StrGuard g1{&ev.kind};
        ev.id = id;
        ev.value_48 = F<u64>(n, 0x38);
        ev.value_50 = (it != model + 0xb0) ? F<u64>(it, 0x40) : 0;
        ev.value_58 = F<u64>(n, 0x30);
        sub_140670b20(model, &ev);
    }
    return 1;
}

// 0x140674890
u64 HudModel_GetElement(u8** holder, const GStr* name, u64 id, u8* out) {
    u8* n = Find(*holder + 0x80, id);
    if (n == nullptr) return 0;
    if (!StrEq(F<const u8*>(n, 0x40), F<u64>(n, 0x48), name)) return 0;
    F<u64>(out, 0x00) = F<u64>(n, 0x28);
    F<u64>(out, 0x08) = F<u64>(n, 0x30);
    F<u64>(out, 0x10) = F<u64>(n, 0x38);
    sub_140ad2440(out + 0x18, n + 0x40);
    sub_140ad2440(out + 0x38, n + 0x60);
    sub_140ad2440(out + 0x58, n + 0x80);
    sub_140ad2440(out + 0x78, n + 0xa0);
    sub_140ad2440(out + 0x98, n + 0xc0);
    sub_140ad2440(out + 0xb8, n + 0xe0);
    sub_140ad2440(out + 0xd8, n + 0x100);
    for (std::uintptr_t o = 0; o < 0x30; o += 8) F<u64>(out, 0xf8 + o) = F<u64>(n, 0x120 + o);
    F<u64>(out, 0x128) = F<u64>(n, 0x150);
    F<u64>(out, 0x130) = F<u64>(n, 0x158);
    F<u64>(out, 0x138) = F<u64>(n, 0x160);
    F<u64>(out, 0x140) = F<u64>(n, 0x168);
    F<u32>(out, 0x150) = F<u32>(n, 0x178);
    F<u64>(out, 0x148) = F<u64>(n, 0x170);
    F<u32>(out, 0x154) = F<u32>(n, 0x17c);
    F<u32>(out, 0x158) = F<u32>(n, 0x180);
    F<u8>(out, 0x15c) = F<u8>(n, 0x184);
    F<u8>(out, 0x15d) = F<u8>(n, 0x185);
    F<u8>(out, 0x15e) = F<u8>(n, 0x186);
    F<u8>(out, 0x15f) = F<u8>(n, 0x187);
    sub_140ad2440(out + 0x160, n + 0x188);
    F<u64>(out, 0x180) = F<u64>(n, 0x1a8);
    F<u64>(out, 0x188) = F<u64>(n, 0x1b0);
    u8* ctrl = P(n, 0x1b8);
    if (ctrl != P(out, 0x190)) {
        if (ctrl != nullptr) {
            int old = __atomic_fetch_add(reinterpret_cast<int*>(ctrl + 8), 1, __ATOMIC_ACQ_REL);
            if (old == 0x7fffffff) __builtin_trap();  // ud2
        }
        u8* prev = P(out, 0x190);
        if (prev != nullptr) sub_1400057b0(prev);
        F<u8*>(out, 0x190) = ctrl;
    }
    return 1;
}

// 0x140675440
u64 HudModel_RemoveElement(u8** holder, const GStr* name, u64 id) {
    u8* m = *holder;
    u8 busy = F<u8>(m, 0x58);
    if (busy != 0) ThrowNotReentrant();
    if (F<u8*>(m, 0x30) != nullptr) {
        u8* y = LowerBound(m + 0x28, id);
        if (y != m + 0x28 && id >= F<u64>(y, 0x20)) return busy;
    }
    u8* n = Find(m + 0x80, id);
    if (n == nullptr) return busy;
    if (!StrEq(F<const u8*>(n, 0x40), F<u64>(n, 0x48), name)) return busy;
    sub_14066c4c0(m);
    u8* mm = *holder;
    u8* s = Find(mm + 0x130, id);
    if (s != nullptr) {
        sub_140af1ff0(sub_140aec890(s, mm + 0x130), 0x28);
        F<u64>(mm, 0x150) -= 1;
        mm = *holder;
    }
    if (F<u64>(mm, 0x2c8) == id) {
        F<u64>(mm, 0x2c8) = 0;
        F<u64>(mm, 0x2d8) = 0;
    }
    if (F<u64>(mm, 0x2d0) == id) F<u64>(mm, 0x2d0) = 0;
    u8* node = static_cast<u8*>(sub_140aec890(n, mm + 0x80));
    sub_1403d7940(node + 0x60);
    sub_140acf650(node + 0x40);
    sub_140af1ff0(node, 0x1c0);
    F<u64>(mm, 0xa0) -= 1;
    sub_1406707a0(*holder);
    return 1;
}

// 0x140675960
u64 HudModel_RemoveFocused(u8** holder, const GStr* name, u64 id) {
    bool same = F<u64>(*holder, 0x2c8) == id;
    if (!(same && id != 0)) return 0;
    return sub_140675440(reinterpret_cast<void**>(holder), const_cast<GStr*>(name), id);
}

// 0x140675990
u32 HudModel_CurrentEnabled(u8** holder) {
    u8* m = *holder;
    if (F<u64>(m, 0x2c8) != 0) return 1;
    if (F<u8*>(m, 0x88) == nullptr) return 0;
    u64 key = F<u64>(m, 0x2d0);
    u8* y = LowerBound(m + 0x80, key);
    if (m + 0x80 == y || key < F<u64>(y, 0x20)) return 0;
    return F<u8>(y, 0x184);
}

// 0x140675a20
u32 HudModel_HoveredFlag(u8** holder) {
    u8* m = *holder;
    if (F<u8*>(m, 0x88) == nullptr) return 0;
    u64 key = F<u64>(m, 0x2d0);
    u8* y = LowerBound(m + 0x80, key);
    if (m + 0x80 == y || key < F<u64>(y, 0x20)) return 0;
    return F<u8>(y, 0x184);
}

// 0x140675aa0
u64 HudModel_RegisterAlias(u8** holder, GStr* name, u64 scope, u8* desc) {
    sub_14066c540(name);
    sub_14066cb50(desc);
    u8* m = *holder;
    u8* header = m + 0x80;
    u8* n = F<u8*>(m, 0x90);
    for (;;) {
        if (header == n) {
            return sub_140673900(reinterpret_cast<void**>(holder), name, scope, desc);
        }
        u64 len = F<u64>(n, 0x88);
        if (len == F<u64>(desc, 0x28) && (len == 0 || memcmp(F<const void*>(n, 0x80), F<const void*>(desc, 0x20), len) == 0)) break;
        n = static_cast<u8*>(sub_140aec260(n));
    }
    if (!StrEq(F<const u8*>(n, 0x40), F<u64>(n, 0x48), name) || F<u64>(n, 0x38) != scope) {
        ThrowLogicError(GB_GP(const char, 0x140c96e40));  // "native UI alias already has a different owner or scope"
    }
    sub_140674b00(reinterpret_cast<void**>(holder), name, F<u64>(n, 0x28), desc);
    return F<u64>(n, 0x28);
}

// 0x140676340
u32 HudModel_ClearFocusName(u8** holder, const GStr* name) {
    u8* m = *holder;
    u8 busy = F<u8>(m, 0x58);
    if (busy != 0) ThrowNotReentrant();
    u64 len = F<u64>(m, 0x280);
    if (len == 0) return busy;
    if (len != name->len) return busy;
    if (memcmp(F<const void*>(m, 0x278), name->p, len) != 0) return busy;
    sub_14066df40(m, 1);
    u8* a = *holder;
    *P(a, 0x278) = 0;
    F<u64>(a, 0x280) = 0;
    F<u8>(*holder, 0x2b1) = 0;
    return 1;
}

// 0x140677860
bool HudModel_WorldMenuFocused(u8** holder) {
    u8* m = *holder;
    u64 len = F<u64>(m, 0x280);
    if (len == 0) return false;
    if (F<u64>(m, 0x1e8) == 0) return false;
    u8* header = m + 0x80;
    u8* n = F<u8*>(m, 0x90);
    if (n == header) return false;
    for (;;) {
        if (len == F<u64>(n, 0x48) && memcmp(F<const void*>(n, 0x40), F<const void*>(m, 0x278), len) == 0 &&
            F<u64>(n, 0x88) == 0x11) {
            const u8* s = P(n, 0x80);
            if (((F<u64>(s, 0) ^ 0x656d5f646c726f77ULL) | (F<u64>(s, 8) ^ 0x65657263732e756eULL)) == 0 &&
                s[0x10] == 0x6e && F<u8>(n, 0x184) != 0) {
                return header != n;  // "world_menu.screen"
            }
        }
        n = static_cast<u8*>(sub_140aec260(n));
        if (header == n) return false;
    }
}

// 0x140678e00
u64 HudModel_CountByName(u8** holder, const GStr* name) {
    u64 len = name->len;
    u8* m = *holder;
    if (len == 0) return F<u64>(m, 0xa0);
    u8* n = F<u8*>(m, 0x90);
    u8* header = m + 0x80;
    if (header == n) return 0;
    u64 count = 0;
    do {
        if (len == F<u64>(n, 0x48)) {
            count += (memcmp(F<const void*>(n, 0x40), name->p, len) == 0) ? 1 : 0;
        }
        n = static_cast<u8*>(sub_140aec260(n));
    } while (header != n);
    return count;
}

// 0x1406796c0
u32 HudModel_Press(u8** holder, u64 id, u64 value_50, u64 value_58) {
    u64 key = id;  // the original keeps the id in its stack home (&key below)
    u8* n = Find(*holder + 0x80, key);
    if (n == nullptr) return 0;
    HudEvent ev;
    ev.target.p = ev.target.buf;
    sub_1400883a0(&ev.target, F<const char*>(n, 0x40), F<u64>(n, 0x48));
    StrGuard g0{&ev.target};
    ev.id = key;
    ev.value_48 = F<u64>(n, 0x38);
    StrSetLiteral(&ev.kind, "press", 5);
    StrGuard g1{&ev.kind};
    ev.value_50 = value_50;
    ev.value_58 = value_58;
    u32 r = sub_140670220(*holder, &ev);
    if (static_cast<u8>(r) != 0) {
        u8* m = *holder;
        if (Find(m + 0x130, key) == nullptr) {
            {
                HudEvent ev2;
                StrMove(&ev2.target, &ev.target);
                StrGuard h0{&ev2.target};
                StrMove(&ev2.kind, &ev.kind);
                StrGuard h1{&ev2.kind};
                ev2.id = ev.id;
                ev2.value_48 = ev.value_48;
                ev2.value_50 = ev.value_50;
                ev2.value_58 = ev.value_58;
                r = sub_140670b20(m, &ev2);
            }  // ev2 strings destroyed here (kind, then target)
            if (static_cast<u8>(r) != 0) {
                alignas(16) u8 pair[16];
                sub_1403a24b0(pair, *holder + 0x128, &key);
            }
        }
    }
    return r;
}

// 0x140679a50
u32 HudModel_Click(u8** holder, u64 id, u64 value_50, u64 value_58) {
    u8* n = Find(*holder + 0x80, id);
    if (n == nullptr) return 0;
    HudEvent ev;
    ev.target.p = ev.target.buf;
    sub_1400883a0(&ev.target, F<const char*>(n, 0x40), F<u64>(n, 0x48));
    StrGuard g0{&ev.target};
    StrSetLiteral(&ev.kind, "click", 5);
    StrGuard g1{&ev.kind};
    ev.id = id;
    ev.value_48 = F<u64>(n, 0x38);
    ev.value_50 = value_50;
    ev.value_58 = value_58;
    u32 r = sub_140670220(*holder, &ev);
    if (static_cast<u8>(r) != 0) {
        u8* m = *holder;
        HudEvent ev2;
        StrMove(&ev2.target, &ev.target);
        StrGuard h0{&ev2.target};
        StrMove(&ev2.kind, &ev.kind);
        StrGuard h1{&ev2.kind};
        ev2.id = ev.id;
        ev2.value_48 = ev.value_48;
        ev2.value_50 = ev.value_50;
        ev2.value_58 = ev.value_58;
        r = sub_140670b20(m, &ev2);
    }
    return r;
}

// 0x14067a5b0
void HudModel_SetFontOwner(u8** holder, u64* owner /* shared_ptr: ptr, ctrl */) {
    u8* m = *holder;
    if (F<u8>(m, 0x58) != 0) ThrowNotReentrant();
    u64 ptr = owner[0];
    if (ptr == 0) {
        void* ex = sub_140af2120(0x10);
        {
            ExcFreeGuard g{ex};
            sub_140ac6080(ex, GB_GP(const char, 0x140c96f98));  // "UI font owner is required"
            g.e = nullptr;
        }
        sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
    }
    if (F<u64>(m, 0) == ptr) return;
    u64 rev = F<u64>(m, 0x2c0);
    if (rev == 0x7fffffffffffffffULL) {
        void* ex = sub_140af2120(0x10);
        {
            ExcFreeGuard g{ex};
            sub_140ac2970(ex, GB_GP(const char, 0x140c96a42));  // "UI revision exhausted"
            g.e = nullptr;
        }
        sub_140af2760(ex, GB_G(void*, 0x140d06a90), reinterpret_cast<void*>(&sub_140ac2ad0));
    }
    u64 ctrl_new = owner[1];
    F<u64>(m, 0x2c0) = rev + 1;
    owner[0] = 0;
    owner[1] = 0;
    u8* ctrl = P(m, 0x08);
    F<u64>(m, 0x00) = ptr;
    F<u64>(m, 0x08) = ctrl_new;
    if (ctrl == nullptr) return;
    if (*reinterpret_cast<volatile u64*>(ctrl + 8) == 0x100000001ULL) {
        F<u64>(ctrl, 8) = 0;
        GB_VCALL(void(void*), ctrl, 0x10)(ctrl);  // _M_dispose
        GB_VCALL(void(void*), ctrl, 0x18)(ctrl);  // _M_destroy
        return;
    }
    if (__atomic_sub_fetch(reinterpret_cast<int*>(ctrl + 8), 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(ctrl);
    }
}

}  // namespace gt::testharness

GB_HOOK(0x140672250, gt::testharness::HudModel_ReleasePressed)
GB_HOOK(0x140674890, gt::testharness::HudModel_GetElement)
GB_HOOK(0x140675440, gt::testharness::HudModel_RemoveElement)
GB_HOOK(0x140675960, gt::testharness::HudModel_RemoveFocused)
GB_HOOK(0x140675990, gt::testharness::HudModel_CurrentEnabled)
GB_HOOK(0x140675a20, gt::testharness::HudModel_HoveredFlag)
GB_HOOK(0x140675aa0, gt::testharness::HudModel_RegisterAlias)
GB_HOOK(0x140676340, gt::testharness::HudModel_ClearFocusName)
GB_HOOK(0x140677860, gt::testharness::HudModel_WorldMenuFocused)
GB_HOOK(0x140678e00, gt::testharness::HudModel_CountByName)
GB_HOOK(0x1406796c0, gt::testharness::HudModel_Press)
GB_HOOK(0x140679a50, gt::testharness::HudModel_Click)
GB_HOOK(0x14067a5b0, gt::testharness::HudModel_SetFontOwner)
