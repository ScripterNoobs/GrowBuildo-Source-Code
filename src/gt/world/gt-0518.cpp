// Batch gt-0518 (index 517): 0x1408c4490 .. 0x1408c6f2d.
// Haze weather layer helpers ("Haze raw RNG unavailable", "Haze word",
// "Haze owner word") operating on a generator object made of std::function
// members, plus a small per-frame decay of renderer words (0x1408c6b10).
// Translated from text/chunks/1408bb140.asm (Hex-Rays used as a hint only).
//
// Generator layout (libstdc++ std::function: _Any_data[16], manager +0x10,
// invoker +0x18):
//   +0x040 std::function<int()>                 raw RNG
//   +0x060 std::function<vec2()>                8-byte result in rax
//   +0x080 std::function<const char*(int)>      owner words
//   +0x0a0 std::function<void(int,int)>         observer
//   +0x100 std::function<void(int)>             observer
//   +0x120 std::function<void(float,float)>     range observer
//   +0x160 std::function<void(HazeEmitRecord)>  emitter
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_517_types.hpp"

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2120(std::uint64_t size);                                // __cxa_allocate_exception
void sub_140af2410(void* exc);                                          // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);   // __cxa_throw
[[noreturn]] void sub_140b99cb0();                                      // std::__throw_bad_function_call
void sub_140ac6080(void* exc, const char* what);                        // runtime_error(const char*)
void sub_140ac61e0(void* exc);                                          // ~runtime_error()
void sub_140aa9330(void* exc, const char* what);                        // exception ctor (typeinfo via 0x140d06a60)
void sub_140aa9490(void* exc);                                          // its destructor

// game code
bool sub_1408c0360(void* dst, const void* src, int op);                 // lambda manager
void sub_1408c0640();                                                   // lambda invoker (address only)
float sub_14075f560(void* gen, float lo, float hi);
float sub_1408c4430(void* gen, float lo, float hi);
std::uint32_t sub_1407ca770(void* obj, std::uint32_t off);
void sub_1405c0f30(float* value, float target, float step);
}

namespace gt::world {

namespace {

using Manager = bool (*)(void*, const void*, int);

inline void* FnAt(void* gen, std::uintptr_t off) { return reinterpret_cast<char*>(gen) + off; }
inline bool FnEmpty(void* gen, std::uintptr_t off) { return GB_FIELD(void*, gen, off + 0x10) == nullptr; }
template <class Sig>
inline Sig* FnInvoker(void* gen, std::uintptr_t off) { return GB_FIELD(Sig*, gen, off + 0x18); }

inline float AsFloat(std::uint32_t u) { float f; std::memcpy(&f, &u, 4); return f; }
inline std::uint32_t AsBits(float f) { std::uint32_t u; std::memcpy(&u, &f, 4); return u; }

struct ExcGuard {
    void* exc;
    ~ExcGuard() {
        if (exc != nullptr) sub_140af2410(exc);
    }
};

[[noreturn]] void ThrowRuntimeError(const char* what) {
    void* exc = sub_140af2120(0x10);
    ExcGuard guard{exc};
    sub_140ac6080(exc, what);
    guard.exc = nullptr;
    sub_140af2760(exc, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

[[noreturn]] void ThrowHazeIndex(const char* what) {
    void* exc = sub_140af2120(0x10);
    ExcGuard guard{exc};
    sub_140aa9330(exc, what);
    guard.exc = nullptr;
    sub_140af2760(exc, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
}

// Local std::function holding a lambda that captures the generator; it is
// only constructed and destroyed (manager op 3 = __destroy_functor).
struct LocalFunction {
    void* data[2];
    Manager manager;
    void* invoker;
    ~LocalFunction() {
        if (manager != nullptr) manager(this, this, 3);
    }
};

void RangeObserve(void* gen, float lo, float hi) {
    if (!FnEmpty(gen, 0x120)) {
        float a = lo;
        float b = hi;
        FnInvoker<void(void*, float*, float*)>(gen, 0x120)(FnAt(gen, 0x120), &a, &b);
    }
}

std::uint64_t CallVec2(void* gen) {
    if (FnEmpty(gen, 0x60)) sub_140b99cb0();
    return FnInvoker<std::uint64_t(void*)>(gen, 0x60)(FnAt(gen, 0x60));
}

}  // namespace

// 0x1408c4490: raw RNG value modulo n (signed idiv).
std::int32_t HazeRawRandomMod(void* gen, std::int32_t n) {
    if (!FnEmpty(gen, 0x100)) {
        std::int32_t arg = n;
        FnInvoker<void(void*, std::int32_t*)>(gen, 0x100)(FnAt(gen, 0x100), &arg);
    }
    LocalFunction local;
    local.data[0] = gen;
    local.data[1] = nullptr;
    local.manager = &sub_1408c0360;
    local.invoker = reinterpret_cast<void*>(&sub_1408c0640);
    if (FnEmpty(gen, 0x40)) ThrowRuntimeError(GB_GP(const char, 0x140ccb94a));  // "Haze raw RNG unavailable"
    std::int32_t r = FnInvoker<std::int32_t(void*)>(gen, 0x40)(FnAt(gen, 0x40)) % n;
    return r;
}

namespace {

// Common body of 0x1408c4590 / 0x1408c49c0 (from the store of id_2c up to
// value_20).
void HazeLayerFillCommon(HazeLayer* layer, std::int32_t id, void* gen) {
    layer->id_2c = id;
    layer->flag_29 = HazeRawRandomMod(gen, 2) == 0;

    float x = AsFloat(static_cast<std::uint32_t>(CallVec2(gen)));
    RangeObserve(gen, 0.0f, x);
    layer->value_10 = sub_14075f560(gen, 0.0f, x);

    float y1 = AsFloat(static_cast<std::uint32_t>(CallVec2(gen) >> 32));
    float y2 = AsFloat(static_cast<std::uint32_t>(CallVec2(gen) >> 32));
    float lo = y1 * -0.25f;
    RangeObserve(gen, lo, y2);
    layer->value_14 = sub_14075f560(gen, lo, y2);

    const std::uint32_t* table = GB_GP(const std::uint32_t, 0x140ccc010);  // {0, 4, 8}
    for (const std::uint32_t* p = table; p != table + 3; ++p) {
        std::int32_t arg = id;
        std::uint32_t off = *p;
        if (FnEmpty(gen, 0x80)) sub_140b99cb0();
        const char* words = FnInvoker<const char*(void*, std::int32_t*)>(gen, 0x80)(FnAt(gen, 0x80), &arg);
        std::uint32_t idx = off + 0x70;
        if (idx > 0x180) ThrowHazeIndex(GB_GP(const char, 0x140ccbd03));  // "Haze owner word"
        float v;
        std::memcpy(&v, words + idx, 4);
        float vlo = v * 0.5f;
        RangeObserve(gen, vlo, v);
        float r = sub_14075f560(gen, vlo, v);
        if (off > 0x2c) ThrowHazeIndex(GB_GP(const char, 0x140ccbd13));  // "Haze word"
        GB_FIELD(float, layer, off) = r;
    }

    RangeObserve(gen, -50.0f, 50.0f);
    layer->value_18 = sub_14075f560(gen, -50.0f, 50.0f);
    RangeObserve(gen, -10.0f, 10.0f);
    layer->value_1c = sub_14075f560(gen, -10.0f, 10.0f);
    RangeObserve(gen, 2.0f, 10.0f);
    layer->value_20 = sub_14075f560(gen, 2.0f, 10.0f);
}

void HazeLayerFillTail(HazeLayer* layer, void* gen) {
    layer->flag_28 = HazeRawRandomMod(gen, 2) == 1;
    RangeObserve(gen, 0.5f, 1.0f);
    layer->value_24 = sub_14075f560(gen, 0.5f, 1.0f);
}

}  // namespace

// 0x1408c4590
void sub_1408c4590(HazeLayer* layer, std::int32_t id, std::int32_t word_c, void* gen) {
    if (!FnEmpty(gen, 0xa0)) {
        std::int32_t a = id;
        std::int32_t b = word_c;
        FnInvoker<void(void*, std::int32_t*, std::int32_t*)>(gen, 0xa0)(FnAt(gen, 0xa0), &a, &b);
    }
    HazeLayerFillCommon(layer, id, gen);
    std::uint32_t bits = static_cast<std::uint32_t>(word_c);
    float x = 0.0f;
    if (word_c == 1) {
        x = sub_1408c4430(gen, x, 1.0f);
        bits = AsBits(x);
    }
    if (layer->flag_29 != 0) {
        x = x * 0.5f;
        bits = AsBits(x);
    }
    GB_FIELD(std::uint32_t, layer, 0xc) = bits;
    HazeLayerFillTail(layer, gen);
}

// 0x1408c49c0
void sub_1408c49c0(HazeLayer* layer, std::int32_t id, void* gen) {
    if (!FnEmpty(gen, 0xa0)) {
        std::int32_t a = id;
        std::int32_t b = 1;
        FnInvoker<void(void*, std::int32_t*, std::int32_t*)>(gen, 0xa0)(FnAt(gen, 0xa0), &a, &b);
    }
    HazeLayerFillCommon(layer, id, gen);
    float x = sub_1408c4430(gen, 0.0f, 1.0f);
    if (layer->flag_29 != 0) x = x * 0.5f;
    layer->color[3] = x;
    HazeLayerFillTail(layer, gen);
}

namespace {

// ucomiss/jpe -> 0, saturate to INT_MAX / INT_MIN, else cvttss2si.
inline std::int32_t SaturatingToInt(float v) {
    if (v != v) return 0;
    if (!(v < 2147483648.0f)) return 0x7fffffff;
    if (!(-2147483648.0f < v)) return static_cast<std::int32_t>(0x80000000u);
    return static_cast<std::int32_t>(v);
}

}  // namespace

// 0x1408c4dd0: emit the layer as tiles over the generator's extent.
void sub_1408c4dd0(HazeLayer* layer, void* gen) {
    float extent = AsFloat(static_cast<std::uint32_t>(CallVec2(gen)));
    CallVec2(gen);
    float scale = (0.001953125f * extent) * layer->value_24;
    float step = 512.0f * scale;
    float pos = layer->value_10;
    float neg = -step;
    while (neg > pos) pos = pos + step;
    while (pos > 0.0f) pos = pos - step;
    {
        float t = step + pos;
        while (0.0f > t) {
            pos = t;
            t = t + step;
        }
    }
    std::int32_t c0 = SaturatingToInt(layer->color[0] * 255.0f);
    std::int32_t c1 = SaturatingToInt(layer->color[1] * 255.0f);
    std::int32_t c2 = SaturatingToInt(layer->color[2] * 255.0f);
    std::int32_t c3 = SaturatingToInt(255.0f * layer->color[3]);
    if (!(extent >= pos)) return;
    std::uint32_t color = (static_cast<std::uint32_t>(c1) << 16) + (static_cast<std::uint32_t>(c0) << 8) +
                          (static_cast<std::uint32_t>(c2) << 24) + static_cast<std::uint32_t>(c3);
    float y = layer->value_14;
    do {
        HazeEmitRecord rec;
        rec.key_00 = static_cast<std::uint32_t>(layer->id_2c + 0x7c);
        rec.zero_08 = 0;
        rec.pos_10 = pos;
        rec.pos_14 = y;
        rec.scale_18 = scale;
        rec.scale_1c = scale;
        rec.zero_20 = 0;
        rec.color_24 = color;
        rec.zero_28 = 0;
        rec.zero_30 = 0;
        rec.flag_34 = layer->flag_28;
        rec.zero_38 = 0;
        if (FnEmpty(gen, 0x160)) sub_140b99cb0();
        FnInvoker<void(void*, HazeEmitRecord*)>(gen, 0x160)(FnAt(gen, 0x160), &rec);
        pos = pos + step;
    } while (extent >= pos);
}

namespace {

inline char* Redirect(void* obj) {
    char* p = GB_FIELD(char*, obj, 0x1200);
    return p != nullptr ? p : static_cast<char*>(obj);
}

inline void StoreWordBytes(void* obj, std::uint32_t off, std::uint32_t bits) {
    Redirect(obj)[off] = static_cast<char>(bits);
    Redirect(obj)[off + 1] = static_cast<char>(bits >> 8);
    Redirect(obj)[off + 2] = static_cast<char>(bits >> 16);
    Redirect(obj)[off + 3] = static_cast<char>(bits >> 24);
}

inline float Word(void* obj, std::uint32_t off) { return AsFloat(sub_1407ca770(obj, off)); }

}  // namespace

// 0x1408c6b10: per-step decay of renderer words 0xe44..0xe68.
std::uint64_t sub_1408c6b10(void* obj) {
    Redirect(obj)[0xe48] = 0;
    Redirect(obj)[0xe49] = 0;
    Redirect(obj)[0xe4a] = 0;
    Redirect(obj)[0xe4b] = 0;
    Redirect(obj)[0xe50] = 0;
    Redirect(obj)[0xe51] = 0;
    Redirect(obj)[0xe52] = 0;
    Redirect(obj)[0xe53] = 0;

    {
        float dt = Word(obj, 0xea8);
        float b = Word(obj, 0xe44);
        float d = dt * 100.0f;
        float r;
        if (b > 0.0f) {
            float t = b - d;
            r = !(t < 0.0f) ? t : 0.0f;
        } else {
            float v = d + b;
            r = (0.0f < v) ? 0.0f : v;
        }
        StoreWordBytes(obj, 0xe44, AsBits(r));
    }
    {
        float dt = Word(obj, 0xea8);
        float c = Word(obj, 0xe50);
        float cur = Word(obj, 0xe4c);
        float d = dt * 100.0f;
        float r;
        if (cur > c) {
            float t = cur - d;
            r = (c > t) ? c : t;
        } else {
            float v = d + cur;
            r = (c < v) ? c : v;
        }
        StoreWordBytes(obj, 0xe4c, AsBits(r));
    }
    {
        float step = Word(obj, 0xea8) * 900.0f;
        float v = Word(obj, 0xe54);
        sub_1405c0f30(&v, 0.0f, step);
        StoreWordBytes(obj, 0xe54, AsBits(v));
    }
    {
        float step = Word(obj, 0xea8) * 1800.0f;
        float v = Word(obj, 0xe58);
        sub_1405c0f30(&v, 200.0f, step);
        StoreWordBytes(obj, 0xe58, AsBits(v));
    }
    std::uint32_t dt_bits = sub_1407ca770(obj, 0xea8);
    float v = AsFloat(sub_1407ca770(obj, 0xe68)) + AsFloat(dt_bits);
    std::uint32_t bits = AsBits(v);
    StoreWordBytes(obj, 0xe68, bits);
    if (v > 0.25f) {
        char* p = Redirect(obj);
        p[0xe24] = 0;
        return reinterpret_cast<std::uint64_t>(p);
    }
    return bits >> 24;
}

}  // namespace gt::world

GB_HOOK(0x1408c4490, gt::world::HazeRawRandomMod)
GB_HOOK(0x1408c4590, gt::world::sub_1408c4590)
GB_HOOK(0x1408c49c0, gt::world::sub_1408c49c0)
GB_HOOK(0x1408c4dd0, gt::world::sub_1408c4dd0)
GB_HOOK(0x1408c6b10, gt::world::sub_1408c6b10)
