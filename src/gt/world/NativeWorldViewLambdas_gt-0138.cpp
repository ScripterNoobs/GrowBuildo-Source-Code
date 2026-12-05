// Batch gt-0138 (index 137): std::function managers/invokers of
// NativeWorldView lambdas and of several GameLogic/world helper lambdas.
// Translated from text/chunks/1402428b0.asm (lines 12229..13130) and the
// ida-full Hex-Rays output.
//
// libstdc++ std::function layout: _Any_data _M_functor (16 bytes),
// _M_manager at +0x10, _M_invoker at +0x18.  A manager is
//   bool _M_manager(_Any_data& dest, const _Any_data& src, _Manager_operation op)
// with op 0 = __get_type_info, 1 = __get_functor_ptr, 2 = __clone_functor,
// 3 = __destroy_functor.  Invokers receive every argument by reference.
#include <cstdint>
#include <cstdlib>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void* sub_140af2030(std::uint64_t size);              // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);      // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);              // __cxa_allocate_exception
void sub_140abd5c0(void* self, const char* what);     // std::runtime_error::runtime_error(const char*)
void sub_140abd840(void* self);                       // std::runtime_error::~runtime_error
[[noreturn]] void sub_140af2760(void* ex, void* tinfo, void (*dtor)(void*));  // __cxa_throw
void sub_140af2410(void* ex);                         // __cxa_free_exception
[[noreturn]] void sub_140b99cb0();                    // std::__throw_bad_function_call
void sub_1401d02e0(void* self);                       // deleting dtor (speculatively devirtualised)
void sub_1407c30d0(void* tree, void* node);           // _Rb_tree::_M_erase (recursive)
void* sub_140b95420(void* obj);                       // context reset (guard destructor)
void sub_14083ec00(void* arg);
void sub_14083dec0(void* arg, std::uint32_t a, std::uint32_t b);
std::uint64_t sub_1401d8ec0(void* self, void* arg);
void sub_1401d94c0(void* self, float value, std::uint32_t flag);
std::uint64_t sub_1401f3c90(void* a, void* b, void* c, void* d);
std::uint64_t sub_1401cdf70(void* a, void* b, void* c, std::uint64_t d);
std::uint8_t* sub_140008d50();                        // lazily created app singleton
int rand(void);                                       // CRT import (thunk 0x1409e11d0)
}

namespace gt::world {

namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;

struct Bytes16 { u64 a, b; };
struct Bytes24 { u64 a, b, c; };
struct Bytes32 { u64 a, b, c, d; };
struct Bytes40 { u64 a, b, c, d, e; };

// Manager for a heap-stored functor of type T (clone = new + copy,
// destroy = sized delete).  Returns false for every operation.
template <class T>
inline bool HeapFunctorManager(void** dest, void* const* src, int op, void* tinfo) {
    if (op == 0) {
        *dest = tinfo;
        return false;
    }
    if (op == 1) {
        *dest = *src;
    } else if (op == 2) {
        const T* from = static_cast<const T*>(*src);
        T* to = static_cast<T*>(sub_140af2030(sizeof(T)));
        *to = *from;
        *dest = to;
    } else if (op == 3) {
        if (*dest != nullptr) sub_140af1ff0(*dest, sizeof(T));
    }
    return false;
}

// Manager for an empty (stateless) locally stored functor.
inline bool EmptyFunctorManager(void** dest, void* src, int op, void* tinfo) {
    if (op == 0) {
        *dest = tinfo;
        return false;
    }
    if (op == 1) *dest = src;
    return false;
}

}  // namespace

// 0x14024d760: manager, NativeWorldView::DrawTreeTile(...)::{lambda()#5}
// (one pointer stored locally).
bool DrawTreeTile_Lambda5_Manager(void** dest, void** src, int op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140bfbbf8);
        return false;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return false;
}

// 0x14024d7a0: manager for an empty lambda (typeinfo 0x140bfbbd8).
bool EmptyLambda_bfbbd8_Manager(void** dest, void* src, int op) {
    return EmptyFunctorManager(dest, src, op, GB_GP(void, 0x140bfbbd8));
}

// 0x14024d7d0: returns the pointer stored at 0x140d09930.
void* sub_14024d7d0() {
    return GB_G(void*, 0x140d09930);
}

// 0x14024d7e0: manager, NativeWorldView::DrawTreeTile(...)::{lambda()#6} (empty).
bool DrawTreeTile_Lambda6_Manager(void** dest, void* src, int op) {
    return EmptyFunctorManager(dest, src, op, GB_GP(void, 0x140bfbbc8));
}

// 0x14024d810: manager, NativeWorldView::FishResetTank(...)::{lambda(gt::NativeWorldFish&)#1}
bool FishResetTank_Lambda1_Manager(void** dest, void** src, int op) {
    return HeapFunctorManager<Bytes32>(dest, src, op, GB_GP(void, 0x140bfc288));
}

// 0x14024d8a0: manager, NativeWorldView::Draw(...)::{lambda(gt::WorldLightingContext&)#1}
bool Draw_Lambda1_Manager(void** dest, void** src, int op) {
    return HeapFunctorManager<Bytes32>(dest, src, op, GB_GP(void, 0x140bfc1a8));
}

// 0x14024d930: manager, NativeWorldView::DrawWithLighting(...)::{lambda()#1}::
//              operator()()::{lambda(gt::Particle&, unsigned long long)#1}
bool DrawWithLighting_ParticleLambda_Manager(void** dest, void** src, int op) {
    return HeapFunctorManager<Bytes24>(dest, src, op, GB_GP(void, 0x140bfc198));
}

// 0x14024d9c0: manager, NativeWorldView::AddText(...)::{lambda(gt::TextManagerAddContext&)#1}
bool AddText_Lambda1_Manager(void** dest, void** src, int op) {
    return HeapFunctorManager<Bytes40>(dest, src, op, GB_GP(void, 0x140bfc008));
}

// 0x14024da60: manager, NativeWorldView::DrawTreeTile(...)::{lambda(gt::WorldCameraImage const&)#1}
bool DrawTreeTile_CameraImageLambda_Manager(void** dest, void** src, int op) {
    return HeapFunctorManager<Bytes24>(dest, src, op, GB_GP(void, 0x140bfbc88));
}

// 0x14024daf0: manager, NativeWorldView::DrawTreeTile(...)::
//              {lambda(unsigned long long,int,float,std::array<float,2>&,unsigned int)#1}
bool DrawTreeTile_SpriteLambda_Manager(void** dest, void** src, int op) {
    return HeapFunctorManager<Bytes24>(dest, src, op, GB_GP(void, 0x140bfbc18));
}

// 0x14024db80: manager, DrawTreeTile lambda (typeinfo 0x140bfbbe8).
bool DrawTreeTile_Lambda_bfbbe8_Manager(void** dest, void** src, int op) {
    return HeapFunctorManager<Bytes24>(dest, src, op, GB_GP(void, 0x140bfbbe8));
}

// 0x14024dc10: manager, NativeWorldView::DrawTreeTile(...)::
//              {lambda(gt::WorldCameraImage const&, unsigned long long)#1}
bool DrawTreeTile_CameraImageIndexLambda_Manager(void** dest, void** src, int op) {
    return HeapFunctorManager<Bytes24>(dest, src, op, GB_GP(void, 0x140bfbbb8));
}

namespace {

// Disposes a map value (owning pointer to a polymorphic object).  The
// original speculatively devirtualises the deleting destructor (vtable
// slot +8) to 0x1401d02e0 and inlines it.
inline void DisposeContextValue(u8* v) noexcept {
    void* fn = *reinterpret_cast<void**>(*reinterpret_cast<std::uintptr_t*>(v) + 8);
    if (fn == reinterpret_cast<void*>(&sub_1401d02e0)) {
        u8* vec = GB_FIELD(u8*, v, 0x70);
        if (vec != nullptr) sub_140af1ff0(vec, GB_FIELD(u64, v, 0x80) - reinterpret_cast<u64>(vec));
        u8* s = GB_FIELD(u8*, v, 0x50);
        if (s != v + 0x60) sub_140af1ff0(s, GB_FIELD(u64, v, 0x60) + 1);
        s = GB_FIELD(u8*, v, 0x30);
        if (s != v + 0x40) sub_140af1ff0(s, GB_FIELD(u64, v, 0x40) + 1);
        s = GB_FIELD(u8*, v, 0x10);
        if (s != v + 0x20) sub_140af1ff0(s, GB_FIELD(u64, v, 0x20) + 1);
        sub_140af1ff0(v, 0xd0);
    } else {
        reinterpret_cast<void (*)(void*)>(fn)(v);
    }
}

// Inlined _Rb_tree::_M_erase(root) of the map at obj+0x178 (header +0x180).
inline void EraseContextMap(u8* obj, u8* node) noexcept {
    while (node != nullptr) {
        u8* cur = node;
        sub_1407c30d0(obj + 0x178, GB_FIELD(void*, node, 0x18));
        u8* value = GB_FIELD(u8*, cur, 0x28);
        node = GB_FIELD(u8*, node, 0x10);
        if (value != nullptr) DisposeContextValue(value);
        sub_140af1ff0(cur, 0x30);
    }
}

inline void ResetContextMapHeader(u8* obj) {
    GB_FIELD(u64, obj, 0x188) = 0;
    GB_FIELD(u8*, obj, 0x190) = obj + 0x180;
    GB_FIELD(u8*, obj, 0x198) = obj + 0x180;
    GB_FIELD(u64, obj, 0x1a0) = 0;
}

// Scope guard: its destructor is the context reset (0x140b95420, inlined in
// the original on the normal path and called from the landing pad).
struct ContextResetGuard {
    u8* obj;
    ~ContextResetGuard() { sub_140b95420(obj); }
};

}  // namespace

// 0x14024dca0: invoker; functor stores two qwords locally, argument is a
// reference to {context object, target}.
void ContextInvoker_14024dca0(u64* functor, void** arg) {
    u8* vec = static_cast<u8*>(arg[1]);
    u64 begin = GB_FIELD(u64, vec, 0x8);
    if (begin != GB_FIELD(u64, vec, 0x10)) GB_FIELD(u64, vec, 0x10) = begin;
    u8* obj = static_cast<u8*>(arg[0]);
    u64 v1 = functor[1];
    u64 v0 = functor[0];
    u8* root = GB_FIELD(u8*, obj, 0x188);
    GB_FIELD(u64, obj, 0x170) = v1;
    GB_FIELD(u64, obj, 0x148) = v0;
    EraseContextMap(obj, root);
    void* target = arg[1];
    ResetContextMapHeader(obj);
    ContextResetGuard guard{obj};
    sub_14083ec00(target);
}

// 0x14024df40: invoker; heap functor {q0, q1, u32* a, u32* b}.
void ContextInvoker_14024df40(u64** functor, void** arg) {
    u64* f = *functor;
    u32 b = *reinterpret_cast<u32*>(f[3]);
    u32 a = *reinterpret_cast<u32*>(f[2]);
    u64 v1 = f[1];
    u64 v0 = f[0];
    u8* obj = static_cast<u8*>(arg[0]);
    u8* root = GB_FIELD(u8*, obj, 0x188);
    GB_FIELD(u64, obj, 0x148) = v0;
    GB_FIELD(u64, obj, 0x170) = v1;
    EraseContextMap(obj, root);
    void* target = arg[1];
    ResetContextMapHeader(obj);
    ContextResetGuard guard{obj};
    sub_14083dec0(target, a, b);
}

// 0x14024e1e0: invoker of a [this] lambda -> sub_1401d8ec0(this, arg).
u64 ThisLambdaInvoker_14024e1e0(void** functor, void* arg) {
    return sub_1401d8ec0(*functor, arg);
}

// 0x14024e1f0: invoker; forwards to the time-of-day std::function<int()>
// at this+0x978, throws std::runtime_error when it is empty.
int GameLogicTimeOfDayInvoker(u8** functor) {
    u8* self = *functor;
    if (GB_FIELD(u64, self, 0x988) != 0)
        return reinterpret_cast<int (*)(void*)>(GB_FIELD(void*, self, 0x990))(self + 0x978);
    void* ex = sub_140af2120(0x10);
    {
        // Landing pad of the original: if the constructor throws, the
        // exception object is freed and unwinding continues.
        struct FreeOnUnwind {
            void* ex;
            ~FreeOnUnwind() {
                if (ex != nullptr) sub_140af2410(ex);
            }
        } free_guard{ex};
        // "background GameLogic time of day unavailable"
        sub_140abd5c0(ex, GB_GP(const char, 0x140bf84c0));
        free_guard.ex = nullptr;  // constructed: nothing to free
    }
    sub_140af2760(ex, GB_G(void*, 0x140d06a80), &sub_140abd840);
}

// 0x14024e260: invoker -> sub_1401d94c0(this, *float, *u8).
void ThisLambdaInvoker_14024e260(void** functor, float* value, u8* flag) {
    sub_1401d94c0(*functor, *value, *flag);
}

// 0x14024e270: invoker; random int in [*lo, *hi) via rand() (returns *lo when equal).
int RandomRangeInvoker(void* /*functor*/, u32* lo, int* hi) {
    int h = *hi;
    u32 l = *lo;
    if (h != static_cast<int>(l)) {
        int r = rand();
        l += static_cast<u32>(r % static_cast<int>(static_cast<u32>(h) - l));
    }
    return static_cast<int>(l);
}

// 0x14024e2a0: invoker -> sub_1401f3c90(cap[3], cap[0], cap[1], arg).
u64 LambdaInvoker_14024e2a0(void*** functor, void* arg) {
    void** cap = *functor;
    return sub_1401f3c90(cap[3], cap[0], cap[1], arg);
}

// 0x14024e2c0: invoker -> sub_1401cdf70(cap[2], cap[0], arg1, *arg2).
u64 LambdaInvoker_14024e2c0(void*** functor, void* arg1, u64* arg2) {
    void** cap = *functor;
    return sub_1401cdf70(cap[2], cap[0], arg1, *arg2);
}

namespace {

// Common body of 0x14024e2e0/e340/e3a0/e410: copy the app field +0xe59c to
// self+0xa28, call the std::function at self+0x720 and store lanes 0,1 of its
// first and lanes 2,3 of its second 16-byte half (shufps 0xe4) at self+0xa50.
inline void RefreshFromProvider(u8* self) {
    u8* app = sub_140008d50();
    GB_FIELD(u32, self, 0xa28) = GB_FIELD(u32, app, 0xe59c);
    if (GB_FIELD(u64, self, 0x730) == 0) sub_140b99cb0();
    u32* r = reinterpret_cast<u32* (*)(void*)>(GB_FIELD(void*, self, 0x738))(self + 0x720);
    u32 l0 = r[0], l1 = r[1], l2 = r[6], l3 = r[7];
    GB_FIELD(u32, self, 0xa50) = l0;
    GB_FIELD(u32, self, 0xa54) = l1;
    GB_FIELD(u32, self, 0xa58) = l2;
    GB_FIELD(u32, self, 0xa5c) = l3;
}

}  // namespace

// 0x14024e2e0
u8* ProviderInvoker_14024e2e0(u8** functor) {
    u8* self = *functor;
    RefreshFromProvider(self);
    return self + 0xa28;
}

// 0x14024e340 (identical body, different lambda)
u8* ProviderInvoker_14024e340(u8** functor) {
    u8* self = *functor;
    RefreshFromProvider(self);
    return self + 0xa28;
}

// 0x14024e3a0
u8* ProviderInvoker_14024e3a0(u8** functor) {
    u8* self = GB_FIELD(u8*, *functor, 0x1940);
    RefreshFromProvider(self);
    return *functor + 0x1960;
}

// 0x14024e410
u8* ProviderInvoker_14024e410(u8** functor) {
    u8* self = GB_FIELD(u8*, *functor, 0x1940);
    RefreshFromProvider(self);
    return self + 0xa28;
}

// 0x14024e470: invoker; calls the captured std::function<T*()> and then the
// std::function at result+0x368 with the argument.
u64 NestedFunctionInvoker(u8** functor, void* arg) {
    u8* fn = *functor;
    if (GB_FIELD(u64, fn, 0x10) == 0) sub_140b99cb0();
    u8* o = reinterpret_cast<u8* (*)(void*)>(GB_FIELD(void*, fn, 0x18))(fn);
    if (GB_FIELD(u64, o, 0x378) == 0) sub_140b99cb0();
    return reinterpret_cast<u64 (*)(void*, void*)>(GB_FIELD(void*, o, 0x380))(o + 0x368, arg);
}

}  // namespace gt::world

GB_HOOK(0x14024d760, gt::world::DrawTreeTile_Lambda5_Manager)
GB_HOOK(0x14024d7a0, gt::world::EmptyLambda_bfbbd8_Manager)
GB_HOOK(0x14024d7d0, gt::world::sub_14024d7d0)
GB_HOOK(0x14024d7e0, gt::world::DrawTreeTile_Lambda6_Manager)
GB_HOOK(0x14024d810, gt::world::FishResetTank_Lambda1_Manager)
GB_HOOK(0x14024d8a0, gt::world::Draw_Lambda1_Manager)
GB_HOOK(0x14024d930, gt::world::DrawWithLighting_ParticleLambda_Manager)
GB_HOOK(0x14024d9c0, gt::world::AddText_Lambda1_Manager)
GB_HOOK(0x14024da60, gt::world::DrawTreeTile_CameraImageLambda_Manager)
GB_HOOK(0x14024daf0, gt::world::DrawTreeTile_SpriteLambda_Manager)
GB_HOOK(0x14024db80, gt::world::DrawTreeTile_Lambda_bfbbe8_Manager)
GB_HOOK(0x14024dc10, gt::world::DrawTreeTile_CameraImageIndexLambda_Manager)
GB_HOOK(0x14024dca0, gt::world::ContextInvoker_14024dca0)
GB_HOOK(0x14024df40, gt::world::ContextInvoker_14024df40)
GB_HOOK(0x14024e1e0, gt::world::ThisLambdaInvoker_14024e1e0)
GB_HOOK(0x14024e1f0, gt::world::GameLogicTimeOfDayInvoker)
GB_HOOK(0x14024e260, gt::world::ThisLambdaInvoker_14024e260)
GB_HOOK(0x14024e270, gt::world::RandomRangeInvoker)
GB_HOOK(0x14024e2a0, gt::world::LambdaInvoker_14024e2a0)
GB_HOOK(0x14024e2c0, gt::world::LambdaInvoker_14024e2c0)
GB_HOOK(0x14024e2e0, gt::world::ProviderInvoker_14024e2e0)
GB_HOOK(0x14024e340, gt::world::ProviderInvoker_14024e340)
GB_HOOK(0x14024e3a0, gt::world::ProviderInvoker_14024e3a0)
GB_HOOK(0x14024e410, gt::world::ProviderInvoker_14024e410)
GB_HOOK(0x14024e470, gt::world::NestedFunctionInvoker)
