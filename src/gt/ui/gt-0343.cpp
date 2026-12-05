// Batch gt-0343 (index 342): gt-app functions at 0x140558640..0x140562c97.
// Radar HUD / "boss barrier" verification helpers: HUD config extraction
// ("coexisting radar HUD ownership/layout is unexpected", "RADAR ACTIVE | "),
// boss-barrier marker files (<dir>/<role>.<name>, LUA_BOSS_BARRIER / LUA_BOSS_GATE
// log lines), weak_ptr touch/over/select/remove notifications and the static
// destructors of the related globals.
// Translated from rebuild-asm/text/chunks/140558640.asm (cross-checked with
// out/cache/text.dis for landing pads) and the ida-full Hex-Rays output.
//
// Boss-barrier state: the pointer stored at 0x140d04a90 (== 0x140dee3c0),
// re-read by the original at every use; offsets used here:
//   +0x000 u8 active, +0x001 u8 is_leader
//   +0x010 string role, +0x030 string partner role, +0x050 string stage,
//   +0x070 string directory, +0x090 string token, +0x110 string bmp path,
//   +0x130 string last gate key,
//   +0x150 std::set<string> created barriers (end header +0x158),
//   +0x180 std::set<string> bmp names (end header +0x188),
//   +0x398 u32 phase,
//   +0x438/+0x440 std::shared_ptr, +0x448/+0x450 and +0x458/+0x460 boost weak_ptrs,
//   +0x468..+0x498 and +0x4a8..+0x4e8 boost::signals2 connections.
//
// Skipped (see work/manifest/batch_342.json): 0x1405590f0 (12.5 KB) and
// 0x14055d650 (16 KB, Hex-Rays "positive sp") layout/render routines.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <windows.h>
#include <errno.h>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_342_types.hpp"

using gt::ui::b342::BoostFunction;
using gt::ui::b342::GcLock;
using gt::ui::b342::RadarClockEntry;
using gt::ui::b342::RadarHudConfig;
using gt::ui::b342::RadarLayoutEntry;
using gt::ui::b342::RawStr;
using gt::ui::b342::RawVec;
using gt::ui::b342::SlotTemp;
using gt::ui::b342::StdPtrPair;

extern "C" {
// runtime (bound to the original instances)
void sub_140af1ff0(void* p, std::uint64_t size);                          // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                                  // __cxa_allocate_exception
void sub_140af2410(void* obj);                                            // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* obj, void* tinfo, void* dtor);      // __cxa_throw
void sub_140abd5c0(void* obj, const char* what);                          // runtime_error(const char*)
void sub_140abd6b0(void* obj, const void* what);                          // runtime_error(const string&)
void sub_140abd840(void* obj);                                            // ~runtime_error
[[noreturn]] void sub_140b99a30(const char* what);                        // __throw_length_error
void sub_140ad2260(void* str, std::uint64_t n);                           // string::reserve
RawStr* sub_140ad2390(void* str, const char* s, std::uint64_t n);         // string::_M_append
void sub_140ad2440(void* dst, const void* src);                           // string::_M_assign
void sub_140ad25d0(void* str, std::uint64_t pos, std::uint64_t len1, const char* s,
                   std::uint64_t len2);                                   // string::_M_mutate
void sub_140ad1160(void* str, const char* s);                             // string::assign(const char*)
void sub_1400883a0(void* str, const char* s, std::uint64_t n);            // string::_M_construct<true>
void sub_140acf650(void* str);                                            // string::_M_dispose
void sub_140077ce0(void* ctrl);                                           // _Sp_counted_base::_M_release_last_use_cold
// app / instantiated helpers
void sub_140085a30(RawStr* out, const char* lhs, const RawStr* rhs);      // operator+(const char*, const string&)
void sub_140087fa0(RawStr* out, const char* p, std::uint64_t n, const char* tail);  // string(p, n) + tail
void sub_1400057b0(void* ctrl);                                           // _Sp_counted_base::_M_release
void sub_14054de50(StdPtrPair* self, const char* event, std::uint64_t arg, RawStr* extra);
void sub_140006e40(void* p);
void sub_140006cb0(void* p);
void sub_140001a90(void* ctrl);                                           // boost sp_counted_base::release
void sub_1400888e0(void* body, GcLock* lock);                             // connection_body::dec_slot_refcount
void sub_140001bd0(GcLock* lock);                                         // ~garbage_collecting_lock
void sub_140b6df20(GcLock* lock);                                         // ~auto_buffer
void sub_14008c280(void* p);
void sub_1403d12d0(void* p);
void sub_1404c1210(void* p);
void sub_1404c12a0(RawVec* v);                                            // ~vector<RadarLayoutEntry>
void sub_1403d7cd0(RawVec* v);                                            // ~vector<RadarClockEntry>
void sub_140671d10(RawVec* out, std::uint64_t key);
void sub_140678810(RawVec* out, std::uint64_t key, const RawStr* type);
void sub_14008a950(void* dst_ctrl, const void* src_ctrl);                 // shared_count copy-assign
void* sub_140478300(void* set, const char* p, std::uint64_t n);           // std::set<string>::find
void sub_14049fbb0(void* result, void* set, const RawStr* key);           // std::set<string>::insert
void sub_140305160(const char* fmt, ...);                                 // log
float sub_1401536d0(void* p);
bool sub_140076850(const RawStr* s, const char* lit);                     // string == const char*
bool sub_14078cb00(const char* path);
void* sub_14078cb50(const char* path, char* out);
bool sub_14054bae0(const RawStr* s);
void sub_1400ae0f0(BoostFunction* src, BoostFunction* dst);
void sub_1400ae450(BoostFunction* src, BoostFunction* dst);
void sub_14008c3c0(StdPtrPair* conn, void* signal, SlotTemp* slot);
void sub_14008c840(StdPtrPair* conn, void* signal, SlotTemp* slot);
void sub_140001cf0(void* dst, StdPtrPair* src);
void sub_140001ae0(void* ctrl);                                           // weak release
void sub_14000ecb0(SlotTemp* slot);
void sub_14000eef0(SlotTemp* slot);
void sub_140078310(SlotTemp* slot);
void sub_1400014a0(void* p);                                              // sp_counted_base::destroy (default)
// CRT import thunks
int crt_memcmp_342(const void* a, const void* b, std::uint64_t n) __asm__("memcmp");
void* crt_memset_342(void* d, int c, std::uint64_t n) __asm__("memset");
int crt_stat_342(const char* path, void* st) __asm__("_stat64i32");
int crt_open_342(const char* path, int flags, int mode) __asm__("_open");
int crt_close_342(int fd) __asm__("_close");
void* sdl_keyboard_focus_342() __asm__("SDL_GetKeyboardFocus");
}

namespace gt::ui {
namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using i32 = std::int32_t;
using u64 = std::uint64_t;

constexpr u64 kMaxLen = 0x7ffffffffffffffeull;

template <class T>
inline T& F(void* base, u64 off) {
    return *reinterpret_cast<T*>(static_cast<u8*>(base) + off);
}

inline u8* BossState() { return GB_G(u8*, 0x140d04a90); }

// std::string local: constructed empty (SSO), destroyed like the inline
// _M_dispose of the original (the landing pads call _M_dispose itself).
struct LocalStr : RawStr {
    LocalStr() {
        p = buf;
        buf[0] = 0;
        len = 0;
    }
    ~LocalStr() {
        if (p != buf) sub_140af1ff0(p, cap + 1);
    }
    LocalStr(const LocalStr&) = delete;
    LocalStr& operator=(const LocalStr&) = delete;
};

// Move construction from the string returned by _M_append (operator+(string&&, ...)).
inline void MoveFrom(LocalStr* dst, RawStr* r) {
    if (r->p != r->buf) {
        dst->p = r->p;
        dst->cap = r->cap;
    } else {
        u32 n = static_cast<u32>((r->len + 1) & 0x3f);
        for (u32 i = 0; i < n; ++i) dst->buf[i] = r->buf[i];
    }
    dst->len = r->len;
    r->p = r->buf;
    r->buf[0] = 0;
    r->len = 0;
}

[[noreturn]] inline void LengthError(u64 lit_va_selector) {
    if (lit_va_selector == 0) sub_140b99a30(GB_GP(const char, 0x140c7f1d1));
    sub_140b99a30(GB_GP(const char, 0x140c805c2));
}

struct ExcGuard342 {
    void* obj;
    ~ExcGuard342() {
        if (obj != nullptr) sub_140af2410(obj);
    }
};

[[noreturn]] void ThrowRuntimeError342(const char* what) {
    void* e = sub_140af2120(16);
    {
        ExcGuard342 g{e};
        sub_140abd5c0(e, what);
        g.obj = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

// throw std::runtime_error(prefix + name)
[[noreturn]] void ThrowRuntimeErrorConcat342(const char* prefix, const RawStr* name) {
    void* e = sub_140af2120(16);
    {
        ExcGuard342 g{e};
        LocalStr msg;
        sub_140085a30(&msg, prefix, name);
        sub_140abd6b0(e, &msg);
        g.obj = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

// std::shared_ptr control block release (combined use/weak fast path).
inline void ReleaseStd(u8* c) {
    if (F<u64>(c, 8) == 0x100000001ull) {
        F<u64>(c, 8) = 0;
        GB_VCALL(void(void*), c, 0x10)(c);
        GB_VCALL(void(void*), c, 0x18)(c);
    } else if (__atomic_sub_fetch(&F<i32>(c, 8), 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(c);
    }
}

// std::weak_ptr::lock() on the use count (+8): false when already expired.
inline bool LockStd(u8* c) {
    i32* uc = &F<i32>(c, 8);
    i32 cur = __atomic_load_n(uc, __ATOMIC_RELAXED);
    for (;;) {
        if (cur == 0) return false;
        if (__atomic_compare_exchange_n(uc, &cur, cur + 1, false, __ATOMIC_ACQ_REL, __ATOMIC_RELAXED)) break;
    }
    if (cur == 0x7fffffff) __builtin_trap();
    return true;
}

// boost::detail::sp_counted_base::add_ref_lock().
inline bool LockBoost(u8* c) {
    i32* uc = &F<i32>(c, 8);
    i32 cur = __atomic_load_n(uc, __ATOMIC_RELAXED);
    for (;;) {
        if (cur == 0) return false;
        if (__atomic_compare_exchange_n(uc, &cur, cur + 1, false, __ATOMIC_ACQ_REL, __ATOMIC_RELAXED)) break;
    }
    return cur != 0;
}

// boost sp_counted_base::weak_release() -> destroy() with the devirtualised
// default (delete this through the deleting destructor in slot +8).
inline void BoostWeakRelease(u8* c, void* default_destroy) {
    if (__atomic_sub_fetch(&F<i32>(c, 0xc), 1, __ATOMIC_ACQ_REL) == 0) {
        void* fn = *reinterpret_cast<void**>(*reinterpret_cast<u64*>(c) + 0x18);
        if (fn == default_destroy)
            GB_VCALL(void(void*), c, 0x8)(c);
        else
            reinterpret_cast<void (*)(void*)>(fn)(c);
    }
}

// Shared body of the weak_ptr notification lambdas (0x1405587e0 ..
// 0x140558cf0): lock, notify(event, arg, ""), unlock.
//   kind 0: plain, kind 1: sets target +0x88 first, kind 2: afterwards
//   disconnects five members and clears +0xb0.
struct LockedRefGuard {
    StdPtrPair* ref;
    bool armed;
    ~LockedRefGuard() {
        if (armed && ref->ctrl != nullptr) sub_1400057b0(ref->ctrl);
    }
};

inline void NotifyLocked(const StdPtrPair* self, const char* event, u64 arg, int kind) {
    u8* ctrl = self->ctrl;
    if (ctrl == nullptr) return;
    if (!LockStd(ctrl)) return;
    StdPtrPair ref{nullptr, ctrl};
    {
        LockedRefGuard guard{&ref, true};
        if (F<i32>(ref.ctrl, 8) != 0) {
            ref.px = self->px;
            if (ref.px != nullptr) {
                if (kind == 1) F<u8>(ref.px, 0x88) = 1;
                {
                    LocalStr extra;
                    sub_14054de50(&ref, event, arg, &extra);
                }
                if (kind == 2 && ref.px != nullptr) {
                    sub_140006e40(static_cast<u8*>(ref.px) + 0xc8);
                    sub_140006e40(static_cast<u8*>(ref.px) + 0xd8);
                    sub_140006e40(static_cast<u8*>(ref.px) + 0xe8);
                    sub_140006e40(static_cast<u8*>(ref.px) + 0xf8);
                    sub_140006e40(static_cast<u8*>(ref.px) + 0x108);
                    F<u64>(ref.px, 0xb0) = 0;
                }
            }
        } else {
            ref.px = nullptr;
        }
        guard.armed = false;
    }
    if (ref.ctrl != nullptr) ReleaseStd(ref.ctrl);
}

// Destroy a boost::function temporary (manager op 2 = destroy) unless the
// tag marks a trivially copyable functor.
inline void FunctionDestroy(BoostFunction* f) {
    u64 vt = f->vtable;
    if (vt != 0 && (vt & 1) == 0) {
        auto mgr = *reinterpret_cast<void (**)(void*, void*, int)>(vt & ~1ull);
        if (mgr != nullptr) mgr(f->functor, f->functor, 2);
    }
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x140558640: sanitise up to 64 characters to [a-z0-9_A-Z-] ('?' otherwise);
// empty input gives "none".  Returns the result string (hidden result pointer).
RawStr* sub_140558640(RawStr* result, const char* src, u64 n) {
    u64 i = 0;
    const char* end = src + n;
    LocalStr s;
    if (end == src) {
        result->p = result->buf;
        std::memcpy(result->buf, "none", 4);
        result->buf[4] = 0;
        result->len = 4;
        return result;
    }
    for (;;) {
        signed char c = static_cast<signed char>(src[i]);
        if (c > 0x5f) {
            if (static_cast<u8>(c - 0x61) >= 0x1a) c = 0x3f;
        } else if (c <= 0x2c) {
            c = 0x3f;
        } else if (((0x43ffffff01ff9ull >> static_cast<u32>(static_cast<u8>(c) - 0x2d)) & 1) == 0) {
            c = 0x3f;
        }
        char* d = s.p;
        u64 cap = 15;
        u64 i1 = i + 1;
        if (d != s.buf) cap = s.cap;
        if (cap < i1) {
            sub_140ad25d0(&s, i, 0, nullptr, 1);
            d = s.p;
        }
        d[i] = static_cast<char>(c);
        s.p[i1] = 0;
        s.len = i1;
        if (end == src + i1 || i1 == 0x40) break;
        i = i1;
    }
    result->p = result->buf;
    sub_1400883a0(result, s.p, i + 1);
    return result;
}

// 0x1405587e0 .. 0x140558cf0: weak_ptr notification lambdas.
void sub_1405587e0(const StdPtrPair* self, u64 arg) {
    NotifyLocked(self, GB_GP(const char, 0x140c7ee58), arg, 0);  // "touch_start"
}
void sub_140558920(const StdPtrPair* self, u64 arg) {
    NotifyLocked(self, GB_GP(const char, 0x140c7ee64), arg, 0);  // "touch_end"
}
void sub_140558a60(const StdPtrPair* self, u64 arg) {
    NotifyLocked(self, GB_GP(const char, 0x140c7ee6e), arg, 0);  // "over_end"
}
void sub_140558ba0(const StdPtrPair* self, u64 arg) {
    NotifyLocked(self, GB_GP(const char, 0x140c7ee77), arg, 1);  // "selected"
}
void sub_140558cf0(const StdPtrPair* self) {
    NotifyLocked(self, GB_GP(const char, 0x140c7ee80), 0, 2);    // "removed"
}

// 0x140558eb0: static destructor of the global at 0x140deff80 (via 0x140d04ad0).
void sub_140558eb0() {
    u8* g = GB_G(u8*, 0x140d04ad0);
    u8* vb = F<u8*>(g, 0x2c8);
    if (vb != nullptr) sub_140af1ff0(vb, static_cast<u64>(F<u8*>(g, 0x2d8) - vb));
    u8* c = F<u8*>(g, 0x168);
    if (c != nullptr) ReleaseStd(c);
    sub_140006e40(g + 0x150);
    c = F<u8*>(g, 0x158);
    if (c != nullptr) BoostWeakRelease(c, reinterpret_cast<void*>(&sub_1400014a0));
    sub_140006e40(g + 0x140);
    c = F<u8*>(g, 0x148);
    if (c != nullptr) BoostWeakRelease(c, reinterpret_cast<void*>(&sub_1400014a0));
    sub_14008c280(F<void*>(g, 0x120));
    static constexpr u64 kStrings[] = {0xf0, 0xd0, 0xb0, 0x90, 0x70, 0x50, 0x30, 0x10};
    for (u64 off : kStrings) {
        RawStr* s = &F<RawStr>(g, off);
        if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
    }
}

// 0x14055c1d0: RadarHudConfig destructor.
void sub_14055c1d0(RadarHudConfig* self) {
    u8* c = self->clock.ctrl_190;
    if (c != nullptr) ReleaseStd(c);
    RawStr* strs[] = {&self->clock.str_160, &self->clock.str_d8,     &self->clock.str_b8,
                      &self->clock.str_98,  &self->clock.text_78,    &self->clock.str_58,
                      &self->clock.kind_38, &self->clock.feature_18, &self->layout.order_c8,
                      &self->layout.anchor_a8, &self->layout.id_88,  &self->layout.name_60,
                      &self->layout.feature_28};
    for (RawStr* s : strs) {
        if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
    }
}

namespace {

inline bool IsCustomMyFeature(const RawStr* s) {
    const u8* p = reinterpret_cast<const u8*>(s->p);
    u64 a, b;
    std::memcpy(&a, p, 8);
    std::memcpy(&b, p + 8, 8);
    return ((a ^ 0x6d2e6d6f74737563ull) | (b ^ 0x7275746165665f79ull)) == 0 && p[16] == 0x65;
}

inline u32 Load32(const char* p) {
    u32 v;
    std::memcpy(&v, p, 4);
    return v;
}

struct CtorGuard342 {
    RadarHudConfig* self;
    int state;  // 1: members up to +0x140 built, 2: fully built
    ~CtorGuard342() {
        if (state == 1) {
            sub_140acf650(&self->clock.feature_18);
            sub_1404c1210(&self->layout.kind_48);
            sub_140acf650(&self->layout.feature_28);
        } else if (state == 2) {
            sub_14055c1d0(self);
        }
    }
};

struct VecGuard342 {
    RawVec* v;
    void (*dtor)(RawVec*);
    bool armed;
    ~VecGuard342() {
        if (armed) dtor(v);
    }
};
}  // namespace

// 0x14055c400: RadarHudConfig constructor from the HUD description at *src.
RadarHudConfig* sub_14055c400(RadarHudConfig* self, const u64* src) {
    RadarLayoutEntry& L = self->layout;
    RadarClockEntry& C = self->clock;
    L.feature_28.buf[0] = 0;
    L.feature_28.p = L.feature_28.buf;
    L.name_60.p = L.name_60.buf;
    L.id_88.p = L.id_88.buf;
    L.anchor_a8.p = L.anchor_a8.buf;
    L.order_c8.p = L.order_c8.buf;
    std::memcpy(L.anchor_a8.buf, "frie", 4);
    L.value_f0 = GB_G(u64, 0x140c80598);
    L.value_20 = 0;
    L.feature_28.len = 0;
    L.kind_48 = 0;
    L.value_50 = 0;
    L.value_58 = 0;
    L.name_60.buf[0] = 0;
    L.name_60.len = 0;
    L.value_80 = 0;
    L.id_88.buf[0] = 0;
    L.id_88.len = 0;
    std::memcpy(L.anchor_a8.buf + 3, "ends", 4);
    L.anchor_a8.buf[7] = 0;
    L.anchor_a8.len = 7;
    std::memcpy(L.order_c8.buf, "afte", 4);
    L.order_c8.buf[4] = 'r';
    L.order_c8.buf[5] = 0;
    L.order_c8.len = 5;
    L.value_e8 = 0;
    L.value_f8 = -1;
    L.flag_fc = 1;
    L.flag_fd = 1;
    L.flag_100 = 0;
    L.value_00 = 0;
    L.value_08 = 0;
    L.value_10 = 0;
    L.value_18 = 0;
    C.value_00 = 0;
    C.value_08 = 0;
    C.feature_18.p = C.feature_18.buf;
    C.value_10 = 0;
    C.feature_18.buf[0] = 0;
    C.feature_18.len = 0;
    CtorGuard342 cg{self, 1};
    sub_1403d12d0(&C.kind_38);
    cg.state = 2;
    self->has_clock = 0;

    // HUD layout entries
    {
        RawVec v1;
        VecGuard342 vg1{&v1, &sub_1404c12a0, false};
        sub_140671d10(&v1, *src);
        vg1.armed = true;
        u8* first = v1.begin;
        u8* last = v1.end;
        if (first != last) {
            u8* it = first;
            while (it != last) {
                RadarLayoutEntry* e = reinterpret_cast<RadarLayoutEntry*>(it);
                if (e->feature_28.len != 0x11 || !IsCustomMyFeature(&e->feature_28)) {
                    it += 0x108;
                    continue;
                }
                bool ok = L.value_00 == 0 && e->id_88.len == 10;
                if (ok) {
                    const char* q = e->id_88.p;
                    u64 w;
                    std::memcpy(&w, q, 8);
                    std::uint16_t h;
                    std::memcpy(&h, q + 8, 2);
                    ok = w == 0x656d2e7261646172ull && h == 0x756e && e->value_10 != 0 &&
                         e->anchor_a8.len == 7 && Load32(e->anchor_a8.p) == 0x65697266u &&
                         Load32(e->anchor_a8.p + 3) == 0x73646e65u && e->order_c8.len == 5 &&
                         Load32(e->order_c8.p) == 0x65746661u && e->order_c8.p[4] == 0x72 &&
                         e->value_e8 == 0x14 && e->kind_48 == 1 && e->value_58 == 0;
                }
                if (!ok) ThrowRuntimeError342(GB_GP(const char, 0x140c7f170));
                L.value_00 = e->value_00;
                L.value_08 = e->value_08;
                L.value_10 = e->value_10;
                L.value_18 = e->value_18;
                L.value_20 = e->value_20;
                sub_140ad2440(&L.feature_28, &e->feature_28);
                L.kind_48 = e->kind_48;
                L.value_50 = e->value_50;
                L.value_58 = e->value_58;
                sub_140ad2440(&L.name_60, &e->name_60);
                L.value_80 = e->value_80;
                sub_140ad2440(&L.id_88, &e->id_88);
                sub_140ad2440(&L.anchor_a8, &e->anchor_a8);
                sub_140ad2440(&L.order_c8, &e->order_c8);
                L.value_e8 = e->value_e8;
                L.value_f0 = e->value_f0;
                L.value_f8 = e->value_f8;
                L.flag_fc = e->flag_fc;
                L.flag_fd = e->flag_fd;
                L.flag_100 = e->flag_100;
                it += 0x108;
            }
            vg1.armed = false;
            for (u8* q = first; q != last; q += 0x108) {
                RadarLayoutEntry* e = reinterpret_cast<RadarLayoutEntry*>(q);
                RawStr* strs[] = {&e->order_c8, &e->anchor_a8, &e->id_88, &e->name_60, &e->feature_28};
                for (RawStr* s : strs)
                    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
            }
        }
        vg1.armed = false;
        if (first != nullptr) sub_140af1ff0(first, static_cast<u64>(v1.cap - first));
    }

    // HUD overlay entries ("hud.overlay")
    RawVec v2;
    {
        LocalStr type;
        std::memcpy(type.buf, "hud.overlay", 11);
        type.buf[11] = 0;
        type.len = 11;
        sub_140678810(&v2, *src, &type);
    }
    {
        VecGuard342 vg2{&v2, &sub_1403d7cd0, true};
        u8* it = v2.begin;
        u8* last = v2.end;
        while (it != last) {
            RadarClockEntry* e = reinterpret_cast<RadarClockEntry*>(it);
            bool match = false;
            if (e->feature_18.len == 0x11 && IsCustomMyFeature(&e->feature_18) && e->kind_38.len == 5 &&
                Load32(e->kind_38.p) == 0x6562616cu && e->kind_38.p[4] == 0x6c) {
                u64 tl = e->text_78.len;
                if (tl != 0) {
                    u64 m = 15;
                    if (tl <= 15) m = tl;
                    i32 r = crt_memcmp_342(e->text_78.p, GB_GP(const char, 0x140c7f1a4), m);
                    match = (static_cast<u32>(r) | static_cast<u32>(m - 15)) == 0;
                }
            }
            if (!match) {
                it += 0x198;
                continue;
            }
            if (C.value_00 != 0) ThrowRuntimeError342(GB_GP(const char, 0x140c7f1b4));
            C.value_00 = e->value_00;
            C.value_08 = e->value_08;
            C.value_10 = e->value_10;
            sub_140ad2440(&C.feature_18, &e->feature_18);
            sub_140ad2440(&C.kind_38, &e->kind_38);
            sub_140ad2440(&C.str_58, &e->str_58);
            sub_140ad2440(&C.text_78, &e->text_78);
            sub_140ad2440(&C.str_98, &e->str_98);
            sub_140ad2440(&C.str_b8, &e->str_b8);
            sub_140ad2440(&C.str_d8, &e->str_d8);
            std::memcpy(C.raw_f8, e->raw_f8, 0x30);
            C.value_128 = e->value_128;
            C.value_130 = e->value_130;
            C.value_138 = e->value_138;
            C.value_140 = e->value_140;
            C.value_150 = e->value_150;
            C.value_148 = e->value_148;
            C.value_154 = e->value_154;
            C.value_158 = e->value_158;
            C.flag_15c = e->flag_15c;
            C.flag_15d = e->flag_15d;
            C.flag_15e = e->flag_15e;
            C.flag_15f = e->flag_15f;
            sub_140ad2440(&C.str_160, &e->str_160);
            C.value_180 = e->value_180;
            C.ptr_188 = e->ptr_188;
            sub_14008a950(&C.ctrl_190, &e->ctrl_190);
            it += 0x198;
            self->has_clock = 1;
        }
        vg2.armed = false;
        sub_1403d7cd0(&v2);
    }
    cg.state = 0;
    return self;
}

// 0x14055cc60: does the boss-barrier marker <dir>/<name>.<barrier> exist as an
// empty regular file?  1 = yes, 0 = absent (errno ENOENT); throws otherwise.
u32 sub_14055cc60(const RawStr* name, const RawStr* barrier) {
    u8* g = BossState();
    u64 dlen = F<u64>(g, 0x78);
    const char* dp = F<const char*>(g, 0x70);
    LocalStr path;
    {
        LocalStr s0;
        sub_140ad2260(&s0, dlen + 1);
        if (kMaxLen - s0.len < dlen) LengthError(0);
        sub_140ad2390(&s0, dp, dlen);
        if (s0.len == kMaxLen) LengthError(0);
        sub_140ad2390(&s0, GB_GP(const char, 0x140c7f1e6), 1);  // "/"
        if (kMaxLen - s0.len < name->len) LengthError(0);
        RawStr* r = sub_140ad2390(&s0, name->p, name->len);
        LocalStr s1;
        MoveFrom(&s1, r);
        if (s1.len == kMaxLen) LengthError(0);
        r = sub_140ad2390(&s1, GB_GP(const char, 0x140c7f1e8), 1);  // "."
        LocalStr s2;
        MoveFrom(&s2, r);
        if (kMaxLen - s2.len < barrier->len) LengthError(0);
        r = sub_140ad2390(&s2, barrier->p, barrier->len);
        MoveFrom(&path, r);
    }
    alignas(16) u8 st[0x30];
    std::memset(st, 0, sizeof st);
    DWORD attr = GetFileAttributesA(path.p);
    if (attr == 0xffffffffu) {
        DWORD err = GetLastError();
        int e;
        if (err == 0x20) {
            e = 0xd;
        } else if (err > 0x20) {
            e = 5;
            if (err == 0xce) e = 0x26;
        } else if (err > 3) {
            e = (err == 5) ? 0xd : 5;
        } else {
            e = (err < 2) ? 5 : 2;
        }
        *_errno() = e;
    } else if ((attr & 0x400) != 0) {
        *_errno() = 0x72;
    } else if (crt_stat_342(path.p, st) == 0) {
        std::uint16_t mode;
        std::memcpy(&mode, st + 6, 2);
        u32 size;
        std::memcpy(&size, st + 0x14, 4);
        if ((mode & 0xf000) == 0x8000 && size == 0) return 1;
        ThrowRuntimeErrorConcat342(GB_GP(const char, 0x140c7f1ea), barrier);  // "invalid boss barrier "
    }
    if (*_errno() != 2) ThrowRuntimeErrorConcat342(GB_GP(const char, 0x140c7f200), barrier);
    return 0;
}

// 0x14055d1c0: create the boss-barrier marker <dir>/<role>.<name> once.
void sub_14055d1c0(const RawStr* name) {
    u8* g = BossState();
    if (sub_140478300(g + 0x150, name->p, name->len) != g + 0x158) return;
    LocalStr path;
    {
        LocalStr s0;
        sub_140087fa0(&s0, F<const char*>(g, 0x70), F<u64>(g, 0x78), GB_GP(const char, 0x140c7f1e6));
        if (kMaxLen - s0.len < F<u64>(g, 0x18)) LengthError(0);
        RawStr* r = sub_140ad2390(&s0, F<const char*>(g, 0x10), F<u64>(g, 0x18));
        LocalStr s1;
        MoveFrom(&s1, r);
        if (s1.len == kMaxLen) LengthError(0);
        r = sub_140ad2390(&s1, GB_GP(const char, 0x140c7f1e8), 1);
        LocalStr s2;
        MoveFrom(&s2, r);
        if (kMaxLen - s2.len < name->len) LengthError(0);
        r = sub_140ad2390(&s2, name->p, name->len);
        MoveFrom(&path, r);
    }
    int fd = crt_open_342(path.p, 0x501, 0x180);
    if (fd < 0) ThrowRuntimeErrorConcat342(GB_GP(const char, 0x140c7f21d), name);  // "cannot create boss barrier "
    if (crt_close_342(fd) != 0)
        ThrowRuntimeErrorConcat342(GB_GP(const char, 0x140c7f239), name);  // "cannot close boss barrier "
    alignas(8) u8 ins[16];
    sub_14049fbb0(ins, g + 0x150, name);
    sub_140305160(GB_GP(const char, 0x140c7f258), F<const char*>(g, 0x10), F<const char*>(g, 0x50), name->p);
}

namespace {
struct BoostRelGuard {
    u8* ctrl;
    ~BoostRelGuard() {
        if (ctrl != nullptr) sub_140001a90(ctrl);
    }
};
struct GcLockGuard {
    GcLock* gc;
    int state;  // 1: buffer constructed, 2: locked
    ~GcLockGuard() {
        if (state == 2)
            sub_140001bd0(gc);
        else if (state == 1 && gc->buffer != nullptr)
            sub_140b6df20(gc);
    }
};
}  // namespace

// 0x140561520: tear down the boss-barrier connections and shared state.
void sub_140561520() {
    u8* g = BossState();
    u8* c1 = F<u8*>(g, 0x450);
    if (c1 != nullptr && LockBoost(c1)) {
        BoostRelGuard rg{c1};
        void* px = F<void*>(g, 0x448);
        if (px != nullptr) sub_140006cb0(px);
        rg.ctrl = nullptr;
        sub_140001a90(c1);
    }
    u8* c2 = F<u8*>(g, 0x460);
    if (c2 != nullptr && LockBoost(c2)) {
        u8* body = F<u8*>(g, 0x458);
        if (body == nullptr) {
            sub_140001a90(c2);
        } else {
            BoostRelGuard rg{c2};
            GcLock gc;
            gc.mutex = body;
            gc.buffer = gc.storage;
            gc.capacity = 10;
            gc.size = 0;
            {
                GcLockGuard lg{&gc, 1};
                GB_VCALL(void(void*), body, 0x18)(body);
                lg.state = 2;
                if (F<u8>(body, 0x18) != 0) {
                    F<u8>(body, 0x18) = 0;
                    sub_1400888e0(body, &gc);
                }
                lg.state = 0;
            }
            GB_VCALL(void(void*), gc.mutex, 0x20)(gc.mutex);
            u8* buf = gc.buffer;
            if (buf != nullptr) {
                u64 n = gc.size;
                if (n != 0) {
                    u8* lo = buf - 0x10;
                    u8* hi = buf + ((n - 1) << 4);
                    while (lo < hi) {
                        u8* c = F<u8*>(hi, 8);
                        if (c != nullptr && __atomic_sub_fetch(&F<i32>(c, 8), 1, __ATOMIC_ACQ_REL) == 0) {
                            GB_VCALL(void(void*), c, 0x10)(c);
                            BoostWeakRelease(c, GB_G(void*, 0x140d05610));
                        }
                        hi -= 0x10;
                    }
                    buf = gc.buffer;
                }
                if (gc.capacity > 10) sub_140af1ff0(buf, gc.capacity << 4);
            }
            rg.ctrl = nullptr;
            sub_140001a90(c2);
        }
    }
    sub_140006e40(g + 0x468);
    sub_140006e40(g + 0x478);
    sub_140006e40(g + 0x488);
    sub_140006e40(g + 0x498);
    u8* c = F<u8*>(g, 0x440);
    F<u64>(g, 0x438) = 0;
    F<u64>(g, 0x440) = 0;
    if (c != nullptr) ReleaseStd(c);
}

// 0x140561840: log LUA_BOSS_GATE when the "<phase>:<reason>" key changes.
void sub_140561840(void* ctx, u8* view, const RawStr* reason, float x, float y) {
    u8* g = BossState();
    u32 v = F<u32>(g, 0x398);
    LocalStr key;
    {
        LocalStr num;
        u64 len;
        if (v <= 9) {
            sub_140ad2260(&num, 1);
            len = 1;
            num.p[0] = static_cast<char>(v + 0x30);
            num.p[len] = 0;
        } else {
            u32 pos = 1;
            u32 t = v;
            u32 ln;
            for (;;) {
                if (t <= 0x63) {
                    ln = pos + 1;
                    break;
                }
                if (t <= 0x3e7) {
                    ln = pos + 2;
                    pos += 1;
                    break;
                }
                if (t <= 0x270f) {
                    ln = pos + 3;
                    pos += 2;
                    break;
                }
                ln = pos + 4;
                if (t <= 0x1869f) {
                    pos += 3;
                    break;
                }
                pos = ln;
                t /= 0x2710u;
            }
            len = ln;
            sub_140ad2260(&num, len);
            const char* T = GB_GP(const char, 0x140c814b0);  // "000102...99"
            char* d = num.p;
            bool two = true;
            if (v > 0x63) {
                u32 old;
                do {
                    u32 rem = v % 100;
                    old = v;
                    v /= 100;
                    u32 idx = rem * 2;
                    d[pos] = T[idx + 1];
                    d[pos - 1] = T[idx];
                    pos -= 2;
                } while (old > 0x270f);
                two = old > 0x3e7;
            }
            if (two) {
                d[0] = T[2 * v];
                d[1] = T[2 * v + 1];
            } else {
                d[0] = static_cast<char>(v + 0x30);
            }
            num.p[len] = 0;
        }
        num.len = len;
        RawStr* r = sub_140ad2390(&num, GB_GP(const char, 0x140c805c0), 1);  // ":"
        LocalStr t2;
        MoveFrom(&t2, r);
        if (kMaxLen - t2.len < reason->len) LengthError(1);
        r = sub_140ad2390(&t2, reason->p, reason->len);
        MoveFrom(&key, r);
    }
    RawStr* last = &F<RawStr>(g, 0x130);
    if (key.len == last->len && (key.len == 0 || crt_memcmp_342(key.p, last->p, key.len) == 0)) return;
    sub_140ad2440(last, &key);
    float console_h = sub_1401536d0(F<u8*>(ctx, 8) + 0xdc00);
    u8* o10 = F<u8*>(ctx, 0x10);
    u64 handle = F<u64>(view, 0);
    u32 visible = F<u8>(view, 0xfc);
    double dch = static_cast<double>(console_h);
    double dy = static_cast<double>(y);
    double dx = static_cast<double>(x);
    u64 scope = F<u64>(o10, 0xd78);
    u32 enabled = F<u8>(view, 0xfd);
    u64 view_id = F<u32>(F<u8*>(ctx, 8), 0x10e30);
    u32 focus = sdl_keyboard_focus_342() != nullptr;
    u32 phase = F<u32>(g, 0x398);
    sub_140305160(GB_GP(const char, 0x140c805d8), F<const char*>(g, 0x10), F<const char*>(g, 0x50), phase,
                  reason->p, static_cast<u32>(*F<u8*>(ctx, 0)), focus, enabled, visible, handle, view_id, scope,
                  dx, dy, dch);
}

// 0x140561e90: remember <dir>/<role>.<name>.bmp once per name.
void sub_140561e90(const RawStr* name) {
    u8* g = BossState();
    if (F<u64>(g, 0x118) != 0) return;
    if (sub_140478300(g + 0x180, name->p, name->len) != g + 0x188) return;
    {
        LocalStr s0;
        sub_140087fa0(&s0, F<const char*>(g, 0x70), F<u64>(g, 0x78), GB_GP(const char, 0x140c8067f));
        if (kMaxLen - s0.len < F<u64>(g, 0x18)) LengthError(1);
        RawStr* r = sub_140ad2390(&s0, F<const char*>(g, 0x10), F<u64>(g, 0x18));
        LocalStr s1;
        MoveFrom(&s1, r);
        if (s1.len == kMaxLen) LengthError(1);
        r = sub_140ad2390(&s1, GB_GP(const char, 0x140c80681), 1);  // "."
        LocalStr s2;
        MoveFrom(&s2, r);
        if (kMaxLen - s2.len < name->len) LengthError(1);
        r = sub_140ad2390(&s2, name->p, name->len);
        LocalStr s3;
        MoveFrom(&s3, r);
        if (kMaxLen - s3.len < 4) LengthError(1);
        r = sub_140ad2390(&s3, GB_GP(const char, 0x140c80683), 4);  // ".bmp"
        LocalStr s4;
        MoveFrom(&s4, r);
        // g+0x110 = std::move(s4)
        RawStr* d = &F<RawStr>(g, 0x110);
        char* dp = d->p;
        if (s4.p == s4.buf) {
            u64 n = s4.len;
            if (n != 0) {
                if (n == 1)
                    dp[0] = s4.buf[0];
                else
                    std::memcpy(dp, s4.buf, n);
                n = s4.len;
                dp = d->p;
            }
            dp[n] = 0;
            d->len = n;
        } else if (dp == d->buf) {
            d->p = s4.p;
            d->len = s4.len;
            d->cap = s4.cap;
            s4.p = s4.buf;
        } else {
            u64 old_cap = d->cap;
            d->p = s4.p;
            d->len = s4.len;
            d->cap = s4.cap;
            if (dp != nullptr) {
                s4.p = dp;
                s4.cap = old_cap;
            } else {
                s4.p = s4.buf;
            }
        }
        s4.p[0] = 0;
    }
    alignas(8) u8 ins[16];
    sub_14049fbb0(ins, g + 0x180, name);
}

namespace {
struct FnGuard342 {
    BoostFunction* tmp;
    SlotTemp* slot;
    bool armed;
    ~FnGuard342() {
        if (armed) {
            FunctionDestroy(tmp);
            FunctionDestroy(&slot->fn_18);
            sub_140078310(slot);
        }
    }
};
struct SlotGuard342 {
    SlotTemp* slot;
    void (*dtor)(SlotTemp*);
    bool armed;
    ~SlotGuard342() {
        if (armed) dtor(slot);
    }
};

}  // namespace

// 0x140562540: arm the boss-barrier verification for (role, stage, dir, token).
bool sub_140562540(u8* app, const RawStr* role, const RawStr* stage, const RawStr* dir, const RawStr* token) {
    if (F<u8>(BossState(), 0) != 0) return false;
    if (!(role->len == 6 && crt_memcmp_342(role->p, GB_GP(const char, 0x140c80690), 6) == 0)) {
        bool r = sub_140076850(role, GB_GP(const char, 0x140c80688));  // "partner"
        if (!r) return r;
    }
    bool initial = sub_140076850(stage, GB_GP(const char, 0x140c80697));  // "initial"
    if (!initial && !sub_140076850(stage, GB_GP(const char, 0x140c8069f))) {  // "resume"
        bool r = sub_140076850(stage, GB_GP(const char, 0x140c806a6));          // "verify"
        if (!r) return r;
    }
    u64 dlen = dir->len;
    if (dlen == 0) return false;
    bool ok = sub_14078cb00(dir->p);
    if (!ok) return ok;
    if (dlen > 0x103) return false;
    bool need_empty_token = true;
    if (!initial) {
        bool r = sub_14054bae0(token);
        if (!r) return r;
        need_empty_token = sub_140076850(stage, GB_GP(const char, 0x140c80697));
    }
    if (need_empty_token && token->len != 0) return false;
    alignas(16) char full[0x110];
    crt_memset_342(full, 0, 0x104);
    alignas(16) u32 st[12];
    for (int i = 0; i < 12; ++i) st[i] = 0;
    if (sub_14078cb50(dir->p, full) == nullptr) return false;
    if (crt_stat_342(full, st) != 0) return false;
    std::uint16_t mode;
    std::memcpy(&mode, reinterpret_cast<u8*>(st) + 6, 2);
    if ((mode & 0xf000) != 0x4000) return false;

    sub_140ad2440(BossState() + 0x10, role);
    bool lead = sub_140076850(role, GB_GP(const char, 0x140c80690));  // "leader"
    sub_140ad1160(BossState() + 0x30,
                  lead ? GB_GP(const char, 0x140c80688) : GB_GP(const char, 0x140c80690));
    bool lead2 = sub_140076850(role, GB_GP(const char, 0x140c80690));
    u8* g = BossState();
    F<u8>(g, 1) = lead2;
    sub_140ad2440(g + 0x50, stage);
    sub_140ad1160(BossState() + 0x70, full);
    sub_140ad2440(BossState() + 0x90, token);

    struct Conn {
        u64 vtable_va;
        bool bound;
        u64 signal_off;
        u64 conn_off;
    };
    static constexpr Conn kConns[4] = {
        {0x140c81470, false, 0xe290, 0x4a8},
        {0x140c81480, false, 0xdc88, 0x4b8},
        {0x140c81490, true, 0xdf00, 0x4d8},
        {0x140c814a0, true, 0xbbb0, 0x4e8},
    };
    F<u8>(BossState(), 0) = 1;
    for (const Conn& k : kConns) {
        alignas(16) BoostFunction fn;
        alignas(16) SlotTemp slot;
        slot.value_00 = 0;
        slot.value_08 = 0;
        slot.value_10 = 0;
        slot.fn_18.vtable = 0;
        if (k.bound) fn.functor[0] = reinterpret_cast<u64>(app);
        fn.vtable = reinterpret_cast<u64>(GB_GP(char, k.vtable_va)) | 1;
        {
            FnGuard342 fg{&fn, &slot, true};
            if (k.bound)
                sub_1400ae450(&fn, &slot.fn_18);
            else
                sub_1400ae0f0(&fn, &slot.fn_18);
            fg.armed = false;
        }
        FunctionDestroy(&fn);
        void (*slot_dtor)(SlotTemp*) = k.bound ? &sub_14000eef0 : &sub_14000ecb0;
        {
            SlotGuard342 sg{&slot, slot_dtor, true};
            StdPtrPair* conn = reinterpret_cast<StdPtrPair*>(&fn);
            void* signal = F<void*>(app, k.signal_off);
            if (k.bound)
                sub_14008c840(conn, signal, &slot);
            else
                sub_14008c3c0(conn, signal, &slot);
            u8* dst = BossState() + k.conn_off;
            sub_140006e40(dst);
            sub_140001cf0(dst, conn);
            if (conn->ctrl != nullptr) sub_140001ae0(conn->ctrl);
            sg.armed = false;
        }
        slot_dtor(&slot);
    }
    return ok;
}

}  // namespace gt::ui

GB_HOOK(0x140558640, gt::ui::sub_140558640)
GB_HOOK(0x1405587e0, gt::ui::sub_1405587e0)
GB_HOOK(0x140558920, gt::ui::sub_140558920)
GB_HOOK(0x140558a60, gt::ui::sub_140558a60)
GB_HOOK(0x140558ba0, gt::ui::sub_140558ba0)
GB_HOOK(0x140558cf0, gt::ui::sub_140558cf0)
GB_HOOK(0x140558eb0, gt::ui::sub_140558eb0)
GB_HOOK(0x14055c1d0, gt::ui::sub_14055c1d0)
GB_HOOK(0x14055c400, gt::ui::sub_14055c400)
GB_HOOK(0x14055cc60, gt::ui::sub_14055cc60)
GB_HOOK(0x14055d1c0, gt::ui::sub_14055d1c0)
GB_HOOK(0x140561520, gt::ui::sub_140561520)
GB_HOOK(0x140561840, gt::ui::sub_140561840)
GB_HOOK(0x140561e90, gt::ui::sub_140561e90)
GB_HOOK(0x140562540, gt::ui::sub_140562540)
