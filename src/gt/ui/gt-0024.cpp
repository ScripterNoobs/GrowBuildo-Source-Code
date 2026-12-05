// Batch gt-0024 (index 23): gt-app functions 0x140078cb0..0x140084790.
//
// Converted here:
//   * ten structurally identical boost::signals2::signal<...> default
//     constructors (0x140081e00, 0x140082760, ... 0x140084410).  They only
//     differ in the vtables / helper functions of their template instance,
//     so one template carries the translation (instruction streams verified
//     identical modulo addresses).
//   * the eleventh signal constructor 0x140082180 whose grouped_list copy is
//     inlined (list copy, _Rb_tree::_M_copy, iterator re-mapping loop).
//   * two std::vector destructors (0x1400826c0, 0x140082e60), the unique_ptr
//     style destructor 0x14007d7e0 and the mobile pinch-ownership audit step
//     0x14007d6c0.
//
// boost layouts (see also src/gt/ui/gt-0004.cpp):
//   signal               +0 vptr, +8 pimpl px (signal_impl*), +0x10 pimpl pn
//   signal_impl (0x28)   +0 _shared_state px (invocation_state*),
//                        +8 _shared_state pn, +0x10 _garbage_collector_it,
//                        +0x18 _mutex px, +0x20 _mutex pn
//   make_shared block    (0x40) +0 vptr, +8 use/weak (0x100000001), +0x10 =0,
//                        +0x18 sp_ms_deleter (initialized_ byte, storage +0x20)
//   invocation_state     +0 connection_bodies px (grouped_list*), +8 pn,
//                        +0x10 combiner px, +0x18 combiner pn
//   grouped_list (0x50)  +0 std::list sentinel (next, prev), +0x10 size,
//                        +0x20 std::map header (color, parent +0x28,
//                        left +0x30, right +0x38), +0x40 node count
//   sp_counted_impl_p    (0x18) +0 vptr, +8 counts, +0x10 px
// Exception paths: every landing pad of the original (decoded from the LSDA)
// is reproduced as a catch(...) { same cleanups in the same order; rethrow }.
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
void sub_140ae6730(void* node, void* pos);        // std::__detail::_List_node_base::_M_hook
void* sub_140aec260(void* node);                  // std::_Rb_tree_increment
void* sub_1400d2e60(void* src_root, void* parent);  // _Rb_tree::_M_copy (grouped_list map)
void sub_1400ab4a0(void* node);                   // _Rb_tree::_M_erase (temp map, 0x140082180)
void sub_140b6dd40(void* list);                   // ~grouped_list (stack temp)
void sub_140b6e240(void* node);                   // list node destroy (connection shared_ptr)
void sub_140b6f472(void* list);                   // checked_delete<grouped_list>
void sub_140b6e297(void* impl);                   // checked_delete<signal_impl>
void sub_14006b440(void* obj);
void sub_1405c0470(void* obj);
void sub_1405f0550(void* obj);
void* sub_1405cfad0(void* map, void* key);        // map<string, Variant>::operator[]
void sub_140627f00(void* variant, std::uint64_t value);
void sub_1405c0d60(const char* fmt, ...);         // log
void sub_140acf650(void* str);                    // std::string::_M_dispose
void sub_1400b61f0(void* node);                   // _Rb_tree::_M_erase (0x140082e60 elements)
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

// ---------------------------------------------------------------------------
// 0x140082180: signal constructor whose grouped_list copy constructor is
// inlined.  Vtables are loaded through .refptr slots; the shared count
// constant 0x100000001 is read from 0x140bc27b8.
void* SignalCtor_140082180(void* self_) {
    char* self = static_cast<char*>(self_);
    At<void*>(self, 0) = GB_G(char*, 0x140d08b70) + 0x10;
    void* impl = sub_140af2030(0x28);
    TempGroupedList temp;
    InitTempGroupedList(temp);
    void* tb = temp.bytes;

    void* cb;
    try {
        cb = sub_140af2030(0x40);
    } catch (...) {
        sub_140b6dd40(tb);
        sub_140af1ff0(impl, 0x28);
        throw;
    }
    const std::uint64_t counts = GB_G(std::uint64_t, 0x140bc27b8);
    char* cbvt = GB_G(char*, 0x140d08620);
    At<std::uint64_t>(cb, 8) = counts;
    At<std::uint64_t>(cb, 0x10) = 0;
    At<std::uint8_t>(cb, 0x18) = 0;
    At<void*>(cb, 0) = cbvt + 0x10;
    char* st = static_cast<char*>((*reinterpret_cast<void* (**)(void*)>(cbvt + 0x40))(cb));
    try {
        void* list = sub_140af2030(0x50);
        At<void*>(list, 8) = list;
        At<void*>(list, 0) = list;
        At<std::uint64_t>(list, 0x10) = 0;
        void* m;  // r13
        try {
            for (void* src = At<void*>(tb, 0); src != tb; src = At<void*>(src, 0)) {
                void* n = sub_140af2030(0x20);
                std::uint64_t px = At<std::uint64_t>(src, 0x10);
                void* pn = At<void*>(src, 0x18);
                At<std::uint64_t>(n, 0x10) = px;
                At<void*>(n, 0x18) = pn;
                if (pn != nullptr) __atomic_add_fetch(&At<std::int32_t>(pn, 8), 1, __ATOMIC_ACQ_REL);
                sub_140ae6730(n, list);
                At<std::uint64_t>(list, 0x10) += 1;
            }
            m = &At<char>(list, 0x20);
            At<std::int32_t>(list, 0x20) = 0;
            At<void*>(list, 0x28) = nullptr;
            At<void*>(list, 0x30) = m;
            At<void*>(list, 0x38) = m;
            At<std::uint64_t>(list, 0x40) = 0;
            void* src_root = At<void*>(tb, 0x28);
            if (src_root != nullptr) {
                void* root = sub_1400d2e60(src_root, m);
                void* x = root;
                do {
                    m = x;
                    x = At<void*>(x, 0x10);
                } while (x != nullptr);
                At<void*>(list, 0x30) = m;
                void* y = root;
                void* r;
                do {
                    r = y;
                    y = At<void*>(y, 0x18);
                } while (y != nullptr);
                At<void*>(list, 0x38) = r;
                At<void*>(list, 0x28) = root;
                At<std::uint64_t>(list, 0x40) = At<std::uint64_t>(tb, 0x40);
            }
        } catch (...) {
            for (void* n = At<void*>(list, 0); n != list;) {
                void* cur = n;
                n = At<void*>(n, 0);
                sub_140b6e240(cur);
            }
            sub_140af1ff0(list, 0x50);
            throw;
        }
        // Re-point every copied map value (a list iterator) at the copied list.
        void* hdr = &At<char>(tb, 0x20);
        void* src_it = At<void*>(tb, 0x30);  // r14
        if (src_it != hdr) {
            void* dst_node = At<void*>(list, 0);  // r15
            for (;;) {
                At<void*>(m, 0x30) = dst_node;
                void* src_val = At<void*>(src_it, 0x30);  // rbp
                src_it = sub_140aec260(src_it);
                void* stop;
                bool advance_map;
                if (src_it == hdr) {
                    if (src_val == tb) break;
                    stop = tb;
                    advance_map = false;
                } else {
                    stop = At<void*>(src_it, 0x30);
                    advance_map = (stop == src_val);
                }
                if (!advance_map) {
                    do {
                        src_val = At<void*>(src_val, 0);
                        dst_node = At<void*>(dst_node, 0);
                    } while (src_val != stop);
                    if (src_it == hdr) break;
                }
                m = sub_140aec260(m);
            }
        }
        At<void*>(st, 8) = list;
        At<void*>(st, 0x10) = nullptr;
        void* lsp;
        try {
            lsp = sub_140af2030(0x18);
        } catch (...) {
            sub_140b6f472(list);
            if (At<void*>(st, 0x10) != nullptr) sub_140001a90(At<void*>(st, 0x10));
            throw;
        }
        char* lspvt = GB_G(char*, 0x140d08440);
        At<void*>(lsp, 0x10) = list;
        At<std::uint64_t>(lsp, 8) = counts;
        At<void*>(lsp, 0) = lspvt + 0x10;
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
        sub_140b6dd40(tb);
        sub_140af1ff0(impl, 0x28);
        throw;
    }
    At<std::uint8_t>(st, 0) = 1;
    At<void*>(impl, 0) = st + 8;
    At<void*>(impl, 8) = cb;
    __atomic_add_fetch(&At<std::int32_t>(cb, 8), 1, __ATOMIC_ACQ_REL);
    sub_140001a90(cb);
    DestroyTempGroupedList(temp, &sub_1400ab4a0);
    return FinishSignal(self, impl, GB_G(char*, 0x140d08320) + 0x10, counts, &sub_140b6e297);
}

// ---------------------------------------------------------------------------
// 0x1400826c0: std::vector<T>::~vector, sizeof(T) = 0x70 with std::string
// members at +0x48, +0x28 and +0x08 (destroyed in that order).
void VectorDtor_1400826c0(void** vec) {
    char* end = static_cast<char*>(vec[1]);
    char* it = static_cast<char*>(vec[0]);
    if (end != it) {
        do {
            if (At<char*>(it, 0x48) != it + 0x58)
                sub_140af1ff0(At<char*>(it, 0x48), At<std::uint64_t>(it, 0x58) + 1);
            if (At<char*>(it, 0x28) != it + 0x38)
                sub_140af1ff0(At<char*>(it, 0x28), At<std::uint64_t>(it, 0x38) + 1);
            if (At<char*>(it, 0x08) != it + 0x18)
                sub_140af1ff0(At<char*>(it, 0x08), At<std::uint64_t>(it, 0x18) + 1);
            it += 0x70;
        } while (end != it);
        it = static_cast<char*>(vec[0]);
    }
    if (it != nullptr) {
        sub_140af1ff0(it, static_cast<std::uint64_t>(static_cast<char*>(vec[2]) - it));
    }
}

// 0x140082e60: std::vector<T>::~vector, sizeof(T) = 0x118; each element holds
// a std::map at +0xe8 (root +0xf8) with 0x48-byte nodes that carry a
// std::string key at +0x28.
void VectorDtor_140082e60(void** vec) {
    char* end = static_cast<char*>(vec[1]);
    char* it = static_cast<char*>(vec[0]);
    if (end != it) {
        do {
            for (char* n = At<char*>(it, 0xf8); n != nullptr;) {
                char* cur = n;
                sub_1400b61f0(At<void*>(n, 0x18));
                n = At<char*>(n, 0x10);
                if (At<char*>(cur, 0x28) != cur + 0x38)
                    sub_140af1ff0(At<char*>(cur, 0x28), At<std::uint64_t>(cur, 0x38) + 1);
                sub_140af1ff0(cur, 0x48);
            }
            it += 0x118;
        } while (end != it);
        it = static_cast<char*>(vec[0]);
    }
    if (it != nullptr) {
        sub_140af1ff0(it, static_cast<std::uint64_t>(static_cast<char*>(vec[2]) - it));
    }
}

// 0x14007d7e0: unique_ptr-style destructor of a 0xf8-byte object.
void OwnedObjectDtor_14007d7e0(void** holder) {
    void* p = *holder;
    if (p != nullptr) {
        sub_1405f0550(p);
        sub_140af1ff0(p, 0xf8);
    }
}

// 0x14007d6c0: finish step of the "Mobile world pinch ownership" audit.
// a1[0] = app object, a1[1] = value stored into the "zoomSave" variant.
bool PinchOwnershipFinish_14007d6c0(void** ctx, const char* failure) {
    sub_14006b440(ctx[0]);
    sub_1405c0470(ctx[0]);
    char* obj = static_cast<char*>(ctx[0]);
    void* owned = At<void*>(obj, 0xc738);
    At<void*>(obj, 0xc738) = nullptr;
    if (owned != nullptr) {
        sub_1405f0550(owned);
        sub_140af1ff0(owned, 0xf8);
    }
    using Manager = void (*)(void*, void*, int);
    Manager mgr = At<Manager>(obj, 0xc750);
    At<std::uint8_t>(obj, 0xc760) = 0;
    if (mgr != nullptr) {
        mgr(obj + 0xc740, obj + 0xc740, 3);  // std::function __destroy_functor
        At<std::uint64_t>(obj, 0xc750) = 0;
        At<std::uint64_t>(obj, 0xc758) = 0;
    }
    char* app = static_cast<char*>(ctx[0]);
    struct alignas(8) {
        char* ptr;
        std::uint64_t len;
        union {
            char buf[16];
            std::uint64_t cap;
        };
    } key;
    key.buf[8] = 0;
    key.ptr = key.buf;
    key.len = 8;
    key.cap = 0x657661536d6f6f7aull;  // "zoomSave"
    try {
        void* v = sub_1405cfad0(app + 0xd5a8, &key);
        sub_140627f00(v, reinterpret_cast<std::uint64_t>(ctx[1]));
    } catch (...) {
        sub_140acf650(&key);
        throw;
    }
    if (key.ptr != key.buf) sub_140af1ff0(key.ptr, key.cap + 1);
    if (failure != nullptr) sub_1405c0d60(GB_GP(const char, 0x140bbd718), failure);
    return failure == nullptr;
}

}  // namespace gt::ui

#define GB_SIGNAL_CTOR(VA, SELFREF, CBVT, LISTVT, ERASE, IMPLVT, LISTDEL)                      \
    namespace gt::ui {                                                                         \
    void* SignalCtor_##VA(void* self) {                                                        \
        return SignalDefaultCtor<SELFREF, CBVT, LISTVT, ERASE, IMPLVT, LISTDEL>(self);         \
    }                                                                                          \
    }                                                                                          \
    GB_HOOK(VA, gt::ui::SignalCtor_##VA)

GB_SIGNAL_CTOR(0x140081e00, 0x140d08af0, 0x140bc2738, 0x140bc2780, 0x1400ab2f0, 0x140bc26f0, 0x140b6f3b7)
GB_SIGNAL_CTOR(0x140082760, 0x140d08bf0, 0x140bc2660, 0x140bc26a8, 0x1400ab870, 0x140bc2618, 0x140b6f5e8)
GB_SIGNAL_CTOR(0x140082ae0, 0x140d08a80, 0x140bc2588, 0x140bc25d0, 0x1400aba20, 0x140bc2540, 0x140b6f6a3)
GB_SIGNAL_CTOR(0x140082f10, 0x140d08b40, 0x140bc24b0, 0x140bc24f8, 0x1400abd80, 0x140bc2468, 0x140b6f819)
GB_SIGNAL_CTOR(0x140083290, 0x140d08c20, 0x140bc23d8, 0x140bc2420, 0x1400abf30, 0x140bc2390, 0x140b6f8d4)
GB_SIGNAL_CTOR(0x140083610, 0x140d08b50, 0x140bc2300, 0x140bc2348, 0x1400ac0e0, 0x140bc22b8, 0x140b6f98f)
GB_SIGNAL_CTOR(0x140083990, 0x140d08b00, 0x140bc2228, 0x140bc2270, 0x1400ac290, 0x140bc21e0, 0x140b6fa4a)
GB_SIGNAL_CTOR(0x140083d10, 0x140d08b20, 0x140bc2150, 0x140bc2198, 0x1400ac440, 0x140bc2108, 0x140b6fb05)
GB_SIGNAL_CTOR(0x140084090, 0x140d08c00, 0x140bc2078, 0x140bc20c0, 0x1400ad010, 0x140bc2030, 0x140b7002c)
GB_SIGNAL_CTOR(0x140084410, 0x140d08b10, 0x140bc1fa0, 0x140bc1fe8, 0x1400ad6d0, 0x140bc1f58, 0x140b70318)

GB_HOOK(0x140082180, gt::ui::SignalCtor_140082180)
GB_HOOK(0x1400826c0, gt::ui::VectorDtor_1400826c0)
GB_HOOK(0x140082e60, gt::ui::VectorDtor_140082e60)
GB_HOOK(0x14007d7e0, gt::ui::OwnedObjectDtor_14007d7e0)
GB_HOOK(0x14007d6c0, gt::ui::PinchOwnershipFinish_14007d6c0)
