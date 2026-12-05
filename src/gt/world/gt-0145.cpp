// gt-0145 (batch index 144): std::function managers/invokers of NativeWorldView
// lambdas (ProcessFloor, UpdateLocalAvatarParent, UpdateLocalAvatarMotion,
// CheckAvatarData, UpdateControllerMovement, ApplyAcceleration; names from the
// typeinfo each manager returns for op 0) and a few small invokers.
//
// std::function layout (libstdc++): _Any_data +0x00 (16 bytes), _M_manager
// +0x10, _M_invoker +0x18.  Manager ops: 0 get_type_info, 1 get_functor_ptr,
// 2 clone_functor, 3 destroy_functor.  All heap-stored functors here are plain
// trivially copyable closures (copied with movdqu / mov).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                         // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                         // __cxa_allocate_exception
void sub_140af2410(void* e);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);                   // std::logic_error(const char*)
void sub_140aa5e20(void* e);                                     // ~logic_error
void sub_140abd5c0(void* e, const char* what);                   // std::runtime_error(const char*)
void sub_140abd840(void* e);                                     // ~runtime_error
[[noreturn]] void sub_140b99cb0();                               // std::__throw_bad_function_call
void* sub_140aec260(void* node);                                 // _Rb_tree_increment

// original code
std::uint64_t sub_1405c20c0(void* a);
std::uint32_t sub_14073e870(void* a);  // returns the float bits in eax
std::uint64_t sub_140214b80(void* a, void* b, void* c, void* d);
std::uint64_t sub_14019ff30(void* a, void* b, void* c, void* d, float e, float f, std::uint32_t g);
void* sub_1407e3b80(void* out, void* in);
}

namespace gt::world {
namespace {

using u8p = std::uint8_t*;

template <class T>
inline T& F(void* base, std::uint64_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<u8p>(base) + off);
}

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

[[noreturn]] void ThrowLogicError(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140aa5ba0(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

[[noreturn]] void ThrowRuntimeError(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140abd5c0(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

// _Function_handler<..., Lambda>::_M_manager for a heap-stored trivially
// copyable closure of Size bytes.  TypeInfo: address of the typeinfo object;
// FromSlot: the original loads it from a pointer slot (mov) instead of lea.
template <std::uint64_t Size, std::uint64_t TypeInfoVA, bool FromSlot>
std::uint64_t HeapLambdaManager(void** dest, void* const* src, std::int32_t op) {
    if (op == 0) {
        if constexpr (FromSlot)
            *dest = GB_G(void*, TypeInfoVA);
        else
            *dest = GB_GP(void, TypeInfoVA);
        return 0;
    }
    if (op == 1) {
        *dest = *src;
    } else if (op == 2) {
        void* from = *src;
        void* p = sub_140af2030(Size);
        std::memcpy(p, from, Size);
        *dest = p;
    } else if (op == 3) {
        if (*dest != nullptr) sub_140af1ff0(*dest, Size);
    }
    return 0;
}

// Saturating float -> int adjustment used by the three "token window" lambdas:
// v += (int)((-0.5f * q[3]) + q[0]) with the original out-of-range handling.
inline std::uint32_t AddHalfOffset(std::uint32_t v, const float* q) {
    float x = -0.5f * q[3];
    x = x + q[0];
    if (x != x) return v;
    if (x >= 2147483648.0f) return v + 0x7fffffffu;
    if (x <= -2147483648.0f) return v + 0x80000000u;
    return v + static_cast<std::uint32_t>(static_cast<std::int32_t>(x));
}

// Object holding a std::function at +0x00 and a float* at +0x40.
inline std::uint32_t InvokeFn(void* fn) {
    using Inv = std::uint32_t (*)(void*);
    return F<Inv>(fn, 0x18)(fn);
}

}  // namespace

// ---- managers ----------------------------------------------------------------
std::uint64_t Manager_258b00(void** d, void* const* s, std::int32_t op) { return HeapLambdaManager<0x20, 0x140c012e0, false>(d, s, op); }
std::uint64_t Manager_258b90(void** d, void* const* s, std::int32_t op) { return HeapLambdaManager<0x48, 0x140d06bc0, true>(d, s, op); }
// ProcessFloor(...)::{lambda()#4}
std::uint64_t Manager_258c40(void** d, void* const* s, std::int32_t op) { return HeapLambdaManager<0x18, 0x140c01260, false>(d, s, op); }
// UpdateLocalAvatarParent(...)::{lambda(gt::UpdatePacket const&)#1}
std::uint64_t Manager_258cd0(void** d, void* const* s, std::int32_t op) { return HeapLambdaManager<0x18, 0x140c011c0, false>(d, s, op); }
// UpdateLocalAvatarParent(...)::{lambda(gt::NetAvatarConstructOwner&)#2}
std::uint64_t Manager_258d60(void** d, void* const* s, std::int32_t op) { return HeapLambdaManager<0x38, 0x140c01100, false>(d, s, op); }
// UpdateLocalAvatarParent(...)::{lambda(gt::NetAvatarConstructOwner&)#3}
std::uint64_t Manager_258e00(void** d, void* const* s, std::int32_t op) { return HeapLambdaManager<0x30, 0x140c010f0, false>(d, s, op); }
// UpdateLocalAvatarParent(...)::{lambda(gt::NetAvatarConstructOwner&, unsigned int)#1}
std::uint64_t Manager_258ea0(void** d, void* const* s, std::int32_t op) { return HeapLambdaManager<0x28, 0x140c010e0, false>(d, s, op); }
std::uint64_t Manager_258f40(void** d, void* const* s, std::int32_t op) { return HeapLambdaManager<0x30, 0x140c010d0, false>(d, s, op); }
std::uint64_t Manager_258fe0(void** d, void* const* s, std::int32_t op) { return HeapLambdaManager<0x20, 0x140c010c0, false>(d, s, op); }
std::uint64_t Manager_259070(void** d, void* const* s, std::int32_t op) { return HeapLambdaManager<0x30, 0x140c010b0, false>(d, s, op); }
std::uint64_t Manager_259110(void** d, void* const* s, std::int32_t op) { return HeapLambdaManager<0x28, 0x140c010a0, false>(d, s, op); }
// UpdateLocalAvatarMotion(...)::{lambda(unsigned long long,float,float,float,float,int,unsigned int)#1}
std::uint64_t Manager_2591b0(void** d, void* const* s, std::int32_t op) { return HeapLambdaManager<0x18, 0x140c01070, false>(d, s, op); }
std::uint64_t Manager_259240(void** d, void* const* s, std::int32_t op) { return HeapLambdaManager<0x30, 0x140c01060, false>(d, s, op); }
std::uint64_t Manager_2592e0(void** d, void* const* s, std::int32_t op) { return HeapLambdaManager<0x38, 0x140c01040, false>(d, s, op); }
// CheckAvatarData(...)::{lambda()#2}
std::uint64_t Manager_259380(void** d, void* const* s, std::int32_t op) { return HeapLambdaManager<0x18, 0x140c01010, false>(d, s, op); }
// CheckAvatarData(...)::{lambda(gt::UpdatePacket const&)#1}
std::uint64_t Manager_259410(void** d, void* const* s, std::int32_t op) { return HeapLambdaManager<0x18, 0x140c00ff0, false>(d, s, op); }
// UpdateControllerMovement(...)::{lambda(gt::NetAvatarConstructOwner&)#1}
std::uint64_t Manager_2594a0(void** d, void* const* s, std::int32_t op) { return HeapLambdaManager<0x18, 0x140c00fe0, false>(d, s, op); }
// UpdateControllerMovement(...)::{lambda(gt::NetAvatarConstructOwner&, float)#1}
std::uint64_t Manager_259530(void** d, void* const* s, std::int32_t op) { return HeapLambdaManager<0x28, 0x140c00fd0, false>(d, s, op); }
// UpdateControllerMovement(...)::{lambda#3}::...::{lambda(NetAvatarConstructOwner&, WorldTileData&)#1}
std::uint64_t Manager_2595d0(void** d, void* const* s, std::int32_t op) { return HeapLambdaManager<0x20, 0x140c00f30, false>(d, s, op); }
// UpdateControllerMovement(...)::{lambda#3}::...::{lambda(unsigned long long, WorldTileData&, int)#1}
std::uint64_t Manager_259660(void** d, void* const* s, std::int32_t op) { return HeapLambdaManager<0x18, 0x140c00f20, false>(d, s, op); }
// UpdateControllerMovement(...)::{lambda#3}::...::{lambda(NetAvatarConstructOwner&, WorldTileData&, unsigned int)#1}
std::uint64_t Manager_2596f0(void** d, void* const* s, std::int32_t op) { return HeapLambdaManager<0x20, 0x140c00f10, false>(d, s, op); }
// UpdateControllerMovement(...)::{lambda(gt::NetAvatarConstructOwner&)#3}
std::uint64_t Manager_259780(void** d, void* const* s, std::int32_t op) { return HeapLambdaManager<0x30, 0x140c00f00, false>(d, s, op); }
// ApplyAcceleration(...)::{lambda()#3}
std::uint64_t Manager_259820(void** d, void* const* s, std::int32_t op) { return HeapLambdaManager<0x18, 0x140c00ec0, false>(d, s, op); }
// ApplyAcceleration(...)::{lambda()#6}
std::uint64_t Manager_2598b0(void** d, void* const* s, std::int32_t op) { return HeapLambdaManager<0x18, 0x140c00e90, false>(d, s, op); }

// ---- invokers ----------------------------------------------------------------

// 0x140259940: forwards its argument (tail call).
std::uint64_t Invoke_259940(void* /*functor*/, void* arg) { return sub_1405c20c0(arg); }

// 0x140259950: closure {int* counter}; argument object +0x38 -> +0x14 must be 1.
void* Invoke_259950(void** closure, void* arg) {
    if (F<std::int32_t>(F<void*>(arg, 0x38), 0x14) != 1)
        ThrowRuntimeError("unexpected ingress integrity reason");
    std::uint32_t* counter = static_cast<std::uint32_t*>(*closure);
    *counter += 1;
    return counter;
}

// 0x1402599c0: closure {int* counter}.
std::int32_t Invoke_2599c0(void** closure, void* a2, void* a3) {
    void* obj = F<void*>(a3, 0x0);
    *static_cast<std::uint32_t*>(*closure) += 1;
    std::int32_t state = F<std::int32_t>(obj, 0xc8);
    if (F<std::uint8_t>(a3, 0xc) == 0) return state != 2;
    if (state != 2) return state != 7;
    std::uint32_t base = F<std::uint32_t>(a3, 0x14);
    std::uint32_t bits = sub_14073e870(reinterpret_cast<u8p>(a2) + 0x10);
    float f;
    std::memcpy(&f, &bits, 4);
    std::uint32_t c1;
    if (f != f)
        c1 = 0;
    else if (f >= 2147483648.0f)
        c1 = 0x7fffffffu;
    else if (f <= -2147483648.0f)
        c1 = 0x80000000u;
    else
        c1 = static_cast<std::uint32_t>(static_cast<std::int32_t>(f));
    float g = F<float>(obj, 0x8);
    std::uint32_t lhs = base + c1;
    std::uint32_t c2;
    if (g != g)
        c2 = 1;
    else if (g >= 2147483648.0f)
        c2 = 0x80000000u;
    else if (g <= -2147483648.0f)
        c2 = 0x80000001u;
    else
        c2 = static_cast<std::uint32_t>(static_cast<std::int32_t>(g)) + 1u;
    return lhs == c2;
}

// 0x140259ab0
void Invoke_259ab0(void* /*functor*/, void* arg) { F<std::uint64_t>(arg, 0x88) = 0; }

// 0x140259ac0
std::uint32_t Invoke_259ac0(void* /*functor*/, void* arg) { return F<std::uint8_t>(arg, 0xb8); }

// 0x140259ad0 / 0x140259fb0: closure* -> {obj, src, fnobj}.
std::uint64_t Invoke_TokenWindow3(void** closure, void* /*a2*/, void* /*a3*/) {
    void** cap = static_cast<void**>(*closure);
    void* src = cap[1];
    void* obj = cap[0];
    void* fn = cap[2];
    std::uint32_t v1a4 = F<std::uint32_t>(src, 0x1a4);
    std::uint32_t old = F<std::uint32_t>(obj, 0x2f0);
    F<std::uint32_t>(obj, 0x2ec) = v1a4;
    if (F<void*>(fn, 0x10) == nullptr) sub_140b99cb0();
    std::uint64_t result;
    if (InvokeFn(fn) < old) {
        result = 0;
    } else {
        if (F<void*>(fn, 0x10) == nullptr) sub_140b99cb0();
        std::uint32_t v = InvokeFn(fn);
        const float* q = F<const float*>(fn, 0x40);
        if (q == nullptr) q = GB_G(const float*, 0x140d05260);
        F<std::uint32_t>(obj, 0x2f0) = AddHalfOffset(v, q);
        result = 1;
    }
    F<std::uint32_t>(cap[1], 0xe0) = F<std::uint32_t>(cap[0], 0x2f0);
    return result;
}

// 0x140259bb0: closure {owner}; finds the avatar whose 32-bit token matches.
std::uint64_t Invoke_259bb0(void** closure, std::int32_t* token) {
    u8p owner = static_cast<u8p>(*closure);
    std::uint32_t want = static_cast<std::uint32_t>(*token);
    void* node = F<void*>(owner, 0x1b28);
    void* header = owner + 0x1b18;
    while (node != header) {
        void* entry = F<void*>(node, 0x28);
        void* rec = F<void*>(entry, 0x1470);
        void* sub = F<void*>(rec, 0x1200);
        if (sub == nullptr) sub = rec;
        std::uint32_t key = static_cast<std::uint32_t>(F<std::uint16_t>(sub, 0x111c)) |
                            (static_cast<std::uint32_t>(F<std::uint8_t>(sub, 0x111e)) << 16) |
                            (static_cast<std::uint32_t>(F<std::uint8_t>(sub, 0x111f)) << 24);
        if (want == key) return F<std::uint64_t>(entry, 0x12b8);
        node = sub_140aec260(node);
    }
    ThrowLogicError("controller avatar token unavailable");
}

// 0x140259c80: local parent camera adapter.  Builds a local std::function
// {*a1, 0, sub_140240940, sub_140240ee0} that is only destroyed on the
// exception path (the original elides the no-op destroy on the normal path).
double Invoke_259c80(void** a1, void** a2) {
    struct LocalFn {
        void* storage[2];
        std::uint64_t (*manager)(void*, void*, std::int32_t);
        void* invoker;
        bool armed;
        ~LocalFn() {
            if (armed && manager != nullptr) manager(this, this, 3);
        }
    };
    u8p obj = static_cast<u8p>(*a1);
    std::uint32_t kind = F<std::uint32_t>(*a2, 0x4);
    LocalFn fn;
    fn.manager = GB_FNP(std::uint64_t(void*, void*, std::int32_t), 0x140240940);
    fn.invoker = GB_GP(void, 0x140240ee0);
    fn.storage[1] = nullptr;
    fn.storage[0] = obj;
    fn.armed = true;
    if (kind == 0) ThrowLogicError("local parent null camera native fault adapter");
    if (kind != 0x6000000u) ThrowLogicError("local parent camera renderer unavailable");

    float a = F<float>(obj, 0x1a80);
    float b = F<float>(obj, 0x1a84);
    float d = F<float>(obj, 0x1aa4);
    F<std::uint64_t>(obj, 0x9c8) = 0;
    float c = F<float>(obj, 0x1aa0);
    std::int32_t iy = *GB_G(std::int32_t*, 0x140d099b0);
    std::int32_t ix = *GB_G(std::int32_t*, 0x140d099a0);
    F<float>(obj, 0x9b8) = c;
    F<float>(obj, 0x9bc) = d;
    F<float>(obj, 0x9c0) = a;
    F<float>(obj, 0x9c4) = a;
    float fx = static_cast<float>(ix) / a;
    float fy = static_cast<float>(iy) / a;
    F<float>(obj, 0x9d0) = fx;
    F<float>(obj, 0x9d4) = fy;
    fn.armed = false;
    // xmm0 = the 8 bytes loaded from +0x1a80 (upper half zero)
    float pair[2] = {a, b};
    double ret;
    std::memcpy(&ret, pair, 8);
    return ret;
}

// 0x140259e10: closure {fnobj}; a2 +0xe0 holds the window start.
std::uint64_t Invoke_259e10(void** closure, void* a2, void* /*a3*/) {
    void* fn = *closure;
    std::uint32_t old = F<std::uint32_t>(a2, 0xe0);
    if (F<void*>(fn, 0x10) == nullptr) sub_140b99cb0();
    if (InvokeFn(fn) < old) return 0;
    if (F<void*>(fn, 0x10) == nullptr) sub_140b99cb0();
    std::uint32_t v = InvokeFn(fn);
    const float* q = F<const float*>(fn, 0x40);
    if (q == nullptr) q = GB_G(const float*, 0x140d05260);
    F<std::uint32_t>(a2, 0xe0) = AddHalfOffset(v, q);
    return 1;
}

// 0x140259ed0: closure {obj, fnobj}.
std::uint64_t Invoke_259ed0(void** closure, void* a2, void* /*a3*/) {
    void* obj = closure[0];
    std::uint32_t v1a4 = F<std::uint32_t>(a2, 0x1a4);
    void* fn = closure[1];
    F<std::uint32_t>(obj, 0x2ec) = v1a4;
    std::uint32_t old = F<std::uint32_t>(obj, 0x2f0);
    if (F<void*>(fn, 0x10) == nullptr) sub_140b99cb0();
    std::uint64_t result;
    if (InvokeFn(fn) < old) {
        result = 0;
    } else {
        if (F<void*>(fn, 0x10) == nullptr) sub_140b99cb0();
        std::uint32_t v = InvokeFn(fn);
        const float* q = F<const float*>(fn, 0x40);
        if (q == nullptr) q = GB_G(const float*, 0x140d05260);
        F<std::uint32_t>(obj, 0x2f0) = AddHalfOffset(v, q);
        result = 1;
    }
    F<std::uint32_t>(a2, 0xe0) = F<std::uint32_t>(closure[0], 0x2f0);
    return result;
}

// 0x14025a090
std::uint64_t Invoke_25a090(void** closure) {
    void** cap = static_cast<void**>(*closure);
    return sub_140214b80(cap[3], cap[0], cap[1], cap[2]);
}

// 0x14025a0b0 / 0x14025a0d0 / 0x14025a0f0: struct-returning invokers.
void* Invoke_RectBounds(void* result, void* /*functor*/, void* arg) {
    sub_1407e3b80(result, arg);
    return result;
}

// 0x14025a110
std::uint64_t Invoke_25a110(void** closure, void* a2, float* a3, float* a4, std::uint32_t* a5) {
    void** cap = static_cast<void**>(*closure);
    return sub_14019ff30(cap[2], a2, cap[0], cap[1], *a3, *a4, *a5);
}

}  // namespace gt::world

GB_HOOK(0x140258b00, gt::world::Manager_258b00)
GB_HOOK(0x140258b90, gt::world::Manager_258b90)
GB_HOOK(0x140258c40, gt::world::Manager_258c40)
GB_HOOK(0x140258cd0, gt::world::Manager_258cd0)
GB_HOOK(0x140258d60, gt::world::Manager_258d60)
GB_HOOK(0x140258e00, gt::world::Manager_258e00)
GB_HOOK(0x140258ea0, gt::world::Manager_258ea0)
GB_HOOK(0x140258f40, gt::world::Manager_258f40)
GB_HOOK(0x140258fe0, gt::world::Manager_258fe0)
GB_HOOK(0x140259070, gt::world::Manager_259070)
GB_HOOK(0x140259110, gt::world::Manager_259110)
GB_HOOK(0x1402591b0, gt::world::Manager_2591b0)
GB_HOOK(0x140259240, gt::world::Manager_259240)
GB_HOOK(0x1402592e0, gt::world::Manager_2592e0)
GB_HOOK(0x140259380, gt::world::Manager_259380)
GB_HOOK(0x140259410, gt::world::Manager_259410)
GB_HOOK(0x1402594a0, gt::world::Manager_2594a0)
GB_HOOK(0x140259530, gt::world::Manager_259530)
GB_HOOK(0x1402595d0, gt::world::Manager_2595d0)
GB_HOOK(0x140259660, gt::world::Manager_259660)
GB_HOOK(0x1402596f0, gt::world::Manager_2596f0)
GB_HOOK(0x140259780, gt::world::Manager_259780)
GB_HOOK(0x140259820, gt::world::Manager_259820)
GB_HOOK(0x1402598b0, gt::world::Manager_2598b0)
GB_HOOK(0x140259940, gt::world::Invoke_259940)
GB_HOOK(0x140259950, gt::world::Invoke_259950)
GB_HOOK(0x1402599c0, gt::world::Invoke_2599c0)
GB_HOOK(0x140259ab0, gt::world::Invoke_259ab0)
GB_HOOK(0x140259ac0, gt::world::Invoke_259ac0)
GB_HOOK(0x140259ad0, gt::world::Invoke_TokenWindow3)
GB_HOOK(0x140259bb0, gt::world::Invoke_259bb0)
GB_HOOK(0x140259c80, gt::world::Invoke_259c80)
GB_HOOK(0x140259e10, gt::world::Invoke_259e10)
GB_HOOK(0x140259ed0, gt::world::Invoke_259ed0)
GB_HOOK(0x140259fb0, gt::world::Invoke_TokenWindow3)
GB_HOOK(0x14025a090, gt::world::Invoke_25a090)
GB_HOOK(0x14025a0b0, gt::world::Invoke_RectBounds)
GB_HOOK(0x14025a0d0, gt::world::Invoke_RectBounds)
GB_HOOK(0x14025a0f0, gt::world::Invoke_RectBounds)
GB_HOOK(0x14025a110, gt::world::Invoke_25a110)
