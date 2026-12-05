// Batch gt-0504 (index 503): avatar / players / pets functions at
// 0x140875ea0..0x14087690d.
//
// Both functions operate on an avatar-like object whose per-instance values
// are redirected through the owner pointer at +0x1200 (null -> the object
// itself).  Float/int properties are read and written through the original
// accessors sub_1407ca770 (get, returns the raw 32-bit value in eax) and
// sub_1407ca810 (set, raw 32-bit value in r8d).
//
// Translated from out/cache/text.dis (AT&T), text/chunks/14086abc0.asm and the
// ida-full Hex-Rays output.  0x140875ea0 has 37 Hex-Rays warnings; control flow,
// float compare directions (comiss/jna/jb), maxss/minss operand order and the
// cmpnltss/andps clamp were taken from the assembly.
#include <bit>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* ex);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);  // __cxa_throw
void sub_140ac6080(void* self, const char* msg);                  // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                                   // ~invalid_argument

// original code
std::uint32_t sub_1407ca770(void* obj, std::uint32_t key);             // property get (raw bits)
void sub_1407ca810(void* obj, std::uint32_t key, std::uint32_t bits);  // property set (raw bits)
std::int32_t sub_14075f4c0(void* rng, std::int32_t lo, std::int32_t hi);
float sub_14075f560(void* rng, float lo, float hi);
}

namespace gt::avatar {
namespace {

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

// Landing pad 0x1408766ff: __cxa_free_exception + _Unwind_Resume when the
// invalid_argument constructor throws.
[[noreturn]] void ThrowInvalidArgument(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140ac6080(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

inline char* Owner(char* self) {
    char* o = GB_FIELD(char*, self, 0x1200);
    return o != nullptr ? o : self;
}

inline float GetF(char* self, std::uint32_t key) {
    return std::bit_cast<float>(sub_1407ca770(self, key));
}

inline void SetF(char* self, std::uint32_t key, float v) {
    sub_1407ca810(self, key, std::bit_cast<std::uint32_t>(v));
}

// std::map<unsigned, T*> at ctx+0x90 (header; root at +0x98, node left +0x10,
// right +0x18, key +0x20, mapped +0x28).  Missing key -> invalid_argument.
char* MapFindOrThrow(char* ctx, std::uint32_t key) {
    char* header = ctx + 0x90;
    char* x = GB_FIELD(char*, ctx, 0x98);
    if (x == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140cc6b78));  // "Avatar jump-bob NetAvatar owner unavailable"
    char* y = header;
    while (x != nullptr) {
        char* left = GB_FIELD(char*, x, 0x10);
        char* right = GB_FIELD(char*, x, 0x18);
        if (GB_FIELD(std::uint32_t, x, 0x20) < key) {
            x = right;
        } else {
            y = x;
            x = left;
        }
    }
    if (header == y || key < GB_FIELD(std::uint32_t, y, 0x20))
        ThrowInvalidArgument(GB_GP(const char, 0x140cc6b78));
    return y;
}

inline char* MappedOrThrow(char* node) {
    char* p = GB_FIELD(char*, node, 0x28);
    if (p == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140cc6b78));
    return p;
}

// value(0x1124) += value(0xea8) * k, capped at 3.9 (written as 0x4079999a,
// *over = true) else clamped to >= 0 via cmpnltss/andps (NaN and -0.0 kept).
float StepTimer(char* self, float k, bool* over) {
    float s = GetF(self, 0x1124);
    float c = GetF(self, 0xea8);
    float v = c * k + s;
    if (v > 3.9f) {
        sub_1407ca810(self, 0x1124, 0x4079999au);
        *over = true;
        return v;
    }
    std::uint32_t bits = std::bit_cast<std::uint32_t>(v);
    if (v < 0.0f) bits = 0;
    sub_1407ca810(self, 0x1124, bits);
    *over = false;
    return std::bit_cast<float>(bits);
}

// 0x14087633d: step, then state-specific transitions for states 3 and 5.
void StepGeneral(char* self, float k, std::uint8_t st) {
    bool over;
    float r = StepTimer(self, k, &over);
    if (over) return;
    if (st == 3) {
        if (r >= 3.0f) Owner(self)[0x1128] = 1;
    } else if (st == 5) {
        if (r <= 0.0f) Owner(self)[0x1128] = 4;
    }
}

// 0x140876619
void StateFourTail(char* self, char* net_avatar) {
    if (net_avatar[0xbb] == 0) {
        Owner(self)[0x1128] = 1;
        StepGeneral(self, 0.0f, 1);
        return;
    }
    bool over;
    float r = StepTimer(self, 24.0f, &over);
    if (over || r >= 3.0f) Owner(self)[0x1128] = 5;
}

}  // namespace

void sub_140875ea0(char* self, char* ctx) {
    if (GB_FIELD(void*, ctx, 0x18) == nullptr)
        ThrowInvalidArgument(GB_GP(const char, 0x140cc6b48));  // "Avatar update SDK delta owner unavailable"

    // std::function<int()> at ctx+8 (manager +0x18, invoker +0x20).
    using Invoker = std::int32_t (*)(void*);
    std::int32_t ticks = GB_FIELD(Invoker, ctx, 0x20)(ctx + 8);
    const float* rate = GB_FIELD(const float*, ctx, 0);
    float dt = static_cast<float>(ticks) / (-0.5f * rate[3] + rate[0]);
    SetF(self, 0xea8, dt);

    if (GetF(self, 0xebc) > 0.0f) {
        float v = GetF(self, 0xebc);
        SetF(self, 0xebc, v - dt);
    }
    {
        float v = GetF(self, 0xed8);
        std::uint32_t bits = 0;
        if (v > 0.0f) bits = std::bit_cast<std::uint32_t>(v - dt);
        sub_1407ca810(self, 0xed8, bits);
    }

    // Original key table 0x140cc6e60: {0xec0, 0xec4, 0xec8, 0xecc}.
    const std::uint32_t* keys = GB_GP(const std::uint32_t, 0x140cc6e60);
    for (const std::uint32_t* it = keys; it != keys + 4; ++it) {
        std::uint32_t key = *it;
        float v = GetF(self, key);
        if (0.01f > v)
            sub_1407ca810(self, key, 0x3c23d70au);  // 0.01f
        else if (v > 2.0f)
            sub_1407ca810(self, key, 0x40000000u);  // 2.0f
    }

    {
        float target = GetF(self, 0xec8);
        float cur = GetF(self, 0xec0);
        float step = dt + dt;
        float r;
        if (cur > target) {
            float t = cur - step;
            r = (target > t) ? target : t;  // maxss target, t
        } else {
            float t = step + cur;
            r = (target < t) ? target : t;  // minss target, t
        }
        SetF(self, 0xec0, r);
    }
    {
        float cur = GetF(self, 0xec4);
        float c = GetF(self, 0xea8);
        float step = c + c;
        float target = GetF(self, 0xecc);
        float r;
        if (cur > target) {
            float t = cur - step;
            r = (target > t) ? target : t;  // maxss target, t
        } else {
            float t = step + cur;
            r = (target < t) ? target : t;  // minss target, t
        }
        SetF(self, 0xec4, r);
    }
    {
        float d = GetF(self, 0xea8);
        float acc = GetF(self, 0xeb8);
        SetF(self, 0xeb8, d + acc);
    }
    if (GetF(self, 0xeb8) > 1.1f) {
        if (sub_14075f4c0(ctx + 0x28, 0, 2) != 0) SetF(self, 0xeb8, sub_14075f560(ctx + 0x28, -3.0f, 0.6f));
    }
    sub_1407ca810(self, 0xdfc, 0);
    sub_1407ca810(self, 0xe00, 0);

    char* o = Owner(self);
    if (o[0xe0b] != 0) {
        o[0x1128] = 0;
        bool over;
        StepTimer(self, 16.0f, &over);
        return;
    }

    std::uint8_t st = static_cast<std::uint8_t>(o[0x1128]);
    switch (st) {
        case 0:
            o[0x1128] = 1;
            [[fallthrough]];
        case 1: {
            std::uint32_t key = sub_1407ca770(self, 0x111c);
            bool over;
            if (key == 0) {
                StepTimer(self, -16.0f, &over);
                return;
            }
            char* net = MappedOrThrow(MapFindOrThrow(ctx, key));
            if (net[0xbb] == 0 ||
                static_cast<std::uint16_t>(sub_1407ca770(self, 0xc)) != 0x6f8) {
                StepTimer(self, -16.0f, &over);
                return;
            }
            Owner(self)[0x1128] = 4;
            net = MappedOrThrow(MapFindOrThrow(ctx, key));
            StateFourTail(self, net);
            return;
        }
        case 2: {
            bool over;
            float r = StepTimer(self, -90.0f, &over);
            if (over) return;
            if (r <= 0.0f) Owner(self)[0x1128] = 3;
            return;
        }
        case 3: {
            bool over;
            float r = StepTimer(self, 48.0f, &over);
            if (over || r >= 3.0f) Owner(self)[0x1128] = 1;
            return;
        }
        case 4: {
            std::uint32_t key = sub_1407ca770(self, 0x111c);
            if (key == 0) {
                Owner(self)[0x1128] = 1;
                StepGeneral(self, 0.0f, 1);
                return;
            }
            char* net = MappedOrThrow(MapFindOrThrow(ctx, key));
            StateFourTail(self, net);
            return;
        }
        default:
            StepGeneral(self, st == 5 ? -24.0f : 0.0f, st);
            return;
    }
}

// Returns self in rax (mov %rcx,%rax).  Every store re-reads the +0x1200 owner.
char* sub_140876740(char* self) {
    Owner(self)[0xe24] = 1;
    char* o = Owner(self);
    std::uint8_t was = static_cast<std::uint8_t>(o[0xe38]);
    o[0xe61] = (was == 0);
    std::uint32_t a, b;
    if (was != 0) {
        a = 0xc0000000u;
        b = 0;
    } else {
        a = 0;
        b = 0xc0000000u;
    }
    Owner(self)[0xe48] = 0;
    Owner(self)[0xe49] = 0;
    std::uint8_t ha = static_cast<std::uint8_t>(a >> 24);
    Owner(self)[0xe4a] = 0;
    Owner(self)[0xe4b] = static_cast<char>(ha);
    Owner(self)[0xe50] = 0;
    Owner(self)[0xe51] = 0;
    std::uint8_t hb = static_cast<std::uint8_t>(b >> 24);
    Owner(self)[0xe52] = 0;
    Owner(self)[0xe53] = static_cast<char>(hb);
    Owner(self)[0xe44] = 0;
    Owner(self)[0xe45] = 0;
    Owner(self)[0xe46] = 0;
    Owner(self)[0xe47] = static_cast<char>(ha);
    Owner(self)[0xe4c] = 0;
    Owner(self)[0xe4d] = 0;
    Owner(self)[0xe4e] = 0;
    Owner(self)[0xe4f] = static_cast<char>(hb);
    Owner(self)[0xe38] = static_cast<char>(1 - was);
    return self;
}

}  // namespace gt::avatar

GB_HOOK(0x140875ea0, gt::avatar::sub_140875ea0)
GB_HOOK(0x140876740, gt::avatar::sub_140876740)
