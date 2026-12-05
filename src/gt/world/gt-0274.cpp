// Batch gt-0274 (work/batches.json index 273), world / tiles part:
// gt-app functions 0x1403f14a0..0x1403f1e6d.
//
//  * 0x1403f14a0 / 0x1403f1510 / 0x1403f1580  invokers reading fields of the
//                 lazily created app singleton (refptr 0x140d04b70).
//  * 0x1403f15f0  invoker: "GameMenu" / "ConsoleInputBG" / "ToolSelectMenu"
//                 teardown; throws logic_error("reconnect named owner unavailable").
//  * 0x1403f1800..0x1403f1950  std::function _M_manager instances
//                 (anonymous smart() lambda, NativeWinterBackground lambdas, ...).
//  * 0x1403f1990  deleter: optional callback at +0x20, then free().
//  * 0x1403f19d0 / 0x1403f1a20  devirtualised forwarding setters (vtable slots
//                 0x10 / 0x20) with the final implementations inlined.
//  * 0x1403f1b40  destructor of 12 std::function members (+0x08..+0x168).
//  * 0x1403f1ca0  atexit destructor of a static {string, string, std::function}.
//  * 0x1403f1d20  malloc'ed buffer header (copy or borrowed).
//  * 0x1403f1dc0  invoker releasing two handles once (+0x5e0 / +0x5e8).
//
// Translated from the objdump listing (out/cache/text.dis).
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* e);                                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);   // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);                    // std::logic_error(const char*)
void sub_140aa5e20(void* e);                                      // ~logic_error
void sub_1400111d0(void* app);
void* sub_14030d300();
std::uint64_t sub_1402fa4f0(void* p);
std::uint64_t sub_1402fa1e0(void* p);
void sub_1405f0550(void* p);
std::uint64_t sub_14006d8d0(void* app);
std::uint64_t sub_1402d2350(void* p);
std::uint64_t sub_1401704c0(void* p, float f);
}

namespace gt::world {

namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

template <class T>
inline T& F(void* base, i64 off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
}

using Manager = u64 (*)(void* dst, void* src, int op);

// Lazily created application singleton behind the refptr at 0x140d04b70.
inline char* AppSingleton() {
    char* p = static_cast<char*>(*GB_G(void**, 0x140d04b70));
    if (p == nullptr) {
        p = static_cast<char*>(sub_140af2030(0x115f0));
        try {
            sub_1400111d0(p);
        } catch (...) {
            sub_140af1ff0(p, 0x115f0);
            throw;
        }
        *GB_G(void**, 0x140d04b70) = p;
    }
    return p;
}

[[noreturn]] void ThrowLogic(const char* what) {
    void* e = sub_140af2120(0x10);
    {
        struct FreeOnThrow {
            void* e;
            ~FreeOnThrow() {
                if (e) sub_140af2410(e);
            }
        } guard{e};
        sub_140aa5ba0(e, what);
        guard.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

inline u64 Load8(const char* p) {
    u64 v;
    std::memcpy(&v, p, 8);
    return v;
}

// Locally stored functor manager: op 0 = typeinfo, 1 = functor pointer,
// 2 = clone (pointer-sized functor), 3 = destroy (no-op).
inline u32 ManagerTi(void** dst, void* src, int op, void* ti, bool clone) {
    if (op == 0) {
        *dst = ti;
    } else if (op == 1) {
        *dst = src;
    } else if (clone && op == 2) {
        *dst = *static_cast<void**>(src);
    }
    return 0;
}

}  // namespace

// 0x1403f14a0: !app->flag_1e4.
u32 AppNotFlag1e4_1403f14a0() { return static_cast<u8>(F<u8>(AppSingleton(), 0x1e4) ^ 1); }

// 0x1403f1510: app->value_1cc.
u32 AppValue1cc() { return F<u32>(AppSingleton(), 0x1cc); }

// 0x1403f1580: app->value_1e8.
u32 AppValue1e8_1403f1580() { return F<u32>(AppSingleton(), 0x1e8); }

// 0x1403f15f0: invoker (functor = {app}, unused, const std::string& name).
u64 CloseNamedOwner(void** functor, void* /*unused*/, char** name) {
    u64 len = F<u64>(name, 8);
    const char* s = *name;
    if (len == 14) {
        if (Load8(s) == 0x49656c6f736e6f43ull && Load8(s + 6) == 0x47427475706e4965ull) {  // "ConsoleInputBG"
            char* app = static_cast<char*>(*functor);
            sub_1402fa1e0(app + 0xc778);
            void* p = F<void*>(app, 0xc898);
            F<void*>(app, 0xc898) = nullptr;
            if (p != nullptr) {
                sub_1405f0550(p);
                sub_140af1ff0(p, 0xf8);
            }
            void* c = F<void*>(app, 0xc800);
            F<u64>(app, 0xc8a8) = 0;
            F<u8>(app, 0xc975) = 0;
            return sub_1401704c0(c, 0.0f);
        }
        if (Load8(s) == 0x656c65536c6f6f54ull && Load8(s + 6) == 0x756e654d7463656cull)  // "ToolSelectMenu"
            return sub_1402d2350(static_cast<char*>(*functor) + 0xc038);
    } else if (len == 8 && Load8(s) == 0x756e654d656d6147ull) {  // "GameMenu"
        sub_1402fa4f0(static_cast<char*>(*functor) + 0xc778);
        char* app = static_cast<char*>(*functor);
        char* arg = app;
        void* p = F<void*>(app, 0xc698);
        F<void*>(app, 0xc698) = nullptr;
        if (p != nullptr) {
            sub_1405f0550(p);
            sub_140af1ff0(p, 0xf8);
            arg = static_cast<char*>(*functor);
        }
        F<u32>(app, 0xc6e8) = 0;
        F<u32>(app, 0xc724) = 0x3f800000u;  // 1.0f
        F<u32>(app, 0xc730) = 100;
        return sub_14006d8d0(arg);
    }
    ThrowLogic(GB_GP(const char, 0x140c42258));  // "reconnect named owner unavailable"
}

// 0x1403f1800: manager of `anonymous namespace'::smart(const std::string&)::{lambda #1}.
u32 Manager_1403f1800(void** dst, void* src, int op) {
    return ManagerTi(dst, src, op, GB_GP(void, 0x140c44880), false);
}

// 0x1403f1830: manager of NativeWinterBackground::NativeWinterBackground(...)::{lambda()#1}.
u32 Manager_1403f1830(void** dst, void* src, int op) {
    return ManagerTi(dst, src, op, GB_GP(void, 0x140c44870), false);
}

// 0x1403f1860: manager of a pointer-sized locally stored functor (typeinfo via refptr 0x140d07750).
u32 Manager_1403f1860(void** dst, void* src, int op) {
    return ManagerTi(dst, src, op, GB_G(void*, 0x140d07750), true);
}

// 0x1403f18a0: manager of NativeWinterBackground::NativeWinterBackground(...)::{lambda(unsigned)#1}.
u32 Manager_1403f18a0(void** dst, void* src, int op) {
    return ManagerTi(dst, src, op, GB_GP(void, 0x140c44860), false);
}

// 0x1403f18d0: manager of a pointer-sized locally stored functor.
u32 Manager_1403f18d0(void** dst, void* src, int op) {
    return ManagerTi(dst, src, op, GB_GP(void, 0x140c44850), true);
}

// 0x1403f1910: manager of a pointer-sized locally stored functor.
u32 Manager_1403f1910(void** dst, void* src, int op) {
    return ManagerTi(dst, src, op, GB_GP(void, 0x140c44840), true);
}

// 0x1403f1950: manager of a pointer-sized locally stored functor (typeinfo via refptr 0x140d07760).
u32 Manager_1403f1950(void** dst, void* src, int op) {
    return ManagerTi(dst, src, op, GB_G(void*, 0x140d07760), true);
}

// 0x1403f1990: deleter: optional release callback at +0x20, then free().
void FreeWithCallback(void* p) {
    if (p == nullptr) return;
    auto cb = F<void (*)(void*)>(p, 0x20);
    if (cb != nullptr) cb(p);
    std::free(p);
}

// 0x1403f19d0: forwarding setter (vtable slot 0x10 of the wrapped object at +8);
// the final implementation 0x1403fdd10 stores the value at +0x44.
void ForwardSet44(char* self, u32 v) {
    char* o = F<char*>(self, 8);
    auto fn = F<void (*)(void*, u32)>(*reinterpret_cast<char**>(o), 0x10);
    u64 va = GB_RUNTIME_TO_VA(reinterpret_cast<void*>(fn));
    if (va != 0x1403fdd10) {
        if (va != 0x1403f19d0) {
            fn(o, v);
            return;
        }
        o = F<char*>(o, 8);
        fn = F<void (*)(void*, u32)>(*reinterpret_cast<char**>(o), 0x10);
        if (GB_RUNTIME_TO_VA(reinterpret_cast<void*>(fn)) != 0x1403fdd10) {
            fn(o, v);
            return;
        }
    }
    F<u32>(o, 0x44) = v;
}

namespace {
// Final implementation 0x1403fdd20 (inlined): size and per-cell scale.
inline void SetGrid(char* o, i32 w, i32 h) {
    i32 a = F<i32>(o, 0x34);
    F<i32>(o, 0x84) = w;
    F<i32>(o, 0x88) = h;
    i32 x = a / w;
    i32 y = F<i32>(o, 0x38) / h;
    F<float>(o, 0x8c) = static_cast<float>(x);
    F<float>(o, 0x90) = static_cast<float>(y);
}
}  // namespace

// 0x1403f1a20: forwarding setter (vtable slot 0x20 of the wrapped object at +8).
void ForwardSetGrid(char* self, i32 w, i32 h) {
    using Fn = void (*)(void*, i32, i32);
    char* o = F<char*>(self, 8);
    Fn fn = F<Fn>(*reinterpret_cast<char**>(o), 0x20);
    u64 va = GB_RUNTIME_TO_VA(reinterpret_cast<void*>(fn));
    if (va == 0x1403fdd20) {
        SetGrid(o, w, h);
        return;
    }
    if (va != 0x1403f1a20) {
        fn(o, w, h);
        return;
    }
    o = F<char*>(o, 8);
    Fn f2 = F<Fn>(*reinterpret_cast<char**>(o), 0x20);
    if (f2 == fn) {
        o = F<char*>(o, 8);
        Fn f3 = F<Fn>(*reinterpret_cast<char**>(o), 0x20);
        if (GB_RUNTIME_TO_VA(reinterpret_cast<void*>(f3)) == 0x1403fdd20) {
            SetGrid(o, w, h);
            return;
        }
        f3(o, w, h);
        return;
    }
    if (GB_RUNTIME_TO_VA(reinterpret_cast<void*>(f2)) == 0x1403fdd20) {
        SetGrid(o, w, h);
        return;
    }
    f2(o, w, h);
}

// 0x1403f1b40: destroys the 12 std::function members at +0x08..+0x168 (last first).
void DestroyFunctions12(char* self) {
    for (i64 off = 0x168; off >= 0x8; off -= 0x20) {
        Manager m = F<Manager>(self, off + 0x10);
        if (m != nullptr) m(self + off, self + off, 3);
    }
}

// 0x1403f1ca0: atexit destructor of the static {string @0x140def288, string @0x140def2a8,
// std::function @0x140def2c8}.
void StaticDtor_1403f1ca0() {
    Manager m = GB_G(Manager, 0x140def2d8);
    if (m != nullptr) m(GB_GP(void, 0x140def2c8), GB_GP(void, 0x140def2c8), 3);
    char* p = GB_G(char*, 0x140def2a8);
    if (p != GB_GP(char, 0x140def2b8)) sub_140af1ff0(p, GB_G(u64, 0x140def2b8) + 1);
    p = GB_G(char*, 0x140def288);
    if (p != GB_GP(char, 0x140def298)) sub_140af1ff0(p, GB_G(u64, 0x140def298) + 1);
}

// 0x1403f1d20: allocates a 0x30-byte buffer header; flag 4 borrows `src`,
// otherwise the data is copied behind the header.
void* NewBuffer(const void* src, u64 size, u32 flags) {
    char* p;
    if ((flags & 4) != 0) {
        p = static_cast<char*>(std::malloc(0x30));
        if (p == nullptr) std::abort();
        F<const void*>(p, 0x10) = src;
    } else {
        p = static_cast<char*>(std::malloc(size + 0x30));
        if (p == nullptr) std::abort();
        F<char*>(p, 0x10) = p + 0x30;
        if (src != nullptr) std::memcpy(p + 0x30, src, size);
    }
    F<u64>(p, 0) = 0;
    F<u32>(p, 8) = flags;
    F<u64>(p, 0x18) = size;
    F<u64>(p, 0x20) = 0;
    F<u64>(p, 0x28) = 0;
    return p;
}

// 0x1403f1dc0: invoker (functor = {obj}): releases the two handles once.
void ReleaseHandlesOnce(void** functor) {
    char* o = static_cast<char*>(*functor);
    if (F<u8>(o, 0x5fc) != 0) return;
    static constexpr i64 kOffs[2] = {0x5e0, 0x5e8};
    for (i64 off : kOffs) {
        if (F<void*>(o, off) != nullptr) {
            void* r = sub_14030d300();
            auto fn = GB_VCALL(void(void*, void*), r, 0x30);
            if (GB_RUNTIME_TO_VA(reinterpret_cast<void*>(fn)) != 0x1404b42f0) fn(r, F<void*>(o, off));
            F<void*>(o, off) = nullptr;
        }
    }
    F<u8>(o, 0x5f0) = 0;
    F<u8>(o, 0x5fc) = 1;
}

}  // namespace gt::world

GB_HOOK(0x1403f14a0, gt::world::AppNotFlag1e4_1403f14a0)
GB_HOOK(0x1403f1510, gt::world::AppValue1cc)
GB_HOOK(0x1403f1580, gt::world::AppValue1e8_1403f1580)
GB_HOOK(0x1403f15f0, gt::world::CloseNamedOwner)
GB_HOOK(0x1403f1800, gt::world::Manager_1403f1800)
GB_HOOK(0x1403f1830, gt::world::Manager_1403f1830)
GB_HOOK(0x1403f1860, gt::world::Manager_1403f1860)
GB_HOOK(0x1403f18a0, gt::world::Manager_1403f18a0)
GB_HOOK(0x1403f18d0, gt::world::Manager_1403f18d0)
GB_HOOK(0x1403f1910, gt::world::Manager_1403f1910)
GB_HOOK(0x1403f1950, gt::world::Manager_1403f1950)
GB_HOOK(0x1403f1990, gt::world::FreeWithCallback)
GB_HOOK(0x1403f19d0, gt::world::ForwardSet44)
GB_HOOK(0x1403f1a20, gt::world::ForwardSetGrid)
GB_HOOK(0x1403f1b40, gt::world::DestroyFunctions12)
GB_HOOK(0x1403f1ca0, gt::world::StaticDtor_1403f1ca0)
GB_HOOK(0x1403f1d20, gt::world::NewBuffer)
GB_HOOK(0x1403f1dc0, gt::world::ReleaseHandlesOnce)
