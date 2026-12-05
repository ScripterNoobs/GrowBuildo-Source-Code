// Batch gt-0277 (index 276): gt-app functions at 0x1403fd1e0..0x1403fd9ed.
//
// Almost all functions are std::function _M_manager stubs for trivially
// copyable functors (function pointers / captureless or 8-byte lambdas):
//   op 0 __get_type_info   -> *dest = &typeid(Functor)
//   op 1 __get_functor_ptr -> *dest = &source (functor stored locally)
//   op 2 __clone_functor   -> copy the 8-byte functor (only "CLONE8" managers;
//                             empty functors have no clone step)
//   op 3 __destroy_functor -> nothing
// Always return false (rax = 0).
// Type-info: "lea" sites use the type_info address in .rdata, "mov" sites
// load the type_info pointer from a data slot.
//
// Others: a std::function<float(float)> invoker equivalent to floorf
// (SSE2 inline expansion), lrand48-style LCG step, small getters.
//
// Translated from the NASM listing chunks/1403f4b40.asm (authoritative) and
// ida-full Hex-Rays.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace gt::world {

#define GB277_TI_LEA(VA) static_cast<void*>(GB_GP(char, VA))
#define GB277_TI_MOV(VA) GB_G(void*, VA)

#define GB277_MANAGER8(NAME, TI)                                                  std::int64_t NAME(void** dest, void** src, int op) {                              if (op == 0) {                                                                    *dest = TI;                                                                   return 0;                                                                 }                                                                             if (op == 1) {                                                                    *dest = static_cast<void*>(src);                                          } else if (op == 2) {                                                             *dest = *src;                                                             }                                                                             return 0;                                                                 }

#define GB277_MANAGER0(NAME, TI)                                                  std::int64_t NAME(void** dest, void** src, int op) {                              if (op == 0) {                                                                    *dest = TI;                                                                   return 0;                                                                 }                                                                             if (op == 1) *dest = static_cast<void*>(src);                                 return 0;                                                                 }

GB277_MANAGER8(FnManager_1403fd1e0, GB277_TI_LEA(0x140c47070))
GB277_MANAGER8(FnManager_1403fd220, GB277_TI_LEA(0x140c47060))
GB277_MANAGER0(FnManager_1403fd260, GB277_TI_LEA(0x140c47050))
GB277_MANAGER0(FnManager_1403fd2e0, GB277_TI_LEA(0x140c47040))
GB277_MANAGER0(FnManager_1403fd340, GB277_TI_MOV(0x140d077e0))
GB277_MANAGER8(FnManager_1403fd370, GB277_TI_LEA(0x140c47010))
GB277_MANAGER8(FnManager_1403fd3b0, GB277_TI_MOV(0x140d07810))
GB277_MANAGER0(FnManager_1403fd400, GB277_TI_LEA(0x140c47000))
GB277_MANAGER8(FnManager_1403fd430, GB277_TI_MOV(0x140d07800))
GB277_MANAGER0(FnManager_1403fd470, GB277_TI_LEA(0x140c46ff0))
GB277_MANAGER0(FnManager_1403fd4a0, GB277_TI_LEA(0x140c46fe0))
GB277_MANAGER0(FnManager_1403fd4d0, GB277_TI_LEA(0x140c46fd0))
GB277_MANAGER8(FnManager_1403fd500, GB277_TI_MOV(0x140d07820))
GB277_MANAGER0(FnManager_1403fd570, GB277_TI_LEA(0x140c46fc0))
GB277_MANAGER8(FnManager_1403fd5a0, GB277_TI_MOV(0x140d07830))
GB277_MANAGER8(FnManager_1403fd5e0, GB277_TI_MOV(0x140d07840))
GB277_MANAGER8(FnManager_1403fd620, GB277_TI_LEA(0x140c46fb0))
GB277_MANAGER8(FnManager_1403fd660, GB277_TI_LEA(0x140c46fa0))
GB277_MANAGER8(FnManager_1403fd6b0, GB277_TI_LEA(0x140c46f90))
GB277_MANAGER0(FnManager_1403fd6f0, GB277_TI_LEA(0x140c46f80))
GB277_MANAGER0(FnManager_1403fd720, GB277_TI_LEA(0x140c46f70))
GB277_MANAGER0(FnManager_1403fd750, GB277_TI_LEA(0x140c46f60))
GB277_MANAGER8(FnManager_1403fd780, GB277_TI_LEA(0x140c46f50))
GB277_MANAGER8(FnManager_1403fd7c0, GB277_TI_LEA(0x140c46f40))
GB277_MANAGER8(FnManager_1403fd800, GB277_TI_LEA(0x140c46f30))
GB277_MANAGER8(FnManager_1403fd840, GB277_TI_LEA(0x140c46f20))
GB277_MANAGER0(FnManager_1403fd880, GB277_TI_LEA(0x140c46f10))
GB277_MANAGER8(FnManager_1403fd8b0, GB277_TI_LEA(0x140c46f00))
GB277_MANAGER8(FnManager_1403fd8f0, GB277_TI_MOV(0x140d077d0))
GB277_MANAGER0(FnManager_1403fd940, GB277_TI_LEA(0x140c46ef0))
GB277_MANAGER8(FnManager_1403fd970, GB277_TI_MOV(0x140d077c0))
GB277_MANAGER8(FnManager_1403fd9b0, GB277_TI_LEA(0x140c46ee0))

// 0x1403fd290: invoker (any_data const&, float&& x) -> floorf(x), as the
// inline SSE2 expansion: if |x| < 2^23, t = (float)(int)x; t -= (t > x) ? 1 : 0;
// result = t | signbit(x).  Otherwise (large, inf, NaN) x is returned.
float FloorInvoker_1403fd290(const void* /*functor*/, const float* px) {
    const float x = *px;
    std::uint32_t xb;
    std::memcpy(&xb, &x, 4);
    std::uint32_t ab = xb & 0x7fffffffu;
    float ax;
    std::memcpy(&ax, &ab, 4);
    if (!(8388608.0f > ax)) return x;            // ucomiss + jna (unordered -> x)
    float t = static_cast<float>(static_cast<std::int32_t>(x));  // cvttss2si / cvtsi2ss
    float adj = !(t <= x) ? 1.0f : 0.0f;         // cmpnless & 1.0f
    t = t - adj;
    std::uint32_t tb;
    std::memcpy(&tb, &t, 4);
    tb |= (xb & 0x80000000u);                    // andnps mask,x ; orps
    std::memcpy(&t, &tb, 4);
    return t;
}

// 0x1403fd310: return *(qword*)(self + 8)
std::uint64_t Get8_1403fd310(const void* self) {
    return *reinterpret_cast<const std::uint64_t*>(static_cast<const char*>(self) + 8);
}

// 0x1403fd320: return self + 8
void* Addr8_1403fd320(void* self) {
    return static_cast<char*>(self) + 8;
}

// 0x1403fd330: return 0
std::int64_t ReturnZero_1403fd330() {
    return 0;
}

// 0x1403fd3f0 / 0x1403fd930: return 1 (mov eax,1 -> upper rax cleared)
std::uint64_t ReturnOne_1403fd3f0() {
    return 1;
}
std::uint64_t ReturnOne_1403fd930() {
    return 1;
}

// 0x1403fd540: lrand48-style step on the 48-bit seed pointed to by the slot
// at 0x140d04bc0: s = (s * 0x5deece66d + 0xb) & 0xffffffffffff; return s >> 17.
std::uint64_t Lcg48Next_1403fd540() {
    std::uint64_t* seed = GB_G(std::uint64_t*, 0x140d04bc0);
    std::uint64_t s = (*seed * 0x5deece66dull + 0xb) & 0xffffffffffffull;
    *seed = s;
    return s >> 17;
}

// 0x1403fd6a0: return *(qword*)(*(qword*)self + 0xac8)
std::uint64_t GetIndirectAc8_1403fd6a0(void* const* self) {
    return *reinterpret_cast<const std::uint64_t*>(static_cast<const char*>(*self) + 0xac8);
}

}  // namespace gt::world

GB_HOOK(0x1403fd1e0, gt::world::FnManager_1403fd1e0)
GB_HOOK(0x1403fd220, gt::world::FnManager_1403fd220)
GB_HOOK(0x1403fd260, gt::world::FnManager_1403fd260)
GB_HOOK(0x1403fd2e0, gt::world::FnManager_1403fd2e0)
GB_HOOK(0x1403fd340, gt::world::FnManager_1403fd340)
GB_HOOK(0x1403fd370, gt::world::FnManager_1403fd370)
GB_HOOK(0x1403fd3b0, gt::world::FnManager_1403fd3b0)
GB_HOOK(0x1403fd400, gt::world::FnManager_1403fd400)
GB_HOOK(0x1403fd430, gt::world::FnManager_1403fd430)
GB_HOOK(0x1403fd470, gt::world::FnManager_1403fd470)
GB_HOOK(0x1403fd4a0, gt::world::FnManager_1403fd4a0)
GB_HOOK(0x1403fd4d0, gt::world::FnManager_1403fd4d0)
GB_HOOK(0x1403fd500, gt::world::FnManager_1403fd500)
GB_HOOK(0x1403fd570, gt::world::FnManager_1403fd570)
GB_HOOK(0x1403fd5a0, gt::world::FnManager_1403fd5a0)
GB_HOOK(0x1403fd5e0, gt::world::FnManager_1403fd5e0)
GB_HOOK(0x1403fd620, gt::world::FnManager_1403fd620)
GB_HOOK(0x1403fd660, gt::world::FnManager_1403fd660)
GB_HOOK(0x1403fd6b0, gt::world::FnManager_1403fd6b0)
GB_HOOK(0x1403fd6f0, gt::world::FnManager_1403fd6f0)
GB_HOOK(0x1403fd720, gt::world::FnManager_1403fd720)
GB_HOOK(0x1403fd750, gt::world::FnManager_1403fd750)
GB_HOOK(0x1403fd780, gt::world::FnManager_1403fd780)
GB_HOOK(0x1403fd7c0, gt::world::FnManager_1403fd7c0)
GB_HOOK(0x1403fd800, gt::world::FnManager_1403fd800)
GB_HOOK(0x1403fd840, gt::world::FnManager_1403fd840)
GB_HOOK(0x1403fd880, gt::world::FnManager_1403fd880)
GB_HOOK(0x1403fd8b0, gt::world::FnManager_1403fd8b0)
GB_HOOK(0x1403fd8f0, gt::world::FnManager_1403fd8f0)
GB_HOOK(0x1403fd940, gt::world::FnManager_1403fd940)
GB_HOOK(0x1403fd970, gt::world::FnManager_1403fd970)
GB_HOOK(0x1403fd9b0, gt::world::FnManager_1403fd9b0)
GB_HOOK(0x1403fd290, gt::world::FloorInvoker_1403fd290)
GB_HOOK(0x1403fd310, gt::world::Get8_1403fd310)
GB_HOOK(0x1403fd320, gt::world::Addr8_1403fd320)
// 0x1403fd330 not hooked: entry is 3 bytes before the next function (cannot patch).
GB_HOOK(0x1403fd3f0, gt::world::ReturnOne_1403fd3f0)
GB_HOOK(0x1403fd930, gt::world::ReturnOne_1403fd930)
GB_HOOK(0x1403fd540, gt::world::Lcg48Next_1403fd540)
GB_HOOK(0x1403fd6a0, gt::world::GetIndirectAc8_1403fd6a0)
