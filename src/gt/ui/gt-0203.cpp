// Batch gt-0203 (index 202): gt-app functions 0x1402b6f00..0x1402bc104
// ("dialogs (GenericDialog / Lua dialog UI)", "menus / HUD / GUI components").
// Translated from the original disassembly (out/cache/text.dis) with the
// ida-full Hex-Rays output as a guide.  Landing pads were mapped from the
// original LSDA call-site tables and are reproduced with RAII guards that only
// act during unwinding (cleanup-only pads, no catch).
//
//   0x1402b9040 .. 0x1402b9740  std::function _M_manager for NativeGenericDialog
//                lambdas (ShowURL, Achievement, IconButton, Build): typeinfo,
//                functor pointer, clone, destroy.  Heap functors capture a
//                weak_ptr (16 bytes: px, pn) or {u64, u64, pn, u64} (32 bytes).
//   0x1402b9810 .. 0x1402b9850  lambda(std::string const&) invokers:
//                _stat64i32(path) == 0  (file exists).
//   0x1402b9870, 0x1402b9a90    std::vector<4-byte T>(initializer_list).
//   0x1402b9930                 destructor of an object with 5 strings and a
//                vector of 0x88-byte {4 strings} records.
//   0x1402b9b50, 0x1402b9fe0, 0x1402bbac0  std::vector<record> destructors.
//   0x1402b9bc0                 boost::signals2::slot ctor from a bound member
//                function, tracking the shared_ptr the bind refers to.
//   0x1402b9d50                 connect "OnButtonSelected" of an entity to a
//                dialog member function.
//   0x1402ba080                 std::vector<std::string> copy constructor.
//   0x1402ba1b0                 std::vector<std::string>::operator=.
//   0x1402ba400                 _Rb_tree::_M_erase for map<?, vector<Elem88>>.
//   0x1402ba520                 std::vector<Elem88>::emplace_back(Elem88&&).
//   0x1402bac30                 create a button entity + "OnButtonSelected".
//   0x1402bb0e0                 copy constructor (3 weak_ptrs, 2 strings, flag).
//   0x1402bb1e0                 vector<pair<string,string>>::_M_realloc_append.
//   0x1402bb9b0                 weak count holder assignment.
//   0x1402bba00                 _Rb_tree<u64,...>::_M_get_insert_unique_pos.
//   0x1402bbcc0 .. 0x1402bc000  std::function invokers of lambdas holding a
//                weak_ptr (lock, read, release).
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

using gt::enet::RawString;
using gt::enet::Signals2Slot;
using gt::enet::SlotTrackedVariant;
using gt::enet::SpCountedBase;

// ---------------------------------------------------------------------------
// Original functions.
extern "C" {
void* sub_140af2030(std::uint64_t n);                          // operator new
void sub_140af1ff0(void* p, std::uint64_t n);                  // operator delete(p, n)
void sub_14008c2e0(SpCountedBase* pn);                          // weak_ptr count release
void sub_140b99a30(const char* what);                           // __throw_length_error
void* sub_140ad2550(RawString* s, std::uint64_t* cap, std::uint64_t old);  // _M_create
void sub_140ad2440(RawString* d, const RawString* s);           // _M_assign
void sub_140acf650(RawString* s);                               // _M_dispose
void sub_1400883a0(RawString* d, const char* p, std::uint64_t n);  // _M_construct
void sub_1400ab140(void* src_fn, void* dst_fn);                 // boost::function assign
void sub_1402b9bc0(void* slot, const void* bind);               // slot ctor (this file)
void sub_1402ba400(void* node);                                 // map erase (this file)
void sub_140088600(void* tracked_vec, SlotTrackedVariant* v);   // tracked push_back
void sub_140088570(SlotTrackedVariant* v);                      // ~variant
void sub_140078310(void* tracked_vec);                          // ~tracked vector
void sub_140001ae0(SpCountedBase* pn);                          // boost weak_release
void sub_1400040b0(void* slot);                                 // ~slot
void* sub_1405cff00(void* vdb, RawString* name);                // GetFunction
void sub_14009f950(void* out_conn, void* impl, void* gclock, void* slot);  // nolock_connect
void sub_140088b80(void* gclock);                               // ~garbage_collecting_lock
void sub_140b6df20(void* gclock);                               // auto_buffer destroy
void sub_1402c3f30(const RawString* first, const RawString* last, RawString* dest);
void* sub_140aec1b0(void* node);                                // _Rb_tree_decrement
void sub_140077ce0(SpCountedBase* c);                           // _M_release_last_use_cold
void sub_1402a2c70(void* self, void* arg);
void sub_1400057b0(SpCountedBase* c);                           // shared count release
void* sub_140008d50(void* a, void* b);
void* sub_14062d950(void* p);
void* sub_1405f7ba0(void* parent, RawString* name, float x, float y, const char* p,
                    std::uint64_t n);
void sub_1405f2600(void* ent, std::int32_t v, float scale);
void* sub_140299240(void* self, void* ent, std::uint32_t color);
void* sub_1405fa930(float* out, void* ent);                     // GetSize2DEntity
void sub_1405f29c0(void* ent, std::int32_t v);
int _stat64i32(const char* path, void* st);
void EnterCriticalSection(void* cs);
void LeaveCriticalSection(void* cs);
}

namespace gt::ui {
namespace {

using CountedFn = void (*)(SpCountedBase*);

// ---------------------------------------------------------------------------
// Local layouts.

struct WeakFunctor16 {          // lambda capturing a weak_ptr
    std::uint64_t px;           // +0x00
    SpCountedBase* pn;          // +0x08
};
static_assert(offsetof(WeakFunctor16, pn) == 0x8);
static_assert(sizeof(WeakFunctor16) == 0x10);

struct WeakFunctor32 {          // lambda capturing {u64, u64, weak count, u64}
    std::uint64_t a;            // +0x00
    std::uint64_t b;            // +0x08
    SpCountedBase* pn;          // +0x10
    std::uint64_t c;            // +0x18
};
static_assert(offsetof(WeakFunctor32, pn) == 0x10);
static_assert(offsetof(WeakFunctor32, c) == 0x18);
static_assert(sizeof(WeakFunctor32) == 0x20);

struct VecRaw {                 // std::vector<T> as three pointers
    std::uint8_t* begin;        // +0x00
    std::uint8_t* end;          // +0x08
    std::uint8_t* cap;          // +0x10
};
static_assert(sizeof(VecRaw) == 0x18);

struct InitList {               // std::initializer_list<T>
    const void* p;              // +0x00
    std::uint64_t n;            // +0x08
};

struct Elem88 {                 // 88-byte record: string, vector<string>, vector, u64
    RawString name;             // +0x00
    VecRaw strings;             // +0x20 vector<std::string>
    VecRaw values;              // +0x38 vector<trivial>
    std::uint64_t value_50;     // +0x50
};
static_assert(offsetof(Elem88, strings) == 0x20);
static_assert(offsetof(Elem88, values) == 0x38);
static_assert(offsetof(Elem88, value_50) == 0x50);
static_assert(sizeof(Elem88) == 0x58);

struct StrPair {                // std::pair<std::string, std::string>
    RawString first;            // +0x00
    RawString second;           // +0x20
};
static_assert(sizeof(StrPair) == 0x40);

struct BFn {                    // boost::function (vtable | 1 = trivial, storage)
    std::uintptr_t vt;          // +0x00
    std::uint64_t st[3];        // +0x08
};
static_assert(sizeof(BFn) == 0x20);

struct BindArg {                // bound member function + object pointer
    std::uint64_t fn;           // +0x00
    std::uint64_t adj;          // +0x08
    void* obj;                  // +0x10 (points at a {px, pn} pair)
};
static_assert(sizeof(BindArg) == 0x18);

struct Conn {                   // boost::signals2::connection (weak_ptr)
    void* px;
    SpCountedBase* pn;
};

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

struct TreeNode {               // _Rb_tree_node<pair<const u64, ...>>
    std::int32_t color;         // +0x00
    std::uint8_t unknown_04[4];
    TreeNode* parent;           // +0x08
    TreeNode* left;             // +0x10
    TreeNode* right;            // +0x18
    std::uint64_t key;          // +0x20
};
static_assert(offsetof(TreeNode, left) == 0x10);
static_assert(offsetof(TreeNode, right) == 0x18);
static_assert(offsetof(TreeNode, key) == 0x20);

struct Tree {                   // std::_Rb_tree (compare at +0, header at +8)
    std::uint8_t unknown_00[8];
    TreeNode header;            // +0x08 (root = header.parent, leftmost = header.left)
};
static_assert(offsetof(Tree, header) == 0x8);

struct InsertPos {
    TreeNode* first;
    TreeNode* second;
};

struct MapNode88 {              // _Rb_tree_node<pair<const K, vector<Elem88>>>, 64 bytes
    std::int32_t color;         // +0x00
    std::uint8_t unknown_04[4];
    MapNode88* parent;          // +0x08
    MapNode88* left;            // +0x10
    MapNode88* right;           // +0x18
    std::uint64_t key;          // +0x20
    VecRaw vec;                 // +0x28 vector<Elem88>
};
static_assert(offsetof(MapNode88, vec) == 0x28);
static_assert(sizeof(MapNode88) == 0x40);

// ---------------------------------------------------------------------------
// Helpers.

template <typename T>
inline T& F(void* base, std::uintptr_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<std::uint8_t*>(base) + off);
}

// Inline ~basic_string: free the heap buffer (size capacity + 1).
inline void StrFree(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// Inline std::string copy construction (GCC 16 _M_construct, copies len + 1 bytes).
inline void StrCopyConstruct(RawString* d, const RawString* s) {
    char* p = d->buf;
    d->p = p;
    std::uint64_t len = s->n;
    const char* sp = s->p;
    if (len > 15) {
        p = static_cast<char*>(sub_140ad2550(d, &len, 0));
        d->p = p;
        d->cap = len;
    }
    if (len == 0) {
        p[0] = sp[0];
    } else {
        std::memcpy(p, sp, len + 1);
    }
    d->n = len;
}

// Inline move construction of a string into raw storage; the source is not reset.
inline void StrMoveBits(RawString* d, const RawString* s) {
    d->p = d->buf;
    std::uint64_t len = s->n;
    if (s->p == s->buf) {
        std::memcpy(d->buf, s->buf, len + 1);
    } else {
        d->p = s->p;
        d->cap = s->cap;
    }
    d->n = len;
}

// Move construction followed by resetting the source to the empty SSO state.
inline void StrMove(RawString* d, RawString* s) {
    StrMoveBits(d, s);
    s->p = s->buf;
    s->buf[0] = 0;
    s->n = 0;
}

inline void WeakAddRefChecked(SpCountedBase* pn) {
    if (__atomic_add_fetch(&pn->weak_count, 1, __ATOMIC_ACQ_REL) == 0) __builtin_trap();
}

// boost::function destroy (manager op 2).
inline void BFnDestroy(std::uintptr_t vt, void* storage) {
    if (vt != 0 && (vt & 1) == 0) {
        using BoostManager = void (*)(void*, void*, std::int32_t);
        BoostManager m = *reinterpret_cast<BoostManager*>(vt & ~std::uintptr_t{1});
        if (m != nullptr) m(storage, storage, 2);
    }
}

// boost::detail::sp_counted_base::weak_release (inline form).
inline void BoostWeakRelease(SpCountedBase* pn) {
    if (pn != nullptr && __atomic_sub_fetch(&pn->weak_count, 1, __ATOMIC_ACQ_REL) == 0) {
        void** vt = pn->vtable;
        if (reinterpret_cast<void*>(vt[3]) == reinterpret_cast<void*>(GB_GP(char, 0x1400014a0))) {
            reinterpret_cast<CountedFn>(vt[1])(pn);
        } else {
            reinterpret_cast<CountedFn>(vt[3])(pn);
        }
    }
}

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

// std::_Sp_counted_base<_S_atomic>::_M_release.
inline void StdRelease(SpCountedBase* c) {
    std::uint64_t* both = reinterpret_cast<std::uint64_t*>(&c->use_count);
    if (__atomic_load_n(both, __ATOMIC_RELAXED) == 0x100000001ull) {
        __atomic_store_n(both, 0, __ATOMIC_RELAXED);
        reinterpret_cast<CountedFn>(c->vtable[2])(c);
        reinterpret_cast<CountedFn>(c->vtable[3])(c);
    } else if (__atomic_sub_fetch(&c->use_count, 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(c);
    }
}

// std::_Sp_counted_base<_S_atomic>::_M_add_ref_lock_nothrow.
inline bool StdLockNothrow(SpCountedBase* c) {
    std::int32_t v = __atomic_load_n(&c->use_count, __ATOMIC_RELAXED);
    do {
        if (v == 0) return false;
    } while (!__atomic_compare_exchange_n(&c->use_count, &v, v + 1, false, __ATOMIC_ACQ_REL,
                                          __ATOMIC_RELAXED));
    if (v == 0x7fffffff) __builtin_trap();
    return true;
}

// ---------------------------------------------------------------------------
// Unwind-only guards.

struct DisposeGuard {           // std::string _M_dispose on unwind
    RawString* s;
    bool armed;
    ~DisposeGuard() noexcept(false) {
        if (armed) sub_140acf650(s);
    }
};

struct SlotDtorGuard {          // ~slot on unwind
    void* slot;
    bool armed;
    ~SlotDtorGuard() noexcept(false) {
        if (armed) sub_1400040b0(slot);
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

// Connects a dialog member function (bound as {fn, 0, self}) to the entity's
// "OnButtonSelected" signal; shared by 0x1402b9d50 and 0x1402bac30.
inline void ConnectOnButtonSelected(void* entity, const std::uint64_t* bound_fn,
                                    void* const* self_holder) {
    RawString name;
    name.p = name.buf;
    std::uint64_t len = 16;
    name.p = static_cast<char*>(sub_140ad2550(&name, &len, 0));
    name.cap = len;
    std::memcpy(name.p, GB_GP(const char, 0x140c188b0), 16);  // "OnButtonSelected"
    name.p[len] = 0;
    name.n = len;

    DisposeGuard name_guard{&name, true};
    void* fn = sub_1405cff00(static_cast<std::uint8_t*>(entity) + 0x78, &name);
    BindArg bind;
    bind.fn = *bound_fn;
    bind.adj = 0;
    bind.obj = *self_holder;
    Signals2Slot slot;
    sub_1402b9bc0(&slot, &bind);
    SlotDtorGuard slot_guard{&slot, true};

    void* impl = F<void*>(fn, 0x18);
    GcLock lk;
    lk.ptr = lk.storage;
    lk.cap = 10;
    lk.size = 0;
    lk.mutex = F<void*>(impl, 0x18);
    Conn conn;
    {
        LockGuard lock_guard{&lk, 1};
        EnterCriticalSection(lk.mutex);
        lock_guard.mode = 2;
        sub_14009f950(&conn, impl, &lk, &slot);
        lock_guard.mode = 0;
    }
    slot_guard.armed = false;
    name_guard.armed = false;

    LeaveCriticalSection(lk.mutex);
    GcLockBufferDestroy(&lk);
    BoostWeakRelease(conn.pn);
    sub_1400040b0(&slot);
    StrFree(&name);
}

}  // namespace

// ---------------------------------------------------------------------------
// std::function managers.  op 0 __get_type_info, 1 __get_functor_ptr,
// 2 __clone_functor, 3 __destroy_functor.

// 0x1402b9040: ShowURL lambda(Entity*) stored locally (8 bytes).
std::uint32_t ShowUrlLambdaManager(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c187e8);
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}

namespace {
inline std::uint32_t LocalEmptyManager(void** dest, void* src, std::int32_t op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return 0;
    }
    if (op == 1) *dest = src;
    return 0;
}

inline std::uint32_t Heap16Manager(void** dest, void** src, std::int32_t op, void* ti) {
    switch (op) {
        case 0:
            *dest = ti;
            break;
        case 1:
            *dest = *src;
            break;
        case 2: {
            WeakFunctor16* s = static_cast<WeakFunctor16*>(*src);
            WeakFunctor16* p = static_cast<WeakFunctor16*>(sub_140af2030(16));
            *p = *s;
            if (p->pn != nullptr) WeakAddRefChecked(p->pn);
            *dest = p;
            break;
        }
        case 3: {
            WeakFunctor16* p = static_cast<WeakFunctor16*>(*dest);
            if (p != nullptr) {
                if (p->pn != nullptr) sub_14008c2e0(p->pn);
                sub_140af1ff0(p, 16);
            }
            break;
        }
        default:
            break;
    }
    return 0;
}

inline std::uint32_t Heap32Manager(void** dest, void** src, std::int32_t op, void* ti) {
    switch (op) {
        case 0:
            *dest = ti;
            break;
        case 1:
            *dest = *src;
            break;
        case 2: {
            WeakFunctor32* s = static_cast<WeakFunctor32*>(*src);
            WeakFunctor32* p = static_cast<WeakFunctor32*>(sub_140af2030(32));
            p->a = s->a;
            p->b = s->b;
            SpCountedBase* pn = s->pn;
            p->pn = pn;
            if (pn != nullptr) WeakAddRefChecked(pn);
            p->c = s->c;
            *dest = p;
            break;
        }
        case 3: {
            WeakFunctor32* p = static_cast<WeakFunctor32*>(*dest);
            if (p != nullptr) {
                if (p->pn != nullptr) sub_14008c2e0(p->pn);
                sub_140af1ff0(p, 32);
            }
            break;
        }
        default:
            break;
    }
    return 0;
}
}  // namespace

// 0x1402b9080: Achievement lambda(std::string const&).
std::uint32_t AchievementLambdaManager(void** dest, void* src, std::int32_t op) {
    return LocalEmptyManager(dest, src, op, GB_GP(void, 0x140c187d8));
}
// 0x1402b90b0: IconButton lambda(std::string const&).
std::uint32_t IconButtonLambdaManager(void** dest, void* src, std::int32_t op) {
    return LocalEmptyManager(dest, src, op, GB_GP(void, 0x140c187c8));
}
// 0x1402b90e0: Build lambda(std::string const&)#1.
std::uint32_t BuildStringLambdaManager(void** dest, void* src, std::int32_t op) {
    return LocalEmptyManager(dest, src, op, GB_GP(void, 0x140c18778));
}
// 0x1402b9110: Build lambda()#1.
std::uint32_t BuildLambda1Manager(void** dest, void** src, std::int32_t op) {
    return Heap16Manager(dest, src, op, GB_GP(void, 0x140c18808));
}
// 0x1402b91d0: Build lambda(VariantList*)#3::lambda()#1.
std::uint32_t BuildVl3InnerManager(void** dest, void** src, std::int32_t op) {
    return Heap16Manager(dest, src, op, GB_GP(void, 0x140c187f8));
}
// 0x1402b9290: Build lambda()#3.
std::uint32_t BuildLambda3Manager(void** dest, void** src, std::int32_t op) {
    return Heap16Manager(dest, src, op, GB_GP(void, 0x140c187b8));
}
// 0x1402b9350: Build lambda()#4.
std::uint32_t BuildLambda4Manager(void** dest, void** src, std::int32_t op) {
    return Heap16Manager(dest, src, op, GB_GP(void, 0x140c187a8));
}
// 0x1402b9410: Build lambda()#2.
std::uint32_t BuildLambda2Manager(void** dest, void** src, std::int32_t op) {
    return Heap32Manager(dest, src, op, GB_GP(void, 0x140c18798));
}
// 0x1402b94e0: Build lambda(VariantList*)#2.
std::uint32_t BuildVl2Manager(void** dest, void** src, std::int32_t op) {
    return Heap32Manager(dest, src, op, GB_GP(void, 0x140c18788));
}
// 0x1402b95b0: Build lambda()#5.
std::uint32_t BuildLambda5Manager(void** dest, void** src, std::int32_t op) {
    return Heap16Manager(dest, src, op, GB_GP(void, 0x140c18768));
}
// 0x1402b9670: Build lambda()#6.
std::uint32_t BuildLambda6Manager(void** dest, void** src, std::int32_t op) {
    return Heap32Manager(dest, src, op, GB_GP(void, 0x140c18758));
}
// 0x1402b9740: Build lambda(VariantList*)#4.
std::uint32_t BuildVl4Manager(void** dest, void** src, std::int32_t op) {
    return Heap32Manager(dest, src, op, GB_GP(void, 0x140c18748));
}

// 0x1402b9810 / 0x1402b9830 / 0x1402b9850: lambda(std::string const&) -> file exists.
bool FileExistsLambda1(const void* /*functor*/, const RawString* path) {
    std::uint8_t st[56];
    return _stat64i32(path->p, st) == 0;
}
bool FileExistsLambda2(const void* /*functor*/, const RawString* path) {
    std::uint8_t st[56];
    return _stat64i32(path->p, st) == 0;
}
bool FileExistsLambda3(const void* /*functor*/, const RawString* path) {
    std::uint8_t st[56];
    return _stat64i32(path->p, st) == 0;
}

// ---------------------------------------------------------------------------
// 0x1402b9870 / 0x1402b9a90: std::vector<4-byte T>(std::initializer_list<T>).
namespace {
struct VecBaseGuard {           // ~_Vector_base on unwind
    VecRaw* v;
    bool armed;
    ~VecBaseGuard() noexcept(false) {
        if (armed && v->begin != nullptr) sub_140af1ff0(v->begin, v->cap - v->begin);
    }
};

inline void Vec4FromInitList(VecRaw* self, const InitList* il) {
    std::uint64_t n = il->n;
    const void* src = il->p;
    self->cap = nullptr;
    self->begin = nullptr;
    self->end = nullptr;
    VecBaseGuard g{self, true};
    if ((n >> 61) != 0) sub_140b99a30(GB_GP(const char, 0x140c16d80));
    if (n == 0) {
        self->begin = nullptr;
        self->cap = nullptr;
        self->end = nullptr;
        g.armed = false;
        return;
    }
    std::uint64_t bytes = n << 2;
    std::uint8_t* p = static_cast<std::uint8_t*>(sub_140af2030(bytes));
    g.armed = false;
    self->begin = p;
    self->end = p;
    self->cap = p + bytes;
    std::memcpy(p, src, bytes);
    self->end = p + bytes;
}
}  // namespace

void Vec4FromInitListA(VecRaw* self, const InitList* il) { Vec4FromInitList(self, il); }
void Vec4FromInitListB(VecRaw* self, const InitList* il) { Vec4FromInitList(self, il); }

// 0x1402b9930: destructor (strings at +0x10/+0x30/+0x58/+0x78/+0x98, vector of
// 0x88-byte records with strings at +0x00/+0x20/+0x40/+0x60 at +0xc0).
void DestroyDialogRecordSet(void* self) {
    std::uint8_t* end = F<std::uint8_t*>(self, 0xc8);
    std::uint8_t* it = F<std::uint8_t*>(self, 0xc0);
    if (end != it) {
        do {
            StrFree(reinterpret_cast<RawString*>(it + 0x60));
            StrFree(reinterpret_cast<RawString*>(it + 0x40));
            StrFree(reinterpret_cast<RawString*>(it + 0x20));
            StrFree(reinterpret_cast<RawString*>(it));
            it += 0x88;
        } while (end != it);
        it = F<std::uint8_t*>(self, 0xc0);
    }
    if (it != nullptr) sub_140af1ff0(it, F<std::uint8_t*>(self, 0xd0) - it);
    StrFree(&F<RawString>(self, 0x98));
    StrFree(&F<RawString>(self, 0x78));
    StrFree(&F<RawString>(self, 0x58));
    StrFree(&F<RawString>(self, 0x30));
    StrFree(&F<RawString>(self, 0x10));
}

// 0x1402b9b50: std::vector<0x50-byte record with a string at +0>::~vector.
void DestroyVec50(VecRaw* v) {
    std::uint8_t* end = v->end;
    std::uint8_t* it = v->begin;
    if (end != it) {
        do {
            StrFree(reinterpret_cast<RawString*>(it));
            it += 0x50;
        } while (end != it);
        it = v->begin;
    }
    if (it != nullptr) sub_140af1ff0(it, v->cap - it);
}

// ---------------------------------------------------------------------------
// 0x1402b9bc0: boost::signals2::slot ctor from a bound member function; the
// shared_ptr the bind refers to is added to the tracked objects.
namespace {
struct SlotAssignGuard {        // pad of the boost::function assignment
    BFn* tmp;
    Signals2Slot* self;
    bool armed;
    ~SlotAssignGuard() noexcept(false) {
        if (armed) {
            BFnDestroy(tmp->vt, tmp->st);
            BFnDestroy(self->function_vtable, self->function_storage);
            sub_140078310(self);
        }
    }
};
struct SlotTrackGuard {         // pad of the tracked push_back
    SlotTrackedVariant* v;
    Signals2Slot* self;
    bool armed;
    ~SlotTrackGuard() noexcept(false) {
        if (armed) {
            sub_140088570(v);
            BFnDestroy(self->function_vtable, self->function_storage);
            sub_140078310(self);
        }
    }
};
}  // namespace

void SlotFromBind(Signals2Slot* self, const BindArg* arg) {
    self->tracked_begin = nullptr;
    self->tracked_end = nullptr;
    self->tracked_cap = nullptr;
    self->function_vtable = 0;
    BFn tmp;
    tmp.st[2] = reinterpret_cast<std::uint64_t>(arg->obj);
    tmp.st[0] = arg->fn;
    tmp.st[1] = arg->adj;
    tmp.vt = reinterpret_cast<std::uintptr_t>(GB_GP(char, 0x140c18820)) | 1;
    {
        SlotAssignGuard g{&tmp, self, true};
        sub_1400ab140(&tmp, &self->function_vtable);
        g.armed = false;
    }
    BFnDestroy(tmp.vt, tmp.st);
    void* obj = arg->obj;
    if (obj == nullptr) return;
    SlotTrackedVariant var;
    var.foreign_impl = F<void*>(obj, 0);
    SpCountedBase* pn = F<SpCountedBase*>(obj, 8);
    if (pn != nullptr) __atomic_add_fetch(&pn->weak_count, 1, __ATOMIC_ACQ_REL);
    var.weak_count_p = pn;
    var.which = 0;
    {
        SlotTrackGuard g{&var, self, true};
        sub_140088600(self, &var);
        g.armed = false;
    }
    std::int32_t w = var.which;
    std::int32_t idx = w ^ (w >> 31);
    if (idx == 1) {
        if (var.weak_count_p != nullptr) sub_140001ae0(var.weak_count_p);
    } else if (idx == 2) {
        void* f = var.foreign_impl;
        if (f != nullptr) GB_VCALL(void(void*), f, 0x8)(f);
    } else {
        if (var.weak_count_p != nullptr) sub_140001ae0(var.weak_count_p);
    }
}


// ---------------------------------------------------------------------------
// 0x1402b9d50: connect the entity's "OnButtonSelected" to a dialog member
// function (bound member at 0x140d04d20).
void ConnectButtonSelected(void* const* self_holder, void* const* entity_holder) {
    void* entity = *entity_holder;
    ConnectOnButtonSelected(entity, GB_GP(const std::uint64_t, 0x140d04d20), self_holder);
}

// 0x1402b9fe0: std::vector<0x68-byte record, strings at +0x00/+0x20/+0x40>::~vector.
void DestroyVec68(VecRaw* v) {
    std::uint8_t* end = v->end;
    std::uint8_t* it = v->begin;
    if (end != it) {
        do {
            StrFree(reinterpret_cast<RawString*>(it + 0x40));
            StrFree(reinterpret_cast<RawString*>(it + 0x20));
            StrFree(reinterpret_cast<RawString*>(it));
            it += 0x68;
        } while (end != it);
        it = v->begin;
    }
    if (it != nullptr) sub_140af1ff0(it, v->cap - it);
}

// ---------------------------------------------------------------------------
// 0x1402ba080: std::vector<std::string> copy constructor.
namespace {
struct StrRangeCtorGuard {      // destroy the constructed prefix + storage
    RawString* first;
    RawString** cur;
    VecRaw* self;
    bool armed;
    ~StrRangeCtorGuard() noexcept(false) {
        if (!armed) return;
        for (RawString* q = first; q != *cur; ++q) sub_140acf650(q);
        std::uint8_t* b = self->begin;
        if (b != nullptr) sub_140af1ff0(b, self->cap - b);
    }
};
struct StrRangeDisposeGuard {   // destroy [first, *cur) only
    RawString* first;
    RawString** cur;
    bool armed;
    ~StrRangeDisposeGuard() noexcept(false) {
        if (!armed) return;
        for (RawString* q = first; q != *cur; ++q) sub_140acf650(q);
    }
};
struct FreeGuard {
    void* p;
    std::uint64_t n;
    bool armed;
    ~FreeGuard() noexcept(false) {
        if (armed) sub_140af1ff0(p, n);
    }
};
}  // namespace

void VecStringCopy(VecRaw* self, const VecRaw* other) {
    std::uint8_t* p = nullptr;
    std::uint64_t bytes = static_cast<std::uint64_t>(other->end - other->begin);
    if (bytes != 0) p = static_cast<std::uint8_t*>(sub_140af2030(bytes));
    self->begin = p;
    self->end = p;
    self->cap = p + bytes;
    const RawString* src_end = reinterpret_cast<const RawString*>(other->end);
    const RawString* src = reinterpret_cast<const RawString*>(other->begin);
    RawString* cur = reinterpret_cast<RawString*>(p);
    {
        StrRangeCtorGuard g{reinterpret_cast<RawString*>(p), &cur, self, true};
        for (; src != src_end; ++src, ++cur) StrCopyConstruct(cur, src);
        g.armed = false;
    }
    self->end = reinterpret_cast<std::uint8_t*>(cur);
}

// 0x1402ba1b0: std::vector<std::string>::operator=(const vector&) (result unused).
void VecStringAssign(VecRaw* self, const VecRaw* other) {
    if (other == self) return;
    RawString* src_end = reinterpret_cast<RawString*>(other->end);
    RawString* src = reinterpret_cast<RawString*>(other->begin);
    RawString* dst = reinterpret_cast<RawString*>(self->begin);
    std::uint64_t bytes = static_cast<std::uint64_t>(reinterpret_cast<std::uint8_t*>(src_end) -
                                                     reinterpret_cast<std::uint8_t*>(src));
    if (static_cast<std::uint64_t>(self->cap - self->begin) < bytes) {
        RawString* nb = static_cast<RawString*>(sub_140af2030(bytes));
        {
            FreeGuard g{nb, bytes, true};
            sub_1402c3f30(src, src_end, nb);
            g.armed = false;
        }
        RawString* e = reinterpret_cast<RawString*>(self->end);
        RawString* it = reinterpret_cast<RawString*>(self->begin);
        if (e != it) {
            do {
                StrFree(it);
                ++it;
            } while (e != it);
            it = reinterpret_cast<RawString*>(self->begin);
        }
        if (it != nullptr) {
            sub_140af1ff0(it, self->cap - reinterpret_cast<std::uint8_t*>(it));
        }
        std::uint8_t* nbe = reinterpret_cast<std::uint8_t*>(nb) + bytes;
        self->begin = reinterpret_cast<std::uint8_t*>(nb);
        self->cap = nbe;
        self->end = nbe;
        return;
    }
    RawString* old_end = reinterpret_cast<RawString*>(self->end);
    std::uint64_t cur_bytes = static_cast<std::uint64_t>(reinterpret_cast<std::uint8_t*>(old_end) -
                                                         reinterpret_cast<std::uint8_t*>(dst));
    if (cur_bytes >= bytes) {
        while (src != src_end) {
            RawString* s = src;
            RawString* d = dst;
            ++src;
            ++dst;
            sub_140ad2440(d, s);
        }
        for (; old_end != dst; ++dst) StrFree(dst);
        self->end = self->begin + bytes;
        return;
    }
    RawString* mid = reinterpret_cast<RawString*>(reinterpret_cast<std::uint8_t*>(src) + cur_bytes);
    std::uint8_t* base = reinterpret_cast<std::uint8_t*>(dst);
    if (src != mid) {
        do {
            RawString* s = src;
            RawString* d = dst;
            ++src;
            ++dst;
            sub_140ad2440(d, s);
        } while (mid != src);
        old_end = reinterpret_cast<RawString*>(self->end);
        base = self->begin;
        src_end = reinterpret_cast<RawString*>(other->end);
        mid = reinterpret_cast<RawString*>(reinterpret_cast<std::uint8_t*>(old_end) - base +
                                           other->begin);
    }
    RawString* out = old_end;
    if (mid == src_end) {
        self->end = base + bytes;
        return;
    }
    {
        StrRangeDisposeGuard g{old_end, &out, true};
        do {
            StrCopyConstruct(out, mid);
            ++mid;
            ++out;
        } while (src_end != mid);
        g.armed = false;
    }
    self->end = self->begin + bytes;
}

// ---------------------------------------------------------------------------
namespace {
inline void DestroyElem88Range(Elem88* it, Elem88* end) {
    for (; end != it; ++it) {
        std::uint8_t* vb = it->values.begin;
        if (vb != nullptr) sub_140af1ff0(vb, it->values.cap - vb);
        RawString* se = reinterpret_cast<RawString*>(it->strings.end);
        RawString* sb = reinterpret_cast<RawString*>(it->strings.begin);
        if (se != sb) {
            do {
                StrFree(sb);
                ++sb;
            } while (se != sb);
            sb = reinterpret_cast<RawString*>(it->strings.begin);
        }
        if (sb != nullptr) {
            sub_140af1ff0(sb, it->strings.cap - reinterpret_cast<std::uint8_t*>(sb));
        }
        StrFree(&it->name);
    }
}

// Elem88 move construction (source string reset, both source vectors zeroed;
// the trailing u64 is copied).
inline void Elem88MoveConstruct(Elem88* d, Elem88* s) {
    StrMove(&d->name, &s->name);
    d->strings = s->strings;
    d->values = s->values;
    s->strings.begin = nullptr;
    s->strings.end = nullptr;
    s->strings.cap = nullptr;
    s->values.begin = nullptr;
    s->values.end = nullptr;
    s->values.cap = nullptr;
    d->value_50 = s->value_50;
}
}  // namespace

// 0x1402ba400: _Rb_tree<K, pair<const K, vector<Elem88>>>::_M_erase.
void EraseMapElem88(MapNode88* node) {
    while (node != nullptr) {
        sub_1402ba400(node->right);
        Elem88* end = reinterpret_cast<Elem88*>(node->vec.end);
        Elem88* it = reinterpret_cast<Elem88*>(node->vec.begin);
        MapNode88* left = node->left;
        if (end != it) {
            DestroyElem88Range(it, end);
            it = reinterpret_cast<Elem88*>(node->vec.begin);
        }
        if (it != nullptr) sub_140af1ff0(it, node->vec.cap - reinterpret_cast<std::uint8_t*>(it));
        sub_140af1ff0(node, 64);
        node = left;
    }
}

// 0x1402ba520: std::vector<Elem88>::emplace_back(Elem88&&) (result unused).
void VecElem88EmplaceBack(VecRaw* v, Elem88* s) {
    Elem88* end = reinterpret_cast<Elem88*>(v->end);
    if (reinterpret_cast<std::uint8_t*>(end) != v->cap) {
        Elem88MoveConstruct(end, s);
        v->end = v->end + sizeof(Elem88);
        return;
    }
    Elem88* old_begin = reinterpret_cast<Elem88*>(v->begin);
    std::int64_t off =
        reinterpret_cast<std::uint8_t*>(end) - reinterpret_cast<std::uint8_t*>(old_begin);
    std::uint64_t count = static_cast<std::uint64_t>(off >> 3) * 0x2e8ba2e8ba2e8ba3ull;
    if (count == 0x1745d1745d1745dull) sub_140b99a30(GB_GP(const char, 0x140c16db1));
    std::uint64_t grow = count != 0 ? count : 1;
    std::uint64_t ncap = count + grow;
    if (ncap > 0x1745d1745d1745dull) ncap = 0x1745d1745d1745dull;
    std::uint64_t nbytes = ncap * sizeof(Elem88);
    std::uint8_t* nb = static_cast<std::uint8_t*>(sub_140af2030(nbytes));
    Elem88* slot = reinterpret_cast<Elem88*>(nb + off);
    Elem88MoveConstruct(slot, s);
    Elem88* out = reinterpret_cast<Elem88*>(nb);
    for (Elem88* it = old_begin; it != end; ++it, ++out) {
        StrMoveBits(&out->name, &it->name);
        out->strings = it->strings;
        out->values = it->values;
        out->value_50 = it->value_50;
    }
    std::uint8_t* new_end = reinterpret_cast<std::uint8_t*>(out) + sizeof(Elem88);
    if (old_begin != nullptr) {
        sub_140af1ff0(old_begin, v->cap - reinterpret_cast<std::uint8_t*>(old_begin));
    }
    v->begin = nb;
    v->end = new_end;
    v->cap = nb + nbytes;
}

// 0x1402bac30: create a button entity under the dialog's root and connect its
// "OnButtonSelected" to the dialog (bound member at 0x140d04d40).  pos.y is
// advanced by 5 first and then by the button's size2d height.
void* CreateDialogButton(void* const* self_holder, RawString* name, RawString* caption,
                         float* pos) {
    std::int32_t* screen = GB_G(std::int32_t*, 0x140d099b0);
    float c4 = GB_G(float, 0x140c188c4);   // 5.0
    float fw = static_cast<float>(*screen);
    float y = c4 + pos[1];
    float x = pos[0];
    pos[1] = y;
    void* p0 = sub_140008d50(const_cast<void**>(self_holder), name);
    void* font = sub_14062d950(static_cast<std::uint8_t*>(p0) + 0x2c0);
    float ratio = fw / static_cast<float>(F<std::int16_t>(font, 0x12));
    float c8 = GB_G(float, 0x140c188c8);   // 15.6
    float scale;
    if (c8 > ratio) {
        scale = ratio / c8;
    } else {
        scale = GB_G(float, 0x140c188c0);  // 1.0
    }
    float bx = x + GB_G(float, 0x140c188cc);  // + 20.0
    RawString cap_copy;
    cap_copy.p = cap_copy.buf;
    sub_1400883a0(&cap_copy, caption->p, caption->n);
    void* ent;
    {
        DisposeGuard g_cap{&cap_copy, true};
        RawString name_copy;
        name_copy.p = name_copy.buf;
        sub_1400883a0(&name_copy, name->p, name->n);
        DisposeGuard g_name{&name_copy, true};
        ent = sub_1405f7ba0(F<void*>(*self_holder, 0x248), &name_copy, bx, y, cap_copy.p,
                            cap_copy.n);
        g_name.armed = false;
        g_cap.armed = false;
        StrFree(&name_copy);
    }
    StrFree(&cap_copy);
    sub_1405f2600(ent, 1, scale);
    ConnectOnButtonSelected(ent, GB_GP(const std::uint64_t, 0x140d04d40), self_holder);
    void* q = sub_140299240(*self_holder, ent, 0xccb887ffu);
    float size[2];
    sub_1405fa930(size, q);
    pos[1] = pos[1] + size[1];
    sub_1405f29c0(ent, 150);
    return ent;
}

// ---------------------------------------------------------------------------
// 0x1402bb0e0: copy constructor {3 x (u64, u64, weak count), u64, string, string, u8}.
namespace {
struct WeakTripleGuard {
    void* d;
    bool armed;
    ~WeakTripleGuard() noexcept(false) {
        if (!armed) return;
        SpCountedBase* c = F<SpCountedBase*>(d, 0x40);
        if (c != nullptr) sub_14008c2e0(c);
        c = F<SpCountedBase*>(d, 0x28);
        if (c != nullptr) sub_14008c2e0(c);
        c = F<SpCountedBase*>(d, 0x10);
        if (c != nullptr) sub_14008c2e0(c);
    }
};
}  // namespace

void CopyWeakRecord(void* d, void* s) {
    for (std::uintptr_t off = 0; off != 0x48; off += 0x18) {
        F<std::uint64_t>(d, off) = F<std::uint64_t>(s, off);
        F<std::uint64_t>(d, off + 8) = F<std::uint64_t>(s, off + 8);
        SpCountedBase* c = F<SpCountedBase*>(s, off + 0x10);
        F<SpCountedBase*>(d, off + 0x10) = c;
        if (c != nullptr) WeakAddRefChecked(c);
    }
    F<std::uint64_t>(d, 0x48) = F<std::uint64_t>(s, 0x48);
    RawString* a = &F<RawString>(d, 0x50);
    const RawString* sa = &F<RawString>(s, 0x50);
    RawString* b = &F<RawString>(d, 0x70);
    const RawString* sb = &F<RawString>(s, 0x70);
    {
        WeakTripleGuard gw{d, true};
        a->p = a->buf;
        sub_1400883a0(a, sa->p, sa->n);
        DisposeGuard ga{a, true};
        b->p = b->buf;
        sub_1400883a0(b, sb->p, sb->n);
        ga.armed = false;
        gw.armed = false;
    }
    F<std::uint8_t>(d, 0x90) = F<std::uint8_t>(s, 0x90);
}

// 0x1402bb1e0: std::vector<pair<string,string>>::_M_realloc_append(string&&, string&&).
void VecStrPairReallocAppend(VecRaw* v, RawString* a, RawString* b) {
    StrPair* old_end = reinterpret_cast<StrPair*>(v->end);
    StrPair* old_begin = reinterpret_cast<StrPair*>(v->begin);
    std::int64_t off =
        reinterpret_cast<std::uint8_t*>(old_end) - reinterpret_cast<std::uint8_t*>(old_begin);
    std::int64_t count = off >> 6;
    if (count == 0x1ffffffffffffffll) sub_140b99a30(GB_GP(const char, 0x140c16db1));
    std::uint64_t grow = count != 0 ? static_cast<std::uint64_t>(count) : 1;
    std::uint64_t ncap = static_cast<std::uint64_t>(count) + grow;
    if (ncap > 0x1ffffffffffffffull) ncap = 0x1ffffffffffffffull;
    std::uint64_t nbytes = ncap << 6;
    std::uint8_t* nb = static_cast<std::uint8_t*>(sub_140af2030(nbytes));
    StrPair* slot = reinterpret_cast<StrPair*>(nb + off);
    StrMove(&slot->first, a);
    StrMove(&slot->second, b);
    StrPair* out = reinterpret_cast<StrPair*>(nb);
    for (StrPair* it = old_begin; it != old_end; ++it, ++out) {
        StrMove(&out->first, &it->first);
        StrMoveBits(&out->second, &it->second);
        StrFree(&it->first);
    }
    std::uint8_t* new_end = reinterpret_cast<std::uint8_t*>(out) + sizeof(StrPair);
    if (old_begin != nullptr) {
        sub_140af1ff0(old_begin, v->cap - reinterpret_cast<std::uint8_t*>(old_begin));
    }
    v->begin = nb;
    v->end = new_end;
    v->cap = nb + nbytes;
}

// 0x1402bb9b0: assign a weak count pointer (new one add-ref'd, old one released).
SpCountedBase** AssignWeakCount(SpCountedBase** self, SpCountedBase* pn) {
    if (pn != nullptr) WeakAddRefChecked(pn);
    SpCountedBase* old = *self;
    if (old != nullptr && __atomic_sub_fetch(&old->weak_count, 1, __ATOMIC_ACQ_REL) == 0) {
        reinterpret_cast<CountedFn>(old->vtable[3])(old);
    }
    *self = pn;
    return self;
}

// 0x1402bba00: _Rb_tree<u64, ...>::_M_get_insert_unique_pos(key).
InsertPos* TreeGetInsertUniquePos(InsertPos* out, Tree* t, std::uint64_t key) {
    TreeNode* x = t->header.parent;
    TreeNode* y;
    TreeNode* j;
    if (x == nullptr) {
        y = &t->header;
    } else {
        bool comp;
        do {
            y = x;
            comp = key < x->key;
            x = comp ? x->left : x->right;
        } while (x != nullptr);
        if (!comp) {
            j = y;
            goto check;
        }
    }
    if (y == t->header.left) {
        out->second = y;
        out->first = nullptr;
        return out;
    }
    j = static_cast<TreeNode*>(sub_140aec1b0(y));
check:
    if (j->key < key) {
        out->second = y;
        out->first = nullptr;
    } else {
        out->second = nullptr;
        out->first = j;
    }
    return out;
}

// 0x1402bbac0: std::vector<0x220-byte record>::~vector (vector at +0x1b8,
// shared_ptr count at +0x1b0, strings).
void DestroyVec220(VecRaw* v) {
    std::uint8_t* end = v->end;
    std::uint8_t* it = v->begin;
    if (it != end) {
        do {
            std::uint8_t* vb = F<std::uint8_t*>(it, 0x1b8);
            if (vb != nullptr) sub_140af1ff0(vb, F<std::uint8_t*>(it, 0x1c8) - vb);
            SpCountedBase* c = F<SpCountedBase*>(it, 0x1b0);
            if (c != nullptr) StdRelease(c);
            StrFree(reinterpret_cast<RawString*>(it + 0x180));
            StrFree(reinterpret_cast<RawString*>(it + 0x160));
            StrFree(reinterpret_cast<RawString*>(it + 0x130));
            StrFree(reinterpret_cast<RawString*>(it + 0x108));
            StrFree(reinterpret_cast<RawString*>(it + 0xd0));
            StrFree(reinterpret_cast<RawString*>(it + 0x60));
            StrFree(reinterpret_cast<RawString*>(it + 0x40));
            StrFree(reinterpret_cast<RawString*>(it + 0x20));
            StrFree(reinterpret_cast<RawString*>(it));
            it += 0x220;
        } while (end != it);
        it = v->begin;
    }
    if (it != nullptr) sub_140af1ff0(it, v->cap - it);
}

// 0x1402bbcc0 / 0x1402bbd90 / 0x1402bbe60: lambda holding weak_ptr<bool>:
// lock and return *ptr (0 when expired or null).  The original returns the
// byte zero-extended in eax.
namespace {
inline std::uint32_t WeakBoolRead(void* const* any) {
    void* const* l = static_cast<void* const*>(*any);
    SpCountedBase* c = static_cast<SpCountedBase*>(l[1]);
    if (c == nullptr) return 0;
    if (!StdLockNothrow(c)) return 0;
    std::uint32_t r = 0;
    if (__atomic_load_n(&c->use_count, __ATOMIC_RELAXED) != 0) {
        const std::uint8_t* p = static_cast<const std::uint8_t*>(l[0]);
        if (p != nullptr) r = *p;
    }
    StdRelease(c);
    return r;
}
}  // namespace

std::uint32_t WeakBoolLambda1(void* const* any) { return WeakBoolRead(any); }
std::uint32_t WeakBoolLambda2(void* const* any) { return WeakBoolRead(any); }
std::uint32_t WeakBoolLambda3(void* const* any) { return WeakBoolRead(any); }

// 0x1402bbf30: same for weak_ptr<float>.
float WeakFloatLambda(void* const* any) {
    void* const* l = static_cast<void* const*>(*any);
    SpCountedBase* c = static_cast<SpCountedBase*>(l[1]);
    if (c == nullptr) return 0.0f;
    if (!StdLockNothrow(c)) return 0.0f;
    float r = 0.0f;
    if (__atomic_load_n(&c->use_count, __ATOMIC_RELAXED) != 0) {
        const float* p = static_cast<const float*>(l[0]);
        if (p != nullptr) r = *p;
    }
    StdRelease(c);
    return r;
}

// 0x1402bc000: lambda {dialog, weak_ptr<bool>, expected}: when the flag is set
// and the dialog's current entry still matches, call 0x1402a2c70(dialog, arg).
namespace {
struct SharedReleaseGuard {
    SpCountedBase* c;
    bool armed;
    ~SharedReleaseGuard() noexcept(false) {
        if (armed) sub_1400057b0(c);
    }
};
}  // namespace

void WeakDialogLambda(void* const* any, void* const* arg) {
    void* const* l = static_cast<void* const*>(*any);
    SpCountedBase* c = static_cast<SpCountedBase*>(l[2]);
    if (c == nullptr) return;
    void* a = *arg;
    if (!StdLockNothrow(c)) return;
    if (__atomic_load_n(&c->use_count, __ATOMIC_RELAXED) != 0) {
        const std::uint8_t* flag = static_cast<const std::uint8_t*>(l[1]);
        if (flag != nullptr && *flag != 0) {
            void* self = l[0];
            void** cur = F<void**>(self, 0x1f8);
            if (cur != nullptr) {
                void* v = *cur;
                if (v == l[3] && v != nullptr && F<std::uint8_t>(self, 0x238) == 0) {
                    SharedReleaseGuard g{c, true};
                    sub_1402a2c70(self, a);
                    g.armed = false;
                }
            }
        }
    }
    StdRelease(c);
}

}  // namespace gt::ui

GB_HOOK(0x1402b9040, gt::ui::ShowUrlLambdaManager)
GB_HOOK(0x1402b9080, gt::ui::AchievementLambdaManager)
GB_HOOK(0x1402b90b0, gt::ui::IconButtonLambdaManager)
GB_HOOK(0x1402b90e0, gt::ui::BuildStringLambdaManager)
GB_HOOK(0x1402b9110, gt::ui::BuildLambda1Manager)
GB_HOOK(0x1402b91d0, gt::ui::BuildVl3InnerManager)
GB_HOOK(0x1402b9290, gt::ui::BuildLambda3Manager)
GB_HOOK(0x1402b9350, gt::ui::BuildLambda4Manager)
GB_HOOK(0x1402b9410, gt::ui::BuildLambda2Manager)
GB_HOOK(0x1402b94e0, gt::ui::BuildVl2Manager)
GB_HOOK(0x1402b95b0, gt::ui::BuildLambda5Manager)
GB_HOOK(0x1402b9670, gt::ui::BuildLambda6Manager)
GB_HOOK(0x1402b9740, gt::ui::BuildVl4Manager)
GB_HOOK(0x1402b9810, gt::ui::FileExistsLambda1)
GB_HOOK(0x1402b9830, gt::ui::FileExistsLambda2)
GB_HOOK(0x1402b9850, gt::ui::FileExistsLambda3)
GB_HOOK(0x1402b9870, gt::ui::Vec4FromInitListA)
GB_HOOK(0x1402b9930, gt::ui::DestroyDialogRecordSet)
GB_HOOK(0x1402b9a90, gt::ui::Vec4FromInitListB)
GB_HOOK(0x1402b9b50, gt::ui::DestroyVec50)
GB_HOOK(0x1402b9bc0, gt::ui::SlotFromBind)
GB_HOOK(0x1402b9d50, gt::ui::ConnectButtonSelected)
GB_HOOK(0x1402b9fe0, gt::ui::DestroyVec68)
GB_HOOK(0x1402ba080, gt::ui::VecStringCopy)
GB_HOOK(0x1402ba1b0, gt::ui::VecStringAssign)
GB_HOOK(0x1402ba400, gt::ui::EraseMapElem88)
GB_HOOK(0x1402ba520, gt::ui::VecElem88EmplaceBack)
GB_HOOK(0x1402bac30, gt::ui::CreateDialogButton)
GB_HOOK(0x1402bb0e0, gt::ui::CopyWeakRecord)
GB_HOOK(0x1402bb1e0, gt::ui::VecStrPairReallocAppend)
GB_HOOK(0x1402bb9b0, gt::ui::AssignWeakCount)
GB_HOOK(0x1402bba00, gt::ui::TreeGetInsertUniquePos)
GB_HOOK(0x1402bbac0, gt::ui::DestroyVec220)
GB_HOOK(0x1402bbcc0, gt::ui::WeakBoolLambda1)
GB_HOOK(0x1402bbd90, gt::ui::WeakBoolLambda2)
GB_HOOK(0x1402bbe60, gt::ui::WeakBoolLambda3)
GB_HOOK(0x1402bbf30, gt::ui::WeakFloatLambda)
GB_HOOK(0x1402bc000, gt::ui::WeakDialogLambda)
