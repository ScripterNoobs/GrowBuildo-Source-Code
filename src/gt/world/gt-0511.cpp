// Batch gt-0511 (index 510): gt-app functions at 0x1408978c0..0x14089e9a4.
//
// Background layer classes ("Background_Desert", "Background_Harvest",
// "Background_Jungle", "Background_Mars", "Background_Night",
// "Background_NightSnow", "Background_Pagoda"); typeinfo names seen in the
// std::function managers: gt::BackgroundNightSnow::Update()::{lambda()#1},
// gt::BgSnowRandom(gt::BackgroundHost&)::{lambda(int,int)#1} and
// {lambda(float,float)#1}.
//
// Converted here: name getters, resize handlers (tile-map size * 32 into
// +0x34, view width / 1024 into +0x24/+0x28), handle-releasing complete and
// deleting destructors, three std::function managers, a scroll setter, the
// "addcloud"/"addballoon" console-command dispatcher (0x14089de60) and the
// per-frame draw of the night-snow style background (0x14089e370).
// The large drawing / construction functions of the batch are listed as
// skipped in work/manifest/batch_510.json.
//
// Translated from out/cache/text.dis (objdump of the original .text);
// Hex-Rays (ida-full) used as a hint only.  Float constants and strings are
// read from the original image.  Struct-returning virtuals (slot 0x90) are
// written with their hidden result pointer.  Handle objects released through
// vtable slot 0x38 are laid out as {owner*, id(u64), flag(u8)}.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call

// original code
void* sub_140408070(void* map, const char* key);                  // returns std::function* (lookup by name)
std::uint32_t sub_14010df00(const char* s);                       // strtoul base 16 with errno checks
std::uint32_t sub_140835090(const char* s);                       // strtol base 10 with errno checks
void sub_1408974b0(void* self, float a, float b, float c, std::uint32_t flag);
void sub_140899c60(void* self, float a, std::uint32_t b, float c, std::uint32_t d, std::uint32_t flag);
std::uint64_t sub_14089cf00(void* self, void* args);
void sub_14089c1f0(void* self);
void sub_14089c560(void* self, int layer, float a, float b);
void sub_1408cbb10(void* layer, float* pos, float alpha, float lo, float hi);
void sub_140401bf0();                                             // compared by address only
void sub_140402c60(void* self, void* id, float a, float b, std::uint32_t s20, std::uint32_t s28,
                   std::uint64_t s30, std::uint32_t s38, std::uint32_t s40, std::uint32_t s48,
                   std::uint64_t s50, std::uint32_t s58, std::uint32_t s60, std::uint32_t s68);
void sub_140403a80();                                             // compared by address only
}

namespace gt::world {

namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;

#define F(T, P, OFF) GB_FIELD(T, P, OFF)

struct Rect16 {
    float v[4];
};

inline float AsFloat(u32 u) {
    float f;
    std::memcpy(&f, &u, 4);
    return f;
}

// Release of a {owner*, id, flag} handle stored at `off` (owner vtable slot 0x38).
inline u64 ReleaseHandleAt(void* self, std::uintptr_t off) {
    void* owner = F(void*, self, off);
    u64 id = F(u64, self, off + 8);
    u32 flag = F(u8, self, off + 0x10);
    return GB_VCALL(u64(void*, u64, u32), owner, 0x38)(owner, id, flag);
}

// int(tile-map size) pair -> float * {c0, c1}, stored at +0x34; +0x2c cleared.
inline void StoreScaledSize(void* self, u64 packed, std::uint64_t cva) {
    std::int32_t lo = static_cast<std::int32_t>(static_cast<u32>(packed));
    std::int32_t hi = static_cast<std::int32_t>(static_cast<u32>(packed >> 32));
    F(u64, self, 0x2c) = 0;
    float x = static_cast<float>(lo) * GB_G(float, cva);
    float y = static_cast<float>(hi) * GB_G(float, cva + 4);
    F(float, self, 0x34) = x;
    F(float, self, 0x38) = y;
}

// Shared body of 0x14089e010 / 0x14089e0b0.
inline void* ResizeCommon(void* self, bool resized) {
    if (resized) {
        void* host = F(void*, self, 8);
        u64 sz = GB_VCALL(u64(void*), host, 0xa8)(host);
        StoreScaledSize(self, sz, 0x140cc9e40);
    }
    void* host = F(void*, self, 8);
    Rect16 r;
    void* ret = GB_VCALL(void*(Rect16*, void*), host, 0x90)(&r, host);
    if (F(u8, self, 0x14) != 0) {
        float v = (r.v[2] - r.v[0]) * GB_G(float, 0x140cc9e30);
        F(float, self, 0x24) = v;
        F(float, self, 0x28) = v;
    }
    return ret;
}

// libstdc++ _Function_base manager for an empty/locally stored lambda.
inline bool LambdaManager(void** dest, void** src, int op, std::uint64_t typeinfo_va) {
    if (op == 0) {
        *dest = GB_GP(char, typeinfo_va);
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return false;
}

// Saturating float -> int (NaN -> 0) as inlined by the original.
inline std::int32_t SatToInt(float v) {
    if (v != v) return 0;
    if (v >= GB_G(float, 0x140cc9e78)) return 0x7fffffff;
    if (GB_G(float, 0x140cc9e7c) >= v) return static_cast<std::int32_t>(0x80000000u);
    return static_cast<std::int32_t>(v);
}

}  // namespace

// 0x14089ba40: resize handler; tile-map size via host vtable slot 0xa8, which
// is devirtualised to the "tile map size" std::function of the app.
void ResizeTileMap_14089ba40(void* self, bool resized) {
    if (!resized) return;
    void* host = F(void*, self, 8);
    auto slot = GB_VCALL(u64(void*), host, 0xa8);
    u64 sz;
    if (reinterpret_cast<void*>(slot) == reinterpret_cast<void*>(&sub_140403a80)) {
        void* fn = sub_140408070(static_cast<char*>(host) + 0xb0, GB_GP(const char, 0x140cc8e30));
        if (F(void*, fn, 0x10) == nullptr) sub_140b99cb0();
        using Invoker = u64 (*)(void*);
        sz = F(Invoker, fn, 0x18)(fn);
    } else {
        sz = slot(host);
    }
    StoreScaledSize(self, sz, 0x140cc91f0);
}

// 0x14089c530: deleting destructor (complete dtor 0x14089c1f0, size 0x70).
void DeletingDtor_14089c530(void* self) {
    sub_14089c1f0(self);
    sub_140af1ff0(self, 0x70);
}

// 0x14089de60: console command handler: "addcloud" / "addballoon", else the
// generic handler 0x14089cf00.
u64 HandleCommand_14089de60(void* self, void* args) {
    char* s = F(char*, args, 0);  // std::string[]: data +0, size +8, stride 0x20
    u64 len = F(u64, s, 8);
    if (len == 8) {
        if (F(u64, F(char*, s, 0), 0) != 0x64756f6c63646461ull)  // "addcloud"
            return sub_14089cf00(self, args);
        u32 flag = 0;
        if (F(u64, s, 0x88) == 1) flag = F(char, F(char*, s, 0x80), 0) == '1';
        u32 c = sub_14010df00(F(const char*, s, 0x60));
        u32 b = sub_14010df00(F(const char*, F(char*, args, 0), 0x40));
        u32 a = sub_14010df00(F(const char*, F(char*, args, 0), 0x20));
        sub_1408974b0(self, AsFloat(a), AsFloat(b), AsFloat(c), flag);
        return 1;
    }
    if (len == 10 && F(u64, F(char*, s, 0), 0) == 0x6f6c6c6162646461ull &&  // "addballo"
        F(std::uint16_t, F(char*, s, 0), 8) == 0x6e6f) {                     // "on"
        u32 flag = 0;
        if (F(u64, s, 0xa8) == 1) flag = F(char, F(char*, s, 0xa0), 0) == '1';
        u32 d = sub_14010df00(F(const char*, s, 0x80));
        u32 c = sub_14010df00(F(const char*, F(char*, args, 0), 0x60));
        u32 b = sub_140835090(F(const char*, F(char*, args, 0), 0x40));
        u32 a = sub_14010df00(F(const char*, F(char*, args, 0), 0x20));
        sub_140899c60(self, AsFloat(a), b, AsFloat(c), d, flag);
        return 1;
    }
    return sub_14089cf00(self, args);
}

const char* BackgroundDesertName_14089e000() { return GB_GP(const char, 0x140cc9340); }
void* BackgroundDesertResize_14089e010(void* self, bool resized) { return ResizeCommon(self, resized); }
const char* BackgroundHarvestName_14089e0a0() { return GB_GP(const char, 0x140cc9352); }
void* BackgroundHarvestResize_14089e0b0(void* self, bool resized) { return ResizeCommon(self, resized); }
const char* BackgroundJungleName_14089e140() { return GB_GP(const char, 0x140cc9365); }

// 0x14089e160: copy a float pair to +0x24/+0x28.
void SetScroll_14089e160(void* self, const float* v) {
    F(float, self, 0x24) = v[0];
    F(float, self, 0x28) = v[1];
}

// 0x14089e180: complete destructor (vtable from .refptr 0x140d08260, one handle at +0x18).
u64 Dtor_14089e180(void* self) {
    F(char*, self, 0) = GB_G(char*, 0x140d08260) + 0x10;
    return ReleaseHandleAt(self, 0x18);
}

const char* BackgroundMarsName_14089e1b0() { return GB_GP(const char, 0x140cc9377); }
const char* BackgroundNightName_14089e1c0() { return GB_GP(const char, 0x140cc9387); }

// 0x14089e1d0: complete destructor (vtable 0x140cc9e20, handles +0x48, +0x30, +0x18).
u64 Dtor_14089e1d0(void* self) {
    F(void*, self, 0) = GB_GP(char, 0x140cc9e20);
    ReleaseHandleAt(self, 0x48);
    ReleaseHandleAt(self, 0x30);
    return ReleaseHandleAt(self, 0x18);
}

const char* BackgroundNightSnowName_14089e230() { return GB_GP(const char, 0x140cc9398); }

bool NightSnowUpdateLambdaManager_14089e240(void** dest, void** src, int op) {
    return LambdaManager(dest, src, op, 0x140cc9e00);
}
bool BgSnowRandomIntLambdaManager_14089e280(void** dest, void** src, int op) {
    return LambdaManager(dest, src, op, 0x140cc9df0);
}
bool BgSnowRandomFloatLambdaManager_14089e2c0(void** dest, void** src, int op) {
    return LambdaManager(dest, src, op, 0x140cc9de0);
}

// 0x14089e300: complete destructor (vtable from .refptr 0x140d081a0, handles +0x48, +0x30, +0x18).
u64 Dtor_14089e300(void* self) {
    F(char*, self, 0) = GB_G(char*, 0x140d081a0) + 0x10;
    ReleaseHandleAt(self, 0x48);
    ReleaseHandleAt(self, 0x30);
    return ReleaseHandleAt(self, 0x18);
}

const char* BackgroundPagodaName_14089e360() { return GB_GP(const char, 0x140cc93ad); }

// 0x14089e370: per-frame draw (background fill, sprite at +0x40, sorted cloud
// layer at +0x60 drawn in four depth bands with three layers in between,
// fade-out overlay while +0x18 > 0).
void Draw_14089e370(void* self, float* pos, float alpha) {
    {
        void* host = F(void*, self, 8);
        Rect16 r;
        GB_VCALL(void*(Rect16*, void*), host, 0x90)(&r, host);
        host = F(void*, self, 8);
        u32 color = (F(u8, self, 0x68) == 0 ? 0x553c00u : 0u) - 0xd7ddb01u;
        GB_VCALL(void(void*, Rect16*, u32), host, 0x80)(host, &r, color);
    }
    float c50 = GB_G(float, 0x140cc9e50);
    if (c50 >= alpha) return;

    void* spr = F(void*, self, 0x40);
    float f1c = F(float, self, 0x1c);
    float b = c50 * F(float, self, 0x20);
    float s = f1c / GB_G(float, 0x140cc9e54);
    s = s / GB_G(float, 0x140cc9e58);
    float a = f1c * GB_G(float, 0x140cc9e5c);
    u32 sb;
    std::memcpy(&sb, &s, 4);
    u64 scale = (static_cast<u64>(sb) << 32) | sb;
    auto slot = GB_VCALL(void(void*, void*, float, float, u32, u32, u64, u32, u32, u32, u64, u32, u32, u32, u32),
                         spr, 0x70);
    void* id = F(void*, self, 0x48);
    if (reinterpret_cast<void*>(slot) == reinterpret_cast<void*>(&sub_140401bf0)) {
        sub_140402c60(spr, id, a, b, 0, 0, scale, 0, 0xffffffffu, 0, 0, 0, 0, 0);
    } else {
        slot(spr, id, a, b, 0, 0, scale, 0, 0xffffffffu, 0, 0, 0, 0, 0, 0);
    }

    void* layer = F(void*, self, 0x60);
    char* base = F(char*, layer, 0x40);
    if (F(char*, layer, 0x48) != base) {
        // bubble sort of the 28-byte cloud records by the float at +0x10
        u32 last = F(u32, layer, 0x38) - 1;
        bool sorted;
        do {
            sorted = true;
            for (u32 i = 0; i < last; ++i) {
                char* p = base + static_cast<u64>(i) * 0x1c;
                char* q = base + static_cast<u64>(i + 1) * 0x1c;
                float pv = F(float, p, 0x10);
                if (F(float, q, 0x10) >= pv) continue;
                u8 b14 = F(u8, p, 0x14);
                u64 q8 = F(u64, p, 8);
                u64 q0 = F(u64, p, 0);
                u32 d18 = F(u32, p, 0x18);
                std::memcpy(p, q, 0x1c);
                F(u8, q, 0x14) = b14;
                F(u64, q, 8) = q8;
                F(u32, q, 0x18) = d18;
                F(u64, q, 0) = q0;
                F(float, q, 0x10) = pv;
                sorted = false;
            }
        } while (!sorted);
    }

    sub_1408cbb10(layer, pos, alpha, 0.0f, AsFloat(0x3e4ccccd));
    sub_14089c560(self, 0, GB_G(float, 0x140cc9e64), *pos);
    sub_1408cbb10(F(void*, self, 0x60), pos, alpha, GB_G(float, 0x140cc9e60), AsFloat(0x3ecccccd));
    sub_14089c560(self, 1, GB_G(float, 0x140cc9e6c), *pos);
    sub_1408cbb10(F(void*, self, 0x60), pos, alpha, GB_G(float, 0x140cc9e68), AsFloat(0x3f19999a));
    sub_14089c560(self, 2, GB_G(float, 0x140cc9e70), *pos);
    sub_1408cbb10(F(void*, self, 0x60), pos, alpha, GB_G(float, 0x140cc9f40), AsFloat(0x3f800000));

    float c255 = GB_G(float, 0x140cc9e74);
    if (SatToInt(F(float, self, 0x18) * c255) <= 0) return;
    void* host = F(void*, self, 8);
    Rect16 r;
    GB_VCALL(void*(Rect16*, void*), host, 0x90)(&r, host);
    float v = c255 * F(float, self, 0x18);
    u32 color = static_cast<u32>(SatToInt(v)) - 0x100u;
    GB_VCALL(void(void*, Rect16*, u32), host, 0x80)(host, &r, color);
    std::int32_t dt = GB_VCALL(std::int32_t(void*), host, 0x98)(host);
    F(float, self, 0x18) = static_cast<float>(dt) / GB_G(float, 0x140cc9e80) + F(float, self, 0x18);
}

// 0x14089e760: deleting destructor (handles +0x88, +0x70, +0x58, +0x40, then
// base-class part: owner +8 slot 0x28 with id +0x10; size 0xa0).
void DeletingDtor_14089e760(void* self) {
    F(char*, self, 0) = GB_G(char*, 0x140d08180) + 0x10;
    ReleaseHandleAt(self, 0x88);
    ReleaseHandleAt(self, 0x70);
    ReleaseHandleAt(self, 0x58);
    ReleaseHandleAt(self, 0x40);
    char* vt = GB_G(char*, 0x140d08010) + 0x10;
    void* owner = F(void*, self, 8);
    u32 id = F(u32, self, 0x10);
    F(char*, self, 0) = vt;
    GB_VCALL(void(void*, u32), owner, 0x28)(owner, id);
    sub_140af1ff0(self, 0xa0);
}

// 0x14089e800: deleting destructor of 0x14089e180 (size 0x30).
void DeletingDtor_14089e800(void* self) {
    F(char*, self, 0) = GB_G(char*, 0x140d08260) + 0x10;
    ReleaseHandleAt(self, 0x18);
    sub_140af1ff0(self, 0x30);
}

// 0x14089e840: deleting destructor of 0x14089e1d0 (size 0x60).
void DeletingDtor_14089e840(void* self) {
    F(void*, self, 0) = GB_GP(char, 0x140cc9e20);
    ReleaseHandleAt(self, 0x48);
    ReleaseHandleAt(self, 0x30);
    ReleaseHandleAt(self, 0x18);
    sub_140af1ff0(self, 0x60);
}

// 0x14089e8a0: deleting destructor of 0x14089e300 (size 0x60).
void DeletingDtor_14089e8a0(void* self) {
    F(char*, self, 0) = GB_G(char*, 0x140d081a0) + 0x10;
    ReleaseHandleAt(self, 0x48);
    ReleaseHandleAt(self, 0x30);
    ReleaseHandleAt(self, 0x18);
    sub_140af1ff0(self, 0x60);
}

// 0x14089e910: complete destructor: pops and frees every heap handle
// (0x18 bytes) of the vector at +0x18..+0x28, then frees its storage.
void Dtor_14089e910(void* self) {
    F(char*, self, 0) = GB_G(char*, 0x140d08270) + 0x10;
    void** b = F(void**, self, 0x18);
    void** e = F(void**, self, 0x20);
    if (b == e) {
        if (b == nullptr) return;
    } else {
        for (;;) {
            void** ne = e - 1;
            void* h = *ne;
            F(void**, self, 0x20) = ne;
            if (h != nullptr) {
                void* owner = F(void*, h, 0);
                GB_VCALL(void(void*, u64, u32), owner, 0x38)(owner, F(u64, h, 8), F(u8, h, 0x10));
                sub_140af1ff0(h, 0x18);
                ne = F(void**, self, 0x20);
                b = F(void**, self, 0x18);
                if (b == ne) {
                    if (b == nullptr) return;
                    break;
                }
            } else {
                b = F(void**, self, 0x18);
                if (b == ne) break;
            }
            e = ne;
        }
    }
    sub_140af1ff0(b, static_cast<u64>(F(char*, self, 0x28) - reinterpret_cast<char*>(b)));
}

#undef F

}  // namespace gt::world

GB_HOOK(0x14089ba40, gt::world::ResizeTileMap_14089ba40)
GB_HOOK(0x14089c530, gt::world::DeletingDtor_14089c530)
GB_HOOK(0x14089de60, gt::world::HandleCommand_14089de60)
GB_HOOK(0x14089e000, gt::world::BackgroundDesertName_14089e000)
GB_HOOK(0x14089e010, gt::world::BackgroundDesertResize_14089e010)
GB_HOOK(0x14089e0a0, gt::world::BackgroundHarvestName_14089e0a0)
GB_HOOK(0x14089e0b0, gt::world::BackgroundHarvestResize_14089e0b0)
GB_HOOK(0x14089e140, gt::world::BackgroundJungleName_14089e140)
GB_HOOK(0x14089e160, gt::world::SetScroll_14089e160)
GB_HOOK(0x14089e180, gt::world::Dtor_14089e180)
GB_HOOK(0x14089e1b0, gt::world::BackgroundMarsName_14089e1b0)
GB_HOOK(0x14089e1c0, gt::world::BackgroundNightName_14089e1c0)
GB_HOOK(0x14089e1d0, gt::world::Dtor_14089e1d0)
GB_HOOK(0x14089e230, gt::world::BackgroundNightSnowName_14089e230)
GB_HOOK(0x14089e240, gt::world::NightSnowUpdateLambdaManager_14089e240)
GB_HOOK(0x14089e280, gt::world::BgSnowRandomIntLambdaManager_14089e280)
GB_HOOK(0x14089e2c0, gt::world::BgSnowRandomFloatLambdaManager_14089e2c0)
GB_HOOK(0x14089e300, gt::world::Dtor_14089e300)
GB_HOOK(0x14089e360, gt::world::BackgroundPagodaName_14089e360)
GB_HOOK(0x14089e370, gt::world::Draw_14089e370)
GB_HOOK(0x14089e760, gt::world::DeletingDtor_14089e760)
GB_HOOK(0x14089e800, gt::world::DeletingDtor_14089e800)
GB_HOOK(0x14089e840, gt::world::DeletingDtor_14089e840)
GB_HOOK(0x14089e8a0, gt::world::DeletingDtor_14089e8a0)
GB_HOOK(0x14089e910, gt::world::Dtor_14089e910)
