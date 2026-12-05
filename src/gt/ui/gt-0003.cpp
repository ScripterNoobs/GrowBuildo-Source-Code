// Batch gt-0003 (index 2): gt-app functions 0x140001520..0x140005810,
// translated from the original disassembly (out/base.exe) with the ida-full
// Hex-Rays output as a guide.
//
// Identified content (LTO-inlined library code is translated as the binary
// does it, with the original out-of-line helpers):
//   * std::to_string(int / unsigned / unsigned long)   0x140001520/1770/19a0
//   * boost::detail::sp_counted_base release()/weak_release()  0x140001a90/1ae0
//   * boost::signals2 slot track() / garbage_collecting_lock dtor /
//     weak_ptr move-assign / ~slot                       0x140001b10/1bd0/1cf0/3e80/40b0
//   * Proton Variant::GetVector2()/GetUINT32()           0x140001db0/1f40
//   * App packet senders (TankPacket, text type 2, "action|quit_to_exit")
//     through NetClient::Send (0x1405bd990)              0x140001f90/2380/22a0
//   * std::map lookups / dumps on the game-logic object  0x140002440/24c0/2e40/30c0/3e00
//   * tile counters over the 512-entry array at +0x1f10  0x140002ee0/3180
//   * game-logic reset (0x1400032c0), several constructors/destructors.
//
// String layout: std::__cxx11::string { char* p; u64 len; union { u64 cap;
// char buf[16]; } } (32 bytes).  Exception paths: landing pads are
// reproduced with try/catch(...) { same cleanup; throw; } calling the same
// out-of-line helpers where the original does.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace {
struct Str;
}

extern "C" {
// libstdc++ / libsupc++ (original instances)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void sub_140ad2260(void* s, std::uint64_t n);                     // string::reserve
void* sub_140ad2390(void* s, const char* p, std::uint64_t n);     // string::_M_append
void* sub_140acf670(void* s, std::uint64_t pos, std::uint64_t n1, const char* p,
                    std::uint64_t n2);                            // string::_M_replace
void sub_140acf650(void* s);                                      // string::_M_dispose
[[noreturn]] void sub_140b99a30(const char* what);                // __throw_length_error
void* sub_140aec260(void* node);                                  // _Rb_tree_increment
void sub_140077ce0(void* cb);                                     // _Sp_counted_base::_M_release_last_use_cold
// app / proton
void sub_140077b60(void* s, std::uint64_t len, std::uint64_t val);  // to_string(ulong) writer
void sub_140001a90(void* pi);                                     // boost sp_counted_base::release
void sub_140001ae0(void* pi);                                     // boost sp_counted_base::weak_release
void sub_140088600(void* vec, void* variant);                     // tracked-objects push_back
void sub_140088570(void* variant);                                // ~tracked variant
void sub_140088ca0(void* sig, void* variant);                     // Variant changed-signal invoke
void sub_14073e980(void* out_vec, void* tank_packet);             // build TankPacket buffer
void sub_14073e8b0(void* out_vec, int type, void* str);           // build text packet buffer
bool sub_1405bd990(void* net, void* peer, void* buf, std::uint32_t flags);  // NetClient::Send
void* sub_1405cfad0(void* vardb, void* name);                     // VariantDB::GetVar
void* sub_1405e98f0(void* entity, void* name);                    // component by name
void* sub_1405e9310(void* entity, void* name);                    // entity by name
void sub_140075c40(void* s, const char* cstr, void* alloc);       // std::string(const char*)
bool sub_1401466a0(void* app, void* str);                         // send GAME_MESSAGE text
bool sub_1402ad130(void* p);
// 0x1400032c0 callees
void sub_14009d070(void* root);
void sub_14009d3c0(void* root);
void sub_14009d570(void* root);
void sub_14020bf30(void* app);
void sub_1401d8510(void* app);
void sub_140248c20(void* root);
void sub_140244010(void* root);
void sub_140248dd0(void* root);
void sub_14009d720(void* root);
void sub_14009d8d0(void* root);
void sub_14009da80(void* root);
void sub_14009dd60(void* root);
void sub_14009df10(void* root);
void sub_14009e0c0(void* root);
void sub_14009e270(void* root);
void sub_14009e2b0(void* root);
void sub_1407c30d0(void* tree, void* root);
void sub_1401d12a0(void* obj);
// constructors
void sub_140082760(void* obj);
void sub_140081e00(void* obj);
void sub_140082f10(void* obj);
void sub_140083290(void* obj);
void sub_140082ae0(void* obj);
void sub_140077d20(void* obj);
void* sub_1400dcdb0(void* cb);                                    // sp_ms_deleter address
void sub_1400b4190(void* sp, void* p);                            // boost::shared_ptr<combiner>(p)
void sub_14009e460(void* sp, void* p);                            // boost::shared_ptr<mutex>(p)
void sub_140b6f52d(void* grouped_list);                           // checked_delete(grouped_list)
void sub_140b6e391(void* signal_impl);                            // checked_delete(signal_impl)
void sub_1400057b0(void* cb);                                     // std _Sp_counted_base::_M_release
__declspec(dllimport) void __stdcall InitializeCriticalSection(void* cs);
}

namespace gt::ui {

namespace {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;

template <class T>
inline T& F(void* base, std::size_t off) {
    return GB_FIELD(T, base, off);
}
template <class T>
inline void St(void* base, std::size_t off, T v) {
    GB_FIELD(T, base, off) = v;
}
inline char* At(void* base, std::size_t off) { return static_cast<char*>(base) + off; }
inline void Z16(void* base, std::size_t off) {
    GB_FIELD(u64, base, off) = 0;
    GB_FIELD(u64, base, off + 8) = 0;
}
inline void* VT(u64 va) { return ::gb_image_base + (va - GB_IMAGE_BASE); }

}  // namespace
}  // namespace gt::ui

namespace {
// std::__cxx11::string
struct Str {
    char* p;
    std::uint64_t len;
    union {
        std::uint64_t cap;
        char buf[16];
    };
};
static_assert(sizeof(Str) == 32);
static_assert(offsetof(Str, cap) == 0x10);
}  // namespace

namespace gt::ui {
namespace {

constexpr char kDigits[201] =
    "0001020304050607080910111213141516171819"
    "2021222324252627282930313233343536373839"
    "4041424344454647484950515253545556575859"
    "6061626364656667686970717273747576777879"
    "8081828384858687888990919293949596979899";

inline void StrInitEmpty(Str* s) {
    s->p = s->buf;
    s->buf[0] = 0;
    s->len = 0;
}
inline void StrDisposeInline(Str* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}
// basic_string(basic_string&&): steal or copy the local buffer, empty the source.
inline void StrMove(Str* d, Str* s) {
    d->p = d->buf;
    if (s->p == s->buf) {
        u64 n = s->len + 1;
        for (u64 i = 0; i < n; ++i) d->buf[i] = s->buf[i];
    } else {
        d->p = s->p;
        d->cap = s->cap;
    }
    d->len = s->len;
    s->p = s->buf;
    s->buf[0] = 0;
    s->len = 0;
}
inline u64 StrCapacity(const Str* s) { return s->p == s->buf ? 15 : s->cap; }

struct ScopedStr {
    Str s;
    ScopedStr() { StrInitEmpty(&s); }
    ~ScopedStr() { StrDisposeInline(&s); }
    ScopedStr(const ScopedStr&) = delete;
    ScopedStr& operator=(const ScopedStr&) = delete;
};

// std::__detail::__to_chars_len (base 10) for 32-bit values.
inline u32 ToCharsLen32(u32 v) {
    u32 n = 1;
    for (;;) {
        if (v < 10) return n;
        if (v < 100) return n + 1;
        if (v < 1000) return n + 2;
        if (v < 10000) return n + 3;
        v /= 10000u;
        n += 4;
    }
}
inline u32 ToCharsLen64(u64 v) {
    u32 n = 1;
    for (;;) {
        if (v < 10) return n;
        if (v < 100) return n + 1;
        if (v < 1000) return n + 2;
        if (v < 10000) return n + 3;
        v /= 10000u;
        n += 4;
    }
}
// std::__detail::__to_chars_10_impl
inline void ToChars10(char* first, u32 len, u32 val) {
    u32 pos = len - 1;
    while (val >= 100) {
        const u32 num = (val % 100) * 2;
        val /= 100;
        first[pos] = kDigits[num + 1];
        first[pos - 1] = kDigits[num];
        pos -= 2;
    }
    if (val >= 10) {
        const u32 num = val * 2;
        first[1] = kDigits[num + 1];
        first[0] = kDigits[num];
    } else {
        first[0] = static_cast<char>('0' + val);
    }
}
// std::to_string(unsigned) into a fresh string (reserve, digits, set length).
inline void ToString10U32(Str* s, u32 val) {
    const u32 len = ToCharsLen32(val);
    StrInitEmpty(s);
    sub_140ad2260(s, len);
    ToChars10(s->p, len, val);
    s->p[len] = 0;
    s->len = len;
}

// boost::detail::sp_counted_base::destroy() (default 0x1400014a0 devirtualized)
inline void BoostDestroy(void* pi) {
    auto destroy = GB_VCALL(void(void*), pi, 0x18);
    if (destroy == GB_FNP(void(void*), 0x1400014a0)) {
        GB_VCALL(void(void*), pi, 0x08)(pi);
    } else {
        destroy(pi);
    }
}
inline void BoostWeakRelease(void* pi) {
    if (__atomic_sub_fetch(&F<i32>(pi, 0xc), 1, __ATOMIC_ACQ_REL) == 0) BoostDestroy(pi);
}
inline void BoostRelease(void* pi) {
    if (__atomic_sub_fetch(&F<i32>(pi, 8), 1, __ATOMIC_ACQ_REL) == 0) {
        GB_VCALL(void(void*), pi, 0x10)(pi);
        BoostWeakRelease(pi);
    }
}

// std::function at base+off: ~_Function_base
inline void FunctionDestroy(void* base, std::size_t off) {
    using Manager = void (*)(void*, void*, int);
    Manager m = F<Manager>(base, off + 0x10);
    if (m != nullptr) m(At(base, off), At(base, off), 3);
}

// Proton Variant: +0 type, +0x10 value, +0x40 signal (impl at +8).
inline void VariantInitType(void* v, u32 type) {
    void* sig = F<void*>(v, 0x40);
    F<u32>(v, 0) = type;
    F<u32>(v, 0x10) = 0;
    if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), v);
}

// std::vector<u8> temporary as built by the packet builders.
struct ByteVec {
    char* begin;
    char* end;
    char* cap;
};

// boost::signals2 tracked-object variant element (24 bytes) destructor.
inline void TrackedVariantDestroy(char* e) {
    i32 w = F<i32>(e, 0);
    i32 which = w ^ (w >> 31);
    if (which == 1) {
        void* pn = F<void*>(e, 0x10);
        if (pn != nullptr) BoostWeakRelease(pn);
    } else if (which == 2) {
        void* impl = F<void*>(e, 8);
        if (impl != nullptr) GB_VCALL(void(void*), impl, 0x08)(impl);
    } else {
        void* pn = F<void*>(e, 0x10);
        if (pn != nullptr) BoostWeakRelease(pn);
    }
}

// boost::signals2::slot<...>::~slot(): ~boost::function (+0x18 vtable,
// functor at +0x20), ~vector<tracked variant> (+0 begin, +8 end, +0x10 cap).
inline void SlotDestroy(char* s) {
    u64 vt = F<u64>(s, 0x18);
    if (vt != 0 && (vt & 1) == 0) {
        using Mgr = void (*)(void*, void*, int);
        Mgr m = *reinterpret_cast<Mgr*>(vt & ~u64{1});
        if (m != nullptr) m(s + 0x20, s + 0x20, 2);
    }
    char* end = F<char*>(s, 8);
    char* it = F<char*>(s, 0);
    if (end != it) {
        do {
            TrackedVariantDestroy(it);
            it += 0x18;
        } while (end != it);
        it = F<char*>(s, 0);
    }
    if (it != nullptr) sub_140af1ff0(it, static_cast<u64>(F<char*>(s, 0x10) - it));
}

// Inlined base destructor of the member objects built by 0x140082760 /
// 0x140081e00 / 0x140082f10 / 0x140083290 / 0x140082ae0: reset the vtable,
// release the boost::shared_ptr count at pn_off.
inline void VtRelease(void* obj, u64 vtable_va, void* pn_owner, std::size_t pn_off) {
    void* pn = F<void*>(pn_owner, pn_off);
    F<void*>(obj, 0) = VT(vtable_va);
    if (pn != nullptr) sub_140001a90(pn);
}
inline void ReleaseIf(void* pn) {
    if (pn != nullptr) sub_140001a90(pn);
}

// libstdc++ _Rb_tree lower_bound on a map whose header is at hdr
// (root at hdr+8); key int at node+0x20.
inline char* LowerBoundI32(char* hdr, i32 key) {
    char* x = F<char*>(hdr, 8);
    char* y = hdr;
    while (x != nullptr) {
        if (!(F<i32>(x, 0x20) < key)) {
            y = x;
            x = F<char*>(x, 0x10);
        } else {
            x = F<char*>(x, 0x18);
        }
    }
    return y;
}
inline char* LowerBoundU32(char* hdr, u32 key) {
    char* x = F<char*>(hdr, 8);
    char* y = hdr;
    while (x != nullptr) {
        if (!(F<u32>(x, 0x20) < key)) {
            y = x;
            x = F<char*>(x, 0x10);
        } else {
            x = F<char*>(x, 0x18);
        }
    }
    return y;
}

// Reset an rb-tree header after _M_erase (root, leftmost, rightmost, count).
inline void TreeReset(void* o, std::size_t hdr) {
    F<u64>(o, hdr + 8) = 0;
    F<char*>(o, hdr + 0x10) = At(o, hdr);
    F<char*>(o, hdr + 0x18) = At(o, hdr);
    F<u64>(o, hdr + 0x20) = 0;
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x140001520: std::to_string(int)
Str* ToStringInt(Str* out, i32 value) {
    const u32 neg = static_cast<u32>(value) >> 31;
    const u32 uval = neg ? 0u - static_cast<u32>(value) : static_cast<u32>(value);
    const u32 ulen = ToCharsLen32(uval);
    const u64 total = static_cast<u64>(ulen + neg);
    StrInitEmpty(out);
    sub_140ad2260(out, total);
    char* p = out->p;
    p[0] = '-';
    ToChars10(p + neg, ulen, uval);
    out->p[total] = 0;
    out->len = total;
    return out;
}

// 0x140001770: std::to_string(unsigned)
Str* ToStringUInt(Str* out, u32 value) {
    const u32 len = ToCharsLen32(value);
    StrInitEmpty(out);
    sub_140ad2260(out, len);
    ToChars10(out->p, len, value);
    out->p[len] = 0;
    out->len = len;
    return out;
}

// 0x1400019a0: std::to_string(unsigned long long) via the out-of-line
// __resize_and_overwrite writer 0x140077b60.
Str* ToStringU64(Str* out, u64 value) {
    const u32 len = ToCharsLen64(value);
    out->buf[0] = 0;
    out->p = out->buf;
    out->len = 0;
    try {
        sub_140077b60(out, len, value);
    } catch (...) {
        sub_140acf650(out);
        throw;
    }
    return out;
}

// 0x140001a90: boost::detail::sp_counted_base::release()
void SpCountedRelease(void* pi) { BoostRelease(pi); }

// 0x140001ae0: boost::detail::sp_counted_base::weak_release()
void SpCountedWeakRelease(void* pi) { BoostWeakRelease(pi); }

// 0x140001b10: slot_base::track(weak_ptr): push a tracked variant (which=0,
// copy of the weak_ptr) into the tracked-objects vector, destroy the temporary.
void SlotTrackWeak(void* tracked_vec, void* weak) {
    if (weak == nullptr) return;
    void* px = F<void*>(weak, 0);
    void* pn = F<void*>(weak, 8);
    if (pn != nullptr) __atomic_add_fetch(&F<i32>(pn, 0xc), 1, __ATOMIC_ACQ_REL);
    alignas(16) char var[0x18];
    F<i32>(var, 0) = 0;
    F<void*>(var, 8) = px;
    F<void*>(var, 0x10) = pn;
    try {
        sub_140088600(tracked_vec, var);
    } catch (...) {
        sub_140088570(var);
        throw;
    }
    i32 w = F<i32>(var, 0);
    i32 which = w ^ (w >> 31);
    if (which == 1) {
        void* c = F<void*>(var, 0x10);
        if (c != nullptr) BoostWeakRelease(c);
    } else if (which == 2) {
        void* impl = F<void*>(var, 8);
        if (impl != nullptr) GB_VCALL(void(void*), impl, 0x08)(impl);
    } else {
        void* c = F<void*>(var, 0x10);
        if (c != nullptr) sub_140001ae0(c);
    }
}

// 0x140001bd0: ~garbage_collecting_lock<connection_body_base>: unlock, then
// ~auto_buffer<shared_ptr<void>, store_n_objects<10>>.
void GcLockDestroy(char* lk) {
    void* m = F<void*>(lk, 0xb8);
    GB_VCALL(void(void*), m, 0x20)(m);
    char* buf = F<char*>(lk, 0xa8);
    if (buf == nullptr) return;
    u64 size = F<u64>(lk, 0xb0);
    if (size != 0) {
        char* const stop = buf - 0x10;
        char* it = buf + (size - 1) * 0x10;
        if (reinterpret_cast<std::uintptr_t>(stop) < reinterpret_cast<std::uintptr_t>(it)) {
            do {
                void* pi = F<void*>(it, 8);
                if (pi != nullptr) BoostRelease(pi);
                it -= 0x10;
            } while (reinterpret_cast<std::uintptr_t>(stop) < reinterpret_cast<std::uintptr_t>(it));
            u64 cap = F<u64>(lk, 0xa0);
            buf = F<char*>(lk, 0xa8);
            if (cap > 10) sub_140af1ff0(buf, cap << 4);
            return;
        }
    }
    u64 cap = F<u64>(lk, 0xa0);
    if (cap > 10) sub_140af1ff0(buf, cap << 4);
}

// 0x140001cf0: boost::weak_ptr<T>::operator=(weak_ptr&&)
void* WeakPtrMoveAssign(void* self, void* r) {
    if (r == self) return self;
    void* rpx = F<void*>(r, 0);
    void* rpn = F<void*>(r, 8);
    F<u64>(r, 0) = 0;
    F<u64>(r, 8) = 0;
    void* old = F<void*>(self, 8);
    F<void*>(self, 0) = rpx;
    F<void*>(self, 8) = rpn;
    if (old != nullptr) BoostWeakRelease(old);
    void* again = F<void*>(r, 8);
    F<u64>(r, 0) = 0;
    F<u64>(r, 8) = 0;
    if (again != nullptr) BoostWeakRelease(again);
    return self;
}

// 0x140001db0: Variant::GetVector2() (type 3 = TYPE_VECTOR2)
void* VariantGetVector2(void* v) {
    if (F<i32>(v, 0) == 0) {
        void* sig = F<void*>(v, 0x40);
        F<u32>(v, 0) = 3;
        F<u64>(v, 0x10) = 0;
        if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), v);
    }
    return At(v, 0x10);
}

// 0x140001e00: destructor of three std::function members (+0x40, +0x20, +0x00)
void ThreeFunctionsDestroy(void* o) {
    FunctionDestroy(o, 0x40);
    FunctionDestroy(o, 0x20);
    FunctionDestroy(o, 0x00);
}

// 0x140001e60: constructor (0xc2 bytes written)
void Ctor_140001e60(void* o) {
    for (std::size_t off = 0x10; off < 0x80; off += 0x10) Z16(o, off);
    // +0x80..+0xc0: byte 1 at +0x80, rest zero
    F<u64>(o, 0x80) = 1;
    F<u64>(o, 0x88) = 0;
    Z16(o, 0x90);
    Z16(o, 0xa0);
    F<u16>(o, 0xc0) = 1;
    F<u32>(o, 0x00) = 0x0051bb7cu;
    F<u32>(o, 0x04) = 0;
    F<u64>(o, 0x08) = 0;
    Z16(o, 0xb0);
}

// 0x140001f40: Variant::GetUINT32() (type 5 = TYPE_UINT32)
u32 VariantGetUINT32(void* v) {
    u32 t = F<u32>(v, 0);
    if (t != 0) return F<u32>(v, 0x10);
    F<u32>(v, 0) = 5;
    F<u32>(v, 0x10) = 0;
    void* sig = F<void*>(v, 0x40);
    if (sig == nullptr) return t;
    sub_140088ca0(F<void*>(sig, 8), v);
    return F<u32>(v, 0x10);
}

// 0x140001f90: send a TankPacket (type 4) when connected (+0x32a6, state 6).
void AppSendTankPacket(void* app, void* pkt, u32 flags) {
    if (F<u8>(app, 0x32a6) == 0 || F<i32>(app, 0xa28) != 6) return;
    ByteVec buf;
    sub_14073e980(&buf, pkt);
    char* begin = buf.begin;
    char* cap = buf.cap;
    bool ok;
    try {
        ok = sub_1405bd990(At(app, 0xf40), F<void*>(app, 0xf48), &buf, flags);
    } catch (...) {
        if (begin != nullptr) sub_140af1ff0(begin, static_cast<u64>(cap - begin));
        throw;
    }
    if (begin != nullptr) sub_140af1ff0(begin, static_cast<u64>(cap - begin));
    if (ok && *F<u8*>(pkt, 0x38) == 3) F<i32>(app, 0x430) += 1;
}

// 0x140002090: entity->GetVar("alpha")->GetFloat() (0 for a null entity)
float EntityGetAlpha(void* entity) {
    if (entity == nullptr) return 0.0f;
    Str name;
    name.p = name.buf;
    F<u32>(name.buf, 0) = 0x68706c61u;  // "alph"
    name.buf[4] = 'a';
    name.buf[5] = 0;
    name.len = 5;
    float r;
    try {
        void* v = sub_1405cfad0(At(entity, 0x78), &name);
        if (F<i32>(v, 0) == 0) {
            void* sig = F<void*>(v, 0x40);
            F<u32>(v, 0) = 1;
            F<u32>(v, 0x10) = 0;
            if (sig != nullptr) {
                sub_140088ca0(F<void*>(sig, 8), v);
                r = F<float>(v, 0x10);
            } else {
                r = 0.0f;
            }
        } else {
            r = F<float>(v, 0x10);
        }
    } catch (...) {
        sub_140acf650(&name);
        throw;
    }
    StrDisposeInline(&name);
    return r;
}

// 0x140002170: GetComponentByName("TouchDrag")->GetVar("disabled")->GetUINT32() == 0
bool TouchDragEnabled(void* entity) {
    if (entity == nullptr) return false;
    Str comp;
    comp.p = comp.buf;
    F<u64>(comp.buf, 0) = 0x6172446863756f54ull;  // "TouchDra"
    comp.buf[8] = 'g';
    comp.buf[9] = 0;
    comp.len = 9;
    bool r;
    try {
        void* c = sub_1405e98f0(entity, &comp);
        Str var;
        var.p = var.buf;
        var.buf[8] = 0;
        F<u64>(var.buf, 0) = 0x64656c6261736964ull;  // "disabled"
        var.len = 8;
        try {
            void* v = sub_1405cfad0(At(c, 0x40), &var);
            if (F<i32>(v, 0) == 0) {
                void* sig = F<void*>(v, 0x40);
                F<u32>(v, 0) = 5;
                F<u32>(v, 0x10) = 0;
                if (sig != nullptr) {
                    sub_140088ca0(F<void*>(sig, 8), v);
                    r = F<i32>(v, 0x10) == 0;
                } else {
                    r = true;
                }
            } else {
                r = F<i32>(v, 0x10) == 0;
            }
        } catch (...) {
            sub_140acf650(&var);
            throw;
        }
        StrDisposeInline(&var);
    } catch (...) {
        sub_140acf650(&comp);
        throw;
    }
    StrDisposeInline(&comp);
    return r;
}

// 0x1400022a0: send "action|quit_to_exit" (GAME_MESSAGE)
void AppSendQuitToExit(void* app) {
    // local message record: { string name = "Quit"; int type = 3; string text; u64 0 }
    Str name;
    name.p = name.buf;
    F<u32>(name.buf, 0) = 0x74697551u;  // "Quit"
    name.buf[4] = 0;
    name.len = 4;
    alignas(16) char rec[0x28];
    Z16(rec, 0x00);
    Z16(rec, 0x10);
    F<u64>(rec, 0x20) = 0;
    F<i32>(rec, 0x00) = 3;
    char alloc;
    try {
        sub_140075c40(rec + 8, GB_GP(const char, 0x140ba1026), &alloc);  // "action|quit_to_exit"
        Str* text = reinterpret_cast<Str*>(rec + 8);
        try {
            sub_1401466a0(app, text);
        } catch (...) {
            sub_140acf650(text);
            throw;
        }
        StrDisposeInline(text);
    } catch (...) {
        sub_140acf650(&name);
        throw;
    }
    StrDisposeInline(&name);
}

// 0x140002380: send a GENERIC_TEXT (type 2) packet, reliable (flags 1).
bool AppSendGenericText(void* app, void* text) {
    u8 st = F<u8>(app, 0x32a6);
    if (st == 0) return false;
    if (F<i32>(app, 0xa28) != 6) return false;
    ByteVec buf;
    sub_14073e8b0(&buf, 2, text);
    char* begin = buf.begin;
    char* cap = buf.cap;
    bool ok;
    try {
        ok = sub_1405bd990(At(app, 0xf40), F<void*>(app, 0xf48), &buf, 1);
    } catch (...) {
        if (begin != nullptr) sub_140af1ff0(begin, static_cast<u64>(cap - begin));
        throw;
    }
    if (begin != nullptr) sub_140af1ff0(begin, static_cast<u64>(cap - begin));
    return ok;
}

// 0x140002440: copy of the 24-byte value of map<int,...> at obj+0x1dc8 (zeros if absent)
void* MapFind24_1dc8(void* out, void* obj, i32 key) {
    char* hdr = At(obj, 0x1dc8);
    if (F<char*>(hdr, 8) != nullptr) {
        char* y = LowerBoundI32(hdr, key);
        if (y != hdr && !(key < F<i32>(y, 0x20))) {
            u64 a = F<u64>(y, 0x24);
            u64 b = F<u64>(y, 0x2c);
            F<u64>(out, 0x10) = F<u64>(y, 0x34);
            F<u64>(out, 0) = a;
            F<u64>(out, 8) = b;
            return out;
        }
    }
    F<u64>(out, 0x10) = 0;
    Z16(out, 0);
    return out;
}

// 0x1400024c0: "key:value," for every entry of map<u32,u32> at obj+0x860
Str* MapDumpU32(Str* out, void* obj) {
    StrInitEmpty(out);
    char* const hdr = At(obj, 0x860);
    char* node = F<char*>(obj, 0x870);
    try {
        while (hdr != node) {
            {
                ScopedStr val;
                ToString10U32(&val.s, F<u32>(node, 0x24));
                ScopedStr key;
                ToString10U32(&key.s, F<u32>(node, 0x20));
                Str* r1 = static_cast<Str*>(
                    sub_140ad2390(&key.s, GB_GP(const char, 0x140ba103a), 1));  // ":"
                ScopedStr t;
                StrMove(&t.s, r1);
                // operator+(string&&, string&&)
                const u64 size = t.s.len + val.s.len;
                Str* r2;
                if (size > StrCapacity(&t.s) && size <= StrCapacity(&val.s)) {
                    r2 = static_cast<Str*>(sub_140acf670(&val.s, 0, 0, t.s.p, t.s.len));
                } else {
                    if (0x7ffffffffffffffeull - t.s.len < val.s.len)
                        sub_140b99a30(GB_GP(const char, 0x140ba103c));  // "basic_string::append"
                    r2 = static_cast<Str*>(sub_140ad2390(&t.s, val.s.p, val.s.len));
                }
                ScopedStr u;
                StrMove(&u.s, r2);
                if (u.s.len == 0x7ffffffffffffffeull) sub_140b99a30(GB_GP(const char, 0x140ba103c));
                Str* r3 = static_cast<Str*>(
                    sub_140ad2390(&u.s, GB_GP(const char, 0x140ba1051), 1));  // ","
                ScopedStr w;
                StrMove(&w.s, r3);
                if (0x7ffffffffffffffeull - out->len < w.s.len)
                    sub_140b99a30(GB_GP(const char, 0x140ba103c));
                sub_140ad2390(out, w.s.p, w.s.len);
            }
            node = static_cast<char*>(sub_140aec260(node));
        }
    } catch (...) {
        sub_140acf650(out);
        throw;
    }
    return out;
}

// 0x140002e40: nested map<int, map<u32,u32>> at obj+0x7c0: value or 0
u32 NestedMapGet(void* obj, i32 k1, u32 k2) {
    char* hdr = At(obj, 0x7c0);
    if (F<char*>(hdr, 8) == nullptr) return 0;
    char* y = LowerBoundI32(hdr, k1);
    if (hdr == y) return 0;
    if (k1 < F<i32>(y, 0x20)) return 0;
    if (F<char*>(y, 0x38) == nullptr) return 0;
    char* h2 = y + 0x30;
    char* z = LowerBoundU32(h2, k2);
    if (h2 != z && !(k2 < F<u32>(z, 0x20))) return F<u32>(z, 0x24);
    return 0;
}

// 0x140002ee0: count entries (512 x 0x38 bytes at +0x1f10) whose first u32 is 11, 18 or 20
u64 CountTiles_11_18_20(void* obj) {
    u64 c11 = 0, c18 = 0, c20 = 0;
    for (u32 i = 0; i < 512; ++i) c11 += F<u32>(obj, 0x1f10 + 0x38 * i) == 11u;
    for (u32 i = 0; i < 512; ++i) c18 += F<u32>(obj, 0x1f10 + 0x38 * i) == 18u;
    for (u32 i = 0; i < 512; ++i) c20 += F<u32>(obj, 0x1f10 + 0x38 * i) == 20u;
    return c20 + (c18 + c11);
}

// 0x1400030c0
i32 Classify_1400030c0(void* obj, void* item) {
    char* hdr = At(obj, 0x1ae8);
    bool found = false;
    char* y = nullptr;
    if (F<char*>(hdr, 8) != nullptr) {
        i32 key = F<i32>(item, 0x20);
        y = LowerBoundI32(hdr, key);
        found = (hdr != y) && !(key < F<i32>(y, 0x20));
    }
    if (F<u16>(item, 0x14) == 0x10a4) return 0;
    if (F<float>(item, 0x34c) > 0.0f) return 0;
    if (found) {
        u32 t = static_cast<u32>(F<u8>(y, 0x9c)) - 3u;
        if (t <= 3 && ((6u >> t) & 1u) == 0) return 0;
    }
    if ((F<u8>(item, 0x91) & 8) != 0) return 2;
    return F<i32>(item, 0x2e8) == 0;
}

// 0x140003180: count entries whose first u32 is 6 or 7
u64 CountTiles_6_7(void* obj) {
    u64 c6 = 0, c7 = 0;
    for (u32 i = 0; i < 512; ++i) c6 += F<u32>(obj, 0x1f10 + 0x38 * i) == 6u;
    for (u32 i = 0; i < 512; ++i) c7 += F<u32>(obj, 0x1f10 + 0x38 * i) == 7u;
    return c7 + c6;
}

// 0x1400032c0: game-logic reset.  The `x = Struct{}` move of the three-map
// record at +0xf30 only moves empty temporaries (their roots are null), so
// the original's move branches and temporary destructors never execute; the
// resulting state is reproduced directly.
void GameLogicReset(char* a) {
    sub_14009d070(F<void*>(a, 0x88));
    F<u64>(a, 0x88) = 0;
    F<char*>(a, 0x90) = a + 0x80;
    F<char*>(a, 0x98) = a + 0x80;
    F<u64>(a, 0xc0) = 0;
    F<u64>(a, 0xd8) = 0;
    Z16(a, 0xa0);
    Z16(a, 0xb0);
    Z16(a, 0xc8);
    sub_14009d3c0(F<void*>(a, 0x92b8));
    F<u64>(a, 0x92b8) = 0;
    F<char*>(a, 0x92c0) = a + 0x92b0;
    F<char*>(a, 0x92c8) = a + 0x92b0;
    void* p1900 = F<void*>(a, 0x1900);
    F<u64>(a, 0x92d0) = 0;
    if (p1900 != nullptr) {
        F<u64>(p1900, 0x1b0) = 0;
        F<u64>(p1900, 0x1e0) = 0;
    }
    sub_14009d570(F<void*>(a, 0x91c8));
    F<char*>(a, 0x91d0) = a + 0x91c0;
    F<char*>(a, 0x91d8) = a + 0x91c0;
    F<u64>(a, 0x91c8) = 0;
    F<u64>(a, 0x91e0) = 0;
    F<u64>(a, 0x9228) = 0;
    F<u64>(a, 0x9230) = 0;
    Z16(a, 0x9218);
    sub_14020bf30(a);
    sub_1401d8510(a);
    F<u8>(a, 0xadc) = 0;
    void* r1 = F<void*>(a, 0xf40);
    F<u64>(a, 0xf20) = 0;
    F<u32>(a, 0xf28) = 0;
    sub_140248c20(r1);
    TreeReset(a, 0xf38);
    sub_140244010(F<void*>(a, 0xf70));
    TreeReset(a, 0xf68);
    sub_140248dd0(F<void*>(a, 0xfa0));
    TreeReset(a, 0xf98);
    F<u64>(a, 0xfc0) = 0;
    F<i32>(a, 0xfc8) = 1;
    F<u64>(a, 0x9240) = 0;
    sub_14009d720(F<void*>(a, 0x9288));
    F<u64>(a, 0x9288) = 0;
    void* r9258 = F<void*>(a, 0x9258);
    F<char*>(a, 0x9290) = a + 0x9280;
    F<char*>(a, 0x9298) = a + 0x9280;
    F<u64>(a, 0x92a0) = 0;
    sub_14009d8d0(r9258);
    F<u64>(a, 0x9258) = 0;
    F<char*>(a, 0x9260) = a + 0x9250;
    F<char*>(a, 0x9268) = a + 0x9250;
    u64 v19e8 = F<u64>(a, 0x19e8);
    F<u64>(a, 0x9270) = 0;
    F<u32>(a, 0x1254) = 0;
    F<u32>(a, 0x13cc) = 0;
    F<u64>(a, 0x13c4) = 0;
    F<u32>(a, 0x13f8) = 0;
    F<u64>(a, 0x13f0) = 0;
    if (v19e8 != F<u64>(a, 0x19f0)) F<u64>(a, 0x19f0) = v19e8;
    char* n = F<char*>(a, 0x1ac0);
    F<u32>(a, 0x18f8) = 0;
    F<u32>(a, 0x1a00) = 0;
    while (n != nullptr) {
        char* cur = n;
        sub_14009da80(F<void*>(n, 0x18));
        char* sp = F<char*>(cur, 0x20);
        n = F<char*>(n, 0x10);
        if (sp != cur + 0x30) sub_140af1ff0(sp, F<u64>(cur, 0x30) + 1);
        sub_140af1ff0(cur, 0x48);
    }
    void* r1af0 = F<void*>(a, 0x1af0);
    F<u64>(a, 0x1ac0) = 0;
    F<char*>(a, 0x1ac8) = a + 0x1ab8;
    F<char*>(a, 0x1ad0) = a + 0x1ab8;
    F<u64>(a, 0x1ad8) = 0;
    sub_14009dd60(r1af0);
    F<u64>(a, 0x1af0) = 0;
    void* r1bf0 = F<void*>(a, 0x1bf0);
    F<char*>(a, 0x1af8) = a + 0x1ae8;
    F<char*>(a, 0x1b00) = a + 0x1ae8;
    F<u64>(a, 0x1b08) = 0;
    sub_14009df10(r1bf0);
    F<u64>(a, 0x1bf0) = 0;
    void* r1e00 = F<void*>(a, 0x1e00);
    F<char*>(a, 0x1bf8) = a + 0x1be8;
    F<char*>(a, 0x1c00) = a + 0x1be8;
    F<u64>(a, 0x1c08) = 0;
    sub_14009e0c0(r1e00);
    F<u64>(a, 0x1e00) = 0;
    void* r9138 = F<void*>(a, 0x9138);
    F<char*>(a, 0x1e08) = a + 0x1df8;
    F<char*>(a, 0x1e10) = a + 0x1df8;
    F<u64>(a, 0x1e18) = 0;
    sub_14009e270(r9138);
    F<u64>(a, 0x9138) = 0;
    void* r9168 = F<void*>(a, 0x9168);
    F<char*>(a, 0x9140) = a + 0x9130;
    F<char*>(a, 0x9148) = a + 0x9130;
    F<u64>(a, 0x9150) = 0;
    sub_14009e270(r9168);
    F<u64>(a, 0x9168) = 0;
    void* r9198 = F<void*>(a, 0x9198);
    F<char*>(a, 0x9170) = a + 0x9160;
    F<char*>(a, 0x9178) = a + 0x9160;
    F<u64>(a, 0x9180) = 0;
    sub_14009e270(r9198);
    F<u64>(a, 0x9198) = 0;
    F<u64>(a, 0x91b0) = 0;
    F<char*>(a, 0x91a0) = a + 0x9190;
    F<char*>(a, 0x91a8) = a + 0x9190;
    for (u32 i = 0; i < 512; ++i) F<u32>(a, 0x1f10 + 0x38 * i) = 0;

    // std::unique_ptr<{ Obj432*, Obj48* }> at +0x1948
    char* up = F<char*>(a, 0x1948);
    F<u64>(a, 0x1948) = 0;
    if (up != nullptr) {
        char* z = F<char*>(up, 8);
        if (z != nullptr) {
            if (F<u8>(z, 0x28) != 0) {
                void* o = F<void*>(z, 0);
                auto fn = GB_VCALL(void(void*, u32), o, 0x18);
                if (fn != GB_FNP(void(void*, u32), 0x1407bced0)) fn(o, F<u32>(z, 0x24));
            }
            char* vb = F<char*>(z, 8);
            if (vb != nullptr) sub_140af1ff0(vb, static_cast<u64>(F<char*>(z, 0x18) - vb));
            sub_140af1ff0(z, 0x30);
        }
        char* y = F<char*>(up, 0);
        if (y != nullptr) {
            void* root = F<void*>(y, 0x188);
            F<void*>(y, 0) = VT(0x140ba6720);
            sub_1407c30d0(y + 0x178, root);
            FunctionDestroy(y, 0x150);
            sub_1401d12a0(y + 8);
            sub_140af1ff0(y, 0x1b0);
        }
        sub_140af1ff0(up, 0x10);
    }
    F<u8>(a, 0x1950) = 0;
    u64 v9108 = F<u64>(a, 0x9108);
    F<u32>(a, 0x9104) = 0;
    F<u64>(a, 0x90fc) = 0;
    if (v9108 != F<u64>(a, 0x9110)) F<u64>(a, 0x9110) = v9108;

    // std::list clear at +0x1e20 (node 0xc0: deque<48-byte record> at +0x18,
    // std::string at +0x68)
    char* const head = a + 0x1e20;
    char* it = F<char*>(a, 0x1e20);
    F<u64>(a, 0x9120) = 0;
    while (it != head) {
        char* node = it;
        char* sp = F<char*>(node, 0x68);
        it = F<char*>(node, 0);
        if (sp != node + 0x78) sub_140af1ff0(sp, F<u64>(node, 0x78) + 1);
        char* fin_cur = F<char*>(node, 0x48);
        char* fin_first = F<char*>(node, 0x50);
        char** fin_node = F<char**>(node, 0x60);
        char* st_cur = F<char*>(node, 0x28);
        char* st_last = F<char*>(node, 0x38);
        char** st_node = F<char**>(node, 0x40);
        char** nn = st_node + 1;
        if (nn < fin_node) {
            do {
                char* e = *nn;
                char* const ee = e + 0x1e0;
                do {
                    if (F<char*>(e, 0) != e + 0x10) sub_140af1ff0(F<char*>(e, 0), F<u64>(e, 0x10) + 1);
                    e += 0x30;
                } while (ee != e);
                ++nn;
            } while (nn < fin_node);
        } else if (fin_node == st_node) {
            for (char* e = st_cur; fin_cur != e; e += 0x30)
                if (F<char*>(e, 0) != e + 0x10) sub_140af1ff0(F<char*>(e, 0), F<u64>(e, 0x10) + 1);
            goto dealloc;
        }
        for (char* e = st_cur; st_last != e; e += 0x30)
            if (F<char*>(e, 0) != e + 0x10) sub_140af1ff0(F<char*>(e, 0), F<u64>(e, 0x10) + 1);
        for (char* e = fin_first; fin_cur != e; e += 0x30)
            if (F<char*>(e, 0) != e + 0x10) sub_140af1ff0(F<char*>(e, 0), F<u64>(e, 0x10) + 1);
    dealloc:
        if (F<void*>(node, 0x18) != nullptr) {
            char** m = F<char**>(node, 0x40);
            char** mend = F<char**>(node, 0x60) + 1;
            while (m < mend) {
                sub_140af1ff0(*m, 0x1e0);
                ++m;
            }
            sub_140af1ff0(F<void*>(node, 0x18), F<u64>(node, 0x20) * 8);
        }
        sub_140af1ff0(node, 0xc0);
    }
    void* r19c8 = F<void*>(a, 0x19c8);
    F<u64>(a, 0x1e30) = 0;
    F<char*>(a, 0x1e28) = head;
    F<char*>(a, 0x1e20) = head;
    sub_14009e2b0(r19c8);
    TreeReset(a, 0x19c0);
    F<u32>(a, 0x90f8) = 0;
    F<u64>(a, 0x90f0) = 0;
    F<u32>(a, 0x1a04) = 0;
    F<u64>(a, 0x9238) = 0;
    F<u32>(a, 0x92e0) = 0;
    F<u64>(a, 0x92d8) = 0;
}

// 0x140003e00: copy of the 32-byte value of map<u32,...> at obj+0x1d38 (zeros if absent)
void* MapFind32_1d38(void* out, void* obj, u32 key) {
    char* hdr = At(obj, 0x1d38);
    if (F<char*>(hdr, 8) != nullptr) {
        char* y = LowerBoundU32(hdr, key);
        if (y != hdr && !(key < F<u32>(y, 0x20))) {
            u64 a0 = F<u64>(y, 0x24), a1 = F<u64>(y, 0x2c);
            F<u64>(out, 0) = a0;
            F<u64>(out, 8) = a1;
            u64 b0 = F<u64>(y, 0x34), b1 = F<u64>(y, 0x3c);
            F<u64>(out, 0x10) = b0;
            F<u64>(out, 0x18) = b1;
            return out;
        }
    }
    Z16(out, 0);
    Z16(out, 0x10);
    return out;
}

// 0x140003e80 / 0x1400040b0: boost::signals2 slot<...>::~slot()
void SlotDtor_140003e80(char* s) { SlotDestroy(s); }
void SlotDtor_1400040b0(char* s) { SlotDestroy(s); }

// 0x140003fa0: destructor of a record with strings at +0x98, +0x60, +0x40, +0x20, +0x00
namespace {
inline void Record0c0Destroy(char* o) {
    StrDisposeInline(reinterpret_cast<Str*>(o + 0x98));
    StrDisposeInline(reinterpret_cast<Str*>(o + 0x60));
    StrDisposeInline(reinterpret_cast<Str*>(o + 0x40));
    StrDisposeInline(reinterpret_cast<Str*>(o + 0x20));
    StrDisposeInline(reinterpret_cast<Str*>(o + 0x00));
}
}  // namespace
void Record0c0Dtor(char* o) { Record0c0Destroy(o); }

// 0x140004050: entity->GetEntityByName("TouchControlsBG") != nullptr
bool HasTouchControlsBG(void** holder) {
    void* e = *holder;
    if (e == nullptr) return false;
    Str name;
    name.p = name.buf;
    name.buf[15] = 0;
    F<u64>(name.buf, 0) = 0x6e6f436863756f54ull;  // "TouchCon"
    F<u64>(name.buf, 7) = 0x4742736c6f72746eull;  // "ntrolsBG"
    name.len = 15;
    return sub_1405e9310(e, &name) != nullptr;
}

// 0x1400041d0
bool AnyDialogBlocking(char* a) {
    if (F<u64>(a, 0xd348) != 0 && F<u8>(a, 0xd38a) == 0) return true;
    if (F<u64>(a, 0xd428) != 0 && F<u8>(a, 0xd47b) == 0) return true;
    if (F<u64>(a, 0xd650) != 0 && F<u8>(a, 0xda5e) == 0) return true;
    if (F<u64>(a, 0xbdb8) != 0 && F<u8>(a, 0xbe58) == 0) return true;
    void** end = F<void**>(a, 0xbd60);
    void** it = F<void**>(a, 0xbd58);
    for (; it != end; ++it) {
        if (sub_1402ad130(*it)) break;
    }
    return end != it;
}

// 0x140004310: destructor (vector<0x48 rec> at +0x80, strings +0x58/+0x38/+0x18,
// vector<0xc0 rec> at +0x00)
void Dtor_140004310(char* o) {
    char* end = F<char*>(o, 0x88);
    char* it = F<char*>(o, 0x80);
    if (end != it) {
        do {
            StrDisposeInline(reinterpret_cast<Str*>(it + 0x20));
            StrDisposeInline(reinterpret_cast<Str*>(it));
            it += 0x48;
        } while (end != it);
        it = F<char*>(o, 0x80);
    }
    if (it != nullptr) sub_140af1ff0(it, static_cast<u64>(F<char*>(o, 0x90) - it));
    StrDisposeInline(reinterpret_cast<Str*>(o + 0x58));
    StrDisposeInline(reinterpret_cast<Str*>(o + 0x38));
    StrDisposeInline(reinterpret_cast<Str*>(o + 0x18));
    end = F<char*>(o, 8);
    it = F<char*>(o, 0);
    if (end != it) {
        do {
            Record0c0Destroy(it);
            it += 0xc0;
        } while (end != it);
        it = F<char*>(o, 0);
    }
    if (it != nullptr) sub_140af1ff0(it, static_cast<u64>(F<char*>(o, 0x10) - it));
}

namespace {
// boost::shared_count(p) for a null p inlined into the constructors below:
// new sp_counted_impl_p (vtable 0x140ba65d8); catch(...) { delete p; throw; }.
inline void* NewNullSpCounted() {
    void* cb;
    try {
        cb = sub_140af2030(0x18);
    } catch (...) {
        throw;
    }
    F<u64>(cb, 0x10) = 0;
    F<u64>(cb, 8) = 0x100000001ull;
    F<void*>(cb, 0) = VT(0x140ba65d8);
    return cb;
}
inline void* FnPtr(u64 va) { return VT(va); }
}  // namespace

// 0x1400044c0: constructor
void Ctor_1400044c0(char* o) {
    Z16(o, 0);
    void* cb = NewNullSpCounted();
    F<void*>(o, 8) = cb;
    F<u64>(o, 0x60) = 0;
    F<u64>(o, 0x68) = 0;
    F<void*>(o, 0x20) = FnPtr(0x140086290);
    F<void*>(o, 0x28) = FnPtr(0x140086280);
    Z16(o, 0x10);
    Z16(o, 0x30);
    F<void*>(o, 0x40) = FnPtr(0x1400862d0);
    F<void*>(o, 0x48) = FnPtr(0x1400862c0);
    Z16(o, 0x50);
    int stage = 0;
    try {
        sub_140082760(o + 0x70);
        stage = 1;
        sub_140082760(o + 0x88);
        stage = 2;
        sub_140082760(o + 0xa0);
        stage = 3;
        sub_140081e00(o + 0xb8);
        stage = 4;
        sub_140082f10(o + 0xd0);
        stage = 5;
        F<u64>(o, 0xf8) = 0;
        F<u64>(o, 0x100) = 0;
        Z16(o, 0xe8);
        sub_140082f10(o + 0x108);
        stage = 6;
        sub_140083290(o + 0x120);
    } catch (...) {
        if (stage >= 6) VtRelease(o + 0x108, 0x140ba6670, o, 0x118);
        if (stage >= 5) {
            FunctionDestroy(o, 0xe8);
            VtRelease(o + 0xd0, 0x140ba6670, o, 0xe0);
        }
        if (stage >= 4) VtRelease(o + 0xb8, 0x140ba6648, o, 0xc8);
        if (stage >= 3) VtRelease(o + 0xa0, 0x140ba6620, o, 0xb0);
        if (stage >= 2) VtRelease(o + 0x88, 0x140ba6620, o, 0x98);
        if (stage >= 1) VtRelease(o + 0x70, 0x140ba6620, o, 0x80);
        FunctionDestroy(o, 0x50);
        FunctionDestroy(o, 0x30);
        FunctionDestroy(o, 0x10);
        ReleaseIf(F<void*>(o, 8));
        throw;
    }
    St<u64>(o, 0x188, 0x0);
    St<u64>(o, 0x190, 0x0);
    F<void*>(o, 0x148) = FnPtr(0x140086310);
    F<void*>(o, 0x150) = FnPtr(0x140086300);
    St<u64>(o, 0x1a8, 0x0);
    St<u64>(o, 0x1b0, 0x0);
    F<void*>(o, 0x168) = FnPtr(0x140086350);
    F<void*>(o, 0x170) = FnPtr(0x140086340);
    St<u64>(o, 0x1c8, 0x0);
    St<u64>(o, 0x1d0, 0x0);
    St<u64>(o, 0x1e8, 0x0);
    St<u64>(o, 0x1f0, 0x0);
    St<u64>(o, 0x208, 0x0);
    St<u64>(o, 0x210, 0x0);
    St<u64>(o, 0x228, 0x0);
    St<u64>(o, 0x230, 0x0);
    St<u64>(o, 0x248, 0x0);
    St<u64>(o, 0x250, 0x0);
    St<u32>(o, 0x258, 0x0);
    St<u64>(o, 0x260, 0x0);
    St<u64>(o, 0x268, 0x0);
    Z16(o, 0x138);
    Z16(o, 0x158);
    Z16(o, 0x178);
    Z16(o, 0x198);
    Z16(o, 0x1b8);
    Z16(o, 0x1d8);
    Z16(o, 0x1f8);
    Z16(o, 0x218);
    Z16(o, 0x238);
    Z16(o, 0x270);
    Z16(o, 0x280);
    Z16(o, 0x290);
    St<u64>(o, 0x318, 0x8295c3ff00000012ull);
    St<u64>(o, 0x310, 0x0);
    St<u64>(o, 0x320, 0x0);
    St<u16>(o, 0x328, 0);
    St<u16>(o, 0x340, 0);
    St<u8>(o, 0x348, 0x0);
    St<u32>(o, 0x34c, 0xffffffff);
    St<u64>(o, 0x350, 0x0);
    St<u64>(o, 0x358, 0x0);
    St<u8>(o, 0x360, 0x0);
    St<u32>(o, 0x364, 0xffffffff);
    St<u64>(o, 0x368, 0x0);
    St<u64>(o, 0x370, 0x0);
    St<u8>(o, 0x378, 0x0);
    St<u32>(o, 0x37c, 0xffffffff);
    St<u64>(o, 0x380, 0x0);
    St<u64>(o, 0x388, 0x0);
    St<u8>(o, 0x390, 0x0);
    St<u32>(o, 0x394, 0xffffffff);
    St<u64>(o, 0x398, 0x0);
    St<u64>(o, 0x3a0, 0x0);
    St<u8>(o, 0x3a8, 0x0);
    St<u32>(o, 0x3ac, 0xffffffff);
    St<u64>(o, 0x3b0, 0x0);
    Z16(o, 0x2a0);
    Z16(o, 0x2b0);
    Z16(o, 0x2c0);
    Z16(o, 0x2d0);
    Z16(o, 0x2e0);
    Z16(o, 0x2f0);
    Z16(o, 0x300);
    Z16(o, 0x330);
    St<u64>(o, 0x3b8, 0x0);
    St<u8>(o, 0x3c0, 0x0);
    St<u32>(o, 0x3c4, 0xffffffff);
    St<u64>(o, 0x3c8, 0x0);
    St<u64>(o, 0x3d0, 0x0);
    St<u8>(o, 0x3d8, 0x0);
    St<u32>(o, 0x3dc, 0xffffffff);
    St<u64>(o, 0x3e0, 0x0);
    St<u64>(o, 0x3e8, 0x0);
    St<u8>(o, 0x3f0, 0x0);
    St<u32>(o, 0x3f4, 0xffffffff);
    St<u64>(o, 0x3f8, 0x0);
    St<u64>(o, 0x400, 0x0);
    St<u8>(o, 0x408, 0x0);
    St<u32>(o, 0x40c, 0xffffffff);
    St<u64>(o, 0x410, 0x0);
    St<u64>(o, 0x418, 0x0);
    St<u8>(o, 0x420, 0x0);
    St<u32>(o, 0x424, 0xffffffff);
    St<u64>(o, 0x428, 0x0);
    St<u64>(o, 0x430, 0x0);
    St<u8>(o, 0x438, 0x0);
    St<u32>(o, 0x43c, 0xffffffff);
    St<u64>(o, 0x440, 0x0);
    St<u64>(o, 0x448, 0x0);
    St<u8>(o, 0x450, 0x0);
    St<u32>(o, 0x454, 0xffffffff);
    St<u64>(o, 0x458, 0x0);
    St<u64>(o, 0x460, 0x0);
    St<u64>(o, 0x468, 0x0);
    St<u8>(o, 0x470, 0x0);
    St<u64>(o, 0x488, 0x0);
    Z16(o, 0x478);
    St<u64>(o, 0x490, 0x0);
    St<u64>(o, 0x498, 0x0);
    St<u64>(o, 0x4a0, 0x0);
    St<u64>(o, 0x4a8, 0x0);
    St<u64>(o, 0x4b0, 0x0);
}

// 0x140004bb0: constructor (includes std::deque<T> with 512-byte nodes at +0xc8)
void Ctor_140004bb0(char* o) {
    Z16(o, 0);
    void* cb = NewNullSpCounted();
    F<void*>(o, 8) = cb;
    F<u64>(o, 0x20) = 0;
    F<u64>(o, 0x28) = 0;
    F<u64>(o, 0x40) = 0;
    F<u64>(o, 0x48) = 0;
    Z16(o, 0x10);
    Z16(o, 0x30);
    int stage = 0;
    try {
        sub_140081e00(o + 0x50);
        stage = 1;
        sub_140081e00(o + 0x68);
        stage = 2;
        sub_140082f10(o + 0x80);
        stage = 3;
        sub_140083290(o + 0x98);
        stage = 4;
        sub_140082760(o + 0xb0);
        stage = 5;
        // std::deque::_M_initialize_map(0)
        St<u64>(o, 0xc8, 0x0);
        St<u64>(o, 0xd0, 0x8);
        Z16(o, 0xd8);
        Z16(o, 0xe8);
        Z16(o, 0xf8);
        Z16(o, 0x108);
        char* map = static_cast<char*>(sub_140af2030(0x40));
        F<char*>(o, 0xc8) = map;
        char* nstart = map + 0x18;
        char* buf;
        try {
            try {
                buf = static_cast<char*>(sub_140af2030(0x200));
            } catch (...) {
                throw;  // _M_destroy_nodes(nstart, nstart): nothing to free
            }
        } catch (...) {
            sub_140af1ff0(F<void*>(o, 0xc8), F<u64>(o, 0xd0) * 8);
            F<u64>(o, 0xc8) = 0;
            F<u64>(o, 0xd0) = 0;
            throw;
        }
        F<char*>(map, 0x18) = buf;
        F<char*>(o, 0xe0) = buf;
        F<char*>(o, 0x100) = buf;
        F<char*>(o, 0xd8) = buf;
        F<char*>(o, 0xf8) = buf;
        F<u32>(o, 0x15c) = 0x3f800000u;
        F<u32>(o, 0x160) = 0x3f800000u;
        F<u32>(o, 0x164) = 0;
        F<u32>(o, 0x168) = 0;
        F<char*>(o, 0xe8) = buf + 0x200;
        F<char*>(o, 0x108) = buf + 0x200;
        F<char*>(o, 0x170) = o + 0x180;
        Z16(o, 0x130);
        Z16(o, 0x198);
        Z16(o, 0x1b0);
        Z16(o, 0x1c0);
        Z16(o, 0x1d0);
        F<char*>(o, 0xf0) = nstart;
        F<char*>(o, 0x110) = nstart;
    } catch (...) {
        if (stage >= 5) VtRelease(o + 0xb0, 0x140ba6620, o, 0xc0);
        if (stage >= 4) VtRelease(o + 0x98, 0x140ba6698, o, 0xa8);
        if (stage >= 3) VtRelease(o + 0x80, 0x140ba6670, o, 0x90);
        if (stage >= 2) VtRelease(o + 0x68, 0x140ba6648, o, 0x78);
        if (stage >= 1) VtRelease(o + 0x50, 0x140ba6648, o, 0x60);
        FunctionDestroy(o, 0x30);
        FunctionDestroy(o, 0x10);
        ReleaseIf(F<void*>(o, 8));
        throw;
    }
    St<u64>(o, 0x118, 0x0);
    St<u64>(o, 0x120, 0x0);
    St<u64>(o, 0x128, 0x0);
    St<u64>(o, 0x140, 0x0);
    St<u64>(o, 0x148, 0x0);
    St<u64>(o, 0x150, 0x0);
    St<u32>(o, 0x158, 0x0);
    St<u8>(o, 0x180, 0x0);
    St<u64>(o, 0x178, 0x0);
    St<u8>(o, 0x190, 0x1);
    St<u64>(o, 0x1a8, 0x0);
    St<u64>(o, 0x1e0, 0x0);
    St<u32>(o, 0x1f8, 0x0);
    F<u32>(o, 0x1e8) = 0;
    F<u32>(o, 0x1ec) = 0x3f800000u;
    F<u32>(o, 0x1f0) = 0;
    F<u32>(o, 0x1f4) = 0;
    St<u16>(o, 0x1fc, 0);
    St<u8>(o, 0x1fe, 0x0);
    St<u64>(o, 0x200, 0x0);
    St<u64>(o, 0x208, 0x0);
    St<u64>(o, 0x210, 0x0);
    St<u64>(o, 0x218, 0x0);
    St<u32>(o, 0x220, 0x0);
    F<char*>(o, 0x228) = o + 0x238;
    St<u8>(o, 0x238, 0x0);
    St<u64>(o, 0x230, 0x0);
    Z16(o, 0x248);
}

// 0x140004fb0: constructor (strings at +0x08..+0x108 step 0x20, "00" at +0xa8,
// "0" at +0x140, empty at +0x168)
void Ctor_140004fb0(char* o) {
    F<u16>(o, 0) = 0;
    for (std::size_t off = 0x08; off <= 0x108; off += 0x20) F<char*>(o, off) = o + off + 0x10;
    for (std::size_t off = 0x08; off <= 0x88; off += 0x20) {
        F<u8>(o, off + 0x10) = 0;
        F<u64>(o, off + 8) = 0;
    }
    F<u16>(o, 0xb8) = 0x3030;
    F<u8>(o, 0xba) = 0;
    F<u64>(o, 0xb0) = 2;
    for (std::size_t off = 0xc8; off <= 0x108; off += 0x20) {
        F<u8>(o, off + 0x10) = 0;
        F<u64>(o, off + 8) = 0;
    }
    F<u64>(o, 0x128) = 0;
    F<u32>(o, 0x130) = 0;
    F<u32>(o, 0x134) = 0;
    F<u32>(o, 0x138) = 0;
    F<u32>(o, 0x13c) = 2;
    F<char*>(o, 0x140) = o + 0x150;
    F<u16>(o, 0x150) = 0x30;
    F<u64>(o, 0x148) = 1;
    F<u32>(o, 0x160) = 0;
    F<char*>(o, 0x168) = o + 0x178;
    F<u8>(o, 0x178) = 0;
    F<u64>(o, 0x170) = 0;
}

// 0x140005120: destructor of the 0x140004fb0 object
void Dtor_140005120(char* o) {
    StrDisposeInline(reinterpret_cast<Str*>(o + 0x168));
    StrDisposeInline(reinterpret_cast<Str*>(o + 0x140));
    for (std::size_t off = 0x108;; off -= 0x20) {
        StrDisposeInline(reinterpret_cast<Str*>(o + off));
        if (off == 0x08) break;
    }
}

// 0x1400052a0: destructor (strings at +0x68, +0x48, +0x28, +0x08)
void Dtor_1400052a0(char* o) {
    StrDisposeInline(reinterpret_cast<Str*>(o + 0x68));
    StrDisposeInline(reinterpret_cast<Str*>(o + 0x48));
    StrDisposeInline(reinterpret_cast<Str*>(o + 0x28));
    StrDisposeInline(reinterpret_cast<Str*>(o + 0x08));
}

// 0x140005320: destructor of 24 std::function members (+0x2e0 down to +0x00)
void Dtor_140005320(char* o) {
    for (std::size_t off = 0x2e0;; off -= 0x20) {
        FunctionDestroy(o, off);
        if (off == 0) break;
    }
}

// 0x1400055f0: destructor of 15 std::function members (+0x1c0 down to +0x00)
void Dtor_1400055f0(char* o) {
    for (std::size_t off = 0x1c0;; off -= 0x20) {
        FunctionDestroy(o, off);
        if (off == 0) break;
    }
}

// 0x1400057b0: std::_Sp_counted_base<_S_atomic>::_M_release()
void StdSpCountedRelease(void* cb) {
    if (F<u64>(cb, 8) == 0x100000001ull) {
        F<u64>(cb, 8) = 0;
        GB_VCALL(void(void*), cb, 0x10)(cb);
        GB_VCALL(void(void*), cb, 0x18)(cb);
    } else if (__atomic_sub_fetch(&F<i32>(cb, 8), 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(cb);
    }
}

namespace {
// boost::signals2::detail::signal_impl construction inlined into 0x140005810.
// `sig` is the signal object (vtable at +0, pimpl px at +8, pn at +0x10).
// Exception paths: the original's pads free the partially built state at
// the same granularity (release of the make_shared block, checked_delete of
// the grouped_list / signal_impl, operator delete of the 0x28-byte impl).
inline void SignalImplCreate(char* sig, u64 cb_vt, u64 list_vt, u64 pimpl_vt, bool inline_delete) {
    char* impl = static_cast<char*>(sub_140af2030(0x28));
    try {
        // boost::make_shared<invocation_state>(grouped_list(), combiner())
        char* cb = static_cast<char*>(sub_140af2030(0x40));
        F<u64>(cb, 8) = 0x100000001ull;
        F<void*>(cb, 0) = VT(cb_vt);
        F<u64>(cb, 0x10) = 0;
        F<u8>(cb, 0x18) = 0;
        try {
            char* d = static_cast<char*>(sub_1400dcdb0(cb));
            char* state = d + 8;
            char* gl = static_cast<char*>(sub_140af2030(0x50));
            F<char*>(gl, 0) = gl;
            F<char*>(gl, 8) = gl;
            F<u64>(gl, 0x10) = 0;
            F<u32>(gl, 0x20) = 0;
            F<u64>(gl, 0x28) = 0;
            F<char*>(d, 8) = gl;
            F<char*>(gl, 0x30) = gl + 0x20;
            F<char*>(gl, 0x38) = gl + 0x20;
            F<u64>(gl, 0x40) = 0;
            F<u64>(d, 0x10) = 0;
            char* pn;
            try {
                pn = static_cast<char*>(sub_140af2030(0x18));
            } catch (...) {
                sub_140b6f52d(gl);
                throw;
            }
            F<char*>(pn, 0x10) = gl;
            F<void*>(pn, 0) = VT(list_vt);
            F<char*>(d, 0x10) = pn;
            F<u64>(pn, 8) = 0x100000001ull;
            try {
                void* comb = sub_140af2030(1);
                sub_1400b4190(d + 0x18, comb);
            } catch (...) {
                ReleaseIf(F<void*>(d, 0x10));
                throw;
            }
            F<u8>(d, 0) = 1;
            F<char*>(impl, 0) = state;
            F<char*>(impl, 8) = cb;
            __atomic_add_fetch(&F<i32>(cb, 8), 1, __ATOMIC_ACQ_REL);
        } catch (...) {
            sub_140001a90(cb);
            throw;
        }
        sub_140001a90(cb);
        F<void*>(impl, 0x10) = F<void*>(F<void*>(impl, 0), 0);
        try {
            void* cs = sub_140af2030(0x28);
            try {
                InitializeCriticalSection(cs);
            } catch (...) {
                sub_140af1ff0(cs, 0x28);
                throw;
            }
            sub_14009e460(impl + 0x18, cs);
        } catch (...) {
            ReleaseIf(F<void*>(impl, 8));
            throw;
        }
    } catch (...) {
        sub_140af1ff0(impl, 0x28);
        throw;
    }
    F<char*>(sig, 8) = impl;
    F<u64>(sig, 0x10) = 0;
    char* spn;
    try {
        spn = static_cast<char*>(sub_140af2030(0x18));
    } catch (...) {
        if (inline_delete) {
            ReleaseIf(F<void*>(impl, 0x20));
            ReleaseIf(F<void*>(impl, 8));
            sub_140af1ff0(impl, 0x28);
        } else {
            sub_140b6e391(impl);
        }
        throw;
    }
    F<char*>(spn, 0x10) = impl;
    F<void*>(spn, 0) = VT(pimpl_vt);
    F<char*>(sig, 0x10) = spn;
    F<u64>(spn, 8) = 0x100000001ull;
}
}  // namespace

// 0x140005810: constructor (three boost::signals2 signals, two strings
// "bounce"/"ease_in", many scalar members)
void Ctor_140005810(char* o) {
    sub_140077d20(o);
    int stage = 0;
    try {
        sub_140081e00(o + 0x10);
        stage = 1;
        F<void*>(o, 0x28) = VT(0x140ba6560);
        stage = 2;  // pimpl px/pn of signal 1 written inside (pn null until set)
        SignalImplCreate(o + 0x28, 0x140ba63f8, 0x140ba6440, 0x140ba63b0, false);
        stage = 3;
        F<void*>(o, 0x40) = VT(0x140ba6560);
        stage = 4;
        SignalImplCreate(o + 0x40, 0x140ba63f8, 0x140ba6440, 0x140ba63b0, false);
        stage = 5;
        sub_140082760(o + 0x58);
        stage = 6;
        sub_140081e00(o + 0x70);
        stage = 7;
        sub_140082ae0(o + 0x88);
        stage = 8;
        F<void*>(o, 0xa0) = VT(0x140ba65b0);
        stage = 9;
        SignalImplCreate(o + 0xa0, 0x140ba64d0, 0x140ba6518, 0x140ba6488, true);
        F<u64>(o, 0xb8) = 0;
        F<u64>(o, 0xc0) = 0;
        F<u16>(o, 0xc8) = 0;
        stage = 10;
        char alloc;
        sub_140075c40(o + 0xd0, GB_GP(const char, 0x140ba1053), &alloc);  // "bounce"
        stage = 11;
        sub_140075c40(o + 0xf0, GB_GP(const char, 0x140ba105a), &alloc);  // "ease_in"
    } catch (...) {
        // A signal whose construction failed (stage 2/4/9) is skipped: the
        // original pads only release its still-null pn there, without the
        // vtable store; SignalImplCreate already freed its partial state.
        if (stage >= 11) sub_140acf650(o + 0xd0);
        if (stage >= 10) {
            if (F<void*>(o, 0xc0) != nullptr) sub_1400057b0(F<void*>(o, 0xc0));
            VtRelease(o + 0xa0, 0x140ba65b0, o, 0xb0);
        }
        if (stage >= 8) VtRelease(o + 0x88, 0x140ba6588, o, 0x98);
        if (stage >= 7) VtRelease(o + 0x70, 0x140ba6648, o, 0x80);
        if (stage >= 6) VtRelease(o + 0x58, 0x140ba6620, o, 0x68);
        if (stage >= 5) VtRelease(o + 0x40, 0x140ba6560, o, 0x50);
        if (stage >= 3) VtRelease(o + 0x28, 0x140ba6560, o, 0x38);
        if (stage >= 1) VtRelease(o + 0x10, 0x140ba6648, o, 0x20);
        ReleaseIf(F<void*>(o, 8));
        throw;
    }
    St<u8>(o, 0x120, 0x0);
    Z16(o, 0x124);
    St<u64>(o, 0x110, 0x1f4000003e8ull);
    Z16(o, 0x134);
    Z16(o, 0x158);
    Z16(o, 0x168);
    Z16(o, 0x178);
    Z16(o, 0x188);
    Z16(o, 0x1a8);
    Z16(o, 0x1b8);
    Z16(o, 0x1c8);
    Z16(o, 0x1d8);
    Z16(o, 0x1f8);
    Z16(o, 0x208);
    Z16(o, 0x218);
    Z16(o, 0x228);
    Z16(o, 0x240);
    Z16(o, 0x250);
    Z16(o, 0x260);
    Z16(o, 0x270);
    Z16(o, 0x288);
    St<u64>(o, 0x118, 0x0);
    St<u32>(o, 0x144, 0x0);
    St<u8>(o, 0x148, 0x0);
    St<u64>(o, 0x150, 0x0);
    St<u64>(o, 0x198, 0x0);
    St<u64>(o, 0x1a0, 0x0);
    St<u64>(o, 0x1e8, 0x0);
    St<u32>(o, 0x1f0, 0x0);
    St<u8>(o, 0x238, 0x0);
    St<u32>(o, 0x23c, 0x0);
    St<u64>(o, 0x280, 0x0);
    St<u64>(o, 0x298, 0x0);
    St<u16>(o, 0x2c0, 0);
    F<char*>(o, 0x2d0) = o + 0x2e0;
    F<char*>(o, 0x2f0) = o + 0x300;
    F<char*>(o, 0x358) = o + 0x368;
    F<char*>(o, 0x378) = o + 0x388;
    Z16(o, 0x2a8);
    Z16(o, 0x310);
    Z16(o, 0x3a0);
    Z16(o, 0x3c0);
    Z16(o, 0x3d0);
    St<u32>(o, 0x2a0, 0x0);
    St<u64>(o, 0x2b8, 0x0);
    St<u64>(o, 0x2c4, 0x0);
    St<u8>(o, 0x2e0, 0x0);
    St<u64>(o, 0x2d8, 0x0);
    St<u8>(o, 0x300, 0x0);
    St<u64>(o, 0x2f8, 0x0);
    St<u8>(o, 0x320, 0x0);
    St<u64>(o, 0x324, 0x0);
    St<u64>(o, 0x32c, 0x0);
    St<u64>(o, 0x334, 0x0);
    St<u64>(o, 0x33c, 0x0);
    St<u64>(o, 0x344, 0x0);
    St<u64>(o, 0x34c, 0x0);
    St<u8>(o, 0x368, 0x0);
    St<u64>(o, 0x360, 0x0);
    St<u8>(o, 0x388, 0x0);
    St<u64>(o, 0x380, 0x0);
    St<u16>(o, 0x398, 0);
    St<u8>(o, 0x39a, 0x0);
    St<u64>(o, 0x3b0, 0x0);
    St<u64>(o, 0x3b8, 0x0);
    Z16(o, 0x3e0);
    F<char*>(o, 0x3f0) = o + 0x400;
    F<char*>(o, 0x410) = o + 0x420;
    Z16(o, 0x430);
    Z16(o, 0x460);
    F<char*>(o, 0x490) = o + 0x4a0;
    St<u8>(o, 0x400, 0x0);
    St<u64>(o, 0x3f8, 0x0);
    St<u8>(o, 0x420, 0x0);
    St<u64>(o, 0x418, 0x0);
    St<u64>(o, 0x440, 0x0);
    St<u16>(o, 0x448, 0);
    St<u64>(o, 0x44c, 0x0);
    St<u32>(o, 0x454, 0x0);
    St<u8>(o, 0x458, 0x0);
    St<u64>(o, 0x470, 0x0);
    St<u32>(o, 0x488, 0x1f4);
    St<u16>(o, 0x48c, 0);
    St<u8>(o, 0x4a0, 0x0);
    St<u64>(o, 0x498, 0x0);
    F<char*>(o, 0x4b0) = o + 0x4c0;
    St<u8>(o, 0x4c0, 0x0);
    St<u64>(o, 0x4b8, 0x0);
    St<u8>(o, 0x4e0, 0x0);
    St<u64>(o, 0x4e4, 0x0);
    // xmmword 0x140ba6900 = { 0, 0, 800, 1100 }
    F<u32>(o, 0x478) = 0;
    F<u32>(o, 0x47c) = 0;
    F<u32>(o, 0x480) = 800;
    F<u32>(o, 0x484) = 1100;
    Z16(o, 0x4d0);
}

}  // namespace gt::ui

GB_HOOK(0x140001520, gt::ui::ToStringInt)
GB_HOOK(0x140001770, gt::ui::ToStringUInt)
GB_HOOK(0x1400019a0, gt::ui::ToStringU64)
GB_HOOK(0x140001a90, gt::ui::SpCountedRelease)
GB_HOOK(0x140001ae0, gt::ui::SpCountedWeakRelease)
GB_HOOK(0x140001b10, gt::ui::SlotTrackWeak)
GB_HOOK(0x140001bd0, gt::ui::GcLockDestroy)
GB_HOOK(0x140001cf0, gt::ui::WeakPtrMoveAssign)
GB_HOOK(0x140001db0, gt::ui::VariantGetVector2)
GB_HOOK(0x140001e00, gt::ui::ThreeFunctionsDestroy)
GB_HOOK(0x140001e60, gt::ui::Ctor_140001e60)
GB_HOOK(0x140001f40, gt::ui::VariantGetUINT32)
GB_HOOK(0x140001f90, gt::ui::AppSendTankPacket)
GB_HOOK(0x140002090, gt::ui::EntityGetAlpha)
GB_HOOK(0x140002170, gt::ui::TouchDragEnabled)
GB_HOOK(0x1400022a0, gt::ui::AppSendQuitToExit)
GB_HOOK(0x140002380, gt::ui::AppSendGenericText)
GB_HOOK(0x140002440, gt::ui::MapFind24_1dc8)
GB_HOOK(0x1400024c0, gt::ui::MapDumpU32)
GB_HOOK(0x140002e40, gt::ui::NestedMapGet)
GB_HOOK(0x140002ee0, gt::ui::CountTiles_11_18_20)
GB_HOOK(0x1400030c0, gt::ui::Classify_1400030c0)
GB_HOOK(0x140003180, gt::ui::CountTiles_6_7)
GB_HOOK(0x1400032c0, gt::ui::GameLogicReset)
GB_HOOK(0x140003e00, gt::ui::MapFind32_1d38)
GB_HOOK(0x140003e80, gt::ui::SlotDtor_140003e80)
GB_HOOK(0x140003fa0, gt::ui::Record0c0Dtor)
GB_HOOK(0x140004050, gt::ui::HasTouchControlsBG)
GB_HOOK(0x1400040b0, gt::ui::SlotDtor_1400040b0)
GB_HOOK(0x1400041d0, gt::ui::AnyDialogBlocking)
GB_HOOK(0x140004310, gt::ui::Dtor_140004310)
GB_HOOK(0x1400044c0, gt::ui::Ctor_1400044c0)
GB_HOOK(0x140004bb0, gt::ui::Ctor_140004bb0)
GB_HOOK(0x140004fb0, gt::ui::Ctor_140004fb0)
GB_HOOK(0x140005120, gt::ui::Dtor_140005120)
GB_HOOK(0x1400052a0, gt::ui::Dtor_1400052a0)
GB_HOOK(0x140005320, gt::ui::Dtor_140005320)
GB_HOOK(0x1400055f0, gt::ui::Dtor_1400055f0)
GB_HOOK(0x1400057b0, gt::ui::StdSpCountedRelease)
GB_HOOK(0x140005810, gt::ui::Ctor_140005810)
