// Batch gt-0349 (work/batches.json index 348): gt-app functions at
// 0x140579270 .. 0x140584005 (menus / HUD / GUI components).
//
// gt::ClientLuaUINative::Implementation helpers (surface maps, widget lambdas
// of BuildWidget, Implementation reset / deleter) and the boost::function
// managers / invokers of gt::ClientLuaDialogRenderComponent::OnAdd.
//
// Names from RTTI type names referenced by the managers:
//   0x140c83930  BuildWidget(shared_ptr<Surface> const&, ClientLuaUIWidget const&)::{lambda(VariantList*)#5}
//   0x140c84150  boost::_bi::bind_t<void, mf1<void, ClientLuaDialogRenderComponent, VariantList*>, ...>
//   0x140c84140  ClientLuaDialogRenderComponent::OnAdd(Entity*)::{lambda(Entity*)#1}
//   0x140c84130  ClientLuaDialogRenderComponent::OnAdd(Entity*)::{lambda(VariantList*)#1}
//   0x140c84120  ClientLuaDialogRenderComponent::OnAdd(Entity*)::{lambda(VariantList*)#2}
//
// Translated from rebuild-asm/text/chunks/140579270.asm and out/cache/text.dis,
// landing pads / catch ranges from the LSDA (gb-analysis-scratch/b258/lsda.py),
// Hex-Rays only as a guide.  Skipped functions: see work/manifest/batch_348.json.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_inventory.hpp>

#include "../../include_pending/batch_348_types.hpp"

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2030(std::uint64_t size);                                // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                        // operator delete(void*, size_t)
bool sub_140a847f0(const void* a, const void* b);                       // type_info::operator==
void sub_140077ce0(void* ctrl);              // _Sp_counted_base::_M_release_last_use_cold
void sub_1400057b0(void* ctrl);              // _Sp_counted_base::_M_release
void sub_14008c2e0(void* ctrl);              // _Sp_counted_base::_M_weak_release
void sub_140001a90(void* ctrl);              // boost sp_counted_base::release
void sub_1400888e0(void* body, void* lock);  // connection_body::dec_slot_refcount
void sub_140acf650(void* str);               // string::_M_dispose
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t len1, const char* s,
                    std::uint64_t len2);     // string::_M_replace
void sub_140075c40(void* str, const char* s, void* alloc);  // string(const char*, const allocator&)

// game / Proton
void sub_1400111d0(void* app);                                   // App::App
void sub_14008d190(void* sig, void* vlist);                      // signal(VariantList*)
void sub_140006e40(void* p);
void sub_140576fc0(void* node);                                  // map<u64, ...>::_M_erase
void sub_140678ea0(void* a, void* b, void* c, std::uint8_t d, std::uint8_t e);
bool sub_140679a50(void* a, std::uint64_t key, std::uint64_t b, std::uint64_t c);
void* sub_14067e9c0(void* tree, std::uint64_t a, std::uint64_t b);
bool sub_140672250(void* a, std::uint64_t key);
void* sub_140008d50();                                           // GetApp
void* sub_1405faaa0(gt::inventory::Vec2f* out, void* ent);
void* sub_1405fa930(gt::inventory::Vec2f* out, void* ent);
void* sub_1405c0e40(gt::inventory::Vec2f* out, const gt::inventory::Vec2f* in, std::uint32_t k);
std::uint32_t sub_1405f3040(void* ent);
void* sub_140575750(void* impl);
void sub_1405f0840(void* a, void* b);
void sub_14067eac0(void* a, void* zero32);
void sub_1405f0550(void* p);
void sub_1400f39b0(void* list, void* variant);                   // VariantList(Variant)
void sub_140622750(void* variant);                               // ~Variant
void sub_1405ec2b0(void* ent, void* fn, void* vlist, void* var);
void sub_14047b340(void* req, std::int32_t b);
void* sub_1405e98f0(void* ent, void* name);                      // component by name
void* sub_1405cfad0(void* vardb, void* name);                    // VariantDB::GetVar
void sub_140088ca0(void* sig, void* variant);                    // fire Variant changed signal
void* sub_14057e9b0(void* impl_holder);                          // converted below
}

namespace gt::ui {

namespace {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using i32 = std::int32_t;
using i64 = std::int64_t;
using u64 = std::uint64_t;
using gt::inventory::CxxString;
using gt::inventory::Vec2f;
using b348::Variant48;
using b348::VariantList8;

template <class T>
inline T& F(void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

// std::weak_ptr::lock (_M_add_ref_lock_nothrow) on control block c; traps on
// use-count overflow like the original (ud2).
inline bool StdLock(u8* c) {
    i32* use = reinterpret_cast<i32*>(c + 0x8);
    i32 cur = __atomic_load_n(use, __ATOMIC_RELAXED);
    for (;;) {
        if (cur == 0) return false;
        if (__atomic_compare_exchange_n(use, &cur, cur + 1, false, __ATOMIC_SEQ_CST, __ATOMIC_RELAXED))
            break;
    }
    if (cur == 0x7fffffff) __builtin_trap();
    return true;
}

// shared_ptr<T>::~shared_ptr on control block c (libstdc++ _M_release, inline).
inline void StdRelease(u8* c) {
    u64* both = reinterpret_cast<u64*>(c + 0x8);
    if (__atomic_load_n(both, __ATOMIC_RELAXED) == 0x100000001ull) {
        __atomic_store_n(both, 0, __ATOMIC_RELAXED);
        GB_VCALL(void(void*), c, 0x10)(c);  // _M_dispose
        GB_VCALL(void(void*), c, 0x18)(c);  // _M_destroy
    } else if (__atomic_sub_fetch(reinterpret_cast<i32*>(c + 0x8), 1, __ATOMIC_SEQ_CST) == 0) {
        sub_140077ce0(c);
    }
}

// sp_counted_base::destroy, devirtualised against the default implementation
// (0x1400014a0 == `delete this` through slot +0x8).
inline void DestroyDevirt(u8* c, u64 default_destroy_va) {
    void* fn = F<void*>(F<u8*>(c, 0x0), 0x18);
    if (GB_RUNTIME_TO_VA(fn) == default_destroy_va)
        GB_VCALL(void(void*), c, 0x8)(c);
    else
        reinterpret_cast<void (*)(void*)>(fn)(c);
}

// weak count release (+0x0c) with the devirtualised destroy.
inline void WeakReleaseDevirt(u8* c) {
    if (c != nullptr && __atomic_sub_fetch(reinterpret_cast<i32*>(c + 0xc), 1, __ATOMIC_SEQ_CST) == 0)
        DestroyDevirt(c, 0x1400014a0ull);
}

// std::map<u64, ...>::lower_bound (key at node +0x20) from the header.
inline u8* MapLowerBound(u8* header, u64 key) {
    u8* x = F<u8*>(header, 0x8);
    u8* y = header;
    while (x != nullptr) {
        if (F<u64>(x, 0x20) < key) {
            x = F<u8*>(x, 0x18);
        } else {
            y = x;
            x = F<u8*>(x, 0x10);
        }
    }
    return y;
}

// std::map::_M_erase of a subtree (0x38-byte nodes).
inline void EraseTree(u8* x) {
    while (x != nullptr) {
        sub_140576fc0(F<u8*>(x, 0x18));
        u8* left = F<u8*>(x, 0x10);
        sub_140af1ff0(x, 0x38);
        x = left;
    }
}

inline void InitSso(CxxString& s, const char* text, u64 n) {
    s.ptr = s.buf;
    std::memcpy(s.buf, text, n);
    s.buf[n] = 0;
    s.length = n;
}
inline void DisposeInline(CxxString& s) {
    if (s.ptr != s.buf) sub_140af1ff0(s.ptr, s.capacity + 1);
}

// Unwind-only cleanups (the original landing pads).
struct StrPad {
    CxxString* s;
    bool armed;
    ~StrPad() {
        if (armed) sub_140acf650(s);
    }
};
struct VarPad {
    void* v;
    bool armed;
    ~VarPad() {
        if (armed) sub_140622750(v);
    }
};
struct ListPad {
    VariantList8* l;
    bool armed;
    ~ListPad() {
        if (!armed) return;
        Variant48* p = &l->v[8];
        do {
            --p;
            sub_140622750(p);
        } while (p != &l->v[0]);
    }
};
struct ReleasePad {  // shared_ptr held by a lambda: _M_release on unwind
    u8* c;
    bool armed;
    ~ReleasePad() {
        if (armed) sub_1400057b0(c);
    }
};

// Inline boost::function get_functor_type / check_functor_type tails.
inline void StoreType(u8* out, const void* ti) {
    F<const void*>(out, 0) = ti;
    F<u16>(out, 0x8) = 0;
}

// Manager of a locally stored closure {weak_ptr (ptr, ctrl), u64}.
inline void ManageWeakClosure(u8* in, u8* out, u32 op, const void* ti) {
    if (op == 4) {
        StoreType(out, ti);
        return;
    }
    if (op <= 1) {
        u8* c = F<u8*>(in, 0x8);
        std::memcpy(out, in, 16);
        if (c != nullptr && __atomic_add_fetch(reinterpret_cast<i32*>(c + 0xc), 1, __ATOMIC_SEQ_CST) == 0)
            __builtin_trap();
        F<u64>(out, 0x10) = F<u64>(in, 0x10);
        if (op == 1) {
            u8* src = F<u8*>(in, 0x8);
            if (src != nullptr) sub_14008c2e0(src);
        }
        return;
    }
    if (op == 2) {
        u8* c = F<u8*>(out, 0x8);
        if (c != nullptr && __atomic_sub_fetch(reinterpret_cast<i32*>(c + 0xc), 1, __ATOMIC_SEQ_CST) == 0)
            GB_VCALL(void(void*), c, 0x18)(c);
        return;
    }
    if (op == 3) {
        bool eq = sub_140a847f0(F<const void*>(out, 0), ti);
        F<u8*>(out, 0) = eq ? in : nullptr;
        return;
    }
    StoreType(out, ti);
}

// Implementation::ResetSurface (inlined three times in 0x14057e9b0).
inline void ResetSurface(u8** holder, std::uintptr_t off) {
    u8* o = *holder;
    u8* s = F<u8*>(o, off);
    sub_140678ea0(F<void*>(s, 0x20), s, F<void*>(s, 0x40), 0, 0);
    sub_140006e40(F<u8*>(o, off) + 0xe8);
    sub_140006e40(F<u8*>(o, off) + 0xf8);
    u8* rsi = F<u8*>(o, off);
    if (F<void*>(rsi, 0x30) != nullptr && F<void*>(rsi, 0x38) != nullptr) {
        sub_1405f0840(F<void*>(rsi, 0x30), F<void*>(rsi, 0x38));
        rsi = F<u8*>(o, off);
    }
    u8* x = F<u8*>(rsi, 0xc8);
    F<u64>(rsi, 0x30) = 0;
    F<u64>(rsi, 0x38) = 0;
    EraseTree(x);
    u8* rdx = F<u8*>(o, off);
    F<u64>(rsi, 0xe0) = 0;
    F<u8*>(rsi, 0xd0) = rsi + 0xc0;
    F<u8*>(rsi, 0xd8) = rsi + 0xc0;
    F<u64>(rsi, 0xc8) = 0;
    F<u64>(rdx, 0x48) = 0;
}

// Lambda body shared by 0x1405795b0 / 0x140579700: clears a surface's tree.
inline void ClearSurfaceLocked(u8* s, bool both_words) {
    u8* x = F<u8*>(s, 0xc8);
    if (both_words) F<u64>(s, 0x30) = 0;
    F<u64>(s, 0x38) = 0;
    EraseTree(x);
    void* r8 = F<void*>(s, 0x40);
    void* rcx = F<void*>(s, 0x20);
    F<u64>(s, 0xc8) = 0;
    F<u8*>(s, 0xd0) = s + 0xc0;
    F<u8*>(s, 0xd8) = s + 0xc0;
    F<u64>(s, 0xe0) = 0;
    F<u64>(s, 0x48) = 0;
    try {
        sub_140678ea0(rcx, s, r8, 0, 0);
    } catch (...) {
    }
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x140579270: position of the entry `key` in the first of the three surfaces
// (impl +0x70/+0x80/+0x90, shared_ptr copies) whose map contains it.
u32 sub_140579270(u8** holder, u64 key, float* out_x, float* out_y) {
    struct Copies {
        u8* p[3][2];
        bool armed;
        ~Copies() {
            if (!armed) return;
            for (int i = 2; i >= 0; --i)
                if (p[i][1] != nullptr) sub_1400057b0(p[i][1]);
        }
    } sp;
    sp.armed = false;
    for (int i = 0; i < 3; ++i) {
        u8* o = *holder;
        std::memcpy(sp.p[i], o + 0x70 + 0x10 * i, 16);
        u8* c = sp.p[i][1];
        if (c != nullptr && __atomic_fetch_add(reinterpret_cast<i32*>(c + 0x8), 1, __ATOMIC_SEQ_CST) == 0x7fffffff)
            __builtin_trap();
    }
    sp.armed = true;

    for (int i = 0; i < 3; ++i) {
        u8* s = sp.p[i][0];
        u8* header = s + 0xc0;
        if (F<u8*>(s, 0xc8) == nullptr) continue;
        u8* y = MapLowerBound(header, key);
        if (header == y || key < F<u64>(y, 0x20) || F<u64>(s, 0x30) == 0) continue;

        Vec2f pos;
        Vec2f size;
        sub_1405faaa0(&pos, F<void*>(y, 0x28));
        sub_1405fa930(&size, F<void*>(y, 0x28));
        u8* p = F<u8*>(F<u8*>(y, 0x28), 0xd0);
        float ys = size.y * 0.5f + pos.y;
        float xs = 0.5f * size.x + pos.x;
        while (p != nullptr) {
            u32 k = sub_1405f3040(p);
            Vec2f t28;
            Vec2f t27;
            Vec2f t29;
            sub_1405fa930(&t28, p);
            sub_1405c0e40(&t27, &t28, k);
            sub_1405faaa0(&t29, p);
            p = F<u8*>(p, 0xd0);
            xs = xs + (t29.x - t27.x);
            ys = ys + (t29.y - t27.y);
        }
        *out_x = xs;
        *out_y = ys;
        sp.armed = false;
        for (int j = 2; j >= 0; --j)
            if (sp.p[j][1] != nullptr) StdRelease(sp.p[j][1]);
        return 1;
    }
    sp.armed = false;
    for (int j = 2; j >= 0; --j)
        if (sp.p[j][1] != nullptr) StdRelease(sp.p[j][1]);
    return 0;
}

// 0x1405795b0: lambda {Surface*, weak_ptr}: clear the surface (+0x30/+0x38).
void sub_1405795b0(u8* closure) noexcept {
    u8* c = F<u8*>(closure, 0x8);
    if (c == nullptr) return;
    if (!StdLock(c)) return;
    if (F<i32>(c, 0x8) != 0) {
        u8* s = F<u8*>(closure, 0x0);
        if (s != nullptr) ClearSurfaceLocked(s, true);
    }
    StdRelease(c);
}

// 0x140579700: same lambda variant, clears only +0x38.
void sub_140579700(u8* closure) noexcept {
    u8* c = F<u8*>(closure, 0x8);
    if (c == nullptr) return;
    if (!StdLock(c)) return;
    if (F<i32>(c, 0x8) != 0) {
        u8* s = F<u8*>(closure, 0x0);
        if (s != nullptr) ClearSurfaceLocked(s, false);
    }
    StdRelease(c);
}

// 0x140579850: boost::function manager of BuildWidget lambda #5 (heap closure,
// 0x38 bytes: {ptr, weak ctrl, u64 x3, ptr, shared ctrl}).
void BuildWidgetLambda5_Manager(u8* in, u8* out, u32 op) {
    const void* ti = GB_GP(const void, 0x140c83930);
    if (op == 4) {
        StoreType(out, ti);
        return;
    }
    if (op == 0) {
        u8* src = F<u8*>(in, 0);
        u8* n = static_cast<u8*>(sub_140af2030(0x38));
        std::memcpy(n, src, 16);
        u8* w = F<u8*>(src, 0x8);
        if (w != nullptr && __atomic_add_fetch(reinterpret_cast<i32*>(w + 0xc), 1, __ATOMIC_SEQ_CST) == 0)
            __builtin_trap();
        std::memcpy(n + 0x10, src + 0x10, 16);
        F<u64>(n, 0x20) = F<u64>(src, 0x20);
        std::memcpy(n + 0x28, src + 0x28, 16);
        u8* sc = F<u8*>(src, 0x30);
        if (sc != nullptr && __atomic_fetch_add(reinterpret_cast<i32*>(sc + 0x8), 1, __ATOMIC_SEQ_CST) == 0x7fffffff)
            __builtin_trap();
        F<u8*>(out, 0) = n;
        return;
    }
    if (op == 1) {
        F<u8*>(out, 0) = F<u8*>(in, 0);
        F<u8*>(in, 0) = nullptr;
        return;
    }
    if (op == 2) {
        u8* p = F<u8*>(out, 0);
        if (p != nullptr) {
            u8* sc = F<u8*>(p, 0x30);
            if (sc != nullptr) StdRelease(sc);
            u8* w = F<u8*>(p, 0x8);
            if (w != nullptr && __atomic_sub_fetch(reinterpret_cast<i32*>(w + 0xc), 1, __ATOMIC_SEQ_CST) == 0)
                GB_VCALL(void(void*), w, 0x18)(w);
            sub_140af1ff0(p, 0x38);
        }
        F<u8*>(out, 0) = nullptr;
        return;
    }
    if (op == 3) {
        bool eq = sub_140a847f0(F<const void*>(out, 0), ti);
        F<u8*>(out, 0) = eq ? F<u8*>(in, 0) : nullptr;
        return;
    }
    StoreType(out, ti);
}

// 0x140579a50: lambda invoker (closure {Surface*, weak ctrl, key, a, b, state*}):
// when the entry still matches, decays the state's float towards its target.
void sub_140579a50(u8** buf) {
    u8* cl = *buf;
    u8* c = F<u8*>(cl, 0x8);
    if (c == nullptr) return;
    if (!StdLock(c)) return;
    if (F<i32>(c, 0x8) != 0 && F<u8*>(cl, 0x0) != nullptr) {
        u8* s = F<u8*>(F<u8*>(cl, 0x0), 0x20);
        u8* m = *reinterpret_cast<u8**>(s);
        if (F<u8*>(m, 0x88) != nullptr) {
            u64 key = F<u64>(cl, 0x10);
            u8* header = m + 0x80;
            u8* y = MapLowerBound(header, key);
            if (header != y && key >= F<u64>(y, 0x20) && F<u64>(cl, 0x18) == F<u64>(y, 0x30)) {
                u64 b = F<u64>(cl, 0x20);
                ReleasePad pad{c, true};
                u8* it = static_cast<u8*>(sub_14067e9c0(m + 0xa8, F<u64>(y, 0x80), F<u64>(y, 0x88)));
                if (it != m + 0xb0 && b == F<u64>(it, 0x40)) {
                    if (sub_140672250(m, key)) {
                        u8* st = F<u8*>(cl, 0x28);
                        if (st != nullptr) {
                            u32 now = F<u32>(sub_140008d50(), 0x1cc);
                            float prev = F<float>(st, 0x4);
                            u32 d = now - F<u32>(st, 0x8);
                            F<u32>(st, 0x8) = now;
                            float x = static_cast<float>(static_cast<i64>(static_cast<u64>(d))) / 85.0f;
                            float cur = F<float>(st, 0x0);
                            float mn = (x < 1.0f) ? x : 1.0f;  // minss x, 1.0
                            F<float>(st, 0x4) = 1.0f;
                            float k = 1.0f - mn;
                            F<float>(st, 0x0) = ((cur - prev) * k) * k + prev;
                        }
                    }
                }
                pad.armed = false;
            }
        }
    }
    StdRelease(c);
}

// 0x140579c90: lambda invoker (closure {Surface*, weak ctrl, key, a, b,
// flag*, ..., std::function<void()> +0x38}).
void sub_140579c90(u8** buf) {
    u8* cl = *buf;
    u8* c = F<u8*>(cl, 0x8);
    if (c == nullptr) return;
    if (!StdLock(c)) return;
    u8* s = F<u8*>(cl, 0x0);
    if (F<i32>(c, 0x8) == 0 || s == nullptr) {
        sub_1400057b0(c);
        return;
    }
    if (F<u64>(s, 0x30) != 0 && F<u64>(s, 0x38) != 0 && F<u8>(s, 0xb0) != 0) {
        u64 b = F<u64>(cl, 0x20);
        if (F<u64>(s, 0x40) == b) {
            ReleasePad pad{c, true};
            if (sub_140679a50(F<void*>(s, 0x20), F<u64>(cl, 0x10), b, F<u64>(cl, 0x18))) {
                u8* p = F<u8*>(cl, 0x28);
                if (p != nullptr) {
                    F<u8>(p, 0x10) = 1;
                    F<u32>(p, 0xc) = F<u32>(sub_140008d50(), 0x1cc);
                }
                if (F<void*>(cl, 0x48) != nullptr) {
                    using InvokeFn = void (*)(void*);
                    F<InvokeFn>(cl, 0x50)(cl + 0x38);
                }
                pad.armed = false;
                sub_1400057b0(c);
                return;
            }
            pad.armed = false;
        }
    }
    StdRelease(c);
}

// 0x140579df0: lambda {u64[2]*, weak ctrl}: clears the pointee when alive.
void sub_140579df0(u8* closure) {
    u8* c = F<u8*>(closure, 0x8);
    if (c == nullptr) return;
    if (!StdLock(c)) return;
    if (F<i32>(c, 0x8) != 0) {
        u8* o = F<u8*>(closure, 0x0);
        if (o != nullptr) {
            F<u64>(o, 0x0) = 0;
            F<u64>(o, 0x8) = 0;
        }
    }
    StdRelease(c);
}

// 0x140579ea0: destructor body (two boost connections +0xf8/+0x108 with weak
// counts +0x100/+0x110, map +0xd0, shared_ptr +0x30, string +0x10).
void sub_140579ea0(u8* self) noexcept {
    sub_140006e40(self + 0x108);
    WeakReleaseDevirt(F<u8*>(self, 0x110));
    sub_140006e40(self + 0xf8);
    WeakReleaseDevirt(F<u8*>(self, 0x100));
    EraseTree(F<u8*>(self, 0xd8));
    u8* c = F<u8*>(self, 0x38);
    if (c != nullptr) StdRelease(c);
    DisposeInline(F<CxxString>(self, 0x10));
}

// 0x14057e010: lambda: "OnRender" on the impl's render entity with
// VariantList{vec2(0, 0)} named "pos2d".
void sub_14057e010(u8** closure) {
    u8* o = *closure;
    if (F<u8>(o, 0xc0) == 0) return;
    void* ent = F<void*>(o, 0xb8);
    if (ent == nullptr || F<void*>(F<u8*>(o, 0x90), 0x30) != ent) return;

    Variant48 v;
    v.str.ptr = v.str.buf;
    v.str.buf[0] = 0;
    v.str.length = 0;
    v.sig = nullptr;
    v.type = 3;
    F<u64>(&v, 0x10) = 0;
    VariantList8 list;
    {
        VarPad vp{&v, true};
        sub_1400f39b0(&list, &v);
        vp.armed = false;
    }
    ListPad lp{&list, true};
    sub_140622750(&v);
    u8* ent2 = F<u8*>(*closure, 0xb8);
    char a1, a2;
    CxxString s_pos;
    sub_140075c40(&s_pos, GB_GP(const char, 0x140c82e3d), &a1);  // "pos2d"
    StrPad p1{&s_pos, true};
    CxxString s_fn;
    sub_140075c40(&s_fn, GB_GP(const char, 0x140c82e9a), &a2);  // "OnRender"
    StrPad p2{&s_fn, true};
    sub_1405ec2b0(ent2, &s_fn, &list, &s_pos);
    p2.armed = false;
    p1.armed = false;
    lp.armed = false;
    DisposeInline(s_fn);
    DisposeInline(s_pos);
    Variant48* p = &list.v[8];
    do {
        --p;
        sub_140622750(p);
    } while (p != &list.v[0]);
}

// 0x14057e9b0: Implementation reset (three surfaces, tree, render entity).
u8* sub_14057e9b0(u8** holder) {
    sub_140575750(*holder);
    ResetSurface(holder, 0x70);
    ResetSurface(holder, 0x80);
    ResetSurface(holder, 0x90);
    alignas(16) u8 zero32[32];
    std::memset(zero32, 0, sizeof(zero32));
    sub_14067eac0(F<void*>(*holder, 0x0), zero32);
    u8* o = *holder;
    u8* p = F<u8*>(o, 0xb8);
    F<u8>(o, 0xc0) = 0;
    F<u8*>(o, 0xb8) = nullptr;
    if (p != nullptr) {
        sub_1405f0550(p);
        sub_140af1ff0(p, 0xf8);
        o = *holder;
    }
    std::memset(o + 0xc1, 0, 12);  // qword +0xc1, dword +0xc9
    return o;
}

// 0x14057ecc0: unique_ptr<Implementation> deleter (0xd0-byte object).
void sub_14057ecc0(u8** holder) noexcept {
    try {
        ::sub_14057e9b0(holder);
    } catch (...) {
    }
    u8* o = *holder;
    if (o == nullptr) return;
    u8* p = F<u8*>(o, 0xb8);
    if (p != nullptr) {
        sub_1405f0550(p);
        sub_140af1ff0(p, 0xf8);
    }
    if (F<u8*>(o, 0xa8) != nullptr) sub_1400057b0(F<u8*>(o, 0xa8));
    if (F<u8*>(o, 0x98) != nullptr) sub_1400057b0(F<u8*>(o, 0x98));
    if (F<u8*>(o, 0x88) != nullptr) sub_1400057b0(F<u8*>(o, 0x88));
    if (F<u8*>(o, 0x78) != nullptr) StdRelease(F<u8*>(o, 0x78));
    using MgrFn = void (*)(void*, void*, i32);
    if (F<MgrFn>(o, 0x60) != nullptr) F<MgrFn>(o, 0x60)(o + 0x50, o + 0x50, 3);
    if (F<MgrFn>(o, 0x40) != nullptr) F<MgrFn>(o, 0x40)(o + 0x30, o + 0x30, 3);
    if (F<MgrFn>(o, 0x20) != nullptr) F<MgrFn>(o, 0x20)(o + 0x10, o + 0x10, 3);
    if (F<u8*>(o, 0x8) != nullptr) StdRelease(F<u8*>(o, 0x8));
    sub_140af1ff0(o, 0xd0);
}

// 0x14057fb20: lambda: fire signal (closure->+8) with app+0x9f0 cleared.
void sub_14057fb20(u8** closure, void* vlist) {
    void** slot = GB_G(void**, 0x140d04b70);  // &g_pApp
    u8* app = static_cast<u8*>(*slot);
    if (app == nullptr) {
        app = static_cast<u8*>(sub_140af2030(0x115f0));
        struct NewPad {
            void* p;
            ~NewPad() {
                if (p != nullptr) sub_140af1ff0(p, 0x115f0);
            }
        } np{app};
        sub_1400111d0(app);
        np.p = nullptr;
        *slot = app;
    }
    struct Restore {
        u8* app;
        u8 v;
        ~Restore() { app[0x9f0] = v; }
    } r{app, app[0x9f0]};
    app[0x9f0] = 0;
    sub_14008d190(F<void*>(*closure, 0x8), vlist);
}

// 0x14057fbc0: destructor body (scoped_connection +0x68/+0x70, strings
// +0x40 and +0x20).  Exceptions end in std::terminate as in the original.
void sub_14057fbc0(u8* self) noexcept {
    u8* w = F<u8*>(self, 0x70);
    if (w != nullptr) {
        i32* use = reinterpret_cast<i32*>(w + 0x8);
        i32 cur = __atomic_load_n(use, __ATOMIC_RELAXED);
        bool locked = false;
        for (;;) {
            if (cur == 0) break;
            if (__atomic_compare_exchange_n(use, &cur, cur + 1, false, __ATOMIC_SEQ_CST, __ATOMIC_RELAXED)) {
                locked = cur != 0;
                break;
            }
        }
        if (locked) {
            u8* body = F<u8*>(self, 0x68);
            if (body != nullptr) {
                b348::GcLock lk;
                lk.mutex = body;
                lk.buffer = lk.storage;
                lk.capacity = 10;
                lk.size = 0;
                GB_VCALL(void(void*), body, 0x18)(body);  // lock
                if (F<u8>(body, 0x18) != 0) {
                    F<u8>(body, 0x18) = 0;
                    sub_1400888e0(body, &lk);
                }
                GB_VCALL(void(void*), lk.mutex, 0x20)(lk.mutex);  // unlock
                if (lk.buffer != nullptr) {
                    if (lk.size != 0) {
                        u8* first = lk.buffer - 0x10;
                        u8* e = lk.buffer + (lk.size - 1) * 0x10;
                        while (first < e) {
                            u8* pc = F<u8*>(e, 0x8);
                            if (pc != nullptr &&
                                __atomic_sub_fetch(reinterpret_cast<i32*>(pc + 0x8), 1, __ATOMIC_SEQ_CST) == 0) {
                                GB_VCALL(void(void*), pc, 0x10)(pc);  // dispose
                                if (__atomic_sub_fetch(reinterpret_cast<i32*>(pc + 0xc), 1, __ATOMIC_SEQ_CST) == 0)
                                    DestroyDevirt(pc, GB_RUNTIME_TO_VA(GB_G(void*, 0x140d05610)));
                            }
                            e -= 0x10;
                        }
                    }
                    if (lk.capacity > 10) sub_140af1ff0(lk.buffer, lk.capacity << 4);
                }
            }
            sub_140001a90(w);
        }
        WeakReleaseDevirt(F<u8*>(self, 0x70));
    }
    DisposeInline(F<CxxString>(self, 0x40));
    DisposeInline(F<CxxString>(self, 0x20));
}

// 0x14057fe40: boost::function invoker of bind_t<void, mf1<void,
// ClientLuaDialogRenderComponent, VariantList*>, list2<value<T*>, arg<1>>>.
void DialogBindInvoke(u8* buf, void* vlist) {
    u64 fn = F<u64>(buf, 0x0);
    u8* self = F<u8*>(buf, 0x10) + F<u64>(buf, 0x8);
    if ((fn & 1) != 0) fn = *reinterpret_cast<u64*>(*reinterpret_cast<u8**>(self) + fn - 1);
    reinterpret_cast<void (*)(void*, void*)>(fn)(self, vlist);
}

// 0x14057fe60: sp_counted_impl dispose of an object at +0x10 whose destructor
// is devirtualised against 0x140080900 (boost weak count +0x20).
void sub_14057fe60(u8* self) {
    u8* obj = self + 0x10;
    void* d = F<void*>(F<u8*>(obj, 0x0), 0x0);
    if (GB_RUNTIME_TO_VA(d) != 0x140080900ull) {
        reinterpret_cast<void (*)(void*)>(d)(obj);
        return;
    }
    F<u8*>(obj, 0x0) = GB_G(u8*, 0x140d08a80) + 0x10;
    u8* c = F<u8*>(self, 0x20);
    if (c != nullptr && __atomic_sub_fetch(reinterpret_cast<i32*>(c + 0x8), 1, __ATOMIC_SEQ_CST) == 0) {
        GB_VCALL(void(void*), c, 0x10)(c);
        if (__atomic_sub_fetch(reinterpret_cast<i32*>(c + 0xc), 1, __ATOMIC_SEQ_CST) == 0)
            DestroyDevirt(c, 0x1400014a0ull);
    }
}

// 0x14057fef0: deleting destructor tail (0x28-byte object).
void sub_14057fef0(void* p) {
    sub_140af1ff0(p, 0x28);
}

// 0x14057ff00: builds a request block from (x, y, z) and calls 0x14047b340
// when the flag's low byte is set.
void sub_14057ff00(float a1, float a2, float a3, double a4, u32 flag) {
    if (static_cast<u8>(flag) == 0) return;
    b348::Request47b340 r;
    std::memset(r.zero_28, 0, sizeof(r.zero_28));
    r.xy[0] = static_cast<double>(a1);
    r.xy[1] = static_cast<double>(a2);
    r.zero_00 = 0;
    r.zero_68 = 0;
    r.zero_88 = 0;
    r.zero_90 = 0;
    r.zero_98 = 0;
    r.str_a0.ptr = r.str_a0.buf;
    r.str_a0.buf[0] = 0;
    r.str_a0.length = 0;
    r.str_c0.ptr = r.str_c0.buf;
    r.str_c0.buf[0] = 0;
    r.str_c0.length = 0;
    r.flag_84 = flag;
    r.flag_80 = flag;
    r.zz[0] = static_cast<double>(a3);
    r.zz[1] = static_cast<double>(a3);
    std::memcpy(&r.raw_70[0], &a4, 8);
    r.raw_70[1] = 0;
    StrPad pa{&r.str_a0, true};
    StrPad pc{&r.str_c0, true};
    sub_14047b340(&r, 0);
    pc.armed = false;
    pa.armed = false;
    DisposeInline(r.str_c0);
    DisposeInline(r.str_a0);
}

// 0x140580080: boost::function manager of the bind_t (locally stored, 24 bytes).
void DialogBind_Manager(u8* in, u8* out, u32 op) {
    const void* ti = GB_GP(const void, 0x140c84150);
    if (op == 4) {
        StoreType(out, ti);
        return;
    }
    if (op <= 1) {
        std::memcpy(out, in, 16);
        F<u64>(out, 0x10) = F<u64>(in, 0x10);
        return;
    }
    if (op == 2) return;
    if (op == 3) {
        bool eq = sub_140a847f0(F<const void*>(out, 0), ti);
        F<u8*>(out, 0) = eq ? in : nullptr;
        return;
    }
    StoreType(out, ti);
}

// 0x140580110 / 0x140580200 / 0x1405802f0: managers of the OnAdd lambdas.
void OnAddLambdaEntity1_Manager(u8* in, u8* out, u32 op) {
    ManageWeakClosure(in, out, op, GB_GP(const void, 0x140c84140));
}
void OnAddLambdaVariantList1_Manager(u8* in, u8* out, u32 op) {
    ManageWeakClosure(in, out, op, GB_GP(const void, 0x140c84130));
}
void OnAddLambdaVariantList2_Manager(u8* in, u8* out, u32 op) {
    ManageWeakClosure(in, out, op, GB_GP(const void, 0x140c84120));
}

// 0x1405803e0: ClientLuaDialogRenderComponent image/dialog failure: stores the
// message (+0x218 flag, +0x220 string) and disables every record's button
// ("Button2D"/"disabled" = 1) and filter ("FilterInput"/"mode" = 2).
void sub_1405803e0(u8* self, const char* msg) {
    F<u8>(self, 0x218) = 1;
    try {
        u64 n = std::strlen(msg);  // strlen import thunk 0x1409e1260
        sub_140acf670(self + 0x220, 0, F<u64>(self, 0x228), msg, n);
        u8* r = F<u8*>(self, 0x200);
        u8* end = F<u8*>(self, 0x208);
        for (; r != end; r += 0xb0) {
            void* ent = F<void*>(r, 0x90);
            if (ent == nullptr) continue;
            F<u64>(r, 0x98) = 0;
            F<u64>(r, 0xa0) = 0;
            CxxString s;
            StrPad pad{&s, false};
            InitSso(s, "Button2D", 8);
            pad.armed = true;
            u8* comp = static_cast<u8*>(sub_1405e98f0(ent, &s));
            pad.armed = false;
            DisposeInline(s);
            if (comp != nullptr) {
                InitSso(s, "disabled", 8);
                pad.armed = true;
                u8* v = static_cast<u8*>(sub_1405cfad0(comp + 0x40, &s));
                void* sig = F<void*>(v, 0x40);
                F<i32>(v, 0x0) = 5;
                F<u32>(v, 0x10) = 1;
                if (sig != nullptr) sub_140088ca0(F<void*>(sig, 0x8), v);
                pad.armed = false;
                DisposeInline(s);
            }
            void* ent2 = F<void*>(r, 0x90);
            InitSso(s, "FilterInput", 11);
            pad.armed = true;
            u8* comp2 = static_cast<u8*>(sub_1405e98f0(ent2, &s));
            pad.armed = false;
            DisposeInline(s);
            if (comp2 != nullptr) {
                InitSso(s, "mode", 4);
                pad.armed = true;
                u8* v = static_cast<u8*>(sub_1405cfad0(comp2 + 0x40, &s));
                void* sig = F<void*>(v, 0x40);
                F<i32>(v, 0x0) = 5;
                F<u32>(v, 0x10) = 2;
                if (sig != nullptr) sub_140088ca0(F<void*>(sig, 0x8), v);
                pad.armed = false;
                DisposeInline(s);
            }
        }
    } catch (...) {
    }
}

// 0x140581560: true when the dialog state (+0x1f0) is not failed and either
// not ready (+0x219 == 0) or its entity (+0x158) is not flagged (+0x38).
u32 sub_140581560(u8* self) {
    u8* d = F<u8*>(self, 0x1f0);
    if (F<u8>(d, 0x218) != 0) return 0;
    u32 r = F<u8>(d, 0x219);
    if (r == 0) return 1;
    u8* e = F<u8*>(d, 0x158);
    if (e == nullptr) return r;
    return static_cast<u32>(F<u8>(F<u8*>(e, 0x0), 0x38)) ^ 1u;
}

}  // namespace gt::ui

GB_HOOK(0x140579270, gt::ui::sub_140579270)
GB_HOOK(0x1405795b0, gt::ui::sub_1405795b0)
GB_HOOK(0x140579700, gt::ui::sub_140579700)
GB_HOOK(0x140579850, gt::ui::BuildWidgetLambda5_Manager)
GB_HOOK(0x140579a50, gt::ui::sub_140579a50)
GB_HOOK(0x140579c90, gt::ui::sub_140579c90)
GB_HOOK(0x140579df0, gt::ui::sub_140579df0)
GB_HOOK(0x140579ea0, gt::ui::sub_140579ea0)
GB_HOOK(0x14057e010, gt::ui::sub_14057e010)
GB_HOOK(0x14057e9b0, gt::ui::sub_14057e9b0)
GB_HOOK(0x14057ecc0, gt::ui::sub_14057ecc0)
GB_HOOK(0x14057fb20, gt::ui::sub_14057fb20)
GB_HOOK(0x14057fbc0, gt::ui::sub_14057fbc0)
GB_HOOK(0x14057fe40, gt::ui::DialogBindInvoke)
GB_HOOK(0x14057fe60, gt::ui::sub_14057fe60)
GB_HOOK(0x14057fef0, gt::ui::sub_14057fef0)
GB_HOOK(0x14057ff00, gt::ui::sub_14057ff00)
GB_HOOK(0x140580080, gt::ui::DialogBind_Manager)
GB_HOOK(0x140580110, gt::ui::OnAddLambdaEntity1_Manager)
GB_HOOK(0x140580200, gt::ui::OnAddLambdaVariantList1_Manager)
GB_HOOK(0x1405802f0, gt::ui::OnAddLambdaVariantList2_Manager)
GB_HOOK(0x1405803e0, gt::ui::sub_1405803e0)
GB_HOOK(0x140581560, gt::ui::sub_140581560)
