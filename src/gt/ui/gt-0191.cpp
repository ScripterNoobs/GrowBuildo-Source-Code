// Batch gt-0191 (0x1402866e0..0x1402899c0): gt::DialogFrameClip,
// gt::DialogViewportFollow, gt::ClientLuaDialogDefaultFrame and
// gt::ClientLuaDialogDefaultBitmapFrame OnAdd handlers (RTTI / vtable slot 4,
// gb-analysis-scratch/app_classes.json), the DialogFrameClip scissor
// FilterOnRender / PostOnRender callbacks, a boost::function manager, two small
// deleters and the out-of-line std::deque<T> helpers for a 48-byte element
// { std::string; int32 x3 } (10 elements / 480-byte node).
//
// Translated 1:1 from out/cache/text.dis (0x1402866e0..0x1402899c0) with the
// Hex-Rays output as a hint.  Exception landing pads were mapped from the
// original LSDA call-site tables (GCC SEH handler data) and are reproduced with
// RAII guards that only act during unwinding.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

extern "C" {
void* sub_140af2030(std::uint64_t size);                    // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);            // operator delete(void*, size_t)
void sub_140acf650(void* str);                              // std::string::_M_dispose
void sub_140ad2440(void* dst, const void* src);             // std::string::_M_assign
void* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // std::string::_M_create
bool sub_140a847f0(const void* a, const void* b);           // std::type_info::operator==
[[noreturn]] void sub_140b99880();                          // std::__throw_bad_array_new_length
[[noreturn]] void sub_140b99840();                          // std::__throw_bad_alloc
[[noreturn]] void sub_140b99a30(const char* what);          // std::__throw_length_error
void sub_1400014a0(void* counted);                          // sp_counted_base::destroy (default)

void sub_1406d8c50(void* node);                             // rb-tree _M_erase (subtree)
std::uint64_t sub_140207ee0(void* self, std::uint32_t a, std::uint32_t b);
void sub_1405ec030(void* entity, const void* func_name, void* vlist, const void* var_name);

void sub_1405e3160();                                       // global batcher flush
void* sub_1405faf30(void* out_vec2, void* entity, const void* offset);
void* sub_1405fa930(void* out_vec2, void* entity);          // GetSize2DEntity
void sub_1405faa00(void* entity, const void* vec2);         // SetSize2DEntity
void* sub_1405c4890(void* out_rect, const void* in_rect);   // ConvertFakeScreenRectToReal
void* sub_140008d50();                                      // GetBaseApp
void* sub_1406163e0(void* out_mat4, const void* angle);     // CL_Mat4f::rotate (z axis)
void sub_1406162c0(void* inout_mat4, const void* mat4);     // matrix multiply
void* sub_1406164c0(void* out_vec3, float m0, float m1, float m2, float m3, float m4, float m5,
                    float m6, float m7, float m8, float m9, float m10, float m11, float m12,
                    float m13, float m14, float m15, const void* in_vec3);  // get_transformed_point

void sub_1400aaf90(void* src_function, void* dst_function); // boost::function assign
void sub_1400ab140(void* src_function, void* dst_function); // boost::function assign
void sub_14010e220(void* src_function, void* dst_function); // boost::function assign
void* sub_14008a020(void* out_conn, void* signal_impl, void* slot);
void* sub_14010eac0(void* out_conn, void* signal_impl, void* slot);
void* sub_140097750(void* out_conn, void* signal_impl, const std::int32_t* group, void* slot);
void sub_140006e40(void* conn);                             // connection::disconnect
void sub_140003e80(void* slot);                             // slot destructor
void sub_1400040b0(void* slot);                             // slot destructor
void sub_1400f9330(void* slot);                             // slot destructor
void sub_140078310(void* tracked_vec);                      // tracked-objects vector destructor
void sub_140001b10(void* slot, void* trackable);            // slot::track
void* sub_1405cff00(void* var_db, const void* name);        // GetFunction
void* sub_1405cfad0(void* var_db, const void* name);        // GetVar
void* sub_140623680(void* variant);                         // variant change signal
void sub_140088600(void* tracked_vec, const void* variant); // tracked-objects push_back
void sub_140088570(void* variant);                          // tracked variant destructor
void* sub_1400a9470(void* out_conn, void* impl, void* lock, const std::int32_t* pos, void* slot);
void sub_140b6df20(void* lock);
void sub_140088b80(void* lock);
void* sub_1405d58c0(void* mgr, const void* name, std::int32_t flag);
void sub_140088ca0(void* signal_impl, void* variant);
void sub_1400883a0(void* str, const void* p, std::uint64_t n);  // string _M_construct(p, p+n)
void sub_1402896d0(void* deque, std::uint64_t nodes_to_add, bool add_at_front);

__declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
}

namespace gt::ui {
namespace {

using gt::enet::RawStdFunction;
using gt::enet::RawString;
using gt::enet::Signals2Slot;
using gt::enet::SlotTrackedVariant;
using gt::enet::SpCountedBase;
using gt::enet::StdFunctionManager;

template <class T>
inline T& F(const void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

// ---------------------------------------------------------------------------
// std::deque<Elem48> pieces.
struct DqElem {
    RawString s;      // +0x00
    std::int32_t a;   // +0x20
    std::int32_t b;   // +0x24
    std::int32_t c;   // +0x28
    std::uint32_t pad_2c;
};
static_assert(offsetof(DqElem, a) == 0x20);
static_assert(offsetof(DqElem, b) == 0x24);
static_assert(offsetof(DqElem, c) == 0x28);
static_assert(sizeof(DqElem) == 0x30);

struct DqIter {
    DqElem* cur;    // +0x00
    DqElem* first;  // +0x08
    DqElem* last;   // +0x10
    DqElem** node;  // +0x18
};
static_assert(sizeof(DqIter) == 0x20);

struct Deque {
    DqElem** map;            // +0x00
    std::uint64_t map_size;  // +0x08
    DqIter start;            // +0x10
    DqIter finish;           // +0x30
};
static_assert(offsetof(Deque, start) == 0x10);
static_assert(offsetof(Deque, finish) == 0x30);

constexpr std::int64_t kDqBuf = 10;  // 480 / 48

// _Deque_iterator::operator+=(n), as inlined in every helper below.
inline DqElem* DqAdvance(DqIter* it, std::int64_t n) {
    std::int64_t off = n + (it->cur - it->first);
    if (off >= 0 && off <= 9) {
        it->cur = it->cur + n;
        return it->cur;
    }
    std::int64_t node_off = off > 0
        ? static_cast<std::int64_t>(static_cast<std::uint64_t>(off) / 10u)
        : static_cast<std::int64_t>(~(~static_cast<std::uint64_t>(off) / 10u));
    it->node = it->node + node_off;
    DqElem* first = *it->node;
    it->first = first;
    it->last = first + kDqBuf;
    it->cur = first + (off - node_off * kDqBuf);
    return it->cur;
}

// libstdc++ (GCC 16) basic_string move assignment, inline form.
inline void StrMoveAssign(RawString* d, RawString* s) {
    char* dp = d->p;
    char* sp = s->p;
    std::uint64_t n = s->n;
    if (dp == d->buf) {
        if (sp != s->buf) {
            d->p = sp;
            d->n = n;
            d->cap = s->cap;
            s->p = s->buf;
            s->buf[0] = 0;
            s->n = 0;
            return;
        }
    } else if (sp != s->buf) {
        d->p = sp;
        std::uint64_t old_cap = d->cap;
        d->n = n;
        d->cap = s->cap;
        if (dp != nullptr) {
            s->p = dp;
            s->cap = old_cap;
            dp[0] = 0;
        } else {
            s->p = s->buf;
            s->buf[0] = 0;
        }
        s->n = 0;
        return;
    }
    // Source is local: copy the characters.
    if (d != s) {
        if (n != 0) {
            if (n == 1) {
                dp[0] = sp[0];
            } else {
                std::memcpy(dp, sp, n);
            }
            n = s->n;
            dp = d->p;
        }
        dp[n] = 0;
        d->n = n;
    }
    s->p[0] = 0;
    s->n = 0;
}

// Element move assignment (string + three ints).
inline void ElemMoveAssign(DqElem* d, DqElem* s) {
    StrMoveAssign(&d->s, &s->s);
    d->a = s->a;
    d->b = s->b;
    d->c = s->c;
}

// ---------------------------------------------------------------------------
// boost::function / signals2 helpers.
struct BFn {
    std::uintptr_t vt;        // +0x00 vtable | 1 = trivial
    std::uint64_t st[3];      // +0x08 functor storage
};
static_assert(sizeof(BFn) == 0x20);

using BoostManager = void (*)(void* in, void* out, std::int32_t op);

inline void BFnDestroy(std::uintptr_t vt, void* storage) {
    if (vt != 0 && (vt & 1) == 0) {
        BoostManager m = *reinterpret_cast<BoostManager*>(vt & ~std::uintptr_t{1});
        if (m != nullptr) m(storage, storage, 2);
    }
}

struct Conn {
    void* px;
    SpCountedBase* pn;
};
static_assert(sizeof(Conn) == 0x10);

using CountedFn = void (*)(SpCountedBase*);

inline void WeakRelease(SpCountedBase* pn) {
    if (pn != nullptr && __atomic_sub_fetch(&pn->weak_count, 1, __ATOMIC_ACQ_REL) == 0) {
        void** vt = pn->vtable;
        if (reinterpret_cast<void*>(vt[3]) == reinterpret_cast<void*>(&sub_1400014a0)) {
            reinterpret_cast<CountedFn>(vt[1])(pn);
        } else {
            reinterpret_cast<CountedFn>(vt[3])(pn);
        }
    }
}

// garbage_collecting_lock<mutex>: auto_buffer<shared_ptr<void>, store_n_objects<10>>
// followed by the unique_lock's mutex pointer.
struct GcLock {
    std::uint8_t storage[0xa0];  // +0x00
    std::uint64_t cap;           // +0xa0
    std::uint8_t* ptr;           // +0xa8
    std::uint64_t size;          // +0xb0
    void* mutex;                 // +0xb8
};
static_assert(offsetof(GcLock, cap) == 0xa0);
static_assert(offsetof(GcLock, ptr) == 0xa8);
static_assert(offsetof(GcLock, size) == 0xb0);
static_assert(offsetof(GcLock, mutex) == 0xb8);

// ~auto_buffer<shared_ptr<void>> inline (elements destroyed back to front).
inline void GcLockBufferDestroy(GcLock* lk) {
    std::uint8_t* p = lk->ptr;
    if (p == nullptr) return;
    std::uint64_t n = lk->size;
    if (n != 0) {
        std::uint8_t* lo = p - 0x10;
        std::uint8_t* hi = p + (n - 1) * 0x10;
        while (lo < hi) {
            SpCountedBase* pn = *reinterpret_cast<SpCountedBase**>(hi + 8);
            if (pn != nullptr && __atomic_sub_fetch(&pn->use_count, 1, __ATOMIC_ACQ_REL) == 0) {
                reinterpret_cast<CountedFn>(pn->vtable[2])(pn);
                if (__atomic_sub_fetch(&pn->weak_count, 1, __ATOMIC_ACQ_REL) == 0) {
                    void** vt = pn->vtable;
                    if (reinterpret_cast<void*>(vt[3]) == GB_G(void*, 0x140d05610)) {
                        reinterpret_cast<CountedFn>(vt[1])(pn);
                    } else {
                        reinterpret_cast<CountedFn>(vt[3])(pn);
                    }
                }
            }
            hi -= 0x10;
        }
        p = lk->ptr;
    }
    if (lk->cap > 10) sub_140af1ff0(p, lk->cap << 4);
}

// Local std::string built from a short literal; disposed on scope exit.
struct LocalStr {
    RawString s;
    LocalStr(const char* lit, std::uint64_t n) {
        s.p = s.buf;
        std::memcpy(s.buf, lit, n + 1);
        s.n = n;
    }
    ~LocalStr() noexcept(false) {
        if (s.p != s.buf) sub_140af1ff0(s.p, s.cap + 1);
    }
};

// Temporary boost::function: destroyed explicitly on the normal path, by the
// landing pad on unwinding.
struct TmpFnGuard {
    BFn* f;
    bool armed;
    ~TmpFnGuard() noexcept(false) {
        if (armed) BFnDestroy(f->vt, f->st);
    }
};

// Slot on the stack.  mode 1: inline ~function + tracked vector destructor
// (pads before the slot is complete), mode 2: the slot's out-of-line destructor.
struct SlotGuard {
    Signals2Slot* s;
    void (*dtor)(void*);
    int mode;
    ~SlotGuard() noexcept(false) {
        if (mode == 1) {
            BFnDestroy(s->function_vtable, s->function_storage);
            sub_140078310(s);
        } else if (mode == 2) {
            dtor(s);
        }
    }
};

struct VariantGuard {
    SlotTrackedVariant* v;
    bool armed;
    ~VariantGuard() noexcept(false) {
        if (armed) sub_140088570(v);
    }
};

// mode 1: before the locked call (only when the buffer exists), mode 2: during it.
struct LockGuard {
    GcLock* lk;
    int mode;
    ~LockGuard() noexcept(false) {
        if (mode == 1) {
            if (lk->ptr != nullptr) sub_140b6df20(lk);
        } else if (mode == 2) {
            sub_140088b80(lk);
        }
    }
};

inline void ZeroSlotHead(Signals2Slot* s) {
    s->tracked_begin = nullptr;
    s->tracked_end = nullptr;
    s->tracked_cap = nullptr;
    s->function_vtable = 0;
}

// m_conn = new connection (old one disconnected first, old weak count released).
inline void StoreConnection(void* self, std::uintptr_t off, const Conn& c) {
    sub_140006e40(&F<std::uint8_t>(self, off));
    SpCountedBase* old_pn = F<SpCountedBase*>(self, off + 8);
    F<void*>(self, off) = c.px;
    F<SpCountedBase*>(self, off + 8) = c.pn;
    WeakRelease(old_pn);
}

struct Vec2 {
    float x;
    float y;
};

struct Rect4 {
    float l, t, r, b;
};

struct Vec3 {
    float x, y, z;
};

struct Mat4 {
    float m[16];
};

inline float CeilInline(float x) {
    if (__builtin_fabsf(x) < 8388608.0f) {
        float t = static_cast<float>(static_cast<std::int32_t>(x));
        if (!(x <= t)) t = t + 1.0f;
        std::uint32_t tb, xb;
        std::memcpy(&tb, &t, 4);
        std::memcpy(&xb, &x, 4);
        tb |= xb & 0x80000000u;
        std::memcpy(&x, &tb, 4);
    }
    return x;
}

inline float FloorInline(float x) {
    if (__builtin_fabsf(x) < 8388608.0f) {
        float t = static_cast<float>(static_cast<std::int32_t>(x));
        if (!(t <= x)) t = t - 1.0f;
        std::uint32_t tb, xb;
        std::memcpy(&tb, &t, 4);
        std::memcpy(&xb, &x, 4);
        tb |= xb & 0x80000000u;
        std::memcpy(&x, &tb, 4);
    }
    return x;
}

inline float ClampMinOne(float v) {
    return (1.0f < v) ? v : 1.0f;
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x1402866e0: operator delete(p, 0x18).
void DeleteSize18(void* p) {
    sub_140af1ff0(p, 0x18);
}

// 0x1402866f0: destroy and free the 0x88-byte object owned at +0x10
// (two std::function members, a std::map with 0x150-byte nodes).
void DeleteOwnedObject88(void* self) {
    std::uint8_t* obj = F<std::uint8_t*>(self, 0x10);
    if (obj == nullptr) return;
    RawStdFunction* f2 = reinterpret_cast<RawStdFunction*>(obj + 0x50);
    if (f2->manager != nullptr) f2->manager(f2, f2, 3);
    RawStdFunction* f1 = reinterpret_cast<RawStdFunction*>(obj + 0x30);
    if (f1->manager != nullptr) f1->manager(f1, f1, 3);
    std::uint8_t* node = F<std::uint8_t*>(obj, 0x10);
    while (node != nullptr) {
        std::uint8_t* cur = node;
        sub_1406d8c50(F<void*>(node, 0x18));
        RawString* s2 = reinterpret_cast<RawString*>(cur + 0xf0);
        node = F<std::uint8_t*>(node, 0x10);
        if (s2->p != s2->buf) sub_140af1ff0(s2->p, s2->cap + 1);
        RawString* s1 = reinterpret_cast<RawString*>(cur + 0x40);
        if (s1->p != s1->buf) sub_140af1ff0(s1->p, s1->cap + 1);
        sub_140af1ff0(cur, 0x150);
    }
    sub_140af1ff0(obj, 0x88);
}

// 0x1402867c0: std::__uninitialized_move_a(deque_it first, deque_it last,
// deque_it result) -> result.  first and result are advanced in place.
DqIter* DequeUninitMove(DqIter* ret, DqIter* first, DqIter* last, DqIter* result) {
    DqElem* s = first->cur;
    DqElem* dlast = result->last;
    DqElem* lc = last->cur;
    DqElem* d = result->cur;
    if (s != lc) {
        for (;;) {
            DqElem* seg_end = lc;
            if (last->node != first->node) seg_end = first->last;
            std::int64_t src_n = seg_end - s;
            std::int64_t n = dlast - d;
            if (n > src_n) n = src_n;
            DqElem* send = s + n;
            if (send != s) {
                for (DqElem* p = s;; ++p) {
                    d->s.p = d->s.buf;
                    if (p->s.p != p->s.buf) {
                        d->s.p = p->s.p;
                        d->s.cap = p->s.cap;
                    } else {
                        std::memcpy(d->s.buf, p->s.buf,
                                    static_cast<std::uint32_t>(p->s.n + 1));
                    }
                    d->s.n = p->s.n;
                    std::int32_t a = p->a;
                    ++d;
                    p->s.p = p->s.buf;
                    p->s.buf[0] = 0;
                    p->s.n = 0;
                    d[-1].a = a;
                    d[-1].b = p->b;
                    d[-1].c = p->c;
                    if (send == p + 1) break;
                }
            }
            DqAdvance(first, n);
            DqAdvance(result, n);
            d = result->cur;
            dlast = result->last;
            s = first->cur;
            lc = last->cur;
            if (lc == s) break;
        }
    }
    ret->cur = d;
    ret->first = result->first;
    ret->node = result->node;
    ret->last = dlast;
    return ret;
}

// 0x140286b90: std::move(Elem* first, Elem* last, deque_it result) -> result.
DqIter* DequeMoveFromRange(DqIter* ret, DqElem* first, DqElem* last, DqIter* result) {
    std::int64_t rem = last - first;
    if (rem > 0) {
        do {
            std::int64_t n = result->last - result->cur;
            if (n > rem) n = rem;
            DqElem* d = result->cur;
            DqElem* end = first + n;
            for (DqElem* p = first; p != end; ++p, ++d) ElemMoveAssign(d, p);
            first = end;
            DqAdvance(result, n);
            rem -= n;
        } while (rem > 0);
    }
    ret->cur = result->cur;
    ret->first = result->first;
    ret->node = result->node;
    ret->last = result->last;
    return ret;
}

// 0x140286e00: std::move_backward(Elem* first, Elem* last, deque_it result) -> result.
DqIter* DequeMoveBackwardFromRange(DqIter* ret, DqElem* first, DqElem* last, DqIter* result) {
    std::int64_t rem = last - first;
    if (rem > 0) {
        for (;;) {
            DqElem* dend = result->cur;
            std::int64_t avail = result->cur - result->first;
            if (result->cur == result->first) {
                avail = kDqBuf;
                dend = result->node[-1] + kDqBuf;
            }
            std::int64_t n = (rem <= avail) ? rem : avail;
            DqElem* begin = last - n;
            DqElem* d = dend;
            for (DqElem* p = last; p != begin;) {
                --p;
                --d;
                ElemMoveAssign(d, p);
            }
            DqAdvance(result, -n);
            rem -= n;
            if (rem <= 0) break;
            last = begin;
        }
    }
    ret->cur = result->cur;
    ret->first = result->first;
    ret->last = result->last;
    ret->node = result->node;
    return ret;
}

// 0x140287090: thunk, dereferences its three arguments.
std::uint64_t CallWithDerefArgs(void** self, std::uint32_t* a, std::uint32_t* b) {
    return sub_140207ee0(*self, *a, *b);
}

// 0x1402870a0: forward a VariantList to the parent's "OnInput" function with
// the "pos2d" variable.
void ForwardOnInput(void* self, void* vlist) {
    void** holder = F<void**>(self, 0x10);
    if (holder == nullptr) return;
    void* entity = *holder;
    if (entity == nullptr || F<std::uint8_t>(self, 0x5c) != 0) return;
    LocalStr var("pos2d", 5);
    LocalStr fn("OnInput", 7);
    sub_1405ec030(entity, &fn.s, vlist, &var.s);
}

// 0x140287190: boost::function functor manager for a 24-byte functor stored
// in the small buffer (typeid at 0x140c14c40).
void FunctorManager24(std::uint64_t* in, std::uint64_t* out, std::uint32_t op) {
    if (op != 4) {
        if (op <= 1) {
            out[0] = in[0];
            out[1] = in[1];
            out[2] = in[2];
            return;
        }
        if (op == 2) return;
        if (op == 3) {
            bool same = sub_140a847f0(reinterpret_cast<const void*>(out[0]),
                                      GB_GP(const void, 0x140c14c40));
            out[0] = same ? reinterpret_cast<std::uint64_t>(in) : 0;
            return;
        }
    }
    out[0] = reinterpret_cast<std::uint64_t>(GB_GP(const void, 0x140c14c40));
    *reinterpret_cast<std::uint16_t*>(out + 1) = 0;
}

// 0x140287220: gt::DialogFrameClip "FilterOnRender": save the GL scissor state
// and clip to the target entity rectangle (inset by +0xa0).
void DialogFrameClip_FilterOnRender(void* self) {
    using GlEnum = void (*)(std::uint32_t);
    using GlIsEnabled = std::uint8_t (*)(std::uint32_t);
    using GlGetIntegerv = void (*)(std::uint32_t, std::int32_t*);
    using GlScissor = void (*)(std::int32_t, std::int32_t, std::int32_t, std::int32_t);

    sub_1405e3160();
    F<std::uint8_t>(self, 0xc8) = GB_G(GlIsEnabled, 0x140df4e58)(0xc11) != 0;
    GB_G(GlGetIntegerv, 0x140df4e38)(0xc10, &F<std::int32_t>(self, 0xb8));
    void* target = F<void*>(self, 0x98);
    F<std::uint8_t>(self, 0xc9) = 1;

    std::int32_t left = 0, right = 0, bottom = 0, top = 0;
    if (target != nullptr) {
        Vec2 pos;
        std::uint64_t zero_off = 0;
        sub_1405faf30(&pos, target, &zero_off);
        Vec2 size;
        sub_1405fa930(&size, F<void*>(self, 0x98));
        float inset = F<float>(self, 0xa0);
        float inset2 = inset + inset;
        if (size.x > inset2 && size.y > inset2) {
            Rect4 rect;
            rect.l = inset + pos.x;
            rect.t = pos.y + inset;
            rect.r = (size.x + pos.x) - inset;
            rect.b = (size.y + pos.y) - inset;
            Rect4 real;
            sub_1405c4890(&real, &rect);
            float l = real.l, t = real.t, r = real.r, b = real.b;
            std::uint8_t* app = static_cast<std::uint8_t*>(sub_140008d50());
            if (app[0x808] != 0) {
                std::int32_t orient = GB_G(std::int32_t, 0x140b9b230);
                float rad;
                float angle;
                Vec2 screen;
                if (static_cast<std::uint32_t>(orient - 2) <= 2u) {
                    static constexpr float kOrientDeg[3] = {180.0f, -90.0f, 90.0f};
                    angle = kOrientDeg[orient - 2];
                    while (0.0f > angle) angle = angle + 360.0f;
                    rad = (-3.14159274f * angle) / 180.0f;
                    std::int32_t gx = GB_G(std::int32_t, 0x140dee2b0);
                    std::int32_t gy = GB_G(std::int32_t, 0x140dee2b4);
                    if (static_cast<std::uint32_t>(orient - 3) > 1u) {
                        screen.x = static_cast<float>(gx);
                        screen.y = static_cast<float>(gy);
                    } else {
                        screen.x = static_cast<float>(gy);
                        screen.y = static_cast<float>(gx);
                    }
                } else {
                    screen.x = static_cast<float>(GB_G(std::int32_t, 0x140dee2b0));
                    screen.y = static_cast<float>(GB_G(std::int32_t, 0x140dee2b4));
                    rad = -0.0f;
                    angle = 0.0f;
                }
                struct {
                    float value;
                    std::uint32_t unit;
                } cl_angle;
                cl_angle.value = rad;
                Mat4 mat;
                sub_1406163e0(&mat, &cl_angle);
                std::int32_t deg = static_cast<std::int32_t>(angle);
                Mat4 M;
                if (deg == 180 || deg == 270 || deg == 90) {
                    Mat4 tr;
                    for (int i = 0; i < 16; ++i) tr.m[i] = 0.0f;
                    if (deg == 180) {
                        tr.m[12] = screen.x;
                        tr.m[13] = screen.y;
                    } else if (deg == 270) {
                        tr.m[12] = screen.x;
                    } else {
                        tr.m[13] = screen.y;
                    }
                    tr.m[0] = 1.0f;
                    tr.m[5] = 1.0f;
                    tr.m[10] = 1.0f;
                    tr.m[15] = 1.0f;
                    sub_1406162c0(&tr, &mat);
                    M = tr;
                } else {
                    M = mat;
                }
                Vec3 in1{l, t, 0.0f};
                Vec3 out1;
                sub_1406164c0(&out1, M.m[0], M.m[1], M.m[2], M.m[3], M.m[4], M.m[5], M.m[6],
                              M.m[7], M.m[8], M.m[9], M.m[10], M.m[11], M.m[12], M.m[13],
                              M.m[14], M.m[15], &in1);
                Vec3 in2{r, b, 0.0f};
                Vec3 out2;
                sub_1406164c0(&out2, M.m[0], M.m[1], M.m[2], M.m[3], M.m[4], M.m[5], M.m[6],
                              M.m[7], M.m[8], M.m[9], M.m[10], M.m[11], M.m[12], M.m[13],
                              M.m[14], M.m[15], &in2);
                t = (out2.y < out1.y) ? out2.y : out1.y;
                b = (out2.y > out1.y) ? out2.y : out1.y;
                l = (out2.x < out1.x) ? out2.x : out1.x;
                r = (out2.x > out1.x) ? out2.x : out1.x;
            }
            left = static_cast<std::int32_t>(CeilInline(l));
            right = static_cast<std::int32_t>(FloorInline(r));
            float gy = static_cast<float>(GB_G(std::int32_t, 0x140dee2b4));
            bottom = static_cast<std::int32_t>(CeilInline(gy - b));
            top = static_cast<std::int32_t>(FloorInline(gy - t));
        }
    }
    if (F<std::uint8_t>(self, 0xc8) != 0) {
        std::int32_t sx = F<std::int32_t>(self, 0xb8);
        if (left < sx) left = sx;
        std::int32_t ex = sx + F<std::int32_t>(self, 0xc0);
        if (right > ex) right = ex;
        std::int32_t sy = F<std::int32_t>(self, 0xbc);
        if (bottom < sy) bottom = sy;
        std::int32_t ey = sy + F<std::int32_t>(self, 0xc4);
        if (top > ey) top = ey;
    }
    GB_G(GlEnum, 0x140df4e08)(0xc11);
    std::int32_t h = top - bottom;
    std::int32_t w = right - left;
    GB_G(GlScissor, 0x140df4ec8)(left, bottom, w >= 0 ? w : 0, h >= 0 ? h : 0);
}

// 0x140287ba0: gt::DialogFrameClip "PostOnRender": restore the scissor state.
void DialogFrameClip_PostOnRender(void* self) {
    using GlEnum = void (*)(std::uint32_t);
    using GlScissor = void (*)(std::int32_t, std::int32_t, std::int32_t, std::int32_t);
    if (F<std::uint8_t>(self, 0xc9) == 0) return;
    sub_1405e3160();
    GB_G(GlScissor, 0x140df4ec8)(F<std::int32_t>(self, 0xb8), F<std::int32_t>(self, 0xbc),
                                 F<std::int32_t>(self, 0xc0), F<std::int32_t>(self, 0xc4));
    if (F<std::uint8_t>(self, 0xc8) != 0) {
        GB_G(GlEnum, 0x140df4e08)(0xc11);
    } else {
        GB_G(GlEnum, 0x140df4de8)(0xc11);
    }
    F<std::uint8_t>(self, 0xc9) = 0;
}

namespace {

// Connect bind(&cb, self, _1) to parent function `name` (group 1) with the
// component's weak self tracked (DialogFrameClip::OnAdd body, inlined twice).
void ConnectGroup1(void* self, void* parent_vars, const char* name, std::uint64_t name_len,
                   void* cb) {
    LocalStr str(name, name_len);
    void* fobj = sub_1405cff00(parent_vars, &str.s);
    BFn tmp;
    tmp.st[1] = 0;
    tmp.st[0] = reinterpret_cast<std::uint64_t>(cb);
    tmp.st[2] = reinterpret_cast<std::uint64_t>(self);
    tmp.vt = reinterpret_cast<std::uintptr_t>(GB_GP(char, 0x140c14c20)) | 1;
    Signals2Slot slot;
    ZeroSlotHead(&slot);
    SlotGuard sg{&slot, &sub_1400040b0, 1};
    TmpFnGuard tg{&tmp, true};
    sub_1400ab140(&tmp, &slot.function_vtable);
    tg.armed = false;
    BFnDestroy(tmp.vt, tmp.st);
    sub_140001b10(&slot, &F<std::uint8_t>(self, 8));
    sg.mode = 2;
    std::int32_t group = 1;
    Conn c;
    sub_140097750(&c, F<void*>(fobj, 0x18), &group, &slot);
    sg.mode = 0;
    WeakRelease(c.pn);
    sub_1400040b0(&slot);
}

}  // namespace

// 0x140287c20: gt::DialogFrameClip::OnAdd(Entity*).
void DialogFrameClip_OnAdd(void* self, void* parent) {
    void* target = F<void*>(self, 0x98);
    F<void*>(self, 0x38) = parent;
    F<std::int32_t>(parent, 0xdc) += 1;
    {
        BFn tmp;
        tmp.st[0] = reinterpret_cast<std::uint64_t>(self);
        tmp.vt = reinterpret_cast<std::uintptr_t>(GB_GP(char, 0x140c14c10)) | 1;
        Signals2Slot slot;
        ZeroSlotHead(&slot);
        SlotGuard sg{&slot, &sub_140003e80, 1};
        TmpFnGuard tg{&tmp, true};
        sub_1400aaf90(&tmp, &slot.function_vtable);
        tg.armed = false;
        BFnDestroy(tmp.vt, tmp.st);
        sg.mode = 2;
        Conn c;
        sub_14008a020(&c, F<void*>(target, 0x18), &slot);
        sg.mode = 0;
        StoreConnection(self, 0xa8, c);
        sub_140003e80(&slot);
    }
    void* vars = &F<std::uint8_t>(parent, 0x78);
    ConnectGroup1(self, vars, "FilterOnRender", 14, GB_GP(void, 0x140287220));
    ConnectGroup1(self, vars, "PostOnRender", 12, GB_GP(void, 0x140287ba0));
}

namespace {

// DialogViewportFollow: parent size2d = max(target size2d - offset(+0xa0), 1).
inline void FollowTargetSize(void* self, void* target) {
    Vec2 ts;
    sub_1405fa930(&ts, target);
    float y = ts.y - F<float>(self, 0xa4);
    float x = ts.x - F<float>(self, 0xa0);
    Vec2 want;
    want.y = ClampMinOne(y);
    want.x = ClampMinOne(x);
    Vec2 cur;
    sub_1405fa930(&cur, F<void*>(self, 0x38));
    if (want.x != cur.x || want.y != cur.y) sub_1405faa00(F<void*>(self, 0x38), &want);
}

}  // namespace

// 0x1402881c0: gt::DialogViewportFollow size2d change callback.
void DialogViewportFollow_OnTargetSize(void* self) {
    void* target = F<void*>(self, 0x98);
    if (target == nullptr) return;
    FollowTargetSize(self, target);
}

// 0x140288280: gt::DialogViewportFollow::OnAdd(Entity*).
void DialogViewportFollow_OnAdd(void* self, void* parent) {
    void* target = F<void*>(self, 0x98);
    F<void*>(self, 0x38) = parent;
    {
        BFn tmp;
        tmp.st[0] = reinterpret_cast<std::uint64_t>(self);
        tmp.vt = reinterpret_cast<std::uintptr_t>(GB_GP(char, 0x140c14bf0)) | 1;
        Signals2Slot slot;
        ZeroSlotHead(&slot);
        SlotGuard sg{&slot, &sub_140003e80, 1};
        TmpFnGuard tg{&tmp, true};
        sub_1400aaf90(&tmp, &slot.function_vtable);
        tg.armed = false;
        BFnDestroy(tmp.vt, tmp.st);
        sg.mode = 2;
        Conn c;
        sub_14008a020(&c, F<void*>(target, 0x18), &slot);
        sg.mode = 0;
        StoreConnection(self, 0xb8, c);
        sub_140003e80(&slot);
    }
    {
        LocalStr str("size2d", 6);
        void* var = sub_1405cfad0(&F<std::uint8_t>(F<void*>(self, 0x98), 0x78), &str.s);
        std::uint8_t* sig = static_cast<std::uint8_t*>(sub_140623680(var));
        BFn tmp;
        tmp.st[1] = 0;
        tmp.st[0] = reinterpret_cast<std::uint64_t>(GB_GP(void, 0x1402881c0));
        tmp.st[2] = reinterpret_cast<std::uint64_t>(self);
        tmp.vt = reinterpret_cast<std::uintptr_t>(GB_GP(char, 0x140c14c00)) | 1;
        Signals2Slot slot;
        ZeroSlotHead(&slot);
        SlotGuard sg{&slot, &sub_1400f9330, 1};
        TmpFnGuard tg{&tmp, true};
        sub_14010e220(&tmp, &slot.function_vtable);
        tg.armed = false;
        BFnDestroy(tmp.vt, tmp.st);
        sub_140001b10(&slot, &F<std::uint8_t>(self, 8));
        sg.mode = 2;
        Conn c;
        sub_14010eac0(&c, F<void*>(sig, 8), &slot);
        sg.mode = 0;
        StoreConnection(self, 0xa8, c);
        sub_1400f9330(&slot);
    }
    void* target2 = F<void*>(self, 0x98);
    if (target2 == nullptr) return;
    FollowTargetSize(self, target2);
}

namespace {

// Inlined signal::connect(slot, at_back) on the parent's "OnRender" function
// with the component's weak self tracked (ClientLuaDialogDefault*Frame::OnAdd).
void ConnectOnRender(void* self, void* parent, void* cb, std::uint64_t fn_vtable_va_runtime) {
    LocalStr str("OnRender", 8);
    void* fobj = sub_1405cff00(&F<std::uint8_t>(parent, 0x78), &str.s);
    BFn tmp;
    tmp.st[1] = 0;
    tmp.st[0] = reinterpret_cast<std::uint64_t>(cb);
    tmp.st[2] = reinterpret_cast<std::uint64_t>(self);
    tmp.vt = static_cast<std::uintptr_t>(fn_vtable_va_runtime) | 1;
    Signals2Slot slot;
    ZeroSlotHead(&slot);
    SlotGuard sg{&slot, &sub_1400040b0, 1};
    {
        TmpFnGuard tg{&tmp, true};
        sub_1400ab140(&tmp, &slot.function_vtable);
        tg.armed = false;
        BFnDestroy(tmp.vt, tmp.st);
    }
    // slot.track(weak_ptr at self+8)
    {
        void* px = F<void*>(self, 8);
        SpCountedBase* pn = F<SpCountedBase*>(self, 0x10);
        if (pn != nullptr) __atomic_add_fetch(&pn->weak_count, 1, __ATOMIC_ACQ_REL);
        SlotTrackedVariant var;
        var.which = 0;
        var.foreign_impl = px;
        var.weak_count_p = pn;
        VariantGuard vg{&var, true};
        sub_140088600(&slot, &var);
        vg.armed = false;
        sub_140088570(&var);
    }
    sg.mode = 2;
    void* impl = F<void*>(fobj, 0x18);
    std::int32_t pos = 2;
    GcLock lk;
    lk.ptr = lk.storage;
    lk.cap = 10;
    lk.size = 0;
    lk.mutex = F<void*>(impl, 0x18);
    Conn c;
    {
        LockGuard lg{&lk, 1};
        EnterCriticalSection(lk.mutex);
        lg.mode = 2;
        sub_1400a9470(&c, impl, &lk, &pos, &slot);
        lg.mode = 0;
    }
    sg.mode = 0;
    LeaveCriticalSection(lk.mutex);
    GcLockBufferDestroy(&lk);
    WeakRelease(c.pn);
    sub_1400040b0(&slot);
}

}  // namespace

// 0x1402886e0: gt::ClientLuaDialogDefaultFrame::OnAdd(Entity*).
void ClientLuaDialogDefaultFrame_OnAdd(void* self, void* parent) {
    F<void*>(self, 0x38) = parent;
    ConnectOnRender(self, parent, GB_GP(void, 0x14028f3e0),
                    reinterpret_cast<std::uint64_t>(GB_GP(char, 0x140c14be0)));
}

// 0x140288a80: gt::ClientLuaDialogDefaultBitmapFrame::OnAdd(Entity*).
void ClientLuaDialogDefaultBitmapFrame_OnAdd(void* self, void* parent) {
    F<void*>(self, 0x38) = parent;
    std::uint8_t* app = static_cast<std::uint8_t*>(sub_140008d50());
    std::uint8_t* surf;
    {
        LocalStr str("asset", 5);
        void* mgr = app + 0x810;
        std::uint8_t* var = static_cast<std::uint8_t*>(sub_1405cfad0(&F<std::uint8_t>(self, 0x40), &str.s));
        surf = static_cast<std::uint8_t*>(sub_1405d58c0(mgr, var + 0x20, 1));
        F<void*>(self, 0x98) = surf;
    }
    surf = F<std::uint8_t*>(self, 0x98);
    if (surf != nullptr && F<std::int32_t>(surf, 0x74) == 1) {
        F<std::uint64_t>(surf, 0x74) = 0x300000003ull;
        float fx = static_cast<float>(F<std::int32_t>(surf, 0x24) / 3);
        float fy = static_cast<float>(F<std::int32_t>(surf, 0x28) / 3);
        F<float>(surf, 0x7c) = fx;
        F<float>(surf, 0x80) = fy;
    }
    ConnectOnRender(self, parent, GB_GP(void, 0x14028f9a0),
                    reinterpret_cast<std::uint64_t>(GB_GP(char, 0x140c14bd0)));
}

// 0x140288f20: std::copy(Elem* first, Elem* last, deque_it result) -> result.
DqIter* DequeCopyFromRange(DqIter* ret, DqElem* first, DqElem* last, DqIter* result) {
    std::int64_t rem = last - first;
    DqElem* d = result->cur;
    DqElem* dlast = result->last;
    DqElem* dfirst;
    if (rem > 0) {
        for (;;) {
            std::int64_t n = dlast - d;
            if (n > rem) n = rem;
            DqElem* end = first + n;
            if (end != first) {
                for (DqElem* p = first; p != end;) {
                    DqElem* dd = d;
                    DqElem* pp = p;
                    ++p;
                    ++d;
                    sub_140ad2440(&dd->s, &pp->s);
                    d[-1].a = p[-1].a;
                    d[-1].b = p[-1].b;
                    d[-1].c = p[-1].c;
                }
                d = result->cur;
            }
            first = end;
            DqAdvance(result, n);
            d = result->cur;
            dlast = result->last;
            rem -= n;
            if (rem <= 0) break;
        }
        dfirst = result->first;
    } else {
        dfirst = result->first;
    }
    ret->cur = d;
    ret->first = dfirst;
    ret->last = dlast;
    ret->node = result->node;
    return ret;
}

// 0x1402890c0: _Deque_iterator::operator+=(n); returns the new cur.
DqElem* DequeIterAdvance(DqIter* it, std::int64_t n) {
    return DqAdvance(it, n);
}

namespace {

struct UninitCopyGuard {
    DqElem* start;
    DqElem* start_last;
    DqElem** start_node;
    DqElem** cur;
    bool armed;
    ~UninitCopyGuard() noexcept(false) {
        if (!armed) return;
        DqElem* p = start;
        DqElem* plast = start_last;
        DqElem** pnode = start_node;
        while (p != *cur) {
            sub_140acf650(&p->s);
            ++p;
            if (p == plast) {
                p = pnode[1];
                plast = p + kDqBuf;
                ++pnode;
            }
        }
    }
};

}  // namespace

// 0x140289170: std::__uninitialized_copy_a(deque_it first, deque_it last,
// deque_it result) -> result, with the iterators passed as scalars (LTO clone).
DqIter* DequeUninitCopy(DqIter* ret, DqElem* s, DqElem* s_first, DqElem* s_last,
                        DqElem** s_node, DqElem* e, DqElem* e_first, DqElem* e_last,
                        DqElem** e_node, DqElem* d, DqElem* d_first, DqElem* d_last,
                        DqElem** d_node) {
    (void)s_first;
    (void)e_first;
    (void)e_last;
    (void)e_node;
    UninitCopyGuard guard{d, d_last, d_node, &d, true};
    while (s != e) {
        std::uint64_t len = s->s.n;
        char* dst = d->s.buf;
        d->s.p = dst;
        const char* src = s->s.p;
        std::uint64_t tmp = len;
        std::uint64_t res_len;
        if (len > 0xf) {
            dst = static_cast<char*>(sub_140ad2550(&d->s, &tmp, 0));
            d->s.p = dst;
            d->s.cap = tmp;
            if (tmp == 0) {
                dst[0] = src[0];
                res_len = tmp;
            } else if (tmp + 1 == 0) {
                res_len = ~std::uint64_t{0};
            } else {
                std::memcpy(dst, src, tmp + 1);
                res_len = tmp;
            }
        } else if (len == 0) {
            dst[0] = src[0];
            res_len = tmp;
        } else {
            std::memcpy(dst, src, len + 1);
            res_len = tmp;
        }
        d->s.n = res_len;
        d->a = s->a;
        ++s;
        d->b = s[-1].b;
        d->c = s[-1].c;
        if (s == s_last) {
            s = s_node[1];
            ++s_node;
            s_last = s + kDqBuf;
        }
        ++d;
        if (d == d_last) {
            d_first = d_node[1];
            ++d_node;
            d_last = d_first + kDqBuf;
            d = d_first;
        }
    }
    guard.armed = false;
    ret->cur = d;
    ret->first = d_first;
    ret->last = d_last;
    ret->node = d_node;
    return ret;
}

// 0x140289360: copy the string of the first argument's variant into +0x60 when
// it is still empty.
void AssignVariantStringIfEmpty(void* self, void* arg) {
    void** holder = F<void**>(self, 0x10);
    if (holder == nullptr || *holder == nullptr || F<std::uint8_t>(self, 0x5c) != 0 ||
        F<std::uint64_t>(self, 0x68) != 0) {
        return;
    }
    std::uint8_t* e;
    if (F<std::int32_t>(arg, 0x48) == 0) {
        void* d = F<void*>(arg, 0x88);
        F<std::int32_t>(arg, 0x48) = 6;
        F<void*>(arg, 0x50) = nullptr;
        if (d == nullptr) return;
        sub_140088ca0(F<void*>(d, 8), &F<std::uint8_t>(arg, 0x48));
    }
    e = F<std::uint8_t*>(arg, 0x50);
    if (e == nullptr) return;
    RawString tmp;
    tmp.p = tmp.buf;
    sub_1400883a0(&tmp, F<void*>(e, 0x28), F<std::uint64_t>(e, 0x30));
    StrMoveAssign(reinterpret_cast<RawString*>(&F<std::uint8_t>(self, 0x60)), &tmp);
    if (tmp.p != tmp.buf) sub_140af1ff0(tmp.p, tmp.cap + 1);
}

// 0x140289520: allocate n zeroed pointers.
void* AllocZeroedPointers(std::uint64_t n) {
    if ((n >> 60) == 0) {
        std::uint64_t bytes = n * 8;
        void* p = sub_140af2030(bytes);
        return std::memset(p, 0, bytes);
    }
    if ((n >> 61) != 0) sub_140b99880();
    sub_140b99840();
}

// 0x140289570: std::_Deque_base::_M_initialize_map(num_elements).
void DequeInitializeMap(Deque* dq, std::uint64_t num_elements) {
    std::uint64_t num_nodes = num_elements / 10u + 1;
    std::uint64_t map_size = num_elements / 10u + 3;
    if (map_size < 8) map_size = 8;
    dq->map_size = map_size;
    DqElem** map = static_cast<DqElem**>(sub_140af2030(map_size * 8));
    dq->map = map;
    DqElem** nstart = map + ((map_size - num_nodes) >> 1);
    DqElem** nfinish = nstart + num_nodes;
    try {
        DqElem** cur = nstart;
        try {
            for (; cur < nfinish; ++cur) *cur = static_cast<DqElem*>(sub_140af2030(0x1e0));
        } catch (...) {
            for (DqElem** n = nstart; n < cur; ++n) sub_140af1ff0(*n, 0x1e0);
            throw;
        }
    } catch (...) {
        sub_140af1ff0(dq->map, dq->map_size * 8);
        dq->map = nullptr;
        dq->map_size = 0;
        throw;
    }
    DqElem* sfirst = *nstart;
    DqElem* ffirst = nfinish[-1];
    dq->start.node = nstart;
    dq->finish.first = ffirst;
    dq->start.last = sfirst + kDqBuf;
    dq->finish.node = nfinish - 1;
    dq->finish.last = ffirst + kDqBuf;
    dq->start.cur = sfirst;
    dq->start.first = sfirst;
    dq->finish.cur = ffirst + (num_elements % 10u);
}

// 0x1402896d0: std::deque::_M_reallocate_map(nodes_to_add, add_at_front).
void DequeReallocateMap(Deque* dq, std::uint64_t nodes_to_add, bool add_at_front) {
    std::uint64_t map_size = dq->map_size;
    DqElem** old_start = dq->start.node;
    DqElem** old_finish = dq->finish.node;
    std::int64_t span = reinterpret_cast<std::uint8_t*>(old_finish) -
                        reinterpret_cast<std::uint8_t*>(old_start);
    std::uint64_t new_num_nodes = nodes_to_add + static_cast<std::uint64_t>(span >> 3) + 1;
    std::int64_t bytes = reinterpret_cast<std::uint8_t*>(old_finish + 1) -
                         reinterpret_cast<std::uint8_t*>(old_start);
    DqElem** new_nstart;
    if (new_num_nodes * 2 < map_size) {
        std::uint64_t off = ((map_size - new_num_nodes) >> 1) * 8;
        if (add_at_front) off += nodes_to_add * 8;
        new_nstart = reinterpret_cast<DqElem**>(reinterpret_cast<std::uint8_t*>(dq->map) + off);
        if (new_nstart < old_start) {
            if (bytes > 8) {
                std::memmove(new_nstart, old_start, static_cast<std::uint64_t>(bytes));
            } else if (bytes == 8) {
                *new_nstart = *old_start;
            }
        } else {
            DqElem** dst = reinterpret_cast<DqElem**>(
                reinterpret_cast<std::uint8_t*>(new_nstart) + span + 8 - bytes);
            if (bytes > 8) {
                std::memmove(dst, old_start, static_cast<std::uint64_t>(bytes));
            } else if (bytes == 8) {
                *dst = *old_start;
            }
        }
    } else {
        std::uint64_t grow = (map_size >= nodes_to_add) ? map_size : nodes_to_add;
        std::uint64_t new_map_size = map_size + grow + 2;
        DqElem** new_map = static_cast<DqElem**>(sub_140af2030(new_map_size * 8));
        std::uint64_t off = ((new_map_size - new_num_nodes) >> 1) * 8;
        if (add_at_front) off += nodes_to_add * 8;
        new_nstart = reinterpret_cast<DqElem**>(reinterpret_cast<std::uint8_t*>(new_map) + off);
        if (bytes > 8) {
            std::memmove(new_nstart, old_start, static_cast<std::uint64_t>(bytes));
        } else if (bytes == 8) {
            *new_nstart = *old_start;
        }
        sub_140af1ff0(dq->map, map_size * 8);
        dq->map = new_map;
        dq->map_size = new_map_size;
    }
    DqElem* sfirst = *new_nstart;
    dq->start.first = sfirst;
    dq->start.node = new_nstart;
    DqElem** fnode = reinterpret_cast<DqElem**>(reinterpret_cast<std::uint8_t*>(new_nstart) + span);
    dq->start.last = sfirst + kDqBuf;
    DqElem* ffirst = *fnode;
    dq->finish.node = fnode;
    dq->finish.first = ffirst;
    dq->finish.last = ffirst + kDqBuf;
}

// 0x140289890: std::deque::_M_new_elements_at_front(new_elems).
void DequeNewElementsAtFront(Deque* dq, std::uint64_t new_elems) {
    DqElem** fnode = dq->finish.node;
    DqElem** snode = dq->start.node;
    std::uint64_t nodes = static_cast<std::uint64_t>(fnode - snode) - 1 + (fnode == nullptr ? 1 : 0);
    std::uint64_t size = static_cast<std::uint64_t>(dq->finish.cur - dq->finish.first) + nodes * 10 +
                         static_cast<std::uint64_t>(dq->start.last - dq->start.cur);
    if (0x2aaaaaaaaaaaaaaull - size < new_elems) {
        sub_140b99a30(GB_GP(const char, 0x140c14580));  // "deque::_M_new_elements_at_front"
    }
    std::uint64_t new_nodes = (new_elems + 9) / 10u;
    if (static_cast<std::uint64_t>(snode - dq->map) < new_nodes) {
        sub_1402896d0(dq, new_nodes, true);
        snode = dq->start.node;
    }
    std::uint64_t i = 1;
    DqElem** slot = snode - 1;
    try {
        for (;;) {
            *slot = static_cast<DqElem*>(sub_140af2030(0x1e0));
            --slot;
            if (new_nodes == i) break;
            ++i;
        }
    } catch (...) {
        for (std::uint64_t j = 1; j != i; ++j) sub_140af1ff0(dq->start.node[-static_cast<std::int64_t>(j)], 0x1e0);
        throw;
    }
}

}  // namespace gt::ui

GB_HOOK(0x1402866e0, gt::ui::DeleteSize18)
GB_HOOK(0x1402866f0, gt::ui::DeleteOwnedObject88)
GB_HOOK(0x1402867c0, gt::ui::DequeUninitMove)
GB_HOOK(0x140286b90, gt::ui::DequeMoveFromRange)
GB_HOOK(0x140286e00, gt::ui::DequeMoveBackwardFromRange)
GB_HOOK(0x140287090, gt::ui::CallWithDerefArgs)
GB_HOOK(0x1402870a0, gt::ui::ForwardOnInput)
GB_HOOK(0x140287190, gt::ui::FunctorManager24)
GB_HOOK(0x140287220, gt::ui::DialogFrameClip_FilterOnRender)
GB_HOOK(0x140287ba0, gt::ui::DialogFrameClip_PostOnRender)
GB_HOOK(0x140287c20, gt::ui::DialogFrameClip_OnAdd)
GB_HOOK(0x1402881c0, gt::ui::DialogViewportFollow_OnTargetSize)
GB_HOOK(0x140288280, gt::ui::DialogViewportFollow_OnAdd)
GB_HOOK(0x1402886e0, gt::ui::ClientLuaDialogDefaultFrame_OnAdd)
GB_HOOK(0x140288a80, gt::ui::ClientLuaDialogDefaultBitmapFrame_OnAdd)
GB_HOOK(0x140288f20, gt::ui::DequeCopyFromRange)
GB_HOOK(0x1402890c0, gt::ui::DequeIterAdvance)
GB_HOOK(0x140289170, gt::ui::DequeUninitCopy)
GB_HOOK(0x140289360, gt::ui::AssignVariantStringIfEmpty)
GB_HOOK(0x140289520, gt::ui::AllocZeroedPointers)
GB_HOOK(0x140289570, gt::ui::DequeInitializeMap)
GB_HOOK(0x1402896d0, gt::ui::DequeReallocateMap)
GB_HOOK(0x140289890, gt::ui::DequeNewElementsAtFront)
