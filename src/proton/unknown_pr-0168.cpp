// pr-0168 (batch 167): std::function<> support code for small functors
// stored in place (libstdc++ _Function_base::_Base_manager<F>::_M_manager and
// _Function_handler<...>::_M_invoke instances), 0x140269b30..0x14026a260.
//
// _M_manager(_Any_data& dest, const _Any_data& src, _Manager_operation op):
//   op 0 (__get_type_info)   -> dest = &typeid(F)
//   op 1 (__get_functor_ptr) -> dest = &src (functor stored in place)
//   op 2 (__clone_functor)   -> copy the functor bytes (4, 8 or 16 bytes;
//                               nothing for empty lambdas)
//   op 3 (__destroy_functor) -> nothing
// All manager paths return false (xor eax,eax).
//
// Typeinfo objects are referenced by address (lea .rdata) or loaded from a
// .refptr slot (mov [rip]) exactly as the original does.  The functor types
// are anonymous lambdas; names below are by VA.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace proton {
namespace {

inline void* TypeInfoAt(const std::uint8_t* p) {
    return const_cast<void*>(static_cast<const void*>(p));
}

// Empty functor: op 0 and op 1 only.
inline std::uint64_t ManagerEmpty(void** dest, void* src, int op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return 0;
    }
    if (op == 1) *dest = src;
    return 0;
}

// 8-byte trivially copyable functor.
inline std::uint64_t Manager8(void** dest, void* src, int op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return 0;
    }
    if (op == 1) {
        *dest = src;
        return 0;
    }
    if (op == 2) *reinterpret_cast<std::uint64_t*>(dest) = *static_cast<const std::uint64_t*>(src);
    return 0;
}

// 4-byte functor (copied with movss; a bit-exact 32-bit copy).
inline std::uint64_t Manager4(void** dest, void* src, int op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return 0;
    }
    if (op == 1) {
        *dest = src;
        return 0;
    }
    if (op == 2) {
        std::uint32_t v;
        std::memcpy(&v, src, 4);
        std::memcpy(dest, &v, 4);
    }
    return 0;
}

// 16-byte functor (movdqu/movups copy).
inline std::uint64_t Manager16(void** dest, void* src, int op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return 0;
    }
    if (op == 1) {
        *dest = src;
        return 0;
    }
    if (op == 2) {
        std::uint8_t tmp[16];
        std::memcpy(tmp, src, 16);
        std::memcpy(dest, tmp, 16);
    }
    return 0;
}

}  // namespace

#define PR168_MGR(NAME, KIND, TI_EXPR)                                  \
    std::uint64_t NAME(void** dest, void* src, int op) {                \
        return KIND(dest, src, op, TI_EXPR);                            \
    }
#define PR168_TI(VA) TypeInfoAt(GB_GP(const std::uint8_t, VA))
#define PR168_REF(VA) GB_G(void*, VA)

PR168_MGR(sub_140269b30, Manager16, PR168_TI(0x140c0a678))
PR168_MGR(sub_140269b70, Manager8, PR168_TI(0x140c0a668))
PR168_MGR(sub_140269bc0, ManagerEmpty, PR168_TI(0x140c0a658))
PR168_MGR(sub_140269c00, ManagerEmpty, PR168_TI(0x140c0a648))
PR168_MGR(sub_140269c40, ManagerEmpty, PR168_TI(0x140c0a638))
PR168_MGR(sub_140269c90, Manager16, PR168_TI(0x140c0a628))
PR168_MGR(sub_140269ce0, Manager8, PR168_TI(0x140c0a608))
PR168_MGR(sub_140269d30, Manager4, PR168_TI(0x140c0a5f8))
PR168_MGR(sub_140269d80, Manager8, PR168_TI(0x140c0a5e8))
PR168_MGR(sub_140269df0, Manager8, PR168_TI(0x140c0a5d8))
PR168_MGR(sub_140269e30, ManagerEmpty, PR168_TI(0x140c0a5c8))
PR168_MGR(sub_140269e60, ManagerEmpty, PR168_TI(0x140c0a5b8))
PR168_MGR(sub_140269e90, ManagerEmpty, PR168_TI(0x140c0a5a8))
PR168_MGR(sub_140269ee0, ManagerEmpty, PR168_TI(0x140c0a598))
PR168_MGR(sub_140269f10, Manager8, PR168_TI(0x140c0a578))
PR168_MGR(sub_140269f50, Manager8, PR168_TI(0x140c0a568))
PR168_MGR(sub_140269f90, ManagerEmpty, PR168_TI(0x140c0a558))
PR168_MGR(sub_140269fc0, ManagerEmpty, PR168_TI(0x140c0a548))
PR168_MGR(sub_14026a000, Manager8, PR168_TI(0x140c0a538))
PR168_MGR(sub_14026a040, Manager8, PR168_TI(0x140c0a528))
PR168_MGR(sub_14026a080, Manager8, PR168_REF(0x140d06e70))
PR168_MGR(sub_14026a0c0, Manager16, PR168_REF(0x140d06e60))
PR168_MGR(sub_14026a100, Manager8, PR168_TI(0x140c0a4a8))
PR168_MGR(sub_14026a140, ManagerEmpty, PR168_TI(0x140c0a498))
PR168_MGR(sub_14026a170, ManagerEmpty, PR168_TI(0x140c0a488))
PR168_MGR(sub_14026a1a0, ManagerEmpty, PR168_TI(0x140c0a478))
PR168_MGR(sub_14026a1d0, Manager8, PR168_TI(0x140c0a468))
PR168_MGR(sub_14026a210, ManagerEmpty, PR168_TI(0x140c0a458))
PR168_MGR(sub_14026a260, Manager8, PR168_TI(0x140c0a448))

#undef PR168_MGR
#undef PR168_TI
#undef PR168_REF

// ---- _M_invoke instances ------------------------------------------------

// 0x140269bb0: returns 0 (xor eax,eax).
std::uint64_t sub_140269bb0() { return 0; }

// 0x140269bf0: empty void invoker (ret).
void sub_140269bf0() {}

// 0x140269c30: returns 1 (mov eax,1).
std::uint64_t sub_140269c30() { return 1; }

// 0x140269c70: functor {T** a; char* b;}: returns *a != b + 0x148.
std::uint64_t sub_140269c70(void** functor) {
    char** a = static_cast<char**>(functor[0]);
    char* b = static_cast<char*>(functor[1]);
    return *a != b + 0x148 ? 1u : 0u;
}

// 0x140269cd0: functor = captured pointer; returns *(u64*)(p + 0x1a98).
std::uint64_t sub_140269cd0(void** functor) {
    char* p = static_cast<char*>(functor[0]);
    return *reinterpret_cast<std::uint64_t*>(p + 0x1a98);
}

// 0x140269d20: functor = captured float; returns it.
float sub_140269d20(const float* functor) { return *functor; }

// 0x140269d70: functor = captured pointer; returns *(u64*)(p + 0x38).
std::uint64_t sub_140269d70(void** functor) {
    char* p = static_cast<char*>(functor[0]);
    return *reinterpret_cast<std::uint64_t*>(p + 0x38);
}

// 0x140269dc0: returns a 16-byte rect {x, y, x + w, y + h} built from the
// captured float block f: {f[0], f[1], f[6] + f[0], f[7] + f[1]}.
struct Float4_pr168 {
    float v[4];
};
Float4_pr168* sub_140269dc0(Float4_pr168* result, void** functor) {
    const float* f = static_cast<const float*>(functor[0]);
    float x = f[0];
    float y = f[1];
    float r = f[6] + x;   // addss xmm1(f[6]), xmm0(f[0])
    float b = f[7] + y;   // addss xmm3(f[7]), xmm2(f[1])
    result->v[0] = x;
    result->v[1] = y;
    result->v[2] = r;
    result->v[3] = b;
    return result;
}

// 0x140269ec0: (K0 + *arg) * K1 with K0 = [0x140c0a860], K1 = [0x140c0a8b0].
float sub_140269ec0(void* /*functor*/, const float* arg) {
    float x = GB_G(const float, 0x140c0a860) + *arg;
    return x * GB_G(const float, 0x140c0a8b0);
}

// 0x140269ff0: returns 0x200.
std::uint64_t sub_140269ff0() { return 0x200; }

// 0x14026a240: p = captured pointer; u16 at +0x10c, or u16 at +0x108 if zero.
std::uint64_t sub_14026a240(void** functor) {
    const char* p = static_cast<const char*>(functor[0]);
    std::uint16_t v = *reinterpret_cast<const std::uint16_t*>(p + 0x10c);
    if (v == 0) v = *reinterpret_cast<const std::uint16_t*>(p + 0x108);
    return v;
}

}  // namespace proton

GB_HOOK(0x140269b30, proton::sub_140269b30)
GB_HOOK(0x140269b70, proton::sub_140269b70)
// 0x140269bb0 not hooked: 3-byte entry, cannot be patched
GB_HOOK(0x140269bc0, proton::sub_140269bc0)
// 0x140269bf0 not hooked: 1-byte entry, cannot be patched
GB_HOOK(0x140269c00, proton::sub_140269c00)
GB_HOOK(0x140269c30, proton::sub_140269c30)
GB_HOOK(0x140269c40, proton::sub_140269c40)
GB_HOOK(0x140269c70, proton::sub_140269c70)
GB_HOOK(0x140269c90, proton::sub_140269c90)
GB_HOOK(0x140269cd0, proton::sub_140269cd0)
GB_HOOK(0x140269ce0, proton::sub_140269ce0)
GB_HOOK(0x140269d20, proton::sub_140269d20)
GB_HOOK(0x140269d30, proton::sub_140269d30)
GB_HOOK(0x140269d70, proton::sub_140269d70)
GB_HOOK(0x140269d80, proton::sub_140269d80)
GB_HOOK(0x140269dc0, proton::sub_140269dc0)
GB_HOOK(0x140269df0, proton::sub_140269df0)
GB_HOOK(0x140269e30, proton::sub_140269e30)
GB_HOOK(0x140269e60, proton::sub_140269e60)
GB_HOOK(0x140269e90, proton::sub_140269e90)
GB_HOOK(0x140269ec0, proton::sub_140269ec0)
GB_HOOK(0x140269ee0, proton::sub_140269ee0)
GB_HOOK(0x140269f10, proton::sub_140269f10)
GB_HOOK(0x140269f50, proton::sub_140269f50)
GB_HOOK(0x140269f90, proton::sub_140269f90)
GB_HOOK(0x140269fc0, proton::sub_140269fc0)
GB_HOOK(0x140269ff0, proton::sub_140269ff0)
GB_HOOK(0x14026a000, proton::sub_14026a000)
GB_HOOK(0x14026a040, proton::sub_14026a040)
GB_HOOK(0x14026a080, proton::sub_14026a080)
GB_HOOK(0x14026a0c0, proton::sub_14026a0c0)
GB_HOOK(0x14026a100, proton::sub_14026a100)
GB_HOOK(0x14026a140, proton::sub_14026a140)
GB_HOOK(0x14026a170, proton::sub_14026a170)
GB_HOOK(0x14026a1a0, proton::sub_14026a1a0)
GB_HOOK(0x14026a1d0, proton::sub_14026a1d0)
GB_HOOK(0x14026a210, proton::sub_14026a210)
GB_HOOK(0x14026a240, proton::sub_14026a240)
GB_HOOK(0x14026a260, proton::sub_14026a260)
