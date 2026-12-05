// Batch gt-0234 (index 233): gt-app functions at 0x140338c80..0x140339650
// (text/chunks/1403344c0.asm line 3092 ff.).
//
// Mostly std::function _M_manager / _M_invoker instantiations of the lambdas
// defined inside NativeWorldView::DrawWorldOriginalOrder (0x1403344c0, the
// 18 KB parent of this batch, not converted here - see the manifest), plus
// three application-object (singleton at *[0x140d04b70] == 0x140dec030,
// 0x115f0 bytes, constructed by sub_1400111d0) getters.
//
// Managers follow the libstdc++ _Function_base::_Base_manager shape:
//   op 0 (__get_type_info)  -> *dest = &typeid(lambda)
//   op 1 (__get_functor_ptr)-> *dest = src         (locally stored functor)
//   op 2 (__clone_functor)  -> copy 8 / 1 / 16 bytes (absent for empty lambdas)
//   op 3 (__destroy_functor)-> nothing
// always returning false.  The typeinfo is addressed either directly (lea)
// or through a .refptr slot (mov rax,[slot]) exactly as in the original.
// Translated from the disassembly.
#include <cstdint>
#include <cstring>
#include <xmmintrin.h>
#include <emmintrin.h>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void* sub_140af2030(std::uint64_t size);                  // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);          // operator delete(void*, size_t)
void sub_1400111d0(void* app);                            // application object constructor
void* sub_140008d50();                                    // returns an object read at +0x1cc/+0x1d4
}

namespace gt::world {

namespace {

struct DeleteGuard {
    void* p;
    std::uint64_t size;
    ~DeleteGuard() {
        if (p != nullptr) sub_140af1ff0(p, size);
    }
};

// Lazily created application object (0x140dec030 via refptr 0x140d04b70).
inline char* AppInstance() {
    char* app = static_cast<char*>(*GB_G(void**, 0x140d04b70));
    if (app == nullptr) {
        app = static_cast<char*>(sub_140af2030(0x115f0));
        {
            DeleteGuard g{app, 0x115f0};
            sub_1400111d0(app);
            g.p = nullptr;
        }
        *GB_G(void**, 0x140d04b70) = app;
    }
    return app;
}

}  // namespace

// ---------------------------------------------------------------------------
// Application-object getters

// 0x140338c80 / 0x140338d10 (identical bodies)
std::uint32_t AppSelect1cc1d4_140338c80() {
    char* app = AppInstance();
    if (GB_FIELD(std::uint8_t, app, 0x1e4) != 0)
        return GB_FIELD(std::uint32_t, sub_140008d50(), 0x1cc);
    return GB_FIELD(std::uint32_t, sub_140008d50(), 0x1d4);
}
std::uint32_t AppSelect1cc1d4_140338d10() {
    char* app = AppInstance();
    if (GB_FIELD(std::uint8_t, app, 0x1e4) != 0)
        return GB_FIELD(std::uint32_t, sub_140008d50(), 0x1cc);
    return GB_FIELD(std::uint32_t, sub_140008d50(), 0x1d4);
}

// 0x140338da0
std::uint32_t AppFlag1e4Not_140338da0() {
    char* app = AppInstance();
    return static_cast<std::uint8_t>(GB_FIELD(std::uint8_t, app, 0x1e4) ^ 1u);
}

// 0x140338e10: invoker of a lambda taking int&& (functor unused)
std::uint32_t AppSelectByArg_140338e10(void* /*functor*/, const std::int32_t* arg) {
    char* app = static_cast<char*>(*GB_G(void**, 0x140d04b70));
    std::int32_t v = *arg;
    if (app == nullptr) app = AppInstance();
    if (v != 0) return GB_FIELD(std::uint32_t, app, 0x1d4);
    return GB_FIELD(std::uint32_t, app, 0x1cc);
}

// ---------------------------------------------------------------------------
// Managers

namespace {

template <std::uint64_t TI, bool Ref>
inline const void* TypeInfo() {
    if constexpr (Ref) return GB_G(const void*, TI);
    else return GB_GP(const char, TI);
}

// Locally stored functor of N bytes (N = 8, 1 or 16).
template <std::uint64_t TI, bool Ref, int N>
std::int32_t ManagerStored(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(TypeInfo<TI, Ref>());
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        if constexpr (N == 8) {
            *dest = *static_cast<void**>(src);
        } else if constexpr (N == 1) {
            *reinterpret_cast<std::uint8_t*>(dest) = *static_cast<std::uint8_t*>(src);
        } else {
            _mm_storeu_si128(reinterpret_cast<__m128i*>(dest),
                             _mm_loadu_si128(static_cast<const __m128i*>(src)));
        }
    }
    return 0;
}

// Empty lambda: no clone.
template <std::uint64_t TI, bool Ref>
std::int32_t ManagerEmpty(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<void*>(TypeInfo<TI, Ref>());
    } else if (op == 1) {
        *dest = src;
    }
    return 0;
}

}  // namespace

// lambda(gt::DrawObjectView&)#1
std::int32_t Manager_140338ec0(void** d, void* s, std::int32_t op) { return ManagerStored<0x140c2a178, false, 8>(d, s, op); }
std::int32_t Manager_140338f00(void** d, void* s, std::int32_t op) { return ManagerStored<0x140d071e0, true, 8>(d, s, op); }
// lambda()#15
std::int32_t Manager_140338f50(void** d, void* s, std::int32_t op) { return ManagerStored<0x140c2a158, false, 8>(d, s, op); }
std::int32_t Manager_140338f90(void** d, void* s, std::int32_t op) { return ManagerStored<0x140d071b0, true, 8>(d, s, op); }
std::int32_t Manager_140338fd0(void** d, void* s, std::int32_t op) { return ManagerEmpty<0x140d07150, true>(d, s, op); }
// lambda(std::string const&)#2::operator()::lambda(std::string const&)#1
std::int32_t Manager_140339000(void** d, void* s, std::int32_t op) { return ManagerEmpty<0x140c2a148, false>(d, s, op); }
// lambda(std::string const&)#2
std::int32_t Manager_140339030(void** d, void* s, std::int32_t op) { return ManagerStored<0x140c2a138, false, 8>(d, s, op); }
// lambda()#5, #16, #17
std::int32_t Manager_140339070(void** d, void* s, std::int32_t op) { return ManagerStored<0x140c2a128, false, 8>(d, s, op); }
std::int32_t Manager_1403390b0(void** d, void* s, std::int32_t op) { return ManagerStored<0x140c2a118, false, 8>(d, s, op); }
std::int32_t Manager_1403390f0(void** d, void* s, std::int32_t op) { return ManagerStored<0x140c2a108, false, 8>(d, s, op); }
// lambda()#18 (1-byte capture)
std::int32_t Manager_140339140(void** d, void* s, std::int32_t op) { return ManagerStored<0x140c2a0e8, false, 1>(d, s, op); }
// lambda(unsigned long long)#3 (16-byte capture)
std::int32_t Manager_140339180(void** d, void* s, std::int32_t op) { return ManagerStored<0x140c2a0d8, false, 16>(d, s, op); }
std::int32_t Manager_1403391c0(void** d, void* s, std::int32_t op) { return ManagerStored<0x140d07140, true, 16>(d, s, op); }
// lambda()#20, #21
std::int32_t Manager_140339210(void** d, void* s, std::int32_t op) { return ManagerStored<0x140c2a0b8, false, 8>(d, s, op); }
std::int32_t Manager_140339250(void** d, void* s, std::int32_t op) { return ManagerStored<0x140c2a0a8, false, 8>(d, s, op); }
// lambda(int,float,std::array<float,2>&,unsigned)#1::operator()::{lambda()#1,#2,#3, lambda(unsigned,bool)#1}
std::int32_t Manager_1403392a0(void** d, void* s, std::int32_t op) { return ManagerStored<0x140c2a098, false, 8>(d, s, op); }
std::int32_t Manager_1403392f0(void** d, void* s, std::int32_t op) { return ManagerStored<0x140c2a088, false, 8>(d, s, op); }
std::int32_t Manager_140339330(void** d, void* s, std::int32_t op) { return ManagerStored<0x140c2a078, false, 8>(d, s, op); }
std::int32_t Manager_140339370(void** d, void* s, std::int32_t op) { return ManagerStored<0x140c2a068, false, 8>(d, s, op); }
// ...::{lambda(unsigned,int,int)#1, lambda(gt::WorldCameraImage const&)#1}
std::int32_t Manager_140339460(void** d, void* s, std::int32_t op) { return ManagerStored<0x140c2a058, false, 8>(d, s, op); }
std::int32_t Manager_1403394a0(void** d, void* s, std::int32_t op) { return ManagerStored<0x140c2a048, false, 8>(d, s, op); }
std::int32_t Manager_1403394e0(void** d, void* s, std::int32_t op) { return ManagerStored<0x140d07190, true, 16>(d, s, op); }
// lambda()#22 (empty)
std::int32_t Manager_140339530(void** d, void* s, std::int32_t op) { return ManagerEmpty<0x140c2a038, false>(d, s, op); }
std::int32_t Manager_140339560(void** d, void* s, std::int32_t op) { return ManagerStored<0x140d071a0, true, 8>(d, s, op); }
std::int32_t Manager_1403395d0(void** d, void* s, std::int32_t op) { return ManagerStored<0x140d07160, true, 8>(d, s, op); }
std::int32_t Manager_140339610(void** d, void* s, std::int32_t op) { return ManagerStored<0x140d07170, true, 8>(d, s, op); }

// ---------------------------------------------------------------------------
// Invokers

// 0x140338f40: float lambda returning (*capture)->+0x13fc
float Invoker_140338f40(void** functor) {
    return GB_FIELD(float, *functor, 0x13fc);
}

// 0x140339130: bool lambda returning its 1-byte capture
std::uint32_t Invoker_140339130(const std::uint8_t* functor) { return *functor; }

// 0x140339200 / 0x140339290: return the 8-byte capture
void* Invoker_140339200(void** functor) { return *functor; }
void* Invoker_140339290(void** functor) { return *functor; }

// 0x1403392e0: return (*capture)->+0x1900
void* Invoker_1403392e0(void** functor) { return GB_FIELD(void*, *functor, 0x1900); }

// 0x1403393b0: lambda(unsigned id, int w, int h)#1 inside
// lambda(int,float,std::array<float,2>&,unsigned)#1.  Looks up id in the
// std::map<unsigned, T*> whose header is at (*capture)->+0x1900 +0x388 and
// writes float(w),float(h) to +0x7c/+0x80 and value(+0x24)/w, /h to
// +0x74/+0x78.  A missing key dereferences null (+0x24) and traps (ud2).
std::int32_t Invoker_1403393b0(void** functor, const std::uint32_t* id, const std::int32_t* w,
                               const std::int32_t* h) {
    std::int32_t wv = *w;
    std::int32_t hv = *h;
    std::uint32_t key = *id;
    char* owner = GB_FIELD(char*, *functor, 0x1900);
    char* header = owner + 0x388;
    char* x = GB_FIELD(char*, owner, 0x390);
    if (x != nullptr) {
        char* y = header;
        do {
            char* left = GB_FIELD(char*, x, 0x10);
            char* right = GB_FIELD(char*, x, 0x18);
            if (GB_FIELD(std::uint32_t, x, 0x20) >= key) {
                y = x;
                x = left;
            } else {
                x = right;
            }
        } while (x != nullptr);
        if (header != y && key >= GB_FIELD(std::uint32_t, y, 0x20)) {
            char* v = GB_FIELD(char*, y, 0x28);
            std::int32_t n = GB_FIELD(std::int32_t, v, 0x24);
            __m128 f = _mm_cvtepi32_ps(_mm_unpacklo_epi32(_mm_cvtsi32_si128(wv), _mm_cvtsi32_si128(hv)));
            _mm_storel_pi(reinterpret_cast<__m64*>(v + 0x7c), f);
            GB_FIELD(std::int32_t, v, 0x74) = n / wv;
            std::int32_t r = n / hv;
            GB_FIELD(std::int32_t, v, 0x78) = r;
            return r;
        }
    }
    // original: mov eax,[0x24]; ud2  (null dereference of the missing entry)
    (void)*reinterpret_cast<volatile std::int32_t*>(static_cast<std::uintptr_t>(0x24));
    __builtin_trap();
}

// 0x1403395a0: predicate lambda(index): entry = (**capture)[index];
// (byte+0x1c != 0 | byte+0xa0) & (byte+0x1c == 4)
std::uint32_t Invoker_1403395a0(void*** functor, const std::uint64_t* index) {
    char* e = static_cast<char**>(**functor)[*index];
    std::uint8_t t = GB_FIELD(std::uint8_t, e, 0x1c);
    std::uint8_t dl = static_cast<std::uint8_t>((t != 0) | GB_FIELD(std::uint8_t, e, 0xa0));
    return static_cast<std::uint32_t>(t == 4) & dl;
}

// 0x140339520 / 0x140339650: empty void lambdas (ret)
void Nullsub_140339520() {}
void Nullsub_140339650() {}

}  // namespace gt::world

GB_HOOK(0x140338c80, gt::world::AppSelect1cc1d4_140338c80)
GB_HOOK(0x140338d10, gt::world::AppSelect1cc1d4_140338d10)
GB_HOOK(0x140338da0, gt::world::AppFlag1e4Not_140338da0)
GB_HOOK(0x140338e10, gt::world::AppSelectByArg_140338e10)
GB_HOOK(0x140338ec0, gt::world::Manager_140338ec0)
GB_HOOK(0x140338f00, gt::world::Manager_140338f00)
GB_HOOK(0x140338f40, gt::world::Invoker_140338f40)
GB_HOOK(0x140338f50, gt::world::Manager_140338f50)
GB_HOOK(0x140338f90, gt::world::Manager_140338f90)
GB_HOOK(0x140338fd0, gt::world::Manager_140338fd0)
GB_HOOK(0x140339000, gt::world::Manager_140339000)
GB_HOOK(0x140339030, gt::world::Manager_140339030)
GB_HOOK(0x140339070, gt::world::Manager_140339070)
GB_HOOK(0x1403390b0, gt::world::Manager_1403390b0)
GB_HOOK(0x1403390f0, gt::world::Manager_1403390f0)
GB_HOOK(0x140339130, gt::world::Invoker_140339130)
GB_HOOK(0x140339140, gt::world::Manager_140339140)
GB_HOOK(0x140339180, gt::world::Manager_140339180)
GB_HOOK(0x1403391c0, gt::world::Manager_1403391c0)
GB_HOOK(0x140339200, gt::world::Invoker_140339200)
GB_HOOK(0x140339210, gt::world::Manager_140339210)
GB_HOOK(0x140339250, gt::world::Manager_140339250)
GB_HOOK(0x140339290, gt::world::Invoker_140339290)
GB_HOOK(0x1403392a0, gt::world::Manager_1403392a0)
GB_HOOK(0x1403392e0, gt::world::Invoker_1403392e0)
GB_HOOK(0x1403392f0, gt::world::Manager_1403392f0)
GB_HOOK(0x140339330, gt::world::Manager_140339330)
GB_HOOK(0x140339370, gt::world::Manager_140339370)
GB_HOOK(0x1403393b0, gt::world::Invoker_1403393b0)
GB_HOOK(0x140339460, gt::world::Manager_140339460)
GB_HOOK(0x1403394a0, gt::world::Manager_1403394a0)
GB_HOOK(0x1403394e0, gt::world::Manager_1403394e0)
// 0x140339520: 1-byte ret stub, cannot be patched (--check rejects); not hooked
GB_HOOK(0x140339530, gt::world::Manager_140339530)
GB_HOOK(0x140339560, gt::world::Manager_140339560)
GB_HOOK(0x1403395a0, gt::world::Invoker_1403395a0)
GB_HOOK(0x1403395d0, gt::world::Manager_1403395d0)
GB_HOOK(0x140339610, gt::world::Manager_140339610)
// 0x140339650: 1-byte ret stub, cannot be patched (--check rejects); not hooked
