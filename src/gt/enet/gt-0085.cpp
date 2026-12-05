// Batch gt-0085 (index 84): gt-app functions 0x14016c370..0x14016155d.
// Translated from out/cache/text.dis with the ida-full Hex-Rays output as a
// guide; the exception tables (.xdata LSDA) were decoded to place cleanup
// pads and catch clauses.
//
// Contents:
//   * small std::function invokers of lambdas over a large game object
//     (fields at +0xa38 .. +0x3330 reached with F<>, no owner header yet);
//   * 0x14016c5c0 / 0x14016c8c0: lazy creation of a 0x2c0-byte object
//     (ctor 0x1403f0820) held through a heap unique_ptr box at +0x3298;
//   * 0x14016cbc0 / 0x14016ce30: native item audio cache refresh lambdas,
//     try { ... } catch (const std::invalid_argument&) { ... };
//   * std::vector<char> _M_default_append / _M_range_insert /
//     _M_realloc_append, a std::deque<T(0x168)> _M_destroy_data_aux and a
//     std::map<std::string,...> _M_get_insert_unique_pos (key as data/len);
//   * five boost::signals2::signal_impl<...>::operator() instances
//     (0x14016dd30, 0x14016e700, 0x14016f110, 0x14016fab0, 0x1401704c0),
//     implemented by one template (boost 1.8x signal_template.hpp:
//     garbage-collecting lock + nolock_cleanup_connections(lock,false,1),
//     slot_call_iterator_cache, invocation_janitor, optional_last_value<void>
//     combiner with catch(const expired_slot&));
//   * singleton accessors of the 0x115f0-byte object at *(0x140d04b70);
//   * std::function managers of NativeConnectMenu::HandleTankPacket lambdas.
//
// Typed catch clauses: the original catches std::invalid_argument and
// boost::signals2::expired_slot.  GCC on mingw emits the catch typeinfo as
// COMDAT in this object; that typeinfo refers to the libsupc++ vtables of
// __cxxabiv1::__class_type_info / __si_class_type_info, which are not mapped
// in include/gb/orig_symbols.ld.  They are provided below as link-once copies
// whose slots point at the ORIGINAL runtime functions (vtables read from the
// release image at 0x140d10e70 / 0x140d10fb0), so the original personality
// routine and __do_catch run unchanged; types match by name (mingw
// type_info::operator== uses strcmp).
#include <cstddef>
#include <cstdint>
#include <stdexcept>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

namespace boost {
namespace signals2 {
// Only used as a catch type; layout/members are never touched.
class expired_slot {
public:
    virtual ~expired_slot();
};
}  // namespace signals2
}  // namespace boost

// Link-once copies of the libsupc++ type_info vtables (offset-to-top,
// typeinfo, 9 virtual slots) pointing at the original runtime.
#define GB85_VT(SYM, A, B, C, D, E, F, G, H, I, J)                                         \
    ".section .rdata$" SYM ",\"dr\"\n\t.linkonce discard\n\t.p2align 4\n\t.globl " SYM       \
    "\n" SYM ":\n\t.quad 0\n"                                                               \
    "\t.quad gb_image_base+" A "\n\t.quad gb_image_base+" B "\n\t.quad gb_image_base+" C     \
    "\n\t.quad gb_image_base+" D "\n\t.quad gb_image_base+" E "\n\t.quad gb_image_base+" F   \
    "\n\t.quad gb_image_base+" G "\n\t.quad gb_image_base+" H "\n\t.quad gb_image_base+" I   \
    "\n\t.quad gb_image_base+" J "\n"
asm(GB85_VT("_ZTVN10__cxxabiv117__class_type_infoE", "0xd0c5d0", "0xa26bc0", "0xa26b90", "0xa847e0",
            "0xa847e0", "0xa293a0", "0xa29440", "0xa29410", "0xa294d0", "0xa29550")
        GB85_VT("_ZTVN10__cxxabiv120__si_class_type_infoE", "0xd0c660", "0xa26ce0", "0xa26cb0",
                "0xa847e0", "0xa847e0", "0xa293a0", "0xa29440", "0xa29860", "0xa298b0", "0xa299c0")
            "\t.text\n");
#undef GB85_VT

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                           // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                   // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                           // __cxa_allocate_exception
void sub_140af2410(void* ex);                                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);   // __cxa_throw
void sub_140aa5ba0(void* self, const char* msg);                   // std::logic_error(const char*)
void sub_140aa5e20(void* self);                                    // ~logic_error
[[noreturn]] void sub_140b99a30(const char* what);                 // std::__throw_length_error
[[noreturn]] void sub_140b99cb0();                                 // std::__throw_bad_function_call
void sub_140acf650(void* str);                                     // string::_M_dispose
void sub_140075c40(void* str, const char* s, void* alloc);         // string(const char*, const alloc&)
void sub_1400883a0(void* str, const char* p, std::uint64_t n);     // string::_M_construct(p, p + n)
void sub_140abd5c0(void* self, const char* what);                  // std::runtime_error(const char*)
void sub_140abd840(void* self);                                    // ~runtime_error
[[noreturn]] void sub_140b709f0(void* e);                          // boost::throw_exception(bad_function_call)
void* sub_140aec1b0(void* node);                                   // _Rb_tree_decrement
void* gb85_memcpy(void* d, const void* s, std::uint64_t n) __asm__("memcpy");
void* gb85_memmove(void* d, const void* s, std::uint64_t n) __asm__("memmove");
void* gb85_memset(void* d, int c, std::uint64_t n) __asm__("memset");
int gb85_memcmp(const void* a, const void* b, std::uint64_t n) __asm__("memcmp");
__declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);

// boost::signals2 / boost::detail helpers
void sub_140001a90(void* count);                                   // sp_counted_base::release
void sub_1400014a0(void* count);                                   // sp_counted_base::destroy (default)
void sub_140088b80(void* lock);                                    // ~garbage_collecting_lock<mutex>
void sub_140b6df20(void* lock);                                    // ~auto_buffer of a gc lock (pad)
void sub_1400888e0(void* body, void* lock);                        // connection_body::dec_slot_refcount
void sub_140001bd0(void* lock);                                    // ~garbage_collecting_lock<body>
void sub_1400b1820(void* tracked);                                 // ~auto_buffer<void_shared_ptr_variant>
void sub_140006cb0(void* body);                                    // connection_body_base::disconnect
// slot_call_iterator_t::lock_next_callable instances
void sub_1401808e0(void* it);
void sub_140181190(void* it);
void sub_140181a40(void* it);
void sub_1401822f0(void* it);
void sub_140182ba0(void* it);
// grouped_list::erase(group_key const&, iterator const&) instances
void* sub_1400ca420(void* gl, void* key, void** it);
void* sub_1400c93a0(void* gl, void* key, void** it);
void* sub_1400bf8a0(void* gl, void* key, void** it);
void* sub_1400beda0(void* gl, void* key, void** it);
void* sub_1400b3890(void* gl, void* key, void** it);
// make_shared<invocation_state>(other, connections) instances
void* sub_1400bb7c0(void* out, void* other, void* conns);
void* sub_1400bad40(void* out, void* other, void* conns);
void* sub_1400b94c0(void* out, void* other, void* conns);
void* sub_1400b6cd0(void* out, void* other, void* conns);
void* sub_1400b3e10(void* out, void* other, void* conns);

// original game code
void sub_140134fd0(void* obj);
int sub_14073eba0(void* e, int kind);
bool sub_14073eb40(void* e, int kind);
int sub_140747d80(void* tbl, std::uint32_t idx, int flag);
void sub_140089660(void* signal);                                  // signal<void()>::operator()
void sub_140164b00(void* p, int v);
void sub_140165480(void* p, std::uint32_t a, std::uint32_t b, std::uint32_t c, int flag);
void sub_140165ea0(void* p, std::uint32_t a, std::uint32_t b, std::uint32_t c);
void sub_1403f0820(void* self);                                    // ctor of the 0x2c0-byte object
void sub_1403eb9e0(void* tree, void* node);                        // _Rb_tree::_M_erase (node 0x58)
void sub_140622840(void* self);                                    // base dtor of the 0x2c0-byte object
void sub_1407c78e0(std::uint32_t id, void* s1, void* s2, void* a4, void* a5);
void* sub_14030d300();
bool sub_140319960(void* sys, void* fn, void* key);
void sub_14016cbc0(void* functor);                                 // (this batch) invoker of the heap lambda
void* sub_140128e40(void* obj, void* a2, void* a3, float f);
void sub_140160450(void* vec, void* a2, void* a3);                 // vector<pair<string,string>>::_M_realloc_insert
char* sub_140008d50();                                             // singleton accessor (0x115f0 object)
std::int32_t sub_1405bf190();
void sub_1405ee5e0(void* obj, std::uint32_t a, std::uint32_t b, float f, std::int32_t c);
void sub_1400111d0(void* self);                                    // ctor of the 0x115f0-byte singleton
void sub_14016dd30(void** self, std::int32_t a2, std::uint8_t a3);
void sub_14016e700(void** self, std::int32_t a2, void* a3, void* a4, void* a5);
}

namespace gt::enet {
namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using i32 = std::int32_t;
using u64 = std::uint64_t;
using gt::enet::RawStdFunction;
using gt::enet::RawString;

template <class T>
inline T& F(const void* base, std::uintptr_t off) {
    return GB_FIELD(T, const_cast<void*>(base), off);
}

// std::string destructor as inlined by the original (sized delete).
inline void StrDispose(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// std::function invocation: check manager, call invoker.
template <class Sig>
inline Sig* FnInvoker(RawStdFunction* f) {
    if (f->manager == nullptr) sub_140b99cb0();
    return reinterpret_cast<Sig*>(f->invoker);
}

struct StrDisposeOnUnwind {
    RawString* s;
    bool armed = true;
    ~StrDisposeOnUnwind() {
        if (armed) sub_140acf650(s);
    }
};

// Catch handler body of the item audio cache lambdas (both 0x14016cbc0 and the
// inlined copy in 0x14016ce30).  `fns` is the third capture.
void RefreshItemDataHandler(char* const* cap) {
    char* fns = cap[2];
    i32 v = FnInvoker<i32(void*)>(&F<RawStdFunction>(fns, 0x140))(&F<RawStdFunction>(fns, 0x140));
    RawString s;
    std::uint8_t alloc_tmp[8];
    sub_140075c40(&s, GB_GP(const char, 0x140be07b1), alloc_tmp);  // "action|refresh_item_data\n"
    {
        StrDisposeOnUnwind sg{&s};
        i32 kind = 2;
        i32 val = v;
        RawStdFunction* f160 = &F<RawStdFunction>(fns, 0x160);
        FnInvoker<void(void*, i32*, RawString*, i32*)>(f160)(f160, &kind, &s, &val);
        sg.armed = false;
    }
    sub_140acf650(&s);
    RawStdFunction* fe0 = &F<RawStdFunction>(cap[2], 0xe0);
    FnInvoker<void(void*)>(fe0)(fe0);
    RawStdFunction* f100 = &F<RawStdFunction>(cap[2], 0x100);
    FnInvoker<void(void*)>(f100)(f100);
    char* f120o = cap[2];
    u8 b35 = 1, b36 = 1, b37 = 1;
    i32 i40 = 0, i60 = 0;
    RawStdFunction* f120 = &F<RawStdFunction>(f120o, 0x120);
    FnInvoker<void(void*, u8*, u8*, i32*, i32*, u8*)>(f120)(f120, &b35, &b36, &i40, &i60, &b37);
}

// Body of the heap lambda: cap = {obj, a4, fns}.
void ItemAudioCacheBody(char* const* cap) {
    try {
        char* obj = cap[0];
        void* a5 = cap[2];
        void* a4 = cap[1];
        RawString s1;
        s1.p = s1.buf;
        sub_1400883a0(&s1, F<char*>(obj, 0x3320), F<u64>(obj, 0x3328));
        StrDisposeOnUnwind g1{&s1};
        RawString s2;
        s2.p = s2.buf;
        sub_1400883a0(&s2, F<char*>(cap[0], 0x3300), F<u64>(cap[0], 0x3308));
        StrDisposeOnUnwind g2{&s2};
        sub_1407c78e0(F<u32>(cap[0], 0x32b8), &s2, &s1, a4, a5);
        g2.armed = false;
        g1.armed = false;
        StrDispose(&s2);
        StrDispose(&s1);
    } catch (const std::invalid_argument&) {
        RefreshItemDataHandler(cap);
    }
}

// garbage_collecting_lock (0xC0 bytes): auto_buffer<shared_ptr<void>, 10> +
// lock target (CRITICAL_SECTION* or connection_body_base*).
struct GcLock {
    u8 storage[0xa0];  // +0x00
    u64 capacity;      // +0xa0
    void* buffer;      // +0xa8
    u64 size;          // +0xb0
    void* mutex;       // +0xb8
};
static_assert(offsetof(GcLock, capacity) == 0xa0);
static_assert(offsetof(GcLock, buffer) == 0xa8);
static_assert(offsetof(GcLock, size) == 0xb0);
static_assert(offsetof(GcLock, mutex) == 0xb8);
static_assert(sizeof(GcLock) == 0xc0);

inline void GcLockInit(GcLock* l, void* m) {
    l->capacity = 10;
    l->buffer = l->storage;
    l->size = 0;
    l->mutex = m;
}

// Inlined boost::detail::sp_counted_base::release() with the devirtualised
// destroy() check against the default implementation (slot 0x140d05610).
inline void ReleaseInline(void* c) {
    if (__atomic_sub_fetch(&F<i32>(c, 0x8), 1, __ATOMIC_SEQ_CST) != 0) return;
    GB_VCALL(void(void*), c, 0x10)(c);  // dispose()
    if (__atomic_sub_fetch(&F<i32>(c, 0xc), 1, __ATOMIC_SEQ_CST) != 0) return;
    auto destroy = GB_VCALL(void(void*), c, 0x18);
    if (reinterpret_cast<void*>(destroy) == GB_G(void*, 0x140d05610)) {
        GB_VCALL(void(void*), c, 0x8)(c);  // deleting destructor
    } else {
        destroy(c);
    }
}

// Inlined ~auto_buffer<shared_ptr<void>, store_n_objects<10>> of a GcLock.
inline void GcGarbageDestroy(GcLock* l) {
    char* b = static_cast<char*>(l->buffer);
    if (b == nullptr) return;
    if (l->size != 0) {
        std::uintptr_t stop = reinterpret_cast<std::uintptr_t>(b) - 0x10;
        std::uintptr_t p = reinterpret_cast<std::uintptr_t>(b) + (l->size - 1) * 0x10;
        if (stop < p) {
            do {
                void* c = F<void*>(reinterpret_cast<void*>(p), 0x8);
                if (c != nullptr) ReleaseInline(c);
                p -= 0x10;
            } while (stop < p);
        }
        b = static_cast<char*>(l->buffer);
    }
    if (l->capacity > 10) sub_140af1ff0(b, l->capacity << 4);
}

// slot_call_iterator_cache with an N-pointer slot_invoker:
// +0 optional<void_type> result, +8 tracked_ptrs auto_buffer (storage 0xf0,
// capacity +0xf8, buffer +0x100, size +0x108), +0x110 invoker (references),
// then connected/disconnected slot counts and active_slot.
template <int N>
struct SlotCache {
    u8 result;              // +0x000
    u8 pad[7];
    u8 tracked[0xf0];       // +0x008
    u64 tracked_capacity;   // +0x0f8
    void* tracked_buffer;   // +0x100
    u64 tracked_size;       // +0x108
    void* f[N];             // +0x110
    u32 connected;          // +0x110 + 8N
    u32 disconnected;
    void* active_slot;
};
static_assert(offsetof(SlotCache<2>, tracked) == 0x8);
static_assert(offsetof(SlotCache<2>, tracked_capacity) == 0xf8);
static_assert(offsetof(SlotCache<2>, f) == 0x110);
static_assert(offsetof(SlotCache<2>, connected) == 0x120);
static_assert(offsetof(SlotCache<2>, disconnected) == 0x124);
static_assert(offsetof(SlotCache<2>, active_slot) == 0x128);
static_assert(offsetof(SlotCache<1>, connected) == 0x118);
static_assert(offsetof(SlotCache<4>, active_slot) == 0x138);

// slot_call_iterator_t: {iter, end, cache, callable_iter}
struct SlotIter {
    void* iter;
    void* end;
    void* cache;
    void* callable_iter;
};

using LockNextFn = void (*)(void*);
using EraseFn = void* (*)(void*, void*, void**);
using MakeStateFn = void* (*)(void*, void*, void*);

// Noexcept tail of operator(): ~invocation_janitor, ~slot_call_iterator_cache,
// ~shared_ptr<invocation_state>.  Runs on the normal path and when an
// exception leaves the combiner (the original terminates if any of it throws).
template <int N, MakeStateFn MakeState, EraseFn Erase>
struct SignalCallTail {
    void** self;
    SlotCache<N>* cache;
    char* conns;  // local_state->connection_bodies()
    void* local_pn;
    ~SignalCallTail() {
        // invocation_janitor: force_cleanup_connections(&connection_bodies)
        if (cache->connected < cache->disconnected) {
            GcLock l2;
            GcLockInit(&l2, self[3]);
            EnterCriticalSection(l2.mutex);
            if (conns == *static_cast<char**>(self[0])) {
                void* pn = self[1];
                if (pn == nullptr || F<i32>(pn, 0x8) != 1) {
                    void* tmp[2];
                    MakeState(tmp, self[0], *static_cast<void**>(self[0]));
                    void* old = self[1];
                    self[0] = tmp[0];
                    self[1] = tmp[1];
                    if (old != nullptr) sub_140001a90(old);
                }
                // nolock_cleanup_connections_from(lock, false, begin, 0)
                char* h = *static_cast<char**>(self[0]);
                char* it = *reinterpret_cast<char**>(h);
                while (it != h) {
                    char* body = F<char*>(it, 0x10);
                    if (F<u8>(body, 0x18) == 0) {
                        void* tmp_it = it;
                        it = static_cast<char*>(Erase(h, body + 0x40, &tmp_it));
                        h = *static_cast<char**>(self[0]);
                    } else {
                        it = *reinterpret_cast<char**>(it);
                    }
                }
                self[2] = h;
            }
            sub_140088b80(&l2);
        }
        // ~slot_call_iterator_cache
        void* act = cache->active_slot;
        if (act != nullptr) {
            GcLock l3;
            GcLockInit(&l3, act);
            GB_VCALL(void(void*), act, 0x18)(act);  // lock()
            sub_1400888e0(act, &l3);
            sub_140001bd0(&l3);
        }
        if (cache->tracked_buffer != nullptr) sub_1400b1820(cache->tracked);
        // ~shared_ptr<invocation_state>
        if (local_pn != nullptr) sub_140001a90(local_pn);
    }
};

struct GarbageOnUnwind {
    GcLock* l;
    bool armed = true;
    ~GarbageOnUnwind() {
        if (armed && l->buffer != nullptr) sub_140b6df20(l);
    }
};
struct GcLockOnUnwind {
    GcLock* l;
    bool armed = true;
    ~GcLockOnUnwind() {
        if (armed) sub_140088b80(l);
    }
};

// bad_function_call temporary (runtime_error + boost vtable), destroyed while
// boost::throw_exception unwinds.
struct BadFunctionCallTmp {
    void* obj[2];
    ~BadFunctionCallTmp() {
        obj[0] = GB_G(char*, 0x140d08310) + 0x10;
        sub_140abd840(obj);
    }
};

[[noreturn]] void ThrowEmptyBoostFunction() {
    alignas(8) std::uint8_t raw[0x10];
    sub_140abd5c0(raw, GB_GP(const char, 0x140be0843));  // "call to empty boost::function"
    auto* tmp = reinterpret_cast<BadFunctionCallTmp*>(raw);
    tmp->obj[0] = GB_G(char*, 0x140d08310) + 0x10;       // bad_function_call vtable
    struct Dtor {
        BadFunctionCallTmp* t;
        ~Dtor() { t->~BadFunctionCallTmp(); }
    } d{tmp};
    sub_140b709f0(tmp);
}

// boost::signals2::detail::signal_impl<void(Args...)>::operator()(Args...)
// self: +0 shared_ptr<invocation_state> {px, pn}, +0x10 _garbage_collector_it,
// +0x18 shared_ptr<mutex> px (a CRITICAL_SECTION).
template <int N, LockNextFn LockNext, EraseFn Erase, MakeStateFn MakeState, class Inv>
void SignalInvoke(void** self, void* const (&f)[N]) {
    void* local_px;
    void* local_pn;
    {
        GcLock lock;
        GcLockInit(&lock, self[3]);
        {
            GarbageOnUnwind g{&lock};
            EnterCriticalSection(lock.mutex);
            g.armed = false;
        }
        {
            GcLockOnUnwind lg{&lock};
            void* pn = self[1];
            if (pn != nullptr && F<i32>(pn, 0x8) == 1) {
                // nolock_cleanup_connections(lock, false, 1)
                char* h = *static_cast<char**>(self[0]);
                char* it = static_cast<char*>(self[2]);
                if (it == h) it = *reinterpret_cast<char**>(h);
                if (it != h) {
                    char* body = F<char*>(it, 0x10);
                    if (F<u8>(body, 0x18) == 0) {
                        void* tmp_it = it;
                        it = static_cast<char*>(Erase(h, body + 0x40, &tmp_it));
                    } else {
                        it = *reinterpret_cast<char**>(it);
                    }
                }
                self[2] = it;
            }
            local_px = self[0];
            local_pn = self[1];
            if (local_pn != nullptr) __atomic_add_fetch(&F<i32>(local_pn, 0x8), 1, __ATOMIC_SEQ_CST);
            lg.armed = false;
        }
        LeaveCriticalSection(lock.mutex);
        GcGarbageDestroy(&lock);
    }

    char* conns = *static_cast<char**>(local_px);
    SlotCache<N> cache;
    cache.result = 0;
    cache.tracked_capacity = 10;
    cache.tracked_buffer = cache.tracked;
    cache.tracked_size = 0;
    for (int i = 0; i < N; ++i) cache.f[i] = f[i];
    cache.connected = 0;
    cache.disconnected = 0;
    cache.active_slot = nullptr;

    SignalCallTail<N, MakeState, Erase> tail{self, &cache, conns, local_pn};

    SlotIter last{conns, conns, &cache, conns};
    LockNext(&last);
    char* h = *static_cast<char**>(local_px);
    SlotIter first{*reinterpret_cast<void**>(h), h, &cache, h};
    LockNext(&first);

    // optional_last_value<void>: for (; first != last; ++first) try { *first; } catch (expired_slot&) {}
    SlotIter cur = first;
    void* last_iter = last.iter;
    if (last_iter != cur.iter) {
        bool skip_call = static_cast<SlotCache<N>*>(cur.cache)->result != 0;
        for (;;) {
            if (!skip_call) {
                try {
                    try {
                        char* body = F<char*>(cur.iter, 0x10);
                        char* slot = F<char*>(body, 0x20);
                        std::uintptr_t vt = F<std::uintptr_t>(slot, 0x18);
                        if (vt == 0) ThrowEmptyBoostFunction();
                        void* invoke = F<void*>(reinterpret_cast<void*>(vt & ~std::uintptr_t{1}), 0x8);
                        SlotCache<N>* c = static_cast<SlotCache<N>*>(cur.cache);
                        Inv::Call(invoke, slot + 0x20, c->f);
                        if (c->result == 0) c->result = 1;
                    } catch (boost::signals2::expired_slot&) {
                        sub_140006cb0(F<void*>(cur.iter, 0x10));
                        throw;
                    }
                } catch (const boost::signals2::expired_slot&) {
                }
            }
            skip_call = false;
            // ++first
            cur.iter = *static_cast<void**>(cur.iter);
            LockNext(&cur);
            SlotCache<N>* c = static_cast<SlotCache<N>*>(cur.cache);
            if (c->result != 0) c->result = 0;
            if (last_iter == cur.iter) break;
        }
    }
}

// --- slot invocations (invoker tuple stores the arguments in reverse order;
// by-value arguments as pointers to the parameter, references as pointers) --
struct InvIntU8 {  // void(int, unsigned char)
    static void Call(void* fn, void* st, void* const* f) {
        reinterpret_cast<void (*)(void*, i32, u32)>(fn)(st, *static_cast<i32*>(f[1]),
                                                          *static_cast<u8*>(f[0]));
    }
};
struct InvIntRefRefRef {  // void(int, A&, B&, C&)
    static void Call(void* fn, void* st, void* const* f) {
        reinterpret_cast<void (*)(void*, i32, void*, void*, void*)>(fn)(st, *static_cast<i32*>(f[3]), f[2],
                                                                        f[1], f[0]);
    }
};
struct InvRefRef {  // void(A&, B&)
    static void Call(void* fn, void* st, void* const* f) {
        reinterpret_cast<void (*)(void*, void*, void*)>(fn)(st, f[1], f[0]);
    }
};
struct InvIntRefIntU8 {  // void(int, A&, int, unsigned char)
    static void Call(void* fn, void* st, void* const* f) {
        reinterpret_cast<void (*)(void*, i32, void*, i32, u32)>(fn)(st, *static_cast<i32*>(f[3]), f[2],
                                                                    *static_cast<i32*>(f[1]),
                                                                    *static_cast<u8*>(f[0]));
    }
};
struct InvFloat {  // void(float)
    static void Call(void* fn, void* st, void* const* f) {
        reinterpret_cast<void (*)(void*, float)>(fn)(st, *static_cast<float*>(f[0]));
    }
};

// --- the 0x2c0-byte object behind the box at +0x3298 --------------------------
void DestroyObj2c0(char* y) {
    F<char*>(y, 0x250) = GB_G(char*, 0x140d081d0) + 0x10;
    char* node = F<char*>(y, 0x2a0);
    while (node != nullptr) {
        char* x = node;
        sub_1403eb9e0(y + 0x290, F<void*>(node, 0x18));
        char* vb = F<char*>(x, 0x40);
        node = F<char*>(node, 0x10);
        if (vb != nullptr) sub_140af1ff0(vb, F<char*>(x, 0x50) - vb);
        auto* s = &F<RawString>(x, 0x20);
        if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
        sub_140af1ff0(x, 0x58);
    }
    RawString* b = F<RawString*>(y, 0x278);
    RawString* e = F<RawString*>(y, 0x280);
    if (e != b) {
        do {
            if (b->p != b->buf) sub_140af1ff0(b->p, b->cap + 1);
            ++b;
        } while (e != b);
        b = F<RawString*>(y, 0x278);
    }
    if (b != nullptr) sub_140af1ff0(b, F<char*>(y, 0x288) - reinterpret_cast<char*>(b));
    static constexpr std::uint16_t kFns[] = {0x258, 0x230, 0x210, 0x1f0, 0x1d0, 0x1b0,
                                             0x190, 0x170, 0x150, 0x130, 0x110};
    for (std::uint16_t off : kFns) {
        auto* fn = &F<RawStdFunction>(y, off);
        if (fn->manager != nullptr) fn->manager(fn, fn, 3);
    }
    sub_140622840(y);
    sub_140af1ff0(y, 0x2c0);
}

void** GetOrCreateObj2c0(void* const* functor) {
    char* o = static_cast<char*>(functor[0]);
    void** box = F<void**>(o, 0x3298);
    if (box != nullptr) return box;
    box = static_cast<void**>(sub_140af2030(8));
    char* x;
    try {
        x = static_cast<char*>(sub_140af2030(0x2c0));
        try {
            sub_1403f0820(x);
        } catch (...) {
            sub_140af1ff0(x, 0x2c0);
            throw;
        }
    } catch (...) {
        sub_140af1ff0(box, 8);
        throw;
    }
    void** old = F<void**>(o, 0x3298);
    *box = x;
    F<void**>(o, 0x3298) = box;
    if (old == nullptr) return box;
    char* y = static_cast<char*>(*old);
    if (y != nullptr) DestroyObj2c0(y);
    sub_140af1ff0(old, 8);
    return F<void**>(o, 0x3298);
}

// --- singleton (0x115f0 bytes) at *(void**)0x140d04b70 ------------------------
inline char* Singleton() {
    void** slot = GB_G(void**, 0x140d04b70);
    char* p = static_cast<char*>(*slot);
    if (p == nullptr) {
        p = static_cast<char*>(sub_140af2030(0x115f0));
        try {
            sub_1400111d0(p);
        } catch (...) {
            sub_140af1ff0(p, 0x115f0);
            throw;
        }
        *GB_G(void**, 0x140d04b70) = p;
    }
    return p;
}

// std::string_view-style three-way compare (memcmp, then clamped length difference)
inline int KeyCompare(const char* a, u64 al, const char* b, u64 bl) {
    u64 n = bl <= al ? bl : al;
    if (n != 0) {
        int r = gb85_memcmp(a, b, n);
        if (r != 0) return r;
    }
    std::int64_t d = static_cast<std::int64_t>(al - bl);
    if (d > 0x7fffffff) return 0x7fffffff;
    if (d < -0x80000000LL) return static_cast<int>(0x80000000u);
    return static_cast<int>(d);
}

// Destroy one deque element (0x168 bytes): six 0x38-byte records, each with a
// std::string at +8, destroyed from the last record down.
inline void DequeElemDestroy(char* e) {
    char* b = e + 0x130;
    char* stop = e - 0x20;
    do {
        char* p = F<char*>(b, -0x10);
        if (p != b) sub_140af1ff0(p, F<u64>(b, 0) + 1);
        b -= 0x38;
    } while (b != stop);
}

}  // namespace

// ============================================================================
// 0x14016c370: lambda invoker: sub_140134fd0(obj); ++obj+0x1550; obj+0x32a6 = 0
void Invoke_14016c370(void* const* functor) {
    sub_140134fd0(functor[0]);
    char* o = static_cast<char*>(functor[0]);
    F<i32>(o, 0x1550) += 1;
    F<u8>(o, 0x32a6) = 0;
}

// 0x14016c3a0: lambda invoker {obj, item*}: table entry (0x118 bytes) at
// obj+0xf88 indexed by item+8.
void Invoke_14016c3a0(void* const* functor) {
    i32 idx = *reinterpret_cast<i32*>(static_cast<char*>(functor[1]) + 8);
    bool ok = false;
    bool fresh = false;
    if (idx >= 0) {
        char* g = static_cast<char*>(functor[0]);
        char* begin = F<char*>(g, 0xf88);
        u64 count = static_cast<u64>((F<char*>(g, 0xf90) - begin) >> 3) * 0xaf8af8af8af8af8bull;
        u64 uidx = static_cast<u32>(idx);
        if (uidx < count) {
            char* e = begin + uidx * 0x118;
            if (e != nullptr && sub_14073eba0(e, 4) != 0) {
                ok = sub_14073eb40(e, 0x62);
                if (ok) {
                    fresh = sub_140747d80(g + 0xfa8, static_cast<u32>(idx), 1) == 0;
                }
            }
        }
    }
    if (!ok) return;
    if (fresh) {
        char* o = static_cast<char*>(functor[0]);
        void* sig = F<void*>(o, 0x3a8);
        F<i32>(o, 0xfe8) = F<std::uint16_t>(o, 0xfda);
        sub_140089660(sig);
        sub_140089660(F<void*>(functor[0], 0x868));
        sub_140164b00(F<void*>(functor[0], 0x880), 0);
    }
    sub_140089660(F<void*>(functor[0], 0x690));
}

// 0x14016c4e0 / 0x14016c530 / 0x14016c580: lambda invokers with captures
// {bool*, obj, u32*, u32*, u32*}.
void Invoke_14016c4e0(void* const* functor) {
    void** cap = static_cast<void**>(functor[0]);
    if (*static_cast<u8*>(cap[0]) == 0) return;
    sub_140165480(F<void*>(cap[1], 0xd0), *static_cast<u32*>(cap[2]), *static_cast<u32*>(cap[3]),
                  *static_cast<u32*>(cap[4]), 1);
}
void Invoke_14016c530(void* const* functor) {
    void** cap = static_cast<void**>(functor[0]);
    if (*static_cast<u8*>(cap[0]) == 0) return;
    sub_140165480(F<void*>(cap[1], 0xd0), *static_cast<u32*>(cap[2]), *static_cast<u32*>(cap[3]),
                  *static_cast<u32*>(cap[4]), 0);
}
void Invoke_14016c580(void* const* functor) {
    void** cap = static_cast<void**>(functor[0]);
    if (*static_cast<u8*>(cap[0]) == 0) return;
    sub_140165ea0(F<void*>(cap[1], 0xe8), *static_cast<u32*>(cap[2]), *static_cast<u32*>(cap[3]),
                  *static_cast<u32*>(cap[4]));
}

// 0x14016c5c0 / 0x14016c8c0 (identical code): get-or-create the 0x2c0-byte
// object box at obj+0x3298.
void** GetObj2c0_14016c5c0(void* const* functor) { return GetOrCreateObj2c0(functor); }
void** GetObj2c0_14016c8c0(void* const* functor) { return GetOrCreateObj2c0(functor); }

// 0x14016cbc0: invoker of the heap-stored lambda {obj, a4, fns}.
void ItemAudioCache_14016cbc0(void* const* functor) {
    ItemAudioCacheBody(static_cast<char* const*>(functor[0]));
}

// 0x14016ce30: lambda {bool* deferred, capture block*, obj}.
void ItemAudioCacheCleanup_14016ce30(void* const* functor) {
    void** cap = static_cast<void**>(functor[0]);
    if (*static_cast<u8*>(cap[0]) == 0) {
        ItemAudioCacheBody(static_cast<char* const*>(cap[1]));
        return;
    }
    u64* src = static_cast<u64*>(cap[1]);
    char* obj = static_cast<char*>(cap[2]);
    RawStdFunction fn;
    fn.storage[1] = 0;
    u64* heap = static_cast<u64*>(sub_140af2030(0x18));
    fn.storage[0] = reinterpret_cast<u64>(heap);
    heap[0] = src[0];
    heap[1] = src[1];
    heap[2] = src[2];
    fn.manager = GB_FNP(bool(void*, const void*, int), 0x1401698d0);
    fn.invoker = reinterpret_cast<void*>(&sub_14016cbc0);
    bool ok;
    {
        struct FnDestroyOnUnwind {
            RawStdFunction* f;
            bool armed = true;
            ~FnDestroyOnUnwind() {
                if (armed && f->manager != nullptr) f->manager(f, f, 3);
            }
        } fg{&fn};
        void* sys = sub_14030d300();
        ok = sub_140319960(sys, &fn, obj + 0x32c0);
        fg.armed = false;
    }
    if (fn.manager != nullptr) fn.manager(&fn, &fn, 3);
    if (ok) return;
    void* ex = sub_140af2120(16);
    {
        struct ExFreeOnUnwind {
            void* p;
            ~ExFreeOnUnwind() {
                if (p != nullptr) sub_140af2410(p);
            }
        } eg{ex};
        sub_140aa5ba0(ex, GB_GP(const char, 0x140be07d0));  // "Native item audio cache cleanup failed"
        eg.p = nullptr;
    }
    sub_140af2760(ex, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// 0x14016d1b0: lambda invoker (obj, const string& a, const string& b):
// push the pair into the vector at obj+0x3278 and start a timer.
void Invoke_14016d1b0(void* const* functor, RawString* a2, RawString* a3) {
    char* o = static_cast<char*>(functor[0]);
    if (F<void*>(o, 0xa38) == nullptr || F<u8>(o, 0x3178) != 0 || F<u8>(o, 0x32a2) != 0) return;
    void* r = sub_140128e40(o, a2, a3, GB_G(float, 0x140be3118));
    RawString* end = F<RawString*>(o, 0x3280);
    if (end == F<RawString*>(o, 0x3288)) {
        sub_140160450(o + 0x3278, a2, a3);
    } else {
        end->p = end->buf;
        sub_1400883a0(end, a2->p, a2->n);
        StrDisposeOnUnwind g{end};
        RawString* s1 = end + 1;
        s1->p = s1->buf;
        sub_1400883a0(s1, a3->p, a3->n);
        g.armed = false;
        F<char*>(o, 0x3280) += 0x40;
    }
    i32 v;
    if (F<u8>(sub_140008d50(), 0x1e4) == 0)
        v = F<i32>(sub_140008d50(), 0x1d4);
    else
        v = F<i32>(sub_140008d50(), 0x1cc);
    F<i32>(o, 0x324c) = v;
    i32 a5 = sub_1405bf190();
    sub_1405ee5e0(r, 1000, 0, GB_G(float, 0x140be311c), a5);
}

// 0x14016d2e0: std::vector<char>::_M_default_append(n)
void VectorCharDefaultAppend_14016d2e0(char** v, u64 n) {
    char* finish = v[1];
    char* eos = v[2];
    if (static_cast<u64>(eos - finish) >= n) {
        *finish = 0;
        char* p = finish + 1;
        if (n - 1 != 0) {
            gb85_memset(p, 0, n - 1);
            p = finish + n;
        }
        v[1] = p;
        return;
    }
    char* start = v[0];
    u64 size = static_cast<u64>(finish - start);
    const u64 kMax = 0x7fffffffffffffffull;
    if (kMax - size < n) sub_140b99a30(GB_GP(const char, 0x140be07f7));  // "vector::_M_default_append"
    u64 len = (n >= size ? n : size) + size;
    if (len > kMax) len = kMax;
    char* nb = static_cast<char*>(sub_140af2030(len));
    nb[size] = 0;
    if (n - 1 != 0) gb85_memset(nb + size + 1, 0, n - 1);
    if (size != 0) gb85_memcpy(nb, start, size);
    if (start != nullptr) sub_140af1ff0(start, static_cast<u64>(eos - start));
    v[0] = nb;
    v[1] = nb + (n + size);
    v[2] = nb + len;
}

// 0x14016d420: std::vector<unsigned char>::_M_range_insert(pos, first, last)
// (forward iterators).  Element-wise copies stay loops (the original inlines
// them, vectorised); std::copy / copy_backward use memmove, the
// uninitialized copies of the inserted range use memcpy, as in the original.
__attribute__((optimize("no-tree-loop-distribute-patterns"))) void VectorRangeInsert_14016d420(
    char** v, char* pos, const char* first, const char* last) {
    if (first == last) return;
    char* finish = v[1];
    char* eos = v[2];
    u64 n = static_cast<u64>(last - first);
    if (static_cast<u64>(eos - finish) >= n) {
        u64 elems_after = static_cast<u64>(finish - pos);
        if (n < elems_after) {
            const char* src = finish - n;
            for (u64 i = 0; i != n; ++i) finish[i] = src[i];
            v[1] += n;
            std::int64_t m = src - pos;
            char* dst = finish - m;
            if (m > 1)
                gb85_memmove(dst, pos, static_cast<u64>(m));
            else if (m == 1)
                *dst = *pos;
            if (static_cast<std::int64_t>(n) > 1)
                gb85_memmove(pos, first, n);
            else if (n == 1)
                *pos = *first;
            return;
        }
        const char* mid = first + elems_after;
        std::int64_t tail = last - mid;
        char* nf = finish;
        if (tail > 0) {
            gb85_memcpy(finish, mid, static_cast<u64>(tail));
            nf = v[1];
        }
        nf += n - elems_after;
        v[1] = nf;
        char* fin = nf;
        if (pos != finish) {
            for (u64 i = 0; i != elems_after; ++i) nf[i] = pos[i];
            fin = v[1];
        }
        v[1] = fin + elems_after;
        if (static_cast<std::int64_t>(elems_after) > 1)
            gb85_memmove(pos, first, elems_after);
        else if (elems_after == 1)
            *pos = *first;
        return;
    }
    char* start = v[0];
    u64 size = static_cast<u64>(finish - start);
    const u64 kMax = 0x7fffffffffffffffull;
    if (kMax - size < n) sub_140b99a30(GB_GP(const char, 0x140be0811));  // "vector::_M_range_insert"
    u64 len = (n >= size ? n : size) + size;
    if (len > kMax) len = kMax;
    char* nb = static_cast<char*>(sub_140af2030(len));
    char* dst = nb;
    if (pos != start) {
        u64 before = static_cast<u64>(pos - start);
        for (u64 i = 0; i != before; ++i) nb[i] = start[i];
        dst = nb + before;
    }
    char* out = static_cast<char*>(gb85_memcpy(dst, first, n)) + n;
    if (pos != finish) {
        u64 after = static_cast<u64>(finish - pos);
        gb85_memcpy(out, pos, after);
        out += after;
    }
    if (start != nullptr) sub_140af1ff0(start, static_cast<u64>(eos - start));
    v[0] = nb;
    v[1] = out;
    v[2] = nb + len;
}

// 0x14016d9a0: std::vector<char>::_M_realloc_append(char)
void VectorCharReallocAppend_14016d9a0(char** v, char c) {
    char* old = v[0];
    u64 size = static_cast<u64>(v[1] - old);
    const u64 kMax = 0x7fffffffffffffffull;
    if (size == kMax) sub_140b99a30(GB_GP(const char, 0x140be0829));  // "vector::_M_realloc_append"
    u64 len = size + (size != 0 ? size : 1);
    if (len > kMax) len = kMax;
    char* nb = static_cast<char*>(sub_140af2030(len));
    nb[size] = c;
    if (size != 0) gb85_memcpy(nb, old, size);
    char* fin = nb + size + 1;
    if (old != nullptr) sub_140af1ff0(old, static_cast<u64>(v[2] - old));
    v[0] = nb;
    v[1] = fin;
    v[2] = nb + len;
}

// 0x14016da50: std::deque<T>::_M_destroy_data_aux(first, last), sizeof(T) =
// 0x168 (one element per node).  Iterator: {cur, first, last, node}.
void DequeDestroyData_14016da50(char** first, char** last) {
    char* fnode = first[3];
    char* lnode = last[3];
    for (char** n = reinterpret_cast<char**>(fnode + 8); reinterpret_cast<std::uintptr_t>(n) <
                                                         reinterpret_cast<std::uintptr_t>(lnode);
         ++n) {
        DequeElemDestroy(*n);
        lnode = last[3];
    }
    fnode = first[3];
    char* p = first[0];
    if (lnode == fnode) {
        char* e = last[0];
        while (e != p) {
            DequeElemDestroy(p);
            p += 0x168;
        }
        return;
    }
    char* fe = first[2];
    while (fe != p) {
        DequeElemDestroy(p);
        p += 0x168;
    }
    char* q = last[1];
    char* le = last[0];
    while (q != le) {
        DequeElemDestroy(q);
        q += 0x168;
    }
}

// 0x14016dbe0: _Rb_tree<std::string,...>::_M_get_insert_unique_pos(key) with
// the key passed as (data, length); node key string at +0x20.
void** GetInsertUniquePos_14016dbe0(void** result, char* tree, const char* kp, u64 kl) {
    char* x = F<char*>(tree, 0x10);
    char* y;
    const char* yp;
    u64 yl;
    bool comp = true;
    if (x == nullptr) {
        y = tree + 8;
    } else {
        for (;;) {
            y = x;
            yp = F<const char*>(x, 0x20);
            yl = F<u64>(x, 0x28);
            comp = KeyCompare(kp, kl, yp, yl) < 0;
            x = comp ? F<char*>(x, 0x10) : F<char*>(x, 0x18);
            if (x == nullptr) break;
        }
        if (!comp) goto check;
    }
    if (F<char*>(tree, 0x18) == y) {
        result[0] = nullptr;
        result[1] = y;
        return result;
    }
    {
        char* j = static_cast<char*>(sub_140aec1b0(y));
        char* parent = y;
        y = j;
        yp = F<const char*>(j, 0x20);
        yl = F<u64>(j, 0x28);
        if (KeyCompare(yp, yl, kp, kl) < 0) {
            result[0] = nullptr;
            result[1] = parent;
        } else {
            result[0] = j;
            result[1] = nullptr;
        }
        return result;
    }
check:
    if (KeyCompare(yp, yl, kp, kl) < 0) {
        result[0] = nullptr;
        result[1] = y;
    } else {
        result[0] = y;
        result[1] = nullptr;
    }
    return result;
}

// --- boost::signals2 signal_impl::operator() instances -----------------------
void SignalCall_14016dd30(void** self, i32 a2, u8 a3) {
    void* const f[2] = {&a3, &a2};
    SignalInvoke<2, sub_1401808e0, sub_1400ca420, sub_1400bb7c0, InvIntU8>(self, f);
}
void SignalCall_14016e700(void** self, i32 a2, void* a3, void* a4, void* a5) {
    void* const f[4] = {a5, a4, a3, &a2};
    SignalInvoke<4, sub_140181190, sub_1400c93a0, sub_1400bad40, InvIntRefRefRef>(self, f);
}
void SignalCall_14016f110(void** self, void* a2, void* a3) {
    void* const f[2] = {a3, a2};
    SignalInvoke<2, sub_140181a40, sub_1400bf8a0, sub_1400b94c0, InvRefRef>(self, f);
}
void SignalCall_14016fab0(void** self, i32 a2, void* a3, i32 a4, u8 a5) {
    void* const f[4] = {&a5, &a4, a3, &a2};
    SignalInvoke<4, sub_1401822f0, sub_1400beda0, sub_1400b6cd0, InvIntRefIntU8>(self, f);
}
void SignalCall_1401704c0(void** self, float a2) {
    void* const f[1] = {&a2};
    SignalInvoke<1, sub_140182ba0, sub_1400b3890, sub_1400b3e10, InvFloat>(self, f);
}

// 0x14016e6e0: invoker: signal at obj+0x4a0 (int obj+0xff0, *byte).
void Invoke_14016e6e0(void* const* functor, const u8* a2) {
    char* o = static_cast<char*>(functor[0]);
    sub_14016dd30(F<void**>(o, 0x4a0), F<i32>(o, 0xff0), *a2);
}

// 0x14016f0f0: invoker: signal at obj+0x420 (*int).  The original tail-jumps
// with r8, r9 and the fifth stack slot untouched; they are forwarded as-is.
void Invoke_14016f0f0(void* const* functor, const u32* a2, void* r8, void* r9, void* s5) {
    char* o = static_cast<char*>(functor[0]);
    sub_14016e700(F<void**>(o, 0x420), static_cast<i32>(*a2), r8, r9, s5);
}

// --- singleton field accessors (lambda invokers) -----------------------------
u32 Singleton1cc_140170e40() { return F<u32>(Singleton(), 0x1cc); }
u32 Singleton1cc_140170eb0() { return F<u32>(Singleton(), 0x1cc); }
u32 SingletonPick_140170f20() {
    char* app = sub_140008d50();
    if (F<u8>(app, 0x1e4) != 0) return F<u32>(Singleton(), 0x1cc);
    return F<u32>(Singleton(), 0x1d4);
}
u32 SingletonNot1e4_140170fd0() { return static_cast<u8>(F<u8>(Singleton(), 0x1e4) ^ 1); }
u32 SingletonByArg_140171040(void*, const i32* a2) {
    i32 v = *a2;
    char* s = Singleton();
    return v != 0 ? F<u32>(s, 0x1d4) : F<u32>(s, 0x1cc);
}
u32 Singleton1e8_1401710d0() { return F<u32>(Singleton(), 0x1e8); }
u32 SingletonPick_140171140() {
    char* s = Singleton();
    return F<u8>(s, 0x1e4) != 0 ? F<u32>(s, 0x1cc) : F<u32>(s, 0x1d4);
}
u32 Singleton1cc_1401711c0() { return F<u32>(Singleton(), 0x1cc); }
u32 Singleton1cc_140171230() { return F<u32>(Singleton(), 0x1cc); }
u32 SingletonNot1e4_1401712a0() { return static_cast<u8>(F<u8>(Singleton(), 0x1e4) ^ 1); }
u32 SingletonNot1e4_140171310() { return static_cast<u8>(F<u8>(Singleton(), 0x1e4) ^ 1); }
u32 SingletonByArg_140171380(void*, const i32* a2) {
    i32 v = *a2;
    char* s = Singleton();
    return v != 0 ? F<u32>(s, 0x1d4) : F<u32>(s, 0x1cc);
}

// --- std::function managers (op 0 type, 1 pointer, 2 clone, 3 destroy) -------
bool Manager16_140171420(void** dest, void* const* src, i32 op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be5d68);
        return false;
    }
    if (op == 1) {
        *dest = const_cast<void**>(src);
    } else if (op == 2) {
        dest[0] = src[0];
        dest[1] = src[1];
    }
    return false;
}
bool Manager2op_140171460(void** dest, void* const* src, i32 op) {
    if (op == 0) {
        *dest = GB_GP(char, 0x140be5d48);  // NativeConnectMenu::HandleTankPacket lambda(std::string const&)#2
        return false;
    }
    if (op == 1) *dest = const_cast<void**>(src);
    return false;
}
#define GB85_MANAGER8(NAME, TI)                                \
    bool NAME(void** dest, void* const* src, i32 op) {         \
        if (op == 0) {                                         \
            *dest = GB_GP(char, TI);                           \
            return false;                                      \
        }                                                      \
        if (op == 1) {                                         \
            *dest = const_cast<void**>(src);                   \
        } else if (op == 2) {                                  \
            *dest = *src;                                      \
        }                                                      \
        return false;                                          \
    }
GB85_MANAGER8(Manager8_140171490, 0x140be5d38)
GB85_MANAGER8(Manager8_1401714d0, 0x140be5d28)
GB85_MANAGER8(Manager8_140171520, 0x140be5d18)
#undef GB85_MANAGER8

// 0x140171510: returns the first qword of the functor.
void* FunctorFirst_140171510(void* const* functor) { return functor[0]; }

}  // namespace gt::enet

GB_HOOK(0x14016c370, gt::enet::Invoke_14016c370)
GB_HOOK(0x14016c3a0, gt::enet::Invoke_14016c3a0)
GB_HOOK(0x14016c4e0, gt::enet::Invoke_14016c4e0)
GB_HOOK(0x14016c530, gt::enet::Invoke_14016c530)
GB_HOOK(0x14016c580, gt::enet::Invoke_14016c580)
GB_HOOK(0x14016c5c0, gt::enet::GetObj2c0_14016c5c0)
GB_HOOK(0x14016c8c0, gt::enet::GetObj2c0_14016c8c0)
GB_HOOK(0x14016cbc0, gt::enet::ItemAudioCache_14016cbc0)
GB_HOOK(0x14016ce30, gt::enet::ItemAudioCacheCleanup_14016ce30)
GB_HOOK(0x14016d1b0, gt::enet::Invoke_14016d1b0)
GB_HOOK(0x14016d2e0, gt::enet::VectorCharDefaultAppend_14016d2e0)
GB_HOOK(0x14016d420, gt::enet::VectorRangeInsert_14016d420)
GB_HOOK(0x14016d9a0, gt::enet::VectorCharReallocAppend_14016d9a0)
GB_HOOK(0x14016da50, gt::enet::DequeDestroyData_14016da50)
GB_HOOK(0x14016dbe0, gt::enet::GetInsertUniquePos_14016dbe0)
GB_HOOK(0x14016dd30, gt::enet::SignalCall_14016dd30)
GB_HOOK(0x14016e6e0, gt::enet::Invoke_14016e6e0)
GB_HOOK(0x14016e700, gt::enet::SignalCall_14016e700)
GB_HOOK(0x14016f0f0, gt::enet::Invoke_14016f0f0)
GB_HOOK(0x14016f110, gt::enet::SignalCall_14016f110)
GB_HOOK(0x14016fab0, gt::enet::SignalCall_14016fab0)
GB_HOOK(0x1401704c0, gt::enet::SignalCall_1401704c0)
GB_HOOK(0x140170e40, gt::enet::Singleton1cc_140170e40)
GB_HOOK(0x140170eb0, gt::enet::Singleton1cc_140170eb0)
GB_HOOK(0x140170f20, gt::enet::SingletonPick_140170f20)
GB_HOOK(0x140170fd0, gt::enet::SingletonNot1e4_140170fd0)
GB_HOOK(0x140171040, gt::enet::SingletonByArg_140171040)
GB_HOOK(0x1401710d0, gt::enet::Singleton1e8_1401710d0)
GB_HOOK(0x140171140, gt::enet::SingletonPick_140171140)
GB_HOOK(0x1401711c0, gt::enet::Singleton1cc_1401711c0)
GB_HOOK(0x140171230, gt::enet::Singleton1cc_140171230)
GB_HOOK(0x1401712a0, gt::enet::SingletonNot1e4_1401712a0)
GB_HOOK(0x140171310, gt::enet::SingletonNot1e4_140171310)
GB_HOOK(0x140171380, gt::enet::SingletonByArg_140171380)
GB_HOOK(0x140171420, gt::enet::Manager16_140171420)
GB_HOOK(0x140171460, gt::enet::Manager2op_140171460)
GB_HOOK(0x140171490, gt::enet::Manager8_140171490)
GB_HOOK(0x1401714d0, gt::enet::Manager8_1401714d0)
GB_HOOK(0x140171510, gt::enet::FunctorFirst_140171510)
GB_HOOK(0x140171520, gt::enet::Manager8_140171520)
