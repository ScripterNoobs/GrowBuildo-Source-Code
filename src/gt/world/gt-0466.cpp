// Batch gt-0466 (index 465): 0x1407b4640 .. 0x1407b5310.
//
// Two particle routines of the special-particle set (types 27, 37, 41, 42,
// 45, 50, 69, 72, 73):
//   0x1407b4640  per-tick update (dt in ms), spawns child particles and
//                plays sounds ("audio/fire_pop.wav", "audio/firework*.wav",
//                "audio/bigboom.wav")
//   0x1407b5310  plain image draw descriptor (throws for 27/50/69, which
//                need the contextual draw)
// Translated from text/chunks/1407aa060.asm (Hex-Rays dropped several call
// arguments and the conversion edge cases).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_465_types.hpp"

extern "C" {
// runtime
void* sub_140af2120(std::uint64_t size);                         // __cxa_allocate_exception
void sub_140af2410(void* e);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
[[noreturn]] void sub_140b99cb0();                               // std::__throw_bad_function_call
void sub_140ac6080(void* e, const char* what);                   // exception ctor (const char*)
void sub_140ac61e0(void* e);                                     // its destructor
// game code
float sub_14075f480(std::uint64_t vec2, std::int32_t a2);        // direction (vec2 by value) -> degrees
std::int32_t sub_14075f4c0(void* rng, std::int32_t lo, std::int32_t hi);  // uniform int
float sub_14075f560(void* rng, float lo, float hi);                       // uniform float
void sub_1407a7df0(float* value, float amount);                  // move value toward 0, clamp at 0
void sub_1407b3920(void* sounds, float x, float y, const char* path, const char* name);  // play sound at
void* sub_1407b3b50(void* owner, const char* name);              // child particle pool by name
void* sub_1407b3c90();                                           // function-local static singleton
std::int32_t sub_14078e820(std::int32_t n, void* fn);            // random below n via std::function<int()>
void sub_14077abe0(void* pool, std::int32_t id, float x, float y, float a5, float a6, float a7,
                   std::int32_t a8, void* a9, void* a10);        // spawn particle
void sub_1407b2480(void* dst, void* src, std::int32_t op);       // RandomBelow lambda manager
std::int32_t sub_1407b25a0(void* functor);                       // RandomBelow lambda invoker
}

namespace gt::world {

namespace {

using b465::ParticleDrawDesc;
using b465::ParticleRecord;

using Manager = void (*)(void* dst, void* src, std::int32_t op);

// std::function<int()> as built on the stack at rsp+0x70 (GCC layout:
// _Any_data +0x00, _M_manager +0x10, _M_invoker +0x18).  The original
// destroys it after the call and in the landing pad.
struct StackFunction {
    void* storage0;
    void* storage1;
    Manager manager;
    void* invoker;
    ~StackFunction() {
        if (manager != nullptr) manager(this, this, 3);
    }
};

// Frees the allocated exception if its constructor throws (landing pad).
struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

[[noreturn]] void ThrowParticleError(const char* msg) {
    void* ex = sub_140af2120(16);
    {
        ExFreeGuard guard{ex};
        sub_140ac6080(ex, msg);
        guard.p = nullptr;
    }
    // typeinfo pointer loaded from 0x140d06aa0 (-> 0x140ba6c98)
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

inline void* SoundOwner(void* owner) {
    return owner != nullptr ? GB_FIELD(void*, owner, 0x28) : nullptr;
}

inline void Spawn(void* pool, std::int32_t id, float x, float y, float a5, float a6, void* rng) {
    sub_14077abe0(pool, id, x, y, a5, a6, 0.0f, 0, rng, nullptr);
}

// 255*alpha -> packed colour, with the original's out-of-range encodings.
inline std::int32_t AlphaColor(float v) {
    if (v != v) return static_cast<std::int32_t>(0xffffff00u);
    if (v >= 2147483648.0f) return 0x7ffffeff;
    if (-2147483648.0f >= v) return 0x7fffff00;
    return static_cast<std::int32_t>(v) - 0x100;
}

}  // namespace

// 0x1407b4640: tick of a special particle.  Returns 0 when the type is not
// handled here, otherwise 1 (type is set to 0 when the particle dies).
std::uint64_t SpecialParticleUpdate(ParticleRecord* p, std::int32_t ms, void* rng, void* owner) {
    const std::int32_t type = p->type;
    if (type != 27 && type != 37) {
        const std::uint32_t c = static_cast<std::uint32_t>(type - 41);
        if (c > 0x20) return 0;
        if ((0xfffffffe6ffffffcull >> c) & 1) {
            if (type != 45 && type != 50) return 0;
        }
    }

    const float vel_x0 = p->vel_x;
    const float vel_y0 = p->vel_y;
    const float dt = static_cast<float>(ms) / 1000.0f;
    p->pos_x = p->pos_x + vel_x0 * dt;
    p->pos_y = p->pos_y + vel_y0 * dt;
    float life = p->life - dt;
    p->life = life;

    switch (type) {
    case 37: {
        std::uint64_t vec;
        float v[2] = {vel_x0, vel_y0};
        std::memcpy(&vec, v, sizeof vec);
        const float angle = sub_14075f480(vec, 0);
        const float vy = dt * 80.0f + vel_y0;
        p->vel_y = vy;
        p->value_14 = angle;
        if (!(vy > 0.0f)) goto check_life;
        {
            const float px = p->pos_x;
            const float py = p->pos_y;
            p->life = 0.0f;
            sub_1407b3920(SoundOwner(owner), px, py, GB_GP(const char, 0x140cb0edc),
                          GB_GP(const char, 0x140cb0eef));  // "audio/fire_pop.wav", "37 fire_pop"
            void* pool = sub_1407b3b50(owner, GB_GP(const char, 0x140cb0efb));  // "37"
            Spawn(pool, 1, p->pos_x, p->pos_y, 0.0f, 1.0f, rng);
            if (p->value_2c == 3) {
                for (int i = 32; i != 0; --i) {
                    p->value_2c = sub_14075f4c0(rng, 0, 3);
                    void* q = sub_1407b3b50(owner, GB_GP(const char, 0x140cb0efb));
                    const float y = p->pos_y;
                    const float x = p->pos_x;
                    const float r = sub_14075f560(rng, 0.0f, 360.0f);
                    Spawn(q, 0x29, x, y, r, static_cast<float>(p->value_2c), rng);
                }
                for (int i = 16; i != 0; --i) {
                    p->value_2c = sub_14075f4c0(rng, 0, 3);
                    void* q = sub_1407b3b50(owner, GB_GP(const char, 0x140cb0efb));
                    const float y = p->pos_y;
                    const float x = p->pos_x;
                    const float r = sub_14075f560(rng, 0.0f, 360.0f);
                    Spawn(q, 0x29, x, y, r, static_cast<float>(-p->value_2c), rng);
                }
            } else {
                for (int i = 32; i != 0; --i) {
                    void* q = sub_1407b3b50(owner, GB_GP(const char, 0x140cb0efb));
                    const float y = p->pos_y;
                    const float x = p->pos_x;
                    const float r = sub_14075f560(rng, 0.0f, 360.0f);
                    Spawn(q, 0x29, x, y, r, static_cast<float>(p->value_2c), rng);
                }
                for (int i = 16; i != 0; --i) {
                    void* q = sub_1407b3b50(owner, GB_GP(const char, 0x140cb0efb));
                    const float y = p->pos_y;
                    const float x = p->pos_x;
                    const float r = sub_14075f560(rng, 0.0f, 360.0f);
                    Spawn(q, 0x29, x, y, r, static_cast<float>(-p->value_2c), rng);
                }
            }
            life = p->life;
        }
        goto check_life;
    }
    case 41: {
        std::uint64_t vec;
        float v[2] = {vel_x0, vel_y0};
        std::memcpy(&vec, v, sizeof vec);
        const float angle = sub_14075f480(vec, 0);
        p->vel_y = 80.0f * dt + vel_y0;
        p->value_14 = angle;
        const float decay = dt * 50.0f;
        sub_1407a7df0(&p->vel_x, decay);
        sub_1407a7df0(&p->vel_y, decay);
        const float half = dt * 0.5f;
        const float a = p->value_18 - half;
        const float b = p->value_1c - half;
        p->value_18 = (a < 0.0f) ? 0.0f : a;  // cmpnltss/andps: NaN kept
        p->value_1c = b;
        if (0.0f < b || b != b) goto check_life;
        goto zero_life;
    }
    case 42:
    case 45: {
        if (!(5.0f > life)) return 1;
        const float a = p->value_18 + dt / -10.0f;
        const float b = p->value_1c + dt / -5.0f;
        p->value_18 = a;
        p->value_1c = b;
        if (0.0f >= a) goto zero_life;
        if (0.0f < b || b != b) goto check_life;
        goto zero_life;
    }
    case 50: {
        const float a = dt + dt + p->value_18;
        p->vel_y = -5.0f * dt + vel_y0;
        p->value_18 = (1.0f < a) ? 1.0f : a;
        if (!(1.0f > life)) {
            p->value_1c = 0.0f;
            return 1;
        }
        float acc = dt + p->value_1c;
        p->value_1c = acc;
        if (!(acc > 0.05f)) goto check_life;
        do {
            p->value_1c = acc - 0.05f;
            void* q = sub_1407b3b50(owner, GB_GP(const char, 0x140cb0efe));  // "50"
            const float x = p->pos_x;
            const float rx = sub_14075f560(rng, -8.0f, 8.0f);
            const float y = p->pos_y;
            const float ry = sub_14075f560(rng, -8.0f, 8.0f);
            Spawn(q, 2, rx + x, y + ry, 0.0f, 1.0f, rng);
            acc = p->value_1c;
        } while (acc > 0.05f);
        life = p->life;
        goto check_life;
    }
    case 69:
        p->value_1c = dt * 4.0f + p->value_1c;
        goto check_life;
    case 72: {
        p->value_18 = dt * 2.5f + p->value_18;
        if (!(0.7f > life)) return 1;
        if (!(1.0f > p->value_1c)) goto check_life;
        if (p->value_2c <= 0) goto check_life;
        p->value_1c = 2.0f;
        const float dist = sub_14075f560(rng, 15.0f, 40.0f);
        const float py = p->pos_y;
        const float ang = 3.14159f * p->value_14 / 180.0f;
        const float px = p->pos_x;
        // cosf/sinf import thunks called separately (GCC would fuse them into
        // sincosf, which the original image does not contain).
        const float c = GB_FNP(float(float), 0x1409e14f0)(ang);
        const float s = GB_FNP(float(float), 0x1409e1570)(ang);
        const float da = sub_14075f560(rng, -20.0f, 20.0f);
        p->value_14 = da + p->value_14;
        std::int32_t pick;
        if (GB_FIELD(void*, rng, 0x50) != nullptr) {
            StackFunction fn{rng, nullptr, &sub_1407b2480, reinterpret_cast<void*>(&sub_1407b25a0)};
            pick = sub_14078e820(5, &fn);
        } else {
            pick = sub_14075f4c0(rng, 0, 5);
        }
        const float y = s * dist + py;
        const float x = dist * c + px;
        if (pick == 1) {
            sub_1407b3920(SoundOwner(owner), x, y, GB_GP(const char, 0x140cb0f01),
                          GB_GP(const char, 0x140cb0f15));  // "audio/firework2.wav", "72 firework2"
        } else if (pick == 0) {
            sub_1407b3920(SoundOwner(owner), x, y, GB_GP(const char, 0x140cb0f22),
                          GB_GP(const char, 0x140cb0f36));  // "audio/firework1.wav", "72 firework1"
        }
        void* q = sub_1407b3b50(owner, GB_GP(const char, 0x140cb0f43));  // "72"
        sub_14077abe0(q, 0x48, x, y, p->value_14, static_cast<float>(p->value_2c) - 1.0f, 0.0f, 0,
                      rng, nullptr);
        life = p->life;
        goto check_life;
    }
    case 73: {
        const float vy = dt * 80.0f + vel_y0;
        p->vel_y = vy;
        if (!(vy > 0.0f)) goto check_life;
        p->life = 0.0f;
        if (GB_FIELD(void*, sub_1407b3c90(), 0x30) == nullptr)
            ThrowParticleError(GB_GP(const char, 0x140cb0f48));  // "Particle73 background owner unavailable"
        {
            char* bg = static_cast<char*>(sub_1407b3c90());
            float arg = 1.0f;
            if (GB_FIELD(void*, bg, 0x30) == nullptr) sub_140b99cb0();
            using Invoker = void (*)(void*, float*);
            GB_FIELD(Invoker, bg, 0x38)(bg + 0x20, &arg);
        }
        sub_1407b3920(SoundOwner(owner), p->pos_x, p->pos_y, GB_GP(const char, 0x140cb0f70),
                      GB_GP(const char, 0x140cb0f82));  // "audio/bigboom.wav", "73 bigboom"
        void* pool = sub_1407b3b50(owner, GB_GP(const char, 0x140cb0f8d));  // "73"
        Spawn(pool, 1, p->pos_x, p->pos_y, 0.0f, 1.0f, rng);
        for (int i = 32; i != 0; --i) {
            void* q = sub_1407b3b50(owner, GB_GP(const char, 0x140cb0f8d));
            float y = p->pos_y;
            float x = p->pos_x;
            float r = sub_14075f560(rng, 0.0f, 360.0f);
            Spawn(q, 0x48, x, y, r, 12.0f, rng);
            const std::int32_t k = sub_14075f4c0(rng, 0, 3);
            q = sub_1407b3b50(owner, GB_GP(const char, 0x140cb0f8d));
            y = p->pos_y;
            x = p->pos_x;
            r = sub_14075f560(rng, 0.0f, 360.0f);
            Spawn(q, 0x29, x, y, r, static_cast<float>(k), rng);
        }
        for (int i = 16; i != 0; --i) {
            void* q = sub_1407b3b50(owner, GB_GP(const char, 0x140cb0f8d));
            const float y = p->pos_y;
            const float x = p->pos_x;
            const float r = sub_14075f560(rng, 0.0f, 360.0f);
            Spawn(q, 0x48, x, y, r, 6.0f, rng);
        }
        life = p->life;
        goto check_life;
    }
    default: {  // 27
        const float v = -0.25f * dt + p->value_1c;
        p->value_1c = v;
        if (0.0f >= v) {
            p->life = 0.0f;
            p->vel_y = dt * 200.0f + vel_y0;
            goto kill;
        }
        p->vel_y = dt * 200.0f + vel_y0;
        goto check_life;
    }
    }

zero_life:
    p->life = 0.0f;
    goto kill;
check_life:
    if (!(0.0f >= life)) return 1;
kill:
    p->type = 0;
    return 1;
}

// 0x1407b5310: plain image draw descriptor of a particle.
std::uint64_t SpecialParticleDrawDesc(const ParticleRecord* p, ParticleDrawDesc* out) {
    const std::int32_t type = p->type;
    switch (static_cast<std::uint32_t>(type - 27) <= 0x2e ? type : -1) {
    case 27:
        ThrowParticleError(GB_GP(const char, 0x140cb1028));
    case 50:
        ThrowParticleError(GB_GP(const char, 0x140cb10b0));
    case 69:
        ThrowParticleError(GB_GP(const char, 0x140cb1128));
    case 37:
    case 41: {
        const std::int32_t frame = p->value_2c + 8;
        const float v4 = p->pos_x, v8 = p->pos_y, vc = p->value_18, v10 = p->value_14;
        const std::int32_t color = AlphaColor(255.0f * p->value_1c);
        out->frame = frame;
        out->color_14 = color;
        out->value_18 = 2;
        out->value_1c = 1;
        out->value_1e = 1;
        out->value_20 = 1;
        out->value_24 = 0;
        out->value_04 = v4;
        out->value_08 = v8;
        out->value_0c = vc;
        out->value_10 = v10;
        return 1;
    }
    case 42:
    case 45: {
        const float v4 = p->pos_x, v8 = p->pos_y, vc = p->value_18, v10 = p->value_14;
        const std::int32_t color = AlphaColor(255.0f * p->value_1c);
        out->frame = (type == 42) ? 12 : 14;
        out->color_14 = color;
        out->value_18 = 2;
        out->value_1c = 0;
        out->value_1e = 1;
        out->value_20 = 1;
        out->value_24 = 0;
        out->value_04 = v4;
        out->value_08 = v8;
        out->value_0c = vc;
        out->value_10 = v10;
        return 1;
    }
    case 72: {
        float a = p->life;
        const float v4 = p->pos_x, v8 = p->pos_y;
        const float vc = p->value_18;
        a = a + a;
        std::int32_t color = -1;
        if (!(a > 1.0f)) {
            a = a * 255.0f;
            if (a != a)
                color = static_cast<std::int32_t>(0xffffff00u);
            else if (-2147483648.0f >= a)
                color = 0x7fffff00;
            else
                color = static_cast<std::int32_t>(a) - 0x100;
        }
        out->frame = 8;
        out->value_04 = v4;
        out->value_08 = v8;
        out->value_10 = 0.0f;
        out->color_14 = color;
        out->value_18 = 4;
        out->value_1c = 1;
        out->value_1e = 1;
        out->value_20 = 1;
        out->value_24 = 0;
        out->value_0c = vc;
        return 1;
    }
    case 73: {
        const float v4 = p->pos_x, v8 = p->pos_y;
        const float vc = p->value_18;
        out->frame = 8;
        out->value_10 = 0.0f;
        out->value_04 = v4;
        out->value_08 = v8;
        out->color_14 = -1;
        out->value_18 = 4;
        out->value_1c = 1;
        out->value_1e = 1;
        out->value_20 = 1;
        out->value_24 = 0;
        out->value_0c = vc;
        return 1;
    }
    default: {
        const std::uint32_t t = static_cast<std::uint32_t>(type - 29);
        if (t > 0x26) return 0;
        const std::uint64_t mask = 0x60000a8ea1ull;
        const std::uint64_t bit = (mask >> t) & 1;
        // setb dl leaves the upper bytes of the mask in edx; eax = edx.
        const std::uint32_t r = static_cast<std::uint32_t>((mask & ~0xffull) | bit);
        if (bit) {
            out->color_14 = 0;
            out->value_18 = 0;
            out->value_1c = 0;
            out->value_20 = 1;
            out->value_24 = 0;
            out->value_1e = 0;
            out->value_04 = 0.0f;
            out->value_08 = 0.0f;
            out->value_0c = 0.0f;
            out->value_10 = 0.0f;
        }
        return r;
    }
    }
}

}  // namespace gt::world

GB_HOOK(0x1407b4640, gt::world::SpecialParticleUpdate)
GB_HOOK(0x1407b5310, gt::world::SpecialParticleDrawDesc)
