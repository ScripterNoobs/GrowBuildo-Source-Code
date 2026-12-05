// Batch gt-0094 (index 93): gt-app functions 0x140181a40..0x140183449,
// translated from rebuild-asm/text/chunks/140181a40.asm and out/cache/text.dis
// with the ida-full Hex-Rays output as a guide.
//
// The three functions are instances of boost::signals2
// slot_call_iterator_t<...>::lock_next_callable() (boost >= 1.8x form: one
// garbage_collecting_lock per visited connection body).  They are identical
// except for the size of the cached boost::function in slot_call_iterator_cache,
// which moves the trailing members:
//
//   VA            connected_slot_count  disconnected_slot_count  m_active_slot
//   0x140181a40   +0x120                +0x124                   +0x128
//   0x1401822f0   +0x130                +0x134                   +0x138
//   0x140182ba0   +0x118                +0x11c                   +0x120
//
// Iterator: {iter @0, end @8, cache @0x10, callable_iter @0x18}; list node
// value (shared_ptr<connection_body>) px @+0x10.  Cache: tracked_ptrs
// auto_buffer<void_shared_ptr_variant, store_n_objects<10>> (storage +0x8,
// capacity +0xf8, buffer +0x100, size +0x108).  connection_body: vtable
// +0x18 lock(), +0x20 unlock(); _weak_blocker pn +0x10; _connected +0x18;
// m_slot_refcount +0x1c; slot (tracked_objects vector begin/end) +0x20.
//
// Same structure as the already converted instance 0x1400b73d0
// (src/gt/world/gt-0044.cpp); the helpers are duplicated here (that file keeps
// them in an anonymous namespace).  Landing pads (0x140182261..0x1401822e7):
// partially reserved buffer -> variant dtors + auto_buffer::deallocate
// (0x1400b83f0); locked object -> 0x140088500; foreign lock temporary ->
// deleting dtor; garbage_collecting_lock -> 0x140001bd0; lock() throwing ->
// auto_buffer dtor 0x140b6df20 when buffer != 0.  Reproduced with unwind-only
// guards.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void* sub_140af2030(std::uint64_t size);                         // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
void sub_140001a90(void* count);                                 // sp_counted_base::release
void sub_1400014a0(void* count);                                 // sp_counted_base::destroy (default)
[[noreturn]] void sub_140b99880();                               // throw bad_array_new_length
[[noreturn]] void sub_140b99840();                               // throw bad_alloc
void sub_1400888e0(void* body, void* lock);                      // connection_body::dec_slot_refcount
void sub_140077da0(void* lock, void* body);                      // garbage_collecting_lock ctor
void sub_140001bd0(void* lock);                                  // garbage_collecting_lock dtor
void sub_140b6df20(void* buf);                                   // auto_buffer<shared_ptr<void>,10> dtor
void sub_1400bd3b0(void* buffer, std::uint64_t n, std::uint64_t n2);  // auto_buffer destroy_back_n
void sub_140088500(void* variant);                               // void_shared_ptr_variant dtor
void sub_1400b83f0(void* self, void* p, std::uint64_t n);        // auto_buffer deallocate
}

namespace gt::ui {
namespace {

using u64 = std::uint64_t;
using u32 = std::uint32_t;
using i32 = std::int32_t;

template <class T>
inline T& F(const void* base, std::uintptr_t off) {
    return GB_FIELD(T, const_cast<void*>(base), off);
}

inline void AddRef(void* count) {  // lock add dword [count+8], 1
    __atomic_add_fetch(&F<i32>(count, 0x8), 1, __ATOMIC_SEQ_CST);
}

// Inlined boost::detail::sp_counted_base::release() with the devirtualised
// destroy() check against the default implementation 0x1400014a0.
inline void ReleaseInline(void* c) {
    if (__atomic_sub_fetch(&F<i32>(c, 0x8), 1, __ATOMIC_SEQ_CST) != 0) return;
    GB_VCALL(void(void*), c, 0x10)(c);  // dispose()
    if (__atomic_sub_fetch(&F<i32>(c, 0xc), 1, __ATOMIC_SEQ_CST) != 0) return;
    auto destroy = GB_VCALL(void(void*), c, 0x18);
    if (reinterpret_cast<void*>(destroy) == reinterpret_cast<void*>(&sub_1400014a0)) {
        GB_VCALL(void(void*), c, 0x8)(c);  // deleting destructor
    } else {
        destroy(c);
    }
}

// The original's "which == which >> 31" test (cdq; cmp): alternative 0 or
// its backup encoding.
inline bool WhichIsFirst(i32 w) { return w == (w >> 31); }
inline i32 WhichNorm(i32 w) { return w ^ (w >> 31); }

// garbage_collecting_lock<connection_body_base> (0xC0 bytes):
// auto_buffer<shared_ptr<void>, store_n_objects<10>> + unique_lock (mutex ref).
struct GcLock {
    std::uint8_t storage[0xa0];  // +0x00
    u64 capacity;                // +0xa0
    void* buffer;                // +0xa8
    u64 size;                    // +0xb0
    void* mutex;                 // +0xb8
};
static_assert(offsetof(GcLock, capacity) == 0xa0);
static_assert(offsetof(GcLock, mutex) == 0xb8);

// void_shared_ptr_variant (24 bytes): which, storage
struct LockedVariant {
    i32 which;  // +0x00
    i32 pad;
    void* a;    // +0x08 px / foreign impl
    void* b;    // +0x10 pn
};
static_assert(sizeof(LockedVariant) == 0x18);

struct LockDtorOnUnwind {
    GcLock* lock;
    bool armed = true;
    ~LockDtorOnUnwind() {
        if (armed) sub_140001bd0(lock);
    }
};
struct VariantDtorOnUnwind {
    LockedVariant* v;
    bool armed = false;
    ~VariantDtorOnUnwind() {
        if (armed) sub_140088500(v);
    }
};
// lock() of the freshly built garbage_collecting_lock threw: pad 0x1401822cf.
struct LockCtorOnUnwind {
    GcLock* lock;
    bool armed = true;
    ~LockCtorOnUnwind() {
        if (armed && lock->buffer != nullptr) sub_140b6df20(lock);
    }
};
struct ForeignTmpOnUnwind {
    void** p;
    bool armed = true;
    ~ForeignTmpOnUnwind() {
        if (armed && *p != nullptr) GB_VCALL(void(void*), *p, 0x8)(*p);
    }
};
struct ReserveOnUnwind {
    void* inline_storage;
    char* new_buf;
    char** dst;
    u64 new_cap;
    bool armed = true;
    ~ReserveOnUnwind() {
        if (!armed) return;
        for (char* p = new_buf; p != *dst; p += 0x18) sub_140088500(p);
        sub_1400b83f0(inline_storage, new_buf, new_cap);
    }
};

// Copy-construct a void_shared_ptr_variant element into dst; returns the
// normalised which stored.
inline void VariantCopyTo(char* dst, i32 which, void* a, void* b) {
    i32 w;
    if (WhichIsFirst(which)) {
        F<void*>(dst, 0x8) = a;
        F<void*>(dst, 0x10) = b;
        w = 0;
        if (b != nullptr) {
            AddRef(b);
            w = WhichNorm(which);
        }
    } else {
        F<void*>(dst, 0x8) = GB_VCALL(void*(void*), a, 0x10)(a);  // clone()
        w = WhichNorm(which);
    }
    F<i32>(dst, 0x0) = w;
}

inline void VariantDestroyInline(i32 which, void* a, void* b) {
    if (WhichIsFirst(which)) {
        if (b != nullptr) ReleaseInline(b);
    } else if (a != nullptr) {
        GB_VCALL(void(void*), a, 0x8)(a);
    }
}

// cache->set_active_slot(lock, s)
template <u32 kActive>
inline void SetActiveSlot(char* cache, GcLock* lock, void* s) {
    void* active = F<void*>(cache, kActive);
    if (active != nullptr) sub_1400888e0(active, lock);
    F<void*>(cache, kActive) = s;
    if (s != nullptr) F<i32>(s, 0x1c) += 1;
}

// slot_call_iterator_t::lock_next_callable() with the cache member offsets
// of the instance (see the file header).
template <u32 kConnected, u32 kDisconnected, u32 kActive>
inline void LockNextCallableT(void** it) {
    GcLock lock;
    void* iter = it[0];
    if (it[3] == iter) return;
    if (iter == it[1]) goto tail_lock;

    for (;;) {
        {
            char* cache = static_cast<char*>(it[2]);
            u64 n = F<u64>(cache, 0x108);
            if (n != 0) {
                sub_1400bd3b0(F<void*>(cache, 0x100), n, n);
                F<u64>(cache, 0x108) -= n;
                iter = it[0];
            }
        }
        {
            void* mutex = F<void*>(iter, 0x10);
            lock.capacity = 10;
            lock.size = 0;
            lock.buffer = lock.storage;
            lock.mutex = mutex;
            LockCtorOnUnwind ctor_guard{&lock};
            GB_VCALL(void(void*), mutex, 0x18)(mutex);  // lock()
            ctor_guard.armed = false;
        }
        LockDtorOnUnwind lock_guard{&lock};

        char* cache = static_cast<char*>(it[2]);
        char* body = F<char*>(it[0], 0x10);
        char* slot = F<char*>(body, 0x20);
        if (slot != nullptr && F<char*>(slot, 0x0) != F<char*>(slot, 0x8)) {
            char* t = F<char*>(slot, 0x0);
            for (;;) {
                LockedVariant lo;
                VariantDtorOnUnwind lo_guard{&lo};
                i32 w = WhichNorm(F<i32>(t, 0x0));
                if (w == 1) {
                    void* c = F<void*>(t, 0x10);
                    void* px = nullptr;
                    void* pn = nullptr;
                    if (c != nullptr) {
                        i32* use = &F<i32>(c, 0x8);
                        i32 v = *use;
                        for (;;) {
                            if (v == 0) break;
                            if (__atomic_compare_exchange_n(use, &v, v + 1, false, __ATOMIC_SEQ_CST,
                                                            __ATOMIC_SEQ_CST)) {
                                px = F<void*>(t, 0x8);
                                pn = c;
                                break;
                            }
                        }
                    }
                    lo.a = px;
                    lo.b = pn;
                    lo.which = 0;
                } else if (w == 2) {
                    void* impl = F<void*>(t, 0x8);
                    void* tmp;
                    GB_VCALL(void(void**, void*), impl, 0x10)(&tmp, impl);  // lock()
                    ForeignTmpOnUnwind tmp_guard{&tmp};
                    lo.a = GB_VCALL(void*(void*), tmp, 0x10)(tmp);       // clone()
                    lo.which = 1;
                    tmp_guard.armed = false;
                    if (tmp != nullptr) GB_VCALL(void(void*), tmp, 0x8)(tmp);
                } else {
                    lo.which = 0;
                    lo.a = nullptr;
                    lo.b = nullptr;
                }
                lo_guard.armed = true;

                bool expired;
                i32 w2 = WhichNorm(F<i32>(t, 0x0));
                if (w2 != 1 && w2 == 2) {
                    void* impl = F<void*>(t, 0x8);
                    expired = GB_VCALL(bool(void*), impl, 0x18)(impl);
                } else {
                    void* c = F<void*>(t, 0x10);
                    expired = c == nullptr || F<i32>(c, 0x8) == 0;
                }

                if (expired) {
                    if (F<std::uint8_t>(body, 0x18) != 0) {
                        F<std::uint8_t>(body, 0x18) = 0;
                        sub_1400888e0(body, &lock);
                    }
                    lo_guard.armed = false;
                    if (WhichIsFirst(lo.which)) {
                        if (lo.b != nullptr) sub_140001a90(lo.b);
                    } else if (lo.a != nullptr) {
                        GB_VCALL(void(void*), lo.a, 0x8)(lo.a);
                    }
                    break;
                }

                // tracked_ptrs.push_back(lo)
                u64 size = F<u64>(cache, 0x108);
                char* buf;
                if (size != F<u64>(cache, 0xf8)) {
                    buf = F<char*>(cache, 0x100);
                } else if (size < size + 1) {
                    u64 want = size + 1;
                    u64 new_cap = size * 4;
                    if (new_cap < want) new_cap = want;
                    char* nb = cache + 0x8;
                    if (new_cap > 10) {
                        if (new_cap > 0x555555555555555ull) {
                            if (new_cap > 0xaaaaaaaaaaaaaaaull) sub_140b99880();
                            sub_140b99840();
                        }
                        nb = static_cast<char*>(sub_140af2030(new_cap * 0x18));
                    }
                    char* src = F<char*>(cache, 0x100);
                    char* src_end = src + size * 0x18;
                    if (src != src_end) {
                        char* dst = nb;
                        ReserveOnUnwind reserve_guard{cache + 0x8, nb, &dst, new_cap};
                        do {
                            VariantCopyTo(dst, F<i32>(src, 0x0), F<void*>(src, 0x8), F<void*>(src, 0x10));
                            src += 0x18;
                            dst += 0x18;
                        } while (src_end != src);
                        reserve_guard.armed = false;
                        src = F<char*>(cache, 0x100);
                        size = F<u64>(cache, 0x108);
                    }
                    if (src != nullptr) {
                        if (size != 0) {
                            std::uintptr_t p = reinterpret_cast<std::uintptr_t>(src) + (3 * size - 3) * 8;
                            std::uintptr_t stop = reinterpret_cast<std::uintptr_t>(src) - 0x18;
                            if (stop < p) {
                                do {
                                    char* e = reinterpret_cast<char*>(p);
                                    VariantDestroyInline(F<i32>(e, 0x0), F<void*>(e, 0x8), F<void*>(e, 0x10));
                                    p -= 0x18;
                                } while (stop < p);
                                src = F<char*>(cache, 0x100);
                            }
                        }
                        u64 cap = F<u64>(cache, 0xf8);
                        if (cap > 10) sub_140af1ff0(src, cap * 0x18);
                        size = F<u64>(cache, 0x108);
                    }
                    F<char*>(cache, 0x100) = nb;
                    F<u64>(cache, 0xf8) = new_cap;
                    buf = nb;
                } else {
                    buf = F<char*>(cache, 0x100);
                }
                VariantCopyTo(buf + size * 0x18, lo.which, lo.a, lo.b);
                F<u64>(cache, 0x108) = F<u64>(cache, 0x108) + 1;

                lo_guard.armed = false;
                VariantDestroyInline(lo.which, lo.a, lo.b);
                t += 0x18;
                if (F<char*>(F<char*>(body, 0x20), 0x8) == t) break;
            }
            cache = static_cast<char*>(it[2]);
            body = F<char*>(it[0], 0x10);
        }

        if (F<std::uint8_t>(body, 0x18) == 0) {
            F<i32>(cache, kDisconnected) += 1;
        } else {
            void* blocker = F<void*>(body, 0x10);
            F<i32>(cache, kConnected) += 1;
            if (blocker == nullptr || F<i32>(blocker, 0x8) == 0) {
                // set_callable_iter(lock, iter)
                void* cur = it[0];
                it[3] = cur;
                char* c2 = static_cast<char*>(it[2]);
                if (cur == it[1]) {
                    void* active = F<void*>(c2, kActive);
                    if (active != nullptr) sub_1400888e0(active, &lock);
                    F<void*>(c2, kActive) = nullptr;
                } else {
                    SetActiveSlot<kActive>(c2, &lock, F<void*>(cur, 0x10));
                }
                lock_guard.armed = false;
                sub_140001bd0(&lock);
                if (it[0] != it[1]) return;
                goto tail_check;
            }
        }

        // ~garbage_collecting_lock (inlined)
        lock_guard.armed = false;
        GB_VCALL(void(void*), lock.mutex, 0x20)(lock.mutex);  // unlock()
        if (lock.buffer != nullptr) {
            char* b = static_cast<char*>(lock.buffer);
            if (lock.size != 0) {
                std::uintptr_t stop = reinterpret_cast<std::uintptr_t>(b) - 0x10;
                std::uintptr_t p = reinterpret_cast<std::uintptr_t>(b) + (lock.size - 1) * 0x10;
                if (stop < p) {
                    do {
                        void* c = F<void*>(reinterpret_cast<void*>(p), 0x8);
                        if (c != nullptr) ReleaseInline(c);
                        p -= 0x10;
                    } while (stop < p);
                    b = static_cast<char*>(lock.buffer);
                }
            }
            if (lock.capacity > 10) sub_140af1ff0(b, lock.capacity * 0x10);
        }
        iter = F<void*>(it[0], 0x0);
        it[0] = iter;
        if (iter == it[1]) goto tail_check;
    }

tail_check:
    if (it[1] == it[3]) return;
tail_lock: {
    sub_140077da0(&lock, F<void*>(it[3], 0x10));
    LockDtorOnUnwind tail_guard{&lock};
    it[3] = it[1];
    char* cache = static_cast<char*>(it[2]);
    void* active = F<void*>(cache, kActive);
    if (active != nullptr) sub_1400888e0(active, &lock);
    F<void*>(cache, kActive) = nullptr;
    tail_guard.armed = false;
    sub_140001bd0(&lock);
}
}

}  // namespace

// 0x140181a40: lock_next_callable(), cache counts +0x120/+0x124, active +0x128.
void LockNextCallable_140181a40(void** it) { LockNextCallableT<0x120, 0x124, 0x128>(it); }
// 0x1401822f0: lock_next_callable(), cache counts +0x130/+0x134, active +0x138.
void LockNextCallable_1401822f0(void** it) { LockNextCallableT<0x130, 0x134, 0x138>(it); }
// 0x140182ba0: lock_next_callable(), cache counts +0x118/+0x11c, active +0x120.
void LockNextCallable_140182ba0(void** it) { LockNextCallableT<0x118, 0x11c, 0x120>(it); }

}  // namespace gt::ui

GB_HOOK(0x140181a40, gt::ui::LockNextCallable_140181a40)
GB_HOOK(0x1401822f0, gt::ui::LockNextCallable_1401822f0)
GB_HOOK(0x140182ba0, gt::ui::LockNextCallable_140182ba0)
