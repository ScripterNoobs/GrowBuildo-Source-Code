// pr-0055: boost::signals2 slot destructor (proton-sdk-engine origin; boost
// code inlined by LTO, no upstream Proton file).
//
// 0x1400f9330 (279 bytes): ~slot<...>():
//   +0x18 boost::function vtable pointer (bit 0 = trivial manager), functor
//         storage at +0x20; non-trivial manager is called with destroy_functor_tag (2).
//   +0x00/+0x08/+0x10 std::vector of 24-byte tracked variants
//         (boost::variant<weak_ptr<trackable_pointee>, weak_ptr<void>,
//          foreign_void_weak_ptr>); which = w ^ (w >> 31) (backup index).
//         which 2: foreign impl pointer at +8, deleted through vtable slot 1;
//         others: sp_counted_base* at +0x10, weak_release().
//   Then operator delete(begin, cap - begin).
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void sub_1400014a0(void*);                         // sp_counted_base::destroy (default: delete this)
void sub_140af1ff0(void* p, std::uint64_t size);   // operator delete(void*, size_t)
}

namespace proton {

namespace {

inline void WeakRelease(void* pn) {
    // sp_counted_base: vtable +0, use_count +8, weak_count +0xc
    if (pn == nullptr) return;
    if (__atomic_sub_fetch(reinterpret_cast<std::int32_t*>(static_cast<char*>(pn) + 0xc), 1,
                           __ATOMIC_SEQ_CST) != 0)
        return;
    void** vt = *static_cast<void***>(pn);
    auto destroy = reinterpret_cast<void (*)(void*)>(vt[3]);
    if (destroy == &sub_1400014a0)
        reinterpret_cast<void (*)(void*)>(vt[1])(pn);   // devirtualized: delete this
    else
        destroy(pn);
}

}  // namespace

void Signals2Slot_Destroy(void* self) {
    char* s = static_cast<char*>(self);
    std::uintptr_t fvt = *reinterpret_cast<std::uintptr_t*>(s + 0x18);
    if (fvt != 0 && (fvt & 1) == 0) {
        using Manager = void (*)(void*, void*, int);
        Manager mgr = *reinterpret_cast<Manager*>(fvt & ~static_cast<std::uintptr_t>(1));
        if (mgr != nullptr) mgr(s + 0x20, s + 0x20, 2);
    }
    char* end = *reinterpret_cast<char**>(s + 0x8);
    char* it = *reinterpret_cast<char**>(s + 0x0);
    for (; it != end; it += 24) {
        std::int32_t w = *reinterpret_cast<std::int32_t*>(it);
        std::int32_t which = w ^ (w >> 31);
        if (which == 2) {
            void* impl = *reinterpret_cast<void**>(it + 8);
            if (impl != nullptr) {
                void** vt = *static_cast<void***>(impl);
                reinterpret_cast<void (*)(void*)>(vt[1])(impl);
            }
        } else {
            WeakRelease(*reinterpret_cast<void**>(it + 0x10));
        }
    }
    char* begin = *reinterpret_cast<char**>(s + 0x0);
    if (begin != nullptr)
        sub_140af1ff0(begin, static_cast<std::uint64_t>(*reinterpret_cast<char**>(s + 0x10) - begin));
}

}  // namespace proton

GB_HOOK(0x1400f9330, proton::Signals2Slot_Destroy)
