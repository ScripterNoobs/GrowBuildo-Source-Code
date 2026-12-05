// Batch gt-0204 (index 203): gt-app functions 0x1402bc110 .. 0x1402c25a0
// ("menus / HUD / GUI components", "dialogs").  Translated from the original
// disassembly (out/cache/text.dis) with the ida-full Hex-Rays output as guide.
//
//   0x1402bc110  lambda: read a captured std::weak_ptr<bool> (false if expired)
//   0x1402bc1e0  lambda(VariantList*): weak_ptr gate, then 0x1402a2c70(obj, vl)
//   0x1402bc2f0  lambda -> bool: dialog-input gate (weak_ptr<bool>, token,
//                timing checks against GetTick(), then !0x1400041d0(GetApp()))
//   0x1402bc470  same gate, release of the lock after the checks
//   0x1402bc640  recursively reset "touchOver" on every Button2D entity and
//                fire its "OnOverEnd" function (Proton Entity tree walk)
//   0x1402c0240  std::vector<{Holder*, boost::sp_counted_base*, int}>::_M_erase
//   0x1402c0520  same vector: _M_realloc_append(T&&)
//   0x1402c2240, 0x1402c2270  boost::function invokers of lambdas [p]{p->+0x98 = 0;}
//   0x1402c2250 .. 0x1402c2320  boost::function invokers of
//                bind_t<void, mf0<void, C>, list1<value<C*>>> (member-pointer call)
//   0x1402c2340  invoker of a stored plain function pointer f(arg)
//   0x1402c2350 .. 0x1402c23a0  empty functions (ret)
//   0x1402c23b0 .. 0x1402c2440  operator delete(p, N) deleting helpers
//   0x1402c2450  destructor: 3 std::function, 2 std::string, boost weak_ptr
//   0x1402c2520  functor_manager<gt::DialogFrameClip::OnAdd(Entity*)::lambda#1>::manage
//   0x1402c25a0  functor_manager<bind_t<void, mf1<void, gt::DialogFrameClip,
//                VariantList*>, list2<value<DialogFrameClip*>, arg<1>>>>::manage
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using i32 = std::int32_t;
using u64 = std::uint64_t;

extern "C" {
void* sub_140af2030(u64 size);                       // operator new(size_t)
void sub_140af1ff0(void* p, u64 size);               // operator delete(void*, size_t)
void sub_140077ce0(void* cb);                        // _Sp_counted_base::_M_release_last_use_cold
void sub_1400057b0(void* cb);                        // _Sp_counted_base::_M_release
[[noreturn]] void sub_140b99a30(const char* msg);    // std::__throw_length_error
bool sub_140a847f0(const void* a, const void* b);    // std::type_info::operator==
void sub_140ae6750(void* node);                      // std::_List_node_base::_M_unhook
void sub_1402a2c70(void* obj, u64 value);
void* sub_140008d50();                               // GetApp()
u32 sub_1400eeb70();                                 // GetTick()
u32 sub_1400041d0(void* app);
void sub_1405f0550(void* entity);                    // Entity::~Entity
void* sub_1405e98f0(void* entity, void* name);       // Entity::GetComponentByName
void* sub_1405cfad0(void* vardb, void* name);        // VariantDB::GetVar
void* sub_1405cff00(void* vardb, void* name);        // VariantDB::GetFunction
void sub_140088ca0(void* sig, void* variant);        // Variant onChanged signal
void sub_14008d190(void* sig, void* vlist);          // FunctionObject signal (VariantList*)
void sub_140075c40(void* str, const char* s, void* alloc);  // std::string(const char*)
void sub_140622750(void* variant);                   // Variant::~Variant
void sub_14028f100(void* vlist, void* v0, void* v1, void* v2, void* v3);  // VariantList(4 Variants)
void sub_1402bc640(void* entity);                    // self (recursion through the hook)
}

namespace gt::ui {
namespace {

// libstdc++ _Sp_counted_base<_S_atomic>: vptr, use count, weak count.
struct SpCounted {
    void* vtbl;
    i32 use;
    i32 weak;
};
static_assert(offsetof(SpCounted, use) == 0x8);
static_assert(offsetof(SpCounted, weak) == 0xc);

// _M_add_ref_lock_nothrow
inline bool LockUse(SpCounted* cb) {
    i32 c = cb->use;
    do {
        if (c == 0) return false;
    } while (!__atomic_compare_exchange_n(&cb->use, &c, c + 1, false, __ATOMIC_SEQ_CST,
                                          __ATOMIC_SEQ_CST));
    if (c == 0x7fffffff) __builtin_trap();
    return true;
}

// _Sp_counted_base::_M_release (inline fast path)
inline void ReleaseUse(SpCounted* cb) {
    if (*reinterpret_cast<u64*>(&cb->use) == 0x100000001ull) {
        *reinterpret_cast<u64*>(&cb->use) = 0;
        GB_VCALL(void(SpCounted*), cb, 0x10)(cb);  // _M_dispose
        GB_VCALL(void(SpCounted*), cb, 0x18)(cb);  // _M_destroy
    } else if (__atomic_sub_fetch(&cb->use, 1, __ATOMIC_SEQ_CST) == 0) {
        sub_140077ce0(cb);
    }
}

// Landing pad of the original: _M_release through 0x1400057b0.
struct UseReleaseGuard {
    SpCounted* cb;
    bool armed;
    ~UseReleaseGuard() {
        if (armed) sub_1400057b0(cb);
    }
};

// boost::detail::sp_counted_base: vptr, use_count_, weak_count_.
struct BoostCounted {
    void* vtbl;
    i32 use;
    i32 weak;
};
static_assert(offsetof(BoostCounted, use) == 0x8);
static_assert(offsetof(BoostCounted, weak) == 0xc);

// sp_counted_base::release(): dispose(), weak_release() -> destroy() with the
// original's speculative devirtualisation of destroy() == 0x1400014a0
// (default destroy -> deleting destructor in slot 0x08).
inline void BoostRelease(BoostCounted* c) {
    if (__atomic_sub_fetch(&c->use, 1, __ATOMIC_SEQ_CST) == 0) {
        GB_VCALL(void(BoostCounted*), c, 0x10)(c);
        if (__atomic_sub_fetch(&c->weak, 1, __ATOMIC_SEQ_CST) == 0) {
            auto destroy = GB_VCALL(void(BoostCounted*), c, 0x18);
            if (destroy == GB_FNP(void(BoostCounted*), 0x1400014a0))
                GB_VCALL(void(BoostCounted*), c, 0x08)(c);
            else
                destroy(c);
        }
    }
}

// std::__cxx11::string layout.
struct Str {
    char* p;
    u64 size;
    union {
        u64 cap;
        char local[16];
    };
};
static_assert(sizeof(Str) == 0x20);

inline void StrFree(Str* s) {
    if (s->p != s->local) sub_140af1ff0(s->p, s->cap + 1);
}
// Inline construction from n (<= 15) known bytes.
inline void StrInitShort(Str* s, const char* text, u64 n) {
    s->p = s->local;
    std::memcpy(s->local, text, n);
    s->local[n] = 0;
    s->size = n;
}
struct StrGuard {
    Str* s;
    ~StrGuard() { StrFree(s); }
};

// Proton Variant (0x48 bytes): type +0x00, m_pVoid +0x08, m_var[16] +0x10,
// std::string +0x20, onChanged signal* +0x40.
constexpr u64 kVarSize = 0x48;
inline void VariantChanged(u8* v) {
    void* sig = GB_FIELD(void*, v, 0x40);
    if (sig != nullptr) sub_140088ca0(GB_FIELD(void*, sig, 8), v);
}
// Variant::GetUINT32(): TYPE_UNUSED -> Set(uint32(0)).
inline u32 VariantGetU32(u8* v) {
    if (GB_FIELD(i32, v, 0x0) == 0) {
        GB_FIELD(i32, v, 0x0) = 5;
        GB_FIELD(u32, v, 0x10) = 0;
        VariantChanged(v);
    }
    return GB_FIELD(u32, v, 0x10);
}
// Variant::Set(uint32)
inline void VariantSetU32(u8* v, u32 value) {
    GB_FIELD(i32, v, 0x0) = 5;
    GB_FIELD(u32, v, 0x10) = value;
    VariantChanged(v);
}
// Inline constructor tail common to all Variant ctors: empty string, no signal.
inline void VariantInitCommon(u8* v) {
    Str* s = reinterpret_cast<Str*>(v + 0x20);
    s->p = s->local;
    s->size = 0;
    s->local[0] = 0;
    GB_FIELD(void*, v, 0x40) = nullptr;
}
struct VariantGuard {
    u8* v;
    ~VariantGuard() { sub_140622750(v); }
};
struct VariantListGuard {
    u8* base;
    ~VariantListGuard() {
        u8* p = base + 8 * kVarSize;
        do {
            p -= kVarSize;
            sub_140622750(p);
        } while (p != base);
    }
};

// Gate shared by 0x1402bc2f0 / 0x1402bc470 (timing part).
// closure: +0x00 obj, +0x08 const bool*, +0x10 weak_ptr ctrl, +0x18 token.

}  // namespace

// ---------------------------------------------------------------------------
// 0x1402bc110: closure {const bool* value, ctrl}; return *value when the
// weak_ptr can be locked, else false.
u32 WeakBoolLambda_bc110(void* const* closure) {
    u8* cap = static_cast<u8*>(*closure);
    SpCounted* cb = GB_FIELD(SpCounted*, cap, 0x8);
    if (cb == nullptr || !LockUse(cb)) return 0;
    u32 r;
    const u8* p;
    if (cb->use != 0 && (p = GB_FIELD(const u8*, cap, 0x0)) != nullptr)
        r = *p;
    else
        r = 0;
    ReleaseUse(cb);
    return r;
}

// 0x1402bc1e0: lambda(VariantList*): captured {obj, const bool* enabled,
// weak_ptr ctrl, u64 token}; call 0x1402a2c70(obj, vl) when locked, enabled,
// *(obj+0x1f8) == token != 0 and the byte obj+0x238 is clear.
void DialogVListLambda_bc1e0(void* const* closure, const u64* arg) {
    u8* cap = static_cast<u8*>(*closure);
    SpCounted* cb = GB_FIELD(SpCounted*, cap, 0x10);
    if (cb == nullptr) return;
    u64 value = *arg;
    if (!LockUse(cb)) return;
    if (cb->use != 0) {
        const u8* enabled = GB_FIELD(const u8*, cap, 0x8);
        if (enabled != nullptr && *enabled != 0) {
            u8* obj = GB_FIELD(u8*, cap, 0x0);
            u64* cur = GB_FIELD(u64*, obj, 0x1f8);
            if (cur != nullptr) {
                u64 c = *cur;
                if (c == GB_FIELD(u64, cap, 0x18) && c != 0 && GB_FIELD(u8, obj, 0x238) == 0) {
                    UseReleaseGuard g{cb, true};
                    sub_1402a2c70(obj, value);
                    g.armed = false;
                }
            }
        }
    }
    ReleaseUse(cb);
}

// 0x1402bc2f0: bool gate; the weak_ptr lock is released before the checks.
u32 DialogInputGate_bc2f0(void* const* closure) {
    u8* cap = static_cast<u8*>(*closure);
    SpCounted* cb = GB_FIELD(SpCounted*, cap, 0x10);
    if (cb == nullptr || !LockUse(cb)) return 0;
    u32 en;
    const u8* p;
    if (cb->use != 0 && (p = GB_FIELD(const u8*, cap, 0x8)) != nullptr)
        en = *p;
    else
        en = 0;
    ReleaseUse(cb);
    if (static_cast<u8>(en) == 0) return en;
    u8* obj = GB_FIELD(u8*, cap, 0x0);
    u64* cur = GB_FIELD(u64*, obj, 0x1f8);
    if (cur == nullptr) return 0;
    u64 c = *cur;
    if (c != GB_FIELD(u64, cap, 0x18)) return 0;
    if (c == 0) return 0;
    u32 b = GB_FIELD(u8, obj, 0x238);
    if (static_cast<u8>(b) != 0) return 0;
    if (GB_FIELD(u64, obj, 0x2b8) != 0) return b;
    if (GB_FIELD(u8, obj, 0x1f1) != 0) return b;
    if (GB_FIELD(u64, obj, 0x1c8) != 0) return 0;
    u32 t = sub_1400eeb70();
    u8* o = GB_FIELD(u8*, cap, 0x0);
    if (t - GB_FIELD(u32, o, 0x478) < GB_FIELD(u32, o, 0x480)) return 0;
    if (GB_FIELD(u32, o, 0x2c8) != 0) {
        u32 t2 = sub_1400eeb70();
        u8* o2 = GB_FIELD(u8*, cap, 0x0);
        if (t2 - GB_FIELD(u32, o2, 0x2c8) <= 0x18f) return 0;
    }
    return sub_1400041d0(sub_140008d50()) ^ 1u;
}

// 0x1402bc470: same gate without the +0x1f1/+0x1c8 checks; the weak_ptr lock
// is held across the checks and released at the end.
u32 DialogInputGate_bc470(void* const* closure) {
    u8* cap = static_cast<u8*>(*closure);
    SpCounted* cb = GB_FIELD(SpCounted*, cap, 0x10);
    if (cb == nullptr || !LockUse(cb)) return 0;
    u32 r = 0;
    if (cb->use != 0) {
        const u8* p = GB_FIELD(const u8*, cap, 0x8);
        if (p != nullptr) {
            r = *p;
            if (static_cast<u8>(r) != 0) {
                u8* obj = GB_FIELD(u8*, cap, 0x0);
                u64* cur = GB_FIELD(u64*, obj, 0x1f8);
                r = 0;
                if (cur != nullptr) {
                    u64 c = *cur;
                    if (c == GB_FIELD(u64, cap, 0x18) && c != 0) {
                        r = GB_FIELD(u8, obj, 0x238);
                        if (static_cast<u8>(r) != 0) {
                            r = 0;
                        } else if (GB_FIELD(u64, obj, 0x2b8) == 0) {
                            UseReleaseGuard g{cb, true};
                            u32 t = sub_1400eeb70();
                            u8* o = GB_FIELD(u8*, cap, 0x0);
                            if (t - GB_FIELD(u32, o, 0x478) >= GB_FIELD(u32, o, 0x480)) {
                                bool pass = true;
                                if (GB_FIELD(u32, o, 0x2c8) != 0) {
                                    u32 t2 = sub_1400eeb70();
                                    u8* o2 = GB_FIELD(u8*, cap, 0x0);
                                    if (t2 - GB_FIELD(u32, o2, 0x2c8) <= 0x18f) pass = false;
                                }
                                if (pass) r = sub_1400041d0(sub_140008d50()) ^ 1u;
                            }
                            g.armed = false;
                        }
                    }
                }
            }
        }
    }
    ReleaseUse(cb);
    return r;
}

// 0x1402bc640: for an Entity with a "Button2D" component whose "touchOver"
// is set: touchOver = 0 and call "OnOverEnd" with
// VariantList(Vec2(0,0), entity, uint32 0, uint32 0); then recurse into the
// children (std::list<Entity*> at +0x48).  VariantDB at +0x78.
void ResetTouchOverRecursive(u8* ent) {
    u8* vardb = ent + 0x78;
    u32 touch = 0;
    bool has;
    {
        Str s1;
        StrInitShort(&s1, "Button2D", 8);
        StrGuard g1{&s1};
        has = sub_1405e98f0(ent, &s1) != nullptr;
        if (has) {
            Str s2;
            StrInitShort(&s2, "touchOver", 9);
            StrGuard g2{&s2};
            touch = VariantGetU32(static_cast<u8*>(sub_1405cfad0(vardb, &s2)));
        }
    }
    if (has && touch != 0) {
        {
            Str s;
            u8 alloc_dummy;
            sub_140075c40(&s, GB_GP(const char, 0x140c16dcb), &alloc_dummy);  // "touchOver"
            StrGuard g{&s};
            VariantSetU32(static_cast<u8*>(sub_1405cfad0(vardb, &s)), 0);
        }
        alignas(16) u8 vlist[8 * kVarSize];
        {
            alignas(16) u8 v0[kVarSize];  // Variant(CL_Vec2f(0,0))
            GB_FIELD(i32, v0, 0x0) = 3;
            GB_FIELD(u64, v0, 0x10) = 0;
            VariantInitCommon(v0);
            VariantGuard g0{v0};
            alignas(16) u8 v1[kVarSize];  // Variant(Entity*)
            GB_FIELD(i32, v1, 0x0) = 6;
            GB_FIELD(void*, v1, 0x8) = ent;
            VariantInitCommon(v1);
            VariantGuard g1{v1};
            alignas(16) u8 v2[kVarSize];  // Variant(uint32(0))
            GB_FIELD(i32, v2, 0x0) = 5;
            GB_FIELD(u32, v2, 0x10) = 0;
            VariantInitCommon(v2);
            VariantGuard g2{v2};
            alignas(16) u8 v3[kVarSize];  // Variant(uint32(0))
            GB_FIELD(i32, v3, 0x0) = 5;
            GB_FIELD(u32, v3, 0x10) = 0;
            VariantInitCommon(v3);
            VariantGuard g3{v3};
            sub_14028f100(vlist, v0, v1, v2, v3);
        }
        VariantListGuard lg{vlist};
        {
            Str s;
            u8 alloc_dummy;
            sub_140075c40(&s, GB_GP(const char, 0x140c16dd5), &alloc_dummy);  // "OnOverEnd"
            StrGuard g{&s};
            u8* fo = static_cast<u8*>(sub_1405cff00(vardb, &s));
            sub_14008d190(GB_FIELD(void*, fo, 0x18), vlist);
        }
    }
    u8* head = ent + 0x48;
    for (u8* node = GB_FIELD(u8*, ent, 0x48); node != head; node = GB_FIELD(u8*, node, 0x0))
        sub_1402bc640(GB_FIELD(void*, node, 0x10));
}

namespace {

// 24-byte vector element: {Entity** holder, boost::sp_counted_base*, i32}.
struct HolderElem {
    void** holder;
    BoostCounted* ctrl;
    i32 value;
    u8 unknown_14[4];
};
static_assert(offsetof(HolderElem, ctrl) == 0x8);
static_assert(offsetof(HolderElem, value) == 0x10);
static_assert(sizeof(HolderElem) == 0x18);

struct HolderVec {
    HolderElem* begin;
    HolderElem* end;
    HolderElem* cap;
};

// Delete the Entity owned through *holder: unlink it from its parent's child
// list (parent +0xd0, list +0x48, size +0x58), ~Entity, operator delete(0xf8).
inline void DeleteHeldEntity(HolderElem* e) {
    void** h = e->holder;
    if (h == nullptr) return;
    u8* ent = static_cast<u8*>(*h);
    if (ent == nullptr) return;
    u8* parent = GB_FIELD(u8*, ent, 0xd0);
    if (parent != nullptr) {
        u8* head = parent + 0x48;
        for (u8* n = GB_FIELD(u8*, parent, 0x48); n != head; n = GB_FIELD(u8*, n, 0x0)) {
            if (GB_FIELD(u8*, n, 0x10) == ent) {
                GB_FIELD(u64, parent, 0x58) -= 1;
                sub_140ae6750(n);
                sub_140af1ff0(n, 0x18);
                break;
            }
        }
    }
    GB_FIELD(u8*, ent, 0xd0) = nullptr;
    sub_1405f0550(ent);
    sub_140af1ff0(ent, 0xf8);
}

}  // namespace

// 0x1402c0240: vector<HolderElem>::_M_erase(first, last).
void HolderVecErase(HolderVec* v, HolderElem* first, HolderElem* last) {
    HolderElem* newEnd = first;
    if (first == last) return;
    HolderElem* end = v->end;
    if (last != end) {
        HolderElem* d = first;
        HolderElem* s = last;
        do {
            if (s != d) {
                DeleteHeldEntity(d);
                BoostCounted* old = d->ctrl;
                d->holder = nullptr;
                d->ctrl = nullptr;
                if (old != nullptr) BoostRelease(old);
                void** sh = s->holder;
                BoostCounted* sc = s->ctrl;
                s->holder = nullptr;
                s->ctrl = nullptr;
                BoostCounted* old2 = d->ctrl;
                d->holder = sh;
                d->ctrl = sc;
                if (old2 != nullptr) BoostRelease(old2);
            }
            i32 val = s->value;
            ++s;
            ++d;
            d[-1].value = val;
        } while (s != end);
        end = v->end;
        newEnd = reinterpret_cast<HolderElem*>(reinterpret_cast<u8*>(end) - reinterpret_cast<u8*>(last) +
                                               reinterpret_cast<u8*>(first));
        if (newEnd == end) return;
    }
    for (HolderElem* p = newEnd; p != end; ++p) {
        DeleteHeldEntity(p);
        BoostCounted* c = p->ctrl;
        p->holder = nullptr;
        p->ctrl = nullptr;
        if (c != nullptr) {
            BoostRelease(c);
            BoostCounted* c2 = p->ctrl;
            if (c2 != nullptr) BoostRelease(c2);
        }
    }
    v->end = newEnd;
}

// 0x1402c0520: vector<HolderElem>::_M_realloc_append(HolderElem&&).
void HolderVecReallocAppend(HolderVec* v, HolderElem* x) {
    HolderElem* oldEnd = v->end;
    HolderElem* oldBegin = v->begin;
    u64 bytes = reinterpret_cast<u8*>(oldEnd) - reinterpret_cast<u8*>(oldBegin);
    u64 n = static_cast<u64>(static_cast<std::int64_t>(bytes) >> 3) * 0xaaaaaaaaaaaaaaabull;
    if (n == 0x555555555555555ull) sub_140b99a30(GB_GP(const char, 0x140c16db1));  // "vector::_M_realloc_append"
    u64 grow = n != 0 ? n : 1;
    u64 len = n + grow;
    if (len > 0x555555555555555ull) len = 0x555555555555555ull;
    u64 newBytes = len * 0x18;
    u8* mem = static_cast<u8*>(sub_140af2030(newBytes));
    HolderElem* slot = reinterpret_cast<HolderElem*>(mem + bytes);
    slot->holder = x->holder;
    slot->ctrl = x->ctrl;
    i32 val = x->value;
    x->holder = nullptr;
    x->ctrl = nullptr;
    slot->value = val;
    u8* newFinish;
    if (oldEnd == oldBegin) {
        newFinish = mem;
    } else {
        HolderElem* s = oldBegin;
        HolderElem* d = reinterpret_cast<HolderElem*>(mem);
        do {
            d->holder = s->holder;
            d->ctrl = s->ctrl;
            d->value = s->value;
            ++s;
            ++d;
        } while (s != oldEnd);
        u64 k = ((static_cast<u64>(reinterpret_cast<u8*>(oldEnd) - 0x18 - reinterpret_cast<u8*>(oldBegin)) >> 3) *
                 0xaaaaaaaaaaaaaabull) &
                0x1fffffffffffffffull;
        newFinish = mem + (k * 3 + 3) * 8;
    }
    newFinish += 0x18;
    if (oldBegin != nullptr)
        sub_140af1ff0(oldBegin, reinterpret_cast<u8*>(v->cap) - reinterpret_cast<u8*>(oldBegin));
    v->begin = reinterpret_cast<HolderElem*>(mem);
    v->end = reinterpret_cast<HolderElem*>(newFinish);
    v->cap = reinterpret_cast<HolderElem*>(mem + newBytes);
}

// 0x1402c2240 / 0x1402c2270: boost::function invoker of [p]{ p->+0x98 = 0; }.
u64 ClearField98_a(void* const* buf) {
    u8* p = static_cast<u8*>(*buf);
    GB_FIELD(u64, p, 0x98) = 0;
    return reinterpret_cast<u64>(p);
}
u64 ClearField98_b(void* const* buf) {
    u8* p = static_cast<u8*>(*buf);
    GB_FIELD(u64, p, 0x98) = 0;
    return reinterpret_cast<u64>(p);
}

namespace {
// bind_t<void, mf0<void, C>, list1<value<C*>>> stored in a function_buffer:
// Itanium pointer-to-member {ptr, adj} followed by the object pointer.
struct BoundMf0 {
    std::uintptr_t ptr;
    std::intptr_t adj;
    u8* obj;
};
static_assert(offsetof(BoundMf0, obj) == 0x10);

// The original tail-calls the target (`jmp *%rax`) with rcx = r8 = self and
// rdx/r9 left as received (the boost::function caller's extra argument, e.g.
// the VariantList* of a signal slot).  Forward them unchanged so the target
// sees the same argument registers.
inline u64 InvokeMf0(const BoundMf0* b, u64 rdx, u64 r9) {
    std::uintptr_t fn = b->ptr;
    u8* self = b->obj + b->adj;
    if (fn & 1) fn = GB_FIELD(std::uintptr_t, GB_FIELD(u8*, self, 0x0), fn - 1);
    return reinterpret_cast<u64 (*)(void*, u64, void*, u64)>(fn)(self, rdx, self, r9);
}
}  // namespace

// 0x1402c2250 .. 0x1402c2320 (7 identical instantiations).
u64 InvokeMf0_2250(const BoundMf0* b, u64 rdx, u64 r8, u64 r9) { (void)r8; return InvokeMf0(b, rdx, r9); }
u64 InvokeMf0_2280(const BoundMf0* b, u64 rdx, u64 r8, u64 r9) { (void)r8; return InvokeMf0(b, rdx, r9); }
u64 InvokeMf0_22a0(const BoundMf0* b, u64 rdx, u64 r8, u64 r9) { (void)r8; return InvokeMf0(b, rdx, r9); }
u64 InvokeMf0_22c0(const BoundMf0* b, u64 rdx, u64 r8, u64 r9) { (void)r8; return InvokeMf0(b, rdx, r9); }
u64 InvokeMf0_22e0(const BoundMf0* b, u64 rdx, u64 r8, u64 r9) { (void)r8; return InvokeMf0(b, rdx, r9); }
u64 InvokeMf0_2300(const BoundMf0* b, u64 rdx, u64 r8, u64 r9) { (void)r8; return InvokeMf0(b, rdx, r9); }
u64 InvokeMf0_2320(const BoundMf0* b, u64 rdx, u64 r8, u64 r9) { (void)r8; return InvokeMf0(b, rdx, r9); }

// 0x1402c2340: invoker of a stored function pointer: (*buf)(arg).
u64 InvokeFnPtr1(u64 (*const* buf)(void*), void* arg) {
    return (*buf)(arg);
}

// 0x1402c2350 .. 0x1402c23a0: empty functions.
void Nullsub_2350() {}
void Nullsub_2360() {}
void Nullsub_2370() {}
void Nullsub_2380() {}
void Nullsub_2390() {}
void Nullsub_23a0() {}

// 0x1402c23b0 .. 0x1402c2440: operator delete(p, N).
void Delete120_a(void* p) { sub_140af1ff0(p, 0x120); }
void Delete120_b(void* p) { sub_140af1ff0(p, 0x120); }
void Delete18_a(void* p) { sub_140af1ff0(p, 0x18); }
void Delete18_b(void* p) { sub_140af1ff0(p, 0x18); }
void Delete18_c(void* p) { sub_140af1ff0(p, 0x18); }
void Delete18_d(void* p) { sub_140af1ff0(p, 0x18); }
void DeleteF8_a(void* p) { sub_140af1ff0(p, 0xf8); }
void DeleteF8_b(void* p) { sub_140af1ff0(p, 0xf8); }
void Delete20_a(void* p) { sub_140af1ff0(p, 0x20); }
void Delete20_b(void* p) { sub_140af1ff0(p, 0x20); }

namespace {
// std::function: _Any_data at +0, _M_manager at +0x10.
inline void StdFunctionDestroy(u8* f) {
    using Mgr = void (*)(void*, void*, i32);
    Mgr mgr = GB_FIELD(Mgr, f, 0x10);
    if (mgr != nullptr) mgr(f, f, 3);  // __destroy_functor
}
}  // namespace

// 0x1402c2450: destructor: std::function members at +0xf0/+0xd0/+0xb0,
// strings at +0x88/+0x68, boost weak_ptr (ctrl at +0x18).
void Record_c2450_Destroy(u8* self) {
    StdFunctionDestroy(self + 0xf0);
    StdFunctionDestroy(self + 0xd0);
    StdFunctionDestroy(self + 0xb0);
    StrFree(reinterpret_cast<Str*>(self + 0x88));
    StrFree(reinterpret_cast<Str*>(self + 0x68));
    BoostCounted* c = GB_FIELD(BoostCounted*, self, 0x18);
    if (c != nullptr && __atomic_sub_fetch(&c->weak, 1, __ATOMIC_SEQ_CST) == 0)
        GB_VCALL(void(BoostCounted*), c, 0x18)(c);  // destroy()
}

namespace {
// boost::detail::function::functor_manager<F>::manage for a locally stored
// trivially copyable functor of `size` bytes.
inline void ManageLocal(const u8* in, u8* out, u32 op, const void* ti, u32 size) {
    if (op == 4) {
    get_type:
        GB_FIELD(const void*, out, 0x0) = ti;
        GB_FIELD(std::uint16_t, out, 0x8) = 0;
        return;
    }
    if (op <= 1) {  // clone / move
        if (size == 8) {
            GB_FIELD(u64, out, 0x0) = GB_FIELD(u64, in, 0x0);
        } else {
            std::memcpy(out, in, 16);
            GB_FIELD(u64, out, 0x10) = GB_FIELD(u64, in, 0x10);
        }
        return;
    }
    if (op == 2) return;  // destroy: trivial
    if (op != 3) goto get_type;
    bool same = sub_140a847f0(GB_FIELD(const void*, out, 0x0), ti);
    GB_FIELD(const void*, out, 0x0) = same ? in : nullptr;
}
}  // namespace

// 0x1402c2520: functor_manager<gt::DialogFrameClip::OnAdd(Entity*)::{lambda(Entity*)#1}>::manage
void DialogFrameClip_OnAddLambda_Manager(const u8* in, u8* out, u32 op) {
    ManageLocal(in, out, op, GB_GP(const void, 0x140c19af0), 8);
}

// 0x1402c25a0: functor_manager<bind_t<void, mf1<void, gt::DialogFrameClip,
// VariantList*>, list2<value<gt::DialogFrameClip*>, arg<1>>>>::manage
void DialogFrameClip_BindVL_Manager(const u8* in, u8* out, u32 op) {
    ManageLocal(in, out, op, GB_GP(const void, 0x140c19ae0), 24);
}

}  // namespace gt::ui

GB_HOOK(0x1402bc110, gt::ui::WeakBoolLambda_bc110)
GB_HOOK(0x1402bc1e0, gt::ui::DialogVListLambda_bc1e0)
GB_HOOK(0x1402bc2f0, gt::ui::DialogInputGate_bc2f0)
GB_HOOK(0x1402bc470, gt::ui::DialogInputGate_bc470)
GB_HOOK(0x1402bc640, gt::ui::ResetTouchOverRecursive)
GB_HOOK(0x1402c0240, gt::ui::HolderVecErase)
GB_HOOK(0x1402c0520, gt::ui::HolderVecReallocAppend)
GB_HOOK(0x1402c2240, gt::ui::ClearField98_a)
GB_HOOK(0x1402c2250, gt::ui::InvokeMf0_2250)
GB_HOOK(0x1402c2270, gt::ui::ClearField98_b)
GB_HOOK(0x1402c2280, gt::ui::InvokeMf0_2280)
GB_HOOK(0x1402c22a0, gt::ui::InvokeMf0_22a0)
GB_HOOK(0x1402c22c0, gt::ui::InvokeMf0_22c0)
GB_HOOK(0x1402c22e0, gt::ui::InvokeMf0_22e0)
GB_HOOK(0x1402c2300, gt::ui::InvokeMf0_2300)
GB_HOOK(0x1402c2320, gt::ui::InvokeMf0_2320)
GB_HOOK(0x1402c2340, gt::ui::InvokeFnPtr1)
GB_HOOK(0x1402c23b0, gt::ui::Delete120_a)
GB_HOOK(0x1402c23c0, gt::ui::Delete120_b)
GB_HOOK(0x1402c23d0, gt::ui::Delete18_a)
GB_HOOK(0x1402c23e0, gt::ui::Delete18_b)
GB_HOOK(0x1402c23f0, gt::ui::Delete18_c)
GB_HOOK(0x1402c2400, gt::ui::Delete18_d)
GB_HOOK(0x1402c2410, gt::ui::DeleteF8_a)
GB_HOOK(0x1402c2420, gt::ui::DeleteF8_b)
GB_HOOK(0x1402c2430, gt::ui::Delete20_a)
GB_HOOK(0x1402c2440, gt::ui::Delete20_b)
GB_HOOK(0x1402c2450, gt::ui::Record_c2450_Destroy)
GB_HOOK(0x1402c2520, gt::ui::DialogFrameClip_OnAddLambda_Manager)
GB_HOOK(0x1402c25a0, gt::ui::DialogFrameClip_BindVL_Manager)
