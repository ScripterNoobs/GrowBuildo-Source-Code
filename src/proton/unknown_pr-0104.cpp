// Batch pr-0104 (index 103): two std::function _M_invoke instantiations for a
// bound Itanium pointer-to-member-function (stored functor layout:
// +0 pmf ptr, +8 this-adjustment, +0x10 object pointer), plus three empty
// nullsub callbacks (single `ret`, followed by padding).
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace proton {

namespace {
// The original tail-jumps with rcx = r8 = adjusted object; rdx and r9 pass
// through unchanged. Reproduce that register state exactly.
using MemberFn = std::uint64_t (*)(void* self, void* a2, void* a3, void* a4);

inline std::uint64_t InvokeBoundMember(void** functor, void* a2, void* a4) {
    std::uintptr_t ptr = reinterpret_cast<std::uintptr_t>(functor[0]);
    char* self = static_cast<char*>(functor[2]) +
                 reinterpret_cast<std::intptr_t>(functor[1]);
    if (ptr & 1) {
        char* vtbl = *reinterpret_cast<char**>(self);
        ptr = *reinterpret_cast<std::uintptr_t*>(vtbl + ptr - 1);
    }
    return reinterpret_cast<MemberFn>(ptr)(self, a2, self, a4);
}
}  // namespace

// 0x14018f7c0
std::uint64_t sub_14018f7c0(void** functor, void* a2, void* a3, void* a4) {
    (void)a3;
    return InvokeBoundMember(functor, a2, a4);
}

// 0x14018f7e0 (identical body, different instantiation)
std::uint64_t sub_14018f7e0(void** functor, void* a2, void* a3, void* a4) {
    (void)a3;
    return InvokeBoundMember(functor, a2, a4);
}

// 0x14018f800 / 0x14018f810 / 0x14018f820: empty callbacks. Not hooked:
// --check reports only 2 bytes before the next function (cannot patch).
void nullsub_14018f800() {}
void nullsub_14018f810() {}
void nullsub_14018f820() {}

}  // namespace proton

GB_HOOK(0x14018f7c0, proton::sub_14018f7c0)
GB_HOOK(0x14018f7e0, proton::sub_14018f7e0)
