// Batch gt-0029 (batch index 28): gt-app functions 0x1400906f0 .. 0x140097bd0.
//
// Contents (identified from code shape; boost::signals2 / libstdc++ are inlined
// into the app by LTO):
//  * 16 instantiations of boost::signals2::detail::signal_impl<...>::connect(
//    const slot_type&, connect_position = at_back): garbage_collecting_lock,
//    nolock_force_unique_connection_list (inline cleanup loop or the out-of-line
//    nolock_cleanup_connections_from), boost::make_shared<connection_body>,
//    grouped_list::push_back(back_ungrouped_slots) and the returned connection.
//    15 share one code shape (ConnectImpl, parameterised by the per-instance
//    vtables / helpers); 0x140095e40 additionally inlines the invocation_state
//    copy (grouped_list copy constructor with the group-map iterator fix-up).
//  * 4 identical connect(group, slot, position) wrappers (lock + 0x1400a9470).
//  * std::_Rb_tree::_M_erase for a 0x30-byte trivially destructible node.
//  * App hotkey lambda (510000 FPS toggle / 510001 / 510004), two other App
//    lambda invokers, std::ctype<char>::widen with __check_facet,
//  * 15 std::function _M_manager instances for locally stored functors.
//
// Exception semantics: every landing pad of the originals is reproduced by
// guard objects (cleanup-only) or try/catch(...){...; throw;} where the
// original catches and rethrows; calls the originals keep outside their LSDA
// call-site tables are declared noexcept.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
__declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs) noexcept;

void* sub_140af2030(std::uint64_t size);                    // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size) noexcept;   // operator delete(void*, size_t)
void sub_140001a90(void* pn) noexcept;                      // boost sp_counted_base::release()
void sub_140001ae0(void* pn) noexcept;                      // boost sp_counted_base::weak_release()
void sub_140088b80(void* lock) noexcept;                    // ~garbage_collecting_lock
void sub_140b6df20(void* lock) noexcept;                    // ~auto_buffer (lock storage)
void sub_1400888e0(void* body, void* lock);                 // connection_body_base::dec_slot_refcount
void* sub_1400dcdb0(void* cb) noexcept;                     // sp_counted_impl_pd::get_untyped_deleter
void sub_1400bd9e0(void* dst, const void* src);             // slot_base tracked-vector copy
void sub_140078310(void* vec) noexcept;                     // ~tracked-object vector
void sub_140ae6730(void* node, void* pos) noexcept;         // _List_node_base::_M_hook
void sub_140aecde0(bool left, void* node, void* parent, void* header) noexcept;  // _Rb_tree_insert_and_rebalance
void* sub_140aec260(void* node) noexcept;                   // _Rb_tree_increment
void* sub_1400d3e50(void* src_root, void* parent);          // _Rb_tree::_M_copy (group map)
void sub_1400bc5c0(void* sig, void* lock, void* begin, std::int32_t count);  // nolock_cleanup_connections_from
void sub_140b6ea76(void* node) noexcept;                    // list node destroy (shared_ptr + free)
void sub_140b6ff71(void* list) noexcept;                    // delete grouped_list
void sub_1400a9470(void* result, void* sig, void* lock, void* a3, void* a4);  // nolock_connect
void sub_140b6d3d0(void* fns) noexcept;                     // ~(6 std::function aggregate)
void sub_140218d80(void* a1, void* a2, void* a3, void* a4, std::uint64_t a5, void* fns);
std::uint64_t sub_140305160(const char* fmt, ...);          // log printf
std::uint64_t sub_14006bc10(void* app, std::int32_t id);
void sub_140088ca0(void* sig_impl, void* variant);          // signal<void(Variant*)>::operator()
std::uint64_t sub_1405c1c30(float v);
std::uint64_t sub_14012ad30(void* p);
[[noreturn]] void sub_140b998c0();                          // std::__throw_bad_cast
void sub_140a369e0(void* ctype);                            // ctype<char>::_M_widen_init
void sub_1400949b0(void* node);                             // self (recursive _M_erase)

// std::function managers / invokers referenced by 0x1400914e0
void sub_1400a16d0();
void sub_1400a9a10();
void sub_1400a1710();
void sub_1400a1700();
void sub_1400a1750();
void sub_1400a60e0();
void sub_1400a17a0();
void sub_1400a1790();
void sub_1400a17e0();
void sub_1400a9a80();

// slot destructors called from the catch pads
void sub_14000fe00(void* slot) noexcept;
void sub_14000ff20(void* slot) noexcept;
void sub_140010880(void* slot) noexcept;
void sub_140017250(void* slot) noexcept;
}

namespace gt::options {
namespace {

using Byte = std::uint8_t;
using u64 = std::uint64_t;

template <class T>
inline T& F(const void* base, u64 off) {
    return GB_FIELD(T, base, off);
}

inline void AtomicInc(void* p) { __atomic_add_fetch(static_cast<std::int32_t*>(p), 1, __ATOMIC_SEQ_CST); }

// boost::signals2::detail::garbage_collecting_lock<mutex>
struct GcLock {
    Byte storage[0xa0];      // auto_buffer<shared_ptr<void>, store_n_objects<10>> inline storage
    std::uint64_t capacity;  // +0xa0
    Byte* buffer;            // +0xa8
    std::uint64_t size;      // +0xb0
    void* cs;                // +0xb8
};
static_assert(offsetof(GcLock, capacity) == 0xa0);
static_assert(offsetof(GcLock, buffer) == 0xa8);
static_assert(offsetof(GcLock, size) == 0xb0);
static_assert(offsetof(GcLock, cs) == 0xb8);

// Pad of the EnterCriticalSection call: ~auto_buffer when a buffer exists.
struct BufGuard {
    GcLock* l;
    bool armed;
    ~BufGuard() {
        if (armed && l->buffer != nullptr) sub_140b6df20(l);
    }
};
struct LockGuard {
    GcLock* l;
    ~LockGuard() { sub_140088b80(l); }
};
struct ReleaseGuard {
    Byte* pn;
    bool armed;
    ~ReleaseGuard() {
        if (armed) sub_140001a90(pn);
    }
};
// ~shared_count of a member that may still be null (reads the field at unwind time).
struct FieldReleaseGuard {
    Byte* obj;
    u64 off;
    bool armed;
    ~FieldReleaseGuard() {
        if (armed) {
            Byte* pn = F<Byte*>(obj, off);
            if (pn != nullptr) sub_140001a90(pn);
        }
    }
};
struct DeleteGuard {
    Byte* p;
    u64 size;
    bool armed;
    ~DeleteGuard() {
        if (armed) sub_140af1ff0(p, size);
    }
};
struct VecGuard {
    Byte* v;
    bool armed;
    ~VecGuard() {
        if (armed) sub_140078310(v);
    }
};

inline void InitLock(GcLock& lock, Byte* sig) {
    lock.capacity = 10;
    lock.buffer = lock.storage;
    lock.size = 0;
    lock.cs = F<void*>(sig, 0x18);
}

// boost::function<...> copy as inlined into slot_type's copy constructor
// (+0x18 vtable pointer, bit 0 = trivially copyable, +0x20 24-byte buffer).
inline void FunctionCopy(Byte* dst, const Byte* src) {
    u64 vt = F<u64>(src, 0x18);
    if (vt != 0) {
        F<u64>(dst, 0x18) = vt;
        if ((vt & 1) != 0) {
            std::memcpy(dst + 0x20, src + 0x20, 0x10);
            F<u64>(dst + 0x20, 0x10) = F<u64>(src + 0x20, 0x10);
        } else {
            using Mgr = void (*)(const void*, void*, std::int32_t);
            (*reinterpret_cast<Mgr*>(vt & ~u64{1}))(src + 0x20, dst + 0x20, 0);  // clone_functor_tag
        }
    } else {
        F<u64>(dst, 0x18) = 0;
    }
}

// ~slot_type inlined: ~boost::function (destroy_functor_tag) then ~vector.
inline void SlotDestroyInline(Byte* s) noexcept {
    u64 vt = F<u64>(s, 0x18);
    if (vt != 0 && (vt & 1) == 0) {
        using Mgr = void (*)(void*, void*, std::int32_t) noexcept;
        Mgr m = *reinterpret_cast<Mgr*>(vt & ~u64{1});
        if (m != nullptr) m(s + 0x20, s + 0x20, 2);
    }
    sub_140078310(s);
}

// Partially constructed connection_body (ctor threw): ~connection_body_base
// (vtable reset, ~weak_ptr _weak_blocker) then ~shared_ptr of make_shared.
template <class Cfg>
struct BodyGuard {
    Byte* d;   // sp_ms_deleter (initialized_ flag at +0, object at +8)
    Byte* cb;  // control block
    bool armed;
    ~BodyGuard() {
        if (!armed) return;
        Byte* base_vt;
        if constexpr (Cfg::kBaseVtLoad)
            base_vt = GB_G(Byte*, Cfg::kBaseVt) + 0x10;
        else
            base_vt = GB_GP(Byte, Cfg::kBaseVt);
        Byte* weak = F<Byte*>(d, 0x18);
        F<Byte*>(d, 0x8) = base_vt;
        if (weak != nullptr) sub_140001ae0(weak);
        sub_140001a90(cb);
    }
};

template <class Cfg>
inline void SlotDelete(Byte* s) noexcept {
    if constexpr (Cfg::kSlotDtor == 0)
        SlotDestroyInline(s);
    else
        GB_FNP(void(void*) noexcept, Cfg::kSlotDtor)(s);
}

// Tracked-object expiry test (slot_base::expired()): variant which() is
// decoded with the backup-index xor; 2 = foreign_void_weak_ptr (virtual
// expired()), otherwise weak_ptr (null or use_count == 0).
inline bool SlotHasExpiredTracked(Byte* slot) {
    Byte* e = F<Byte*>(slot, 0);
    if (e == F<Byte*>(slot, 8)) return false;
    for (;;) {
        std::int32_t w = F<std::int32_t>(e, 0);
        std::int32_t idx = w ^ (w >> 31);
        bool expired;
        if (idx == 2) {
            Byte* fp = F<Byte*>(e, 8);
            expired = GB_VCALL(bool(void*), fp, 0x18)(fp);
        } else {
            Byte* pn = F<Byte*>(e, 0x10);
            expired = (pn == nullptr) || F<std::int32_t>(pn, 8) == 0;
        }
        if (expired) return true;
        e += 0x18;
        if (F<Byte*>(slot, 8) == e) return false;
    }
}

// One iteration of nolock_cleanup_connections_from: returns the next iterator.
template <class Cfg>
inline Byte* CleanupOne(Byte* sig, GcLock* lock, Byte* it, Byte*& list) {
    Byte* body = F<Byte*>(it, 0x10);
    Byte* slot = F<Byte*>(body, 0x20);
    if (slot != nullptr && F<Byte*>(slot, 0) != F<Byte*>(slot, 8)) {
        if (SlotHasExpiredTracked(slot) && F<Byte>(body, 0x18) != 0) {
            F<Byte>(body, 0x18) = 0;
            sub_1400888e0(body, lock);
        }
        list = F<Byte*>(F<Byte*>(sig, 0), 0);
        body = F<Byte*>(it, 0x10);
    }
    if (F<Byte>(body, 0x18) != 0) return F<Byte*>(it, 0);
    Byte* cur = it;
    Byte* next = GB_FNP(Byte*(void*, void*, Byte**), Cfg::kErase)(list, body + 0x40, &cur);
    list = F<Byte*>(F<Byte*>(sig, 0), 0);
    return next;
}

// nolock_force_unique_connection_list(lock) with the cleanup loop inlined.
template <class Cfg>
inline void ForceUniqueInline(Byte* sig, GcLock* lock) {
    Byte* pn = F<Byte*>(sig, 8);
    Byte* it;
    if (pn != nullptr && F<std::int32_t>(pn, 8) == 1) {
        Byte* list = F<Byte*>(F<Byte*>(sig, 0), 0);
        it = F<Byte*>(sig, 0x10);
        if (list == it) {
            it = F<Byte*>(list, 0);
            if (it == list) {
                F<Byte*>(sig, 0x10) = it;
                return;
            }
        }
        std::int32_t i = 2;
        for (;;) {
            it = CleanupOne<Cfg>(sig, lock, it, list);
            if (list == it || i == 1) break;
            i = 1;
        }
    } else {
        u64 tmp[2];
        Byte* state = F<Byte*>(sig, 0);
        GB_FNP(void(void*, void*, void*), Cfg::kCopy)(tmp, state, F<Byte*>(state, 0));
        Byte* old = F<Byte*>(sig, 8);
        F<u64>(sig, 0) = tmp[0];
        F<u64>(sig, 8) = tmp[1];
        if (old != nullptr) sub_140001a90(old);
        Byte* list = F<Byte*>(F<Byte*>(sig, 0), 0);
        it = F<Byte*>(list, 0);
        if (it != list) {
            do {
                it = CleanupOne<Cfg>(sig, lock, it, list);
            } while (list != it);
        }
    }
    F<Byte*>(sig, 0x10) = it;
}

struct GroupKeyValue {
    std::int32_t first;  // slot_meta_group
    Byte has_value;      // optional<int> initialized flag
    Byte pad_5[3];
    std::int32_t value;
    Byte pad_c[4];
    Byte* list_it;       // map value: list iterator
};
static_assert(offsetof(GroupKeyValue, value) == 8);
static_assert(offsetof(GroupKeyValue, list_it) == 0x10);

// create_new_connection + grouped_list::push_back(back_ungrouped) +
// set_group_key + return connection(newConnectionBody).
template <class Cfg>
inline void CreateAndPushBack(Byte** result, Byte* sig, const Byte* slot) {
    Byte* cb;
    try {
        cb = static_cast<Byte*>(sub_140af2030(0x70));
    } catch (...) {
        throw;
    }
    F<u64>(cb, 8) = 0x100000001ull;
    F<Byte*>(cb, 0) = GB_GP(Byte, Cfg::kCbVt);
    F<u64>(cb, 0x10) = 0;
    F<Byte>(cb, 0x18) = 0;
    Byte* d = static_cast<Byte*>(sub_1400dcdb0(cb));
    F<u64>(d, 0x18) = 0;
    F<u64>(d, 0x20) = 0x100000001ull;  // _connected = true, m_slot_refcount = 1
    F<Byte*>(d, 0x8) = GB_GP(Byte, Cfg::kBodyVt);
    F<u64>(d, 0x10) = 0;
    {
        BodyGuard<Cfg> bg{d, cb, true};
        Byte* s = static_cast<Byte*>(sub_140af2030(0x38));
        {
            DeleteGuard dg{s, 0x38, true};
            sub_1400bd9e0(s, slot);
            {
                VecGuard vg{s, true};
                FunctionCopy(s, slot);
                vg.armed = false;
            }
            dg.armed = false;
        }
        F<Byte*>(d, 0x28) = s;
        F<u64>(d, 0x30) = 0;
        Byte* cnt;
        {
            FieldReleaseGuard sg{d, 0x30, true};
            try {
                cnt = static_cast<Byte*>(sub_140af2030(0x18));
            } catch (...) {
                SlotDelete<Cfg>(s);
                sub_140af1ff0(s, 0x38);
                throw;
            }
            sg.armed = false;
        }
        F<Byte*>(d, 0x30) = cnt;
        F<Byte*>(cnt, 0) = GB_GP(Byte, Cfg::kSlotCntVt);
        F<Byte*>(cnt, 0x10) = s;
        F<u64>(cnt, 8) = 0x100000001ull;
        F<Byte*>(d, 0x38) = F<Byte*>(sig, 0x18);
        Byte* mpn = F<Byte*>(sig, 0x20);
        F<Byte*>(d, 0x40) = mpn;
        if (mpn != nullptr) AtomicInc(mpn + 8);
        F<std::int32_t>(d, 0x48) = 0;
        F<Byte>(d, 0x4c) = 0;
        F<Byte>(d, 0) = 1;  // sp_ms_deleter initialized_
        bg.armed = false;
    }
    AtomicInc(cb + 8);
    sub_140001a90(cb);
    Byte* body = d + 8;
    {
        ReleaseGuard rg{cb, true};
        Byte* list = F<Byte*>(F<Byte*>(sig, 0), 0);
        Byte* header = list + 0x20;
        Byte* node = static_cast<Byte*>(sub_140af2030(0x20));
        F<Byte*>(node, 0x10) = body;
        F<Byte*>(node, 0x18) = cb;
        AtomicInc(cb + 8);
        sub_140ae6730(node, list);
        F<u64>(list, 0x10) += 1;
        Byte* x = F<Byte*>(list, 0x28);
        Byte* y = header;
        while (x != nullptr) {
            Byte* l = F<Byte*>(x, 0x10);
            Byte* r = F<Byte*>(x, 0x18);
            if (F<std::int32_t>(x, 0x20) > 1) {
                y = x;
                x = l;
            } else {
                x = r;
            }
        }
        if (header == y || F<std::int32_t>(y, 0x20) != 2) {
            GroupKeyValue kv{};
            kv.value = 0;
            kv.first = 2;  // back_ungrouped_slots
            kv.has_value = 0;
            kv.list_it = node;
            Byte* pos[2];
            GB_FNP(void(void*, void*, void*), Cfg::kMapPos)(pos, list + 0x18, &kv);
            Byte* parent = pos[1];
            if (parent != nullptr) {
                bool left = pos[0] != nullptr || header == parent;
                if (!left)
                    left = static_cast<std::uint32_t>(F<std::int32_t>(parent, 0x20) - 3) <= 0x7ffffffcu;
                Byte* mn = static_cast<Byte*>(sub_140af2030(0x38));
                F<Byte*>(mn, 0x30) = kv.list_it;
                std::memcpy(mn + 0x20, &kv, 0x10);
                sub_140aecde0(left, mn, parent, header);
                F<u64>(list, 0x40) += 1;
            }
        }
        rg.armed = false;
    }
    F<std::int32_t>(d, 0x48) = 2;
    F<Byte>(d, 0x4c) = 0;
    F<std::int32_t>(d, 0x50) = 0;
    AtomicInc(cb + 0xc);
    result[0] = body;
    result[1] = cb;
    AtomicInc(cb + 0xc);
    sub_140001ae0(cb);
    sub_140001a90(cb);
}

template <class Cfg>
inline Byte** ConnectImpl(Byte** result, Byte* sig, const Byte* slot) {
    GcLock lock;
    InitLock(lock, sig);
    {
        BufGuard bg{&lock, true};
        EnterCriticalSection(lock.cs);
        bg.armed = false;
    }
    {
        LockGuard lg{&lock};
        ForceUniqueInline<Cfg>(sig, &lock);
        CreateAndPushBack<Cfg>(result, sig, slot);
    }
    return result;
}

#define GB_CONNECT_CFG(NAME, COPY, CBVT, BODYVT, SLOTCNTVT, MAPPOS, ERASE, BASELOAD, BASEVT, SLOTDTOR) \
    struct NAME {                                                                                       \
        static constexpr u64 kCopy = COPY;                                                              \
        static constexpr u64 kCbVt = CBVT;                                                              \
        static constexpr u64 kBodyVt = BODYVT;                                                          \
        static constexpr u64 kSlotCntVt = SLOTCNTVT;                                                    \
        static constexpr u64 kMapPos = MAPPOS;                                                          \
        static constexpr u64 kErase = ERASE;                                                            \
        static constexpr bool kBaseVtLoad = BASELOAD;                                                   \
        static constexpr u64 kBaseVt = BASEVT;                                                          \
        static constexpr u64 kSlotDtor = SLOTDTOR;                                                      \
    };

GB_CONNECT_CFG(C_1400906f0, 0x1400b9bc0, 0x140bc4ac8, 0x140bc4b58, 0x140bc4b10, 0x1400d1440, 0x1400c03a0, false, 0x140bc51e8, 0x14000fe00)
GB_CONNECT_CFG(C_140090d20, 0x1400b9f40, 0x140bc49f8, 0x140bc4a88, 0x140bc4a40, 0x1400d15a0, 0x1400c7da0, false, 0x140bc51e8, 0x14000ff20)
GB_CONNECT_CFG(C_140091700, 0x1400ba2c0, 0x140bc7eb8, 0x140bc7f48, 0x140bc7f00, 0x1400d1700, 0x1400c8320, true, 0x140d08a60, 0)
GB_CONNECT_CFG(C_140091d50, 0x1400ba640, 0x140bc7de8, 0x140bc7e78, 0x140bc7e30, 0x1400d1860, 0x1400c88a0, true, 0x140d08a60, 0)
GB_CONNECT_CFG(C_1400923b0, 0x1400ba9c0, 0x140bc7d18, 0x140bc7da8, 0x140bc7d60, 0x1400d19c0, 0x1400c8e20, true, 0x140d08a60, 0)
GB_CONNECT_CFG(C_140092a10, 0x1400bad40, 0x140bc7c48, 0x140bc7cd8, 0x140bc7c90, 0x1400d1b20, 0x1400c93a0, true, 0x140d08a60, 0)
GB_CONNECT_CFG(C_140093070, 0x1400b3e10, 0x140bc7b78, 0x140bc7c08, 0x140bc7bc0, 0x1400d1c80, 0x1400b3890, true, 0x140d08a60, 0x140010880)
GB_CONNECT_CFG(C_1400936a0, 0x1400bb0c0, 0x140bc7a98, 0x140bc7b28, 0x140bc7ae0, 0x1400d1de0, 0x1400c9920, true, 0x140d08a60, 0)
GB_CONNECT_CFG(C_140093cf0, 0x1400bb440, 0x140bc79c8, 0x140bc7a58, 0x140bc7a10, 0x1400d1f40, 0x1400c9ea0, true, 0x140d08a60, 0)
GB_CONNECT_CFG(C_140094350, 0x1400bb7c0, 0x140bc78f8, 0x140bc7988, 0x140bc7940, 0x1400d20a0, 0x1400ca420, true, 0x140d08a60, 0)
GB_CONNECT_CFG(C_140094b60, 0x1400bbb40, 0x140bc7818, 0x140bc78a8, 0x140bc7860, 0x1400d2200, 0x1400ca9a0, true, 0x140d08a60, 0)
GB_CONNECT_CFG(C_1400951b0, 0x1400bbec0, 0x140bc7748, 0x140bc77d8, 0x140bc7790, 0x1400d2360, 0x1400caf20, true, 0x140d08a60, 0)
GB_CONNECT_CFG(C_140095810, 0x1400bc240, 0x140bc7668, 0x140bc76f8, 0x140bc76b0, 0x1400d24c0, 0x1400cb4a0, true, 0x140d08a60, 0x140017250)
GB_CONNECT_CFG(C_140096610, 0x1400bccb0, 0x140bc74c8, 0x140bc7558, 0x140bc7510, 0x1400d2780, 0x1400cba20, true, 0x140d08a60, 0)
GB_CONNECT_CFG(C_140096c70, 0x1400bd030, 0x140bc73f8, 0x140bc7488, 0x140bc7440, 0x1400d28e0, 0x1400cbfa0, true, 0x140d08a60, 0)
// 0x140095e40: state copy inlined, cleanup out of line (kCopy/kErase unused).
GB_CONNECT_CFG(C_140095e40, 0, 0x140bc7598, 0x140bc7628, 0x140bc75e0, 0x1400d2620, 0, true, 0x140d08a60, 0)
#undef GB_CONNECT_CFG

// Partially built grouped_list copy: destroy the list nodes, free the object.
struct ListCopyGuard {
    Byte* nl;
    bool armed;
    ~ListCopyGuard() {
        if (!armed) return;
        Byte* p = F<Byte*>(nl, 0);
        while (p != nl) {
            Byte* n = p;
            p = F<Byte*>(p, 0);
            sub_140b6ea76(n);
        }
        sub_140af1ff0(nl, 0x50);
    }
};

// boost::shared_ptr control block release with the devirtualised default
// destroy() (0x1400014a0, "delete this") check.
inline void SpReleaseInline(Byte* pi) noexcept {
    if (__atomic_sub_fetch(&F<std::int32_t>(pi, 8), 1, __ATOMIC_SEQ_CST) == 0) {
        GB_VCALL(void(void*) noexcept, pi, 0x10)(pi);  // dispose()
        if (__atomic_sub_fetch(&F<std::int32_t>(pi, 0xc), 1, __ATOMIC_SEQ_CST) == 0) {
            auto destroy = GB_VCALL(void(void*) noexcept, pi, 0x18);
            if (reinterpret_cast<Byte*>(destroy) == GB_GP(Byte, 0x1400014a0))
                GB_VCALL(void(void*) noexcept, pi, 0x8)(pi);  // deleting destructor
            else
                destroy(pi);
        }
    }
}

}  // namespace

// ---------------------------------------------------------------------------
// signal_impl::connect(const slot_type&, connect_position at_back)
Byte** SignalConnect_1400906f0(Byte** r, Byte* s, const Byte* sl) { return ConnectImpl<C_1400906f0>(r, s, sl); }
Byte** SignalConnect_140090d20(Byte** r, Byte* s, const Byte* sl) { return ConnectImpl<C_140090d20>(r, s, sl); }
Byte** SignalConnect_140091700(Byte** r, Byte* s, const Byte* sl) { return ConnectImpl<C_140091700>(r, s, sl); }
Byte** SignalConnect_140091d50(Byte** r, Byte* s, const Byte* sl) { return ConnectImpl<C_140091d50>(r, s, sl); }
Byte** SignalConnect_1400923b0(Byte** r, Byte* s, const Byte* sl) { return ConnectImpl<C_1400923b0>(r, s, sl); }
Byte** SignalConnect_140092a10(Byte** r, Byte* s, const Byte* sl) { return ConnectImpl<C_140092a10>(r, s, sl); }
Byte** SignalConnect_140093070(Byte** r, Byte* s, const Byte* sl) { return ConnectImpl<C_140093070>(r, s, sl); }
Byte** SignalConnect_1400936a0(Byte** r, Byte* s, const Byte* sl) { return ConnectImpl<C_1400936a0>(r, s, sl); }
Byte** SignalConnect_140093cf0(Byte** r, Byte* s, const Byte* sl) { return ConnectImpl<C_140093cf0>(r, s, sl); }
Byte** SignalConnect_140094350(Byte** r, Byte* s, const Byte* sl) { return ConnectImpl<C_140094350>(r, s, sl); }
Byte** SignalConnect_140094b60(Byte** r, Byte* s, const Byte* sl) { return ConnectImpl<C_140094b60>(r, s, sl); }
Byte** SignalConnect_1400951b0(Byte** r, Byte* s, const Byte* sl) { return ConnectImpl<C_1400951b0>(r, s, sl); }
Byte** SignalConnect_140095810(Byte** r, Byte* s, const Byte* sl) { return ConnectImpl<C_140095810>(r, s, sl); }
Byte** SignalConnect_140096610(Byte** r, Byte* s, const Byte* sl) { return ConnectImpl<C_140096610>(r, s, sl); }
Byte** SignalConnect_140096c70(Byte** r, Byte* s, const Byte* sl) { return ConnectImpl<C_140096c70>(r, s, sl); }

// 0x140095e40: connect() whose nolock_force_unique_connection_list inlines
// boost::make_shared<invocation_state>(*_shared_state, connection_bodies())
// (grouped_list copy + group-map iterator fix-up) and calls the out-of-line
// nolock_cleanup_connections_from (0x1400bc5c0).
Byte** SignalConnect_140095e40(Byte** result, Byte* sig, const Byte* slot) {
    GcLock lock;
    InitLock(lock, sig);
    {
        BufGuard bg{&lock, true};
        EnterCriticalSection(lock.cs);
        bg.armed = false;
    }
    {
        LockGuard lg{&lock};
        Byte* pn = F<Byte*>(sig, 8);
        if (pn != nullptr && F<std::int32_t>(pn, 8) == 1) {
            Byte* list = F<Byte*>(F<Byte*>(sig, 0), 0);
            Byte* from = (F<Byte*>(sig, 0x10) == list) ? F<Byte*>(list, 0) : F<Byte*>(sig, 0x10);
            sub_1400bc5c0(sig, &lock, from, 2);
        } else {
            Byte* oldstate = F<Byte*>(sig, 0);
            Byte* src = F<Byte*>(oldstate, 0);  // other grouped_list
            Byte* cb;
            try {
                cb = static_cast<Byte*>(sub_140af2030(0x40));
            } catch (...) {
                throw;
            }
            F<u64>(cb, 8) = 0x100000001ull;
            Byte* cbvt = GB_G(Byte*, 0x140d08550);
            F<u64>(cb, 0x10) = 0;
            F<Byte>(cb, 0x18) = 0;
            F<Byte*>(cb, 0) = cbvt + 0x10;
            using GetDeleter = Byte* (*)(Byte*) noexcept;
            Byte* d = (*reinterpret_cast<GetDeleter*>(cbvt + 0x40))(cb);
            {
                ReleaseGuard rg{cb, true};
                Byte* nl = static_cast<Byte*>(sub_140af2030(0x50));
                F<Byte*>(nl, 0) = nl;
                F<Byte*>(nl, 8) = nl;
                F<u64>(nl, 0x10) = 0;
                Byte* header = nl + 0x20;
                Byte* leftmost = header;
                {
                    ListCopyGuard lcg{nl, true};
                    for (Byte* p = F<Byte*>(src, 0); p != src; p = F<Byte*>(p, 0)) {
                        Byte* n = static_cast<Byte*>(sub_140af2030(0x20));
                        F<u64>(n, 0x10) = F<u64>(p, 0x10);
                        Byte* epn = F<Byte*>(p, 0x18);
                        F<Byte*>(n, 0x18) = epn;
                        if (epn != nullptr) AtomicInc(epn + 8);
                        sub_140ae6730(n, nl);
                        F<u64>(nl, 0x10) += 1;
                    }
                    F<u64>(nl, 0x28) = 0;
                    Byte* sroot = F<Byte*>(src, 0x28);
                    F<std::int32_t>(nl, 0x20) = 0;
                    F<Byte*>(nl, 0x30) = header;
                    F<Byte*>(nl, 0x38) = header;
                    F<u64>(nl, 0x40) = 0;
                    if (sroot != nullptr) {
                        Byte* root = static_cast<Byte*>(sub_1400d3e50(sroot, header));
                        Byte* x = root;
                        do {
                            leftmost = x;
                            x = F<Byte*>(x, 0x10);
                        } while (x != nullptr);
                        F<Byte*>(nl, 0x30) = leftmost;
                        Byte* rightmost;
                        x = root;
                        do {
                            rightmost = x;
                            x = F<Byte*>(x, 0x18);
                        } while (x != nullptr);
                        u64 count = F<u64>(src, 0x40);
                        F<Byte*>(nl, 0x38) = rightmost;
                        F<Byte*>(nl, 0x28) = root;
                        F<u64>(nl, 0x40) = count;
                    }
                    lcg.armed = false;
                }
                // fix up _group_map: point each value at the matching node of the new list
                Byte* src_end = src + 0x20;
                Byte* om = F<Byte*>(src, 0x30);
                if (om != src_end) {
                    Byte* tl = F<Byte*>(nl, 0);
                    Byte* tm = leftmost;
                    for (;;) {
                        F<Byte*>(tm, 0x30) = tl;
                        Byte* ol = F<Byte*>(om, 0x30);
                        om = static_cast<Byte*>(sub_140aec260(om));
                        Byte* next_l;
                        bool skip_walk = false;
                        if (om == src_end) {
                            if (ol == src) break;
                            next_l = src;
                        } else {
                            next_l = F<Byte*>(om, 0x30);
                            if (ol == next_l) skip_walk = true;
                        }
                        if (!skip_walk) {
                            do {
                                ol = F<Byte*>(ol, 0);
                                tl = F<Byte*>(tl, 0);
                            } while (ol != next_l);
                            if (om == src_end) break;
                        }
                        tm = static_cast<Byte*>(sub_140aec260(tm));
                    }
                }
                F<Byte*>(d, 8) = nl;
                F<u64>(d, 0x10) = 0;
                Byte* c;
                {
                    FieldReleaseGuard pg{d, 0x10, true};
                    try {
                        c = static_cast<Byte*>(sub_140af2030(0x18));
                    } catch (...) {
                        sub_140b6ff71(nl);
                        throw;
                    }
                    pg.armed = false;
                }
                Byte* cvt = GB_G(Byte*, 0x140d08370);
                F<Byte*>(c, 0x10) = nl;
                F<u64>(c, 8) = 0x100000001ull;
                F<Byte*>(c, 0) = cvt + 0x10;
                F<Byte*>(d, 0x10) = c;
                F<Byte*>(d, 0x18) = F<Byte*>(oldstate, 0x10);  // _combiner
                Byte* cpn = F<Byte*>(oldstate, 0x18);
                F<Byte*>(d, 0x20) = cpn;
                if (cpn != nullptr) AtomicInc(cpn + 8);
                F<Byte>(d, 0) = 1;
                rg.armed = false;
            }
            AtomicInc(cb + 8);
            sub_140001a90(cb);
            Byte* newstate = d + 8;
            Byte* old = F<Byte*>(sig, 8);
            F<Byte*>(sig, 8) = cb;
            F<Byte*>(sig, 0) = newstate;
            if (old != nullptr) {
                sub_140001a90(old);
                newstate = F<Byte*>(sig, 0);
            }
            sub_1400bc5c0(sig, &lock, F<Byte*>(F<Byte*>(newstate, 0), 0), 0);
        }
        CreateAndPushBack<C_140095e40>(result, sig, slot);
    }
    return result;
}

// 0x1400972d0 / 0x140097450 / 0x1400975d0 / 0x140097750: connect(group, slot,
// position) wrappers: garbage_collecting_lock + nolock_connect (0x1400a9470),
// then the lock destructor inlined (unlock, release collected trash).
Byte* SignalConnectGroup(Byte* result, Byte* sig, void* a3, void* a4) {
    GcLock lock;
    InitLock(lock, sig);
    {
        BufGuard bg{&lock, true};
        EnterCriticalSection(lock.cs);
        bg.armed = false;
    }
    {
        struct Pad {
            GcLock* l;
            bool armed;
            ~Pad() {
                if (armed) sub_140088b80(l);
            }
        } pad{&lock, true};
        sub_1400a9470(result, sig, &lock, a3, a4);
        pad.armed = false;
    }
    LeaveCriticalSection(lock.cs);
    Byte* buf = lock.buffer;
    if (buf == nullptr) return result;
    u64 n = lock.size;
    if (n != 0) {
        Byte* lo = buf - 0x10;
        Byte* p = buf + (n - 1) * 0x10;
        if (lo < p) {
            do {
                Byte* pi = F<Byte*>(p, 8);
                if (pi != nullptr) SpReleaseInline(pi);
                p -= 0x10;
            } while (lo < p);
            buf = lock.buffer;
        }
    }
    u64 cap = lock.capacity;
    if (cap > 10) sub_140af1ff0(buf, cap << 4);
    return result;
}
Byte* SignalConnectGroup_1400972d0(Byte* r, Byte* s, void* a3, void* a4) { return SignalConnectGroup(r, s, a3, a4); }
Byte* SignalConnectGroup_140097450(Byte* r, Byte* s, void* a3, void* a4) { return SignalConnectGroup(r, s, a3, a4); }
Byte* SignalConnectGroup_1400975d0(Byte* r, Byte* s, void* a3, void* a4) { return SignalConnectGroup(r, s, a3, a4); }
Byte* SignalConnectGroup_140097750(Byte* r, Byte* s, void* a3, void* a4) { return SignalConnectGroup(r, s, a3, a4); }

// 0x1400949b0: std::_Rb_tree<...>::_M_erase(node) (0x30-byte nodes, trivial value).
void RbTreeErase30(Byte* x) {
    while (x != nullptr) {
        sub_1400949b0(F<Byte*>(x, 0x18));
        Byte* y = F<Byte*>(x, 0x10);
        sub_140af1ff0(x, 0x30);
        x = y;
    }
}

// 0x140091400: std::function<void(const uint32_t&)> invoker of an App lambda
// handling hotkey ids 510000 (toggle FPS), 510001 and 510004.
std::uint64_t AppHotkeyLambda(Byte** functor, const std::uint32_t* id_p) {
    std::uint32_t id = *id_p;
    if (id == 0x7c834) return sub_140305160(GB_GP(const char, 0x140bc52e0));
    Byte* app = *functor;
    if (id == 0x7c831) return sub_14006bc10(app, 0x7c831);
    if (id != 0x7c830) return id;
    std::uint64_t r = sub_140305160(GB_GP(const char, 0x140bc5324));  // "Toggling FPS"
    Byte now = F<Byte>(app, 0x1b9) ^ 1;
    F<Byte>(app, 0x1b9) = now;
    if (now != 0) return r;
    Byte* v = F<Byte*>(app, 0xd600);  // Variant*
    if (F<std::int32_t>(v, 0) == 0) {
        Byte* sigp = F<Byte*>(v, 0x40);
        F<std::int32_t>(v, 0) = 5;
        F<std::int32_t>(v, 0x10) = 0;
        if (sigp == nullptr) return sub_1405c1c30(0.0f);
        sub_140088ca0(F<void*>(sigp, 8), v);
    }
    std::uint32_t u = F<std::uint32_t>(v, 0x10);
    return sub_1405c1c30(static_cast<float>(static_cast<std::int64_t>(static_cast<u64>(u))));
}

// 0x1400914d0: App lambda invoker forwarding to App+0xdc00.
std::uint64_t AppLambdaDC00(Byte** functor) { return sub_14012ad30(*functor + 0xdc00); }

// 0x1400914e0: App lambda invoker building six std::function callbacks and
// passing them to 0x140218d80.
namespace {
struct StdFunction {
    u64 storage[2];
    void* manager;
    void* invoker;
};
static_assert(sizeof(StdFunction) == 0x20);
struct SixFunctions {
    StdFunction f[6];
};
}  // namespace
void AppLambdaCallbacks(Byte** functor, void* a2) {
    Byte* app = *functor;
    SixFunctions fns;
    fns.f[0] = StdFunction{{0, 0}, nullptr, nullptr};
    fns.f[1] = StdFunction{{0, 0}, reinterpret_cast<void*>(&sub_1400a16d0), reinterpret_cast<void*>(&sub_1400a9a10)};
    fns.f[2] = StdFunction{{reinterpret_cast<u64>(app), 0}, reinterpret_cast<void*>(&sub_1400a1710),
                           reinterpret_cast<void*>(&sub_1400a1700)};
    fns.f[3] = StdFunction{{reinterpret_cast<u64>(app), 0}, reinterpret_cast<void*>(&sub_1400a1750),
                           reinterpret_cast<void*>(&sub_1400a60e0)};
    fns.f[4] = StdFunction{{reinterpret_cast<u64>(app + 0xec30), 0}, reinterpret_cast<void*>(&sub_1400a17a0),
                           reinterpret_cast<void*>(&sub_1400a1790)};
    fns.f[5] = StdFunction{{0, 0}, reinterpret_cast<void*>(&sub_1400a17e0), reinterpret_cast<void*>(&sub_1400a9a80)};
    {
        struct Pad {
            SixFunctions* p;
            bool armed;
            ~Pad() {
                if (armed) sub_140b6d3d0(p);
            }
        } pad{&fns, true};
        sub_140218d80(app + 0x2220, a2, app + 0xec30, app + 0xeb80, 0, &fns);
        pad.armed = false;
    }
    using Mgr = bool (*)(void*, void*, std::int32_t) noexcept;
    for (int i = 5; i >= 0; --i) {
        Mgr m = reinterpret_cast<Mgr>(fns.f[i].manager);
        if (m != nullptr) m(&fns.f[i], &fns.f[i], 3);  // __destroy_functor
    }
}

// 0x1400978d0: std::ctype<char>::widen(char) with __check_facet.
std::uint64_t CtypeWiden(Byte* ct, char c) {
    if (ct == nullptr) sub_140b998c0();
    if (F<Byte>(ct, 0x38) != 0) return F<Byte>(ct, 0x39 + static_cast<Byte>(c));
    sub_140a369e0(ct);
    return GB_VCALL(std::uint64_t(void*, std::int32_t), ct, 0x30)(ct, static_cast<std::int32_t>(c));  // do_widen
}

// std::function _M_manager for locally stored functors: 0 = __get_type_info,
// 1 = __get_functor_ptr, 2 = __clone_functor (bitwise), 3 = destroy (no-op).
#define GB_FN_MANAGER(NAME, TI_EXPR, COPY_STMT)                          \
    std::uint64_t NAME(void** dest, void** src, std::int32_t op) {       \
        if (op == 0) {                                                   \
            *dest = (TI_EXPR);                                           \
            return 0;                                                    \
        }                                                                \
        if (op == 1) {                                                   \
            *dest = src;                                                 \
            return 0;                                                    \
        }                                                                \
        if (op == 2) {                                                   \
            COPY_STMT;                                                   \
        }                                                                \
        return 0;                                                        \
    }
#define GB_COPY8 (dest[0] = src[0])
#define GB_COPY16 std::memcpy(dest, src, 16)
#define GB_COPY0 ((void)0)

GB_FN_MANAGER(FnManager_140091340, GB_GP(void, 0x140bc7b58), GB_COPY8)
GB_FN_MANAGER(FnManager_140091380, GB_GP(void, 0x140bc78d8), GB_COPY8)
GB_FN_MANAGER(FnManager_1400913c0, GB_GP(void, 0x140bc7728), GB_COPY8)
GB_FN_MANAGER(FnManager_140097920, GB_GP(void, 0x140bca1a8), GB_COPY16)
GB_FN_MANAGER(FnManager_140097960, GB_GP(void, 0x140bca198), GB_COPY8)
GB_FN_MANAGER(FnManager_1400979a0, GB_G(void*, 0x140d07bf0), GB_COPY16)
GB_FN_MANAGER(FnManager_1400979e0, GB_GP(void, 0x140bca188), GB_COPY8)
GB_FN_MANAGER(FnManager_140097a20, GB_GP(void, 0x140bca168), GB_COPY0)  // App::Update()::{lambda()#4}
GB_FN_MANAGER(FnManager_140097a50, GB_GP(void, 0x140bca158), GB_COPY8)
GB_FN_MANAGER(FnManager_140097a90, GB_GP(void, 0x140bca148), GB_COPY8)
GB_FN_MANAGER(FnManager_140097ad0, GB_GP(void, 0x140bca138), GB_COPY8)
GB_FN_MANAGER(FnManager_140097b10, GB_GP(void, 0x140bca0d8), GB_COPY16)
GB_FN_MANAGER(FnManager_140097b50, GB_GP(void, 0x140bca0c8), GB_COPY8)
GB_FN_MANAGER(FnManager_140097b90, GB_GP(void, 0x140bca0b8), GB_COPY8)
GB_FN_MANAGER(FnManager_140097bd0, GB_GP(void, 0x140bca0a8), GB_COPY8)
#undef GB_FN_MANAGER
#undef GB_COPY8
#undef GB_COPY16
#undef GB_COPY0

}  // namespace gt::options

GB_HOOK(0x1400906f0, gt::options::SignalConnect_1400906f0)
GB_HOOK(0x140090d20, gt::options::SignalConnect_140090d20)
GB_HOOK(0x140091700, gt::options::SignalConnect_140091700)
GB_HOOK(0x140091d50, gt::options::SignalConnect_140091d50)
GB_HOOK(0x1400923b0, gt::options::SignalConnect_1400923b0)
GB_HOOK(0x140092a10, gt::options::SignalConnect_140092a10)
GB_HOOK(0x140093070, gt::options::SignalConnect_140093070)
GB_HOOK(0x1400936a0, gt::options::SignalConnect_1400936a0)
GB_HOOK(0x140093cf0, gt::options::SignalConnect_140093cf0)
GB_HOOK(0x140094350, gt::options::SignalConnect_140094350)
GB_HOOK(0x140094b60, gt::options::SignalConnect_140094b60)
GB_HOOK(0x1400951b0, gt::options::SignalConnect_1400951b0)
GB_HOOK(0x140095810, gt::options::SignalConnect_140095810)
GB_HOOK(0x140095e40, gt::options::SignalConnect_140095e40)
GB_HOOK(0x140096610, gt::options::SignalConnect_140096610)
GB_HOOK(0x140096c70, gt::options::SignalConnect_140096c70)
GB_HOOK(0x1400972d0, gt::options::SignalConnectGroup_1400972d0)
GB_HOOK(0x140097450, gt::options::SignalConnectGroup_140097450)
GB_HOOK(0x1400975d0, gt::options::SignalConnectGroup_1400975d0)
GB_HOOK(0x140097750, gt::options::SignalConnectGroup_140097750)
GB_HOOK(0x1400949b0, gt::options::RbTreeErase30)
GB_HOOK(0x140091400, gt::options::AppHotkeyLambda)
GB_HOOK(0x1400914d0, gt::options::AppLambdaDC00)
GB_HOOK(0x1400914e0, gt::options::AppLambdaCallbacks)
GB_HOOK(0x1400978d0, gt::options::CtypeWiden)
GB_HOOK(0x140091340, gt::options::FnManager_140091340)
GB_HOOK(0x140091380, gt::options::FnManager_140091380)
GB_HOOK(0x1400913c0, gt::options::FnManager_1400913c0)
GB_HOOK(0x140097920, gt::options::FnManager_140097920)
GB_HOOK(0x140097960, gt::options::FnManager_140097960)
GB_HOOK(0x1400979a0, gt::options::FnManager_1400979a0)
GB_HOOK(0x1400979e0, gt::options::FnManager_1400979e0)
GB_HOOK(0x140097a20, gt::options::FnManager_140097a20)
GB_HOOK(0x140097a50, gt::options::FnManager_140097a50)
GB_HOOK(0x140097a90, gt::options::FnManager_140097a90)
GB_HOOK(0x140097ad0, gt::options::FnManager_140097ad0)
GB_HOOK(0x140097b10, gt::options::FnManager_140097b10)
GB_HOOK(0x140097b50, gt::options::FnManager_140097b50)
GB_HOOK(0x140097b90, gt::options::FnManager_140097b90)
GB_HOOK(0x140097bd0, gt::options::FnManager_140097bd0)
