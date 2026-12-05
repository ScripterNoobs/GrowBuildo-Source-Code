// Batch gt-0335 (index 334): gt-app functions at 0x140529990 .. 0x1405309e0.
//
// Pre-conversion pass. Translated from text/chunks/140529990.asm (cross-checked
// against out/cache/text.dis and the LSDA call-site table of 0x14052dc70) and
// the ida-full Hex-Rays output.  The functions belong to the offline
// verification harness of App (VerifyLuaFlappy / VerifyFishingNetwork, names
// from the lambda typeinfo strings and the log formats): the hand-spot field
// snapshot guard (constructor 0x14052dc70 / restore 0x14052dac0), the Flappy
// fail / phase loggers, the button-press lambdas, a lambda-state deleter and
// the frame-counter lambdas.
//
// The three large functions of the batch (0x140529990, 0x14052ebd0,
// 0x1405309e0; "positive sp" with 64..140 Hex-Rays warnings) are left for a
// dedicated pass.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_334_types.hpp"

using gt::b334::ExcGuard;
using gt::b334::Float2;
using gt::b334::FnPair;
using gt::b334::FnPairGuard;
using gt::b334::HandSpotSnapshot;
using gt::b334::Opaque198;
using gt::b334::RawString;
using gt::b334::SizedDeleteGuard;
using gt::b334::StrDisposeGuard;

extern "C" {
// runtime (original instances)
void* sub_140af2030(std::uint64_t size);                              // operator new(size_t)
void* sub_140af2120(std::uint64_t size);                              // __cxa_allocate_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);  // __cxa_throw
void sub_140ac6080(void* exc, const char* what);                      // invalid_argument(const char*)
void sub_140ac61e0(void* exc);                                        // ~invalid_argument()
void* sub_140ad0ee0(RawString* s, const char* p);                     // string::append(const char*)
void sub_140ad27c0(RawString* dst, void* src);                        // string(string&&)
void sub_140077ce0(void* cb);                                         // _Sp_counted_base::_M_release_last_use_cold
// CRT imports (original import thunks); asm labels keep GCC from treating
// them as builtins.
float gb334_fmodf(float x, float y) __asm__("fmodf");
void* __acrt_iob_func(unsigned int index);
int gb334_fflush(void* stream) __asm__("fflush");
// original code
std::uint64_t sub_140529990(void* a, void* b, void* c, void* d, void* e);
std::uint64_t sub_1407907d0(void* owner);
std::uint64_t sub_14078ffa0(void* p, void* storage);
void sub_140790f70(void* owner);
std::uint32_t sub_1407ca770(void* storage, std::uint32_t key);
void sub_1407ca810(void* storage, std::uint32_t key, std::uint32_t bits);
void sub_14079c120(void* storage, std::int32_t a, std::uint32_t b, std::uint32_t c, FnPair* fns);
void sub_1407e6f80(void* storage, Opaque198* obj);
void sub_1401b2150(Opaque198* obj);
void sub_140527c10();
void sub_1400ed0b0(void* obj, float x, float y);
void sub_14006c750(void* obj, std::int32_t v);
void sub_14006c810(void* obj);
void sub_1405c0d60(const char* fmt, ...);
void sub_140305160(const char* fmt, ...);
bool sub_1402ad230(void* p);
void* sub_140008d50();
void sub_140075c40(RawString* s, const char* p, void* alloc);  // string(const char*)
bool sub_140076850(RawString* s, const char* p);               // string == const char*
void sub_1402ae530(void* p, float v);
void* sub_1402ade20(Float2* out, void* p, RawString* s);
void sub_140061ac0(void* obj, float x, float y);
void sub_14069b080(void* node);
void sub_1400111d0(void* app);
void sub_14052dac0(HandSpotSnapshot* s);
}

namespace gt::testharness {

namespace {

template <class T>
inline T& F(const void* base, std::int64_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(base) + off);
}

inline float B2F(std::uint32_t b) {
    float f;
    std::memcpy(&f, &b, 4);
    return f;
}

inline std::uint32_t F2B(float f) {
    std::uint32_t b;
    std::memcpy(&b, &f, 4);
    return b;
}

// Storage of the hand-spot fields: owner+0x1470, data at storage+0x1200 or
// the storage itself.
inline char* HsData(char* storage) {
    char* d = F<char*>(storage, 0x1200);
    return d != nullptr ? d : storage;
}

// throw std::invalid_argument("Hand-spot field bounds")
[[noreturn]] inline void ThrowHandSpotBounds() {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard g{exc, true};
        sub_140ac6080(exc, GB_GP(const char, 0x140c76f0a));
        g.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// x87 fprem loop of the inline fmodf(v, 360.0f) expansion; no C++ equivalent
// that keeps the original NaN-only library call.
inline float FpremBy360(float v) {
    float r;
    float d = GB_G(float, 0x140c7903c);  // 360.0f
    __asm__(
        "1:\n\t"
        "fprem\n\t"
        "fnstsw %%ax\n\t"
        "testb $4, %%ah\n\t"
        "jnz 1b\n\t"
        "fstp %%st(1)"
        : "=t"(r)
        : "0"(v), "u"(d)
        : "ax", "st(1)");
    return r;
}

// get(key) + d, wrapped into [0, 360) as emitted (fprem, NaN -> fmodf call
// whose result is discarded, negative -> +360).
inline std::uint32_t WrapAngle(char* storage, std::uint32_t key, double add) {
    float sum = B2F(sub_1407ca770(storage, key)) + static_cast<float>(add);
    float r = FpremBy360(sum);
    if (r != r) {
        gb334_fmodf(sum, GB_G(float, 0x140c7903c));
    } else if (0.0f > r) {
        r = r + GB_G(float, 0x140c7903c);
    }
    return F2B(r);
}

inline void AddFloat(char* storage, std::uint32_t key, double add) {
    float v = B2F(sub_1407ca770(storage, key)) + static_cast<float>(add);
    sub_1407ca810(storage, key, F2B(v));
}

// std::map<int, ...>::find on an rb-tree with header at hdr (root at hdr+8,
// key int at node+0x20).
inline char* MapFind(char* hdr, std::int32_t key) {
    char* x = F<char*>(hdr, 0x8);
    char* y = hdr;
    while (x != nullptr) {
        if (key > F<std::int32_t>(x, 0x20)) {
            x = F<char*>(x, 0x18);
        } else {
            y = x;
            x = F<char*>(x, 0x10);
        }
    }
    return y;
}

// Inline std::_Sp_counted_base::_M_release().
inline void SpRelease(char* cb) {
    if (__atomic_load_n(reinterpret_cast<std::uint64_t*>(cb + 8), __ATOMIC_ACQUIRE) == 0x100000001ull) {
        F<std::uint64_t>(cb, 8) = 0;
        GB_VCALL(void(void*), cb, 0x10)(cb);
        GB_VCALL(void(void*), cb, 0x18)(cb);
    } else if (__atomic_sub_fetch(reinterpret_cast<std::int32_t*>(cb + 8), 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(cb);
    }
}

// Lazily created App singleton (.refptr 0x140d04b70 -> 0x140dec030), then the
// frame counter of the active clock.
inline std::uint32_t AppFrameCounter() {
    char* app = static_cast<char*>(*GB_G(void**, 0x140d04b70));
    if (app == nullptr) {
        app = static_cast<char*>(sub_140af2030(0x115f0));
        {
            SizedDeleteGuard g{app, 0x115f0, true};
            sub_1400111d0(app);
            g.armed = false;
        }
        *GB_G(void**, 0x140d04b70) = app;
    }
    if (F<std::uint8_t>(app, 0x1e4) != 0) return F<std::uint32_t>(sub_140008d50(), 0x1cc);
    return F<std::uint32_t>(sub_140008d50(), 0x1d4);
}

// Hit test shared by the two button lambdas (0x14052e780 and 0x14052e7f0).
inline bool PressAt(void* const* ref, float x, float y) {
    std::uint64_t v = *static_cast<const std::uint64_t*>(ref[0]);
    if (v - GB_G(std::uint64_t, 0x140defd50) <= 0x95) return false;
    if (0.0f > x) return false;
    if (0.0f > y) return false;
    GB_G(std::uint64_t, 0x140defd58) = v;
    GB_G(std::uint8_t, 0x140defe44) = 1;
    GB_G(float, 0x140defe4c) = x;
    GB_G(float, 0x140defe50) = y;
    sub_140061ac0(ref[1], x, y);
    return true;
}

}  // namespace

// 0x14052d960: lambda invoker; when the tracked entity is current, looks up
// the entity's entry in both maps and forwards to 0x140529990.
void sub_14052d960(void* const* cap, void* arg) {
    char* c = static_cast<char*>(cap[0]);
    char* p = F<char*>(c, 0x8);
    if (F<std::uint8_t>(p, 0x18c) == 0) return;
    char* w = F<char*>(c, 0x0);
    char* v6 = F<char*>(w, 0x1900);
    if (v6 == nullptr) return;
    char* ref = F<char*>(c, 0x10);
    if (ref != F<char*>(v6, 0x120)) return;
    if (F<char*>(ref, 0x8) != F<char*>(v6, 0x128)) return;
    char* hdr1 = p + 0x148;
    char* e1;
    if (F<char*>(p, 0x150) == nullptr) {
        e1 = hdr1;
    } else {
        std::int32_t key = F<std::int32_t>(p, 0x188);
        char* y = MapFind(hdr1, key);
        if (y == hdr1) {
            e1 = hdr1;
        } else {
            e1 = key < F<std::int32_t>(y, 0x20) ? hdr1 : y;
        }
    }
    if (F<char*>(w, 0x1b20) == nullptr) return;
    char* hdr2 = w + 0x1b18;
    std::int32_t key2 = F<std::int32_t>(p, 0x188);
    char* e2 = MapFind(hdr2, key2);
    if (e2 == hdr2) return;
    if (key2 < F<std::int32_t>(e2, 0x20)) return;
    if (hdr1 == e1) return;
    if (F<std::uint8_t>(e1, 0xa0) == 0) return;
    sub_140529990(v6, F<void*>(e2, 0x28), e1 + 0x28, w + 0x1960, arg);
}

// 0x14052dac0: restore of the hand-spot snapshot (noexcept: the bounds throw
// ends in __cxa_call_terminate).
std::uint64_t HandSpotSnapshotRestore(HandSpotSnapshot* s) noexcept {
    const std::uint32_t* tbl = GB_GP(const std::uint32_t, 0x140c78e40);
    for (std::uint64_t i = 0; i != 18; ++i) {
        std::uint32_t off = tbl[i];
        std::uint32_t v = s->fields[i];
        char* st = F<char*>(s->owner, 0x1470);
        if (off > 0x11fc) ThrowHandSpotBounds();
        HsData(st)[off] = static_cast<char>(v);
        HsData(st)[static_cast<std::uint32_t>(off + 1)] = static_cast<char>(v >> 8);
        HsData(st)[static_cast<std::uint32_t>(off + 2)] = static_cast<char>(v >> 16);
        HsData(st)[static_cast<std::uint32_t>(off + 3)] = static_cast<char>(v >> 24);
    }
    HsData(F<char*>(s->owner, 0x1470))[0xe10] = static_cast<char>(s->b_e10);
    HsData(F<char*>(s->owner, 0x1470))[0xe24] = static_cast<char>(s->b_e24);
    HsData(F<char*>(s->owner, 0x1470))[0xe60] = static_cast<char>(s->b_e60);
    HsData(F<char*>(s->owner, 0x1470))[0xe61] = static_cast<char>(s->b_e61);
    sub_1407907d0(s->owner);
    return sub_14078ffa0(static_cast<char*>(s->owner) + 0x12e8, F<void*>(s->owner, 0x1470));
}

// 0x14052dc70: hand-spot snapshot guard constructor; applies the scenario
// deltas of `cfg` (fishing setup when cfg's name is "fishing").  Exceptions
// after the snapshot restore it and rethrow.
std::uint64_t HandSpotSnapshotInit(HandSpotSnapshot* s, void* owner, char* cfg, void* capture) {
    s->owner = owner;
    std::memset(reinterpret_cast<char*>(s) + 8, 0, 0x4c);
    sub_140790f70(owner);
    char* st = F<char*>(s->owner, 0x1470);
    char* d = F<char*>(st, 0x1200);
    const std::uint32_t* tbl = GB_GP(const std::uint32_t, 0x140c78e40);
    std::uint32_t off = 0xdfc;
    std::uint64_t i = 0;
    for (;;) {
        char* b = d != nullptr ? d : st;
        std::uint32_t v = static_cast<std::uint32_t>(static_cast<std::uint8_t>(b[off])) |
                          (static_cast<std::uint32_t>(static_cast<std::uint8_t>(b[static_cast<std::uint32_t>(off + 1)])) << 8) |
                          (static_cast<std::uint32_t>(static_cast<std::uint8_t>(b[static_cast<std::uint32_t>(off + 2)])) << 16) |
                          (static_cast<std::uint32_t>(static_cast<std::uint8_t>(b[static_cast<std::uint32_t>(off + 3)])) << 24);
        s->fields[i] = v;
        ++i;
        if (i == 18) break;
        off = tbl[i];
        if (off > 0x11fc) ThrowHandSpotBounds();
    }
    if (d == nullptr) d = st;
    s->b_e10 = F<std::uint8_t>(d, 0xe10);
    s->b_e24 = F<std::uint8_t>(d, 0xe24);
    s->b_e60 = F<std::uint8_t>(d, 0xe60);
    s->b_e61 = F<std::uint8_t>(d, 0xe61);
    try {
        if (F<std::uint64_t>(cfg, 0x48) == 7) {
            const char* name = F<const char*>(cfg, 0x40);
            if (F<std::uint32_t>(name, 0) == 0x68736966u && F<std::uint32_t>(name, 3) == 0x676e6968u) {
                std::uint32_t saved = sub_1407ca770(st, 0x111c);
                sub_1407ca810(st, 0x111c, 0);
                FnPair fns;
                fns.first.storage[0] = capture;
                fns.first.storage[1] = nullptr;
                fns.first.mgr = GB_G(gt::b334::FnManager, 0x140c79040);  // &sub_140527da0
                fns.first.inv = reinterpret_cast<void*>(&sub_140527c10);
                fns.second.storage[0] = nullptr;
                fns.second.storage[1] = nullptr;
                fns.second.mgr = nullptr;
                fns.second.inv = nullptr;
                FnPairGuard fg{&fns};
                sub_14079c120(st, 1, F<std::uint32_t>(cfg, 0x64), F<std::uint32_t>(cfg, 0x68), &fns);
                sub_1407ca810(st, 0xe54, 0);
                sub_1407ca810(st, 0xe44, 0);
                sub_1407ca810(st, 0xe4c, 0);
                std::uint64_t t = F<std::uint64_t>(cfg, 0x18);
                if (t > 0xea60) t = 0xea60;
                float secs = static_cast<float>(static_cast<std::int64_t>(t)) / GB_G(float, 0x140c79038);
                sub_1407ca810(st, 0xea8, F2B(secs));
                HsData(st)[0xe61] = 1;
                Opaque198 obj;
                std::memset(&obj, 0, sizeof(obj));
                struct ObjGuard {
                    Opaque198* o;
                    ~ObjGuard() { sub_1401b2150(o); }
                } og{&obj};
                sub_1407e6f80(st, &obj);
                sub_1407ca810(st, 0x111c, saved);
            }
        }
        sub_1407ca810(st, 0xe54, WrapAngle(st, 0xe54, F<double>(cfg, 0x80)));
        sub_1407ca810(st, 0xe58, WrapAngle(st, 0xe58, F<double>(cfg, 0x78)));
        AddFloat(st, 0xe3c, F<double>(cfg, 0x88));
        AddFloat(st, 0xe40, F<double>(cfg, 0x90));
        AddFloat(st, 0xdfc, F<double>(cfg, 0x98));
        AddFloat(st, 0xe00, F<double>(cfg, 0xa0));
        AddFloat(st, 0xe98, F<double>(cfg, 0x98));
        AddFloat(st, 0xe9c, F<double>(cfg, 0xa0));
        AddFloat(st, 0xe44, F<double>(cfg, 0xa8));
        AddFloat(st, 0xe4c, F<double>(cfg, 0xb0));
        std::int32_t sel = F<std::int32_t>(cfg, 0x70);
        if (sel >= 0) {
            HsData(st)[0xe60] = static_cast<char>(sel);
            sub_1407ca810(st, 0xee8, 0);
        }
        return sub_1407907d0(s->owner);
    } catch (...) {
        sub_14052dac0(s);
        throw;
    }
}

// 0x14052e460: App::VerifyLuaFlappy fail lambda (string const& reason).
int VerifyLuaFlappyFail(void* const* cap, const RawString* reason) {
    if (GB_G(std::uint8_t, 0x140defe44) != 0) {
        sub_1400ed0b0(cap[0], GB_G(float, 0x140defe4c), GB_G(float, 0x140defe50));
    }
    if (GB_G(std::uint8_t, 0x140defdac) != 0) {
        float y = static_cast<float>(*GB_G(const std::int32_t*, 0x140d099b0)) * GB_G(float, 0x140c79050);
        float x = static_cast<float>(*GB_G(const std::int32_t*, 0x140d099a0)) * GB_G(float, 0x140c79054);
        sub_1400ed0b0(cap[0], x, y);
        GB_G(std::uint8_t, 0x140defdac) = 0;
    }
    if (GB_G(std::uint8_t, 0x140defe47) != 0) sub_14006c750(cap[0], 0x1b);
    if (GB_G(std::uint8_t, 0x140defe48) != 0) sub_14006c810(cap[0]);
    sub_1405c0d60(GB_GP(const char, 0x140c76f60), GB_G(std::uint32_t, 0x140defd70), reason->ptr);
    char* o = static_cast<char*>(cap[0]);
    std::uint32_t active = 0;
    void** dlg = F<void**>(o, 0xbd30);
    if (dlg != nullptr && *dlg != nullptr) {
        active = static_cast<std::uint8_t>(F<std::uint8_t>(o, 0xbd70) ^ 1);
    }
    const char* dname = GB_GP(const char, 0x140c76f5b);  // "none"
    if (sub_1402ad230(o + 0xbb38)) dname = F<const char*>(o, 0xbf28);
    sub_140305160(GB_GP(const char, 0x140c76f88), F<std::uint32_t>(o, 0xe08),
                  static_cast<std::uint32_t>(F<std::uint8_t>(o, 0xedbc)), F<std::int32_t>(o, 0xedb8),
                  F<std::uint64_t>(o, 0xed98), F<const char*>(o, 0xec78), dname, active);
    if (F<char*>(o, 0xed80) != nullptr) {
        char* hdr = o + 0xed78;
        std::int32_t key = F<std::int32_t>(o, 0xedb8);
        char* n = MapFind(hdr, key);
        if (hdr != n && F<std::int32_t>(n, 0x20) <= key) {
            sub_140305160(GB_GP(const char, 0x140c76fe8), static_cast<double>(F<float>(n, 0x50)),
                          static_cast<double>(F<float>(n, 0x54)), static_cast<double>(F<float>(n, 0xfc)),
                          GB_G(std::uint32_t, 0x140defd74));
        }
    }
    std::uint32_t samples = GB_G(std::uint32_t, 0x140defdb4);
    double mean = 0.0;
    if (samples != 0) {
        mean = GB_G(double, 0x140defdc8) / static_cast<double>(static_cast<std::uint64_t>(samples));
    }
    sub_140305160(GB_GP(const char, 0x140c77018), samples, mean, GB_G(double, 0x140defdd0),
                  GB_G(std::uint32_t, 0x140defdb0), GB_G(std::uint32_t, 0x140defdb8),
                  GB_G(std::uint32_t, 0x140defdbc), GB_G(std::uint32_t, 0x140defdc0),
                  static_cast<std::uint32_t>(GB_G(std::uint8_t, 0x140defdfc)));
    return gb334_fflush(__acrt_iob_func(1));
}

// 0x14052e720: App::VerifyLuaFlappy phase logger.
int VerifyLuaFlappyPhase(void* const* cap, const RawString* state, const std::uint32_t* score, char* world,
                         std::uint32_t phase) {
    GB_G(std::uint32_t, 0x140defd70) = phase;
    GB_G(void*, 0x140defd48) = cap[0];
    sub_140305160(GB_GP(const char, 0x140c770b8), phase, state->ptr, *score, F<const char*>(world, 0x48));
    return gb334_fflush(__acrt_iob_func(1));
}

// 0x14052e780: press lambda (float x, float y).
std::uint32_t VerifyPressAt(void* const* cap, float x, float y) { return PressAt(cap, x, y) ? 1u : 0u; }

// 0x14052e7f0: App::VerifyLuaFlappy button lambda (const char* button).
std::uint32_t VerifyLuaFlappyButton(void* const* cap, const char* button) {
    char* o = static_cast<char*>(cap[0]);
    void** dlg = F<void**>(o, 0xbd30);
    if (dlg == nullptr || *dlg == nullptr) return 0;
    std::uint32_t res = F<std::uint8_t>(o, 0xbd70);
    if (res != 0) return 0;
    char* clk = static_cast<char*>(sub_140008d50());
    std::uint32_t now;
    if (F<std::uint8_t>(sub_140008d50(), 0x1e4) != 0) {
        now = F<std::uint32_t>(clk, 0x1cc);
    } else {
        now = F<std::uint32_t>(clk, 0x1d4);
    }
    if (now - F<std::uint32_t>(o, 0xbfb0) < F<std::uint32_t>(o, 0xbfbc)) return res;
    char alloc;
    bool v;
    {
        RawString s1;
        sub_140075c40(&s1, button, &alloc);
        bool armed = true;
        struct G1 {
            RawString* s;
            bool* armed;
            ~G1() {
                if (*armed) sub_140acf650(s);
            }
        } g1{&s1, &armed};
        if (s1.len == 5 && F<std::uint32_t>(s1.ptr, 0) == 0x7661656cu && s1.ptr[4] == 'e') {
            v = true;
        } else {
            RawString s2;
            sub_140075c40(&s2, button, &alloc);
            {
                StrDisposeGuard g2{&s2};
                v = sub_140076850(&s2, GB_GP(const char, 0x140c770ed));  // "restart"
            }
        }
        armed = false;
        if (s1.ptr != s1.buf) sub_140af1ff0(s1.ptr, s1.cap + 1);
    }
    o = static_cast<char*>(cap[0]);
    std::uint32_t phase = F<std::uint32_t>(o, 0xbfb4);
    if (GB_G(std::uint32_t, 0x140defdec) != phase || GB_G(std::uint8_t, 0x140defdf0) != static_cast<std::uint8_t>(v)) {
        GB_G(std::uint32_t, 0x140defdec) = phase;
        GB_G(std::uint8_t, 0x140defdf0) = static_cast<std::uint8_t>(v);
        float a = 0.0f;
        if (v) a = GB_G(float, 0x140c78f6c);
        sub_1402ae530(F<void*>(o, 0xbd78), a);
        return res;
    }
    Float2 pos;
    {
        RawString s3;
        sub_140075c40(&s3, GB_GP(const char, 0x140c770f5), &alloc);  // "_button_"
        StrDisposeGuard g3{&s3};
        RawString s4;
        sub_140ad27c0(&s4, sub_140ad0ee0(&s3, button));
        StrDisposeGuard g4{&s4};
        sub_1402ade20(&pos, o + 0xbb38, &s4);
    }
    if (PressAt(static_cast<void* const*>(cap[1]), pos.x, pos.y)) res = 1;
    return res;
}

// 0x14052eae0: deleter of a heap-stored lambda state (0x68 bytes): two
// shared_ptr control blocks and an rb-tree.
void LambdaStateDelete(void* self) {
    char* p = F<char*>(self, 0x10);
    if (p == nullptr) return;
    sub_14069b080(F<void*>(p, 0x30));
    char* cb = F<char*>(p, 0x18);
    if (cb != nullptr) SpRelease(cb);
    cb = F<char*>(p, 0x8);
    if (cb != nullptr) SpRelease(cb);
    sub_140af1ff0(p, 0x68);
}

// 0x1405308c0 / 0x140530950: frame-counter lambdas (identical bodies).
std::uint32_t FrameCounterA() { return AppFrameCounter(); }
std::uint32_t FrameCounterB() { return AppFrameCounter(); }

}  // namespace gt::testharness

GB_HOOK(0x14052d960, gt::testharness::sub_14052d960)
GB_HOOK(0x14052dac0, gt::testharness::HandSpotSnapshotRestore)
GB_HOOK(0x14052dc70, gt::testharness::HandSpotSnapshotInit)
GB_HOOK(0x14052e460, gt::testharness::VerifyLuaFlappyFail)
GB_HOOK(0x14052e720, gt::testharness::VerifyLuaFlappyPhase)
GB_HOOK(0x14052e780, gt::testharness::VerifyPressAt)
GB_HOOK(0x14052e7f0, gt::testharness::VerifyLuaFlappyButton)
GB_HOOK(0x14052eae0, gt::testharness::LambdaStateDelete)
GB_HOOK(0x1405308c0, gt::testharness::FrameCounterA)
GB_HOOK(0x140530950, gt::testharness::FrameCounterB)
