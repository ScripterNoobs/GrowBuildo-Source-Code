// gt-0418 (batch index 417): 0x1406a9bd0 .. 0x1406ab6ce.
//
// Particle model (test/verification harness):
//   0x1406a9bd0  throw if the model busy byte is set
//   0x1406a9c30  std::_Rb_tree<..., 0x40-byte node>::_M_erase
//   0x1406a9de0  burst: emit `count` particles at (x, y) on one emitter
//   0x1406aa0a0  emit a single particle at (x, y) on one emitter
//   0x1406aa320  erase one emitter by key + name
//   0x1406aa4c0  erase every emitter matching name + tag
//   0x1406aa640  erase every emitter matching name
//   0x1406aa7c0  number of emitters (iterated)
//   0x1406aa860  statistics snapshot
//   0x1406aa960  collect draw records of all visible emitters (stable-sorted)
//   0x1406ab2e0  std::_Rb_tree<u64, emitter>::_M_erase
//   0x1406ab3a0  advance the simulation clock
//
// Translated from the disassembly (out/cache/text.dis) with the ida-full
// Hex-Rays output as a guide.  The busy byte at model+0x90 is a guard: on
// reentry std::logic_error is thrown without touching the byte; once set,
// every cleanup pad of the guarded body resets it.  Exception objects are
// freed when their constructor throws.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_417_types.hpp"

using namespace gt::testharness::b417;

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2120(std::uint64_t size);                              // __cxa_allocate_exception
void sub_140af2410(void* exc);                                        // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);  // __cxa_throw
void* sub_140af2030(std::uint64_t size);                              // operator new(size_t)
void* sub_140af20a0(std::uint64_t size, const void* nothrow);         // operator new(size_t, nothrow_t const&)
void sub_140af1ff0(void* p, std::uint64_t size);                      // operator delete(void*, size_t)
u8* sub_140aec260(u8* node);                                          // _Rb_tree_increment
u8* sub_140aec890(u8* node, u8* header);                              // _Rb_tree_rebalance_for_erase
void sub_140aa5ba0(void* self, const char* msg);                      // std::logic_error(const char*)
void sub_140aa5e20(void* self);                                       // ~logic_error
void sub_140ac6080(void* self, const char* msg);                      // std::invalid_argument(const char*), typeinfo *0x140d06aa0
void sub_140ac61e0(void* self);                                       // ~invalid_argument
[[noreturn]] void sub_140b99a30(const char* msg);                     // std::__throw_length_error

// original code
void sub_1406a9c30(u8* node);                                         // _Rb_tree<0x40 node>::_M_erase
void sub_1406ab2e0(u8* node);                                         // _Rb_tree<emitter>::_M_erase
u8 sub_1406a75f0(u8* model, u8* emitter, double x, double y, i32 flag);  // spawn one particle
void sub_1406a84d0(u8* model, u8* emitter, double step, const ParticleParams* params);  // step emitter
void sub_1406a5a50(u8** first, u8** last, u8** buf);                  // __merge_sort_with_buffer
void sub_1406a6120(u8** first, u8** middle, u8** last, i64 len1, i64 len2, u8** buf);  // __merge_adaptive
void sub_1406a7500(u8** first, u8** last, u8** buf, i64 buf_len);     // __stable_sort_adaptive_resize
void sub_1406a69e0(u8** first, u8** last);                            // __inplace_stable_sort
}

namespace {

template <class T>
inline T& F(const void* p, std::uintptr_t off) {
    return GB_FIELD(T, p, off);
}

// CRT imports called through their original thunks (no builtin expansion).
inline int Memcmp(const void* a, const void* b, std::size_t n) {
    return GB_FNP(int(const void*, const void*, std::size_t), 0x1409e1468)(a, b, n);
}
inline void* Memcpy(void* d, const void* s, std::size_t n) {
    return GB_FNP(void*(void*, const void*, std::size_t), 0x1409e1470)(d, s, n);
}
inline long Lround(double x) {
    return GB_FNP(long(double), 0x1409e1540)(x);
}

constexpr double kDblMax = 1.7976931348623157e308;  // 0x140c998e0
constexpr double kBound = 1048576.0;                // 0x140c99928 / -0x140c99930
constexpr u64 kRecMax = 0x1745d1745d1745dull;       // max_size of vector<0x58>
constexpr u64 kPtrMax = 0x0fffffffffffffffull;      // max_size of vector<void*>

// Frees an allocated exception if its constructor throws (cleanup pad).
struct ExcFreeGuard {
    void* e;
    ~ExcFreeGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

// Resets the model busy byte (cleanup pads and normal exit).
struct BusyReset {
    u8* m;
    ~BusyReset() { F<u8>(m, 0x90) = 0; }
};

[[noreturn]] void ThrowNotReentrant() {
    void* ex = sub_140af2120(0x10);
    ExcFreeGuard g{ex};
    sub_140aa5ba0(ex, GB_GP(const char, 0x140c98dd0));  // "particle model is not reentrant"
    g.e = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

[[noreturn]] void ThrowInvalidArg(const char* msg) {
    void* ex = sub_140af2120(0x10);
    ExcFreeGuard g{ex};
    sub_140ac6080(ex, msg);
    g.e = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// !(|v| <= DBL_MAX) || v < -2^20 || v > 2^20   (ucomisd/jb, comisd/ja, comisd/ja)
inline bool OutOfBounds(double v) {
    double a = __builtin_fabs(v);
    return !(a <= kDblMax) || v < -kBound || v > kBound;
}

// lower_bound(key) on the emitter map + exact name match; nullptr if absent.
u8* FindEmitter(u8* m, const RawStr* name, u64 key) {
    u8* hdr = m + 0x8;
    u8* x = F<u8*>(m, 0x10);
    if (x == nullptr) return nullptr;
    u8* y = hdr;
    do {
        if (F<u64>(x, 0x20) < key) {
            x = F<u8*>(x, 0x18);
        } else {
            y = x;
            x = F<u8*>(x, 0x10);
        }
    } while (x != nullptr);
    if (y == hdr) return nullptr;
    if (key < F<u64>(y, 0x20)) return nullptr;
    u64 len = F<u64>(y, 0x48);
    if (len != name->len) return nullptr;
    if (len != 0 && Memcmp(F<char*>(y, 0x40), name->ptr, len) != 0) return nullptr;
    return y;
}

// Emitter gate shared by the burst/emit paths.
bool EmitterReady(u8* m, u8* node) {
    if (F<u32>(node, 0x114) == 0) return true;
    u8** p = F<u8**>(m, 0x30);
    if (p == nullptr) return false;
    u8* o = *p;
    if (F<u64>(o, 0x0) == 0) return false;
    if (F<u8>(o, 0x18) == 0) return false;
    if (F<u64>(o, 0x80) == 0) return false;
    return true;
}

// Destroy the emitter value of a 0x200-byte map node and free the node.
void DestroyEmitterNode(u8* n) {
    u8* x = F<u8*>(n, 0x1e0);
    while (x != nullptr) {
        sub_1406a9c30(F<u8*>(x, 0x18));
        u8* l = F<u8*>(x, 0x10);
        sub_140af1ff0(x, 0x40);
        x = l;
    }
    u8* b = F<u8*>(n, 0x1a8);
    if (b != nullptr) sub_140af1ff0(b, static_cast<u64>(F<u8*>(n, 0x1b8) - b));
    b = F<u8*>(n, 0x190);
    if (b != nullptr) sub_140af1ff0(b, static_cast<u64>(F<u8*>(n, 0x1a0) - b));
    char* s = F<char*>(n, 0x40);
    if (s != reinterpret_cast<char*>(n + 0x50)) sub_140af1ff0(s, F<u64>(n, 0x50) + 1);
    sub_140af1ff0(n, 0x200);
}

bool NameMatches(u8* node, const RawStr* name) {
    u64 len = F<u64>(node, 0x48);
    if (len != name->len) return false;
    if (len != 0 && Memcmp(F<char*>(node, 0x40), name->ptr, len) != 0) return false;
    return true;
}

// Inline ceil as emitted by GCC (|x| < 2^52 -> truncate, +1 if below, keep sign).
inline double CeilInline(double x) {
    if (!(4503599627370496.0 > __builtin_fabs(x))) return x;
    double t = static_cast<double>(static_cast<i64>(x));
    if (!(x <= t)) t += 1.0;
    u64 tb = __builtin_bit_cast(u64, t);
    u64 xb = __builtin_bit_cast(u64, x);
    return __builtin_bit_cast(double, tb | (xb & 0x8000000000000000ull));
}

// Frees the vector<void*> of 0x1406aa960 (cleanup pad 0x1406ab23a and normal exit).
struct PtrVecGuard {
    u8*** begin;
    u8*** cap;
    ~PtrVecGuard() {
        if (*begin != nullptr)
            sub_140af1ff0(*begin, static_cast<u64>(reinterpret_cast<u8*>(*cap) - reinterpret_cast<u8*>(*begin)));
    }
};

// Frees the result vector of 0x1406aa960 (cleanup pad 0x1406ab265).
struct ResultGuard {
    RawVec* v;
    ~ResultGuard() {
        if (v != nullptr && v->begin != nullptr) sub_140af1ff0(v->begin, static_cast<u64>(v->cap - v->begin));
    }
};

inline void WriteRec(u8* d, u64 owner, double v08, double v10, double v18, double v20, double lerp,
                     double v30, double v38, double v40, u32 color, u32 v4c, u8 v50, u8 v51) {
    auto* r = reinterpret_cast<ParticleDrawRec*>(d);
    r->owner = owner;
    r->v08 = v08;
    r->v10 = v10;
    r->v18 = v18;
    r->v20 = v20;
    r->lerp28 = lerp;
    r->v30 = v30;
    r->v38 = v38;
    r->v40 = v40;
    r->color = color;
    r->v4c = v4c;
    r->v50 = v50;
    r->v51 = v51;
}

}  // namespace

namespace gt::testharness {

// 0x1406a9bd0
void ParticleModel_CheckNotBusy(u8 busy) {
    if (busy != 0) ThrowNotReentrant();
}

// 0x1406a9c30: std::_Rb_tree<..., 0x40-byte node>::_M_erase
void ParticleModel_EraseSubtree40(u8* x) {
    while (x != nullptr) {
        sub_1406a9c30(F<u8*>(x, 0x18));
        u8* l = F<u8*>(x, 0x10);
        sub_140af1ff0(x, 0x40);
        x = l;
    }
}

// 0x1406a9de0
u32 ParticleModel_Burst(u8** holder, const RawStr* name, u64 key, double x, double y, i32 count) {
    u8* m = *holder;
    if (F<u8>(m, 0x90) != 0) ThrowNotReentrant();
    F<u8>(m, 0x90) = 1;
    BusyReset br{m};
    if (OutOfBounds(x)) ThrowInvalidArg(GB_GP(const char, 0x140c98df0));  // "particle burst X exceeds bounds"
    if (OutOfBounds(y)) ThrowInvalidArg(GB_GP(const char, 0x140c98e10));  // "particle burst Y exceeds bounds"
    if (static_cast<u32>(count - 1) > 0x1ffu)
        ThrowInvalidArg(GB_GP(const char, 0x140c98e30));  // "particle burst count must be 1..512"
    u8* node = FindEmitter(m, name, key);
    if (node == nullptr || !EmitterReady(m, node)) return 0;
    u8* em = node + 0x28;
    i32 i = 0;
    u32 spawned = 0;
    do {
        u8 r = sub_1406a75f0(m, em, x, y, 0);
        ++i;
        spawned += r;
    } while (count != i);
    return spawned;
}

// 0x1406aa0a0
u32 ParticleModel_Emit(u8** holder, const RawStr* name, u64 key, double x, double y) {
    u8* m = *holder;
    if (F<u8>(m, 0x90) != 0) ThrowNotReentrant();
    F<u8>(m, 0x90) = 1;
    BusyReset br{m};
    if (OutOfBounds(x)) ThrowInvalidArg(GB_GP(const char, 0x140c98df0));
    if (OutOfBounds(y)) ThrowInvalidArg(GB_GP(const char, 0x140c98e10));
    u8* node = FindEmitter(m, name, key);
    if (node == nullptr || !EmitterReady(m, node)) return 0;
    return sub_1406a75f0(m, node + 0x28, x, y, 0);
}

// 0x1406aa320
u32 ParticleModel_EraseEmitter(u8** holder, const RawStr* name, u64 key) {
    u8* m = *holder;
    u8 busy = F<u8>(m, 0x90);
    if (busy != 0) ThrowNotReentrant();
    u8* node = FindEmitter(m, name, key);
    if (node == nullptr) return busy;
    u8* n = sub_140aec890(node, m + 0x8);
    DestroyEmitterNode(n);
    F<u64>(m, 0x28) -= 1;
    return 1;
}

// 0x1406aa4c0
void ParticleModel_EraseByNameTag(u8** holder, const RawStr* name, u64 tag) {
    u8* m = *holder;
    if (F<u8>(m, 0x90) != 0) ThrowNotReentrant();
    u8* x = F<u8*>(m, 0x18);
    u8* hdr = m + 0x8;
    while (x != hdr) {
        if (NameMatches(x, name) && F<u64>(x, 0x30) == tag) {
            u8* next = sub_140aec260(x);
            u8* n = sub_140aec890(x, hdr);
            DestroyEmitterNode(n);
            F<u64>(m, 0x28) -= 1;
            m = *holder;
            hdr = m + 0x8;
            x = next;
            continue;
        }
        x = sub_140aec260(x);
    }
}

// 0x1406aa640
void ParticleModel_EraseByName(u8** holder, const RawStr* name) {
    u8* m = *holder;
    if (F<u8>(m, 0x90) != 0) ThrowNotReentrant();
    u8* x = F<u8*>(m, 0x18);
    u8* hdr = m + 0x8;
    while (x != hdr) {
        if (NameMatches(x, name)) {
            u8* next = sub_140aec260(x);
            u8* n = sub_140aec890(x, hdr);
            DestroyEmitterNode(n);
            F<u64>(m, 0x28) -= 1;
            m = *holder;
            hdr = m + 0x8;
            x = next;
            continue;
        }
        x = sub_140aec260(x);
    }
}

// 0x1406aa7c0
u64 ParticleModel_CountEmitters(u8** holder) {
    u8* m = *holder;
    if (F<u8>(m, 0x90) != 0) ThrowNotReentrant();
    u8* x = F<u8*>(m, 0x18);
    u8* hdr = m + 0x8;
    u64 n = 0;
    while (hdr != x) {
        x = sub_140aec260(x);
        ++n;
    }
    return n;
}

// 0x1406aa860
ParticleStats* ParticleModel_GetStats(ParticleStats* out, u8** holder) {
    u8* m = *holder;
    if (F<u8>(m, 0x90) != 0) ThrowNotReentrant();
    u8* o = reinterpret_cast<u8*>(out);
    F<u64>(o, 0x08) = 0;
    __builtin_memcpy(o + 0x10, m + 0x60, 16);
    F<u64>(o, 0x00) = F<u64>(m, 0x28);
    __builtin_memcpy(o + 0x20, m + 0x70, 16);
    F<u64>(o, 0x10) = 0;
    __builtin_memcpy(o + 0x30, m + 0x80, 16);
    u8* hdr = m + 0x8;
    u8* x = F<u8*>(m, 0x18);
    if (hdr != x) {
        u64 counters = 0;
        u64 particles = 0;
        do {
            i64 bytes = F<i64>(x, 0x198) - F<i64>(x, 0x190);
            particles += static_cast<u64>(bytes >> 5) * 0xcccccccccccccccdull;
            F<u64>(o, 0x08) = particles;
            counters += F<u32>(x, 0xf0);
            F<u64>(o, 0x10) = counters;
            x = sub_140aec260(x);
        } while (hdr != x);
    }
    return out;
}

// 0x1406aa960
RawVec* ParticleModel_CollectDrawRecords(RawVec* out, u8** holder) {
    u8* m = *holder;
    if (F<u8>(m, 0x90) != 0) ThrowNotReentrant();
    u64 reserve = F<u64>(m, 0x28);
    if ((reserve >> 60) != 0) sub_140b99a30(GB_GP(const char, 0x140c98e54));  // "vector::reserve"

    u8** pb = nullptr;
    u8** pe = nullptr;
    u8** pcap = nullptr;
    if (reserve != 0) {
        pb = static_cast<u8**>(sub_140af2030(reserve * 8));
        pe = pb;
        pcap = reinterpret_cast<u8**>(reinterpret_cast<u8*>(pb) + reserve * 8);
    }
    PtrVecGuard pg{&pb, &pcap};
    u8* hdr = m + 0x8;
    u64 total = 0;
    for (u8* n = F<u8*>(m, 0x18); n != hdr; n = sub_140aec260(n)) {
        if (F<u8>(n, 0xf9) == 0) continue;
        u8* e = n + 0x28;
        if (pcap == pe) {
            i64 bytes = reinterpret_cast<u8*>(pcap) - reinterpret_cast<u8*>(pb);
            i64 cnt = bytes >> 3;
            if (static_cast<u64>(cnt) == kPtrMax)
                sub_140b99a30(GB_GP(const char, 0x140c98b20));  // "vector::_M_realloc_append"
            u64 len = static_cast<u64>(cnt) + static_cast<u64>(cnt != 0 ? cnt : 1);
            if (len > kPtrMax) len = kPtrMax;
            u64 nbytes = len << 3;
            u8* nw = static_cast<u8*>(sub_140af2030(nbytes));
            *reinterpret_cast<u8**>(nw + bytes) = e;
            if (bytes != 0) Memcpy(nw, pb, static_cast<std::size_t>(bytes));
            pe = reinterpret_cast<u8**>(nw + bytes + 8);
            if (pb != nullptr)
                sub_140af1ff0(pb, static_cast<u64>(reinterpret_cast<u8*>(pcap) - reinterpret_cast<u8*>(pb)));
            pb = reinterpret_cast<u8**>(nw);
            pcap = reinterpret_cast<u8**>(nw + nbytes);
        } else {
            *pe = e;
            ++pe;
        }
        i64 pbytes = F<i64>(n, 0x198) - F<i64>(n, 0x190);
        total += static_cast<u64>(pbytes >> 5) * 0xcccccccccccccccdull;
    }

    // std::stable_sort(pb, pe, comp) with its _Temporary_buffer.
    if (pb != pe) {
        i64 bytes = reinterpret_cast<u8*>(pe) - reinterpret_cast<u8*>(pb);
        i64 cnt = bytes >> 3;
        i64 requested = (cnt + 1) / 2;
        u8** buf = nullptr;
        i64 got = 0;
        char nothrow_tag;
        if (bytes > 0) {
            i64 len = requested;
            for (;;) {
                buf = static_cast<u8**>(sub_140af20a0(static_cast<u64>(len) * 8, &nothrow_tag));
                if (buf != nullptr) {
                    got = len;
                    break;
                }
                if (len == 1) break;
                len = (len + 1) >> 1;
            }
        }
        if (got == requested) {
            u8** middle = reinterpret_cast<u8**>(reinterpret_cast<u8*>(pb) + got * 8);
            i64 len2 = (reinterpret_cast<u8*>(pe) - reinterpret_cast<u8*>(middle)) >> 3;
            sub_1406a5a50(pb, middle, buf);
            sub_1406a5a50(middle, pe, buf);
            sub_1406a6120(pb, middle, pe, got, len2, buf);
        } else if (buf == nullptr) {
            sub_1406a69e0(pb, pe);
        } else {
            sub_1406a7500(pb, pe, buf, got);
        }
        sub_140af1ff0(buf, static_cast<u64>(got) * 8);
    }

    out->cap = nullptr;
    out->begin = nullptr;
    out->end = nullptr;
    ResultGuard rg{out};
    if (total > kRecMax) sub_140b99a30(GB_GP(const char, 0x140c98e54));  // "vector::reserve"
    if (total != 0) {
        u64 sz = total * 0x58;
        u8* a = static_cast<u8*>(sub_140af2030(sz));
        out->begin = a;
        out->end = a;
        out->cap = a + sz;
    }

    const i32* shifts = GB_GP(const i32, 0x140c99830);      // {24, 16, 8, 0}
    const i32* shifts_end = GB_GP(const i32, 0x140c99840);
    for (u8** it = pb; it != pe; ++it) {
        u8* e = *it;
        u8* p = F<u8*>(e, 0x168);
        u8* pend = F<u8*>(e, 0x170);
        for (; p != pend; p += 0xa0) {
            double ka = 1000.0 * F<double>(p, 0x88);
            double t = ka / static_cast<double>(static_cast<i64>(F<u32>(p, 0x0)));
            t = t < 1.0 ? t : 1.0;
            double fade = 1.0;
            u32 d4 = F<u32>(p, 0x4);
            if (d4 != 0) {
                double f = ka / static_cast<double>(static_cast<i64>(d4));
                fade = f < 1.0 ? f : 1.0;
            }
            double a30 = F<double>(p, 0x30);
            double inv = 1.0 - t;
            double lerp = (F<double>(p, 0x38) - a30) * t + a30;
            double v30 = F<double>(p, 0x40);
            double v38 = F<double>(p, 0x48);
            u32 c1 = F<u32>(p, 0x5c);
            u64 owner = F<u64>(e, 0x0);
            double v08 = F<double>(p, 0x68);
            double v10 = F<double>(p, 0x70);
            u32 c0 = F<u32>(p, 0x58);
            double v18 = F<double>(p, 0x78);
            double v20 = F<double>(p, 0x80);
            double v40 = F<double>(p, 0x50);
            u32 color = 0;
            for (const i32* s = shifts; s != shifts_end; ++s) {
                u32 sh = static_cast<u32>(*s);
                double v = static_cast<double>(static_cast<i32>(static_cast<u8>(c0 >> (sh & 31)))) * inv;
                v = v + static_cast<double>(static_cast<i32>(static_cast<u8>(c1 >> (sh & 31)))) * t;
                if (sh == 0) {
                    color |= static_cast<u32>(Lround(v * fade));
                } else {
                    color |= static_cast<u32>(Lround(v)) << (sh & 31);
                }
            }
            u32 v4c = F<u32>(p, 0x60);
            u8 v50 = F<u8>(p, 0x64);
            u8 v51 = F<u8>(p, 0x90);
            if (out->end != out->cap) {
                WriteRec(out->end, owner, v08, v10, v18, v20, lerp, v30, v38, v40, color, v4c, v50, v51);
                out->end += 0x58;
            } else {
                u8* ob = out->begin;
                u8* oend = out->end;
                i64 bytes = oend - ob;
                u64 n = static_cast<u64>(bytes >> 3) * 0x2e8ba2e8ba2e8ba3ull;
                if (n == kRecMax) sub_140b99a30(GB_GP(const char, 0x140c98b20));  // "vector::_M_realloc_append"
                u64 len = n + (n != 0 ? n : 1);
                if (len > kRecMax) len = kRecMax;
                u64 nbytes = len * 0x58;
                u8* nw = static_cast<u8*>(sub_140af2030(nbytes));
                WriteRec(nw + bytes, owner, v08, v10, v18, v20, lerp, v30, v38, v40, color, v4c, v50, v51);
                u8* d = nw;
                for (u8* s = ob; s != oend; s += 0x58, d += 0x58) __builtin_memcpy(d, s, 0x58);
                u8* nend = nw + bytes + 0x58;
                if (ob != nullptr) sub_140af1ff0(ob, static_cast<u64>(out->cap - ob));
                out->begin = nw;
                out->end = nend;
                out->cap = nw + nbytes;
            }
        }
    }
    rg.v = nullptr;
    return out;
}

// 0x1406ab2e0: std::_Rb_tree<u64, emitter>::_M_erase
void ParticleModel_EraseEmitterTree(u8* x) {
    while (x != nullptr) {
        sub_1406ab2e0(F<u8*>(x, 0x18));
        u8* l = F<u8*>(x, 0x10);
        DestroyEmitterNode(x);
        x = l;
    }
}

// 0x1406ab3a0
void ParticleModel_Advance(u8** holder, i64 world, u64 clock) {
    u8* m = *holder;
    if (F<u8>(m, 0x90) != 0) ThrowNotReentrant();
    F<u8>(m, 0x90) = 1;
    BusyReset br{m};
    if ((world | static_cast<i64>(clock)) < 0)
        ThrowInvalidArg(GB_GP(const char, 0x140c98e68));  // "particle world/clock exceeds signed range"
    if (F<i64>(m, 0x40) != world) {
        sub_1406ab2e0(F<u8*>(m, 0x10));
        F<u8*>(m, 0x10) = nullptr;
        F<u8*>(m, 0x18) = m + 0x8;
        F<u8*>(m, 0x20) = m + 0x8;
        F<u64>(m, 0x28) = 0;
    } else {
        u64 prev = F<u64>(m, 0x48);
        if (clock < prev) ThrowInvalidArg(GB_GP(const char, 0x140c98e98));  // "particle clock moved backwards"
        u64 delta = clock - prev;
        if (delta > 100) F<u64>(m, 0x88) += 1;
        if (delta > 100) delta = 100;
        double dt = static_cast<double>(static_cast<i64>(delta)) / 1000.0;
        double steps_d = CeilInline(60.0 * dt);
        i32 steps = static_cast<i32>(static_cast<i64>(steps_d));
        if (steps != 0) {
            ParticleParams params;
            u8** pp = F<u8**>(m, 0x30);
            if (pp != nullptr) {
                __builtin_memcpy(&params, *pp + 0x18, sizeof(params));
            } else {
                __builtin_memset(&params, 0, sizeof(params));
                F<double>(&params, 0x38) = 1.0;
            }
            u8* hdr = m + 0x8;
            i32 i = 0;
            for (;;) {
                u8* x = F<u8*>(m, 0x18);
                if (x == hdr) break;
                double step = dt / static_cast<double>(static_cast<i64>(static_cast<u32>(steps)));
                do {
                    sub_1406a84d0(m, x + 0x28, step, &params);
                    x = sub_140aec260(x);
                } while (x != hdr);
                ++i;
                if (i == steps) break;
            }
        }
    }
    F<i64>(m, 0x40) = world;
    F<u64>(m, 0x48) = clock;
}

}  // namespace gt::testharness

GB_HOOK(0x1406a9bd0, gt::testharness::ParticleModel_CheckNotBusy)
GB_HOOK(0x1406a9c30, gt::testharness::ParticleModel_EraseSubtree40)
GB_HOOK(0x1406a9de0, gt::testharness::ParticleModel_Burst)
GB_HOOK(0x1406aa0a0, gt::testharness::ParticleModel_Emit)
GB_HOOK(0x1406aa320, gt::testharness::ParticleModel_EraseEmitter)
GB_HOOK(0x1406aa4c0, gt::testharness::ParticleModel_EraseByNameTag)
GB_HOOK(0x1406aa640, gt::testharness::ParticleModel_EraseByName)
GB_HOOK(0x1406aa7c0, gt::testharness::ParticleModel_CountEmitters)
GB_HOOK(0x1406aa860, gt::testharness::ParticleModel_GetStats)
GB_HOOK(0x1406aa960, gt::testharness::ParticleModel_CollectDrawRecords)
GB_HOOK(0x1406ab2e0, gt::testharness::ParticleModel_EraseEmitterTree)
GB_HOOK(0x1406ab3a0, gt::testharness::ParticleModel_Advance)
