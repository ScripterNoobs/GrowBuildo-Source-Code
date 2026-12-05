// Batch gt-0028 (index 27): gt-app functions 0x14008bbb0..0x1400906ea, translated
// from text/chunks/140084b10.asm and the ida-full Hex-Rays output.  These are
// boost::signals2 / libstdc++ template instantiations inlined into the app:
//
//   * 0x14008bbb0..0x14008c030: ~grouped_list<group_key, connection_body>
//       (std::map _group_map at +0x18 erased through a per-instantiation
//       _Rb_tree::_M_erase, node 0x38; std::list<shared_ptr<body>> at +0,
//       node 0x20, boost sp_counted_base released inline).
//   * 0x14008c0f0: std::deque::_M_initialize_map(0) (map size 8, node 0x1f8).
//   * 0x14008c1b0 / 0x14008c280: std::_Rb_tree::_M_erase for node sizes
//       0x378 and 0x40.
//   * 0x14008c2e0: boost sp_counted_base::weak_release() (destroy not
//       devirtualized).
//   * 0x14008c300: std::string concatenation of two (ptr, len) ranges.
//   * 0x14008c3c0..0x14008c840: signal_impl::get_readable_state()-style
//       wrappers: garbage_collecting_lock (auto_buffer<shared_ptr<void>,10> +
//       CRITICAL_SECTION*) around an out-of-line helper.
//   * 0x14008c9c0, 0x14008db20..0x140090090: signal_impl::connect(slot,
//       at_back): nolock_force_unique_connection_list (copy-on-write of the
//       invocation_state + cleanup of expired connections) followed by
//       nolock_connect (make_shared<connection_body>, push_back into the
//       grouped_list, group map insert for back_ungrouped_slots).
//
// boost::detail::sp_counted_base: +8 use_count_, +0xc weak_count_; vtable
// +0x08 deleting dtor, +0x10 dispose, +0x18 destroy (default 0x1400014a0,
// devirtualized into a call of +0x08).
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);       // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);               // operator new(size_t)
void sub_140001a90(void* pi);                          // boost sp_counted_base::release()
void sub_140001ae0(void* pi);                          // boost sp_counted_base::weak_release()
void sub_140088b80(void* lock);                        // ~garbage_collecting_lock (CRITICAL_SECTION)
void sub_140b6df20(void* buf);                         // ~auto_buffer<shared_ptr<void>,10>
void sub_1400888e0(void* body, void* lock);            // connection_body_base::dec_slot_refcount
void* sub_1400dcdb0(void* cb);                         // sp_counted_impl_pd::get_untyped_deleter
void sub_1400bd9e0(void* dst, const void* src);        // slot_base copy (tracked objects vector)
void sub_140ae6730(void* node, void* pos);             // _List_node_base::_M_hook
void* sub_140aec260(void* node);                       // _Rb_tree_increment
void sub_140aecde0(bool left, void* node, void* parent, void* header);  // _Rb_tree_insert_and_rebalance
void* sub_1400d4290(void* src, void* parent);          // _Rb_tree::_M_copy (group map)
void sub_1400b7c80(void* impl, void* lock, void* begin, unsigned count);  // nolock_cleanup_connections_from
void sub_140078310(void* slot);                        // ~slot_base (tracked objects)
void sub_140ad2260(void* str, std::uint64_t n);        // std::string::reserve
void sub_140ad2390(void* str, const char* s, std::uint64_t n);  // std::string::_M_append
void sub_140acf650(void* str);                         // std::string::_M_dispose
[[noreturn]] void sub_140b99a30(const char* what);     // std::__throw_length_error
// per-instantiation helpers
void sub_1400ac7a0(void* node);
void sub_1400ac950(void* node);
void sub_1400acb00(void* node);
void sub_1400accb0(void* node);
void sub_1400ace60(void* node);
void sub_1400ad1c0(void* node);
void sub_1400ad370(void* node);
void* sub_14009fd40(void* res, void* impl, void* lock, void* arg);
void* sub_1400a0140(void* res, void* impl, void* lock, void* arg);
void sub_1400d0ec0(void* out, void* map, const void* key);  // _M_get_insert_unique_pos
__declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
}

namespace gt::world {

namespace {

using u8 = std::uint8_t;
using i32 = std::int32_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;

template <class T>
inline T& F(void* base, std::size_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<char*>(base) + off);
}
inline char* At(void* base, std::size_t off) { return reinterpret_cast<char*>(base) + off; }

inline void AddRef(void* pi, std::size_t off) {
    __atomic_add_fetch(&F<i32>(pi, off), 1, __ATOMIC_SEQ_CST);
}

// boost sp_counted_base::destroy() with the default devirtualized.
inline void BoostDestroy(void* pi) {
    auto destroy = GB_VCALL(void(void*), pi, 0x18);
    if (destroy == GB_FNP(void(void*), 0x1400014a0)) {
        GB_VCALL(void(void*), pi, 0x08)(pi);
    } else {
        destroy(pi);
    }
}

// boost sp_counted_base::release() (inline copy)
inline void BoostRelease(void* pi) {
    if (__atomic_sub_fetch(&F<i32>(pi, 8), 1, __ATOMIC_ACQ_REL) == 0) {
        GB_VCALL(void(void*), pi, 0x10)(pi);
        if (__atomic_sub_fetch(&F<i32>(pi, 0xc), 1, __ATOMIC_ACQ_REL) == 0) BoostDestroy(pi);
    }
}

// garbage_collecting_lock<mutex> on the stack: auto_buffer<shared_ptr<void>,
// store_n_objects<10>> followed by the CRITICAL_SECTION pointer.
struct GcLock {
    u8 storage[0xa0];
    u64 capacity;  // +0xa0
    char* buffer;  // +0xa8
    u64 size;      // +0xb0
    void* mutex;   // +0xb8
};
static_assert(offsetof(GcLock, capacity) == 0xa0);
static_assert(offsetof(GcLock, buffer) == 0xa8);
static_assert(offsetof(GcLock, size) == 0xb0);
static_assert(offsetof(GcLock, mutex) == 0xb8);

// Landing-pad model: state 1 = only the auto_buffer exists, state 2 = the
// mutex is held (out-of-line ~garbage_collecting_lock 0x140088b80).
struct GcLockGuard {
    GcLock* lock;
    int state;
    ~GcLockGuard() {
        if (state == 1) {
            if (lock->buffer != nullptr) sub_140b6df20(lock);
        } else if (state == 2) {
            sub_140088b80(lock);
        }
    }
};

inline void GcLockInit(GcLock* lk, void* cs) {
    lk->capacity = 10;
    lk->buffer = reinterpret_cast<char*>(lk->storage);
    lk->size = 0;
    lk->mutex = cs;
}

// Inline destruction of the auto_buffer (normal path).
inline void GcLockBufferDestroy(GcLock* lk) {
    char* buf = lk->buffer;
    if (buf == nullptr) return;
    if (lk->size != 0) {
        char* const stop = buf - 0x10;
        char* p = buf + (lk->size - 1) * 0x10;
        if (reinterpret_cast<std::uintptr_t>(stop) < reinterpret_cast<std::uintptr_t>(p)) {
            do {
                void* pi = F<void*>(p, 8);
                if (pi != nullptr) BoostRelease(pi);
                p -= 0x10;
            } while (reinterpret_cast<std::uintptr_t>(stop) < reinterpret_cast<std::uintptr_t>(p));
            buf = lk->buffer;
        }
    }
    if (lk->capacity > 10) sub_140af1ff0(buf, lk->capacity << 4);
}

// ~grouped_list: map erase, then list<shared_ptr<connection_body>> clear.
inline void GroupedListDestroy(void* self, void (*map_erase)(void*)) {
    char* n = F<char*>(self, 0x28);
    while (n != nullptr) {
        map_erase(F<void*>(n, 0x18));
        char* cur = n;
        n = F<char*>(n, 0x10);
        sub_140af1ff0(cur, 0x38);
    }
    char* it = F<char*>(self, 0);
    while (it != reinterpret_cast<char*>(self)) {
        char* cur = it;
        it = F<char*>(it, 0);
        void* pi = F<void*>(cur, 0x18);
        if (pi != nullptr) BoostRelease(pi);
        sub_140af1ff0(cur, 0x20);
    }
}

// Wrapper with the garbage_collecting_lock around an out-of-line helper.
inline void* LockedCall(void* result, void* impl, void* arg,
                        void* (*fn)(void*, void*, void*, void*)) {
    GcLock lk;
    GcLockInit(&lk, F<void*>(impl, 0x18));
    GcLockGuard guard{&lk, 1};
    EnterCriticalSection(lk.mutex);
    guard.state = 2;
    fn(result, impl, &lk, arg);
    guard.state = 0;
    LeaveCriticalSection(lk.mutex);
    GcLockBufferDestroy(&lk);
    return result;
}

// slot tracked object (variant<weak_ptr<trackable_pointee>, weak_ptr<void>,
// foreign_void_weak_ptr>, 0x18 bytes) expired?
inline bool TrackedExpired(char* e) {
    i32 w = F<i32>(e, 0);
    i32 k = w ^ (w >> 31);
    if (k != 1 && k == 2) {
        void* impl = F<void*>(e, 8);
        return GB_VCALL(bool(void*), impl, 0x18)(impl);
    }
    void* pi = F<void*>(e, 0x10);
    if (pi == nullptr) return true;
    return F<i32>(pi, 8) == 0;
}

// connection_body::disconnect_expired_slot(lock) (inline)
inline void DisconnectExpiredSlot(char* body, GcLock* lk) {
    char* slot = F<char*>(body, 0x20);
    if (slot == nullptr) return;
    char* e = F<char*>(slot, 0);
    if (e == F<char*>(slot, 8)) return;
    for (;;) {
        if (TrackedExpired(e)) {
            if (F<u8>(body, 0x18) != 0) {
                F<u8>(body, 0x18) = 0;
                sub_1400888e0(body, lk);
            }
            return;
        }
        e += 0x18;
        if (F<char*>(slot, 8) == e) return;
    }
}

inline char* ListOf(void** impl) { return F<char*>(impl[0], 0); }

using EraseFn = char* (*)(void* list, void* group_key, char** it);
using CopyStateFn = void (*)(void* out_pair, void* state, void* list);
using InsertPosFn = void (*)(void* out_pair, void* map, const void* key);

// One cleanup step: grab tracked, then ++it or erase.
inline char* CleanupStep(void** impl, char* it, GcLock* lk, EraseFn erase) {
    char* body = F<char*>(it, 0x10);
    DisconnectExpiredSlot(body, lk);
    body = F<char*>(it, 0x10);
    if (F<u8>(body, 0x18) != 0) return F<char*>(it, 0);
    char* tmp = it;
    return erase(ListOf(impl), At(body, 0x40), &tmp);
}

// nolock_force_unique_connection_list(lock) for the 0x14008db20 family.
inline void ForceUnique(void** impl, GcLock* lk, EraseFn erase, CopyStateFn copy_state) {
    void* pn = impl[1];
    char* it;
    if (pn != nullptr && F<i32>(pn, 8) == 1) {
        char* list = ListOf(impl);
        it = static_cast<char*>(impl[2]);
        if (it == list) {
            it = F<char*>(list, 0);
            if (it == list) goto done;
        }
        int i = 2;
        for (;;) {
            it = CleanupStep(impl, it, lk, erase);
            if (it == ListOf(impl)) break;
            if (i == 1) break;
            i = 1;
        }
    } else {
        void* pair[2];
        copy_state(pair, impl[0], ListOf(impl));
        void* old = impl[1];
        impl[0] = pair[0];
        impl[1] = pair[1];
        if (old != nullptr) sub_140001a90(old);
        it = F<char*>(ListOf(impl), 0);
        while (it != ListOf(impl)) it = CleanupStep(impl, it, lk, erase);
    }
done:
    impl[2] = it;
}

struct ConnectVt {
    std::uint64_t ctrl;     // sp_counted_impl_pd<connection_body*, sp_ms_deleter> vtable
    std::uint64_t body;     // connection_body vtable
    std::uint64_t slot_cb;  // sp_counted_impl_p<slot_type> vtable
    InsertPosFn insert_pos; // _Rb_tree::_M_get_insert_unique_pos
};

// boost::function copy into the new slot (inline clone with catch(...)).
inline void CopySlotFunction(char* slot, char* src) {
    std::uint64_t v = F<std::uint64_t>(src, 0x18);
    if (v == 0) {
        F<std::uint64_t>(slot, 0x18) = 0;
        return;
    }
    F<std::uint64_t>(slot, 0x18) = v;
    if ((v & 1) != 0) {
        F<u64>(slot, 0x20) = F<u64>(src, 0x20);
        F<u64>(slot, 0x28) = F<u64>(src, 0x28);
        F<u64>(slot, 0x30) = F<u64>(src, 0x30);
        return;
    }
    using Manager = void (*)(void*, void*, int);
    try {
        (*reinterpret_cast<Manager*>(v & ~std::uint64_t{1}))(At(src, 0x20), At(slot, 0x20), 0);
    } catch (...) {
        std::uint64_t cur = F<std::uint64_t>(slot, 0x18);
        if (cur != 0 && (cur & 1) == 0) {
            Manager m = *reinterpret_cast<Manager*>(cur & ~std::uint64_t{1});
            if (m != nullptr) m(At(slot, 0x20), At(slot, 0x20), 2);
        }
        sub_140078310(slot);
        sub_140af1ff0(slot, 0x38);
        throw;
    }
}

// nolock_connect(lock, slot, at_back); result = connection (weak_ptr).
inline void NolockConnect(void** result, void** impl, char* src_slot, const ConnectVt& vt) {
    char* cb = static_cast<char*>(sub_140af2030(0x70));
    F<u64>(cb, 8) = 0x100000001ull;
    F<void*>(cb, 0) = ::gb_image_base + (vt.ctrl - GB_IMAGE_BASE);
    F<u64>(cb, 0x10) = 0;
    F<u8>(cb, 0x18) = 0;
    char* st = static_cast<char*>(sub_1400dcdb0(cb));
    F<u64>(st, 0x18) = 0;
    F<u64>(st, 0x20) = 0x100000001ull;
    F<void*>(st, 8) = ::gb_image_base + (vt.body - GB_IMAGE_BASE);
    F<u64>(st, 0x10) = 0;
    char* slot = static_cast<char*>(sub_140af2030(0x38));
    sub_1400bd9e0(slot, src_slot);
    CopySlotFunction(slot, src_slot);
    F<char*>(st, 0x28) = slot;
    char* body = st + 8;
    F<u64>(st, 0x30) = 0;
    char* scb = static_cast<char*>(sub_140af2030(0x18));
    F<char*>(st, 0x30) = scb;
    F<void*>(scb, 0) = ::gb_image_base + (vt.slot_cb - GB_IMAGE_BASE);
    F<char*>(scb, 0x10) = slot;
    F<u64>(scb, 8) = 0x100000001ull;
    F<void*>(st, 0x38) = impl[3];
    void* mpn = impl[4];
    F<void*>(st, 0x40) = mpn;
    if (mpn != nullptr) AddRef(mpn, 8);
    F<i32>(st, 0x48) = 0;
    F<u8>(st, 0x4c) = 0;
    F<u8>(st, 0) = 1;
    AddRef(cb, 8);
    sub_140001a90(cb);

    char* list = ListOf(impl);
    char* hdr = list + 0x20;
    char* node = static_cast<char*>(sub_140af2030(0x20));
    F<char*>(node, 0x10) = body;
    F<char*>(node, 0x18) = cb;
    AddRef(cb, 8);
    sub_140ae6730(node, list);
    char* x = F<char*>(list, 0x28);
    F<u64>(list, 0x10) += 1;
    bool insert = true;
    if (x != nullptr) {
        char* y = hdr;
        do {
            char* l = F<char*>(x, 0x10);
            char* r = F<char*>(x, 0x18);
            if (F<i32>(x, 0x20) > 1) {
                y = x;
                x = l;
            } else {
                x = r;
            }
        } while (x != nullptr);
        if (hdr != y && F<i32>(y, 0x20) == 2) insert = false;
    }
    if (insert) {
        struct alignas(16) Value {
            i32 first;
            u8 has_second;
            u8 pad5[3];
            i32 second;
            u8 padc[4];
            char* it;
        } value{};
        value.second = 0;
        value.first = 2;
        value.has_second = 0;
        value.it = node;
        void* pos[2];
        vt.insert_pos(pos, list + 0x18, &value);
        char* parent = static_cast<char*>(pos[1]);
        if (parent != nullptr) {
            bool left = pos[0] != nullptr || hdr == parent;
            if (!left) left = static_cast<u32>(F<i32>(parent, 0x20) - 3) <= 0x7ffffffcu;
            char* mn = static_cast<char*>(sub_140af2030(0x38));
            F<char*>(mn, 0x30) = value.it;
            F<u64>(mn, 0x20) = reinterpret_cast<u64*>(&value)[0];
            F<u64>(mn, 0x28) = reinterpret_cast<u64*>(&value)[1];
            sub_140aecde0(left, mn, parent, hdr);
            F<u64>(list, 0x40) += 1;
        }
    }
    F<i32>(st, 0x48) = 2;
    F<u8>(st, 0x4c) = 0;
    F<i32>(st, 0x50) = 0;
    AddRef(cb, 0xc);
    result[0] = body;
    result[1] = cb;
    AddRef(cb, 0xc);
    sub_140001ae0(cb);
    sub_140001a90(cb);
}

inline void** ConnectDb20(void** result, void** impl, char* slot, EraseFn erase,
                          CopyStateFn copy_state, const ConnectVt& vt) {
    GcLock lk;
    GcLockInit(&lk, impl[3]);
    GcLockGuard guard{&lk, 1};
    EnterCriticalSection(lk.mutex);
    guard.state = 2;
    ForceUnique(impl, &lk, erase, copy_state);
    NolockConnect(result, impl, slot, vt);
    guard.state = 0;
    sub_140088b80(&lk);
    return result;
}

}  // namespace

// 0x14008bbb0..0x14008c030: ~grouped_list<...> (seven instantiations).
void GroupedList_Destroy_14008bbb0(void* self) { GroupedListDestroy(self, sub_1400ac7a0); }
void GroupedList_Destroy_14008bc70(void* self) { GroupedListDestroy(self, sub_1400ac950); }
void GroupedList_Destroy_14008bd30(void* self) { GroupedListDestroy(self, sub_1400acb00); }
void GroupedList_Destroy_14008bdf0(void* self) { GroupedListDestroy(self, sub_1400accb0); }
void GroupedList_Destroy_14008beb0(void* self) { GroupedListDestroy(self, sub_1400ace60); }
void GroupedList_Destroy_14008bf70(void* self) { GroupedListDestroy(self, sub_1400ad1c0); }
void GroupedList_Destroy_14008c030(void* self) { GroupedListDestroy(self, sub_1400ad370); }

// 0x14008c0f0: std::deque::_M_initialize_map(0); map of 8 node pointers,
// one 0x1f8-byte node at map[3].  Returns the node (left in rax).
void* Deque_InitializeMap_14008c0f0(void* self) {
    F<u64>(self, 8) = 8;
    char* map = static_cast<char*>(sub_140af2030(0x40));
    F<char*>(self, 0) = map;
    char* nstart = map + 0x18;
    char* node;
    try {
        node = static_cast<char*>(sub_140af2030(0x1f8));
    } catch (...) {
        sub_140af1ff0(F<char*>(self, 0), F<u64>(self, 8) * 8);
        F<u64>(self, 0) = 0;
        F<u64>(self, 8) = 0;
        throw;
    }
    char* end = node + 0x1f8;
    F<char*>(map, 0x18) = node;
    F<char*>(self, 0x28) = nstart;
    F<char*>(self, 0x18) = node;
    F<char*>(self, 0x20) = end;
    F<char*>(self, 0x48) = nstart;
    F<char*>(self, 0x38) = node;
    F<char*>(self, 0x40) = end;
    F<char*>(self, 0x10) = node;
    F<char*>(self, 0x30) = node;
    return node;
}

// 0x14008c1b0: _Rb_tree::_M_erase, node 0x378 (vectors +0x2c0/+0x268/+0x210,
// strings +0x80/+0x60).
void RbTree_Erase_14008c1b0(void* node) {
    char* n = static_cast<char*>(node);
    while (n != nullptr) {
        char* cur = n;
        RbTree_Erase_14008c1b0(F<void*>(n, 0x18));
        char* p = F<char*>(cur, 0x2c0);
        n = F<char*>(n, 0x10);
        if (p != nullptr) sub_140af1ff0(p, static_cast<u64>(F<char*>(cur, 0x2d0) - p));
        p = F<char*>(cur, 0x268);
        if (p != nullptr) sub_140af1ff0(p, static_cast<u64>(F<char*>(cur, 0x278) - p));
        p = F<char*>(cur, 0x210);
        if (p != nullptr) sub_140af1ff0(p, static_cast<u64>(F<char*>(cur, 0x220) - p));
        p = F<char*>(cur, 0x80);
        if (p != cur + 0x90) sub_140af1ff0(p, F<u64>(cur, 0x90) + 1);
        p = F<char*>(cur, 0x60);
        if (p != cur + 0x70) sub_140af1ff0(p, F<u64>(cur, 0x70) + 1);
        sub_140af1ff0(cur, 0x378);
    }
}

// 0x14008c280: _Rb_tree::_M_erase, node 0x40 with a std::string at +0x20.
void RbTree_Erase_14008c280(void* node) {
    char* n = static_cast<char*>(node);
    while (n != nullptr) {
        char* cur = n;
        RbTree_Erase_14008c280(F<void*>(n, 0x18));
        char* p = F<char*>(cur, 0x20);
        n = F<char*>(n, 0x10);
        if (p != cur + 0x30) sub_140af1ff0(p, F<u64>(cur, 0x30) + 1);
        sub_140af1ff0(cur, 0x40);
    }
}

// 0x14008c2e0: boost sp_counted_base::weak_release() (tail call of destroy).
void SpCountedBase_WeakRelease_14008c2e0(void* pi) {
    if (__atomic_sub_fetch(&F<i32>(pi, 0xc), 1, __ATOMIC_ACQ_REL) == 0)
        GB_VCALL(void(void*), pi, 0x18)(pi);
}

// 0x14008c300: std::string result(a, alen) + (b, blen).
void* StringConcat_14008c300(void* result, const char* a, u64 alen, const char* b, u64 blen) {
    F<u8>(result, 0x10) = 0;
    F<char*>(result, 0) = At(result, 0x10);
    F<u64>(result, 8) = 0;
    struct Guard {
        void* s;
        bool active;
        ~Guard() {
            if (active) sub_140acf650(s);
        }
    } guard{result, true};
    sub_140ad2260(result, alen + blen);
    if (0x7ffffffffffffffeull - F<u64>(result, 8) < alen)
        sub_140b99a30(GB_GP(const char, 0x140bc2da0));  // "basic_string::append"
    sub_140ad2390(result, a, alen);
    if (0x7ffffffffffffffeull - F<u64>(result, 8) < blen)
        sub_140b99a30(GB_GP(const char, 0x140bc2da0));
    sub_140ad2390(result, b, blen);
    guard.active = false;
    return result;
}

// 0x14008c3c0 / 0x14008c540: locked call of 0x14009fd40.
void* SignalImpl_Locked_14008c3c0(void* result, void* impl, void* arg) {
    return LockedCall(result, impl, arg, sub_14009fd40);
}
void* SignalImpl_Locked_14008c540(void* result, void* impl, void* arg) {
    return LockedCall(result, impl, arg, sub_14009fd40);
}
// 0x14008c6c0 / 0x14008c840: locked call of 0x1400a0140.
void* SignalImpl_Locked_14008c6c0(void* result, void* impl, void* arg) {
    return LockedCall(result, impl, arg, sub_1400a0140);
}
void* SignalImpl_Locked_14008c840(void* result, void* impl, void* arg) {
    return LockedCall(result, impl, arg, sub_1400a0140);
}

// 0x14008c9c0: signal_impl::connect(slot, at_back) with the invocation_state
// copy constructor inlined and out-of-line nolock_cleanup_connections_from.
void** SignalImpl_Connect_14008c9c0(void** result, void** impl, char* slot) {
    GcLock lk;
    GcLockInit(&lk, impl[3]);
    GcLockGuard guard{&lk, 1};
    EnterCriticalSection(lk.mutex);
    guard.state = 2;
    void* pn0 = impl[1];
    if (pn0 != nullptr && F<i32>(pn0, 8) == 1) {
        char* list = ListOf(impl);
        char* begin = static_cast<char*>(impl[2]);
        if (list == begin) begin = F<char*>(list, 0);
        sub_1400b7c80(impl, &lk, begin, 2);
    } else {
        char* old = static_cast<char*>(impl[0]);
        char* src = F<char*>(old, 0);
        char* cb = static_cast<char*>(sub_140af2030(0x40));
        F<u64>(cb, 8) = 0x100000001ull;
        char* vb = GB_G(char*, 0x140d08630);
        F<u64>(cb, 0x10) = 0;
        F<u8>(cb, 0x18) = 0;
        F<char*>(cb, 0) = vb + 0x10;
        char* st = (*reinterpret_cast<char* (**)(void*)>(vb + 0x40))(cb);
        char* nl = static_cast<char*>(sub_140af2030(0x50));
        F<char*>(nl, 0) = nl;
        char* n = F<char*>(src, 0);
        F<char*>(nl, 8) = nl;
        F<u64>(nl, 0x10) = 0;
        while (n != src) {
            char* node = static_cast<char*>(sub_140af2030(0x20));
            void* px = F<void*>(n, 0x10);
            void* pn = F<void*>(n, 0x18);
            F<void*>(node, 0x10) = px;
            F<void*>(node, 0x18) = pn;
            if (pn != nullptr) AddRef(pn, 8);
            sub_140ae6730(node, nl);
            n = F<char*>(n, 0);
            F<u64>(nl, 0x10) += 1;
        }
        F<u64>(nl, 0x28) = 0;
        char* src_root = F<char*>(src, 0x28);
        char* nhdr = nl + 0x20;
        F<i32>(nl, 0x20) = 0;
        F<char*>(nl, 0x30) = nhdr;
        F<char*>(nl, 0x38) = nhdr;
        F<u64>(nl, 0x40) = 0;
        char* nit = nhdr;
        if (src_root != nullptr) {
            char* root = static_cast<char*>(sub_1400d4290(src_root, nhdr));
            char* p = root;
            do {
                nit = p;
                p = F<char*>(p, 0x10);
            } while (p != nullptr);
            F<char*>(nl, 0x30) = nit;
            p = root;
            char* r;
            do {
                r = p;
                p = F<char*>(p, 0x18);
            } while (p != nullptr);
            F<char*>(nl, 0x38) = r;
            F<char*>(nl, 0x28) = root;
            F<u64>(nl, 0x40) = F<u64>(src, 0x40);
        }
        // Re-point every group map entry's list iterator into the new list.
        char* send = src + 0x20;
        char* sit = F<char*>(src, 0x30);
        if (sit != send) {
            char* lit = F<char*>(nl, 0);
            for (;;) {
                F<char*>(nit, 0x30) = lit;
                char* a = F<char*>(sit, 0x30);
                sit = static_cast<char*>(sub_140aec260(sit));
                char* stop;
                if (sit == send) {
                    if (a == src) break;
                    stop = src;
                } else {
                    stop = F<char*>(sit, 0x30);
                    if (stop == a) {
                        nit = static_cast<char*>(sub_140aec260(nit));
                        continue;
                    }
                }
                do {
                    a = F<char*>(a, 0);
                    lit = F<char*>(lit, 0);
                } while (a != stop);
                if (sit == send) break;
                nit = static_cast<char*>(sub_140aec260(nit));
            }
        }
        F<char*>(st, 8) = nl;
        F<u64>(st, 0x10) = 0;
        char* pcb = static_cast<char*>(sub_140af2030(0x18));
        char* vb2 = GB_G(char*, 0x140d08450);
        F<char*>(pcb, 0x10) = nl;
        F<u64>(pcb, 8) = 0x100000001ull;
        F<char*>(pcb, 0) = vb2 + 0x10;
        F<char*>(st, 0x10) = pcb;
        F<void*>(st, 0x18) = F<void*>(old, 0x10);
        void* cpn = F<void*>(old, 0x18);
        F<void*>(st, 0x20) = cpn;
        if (cpn != nullptr) AddRef(cpn, 8);
        F<u8>(st, 0) = 1;
        AddRef(cb, 8);
        sub_140001a90(cb);
        void* oldpn = impl[1];
        impl[1] = cb;
        impl[0] = st + 8;
        if (oldpn != nullptr) sub_140001a90(oldpn);
        sub_1400b7c80(impl, &lk, F<void*>(ListOf(impl), 0), 0);
    }
    ConnectVt v{0x140bc4e18, 0x140bc4ea8, 0x140bc4e60, sub_1400d0ec0};
    NolockConnect(result, impl, slot, v);
    guard.state = 0;
    sub_140088b80(&lk);
    return result;
}

#define GB28_CONNECT(VA, ERASE, COPY, CTRL, BODY, SCB, POS)                                   \
    extern "C" char* sub_##ERASE(void* list, void* key, char** it);                       \
    extern "C" void sub_##COPY(void* out, void* state, void* list);                       \
    extern "C" void sub_##POS(void* out, void* map, const void* key);                     \
    void** SignalImpl_Connect_##VA(void** result, void** impl, char* slot) {               \
        ConnectVt v{0x##CTRL, 0x##BODY, 0x##SCB, sub_##POS};                                \
        return ConnectDb20(result, impl, slot, sub_##ERASE, sub_##COPY, v);                 \
    }

}  // namespace gt::world

namespace gt::world {
// clang-format off
GB28_CONNECT(14008db20, 1400bdd20, 1400b6250, 140bc5158, 140bc5228, 140bc51a0, 1400d07e0)
GB28_CONNECT(14008e170, 1400be2a0, 1400b65d0, 140bc5088, 140bc5118, 140bc50d0, 1400d0aa0)
GB28_CONNECT(14008e7a0, 1400be820, 1400b6950, 140bc4fb8, 140bc5048, 140bc5000, 1400d0c00)
GB28_CONNECT(14008edc0, 1400beda0, 1400b6cd0, 140bc4ee8, 140bc4f78, 140bc4f30, 1400d0d60)
GB28_CONNECT(14008f3e0, 1400bf320, 1400b7050, 140bc4d48, 140bc4dd8, 140bc4d90, 1400d1020)
GB28_CONNECT(14008fa30, 1400bf8a0, 1400b94c0, 140bc4c68, 140bc4cf8, 140bc4cb0, 1400d1180)
GB28_CONNECT(140090090, 1400bfe20, 1400b9840, 140bc4b98, 140bc4c28, 140bc4be0, 1400d12e0)
// clang-format on
}  // namespace gt::world

GB_HOOK(0x14008bbb0, gt::world::GroupedList_Destroy_14008bbb0)
GB_HOOK(0x14008bc70, gt::world::GroupedList_Destroy_14008bc70)
GB_HOOK(0x14008bd30, gt::world::GroupedList_Destroy_14008bd30)
GB_HOOK(0x14008bdf0, gt::world::GroupedList_Destroy_14008bdf0)
GB_HOOK(0x14008beb0, gt::world::GroupedList_Destroy_14008beb0)
GB_HOOK(0x14008bf70, gt::world::GroupedList_Destroy_14008bf70)
GB_HOOK(0x14008c030, gt::world::GroupedList_Destroy_14008c030)
GB_HOOK(0x14008c0f0, gt::world::Deque_InitializeMap_14008c0f0)
GB_HOOK(0x14008c1b0, gt::world::RbTree_Erase_14008c1b0)
GB_HOOK(0x14008c280, gt::world::RbTree_Erase_14008c280)
GB_HOOK(0x14008c2e0, gt::world::SpCountedBase_WeakRelease_14008c2e0)
GB_HOOK(0x14008c300, gt::world::StringConcat_14008c300)
GB_HOOK(0x14008c3c0, gt::world::SignalImpl_Locked_14008c3c0)
GB_HOOK(0x14008c540, gt::world::SignalImpl_Locked_14008c540)
GB_HOOK(0x14008c6c0, gt::world::SignalImpl_Locked_14008c6c0)
GB_HOOK(0x14008c840, gt::world::SignalImpl_Locked_14008c840)
GB_HOOK(0x14008c9c0, gt::world::SignalImpl_Connect_14008c9c0)
GB_HOOK(0x14008db20, gt::world::SignalImpl_Connect_14008db20)
GB_HOOK(0x14008e170, gt::world::SignalImpl_Connect_14008e170)
GB_HOOK(0x14008e7a0, gt::world::SignalImpl_Connect_14008e7a0)
GB_HOOK(0x14008edc0, gt::world::SignalImpl_Connect_14008edc0)
GB_HOOK(0x14008f3e0, gt::world::SignalImpl_Connect_14008f3e0)
GB_HOOK(0x14008fa30, gt::world::SignalImpl_Connect_14008fa30)
GB_HOOK(0x140090090, gt::world::SignalImpl_Connect_140090090)
