// Batch gt-0043 (index 42): gt-app functions 0x1400ada30..0x1400b4260,
// translated from text/chunks/1400a8470.asm and the ida-full Hex-Rays output.
// All of them are boost::signals2 / boost::function / libstdc++ template
// instantiations that LTO inlined into the app:
//
//   * 0x1400ada30..0x1400adf40: std::_Rb_tree<group_key, ...>::_M_erase
//       (node 0x38: left +0x10, right +0x18).
//   * 0x1400ae0f0..0x1400afbf0: boost::function<...>::swap (three
//       move_assign()s through a stack temporary, each with the
//       catch(...) { vtable = 0; throw; } of boost::function::move_assign).
//   * 0x1400afda0: lazily created singleton (operator new 0x115f0 +
//       ctor 0x1400111d0), returns its u32 at +0x1d4.
//   * 0x1400afe10 / 0x1400b06c0 / 0x1400b0f70:
//       slot_call_iterator_t::lock_next_callable() (connected/disconnected
//       slot counters at different cache offsets).
//   * 0x1400b1820: ~auto_buffer<void_shared_ptr_variant, store_n_objects<10>>.
//   * 0x1400b1920 / 0x1400b2210 / 0x1400b2f90 / 0x1400b3890:
//       grouped_list::erase(const group_key&, const iterator&) (std::map
//       operator[] / erase inlined; _M_get_insert_unique_pos per instance).
//   * 0x1400b1ea0 / 0x1400b2790 / 0x1400b3510 / 0x1400b3e10:
//       boost::make_shared<invocation_state>(const invocation_state&,
//       const connection_list_type&) with the grouped_list copy inlined.
//   * 0x1400b2b10 / 0x1400b2d50: boost::make_shared<connection_body<...>>(
//       const slot_type&, const shared_ptr<mutex>&).
//   * 0x1400b4190: boost::shared_ptr<T>::shared_ptr(T*) (sp_counted_impl_p).
//   * 0x1400b4220: std::allocator<T*>::allocate(n).
//   * 0x1400b4260: grouped_list copy constructor.
//
// boost::detail::sp_counted_base: +8 use_count_, +0xc weak_count_; vtable
// +0x08 deleting dtor, +0x10 dispose, +0x18 destroy (default 0x1400014a0,
// devirtualized into a call of +0x08).
// void_shared_ptr_variant (24 bytes): +0 which (int), +8/+0x10 storage
// (shared_ptr<void> {px, pn} or foreign_void_shared_ptr {impl*}).
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);  // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);          // operator new(size_t)
[[noreturn]] void sub_140b99880();                // std::__throw_bad_array_new_length
[[noreturn]] void sub_140b99840();                // std::__throw_bad_alloc
void sub_140001a90(void* pi);                     // boost sp_counted_base::release()
void sub_140001ae0(void* pi);                     // boost sp_counted_base::weak_release()
void sub_140001bd0(void* lock);                   // ~garbage_collecting_lock<connection_body_base>
void sub_140077da0(void* lock, void* body);       // garbage_collecting_lock(connection_body_base&)
void sub_1400888e0(void* body, void* lock);       // connection_body_base::dec_slot_refcount
void sub_140088500(void* var);                    // ~void_shared_ptr_variant
void sub_1400b83f0(void* ab, void* buf, std::uint64_t cap);  // auto_buffer::deallocate
void sub_1400bd3b0(void* buf, std::uint64_t n, std::uint64_t m);  // auto_buffer destroy_back_n
void sub_140b6df20(void* ab);                     // ~auto_buffer<shared_ptr<void>,10> (garbage)
void sub_1400111d0(void* self);                   // singleton ctor (0x115f0 bytes)
void* sub_1400dcdb0(void* cb);                    // sp_counted_impl_pd::get_untyped_deleter
void sub_1400bd9e0(void* dst, const void* src);   // slot_base copy (tracked objects vector)
void sub_140078310(void* slot);                   // ~slot_base
void sub_140003e80(void* slot);                   // checked_delete(slot_type*) body (instance A)
void sub_1400040b0(void* slot);                   // checked_delete(slot_type*) body (instance B)
void sub_140ae6730(void* node, void* pos);        // _List_node_base::_M_hook
void sub_140ae6750(void* node);                   // _List_node_base::_M_unhook
void* sub_140aec260(void* node);                  // _Rb_tree_increment
void* sub_140aec1b0(void* node);                  // _Rb_tree_decrement
void* sub_140aec890(void* node, void* header);    // _Rb_tree_rebalance_for_erase
void sub_140aecde0(bool left, void* node, void* parent, void* header);  // _Rb_tree_insert_and_rebalance
// per-instantiation helpers
void sub_1400d2a40(void* res, void* tree, const void* key);  // _M_get_insert_unique_pos
void sub_1400d0670(void* res, void* tree, const void* key);
void sub_1400cc680(void* res, void* tree, const void* key);
void sub_1400d1c80(void* res, void* tree, const void* key);
void* sub_1400d4bb0(void* root, void* parent);    // _Rb_tree::_M_copy (group map)
void* sub_1400d34c0(void* root, void* parent);
void* sub_1400d3190(void* root, void* parent);
void* sub_1400d33b0(void* root, void* parent);
void* sub_1400d3900(void* root, void* parent);
void sub_140b6f360(void* node);                   // list node destroy (landing pads)
void sub_140b6e0e0(void* node);
void sub_140b6e138(void* node);
void sub_140b6e190(void* node);
void sub_140b6e030(void* node);
void sub_140b7077a(void* gl);                     // checked_delete(connection_list*)
void sub_140b6f8d4(void* gl);
void sub_140b6f6a3(void* gl);
void sub_140b6f819(void* gl);
}

namespace gt::world {

namespace {

using u8 = std::uint8_t;
using i32 = std::int32_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;

template <class T>
inline T& F(const void* base, std::size_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(base) + off);
}
inline char* At(const void* base, std::size_t off) {
    return reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(base) + off);
}

inline void AddRef(void* pi) { __atomic_add_fetch(&F<i32>(pi, 8), 1, __ATOMIC_SEQ_CST); }

// boost sp_counted_base::release() inline; the default destroy() is compared
// against 0x1400014a0 (lea) and replaced by the deleting destructor.
inline void SpRelease(void* pi) {
    if (__atomic_sub_fetch(&F<i32>(pi, 8), 1, __ATOMIC_ACQ_REL) == 0) {
        GB_VCALL(void(void*), pi, 0x10)(pi);
        if (__atomic_sub_fetch(&F<i32>(pi, 0xc), 1, __ATOMIC_ACQ_REL) == 0) {
            auto destroy = GB_VCALL(void(void*), pi, 0x18);
            if (reinterpret_cast<const void*>(destroy) == GB_GP(char, 0x1400014a0)) {
                GB_VCALL(void(void*), pi, 0x08)(pi);
            } else {
                destroy(pi);
            }
        }
    }
}

// Same, but the default destroy() address is loaded from the pointer slot at
// 0x140d05610 (lock_next_callable instances).
inline void SpReleaseRef(void* pi) {
    if (__atomic_sub_fetch(&F<i32>(pi, 8), 1, __ATOMIC_ACQ_REL) == 0) {
        GB_VCALL(void(void*), pi, 0x10)(pi);
        if (__atomic_sub_fetch(&F<i32>(pi, 0xc), 1, __ATOMIC_ACQ_REL) == 0) {
            auto destroy = GB_VCALL(void(void*), pi, 0x18);
            if (reinterpret_cast<const void*>(destroy) == GB_G(void*, 0x140d05610)) {
                GB_VCALL(void(void*), pi, 0x08)(pi);
            } else {
                destroy(pi);
            }
        }
    }
}

inline i32 Norm(i32 w) { return w ^ (w >> 31); }

// ~void_shared_ptr_variant (inline copy used by the reverse destroy loops).
inline void VariantDestroy(char* v) {
    i32 w = F<i32>(v, 0);
    if (w == (w >> 31)) {
        void* pn = F<void*>(v, 0x10);
        if (pn != nullptr) SpRelease(pn);
    } else {
        void* p = F<void*>(v, 8);
        if (p != nullptr) GB_VCALL(void(void*), p, 0x08)(p);
    }
}

// Elements [buf, buf + 24*n) destroyed back to front.
inline void VariantDestroyBack(char* buf, u64 n) {
    std::uintptr_t stop = reinterpret_cast<std::uintptr_t>(buf) - 0x18;
    std::uintptr_t p = reinterpret_cast<std::uintptr_t>(buf) + (n * 3 - 3) * 8;
    while (stop < p) {
        VariantDestroy(reinterpret_cast<char*>(p));
        p -= 0x18;
    }
}

// Copy-construct a void_shared_ptr_variant (index 0 shared_ptr<void>,
// index 1 foreign_void_shared_ptr -> impl->clone()).
inline void VariantCopy(char* d, const char* s) {
    i32 w = F<i32>(s, 0);
    if (w == (w >> 31)) {
        F<void*>(d, 8) = F<void*>(s, 8);
        void* pn = F<void*>(s, 0x10);
        F<void*>(d, 0x10) = pn;
        i32 nw = 0;
        if (pn != nullptr) {
            AddRef(pn);
            nw = Norm(F<i32>(s, 0));
        }
        F<i32>(d, 0) = nw;
    } else {
        void* impl = F<void*>(s, 8);
        void* c = GB_VCALL(void*(void*), impl, 0x10)(impl);
        i32 w2 = F<i32>(s, 0);
        F<void*>(d, 8) = c;
        F<i32>(d, 0) = Norm(w2);
    }
}

// garbage_collecting_lock<connection_body_base> on the stack:
// auto_buffer<shared_ptr<void>, store_n_objects<10>> + mutex reference.
struct GcLock {
    u8 storage[0xa0];
    u64 capacity;  // +0xa0
    char* buffer;  // +0xa8
    u64 size;      // +0xb0
    void* mutex;   // +0xb8 (connection_body_base&, virtual lock()/unlock())
};
static_assert(offsetof(GcLock, capacity) == 0xa0);
static_assert(offsetof(GcLock, buffer) == 0xa8);
static_assert(offsetof(GcLock, size) == 0xb0);
static_assert(offsetof(GcLock, mutex) == 0xb8);

// Landing pads: state 1 = lock() not yet returned (only the auto_buffer is
// destroyed), state 2 = locked (out-of-line destructor 0x140001bd0).
struct GcLockGuard {
    GcLock* lock;
    int state;
    ~GcLockGuard() {
        if (state == 1) {
            if (lock->buffer != nullptr) sub_140b6df20(lock);
        } else if (state == 2) {
            sub_140001bd0(lock);
        }
    }
};

// Inline ~garbage_collecting_lock: unlock, then the garbage auto_buffer.
inline void GcLockDestroyInline(GcLock* lk) {
    GB_VCALL(void(void*), lk->mutex, 0x20)(lk->mutex);
    char* buf = lk->buffer;
    if (buf == nullptr) return;
    u64 n = lk->size;
    if (n != 0) {
        std::uintptr_t stop = reinterpret_cast<std::uintptr_t>(buf) - 0x10;
        std::uintptr_t p = reinterpret_cast<std::uintptr_t>(buf) + (n - 1) * 0x10;
        while (stop < p) {
            void* pn = F<void*>(reinterpret_cast<void*>(p), 8);
            if (pn != nullptr) SpRelease(pn);
            p -= 0x10;
        }
        buf = lk->buffer;
    }
    u64 cap = lk->capacity;
    if (cap > 10) sub_140af1ff0(buf, cap << 4);
}

struct LockedVariant {
    i32 which;
    i32 pad;
    void* px;
    void* pn;
};
static_assert(offsetof(LockedVariant, px) == 8);
static_assert(offsetof(LockedVariant, pn) == 0x10);

struct VariantGuard {
    LockedVariant* v;
    ~VariantGuard() {
        if (v != nullptr) sub_140088500(v);
    }
};

// Destroy the locked object after a successful push_back.
inline void LockedDestroyInline(LockedVariant* lo) {
    if (lo->which == (lo->which >> 31)) {
        if (lo->pn != nullptr) SpReleaseRef(lo->pn);
    } else {
        if (lo->px != nullptr) GB_VCALL(void(void*), lo->px, 0x08)(lo->px);
    }
}

// slot_call_iterator_t layout: +0 iter, +8 end, +0x10 cache*, +0x18 callable_iter.
// list node: +0x10 shared_ptr<connection_body> px.
// connection_body: vtable +0x18 lock / +0x20 unlock, +0x10 weak_blocker pn,
//   +0x18 bool _connected, +0x1c slot_refcount, +0x20 slot* (tracked vector
//   begin/end at +0/+8, 24-byte void_weak_ptr_variant elements).
// cache: +0x08 tracked_ptrs auto_buffer (capacity +0xf8, buffer +0x100,
//   size +0x108), counters at kConnOff/kDiscOff, +0x120 active slot.
template <u32 kConnOff, u32 kDiscOff>
void LockNextCallable(char* it) {
    if (F<char*>(it, 0x18) == F<char*>(it, 0)) return;
    GcLock lock;
    if (F<char*>(it, 0) != F<char*>(it, 8)) {
        for (;;) {
            // cache->tracked_ptrs.clear()
            char* cache = F<char*>(it, 0x10);
            u64 n = F<u64>(cache, 0x108);
            if (n != 0) {
                sub_1400bd3b0(F<void*>(cache, 0x100), n, n);
                F<u64>(cache, 0x108) -= n;
            }
            // lock_type lock(**iter)
            char* lbody = F<char*>(F<char*>(it, 0), 0x10);
            lock.capacity = 10;
            lock.size = 0;
            lock.buffer = reinterpret_cast<char*>(lock.storage);
            lock.mutex = lbody;
            GcLockGuard lg{&lock, 1};
            GB_VCALL(void(void*), lbody, 0x18)(lbody);
            lg.state = 2;

            // (*iter)->nolock_grab_tracked_objects(lock, back_inserter(tracked_ptrs))
            cache = F<char*>(it, 0x10);
            char* body = F<char*>(F<char*>(it, 0), 0x10);
            char* slot = F<char*>(body, 0x20);
            if (slot != nullptr && F<char*>(slot, 0) != F<char*>(slot, 8)) {
                char* t = F<char*>(slot, 0);
                char* growStorage = cache + 8;
                for (;;) {
                    LockedVariant lo;
                    i32 k = Norm(F<i32>(t, 0));
                    if (k == 1) {
                        // weak_ptr<void>::lock()
                        void* pn = F<void*>(t, 0x10);
                        void* px = nullptr;
                        if (pn != nullptr) {
                            i32* uc = &F<i32>(pn, 8);
                            i32 cur = __atomic_load_n(uc, __ATOMIC_RELAXED);
                            for (;;) {
                                if (cur == 0) {
                                    pn = nullptr;
                                    break;
                                }
                                if (__atomic_compare_exchange_n(uc, &cur, cur + 1, false, __ATOMIC_SEQ_CST,
                                                                __ATOMIC_SEQ_CST)) {
                                    px = F<void*>(t, 8);
                                    break;
                                }
                            }
                        }
                        lo.px = px;
                        lo.pn = pn;
                        lo.which = 0;
                    } else if (k == 2) {
                        // foreign_void_weak_ptr::lock() -> clone into the variant
                        void* tmp;
                        void* wimpl = F<void*>(t, 8);
                        GB_VCALL(void(void**, void*), wimpl, 0x10)(&tmp, wimpl);
                        try {
                            lo.px = GB_VCALL(void*(void*), tmp, 0x10)(tmp);
                        } catch (...) {
                            if (tmp != nullptr) GB_VCALL(void(void*), tmp, 0x08)(tmp);
                            throw;
                        }
                        lo.which = 1;
                        if (tmp != nullptr) GB_VCALL(void(void*), tmp, 0x08)(tmp);
                    } else {
                        // weak_ptr<trackable_pointee>: shared_ptr<void>()
                        lo.which = 0;
                        lo.px = nullptr;
                        lo.pn = nullptr;
                    }
                    VariantGuard vg{&lo};

                    // expired_weak_ptr_visitor
                    bool expired;
                    k = Norm(F<i32>(t, 0));
                    if (k == 2) {
                        void* wimpl = F<void*>(t, 8);
                        expired = GB_VCALL(bool(void*), wimpl, 0x18)(wimpl);
                    } else {
                        void* wpn = F<void*>(t, 0x10);
                        expired = (wpn == nullptr) || F<i32>(wpn, 8) == 0;
                    }
                    if (expired) {
                        // nolock_disconnect(lock)
                        if (F<u8>(body, 0x18) != 0) {
                            F<u8>(body, 0x18) = 0;
                            sub_1400888e0(body, &lock);
                        }
                        vg.v = nullptr;
                        if (lo.which == (lo.which >> 31)) {
                            if (lo.pn != nullptr) sub_140001a90(lo.pn);
                        } else {
                            if (lo.px != nullptr) GB_VCALL(void(void*), lo.px, 0x08)(lo.px);
                        }
                        break;
                    }

                    // tracked_ptrs.push_back(locked_object)
                    u64 size = F<u64>(cache, 0x108);
                    char* dst;
                    if (size != F<u64>(cache, 0xf8)) {
                        dst = F<char*>(cache, 0x100) + size * 0x18;
                    } else if (size < size + 1) {
                        u64 newcap = size + 1;
                        u64 four = size * 4;
                        if (four >= newcap) newcap = four;
                        char* nb = growStorage;
                        if (newcap > 10) {
                            if (newcap > 0x555555555555555ull) {
                                if (newcap > 0xaaaaaaaaaaaaaaaull) sub_140b99880();
                                sub_140b99840();
                            }
                            nb = static_cast<char*>(sub_140af2030(newcap * 0x18));
                        }
                        char* src = F<char*>(cache, 0x100);
                        char* srcEnd = src + size * 0x18;
                        if (src != srcEnd) {
                            char* d = nb;
                            try {
                                for (; src != srcEnd; src += 0x18, d += 0x18) VariantCopy(d, src);
                            } catch (...) {
                                for (char* p = nb; p != d; p += 0x18) sub_140088500(p);
                                sub_1400b83f0(growStorage, nb, newcap);
                                throw;
                            }
                        }
                        char* old = F<char*>(cache, 0x100);
                        size = F<u64>(cache, 0x108);
                        if (old != nullptr) {
                            if (size != 0) {
                                VariantDestroyBack(old, size);
                                old = F<char*>(cache, 0x100);
                            }
                            u64 cap = F<u64>(cache, 0xf8);
                            if (cap > 10) sub_140af1ff0(old, cap * 0x18);
                            size = F<u64>(cache, 0x108);
                        }
                        F<char*>(cache, 0x100) = nb;
                        F<u64>(cache, 0xf8) = newcap;
                        dst = nb + size * 0x18;
                    } else {
                        dst = F<char*>(cache, 0x100) + size * 0x18;
                    }
                    i32 nw;
                    if (lo.which == (lo.which >> 31)) {
                        F<void*>(dst, 8) = lo.px;
                        F<void*>(dst, 0x10) = lo.pn;
                        nw = 0;
                        if (lo.pn != nullptr) {
                            AddRef(lo.pn);
                            size = F<u64>(cache, 0x108);
                            nw = Norm(lo.which);
                        }
                    } else {
                        F<void*>(dst, 8) = GB_VCALL(void*(void*), lo.px, 0x10)(lo.px);
                        size = F<u64>(cache, 0x108);
                        nw = Norm(lo.which);
                    }
                    F<i32>(dst, 0) = nw;
                    F<u64>(cache, 0x108) = size + 1;
                    vg.v = nullptr;
                    LockedDestroyInline(&lo);

                    t += 0x18;
                    if (F<char*>(F<char*>(body, 0x20), 8) == t) break;
                }
                cache = F<char*>(it, 0x10);
                body = F<char*>(F<char*>(it, 0), 0x10);
            }

            if (F<u8>(body, 0x18) != 0) {
                char* blocker = F<char*>(body, 0x10);
                ++F<u32>(cache, kConnOff);
                if (blocker == nullptr || F<i32>(blocker, 8) == 0) {
                    // set_callable_iter(lock, iter)
                    char* cur = F<char*>(it, 0);
                    F<char*>(it, 0x18) = cur;
                    if (cur == F<char*>(it, 8)) {
                        char* c2 = F<char*>(it, 0x10);
                        void* old = F<void*>(c2, 0x120);
                        if (old != nullptr) sub_1400888e0(old, &lock);
                        F<void*>(c2, 0x120) = nullptr;
                    } else {
                        char* c2 = F<char*>(it, 0x10);
                        char* nb = F<char*>(cur, 0x10);
                        void* old = F<void*>(c2, 0x120);
                        if (old != nullptr) sub_1400888e0(old, &lock);
                        F<char*>(c2, 0x120) = nb;
                        if (nb != nullptr) ++F<i32>(nb, 0x1c);
                    }
                    lg.state = 0;
                    sub_140001bd0(&lock);
                    if (F<char*>(it, 0) != F<char*>(it, 8)) return;
                    break;
                }
            } else {
                ++F<u32>(cache, kDiscOff);
            }
            lg.state = 0;
            GcLockDestroyInline(&lock);
            char* next = F<char*>(F<char*>(it, 0), 0);
            F<char*>(it, 0) = next;
            if (next == F<char*>(it, 8)) break;
        }
        if (F<char*>(it, 8) == F<char*>(it, 0x18)) return;
    }
    // iter == end: lock_type lock(**callable_iter); set_callable_iter(lock, end)
    sub_140077da0(&lock, F<void*>(F<char*>(it, 0x18), 0x10));
    {
        GcLockGuard lg{&lock, 2};
        F<char*>(it, 0x18) = F<char*>(it, 8);
        char* c2 = F<char*>(it, 0x10);
        void* old = F<void*>(c2, 0x120);
        if (old != nullptr) sub_1400888e0(old, &lock);
        F<void*>(c2, 0x120) = nullptr;
        lg.state = 0;
    }
    sub_140001bd0(&lock);
}

// std::_Rb_tree<group_key, pair<..., list_iterator>>::_M_erase (node 0x38).
template <int kTag>
void RbErase(char* x) {
    while (x != nullptr) {
        RbErase<kTag>(F<char*>(x, 0x18));
        char* y = F<char*>(x, 0x10);
        sub_140af1ff0(x, 0x38);
        x = y;
    }
}

// boost::function::move_assign(f) into a fresh/cleared target (op 1 = move).
using Manager = void (*)(void*, void*, int);
inline void FnMoveAssign(u64* dst, u64* src) {
    u64 v = src[0];
    if (v == 0) return;
    dst[0] = v;
    if ((v & 1) != 0) {
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
    } else {
        try {
            (*reinterpret_cast<Manager*>(v & ~u64{1}))(src + 1, dst + 1, 1);
        } catch (...) {
            dst[0] = 0;
            throw;
        }
    }
    src[0] = 0;
}

// Temporary's destructor on unwind (manager op 2 = destroy).
struct FnTmpGuard {
    u64* f;
    ~FnTmpGuard() {
        u64 v = f[0];
        if (v != 0 && (v & 1) == 0) {
            Manager m = *reinterpret_cast<Manager*>(v & ~u64{1});
            if (m != nullptr) m(f + 1, f + 1, 2);
        }
    }
};

// boost::function<...>::swap(other): tmp.move_assign(*this);
// this->move_assign(other); other.move_assign(tmp).
void FnSwap(u64* self, u64* other) {
    if (other == self) return;
    u64 tmp[4];
    tmp[0] = 0;
    FnTmpGuard g{tmp};
    FnMoveAssign(tmp, self);
    FnMoveAssign(self, other);
    FnMoveAssign(other, tmp);
}

// group_key_less on pair<slot_meta_group, optional<int>> (+0 int, +8 int).
inline bool KeyLess(const char* a, const char* b) {
    i32 a0 = F<i32>(a, 0);
    i32 b0 = F<i32>(b, 0);
    if (a0 != b0) return a0 < b0;
    if (a0 != 1) return false;
    return F<i32>(a, 8) < F<i32>(b, 8);
}

using InsertUniquePos = void (*)(void*, void*, const void*);

struct PosPair {
    char* first;
    char* second;
};

// grouped_list: +0 std::list<shared_ptr<body>> (size +0x10, node 0x20),
// +0x18 std::map<group_key, list_iterator> (header +0x20, root +0x28,
// leftmost +0x30, rightmost +0x38, count +0x40; node 0x38: key +0x20,
// value +0x30).
inline char* MapLowerBound(char* gl, const char* key) {
    char* y = gl + 0x20;
    char* x = F<char*>(gl, 0x28);
    while (x != nullptr) {
        if (!KeyLess(x + 0x20, key)) {
            y = x;
            x = F<char*>(x, 0x10);
        } else {
            x = F<char*>(x, 0x18);
        }
    }
    return y;
}

inline char* MapUpperBound(char* gl, const char* key) {
    char* y = gl + 0x20;
    char* x = F<char*>(gl, 0x28);
    while (x != nullptr) {
        if (KeyLess(key, x + 0x20)) {
            y = x;
            x = F<char*>(x, 0x10);
        } else {
            x = F<char*>(x, 0x18);
        }
    }
    return y;
}

// _Rb_tree::_M_emplace_hint_unique(pos, piecewise_construct, (key), ())
template <InsertUniquePos kGetPos>
char* MapEmplaceHint(char* gl, char* pos, const char* key) {
    char* header = gl + 0x20;
    char* z = static_cast<char*>(sub_140af2030(0x38));
    F<u64>(z, 0x30) = 0;
    F<u64>(z, 0x20) = F<u64>(key, 0);
    F<i32>(z, 0x28) = F<i32>(key, 8);
    const char* k = z + 0x20;
    PosPair r;
    if (pos == header) {
        if (F<u64>(gl, 0x40) != 0 && KeyLess(F<char*>(gl, 0x38) + 0x20, k)) {
            r.first = nullptr;
            r.second = F<char*>(gl, 0x38);
        } else {
            kGetPos(&r, gl + 0x18, k);
        }
    } else if (KeyLess(k, pos + 0x20)) {
        char* leftmost = F<char*>(gl, 0x30);
        if (pos == leftmost) {
            r.first = leftmost;
            r.second = leftmost;
        } else {
            char* before = static_cast<char*>(sub_140aec1b0(pos));
            if (KeyLess(before + 0x20, k)) {
                if (F<char*>(before, 0x18) == nullptr) {
                    r.first = nullptr;
                    r.second = before;
                } else {
                    r.first = pos;
                    r.second = pos;
                }
            } else {
                kGetPos(&r, gl + 0x18, k);
            }
        }
    } else if (KeyLess(pos + 0x20, k)) {
        char* rightmost = F<char*>(gl, 0x38);
        if (pos == rightmost) {
            r.first = nullptr;
            r.second = rightmost;
        } else {
            char* after = static_cast<char*>(sub_140aec260(pos));
            if (KeyLess(k, after + 0x20)) {
                if (F<char*>(pos, 0x18) == nullptr) {
                    r.first = nullptr;
                    r.second = pos;
                } else {
                    r.first = after;
                    r.second = after;
                }
            } else {
                kGetPos(&r, gl + 0x18, k);
            }
        }
    } else {
        r.first = pos;
        r.second = nullptr;
    }
    if (r.second != nullptr) {
        bool left = r.first != nullptr || r.second == header || KeyLess(k, r.second + 0x20);
        sub_140aecde0(left, z, r.second, header);
        ++F<u64>(gl, 0x40);
        return z;
    }
    sub_140af1ff0(z, 0x38);
    return r.first;
}

// grouped_list::erase(const group_key_type& key, const iterator& it)
template <InsertUniquePos kGetPos>
char* GroupedListErase(char* gl, const char* key, char** itp) {
    char* header = gl + 0x20;
    char* mapIt = MapLowerBound(gl, key);
    char* node = *itp;
    if (F<char*>(mapIt, 0x30) == node) {
        char* next = F<char*>(node, 0);
        char* ub = MapUpperBound(gl, key);
        char* ubList = (ub == header) ? gl : F<char*>(ub, 0x30);
        if (next != ubList) {
            // _group_map[key] = next
            char* i = MapLowerBound(gl, key);
            if (i == header || KeyLess(key, i + 0x20)) i = MapEmplaceHint<kGetPos>(gl, i, key);
            F<char*>(i, 0x30) = next;
        } else {
            void* y = sub_140aec890(mapIt, header);
            sub_140af1ff0(y, 0x38);
            --F<u64>(gl, 0x40);
        }
        node = *itp;
    }
    // _list.erase(it)
    char* ret = F<char*>(node, 0);
    --F<u64>(gl, 0x10);
    sub_140ae6750(node);
    void* pn = F<void*>(node, 0x18);
    if (pn != nullptr) sub_140001a90(pn);
    sub_140af1ff0(node, 0x20);
    return ret;
}

using NodeFn = void (*)(void*);
using CopyFn = void* (*)(void*, void*);

// Landing pad of the inlined list/map copy: destroy the copied list nodes.
struct ListNodesGuard {
    char* gl;
    NodeFn destroy;
    bool armed;
    ~ListNodesGuard() {
        if (!armed) return;
        char* p = F<char*>(gl, 0);
        while (p != gl) {
            char* cur = p;
            p = F<char*>(p, 0);
            destroy(cur);
        }
    }
};

struct DeleteGuard {
    void* p;
    u64 size;
    ~DeleteGuard() {
        if (p != nullptr) sub_140af1ff0(p, size);
    }
};

struct ReleaseGuard {
    void* pi;
    ~ReleaseGuard() {
        if (pi != nullptr) sub_140001a90(pi);
    }
};

// shared_ptr member (pn at *slot) released on unwind if non-null.
struct PnSlotGuard {
    void** slot;
    ~PnSlotGuard() {
        if (slot != nullptr && *slot != nullptr) sub_140001a90(*slot);
    }
};

// List part of the grouped_list copy constructor.
inline void GroupedListCopyList(char* gl, char* other) {
    F<char*>(gl, 8) = gl;
    F<char*>(gl, 0) = gl;
    F<u64>(gl, 0x10) = 0;
    for (char* s = F<char*>(other, 0); s != other;) {
        char* n = static_cast<char*>(sub_140af2030(0x20));
        void* px = F<void*>(s, 0x10);
        void* pn = F<void*>(s, 0x18);
        F<void*>(n, 0x10) = px;
        F<void*>(n, 0x18) = pn;
        if (pn != nullptr) AddRef(pn);
        sub_140ae6730(n, gl);
        s = F<char*>(s, 0);
        ++F<u64>(gl, 0x10);
    }
}

// Map part: header init + _M_copy; returns this->_group_map.begin().
inline char* GroupedListCopyMap(char* gl, char* other, CopyFn copy) {
    char* hdr = gl + 0x20;
    F<i32>(gl, 0x20) = 0;
    F<char*>(gl, 0x28) = nullptr;
    F<char*>(gl, 0x30) = hdr;
    F<char*>(gl, 0x38) = hdr;
    F<u64>(gl, 0x40) = 0;
    char* begin = hdr;
    char* oroot = F<char*>(other, 0x28);
    if (oroot != nullptr) {
        char* root = static_cast<char*>(copy(oroot, hdr));
        char* x = root;
        do {
            begin = x;
            x = F<char*>(x, 0x10);
        } while (x != nullptr);
        F<char*>(gl, 0x30) = begin;
        char* r;
        x = root;
        do {
            r = x;
            x = F<char*>(x, 0x18);
        } while (x != nullptr);
        u64 cnt = F<u64>(other, 0x40);
        F<char*>(gl, 0x38) = r;
        F<char*>(gl, 0x28) = root;
        F<u64>(gl, 0x40) = cnt;
    }
    return begin;
}

// "fix up _group_map" loop of the grouped_list copy constructor.
inline void GroupedListFixup(char* gl, char* other, char* thisMapIt) {
    char* oEnd = other + 0x20;
    char* om = F<char*>(other, 0x30);
    if (om == oEnd) return;
    char* tl = F<char*>(gl, 0);
    for (;;) {
        F<char*>(thisMapIt, 0x30) = tl;
        char* ol = F<char*>(om, 0x30);
        om = static_cast<char*>(sub_140aec260(om));
        char* onl;
        if (om == oEnd) {
            if (ol == other) return;
            onl = other;
        } else {
            onl = F<char*>(om, 0x30);
            if (ol == onl) {
                thisMapIt = static_cast<char*>(sub_140aec260(thisMapIt));
                continue;
            }
        }
        do {
            ol = F<char*>(ol, 0);
            tl = F<char*>(tl, 0);
        } while (ol != onl);
        if (om == oEnd) return;
        thisMapIt = static_cast<char*>(sub_140aec260(thisMapIt));
    }
}

// Final shared_ptr<T>(pt, pt2) copy + ~pt of make_shared.
inline void MakeSharedFinish(void** result, char* storage, char* cb) {
    result[0] = storage;
    result[1] = cb;
    __atomic_add_fetch(&F<i32>(cb, 8), 1, __ATOMIC_SEQ_CST);
    SpRelease(cb);
}

// Creation of the sp_counted_impl_pd<T*, sp_ms_deleter<T>> block (0x40 bytes)
// and its deleter address.  kDirect: vtable by lea + call 0x1400dcdb0;
// otherwise the vtable symbol is loaded from a pointer slot and the deleter
// accessor is called through vtable symbol + 0x40.
template <u64 kVtbl, bool kDirect>
char* NewMsDeleterBlock(char** deleterOut) {
    char* cb = static_cast<char*>(sub_140af2030(0x40));
    F<u64>(cb, 8) = GB_G(u64, 0x140bce5b0);
    if constexpr (kDirect) {
        F<const void*>(cb, 0) = GB_GP(char, kVtbl);
        F<u64>(cb, 0x10) = 0;
        F<u8>(cb, 0x18) = 0;
        *deleterOut = nullptr;
    } else {
        char* vt = GB_G(char*, kVtbl);
        F<u64>(cb, 0x10) = 0;
        F<u8>(cb, 0x18) = 0;
        F<char*>(cb, 0) = vt + 0x10;
        *deleterOut = vt;
    }
    return cb;
}

// make_shared<invocation_state>(const invocation_state& other,
//                               const connection_list_type& connections)
template <u64 kVtbl, bool kDirect, u64 kCbVtbl, CopyFn kCopy, NodeFn kNodeDestroy, NodeFn kCheckedDelete>
void** MakeSharedInvocationState(void** result, char* otherState, char* connections) {
    char* vt;
    char* cb = NewMsDeleterBlock<kVtbl, kDirect>(&vt);
    ReleaseGuard g4{cb};
    char* d;
    if constexpr (kDirect) {
        d = static_cast<char*>(sub_1400dcdb0(cb));
    } else {
        d = reinterpret_cast<char* (*)(void*)>(F<void*>(vt, 0x40))(cb);
    }
    char* gl = static_cast<char*>(sub_140af2030(0x50));
    char* begin;
    {
        DeleteGuard dg{gl, 0x50};
        ListNodesGuard lng{gl, kNodeDestroy, true};
        GroupedListCopyList(gl, connections);
        begin = GroupedListCopyMap(gl, connections, kCopy);
        lng.armed = false;
        dg.p = nullptr;
    }
    GroupedListFixup(gl, connections, begin);
    char* storage = d + 8;
    F<char*>(d, 8) = gl;
    F<void*>(d, 0x10) = nullptr;
    PnSlotGuard pg{&F<void*>(d, 0x10)};
    char* spi;
    try {
        spi = static_cast<char*>(sub_140af2030(0x18));
    } catch (...) {
        kCheckedDelete(gl);
        throw;
    }
    F<char*>(spi, 0x10) = gl;
    if constexpr (kDirect) {
        F<void*>(d, 0x10) = spi;
        F<const void*>(spi, 0) = GB_GP(char, kCbVtbl);
        F<u64>(spi, 8) = GB_G(u64, 0x140bce5b0);
    } else {
        F<u64>(spi, 8) = GB_G(u64, 0x140bce5b0);
        F<char*>(spi, 0) = GB_G(char*, kCbVtbl) + 0x10;
        F<void*>(d, 0x10) = spi;
    }
    pg.slot = nullptr;
    // _combiner(other._combiner)
    F<void*>(d, 0x18) = F<void*>(otherState, 0x10);
    void* cpn = F<void*>(otherState, 0x18);
    F<void*>(d, 0x20) = cpn;
    if (cpn != nullptr) AddRef(cpn);
    F<u8>(d, 0) = 1;  // sp_ms_deleter::initialized_
    g4.pi = nullptr;
    MakeSharedFinish(result, storage, cb);
    return result;
}

// connection_body_base destructor on unwind of the connection_body ctor.
struct BodyBaseGuard {
    char* body;
    ~BodyBaseGuard() {
        if (body == nullptr) return;
        F<char*>(body, 0) = GB_G(char*, 0x140d08a60) + 0x10;
        void* wpn = F<void*>(body, 0x10);
        if (wpn != nullptr) sub_140001ae0(wpn);
    }
};

// make_shared<connection_body<group_key, slot_type, mutex>>(slot, mutex)
template <u64 kVtbl, u64 kBodyVtbl, u64 kCbVtbl, NodeFn kSlotDelete>
void** MakeSharedConnectionBody(void** result, char* slotIn, void** mutexIn) {
    char* cb = static_cast<char*>(sub_140af2030(0x70));
    F<u64>(cb, 8) = 0x100000001ull;
    F<const void*>(cb, 0) = GB_GP(char, kVtbl);
    F<u64>(cb, 0x10) = 0;
    F<u8>(cb, 0x18) = 0;
    char* d = static_cast<char*>(sub_1400dcdb0(cb));
    ReleaseGuard g6{cb};
    // connection_body_base(): weak_blocker {0, 0}, _connected = true, slot_refcount = 1
    F<u64>(d, 0x18) = 0;
    F<u64>(d, 0x20) = 0x100000001ull;
    F<const void*>(d, 8) = GB_GP(char, kBodyVtbl);
    F<u64>(d, 0x10) = 0;
    BodyBaseGuard bg{d + 8};
    // m_slot(new slot_type(slot_in))
    char* slot = static_cast<char*>(sub_140af2030(0x38));
    try {
        sub_1400bd9e0(slot, slotIn);
    } catch (...) {
        sub_140af1ff0(slot, 0x38);
        throw;
    }
    u64 v = F<u64>(slotIn, 0x18);
    if (v != 0) {
        F<u64>(slot, 0x18) = v;
        if ((v & 1) != 0) {
            F<u64>(slot, 0x20) = F<u64>(slotIn, 0x20);
            F<u64>(slot, 0x28) = F<u64>(slotIn, 0x28);
            F<u64>(slot, 0x30) = F<u64>(slotIn, 0x30);
        } else {
            try {
                (*reinterpret_cast<Manager*>(v & ~u64{1}))(slotIn + 0x20, slot + 0x20, 0);
            } catch (...) {
                sub_140078310(slot);
                sub_140af1ff0(slot, 0x38);
                throw;
            }
        }
    } else {
        F<u64>(slot, 0x18) = 0;
    }
    F<char*>(d, 0x28) = slot;
    F<void*>(d, 0x30) = nullptr;
    PnSlotGuard pg{&F<void*>(d, 0x30)};
    char* spi;
    try {
        spi = static_cast<char*>(sub_140af2030(0x18));
    } catch (...) {
        kSlotDelete(slot);
        sub_140af1ff0(slot, 0x38);
        throw;
    }
    F<char*>(d, 0x30) = spi;
    F<u64>(spi, 8) = 0x100000001ull;
    F<const void*>(spi, 0) = GB_GP(char, kCbVtbl);
    F<char*>(spi, 0x10) = slot;
    pg.slot = nullptr;
    // _mutex(signal_mutex)
    F<void*>(d, 0x38) = mutexIn[0];
    void* mpn = mutexIn[1];
    F<void*>(d, 0x40) = mpn;
    if (mpn != nullptr) AddRef(mpn);
    // _group_key()
    F<i32>(d, 0x48) = 0;
    F<u8>(d, 0x4c) = 0;
    F<u8>(d, 0) = 1;  // sp_ms_deleter::initialized_
    bg.body = nullptr;
    g6.pi = nullptr;
    MakeSharedFinish(result, d + 8, cb);
    return result;
}

}  // namespace

// ---- std::_Rb_tree::_M_erase instances --------------------------------------
void sub_1400ada30(char* x) { RbErase<0>(x); }
void sub_1400adbe0(char* x) { RbErase<1>(x); }
void sub_1400add90(char* x) { RbErase<2>(x); }
void sub_1400adf40(char* x) { RbErase<3>(x); }

// ---- boost::function<...>::swap instances -----------------------------------
void sub_1400ae0f0(u64* a, u64* b) { FnSwap(a, b); }
void sub_1400ae2a0(u64* a, u64* b) { FnSwap(a, b); }
void sub_1400ae450(u64* a, u64* b) { FnSwap(a, b); }
void sub_1400ae600(u64* a, u64* b) { FnSwap(a, b); }
void sub_1400ae7b0(u64* a, u64* b) { FnSwap(a, b); }
void sub_1400ae960(u64* a, u64* b) { FnSwap(a, b); }
void sub_1400aeb10(u64* a, u64* b) { FnSwap(a, b); }
void sub_1400aecc0(u64* a, u64* b) { FnSwap(a, b); }
void sub_1400aee70(u64* a, u64* b) { FnSwap(a, b); }
void sub_1400af020(u64* a, u64* b) { FnSwap(a, b); }
void sub_1400af1d0(u64* a, u64* b) { FnSwap(a, b); }
void sub_1400af530(u64* a, u64* b) { FnSwap(a, b); }
void sub_1400af6e0(u64* a, u64* b) { FnSwap(a, b); }
void sub_1400af890(u64* a, u64* b) { FnSwap(a, b); }
void sub_1400afa40(u64* a, u64* b) { FnSwap(a, b); }
void sub_1400afbf0(u64* a, u64* b) { FnSwap(a, b); }

// ---- 0x1400afda0: lazily created singleton, returns its u32 at +0x1d4 ------
// layout: pointer variable reached through the pointer slot 0x140d04b70.
u32 sub_1400afda0() {
    char** slot = GB_G(char**, 0x140d04b70);
    char* inst = *slot;
    if (inst != nullptr) return F<u32>(inst, 0x1d4);
    inst = static_cast<char*>(sub_140af2030(0x115f0));
    {
        DeleteGuard dg{inst, 0x115f0};
        sub_1400111d0(inst);
        dg.p = nullptr;
    }
    *GB_G(char**, 0x140d04b70) = inst;
    return F<u32>(inst, 0x1d4);
}

// ---- slot_call_iterator_t::lock_next_callable instances ----------------------
void sub_1400afe10(char* it) { LockNextCallable<0x118, 0x11c>(it); }
void sub_1400b06c0(char* it) { LockNextCallable<0x114, 0x118>(it); }
void sub_1400b0f70(char* it) { LockNextCallable<0x118, 0x11c>(it); }

// ---- 0x1400b1820: ~auto_buffer<void_shared_ptr_variant, store_n_objects<10>> -
// layout: +0 inline storage, +0xf0 capacity, +0xf8 buffer, +0x100 size.
void sub_1400b1820(char* ab) {
    u64 n = F<u64>(ab, 0x100);
    char* buf = F<char*>(ab, 0xf8);
    if (n != 0) {
        VariantDestroyBack(buf, n);
        buf = F<char*>(ab, 0xf8);
    }
    u64 cap = F<u64>(ab, 0xf0);
    if (cap > 10) sub_140af1ff0(buf, cap * 0x18);
}

// ---- grouped_list::erase(key, it) instances --------------------------------
char* sub_1400b1920(char* gl, const char* key, char** it) { return GroupedListErase<sub_1400d2a40>(gl, key, it); }
char* sub_1400b2210(char* gl, const char* key, char** it) { return GroupedListErase<sub_1400d0670>(gl, key, it); }
char* sub_1400b2f90(char* gl, const char* key, char** it) { return GroupedListErase<sub_1400cc680>(gl, key, it); }
char* sub_1400b3890(char* gl, const char* key, char** it) { return GroupedListErase<sub_1400d1c80>(gl, key, it); }

// ---- make_shared<invocation_state>(other, connections) instances -----------
void** sub_1400b1ea0(void** r, char* other, char* conns) {
    return MakeSharedInvocationState<0x140bce530, true, 0x140bce578, sub_1400d4bb0, sub_140b6f360, sub_140b7077a>(
        r, other, conns);
}
void** sub_1400b2790(void** r, char* other, char* conns) {
    return MakeSharedInvocationState<0x140d086d0, false, 0x140d084f0, sub_1400d34c0, sub_140b6e0e0, sub_140b6f8d4>(
        r, other, conns);
}
void** sub_1400b3510(void** r, char* other, char* conns) {
    return MakeSharedInvocationState<0x140d08520, false, 0x140d08340, sub_1400d3190, sub_140b6e138, sub_140b6f6a3>(
        r, other, conns);
}
void** sub_1400b3e10(void** r, char* other, char* conns) {
    return MakeSharedInvocationState<0x140d085f0, false, 0x140d08410, sub_1400d33b0, sub_140b6e190, sub_140b6f819>(
        r, other, conns);
}

// ---- make_shared<connection_body<...>>(slot, mutex) instances --------------
void** sub_1400b2b10(void** r, char* slot, void** mutex) {
    return MakeSharedConnectionBody<0x140bce460, 0x140bce4f0, 0x140bce4a8, sub_140003e80>(r, slot, mutex);
}
void** sub_1400b2d50(void** r, char* slot, void** mutex) {
    return MakeSharedConnectionBody<0x140bce390, 0x140bce420, 0x140bce3d8, sub_1400040b0>(r, slot, mutex);
}

// ---- 0x1400b4190: boost::shared_ptr<T>::shared_ptr(T* p) -------------------
// T is a 1-byte object (checked_delete -> operator delete(p, 1)).
void* sub_1400b4190(void** self, void* p) {
    self[0] = p;
    self[1] = nullptr;
    struct PnGuard {
        void** self;
        ~PnGuard() {
            if (self != nullptr && self[1] != nullptr) sub_140001a90(self[1]);
        }
    } pg{self};
    char* pi;
    try {
        pi = static_cast<char*>(sub_140af2030(0x18));
    } catch (...) {
        sub_140af1ff0(p, 1);
        throw;
    }
    F<void*>(pi, 0x10) = p;
    F<u64>(pi, 8) = 0x100000001ull;
    F<const void*>(pi, 0) = GB_GP(char, 0x140bce348);
    self[1] = pi;
    pg.self = nullptr;
    return pi;
}

// ---- 0x1400b4220: std::allocator<T*>::allocate(n) --------------------------
void* sub_1400b4220(u64 n) {
    if ((n >> 60) != 0) {
        if ((n >> 61) != 0) sub_140b99880();
        sub_140b99840();
    }
    return sub_140af2030(n << 3);
}

// ---- 0x1400b4260: grouped_list copy constructor ----------------------------
void sub_1400b4260(char* self, char* other) {
    char* begin;
    {
        ListNodesGuard lng{self, sub_140b6e030, true};
        GroupedListCopyList(self, other);
        begin = GroupedListCopyMap(self, other, sub_1400d3900);
        lng.armed = false;
    }
    GroupedListFixup(self, other, begin);
}

}  // namespace gt::world

GB_HOOK(0x1400ada30, gt::world::sub_1400ada30)
GB_HOOK(0x1400adbe0, gt::world::sub_1400adbe0)
GB_HOOK(0x1400add90, gt::world::sub_1400add90)
GB_HOOK(0x1400adf40, gt::world::sub_1400adf40)
GB_HOOK(0x1400ae0f0, gt::world::sub_1400ae0f0)
GB_HOOK(0x1400ae2a0, gt::world::sub_1400ae2a0)
GB_HOOK(0x1400ae450, gt::world::sub_1400ae450)
GB_HOOK(0x1400ae600, gt::world::sub_1400ae600)
GB_HOOK(0x1400ae7b0, gt::world::sub_1400ae7b0)
GB_HOOK(0x1400ae960, gt::world::sub_1400ae960)
GB_HOOK(0x1400aeb10, gt::world::sub_1400aeb10)
GB_HOOK(0x1400aecc0, gt::world::sub_1400aecc0)
GB_HOOK(0x1400aee70, gt::world::sub_1400aee70)
GB_HOOK(0x1400af020, gt::world::sub_1400af020)
GB_HOOK(0x1400af1d0, gt::world::sub_1400af1d0)
GB_HOOK(0x1400af530, gt::world::sub_1400af530)
GB_HOOK(0x1400af6e0, gt::world::sub_1400af6e0)
GB_HOOK(0x1400af890, gt::world::sub_1400af890)
GB_HOOK(0x1400afa40, gt::world::sub_1400afa40)
GB_HOOK(0x1400afbf0, gt::world::sub_1400afbf0)
GB_HOOK(0x1400afda0, gt::world::sub_1400afda0)
GB_HOOK(0x1400afe10, gt::world::sub_1400afe10)
GB_HOOK(0x1400b06c0, gt::world::sub_1400b06c0)
GB_HOOK(0x1400b0f70, gt::world::sub_1400b0f70)
GB_HOOK(0x1400b1820, gt::world::sub_1400b1820)
GB_HOOK(0x1400b1920, gt::world::sub_1400b1920)
GB_HOOK(0x1400b1ea0, gt::world::sub_1400b1ea0)
GB_HOOK(0x1400b2210, gt::world::sub_1400b2210)
GB_HOOK(0x1400b2790, gt::world::sub_1400b2790)
GB_HOOK(0x1400b2b10, gt::world::sub_1400b2b10)
GB_HOOK(0x1400b2d50, gt::world::sub_1400b2d50)
GB_HOOK(0x1400b2f90, gt::world::sub_1400b2f90)
GB_HOOK(0x1400b3510, gt::world::sub_1400b3510)
GB_HOOK(0x1400b3890, gt::world::sub_1400b3890)
GB_HOOK(0x1400b3e10, gt::world::sub_1400b3e10)
GB_HOOK(0x1400b4190, gt::world::sub_1400b4190)
GB_HOOK(0x1400b4220, gt::world::sub_1400b4220)
GB_HOOK(0x1400b4260, gt::world::sub_1400b4260)
