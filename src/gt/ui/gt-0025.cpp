// Batch gt-0025 (index 24): gt-app function 0x140084790.
//
// 0x140084790 is another boost::signals2::signal<...> default constructor,
// instruction-for-instruction identical (modulo addresses) to the ten
// instances converted in src/gt/ui/gt-0024.cpp.  The template is duplicated
// here (file-local) because each batch owns its own translation unit.
//   signal vtable .refptr 0x140d08ac0 (+0x10 stored)
//   make_shared control block vtable 0x140bc1ec8
//   sp_counted_impl_p<grouped_list> vtable 0x140bc1f10
//   grouped_list map _M_erase 0x1400ad880
//   sp_counted_impl_p<signal_impl> vtable 0x140bc1e80
//   checked_delete<grouped_list> (landing pad) 0x140b703d3
// Layouts: see the header comment of src/gt/ui/gt-0024.cpp.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);  // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);          // operator new(size_t)
void sub_140001a90(void* pi);                     // boost sp_counted_base::release()
void* sub_1400dcdb0(void* cb);                    // sp_counted_impl_pd::get_untyped_deleter (cb+0x18)
void sub_1400b4190(void* sp, void* p);            // shared_ptr<combiner>(p)
void sub_14009e460(void* sp, void* p);            // shared_ptr<mutex>(p)
}

namespace gt::ui {

namespace {

template <typename T>
inline T& At(void* base, std::size_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<char*>(base) + off);
}

using InitCs = void(void*);  // InitializeCriticalSection through the IAT slot

inline void CallInitializeCriticalSection(void* cs) {
    GB_G(InitCs*, 0x140df4550)(cs);
}

// boost::detail::sp_counted_base::release() inlined into the list destructor
// loops (the default destroy 0x1400014a0 is devirtualized to vtable+0x08).
inline void SpReleaseInline(void* pi) {
    if (__atomic_sub_fetch(&At<std::int32_t>(pi, 8), 1, __ATOMIC_ACQ_REL) == 0) {
        GB_VCALL(void(void*), pi, 0x10)(pi);
        if (__atomic_sub_fetch(&At<std::int32_t>(pi, 0xc), 1, __ATOMIC_ACQ_REL) == 0) {
            auto destroy = GB_VCALL(void(void*), pi, 0x18);
            if (destroy == GB_FNP(void(void*), 0x1400014a0)) {
                GB_VCALL(void(void*), pi, 0x08)(pi);
            } else {
                destroy(pi);
            }
        }
    }
}

// Stack temporary grouped_list(group_compare): empty list + empty map.
struct alignas(16) TempGroupedList {
    unsigned char bytes[0x50];
};

inline void InitTempGroupedList(TempGroupedList& t) {
    void* b = t.bytes;
    At<void*>(b, 0x00) = b;
    At<void*>(b, 0x08) = b;
    At<std::uint64_t>(b, 0x10) = 0;
    At<std::int32_t>(b, 0x20) = 0;
    At<void*>(b, 0x28) = nullptr;
    At<void*>(b, 0x30) = &At<char>(b, 0x20);
    At<void*>(b, 0x38) = &At<char>(b, 0x20);
    At<std::uint64_t>(b, 0x40) = 0;
}

// ~grouped_list of the stack temporary as inlined in the constructors:
// map nodes (0x38 bytes) first, then the list nodes (0x20 bytes) whose
// boost::shared_ptr<connection_body> count is released.
inline void DestroyTempGroupedList(TempGroupedList& t, void (*map_erase)(void*)) {
    void* b = t.bytes;
    for (void* n = At<void*>(b, 0x28); n != nullptr;) {
        map_erase(At<void*>(n, 0x18));
        void* cur = n;
        n = At<void*>(n, 0x10);
        sub_140af1ff0(cur, 0x38);
    }
    for (void* n = At<void*>(b, 0x00); n != b;) {
        void* cur = n;
        n = At<void*>(n, 0);
        void* pi = At<void*>(cur, 0x18);
        if (pi != nullptr) SpReleaseInline(pi);
        sub_140af1ff0(cur, 0x20);
    }
}

// Common tail: garbage collector iterator, mutex, and the pimpl shared_ptr.
// Landing pads: mutex allocation / sp construction -> release _shared_state pn,
// delete impl; InitializeCriticalSection -> delete mutex memory first;
// pimpl sp_counted allocation -> catch(...) { release mutex pn, release
// state pn, delete impl; rethrow } then release self pn.
// impl_delete == nullptr: the inlined checked_delete<signal_impl> of the ten
// template instances; otherwise the out-of-line one (0x140082180).
inline void* FinishSignal(char* self, void* impl, void* impl_sp_vtable, std::uint64_t counts,
                          void (*impl_delete)(void*)) {
    At<void*>(impl, 0x10) = At<void*>(At<void*>(impl, 0), 0);
    try {
        void* cs = sub_140af2030(0x28);
        try {
            CallInitializeCriticalSection(cs);
        } catch (...) {
            sub_140af1ff0(cs, 0x28);
            throw;
        }
        sub_14009e460(&At<char>(impl, 0x18), cs);
    } catch (...) {
        if (At<void*>(impl, 8) != nullptr) sub_140001a90(At<void*>(impl, 8));
        sub_140af1ff0(impl, 0x28);
        throw;
    }
    At<void*>(self, 8) = impl;
    At<void*>(self, 0x10) = nullptr;
    void* sp;
    try {
        try {
            sp = sub_140af2030(0x18);
        } catch (...) {
            if (impl_delete != nullptr) {
                impl_delete(impl);
            } else {
                if (At<void*>(impl, 0x20) != nullptr) sub_140001a90(At<void*>(impl, 0x20));
                if (At<void*>(impl, 8) != nullptr) sub_140001a90(At<void*>(impl, 8));
                sub_140af1ff0(impl, 0x28);
            }
            throw;
        }
    } catch (...) {
        if (At<void*>(self, 0x10) != nullptr) sub_140001a90(At<void*>(self, 0x10));
        throw;
    }
    At<std::uint64_t>(sp, 8) = counts;
    At<void*>(sp, 0) = impl_sp_vtable;
    At<void*>(sp, 0x10) = impl;
    At<void*>(self, 0x10) = sp;
    return sp;
}

}  // namespace

// ---------------------------------------------------------------------------
// boost::signals2::signal<...>::signal() - ten instances.
//   kSelfVtRef    .refptr slot holding the signal vtable base (+0x10 stored)
//   kStateCbVt    make_shared control block vtable
//   kListSpVt     sp_counted_impl_p<grouped_list> vtable
//   kMapErase     _Rb_tree::_M_erase of the grouped_list map
//   kImplSpVt     sp_counted_impl_p<signal_impl> vtable
//   kListDelete   checked_delete<grouped_list> (catch path)
template <std::uint64_t kSelfVtRef, std::uint64_t kStateCbVt, std::uint64_t kListSpVt,
          std::uint64_t kMapErase, std::uint64_t kImplSpVt, std::uint64_t kListDelete>
void* SignalDefaultCtor(void* self_) {
    char* self = static_cast<char*>(self_);
    At<void*>(self, 0) = GB_G(char*, kSelfVtRef) + 0x10;
    void* impl = sub_140af2030(0x28);
    TempGroupedList temp;
    InitTempGroupedList(temp);

    void* cb;
    try {
        cb = sub_140af2030(0x40);
    } catch (...) {
        sub_140af1ff0(impl, 0x28);
        throw;
    }
    At<std::uint64_t>(cb, 8) = 0x100000001ull;
    At<void*>(cb, 0) = GB_GP(char, kStateCbVt);
    At<std::uint64_t>(cb, 0x10) = 0;
    At<std::uint8_t>(cb, 0x18) = 0;
    char* st = static_cast<char*>(sub_1400dcdb0(cb));
    try {
        void* list = sub_140af2030(0x50);
        At<void*>(list, 0) = list;
        At<void*>(list, 8) = list;
        At<std::uint64_t>(list, 0x10) = 0;
        At<std::int32_t>(list, 0x20) = 0;
        At<void*>(list, 0x28) = nullptr;
        At<void*>(st, 8) = list;
        At<void*>(list, 0x30) = &At<char>(list, 0x20);
        At<void*>(list, 0x38) = &At<char>(list, 0x20);
        At<std::uint64_t>(list, 0x40) = 0;
        At<void*>(st, 0x10) = nullptr;
        void* lsp;
        try {
            lsp = sub_140af2030(0x18);
        } catch (...) {
            GB_FNP(void(void*), kListDelete)(list);
            if (At<void*>(st, 0x10) != nullptr) sub_140001a90(At<void*>(st, 0x10));
            throw;
        }
        At<std::uint64_t>(lsp, 8) = 0x100000001ull;
        At<void*>(lsp, 0) = GB_GP(char, kListSpVt);
        At<void*>(lsp, 0x10) = list;
        At<void*>(st, 0x10) = lsp;
        void* comb;
        try {
            comb = sub_140af2030(1);
        } catch (...) {
            sub_140001a90(At<void*>(st, 0x10));
            throw;
        }
        try {
            sub_1400b4190(st + 0x18, comb);
        } catch (...) {
            if (At<void*>(st, 0x10) != nullptr) sub_140001a90(At<void*>(st, 0x10));
            throw;
        }
    } catch (...) {
        sub_140001a90(cb);
        sub_140af1ff0(impl, 0x28);
        throw;
    }
    At<std::uint8_t>(st, 0) = 1;
    At<void*>(impl, 0) = st + 8;
    At<void*>(impl, 8) = cb;
    __atomic_add_fetch(&At<std::int32_t>(cb, 8), 1, __ATOMIC_ACQ_REL);
    sub_140001a90(cb);
    DestroyTempGroupedList(temp, GB_FNP(void(void*), kMapErase));
    return FinishSignal(self, impl, GB_GP(char, kImplSpVt), 0x100000001ull, nullptr);
}

}  // namespace gt::ui

namespace gt::ui {
void* SignalCtor_140084790(void* self) {
    return SignalDefaultCtor<0x140d08ac0, 0x140bc1ec8, 0x140bc1f10, 0x1400ad880, 0x140bc1e80,
                             0x140b703d3>(self);
}
}  // namespace gt::ui

GB_HOOK(0x140084790, gt::ui::SignalCtor_140084790)
