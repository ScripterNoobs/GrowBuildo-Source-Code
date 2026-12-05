// Batch gt-0262 (index 261): one gt-app function at 0x1403b9d00 (dialogs, weak).
//
// 0x1403b9d00 (self**, a, b): copies the std::shared_ptr stored at
// (*self)+0xe4b8 (ptr) / +0xe4c0 (control block) into a stack temporary and
// calls 0x14047fe40(a, b, &tmp, (*self)+0xeb80), then releases the copy
// (inlined _Sp_counted_base::_M_release). If the callee throws, the landing
// pad releases the copy through the out-of-line 0x1400057b0 and resumes.
// The add_ref overflow check (old count == INT_MAX) traps (ud2).
// Translated from text/chunks/1403ae3c1.asm line 9770.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void sub_14047fe40(void* a, void* b, void* sp, void* p);
void sub_140077ce0(void* ctrl);
void sub_1400057b0(void* ctrl);
}

namespace {
template <typename T>
inline T& F(void* base, std::ptrdiff_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
}
}  // namespace

namespace gt::dialogs {

void sub_1403b9d00(void** self, void* a, void* b) {
    char* obj = static_cast<char*>(*self);
    struct {
        void* ptr;
        void* ctrl;
    } tmp;
    tmp.ptr = F<void*>(obj, 0xe4b8);
    void* ctrl = F<void*>(obj, 0xe4c0);
    if (ctrl == nullptr) {
        tmp.ctrl = nullptr;
        sub_14047fe40(a, b, &tmp, obj + 0xeb80);
        return;
    }
    if (__atomic_fetch_add(&F<std::int32_t>(ctrl, 8), 1, __ATOMIC_ACQ_REL) == 0x7fffffff)
        __builtin_trap();
    tmp.ctrl = ctrl;
    struct Guard {
        void* c;
        ~Guard() {
            if (c != nullptr) sub_1400057b0(c);
        }
    } g{ctrl};
    sub_14047fe40(a, b, &tmp, obj + 0xeb80);
    g.c = nullptr;
    if (F<std::uint64_t>(ctrl, 8) == 0x100000001ull) {
        F<std::uint64_t>(ctrl, 8) = 0;
        GB_VCALL(void(void*), ctrl, 0x10)(ctrl);
        GB_VCALL(void(void*), ctrl, 0x18)(ctrl);
    } else if (__atomic_sub_fetch(&F<std::int32_t>(ctrl, 8), 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(ctrl);
    }
}

}  // namespace gt::dialogs

GB_HOOK(0x1403b9d00, gt::dialogs::sub_1403b9d00)
