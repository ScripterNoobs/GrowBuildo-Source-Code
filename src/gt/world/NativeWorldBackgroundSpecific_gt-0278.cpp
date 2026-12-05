// Batch gt-0278 (index 277): gt-app functions at 0x1403fd9f0..0x1403fe730.
//
// Mostly std::function plumbing of NativeWorldBackgroundSpecific (typeinfo
// strings of the lambda managers): lambda managers of
// NativeWorldBackgroundSpecific::BindPineappleRender / ForceBackground, the
// invokers of the lambdas built in the constructor
// NativeWorldBackgroundSpecific(Services) (sub_1403f7ba0) and in
// BindPineappleRender (sub_1403faf30), a few small accessors, two angle
// helpers, and deleting/complete destructor thunks.
//
// The lambdas capture `this` (NativeWorldBackgroundSpecific*).  Its first
// 0x100 bytes hold the Services std::functions (libstdc++ layout: storage
// +0x00, manager +0x10, invoker +0x18), filled by the callers at 0x1401dd3e5 /
// 0x1401e0ea5 with the invokers 0x14024bb00 (+0x00, returns a camera pointer),
// 0x14024bbc0 (+0x20, float), 0x14024bcb0 (+0x80, float), 0x14024e1e0 (+0xc0,
// 64-bit result of sub_1401d8ec0) and 0x14024e1f0 (+0xe0, int, "GameLogic time
// of day").  Those inner return types decide the return register of the
// tail-calling invokers below (xmm0 for float, rax otherwise).
//
// Translated from text/chunks/1403f4b40.asm (lines 7042..7990) and the
// ida-full Hex-Rays output.  Fields are reached through GB_FIELD with the
// observed offsets; no struct is owned by this file.
#include <cmath>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);          // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                  // __cxa_allocate_exception
[[noreturn]] void sub_140af2760(void* obj, void* tinfo, void (*dtor)(void*));  // __cxa_throw
void sub_140af2410(void* obj);                            // __cxa_free_exception
void sub_140abd5c0(void* self, const char* what);         // std::runtime_error::runtime_error(const char*)
void sub_140abd840(void* self);                           // std::runtime_error::~runtime_error
[[noreturn]] void sub_140b99cb0();                        // std::__throw_bad_function_call
float atan2f(float y, float x);                           // import thunk 0x1409e14d0

// original code
void* sub_1408165d0(void* result, void* a2, void* a3, std::uint32_t a4);
}

namespace gt::world {
namespace {

using FnF = float (*)(void*);
using FnP = void* (*)(void*);
using FnU64 = std::uint64_t (*)(void*);
using FnI32 = std::int32_t (*)(void*);
using FnSheet = std::uint32_t (*)(void*, void*, bool*);

struct ExceptionAllocGuard {
    void* obj;
    ~ExceptionAllocGuard() {
        if (obj != nullptr) sub_140af2410(obj);
    }
};

// throw std::runtime_error(<original literal>): allocate, construct (the
// landing pad frees the exception object if the constructor throws), throw.
[[noreturn]] void ThrowRuntimeError(const char* what) {
    void* exc = sub_140af2120(16);
    {
        ExceptionAllocGuard ge{exc};
        sub_140abd5c0(exc, what);
        ge.obj = nullptr;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a80), &sub_140abd840);
}

}  // namespace

// ---------------------------------------------------------------------------
// std::function _M_manager of locally stored, trivially copyable lambdas that
// capture one pointer (the 0x1403fdbb0 lambda is an empty 1-byte functor).
//   op 0 (__get_type_info): *dest = &typeinfo
//   op 1 (__get_functor_ptr): *dest = src
//   op 2 (__clone_functor): copy the functor
//   op 3 (__destroy_functor): nothing
// Always returns false.
#define GB_PTR_LAMBDA_MANAGER(NAME, TYPEINFO_VA)                                     \
    bool NAME(void** dest, void** src, std::int32_t op) {                            \
        if (op == 0) {                                                               \
            *dest = GB_GP(void, TYPEINFO_VA);                                        \
            return false;                                                            \
        }                                                                            \
        if (op == 1) {                                                               \
            *dest = src;                                                             \
        } else if (op == 2) {                                                        \
            *dest = *src;                                                            \
        }                                                                            \
        return false;                                                                \
    }

// typeinfo for BindPineappleRender()::{lambda(unsigned int)#2}
GB_PTR_LAMBDA_MANAGER(LambdaManager_1403fd9f0, 0x140c46ed0)
// typeinfo for BindPineappleRender()::{lambda(gt::WorldCameraImage const&)#1}
GB_PTR_LAMBDA_MANAGER(LambdaManager_1403fda30, 0x140c46ec0)
// typeinfo for BindPineappleRender()::{lambda()#5}
GB_PTR_LAMBDA_MANAGER(LambdaManager_1403fda70, 0x140c46eb0)
// typeinfo for BindPineappleRender()::{lambda()#6}
GB_PTR_LAMBDA_MANAGER(LambdaManager_1403fdab0, 0x140c46ea0)
// typeinfo for BindPineappleRender()::{lambda()#7}
GB_PTR_LAMBDA_MANAGER(LambdaManager_1403fdaf0, 0x140c46e90)
// typeinfo for BindPineappleRender()::{lambda(unsigned int,bool)#1}
GB_PTR_LAMBDA_MANAGER(LambdaManager_1403fdb30, 0x140c46e80)
// typeinfo for ForceBackground(...)::{lambda()#1}
GB_PTR_LAMBDA_MANAGER(LambdaManager_1403fdb70, 0x140c46e70)
// typeinfo for ForceBackground(...)::{lambda(unsigned int,unsigned int)#1}
GB_PTR_LAMBDA_MANAGER(LambdaManager_1403fdbf0, 0x140c46e50)
// typeinfo for ForceBackground(...)::{lambda()#2}
GB_PTR_LAMBDA_MANAGER(LambdaManager_1403fdc30, 0x140c46e40)

#undef GB_PTR_LAMBDA_MANAGER

// 0x1403fdbb0: manager of an empty (1-byte) lambda; clone copies one byte.
bool LambdaManager_1403fdbb0(void** dest, std::uint8_t* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c46e60);
        return false;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *reinterpret_cast<std::uint8_t*>(dest) = *src;
    }
    return false;
}

// ---------------------------------------------------------------------------
// Small accessors.

// 0x1403fdc70
void* Get_08(void* self) { return GB_FIELD(void*, self, 0x8); }

// 0x1403fdc80
void* Addr_08_a(void* self) { return static_cast<std::uint8_t*>(self) + 0x8; }

// 0x1403fdc90
void* Addr_08_b(void* self) { return static_cast<std::uint8_t*>(self) + 0x8; }

// 0x1403fdca0: empty function (not hooked: entry is only 1 byte).
void Nop_1403fdca0() {}

// 0x1403fdd10
void Set_44(void* self, std::int32_t v) { GB_FIELD(std::int32_t, self, 0x44) = v; }

// 0x1403fdd20: stores a 2D cell count and the resulting cell size (float).
std::int32_t SetGrid_84(void* self, std::int32_t nx, std::int32_t ny) {
    std::int32_t w = GB_FIELD(std::int32_t, self, 0x34);
    GB_FIELD(std::int32_t, self, 0x84) = nx;
    std::int32_t qx = w / nx;
    GB_FIELD(std::int32_t, self, 0x88) = ny;
    std::int32_t qy = GB_FIELD(std::int32_t, self, 0x38) / ny;
    GB_FIELD(float, self, 0x8c) = static_cast<float>(qx);
    GB_FIELD(float, self, 0x90) = static_cast<float>(qy);
    return qy;
}

// 0x1403fdd60: {(float)*g_a0, (float)*g_b0} packed in rax (two ints reached
// through the .refptr slots 0x140d099a0 / 0x140d099b0).
std::uint64_t ScreenSizeF_1403fdd60() {
    std::int32_t y = *GB_G(std::int32_t*, 0x140d099b0);
    std::int32_t x = *GB_G(std::int32_t*, 0x140d099a0);
    float fx = static_cast<float>(x);
    float fy = static_cast<float>(y);
    std::uint32_t bx, by;
    __builtin_memcpy(&bx, &fx, 4);
    __builtin_memcpy(&by, &fy, 4);
    return static_cast<std::uint64_t>(bx) | (static_cast<std::uint64_t>(by) << 32);
}

// 0x1403fdd90: angle in degrees from b to a; a and b are float2 passed by
// value (x low, y high).  The first argument is unused.
float AngleDeg_1403fdd90(void* /*unused*/, std::uint64_t a, std::uint64_t b) {
    std::uint32_t ax = static_cast<std::uint32_t>(a), ay = static_cast<std::uint32_t>(a >> 32);
    std::uint32_t bx = static_cast<std::uint32_t>(b), by = static_cast<std::uint32_t>(b >> 32);
    float fax, fay, fbx, fby;
    __builtin_memcpy(&fax, &ax, 4);
    __builtin_memcpy(&fay, &ay, 4);
    __builtin_memcpy(&fbx, &bx, 4);
    __builtin_memcpy(&fby, &by, 4);
    float dx = fax - fbx;
    float dy = fay - fby;
    return atan2f(dy, dx) * 180.0f / 3.1415927f;
}

// 0x1403fddd0: step angle `cur` toward `target` (degrees) by at most
// `max_step`, wrapping through 0/360.  The first argument is unused.
float StepAngle_1403fddd0(void* /*unused*/, float cur, float target, float max_step) {
    float d = std::fabs(target - cur);
    float s = (d < max_step) ? d : max_step;  // minss d, max_step
    if (180.0f > d) {
        if (target > cur) return s + cur;
        return cur - s;
    }
    if (cur > target) {
        float r = s + cur;
        while (r >= 360.0f) r = r - 360.0f;
        return r;
    }
    float r = cur - s;
    if (0.0f > r) r = r + 360.0f;
    return r;
}

// 0x1403fde60: find the next entry (stride 0xf8) of the vector at
// (*cap[1])+0x68 whose u16 at +0x14 equals *key, starting at *index.
void* FindNextByU16_1403fde60(void** cap, const std::int32_t* key, std::uint32_t* index) {
    std::uint64_t i = *index;
    std::uint8_t* owner = static_cast<std::uint8_t*>(cap[1]);
    std::uint32_t next = static_cast<std::uint32_t>(i);
    std::uint8_t* begin = GB_FIELD(std::uint8_t*, owner, 0x68);
    std::int64_t diff = GB_FIELD(std::uint8_t*, owner, 0x70) - begin;
    std::uint64_t count = static_cast<std::uint64_t>(diff >> 3) * 0xef7bdef7bdef7bdfull;
    if (i < count) {
        std::int32_t k = *key;
        do {
            std::uint8_t* e = begin + i * 0xf8;
            ++next;
            if (static_cast<std::uint32_t>(k) == GB_FIELD(std::uint16_t, e, 0x14)) {
                std::uint8_t* res = static_cast<std::uint8_t*>(cap[0]);
                std::uint8_t flag = GB_FIELD(std::uint8_t, e, 0xa0);
                *index = next;
                std::uint32_t v = (flag == 0) ? 0u : next;
                GB_FIELD(std::int32_t, res, 0xad8) = k;
                GB_FIELD(std::uint32_t, res, 0xadc) = v;
                return res + 0xad8;
            }
            i = next;
        } while (i < count);
    }
    *index = 0;
    return nullptr;
}

// ---------------------------------------------------------------------------
// Destructors (vtables stay original).

// 0x1403fdcb0: complete-object destructor reached through the second base
// (this = full object + 8): restore both vptrs, then destroy the member at
// +8 through its own vtable slot 0.
void DtorThunk_1403fdcb0(std::uint8_t* self) {
    GB_FIELD(std::uint64_t, self, -0x8) = GB_G(std::uint64_t, 0x140c474f8);
    GB_FIELD(const void*, self, 0x0) = GB_GP(const void, 0x140c47138);
    void* sub = self + 0x8;
    GB_VCALL(void(void*), sub, 0x0)(sub);
}

// 0x1403fdce0
void DtorThunk_1403fdce0(std::uint8_t* self) {
    GB_FIELD(std::uint64_t, self, -0x8) = GB_G(std::uint64_t, 0x140c47500);
    GB_FIELD(const void*, self, 0x0) = GB_GP(const void, 0x140c471b0);
    void* sub = self + 0x8;
    GB_VCALL(void(void*), sub, 0x0)(sub);
}

// 0x1403fdef0: deleting destructor of a 0x10-byte holder of an owned
// polymorphic pointer at +8.
void DeletingDtor_1403fdef0(void** self) {
    self[0] = GB_GP(void, 0x140c47290);
    void* p = self[1];
    if (p != nullptr) GB_VCALL(void(void*), p, 0x8)(p);
    sub_140af1ff0(self, 0x10);
}

// 0x1403fdf30: deleting-destructor thunk (this adjust -8), size 0x18.
void DeletingDtorThunk_1403fdf30(std::uint8_t* self) { sub_140af1ff0(self - 0x8, 0x18); }

// 0x1403fdf40: deleting variant of 0x1403fdcb0 (object size 0x98).
void DeletingDtorThunk_1403fdf40(std::uint8_t* self) {
    std::uint8_t* full = self - 0x8;
    GB_FIELD(std::uint64_t, self, -0x8) = GB_G(std::uint64_t, 0x140c474f8);
    GB_FIELD(const void*, self, 0x0) = GB_GP(const void, 0x140c47138);
    void* sub = self + 0x8;
    GB_VCALL(void(void*), sub, 0x0)(sub);
    sub_140af1ff0(full, 0x98);
}

// 0x1403fdf90: deleting variant of 0x1403fdce0 (object size 0x88).
void DeletingDtorThunk_1403fdf90(std::uint8_t* self) {
    std::uint8_t* full = self - 0x8;
    GB_FIELD(std::uint64_t, self, -0x8) = GB_G(std::uint64_t, 0x140c47500);
    GB_FIELD(const void*, self, 0x0) = GB_GP(const void, 0x140c471b0);
    void* sub = self + 0x8;
    GB_VCALL(void(void*), sub, 0x0)(sub);
    sub_140af1ff0(full, 0x88);
}

// 0x1403fdfe0: lambda invoker returning a struct through a hidden pointer:
// forwards to sub_1408165d0(result, (*cap)+0x100, a3, *a4).
void* Invoke_1403fdfe0(void* result, void** cap, void* a3, const std::uint32_t* a4) {
    sub_1408165d0(result, static_cast<std::uint8_t*>(*cap) + 0x100, a3, *a4);
    return result;
}

// ---------------------------------------------------------------------------
// Lambda invokers capturing NativeWorldBackgroundSpecific* (cap[0]).

// 0x1403fe010 / 0x1403fe1d0: background tile map (+0xad0) -> its +0x38.
void* BackgroundTileMapField38_1403fe010(void** cap) {
    void* m = GB_FIELD(void*, cap[0], 0xad0);
    if (m != nullptr) return GB_FIELD(void*, m, 0x38);
    ThrowRuntimeError(GB_GP(const char, 0x140c44e20));  // "background tile map unavailable"
}

void* BackgroundTileMapField38_1403fe1d0(void** cap) {
    void* m = GB_FIELD(void*, cap[0], 0xad0);
    if (m != nullptr) return GB_FIELD(void*, m, 0x38);
    ThrowRuntimeError(GB_GP(const char, 0x140c44e20));  // "background tile map unavailable"
}

// 0x1403fe080 / 0x1403fe360: Services std::function at +0x20 (float()).
float BackgroundAppDetail_1403fe080(void** cap) {
    std::uint8_t* b = static_cast<std::uint8_t*>(cap[0]);
    if (GB_FIELD(void*, b, 0x30) != nullptr)
        return GB_FIELD(FnF, b, 0x38)(b + 0x20);
    ThrowRuntimeError(GB_GP(const char, 0x140c44e40));  // "background App detail unavailable"
}

float BackgroundAppDetail_1403fe360(void** cap) {
    std::uint8_t* b = static_cast<std::uint8_t*>(cap[0]);
    if (GB_FIELD(void*, b, 0x30) != nullptr)
        return GB_FIELD(FnF, b, 0x38)(b + 0x20);
    ThrowRuntimeError(GB_GP(const char, 0x140c44e40));  // "background App detail unavailable"
}

// 0x1403fe0f0: pointer at +0xac8.
void* BackgroundField_ac8_1403fe0f0(void** cap) {
    void* p = GB_FIELD(void*, cap[0], 0xac8);
    if (p != nullptr) return p;
    ThrowRuntimeError(GB_GP(const char, 0x140c44e68));
}

// 0x1403fe160: Services std::function at +0x00 (camera pointer).
void* BackgroundCamera_1403fe160(void** cap) {
    std::uint8_t* f = static_cast<std::uint8_t*>(cap[0]);
    if (GB_FIELD(void*, f, 0x10) != nullptr) return GB_FIELD(FnP, f, 0x18)(f);
    ThrowRuntimeError(GB_GP(const char, 0x140c44e8d));  // "background camera unavailable"
}

// 0x1403fe240: copy the 32-byte camera block to +0xae0 and append the
// screen size as floats at +0xb00; returns +0xae0.
void* BackgroundCameraImage_1403fe240(void** cap) {
    std::uint8_t* b = static_cast<std::uint8_t*>(cap[0]);
    if (GB_FIELD(void*, b, 0x10) == nullptr)
        ThrowRuntimeError(GB_GP(const char, 0x140c44e8d));  // "background camera unavailable"
    const std::uint64_t* src =
        static_cast<const std::uint64_t*>(GB_FIELD(FnP, b, 0x18)(b));
    std::uint8_t* dst = static_cast<std::uint8_t*>(cap[0]) + 0xae0;
    std::uint64_t q0 = src[0], q1 = src[1];
    GB_FIELD(std::uint64_t, dst, 0x0) = q0;
    GB_FIELD(std::uint64_t, dst, 0x8) = q1;
    std::uint64_t q2 = src[2], q3 = src[3];
    std::int32_t y = *GB_G(std::int32_t*, 0x140d099b0);
    std::int32_t x = *GB_G(std::int32_t*, 0x140d099a0);
    GB_FIELD(std::uint64_t, dst, 0x10) = q2;
    GB_FIELD(std::uint64_t, dst, 0x18) = q3;
    GB_FIELD(float, dst, 0x20) = static_cast<float>(x);
    GB_FIELD(float, dst, 0x24) = static_cast<float>(y);
    return dst;
}

// 0x1403fe2f0: Services std::function at +0xc0 (64-bit result).
std::uint64_t BackgroundParticleImageSurface_1403fe2f0(void** cap) {
    std::uint8_t* b = static_cast<std::uint8_t*>(cap[0]);
    if (GB_FIELD(void*, b, 0xd0) != nullptr)
        return GB_FIELD(FnU64, b, 0xd8)(b + 0xc0);
    // "background particle image surface unavailable"
    ThrowRuntimeError(GB_GP(const char, 0x140c44eb0));
}

// 0x1403fe3d0: Services std::function at +0xe0 (int()).
std::int32_t BackgroundTimeOfDay_1403fe3d0(void** cap) {
    std::uint8_t* b = static_cast<std::uint8_t*>(cap[0]);
    if (GB_FIELD(void*, b, 0xf0) != nullptr)
        return GB_FIELD(FnI32, b, 0xf8)(b + 0xe0);
    // "background GameLogic time of day unavailable"
    ThrowRuntimeError(GB_GP(const char, 0x140c44ee0));
}

// 0x1403fe440: Sheets()::{lambda(std::string const&)#3}: fetch the surface
// resources through the std::function at +0x60 and call the std::function
// they hold with (name, false).
std::uint64_t BackgroundSheetByName_1403fe440(void** cap, void* name) {
    std::uint8_t* b = static_cast<std::uint8_t*>(cap[0]);
    std::uint8_t* res = nullptr;
    if (GB_FIELD(void*, b, 0x70) != nullptr)
        res = static_cast<std::uint8_t*>(GB_FIELD(FnP, b, 0x78)(b + 0x60));
    if (res == nullptr) {
        // "Background_Pineapple::Render: avatar/SDK surface resources unavailable"
        ThrowRuntimeError(GB_GP(const char, 0x140c44f10));
    }
    bool flag = false;
    if (GB_FIELD(void*, res, 0x10) == nullptr) sub_140b99cb0();
    std::uint32_t r = GB_FIELD(FnSheet, res, 0x18)(res, name, &flag);
    return r;
}

// 0x1403fe4d0: Sheets()::{lambda(unsigned long long)#1}: look up the id in
// the std::map<uint32, Obj*> at resources+0x388 and call the value's
// virtual slot 0x38.
void BackgroundSheetById_1403fe4d0(void** cap, const std::uint64_t* id) {
    std::uint8_t* b = static_cast<std::uint8_t*>(cap[0]);
    std::uint32_t key = static_cast<std::uint32_t>(*id);
    std::uint8_t* res = nullptr;
    if (GB_FIELD(void*, b, 0x70) != nullptr)
        res = static_cast<std::uint8_t*>(GB_FIELD(FnP, b, 0x78)(b + 0x60));
    if (res == nullptr) {
        // "Background_Pineapple::Render: avatar/SDK surface resources unavailable"
        ThrowRuntimeError(GB_GP(const char, 0x140c44f10));
    }
    std::uint8_t* header = res + 0x388;
    std::uint8_t* node = GB_FIELD(std::uint8_t*, res, 0x390);
    if (node == nullptr) return;
    std::uint8_t* y = header;
    do {
        std::uint8_t* left = GB_FIELD(std::uint8_t*, node, 0x10);
        std::uint8_t* right = GB_FIELD(std::uint8_t*, node, 0x18);
        if (GB_FIELD(std::uint32_t, node, 0x20) >= key) {
            y = node;
            node = left;
        } else {
            node = right;
        }
    } while (node != nullptr);
    if (header == y) return;
    if (key < GB_FIELD(std::uint32_t, y, 0x20)) return;
    void* obj = GB_FIELD(void*, y, 0x28);
    if (obj == nullptr) return;
    GB_VCALL(void(void*), obj, 0x38)(obj);
}

// 0x1403fe5c0: world (Services std::function at +0xa0, falling back to
// +0xad0): find map<int, T> at +0x148 with key = *(int*)(world+0x188); returns
// &value or null.
void* BackgroundWorldEntry_1403fe5c0(void** cap) {
    std::uint8_t* b = static_cast<std::uint8_t*>(cap[0]);
    std::uint8_t* w = nullptr;
    if (GB_FIELD(void*, b, 0xb0) != nullptr)
        w = static_cast<std::uint8_t*>(GB_FIELD(FnP, b, 0xb8)(b + 0xa0));
    if (w == nullptr) {
        w = GB_FIELD(std::uint8_t*, b, 0xad0);
        if (w == nullptr)
            ThrowRuntimeError(GB_GP(const char, 0x140c44f57));  // "background world unavailable"
    }
    std::uint8_t* node = GB_FIELD(std::uint8_t*, w, 0x150);
    if (node == nullptr) return nullptr;
    std::uint8_t* header = w + 0x148;
    std::int32_t key = GB_FIELD(std::int32_t, w, 0x188);
    std::uint8_t* y = header;
    do {
        std::uint8_t* left = GB_FIELD(std::uint8_t*, node, 0x10);
        std::uint8_t* right = GB_FIELD(std::uint8_t*, node, 0x18);
        if (key > GB_FIELD(std::int32_t, node, 0x20)) {
            node = right;
        } else {
            y = node;
            node = left;
        }
    } while (node != nullptr);
    if (y == header) return nullptr;
    if (key >= GB_FIELD(std::int32_t, y, 0x20)) return y + 0x28;
    return nullptr;
}

// 0x1403fe6c0: Services std::function at +0x80 (float()).
float BackgroundWorldHue_1403fe6c0(void** cap) {
    std::uint8_t* b = static_cast<std::uint8_t*>(cap[0]);
    if (GB_FIELD(void*, b, 0x90) != nullptr)
        return GB_FIELD(FnF, b, 0x98)(b + 0x80);
    ThrowRuntimeError(GB_GP(const char, 0x140c44f78));  // "background world hue unavailable"
}

}  // namespace gt::world

GB_HOOK(0x1403fd9f0, gt::world::LambdaManager_1403fd9f0)
GB_HOOK(0x1403fda30, gt::world::LambdaManager_1403fda30)
GB_HOOK(0x1403fda70, gt::world::LambdaManager_1403fda70)
GB_HOOK(0x1403fdab0, gt::world::LambdaManager_1403fdab0)
GB_HOOK(0x1403fdaf0, gt::world::LambdaManager_1403fdaf0)
GB_HOOK(0x1403fdb30, gt::world::LambdaManager_1403fdb30)
GB_HOOK(0x1403fdb70, gt::world::LambdaManager_1403fdb70)
GB_HOOK(0x1403fdbb0, gt::world::LambdaManager_1403fdbb0)
GB_HOOK(0x1403fdbf0, gt::world::LambdaManager_1403fdbf0)
GB_HOOK(0x1403fdc30, gt::world::LambdaManager_1403fdc30)
GB_HOOK(0x1403fdc70, gt::world::Get_08)
GB_HOOK(0x1403fdc80, gt::world::Addr_08_a)
GB_HOOK(0x1403fdc90, gt::world::Addr_08_b)
// 0x1403fdca0 not hooked: 1-byte entry (ret) followed directly by the next function.
GB_HOOK(0x1403fdcb0, gt::world::DtorThunk_1403fdcb0)
GB_HOOK(0x1403fdce0, gt::world::DtorThunk_1403fdce0)
GB_HOOK(0x1403fdd10, gt::world::Set_44)
GB_HOOK(0x1403fdd20, gt::world::SetGrid_84)
GB_HOOK(0x1403fdd60, gt::world::ScreenSizeF_1403fdd60)
GB_HOOK(0x1403fdd90, gt::world::AngleDeg_1403fdd90)
GB_HOOK(0x1403fddd0, gt::world::StepAngle_1403fddd0)
GB_HOOK(0x1403fde60, gt::world::FindNextByU16_1403fde60)
GB_HOOK(0x1403fdef0, gt::world::DeletingDtor_1403fdef0)
GB_HOOK(0x1403fdf30, gt::world::DeletingDtorThunk_1403fdf30)
GB_HOOK(0x1403fdf40, gt::world::DeletingDtorThunk_1403fdf40)
GB_HOOK(0x1403fdf90, gt::world::DeletingDtorThunk_1403fdf90)
GB_HOOK(0x1403fdfe0, gt::world::Invoke_1403fdfe0)
GB_HOOK(0x1403fe010, gt::world::BackgroundTileMapField38_1403fe010)
GB_HOOK(0x1403fe080, gt::world::BackgroundAppDetail_1403fe080)
GB_HOOK(0x1403fe0f0, gt::world::BackgroundField_ac8_1403fe0f0)
GB_HOOK(0x1403fe160, gt::world::BackgroundCamera_1403fe160)
GB_HOOK(0x1403fe1d0, gt::world::BackgroundTileMapField38_1403fe1d0)
GB_HOOK(0x1403fe240, gt::world::BackgroundCameraImage_1403fe240)
GB_HOOK(0x1403fe2f0, gt::world::BackgroundParticleImageSurface_1403fe2f0)
GB_HOOK(0x1403fe360, gt::world::BackgroundAppDetail_1403fe360)
GB_HOOK(0x1403fe3d0, gt::world::BackgroundTimeOfDay_1403fe3d0)
GB_HOOK(0x1403fe440, gt::world::BackgroundSheetByName_1403fe440)
GB_HOOK(0x1403fe4d0, gt::world::BackgroundSheetById_1403fe4d0)
GB_HOOK(0x1403fe5c0, gt::world::BackgroundWorldEntry_1403fe5c0)
GB_HOOK(0x1403fe6c0, gt::world::BackgroundWorldHue_1403fe6c0)
