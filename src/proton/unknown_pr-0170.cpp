// pr-0170 (batch 169): std::function<> support code, 0x14026ad20..0x14026b34d.
// libstdc++ _Function_base::_Base_manager<F>::_M_manager and
// _Function_handler<...>::_M_invoke instances (continuation of pr-0169).
//
// _M_manager(_Any_data& dest, const _Any_data& src, _Manager_operation op):
//   op 0 -> dest = &typeid(F);  op 1 -> dest = &src (local) / *src (heap);
//   op 2 -> copy the functor;   op 3 -> destroy (heap functors only).
//   Always returns false (xor eax,eax).
// Heap-stored functors (0x14026b230, 0x14026b2c0) are 0x18 bytes
// (e.g. NativeWorldView::KeyHolderArrow(...)::{lambda()#3} per Hex-Rays).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" void* sub_140af2030(std::uint64_t size);              // operator new
extern "C" void sub_140af1ff0(void* p, std::uint64_t size);      // sized operator delete

namespace proton {
namespace {

inline std::uint64_t ManagerEmpty(void** dest, void* src, int op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return 0;
    }
    if (op == 1) *dest = src;
    return 0;
}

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

// Functor of 0x18 bytes stored on the heap.
inline std::uint64_t ManagerHeap24(void** dest, void** src, int op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return 0;
    }
    if (op == 1) {
        *dest = *src;
    } else if (op == 2) {
        const std::uint8_t* s = static_cast<const std::uint8_t*>(*src);
        std::uint8_t* p = static_cast<std::uint8_t*>(sub_140af2030(0x18));
        std::uint8_t tmp[16];
        std::memcpy(tmp, s, 16);
        std::memcpy(p, tmp, 16);
        std::uint64_t tail;
        std::memcpy(&tail, s + 0x10, 8);
        std::memcpy(p + 0x10, &tail, 8);
        *dest = p;
    } else if (op == 3) {
        void* p = *dest;
        if (p) sub_140af1ff0(p, 0x18);
    }
    return 0;
}

}  // namespace

#define PR170_MGR(NAME, KIND, TI_VA)                                    \
    std::uint64_t NAME(void** dest, void* src, int op) {                \
        return KIND(dest, src, op,                                      \
            const_cast<void*>(static_cast<const void*>(GB_GP(const std::uint8_t, TI_VA)))); \
    }
PR170_MGR(sub_14026ad20, Manager16, 0x140c0a298)
PR170_MGR(sub_14026ad70, Manager8, 0x140c0a288)
PR170_MGR(sub_14026adc0, Manager8, 0x140c0a278)
PR170_MGR(sub_14026ae10, Manager8, 0x140c0a268)
PR170_MGR(sub_14026ae50, Manager16, 0x140c0a258)
PR170_MGR(sub_14026ae90, Manager16, 0x140c0a248)
PR170_MGR(sub_14026aee0, Manager8, 0x140c0a238)
PR170_MGR(sub_14026af20, ManagerEmpty, 0x140c0a228)
PR170_MGR(sub_14026af50, Manager8, 0x140c0a218)
PR170_MGR(sub_14026af90, ManagerEmpty, 0x140c0a208)
PR170_MGR(sub_14026afc0, Manager8, 0x140c0a1f8)
PR170_MGR(sub_14026b000, Manager16, 0x140c0a1e8)
PR170_MGR(sub_14026b050, Manager8, 0x140c0a1d8)
PR170_MGR(sub_14026b0a0, Manager8, 0x140c0a1c8)
PR170_MGR(sub_14026b0f0, Manager8, 0x140c0a1b8)
PR170_MGR(sub_14026b130, Manager8, 0x140c0a1a8)
PR170_MGR(sub_14026b170, Manager8, 0x140c0a178)
PR170_MGR(sub_14026b1b0, ManagerEmpty, 0x140c0a158)
PR170_MGR(sub_14026b200, ManagerEmpty, 0x140c0a148)
#undef PR170_MGR

std::uint64_t sub_14026b230(void** dest, void** src, int op) {
    return ManagerHeap24(dest, src, op,
        const_cast<void*>(static_cast<const void*>(GB_GP(const std::uint8_t, 0x140c0a848))));
}
std::uint64_t sub_14026b2c0(void** dest, void** src, int op) {
    return ManagerHeap24(dest, src, op,
        const_cast<void*>(static_cast<const void*>(GB_GP(const std::uint8_t, 0x140c0a688))));
}

// ---- _M_invoke instances ------------------------------------------------
// Return the captured pointer (lambda [p]{ return p; }).
std::uint64_t sub_14026ad60(void** functor) { return reinterpret_cast<std::uint64_t>(functor[0]); }
std::uint64_t sub_14026adb0(void** functor) { return reinterpret_cast<std::uint64_t>(functor[0]); }
std::uint64_t sub_14026b040(void** functor) { return reinterpret_cast<std::uint64_t>(functor[0]); }
std::uint64_t sub_14026b090(void** functor) { return reinterpret_cast<std::uint64_t>(functor[0]); }

// Return the address of member +0x1e38 of the captured object.
std::uint64_t sub_14026ae00(void** functor) {
    return reinterpret_cast<std::uint64_t>(static_cast<char*>(functor[0]) + 0x1e38);
}
std::uint64_t sub_14026aed0(void** functor) {
    return reinterpret_cast<std::uint64_t>(static_cast<char*>(functor[0]) + 0x1e38);
}
std::uint64_t sub_14026b0e0(void** functor) {
    return reinterpret_cast<std::uint64_t>(static_cast<char*>(functor[0]) + 0x1e38);
}

// Argument is a pointer (by reference); returns !(u8 at +0x1e4) as 0/1
// (movzx / xor 1 / movzx -> full eax).
std::uint32_t sub_14026b1e0(void* /*functor*/, char* const* obj) {
    std::uint8_t v = static_cast<std::uint8_t>((*obj)[0x1e4]);
    return static_cast<std::uint8_t>(v ^ 1u);
}

}  // namespace proton

#define PR170_HOOK(VA) GB_HOOK(0x##VA, proton::sub_##VA)
PR170_HOOK(14026ad20)
PR170_HOOK(14026ad60)
PR170_HOOK(14026ad70)
PR170_HOOK(14026adb0)
PR170_HOOK(14026adc0)
PR170_HOOK(14026ae00)
PR170_HOOK(14026ae10)
PR170_HOOK(14026ae50)
PR170_HOOK(14026ae90)
PR170_HOOK(14026aed0)
PR170_HOOK(14026aee0)
PR170_HOOK(14026af20)
PR170_HOOK(14026af50)
PR170_HOOK(14026af90)
PR170_HOOK(14026afc0)
PR170_HOOK(14026b000)
PR170_HOOK(14026b040)
PR170_HOOK(14026b050)
PR170_HOOK(14026b090)
PR170_HOOK(14026b0a0)
PR170_HOOK(14026b0e0)
PR170_HOOK(14026b0f0)
PR170_HOOK(14026b130)
PR170_HOOK(14026b170)
PR170_HOOK(14026b1b0)
PR170_HOOK(14026b1e0)
PR170_HOOK(14026b200)
PR170_HOOK(14026b230)
PR170_HOOK(14026b2c0)
#undef PR170_HOOK
