// Batch gt-0092 (work/batches.json index 91): gt-app functions
// 0x140175ed0..0x14017e310 ("menus / HUD / GUI components"), translated from
// the original disassembly (out/cache/text.dis, rebuild-asm/text/chunks/
// 140175ed0.asm) with the ida-full Hex-Rays output as a guide.
//
//   0x140175ed0  std::function invoker (string key, bool flag): look the key
//                up in the map at singleton+0x818 (0x1405d4200); flag set ->
//                virtual +0x38 on the held object; otherwise destroy the held
//                object and erase the map node (node 0x48, count +0x840).
//   0x140176080  builds a 0x68-byte parameter block (two strings, flags,
//                std::function) and forwards it to 0x1407926c0 (hidden
//                result pointer); destroyed by 0x14000dda0 on unwind.
//   0x1401764c0 .. 0x1401767f0  small std::function invokers ("ConsoleGrab"
//                lookup, "pos2d" setters, entity calls).
//   0x1401767b0  screen size > 1023 and 0x1405c3b10() <= 273 predicate.
//   0x140176810  deque<Event(0x88)>::push_back at singleton+0x7b8 (same Event
//                as gt-0019 0x140061bf0).
//   0x1401769f0  std::vector<E(0x48)>::_M_realloc_append(E&&); E = {string,
//                string, u8 +0x40, u32 +0x44}.
//   0x1401771f0  lambda: calls 0x14075d7d0 with two std::function arguments,
//                then a shared_ptr-protected call of 0x1406a0ab0.
//   0x140177520 / 0x1401775a0  lazily created singleton (0x115f0 bytes,
//                pointer slot 0x140d04b70) field getters.
//   0x140177610  VariantDB GetVarWithDefault(key, float) -> float.
//   0x1401776d0 .. 0x14017d660  12 instances of boost::signals2
//                slot_call_iterator_t::lock_next_callable() (same template as
//                gt-0043 0x1400afe10; counters / active slot at instance
//                specific cache offsets).
//   0x14017df10  boost::function invoker of bind_t<R, mf0<R,T>, value<T*>>.
//   0x14017df30  lambda: std::vector<std::string>::clear() at +0xb28.
//   0x14017dfa0 .. 0x14017e130  boost functor_manager<...>::manage for
//                NativeConnectMenu::Init lambdas / bind_t (typeinfo 0x140be5f50..80).
//   0x14017e1c0  lambda -> 0x14015bfc0.
//   0x14017e210  std::_Deque_iterator<T(32 bytes), 16/node>::operator+=.
//   0x14017e280  char_traits compare + clamped length difference (_S_compare).
//   0x14017e2e0  __copy_move_backward for chars (memmove).
//   0x14017e310  std::move_backward(T*, T*, deque<T(0x38), 9/node>::iterator).
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);  // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);          // operator new(size_t)
[[noreturn]] void sub_140b99880();                // std::__throw_bad_array_new_length
[[noreturn]] void sub_140b99840();                // std::__throw_bad_alloc
[[noreturn]] void sub_140b99a30(const char* what);  // std::__throw_length_error
void* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
void sub_140ad2440(void* dst, const void* src);   // string::_M_assign
void sub_140acf650(void* str);                    // string::_M_dispose
void sub_1400883a0(void* str, const char* src, std::uint64_t len);  // string::_M_construct<true>
void* sub_140aec890(void* node, void* header);    // _Rb_tree_rebalance_for_erase
std::uint8_t sub_140a847f0(const void* ti, const void* other);  // type_info::operator==
// boost::signals2 helpers (see gt-0043)
void sub_140001a90(void* pi);                     // sp_counted_base::release()
void sub_140001bd0(void* lock);                   // ~garbage_collecting_lock
void sub_140077da0(void* lock, void* body);       // garbage_collecting_lock(connection_body_base&)
void sub_1400888e0(void* body, void* lock);       // connection_body_base::dec_slot_refcount
void sub_140088500(void* var);                    // ~void_shared_ptr_variant
void sub_1400b83f0(void* ab, void* buf, std::uint64_t cap);  // auto_buffer::deallocate
void sub_1400bd3b0(void* buf, std::uint64_t n, std::uint64_t m);  // auto_buffer destroy_back_n
void sub_140b6df20(void* ab);                     // ~auto_buffer<shared_ptr<void>,10>
// original code
void* sub_140008d50();                            // app/game singleton
void* sub_1405d4200(void* map, const char* key, std::uint64_t len);  // map<string,...>::find
void sub_140305160(const char* msg);
void sub_1405cd950(void* obj);
void sub_14030a6a0(void* out_str);                // returns std::string (hidden pointer)
void* sub_14030d300();
void* sub_1407926c0(void* result, void* a3, void* params);
void sub_14000dda0(void* params);                 // ~params (0x68 bytes)
void sub_14014b570(void* a1, void* a2);
std::uint64_t sub_1405e9310(void* a1, void* key);
void sub_1405faaa0(void* out, void* a2);
void sub_1405eea60(void* obj, void* name, void* value, std::int32_t a4, std::int32_t a5, std::int32_t a6);
void sub_1405ee820(void* obj, std::uint32_t a2, std::uint32_t a3, std::uint32_t a4, float a5, std::int32_t a6);
void sub_1405f3410(void* obj, std::uint32_t a2, std::uint32_t a3, std::uint32_t a4);
std::int32_t sub_1405c3b10();
std::uint8_t sub_1407e3840(void* a1, void* a2);
void sub_1405c18f0(void* deque, void* event);     // deque<Event>::_M_push_back_aux
void sub_140b6d480(void* event);                  // ~Event
void sub_1400111d0(void* self);                   // singleton ctor (0x115f0 bytes)
char* sub_1405cf700(void* db, void* key, void* def);  // VariantDB::GetVarWithDefault
void sub_140088ca0(void* sig, void* variant);     // onChanged signal call
void sub_140622750(void* variant);                // Variant::~Variant
std::uint32_t sub_14075d7d0(void* a1, void* a2, void* a3, std::uint32_t a4, void* f5, void* f6);
void sub_1406a0ab0(void* obj);
void sub_1400057b0(void* ctrl);                   // _Sp_counted_base::_M_release
std::uint64_t sub_14015bfc0(void* a1, void* a2, void* a3, void* a4, std::uint32_t a5);
}

namespace gt::ui {

namespace {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using i32 = std::int32_t;
using u32 = std::uint32_t;
using i64 = std::int64_t;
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
//   size +0x108), counters at kConnOff/kDiscOff, kSlotOff active slot.
template <u32 kConnOff, u32 kDiscOff, u32 kSlotOff>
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
                        void* old = F<void*>(c2, kSlotOff);
                        if (old != nullptr) sub_1400888e0(old, &lock);
                        F<void*>(c2, kSlotOff) = nullptr;
                    } else {
                        char* c2 = F<char*>(it, 0x10);
                        char* nb = F<char*>(cur, 0x10);
                        void* old = F<void*>(c2, kSlotOff);
                        if (old != nullptr) sub_1400888e0(old, &lock);
                        F<char*>(c2, kSlotOff) = nb;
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
        void* old = F<void*>(c2, kSlotOff);
        if (old != nullptr) sub_1400888e0(old, &lock);
        F<void*>(c2, kSlotOff) = nullptr;
        lg.state = 0;
    }
    sub_140001bd0(&lock);
}

// ---------------------------------------------------------------------------
// Local layouts (opaque original objects are accessed by offset).

// std::__cxx11::string (libstdc++ layout).
struct RawString {
    char* p;           // +0x00
    u64 n;             // +0x08
    union {
        char buf[16];  // +0x10
        u64 cap;
    };
};
static_assert(offsetof(RawString, n) == 0x08);
static_assert(offsetof(RawString, buf) == 0x10);
static_assert(sizeof(RawString) == 0x20);

inline void DisposeInline(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// std::function (libstdc++): _Any_data, _M_manager, _M_invoker.
using Manager = bool (*)(void*, const void*, int);
struct RawFunction {
    u64 storage[2];   // +0x00
    Manager manager;  // +0x10
    void* invoker;    // +0x18
};
static_assert(offsetof(RawFunction, manager) == 0x10);
static_assert(sizeof(RawFunction) == 0x20);

inline void FunctionDestroy(RawFunction* f) {
    if (f->manager != nullptr) f->manager(f, f, 3);
}

// Parameter block of 0x140176080 (destructor 0x14000dda0).
struct Params68 {
    u32 v0;           // +0x00 (2)
    u8 v4;            // +0x04 (1)
    u8 v5;            // +0x05
    u8 v6;            // +0x06
    u8 v7;            // +0x07 (0)
    RawString s1;     // +0x08
    RawString s2;     // +0x28
    RawFunction fn;   // +0x48
};
static_assert(offsetof(Params68, v5) == 0x05);
static_assert(offsetof(Params68, v6) == 0x06);
static_assert(offsetof(Params68, s1) == 0x08);
static_assert(offsetof(Params68, s2) == 0x28);
static_assert(offsetof(Params68, fn) == 0x48);
static_assert(sizeof(Params68) == 0x68);

// Event of the deque at singleton+0x7b8 (element 0x88; see gt-0019).
struct Event {
    i32 type;          // +0x00
    i32 value_4;       // +0x04
    u8 value_8[16];    // +0x08
    u32 value_18;      // +0x18 (copied with movss)
    u32 pad_1c;        // +0x1c (not copied)
    RawString text_20; // +0x20
    i32 value_40;      // +0x40
    u8 value_44;       // +0x44
    u8 pad_45[3];
    RawString text_48; // +0x48
    RawString text_68; // +0x68
};
static_assert(offsetof(Event, value_18) == 0x18);
static_assert(offsetof(Event, text_20) == 0x20);
static_assert(offsetof(Event, value_40) == 0x40);
static_assert(offsetof(Event, value_44) == 0x44);
static_assert(offsetof(Event, text_48) == 0x48);
static_assert(offsetof(Event, text_68) == 0x68);
static_assert(sizeof(Event) == 0x88);

// Element of the vector reallocated by 0x1401769f0.
struct Elem48 {
    RawString s0;  // +0x00
    RawString s1;  // +0x20
    u8 b40;        // +0x40
    u8 pad_41[3];
    u32 v44;       // +0x44
};
static_assert(offsetof(Elem48, s1) == 0x20);
static_assert(offsetof(Elem48, b40) == 0x40);
static_assert(offsetof(Elem48, v44) == 0x44);
static_assert(sizeof(Elem48) == 0x48);

struct RawVector48 {
    Elem48* begin;    // +0x00
    Elem48* end;      // +0x08
    Elem48* cap_end;  // +0x10
};

// std::_Deque_iterator<T>.
struct DequeIt {
    char* cur;     // +0x00
    char* first;   // +0x08
    char* last;    // +0x10
    char** node;   // +0x18
};
static_assert(offsetof(DequeIt, node) == 0x18);
static_assert(sizeof(DequeIt) == 0x20);

// string move-construct as inlined (source reset only when kResetSource).
template <bool kResetSource>
inline void StringMoveConstruct(RawString* d, RawString* s) {
    d->p = d->buf;
    if (s->p == s->buf) {
        std::memcpy(d->buf, s->buf, static_cast<u32>(s->n + 1));
    } else {
        d->p = s->p;
        d->cap = s->cap;
    }
    d->n = s->n;
    if (kResetSource) {
        s->p = s->buf;
        s->buf[0] = 0;
        s->n = 0;
    }
}

// string move-assign (basic_string::operator=(basic_string&&)) as inlined.
inline void StringMoveAssign(RawString* d, RawString* s) {
    if (s->p == s->buf) {
        u64 n = s->n;
        if (n != 0) {
            if (n == 1) {
                d->p[0] = s->buf[0];
            } else {
                std::memcpy(d->p, s->buf, static_cast<u32>(n));
            }
        }
        d->p[n] = 0;
        d->n = n;
    } else {
        char* data = nullptr;
        u64 cap = 0;
        if (d->p != d->buf) {
            data = d->p;
            cap = d->cap;
        }
        d->p = s->p;
        d->n = s->n;
        d->cap = s->cap;
        if (data != nullptr) {
            s->p = data;
            s->cap = cap;
        } else {
            s->p = s->buf;
        }
    }
    s->p[0] = 0;
    s->n = 0;
}

// string(const string&) as inlined (_M_construct<true>, copies len + 1).
inline void StringCopyConstructInline(RawString* d, const char* src, u64 len) {
    d->p = d->buf;
    u64 l = len;
    char* p = d->buf;
    if (l > 0xf) {
        p = static_cast<char*>(sub_140ad2550(d, &l, 0));
        d->p = p;
        d->cap = l;
        if (l != 0) {
            if (l + 1 == 0) {
                d->n = ~u64{0};
                return;
            }
            std::memcpy(p, src, l + 1);
            d->n = l;
            return;
        }
        p[0] = src[0];
        d->n = l;
        return;
    }
    if (l != 0) {
        std::memcpy(p, src, l + 1);
    } else {
        p[0] = src[0];
    }
    d->n = l;
}

inline u32 SingletonSelector() {
    char* s = static_cast<char*>(sub_140008d50());
    if (F<u8>(s, 0x1e4) != 0) return F<u32>(static_cast<char*>(sub_140008d50()), 0x1cc);
    return F<u32>(static_cast<char*>(sub_140008d50()), 0x1d4);
}

// Lazily created singleton (pointer slot at 0x140d04b70).
inline char* SingletonGet() {
    char* inst = *GB_G(char**, 0x140d04b70);
    if (inst != nullptr) return inst;
    inst = static_cast<char*>(sub_140af2030(0x115f0));
    try {
        sub_1400111d0(inst);
    } catch (...) {
        sub_140af1ff0(inst, 0x115f0);
        throw;
    }
    *GB_G(char**, 0x140d04b70) = inst;
    return inst;
}

// boost::detail::function::functor_manager<F>::manage (op 0 clone, 1 move,
// 2 destroy (trivial), 3 check_functor_type, 4/other get_functor_type).
template <u64 kTypeInfo, u32 kWords>
inline void BoostManage(u64* in, u64* out, u32 op) {
    if (op != 4) {
        if (op <= 1) {
            for (u32 i = 0; i < kWords; ++i) out[i] = in[i];
            return;
        }
        if (op == 2) return;
        if (op == 3) {
            u8 eq = sub_140a847f0(reinterpret_cast<const void*>(out[0]), GB_GP(char, kTypeInfo));
            out[0] = eq != 0 ? reinterpret_cast<u64>(in) : 0;
            return;
        }
    }
    out[0] = reinterpret_cast<u64>(GB_GP(char, kTypeInfo));
    F<u16>(out, 8) = 0;
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x140175ed0: std::function invoker (const std::string& key, const bool& flag).
void sub_140175ed0(void* /*functor*/, RawString* key, const u8* flag) {
    u8 f = *flag;
    char* app = static_cast<char*>(sub_140008d50());
    char* it = static_cast<char*>(sub_1405d4200(app + 0x818, key->p, key->n));
    char* header = app + 0x820;
    if (it == header) return;
    char* holder = F<char*>(it, 0x40);
    if (f != 0) {
        void* obj = F<void*>(holder, 0);
        GB_VCALL(void(void*), obj, 0x38)(obj);
        return;
    }
    if (holder != nullptr) {
        if (F<i32>(holder, 8) != 1) {
            sub_140305160(GB_GP(const char, 0x140be32b7));
        } else {
            void* obj = F<void*>(holder, 0);
            if (obj != nullptr) {
                auto dtor = GB_VCALL(void(void*), obj, 0x08);
                if (reinterpret_cast<const void*>(dtor) == GB_GP(char, 0x1405cd9e0)) {
                    sub_1405cd950(obj);
                    sub_140af1ff0(obj, 0x78);
                } else if (reinterpret_cast<const void*>(dtor) == GB_GP(char, 0x1405cda10)) {
                    F<char*>(obj, 0) = GB_G(char*, 0x140d07e20) + 0x10;
                    sub_1405cd950(obj);
                    sub_140af1ff0(obj, 0x88);
                } else {
                    dtor(obj);
                }
            }
        }
        sub_140af1ff0(holder, 0x10);
    }
    char* node = static_cast<char*>(sub_140aec890(it, header));
    char* kp = F<char*>(node, 0x20);
    if (kp != node + 0x30) sub_140af1ff0(kp, F<u64>(node, 0x30) + 1);
    sub_140af1ff0(node, 0x48);
    F<u64>(app, 0x840) -= 1;
}

// ---------------------------------------------------------------------------
// 0x140176080: build the parameter block and forward it to 0x1407926c0.
void* sub_140176080(void* result, void** ctx, void* a3) {
    Params68 p;
    F<u64>(&p, 0) = 0x100000002ull;
    p.s1.p = p.s1.buf;
    p.s1.buf[0] = 0;
    p.s1.n = 0;
    p.s2.p = p.s2.buf;
    p.s2.buf[0] = 0;
    p.s2.n = 0;
    p.fn.storage[0] = 0;
    p.fn.storage[1] = 0;
    p.fn.manager = nullptr;
    p.fn.invoker = nullptr;
    try {
        RawString tmp;
        sub_14030a6a0(&tmp);
        StringMoveAssign(&p.s1, &tmp);
        DisposeInline(&tmp);
        sub_140ad2440(&p.s2, static_cast<char*>(*ctx) + 0x32c0);
        p.v6 = F<u8>(*ctx, 0x970);
        char* g = static_cast<char*>(sub_14030d300());
        p.v5 = F<u8>(g, 0x90);
        RawFunction old;
        old.storage[0] = p.fn.storage[0];
        old.storage[1] = p.fn.storage[1];
        old.manager = p.fn.manager;
        old.invoker = p.fn.invoker;
        p.fn.storage[0] = 0;
        p.fn.storage[1] = 0;
        p.fn.manager = GB_G(Manager, 0x140be5d98);
        p.fn.invoker = GB_GP(char, 0x1401752f0);
        if (old.manager != nullptr) old.manager(&old, &old, 3);
        sub_1407926c0(result, a3, &p);
    } catch (...) {
        sub_14000dda0(&p);
        throw;
    }
    FunctionDestroy(&p.fn);
    DisposeInline(&p.s2);
    DisposeInline(&p.s1);
    return result;
}

// 0x1401764c0
void sub_1401764c0(void** functor, void* a2) { sub_14014b570(*functor, a2); }

// 0x1401764d0: "ConsoleGrab" -> object at +0xa90, otherwise entity lookup.
u64 sub_1401764d0(void** functor, void* /*a2*/, RawString* name) {
    if (name->n == 0xb && F<u64>(name->p, 0) == 0x47656c6f736e6f43ull && F<u32>(name->p, 7) == 0x62617247u) {
        return F<u64>(functor[0], 0xa90);
    }
    char* o = *static_cast<char**>(functor[1]);
    if (o != nullptr) {
        void* e = F<void*>(o, 0x260);
        if (e != nullptr) return sub_1405e9310(e, name);
    }
    return 0;
}

// 0x140176530: returns the 8-byte "pos2d" vector of the entity.
u64 sub_140176530(void* /*functor*/, void** a2) {
    u64 v[2];
    sub_1405faaa0(v, *a2);
    return v[0];
}

// 0x140176550: flag = 1, *out = value, then 0x1405eea60(obj, copy of name, ...).
void sub_140176550(void** functor, void** obj, RawString* name, u64* value, i32* a5, i32* a6, i32* a7) {
    void* o = *obj;
    u64* out = static_cast<u64*>(functor[1]);
    u64 v = *value;
    i32 c = *a7;
    i32 b = *a6;
    u8* flag = static_cast<u8*>(functor[0]);
    const char* src = name->p;
    i32 a = *a5;
    u64 len = name->n;
    *flag = 1;
    *out = v;
    u64 local = v;
    RawString s;
    StringCopyConstructInline(&s, src, len);
    try {
        sub_1405eea60(o, &s, &local, a, b, c);
    } catch (...) {
        sub_140acf650(&s);
        throw;
    }
    DisposeInline(&s);
}

// 0x140176680: flag = 1, out->y (+8) = pos.y, then 0x1405eea60(obj, "pos2d", &pos, ...).
void sub_140176680(void** functor, void** obj, const u64* pos, i32* a4, i32* a5, i32* a6) {
    u64 xy = *pos;
    u8* flag = static_cast<u8*>(functor[0]);
    char* out = static_cast<char*>(functor[1]);
    i32 a = *a4;
    void* o = *obj;
    i32 c = *a6;
    i32 b = *a5;
    *flag = 1;
    float y;
    std::memcpy(&y, reinterpret_cast<const char*>(&xy) + 4, 4);
    F<float>(out, 8) = y;
    u64 local = xy;
    RawString s;
    s.p = s.buf;
    std::memcpy(s.buf, "pos2d", 6);
    s.n = 5;
    try {
        sub_1405eea60(o, &s, &local, a, b, c);
    } catch (...) {
        sub_140acf650(&s);
        throw;
    }
    DisposeInline(&s);
}

// 0x140176740
void sub_140176740(void* /*functor*/, void** obj, const u8* a3, const u32* a4, const u32* a5, const float* a6,
                   const i32* a7) {
    sub_1405ee820(*obj, *a3, *a4, *a5, *a6, *a7);
}

// 0x140176780
void sub_140176780(void* /*functor*/, void** obj, const u8* a3, const u32* a4, const u32* a5) {
    sub_1405f3410(*obj, *a3, *a4, *a5);
}

// 0x1401767b0
u64 sub_1401767b0() {
    if (*GB_G(i32*, 0x140d099a0) > 0x3ff || *GB_G(i32*, 0x140d099b0) > 0x3ff) {
        return sub_1405c3b10() <= 0x111 ? 1 : 0;
    }
    return 0;
}

// 0x1401767f0 (rdx is passed through unchanged)
u64 sub_1401767f0(void** functor, void* a2) { return sub_1407e3840(*functor, a2); }

// 0x140176810: deque<Event>::push_back(Event{id}) at singleton+0x7b8.
void sub_140176810(void* /*functor*/, const i32* id) {
    Event local;
    // Only type and the three strings are initialised; the other fields are
    // copied from uninitialised stack like in the original.
    asm("" : "=m"(local.value_4), "=m"(local.value_8), "=m"(local.value_18), "=m"(local.value_40),
             "=m"(local.value_44));
    local.text_20.p = local.text_20.buf;
    local.text_20.buf[0] = 0;
    local.text_20.n = 0;
    local.text_48.p = local.text_48.buf;
    local.text_48.buf[0] = 0;
    local.text_48.n = 0;
    local.text_68.p = local.text_68.buf;
    local.text_68.buf[0] = 0;
    local.text_68.n = 0;
    local.type = *id;
    try {
        char* app = static_cast<char*>(sub_140008d50());
        Event* cur = F<Event*>(app, 0x7e8);
        if (reinterpret_cast<char*>(cur) == F<char*>(app, 0x7f8) - 0x88) {
            sub_1405c18f0(app + 0x7b8, &local);
        } else {
            F<u64>(cur, 0) = F<u64>(&local, 0);
            cur->text_20.p = cur->text_20.buf;
            std::memcpy(cur->value_8, local.value_8, 16);
            cur->value_18 = local.value_18;
            sub_1400883a0(&cur->text_20, local.text_20.p, local.text_20.n);
            try {
                cur->value_40 = local.value_40;
                cur->value_44 = local.value_44;
                cur->text_48.p = cur->text_48.buf;
                sub_1400883a0(&cur->text_48, local.text_48.p, local.text_48.n);
                try {
                    cur->text_68.p = cur->text_68.buf;
                    sub_1400883a0(&cur->text_68, local.text_68.p, local.text_68.n);
                } catch (...) {
                    sub_140acf650(&cur->text_48);
                    throw;
                }
            } catch (...) {
                sub_140acf650(&cur->text_20);
                throw;
            }
            F<char*>(app, 0x7e8) += 0x88;
        }
    } catch (...) {
        sub_140b6d480(&local);
        throw;
    }
    DisposeInline(&local.text_68);
    DisposeInline(&local.text_48);
    DisposeInline(&local.text_20);
}

// 0x1401769f0: std::vector<Elem48>::_M_realloc_append(Elem48&&).
void sub_1401769f0(RawVector48* v, Elem48* x) {
    Elem48* ob = v->begin;
    Elem48* oe = v->end;
    i64 bytes = reinterpret_cast<char*>(oe) - reinterpret_cast<char*>(ob);
    u64 n = static_cast<u64>(bytes >> 3) * 0x8e38e38e38e38e39ull;
    if (n == 0x1c71c71c71c71c7ull) sub_140b99a30(GB_GP(const char, 0x140be32d2));
    u64 cap = n + (n != 0 ? n : 1);
    if (cap > 0x1c71c71c71c71c7ull) cap = 0x1c71c71c71c71c7ull;
    u64 nbytes = cap * 0x48;
    char* nb = static_cast<char*>(sub_140af2030(nbytes));
    Elem48* ne = reinterpret_cast<Elem48*>(nb + bytes);
    StringMoveConstruct<true>(&ne->s0, &x->s0);
    StringMoveConstruct<true>(&ne->s1, &x->s1);
    ne->b40 = x->b40;
    ne->v44 = x->v44;
    Elem48* d = reinterpret_cast<Elem48*>(nb);
    for (Elem48* s = ob; s != oe; ++s, ++d) {
        StringMoveConstruct<true>(&d->s0, &s->s0);
        StringMoveConstruct<false>(&d->s1, &s->s1);
        d->b40 = s->b40;
        d->v44 = s->v44;
        DisposeInline(&s->s0);
    }
    if (ob != nullptr) {
        sub_140af1ff0(ob, static_cast<u64>(reinterpret_cast<char*>(v->cap_end) - reinterpret_cast<char*>(ob)));
    }
    v->begin = reinterpret_cast<Elem48*>(nb);
    v->end = d + 1;
    v->cap_end = reinterpret_cast<Elem48*>(nb + nbytes);
}

// 0x1401771f0
u32 sub_1401771f0(void** closure) {
    char* rsi = static_cast<char*>(closure[1]) + 0x1030;
    u32 r;
    if (*F<u8*>(closure[0], 0x38) == 0xc) {
        RawFunction fa;
        RawFunction fb;
        fb.manager = nullptr;
        fb.invoker = nullptr;
        fa.manager = nullptr;
        fa.invoker = nullptr;
        fb.storage[0] = 0;
        fb.storage[1] = 0;
        fa.storage[0] = 0;
        fa.storage[1] = 0;
        try {
            u32 sel = SingletonSelector();
            r = sub_14075d7d0(rsi, closure[0], static_cast<char*>(closure[1]) + 0xf80, sel, &fa, &fb);
        } catch (...) {
            FunctionDestroy(&fa);
            FunctionDestroy(&fb);
            throw;
        }
        FunctionDestroy(&fa);
        FunctionDestroy(&fb);
    } else {
        RawFunction f1;
        RawFunction f2;
        f1.storage[0] = 0;
        f1.storage[1] = 0;
        f2.storage[0] = reinterpret_cast<u64>(closure[1]);
        f2.storage[1] = 0;
        f1.manager = GB_G(Manager, 0x140be5da0);
        f1.invoker = GB_GP(char, 0x140160eb0);
        f2.manager = GB_G(Manager, 0x140be5da8);
        f2.invoker = GB_GP(char, 0x14015d870);
        try {
            u32 sel = SingletonSelector();
            r = sub_14075d7d0(rsi, closure[0], static_cast<char*>(closure[1]) + 0xf80, sel, &f2, &f1);
        } catch (...) {
            FunctionDestroy(&f2);
            FunctionDestroy(&f1);
            throw;
        }
        FunctionDestroy(&f2);
        FunctionDestroy(&f1);
    }
    if (static_cast<u8>(r) != 0 && *F<u8*>(closure[0], 0x38) != 8) {
        char** holder = F<char**>(closure[1], 0x890);
        if (holder != nullptr) {
            char* q = *holder;
            char* ctrl = F<char*>(q, 0x150);
            void* obj = F<void*>(q, 0x148);
            if (ctrl != nullptr) {
                i32 old = __atomic_fetch_add(&F<i32>(ctrl, 8), 1, __ATOMIC_SEQ_CST);
                if (old == 0x7fffffff) __builtin_trap();
                struct ReleaseGuard {
                    char* c;
                    ~ReleaseGuard() { sub_1400057b0(c); }
                } g{ctrl};
                if (obj != nullptr) sub_1406a0ab0(obj);
            } else if (obj != nullptr) {
                sub_1406a0ab0(obj);
            }
        }
    }
    return r;
}

// 0x140177520
u32 sub_140177520() {
    char* s = SingletonGet();
    if (F<u8>(s, 0x1e4) != 0) return F<u32>(s, 0x1cc);
    return F<u32>(s, 0x1d4);
}

// 0x1401775a0
u64 sub_1401775a0() {
    char* s = SingletonGet();
    return static_cast<u8>(F<u8>(s, 0x1e4) ^ 1);
}

// 0x140177610: float GetVarWithDefault(db at (*functor)+0xa30, key, default).
float sub_140177610(void** functor, void* key, const float* def) {
    alignas(16) u8 var[0x48];
    float dv = *def;
    void* db = F<void*>(*functor, 0xa30);
    F<u8>(var, 0x30) = 0;
    F<char*>(var, 0x20) = reinterpret_cast<char*>(var) + 0x30;
    F<u64>(var, 0x28) = 0;
    F<u64>(var, 0x40) = 0;
    F<u32>(var, 0) = 1;
    F<float>(var, 0x10) = dv;
    float out;
    try {
        char* r = sub_1405cf700(db, key, var);
        if (F<i32>(r, 0) != 0) {
            out = F<float>(r, 0x10);
        } else {
            char* sig = F<char*>(r, 0x40);
            F<u32>(r, 0) = 1;
            F<u32>(r, 0x10) = 0;
            if (sig == nullptr) {
                out = 0.0f;
            } else {
                sub_140088ca0(F<void*>(sig, 8), r);
                out = F<float>(r, 0x10);
            }
        }
    } catch (...) {
        sub_140622750(var);
        throw;
    }
    sub_140622750(var);
    return out;
}

// ---- slot_call_iterator_t::lock_next_callable instances -------------------
// <connected counter, disconnected counter, active slot> cache offsets.
void sub_1401776d0(char* it) { LockNextCallable<0x130, 0x134, 0x138>(it); }
void sub_140177f80(char* it) { LockNextCallable<0x128, 0x12c, 0x130>(it); }
void sub_140178830(char* it) { LockNextCallable<0x138, 0x13c, 0x140>(it); }
void sub_1401790e0(char* it) { LockNextCallable<0x118, 0x11c, 0x120>(it); }
void sub_140179990(char* it) { LockNextCallable<0x118, 0x11c, 0x120>(it); }
void sub_14017a240(char* it) { LockNextCallable<0x120, 0x124, 0x128>(it); }
void sub_14017aaf0(char* it) { LockNextCallable<0x130, 0x134, 0x138>(it); }
void sub_14017b3a0(char* it) { LockNextCallable<0x120, 0x124, 0x128>(it); }
void sub_14017bc50(char* it) { LockNextCallable<0x118, 0x11c, 0x120>(it); }
void sub_14017c500(char* it) { LockNextCallable<0x118, 0x11c, 0x120>(it); }
void sub_14017cdb0(char* it) { LockNextCallable<0x130, 0x134, 0x138>(it); }
void sub_14017d660(char* it) { LockNextCallable<0x128, 0x12c, 0x130>(it); }

// 0x14017df10: boost invoker of bind_t<R, mf0<R, T>, list1<value<T*>>>.
u64 sub_14017df10(u64* buf) {
    u64 fp = buf[0];
    char* self = reinterpret_cast<char*>(buf[1] + buf[2]);
    if ((fp & 1) != 0) fp = *reinterpret_cast<u64*>(F<char*>(self, 0) + fp - 1);
    return reinterpret_cast<u64 (*)(void*)>(fp)(self);
}

// 0x14017df30: std::vector<std::string>::clear() at (*functor)+0xb28.
void sub_14017df30(void** functor) {
    char* o = static_cast<char*>(*functor);
    RawString* b = F<RawString*>(o, 0xb28);
    RawString* e = F<RawString*>(o, 0xb30);
    if (b == e) return;
    for (RawString* s = b; s != e; ++s) DisposeInline(s);
    F<RawString*>(o, 0xb30) = b;
}

// boost functor managers (NativeConnectMenu::Init lambdas / bind_t).
void sub_14017dfa0(u64* in, u64* out, u32 op) { BoostManage<0x140be5f80, 3>(in, out, op); }
void sub_14017e030(u64* in, u64* out, u32 op) { BoostManage<0x140be5f70, 1>(in, out, op); }
void sub_14017e0b0(u64* in, u64* out, u32 op) { BoostManage<0x140be5f60, 1>(in, out, op); }
void sub_14017e130(u64* in, u64* out, u32 op) { BoostManage<0x140be5f50, 1>(in, out, op); }

// 0x14017e1c0
u64 sub_14017e1c0(void** functor, char* a2) {
    u32 b = 0;
    if (F<i32>(a2, 0xd8) != 0) b = F<i32>(a2, 0xe8) != 0 ? 1 : 0;
    return sub_14015bfc0(F<void*>(*functor, 0x2d0), a2 + 0x20, a2 + 0x68, a2 + 0xb0, b);
}

// 0x14017e210: _Deque_iterator<T(0x20), 16 per node>::operator+=(n).
void sub_14017e210(DequeIt* it, i64 n) {
    i64 off = n + ((reinterpret_cast<i64>(it->cur) - reinterpret_cast<i64>(it->first)) >> 5);
    if (off >= 0 && off <= 0xf) {
        it->cur = reinterpret_cast<char*>(static_cast<u64>(n) * 32u + reinterpret_cast<u64>(it->cur));
        return;
    }
    i64 node_off = off >= 0 ? (off >> 4) : static_cast<i64>(~(~static_cast<u64>(off) >> 4));
    char** node = reinterpret_cast<char**>(reinterpret_cast<u64>(it->node) + static_cast<u64>(node_off) * 8u);
    it->node = node;
    char* f = *node;
    it->first = f;
    it->last = f + 0x200;
    it->cur = reinterpret_cast<char*>(reinterpret_cast<u64>(f) +
                                      (static_cast<u64>(off) - static_cast<u64>(node_off) * 16u) * 32u);
}

// 0x14017e280: memcmp of the common prefix, else the length difference
// clamped to int.
i32 sub_14017e280(const void* a, u64 alen, const void* b, u64 blen) {
    u64 n = alen <= blen ? alen : blen;
    if (n != 0) {
        int r = std::memcmp(a, b, n);
        if (r != 0) return r;
    }
    i64 d = static_cast<i64>(alen - blen);
    if (d > 0x7fffffff) return 0x7fffffff;
    if (d < -0x80000000ll) return static_cast<i32>(0x80000000u);
    return static_cast<i32>(d);
}

// 0x14017e2e0: copy_backward for chars.
void sub_14017e2e0(const char* first, const char* last, char* dlast) {
    i64 n = last - first;
    char* d = reinterpret_cast<char*>(reinterpret_cast<u64>(first) - reinterpret_cast<u64>(last) +
                                      reinterpret_cast<u64>(dlast));
    if (n > 1) {
        std::memmove(d, first, static_cast<u64>(n));
    } else if (n == 1) {
        *d = *first;
    }
}

// 0x14017e310: std::move_backward(first, last, deque<T(0x38), 9 per node>::iterator).
DequeIt* sub_14017e310(DequeIt* result, char* first, char* last, DequeIt* it) {
    const u64 inv7 = 0x6db6db6db6db6db7ull;  // exact division by 7 (x / 56 = (x >> 3) * inv7)
    i64 len = last - first;
    char* src = last;
    if (len > 0) {
        i64 cnt = static_cast<i64>(static_cast<u64>(len >> 3) * inv7);
        do {
            char* cur = it->cur;
            char* f0 = it->first;
            i64 off0 = static_cast<i64>(static_cast<u64>((cur - f0) >> 3) * inv7);
            i64 take = off0;
            char* end = cur;
            if (cur == f0) {
                end = it->node[-1] + 0x1f8;
                take = 9;
            }
            if (cnt <= take) take = cnt;
            i64 bytes = take * 0x38;
            src -= bytes;
            i64 q = static_cast<i64>(static_cast<u64>(bytes >> 3) * inv7);
            char* dst = end - q * 0x38;
            if (bytes > 0x38) {
                std::memmove(dst, src, static_cast<u64>(bytes));
                cur = it->cur;
                f0 = it->first;
                off0 = static_cast<i64>(static_cast<u64>((cur - f0) >> 3) * inv7);
            } else if (bytes == 0x38) {
                u64 t[2];
                std::memcpy(t, src, 16);
                std::memcpy(dst, t, 16);
                std::memcpy(t, src + 0x10, 16);
                std::memcpy(dst + 0x10, t, 16);
                std::memcpy(t, src + 0x20, 16);
                std::memcpy(dst + 0x20, t, 16);
                std::memcpy(t, src + 0x30, 8);
                std::memcpy(dst + 0x30, t, 8);
            }
            i64 off = off0 - take;
            if (off >= 0 && off <= 8) {
                cur = cur - bytes;
            } else {
                i64 node_off = off >= 0 ? static_cast<i64>(static_cast<u64>(off) / 9u)
                                        : static_cast<i64>(~(~static_cast<u64>(off) / 9u));
                char** node = it->node + node_off;
                it->node = node;
                char* nf = *node;
                it->first = nf;
                it->last = nf + 0x1f8;
                cur = nf + (off - node_off * 9) * 0x38;
            }
            cnt -= take;
            it->cur = cur;
        } while (cnt > 0);
    }
    result->cur = it->cur;
    result->first = it->first;
    result->last = it->last;
    result->node = it->node;
    return result;
}

}  // namespace gt::ui

GB_HOOK(0x140175ed0, gt::ui::sub_140175ed0)
GB_HOOK(0x140176080, gt::ui::sub_140176080)
GB_HOOK(0x1401764c0, gt::ui::sub_1401764c0)
GB_HOOK(0x1401764d0, gt::ui::sub_1401764d0)
GB_HOOK(0x140176530, gt::ui::sub_140176530)
GB_HOOK(0x140176550, gt::ui::sub_140176550)
GB_HOOK(0x140176680, gt::ui::sub_140176680)
GB_HOOK(0x140176740, gt::ui::sub_140176740)
GB_HOOK(0x140176780, gt::ui::sub_140176780)
GB_HOOK(0x1401767b0, gt::ui::sub_1401767b0)
GB_HOOK(0x1401767f0, gt::ui::sub_1401767f0)
GB_HOOK(0x140176810, gt::ui::sub_140176810)
GB_HOOK(0x1401769f0, gt::ui::sub_1401769f0)
GB_HOOK(0x1401771f0, gt::ui::sub_1401771f0)
GB_HOOK(0x140177520, gt::ui::sub_140177520)
GB_HOOK(0x1401775a0, gt::ui::sub_1401775a0)
GB_HOOK(0x140177610, gt::ui::sub_140177610)
GB_HOOK(0x1401776d0, gt::ui::sub_1401776d0)
GB_HOOK(0x140177f80, gt::ui::sub_140177f80)
GB_HOOK(0x140178830, gt::ui::sub_140178830)
GB_HOOK(0x1401790e0, gt::ui::sub_1401790e0)
GB_HOOK(0x140179990, gt::ui::sub_140179990)
GB_HOOK(0x14017a240, gt::ui::sub_14017a240)
GB_HOOK(0x14017aaf0, gt::ui::sub_14017aaf0)
GB_HOOK(0x14017b3a0, gt::ui::sub_14017b3a0)
GB_HOOK(0x14017bc50, gt::ui::sub_14017bc50)
GB_HOOK(0x14017c500, gt::ui::sub_14017c500)
GB_HOOK(0x14017cdb0, gt::ui::sub_14017cdb0)
GB_HOOK(0x14017d660, gt::ui::sub_14017d660)
GB_HOOK(0x14017df10, gt::ui::sub_14017df10)
GB_HOOK(0x14017df30, gt::ui::sub_14017df30)
GB_HOOK(0x14017dfa0, gt::ui::sub_14017dfa0)
GB_HOOK(0x14017e030, gt::ui::sub_14017e030)
GB_HOOK(0x14017e0b0, gt::ui::sub_14017e0b0)
GB_HOOK(0x14017e130, gt::ui::sub_14017e130)
GB_HOOK(0x14017e1c0, gt::ui::sub_14017e1c0)
GB_HOOK(0x14017e210, gt::ui::sub_14017e210)
GB_HOOK(0x14017e280, gt::ui::sub_14017e280)
GB_HOOK(0x14017e2e0, gt::ui::sub_14017e2e0)
GB_HOOK(0x14017e310, gt::ui::sub_14017e310)
