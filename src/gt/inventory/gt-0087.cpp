// Batch gt-0087 (0x140171e70..0x14017268c): std::function<> managers
// (_Function_handler<..>::_M_manager for locally stored lambdas) plus the
// small lambda bodies that sit between them.  Same protocol as gt-0086:
//   0 __get_type_info   -> *dest = &typeid(lambda)
//   1 __get_functor_ptr -> *dest = &src
//   2 __clone_functor   -> copy the 8-byte in-place functor (P managers only)
// All return false (xor eax,eax).
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace gt::inventory {
namespace {

inline char* Bytes(void* p) { return static_cast<char*>(p); }
template <typename T> inline T& At(void* base, std::uint64_t off) {
    return *reinterpret_cast<T*>(Bytes(base) + off);
}

enum : std::int32_t { kGetTypeInfo = 0, kGetFunctorPtr = 1, kCloneFunctor = 2 };

}  // namespace

#define GB_MGR_TI_L(TI) (*reinterpret_cast<void**>(dest) = static_cast<void*>(GB_GP(char, TI)))
#define GB_MGR_TI_R(TI) (*reinterpret_cast<void**>(dest) = GB_G(void*, TI))

#define GB_MGR_E(NAME, TIKIND, TI)                                                  \
    std::uint32_t NAME(void* dest, void* src, std::int32_t op) {                    \
        if (op == kGetTypeInfo) { GB_MGR_TI_##TIKIND(TI); return 0; }              \
        if (op == kGetFunctorPtr) *reinterpret_cast<void**>(dest) = src;           \
        return 0;                                                                   \
    }
#define GB_MGR_P(NAME, TIKIND, TI)                                                  \
    std::uint32_t NAME(void* dest, void* src, std::int32_t op) {                    \
        if (op == kGetTypeInfo) { GB_MGR_TI_##TIKIND(TI); return 0; }              \
        if (op == kGetFunctorPtr) { *reinterpret_cast<void**>(dest) = src; return 0; } \
        if (op == kCloneFunctor)                                                    \
            *reinterpret_cast<void**>(dest) = *reinterpret_cast<void**>(src);      \
        return 0;                                                                   \
    }

GB_MGR_E(Manager_140171e80, L, 0x140be5bd8)
GB_MGR_P(Manager_140171eb0, L, 0x140be5bc8)
GB_MGR_E(Manager_140171ef0, L, 0x140be5bb8)
GB_MGR_E(Manager_140171f20, L, 0x140be5ba8)
GB_MGR_P(Manager_140171f70, L, 0x140be5b98)
GB_MGR_E(Manager_140171fc0, L, 0x140be5b88)
GB_MGR_P(Manager_140171ff0, L, 0x140be5b78)
GB_MGR_E(Manager_140172030, L, 0x140be5b68)
GB_MGR_P(Manager_140172060, L, 0x140be5b58)
GB_MGR_P(Manager_1401720a0, L, 0x140be5b48)
GB_MGR_P(Manager_1401720e0, L, 0x140be5b38)
GB_MGR_E(Manager_140172120, L, 0x140be5b28)
GB_MGR_P(Manager_140172150, L, 0x140be5b18)
GB_MGR_P(Manager_140172190, L, 0x140be5b08)
GB_MGR_P(Manager_1401721d0, L, 0x140be5af8)
GB_MGR_P(Manager_140172210, L, 0x140be5ae8)
GB_MGR_E(Manager_140172250, L, 0x140be5ad8)
GB_MGR_P(Manager_140172280, L, 0x140be5ac8)
GB_MGR_E(Manager_1401722c0, L, 0x140be5ab8)
GB_MGR_P(Manager_140172300, L, 0x140be5aa8)
GB_MGR_P(Manager_140172340, L, 0x140be5a98)
GB_MGR_P(Manager_140172390, L, 0x140be5a88)
GB_MGR_P(Manager_1401723d0, L, 0x140be5a78)
GB_MGR_P(Manager_140172410, L, 0x140be5a68)
GB_MGR_P(Manager_140172450, L, 0x140be5a58)
GB_MGR_P(Manager_140172490, L, 0x140be5a48)
GB_MGR_P(Manager_1401724e0, L, 0x140be5a38)
GB_MGR_P(Manager_140172520, L, 0x140be5a28)
GB_MGR_P(Manager_140172560, L, 0x140be5a18)
GB_MGR_P(Manager_1401725b0, L, 0x140be5a08)
GB_MGR_P(Manager_140172610, R, 0x140d073e0)
GB_MGR_P(Manager_140172650, R, 0x140d073c0)

// 0x140171e70 / 0x140171fb0: lambda bodies returning true (mov eax,1).
std::uint32_t sub_140171e70() { return 1; }
std::uint32_t sub_140171fb0() { return 1; }

// 0x140171f50: obj = *functor; return obj->byte_11bc ? obj + 0x1030 : nullptr.
void* sub_140171f50(void** functor) {
    char* obj = static_cast<char*>(*functor);
    void* p = obj + 0x1030;
    if (At<std::uint8_t>(obj, 0x11bc) == 0) p = nullptr;
    return p;
}

// 0x1401722f0 / 0x140172380: (*functor)->byte_1560 = *arg.
void sub_1401722f0(void** functor, const std::uint8_t* v) {
    std::uint8_t b = *v;
    At<std::uint8_t>(*functor, 0x1560) = b;
}
void sub_140172380(void** functor, const std::uint8_t* v) {
    std::uint8_t b = *v;
    At<std::uint8_t>(*functor, 0x1560) = b;
}

// 0x1401724d0: (*functor)->int_1308 = *arg.
void sub_1401724d0(void** functor, const std::int32_t* v) {
    std::int32_t x = *v;
    At<std::int32_t>(*functor, 0x1308) = x;
}

// 0x1401725a0: (*functor)->byte_11d9 = 0.
void sub_1401725a0(void** functor) { At<std::uint8_t>(*functor, 0x11d9) = 0; }

// 0x1401725f0: obj = *functor; obj->int_130c = *a; if (*b != -1) obj->int_1310 = *b.
// rax ends up holding obj (mov (%rax),%rax), keep it as the return value.
void* sub_1401725f0(void** functor, const std::int32_t* a, const std::int32_t* b) {
    std::int32_t bv = *b;
    std::int32_t av = *a;
    char* obj = static_cast<char*>(*functor);
    At<std::int32_t>(obj, 0x130c) = av;
    if (bv != -1) At<std::int32_t>(obj, 0x1310) = bv;
    return obj;
}

}  // namespace gt::inventory

GB_HOOK(0x140171e70, gt::inventory::sub_140171e70)
GB_HOOK(0x140171e80, gt::inventory::Manager_140171e80)
GB_HOOK(0x140171eb0, gt::inventory::Manager_140171eb0)
GB_HOOK(0x140171ef0, gt::inventory::Manager_140171ef0)
GB_HOOK(0x140171f20, gt::inventory::Manager_140171f20)
GB_HOOK(0x140171f50, gt::inventory::sub_140171f50)
GB_HOOK(0x140171f70, gt::inventory::Manager_140171f70)
GB_HOOK(0x140171fb0, gt::inventory::sub_140171fb0)
GB_HOOK(0x140171fc0, gt::inventory::Manager_140171fc0)
GB_HOOK(0x140171ff0, gt::inventory::Manager_140171ff0)
GB_HOOK(0x140172030, gt::inventory::Manager_140172030)
GB_HOOK(0x140172060, gt::inventory::Manager_140172060)
GB_HOOK(0x1401720a0, gt::inventory::Manager_1401720a0)
GB_HOOK(0x1401720e0, gt::inventory::Manager_1401720e0)
GB_HOOK(0x140172120, gt::inventory::Manager_140172120)
GB_HOOK(0x140172150, gt::inventory::Manager_140172150)
GB_HOOK(0x140172190, gt::inventory::Manager_140172190)
GB_HOOK(0x1401721d0, gt::inventory::Manager_1401721d0)
GB_HOOK(0x140172210, gt::inventory::Manager_140172210)
GB_HOOK(0x140172250, gt::inventory::Manager_140172250)
GB_HOOK(0x140172280, gt::inventory::Manager_140172280)
GB_HOOK(0x1401722c0, gt::inventory::Manager_1401722c0)
GB_HOOK(0x1401722f0, gt::inventory::sub_1401722f0)
GB_HOOK(0x140172300, gt::inventory::Manager_140172300)
GB_HOOK(0x140172340, gt::inventory::Manager_140172340)
GB_HOOK(0x140172380, gt::inventory::sub_140172380)
GB_HOOK(0x140172390, gt::inventory::Manager_140172390)
GB_HOOK(0x1401723d0, gt::inventory::Manager_1401723d0)
GB_HOOK(0x140172410, gt::inventory::Manager_140172410)
GB_HOOK(0x140172450, gt::inventory::Manager_140172450)
GB_HOOK(0x140172490, gt::inventory::Manager_140172490)
GB_HOOK(0x1401724d0, gt::inventory::sub_1401724d0)
GB_HOOK(0x1401724e0, gt::inventory::Manager_1401724e0)
GB_HOOK(0x140172520, gt::inventory::Manager_140172520)
GB_HOOK(0x140172560, gt::inventory::Manager_140172560)
GB_HOOK(0x1401725a0, gt::inventory::sub_1401725a0)
GB_HOOK(0x1401725b0, gt::inventory::Manager_1401725b0)
GB_HOOK(0x1401725f0, gt::inventory::sub_1401725f0)
GB_HOOK(0x140172610, gt::inventory::Manager_140172610)
GB_HOOK(0x140172650, gt::inventory::Manager_140172650)
