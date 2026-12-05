// gt-0167: std::function managers and invokers of the lambdas created in
// NativeWorldView::FishOwner() and NativeWorldView::InitWeather(gt::WorldState
// const&, gt::ItemDatabase const*) (names from the RTTI typeinfo the managers
// return), plus one angle-stepping helper.
// Managers: (void** dest /*_Any_data*/, void* src /*_Any_data*/, int op);
//   op 0 __get_type_info, 1 __get_functor_ptr, 2 __clone_functor, 3 destroy.
//   Two-op managers (empty/locally stored functors without clone code) only
//   handle ops 0 and 1. All return false (xor eax,eax).
// Invokers: (_Any_data* functor, args...); the first 8 bytes of _Any_data
// hold the lambda's captured NativeWorldView pointer.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace gt::world {

namespace {
template <class T> inline T& Fld167(char* base, std::uintptr_t off) {
    return *reinterpret_cast<T*>(base + off);
}
}  // namespace

// 0x1402693e0: std::function _M_manager, NativeWorldView::FishOwner()::{lambda()#1}.
std::uint64_t sub_1402693e0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c0a798));
        return 0;
    }
    if (op == 1)
        *dest = const_cast<void*>(src);
    return 0;
}

// 0x140269410: std::function _M_manager, NativeWorldView::FishOwner()::{lambda()#2}.
std::uint64_t sub_140269410(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c0a788));
        return 0;
    }
    if (op == 1)
        *dest = const_cast<void*>(src);
    return 0;
}

// 0x140269440: invoker of a FishOwner() lambda: returns the float at
// captured NativeWorldView +0x13fc.
float sub_140269440(char* const* cap) {
    return Fld167<float>(*cap, 0x13fc);
}

// 0x140269450: std::function _M_manager, NativeWorldView::FishOwner()::{lambda()#3}.
std::uint64_t sub_140269450(void** dest, void* const* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c0a778));
        return 0;
    }
    if (op == 1) {
        *dest = const_cast<void**>(src);
        return 0;
    }
    if (op == 2)
        *dest = *src;
    return 0;
}

// 0x140269490: std::function _M_manager, NativeWorldView::FishOwner()::{lambda(unsigned short,bool)#1}.
std::uint64_t sub_140269490(void** dest, void* const* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c0a768));
        return 0;
    }
    if (op == 1) {
        *dest = const_cast<void**>(src);
        return 0;
    }
    if (op == 2)
        *dest = *src;
    return 0;
}

// 0x1402694d0: std::function _M_manager, NativeWorldView::FishOwner()::{lambda(unsigned int,unsigned int)#1}.
std::uint64_t sub_1402694d0(void** dest, void* const* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c0a758));
        return 0;
    }
    if (op == 1) {
        *dest = const_cast<void**>(src);
        return 0;
    }
    if (op == 2)
        *dest = *src;
    return 0;
}

// 0x140269510: invoker: refresh of the view's projection block at +0x9b8: copies
// (+0x1aa0, +0x1aa4, +0x1a80, +0x1a80), clears +0x9c8 and stores the two
// screen ints (globals reached through .refptr 0x140d099a0 / 0x140d099b0)
// divided by the float at +0x1a80 (high lanes divide 0 by 1.0f). Returns the
// block pointer.
float* sub_140269510(char* const* cap) {
    const std::int32_t* pb = GB_G(std::int32_t* const, 0x140d099b0);
    char* o = *cap;
    float f0 = Fld167<float>(o, 0x1a80);
    float b = Fld167<float>(o, 0x1aa4);
    Fld167<std::uint64_t>(o, 0x9c8) = 0;
    float* blk = reinterpret_cast<float*>(o + 0x9b8);
    float a = Fld167<float>(o, 0x1aa0);
    std::int32_t ib = *pb;
    const std::int32_t* pa = GB_G(std::int32_t* const, 0x140d099a0);
    blk[0] = a;
    blk[1] = b;
    blk[2] = f0;
    blk[3] = f0;
    std::int32_t ia = *pa;
    float q0 = static_cast<float>(ia) / f0;
    float q1 = static_cast<float>(ib) / f0;
    blk[6] = q0;
    blk[7] = q1;
    return blk;
}

// 0x140269590: std::function _M_manager, NativeWorldView::FishOwner()::{lambda()#4}.
std::uint64_t sub_140269590(void** dest, void* const* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c0a748));
        return 0;
    }
    if (op == 1) {
        *dest = const_cast<void**>(src);
        return 0;
    }
    if (op == 2)
        *dest = *src;
    return 0;
}

// 0x1402695d0: std::function _M_manager, unnamed functor (typeinfo via pointer 0x140d07310 -> 0x140bece00).
std::uint64_t sub_1402695d0(void** dest, void* const* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_G(void* const, 0x140d07310);
        return 0;
    }
    if (op == 1) {
        *dest = const_cast<void**>(src);
        return 0;
    }
    if (op == 2)
        *dest = *src;
    return 0;
}

// 0x140269610: std::function _M_manager, NativeWorldView::FishOwner()::{lambda(int)#1}.
std::uint64_t sub_140269610(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c0a738));
        return 0;
    }
    if (op == 1)
        *dest = const_cast<void*>(src);
    return 0;
}

// 0x140269640: step angle *cur toward *target (degrees) by at most *maxStep
// along the shorter arc, wrapping into [0,360). First argument (the lambda
// object) is unused. Comparisons keep the original comiss/minss NaN paths.
float sub_140269640(void* /*self*/, const float* cur, const float* target,
                    const float* maxStep) {
    float t = *target;
    float c = *cur;
    float diff = __builtin_fabsf(t - c);
    float step = (diff < *maxStep) ? diff : *maxStep;  // minss diff,[r9]
    if (diff < 180.0f) {
        if (t > c)
            return c + step;
        return c - step;
    }
    if (c > t) {
        float r = c + step;
        while (r >= 360.0f)
            r = r - 360.0f;
        return r;
    }
    float r = c - step;
    if (r < 0.0f)
        r = r + 360.0f;
    return r;
}

// 0x1402696e0: std::function _M_manager, unnamed functor (typeinfo via pointer 0x140d07300 -> 0x140bece10).
std::uint64_t sub_1402696e0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_G(void* const, 0x140d07300);
        return 0;
    }
    if (op == 1)
        *dest = const_cast<void*>(src);
    return 0;
}

// 0x140269710: std::function _M_manager, NativeWorldView::InitWeather(gt::WorldState const&,gt::ItemDatabase const*)::{lambda()#1}.
std::uint64_t sub_140269710(void** dest, void* const* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c0a728));
        return 0;
    }
    if (op == 1) {
        *dest = const_cast<void**>(src);
        return 0;
    }
    if (op == 2)
        *dest = *src;
    return 0;
}

// 0x140269750: std::function _M_manager, NativeWorldView::InitWeather(...)::{lambda(unsigned int,bool)#1}.
std::uint64_t sub_140269750(void** dest, void* const* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c0a718));
        return 0;
    }
    if (op == 1) {
        *dest = const_cast<void**>(src);
        return 0;
    }
    if (op == 2)
        *dest = *src;
    return 0;
}

// 0x140269790: std::function _M_manager, unnamed functor (typeinfo via pointer 0x140d06b60 -> 0x140bedb40).
std::uint64_t sub_140269790(void** dest, void* const* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_G(void* const, 0x140d06b60);
        return 0;
    }
    if (op == 1) {
        *dest = const_cast<void**>(src);
        return 0;
    }
    if (op == 2)
        *dest = *src;
    return 0;
}

// 0x1402697d0: invoker of an InitWeather() lambda: returns the address of
// captured NativeWorldView +0x1e38.
char* sub_1402697d0(char* const* cap) {
    return *cap + 0x1e38;
}

// 0x1402697e0: std::function _M_manager, NativeWorldView::InitWeather(...)::{lambda()#2}.
std::uint64_t sub_1402697e0(void** dest, void* const* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c0a708));
        return 0;
    }
    if (op == 1) {
        *dest = const_cast<void**>(src);
        return 0;
    }
    if (op == 2)
        *dest = *src;
    return 0;
}

// 0x140269820: invoker: refresh of the view's projection block at +0x9b8: copies
// (+0x1aa0, +0x1aa4, +0x1a80, +0x1a80), clears +0x9c8 and stores the two
// screen ints (globals reached through .refptr 0x140d099a0 / 0x140d099b0)
// divided by the float at +0x1a80 (high lanes divide 0 by 1.0f). Returns the
// block pointer.
float* sub_140269820(char* const* cap) {
    const std::int32_t* pb = GB_G(std::int32_t* const, 0x140d099b0);
    char* o = *cap;
    float f0 = Fld167<float>(o, 0x1a80);
    float b = Fld167<float>(o, 0x1aa4);
    Fld167<std::uint64_t>(o, 0x9c8) = 0;
    float* blk = reinterpret_cast<float*>(o + 0x9b8);
    float a = Fld167<float>(o, 0x1aa0);
    std::int32_t ib = *pb;
    const std::int32_t* pa = GB_G(std::int32_t* const, 0x140d099a0);
    blk[0] = a;
    blk[1] = b;
    blk[2] = f0;
    blk[3] = f0;
    std::int32_t ia = *pa;
    float q0 = static_cast<float>(ia) / f0;
    float q1 = static_cast<float>(ib) / f0;
    blk[6] = q0;
    blk[7] = q1;
    return blk;
}

// 0x1402698a0: std::function _M_manager, NativeWorldView::InitWeather(...)::{lambda()#3}.
std::uint64_t sub_1402698a0(void** dest, void* const* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c0a6f8));
        return 0;
    }
    if (op == 1) {
        *dest = const_cast<void**>(src);
        return 0;
    }
    if (op == 2)
        *dest = *src;
    return 0;
}

// 0x1402698e0: std::function _M_manager, NativeWorldView::InitWeather(...)::{lambda()#4}.
std::uint64_t sub_1402698e0(void** dest, void* const* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c0a6e8));
        return 0;
    }
    if (op == 1) {
        *dest = const_cast<void**>(src);
        return 0;
    }
    if (op == 2)
        *dest = *src;
    return 0;
}

// 0x140269920: std::function _M_manager, unnamed functor (typeinfo via pointer 0x140d06b70 -> 0x140bedb70).
std::uint64_t sub_140269920(void** dest, void* const* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_G(void* const, 0x140d06b70);
        return 0;
    }
    if (op == 1) {
        *dest = const_cast<void**>(src);
        return 0;
    }
    if (op == 2)
        *dest = *src;
    return 0;
}

// 0x140269960: invoker of an InitWeather() lambda: returns the float at
// captured NativeWorldView +0x13fc.
float sub_140269960(char* const* cap) {
    return Fld167<float>(*cap, 0x13fc);
}

// 0x140269970: std::function _M_manager, NativeWorldView::InitWeather(...)::{lambda()#5}.
std::uint64_t sub_140269970(void** dest, void* const* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c0a6d8));
        return 0;
    }
    if (op == 1) {
        *dest = const_cast<void**>(src);
        return 0;
    }
    if (op == 2)
        *dest = *src;
    return 0;
}

// 0x1402699b0: std::function _M_manager, NativeWorldView::InitWeather(...)::{lambda()#6}.
std::uint64_t sub_1402699b0(void** dest, void* const* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c0a6c8));
        return 0;
    }
    if (op == 1) {
        *dest = const_cast<void**>(src);
        return 0;
    }
    if (op == 2)
        *dest = *src;
    return 0;
}

// 0x1402699f0: invoker: refresh of the view's projection block at +0x9b8: copies
// (+0x1aa0, +0x1aa4, +0x1a80, +0x1a80), clears +0x9c8 and stores the two
// screen ints (globals reached through .refptr 0x140d099a0 / 0x140d099b0)
// divided by the float at +0x1a80 (high lanes divide 0 by 1.0f). Returns the
// block pointer.
float* sub_1402699f0(char* const* cap) {
    const std::int32_t* pb = GB_G(std::int32_t* const, 0x140d099b0);
    char* o = *cap;
    float f0 = Fld167<float>(o, 0x1a80);
    float b = Fld167<float>(o, 0x1aa4);
    Fld167<std::uint64_t>(o, 0x9c8) = 0;
    float* blk = reinterpret_cast<float*>(o + 0x9b8);
    float a = Fld167<float>(o, 0x1aa0);
    std::int32_t ib = *pb;
    const std::int32_t* pa = GB_G(std::int32_t* const, 0x140d099a0);
    blk[0] = a;
    blk[1] = b;
    blk[2] = f0;
    blk[3] = f0;
    std::int32_t ia = *pa;
    float q0 = static_cast<float>(ia) / f0;
    float q1 = static_cast<float>(ib) / f0;
    blk[6] = q0;
    blk[7] = q1;
    return blk;
}

// 0x140269a70: std::function _M_manager, NativeWorldView::InitWeather(...)::{lambda()#7}.
std::uint64_t sub_140269a70(void** dest, void* const* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c0a6b8));
        return 0;
    }
    if (op == 1) {
        *dest = const_cast<void**>(src);
        return 0;
    }
    if (op == 2)
        *dest = *src;
    return 0;
}

// 0x140269ab0: std::function _M_manager, NativeWorldView::InitWeather(...)::{lambda()#8}.
std::uint64_t sub_140269ab0(void** dest, void* const* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c0a6a8));
        return 0;
    }
    if (op == 1) {
        *dest = const_cast<void**>(src);
        return 0;
    }
    if (op == 2)
        *dest = *src;
    return 0;
}

// 0x140269af0: std::function _M_manager, NativeWorldView::InitWeather(...)::{lambda()#9}.
std::uint64_t sub_140269af0(void** dest, void* const* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(GB_GP(const void, 0x140c0a698));
        return 0;
    }
    if (op == 1) {
        *dest = const_cast<void**>(src);
        return 0;
    }
    if (op == 2)
        *dest = *src;
    return 0;
}

}  // namespace gt::world

GB_HOOK(0x1402693e0, gt::world::sub_1402693e0)
GB_HOOK(0x140269410, gt::world::sub_140269410)
GB_HOOK(0x140269440, gt::world::sub_140269440)
GB_HOOK(0x140269450, gt::world::sub_140269450)
GB_HOOK(0x140269490, gt::world::sub_140269490)
GB_HOOK(0x1402694d0, gt::world::sub_1402694d0)
GB_HOOK(0x140269510, gt::world::sub_140269510)
GB_HOOK(0x140269590, gt::world::sub_140269590)
GB_HOOK(0x1402695d0, gt::world::sub_1402695d0)
GB_HOOK(0x140269610, gt::world::sub_140269610)
GB_HOOK(0x140269640, gt::world::sub_140269640)
GB_HOOK(0x1402696e0, gt::world::sub_1402696e0)
GB_HOOK(0x140269710, gt::world::sub_140269710)
GB_HOOK(0x140269750, gt::world::sub_140269750)
GB_HOOK(0x140269790, gt::world::sub_140269790)
GB_HOOK(0x1402697d0, gt::world::sub_1402697d0)
GB_HOOK(0x1402697e0, gt::world::sub_1402697e0)
GB_HOOK(0x140269820, gt::world::sub_140269820)
GB_HOOK(0x1402698a0, gt::world::sub_1402698a0)
GB_HOOK(0x1402698e0, gt::world::sub_1402698e0)
GB_HOOK(0x140269920, gt::world::sub_140269920)
GB_HOOK(0x140269960, gt::world::sub_140269960)
GB_HOOK(0x140269970, gt::world::sub_140269970)
GB_HOOK(0x1402699b0, gt::world::sub_1402699b0)
GB_HOOK(0x1402699f0, gt::world::sub_1402699f0)
GB_HOOK(0x140269a70, gt::world::sub_140269a70)
GB_HOOK(0x140269ab0, gt::world::sub_140269ab0)
GB_HOOK(0x140269af0, gt::world::sub_140269af0)
