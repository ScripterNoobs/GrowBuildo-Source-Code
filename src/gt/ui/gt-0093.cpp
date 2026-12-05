// Batch gt-0093 (work/batches.json index 92): gt-app functions
// 0x14017e4c0..0x140181a39, translated from rebuild-asm/text/chunks/
// 140175ed0.asm and out/cache/text.dis with the ida-full Hex-Rays output as a
// guide.
//
//   0x14017e4c0  std::copy(Pod56*, Pod56*, deque<Pod56>::iterator)
//                (trivially copyable 56-byte element, 9 per deque node)
//   0x14017e660  std::move_backward(Rec360*, Rec360*, deque<Rec360>::iterator)
//   0x14017e930  std::move(Rec360*, Rec360*, deque<Rec360>::iterator)
//                (Rec360 = 6 x {i32, i32, std::string, 16 bytes} + 4 x i32 +
//                 8 bytes; one element per deque node)
//   0x14017eb90  (re)bind nine std::function<> members of a large GUI object
//                to lambdas (+0x1568 .. +0x2f08), set byte +0x30e8 = 1
//   0x14017ef50  std::_Sp_counted_base::_M_add_ref_lock_nothrow() (trap on
//                INT_MAX)
//   0x14017ef80  return copy of entity "TextRender" component var "text"
//   0x14017f070  create a rect entity behind an entity (bmpBorderFileName =
//                "game/gui_box_upwhite.rttex", borderColor)
//   0x14017f400  create a button entity and connect its "OnButtonSelected"
//                signal to boost::bind(member 0x140189860, this) tracked by
//                the weak_ptr at this+0
//   0x14017f780  boost::signals2 slot_call_iterator_t::lock_next_callable()
//   0x140180030      four instances; identical code (verified instruction
//   0x1401808e0      by instruction against 0x140181a40, gt-0094) except for
//   0x140181190      the trailing slot_call_iterator_cache offsets:
//
//   VA            connected_slot_count  disconnected_slot_count  m_active_slot
//   0x14017f780   +0x120                +0x124                   +0x128
//   0x140180030   +0x130                +0x134                   +0x138
//   0x1401808e0   +0x120                +0x124                   +0x128
//   0x140181190   +0x130                +0x134                   +0x138
//
// Landing pads are reproduced with unwind-only guards calling the same
// original cleanup functions in the same order.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                                     // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                             // operator delete(void*, size_t)
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
void sub_140acf650(void* str);                                               // string::_M_dispose
void sub_1400883a0(void* str, const char* src, std::uint64_t len);          // string::_M_construct
void sub_140ad2440(void* dst, void* src);                                    // string assign
void* memmove(void* d, const void* s, std::size_t n);
void* memcpy(void* d, const void* s, std::size_t n);

// boost::signals2 / boost::shared_ptr helpers (see gt-0094)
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
void sub_1400ab140(void* src_fn, void* dst_fn);                  // boost::function assign
void sub_140088600(void* slot, void* tracked);                   // slot::track
void sub_140088570(void* tracked);                               // tracked variant dtor
void sub_14008b3b0(void* conn_out, void* signal, void* slot);    // signal::connect
void sub_1400040b0(void* slot);                                  // slot dtor
void sub_140078310(void* tracked_vec);                           // tracked_objects vector dtor

// original code
void sub_140800900(void* a, void* b);
void* sub_1405e98f0(void* entity, void* name);                   // GetComponentByName
void* sub_1405cfad0(void* var_db, void* name);                   // VariantDB::GetVar
void* sub_1405cff00(void* fn_db, void* name);                    // VariantDB::GetFunction
void* sub_1405fa930(void* out_vec2, void* entity);
void* sub_140008d50();
void* sub_14062d8d0(std::uint32_t id, void* mgr);
std::uint32_t sub_1405f3040(void* entity);
void* sub_1405c0e40(void* out_vec2, void* size, std::uint32_t align);
void* sub_1405faaa0(void* out_vec2, void* entity);
void* sub_1405f6de0(void* parent, void* rect, std::uint32_t color);
void sub_140627e00(void* var, void* str);                         // Variant::Set(string)
void sub_140088ca0(void* sig, void* var);                         // Variant changed signal
void sub_1405e9a20(void* parent, void* entity);
void* sub_1405f7ba0(void* parent, void* name, float x, float y, const char* text, std::uint64_t text_len);
void sub_1405f2600(void* entity, std::uint32_t a, float b);
void sub_1405f1a00(void* entity, std::int32_t a);
}

namespace gt::ui {
namespace {

using u64 = std::uint64_t;
using u32 = std::uint32_t;
using i32 = std::int32_t;
using i64 = std::int64_t;
using gt::enet::RawString;
using gt::enet::RawStdFunction;

template <class T>
inline T& F(const void* base, std::uintptr_t off) {
    return GB_FIELD(T, const_cast<void*>(base), off);
}

// ---------------------------------------------------------------------------
// std::deque iterator and element layouts
// ---------------------------------------------------------------------------
template <class T>
struct DequeIt {
    T* cur;    // +0x00
    T* first;  // +0x08
    T* last;   // +0x10
    T** node;  // +0x18
};
static_assert(sizeof(DequeIt<char>) == 0x20);

struct Pod56 {
    u64 q[7];
};
static_assert(sizeof(Pod56) == 56);

struct Rec56 {
    i32 a;         // +0x00
    i32 b;         // +0x04
    RawString s;   // +0x08
    u64 tail[2];   // +0x28 (copied as one 16-byte block)
};
static_assert(offsetof(Rec56, s) == 0x08);
static_assert(offsetof(Rec56, tail) == 0x28);
static_assert(sizeof(Rec56) == 56);

struct Rec360 {
    Rec56 items[6];  // +0x000
    i32 i0;          // +0x150
    i32 i1;          // +0x154
    i32 i2;          // +0x158
    i32 i3;          // +0x15c
    u64 q;           // +0x160
};
static_assert(offsetof(Rec360, i0) == 0x150);
static_assert(offsetof(Rec360, q) == 0x160);
static_assert(sizeof(Rec360) == 360);

// _Deque_iterator::operator+=(n) for a node of BUF elements.
template <class T, i64 BUF>
inline void Advance(DequeIt<T>* it, i64 n) {
    i64 off = n + (it->cur - it->first);
    if (off >= 0 && off < BUF) {
        it->cur += n;
    } else {
        i64 node_off = off > 0 ? off / BUF : -((-off - 1) / BUF) - 1;
        it->node += node_off;
        it->first = *it->node;
        it->last = it->first + BUF;
        it->cur = it->first + (off - node_off * BUF);
    }
}

// basic_string::operator=(basic_string&&) (inlined libstdc++ form).
inline void StringMoveAssign(RawString* d, RawString* s) {
    char* dp = d->p;
    char* sp = s->p;
    u64 n = s->n;
    char* clear;
    if (sp != s->buf) {
        if (dp == d->buf) {
            d->p = sp;
            d->n = n;
            d->cap = s->cap;
            s->p = s->buf;
            clear = s->buf;
        } else {
            d->p = sp;
            u64 old_cap = d->cap;
            d->n = n;
            d->cap = s->cap;
            if (dp != nullptr) {
                s->p = dp;
                s->cap = old_cap;
                clear = dp;
            } else {
                s->p = s->buf;
                clear = s->buf;
            }
        }
    } else {
        if (d != s) {
            if (n != 0) {
                if (n == 1)
                    *dp = *sp;
                else
                    memcpy(dp, sp, n);
                n = s->n;
                dp = d->p;
            }
            dp[n] = 0;
            d->n = n;
        }
        clear = s->p;
    }
    *clear = 0;
    s->n = 0;
}

inline void Rec56MoveAssign(Rec56* d, Rec56* s) {
    d->a = s->a;
    d->b = s->b;
    StringMoveAssign(&d->s, &s->s);
    d->tail[0] = s->tail[0];
    d->tail[1] = s->tail[1];
}

inline void Rec360MoveAssign(Rec360* d, Rec360* s) {
    for (int i = 0; i < 6; ++i) Rec56MoveAssign(&d->items[i], &s->items[i]);
    d->i0 = s->i0;
    d->i1 = s->i1;
    d->i2 = s->i2;
    d->i3 = s->i3;
    d->q = s->q;
}

// ---------------------------------------------------------------------------
// string / boost::function helpers
// ---------------------------------------------------------------------------
inline void DisposeInline(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

struct StrUnwind {
    RawString* s;
    bool armed = false;
    ~StrUnwind() {
        if (armed) sub_140acf650(s);
    }
};

// boost::function<...>: vtable pointer (bit 0 = trivial functor) + 24-byte
// function_buffer.
struct BoostFn {
    std::uintptr_t vtable;  // +0x00
    u64 functor[3];         // +0x08
};
static_assert(sizeof(BoostFn) == 0x20);

// Inlined boost::function destructor: manager(functor, functor, destroy=2).
inline void BoostFnDestroy(BoostFn* f) {
    std::uintptr_t vt = f->vtable;
    if (vt != 0 && (vt & 1) == 0) {
        auto mgr = *reinterpret_cast<void (**)(void*, void*, int)>(vt & ~std::uintptr_t(1));
        if (mgr != nullptr) mgr(f->functor, f->functor, 2);
    }
}

// boost::signals2::slot<...>: tracked_objects vector + boost::function.
struct Signals2SlotLocal {
    u64 tracked[3];  // +0x00
    BoostFn fn;      // +0x18
    u64 spare[2];    // stack slack up to the original frame end
};
static_assert(offsetof(Signals2SlotLocal, fn) == 0x18);

// Tracked weak pointer variant {which, px, pn}.
struct TrackedVariant {
    i32 which;
    i32 pad;
    void* px;
    void* pn;
};
static_assert(sizeof(TrackedVariant) == 0x18);

// ---------------------------------------------------------------------------
// boost::signals2 lock_next_callable (same helpers as gt-0094)
// ---------------------------------------------------------------------------
inline void AddRef(void* count) {  // lock add dword [count+8], 1
    __atomic_add_fetch(&F<i32>(count, 0x8), 1, __ATOMIC_SEQ_CST);
}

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

inline bool WhichIsFirst(i32 w) { return w == (w >> 31); }
inline i32 WhichNorm(i32 w) { return w ^ (w >> 31); }

struct GcLock {
    std::uint8_t storage[0xa0];  // +0x00
    u64 capacity;                // +0xa0
    void* buffer;                // +0xa8
    u64 size;                    // +0xb0
    void* mutex;                 // +0xb8
};
static_assert(offsetof(GcLock, capacity) == 0xa0);
static_assert(offsetof(GcLock, mutex) == 0xb8);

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

template <u32 kActive>
inline void SetActiveSlot(char* cache, GcLock* lock, void* s) {
    void* active = F<void*>(cache, kActive);
    if (active != nullptr) sub_1400888e0(active, lock);
    F<void*>(cache, kActive) = s;
    if (s != nullptr) F<i32>(s, 0x1c) += 1;
}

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

using ManagerU64 = u64 (*)(void*, void*, int);

}  // namespace

// ===========================================================================
// 0x14017e4c0: std::copy(first, last, deque<Pod56>::iterator)
DequeIt<Pod56>* sub_14017e4c0(DequeIt<Pod56>* ret, Pod56* first, Pod56* last, DequeIt<Pod56>* res) {
    i64 len = last - first;
    while (len > 0) {
        i64 clen = res->last - res->cur;
        if (clen > len) clen = len;
        Pod56* src = first;
        first += clen;
        if (clen > 1)
            memmove(res->cur, src, static_cast<std::size_t>(clen) * sizeof(Pod56));
        else if (clen == 1)
            *res->cur = *src;
        Advance<Pod56, 9>(res, clen);
        len -= clen;
    }
    *ret = *res;
    return ret;
}

// 0x14017e660: std::move_backward(first, last, deque<Rec360>::iterator)
DequeIt<Rec360>* sub_14017e660(DequeIt<Rec360>* ret, Rec360* first, Rec360* last, DequeIt<Rec360>* res) {
    i64 len = last - first;
    while (len > 0) {
        i64 rlen = res->cur - res->first;
        Rec360* rend = res->cur;
        if (rlen == 0) {
            rlen = 1;
            rend = *(res->node - 1) + 1;
        }
        i64 clen = rlen;
        if (clen > len) clen = len;
        Rec360* stop = last - clen;
        Rec360* s = last;
        while (s != stop) {
            --s;
            --rend;
            Rec360MoveAssign(rend, s);
        }
        last = stop;
        Advance<Rec360, 1>(res, -clen);
        len -= clen;
    }
    *ret = *res;
    return ret;
}

// 0x14017e930: std::move(first, last, deque<Rec360>::iterator)
DequeIt<Rec360>* sub_14017e930(DequeIt<Rec360>* ret, Rec360* first, Rec360* last, DequeIt<Rec360>* res) {
    i64 len = last - first;
    while (len > 0) {
        i64 clen = res->last - res->cur;
        if (clen > len) clen = len;
        Rec360* d = res->cur;
        Rec360* s = first;
        first += clen;
        while (s != first) {
            Rec360MoveAssign(d, s);
            ++s;
            ++d;
        }
        Advance<Rec360, 1>(res, clen);
        len -= clen;
    }
    *ret = *res;
    return ret;
}

// 0x14017eb90: bind nine std::function members to lambdas.  The manager
// pointers are read from the original constant pool (0x140be5f90..+0x40),
// the invokers are the original lambda invokers.
namespace {
inline u64 Rebind(char* self, std::uintptr_t off, bool capture_this, u64 mgr_slot_va, void* invoker) {
    RawStdFunction* f = &F<RawStdFunction>(self, off);
    u64 old0 = f->storage[0];
    u64 old1 = f->storage[1];
    f->storage[0] = capture_this ? reinterpret_cast<u64>(self) : 0;
    f->storage[1] = 0;
    RawStdFunction tmp;
    tmp.storage[0] = old0;
    tmp.storage[1] = old1;
    tmp.manager = f->manager;
    tmp.invoker = f->invoker;
    f->manager = *GB_GP(gt::enet::StdFunctionManager, mgr_slot_va);  // constant pool entry (relocated)
    f->invoker = invoker;
    u64 r = 0;
    if (tmp.manager != nullptr)
        r = reinterpret_cast<ManagerU64>(tmp.manager)(&tmp, &tmp, 3);
    return r;
}
}  // namespace
}  // namespace gt::ui

extern "C" {
void sub_140168470();
void sub_1401684c0();
void sub_14016a980();
void sub_14016ab60();
void sub_140170fd0();
void sub_140171040();
void sub_1401710d0();
void sub_140168620();
void sub_140168670();
}

namespace gt::ui {

u64 sub_14017eb90(char* self) {
    Rebind(self, 0x1568, true, 0x140be5f90, reinterpret_cast<void*>(&sub_140168470));
    Rebind(self, 0x1588, true, 0x140be5f98, reinterpret_cast<void*>(&sub_1401684c0));
    Rebind(self, 0x1688, true, 0x140be5fa0, reinterpret_cast<void*>(&sub_14016a980));
    Rebind(self, 0x16a8, true, 0x140be5fa8, reinterpret_cast<void*>(&sub_14016ab60));
    Rebind(self, 0x16c8, false, 0x140be5fb0, reinterpret_cast<void*>(&sub_140170fd0));
    Rebind(self, 0x16e8, false, 0x140be5fb8, reinterpret_cast<void*>(&sub_140171040));
    Rebind(self, 0x1708, false, 0x140be5fc0, reinterpret_cast<void*>(&sub_1401710d0));
    Rebind(self, 0x1828, true, 0x140be5fc8, reinterpret_cast<void*>(&sub_140168620));
    sub_140800900(self + 0x1568, self + 0x2f08);
    u64 r = Rebind(self, 0x2f08, true, 0x140be5fd0, reinterpret_cast<void*>(&sub_140168670));
    F<std::uint8_t>(self, 0x30e8) = 1;
    return r;
}

// 0x14017ef50: std::_Sp_counted_base<_S_atomic>::_M_add_ref_lock_nothrow()
u64 sub_14017ef50(char* self) {
    i32* use = &F<i32>(self, 0x8);
    i32 v = __atomic_load_n(use, __ATOMIC_RELAXED);
    for (;;) {
        if (v == 0) return 0;
        if (__atomic_compare_exchange_n(use, &v, v + 1, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST)) break;
    }
    if (v == 0x7fffffff) __builtin_trap();
    return 1;
}

// 0x14017ef80: std::string copy of entity->GetComponentByName("TextRender")
//              ->GetVar("text")->GetString()
RawString* sub_14017ef80(RawString* out, void* entity) {
    RawString comp;
    comp.p = comp.buf;
    __builtin_memcpy(comp.buf, "TextRender", 11);
    comp.n = 10;
    StrUnwind comp_guard{&comp, true};
    char* c = static_cast<char*>(sub_1405e98f0(entity, &comp));

    RawString name;
    name.p = name.buf;
    __builtin_memcpy(name.buf, "text", 5);
    name.n = 4;
    StrUnwind name_guard{&name, true};
    char* var = static_cast<char*>(sub_1405cfad0(c + 0x40, &name));
    u64 len = F<u64>(var, 0x28);
    out->p = out->buf;
    sub_1400883a0(out, F<const char*>(var, 0x20), len);

    name_guard.armed = false;
    DisposeInline(&name);
    comp_guard.armed = false;
    DisposeInline(&comp);
    return out;
}

// 0x14017f070: create a bordered rect entity behind `entity`.
void* sub_14017f070(char* self, void* entity, RawString* text, float pad, u32 color, u32 item_id,
                    float scale) {
    float size[2];
    sub_1405fa930(size, entity);
    float size_y = size[1];
    char* app = static_cast<char*>(sub_140008d50());
    char* info = static_cast<char*>(sub_14062d8d0(item_id, app + 0x2c0));
    float h = static_cast<float>(static_cast<i32>(F<std::int16_t>(info, 0x12))) * scale;
    u32 align = sub_1405f3040(entity);
    float hm = h > size_y ? h : size_y;  // maxss
    size[1] = hm;
    float off[2];
    sub_1405c0e40(off, size, align);
    float pos[2];
    sub_1405faaa0(pos, entity);

    float x0 = (pos[0] - off[0]) - pad;
    float y0 = (pos[1] - off[1]) - 0.6f * pad;
    float x1 = ((pad + pad) + size[0]) + x0;
    float y1 = ((pad * 1.8f) + hm) + y0;
    alignas(16) float rect[4] = {x0, y0, x1, y1};
    char* ent = static_cast<char*>(sub_1405f6de0(F<void*>(self, 0x88), rect, color));

    RawString tmp;
    tmp.p = tmp.buf;
    sub_1400883a0(&tmp, text->p, text->n);
    {
        StrUnwind g{&tmp, true};
        sub_140ad2440(ent + 0x28, &tmp);
        g.armed = false;
    }
    DisposeInline(&tmp);

    tmp.p = tmp.buf;
    __builtin_memcpy(tmp.buf, "RectRender", 11);
    tmp.n = 10;
    char* comp;
    {
        StrUnwind g{&tmp, true};
        comp = static_cast<char*>(sub_1405e98f0(ent, &tmp));
        g.armed = false;
    }
    DisposeInline(&tmp);
    char* db = comp + 0x40;

    RawString key;
    key.p = key.buf;
    StrUnwind key_guard{&key, true};
    u64 n = 0x11;
    key.p = sub_140ad2550(&key, &n, 0);
    key.cap = n;
    __builtin_memcpy(key.p, "bmpBorderFileName", 17);
    key.p[n] = 0;
    key.n = n;
    void* var = sub_1405cfad0(db, &key);

    tmp.p = tmp.buf;
    {
        StrUnwind g{&tmp, true};
        u64 n2 = 0x1a;
        tmp.p = sub_140ad2550(&tmp, &n2, 0);
        tmp.cap = n2;
        __builtin_memcpy(tmp.p, "game/gui_box_upwhite.rttex", 26);
        tmp.p[n2] = 0;
        tmp.n = n2;
        sub_140627e00(var, &tmp);
        g.armed = false;
    }
    DisposeInline(&tmp);
    key_guard.armed = false;
    DisposeInline(&key);

    tmp.p = tmp.buf;
    __builtin_memcpy(tmp.buf, "borderColor", 12);
    tmp.n = 11;
    {
        StrUnwind g{&tmp, true};
        char* v = static_cast<char*>(sub_1405cfad0(db, &tmp));
        char* sig = F<char*>(v, 0x40);
        F<i32>(v, 0x0) = 5;  // TYPE_UINT32
        F<u32>(v, 0x10) = color;
        if (sig != nullptr) sub_140088ca0(F<void*>(sig, 0x8), v);
        g.armed = false;
    }
    DisposeInline(&tmp);

    sub_1405e9a20(F<void*>(self, 0x88), ent);
    return ent;
}

// 0x14017f400: create a button and connect its "OnButtonSelected" signal.
namespace {
struct SlotUnwind {
    Signals2SlotLocal* slot;
    int mode = 0;  // 1: function + tracked vector (pads 0x14017f6b1), 2: slot dtor
    ~SlotUnwind() {
        if (mode == 1) {
            BoostFnDestroy(&slot->fn);
            sub_140078310(slot->tracked);
        } else if (mode == 2) {
            sub_1400040b0(slot);
        }
    }
};
struct FnUnwind {
    BoostFn* fn;
    bool armed = true;
    ~FnUnwind() {
        if (armed) BoostFnDestroy(fn);
    }
};
struct TrackedUnwind {
    TrackedVariant* v;
    bool armed = true;
    ~TrackedUnwind() {
        if (armed) sub_140088570(v);
    }
};
}  // namespace

void* sub_14017f400(char* self, RawString* name, const char* text, u64 text_len, float* pos, u32 a6,
                    float a7) {
    char* ent;
    {
        RawString t;
        t.p = t.buf;
        sub_1400883a0(&t, text, text_len);
        StrUnwind tg{&t, true};
        float y = pos[1];
        float x = pos[0];
        RawString nm;
        nm.p = nm.buf;
        sub_1400883a0(&nm, name->p, name->n);
        StrUnwind ng{&nm, true};
        ent = static_cast<char*>(sub_1405f7ba0(F<void*>(self, 0x88), &nm, x, y, t.p, t.n));
        ng.armed = false;
        DisposeInline(&nm);
        tg.armed = false;
        DisposeInline(&t);
    }
    sub_1405f2600(ent, a6, a7);
    sub_1405f1a00(ent, 1000);

    RawString fname;
    fname.p = fname.buf;
    StrUnwind fg{&fname, true};
    u64 n = 0x10;
    fname.p = sub_140ad2550(&fname, &n, 0);
    fname.cap = n;
    __builtin_memcpy(fname.p, "OnButtonSelected", 16);
    fname.p[n] = 0;
    fname.n = n;
    char* fobj = static_cast<char*>(sub_1405cff00(ent + 0x78, &fname));

    Signals2SlotLocal slot;
    slot.tracked[0] = 0;
    slot.tracked[1] = 0;
    slot.tracked[2] = 0;
    slot.fn.vtable = 0;
    SlotUnwind sg{&slot, 1};
    {
        BoostFn tmp;
        tmp.vtable = reinterpret_cast<std::uintptr_t>(GB_GP(char, 0x140be5f40)) | 1;
        tmp.functor[0] = GB_G(u64, 0x140d04d80);  // &member function 0x140189860
        tmp.functor[1] = 0;
        tmp.functor[2] = reinterpret_cast<u64>(self);
        FnUnwind tg{&tmp};
        sub_1400ab140(&tmp, &slot.fn);
        tg.armed = false;
        BoostFnDestroy(&tmp);
    }
    {
        TrackedVariant tv;
        void* px = F<void*>(self, 0x0);
        void* pn = F<void*>(self, 0x8);
        if (pn != nullptr) __atomic_add_fetch(&F<i32>(pn, 0xc), 1, __ATOMIC_SEQ_CST);
        tv.px = px;
        tv.pn = pn;
        tv.which = 0;
        TrackedUnwind vg{&tv};
        sub_140088600(&slot, &tv);
        vg.armed = false;
        sub_140088570(&tv);
    }
    sg.mode = 2;
    {
        void* conn[2];
        sub_14008b3b0(conn, F<void*>(fobj, 0x18), &slot);
        void* pn = conn[1];
        if (pn != nullptr && __atomic_sub_fetch(&F<i32>(pn, 0xc), 1, __ATOMIC_SEQ_CST) == 0) {
            auto destroy = GB_VCALL(void(void*), pn, 0x18);
            if (reinterpret_cast<void*>(destroy) == reinterpret_cast<void*>(&sub_1400014a0))
                GB_VCALL(void(void*), pn, 0x8)(pn);
            else
                destroy(pn);
        }
    }
    sg.mode = 0;
    sub_1400040b0(&slot);
    fg.armed = false;
    DisposeInline(&fname);
    return ent;
}

// boost::signals2 lock_next_callable() instances.
void LockNextCallable_14017f780(void** it) { LockNextCallableT<0x120, 0x124, 0x128>(it); }
void LockNextCallable_140180030(void** it) { LockNextCallableT<0x130, 0x134, 0x138>(it); }
void LockNextCallable_1401808e0(void** it) { LockNextCallableT<0x120, 0x124, 0x128>(it); }
void LockNextCallable_140181190(void** it) { LockNextCallableT<0x130, 0x134, 0x138>(it); }

}  // namespace gt::ui

GB_HOOK(0x14017e4c0, gt::ui::sub_14017e4c0)
GB_HOOK(0x14017e660, gt::ui::sub_14017e660)
GB_HOOK(0x14017e930, gt::ui::sub_14017e930)
GB_HOOK(0x14017eb90, gt::ui::sub_14017eb90)
GB_HOOK(0x14017ef50, gt::ui::sub_14017ef50)
GB_HOOK(0x14017ef80, gt::ui::sub_14017ef80)
GB_HOOK(0x14017f070, gt::ui::sub_14017f070)
GB_HOOK(0x14017f400, gt::ui::sub_14017f400)
GB_HOOK(0x14017f780, gt::ui::LockNextCallable_14017f780)
GB_HOOK(0x140180030, gt::ui::LockNextCallable_140180030)
GB_HOOK(0x1401808e0, gt::ui::LockNextCallable_1401808e0)
GB_HOOK(0x140181190, gt::ui::LockNextCallable_140181190)
