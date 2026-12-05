// Batch pr-0363 (index 362), Proton SDK: small helpers whose upstream file is
// spread over several sources (LTO). Upstream origins:
//  * 0x1405ccfa0  GetTick(eTimingSystem)  (shared/BaseApp.cpp) with the lazily
//                 constructed application singleton (*refptr 0x140d04b70,
//                 0x115f0 bytes, ctor 0x1400111d0) inlined as GetBaseApp();
//                 BaseApp::GetTickTimingSystem reads m_gameTimer tick (+0x1cc)
//                 for TIMER_SYSTEM (0) and game tick (+0x1d4) otherwise.
//  * 0x1405cd030  SinPulseByMS(int ms)    (shared/util/RenderUtils.cpp)
//  * 0x1405cd1e0  GameTimer deleting destructor (vtable 0x140ba71d0 slot 1):
//                 std::deque at +0x30 (trivial elements, 0x200-byte nodes),
//                 sizeof(GameTimer) == 0x88.
//  * 0x1405cd0e0/160/180/1a0/1c0  boost::function void invokers for
//                 bind_t<void, mf0/mf1<...>, ...>: call (obj+adj)->*pmf, the
//                 1-argument variants forward rdx.
//  * 0x1405cd260/2f0/380/410  boost::detail::function::functor_manager<bind_t
//                 <...>>::manage for small trivially copyable functors
//                 (RTFont mf0, Message mf1<Entity*>, Message mf1<VariantList*>,
//                 Surface mf0).
//  * 0x1405c6480  std::vector<std::string> clear + destroy (+ u32 at +0x18)
//  * 0x1405c6540  destructor of an object with std::string at +8/+0x40/+0x70/+0x98
//  * 0x1405cd100 / 0x1405cd150  reset of the 16 bytes at +0x2b8 (cd100 first
//                 deletes the object at +0x2c0 via vtable slot 1 when the
//                 int at +0x10 == 16).
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <new>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../include_pending/batch_362_types.hpp"

extern "C" {
void sub_1400111d0(void* app);  // application constructor
bool sub_140a847f0(const void* a, const void* b);  // std::type_info::operator==
}

namespace proton {

namespace {

using b362::BoundMemFn;
using b362::FunctionBufferType;

template <typename T>
inline T& F(void* base, std::size_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
}

struct DeleteGuard {
    void* p;
    std::size_t n;
    ~DeleteGuard() {
        if (p != nullptr) ::operator delete(p, n);
    }
};

// Lazily constructed application singleton (pointer variable reached through
// the .refptr slot at 0x140d04b70).
inline char* App() {
    char* app = static_cast<char*>(*GB_G(void**, 0x140d04b70));
    if (app == nullptr) {
        app = static_cast<char*>(::operator new(0x115f0));
        {
            DeleteGuard g{app, 0x115f0};
            sub_1400111d0(app);
            g.p = nullptr;
        }
        *GB_G(void**, 0x140d04b70) = app;
    }
    return app;
}

inline void DestroyString(void* s) {
    char* p = F<char*>(s, 0x0);
    if (p != static_cast<char*>(s) + 0x10)
        ::operator delete(p, F<std::size_t>(s, 0x10) + 1);
}

inline char* BoundThis(const BoundMemFn* b) {
    return reinterpret_cast<char*>(b->adj + reinterpret_cast<std::intptr_t>(b->obj));
}
inline std::uintptr_t BoundFn(const BoundMemFn* b, char* self) {
    std::uintptr_t f = b->ptr;
    if (f & 1)
        f = *reinterpret_cast<const std::uintptr_t*>(*reinterpret_cast<char**>(self) + f - 1);
    return f;
}

template <std::uint64_t TypeInfoVa>
inline void ManageSmallFunctor(const void* in, FunctionBufferType* out, std::uint32_t op) {
    if (op != 4) {
        if (op <= 1) {  // clone / move
            std::memcpy(out, in, 0x10);
            std::memcpy(reinterpret_cast<char*>(out) + 0x10, static_cast<const char*>(in) + 0x10, 8);
            return;
        }
        if (op == 2)  // destroy
            return;
        if (op == 3) {  // check_functor_type_tag
            out->type = sub_140a847f0(out->type, GB_GP(const char, TypeInfoVa)) ? in : nullptr;
            return;
        }
    }
    // get_functor_type_tag
    out->type = GB_GP(const char, TypeInfoVa);
    out->cv_qualified = 0;
}

}  // namespace

// 0x1405ccfa0  unsigned int GetTick(eTimingSystem)
std::uint32_t GetTick(std::int32_t timingSystem)
{
    char* app = App();
    if (timingSystem != 0)
        return F<std::uint32_t>(app, 0x1d4);
    return F<std::uint32_t>(app, 0x1cc);
}

// 0x1405cd030  float SinPulseByMS(int ms)
float SinPulseByMS(std::int32_t ms)
{
    char* app = App();
    std::uint32_t tick = F<std::uint32_t>(app, 0x1cc);
    std::int32_t rem = static_cast<std::int32_t>(tick % static_cast<std::uint32_t>(ms));
    float ratio = static_cast<float>(rem) / static_cast<float>(ms);
    double d = static_cast<double>(ratio) * GB_G(const double, 0x140c8ccc0);  // M_PI
    d = d + d;                                                               // *2
    return static_cast<float>(std::sin(d));
}

// 0x1405c6480
void sub_1405c6480(void* self)
{
    char* begin = F<char*>(self, 0x0);
    char* end = F<char*>(self, 0x8);
    char* last = end;
    if (begin != end) {
        for (char* s = begin; s != end; s += 0x20)
            DestroyString(s);
        char* cur = F<char*>(self, 0x0);
        F<char*>(self, 0x8) = begin;
        F<std::uint32_t>(self, 0x18) = 0;
        if (begin == cur) {
            last = begin;
        } else {
            for (; cur != begin; cur += 0x20)
                DestroyString(cur);
            last = F<char*>(self, 0x0);
        }
    }
    if (last != nullptr)
        ::operator delete(last, static_cast<std::size_t>(F<char*>(self, 0x10) - last));
}

// 0x1405c6540
void sub_1405c6540(void* self)
{
    DestroyString(static_cast<char*>(self) + 0x98);
    DestroyString(static_cast<char*>(self) + 0x70);
    DestroyString(static_cast<char*>(self) + 0x40);
    DestroyString(static_cast<char*>(self) + 0x08);
}

// 0x1405cd100
void* sub_1405cd100(void* self)
{
    if (F<std::int32_t>(self, 0x10) == 16) {
        void* obj = F<void*>(self, 0x2c0);
        if (obj != nullptr)
            GB_VCALL(void(void*), obj, 0x8)(obj);
    }
    std::memset(static_cast<char*>(self) + 0x2b8, 0, 0x10);
    return self;
}

// 0x1405cd150
void sub_1405cd150(void* self)
{
    std::memset(static_cast<char*>(self) + 0x2b8, 0, 0x10);
}

// boost::function invokers.
// 0x1405cd0e0 / 0x1405cd1a0: void (T::*)()
void BoundMemFnInvoke0(const BoundMemFn* b)
{
    char* self = BoundThis(b);
    reinterpret_cast<void (*)(void*)>(BoundFn(b, self))(self);
}
// 0x1405cd160 / 0x1405cd180 / 0x1405cd1c0: void (T::*)(A*)
void BoundMemFnInvoke1(const BoundMemFn* b, void* a0)
{
    char* self = BoundThis(b);
    reinterpret_cast<void (*)(void*, void*)>(BoundFn(b, self))(self, a0);
}

// 0x1405cd1e0  GameTimer deleting destructor
void GameTimer_deleting_dtor(void* self)
{
    F<char*>(self, 0x0) = GB_G(char*, 0x140d07fb0) + 0x10;  // vtable for GameTimer
    void** map = F<void**>(self, 0x30);
    if (map != nullptr) {
        void** node = F<void**>(self, 0x58);
        void** stop = F<void**>(self, 0x78) + 1;
        while (node < stop) {
            void* p = *node;
            ++node;
            ::operator delete(p, 0x200);
        }
        ::operator delete(F<void*>(self, 0x30), F<std::size_t>(self, 0x38) * 8);
    }
    ::operator delete(self, 0x88);
}

// functor_manager<bind_t<...>>::manage
void Manage_RTFont_mf0(const void* in, FunctionBufferType* out, std::uint32_t op)   // 0x1405cd260
{ ManageSmallFunctor<0x140c8d650>(in, out, op); }
void Manage_Message_mf1_Entity(const void* in, FunctionBufferType* out, std::uint32_t op)   // 0x1405cd2f0
{ ManageSmallFunctor<0x140c8d498>(in, out, op); }
void Manage_Message_mf1_VariantList(const void* in, FunctionBufferType* out, std::uint32_t op)  // 0x1405cd380
{ ManageSmallFunctor<0x140c8d488>(in, out, op); }
void Manage_Surface_mf0(const void* in, FunctionBufferType* out, std::uint32_t op)  // 0x1405cd410
{ ManageSmallFunctor<0x140c8d400>(in, out, op); }

}  // namespace proton

GB_HOOK(0x1405ccfa0, proton::GetTick)
GB_HOOK(0x1405cd030, proton::SinPulseByMS)
GB_HOOK(0x1405c6480, proton::sub_1405c6480)
GB_HOOK(0x1405c6540, proton::sub_1405c6540)
GB_HOOK(0x1405cd100, proton::sub_1405cd100)
GB_HOOK(0x1405cd150, proton::sub_1405cd150)
GB_HOOK(0x1405cd0e0, proton::BoundMemFnInvoke0)
GB_HOOK(0x1405cd1a0, proton::BoundMemFnInvoke0)
GB_HOOK(0x1405cd160, proton::BoundMemFnInvoke1)
GB_HOOK(0x1405cd180, proton::BoundMemFnInvoke1)
GB_HOOK(0x1405cd1c0, proton::BoundMemFnInvoke1)
GB_HOOK(0x1405cd1e0, proton::GameTimer_deleting_dtor)
GB_HOOK(0x1405cd260, proton::Manage_RTFont_mf0)
GB_HOOK(0x1405cd2f0, proton::Manage_Message_mf1_Entity)
GB_HOOK(0x1405cd380, proton::Manage_Message_mf1_VariantList)
GB_HOOK(0x1405cd410, proton::Manage_Surface_mf0)
