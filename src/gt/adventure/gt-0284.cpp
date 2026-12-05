// Batch gt-0284 (work/batches.json index 283): gt-app functions at
// 0x140410d90..0x140412f20 ("audio" / "adventure / minigames / events").
//
// Battle-entry support code around NativeWorldView::BattleEntryContext and
// NativeConnectMenu::VerifyBattleEntry (typeinfo names of the lambdas whose
// std::function managers live here):
//   * std::function managers for empty / 8-byte local / 24-byte heap functors
//     and one boost::function functor_manager (op 0..4);
//   * small invokers of the battle "owner" seam table built by 0x14040d360
//     (owner +0x150 / +0x170 std::function seams, logic_error on a missing
//     owner, map::at on missing ids);
//   * 0x140410f20: destructor of a block of 17 std::function objects;
//   * 0x1404114a0: move-assignment of a battle state block into owner +0xf80;
//   * std::map<int, std::string> copy helpers (_M_copy with _Alloc_node /
//     _Reuse_or_alloc_node), std::uninitialized_copy of 0x118-byte records
//     holding such a map, std::vector<unsigned char>::_M_range_insert, and a
//     std::map node emplace for 0x378-byte nodes.
//
// Translated from text/chunks/14040c0b0.asm (Hex-Rays only as a hint: it
// lost the float arguments of 0x140411d00, mis-rendered the GOT-style
// indirections at 0x140d06f40/50/60, 0x140d055c0, 0x140d04a50 and merged the
// landing pads of the throw helpers).  Exception semantics are reproduced:
// catch(...){...; throw;} where the original uses __cxa_begin_catch /
// __cxa_rethrow, RAII where it uses plain cleanup pads.
//
// Layouts (opaque, by offset):
//   std::_Rb_tree node: color +0, parent +8, left +0x10, right +0x18,
//     key +0x20, value +0x28.  map<int,string> nodes are 0x48 bytes with the
//     std::string at +0x28 (ptr), +0x30 (len), +0x38 (SSO buffer / capacity).
//   0x118-byte record: 0xe8 bytes POD, map<int,string> header at +0xf0
//     (root +0xf8, leftmost +0x100, rightmost +0x108, count +0x110).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* ex);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);  // __cxa_throw
void sub_140aa5ba0(void* self, const char* msg);                  // std::logic_error(const char*)
void sub_140aa5e20(void* self);                                   // ~logic_error
[[noreturn]] void sub_140b99a80(const char* what);                // std::__throw_out_of_range
[[noreturn]] void sub_140b99a30(const char* what);                // std::__throw_length_error
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
void sub_140acf650(void* str);                                    // string::_M_dispose
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t n1, const char* s,
                    std::uint64_t n2);                            // string::_M_replace
void sub_1400883a0(void* str, const char* src, std::uint64_t len);  // string::_M_construct
bool sub_140a847f0(const void* self, const void* other);          // std::type_info::operator==
void sub_140aecde0(bool insert_left, void* z, void* p, void* header);  // _Rb_tree_insert_and_rebalance
void sub_140b6f290(void* guard);                                  // _UninitDestroyGuard dtor (0x118 records)
void* memcpy(void* d, const void* s, std::size_t n);
void* memmove(void* d, const void* s, std::size_t n);
void* memset(void* d, int c, std::size_t n);

// original code
void sub_1400b61f0(void* node);                                   // map<int,string>::_M_erase
std::uint64_t sub_14040cc40(void* a, void* b);
void sub_14020c7f0(void* a, void* b, void* c);
void sub_14040d970(void* a, void* b, void* c);
std::uint64_t sub_1401352f0(void* a, void* b, std::uint32_t c);
void sub_14008a470(void* vec, const void* str);                   // vector<string>::_M_realloc_append
void* sub_14030d300();
void sub_1405c0820();
void sub_1404b42f0();
void sub_1401ed840(void* a, float b, float c, void* d);
void sub_1405d28f0(void* mgr, std::int32_t kind, void* str, std::int32_t a4, std::int32_t a5);
void sub_14025dad0(void* out_pair, void* tree, void* hint, std::int32_t key);  // _M_get_insert_hint_unique_pos
void sub_14013fd00(void* a, const void* data, std::int32_t len);
void* sub_140412110(const void* x, void* p);
void* sub_1404124c0(const void* x, void* p, void* reuse);
void sub_1404128c0(void* vec, std::uint8_t* pos, const std::uint8_t* first, const std::uint8_t* last);
}

namespace gt::adventure {
namespace {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

inline char* ldp(const void* p) {
    char* v;
    std::memcpy(&v, p, sizeof v);
    return v;
}
inline u64 ld64(const void* p) {
    u64 v;
    std::memcpy(&v, p, sizeof v);
    return v;
}
inline u32 ld32(const void* p) {
    u32 v;
    std::memcpy(&v, p, sizeof v);
    return v;
}
inline u16 ld16(const void* p) {
    u16 v;
    std::memcpy(&v, p, sizeof v);
    return v;
}
inline void stp(void* p, const void* v) { std::memcpy(p, &v, sizeof v); }
inline void st64(void* p, u64 v) { std::memcpy(p, &v, sizeof v); }
inline void st32(void* p, u32 v) { std::memcpy(p, &v, sizeof v); }
inline void st16(void* p, u16 v) { std::memcpy(p, &v, sizeof v); }

// std::__cxx11::basic_string<char> layout.
struct Str {
    char* p;
    u64 len;
    union {
        char buf[16];
        u64 cap;
    };
};
static_assert(sizeof(Str) == 0x20);

// Inlined basic_string(const basic_string&) body (_M_construct of [s, s+n))
// as GCC emitted it: SSO copy of n+1 bytes, or _M_create + copy of cap+1.
inline void StrCopyInit(Str* d, const char* s, u64 n) {
    char* p = d->buf;
    u64 c = n;
    if (n > 0xf) {
        p = sub_140ad2550(d, &c, 0);
        d->p = p;
        d->cap = c;
        if (c == 0) {
            *p = *s;
            d->len = c;
            return;
        }
        if (c + 1 == 0) {
            d->len = ~0ull;
            return;
        }
        memcpy(p, s, c + 1);
        d->len = c;
        return;
    }
    if (n != 0)
        memcpy(p, s, n + 1);
    else
        *p = *s;
    d->len = c;
}

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

[[noreturn]] void ThrowLogicError(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140aa5ba0(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

[[noreturn]] void ThrowMapAt() { sub_140b99a80(GB_GP(const char, 0x140c49931)); }  // "map::at"

// map<int,string>::_M_erase with the right subtree handed to sub_1400b61f0.
inline void EraseStrMap(char* x) {
    while (x != nullptr) {
        char* n = x;
        sub_1400b61f0(ldp(x + 0x18));
        char* sp = ldp(n + 0x28);
        x = ldp(x + 0x10);
        if (sp != n + 0x38) sub_140af1ff0(sp, ld64(n + 0x38) + 1);
        sub_140af1ff0(n, 0x48);
    }
}

}  // namespace

// --- std::function managers ------------------------------------------------

// Empty functor, typeinfo through the GOT slot 0x140d06f40.
std::uint64_t Manager_410d90(void** dst, void* src, int op) {
    if (op == 0) {
        *dst = GB_G(void*, 0x140d06f40);
        return 0;
    }
    if (op == 1) *dst = src;
    return 0;
}

// Invoker: a2 +0x14 = *a3; a2 +0xf2 = (u16)*a3 + a2[+0x1a] + *g_word.
std::uint64_t Invoke_410dc0(void* /*functor*/, char* obj, const std::int32_t* arg) {
    const u16* g = GB_G(const u16*, 0x140d055c0);
    u32 v = static_cast<u32>(*arg);
    st16(obj + 0x14, static_cast<u16>(v));
    u16 r = static_cast<u16>(static_cast<u16>(v) + ld16(obj + 0x1a));
    r = static_cast<u16>(r + *g);
    st16(obj + 0xf2, r);
    return (v & 0xffff0000u) | r;
}

// NativeWorldView::BattleEntryContext::{lambda(gt::WorldTileData&, unsigned)#1}
std::uint64_t Manager_410de0(void** dst, void* src, int op) {
    if (op == 0) {
        *dst = GB_GP(void, 0x140c4b4a0);
        return 0;
    }
    if (op == 1) *dst = src;
    return 0;
}

std::uint64_t Manager_410e10(void** dst, void* src, int op) {
    if (op == 0) {
        *dst = GB_G(void*, 0x140d06f50);
        return 0;
    }
    if (op == 1) *dst = src;
    return 0;
}

std::uint64_t Manager_410e40(void** dst, void* src, int op) {
    if (op == 0) {
        *dst = GB_G(void*, 0x140d06f60);
        return 0;
    }
    if (op == 1) *dst = src;
    return 0;
}

// NativeWorldView::BattleEntryContext::{lambda(std::string const&)#1}
std::uint64_t Manager_410e70(void** dst, void* src, int op) {
    if (op == 0) {
        *dst = GB_GP(void, 0x140c4b490);
        return 0;
    }
    if (op == 1) *dst = src;
    return 0;
}

// NativeConnectMenu::VerifyBattleEntry::{lambda(std::string const&, int)#1} (8-byte local)
std::uint64_t Manager_410ea0(void** dst, void** src, int op) {
    if (op == 0) {
        *dst = GB_GP(void, 0x140c4b480);
        return 0;
    }
    if (op == 1)
        *dst = src;
    else if (op == 2)
        *dst = *src;
    return 0;
}

// NativeConnectMenu::VerifyBattleEntry::{lambda()#1} (8-byte local)
std::uint64_t Manager_410ee0(void** dst, void** src, int op) {
    if (op == 0) {
        *dst = GB_GP(void, 0x140c4b470);
        return 0;
    }
    if (op == 1)
        *dst = src;
    else if (op == 2)
        *dst = *src;
    return 0;
}

// Destructor of 17 consecutive std::function objects (stride 0x20), last first.
std::uint64_t DestroyFunctionBlock_410f20(char* self) {
    using Mgr = std::uint64_t (*)(void*, void*, int);
    for (int off = 0x200; off > 0; off -= 0x20) {
        Mgr m = reinterpret_cast<Mgr>(ldp(self + off + 0x10));
        if (m != nullptr) m(self + off, self + off, 3);
    }
    Mgr m = reinterpret_cast<Mgr>(ldp(self + 0x10));
    if (m != nullptr) return m(self, self, 3);
    return 0;
}

// Record lookup: owner +0x68/+0x70 vector of 0xf8-byte records, index *a2.
void* RecordAt_411120(void** ctx, const std::uint32_t* index) {
    u32 v = *index;
    if (static_cast<i32>(v) < 0) return nullptr;
    char* o = static_cast<char*>(*ctx);
    char* b = ldp(o + 0x68);
    char* e = ldp(o + 0x70);
    u64 n = static_cast<u64>((e - b) >> 3) * 0xef7bdef7bdef7bdfull;
    if (static_cast<u64>(v) >= n) return nullptr;
    return b + static_cast<u64>(v) * 0xf8;
}

// Three u32 keys at a2 +0xaf8..+0xb04 looked up in map<u32, T*> at a2 +0xf68;
// result[i] = value->+0x50 (or -1).
std::int32_t* LookupThree_411170(std::int32_t* out, char* obj) {
    char* root = ldp(obj + 0xf70);
    st64(out, ~0ull);
    out[2] = -1;
    const char* k = obj + 0xaf8;
    const char* kend = obj + 0xb04;
    char* hdr = obj + 0xf68;
    if (root == nullptr) return out;
    std::int32_t* w = out;
    for (;;) {
        u32 key = ld32(k);
        char* y = hdr;
        char* x = root;
        while (x != nullptr) {
            if (ld32(x + 0x20) < key) {
                x = ldp(x + 0x18);
            } else {
                y = x;
                x = ldp(x + 0x10);
            }
        }
        if (y != hdr && !(key < ld32(y + 0x20))) *w = static_cast<std::int32_t>(ld32(ldp(y + 0x28) + 0x50));
        k += 4;
        if (k == kend) return out;
        ++w;
    }
}

// "battle forced-music byte owner unavailable": owner +0x170 std::function.
std::uint64_t ForcedMusicByte_411250(void** ctx, void* a2, void* a3, void* a4) {
    char* o = static_cast<char*>(*ctx);
    if (ldp(o + 0x180) != nullptr) {
        using Inv = std::uint64_t (*)(void*, void*, void*, void*);
        return reinterpret_cast<Inv>(ldp(o + 0x188))(o + 0x170, a2, a3, a4);
    }
    ThrowLogicError(GB_GP(const char, 0x140c49880));
}

// "battle console message owner unavailable": owner +0x150 std::function.
std::uint64_t ConsoleMessage_4112c0(void** ctx, void* a2, const std::int32_t* a3) {
    std::int32_t v = *a3;
    char* o = static_cast<char*>(*ctx);
    if (ldp(o + 0x160) == nullptr) ThrowLogicError(GB_GP(const char, 0x140c498b0));
    std::int32_t local = v;
    using Inv = std::uint64_t (*)(void*, void*, std::int32_t*);
    return reinterpret_cast<Inv>(ldp(o + 0x168))(o + 0x150, a2, &local);
}

// "battle flag extra serialized owner unavailable": byte [1] of a2 +0xa8 vector.
std::uint64_t FlagExtraByte_411340(void* /*functor*/, char* obj) {
    char* b = ldp(obj + 0xa8);
    i64 n = ldp(obj + 0xb0) - b;
    if (n <= 1) ThrowLogicError(GB_GP(const char, 0x140c498e0));
    return static_cast<u8>(b[1]);
}

// "battle score94 actor unavailable" getter / setter.
std::uint64_t Score94Get_4113c0(void* /*functor*/, char* obj) {
    char* a = ldp(obj + 0xe0);
    if (a == nullptr) ThrowLogicError(GB_GP(const char, 0x140c49910));
    return ld32(a + 0x94);
}

void* Score94Set_411430(void* /*functor*/, char* obj, const std::uint32_t* v) {
    u32 val = *v;
    char* a = ldp(obj + 0xe0);
    if (a == nullptr) ThrowLogicError(GB_GP(const char, 0x140c49910));
    st32(a + 0x94, val);
    return a;
}

// Move-assigns the battle state block `src` into owner (*src) +0xf80..+0xff0.
void MoveBattleState_4114a0(char* s) {
    char* o = ldp(s);
    u16 w = ld16(s + 8);
    u8 v16[16];
    std::memcpy(v16, s + 0x10, 16);
    st16(o + 0xf80, w);
    u8 b = static_cast<u8>(s[0xa]);
    char* ob = ldp(o + 0xf88);
    char* oe = ldp(o + 0xf90);
    std::memcpy(o + 0xf88, v16, 16);
    o[0xf82] = static_cast<char>(b);
    u64 ncap = ld64(s + 0x20);
    char* ocap = ldp(o + 0xf98);
    st64(o + 0xf98, ncap);
    st64(s + 0x20, 0);
    std::memset(s + 0x10, 0, 16);
    if (ob != oe) {
        char* el = ob;
        do {
            EraseStrMap(ldp(el + 0xf8));
            el += 0x118;
        } while (oe != el);
    }
    if (ob != nullptr) sub_140af1ff0(ob, static_cast<u64>(ocap - ob));

    u64 q28 = ld64(s + 0x28);
    char* o2 = ldp(s);
    st64(o + 0xfa0, q28);
    u8 b30 = static_cast<u8>(s[0x30]);
    char* vb = ldp(o2 + 0xfb0);
    char* vc = ldp(o2 + 0xfc0);
    o2[0xfa8] = static_cast<char>(b30);
    u32 d34 = ld32(s + 0x34);
    std::memcpy(v16, s + 0x38, 16);
    st32(o2 + 0xfac, d34);
    std::memcpy(o2 + 0xfb0, v16, 16);
    st64(o2 + 0xfc0, ld64(s + 0x48));
    st64(s + 0x38, 0);
    st64(s + 0x48, 0);
    if (vb != nullptr) {
        sub_140af1ff0(vb, static_cast<u64>(vc - vb));
        std::memcpy(v16, s + 0x50, 16);
        char* rb = ldp(s + 0x38);
        char* rc = ldp(s + 0x48);
        u32 d70 = ld32(s + 0x70);
        std::memcpy(o2 + 0xfc8, v16, 16);
        st16(o2 + 0xfd8, ld16(s + 0x60));
        st64(o2 + 0xfda, ld64(s + 0x62));
        st32(ldp(s) + 0xfec, d70);
        if (rb != nullptr) sub_140af1ff0(rb, static_cast<u64>(rc - rb));
    } else {
        std::memcpy(v16, s + 0x50, 16);
        u32 d70 = ld32(s + 0x70);
        std::memcpy(o2 + 0xfc8, v16, 16);
        st16(o2 + 0xfd8, ld16(s + 0x60));
        st64(o2 + 0xfda, ld64(s + 0x62));
        st32(ldp(s) + 0xfec, d70);
    }

    char* e = ldp(s + 0x18);
    char* bgn = ldp(s + 0x10);
    if (e != bgn) {
        do {
            EraseStrMap(ldp(bgn + 0xf8));
            bgn += 0x118;
        } while (e != bgn);
        bgn = ldp(s + 0x10);
    }
    if (bgn != nullptr) sub_140af1ff0(bgn, static_cast<u64>(ldp(s + 0x20) - bgn));
}

// map::at on owner +0xf68 (map<u32, T*>).
void* MapAtU32_411720(void** ctx, const std::uint32_t* key) {
    char* o = static_cast<char*>(*ctx);
    char* x = ldp(o + 0xf70);
    if (x != nullptr) {
        char* hdr = o + 0xf68;
        u32 k = *key;
        char* y = hdr;
        while (x != nullptr) {
            if (ld32(x + 0x20) < k) {
                x = ldp(x + 0x18);
            } else {
                y = x;
                x = ldp(x + 0x10);
            }
        }
        if (y != hdr && !(k < ld32(y + 0x20))) return ldp(y + 0x28);
    }
    ThrowMapAt();
}

// Copies the battle actor bytes (+0x55/+0x56/+0x58) into the actor (+0xe0)
// and into the map<int, ...> entry of owner +0x148 keyed by +0x50.
std::uint64_t SyncActorBytes_4117b0(void** ctx, char* obj) {
    char* a = ldp(obj + 0xe0);
    if (a == nullptr) ThrowLogicError(GB_GP(const char, 0x140c49940));
    a[0x1b9] = obj[0x55];
    a[0x1ba] = obj[0x56];
    st32(a + 0x1bc, ld32(obj + 0x58));
    char* o = static_cast<char*>(*ctx);
    char* x = ldp(o + 0x150);
    if (x == nullptr) ThrowMapAt();
    char* hdr = o + 0x148;
    std::int32_t key = static_cast<std::int32_t>(ld32(obj + 0x50));
    char* y = hdr;
    while (x != nullptr) {
        if (static_cast<std::int32_t>(ld32(x + 0x20)) < key) {
            x = ldp(x + 0x18);
        } else {
            y = x;
            x = ldp(x + 0x10);
        }
    }
    if (hdr == y || key < static_cast<std::int32_t>(ld32(y + 0x20))) ThrowMapAt();
    u32 v = static_cast<u8>(obj[0x55]);
    if (static_cast<u8>(v) == 0xff) v = 0xffffffffu;
    st32(y + 0xa4, v);
    v = static_cast<u8>(obj[0x56]);
    if (static_cast<u8>(v) == 0xff) v = 0xffffffffu;
    st32(y + 0xa8, v);
    u32 r = ld32(obj + 0x58);
    st32(y + 0xac, r);
    return r;
}

// Heap-stored 24-byte functors of NativeConnectMenu::VerifyBattleEntry.
namespace {
std::uint64_t HeapManager24(void** dst, void** src, int op, const void* ti) {
    if (op == 0) {
        *dst = const_cast<void*>(ti);
        return 0;
    }
    switch (op) {
        case 1:
            *dst = *src;
            break;
        case 2: {
            char* from = static_cast<char*>(*src);
            char* p = static_cast<char*>(sub_140af2030(0x18));
            std::memcpy(p, from, 16);
            st64(p + 0x10, ld64(from + 0x10));
            *dst = p;
            break;
        }
        case 3:
            if (*dst != nullptr) sub_140af1ff0(*dst, 0x18);
            break;
        default:
            break;
    }
    return 0;
}
}  // namespace

// {lambda(gt::SpawnData&)#1}
std::uint64_t Manager_4118e0(void** dst, void** src, int op) {
    return HeapManager24(dst, src, op, GB_GP(void, 0x140c4b580));
}

// {lambda(gt::UpdatePacket&)#1}
std::uint64_t Manager_411970(void** dst, void** src, int op) {
    return HeapManager24(dst, src, op, GB_GP(void, 0x140c4b460));
}

// Counts audio objects (list at manager +8, kind 0x31) that play
// "audio/mp3/battle_theme_loop.mp3" and have state +0x14 == 1.
std::uint32_t CountBattleThemeLoops_411a00() {
    char* mgr = GB_G(char*, 0x140d04a50);
    char* head = mgr + 8;
    u32 cnt = 0;
    for (char* n = ldp(head); n != head; n = ldp(n)) {
        char* e = ldp(n + 0x10);
        if (static_cast<std::int32_t>(ld32(e + 0x10)) != 0x31) continue;
        if (ld64(e + 0x2d0) != 0x1f) continue;
        const char* s = ldp(e + 0x2c8);
        if (((ld64(s) ^ 0x706d2f6f69647561ull) | (ld64(s + 8) ^ 0x656c747461622f33ull)) != 0) continue;
        if (((ld64(s + 0xf) ^ 0x5f656d6568745f65ull) | (ld64(s + 0x17) ^ 0x33706d2e706f6f6cull)) != 0) continue;
        cnt += (static_cast<std::int32_t>(ld32(e + 0x14)) == 1) ? 1u : 0u;
    }
    return cnt;
}

// Counts a fixed 32-byte message string (std::string at a2 +0x20).
void CountDummyMessage_411aa0(void** ctx, char* obj) {
    if (ld64(obj + 0x28) != 0x20) return;
    const char* s = ldp(obj + 0x20);
    if (((ld64(s) ^ 0x656c747461423160ull) | (ld64(s + 8) ^ 0x637320796d6d7544ull)) != 0) return;
    if (((ld64(s + 0x10) ^ 0x702033206465726full) | (ld64(s + 0x18) ^ 0x60602173746e696full)) != 0) return;
    std::int32_t* c = static_cast<std::int32_t*>(*ctx);
    *c += 1;
}

void Invoke_411b00(void*** ctx, void* arg) {
    void** c = *ctx;
    sub_14020c7f0(c[0], arg, c[1]);
    sub_14040d970(c[0], static_cast<char*>(c[2]) + 0x1030, arg);
}

std::uint64_t Invoke_411b40(void** ctx, void* a2, const std::uint32_t* a3) {
    return sub_1401352f0(*ctx, a2, *a3);
}

// vector<std::string>::push_back(const std::string&) on *ctx.
void PushBackString_411b50(void** ctx, const Str* src) {
    char* vec = static_cast<char*>(*ctx);
    Str* fin = reinterpret_cast<Str*>(ldp(vec + 8));
    if (fin == reinterpret_cast<Str*>(ldp(vec + 0x10))) {
        sub_14008a470(vec, src);
        return;
    }
    u64 n = src->len;
    fin->p = fin->buf;
    StrCopyInit(fin, src->p, n);
    st64(vec + 8, ld64(vec + 8) + 0x20);
}

std::uint64_t Invoke_411c50(void** ctx) { return sub_14040cc40(ctx[0], ctx[1]); }

std::uint64_t Invoke_411c60(void** ctx) { return sub_14040cc40(ctx[0], ctx[1]); }

// Resets the object returned by 0x14030d300 (vslot +0x50, devirtualised for
// the 0x1405c0820 implementation: release +0x30 via vslot +0x30, clear the
// std::string at +8).
void* ResetCurrent_411c70() {
    char* r = static_cast<char*>(sub_14030d300());
    char** vt = reinterpret_cast<char**>(ldp(r));
    void* f50 = ldp(vt + 10);
    if (f50 != reinterpret_cast<void*>(&sub_1405c0820)) {
        using Fn = void* (*)(void*);
        return reinterpret_cast<Fn>(f50)(r);
    }
    void* c = ldp(r + 0x30);
    if (c == nullptr) return r;
    void* f30 = ldp(vt + 6);
    if (f30 != reinterpret_cast<void*>(&sub_1404b42f0)) {
        using Fn = void (*)(void*, void*);
        reinterpret_cast<Fn>(f30)(r, c);
    }
    st64(r + 0x30, 0);
    return sub_140acf670(r + 8, 0, ld64(r + 0x10), GB_GP(const char, 0x140c499b1), 0);
}

void Invoke_411d00(void** ctx, const float* a, const float* b, void* d) {
    sub_1401ed840(*ctx, *a, *b, d);
}

// Plays a sound: copies the name and calls the audio manager (kind 0x31).
void PlaySound_411d20(void* /*functor*/, const Str* name) {
    Str tmp;
    tmp.p = tmp.buf;
    StrCopyInit(&tmp, name->p, name->len);
    struct DisposeGuard {
        Str* s;
        ~DisposeGuard() {
            if (s != nullptr) sub_140acf650(s);
        }
    } g{&tmp};
    sub_1405d28f0(GB_G(void*, 0x140d04a50), 0x31, &tmp, 0, 1);
    g.s = nullptr;
    if (tmp.p != tmp.buf) sub_140af1ff0(tmp.p, tmp.cap + 1);
}

// boost::function functor_manager for VerifyBattleEntry::{lambda(VariantList*)#1}
void BoostManager_411e10(void** in, void** out, std::uint32_t op) {
    void* ti = GB_GP(void, 0x140c4b450);
    if (op == 4) {
        out[0] = ti;
        st16(out + 1, 0);
        return;
    }
    if (op <= 1) {
        out[0] = in[0];
        return;
    }
    if (op == 2) return;
    if (op == 3) {
        bool eq = sub_140a847f0(out[0], ti);
        out[0] = eq ? static_cast<void*>(in) : nullptr;
        return;
    }
    out[0] = ti;
    st16(out + 1, 0);
}

// map::at(key) on a2 +0x1b18 (map<int, T*>); returns the three actor bytes
// of value->+0x12b8.
std::int32_t* ActorBytes_411e90(std::int32_t* out, char* obj, std::int32_t key) {
    char* x = ldp(obj + 0x1b20);
    if (x != nullptr) {
        char* hdr = obj + 0x1b18;
        char* y = hdr;
        while (x != nullptr) {
            if (static_cast<std::int32_t>(ld32(x + 0x20)) < key) {
                x = ldp(x + 0x18);
            } else {
                y = x;
                x = ldp(x + 0x10);
            }
        }
        if (hdr != y && !(static_cast<std::int32_t>(ld32(y + 0x20)) > key)) {
            char* a = ldp(ldp(y + 0x28) + 0x12b8);
            out[0] = static_cast<u8>(a[0x1b9]);
            u32 b = static_cast<u8>(a[0x1ba]);
            u32 c = ld32(a + 0x1bc);
            out[1] = static_cast<std::int32_t>(b);
            out[2] = static_cast<std::int32_t>(c);
            return out;
        }
    }
    ThrowMapAt();
}

// _Rb_tree<int, pair<const int, T(0x350)>>::_M_emplace_hint_unique(hint, piecewise, {key}, {}).
void* EmplaceHint_411f30(char* tree, void* hint, std::int32_t** keytuple) {
    char* z = static_cast<char*>(sub_140af2030(0x378));
    std::int32_t key = **keytuple;
    st32(z + 0x20, static_cast<u32>(key));
    memset(z + 0x28, 0, 0x350);
    st32(z + 0x30, 0xffffffffu);
    st64(z + 0x48, ~0ull);
    st64(z + 0xa4, ~0ull);
    stp(z + 0x28, GB_G(char*, 0x140d08290) + 0x10);
    stp(z + 0x60, z + 0x70);
    stp(z + 0x80, z + 0x90);
    st16(z + 0x90, 0x7375);
    stp(z + 0x208, z + 0x1d0);
    st64(z + 0x88, 2);
    stp(z + 0x260, z + 0x228);
    stp(z + 0x2b8, z + 0x280);
    std::memset(z + 0x108, 0, 0x80);
    st32(z + 0x108, 0x51bb64);
    std::memset(z + 0x17d, 0, 0x40);
    std::memset(z + 0x10c, 0, 0x80);
    st64(z + 0x330, ~0ull);
    st64(z + 0x364, ~0ull);
    z[0x2f1] = 1;
    std::memset(z + 0x320, 0xff, 16);

    struct {
        char* first;
        char* second;
    } res;
    sub_14025dad0(&res, tree, hint, key);
    if (res.second != nullptr) {
        char* header = tree + 8;
        bool left = true;
        if (res.first == nullptr && res.second != header)
            left = key < static_cast<std::int32_t>(ld32(res.second + 0x20));
        sub_140aecde0(left, z, res.second, header);
        st64(tree + 0x28, ld64(tree + 0x28) + 1);
        return z;
    }
    char* r = res.first;
    sub_140af1ff0(z, 0x378);
    return r;
}

// _Rb_tree<int, pair<const int, std::string>>::_M_copy<false, _Alloc_node>.
void* CopyStrMap_412110(const char* x, char* p) {
    char* top = static_cast<char*>(sub_140af2030(0x48));
    {
        const char* sp = ldp(x + 0x28);
        u64 n = ld64(x + 0x30);
        st32(top + 0x20, ld32(x + 0x20));
        stp(top + 0x28, top + 0x38);
        try {
            sub_1400883a0(top + 0x28, sp, n);
        } catch (...) {
            sub_140af1ff0(top, 0x48);
            throw;
        }
    }
    u32 color = ld32(x);
    stp(top + 8, p);
    st64(top + 0x18, 0);
    st32(top, color);
    st64(top + 0x10, 0);
    try {
        if (ldp(x + 0x18) != nullptr) stp(top + 0x18, sub_140412110(ldp(x + 0x18), top));
        char* pp = top;
        const char* xx = ldp(x + 0x10);
        while (xx != nullptr) {
            char* y = static_cast<char*>(sub_140af2030(0x48));
            u64 n = ld64(xx + 0x30);
            Str* ys = reinterpret_cast<Str*>(y + 0x28);
            ys->p = ys->buf;
            const char* sp = ldp(xx + 0x28);
            st32(y + 0x20, ld32(xx + 0x20));
            try {
                StrCopyInit(ys, sp, n);
            } catch (...) {
                sub_140af1ff0(y, 0x48);
                throw;
            }
            u32 c = ld32(xx);
            st64(y + 0x18, 0);
            st64(y + 0x10, 0);
            st32(y, c);
            stp(pp + 0x10, y);
            stp(y + 8, pp);
            if (ldp(xx + 0x18) != nullptr) stp(y + 0x18, sub_140412110(ldp(xx + 0x18), y));
            xx = ldp(xx + 0x10);
            pp = y;
        }
    } catch (...) {
        sub_1400b61f0(top);
        throw;
    }
    return top;
}

// std::__do_uninit_copy of 0x118-byte records (POD head + map<int,string>).
char* UninitCopyRecords_412300(const char* first, const char* last, char* dest) {
    char* cur = dest;
    struct Guard {
        char* first;
        char** cur;
        ~Guard() {
            if (cur != nullptr) sub_140b6f290(this);
        }
    } g{dest, &cur};
    for (; first != last; first += 0x118) {
        std::memcpy(cur, first, 0xe8);
        char* hdr = cur + 0xf0;
        st32(hdr, 0);
        st64(cur + 0xf8, 0);
        stp(cur + 0x100, hdr);
        stp(cur + 0x108, hdr);
        st64(cur + 0x110, 0);
        const char* root = ldp(first + 0xf8);
        if (root != nullptr) {
            char* r = static_cast<char*>(sub_140412110(root, hdr));
            char* l = r;
            char* t;
            do {
                t = l;
                l = ldp(l + 0x10);
            } while (l != nullptr);
            stp(cur + 0x100, t);
            char* m = r;
            do {
                t = m;
                m = ldp(m + 0x18);
            } while (m != nullptr);
            u64 cnt = ld64(first + 0x110);
            stp(cur + 0x108, t);
            stp(cur + 0xf8, r);
            st64(cur + 0x110, cnt);
        }
        cur += 0x118;
    }
    g.cur = nullptr;
    return cur;
}

// _Rb_tree<int, pair<const int, std::string>>::_M_copy<false, _Reuse_or_alloc_node>.
namespace {
// _Reuse_or_alloc_node::_M_extract (reuse[0] = _M_root, reuse[1] = _M_nodes).
inline char* ReuseExtract(char** reuse) {
    char* node = reuse[1];
    if (node == nullptr) return nullptr;
    char* par = ldp(node + 8);
    reuse[1] = par;
    if (par != nullptr) {
        if (node == ldp(par + 0x18)) {
            char* l = ldp(par + 0x10);
            st64(par + 0x18, 0);
            if (l != nullptr) {
                for (char* r = ldp(l + 0x18); r != nullptr; r = ldp(r + 0x18)) l = r;
                char* ll = ldp(l + 0x10);
                reuse[1] = l;
                if (ll != nullptr) reuse[1] = ll;
            }
        } else {
            st64(par + 0x10, 0);
        }
    } else {
        reuse[0] = nullptr;
    }
    return node;
}
}  // namespace

void* CopyStrMapReuse_4124c0(const char* x, char* p, char** reuse) {
    char* top = ReuseExtract(reuse);
    if (top != nullptr) {
        char* sp = ldp(top + 0x28);
        if (sp != top + 0x38) sub_140af1ff0(sp, ld64(top + 0x38) + 1);
        u32 key = ld32(x + 0x20);
        u64 n = ld64(x + 0x30);
        stp(top + 0x28, top + 0x38);
        const char* src = ldp(x + 0x28);
        st32(top + 0x20, key);
        try {
            sub_1400883a0(top + 0x28, src, n);
        } catch (...) {
            sub_140af1ff0(top, 0x48);
            throw;
        }
    } else {
        top = static_cast<char*>(sub_140af2030(0x48));
        const char* src = ldp(x + 0x28);
        u64 n = ld64(x + 0x30);
        st32(top + 0x20, ld32(x + 0x20));
        stp(top + 0x28, top + 0x38);
        try {
            sub_1400883a0(top + 0x28, src, n);
        } catch (...) {
            sub_140af1ff0(top, 0x48);
            throw;
        }
    }
    u32 color = ld32(x);
    st64(top + 0x18, 0);
    st64(top + 0x10, 0);
    stp(top + 8, p);
    st32(top, color);
    try {
        if (ldp(x + 0x18) != nullptr) stp(top + 0x18, sub_1404124c0(ldp(x + 0x18), top, reuse));
        const char* xx = ldp(x + 0x10);
        char* pp = top;
        while (xx != nullptr) {
            char* y = ReuseExtract(reuse);
            if (y != nullptr) {
                char* sp = ldp(y + 0x28);
                Str* ys = reinterpret_cast<Str*>(y + 0x28);
                if (sp != y + 0x38) sub_140af1ff0(sp, ld64(y + 0x38) + 1);
                u32 key = ld32(xx + 0x20);
                ys->p = ys->buf;
                const char* src = ldp(xx + 0x28);
                st32(y + 0x20, key);
                u64 n = ld64(xx + 0x30);
                try {
                    StrCopyInit(ys, src, n);
                } catch (...) {
                    sub_140af1ff0(y, 0x48);
                    throw;
                }
            } else {
                y = static_cast<char*>(sub_140af2030(0x48));
                u64 n = ld64(xx + 0x30);
                st32(y + 0x20, ld32(xx + 0x20));
                stp(y + 0x28, y + 0x38);
                const char* src = ldp(xx + 0x28);
                try {
                    sub_1400883a0(y + 0x28, src, n);
                } catch (...) {
                    sub_140af1ff0(y, 0x48);
                    throw;
                }
            }
            u32 c = ld32(xx);
            st64(y + 0x18, 0);
            st64(y + 0x10, 0);
            st32(y, c);
            stp(pp + 0x10, y);
            stp(y + 8, pp);
            if (ldp(xx + 0x18) != nullptr) stp(y + 0x18, sub_1404124c0(ldp(xx + 0x18), y, reuse));
            xx = ldp(xx + 0x10);
            pp = y;
        }
    } catch (...) {
        sub_1400b61f0(top);
        throw;
    }
    return top;
}

// std::vector<unsigned char>::_M_range_insert(pos, first, last) (forward iterators).
namespace {
struct ByteVec {
    u8* b;
    u8* e;
    u8* c;
};
inline void ByteCopyFwd(u8* d, const u8* s, u64 n) {
    for (u64 i = 0; i != n; ++i) d[i] = s[i];
}
}  // namespace

void RangeInsert_4128c0(ByteVec* v, u8* pos, const u8* first, const u8* last) {
    if (first == last) return;
    u8* fin = v->e;
    u64 n = static_cast<u64>(last - first);
    u8* cap = v->c;
    if (static_cast<u64>(cap - fin) < n) {
        u8* b = v->b;
        u64 sz = static_cast<u64>(fin - b);
        const u64 kMax = 0x7fffffffffffffffull;
        if (kMax - sz < n) sub_140b99a30(GB_GP(const char, 0x140c499b2));  // "vector::_M_range_insert"
        u64 len = (n >= sz) ? n : sz;
        len += sz;
        if (len > kMax) len = kMax;
        u8* nb = static_cast<u8*>(sub_140af2030(len));
        u8* d = nb;
        if (pos != b) {
            u64 k = static_cast<u64>(pos - b);
            ByteCopyFwd(nb, b, k);
            d = nb + k;
        }
        u8* r = static_cast<u8*>(memcpy(d, first, n));
        u8* nf = r + n;
        if (pos != fin) {
            u64 t = static_cast<u64>(fin - pos);
            u8* dd = nf;
            nf += t;
            memcpy(dd, pos, t);
        }
        if (b != nullptr) sub_140af1ff0(b, static_cast<u64>(cap - b));
        v->b = nb;
        v->e = nf;
        v->c = nb + len;
        return;
    }
    u64 after = static_cast<u64>(fin - pos);
    if (n >= after) {
        const u8* mid = first + after;
        i64 m = last - mid;
        u8* cur;
        if (m > 0) {
            memcpy(fin, mid, static_cast<u64>(m));
            cur = v->e;
        } else {
            cur = fin;
        }
        cur += n - after;
        v->e = cur;
        if (pos != fin) ByteCopyFwd(cur, pos, static_cast<u64>(fin - pos));
        v->e = v->e + after;
        if (static_cast<i64>(after) > 1)
            memmove(pos, first, after);
        else if (after == 1)
            *pos = *first;
        return;
    }
    const u8* src = fin - n;
    ByteCopyFwd(fin, src, n);
    v->e = v->e + n;
    i64 k = src - pos;
    u8* dst = fin - k;
    if (k > 1)
        memmove(dst, pos, static_cast<u64>(k));
    else if (k == 1)
        *dst = *pos;
    if (static_cast<i64>(n) > 1)
        memmove(pos, first, n);
    else if (n == 1)
        *pos = *first;
}

// Builds a byte vector (0x38-byte header at a2 +0x38 followed by the bytes
// [a2+0x40, a2+0x48)) and hands it to 0x14013fd00(*ctx, data, size).
void SendBytes_412e40(void** ctx, char* obj) {
    const char* hdr = ldp(obj + 0x38);
    u8* p = static_cast<u8*>(sub_140af2030(0x38));
    std::memcpy(p, hdr, 0x38);
    ByteVec v{p, p + 0x38, p + 0x38};
    struct VecGuard {
        ByteVec* v;
        ~VecGuard() {
            if (v->b != nullptr) sub_140af1ff0(v->b, static_cast<u64>(v->c - v->b));
        }
    } g{&v};
    sub_1404128c0(&v, p + 0x38, reinterpret_cast<const u8*>(ldp(obj + 0x40)),
                  reinterpret_cast<const u8*>(ldp(obj + 0x48)));
    u32 len = static_cast<u32>(reinterpret_cast<std::uintptr_t>(v.e)) -
              static_cast<u32>(reinterpret_cast<std::uintptr_t>(v.b));
    sub_14013fd00(*ctx, v.b, static_cast<std::int32_t>(len));
}

}  // namespace gt::adventure

GB_HOOK(0x140410d90, gt::adventure::Manager_410d90)
GB_HOOK(0x140410dc0, gt::adventure::Invoke_410dc0)
GB_HOOK(0x140410de0, gt::adventure::Manager_410de0)
GB_HOOK(0x140410e10, gt::adventure::Manager_410e10)
GB_HOOK(0x140410e40, gt::adventure::Manager_410e40)
GB_HOOK(0x140410e70, gt::adventure::Manager_410e70)
GB_HOOK(0x140410ea0, gt::adventure::Manager_410ea0)
GB_HOOK(0x140410ee0, gt::adventure::Manager_410ee0)
GB_HOOK(0x140410f20, gt::adventure::DestroyFunctionBlock_410f20)
GB_HOOK(0x140411120, gt::adventure::RecordAt_411120)
GB_HOOK(0x140411170, gt::adventure::LookupThree_411170)
GB_HOOK(0x140411250, gt::adventure::ForcedMusicByte_411250)
GB_HOOK(0x1404112c0, gt::adventure::ConsoleMessage_4112c0)
GB_HOOK(0x140411340, gt::adventure::FlagExtraByte_411340)
GB_HOOK(0x1404113c0, gt::adventure::Score94Get_4113c0)
GB_HOOK(0x140411430, gt::adventure::Score94Set_411430)
GB_HOOK(0x1404114a0, gt::adventure::MoveBattleState_4114a0)
GB_HOOK(0x140411720, gt::adventure::MapAtU32_411720)
GB_HOOK(0x1404117b0, gt::adventure::SyncActorBytes_4117b0)
GB_HOOK(0x1404118e0, gt::adventure::Manager_4118e0)
GB_HOOK(0x140411970, gt::adventure::Manager_411970)
GB_HOOK(0x140411a00, gt::adventure::CountBattleThemeLoops_411a00)
GB_HOOK(0x140411aa0, gt::adventure::CountDummyMessage_411aa0)
GB_HOOK(0x140411b00, gt::adventure::Invoke_411b00)
GB_HOOK(0x140411b40, gt::adventure::Invoke_411b40)
GB_HOOK(0x140411b50, gt::adventure::PushBackString_411b50)
GB_HOOK(0x140411c50, gt::adventure::Invoke_411c50)
GB_HOOK(0x140411c60, gt::adventure::Invoke_411c60)
GB_HOOK(0x140411c70, gt::adventure::ResetCurrent_411c70)
GB_HOOK(0x140411d00, gt::adventure::Invoke_411d00)
GB_HOOK(0x140411d20, gt::adventure::PlaySound_411d20)
GB_HOOK(0x140411e10, gt::adventure::BoostManager_411e10)
GB_HOOK(0x140411e90, gt::adventure::ActorBytes_411e90)
GB_HOOK(0x140411f30, gt::adventure::EmplaceHint_411f30)
GB_HOOK(0x140412110, gt::adventure::CopyStrMap_412110)
GB_HOOK(0x140412300, gt::adventure::UninitCopyRecords_412300)
GB_HOOK(0x1404124c0, gt::adventure::CopyStrMapReuse_4124c0)
GB_HOOK(0x1404128c0, gt::adventure::RangeInsert_4128c0)
GB_HOOK(0x140412e40, gt::adventure::SendBytes_412e40)
