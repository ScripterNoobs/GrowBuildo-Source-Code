// Batch gt-0517 (index 516): gt-app functions at 0x1408bb140..0x1408c448a.
// World / tile-extra helpers around avatar animation state (raw 4-byte
// float slots in the tile-extra byte buffer at +0x238), std::function
// invokers/managers of world/particle lambdas (BkgdPineapple, Haze,
// GetFramesFromItemInfo, Flame/PetFlame/EyeFlame particle owners, pet battle
// WorldRenderer owner), backpack/sitting metadata accessors and
// gt::BkgdPineapple::Init.  Translated from text/chunks/1408bb140.asm and
// out/cache/text.dis with the ida-full Hex-Rays output as a hint.
//
// std::function (libstdc++): _Any_data +0x00, _M_manager +0x10,
// _M_invoker +0x18 (manager op 3 = destroy).  An empty std::function has a
// null _M_manager.
//
// Large functions of this batch are left original (see work/manifest/batch_516.json).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2030(std::uint64_t size);                         // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                         // __cxa_allocate_exception
void sub_140af2410(void* e);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
void sub_140ac6080(void* e, const char* what);                   // std::invalid_argument(const char*)
void sub_140ac61e0(void* e);                                     // std::invalid_argument::~invalid_argument
[[noreturn]] void sub_140b99cb0();                               // std::__throw_bad_function_call
[[noreturn]] void sub_140b99a30(const char* what);               // std::__throw_length_error
void* sub_1409e1470(void* dst, const void* src, std::uint64_t n) __asm__("memcpy");  // memcpy (import thunk 0x1409e1470)
double sub_1409e1568(double x) __asm__("sin");  // sin (import thunk 0x1409e1568)

// app
std::uint32_t sub_1407c7fe0(void* self, std::uint32_t offset);  // tile-extra raw u32 read
float sub_14075f560(void* rng, float lo, float hi);
void sub_14075f4c0(void* rng, std::int32_t a, std::int32_t b);
std::uint64_t sub_14077abe0(void* self, std::int32_t a, float f0, float f1, float f2, float f3, float f4,
                            std::int32_t b, void* fns3, std::uint64_t zero);
void sub_140861560(void* self, float x, float y, std::uint32_t a, std::uint32_t b, std::uint32_t c,
                   void* d);
struct Vec2fArg { float x, y; };
std::uint64_t sub_1407a6a30(std::uint32_t a, std::uint32_t b, std::uint32_t c, Vec2fArg pos, Vec2fArg scale,
                            std::int32_t d, std::uint32_t e, std::int32_t f, std::uint64_t g, std::uint32_t h,
                            void* fn);

// functions of this batch (std::function manager/invoker addresses)
bool sub_1408c0280(void** dst, void** src, std::int32_t op);
std::uint64_t sub_1408c05d0(void** closure, void* a2);
}

namespace gt::world {
namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;

template <class T>
inline T& At(void* base, std::uint64_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
}

inline float BitsToFloat(u32 v) {
    float f;
    std::memcpy(&f, &v, 4);
    return f;
}
inline u32 FloatToBits(float f) {
    u32 v;
    std::memcpy(&v, &f, 4);
    return v;
}

// minss/maxss semantics (first operand kept unless the comparison holds).
inline float MinSS(float a, float b) { return a < b ? a : b; }
inline float MaxSS(float a, float b) { return a > b ? a : b; }

// Little-endian u32 assembled byte by byte (the original reads the bytes
// individually).
inline u32 LoadU32Bytes(const u8* p) {
    return static_cast<u32>(p[0]) | (static_cast<u32>(p[1]) << 8) | (static_cast<u32>(p[2]) << 16) |
           (static_cast<u32>(p[3]) << 24);
}

// Player-like object: the live data is at [obj+0x1200] when non-null.
inline u8* LiveOf(void* obj) {
    u8* p = At<u8*>(obj, 0x1200);
    return p != nullptr ? p : static_cast<u8*>(obj);
}

// Tile-extra byte buffer: [obj+0x238] when non-null, else obj+8.
inline u8* ExtraBuf(void* obj) {
    u8* p = At<u8*>(obj, 0x238);
    return p != nullptr ? p : static_cast<u8*>(obj) + 8;
}

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

[[noreturn]] void ThrowInvalidArgument(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140ac6080(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// std::function field helpers (object + base offset of the std::function).
inline bool FnEmpty(void* obj, std::uint64_t off) { return At<void*>(obj, off + 0x10) == nullptr; }
template <class Sig>
inline Sig* FnInvoker(void* obj, std::uint64_t off) {
    return reinterpret_cast<Sig*>(At<void*>(obj, off + 0x18));
}
inline void* FnData(void* obj, std::uint64_t off) { return static_cast<char*>(obj) + off; }

// Buffer owned by a temporary std::vector (begin, end, end_of_storage).
struct VecU32 {
    u8* begin;
    u8* end;
    u8* cap;
};
struct VecGuard {
    VecU32* v;
    ~VecGuard() {
        if (v->begin != nullptr) sub_140af1ff0(v->begin, static_cast<u64>(v->cap - v->begin));
    }
};

// Local std::function object (lambda stored in place).
struct LocalFunction {
    void* data0;
    void* data1;
    bool (*manager)(void*, void*, std::int32_t);
    void* invoker;
};
struct LocalFunctionGuard {
    LocalFunction* f;
    ~LocalFunctionGuard() {
        if (f->manager != nullptr) f->manager(f, f, 3);
    }
};

}  // namespace

// 0x1408bb140: move the float slot at byte offset `off` of the tile-extra
// buffer towards `target` by at most `step`, writing the result byte by byte.
u64 ApproachExtraFloat_1408bb140(void* self, u32 off, float target, float step) {
    const float cur = BitsToFloat(sub_1407c7fe0(self, off));
    float v;
    if (cur > target) {
        v = MaxSS(target, cur - step);
    } else {
        v = MinSS(target, cur + step);
    }
    const u32 bits = FloatToBits(v);
    ExtraBuf(self)[off] = static_cast<u8>(bits);
    ExtraBuf(self)[static_cast<u32>(off + 1)] = static_cast<u8>(bits >> 8);
    ExtraBuf(self)[static_cast<u32>(off + 2)] = static_cast<u8>(bits >> 16);
    ExtraBuf(self)[static_cast<u32>(off + 3)] = static_cast<u8>(bits >> 24);
    return bits >> 24;
}

// 0x1408bcfd0: copy a span of 4-byte values into a vector and pass it with
// `key` to the std::function at self+0x2330; false when it is empty.
bool InvokeKeyVector_1408bcfd0(void* self, std::int32_t key, const u64* span) {
    const u8* src = reinterpret_cast<const u8*>(span[0]);
    const u64 count = span[1];
    if (FnEmpty(self, 0x2330)) return false;
    VecU32 vec{nullptr, nullptr, nullptr};
    if ((count >> 61) != 0) sub_140b99a30(GB_GP(const char, 0x140ccafb8));
    VecGuard guard{&vec};
    if (count != 0) {
        const u64 bytes = count << 2;
        u8* p = static_cast<u8*>(sub_140af2030(bytes));
        vec.begin = p;
        vec.cap = p + bytes;
        sub_1409e1470(p, src, bytes);
        vec.end = p + bytes;
    } else {
        vec.begin = nullptr;
        vec.end = nullptr;
        vec.cap = nullptr;
    }
    std::int32_t k = key;
    return FnInvoker<bool(void*, std::int32_t*, VecU32*)>(self, 0x2330)(FnData(self, 0x2330), &k, &vec);
}

// 0x1408bd100: lambda: try the std::function at owner+0x2330 with key
// 0x338fe4 and a 20-byte record; on an empty function or a false result
// fall back to sub_140861560.
void PlayerRecordOrFallback_1408bd100(void** cl) {
    u8* live = LiveOf(*static_cast<void**>(cl[0]));
    void* obj1 = cl[1];
    const u32 v44 = At<u32>(obj1, 0x44);
    struct Rec {
        float x;
        float y;
        u32 id;
        u32 v44;
        u32 v5;
    } rec;
    rec.x = *static_cast<float*>(cl[3]);
    rec.y = *static_cast<float*>(cl[4]);
    void* owner = *static_cast<void**>(cl[2]);
    const u32 id = *reinterpret_cast<std::uint16_t*>(live + 8);
    rec.id = id;
    rec.v44 = v44;
    rec.v5 = *static_cast<u32*>(cl[5]);
    if (!FnEmpty(owner, 0x2330)) {
        VecU32 vec{nullptr, nullptr, nullptr};
        bool ok;
        {
            VecGuard guard{&vec};
            u8* p = static_cast<u8*>(sub_140af2030(0x14));
            std::int32_t key = 0x338fe4;
            vec.begin = p;
            vec.cap = p + 0x14;
            std::memcpy(p + 0x10, &rec.v5, 4);
            vec.end = p + 0x14;
            std::memcpy(p, &rec, 16);
            if (FnEmpty(owner, 0x2330)) sub_140b99cb0();
            ok = FnInvoker<bool(void*, std::int32_t*, VecU32*)>(owner, 0x2330)(FnData(owner, 0x2330), &key,
                                                                               &vec);
        }
        if (ok) return;
    }
    sub_140861560(cl[1], *static_cast<float*>(cl[3]), *static_cast<float*>(cl[4]), id, v44,
                  *static_cast<u32*>(cl[5]), cl[6]);
}

// 0x1408bfb60: element `idx` of a 0x118-byte record vector (begin must match
// `begin`), else "Backpack metadata storage unavailable".
u8* BackpackMetadataAt_1408bfb60(void* vec, u8* begin, u32 idx) {
    if (vec != nullptr && At<u8*>(vec, 8) == begin) {
        const u64 n = static_cast<u64>(static_cast<std::int64_t>(At<u8*>(vec, 0x10) - begin) >> 3) *
                      0xaf8af8af8af8af8bull;
        if (static_cast<u64>(idx) < n) return begin + static_cast<u64>(idx) * 0x118;
    }
    ThrowInvalidArgument(GB_GP(const char, 0x140ccb560));
}

// 0x1408bfbf0: invoke std::function `fn` with the int at item+0x3c.
void* InvokeWithField3c_1408bfbf0(void* fn, void* item) {
    std::int32_t v = At<std::int32_t>(item, 0x3c);
    if (FnEmpty(fn, 0)) sub_140b99cb0();
    return FnInvoker<void*(void*, std::int32_t*)>(fn, 0)(fn, &v);
}

// 0x1408bfc20: backpack camera from the std::function at self+0xe0.
void* BackpackCamera_1408bfc20(void* self) {
    if (FnEmpty(self, 0xe0)) sub_140b99cb0();
    void* r = FnInvoker<void*(void*)>(self, 0xe0)(FnData(self, 0xe0));
    if (r == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140ccb586));
    return r;
}

// 0x1408bfca0 / 0x1408c06b0: notify the optional std::function at
// [cl[0]]+off with `period`, then return sin(2*pi*(counter % period)/period)
// with the counter from the std::function at [cl[1]]+0x148.
static float PhaseSin(void** cl, u32 period, std::uint64_t off, double pi) {
    void* a = cl[0];
    if (!FnEmpty(a, off)) {
        u32 p = period;
        FnInvoker<void(void*, u32*)>(a, off)(FnData(a, off), &p);
    }
    void* b = cl[1];
    if (FnEmpty(b, 0x148)) sub_140b99cb0();
    const u32* counter = FnInvoker<u32*(void*)>(b, 0x148)(FnData(b, 0x148));
    const u32 rem = *counter % period;
    const float q = static_cast<float>(static_cast<std::int32_t>(rem)) /
                    static_cast<float>(static_cast<std::int32_t>(period));
    double d = static_cast<double>(q) * pi;
    d = d + d;
    return static_cast<float>(sub_1409e1568(d));
}

float PhaseSin_1408bfca0(void** cl, u32 period) {
    return PhaseSin(cl, period, 0x6a0, GB_G(double, 0x140ccb848));
}

// 0x1408c0280 / 0x1408c02d0 / 0x1408c0320 / 0x1408c0360: std::function
// managers of locally stored, trivially copyable lambdas.
static bool LocalManager(void** dst, void** src, std::int32_t op, const void* ti) {
    if (op == 0) {
        *dst = const_cast<void*>(ti);
    } else if (op == 1) {
        *dst = src;
    } else if (op == 2) {
        *dst = *src;
    }
    return false;
}

// typeinfo for BkgdPineapple::Init(...)::{lambda(int)#1}::operator()(int)::{lambda()#1}
bool BkgdPineappleRngManager_1408c0280(void** dst, void** src, std::int32_t op) {
    return LocalManager(dst, src, op, GB_GP(char, 0x140ccc040));
}

// 0x1408c02c0 / 0x1408c0310: std::function invokers: *(int*)captured = *arg.
std::int32_t* StoreIntInvoker_1408c02c0(std::int32_t** cl, const std::int32_t* v) {
    std::int32_t* p = *cl;
    *p = *v;
    return p;
}

// typeinfo for GetFramesFromItemInfo(...)::{lambda(unsigned int)#1}
bool GetFramesLambda1Manager_1408c02d0(void** dst, void** src, std::int32_t op) {
    return LocalManager(dst, src, op, GB_GP(char, 0x140ccc030));
}

std::int32_t* StoreIntInvoker_1408c0310(std::int32_t** cl, const std::int32_t* v) {
    std::int32_t* p = *cl;
    *p = *v;
    return p;
}

// typeinfo for GetFramesFromItemInfo(...)::{lambda(unsigned int)#2}
bool GetFramesLambda2Manager_1408c0320(void** dst, void** src, std::int32_t op) {
    return LocalManager(dst, src, op, GB_GP(char, 0x140ccc020));
}

// typeinfo for (anonymous namespace)::random(HazeContext&, int)::{lambda()#1}
bool HazeRandomManager_1408c0360(void** dst, void** src, std::int32_t op) {
    return LocalManager(dst, src, op, GB_GP(char, 0x140ccc000));
}

// 0x1408c03a0: u64 from the tile-extra buffer: low = bytes [off..off+3],
// high = sub_1407c7fe0(off + 4).
u64 ReadExtraU64_1408c03a0(void*** cl, u32 off) {
    void* obj = **cl;
    const u8* buf = ExtraBuf(obj);
    const u32 lo = static_cast<u32>(buf[static_cast<u32>(off + 1)]) << 8 |
                   static_cast<u32>(buf[static_cast<u32>(off + 2)]) << 16 | static_cast<u32>(buf[off]) |
                   static_cast<u32>(buf[static_cast<u32>(off + 3)]) << 24;
    const u64 hi = sub_1407c7fe0(obj, off + 4);
    return (hi << 32) | lo;
}

// 0x1408c0410: pet battle WorldRenderer owner from the std::function at +0xa0.
u64 PetBattleWorldRendererOwner_1408c0410(void* self, void* a2) {
    if (FnEmpty(self, 0xa0)) ThrowInvalidArgument(GB_GP(const char, 0x140ccb880));
    return FnInvoker<u64(void*, void*)>(self, 0xa0)(FnData(self, 0xa0), a2);
}

// 0x1408c0480 / 0x1408c04f0 / 0x1408c0560: particle owner from the
// std::function at +0x80.
u64 EyeFlameParticleOwner_1408c0480(void* self, void* a2) {
    if (FnEmpty(self, 0x80)) ThrowInvalidArgument(GB_GP(const char, 0x140ccb8b0));
    return FnInvoker<u64(void*, void*)>(self, 0x80)(FnData(self, 0x80), a2);
}

u64 PetFlameParticleOwner_1408c04f0(void* self, void* a2) {
    if (FnEmpty(self, 0x80)) ThrowInvalidArgument(GB_GP(const char, 0x140ccb8d8));
    return FnInvoker<u64(void*, void*)>(self, 0x80)(FnData(self, 0x80), a2);
}

u64 FlameParticleOwner_1408c0560(void* self, void* a2) {
    if (FnEmpty(self, 0x80)) ThrowInvalidArgument(GB_GP(const char, 0x140ccb900));
    return FnInvoker<u64(void*, void*)>(self, 0x80)(FnData(self, 0x80), a2);
}

// 0x1408c05d0 / 0x1408c0640: lambda invokers: raw RNG std::function at
// ctx+0x40.
u64 BkgdPineappleRawRng_1408c05d0(void** cl, void* a2) {
    void* ctx = *cl;
    if (FnEmpty(ctx, 0x40)) ThrowInvalidArgument(GB_GP(const char, 0x140ccb928));
    return FnInvoker<u64(void*, void*)>(ctx, 0x40)(FnData(ctx, 0x40), a2);
}

u64 HazeRawRng_1408c0640(void** cl, void* a2) {
    void* ctx = *cl;
    if (FnEmpty(ctx, 0x40)) ThrowInvalidArgument(GB_GP(const char, 0x140ccb94a));
    return FnInvoker<u64(void*, void*)>(ctx, 0x40)(FnData(ctx, 0x40), a2);
}

float PhaseSin_1408c06b0(void** cl, u32 period) {
    return PhaseSin(cl, period, 0x8e0, GB_G(double, 0x140ccc050));
}

// 0x1408c0c90: lambda: spawn a flame particle relative to the player
// (mirrored by the facing byte at live+0xe10, offsets at live+0xed0/+0xed4).
u64 SpawnFlameParticle_1408c0c90(void** cl, std::int32_t type, float x, float y, float f2, float f3) {
    void* ctx = *static_cast<void**>(cl[0]);
    if (FnEmpty(ctx, 0x80)) ThrowInvalidArgument(GB_GP(const char, 0x140ccb900));
    void* owner = FnInvoker<void*(void*)>(ctx, 0x80)(FnData(ctx, 0x80));
    const u8* face = LiveOf(cl[1]);
    const std::int32_t facing2 = static_cast<std::int32_t>(face[0xe10]) * 2;
    const u8* live = LiveOf(*static_cast<void**>(cl[2]));
    const float offX = BitsToFloat(LoadU32Bytes(live + 0xed0));
    const float offY = BitsToFloat(LoadU32Bytes(live + 0xed4));
    const float sx = static_cast<float>(1 - facing2);
    const float py = offY + y;
    const float px = x + sx * offX;
    return sub_14077abe0(owner, type, px, py, f2, f3, 0.0f, 0, static_cast<char*>(cl[3]) + 0xa8, 0);
}

// 0x1408c2e70: element `idx` of the sitting metadata vector (0x118-byte
// records), else "Sitting retained metadata unavailable".
u8* SittingMetadataAt_1408c2e70(void* vec, u8* begin, u32 idx) {
    if (vec != nullptr && At<u8*>(vec, 8) == begin) {
        const u64 n = static_cast<u64>(static_cast<std::int64_t>(At<u8*>(vec, 0x10) - begin) >> 3) *
                      0xaf8af8af8af8af8bull;
        if (static_cast<u64>(idx) < n) return begin + static_cast<u64>(idx) * 0x118;
    }
    ThrowInvalidArgument(GB_GP(const char, 0x140ccbc10));
}

void* InvokeWithField3c_1408c2f00(void* fn, void* item) {
    std::int32_t v = At<std::int32_t>(item, 0x3c);
    if (FnEmpty(fn, 0)) sub_140b99cb0();
    return FnInvoker<void*(void*, std::int32_t*)>(fn, 0)(fn, &v);
}

// 0x1408c2f30: lambda: notify the std::function at ctx+0xe0, then draw via
// sub_1407a6a30 at (x, y) with scale (1, 1).
u64 DrawWithCallback_1408c2f30(void** cl, float x, float y, u32 a, u32 b) {
    void* ctx = cl[0];
    const Vec2fArg pos{x, y};
    if (FnEmpty(ctx, 0xe0)) sub_140b99cb0();
    FnInvoker<void(void*)>(ctx, 0xe0)(FnData(ctx, 0xe0));
    const u32 h = *static_cast<u32*>(cl[2]);
    void* o = cl[1];
    const u32 e = At<u32>(o, 0x48);
    return sub_1407a6a30(At<u32>(o, 0x80), a, b, pos, Vec2fArg{1.0f, 1.0f}, 2, e, 0, 0, h,
                         static_cast<char*>(cl[0]) + 0xe0);
}

// 0x1408c3b10: lambda: move the two float pairs at live+0xe44/+0xe48 and
// live+0xe4c/+0xe50 towards their targets by 10 * live+0xea8.
void* ApproachLiveFloats_1408c3b10(void** cl) {
    void* obj = cl[0];
    {
        const u8* live = LiveOf(obj);
        const float cur = BitsToFloat(LoadU32Bytes(live + 0xe44));
        const float step = BitsToFloat(LoadU32Bytes(live + 0xea8)) * GB_G(float, 0x140ccc074);
        float t = BitsToFloat(LoadU32Bytes(live + 0xe48));
        if (cur > t) {
            t = MaxSS(t, cur - step);
        } else {
            t = MinSS(t, step + cur);
        }
        const u32 bits = FloatToBits(t);
        LiveOf(obj)[0xe44] = static_cast<u8>(bits);
        LiveOf(obj)[0xe45] = static_cast<u8>(bits >> 8);
        LiveOf(obj)[0xe46] = static_cast<u8>(bits >> 16);
        LiveOf(obj)[0xe47] = static_cast<u8>(bits >> 24);
    }
    obj = cl[0];
    const u8* live = LiveOf(obj);
    const float cur = BitsToFloat(LoadU32Bytes(live + 0xe4c));
    const float step = GB_G(float, 0x140ccc074) * BitsToFloat(LoadU32Bytes(live + 0xea8));
    float t = BitsToFloat(LoadU32Bytes(live + 0xe50));
    if (cur > t) {
        t = MaxSS(t, cur - step);
    } else {
        t = MinSS(t, step + cur);
    }
    const u32 bits = FloatToBits(t);
    LiveOf(obj)[0xe4c] = static_cast<u8>(bits);
    LiveOf(obj)[0xe4d] = static_cast<u8>(bits >> 8);
    LiveOf(obj)[0xe4e] = static_cast<u8>(bits >> 16);
    u8* last = LiveOf(obj);
    last[0xe4f] = static_cast<u8>(bits >> 24);
    return last;
}

// 0x1408c3d80: lambda: instrument pose particle (type 0x16) at the player
// position plus the pose offsets.
u64 InstrumentPoseParticle_1408c3d80(void** cl, float x, float y, void* ctx) {
    const u8* live = LiveOf(cl[0]);
    const float offA = BitsToFloat(LoadU32Bytes(live + 0xddc));
    const u8 flip = live[0xe10];
    const float offB = BitsToFloat(LoadU32Bytes(live + 0xde0));
    if (FnEmpty(ctx, 0x80)) ThrowInvalidArgument(GB_GP(const char, 0x140ccbcd8));
    void* owner = FnInvoker<void*(void*)>(ctx, 0x80)(FnData(ctx, 0x80));
    const u8* live2 = LiveOf(cl[0]);
    const u8 face = live2[0xe10];
    const float s = static_cast<float>(1 - static_cast<std::int32_t>(face) * 2);
    if (flip != 0) x = -x;
    const float yb = y + offB;
    const float xa = x + offA;
    const float px = s * BitsToFloat(LoadU32Bytes(live2 + 0xed0)) + xa;
    const float py = BitsToFloat(LoadU32Bytes(live2 + 0xed4)) + yb;
    const float f2 = face != 0 ? GB_G(float, 0x140ccc100) : 0.0f;
    return sub_14077abe0(owner, 0x16, px, py, f2, 0.0f, 0.0f, 0, static_cast<char*>(ctx) + 0xa8, 0);
}

// 0x1408c3fc0: gt::BkgdPineapple::Init (std::array<float,4> const&, ..., float,
// BkgdPineappleContext&) -- randomised initial state through the context's
// std::function hooks and RNG (sub_14075f560 = uniform float in [lo, hi]).
void BkgdPineappleInit_1408c3fc0(void* self, const float* bounds, float scale, void* ctx) {
    float* out = static_cast<float*>(self);
    if (!FnEmpty(ctx, 0xe0)) {
        std::int32_t i = -1;
        float s = scale;
        FnInvoker<void(void*, const float*, std::int32_t*, float*)>(ctx, 0xe0)(FnData(ctx, 0xe0), bounds, &i,
                                                                               &s);
    }
    if (!FnEmpty(ctx, 0x80)) {
        std::int32_t a = 0;
        std::int32_t b = 4;
        FnInvoker<void(void*, std::int32_t*, std::int32_t*)>(ctx, 0x80)(FnData(ctx, 0x80), &a, &b);
    }
    sub_14075f4c0(ctx, 0, 4);
    if (!FnEmpty(ctx, 0xc0)) {
        float lo = 0.0f;
        float hi = 360.0f;
        FnInvoker<void(void*, float*, float*)>(ctx, 0xc0)(FnData(ctx, 0xc0), &lo, &hi);
    }
    out[4] = sub_14075f560(ctx, 0.0f, GB_G(float, 0x140ccc0e4));
    if (!FnEmpty(ctx, 0xc0)) {
        float lo = -720.0f;
        float hi = 720.0f;
        FnInvoker<void(void*, float*, float*)>(ctx, 0xc0)(FnData(ctx, 0xc0), &lo, &hi);
    }
    out[5] = sub_14075f560(ctx, GB_G(float, 0x140ccc120), GB_G(float, 0x140ccc124));
    for (int pass = 0; pass < 2; ++pass) {
        if (!FnEmpty(ctx, 0xa0)) {
            std::int32_t n = 2;
            FnInvoker<void(void*, std::int32_t*)>(ctx, 0xa0)(FnData(ctx, 0xa0), &n);
        }
        // std::function<...> built from [&ctx]{ return raw RNG } (invoker
        // 0x1408c05d0, inlined), destroyed after the call.
        LocalFunction fn{ctx, nullptr, reinterpret_cast<bool (*)(void*, void*, std::int32_t)>(&sub_1408c0280),
                         reinterpret_cast<void*>(&sub_1408c05d0)};
        std::uint32_t r;
        {
            LocalFunctionGuard g{&fn};
            if (FnEmpty(ctx, 0x40)) ThrowInvalidArgument(GB_GP(const char, 0x140ccb928));
            r = FnInvoker<u32(void*)>(ctx, 0x40)(FnData(ctx, 0x40));
        }
        if (pass == 0) At<u8>(self, 0x1c) = static_cast<u8>(~r & 1u);
    }
    for (int k = 0; k < 2; ++k) {
        const float hi = bounds[k + 2];
        const float lo = bounds[k];
        if (!FnEmpty(ctx, 0xc0)) {
            float a = lo;
            float b = hi;
            FnInvoker<void(void*, float*, float*)>(ctx, 0xc0)(FnData(ctx, 0xc0), &a, &b);
        }
        out[k] = sub_14075f560(ctx, lo, hi);
    }
    if (!FnEmpty(ctx, 0xc0)) {
        float lo = -20.0f;
        float hi = 20.0f;
        FnInvoker<void(void*, float*, float*)>(ctx, 0xc0)(FnData(ctx, 0xc0), &lo, &hi);
    }
    out[2] = sub_14075f560(ctx, GB_G(float, 0x140ccc068), GB_G(float, 0x140ccc090));
    const float five = GB_G(float, 0x140ccc078);
    float lo = GB_G(float, 0x140ccc128) * scale;
    const float hi = scale + five;
    lo = lo / five;
    lo = lo - five;
    if (!FnEmpty(ctx, 0xc0)) {
        float a = lo;
        float b = hi;
        FnInvoker<void(void*, float*, float*)>(ctx, 0xc0)(FnData(ctx, 0xc0), &a, &b);
    }
    out[3] = sub_14075f560(ctx, lo, hi);
}

// 0x1408c4430: notify the std::function at self+0x120 with (lo, hi), then
// return sub_14075f560(self, lo, hi).
float RandomRangeNotify_1408c4430(void* self, float lo, float hi) {
    if (!FnEmpty(self, 0x120)) {
        float a = lo;
        float b = hi;
        FnInvoker<void(void*, float*, float*)>(self, 0x120)(FnData(self, 0x120), &a, &b);
    }
    return sub_14075f560(self, lo, hi);
}

}  // namespace gt::world

GB_HOOK(0x1408bb140, gt::world::ApproachExtraFloat_1408bb140)
GB_HOOK(0x1408bcfd0, gt::world::InvokeKeyVector_1408bcfd0)
GB_HOOK(0x1408bd100, gt::world::PlayerRecordOrFallback_1408bd100)
GB_HOOK(0x1408bfb60, gt::world::BackpackMetadataAt_1408bfb60)
GB_HOOK(0x1408bfbf0, gt::world::InvokeWithField3c_1408bfbf0)
GB_HOOK(0x1408bfc20, gt::world::BackpackCamera_1408bfc20)
GB_HOOK(0x1408bfca0, gt::world::PhaseSin_1408bfca0)
GB_HOOK(0x1408c0280, gt::world::BkgdPineappleRngManager_1408c0280)
GB_HOOK(0x1408c02c0, gt::world::StoreIntInvoker_1408c02c0)
GB_HOOK(0x1408c02d0, gt::world::GetFramesLambda1Manager_1408c02d0)
GB_HOOK(0x1408c0310, gt::world::StoreIntInvoker_1408c0310)
GB_HOOK(0x1408c0320, gt::world::GetFramesLambda2Manager_1408c0320)
GB_HOOK(0x1408c0360, gt::world::HazeRandomManager_1408c0360)
GB_HOOK(0x1408c03a0, gt::world::ReadExtraU64_1408c03a0)
GB_HOOK(0x1408c0410, gt::world::PetBattleWorldRendererOwner_1408c0410)
GB_HOOK(0x1408c0480, gt::world::EyeFlameParticleOwner_1408c0480)
GB_HOOK(0x1408c04f0, gt::world::PetFlameParticleOwner_1408c04f0)
GB_HOOK(0x1408c0560, gt::world::FlameParticleOwner_1408c0560)
GB_HOOK(0x1408c05d0, gt::world::BkgdPineappleRawRng_1408c05d0)
GB_HOOK(0x1408c0640, gt::world::HazeRawRng_1408c0640)
GB_HOOK(0x1408c06b0, gt::world::PhaseSin_1408c06b0)
GB_HOOK(0x1408c0c90, gt::world::SpawnFlameParticle_1408c0c90)
GB_HOOK(0x1408c2e70, gt::world::SittingMetadataAt_1408c2e70)
GB_HOOK(0x1408c2f00, gt::world::InvokeWithField3c_1408c2f00)
GB_HOOK(0x1408c2f30, gt::world::DrawWithCallback_1408c2f30)
GB_HOOK(0x1408c3b10, gt::world::ApproachLiveFloats_1408c3b10)
GB_HOOK(0x1408c3d80, gt::world::InstrumentPoseParticle_1408c3d80)
GB_HOOK(0x1408c3fc0, gt::world::BkgdPineappleInit_1408c3fc0)
GB_HOOK(0x1408c4430, gt::world::RandomRangeNotify_1408c4430)
