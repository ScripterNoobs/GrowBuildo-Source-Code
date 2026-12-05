// Batch gt-0285 (work/batches.json index 284): three gt-app functions at
// 0x140415020..0x140417e6c.
//
//   0x140415020  pet battle renderer: walks the client pet battle list
//                (std::deque of 0x8058-byte battle entries obtained through
//                "battle list (GetClientPetBattleList)"), recolours both
//                sides of each entry and calls "PetRenderer::Render";
//                catch (const std::exception&) -> report "Pet battle render".
//   0x1404158e0  native pet battle message handler (message bytes 27/28):
//                join messages, battle header / scores, flag messages and
//                the battle sound effects.
//   0x140417dd0  std::function invoker that forwards to 0x1404158e0 with a
//                freshly built std::function argument.
//
// Translated from out/cache/text.dis with the ida-full Hex-Rays output as a
// guide.  Landing pads follow the LSDA call-site tables
// (gb-analysis-scratch/b258/lsda.py): every temporary std::string / local
// std::function is an RAII guard that disposes it on unwind; on the normal
// path the original disposal order is reproduced explicitly.  std::string
// moves that the original expands inline are reproduced byte for byte
// (MoveConstructInline / MoveAssignInline).
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <exception>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

// catch (const std::exception&): same linkonce replica of
// __cxxabiv1::__class_type_info's vtable as src/gt/testharness/gt-0239.cpp
// (slots point at the ORIGINAL members); libsupc++ compares type_info by
// name, so the handler matches the original std::exception typeinfo
// 0x140ba6cc0 used by the original LSDA (type index 1 of 0x140415020).
__asm__(".section .rdata$_ZTVN10__cxxabiv117__class_type_infoE,\"dr\"\n"
        ".linkonce discard\n"
        ".globl _ZTVN10__cxxabiv117__class_type_infoE\n"
        ".p2align 4\n"
        "_ZTVN10__cxxabiv117__class_type_infoE:\n"
        ".quad 0\n"
        ".quad gb_image_base + 0xd0c5d0\n"   // typeinfo for __cxxabiv1::__class_type_info
        ".quad gb_image_base + 0xa26bc0\n"   // ~__class_type_info (D1)
        ".quad gb_image_base + 0xa26b90\n"   // ~__class_type_info (D0)
        ".quad gb_image_base + 0xa847e0\n"   // type_info::__is_pointer_p
        ".quad gb_image_base + 0xa847e0\n"   // type_info::__is_function_p
        ".quad gb_image_base + 0xa293a0\n"   // __do_catch
        ".quad gb_image_base + 0xa29440\n"   // __do_upcast(const __class_type_info*, void**)
        ".quad gb_image_base + 0xa29410\n"   // __do_upcast(..., __upcast_result&)
        ".quad gb_image_base + 0xa294d0\n"   // __do_dyncast
        ".quad gb_image_base + 0xa29550\n"   // __do_find_public_src
        ".text\n");

using gt::enet::RawStdFunction;
using gt::enet::RawString;

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* ex);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);  // __cxa_throw
void sub_140aa5ba0(void* self, const char* msg);                  // std::logic_error(const char*)
void sub_140aa5e20(void* self);                                   // ~logic_error
void sub_140ac6080(void* self, const char* msg);                  // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                                   // ~invalid_argument
void sub_140aa9330(void* self, const char* msg);                  // std::out_of_range(const char*)
void sub_140aa9490(void* self);                                   // ~out_of_range
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call
[[noreturn]] void sub_140b99a30(const char* what);                // std::__throw_length_error
void sub_140acf650(RawString* s);                                 // string::_M_dispose
RawString* sub_140ad0ee0(RawString* s, const char* t);            // string::append(const char*)
RawString* sub_140ad0f30(RawString* s, const char* t, std::uint64_t n);  // string::append(const char*, n)
RawString* sub_140ad2390(RawString* s, const char* t, std::uint64_t n);  // string::_M_append
RawString* sub_140ad1580(RawString* s, std::uint64_t pos, const char* t);  // string::insert(pos, const char*)
void sub_140ad27c0(RawString* dst, RawString* src);               // string(string&&)
void sub_140ad1790(RawString* s, std::uint64_t n, char c);        // string::resize(n, c)
void sub_140075c40(RawString* out, const char* s, void* alloc);   // string(const char*, const allocator&)
void sub_140085a30(RawString* out, const char* a, const RawString* b);  // operator+(const char*, const string&)
void sub_140077ea0(RawString* out, RawString* a, const RawString* b);   // operator+(string&&, const string&)
void sub_140087fa0(RawString* out, const char* p, std::uint64_t n, const char* suffix);  // name + suffix
void* memcpy(void* dst, const void* src, std::uint64_t n);        // import thunk 0x1409e1470

// original code (0x140415020)
void* sub_140809a80(void* owner, const char* what);               // checked std::function accessor
void* sub_140888790(void* fn, const char* what);                  // checked std::function accessor
std::int32_t sub_1408896a0(void* entry, std::uint32_t side, std::uint32_t flag);
void sub_14080a880(void* entry, std::uint32_t off, std::uint32_t colour);
void sub_1401bdf50(void* obj);
void sub_14002e760(void* pair);                                   // ~{std::function, std::function}
void sub_140b711fe(void* self, void* counter, const char* what, const void* ex);
bool sub_14041b7a0(void* dst, const void* src, int op);           // std::function manager
void sub_140420010();                                             // std::function invoker
bool sub_140807210(void* dst, const void* src, int op);           // std::function manager
void sub_14080a0b0();                                             // std::function invoker

// original code (0x1404158e0)
void sub_14040d490(void* ctx, void* a1, void* a2, void* a4);      // battle message context
void sub_14040d1e0(void* ctx);                                    // ~context
void* sub_140834080(void* fn);                                    // checked std::function accessor
std::uint32_t sub_14073e870(const void* p);                       // read u32
char* sub_140833b40(void* battle, std::uint32_t id, void* ctx);   // find battle pet
void sub_1407cd190(void* state, void* arg);
std::int32_t sub_1407cd0f0(void* state, std::uint32_t off);
std::uint32_t sub_1407ccd30(void* battle);
std::uint32_t sub_1407cced0(void* battle);
void sub_140833be0(RawString* out, std::uint32_t team);           // team name
void sub_14083d180(RawString* out, std::uint32_t team);           // colour prefix
void sub_140834000(void* ctxp, RawString* text);
void sub_140834190(void* closure, RawString* text);
void sub_1408340e0(void* ctx, void* pet, RawString* sound);
std::uint64_t sub_14079bf70(void* obj, std::uint16_t tile);

// original code (0x140417dd0)
std::uint32_t sub_1404158e0(void* a1, void* a2, void* a3, void* fn);
bool sub_1404108d0(void* dst, const void* src, int op);           // std::function manager
void sub_140411b50();                                             // std::function invoker
}

namespace gt::avatar::b285 {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using i32 = std::int32_t;
using u64 = std::uint64_t;
using i64 = std::int64_t;

[[noreturn]] void ThrowStd(void (*ctor)(void*, const char*), void* ti, void (*dtor)(void*),
                           const char* msg) {
    void* e = sub_140af2120(16);
    try {
        ctor(e, msg);
    } catch (...) {
        sub_140af2410(e);
        throw;
    }
    sub_140af2760(e, ti, reinterpret_cast<void*>(dtor));
}
[[noreturn]] void ThrowLogicError(const char* msg) {
    ThrowStd(&sub_140aa5ba0, GB_G(void*, 0x140d06a10), &sub_140aa5e20, msg);
}
[[noreturn]] void ThrowInvalidArgument(const char* msg) {
    ThrowStd(&sub_140ac6080, GB_G(void*, 0x140d06aa0), &sub_140ac61e0, msg);
}
[[noreturn]] void ThrowOutOfRange(const char* msg) {
    ThrowStd(&sub_140aa9330, GB_G(void*, 0x140d06a60), &sub_140aa9490, msg);
}

// ---- std::function helpers ------------------------------------------------
inline void FnCheck(void* f) {
    if (reinterpret_cast<RawStdFunction*>(f)->manager == nullptr) sub_140b99cb0();
}
template <class R, class... A>
inline R FnInvoke(void* f, A... a) {
    return reinterpret_cast<R (*)(void*, A...)>(reinterpret_cast<RawStdFunction*>(f)->invoker)(f, a...);
}
inline bool FnSet(void* f) { return reinterpret_cast<RawStdFunction*>(f)->manager != nullptr; }

struct FnGuard {
    RawStdFunction* f;
    bool armed = true;
    ~FnGuard() {
        if (armed && f->manager != nullptr) f->manager(f, f, 3);
    }
};

// ---- std::string helpers --------------------------------------------------
struct StrG {
    RawString s;
    bool live = false;
    ~StrG() {
        if (live) sub_140acf650(&s);
    }
};
inline void Dispose(StrG& g) {
    g.live = false;
    sub_140acf650(&g.s);
}
inline void DisposeInline(StrG& g) {
    g.live = false;
    if (g.s.p != g.s.buf) sub_140af1ff0(g.s.p, g.s.cap + 1);
}
inline void Lit(StrG& g, const char* text) {
    char alloc;
    sub_140075c40(&g.s, text, &alloc);
    g.live = true;
}
inline void Move(StrG& g, RawString* src) {
    sub_140ad27c0(&g.s, src);
    g.live = true;
}
// Inline std::string(std::string&&) as expanded by the original.
inline void MoveConstructInline(StrG& g, RawString* src) {
    RawString& d = g.s;
    d.p = d.buf;
    if (src->p == src->buf) {
        const u32 c = static_cast<u32>((src->n + 1) & 0x3f);
        for (u32 i = 0; i < c; ++i) d.buf[i] = src->buf[i];
    } else {
        d.p = src->p;
        d.cap = src->cap;
    }
    d.n = src->n;
    src->p = src->buf;
    src->buf[0] = 0;
    src->n = 0;
    g.live = true;
}
// Inline std::string::operator=(std::string&&) as expanded by the original
// (the source is disposed right afterwards, its length is not reset).
inline void MoveAssignInline(RawString* d, RawString* s) {
    char* sp;
    if (s->p == s->buf) {
        u64 n = s->n;
        if (n != 0) {
            if (n == 1)
                d->p[0] = s->buf[0];
            else
                memcpy(d->p, s->buf, static_cast<u32>(n));
            n = s->n;
        }
        d->p[n] = 0;
        sp = s->p;
        d->n = n;
    } else if (d->p == d->buf) {
        d->p = s->p;
        d->n = s->n;
        d->cap = s->cap;
        s->p = s->buf;
        sp = s->buf;
    } else {
        char* old = d->p;
        const u64 oldcap = d->cap;
        d->p = s->p;
        d->n = s->n;
        d->cap = s->cap;
        if (old != nullptr) {
            s->p = old;
            s->cap = oldcap;
            sp = old;
        } else {
            s->p = s->buf;
            sp = s->buf;
        }
    }
    sp[0] = 0;
}

inline void Store16(char* p, u16 v) { std::memcpy(p, &v, 2); }

// ===========================================================================
// 0x140415020
// ===========================================================================
struct ObjGuard {  // owned object at [rsp+0x68] (0x165f0 bytes)
    void** pp;
    bool armed = true;
    ~ObjGuard() {
        if (!armed) return;
        void* p = *pp;
        if (p != nullptr) {
            sub_1401bdf50(p);
            sub_140af1ff0(p, 0x165f0);
        }
    }
};
struct PairGuard {  // {std::function, std::function} at [rsp+0xd0]
    RawStdFunction* p;
    bool armed = true;
    ~PairGuard() {
        if (armed) sub_14002e760(p);
    }
};

constexpr u64 kInv8058 = 0xe2347beace91fba3ull;  // inverse of 0x8058/8 mod 2^64

inline u64 DequeSize(const char* dq) {
    const u64 finNode = GB_FIELD(u64, dq, 0x48);
    const u64 startNode = GB_FIELD(u64, dq, 0x28);
    const u64 startCur = GB_FIELD(u64, dq, 0x10);
    u64 r = static_cast<u64>(static_cast<i64>(finNode - startNode) >> 3);
    r = r - 1 + (finNode < 1 ? 1 : 0);
    r += static_cast<u64>(static_cast<i64>(GB_FIELD(u64, dq, 0x30) - GB_FIELD(u64, dq, 0x38)) >> 3) *
         kInv8058;
    r += static_cast<u64>(static_cast<i64>(GB_FIELD(u64, dq, 0x20) - startCur) >> 3) * kInv8058;
    return r;
}

void RenderBattles(char* self, void* a2, void* a3, u8 a4, i32 a5, u8* capA4, i32* capA5) {
    void* owned = nullptr;  // [rsp+0x68]
    alignas(16) RawStdFunction pair[2] = {};  // [rsp+0xd0]
    alignas(16) RawStdFunction outer = {};    // [rsp+0x70]
    ObjGuard g68{&owned};
    PairGuard gPair{pair};

    void** cl = static_cast<void**>(sub_140af2030(0x38));
    cl[2] = a2;
    cl[0] = &owned;
    cl[1] = self;
    cl[5] = capA4;
    cl[6] = capA5;
    cl[3] = a3;
    cl[4] = pair;
    outer.storage[0] = reinterpret_cast<u64>(cl);
    outer.manager = &sub_14041b7a0;
    outer.invoker = reinterpret_cast<void*>(&sub_140420010);
    FnGuard gOuter{&outer};

    void* owner = self + 0x9f0;
    void* lf = sub_140809a80(owner, GB_GP(const char, 0x140c499d8));  // "battle list (GetClientPetBattleList)"
    FnCheck(lf);
    char* dq = FnInvoke<char*>(lf);
    if (dq == nullptr) ThrowLogicError(GB_GP(const char, 0x140c49a00));

    u64 node = GB_FIELD(u64, dq, 0x28);
    u64 cur = GB_FIELD(u64, dq, 0x10);
    u64 i = 0;
    if (DequeSize(dq) != 0) {
        const float one = GB_G(const float, 0x140c4b618);
        const u32 colDefault = GB_G(const u32, 0x140c4b798);
        const u32 col9 = GB_G(const u32, 0x140c4b75c);
        const u32 col3 = GB_G(const u32, 0x140c4b758);
        do {
            const u64 idx = static_cast<u64>(static_cast<i64>(cur - GB_FIELD(u64, dq, 0x18)) >> 3) *
                                kInv8058 + i;
            char* e;
            if (static_cast<i64>(idx) < 0 || idx != 0)
                e = reinterpret_cast<char**>(node)[idx];
            else
                e = reinterpret_cast<char*>(cur + i * 0x8058);

            alignas(16) RawStdFunction inner = {};  // [rsp+0x90]
            FnGuard gInner{&inner};
            void** cl2 = static_cast<void**>(sub_140af2030(0x18));
            cl2[1] = e;
            cl2[0] = owner;
            cl2[2] = &outer;
            inner.storage[0] = reinterpret_cast<u64>(cl2);
            inner.storage[1] = 0;
            inner.manager = &sub_140807210;
            inner.invoker = reinterpret_cast<void*>(&sub_14080a0b0);

            if (*reinterpret_cast<u8*>(e) == 0) {
                gInner.armed = false;
                sub_140807210(&inner, &inner, 3);
            } else {
                u32 base = 0x84;  // esi
                u32 side = 0;     // edi
                for (;;) {
                    const u32 r12 = base - 0x84;
                    u32 k, kk;
                    if (a5 == 2) {
                        k = 1;
                        kk = 1;
                    } else {
                        k = 2;
                        kk = 2;
                    }
                    for (;;) {
                        const u32 r13 = ((k - 2) & 0x260) + r12;
                        const u32 st = GB_FIELD(u32, e, static_cast<u32>(r13 + 0x9c));
                        const u32 so = r13 + 0x98;
                        u32* slot = reinterpret_cast<u32*>(e + so);
                        if (st == 3) {
                            *slot = col3;
                        } else if (st == 9) {
                            *slot = col9;
                        } else {
                            *slot = colDefault;
                            if (k == 2) {
                                u32 v44;
                                if (sub_1408896a0(e, side, 3) != 0 || sub_1408896a0(e, side, 0x19) != 0) {
                                    sub_14080a880(e, so, 0x6464ffff);
                                    v44 = 0x6464ff80;
                                } else {
                                    v44 = 0xffffff80;
                                }
                                if (sub_1408896a0(e, side, 0x1b) != 0) {
                                    sub_14080a880(e, so, 0xc167ffff);
                                    v44 = 0xc167ff80;
                                }
                                if (sub_1408896a0(e, side, 0x1c) != 0 || sub_1408896a0(e, side, 0x39) != 0) {
                                    sub_14080a880(e, so, 0x64ffffff);
                                    v44 = 0x64ffff80;
                                }
                                if (sub_1408896a0(e, side, 0xb) != 0 || sub_1408896a0(e, side, 0xc) != 0) {
                                    sub_14080a880(e, so, 0x64ff64ff);
                                    v44 = 0x64ff6480;
                                }
                                if (sub_1408896a0(e, side, 0xd) != 0) {
                                    sub_14080a880(e, so, 0xffff64ff);
                                    sub_14080a880(e, base, 0);
                                    v44 = 0xffff6480;
                                }
                                if (sub_1408896a0(e, side, 6) != 0) sub_14080a880(e, base, 0);
                                if (sub_1408896a0(e, side, 0x33) != 0) sub_14080a880(e, so, v44);
                            }
                        }
                        u32 a60 = r13 + 0x38;
                        if (GB_FIELD(i32, e, 4) == 0x2d) GB_FIELD(u32, e, static_cast<u32>(r13 + 0x84)) = 0;

                        void* rf = sub_140888790(&inner, GB_GP(const char, 0x140c49a32));  // "PetRenderer::Render"
                        u32 a64 = base + 0x45c;
                        u32 a5c = 0x2d9c;
                        u8 a57 = a4;
                        float ab0 = one;
                        FnCheck(rf);
                        FnInvoke<void>(rf, &a5c, &a60, &a64, &a57, &ab0);
                        if (kk == 1) break;
                        kk = 1;
                        k = 1;
                        if (a5 == 1) break;
                    }
                    base += 0x16c4;
                    if (side == 1) break;
                    side = 1;
                }
                gInner.armed = false;
                if (inner.manager != nullptr) inner.manager(&inner, &inner, 3);
            }
            node = GB_FIELD(u64, dq, 0x28);
            ++i;
            cur = GB_FIELD(u64, dq, 0x10);
        } while (i < DequeSize(dq));
    }

    gOuter.armed = false;
    if (outer.manager != nullptr) outer.manager(&outer, &outer, 3);
    gPair.armed = false;
    if (pair[1].manager != nullptr) pair[1].manager(&pair[1], &pair[1], 3);
    if (pair[0].manager != nullptr) pair[0].manager(&pair[0], &pair[0], 3);
    g68.armed = false;
    if (owned != nullptr) {
        sub_1401bdf50(owned);
        sub_140af1ff0(owned, 0x165f0);
    }
}

}  // namespace gt::avatar::b285

namespace gt::avatar {

using namespace gt::avatar::b285;

// 0x140415020
void* PetBattleRender(char* self, void* a2, void* a3, std::uint8_t a4, std::int32_t a5) {
    std::uint8_t capA4 = a4;  // [rsp+0x56]
    std::int32_t capA5 = a5;  // [rsp+0x58]
    if (GB_FIELD(std::uint8_t, self, 0xab0) != 0) {
        try {
            RenderBattles(self, a2, a3, a4, a5, &capA4, &capA5);
        } catch (const std::exception& e) {
            GB_FIELD(std::uint8_t, self, 0x1d0) = 1;
            sub_140b711fe(self, self + 0x10e8, GB_GP(const char, 0x140c49a46), &e);  // "Pet battle render"
            return self;
        }
    }
    GB_FIELD(std::uint8_t, self, 0x1d0) = 0;
    return self;
}

// ===========================================================================
// 0x1404158e0
// ===========================================================================
namespace {
struct CtxGuard {
    void* ctx;
    ~CtxGuard() { sub_14040d1e0(ctx); }
};
}  // namespace

// The message context lives at [rsp+0x1f0] in the original; CX(off) maps an
// original rsp offset to it.
#define CX(off) (ctx + ((off) - 0x1f0))
#define MSG() GB_FIELD(char*, a3, 0x38)
#define RD32(p) sub_14073e870(p)

std::uint32_t PetBattleMessage(void* a1, void* a2, char* a3, void* a4) {
    if (static_cast<u8>(*MSG() - 0x1b) > 1) return 0;
    alignas(16) char ctx[0x2f8];
    sub_14040d490(ctx, a1, a2, a4);
    CtxGuard cg{ctx};
    u32 esi;
    auto state = [&]() { return GB_FIELD(char*, ctx, 0); };
    auto notify = [&](char* pet) {
        if (FnSet(CX(0x338))) FnInvoke<void>(CX(0x338), pet);
    };
    auto call0 = [&](u32 off) -> void* {
        void* f = sub_140834080(CX(off));
        FnCheck(f);
        return FnInvoke<void*>(f);
    };
    auto findPet = [&](u32 id) -> char* {
        void* battle = call0(0x298);
        return sub_140833b40(battle, id, ctx);
    };

    char* m = MSG();
    if (*m == 0x1b) {
        // ---- message 27: player joined -----------------------------------
        esi = RD32(m + 4);
        if (esi == 0xffffffffu) {
            esi = 1;
            goto done;
        }
        {
            char* battle = static_cast<char*>(call0(0x2b8));
            char* pet;
            if (FnSet(CX(0x318))) {
                u32 tmp = esi;
                pet = FnInvoke<char*>(CX(0x318), battle, &tmp);
            } else {
                char* nd = GB_FIELD(char*, battle, 0x80);
                if (nd == nullptr) {
                    esi = 1;
                    goto done;
                }
                char* hdr = battle + 0x78;
                char* y = hdr;
                do {
                    char* l = GB_FIELD(char*, nd, 0x10);
                    char* r = GB_FIELD(char*, nd, 0x18);
                    if (static_cast<i32>(esi) > GB_FIELD(i32, nd, 0x20)) {
                        nd = r;
                    } else {
                        y = nd;
                        nd = l;
                    }
                } while (nd != nullptr);
                if (y == hdr || static_cast<i32>(esi) < GB_FIELD(i32, y, 0x20)) {
                    esi = 1;
                    goto done;
                }
                pet = GB_FIELD(char*, y, 0x28);
            }
            if (pet == nullptr) {
                esi = 1;
                goto done;
            }
            GB_FIELD(u8, pet, 0x55) = static_cast<u8>(RD32(MSG() + 0x2c));
            if (!FnSet(CX(0x338))) {
                GB_FIELD(u32, pet, 0x58) = 0;
            } else {
                FnInvoke<void>(CX(0x338), pet);
                const bool set = FnSet(CX(0x338));
                GB_FIELD(u32, pet, 0x58) = 0;
                if (set) FnInvoke<void>(CX(0x338), pet);
            }
            {
                char* client = static_cast<char*>(call0(0x2d8));
                if (client[4] != 0 && client[0xc] == 0) sub_1407cd190(client, CX(0x1f8));
            }
            GB_FIELD(u8, pet, 0x56) = 0xff;
            notify(pet);

            StrG s130;
            s130.s.p = s130.s.buf;
            s130.s.buf[0] = 0;
            s130.s.n = 0;
            s130.live = true;
            const u32 team = RD32(MSG() + 0x2c);
            if (static_cast<i32>(team) > 3) {
                char* me = static_cast<char*>(call0(0x2f8));
                StrG s1d0;
                if (me == pet) {
                    Lit(s1d0, GB_GP(const char, 0x140c49ac9));  // "You joined the game!"
                } else {
                    sub_140087fa0(&s1d0.s, GB_FIELD(char*, pet, 0x30), GB_FIELD(u64, pet, 0x38),
                                  GB_GP(const char, 0x140c49ade));  // " joined the game!"
                    s1d0.live = true;
                }
                MoveAssignInline(&s130.s, &s1d0.s);
                DisposeInline(s1d0);
            } else {
                StrG s150;
                sub_140833be0(&s150.s, static_cast<u8>(team));
                s150.live = true;
                char* me = static_cast<char*>(call0(0x2f8));
                if (me == pet) {
                    StrG s1b0;
                    sub_140085a30(&s1b0.s, GB_GP(const char, 0x140c49a95), &s150.s);  // "You joined the "
                    s1b0.live = true;
                    RawString* r = sub_140ad0ee0(&s1b0.s, GB_GP(const char, 0x140c49aa5));  // "!"
                    StrG s1d0;
                    Move(s1d0, r);
                    MoveAssignInline(&s130.s, &s1d0.s);
                    DisposeInline(s1d0);
                    Dispose(s1b0);
                } else {
                    StrG s170;
                    sub_140087fa0(&s170.s, GB_FIELD(char*, pet, 0x30), GB_FIELD(u64, pet, 0x38),
                                  GB_GP(const char, 0x140c49aa7));  // " joined the "
                    s170.live = true;
                    const char* tp = s150.s.p;
                    const u64 tn = s150.s.n;
                    if (0x7ffffffffffffffeull - s170.s.n < tn)
                        sub_140b99a30(GB_GP(const char, 0x140c49ab4));  // "basic_string::append"
                    RawString* r = sub_140ad2390(&s170.s, tp, tn);
                    StrG s190;
                    MoveConstructInline(s190, r);
                    RawString* r2 = sub_140ad0ee0(&s190.s, GB_GP(const char, 0x140c49aa5));  // "!"
                    StrG s1d0;
                    MoveConstructInline(s1d0, r2);
                    MoveAssignInline(&s130.s, &s1d0.s);
                    DisposeInline(s1d0);
                    Dispose(s190);
                    Dispose(s170);
                }
                DisposeInline(s150);
            }
            {
                void* f = sub_140834080(CX(0x3d8));
                FnCheck(f);
                FnInvoke<void>(f, &s130.s);
            }
            DisposeInline(s130);
        }
        esi = 1;
        goto done;
    }

    // ---- message 28: battle events ---------------------------------------
    {
        esi = 0;
        const u32 kind = RD32(m + 0x2c);
        if (kind > 7) goto done;
        {
            void* f = sub_140834080(CX(0x258));
            FnCheck(f);
            esi = FnInvoke<u32>(f);
        }
        if (static_cast<u8>(esi) == 0) {
            esi = 1;
            goto done;
        }

        if (kind == 0) {
            // battle header
            if (RD32(MSG() + 0x34) == 0) goto done;
            GB_FIELD(u8, state(), 4) = 1;
            if ((RD32(MSG() + 0xc) & 8) == 0)
                ThrowInvalidArgument(GB_GP(const char, 0x140c49af0));
            char* buf = GB_FIELD(char*, a3, 0x40);
            i64 len = GB_FIELD(char*, a3, 0x48) - buf;
            char* st = state();
            if (len <= 1) ThrowInvalidArgument(GB_GP(const char, 0x140c49b30));  // "Battle string prefix truncated"
            const u64 n = *reinterpret_cast<u16*>(buf);
            if (static_cast<u64>(len - 2) < n) ThrowInvalidArgument(GB_GP(const char, 0x140c49b4f));
            len -= static_cast<i64>(n);
            if (static_cast<u64>(len - 2) <= 4) ThrowInvalidArgument(GB_GP(const char, 0x140c49b4f));
            const u32 cnt4 = static_cast<u32>(*reinterpret_cast<u8*>(buf + n + 6)) * 4;
            if (static_cast<u64>(len - 7) < cnt4)
                ThrowInvalidArgument(GB_GP(const char, 0x140c49b67));  // "Battle scores truncated"
            sub_140ad1790(reinterpret_cast<RawString*>(st + 0x410), n, 0);
            memcpy(GB_FIELD(char*, st, 0x410), buf + 2, n);
            const u32 nn = static_cast<u16>(n);
            GB_FIELD(u32, st, 8) = RD32(GB_FIELD(char*, a3, 0x40) + static_cast<u32>(nn + 2));
            const u8 cnt = *reinterpret_cast<u8*>(GB_FIELD(char*, a3, 0x40) + static_cast<u32>(nn + 6));
            st[0xc] = static_cast<char>(cnt);
            if (cnt == 0) {
                if (st[4] != 0) sub_1407cd190(st, CX(0x1f8));
            } else {
                char* p = st + 0x10;
                char* end = st + 0x14 + 4 * static_cast<u64>(static_cast<u32>(cnt - 1));
                const std::uintptr_t bias = static_cast<std::uintptr_t>(0) - 9 - reinterpret_cast<std::uintptr_t>(st);
                do {
                    const char* src = reinterpret_cast<const char*>(
                        reinterpret_cast<std::uintptr_t>(GB_FIELD(char*, a3, 0x40)) +
                        reinterpret_cast<std::uintptr_t>(p) + n + bias);
                    u32 v;
                    std::memcpy(&v, src, 4);
                    p += 4;
                    std::memcpy(p - 4, &v, 4);
                } while (p != end);
            }
            u32 v = RD32(MSG() + 0x30);
            if ((v & 0x40) == 0) {
                void* f = sub_140834080(CX(0x3b8));
                StrG s;
                Lit(s, GB_GP(const char, 0x140c49970));  // "audio/mp3/battle_theme_loop.mp3"
                FnCheck(f);
                FnInvoke<void>(f, &s.s);
                Dispose(s);
                v = RD32(MSG() + 0x30);
            }
            GB_FIELD(u8, state(), 0x2c) = static_cast<u8>(static_cast<u8>(v) >> 7);
            goto done;
        }

        if (kind == 7) {
            // score update for the local pet
            const u32 id = RD32(MSG() + 4);
            char* pet = findPet(id);
            if (pet == nullptr) goto done;
            if (pet != call0(0x2f8)) goto done;
            void* f = sub_140834080(CX(0x498));
            FnCheck(f);
            const i32 oldv = FnInvoke<i32>(f, pet);
            const i32 newv = static_cast<i32>(RD32(MSG() + 0x30));
            f = sub_140834080(CX(0x4b8));
            u32 tmp = static_cast<u32>(newv);
            FnCheck(f);
            FnInvoke<void>(f, pet, &tmp);
            void* snd = sub_140834080(CX(0x418));
            StrG s;
            Lit(s, oldv > newv ? GB_GP(const char, 0x140c49a58)    // "audio/bleep_fail.wav"
                               : GB_GP(const char, 0x140c49a6d));  // "audio/getpoint.wav"
            const float half = GB_G(const float, 0x140c4b770);
            float y = GB_FIELD(float, pet, 0x84) * half;
            float x = half * GB_FIELD(float, pet, 0x80);
            y = y + GB_FIELD(float, pet, 0x7c);
            x = x + GB_FIELD(float, pet, 0x78);
            FnCheck(snd);
            FnInvoke<void>(snd, &x, &y, &s.s);
            Dispose(s);
            goto done;
        }

        char* st8 = state();  // r8
        if (st8[4] == 0) goto done;
        char* msg = MSG();  // rdi
        u32 score = RD32(msg + 0x30);  // [rsp+0x54]
        const i32 ebp = static_cast<i32>(score);
        const u32 id = RD32(msg + 4);  // r15d
        void* ctxp = ctx;              // [rsp+0x58]
        void* lam[2] = {&score, &ctxp};  // [rsp+0x60]

        if (kind == 2 || kind == 3) {
            if (kind == 2) {
                char* pet = findPet(id);
                if (pet == nullptr) goto done;
                GB_FIELD(u32, pet, 0x58) += score;
                notify(pet);
                if (!FnSet(CX(0x2d8))) ThrowLogicError(GB_GP(const char, 0x140c49b80));
                char* client = FnInvoke<char*>(CX(0x2d8));
                if (client[4] != 0 && client[0xc] == 0) sub_1407cd190(client, CX(0x1f8));
                if (GB_FIELD(u8, state(), 0x2c) == 0) {
                    StrG s1b0;
                    sub_14083d180(&s1b0.s, GB_FIELD(u8, pet, 0x55));
                    s1b0.live = true;
                    RawString* r = sub_140ad0f30(&s1b0.s, GB_FIELD(char*, pet, 0x30), GB_FIELD(u64, pet, 0x38));
                    StrG s1d0;
                    Move(s1d0, r);
                    sub_140834190(lam, &s1d0.s);
                    Dispose(s1d0);
                    Dispose(s1b0);
                }
            } else {
                const u32 off = RD32(msg + 0x14) * 4 + 0x10;
                const u32 val = static_cast<u32>(sub_1407cd0f0(st8, off)) + score;
                if (off > 0x40c) ThrowOutOfRange(GB_GP(const char, 0x140c49ba0));  // "Battle field span"
                st8[off] = static_cast<char>(val);
                st8[static_cast<u32>(off + 1)] = static_cast<char>(val >> 8);
                st8[static_cast<u32>(off + 2)] = static_cast<char>(val >> 16);
                st8[static_cast<u32>(off + 3)] = static_cast<char>(val >> 24);
                if (GB_FIELD(u8, state(), 0x2c) == 0) {
                    StrG s;
                    sub_140833be0(&s.s, RD32(MSG() + 0x14));
                    s.live = true;
                    sub_140834190(lam, &s.s);
                    Dispose(s);
                }
            }
            // common tail: point sound for the local pet
            char* me = static_cast<char*>(call0(0x2f8));
            if (me == nullptr) goto done;
            if (GB_FIELD(u8, me, 0x55) == 0xff) goto done;
            if (static_cast<i32>(RD32(MSG() + 0x30)) <= 0) goto done;
            StrG s;
            Lit(s, GB_GP(const char, 0x140c49a6d));  // "audio/getpoint.wav"
            sub_1408340e0(ctx, me, &s.s);
            Dispose(s);
            goto done;
        }

        if (kind == 4) {
            // flag picked up from a tile
            void* f = sub_140834080(CX(0x438));
            u32 tmp = score;
            FnCheck(f);
            char* obj = FnInvoke<char*>(f, &tmp);
            if (obj == nullptr) goto done;
            if (GB_FIELD(u16, obj, 0x14) != 0x656) goto done;
            if (GB_FIELD(u8, obj, 0xa0) == 0) goto done;
            f = sub_140834080(CX(0x458));
            FnCheck(f);
            const u32 team = FnInvoke<u32>(f, obj);
            char* pet = findPet(id);
            if (pet == nullptr) goto done;
            GB_FIELD(u8, pet, 0x56) = static_cast<u8>(team);
            notify(pet);
            f = sub_140834080(CX(0x478));
            tmp = 0x658;
            FnCheck(f);
            FnInvoke<void>(f, obj, &tmp);
            if (GB_FIELD(u8, state(), 0x2c) == 0) {
                if (team == 4) {
                    StrG s190;
                    Lit(s190, GB_GP(const char, 0x140c49bb2));  // "`b"
                    StrG s1b0;
                    Move(s1b0, sub_140ad0f30(&s190.s, GB_FIELD(char*, pet, 0x30), GB_FIELD(u64, pet, 0x38)));
                    StrG s1d0;
                    Move(s1d0, sub_140ad0ee0(&s1b0.s, GB_GP(const char, 0x140c49bb5)));  // " got the flag!``"
                    sub_140834000(ctxp, &s1d0.s);
                    Dispose(s1d0);
                    Dispose(s1b0);
                    Dispose(s190);
                } else {
                    StrG s150;
                    sub_140833be0(&s150.s, team);
                    s150.live = true;
                    StrG s0f0;
                    sub_14083d180(&s0f0.s, GB_FIELD(u8, pet, 0x55));
                    s0f0.live = true;
                    StrG s110;
                    Move(s110, sub_140ad0f30(&s0f0.s, GB_FIELD(char*, pet, 0x30), GB_FIELD(u64, pet, 0x38)));
                    StrG s130;
                    Move(s130, sub_140ad0ee0(&s110.s, GB_GP(const char, 0x140c49bc6)));  // "`` got the "
                    StrG s170;
                    sub_140077ea0(&s170.s, &s130.s, &s150.s);
                    s170.live = true;
                    StrG s1d0;
                    Move(s1d0, sub_140ad0ee0(&s170.s, GB_GP(const char, 0x140c49bd2)));  // " Flag!"
                    sub_140834000(ctxp, &s1d0.s);
                    Dispose(s1d0);
                    Dispose(s170);
                    Dispose(s130);
                    Dispose(s110);
                    Dispose(s0f0);
                    Dispose(s150);
                }
            }
            const u64 pos = sub_14079bf70(obj, GB_FIELD(u16, obj, 0));
            void* snd = sub_140834080(CX(0x418));
            StrG s;
            Lit(s, GB_GP(const char, 0x140c49bd9));  // "audio/balloon.wav"
            u32 px = static_cast<u32>(pos);
            u32 py = static_cast<u32>(pos >> 32);
            FnCheck(snd);
            FnInvoke<void>(snd, &px, &py, &s.s);
            Dispose(s);
            goto done;
        }

        if (kind == 5) {
            if (id == 0xffffffffu) {
                // flag returned (no carrier)
                if (st8[0x2c] != 0) goto done;
                if (ebp == 4) {
                    StrG s;
                    Lit(s, GB_GP(const char, 0x140c49beb));  // "The flag was returned!``"
                    sub_140834000(ctxp, &s.s);
                    Dispose(s);
                    goto done;
                }
                if (ebp > 3) goto done;
                StrG s190;
                sub_140833be0(&s190.s, static_cast<u32>(ebp));
                s190.live = true;
                RawString* r = sub_140ad1580(&s190.s, 0, GB_GP(const char, 0x140c49c04));  // "The "
                StrG s1b0;
                Move(s1b0, r);
                r = sub_140ad0ee0(&s1b0.s, GB_GP(const char, 0x140c49c09));  // " Flag was returned!"
                StrG s1d0;
                Move(s1d0, r);
                sub_140834000(ctxp, &s1d0.s);
                Dispose(s1d0);
                Dispose(s1b0);
                Dispose(s190);
                goto done;
            }
            char* pet = findPet(id);  // r13
            if (pet == nullptr) goto done;
            const u32 team = GB_FIELD(u8, pet, 0x55);  // r14d
            const char* name = GB_FIELD(char*, pet, 0x30);
            if (score == team) {
                if (score <= 4 && GB_FIELD(u8, state(), 0x2c) == 0) {
                    if (score == 4) {
                        StrG s190;
                        Lit(s190, GB_GP(const char, 0x140c49bb2));  // "`b"
                        StrG s1b0;
                        Move(s1b0, sub_140ad0f30(&s190.s, name, GB_FIELD(u64, pet, 0x38)));
                        StrG s1d0;
                        Move(s1d0, sub_140ad0ee0(&s1b0.s, GB_GP(const char, 0x140c49c1d)));  // " returned the flag!``"
                        sub_140834000(ctxp, &s1d0.s);
                        Dispose(s1d0);
                        Dispose(s1b0);
                        Dispose(s190);
                    } else {
                        StrG s150;
                        sub_140833be0(&s150.s, team);
                        s150.live = true;
                        StrG s0f0;
                        sub_14083d180(&s0f0.s, team);
                        s0f0.live = true;
                        StrG s110;
                        Move(s110, sub_140ad0f30(&s0f0.s, GB_FIELD(char*, pet, 0x30), GB_FIELD(u64, pet, 0x38)));
                        StrG s130;
                        Move(s130, sub_140ad0ee0(&s110.s, GB_GP(const char, 0x140c49c33)));  // "`` returned the "
                        StrG s170;
                        sub_140077ea0(&s170.s, &s130.s, &s150.s);
                        s170.live = true;
                        StrG s1d0;
                        Move(s1d0, sub_140ad0ee0(&s170.s, GB_GP(const char, 0x140c49bd2)));  // " Flag!"
                        sub_140834000(ctxp, &s1d0.s);
                        Dispose(s1d0);
                        Dispose(s170);
                        Dispose(s130);
                        Dispose(s110);
                        Dispose(s0f0);
                        Dispose(s150);
                    }
                }
            } else {
                if (GB_FIELD(u8, state(), 0x2c) == 0) {
                    if (static_cast<i32>(score) > 4) {
                        const u32 how = RD32(MSG() + 0x14);
                        StrG s70;
                        Lit(s70, how - 1 == 0 ? GB_GP(const char, 0x140c49a80)    // " captured "
                                              : GB_GP(const char, 0x140c49a8b));  // " dropped "
                        const u8 carrier = GB_FIELD(u8, pet, 0x56);
                        if (carrier == 4) {
                            StrG s170;
                            Lit(s170, GB_GP(const char, 0x140c49bb2));  // "`b"
                            StrG s190;
                            Move(s190, sub_140ad0f30(&s170.s, GB_FIELD(char*, pet, 0x30), GB_FIELD(u64, pet, 0x38)));
                            StrG s1b0;
                            Move(s1b0, sub_140ad0f30(&s190.s, s70.s.p, s70.s.n));
                            StrG s1d0;
                            Move(s1d0, sub_140ad0ee0(&s1b0.s, GB_GP(const char, 0x140c49c44)));  // "the flag!``"
                            sub_140834000(ctxp, &s1d0.s);
                            Dispose(s1d0);
                            Dispose(s1b0);
                            Dispose(s190);
                            Dispose(s170);
                        } else {
                            StrG s130;
                            sub_140833be0(&s130.s, carrier);
                            s130.live = true;
                            StrG s090;
                            sub_14083d180(&s090.s, team);
                            s090.live = true;
                            StrG s0b0;
                            Move(s0b0, sub_140ad0f30(&s090.s, GB_FIELD(char*, pet, 0x30), GB_FIELD(u64, pet, 0x38)));
                            StrG s0d0;
                            Move(s0d0, sub_140ad0ee0(&s0b0.s, GB_GP(const char, 0x140c49c50)));  // "``"
                            StrG s0f0;
                            Move(s0f0, sub_140ad0f30(&s0d0.s, s70.s.p, s70.s.n));
                            StrG s110;
                            Move(s110, sub_140ad0ee0(&s0f0.s, GB_GP(const char, 0x140c49c53)));  // "the "
                            StrG s150;
                            sub_140077ea0(&s150.s, &s110.s, &s130.s);
                            s150.live = true;
                            StrG s1d0;
                            Move(s1d0, sub_140ad0ee0(&s150.s, GB_GP(const char, 0x140c49bd2)));  // " Flag!"
                            sub_140834000(ctxp, &s1d0.s);
                            Dispose(s1d0);
                            Dispose(s150);
                            Dispose(s110);
                            Dispose(s0f0);
                            Dispose(s0d0);
                            Dispose(s0b0);
                            Dispose(s090);
                            Dispose(s130);
                        }
                        Dispose(s70);
                    } else if (score == 4) {
                        StrG s190;
                        Lit(s190, GB_GP(const char, 0x140c49bb2));  // "`b"
                        StrG s1b0;
                        Move(s1b0, sub_140ad0f30(&s190.s, GB_FIELD(char*, pet, 0x30), GB_FIELD(u64, pet, 0x38)));
                        StrG s1d0;
                        Move(s1d0, sub_140ad0ee0(&s1b0.s, GB_GP(const char, 0x140c49bb5)));  // " got the flag!``"
                        sub_140834000(ctxp, &s1d0.s);
                        Dispose(s1d0);
                        Dispose(s1b0);
                        Dispose(s190);
                    } else {
                        StrG s150;
                        sub_140833be0(&s150.s, score);
                        s150.live = true;
                        StrG s0f0;
                        sub_14083d180(&s0f0.s, team);
                        s0f0.live = true;
                        StrG s110;
                        Move(s110, sub_140ad0f30(&s0f0.s, GB_FIELD(char*, pet, 0x30), GB_FIELD(u64, pet, 0x38)));
                        StrG s130;
                        Move(s130, sub_140ad0ee0(&s110.s, GB_GP(const char, 0x140c49bc6)));  // "`` got the "
                        StrG s170;
                        sub_140077ea0(&s170.s, &s130.s, &s150.s);
                        s170.live = true;
                        StrG s1d0;
                        Move(s1d0, sub_140ad0ee0(&s170.s, GB_GP(const char, 0x140c49bd2)));  // " Flag!"
                        sub_140834000(ctxp, &s1d0.s);
                        Dispose(s1d0);
                        Dispose(s170);
                        Dispose(s130);
                        Dispose(s110);
                        Dispose(s0f0);
                        Dispose(s150);
                    }
                }
                GB_FIELD(u8, pet, 0x56) = static_cast<u8>(RD32(MSG() + 0x30));
                notify(pet);
            }
            if (RD32(MSG() + 0x30) == 0xff) goto done;
            StrG s;
            Lit(s, GB_GP(const char, 0x140c49bd9));  // "audio/balloon.wav"
            sub_1408340e0(ctx, pet, &s.s);
            Dispose(s);
            goto done;
        }

        if (kind == 1) {
            // battle ended: reset every pet
            void* battle = call0(0x298);
            for (u32 i = sub_1407ccd30(battle); i != 0; i = sub_1407cced0(battle)) {
                u32 tmp = i;
                FnCheck(CX(0x218));
                char* pet = FnInvoke<char*>(CX(0x218), &tmp);
                Store16(pet + 0x55, 0xffff);
                notify(pet);
            }
            GB_FIELD(u8, state(), 4) = 0;
            call0(0x358);
            call0(0x378);
            u32 b;
            {
                void* f = sub_140834080(CX(0x278));
                FnCheck(f);
                b = FnInvoke<u32>(f);
            }
            if (static_cast<u8>(b) == 0) goto done;
            call0(0x398);
            esi = b;
            goto done;
        }

        // kind 6: pet leaves the battle
        {
            const u32 id2 = RD32(msg + 4);
            char* pet = findPet(id2);
            if (pet == nullptr) goto done;
            Store16(pet + 0x55, 0xffff);
            notify(pet);
            char* st = state();
            if (st[4] != 0 && st[0xc] == 0) sub_1407cd190(st, CX(0x1f8));
        }
    }

done:
    return esi;
}

#undef CX
#undef MSG
#undef RD32

// ===========================================================================
// 0x140417dd0: std::function invoker -> PetBattleMessage
// ===========================================================================
std::uint32_t PetBattleMessageInvoker(void** functor, void* a2) {
    void** cl = static_cast<void**>(*functor);
    void* a1 = cl[0];
    alignas(16) RawStdFunction fn;
    fn.storage[1] = 0;
    fn.storage[0] = reinterpret_cast<std::uint64_t>(cl[2]);
    fn.manager = &sub_1404108d0;
    fn.invoker = reinterpret_cast<void*>(&sub_140411b50);
    FnGuard g{&fn};
    const std::uint32_t r = sub_1404158e0(a1, static_cast<char*>(cl[1]) + 0x1030, a2, &fn);
    g.armed = false;
    if (fn.manager != nullptr) fn.manager(&fn, &fn, 3);
    return r;
}

}  // namespace gt::avatar

GB_HOOK(0x140415020, gt::avatar::PetBattleRender)
GB_HOOK(0x1404158e0, gt::avatar::PetBattleMessage)
GB_HOOK(0x140417dd0, gt::avatar::PetBattleMessageInvoker)
