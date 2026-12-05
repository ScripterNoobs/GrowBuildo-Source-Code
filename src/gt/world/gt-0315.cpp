// Batch gt-0315 (index 314): gt-app functions 0x1404b4510..0x1404b5c57.
//
// Mostly std::shared_ptr / std::function machinery around the native Lua
// scene bindings (typeinfo names "gt::BindClientLuaSceneNative(
// std::shared_ptr<gt::ClientLuaScene> const&, NativeConnectMenu&,
// std::function<float()>)::{lambda(gt::ClientLuaAudioSpec const&)#1}" and
// "...{lambda(unsigned long long, gt::ClientLuaAudioSpec const&)#1}"):
//   * _Sp_counted_ptr_inplace<pimpl, ...>::_M_destroy (delete this, 0x18)
//     and _M_dispose of two pimpl objects (0x58 and 0x1c8 bytes),
//   * the heap functor managers of the two audio lambdas,
//   * the audio lambda invokers (audio manager singleton 0x14030d300,
//     vtable slots +0x20/+0x88/+0x90/+0xa0, nullsub 0x14018f810),
//   * a tile accessor (tile vector stride 0xf8), a "check or throw
//     runtime_error" helper, a "native particle scene is not reentrant"
//     guard, the "draw "/"solid " command collector (vector<string> +
//     vector<bool>), a vector<uint8_t>(n) constructor and the terrain
//     factory ("terrain revision exhausted").
//
// Translated from text/chunks/1404aa7d0.asm and out/cache/text.dis
// (authoritative), cross-checked with the ida-full Hex-Rays output.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_314_types.hpp"

using gt::b314::AudioRequest;
using gt::b314::BitVector;
using gt::b314::Blob28;
using gt::b314::FnManager;
using gt::b314::FnRaw;
using gt::b314::SharedPtrRaw;
using gt::b314::SsoString;
using gt::b314::TerrainDesc;

extern "C" {
// imports (thunks)
int memcmp(const void* a, const void* b, std::size_t n);
void* memmove(void* d, const void* s, std::size_t n);
void* memset(void* d, int c, std::size_t n);
void* memcpy(void* d, const void* s, std::size_t n);
void SDL_LockAudioDevice(std::uint32_t dev);
void SDL_UnlockAudioDevice(std::uint32_t dev);

// runtime (bound to the original instances)
void sub_140af1ff0(void* p, std::uint64_t size);                      // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);                              // operator new(size_t)
void* sub_140af2120(std::uint64_t size);                              // __cxa_allocate_exception
void sub_140af2410(void* exc);                                        // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);  // __cxa_throw
void sub_140abd5c0(void* exc, const char* what);                      // std::runtime_error(const char*)
void sub_140abd840(void* exc);                                        // ~runtime_error
void sub_140aa5ba0(void* exc, const char* what);                      // std::logic_error(const char*)
void sub_140aa5e20(void* exc);                                        // ~logic_error
void sub_140ac2970(void* exc, const char* what);                      // exception ctor (typeinfo 0x140ba6b48)
void sub_140ac2ad0(void* exc);                                        // its destructor
[[noreturn]] void sub_140b99a30(const char* what);                    // std::__throw_length_error
void sub_140ad2440(SsoString* dst, const SsoString* src);             // string::_M_assign
void sub_140acf650(SsoString* s);                                     // string::_M_dispose
void sub_1400057b0(void* ctrl);                                       // _Sp_counted_base::_M_release

// original code
void sub_14069b500(void* node);                                       // _Rb_tree::_M_erase
void sub_1406a34f0(void* p);
void sub_1406a3210(void* node);                                       // _Rb_tree::_M_erase
void sub_1406a2e20(void* node);                                       // _Rb_tree::_M_erase
void* sub_14030d300();                                                // audio manager singleton
void* sub_140008d50();                                                // app singleton
std::uint64_t sub_1405c20c0(const SsoString* s);
void sub_1400883a0(SsoString* s, const char* data, std::uint64_t len);  // string construct
void sub_14008a470(void* vec, const SsoString* s);                    // vector<string>::_M_realloc_append
SsoString* sub_14030a6a0(SsoString* out);
SsoString* sub_1407926c0(SsoString* out, const void* spec, AudioRequest* req);
void sub_14000dda0(AudioRequest* req);                                // AudioRequest destructor
void sub_1406a37b0(void* terrain, std::uint64_t n);
void* sub_1406a3b40(void* terrain, TerrainDesc* desc);
}

namespace gt::world {

namespace {

constexpr std::uint64_t kNullsub = 0x14018f810;

using FnF = float (*)(void* fn);
using VSetF = void (*)(void* am, std::uint64_t id, float v);
using VHas = std::uint64_t (*)(void* am, std::uint64_t id);
using VPlay = std::uint64_t (*)(void* am, SsoString* name, std::uint32_t flag, std::uint64_t z,
                                std::int32_t a5, std::int32_t a6);

inline void* Slot(void* obj, std::uint64_t off) {
    return *reinterpret_cast<void* const*>(*static_cast<char* const*>(obj) + off);
}
inline bool IsVa(const void* p, std::uint64_t va) { return GB_RUNTIME_TO_VA(p) == va; }

inline void DisposeInline(SsoString* s) {
    if (s->data != s->local) sub_140af1ff0(s->data, s->capacity + 1);
}

struct ExcGuard {
    void* exc;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(exc);
    }
};

}  // namespace

// 0x1404b4510 / 0x1404b4520 / 0x1404b4530 / 0x1404b4540:
// _Sp_counted_ptr_inplace<...>::_M_destroy -> operator delete(this, 0x18).
void SpInplace18_Destroy_4510(void* self) { sub_140af1ff0(self, 0x18); }
void SpInplace18_Destroy_4520(void* self) { sub_140af1ff0(self, 0x18); }
void SpInplace18_Destroy_4530(void* self) { sub_140af1ff0(self, 0x18); }
void SpInplace18_Destroy_4540(void* self) { sub_140af1ff0(self, 0x18); }

// 0x1404b4550: _M_dispose of a 0x58-byte pimpl at self+0x10: vector of
// 0x70-byte elements (std::string at +8) at +0x30, a std::map (root +0x10,
// node 0x98 with std::string at +0x40) and the object itself.
void SpInplace_Dispose_4550(char* self) {
    char* o = *reinterpret_cast<char**>(self + 0x10);
    if (o == nullptr) return;
    char* end = GB_FIELD(char*, o, 0x38);
    char* it = GB_FIELD(char*, o, 0x30);
    if (end != it) {
        do {
            char* data = GB_FIELD(char*, it, 0x08);
            if (data != it + 0x18) sub_140af1ff0(data, GB_FIELD(std::uint64_t, it, 0x18) + 1);
            it += 0x70;
        } while (end != it);
        it = GB_FIELD(char*, o, 0x30);
    }
    if (it != nullptr) sub_140af1ff0(it, static_cast<std::uint64_t>(GB_FIELD(char*, o, 0x40) - it));
    char* node = GB_FIELD(char*, o, 0x10);
    while (node != nullptr) {
        char* cur = node;
        sub_14069b500(GB_FIELD(void*, node, 0x18));
        char* data = GB_FIELD(char*, cur, 0x40);
        node = GB_FIELD(char*, node, 0x10);
        if (data != cur + 0x50) sub_140af1ff0(data, GB_FIELD(std::uint64_t, cur, 0x50) + 1);
        sub_140af1ff0(cur, 0x98);
    }
    sub_140af1ff0(o, 0x58);
}

// 0x1404b4620: tile accessor lambda. Copies four tile fields of the tile at
// (*x, *y) into out when the world (captured, byte +0x11bc) is ready.
std::uint64_t TileFieldsAt(char* const* functor, const std::uint32_t* px, const std::uint32_t* py,
                           char* out) {
    char* w = *functor;
    std::uint8_t ready = GB_FIELD(std::uint8_t, w, 0x11bc);
    if (ready == 0) return 0;
    std::uint32_t y = *py;
    std::uint32_t x = *px;
    if (static_cast<std::int32_t>(y | x) < 0) return 0;
    std::uint32_t width = GB_FIELD(std::uint32_t, w, 0x1068);
    if (x >= width) return 0;
    if (y >= GB_FIELD(std::uint32_t, w, 0x106c)) return 0;
    std::uint64_t idx = static_cast<std::uint64_t>(y) * width + x;
    char* begin = GB_FIELD(char*, w, 0x1098);
    std::uint64_t count =
        static_cast<std::uint64_t>((GB_FIELD(char*, w, 0x10a0) - begin) >> 3) * 0xef7bdef7bdef7bdfull;
    if (idx >= count) return 0;
    char* t = begin + idx * 0xf8;
    GB_FIELD(std::uint32_t, out, 0x0) = GB_FIELD(std::uint16_t, t, 0x14);
    GB_FIELD(std::uint32_t, out, 0x4) = GB_FIELD(std::uint32_t, t, 0xc8);
    GB_FIELD(std::uint32_t, out, 0x8) = GB_FIELD(std::uint16_t, t, 0x1a);
    GB_FIELD(std::uint8_t, out, 0xc) = GB_FIELD(std::uint8_t, t, 0xcc);
    return ready;
}

namespace {
// Unwind cleanup of a freshly allocated functor during clone.
struct NodeGuard {
    char* node;
    std::uint64_t fn_off;
    std::uint64_t size;
    ~NodeGuard() {
        if (node == nullptr) return;
        FnRaw* f = reinterpret_cast<FnRaw*>(node + fn_off);
        if (f->manager != nullptr) f->manager(f, f, 3);
        sub_140af1ff0(node, size);
    }
};
}  // namespace

// 0x1404b46c0: manager of lambda(gt::ClientLuaAudioSpec const&)#1
// (heap functor 0x28: captured pointer + std::function<float()>).
bool AudioSpecLambda_Manager(void** dest, void* const* src, int op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140c67e18);
        return false;
    }
    switch (op) {
        case 1:
            *dest = *src;
            break;
        case 2: {
            char* s = static_cast<char*>(*src);
            char* node = static_cast<char*>(sub_140af2030(0x28));
            GB_FIELD(std::uint64_t, node, 0x18) = 0;
            GB_FIELD(std::uint64_t, node, 0x20) = 0;
            GB_FIELD(std::uint64_t, node, 0x00) = GB_FIELD(std::uint64_t, s, 0x00);
            GB_FIELD(std::uint64_t, node, 0x08) = 0;
            GB_FIELD(std::uint64_t, node, 0x10) = 0;
            FnManager m = GB_FIELD(FnManager, s, 0x18);
            if (m != nullptr) {
                NodeGuard g{node, 0x08, 0x28};
                m(node + 0x08, s + 0x08, 2);
                g.node = nullptr;
                GB_FIELD(std::uint64_t, node, 0x18) = GB_FIELD(std::uint64_t, s, 0x18);
                GB_FIELD(std::uint64_t, node, 0x20) = GB_FIELD(std::uint64_t, s, 0x20);
            }
            *dest = node;
            break;
        }
        case 3: {
            char* p = static_cast<char*>(*dest);
            if (p != nullptr) {
                FnManager m = GB_FIELD(FnManager, p, 0x18);
                if (m != nullptr) m(p + 0x08, p + 0x08, 3);
                sub_140af1ff0(p, 0x28);
            }
            break;
        }
        default:
            break;
    }
    return false;
}

// 0x1404b4800: manager of lambda(unsigned long long, gt::ClientLuaAudioSpec
// const&)#1 (heap functor 0x20: std::function<float()>).
bool AudioIdSpecLambda_Manager(void** dest, void* const* src, int op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140c67de8);
        return false;
    }
    switch (op) {
        case 1:
            *dest = *src;
            break;
        case 2: {
            char* s = static_cast<char*>(*src);
            char* node = static_cast<char*>(sub_140af2030(0x20));
            GB_FIELD(std::uint64_t, node, 0x10) = 0;
            GB_FIELD(std::uint64_t, node, 0x18) = 0;
            GB_FIELD(std::uint64_t, node, 0x00) = 0;
            GB_FIELD(std::uint64_t, node, 0x08) = 0;
            FnManager m = GB_FIELD(FnManager, s, 0x10);
            if (m != nullptr) {
                NodeGuard g{node, 0x00, 0x20};
                m(node, s, 2);
                g.node = nullptr;
                GB_FIELD(std::uint64_t, node, 0x10) = GB_FIELD(std::uint64_t, s, 0x10);
                GB_FIELD(std::uint64_t, node, 0x18) = GB_FIELD(std::uint64_t, s, 0x18);
            }
            *dest = node;
            break;
        }
        case 3: {
            char* p = static_cast<char*>(*dest);
            if (p != nullptr) {
                FnManager m = GB_FIELD(FnManager, p, 0x10);
                if (m != nullptr) m(p, p, 3);
                sub_140af1ff0(p, 0x20);
            }
            break;
        }
        default:
            break;
    }
    return false;
}

// 0x1404b4920: counts the check, throws std::runtime_error(msg) when !ok.
void CheckOrThrowRuntimeError(bool ok, const char* msg) {
    GB_G(std::int32_t, 0x140defd00) += 1;
    if (ok) return;
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard g{exc, true};
        sub_140abd5c0(exc, msg);
        g.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

// 0x1404b4990: _M_dispose of a 0x1c8-byte pimpl at self+0x10.
void SpInplace_Dispose_4990(char* self) {
    sub_1406a34f0(self + 0x10);
    char* o = *reinterpret_cast<char**>(self + 0x10);
    if (o == nullptr) return;
    char* node = GB_FIELD(char*, o, 0x1a0);
    while (node != nullptr) {
        char* cur = node;
        sub_1406a3210(GB_FIELD(void*, node, 0x18));
        char* data = GB_FIELD(char*, cur, 0x40);
        node = GB_FIELD(char*, node, 0x10);
        if (data != cur + 0x50) sub_140af1ff0(data, GB_FIELD(std::uint64_t, cur, 0x50) + 1);
        sub_140af1ff0(cur, 0x88);
    }
    node = GB_FIELD(char*, o, 0x170);
    while (node != nullptr) {
        char* cur = node;
        sub_1406a2e20(GB_FIELD(void*, node, 0x18));
        char* data = GB_FIELD(char*, cur, 0x60);
        node = GB_FIELD(char*, node, 0x10);
        if (data != cur + 0x70) sub_140af1ff0(data, GB_FIELD(std::uint64_t, cur, 0x70) + 1);
        data = GB_FIELD(char*, cur, 0x28);
        if (data != cur + 0x38) sub_140af1ff0(data, GB_FIELD(std::uint64_t, cur, 0x38) + 1);
        sub_140af1ff0(cur, 0x98);
    }
    void** p = GB_FIELD(void**, o, 0x138);
    while (p != nullptr) {
        void** cur = p;
        p = static_cast<void**>(*p);
        sub_140af1ff0(cur, 0x10);
    }
    char* buckets = GB_FIELD(char*, o, 0x128);
    if (buckets != o + 0x158) sub_140af1ff0(buckets, GB_FIELD(std::uint64_t, o, 0x130) * 8);
    char* v = GB_FIELD(char*, o, 0x110);
    if (v != nullptr) sub_140af1ff0(v, static_cast<std::uint64_t>(GB_FIELD(char*, o, 0x120) - v));
    static constexpr std::uint64_t kFns[5] = {0xf0, 0xd0, 0xb0, 0x90, 0x70};
    for (std::uint64_t off : kFns) {
        FnRaw* f = reinterpret_cast<FnRaw*>(o + off);
        if (f->manager != nullptr) f->manager(f, f, 3);
    }
    sub_140af1ff0(o, 0x1c8);
}

// 0x1404b4b80: invoker of lambda(unsigned long long, ClientLuaAudioSpec
// const&)#1: sets volume (spec +0x20 times the captured float function)
// and the second value (spec +0x28) of sound `id` on the audio manager.
void AudioIdSpecLambda_Invoke(FnRaw* const* functor, const std::uint64_t* pid, const char* spec) {
    std::uint64_t id = *pid;
    FnRaw* fn = *functor;
    void* am = sub_14030d300();
    float v = static_cast<float>(GB_FIELD(double, spec, 0x20));
    void* set_a0 = Slot(am, 0xa0);
    if (fn->manager != nullptr) {
        float r = reinterpret_cast<FnF>(fn->invoker)(fn);
        v = v * r;
    }
    if (!IsVa(set_a0, kNullsub)) reinterpret_cast<VSetF>(set_a0)(am, id, v);
    void* am2 = sub_14030d300();
    void* set_88 = Slot(am2, 0x88);
    if (IsVa(set_88, kNullsub)) return;
    reinterpret_cast<VSetF>(set_88)(am2, id, static_cast<float>(GB_FIELD(double, spec, 0x28)));
}

// 0x1404b4c20: invoker of the inner lambda(std::string const&)#1.
std::uint64_t AudioNameLambda_Invoke(const void* /*functor*/, const SsoString* name) {
    return sub_1405c20c0(name);
}

// 0x1404b4c30: "is sound id playing" lambda (audio manager slot +0x90; the
// default implementation 0x14030c570 is inlined: SDL-locked linear search of
// the 0x28-byte entry vector at +0xf0).
std::uint64_t AudioIsPlaying_Invoke(const void* /*functor*/, const std::uint64_t* pid) {
    std::uint64_t id = *pid;
    char* am = static_cast<char*>(sub_14030d300());
    void* fn = Slot(am, 0x90);
    if (IsVa(fn, 0x14030c570)) {
        if (GB_FIELD(std::uint32_t, am, 0xb8) == 0) return 0;
        SDL_LockAudioDevice(GB_FIELD(std::uint32_t, am, 0xb8));
        char* end = GB_FIELD(char*, am, 0xf8);
        char* it = GB_FIELD(char*, am, 0xf0);
        while (it != end && id != GB_FIELD(std::uint64_t, it, 0)) it += 0x28;
        bool found = end != it;
        SDL_UnlockAudioDevice(GB_FIELD(std::uint32_t, am, 0xb8));
        return found;
    }
    if (IsVa(fn, 0x1400014b0)) return 0;
    return reinterpret_cast<VHas>(fn)(am, id);
}

// 0x1404b4d50: returns the 0x28-byte block at +0x10 of the held object;
// throws std::logic_error("native particle scene is not reentrant") while
// its busy byte +0x39 is set.
Blob28* ParticleSceneState(Blob28* result, char* const* holder) {
    char* o = *holder;
    if (GB_FIELD(std::uint8_t, o, 0x39) != 0) {
        void* exc = sub_140af2120(0x10);
        {
            ExcGuard g{exc, true};
            sub_140aa5ba0(exc, GB_GP(const char, 0x140c66260));
            g.armed = false;
        }
        sub_140af2760(exc, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
    }
    const Blob28* src = reinterpret_cast<const Blob28*>(o + 0x10);
    result->q[0] = src->q[0];
    result->q[1] = src->q[1];
    result->q[2] = src->q[2];
    result->q[3] = src->q[3];
    result->q[4] = src->q[4];
    return result;
}

namespace {
struct BitIt {
    std::uint32_t* p;
    std::uint32_t off;
};
inline void BitInc(BitIt& i) {
    if (i.off == 31) {
        i.off = 0;
        ++i.p;
    } else {
        ++i.off;
    }
}
inline void BitSet(const BitIt& i, bool v) {
    std::uint32_t m = 1u << i.off;
    *i.p = v ? (*i.p | m) : (*i.p & ~m);
}
inline bool BitGet(const BitIt& i) { return (*i.p & (1u << i.off)) != 0; }
}  // namespace

// 0x1404b4dd0: command collector lambda(std::string const&): appends the
// line to the captured vector<string>; for lines starting with "draw " or
// "solid " also appends app byte +0x9f0 to the captured vector<bool>.
void CommandCollector_Invoke(void* const* functor, const SsoString* line) {
    char* vec = static_cast<char*>(functor[0]);
    SsoString* fin = GB_FIELD(SsoString*, vec, 0x08);
    if (fin == GB_FIELD(SsoString*, vec, 0x10)) {
        sub_14008a470(vec, line);
    } else {
        fin->data = fin->local;
        sub_1400883a0(fin, line->data, line->length);
        GB_FIELD(char*, vec, 0x08) += 0x20;
    }
    std::uint64_t size = line->length;
    if (size == 0) return;
    const char* data = line->data;
    std::uint64_t n = size <= 5 ? size : 5;
    int r = memcmp(data, GB_GP(const char, 0x140c66287), n);
    if (!(r == 0 && static_cast<std::uint32_t>(n) == 5)) {
        std::uint64_t m = size > 6 ? 6 : size;
        int r2 = memcmp(data, GB_GP(const char, 0x140c6628d), m);
        if ((static_cast<std::uint32_t>(r2) | static_cast<std::uint32_t>(m - 6)) != 0) return;
    }
    BitVector* bv = static_cast<BitVector*>(functor[1]);
    char* app = static_cast<char*>(sub_140008d50());
    bool flag = GB_FIELD(std::uint8_t, app, 0x9f0) != 0;
    std::uint32_t* p = bv->finish_p;
    std::uint32_t off = bv->finish_off;
    if (p != bv->end_of_storage) {
        if (off == 31) {
            bv->finish_off = 0;
            bv->finish_p = p + 1;
        } else {
            bv->finish_off = off + 1;
        }
        std::uint32_t mask = 1u << off;
        *p = flag ? (*p | mask) : (*p & ~mask);
        return;
    }
    // vector<bool>::_M_insert_aux(end(), flag)
    std::uint32_t* old_start = bv->start_p;
    std::int64_t nbytes = reinterpret_cast<char*>(p) - reinterpret_cast<char*>(old_start);
    std::uint64_t sz = static_cast<std::uint64_t>(off) + static_cast<std::uint64_t>(nbytes) * 8;
    constexpr std::uint64_t kMax = 0x7fffffffffffffe0ull;
    if (sz == kMax) sub_140b99a30(GB_GP(const char, 0x140c66294));
    std::uint64_t add = sz != 0 ? sz : 1;
    std::uint64_t len = sz + add;
    if (len < sz || len > kMax) len = kMax;
    std::uint64_t nwords = (len + 31) >> 5;
    std::uint32_t* q = static_cast<std::uint32_t*>(sub_140af2030(nwords * 4));
    std::uint32_t* d;
    if (nbytes > 4) {
        d = reinterpret_cast<std::uint32_t*>(static_cast<char*>(memmove(q, old_start, nbytes)) + nbytes);
    } else if (nbytes == 4) {
        *q = *old_start;
        d = q + 1;
    } else {
        d = q;
    }
    BitIt src{p, 0};
    BitIt dst{d, 0};
    while (src.p != p || src.off != off) {
        BitSet(dst, BitGet(src));
        BitInc(src);
        BitInc(dst);
    }
    BitSet(dst, flag);
    BitInc(dst);
    std::uint32_t* end_p = bv->finish_p;
    std::uint32_t end_off = bv->finish_off;
    BitIt pos{p, off};
    while (pos.p != end_p || pos.off != end_off) {
        BitSet(dst, BitGet(pos));
        BitInc(pos);
        BitInc(dst);
    }
    if (bv->start_p != nullptr)
        sub_140af1ff0(bv->start_p, static_cast<std::uint64_t>(reinterpret_cast<char*>(bv->end_of_storage) -
                                                              reinterpret_cast<char*>(bv->start_p)));
    bv->start_p = q;
    bv->end_of_storage = reinterpret_cast<std::uint32_t*>(reinterpret_cast<char*>(q) + nwords * 4);
    bv->finish_p = dst.p;
    bv->start_off = 0;
    bv->finish_off = dst.off;
}

namespace {
struct RequestGuard {
    AudioRequest* r;
    ~RequestGuard() { sub_14000dda0(r); }
};
struct StringGuard {
    SsoString* s;
    ~StringGuard() { sub_140acf650(s); }
};

// basic_string move assignment (libstdc++), inlined in the original.
void MoveAssign(SsoString* d, SsoString* s) {
    if (s->data != s->local) {
        if (d->data == d->local) {
            d->data = s->data;
            d->length = s->length;
            d->capacity = s->capacity;
            s->data = s->local;
        } else {
            char* old = d->data;
            std::uint64_t oldcap = d->capacity;
            d->data = s->data;
            d->length = s->length;
            d->capacity = s->capacity;
            if (old != nullptr) {
                s->data = old;
                s->capacity = oldcap;
            } else {
                s->data = s->local;
            }
        }
    } else {
        std::uint64_t len = s->length;
        if (len != 0) {
            if (len == 1)
                d->data[0] = s->local[0];
            else
                memcpy(d->data, s->local, len);
        }
        d->length = len;
        d->data[len] = 0;
    }
    s->length = 0;
    s->data[0] = 0;
}
}  // namespace

// 0x1404b51b0: invoker of lambda(gt::ClientLuaAudioSpec const&)#1: builds an
// audio request, resolves the sound name (0x1407926c0), plays it through
// audio manager slot +0x20 and applies volume/second value like 0x1404b4b80.
// Returns the sound id (0 when nothing was played).
std::uint64_t AudioSpecLambda_Invoke(char* const* functor, const char* spec) {
    char* cap = *functor;  // +0 owner pointer, +8 std::function<float()>
    AudioRequest req;
    req.head_0 = 0x100000002ull;
    req.text_08.data = req.text_08.local;
    req.text_08.local[0] = 0;
    req.text_08.length = 0;
    req.text_28.data = req.text_28.local;
    req.text_28.local[0] = 0;
    req.text_28.length = 0;
    req.func_48.manager = nullptr;
    req.func_48.invoker = nullptr;
    req.func_48.data[0] = 0;
    req.func_48.data[1] = 0;
    RequestGuard rg{&req};
    {
        SsoString tmp;
        sub_14030a6a0(&tmp);
        MoveAssign(&req.text_08, &tmp);
        DisposeInline(&tmp);
    }
    sub_140ad2440(&req.text_28, reinterpret_cast<const SsoString*>(*reinterpret_cast<char**>(cap) + 0x32c0));
    reinterpret_cast<std::uint8_t*>(&req.head_0)[6] = GB_FIELD(std::uint8_t, *reinterpret_cast<char**>(cap), 0x970);
    char* am0 = static_cast<char*>(sub_14030d300());
    {
        FnRaw old = req.func_48;
        req.func_48.data[0] = 0;
        req.func_48.data[1] = 0;
        reinterpret_cast<std::uint8_t*>(&req.head_0)[5] = GB_FIELD(std::uint8_t, am0, 0x90);
        req.func_48.manager = GB_G(FnManager, 0x140c67ed0);
        req.func_48.invoker = GB_GP(char, 0x1404b4c20);
        if (old.manager != nullptr) old.manager(&old, &old, 3);
    }
    SsoString name;
    sub_1407926c0(&name, spec, &req);
    std::uint64_t id = 0;
    {
        StringGuard ng{&name};
        if (static_cast<std::uint8_t>(sub_1405c20c0(&name)) != 0) {
            void* am = sub_14030d300();
            std::uint8_t b30 = GB_FIELD(std::uint8_t, spec, 0x30);
            void* play = Slot(am, 0x20);
            SsoString copy;
            copy.data = copy.local;
            sub_1400883a0(&copy, name.data, name.length);
            if (IsVa(play, 0x1405c0240)) {
                DisposeInline(&copy);
            } else {
                std::uint64_t r;
                {
                    StringGuard cg{&copy};
                    r = reinterpret_cast<VPlay>(play)(am, &copy, b30, 0, 0, 0);
                }
                id = r;
                if (id != 0) {
                    void* am2 = sub_14030d300();
                    float v = static_cast<float>(GB_FIELD(double, spec, 0x20));
                    void* set_a0 = Slot(am2, 0xa0);
                    FnRaw* fn = reinterpret_cast<FnRaw*>(cap + 0x08);
                    if (fn->manager != nullptr) {
                        float f = reinterpret_cast<FnF>(fn->invoker)(fn);
                        v = v * f;
                    }
                    if (!IsVa(set_a0, kNullsub)) reinterpret_cast<VSetF>(set_a0)(am2, id, v);
                    void* am3 = sub_14030d300();
                    void* set_88 = Slot(am3, 0x88);
                    if (!IsVa(set_88, kNullsub))
                        reinterpret_cast<VSetF>(set_88)(am3, id, static_cast<float>(GB_FIELD(double, spec, 0x28)));
                }
            }
        }
    }
    return id;
}

// 0x1404b57f0: std::vector<std::uint8_t>(n) value-initialised constructor.
void ByteVector_Construct(char** v, std::int64_t n) {
    if (n < 0) sub_140b99a30(GB_GP(const char, 0x140c662b0));
    char* fin;
    if (n != 0) {
        char* p = static_cast<char*>(sub_140af2030(static_cast<std::uint64_t>(n)));
        v[0] = p;
        fin = p + 1;
        v[2] = p + n;
        *static_cast<volatile char*>(p) = 0;
        if (n - 1 != 0) {
            memset(p + 1, 0, static_cast<std::size_t>(n - 1));
            fin = p + n;
        }
    } else {
        v[0] = nullptr;
        v[2] = nullptr;
        fin = nullptr;
    }
    v[1] = fin;
}

namespace {
struct CtrlGuard {
    SharedPtrRaw* sp;
    bool armed;
    ~CtrlGuard() {
        if (armed && sp->ctrl != nullptr) sub_1400057b0(sp->ctrl);
    }
};
struct ThrowGuard {
    void* exc;
    FnRaw* fn;
    bool armed;
    ~ThrowGuard() {
        if (!armed) return;
        sub_140af2410(exc);
        if (fn->manager != nullptr) fn->manager(fn, fn, 3);
    }
};
}  // namespace

// 0x1404b5860: creates the terrain (std::make_shared of a pimpl holding a
// 0x1c8-byte object), sizes it to w x h tiles (32 px each) and installs the
// change callback (manager 0x1404b4400, invoker 0x1404b43d0) at +0x70,
// bumping the revision at +0x10 ("terrain revision exhausted").
SharedPtrRaw* MakeTerrain(SharedPtrRaw* result, std::int32_t w, std::int32_t h) {
    result->ptr = nullptr;
    char* cb = static_cast<char*>(sub_140af2030(0x18));
    GB_FIELD(std::uint64_t, cb, 0x08) = 0x100000001ull;
    GB_FIELD(char*, cb, 0x00) = GB_G(char*, 0x140d09050) + 0x10;
    char* o;
    {
        struct CbGuard {
            char* cb;
            bool armed;
            ~CbGuard() {
                if (armed) sub_140af1ff0(cb, 0x18);
            }
        } g{cb, true};
        o = static_cast<char*>(sub_140af2030(0x1c8));
        g.armed = false;
    }
    const std::uint64_t one = GB_G(std::uint64_t, 0x140c67ee0);
    GB_FIELD(std::uint16_t, o, 0x18) = 0;
    GB_FIELD(char*, o, 0x128) = o + 0x158;
    GB_FIELD(std::uint64_t, o, 0x10) = 1;
    static constexpr std::uint16_t kZero8[] = {0x60, 0x68, 0x80, 0x88, 0xa0, 0xa8, 0xc0,
                                               0xc8, 0xe0, 0xe8, 0x100, 0x108, 0x120};
    for (std::uint16_t off : kZero8) GB_FIELD(std::uint64_t, o, off) = 0;
    GB_FIELD(std::uint64_t, o, 0x130) = 1;
    GB_FIELD(std::uint64_t, o, 0x138) = 0;
    GB_FIELD(std::uint64_t, o, 0x140) = 0;
    static constexpr std::uint16_t kZero16[] = {0x00, 0x20, 0x30, 0x40, 0x70, 0x90, 0xb0, 0xd0, 0xf0, 0x110};
    for (std::uint16_t off : kZero16) {
        GB_FIELD(std::uint64_t, o, off) = 0;
        GB_FIELD(std::uint64_t, o, off + 8) = 0;
    }
    GB_FIELD(std::uint64_t, o, 0x50) = one;
    GB_FIELD(std::uint64_t, o, 0x58) = 0;
    GB_FIELD(std::uint32_t, o, 0x148) = 0x3f800000u;
    GB_FIELD(char*, o, 0x178) = o + 0x168;
    GB_FIELD(char*, o, 0x180) = o + 0x168;
    GB_FIELD(char*, o, 0x1a8) = o + 0x198;
    GB_FIELD(char*, o, 0x1b0) = o + 0x198;
    GB_FIELD(std::uint64_t, o, 0x150) = 0;
    GB_FIELD(std::uint64_t, o, 0x158) = 0;
    GB_FIELD(std::uint32_t, o, 0x168) = 0;
    GB_FIELD(std::uint64_t, o, 0x170) = 0;
    GB_FIELD(std::uint64_t, o, 0x188) = 0;
    GB_FIELD(std::uint32_t, o, 0x198) = 0;
    GB_FIELD(std::uint64_t, o, 0x1a0) = 0;
    GB_FIELD(std::uint64_t, o, 0x1b8) = 0;
    GB_FIELD(std::uint8_t, o, 0x1c0) = 0;
    GB_FIELD(char*, cb, 0x10) = o;
    result->ctrl = cb;
    result->ptr = cb + 0x10;

    CtrlGuard cg{result, true};
    sub_1406a37b0(result->ptr, 1000);

    TerrainDesc desc;
    for (std::uint8_t& b : desc.unknown_1) b = 0;
    desc.flag_0 = 1;
    desc.value_10 = 0;
    for (std::uint8_t& b : desc.zero_40) b = 0;
    desc.value_38 = one;
    desc.w_50 = w;
    desc.h_54 = h;
    double dw = static_cast<double>(static_cast<std::int32_t>(static_cast<std::uint32_t>(w) << 5));
    double dh = static_cast<double>(static_cast<std::int32_t>(static_cast<std::uint32_t>(h) << 5));
    desc.d_18 = dw;
    desc.d_20 = dh;
    desc.d_28 = dw;
    desc.d_30 = dh;
    sub_1406a3b40(result->ptr, &desc);

    FnRaw fn;
    fn.data[0] = 0;
    fn.data[1] = 0;
    fn.manager = GB_G(FnManager, 0x140c67ef0);
    fn.invoker = GB_GP(char, 0x1404b43d0);
    char* t = *static_cast<char**>(result->ptr);
    std::uint64_t rev = GB_FIELD(std::uint64_t, t, 0x10);
    if (rev == ~0ull) {
        void* exc = sub_140af2120(0x10);
        {
            ThrowGuard tg{exc, &fn, true};
            sub_140ac2970(exc, GB_GP(const char, 0x140c662e1));
            tg.armed = false;
        }
        sub_140af2760(exc, GB_G(void*, 0x140d06a90), reinterpret_cast<void*>(&sub_140ac2ad0));
    }
    GB_FIELD(std::uint64_t, t, 0x10) = rev + 1;
    FnRaw old = *reinterpret_cast<FnRaw*>(t + 0x70);
    GB_FIELD(void*, t, 0x80) = GB_GP(char, 0x1404b4400);
    GB_FIELD(void*, t, 0x88) = GB_GP(char, 0x1404b43d0);
    fn.manager = nullptr;
    fn.invoker = nullptr;
    GB_FIELD(std::uint64_t, t, 0x70) = fn.data[0];
    GB_FIELD(std::uint64_t, t, 0x78) = fn.data[1];
    if (old.manager != nullptr) old.manager(&old, &old, 3);
    if (fn.manager != nullptr) fn.manager(&fn, &fn, 3);
    cg.armed = false;
    return result;
}

}  // namespace gt::world

GB_HOOK(0x1404b4510, gt::world::SpInplace18_Destroy_4510)
GB_HOOK(0x1404b4520, gt::world::SpInplace18_Destroy_4520)
GB_HOOK(0x1404b4530, gt::world::SpInplace18_Destroy_4530)
GB_HOOK(0x1404b4540, gt::world::SpInplace18_Destroy_4540)
GB_HOOK(0x1404b4550, gt::world::SpInplace_Dispose_4550)
GB_HOOK(0x1404b4620, gt::world::TileFieldsAt)
GB_HOOK(0x1404b46c0, gt::world::AudioSpecLambda_Manager)
GB_HOOK(0x1404b4800, gt::world::AudioIdSpecLambda_Manager)
GB_HOOK(0x1404b4920, gt::world::CheckOrThrowRuntimeError)
GB_HOOK(0x1404b4990, gt::world::SpInplace_Dispose_4990)
GB_HOOK(0x1404b4b80, gt::world::AudioIdSpecLambda_Invoke)
GB_HOOK(0x1404b4c20, gt::world::AudioNameLambda_Invoke)
GB_HOOK(0x1404b4c30, gt::world::AudioIsPlaying_Invoke)
GB_HOOK(0x1404b4d50, gt::world::ParticleSceneState)
GB_HOOK(0x1404b4dd0, gt::world::CommandCollector_Invoke)
GB_HOOK(0x1404b51b0, gt::world::AudioSpecLambda_Invoke)
GB_HOOK(0x1404b57f0, gt::world::ByteVector_Construct)
GB_HOOK(0x1404b5860, gt::world::MakeTerrain)
