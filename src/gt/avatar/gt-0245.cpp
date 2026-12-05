// Batch gt-0245 (index 244): gt-app functions 0x1403676b0..0x14036bd71.
//
// NativeAvatarResources helpers (RTTI names of the lambdas whose std::function
// managers live here: NativeAvatarResources::CallerContext(...)::{lambda...},
// NativeAvatarResources::Verify(), NativeAvatarResources::ShutdownCache()).
// Translated from out/cache/text.dis (authoritative) with ida-full Hex-Rays as
// a guide; Hex-Rays mis-renders the __cxa_throw sequences (JUMPOUT), drops the
// pass-through rdx of the sub_14035db60 tail calls and the float tail calls to
// cosf/sinf.
//
// Contents:
//   * std::function _M_manager stubs (op 0 typeinfo, 1 functor ptr, 2 clone,
//     3 destroy) and small invokers capturing the avatar resource owner.
//   * 0x1403685c0: in-place initialiser of a large aggregate (eleven 0x2f8
//     descriptors built by sub_14035fc30 plus empty maps / vectors).
//   * std::_Rb_tree helpers: _M_get_insert_unique_pos (u32 / u64 keys),
//     _M_get_insert_hint_unique_pos (u64), _M_copy<_Reuse_or_alloc_node>
//     for map<u64,u64> (0x30-byte nodes).
//   * 0x14036ad50: release lambda (erase a pending callback, or tear down the
//     render-object token maps and drop matching shared_ptr entries).
//
// Owner object (resource surface, see gt-0243.cpp):
//   +0x120 / +0x128  metadata owner / expected value (owner+0x120)->+8
//   +0x208 u32, +0x210 ptr       metadata handle (0x140367ba0)
//   +0x218 shared_ptr            (+0x220 control block)
//   +0x228 / +0x230              vector<shared_ptr<...>> begin / end
//   +0x388 map<u32, Surface*>    (root +0x390)
//   +0x440 map<u64,u64> token->key, +0x470 map<u64,u64> key->token,
//   +0x4a0 map<u64,u64>
// std::_Rb_tree: compare +0, header +8 (color, parent=root +0x10,
// left=leftmost +0x18, right=rightmost +0x20), node_count +0x28.
// Node: color +0, parent +8, left +0x10, right +0x18, key +0x20, value +0x28.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* e);                                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);   // __cxa_throw
void sub_140abd5c0(void* e, const char* msg);                     // std::runtime_error::runtime_error(const char*)
void sub_140abd840(void* e);                                      // std::runtime_error::~runtime_error
void sub_140aa5ba0(void* e, const char* msg);                     // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* e);                                      // std::logic_error::~logic_error
void sub_140aa9330(void* e, const char* msg);                     // logic_error-derived ctor (typeinfo via 0x140d06a60)
void sub_140aa9490(void* e);                                      // its destructor
void* sub_140aec1b0(void* node);                                  // _Rb_tree_decrement
void* sub_140aec260(void* node);                                  // _Rb_tree_increment
void sub_140aecde0(bool left, void* z, void* p, void* header);    // _Rb_tree_insert_and_rebalance
void* sub_140aec890(void* z, void* header);                       // _Rb_tree_rebalance_for_erase
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call
[[noreturn]] void sub_140b99a80(const char* what);                // std::__throw_out_of_range
void sub_1400057b0(void* ctrl);                                   // _Sp_counted_base::_M_release
float gb_cosf(float x) __asm__("cosf");                           // CRT import thunk 0x1409e14f0
float gb_sinf(float x) __asm__("sinf");                           // CRT import thunk 0x1409e1570

// original code
std::uint64_t sub_14035db60(void* owner, std::uint64_t key);      // render object token for a key
std::uint64_t sub_14035fc30(void* self);                          // surface descriptor init (0x2f8)
std::uint64_t sub_14035cbb0(void* owner, std::uint64_t res);
std::uint64_t sub_1402c4840(void* db, std::uint32_t id, std::uint32_t flag);
std::uint64_t sub_1405d4b90(void* surface, std::uint32_t flag);
std::uint64_t sub_1405e01a0(void* surf, float x, float y, std::uint32_t a4, std::uint32_t a5,
                            const std::uint64_t* a6, std::uint32_t a7, std::uint32_t a8, float a9,
                            const std::uint64_t* a10, std::uint32_t a11, std::uint32_t a12,
                            std::uint64_t a13, void* a14);
void* sub_1407b0fb0(void* a, void* b);
void sub_140253260(void* node);                                   // _Rb_tree::_M_erase (map<u64,u64>)

// this batch (called through the original entries)
void** sub_14036a910(void** result, void* tree, void* pos, std::uint64_t k);
}

namespace gt::avatar {
namespace {

template <typename T>
inline T& F(void* base, std::ptrdiff_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<char*>(base) + off);
}

inline char* Left(char* n) { return F<char*>(n, 0x10); }
inline char* Right(char* n) { return F<char*>(n, 0x18); }
template <typename K>
inline K Key(char* n) { return F<K>(n, 0x20); }

// lower_bound on the tree whose impl starts at `tree` (header at +8).
template <typename K>
inline char* LowerBound(char* tree, K k) {
    char* y = tree + 8;
    char* x = F<char*>(tree, 0x10);
    while (x != nullptr) {
        if (!(Key<K>(x) < k)) {
            y = x;
            x = Left(x);
        } else {
            x = Right(x);
        }
    }
    return y;
}

// find(): lower_bound + equality check; nullptr when absent.
template <typename K>
inline char* Find(char* tree, K k) {
    char* y = LowerBound<K>(tree, k);
    if (y == tree + 8 || k < Key<K>(y)) return nullptr;
    return y;
}

struct Pos {
    char* first;
    char* second;
};

// std::_Rb_tree::_M_get_insert_unique_pos
template <typename K>
inline Pos GetInsertUniquePos(char* tree, K k) {
    char* x = F<char*>(tree, 0x10);
    char* y = tree + 8;
    bool comp = true;
    while (x != nullptr) {
        y = x;
        comp = k < Key<K>(x);
        x = comp ? Left(x) : Right(x);
    }
    char* j = y;
    if (comp) {
        if (j == F<char*>(tree, 0x18)) return Pos{nullptr, y};
        j = static_cast<char*>(sub_140aec1b0(j));
    }
    if (Key<K>(j) < k) return Pos{nullptr, y};
    return Pos{j, nullptr};
}

// std::_Rb_tree::_M_get_insert_hint_unique_pos
template <typename K>
inline Pos GetInsertHintUniquePos(char* tree, char* pos, K k) {
    char* header = tree + 8;
    if (pos == header) {
        if (F<std::uint64_t>(tree, 0x28) != 0 && Key<K>(F<char*>(tree, 0x20)) < k)
            return Pos{nullptr, F<char*>(tree, 0x20)};
        return GetInsertUniquePos<K>(tree, k);
    }
    if (k < Key<K>(pos)) {
        if (pos == F<char*>(tree, 0x18)) return Pos{F<char*>(tree, 0x18), F<char*>(tree, 0x18)};
        char* before = static_cast<char*>(sub_140aec1b0(pos));
        if (Key<K>(before) < k) {
            if (Right(before) == nullptr) return Pos{nullptr, before};
            return Pos{pos, pos};
        }
        return GetInsertUniquePos<K>(tree, k);
    }
    if (Key<K>(pos) < k) {
        if (pos == F<char*>(tree, 0x20)) return Pos{nullptr, F<char*>(tree, 0x20)};
        char* after = static_cast<char*>(sub_140aec260(pos));
        if (k < Key<K>(after)) {
            if (Right(pos) == nullptr) return Pos{nullptr, pos};
            return Pos{after, after};
        }
        return GetInsertUniquePos<K>(tree, k);
    }
    return Pos{pos, nullptr};
}

[[noreturn]] void ThrowRuntimeError(const char* msg) {
    void* e = sub_140af2120(0x10);
    try {
        sub_140abd5c0(e, msg);
    } catch (...) {
        sub_140af2410(e);
        throw;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

[[noreturn]] void ThrowLogicError(const char* msg) {
    void* e = sub_140af2120(0x10);
    try {
        sub_140aa5ba0(e, msg);
    } catch (...) {
        sub_140af2410(e);
        throw;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

[[noreturn]] void ThrowLogicErrorA60(const char* msg) {
    void* e = sub_140af2120(0x10);
    try {
        sub_140aa9330(e, msg);
    } catch (...) {
        sub_140af2410(e);
        throw;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
}

inline const char* kSurfaceUnavailable() { return GB_GP(const char, 0x140c2ee20); }   // "avatar SDK surface unavailable"
inline const char* kOwnerReplaced() { return GB_GP(const char, 0x140c2ee40); }        // "avatar resource metadata owner replaced"

// map<u32, Surface*> at owner+0x388: surface for id or throw.
inline char* SurfaceAt(char* owner, std::uint32_t id) {
    char* n = Find<std::uint32_t>(owner + 0x388, id);
    if (n == nullptr) ThrowRuntimeError(kSurfaceUnavailable());
    char* s = F<char*>(n, 0x28);
    if (s == nullptr) ThrowRuntimeError(kSurfaceUnavailable());
    return s;
}

inline void CheckMetadataOwner(char* owner) {
    if (F<std::uint64_t>(owner, 0x128) != F<std::uint64_t>(F<char*>(owner, 0x120), 0x8))
        ThrowRuntimeError(kOwnerReplaced());
}

struct SpElem {
    std::uint64_t ptr;
    void* ctrl;
};
static_assert(sizeof(SpElem) == 0x10);

// v.erase(std::remove_if(v.begin(), v.end(), [](e){ return e.ptr == val; }), v.end())
// for a vector<shared_ptr<T>> whose begin pointer is at `vec` (end at vec+8).
template <typename Val>
inline void EraseMatching(char* vec, Val val) {
    SpElem* last = F<SpElem*>(vec, 0x8);
    SpElem* first = F<SpElem*>(vec, 0x0);
    if (first == last) return;
    while (first->ptr != val()) {
        ++first;
        if (first == last) return;
    }
    for (SpElem* i = first + 1; i != last; ++i) {
        if (i->ptr != val()) {
            SpElem t = *i;
            i->ptr = 0;
            i->ctrl = nullptr;
            void* old = first->ctrl;
            *first = t;
            if (old != nullptr) sub_1400057b0(old);
            ++first;
        }
    }
    if (first == last) return;
    SpElem* end = F<SpElem*>(vec, 0x8);
    if (last != end) {
        SpElem* dst = first;
        for (SpElem* src = last; src != end; ++src, ++dst) {
            SpElem t = *src;
            src->ptr = 0;
            src->ctrl = nullptr;
            void* old = dst->ctrl;
            *dst = t;
            if (old != nullptr) sub_1400057b0(old);
        }
        end = F<SpElem*>(vec, 0x8);
        first = reinterpret_cast<SpElem*>(reinterpret_cast<char*>(first) +
                                          (reinterpret_cast<char*>(end) - reinterpret_cast<char*>(last)));
        if (first == end) return;
    }
    for (SpElem* p = first; p != end; ++p)
        if (p->ctrl != nullptr) sub_1400057b0(p->ctrl);
    F<SpElem*>(vec, 0x8) = first;
}

// Erase node n of a map<u64,u64> (0x30 nodes) whose impl starts at tree.
inline void EraseNode30(char* tree, char* n) {
    void* z = sub_140aec890(n, tree + 8);
    sub_140af1ff0(z, 0x30);
    F<std::uint64_t>(tree, 0x28) -= 1;
}

// 0x1403685c0 store helpers
inline void S64(char* s, std::ptrdiff_t off, std::uint64_t v) { F<std::uint64_t>(s, off) = v; }
inline void S32(char* s, std::ptrdiff_t off, std::uint32_t v) { F<std::uint32_t>(s, off) = v; }
inline void Z16(char* s, std::ptrdiff_t off) {
    const std::uint64_t z[2] = {0, 0};
    std::memcpy(s + off, z, 16);
}
inline void SP(char* s, std::ptrdiff_t off, std::ptrdiff_t target) { F<char*>(s, off) = s + target; }

}  // namespace

// ---------------------------------------------------------------------------
// std::function managers.  All return false (rax = 0).
// ---------------------------------------------------------------------------
#define GB245_TI(VA) static_cast<void*>(GB_GP(char, VA))

#define GB245_MANAGER0(NAME, TI)                                              \
    std::int64_t NAME(void** dest, void** src, int op) {                      \
        if (op == 0) {                                                        \
            *dest = TI;                                                       \
            return 0;                                                         \
        }                                                                     \
        if (op == 1) *dest = static_cast<void*>(src);                         \
        return 0;                                                             \
    }

#define GB245_MANAGER8(NAME, TI)                                              \
    std::int64_t NAME(void** dest, void** src, int op) {                      \
        if (op == 0) {                                                        \
            *dest = TI;                                                       \
            return 0;                                                         \
        }                                                                     \
        if (op == 1) {                                                        \
            *dest = static_cast<void*>(src);                                  \
        } else if (op == 2) {                                                 \
            *dest = *src;                                                     \
        }                                                                     \
        return 0;                                                             \
    }

// CallerContext(...)::{lambda(float)#1}, {lambda(float)#2}
GB245_MANAGER0(FnManager_1403676c0, GB245_TI(0x140c2feb8))
GB245_MANAGER0(FnManager_140367700, GB245_TI(0x140c2fea8))
// CallerContext(...)::{lambda()#1}, #2
GB245_MANAGER8(FnManager_140367730, GB245_TI(0x140c2fe98))
GB245_MANAGER8(FnManager_140367770, GB245_TI(0x140c2fe88))
// CallerContext(...)::{lambda()#3} (empty functor)
GB245_MANAGER0(FnManager_1403677b0, GB245_TI(0x140c2fe78))
// CallerContext(...)::{lambda()#4}
GB245_MANAGER8(FnManager_1403677e0, GB245_TI(0x140c2fe68))
GB245_MANAGER8(FnManager_140367820, GB245_TI(0x140c2fe58))
// Verify()::{lambda(unsigned int)#2}
GB245_MANAGER8(FnManager_140367860, GB245_TI(0x140c2fe48))

// 0x1403678a0: ShutdownCache()::{lambda(unsigned int)#8} - 24-byte functor
// stored on the heap.
std::int64_t FnManager_1403678a0(void** dest, void** src, int op) {
    if (op == 0) {
        *dest = GB245_TI(0x140c2fef8);
        return 0;
    }
    if (op == 1) {
        *dest = *src;
    } else if (op == 2) {
        const char* from = static_cast<const char*>(*src);
        char* p = static_cast<char*>(sub_140af2030(0x18));
        std::uint64_t q[2];
        std::memcpy(q, from, 16);
        std::memcpy(p, q, 16);
        F<std::uint64_t>(p, 0x10) = *reinterpret_cast<const std::uint64_t*>(from + 0x10);
        *dest = p;
    } else if (op == 3) {
        void* p = *dest;
        if (p != nullptr) sub_140af1ff0(p, 0x18);
    }
    return 0;
}

// ---------------------------------------------------------------------------
// Invokers
// ---------------------------------------------------------------------------

// 0x1403676b0 / 0x1403676f0: CallerContext {lambda(float)#1/#2}: cosf / sinf.
float FnInvokeCos(void* const* /*functor*/, const float* x) { return gb_cosf(*x); }
float FnInvokeSin(void* const* /*functor*/, const float* x) { return gb_sinf(*x); }

// 0x140367930: {owner}(u32 id, int w, int h): surface size update (+0x74 ..).
std::uint64_t FnInvokeSurfaceResize(void* const* functor, const std::uint32_t* id, const std::int32_t* w,
                                    const std::int32_t* h) {
    char* owner = static_cast<char*>(functor[0]);
    char* s = SurfaceAt(owner, *id);
    std::int32_t hh = *h;
    std::int32_t ww = *w;
    std::int32_t c = F<std::int32_t>(s, 0x24);
    F<float>(s, 0x7c) = static_cast<float>(ww);
    F<float>(s, 0x80) = static_cast<float>(hh);
    F<std::int32_t>(s, 0x74) = c / ww;
    std::int32_t r = c / hh;
    F<std::int32_t>(s, 0x78) = r;
    return static_cast<std::uint32_t>(r);
}

// 0x140367a20: {owner}(u32 id, int w, int h): variant storing ints at +0x74.
std::uint64_t FnInvokeSurfaceResize2(void* const* functor, const std::uint32_t* id, const std::int32_t* w,
                                     const std::int32_t* h) {
    char* owner = static_cast<char*>(functor[0]);
    char* s = SurfaceAt(owner, *id);
    std::int32_t hh = *h;
    std::int32_t ww = *w;
    std::int32_t c = F<std::int32_t>(s, 0x24);
    F<std::int32_t>(s, 0x74) = ww;
    F<std::int32_t>(s, 0x78) = hh;
    std::int32_t q1 = c / ww;
    std::int32_t q2 = F<std::int32_t>(s, 0x28) / hh;
    F<float>(s, 0x7c) = static_cast<float>(q1);
    F<float>(s, 0x80) = static_cast<float>(q2);
    return static_cast<std::uint32_t>(q2);
}

// 0x140367b30: {owner}(): checked metadata owner.
void* FnInvokeMetadataOwner(void* const* functor) {
    char* owner = static_cast<char*>(functor[0]);
    char* meta = F<char*>(owner, 0x120);
    if (F<std::uint64_t>(owner, 0x128) != F<std::uint64_t>(meta, 0x8)) ThrowRuntimeError(kOwnerReplaced());
    return meta;
}

// 0x140367ba0: {owner}(): metadata handle {0x10000000, owner} at owner+0x208.
void* FnInvokeMetadataHandle(void* const* functor) {
    char* owner = static_cast<char*>(functor[0]);
    char* meta = F<char*>(owner, 0x120);
    if (F<std::uint64_t>(owner, 0x128) != F<std::uint64_t>(meta, 0x8)) ThrowRuntimeError(kOwnerReplaced());
    F<std::uint32_t>(owner, 0x208) = 0x10000000u;
    F<char*>(owner, 0x210) = meta;
    return owner + 0x208;
}

// 0x140367c20: {owner}(u32 id, u8 flag): sub_1405d4b90(surface, flag).
std::uint64_t FnInvokeSurfaceFlag(void* const* functor, const std::uint32_t* id, const std::uint8_t* flag) {
    char* owner = static_cast<char*>(functor[0]);
    char* s = SurfaceAt(owner, *id);
    return sub_1405d4b90(s, *flag);
}

// 0x140367cf0: {owner}(const void* p): metadata pointer -> handle.
std::uint64_t FnInvokeMetadataPointerHandle(void* const* functor, const std::uint64_t* p) {
    std::uint64_t v = *p;
    char* owner = static_cast<char*>(functor[0]);
    char* meta = F<char*>(owner, 0x120);
    std::uint64_t base = F<std::uint64_t>(owner, 0x128);
    if (base != F<std::uint64_t>(meta, 0x8)) ThrowRuntimeError(kOwnerReplaced());
    if (v < base || v >= F<std::uint64_t>(meta, 0x10))
        ThrowRuntimeError(GB_GP(const char, 0x140c2ee68));  // "avatar metadata pointer outside retained owner"
    std::uint32_t idx = static_cast<std::uint32_t>(static_cast<std::int64_t>(v - base) >> 3);
    return static_cast<std::uint32_t>(idx * 0xf15f15f8u + 0x10000000u);
}

// 0x140367da0: {vector<T>*}(): release the storage of a vector.
void FnInvokeVectorRelease(void* const* functor) {
    char* v = static_cast<char*>(functor[0]);
    char* data = F<char*>(v, 0x0);
    char* cap = F<char*>(v, 0x10);
    F<std::uint64_t>(v, 0x0) = 0;
    F<std::uint64_t>(v, 0x8) = 0;
    F<std::uint64_t>(v, 0x10) = 0;
    if (data != nullptr) sub_140af1ff0(data, static_cast<std::uint64_t>(cap - data));
}

// 0x140367de0 / 0x140367df0: {owner}(key): render object token.
std::uint64_t FnInvokeTokenFor_de0(void* const* functor, std::uint64_t key) {
    return sub_14035db60(functor[0], key);
}
std::uint64_t FnInvokeTokenFor_df0(void* const* functor, std::uint64_t key) {
    return sub_14035db60(functor[0], key);
}

// 0x140367e00: {owner}(key): token for key, then map<u64,u64>@+0x4a0[key] = key.
void FnInvokeRegisterKey(void* const* functor, std::uint64_t key) {
    sub_14035db60(functor[0], key);
    char* owner = static_cast<char*>(functor[0]);
    char* tree = owner + 0x4a0;
    char* i = LowerBound<std::uint64_t>(tree, key);
    if (i == tree + 8 || key < Key<std::uint64_t>(i)) {
        char* z = static_cast<char*>(sub_140af2030(0x30));
        F<std::uint64_t>(z, 0x20) = key;
        F<std::uint64_t>(z, 0x28) = 0;
        Pos r = GetInsertHintUniquePos<std::uint64_t>(tree, i, key);
        if (r.second != nullptr) {
            bool left = r.first != nullptr || r.second == tree + 8 || key < Key<std::uint64_t>(r.second);
            sub_140aecde0(left, z, r.second, tree + 8);
            F<std::uint64_t>(tree, 0x28) += 1;
            i = z;
        } else {
            sub_140af1ff0(z, 0x30);
            i = r.first;
        }
    }
    F<std::uint64_t>(i, 0x28) = key;
}

// 0x140368150: {owner}(const CameraRequest& r): draw through the surface.
std::uint64_t FnInvokeCameraDraw(void* const* functor, char* r) {
    std::uint64_t q = F<std::uint64_t>(r, 0x0);
    char* owner = static_cast<char*>(functor[0]);
    if ((q >> 32) != 0)
        ThrowRuntimeError(GB_GP(const char, 0x140c2ee98));  // "avatar camera received a host pointer instead of a surface token"
    char* n = Find<std::uint32_t>(owner + 0x388, static_cast<std::uint32_t>(q));
    if (n == nullptr || F<char*>(n, 0x28) == nullptr)
        ThrowRuntimeError(GB_GP(const char, 0x140c2eee0));  // "avatar camera SDK surface unavailable"
    char* s = F<char*>(n, 0x28);
    std::uint32_t b38 = F<std::int32_t>(r, 0x38) != 0;
    std::uint32_t b34 = F<std::int32_t>(r, 0x34) != 0;
    float x = F<float>(r, 0x10);
    float y = F<float>(r, 0x14);
    float f28 = F<float>(r, 0x28);
    float sum[2];
    sum[0] = F<float>(r, 0x2c) + x;
    sum[1] = F<float>(r, 0x30) + y;
    std::uint64_t sum_q;
    std::memcpy(&sum_q, sum, 8);
    std::uint64_t q18 = F<std::uint64_t>(r, 0x18);
    alignas(16) std::uint64_t zero16[2] = {0, 0};
    return sub_1405e01a0(s, x, y, F<std::uint32_t>(r, 0x8), F<std::uint32_t>(r, 0xc), &q18,
                         F<std::uint32_t>(r, 0x20), F<std::uint32_t>(r, 0x24), f28, &sum_q, b34, b38, 0,
                         zero16);
}

// 0x140368310: {owner}(u16 id, u8 flag): checked resource lookup.
std::uint64_t FnInvokeResourceChecked(void* const* functor, const std::uint16_t* id, const std::uint8_t* flag) {
    char* owner = static_cast<char*>(functor[0]);
    std::uint32_t f = *flag;
    std::uint32_t i = *id;
    char* meta = F<char*>(owner, 0x120);
    if (F<std::uint64_t>(owner, 0x128) != F<std::uint64_t>(meta, 0x8)) ThrowRuntimeError(kOwnerReplaced());
    std::uint64_t res = sub_1402c4840(meta, i, f);
    return sub_14035cbb0(owner, res);
}

// 0x140368390: {owner}(u16 id, u8 flag): unchecked resource lookup.
std::uint64_t FnInvokeResource(void* const* functor, const std::uint16_t* id, const std::uint8_t* flag) {
    char* owner = static_cast<char*>(functor[0]);
    std::uint32_t i = *id;
    std::uint32_t f = *flag;
    std::uint64_t res = sub_1402c4840(F<char*>(owner, 0x120), i, f);
    return sub_14035cbb0(owner, res);
}

// 0x1403683c0: {X, map<u32,{..,int}>*}(u32 k): &X.map<int,..>@+0x18.at(M.at(k).second).
void* FnInvokeMapAtAt(void* const* functor, const std::uint32_t* k) {
    char* m = static_cast<char*>(functor[1]);
    char* x = static_cast<char*>(functor[0]);
    char* n = Find<std::uint32_t>(m, *k);
    if (n == nullptr) sub_140b99a80(GB_GP(const char, 0x140c2ef06));  // "map::at"
    std::int32_t v = F<std::int32_t>(n, 0x24);
    char* n2 = Find<std::int32_t>(x + 0x18, v);
    if (n2 == nullptr) sub_140b99a80(GB_GP(const char, 0x140c2ef06));
    return n2 + 0x24;
}

// 0x1403684b0: {ptr, u32 expected}(u32 v): raw draw owner.
void* FnInvokeRawOwner(void* const* functor, const std::uint32_t* v) {
    void* p = functor[0];
    if (*v != *reinterpret_cast<const std::uint32_t*>(functor + 1))
        ThrowLogicErrorA60(GB_GP(const char, 0x140c2ef10));  // "avatar draw raw owner unavailable"
    return p;
}

// 0x140368510: {obj}(): u32 assembled from bytes +0x1150..+0x1153 of the
// active block (obj+0x1200 or obj itself).
std::uint32_t FnInvokeGetColor(void* const* functor) {
    char* o = static_cast<char*>(functor[0]);
    char* b = F<char*>(o, 0x1200);
    if (b == nullptr) b = o;
    std::uint32_t b1 = F<std::uint8_t>(b, 0x1151);
    std::uint32_t b2 = F<std::uint8_t>(b, 0x1152);
    std::uint32_t b0 = F<std::uint8_t>(b, 0x1150);
    std::uint32_t b3 = F<std::uint8_t>(b, 0x1153);
    return (b3 << 24) | (b1 << 8) | (b2 << 16) | b0;
}

// 0x140368550: {obj}(u32 v): store bytes of v at +0x1150..+0x1153.
void FnInvokeSetColor(void* const* functor, const std::uint32_t* pv) {
    char* o = static_cast<char*>(functor[0]);
    std::uint32_t v = *pv;
    char* b = F<char*>(o, 0x1200);
    if (b == nullptr) b = o;
    F<std::uint8_t>(b, 0x1150) = static_cast<std::uint8_t>(v);
    b = F<char*>(o, 0x1200);
    if (b == nullptr) b = o;
    F<std::uint8_t>(b, 0x1151) = static_cast<std::uint8_t>(v >> 8);
    b = F<char*>(o, 0x1200);
    if (b == nullptr) b = o;
    F<std::uint8_t>(b, 0x1152) = static_cast<std::uint8_t>(v >> 16);
    b = F<char*>(o, 0x1200);
    if (b == nullptr) b = o;
    F<std::uint8_t>(b, 0x1153) = static_cast<std::uint8_t>(v >> 24);
}

// 0x1403685c0: in-place initialisation of the aggregate (0x41d8 bytes);
// returns self+0x4190 (left in rax by the last store sequence).
char* InitAggregate(char* s) {
    sub_14035fc30(s + 0x0);
    sub_14035fc30(s + 0x2f8);
    Z16(s, 0x5f0);
    SP(s, 0x688, 0x678);
    SP(s, 0x690, 0x678);
    SP(s, 0x6d8, 0x6c8);
    SP(s, 0x6e0, 0x6c8);
    Z16(s, 0x610);
    Z16(s, 0x630);
    Z16(s, 0x650);
    Z16(s, 0x6a0);
    Z16(s, 0x6f0);
    Z16(s, 0x710);
    Z16(s, 0x730);
    S64(s, 0x600, 0x0);
    S64(s, 0x608, 0x0);
    S64(s, 0x620, 0x0);
    S64(s, 0x628, 0x0);
    S64(s, 0x640, 0x0);
    S64(s, 0x648, 0x0);
    S64(s, 0x660, 0x0);
    S64(s, 0x668, 0x0);
    S32(s, 0x678, 0x0);
    S64(s, 0x680, 0x0);
    S64(s, 0x698, 0x0);
    S64(s, 0x6b0, 0x0);
    S64(s, 0x6b8, 0x0);
    S32(s, 0x6c8, 0x0);
    S64(s, 0x6d0, 0x0);
    S64(s, 0x6e8, 0x0);
    S64(s, 0x700, 0x0);
    S64(s, 0x708, 0x0);
    S64(s, 0x720, 0x0);
    S64(s, 0x728, 0x0);
    S64(s, 0x740, 0x0);
    SP(s, 0x868, 0x858);
    SP(s, 0x870, 0x858);
    Z16(s, 0x750);
    Z16(s, 0x770);
    Z16(s, 0x790);
    Z16(s, 0x7b0);
    Z16(s, 0x7d0);
    Z16(s, 0x7f0);
    Z16(s, 0x810);
    Z16(s, 0x830);
    S64(s, 0x748, 0x0);
    S64(s, 0x760, 0x0);
    S64(s, 0x768, 0x0);
    S64(s, 0x780, 0x0);
    S64(s, 0x788, 0x0);
    S64(s, 0x7a0, 0x0);
    S64(s, 0x7a8, 0x0);
    S64(s, 0x7c0, 0x0);
    S64(s, 0x7c8, 0x0);
    S64(s, 0x7e0, 0x0);
    S64(s, 0x7e8, 0x0);
    S64(s, 0x800, 0x0);
    S64(s, 0x808, 0x0);
    S64(s, 0x820, 0x0);
    S64(s, 0x828, 0x0);
    S64(s, 0x840, 0x0);
    S64(s, 0x848, 0x0);
    S32(s, 0x858, 0x0);
    S64(s, 0x860, 0x0);
    S64(s, 0x878, 0x0);
    S32(s, 0x888, 0x0);
    S64(s, 0x890, 0x0);
    SP(s, 0x898, 0x888);
    SP(s, 0x8a0, 0x888);
    SP(s, 0x8e8, 0x8d8);
    SP(s, 0x8f0, 0x8d8);
    SP(s, 0x938, 0x928);
    SP(s, 0x940, 0x928);
    SP(s, 0x9b0, 0x9a0);
    SP(s, 0x9b8, 0x9a0);
    Z16(s, 0x8b0);
    Z16(s, 0x900);
    Z16(s, 0x950);
    Z16(s, 0x970);
    Z16(s, 0x9c8);
    S64(s, 0x8a8, 0x0);
    S64(s, 0x8c0, 0x0);
    S64(s, 0x8c8, 0x0);
    S32(s, 0x8d8, 0x0);
    S64(s, 0x8e0, 0x0);
    S64(s, 0x8f8, 0x0);
    S64(s, 0x910, 0x0);
    S64(s, 0x918, 0x0);
    S32(s, 0x928, 0x0);
    S64(s, 0x930, 0x0);
    S64(s, 0x948, 0x0);
    S64(s, 0x960, 0x0);
    S64(s, 0x968, 0x0);
    S64(s, 0x980, 0x0);
    S64(s, 0x988, 0x0);
    S64(s, 0x990, 0xf4240);
    S32(s, 0x9a0, 0x0);
    S64(s, 0x9a8, 0x0);
    S64(s, 0x9c0, 0x0);
    S64(s, 0x9d8, 0x0);
    S64(s, 0x9e0, 0x0);
    S64(s, 0x9f8, 0x0);
    S64(s, 0xa00, 0x0);
    Z16(s, 0x9e8);
    sub_14035fc30(s + 0xa08);
    Z16(s, 0xd00);
    SP(s, 0xd98, 0xd88);
    SP(s, 0xda0, 0xd88);
    SP(s, 0xde8, 0xdd8);
    SP(s, 0xdf0, 0xdd8);
    Z16(s, 0xd20);
    Z16(s, 0xd40);
    Z16(s, 0xd60);
    Z16(s, 0xdb0);
    Z16(s, 0xe00);
    Z16(s, 0xe20);
    Z16(s, 0xe40);
    S64(s, 0xd10, 0x0);
    S64(s, 0xd18, 0x0);
    S64(s, 0xd30, 0x0);
    S64(s, 0xd38, 0x0);
    S64(s, 0xd50, 0x0);
    S64(s, 0xd58, 0x0);
    S64(s, 0xd70, 0x0);
    S64(s, 0xd78, 0x0);
    S32(s, 0xd88, 0x0);
    S64(s, 0xd90, 0x0);
    S64(s, 0xda8, 0x0);
    S64(s, 0xdc0, 0x0);
    S64(s, 0xdc8, 0x0);
    S32(s, 0xdd8, 0x0);
    S64(s, 0xde0, 0x0);
    S64(s, 0xdf8, 0x0);
    S64(s, 0xe10, 0x0);
    S64(s, 0xe18, 0x0);
    S64(s, 0xe30, 0x0);
    S64(s, 0xe38, 0x0);
    S64(s, 0xe50, 0x0);
    SP(s, 0xeb8, 0xea8);
    SP(s, 0xec0, 0xea8);
    S64(s, 0xe58, 0x0);
    S64(s, 0xe70, 0x0);
    S64(s, 0xe78, 0x0);
    S64(s, 0xe90, 0x0);
    S64(s, 0xe98, 0x0);
    S32(s, 0xea8, 0x0);
    S64(s, 0xeb0, 0x0);
    S64(s, 0xec8, 0x0);
    S64(s, 0xee0, 0x0);
    S64(s, 0xee8, 0x0);
    S64(s, 0xf00, 0x0);
    S64(s, 0xf08, 0x0);
    S64(s, 0xf20, 0x0);
    S64(s, 0xf28, 0x0);
    Z16(s, 0xe60);
    Z16(s, 0xe80);
    Z16(s, 0xed0);
    Z16(s, 0xef0);
    Z16(s, 0xf10);
    sub_14035fc30(s + 0xf30);
    S32(s, 0x1230, 0x0);
    SP(s, 0x1240, 0x1230);
    SP(s, 0x1248, 0x1230);
    S64(s, 0x1238, 0x0);
    S64(s, 0x1250, 0x0);
    S64(s, 0x1268, 0x0);
    S64(s, 0x1270, 0x0);
    S64(s, 0x1288, 0x0);
    S64(s, 0x1290, 0x0);
    Z16(s, 0x1258);
    Z16(s, 0x1278);
    sub_14035fc30(s + 0x1298);
    Z16(s, 0x1590);
    Z16(s, 0x15b0);
    Z16(s, 0x15d0);
    Z16(s, 0x15f0);
    Z16(s, 0x1610);
    Z16(s, 0x1630);
    Z16(s, 0x1650);
    Z16(s, 0x1670);
    Z16(s, 0x1690);
    Z16(s, 0x16b8);
    Z16(s, 0x16d8);
    S64(s, 0x15a0, 0x0);
    S64(s, 0x15a8, 0x0);
    S64(s, 0x15c0, 0x0);
    S64(s, 0x15c8, 0x0);
    S64(s, 0x15e0, 0x0);
    S64(s, 0x15e8, 0x0);
    S64(s, 0x1600, 0x0);
    S64(s, 0x1608, 0x0);
    S64(s, 0x1620, 0x0);
    S64(s, 0x1628, 0x0);
    S64(s, 0x1640, 0x0);
    S64(s, 0x1648, 0x0);
    S64(s, 0x1660, 0x0);
    S64(s, 0x1668, 0x0);
    S64(s, 0x1680, 0x0);
    S64(s, 0x1688, 0x0);
    S64(s, 0x16a0, 0x0);
    S64(s, 0x16a8, 0x0);
    S64(s, 0x16b0, 0x0);
    S64(s, 0x16c8, 0x0);
    S64(s, 0x16d0, 0x0);
    S64(s, 0x16e8, 0x0);
    SP(s, 0x1750, 0x1740);
    SP(s, 0x1758, 0x1740);
    SP(s, 0x17a0, 0x1790);
    SP(s, 0x17a8, 0x1790);
    Z16(s, 0x16f8);
    Z16(s, 0x1718);
    Z16(s, 0x1768);
    Z16(s, 0x17b8);
    Z16(s, 0x17d8);
    Z16(s, 0x17f8);
    Z16(s, 0x1818);
    S64(s, 0x16f0, 0x0);
    S64(s, 0x1708, 0x0);
    S64(s, 0x1710, 0x0);
    S64(s, 0x1728, 0x0);
    S64(s, 0x1730, 0x0);
    S32(s, 0x1740, 0x0);
    S64(s, 0x1748, 0x0);
    S64(s, 0x1760, 0x0);
    S64(s, 0x1778, 0x0);
    S64(s, 0x1780, 0x0);
    S32(s, 0x1790, 0x0);
    S64(s, 0x1798, 0x0);
    S64(s, 0x17b0, 0x0);
    S64(s, 0x17c8, 0x0);
    S64(s, 0x17d0, 0x0);
    S64(s, 0x17e8, 0x0);
    S64(s, 0x17f0, 0x0);
    S64(s, 0x1808, 0x0);
    S64(s, 0x1810, 0x0);
    S64(s, 0x1828, 0x0);
    S64(s, 0x1830, 0x0);
    Z16(s, 0x1838);
    SP(s, 0x1870, 0x1860);
    SP(s, 0x1878, 0x1860);
    SP(s, 0x1900, 0x18f0);
    SP(s, 0x1908, 0x18f0);
    S64(s, 0x1848, 0x0);
    S64(s, 0x1850, 0x0);
    S32(s, 0x1860, 0x0);
    S64(s, 0x1868, 0x0);
    S64(s, 0x1880, 0x0);
    S64(s, 0x1898, 0x0);
    S64(s, 0x18a0, 0x0);
    S64(s, 0x18b8, 0x0);
    S64(s, 0x18c0, 0x0);
    S64(s, 0x18d8, 0x0);
    S64(s, 0x18e0, 0x0);
    S32(s, 0x18f0, 0x0);
    S64(s, 0x18f8, 0x0);
    S64(s, 0x1910, 0x0);
    S64(s, 0x1928, 0x0);
    S64(s, 0x1930, 0x0);
    Z16(s, 0x1888);
    Z16(s, 0x18a8);
    Z16(s, 0x18c8);
    Z16(s, 0x1918);
    sub_14035fc30(s + 0x1938);
    Z16(s, 0x1c60);
    SP(s, 0x1c48, 0x1c38);
    SP(s, 0x1c50, 0x1c38);
    Z16(s, 0x1c80);
    Z16(s, 0x1ca0);
    Z16(s, 0x1cc0);
    Z16(s, 0x1ce0);
    Z16(s, 0x1d00);
    Z16(s, 0x1d20);
    Z16(s, 0x1d40);
    Z16(s, 0x1d60);
    S32(s, 0x1c38, 0x0);
    S64(s, 0x1c40, 0x0);
    S64(s, 0x1c58, 0x0);
    S64(s, 0x1c70, 0x0);
    S64(s, 0x1c78, 0x0);
    S64(s, 0x1c90, 0x0);
    S64(s, 0x1c98, 0x0);
    S64(s, 0x1cb0, 0x0);
    S64(s, 0x1cb8, 0x0);
    S64(s, 0x1cd0, 0x0);
    S64(s, 0x1cd8, 0x0);
    S64(s, 0x1cf0, 0x0);
    S64(s, 0x1cf8, 0x0);
    S64(s, 0x1d10, 0x0);
    S64(s, 0x1d18, 0x0);
    S64(s, 0x1d30, 0x0);
    S64(s, 0x1d38, 0x0);
    S64(s, 0x1d50, 0x0);
    S64(s, 0x1d58, 0x0);
    S64(s, 0x1d70, 0x0);
    S64(s, 0x1d78, 0x0);
    Z16(s, 0x1d80);
    SP(s, 0x1ea0, 0x1e90);
    SP(s, 0x1ea8, 0x1e90);
    Z16(s, 0x1da0);
    Z16(s, 0x1dc0);
    Z16(s, 0x1de0);
    Z16(s, 0x1e08);
    Z16(s, 0x1e28);
    Z16(s, 0x1e48);
    Z16(s, 0x1e68);
    Z16(s, 0x1eb8);
    S64(s, 0x1d90, 0x0);
    S64(s, 0x1d98, 0x0);
    S64(s, 0x1db0, 0x0);
    S64(s, 0x1db8, 0x0);
    S64(s, 0x1dd0, 0x0);
    S64(s, 0x1dd8, 0x0);
    S64(s, 0x1df0, 0x0);
    S64(s, 0x1df8, 0x0);
    S64(s, 0x1e00, 0x0);
    S64(s, 0x1e18, 0x0);
    S64(s, 0x1e20, 0x0);
    S64(s, 0x1e38, 0x0);
    S64(s, 0x1e40, 0x0);
    S64(s, 0x1e58, 0x0);
    S64(s, 0x1e60, 0x0);
    S64(s, 0x1e78, 0x0);
    S64(s, 0x1e80, 0x0);
    S32(s, 0x1e90, 0x0);
    S64(s, 0x1e98, 0x0);
    S64(s, 0x1eb0, 0x0);
    S64(s, 0x1ec8, 0x0);
    S64(s, 0x1ed0, 0x0);
    S32(s, 0x1ee0, 0x0);
    SP(s, 0x1ef0, 0x1ee0);
    SP(s, 0x1ef8, 0x1ee0);
    SP(s, 0x1fa0, 0x1f90);
    SP(s, 0x1fa8, 0x1f90);
    Z16(s, 0x1f08);
    Z16(s, 0x1f28);
    Z16(s, 0x1f48);
    Z16(s, 0x1f68);
    Z16(s, 0x1fb8);
    Z16(s, 0x1fd8);
    Z16(s, 0x1ff8);
    Z16(s, 0x2018);
    S64(s, 0x1ee8, 0x0);
    S64(s, 0x1f00, 0x0);
    S64(s, 0x1f18, 0x0);
    S64(s, 0x1f20, 0x0);
    S64(s, 0x1f38, 0x0);
    S64(s, 0x1f40, 0x0);
    S64(s, 0x1f58, 0x0);
    S64(s, 0x1f60, 0x0);
    S64(s, 0x1f78, 0x0);
    S64(s, 0x1f80, 0x0);
    S32(s, 0x1f90, 0x0);
    S64(s, 0x1f98, 0x0);
    S64(s, 0x1fb0, 0x0);
    S64(s, 0x1fc8, 0x0);
    S64(s, 0x1fd0, 0x0);
    S64(s, 0x1fe8, 0x0);
    S64(s, 0x1ff0, 0x0);
    S64(s, 0x2008, 0x0);
    S64(s, 0x2010, 0x0);
    S64(s, 0x2028, 0x0);
    S64(s, 0x2030, 0x0);
    Z16(s, 0x2038);
    Z16(s, 0x2058);
    Z16(s, 0x2078);
    Z16(s, 0x2098);
    Z16(s, 0x20b8);
    Z16(s, 0x20d8);
    Z16(s, 0x20f8);
    Z16(s, 0x2118);
    Z16(s, 0x2138);
    Z16(s, 0x2158);
    Z16(s, 0x2178);
    S64(s, 0x2048, 0x0);
    S64(s, 0x2050, 0x0);
    S64(s, 0x2068, 0x0);
    S64(s, 0x2070, 0x0);
    S64(s, 0x2088, 0x0);
    S64(s, 0x2090, 0x0);
    S64(s, 0x20a8, 0x0);
    S64(s, 0x20b0, 0x0);
    S64(s, 0x20c8, 0x0);
    S64(s, 0x20d0, 0x0);
    S64(s, 0x20e8, 0x0);
    S64(s, 0x20f0, 0x0);
    S64(s, 0x2108, 0x0);
    S64(s, 0x2110, 0x0);
    S64(s, 0x2128, 0x0);
    S64(s, 0x2130, 0x0);
    S64(s, 0x2148, 0x0);
    S64(s, 0x2150, 0x0);
    S64(s, 0x2168, 0x0);
    S64(s, 0x2170, 0x0);
    S64(s, 0x2188, 0x0);
    S64(s, 0x2190, 0x0);
    SP(s, 0x2218, 0x2208);
    SP(s, 0x2220, 0x2208);
    Z16(s, 0x21a0);
    Z16(s, 0x21c0);
    Z16(s, 0x21e0);
    Z16(s, 0x2230);
    Z16(s, 0x2250);
    Z16(s, 0x2270);
    Z16(s, 0x2290);
    Z16(s, 0x22b0);
    Z16(s, 0x22d0);
    S64(s, 0x2198, 0x0);
    S64(s, 0x21b0, 0x0);
    S64(s, 0x21b8, 0x0);
    S64(s, 0x21d0, 0x0);
    S64(s, 0x21d8, 0x0);
    S64(s, 0x21f0, 0x0);
    S64(s, 0x21f8, 0x0);
    S32(s, 0x2208, 0x0);
    S64(s, 0x2210, 0x0);
    S64(s, 0x2228, 0x0);
    S64(s, 0x2240, 0x0);
    S64(s, 0x2248, 0x0);
    S64(s, 0x2260, 0x0);
    S64(s, 0x2268, 0x0);
    S64(s, 0x2280, 0x0);
    S64(s, 0x2288, 0x0);
    S64(s, 0x22a0, 0x0);
    S64(s, 0x22a8, 0x0);
    S64(s, 0x22c0, 0x0);
    S64(s, 0x22c8, 0x0);
    S64(s, 0x22e0, 0x0);
    S64(s, 0x22e8, 0x0);
    S64(s, 0x2300, 0x0);
    S64(s, 0x2308, 0x0);
    S64(s, 0x2320, 0x0);
    S64(s, 0x2328, 0x0);
    S64(s, 0x2340, 0x0);
    S64(s, 0x2348, 0x0);
    S64(s, 0x2360, 0x0);
    S64(s, 0x2368, 0x0);
    Z16(s, 0x22f0);
    Z16(s, 0x2310);
    Z16(s, 0x2330);
    Z16(s, 0x2350);
    sub_14035fc30(s + 0x2370);
    Z16(s, 0x2668);
    SP(s, 0x2700, 0x26f0);
    SP(s, 0x2708, 0x26f0);
    SP(s, 0x2750, 0x2740);
    SP(s, 0x2758, 0x2740);
    Z16(s, 0x2688);
    Z16(s, 0x26a8);
    Z16(s, 0x26c8);
    Z16(s, 0x2718);
    Z16(s, 0x2768);
    Z16(s, 0x2788);
    Z16(s, 0x27a8);
    S64(s, 0x2678, 0x0);
    S64(s, 0x2680, 0x0);
    S64(s, 0x2698, 0x0);
    S64(s, 0x26a0, 0x0);
    S64(s, 0x26b8, 0x0);
    S64(s, 0x26c0, 0x0);
    S64(s, 0x26d8, 0x0);
    S64(s, 0x26e0, 0x0);
    S32(s, 0x26f0, 0x0);
    S64(s, 0x26f8, 0x0);
    S64(s, 0x2710, 0x0);
    S64(s, 0x2728, 0x0);
    S64(s, 0x2730, 0x0);
    S32(s, 0x2740, 0x0);
    S64(s, 0x2748, 0x0);
    S64(s, 0x2760, 0x0);
    S64(s, 0x2778, 0x0);
    S64(s, 0x2780, 0x0);
    S64(s, 0x2798, 0x0);
    S64(s, 0x27a0, 0x0);
    S64(s, 0x27b8, 0x0);
    SP(s, 0x27e0, 0x27d0);
    SP(s, 0x27e8, 0x27d0);
    SP(s, 0x2830, 0x2820);
    SP(s, 0x2838, 0x2820);
    Z16(s, 0x27f8);
    Z16(s, 0x2848);
    Z16(s, 0x2870);
    Z16(s, 0x2890);
    Z16(s, 0x28b0);
    Z16(s, 0x28d0);
    Z16(s, 0x28f0);
    S64(s, 0x27c0, 0x0);
    S32(s, 0x27d0, 0x0);
    S64(s, 0x27d8, 0x0);
    S64(s, 0x27f0, 0x0);
    S64(s, 0x2808, 0x0);
    S64(s, 0x2810, 0x0);
    S32(s, 0x2820, 0x0);
    S64(s, 0x2828, 0x0);
    S64(s, 0x2840, 0x0);
    S64(s, 0x2858, 0x0);
    S64(s, 0x2860, 0x0);
    S64(s, 0x2868, 0x0);
    S64(s, 0x2880, 0x0);
    S64(s, 0x2888, 0x0);
    S64(s, 0x28a0, 0x0);
    S64(s, 0x28a8, 0x0);
    S64(s, 0x28c0, 0x0);
    S64(s, 0x28c8, 0x0);
    S64(s, 0x28e0, 0x0);
    S64(s, 0x28e8, 0x0);
    S64(s, 0x2900, 0x0);
    S64(s, 0x2908, 0x0);
    SP(s, 0x29a8, 0x2998);
    SP(s, 0x29b0, 0x2998);
    SP(s, 0x29d8, 0x29c8);
    SP(s, 0x29e0, 0x29c8);
    S64(s, 0x2920, 0x0);
    S64(s, 0x2928, 0x0);
    S64(s, 0x2940, 0x0);
    S64(s, 0x2948, 0x0);
    S64(s, 0x2960, 0x0);
    S64(s, 0x2968, 0x0);
    S64(s, 0x2980, 0x0);
    S64(s, 0x2988, 0x0);
    S32(s, 0x2998, 0x0);
    S64(s, 0x29a0, 0x0);
    S64(s, 0x29b8, 0x0);
    S32(s, 0x29c8, 0x0);
    S64(s, 0x29d0, 0x0);
    S64(s, 0x29e8, 0x0);
    S64(s, 0x2a00, 0x0);
    S64(s, 0x2a08, 0x0);
    S64(s, 0x2a20, 0x0);
    S64(s, 0x2a28, 0x0);
    Z16(s, 0x2910);
    Z16(s, 0x2930);
    Z16(s, 0x2950);
    Z16(s, 0x2970);
    Z16(s, 0x29f0);
    Z16(s, 0x2a10);
    sub_14035fc30(s + 0x2a30);
    Z16(s, 0x2d28);
    SP(s, 0x2dc0, 0x2db0);
    SP(s, 0x2dc8, 0x2db0);
    SP(s, 0x2e10, 0x2e00);
    SP(s, 0x2e18, 0x2e00);
    Z16(s, 0x2d48);
    Z16(s, 0x2d68);
    Z16(s, 0x2d88);
    Z16(s, 0x2dd8);
    Z16(s, 0x2e28);
    Z16(s, 0x2e48);
    Z16(s, 0x2e68);
    S64(s, 0x2d38, 0x0);
    S64(s, 0x2d40, 0x0);
    S64(s, 0x2d58, 0x0);
    S64(s, 0x2d60, 0x0);
    S64(s, 0x2d78, 0x0);
    S64(s, 0x2d80, 0x0);
    S64(s, 0x2d98, 0x0);
    S64(s, 0x2da0, 0x0);
    S32(s, 0x2db0, 0x0);
    S64(s, 0x2db8, 0x0);
    S64(s, 0x2dd0, 0x0);
    S64(s, 0x2de8, 0x0);
    S64(s, 0x2df0, 0x0);
    S32(s, 0x2e00, 0x0);
    S64(s, 0x2e08, 0x0);
    S64(s, 0x2e20, 0x0);
    S64(s, 0x2e38, 0x0);
    S64(s, 0x2e40, 0x0);
    S64(s, 0x2e58, 0x0);
    S64(s, 0x2e60, 0x0);
    S64(s, 0x2e78, 0x0);
    SP(s, 0x2ea0, 0x2e90);
    SP(s, 0x2ea8, 0x2e90);
    SP(s, 0x2ef0, 0x2ee0);
    SP(s, 0x2ef8, 0x2ee0);
    Z16(s, 0x2eb8);
    Z16(s, 0x2f08);
    Z16(s, 0x2f30);
    Z16(s, 0x2f50);
    Z16(s, 0x2f70);
    Z16(s, 0x2f90);
    Z16(s, 0x2fb0);
    S64(s, 0x2e80, 0x0);
    S32(s, 0x2e90, 0x0);
    S64(s, 0x2e98, 0x0);
    S64(s, 0x2eb0, 0x0);
    S64(s, 0x2ec8, 0x0);
    S64(s, 0x2ed0, 0x0);
    S32(s, 0x2ee0, 0x0);
    S64(s, 0x2ee8, 0x0);
    S64(s, 0x2f00, 0x0);
    S64(s, 0x2f18, 0x0);
    S64(s, 0x2f20, 0x0);
    S64(s, 0x2f28, 0x0);
    S64(s, 0x2f40, 0x0);
    S64(s, 0x2f48, 0x0);
    S64(s, 0x2f60, 0x0);
    S64(s, 0x2f68, 0x0);
    S64(s, 0x2f80, 0x0);
    S64(s, 0x2f88, 0x0);
    S64(s, 0x2fa0, 0x0);
    S64(s, 0x2fa8, 0x0);
    S64(s, 0x2fc0, 0x0);
    S64(s, 0x2fc8, 0x0);
    SP(s, 0x3068, 0x3058);
    SP(s, 0x3070, 0x3058);
    SP(s, 0x3098, 0x3088);
    SP(s, 0x30a0, 0x3088);
    S64(s, 0x2fe0, 0x0);
    S64(s, 0x2fe8, 0x0);
    S64(s, 0x3000, 0x0);
    S64(s, 0x3008, 0x0);
    S64(s, 0x3020, 0x0);
    S64(s, 0x3028, 0x0);
    S64(s, 0x3040, 0x0);
    S64(s, 0x3048, 0x0);
    S32(s, 0x3058, 0x0);
    S64(s, 0x3060, 0x0);
    S64(s, 0x3078, 0x0);
    S32(s, 0x3088, 0x0);
    S64(s, 0x3090, 0x0);
    S64(s, 0x30a8, 0x0);
    S64(s, 0x30c0, 0x0);
    S64(s, 0x30c8, 0x0);
    S64(s, 0x30e0, 0x0);
    S64(s, 0x30e8, 0x0);
    Z16(s, 0x2fd0);
    Z16(s, 0x2ff0);
    Z16(s, 0x3010);
    Z16(s, 0x3030);
    Z16(s, 0x30b0);
    Z16(s, 0x30d0);
    sub_14035fc30(s + 0x30f0);
    Z16(s, 0x33e8);
    SP(s, 0x3480, 0x3470);
    SP(s, 0x3488, 0x3470);
    SP(s, 0x34d0, 0x34c0);
    SP(s, 0x34d8, 0x34c0);
    Z16(s, 0x3408);
    Z16(s, 0x3428);
    Z16(s, 0x3448);
    Z16(s, 0x3498);
    Z16(s, 0x34e8);
    Z16(s, 0x3508);
    Z16(s, 0x3528);
    S64(s, 0x33f8, 0x0);
    S64(s, 0x3400, 0x0);
    S64(s, 0x3418, 0x0);
    S64(s, 0x3420, 0x0);
    S64(s, 0x3438, 0x0);
    S64(s, 0x3440, 0x0);
    S64(s, 0x3458, 0x0);
    S64(s, 0x3460, 0x0);
    S32(s, 0x3470, 0x0);
    S64(s, 0x3478, 0x0);
    S64(s, 0x3490, 0x0);
    S64(s, 0x34a8, 0x0);
    S64(s, 0x34b0, 0x0);
    S32(s, 0x34c0, 0x0);
    S64(s, 0x34c8, 0x0);
    S64(s, 0x34e0, 0x0);
    S64(s, 0x34f8, 0x0);
    S64(s, 0x3500, 0x0);
    S64(s, 0x3518, 0x0);
    S64(s, 0x3520, 0x0);
    S64(s, 0x3538, 0x0);
    SP(s, 0x35a0, 0x3590);
    SP(s, 0x35a8, 0x3590);
    Z16(s, 0x3548);
    Z16(s, 0x3568);
    Z16(s, 0x35b8);
    Z16(s, 0x35d8);
    Z16(s, 0x35f8);
    Z16(s, 0x3618);
    Z16(s, 0x3638);
    Z16(s, 0x3658);
    S64(s, 0x3540, 0x0);
    S64(s, 0x3558, 0x0);
    S64(s, 0x3560, 0x0);
    S64(s, 0x3578, 0x0);
    S64(s, 0x3580, 0x0);
    S32(s, 0x3590, 0x0);
    S64(s, 0x3598, 0x0);
    S64(s, 0x35b0, 0x0);
    S64(s, 0x35c8, 0x0);
    S64(s, 0x35d0, 0x0);
    S64(s, 0x35e8, 0x0);
    S64(s, 0x35f0, 0x0);
    S64(s, 0x3608, 0x0);
    S64(s, 0x3610, 0x0);
    S64(s, 0x3628, 0x0);
    S64(s, 0x3630, 0x0);
    S64(s, 0x3648, 0x0);
    S64(s, 0x3650, 0x0);
    S64(s, 0x3668, 0x0);
    S64(s, 0x3670, 0x0);
    S32(s, 0x3680, 0x0);
    S64(s, 0x3688, 0x0);
    SP(s, 0x3690, 0x3680);
    SP(s, 0x3698, 0x3680);
    SP(s, 0x36e0, 0x36d0);
    SP(s, 0x36e8, 0x36d0);
    Z16(s, 0x36a8);
    Z16(s, 0x36f8);
    Z16(s, 0x3718);
    Z16(s, 0x3738);
    Z16(s, 0x3758);
    Z16(s, 0x3778);
    Z16(s, 0x3798);
    Z16(s, 0x37b8);
    Z16(s, 0x37d8);
    S64(s, 0x36a0, 0x0);
    S64(s, 0x36b8, 0x0);
    S64(s, 0x36c0, 0x0);
    S32(s, 0x36d0, 0x0);
    S64(s, 0x36d8, 0x0);
    S64(s, 0x36f0, 0x0);
    S64(s, 0x3708, 0x0);
    S64(s, 0x3710, 0x0);
    S64(s, 0x3728, 0x0);
    S64(s, 0x3730, 0x0);
    S64(s, 0x3748, 0x0);
    S64(s, 0x3750, 0x0);
    S64(s, 0x3768, 0x0);
    S64(s, 0x3770, 0x0);
    S64(s, 0x3788, 0x0);
    S64(s, 0x3790, 0x0);
    S64(s, 0x37a8, 0x0);
    S64(s, 0x37b0, 0x0);
    S64(s, 0x37c8, 0x0);
    S64(s, 0x37d0, 0x0);
    S64(s, 0x37e8, 0x0);
    SP(s, 0x3870, 0x3860);
    SP(s, 0x3878, 0x3860);
    S64(s, 0x37f0, 0x0);
    S64(s, 0x3808, 0x0);
    S64(s, 0x3810, 0x0);
    S64(s, 0x3828, 0x0);
    S64(s, 0x3830, 0x0);
    S64(s, 0x3848, 0x0);
    S64(s, 0x3850, 0x0);
    S32(s, 0x3860, 0x0);
    S64(s, 0x3868, 0x0);
    S64(s, 0x3880, 0x0);
    S64(s, 0x3898, 0x0);
    S64(s, 0x38a0, 0x0);
    Z16(s, 0x37f8);
    Z16(s, 0x3818);
    Z16(s, 0x3838);
    Z16(s, 0x3888);
    sub_14035fc30(s + 0x38a8);
    Z16(s, 0x3ba0);
    SP(s, 0x3c58, 0x3c48);
    SP(s, 0x3c60, 0x3c48);
    SP(s, 0x3ca8, 0x3c98);
    SP(s, 0x3cb0, 0x3c98);
    Z16(s, 0x3bc0);
    Z16(s, 0x3be0);
    Z16(s, 0x3c00);
    Z16(s, 0x3c20);
    Z16(s, 0x3c70);
    Z16(s, 0x3cc0);
    Z16(s, 0x3ce0);
    S64(s, 0x3bb0, 0x0);
    S64(s, 0x3bb8, 0x0);
    S64(s, 0x3bd0, 0x0);
    S64(s, 0x3bd8, 0x0);
    S64(s, 0x3bf0, 0x0);
    S64(s, 0x3bf8, 0x0);
    S64(s, 0x3c10, 0x0);
    S64(s, 0x3c18, 0x0);
    S64(s, 0x3c30, 0x0);
    S64(s, 0x3c38, 0x0);
    S32(s, 0x3c48, 0x0);
    S64(s, 0x3c50, 0x0);
    S64(s, 0x3c68, 0x0);
    S64(s, 0x3c80, 0x0);
    S64(s, 0x3c88, 0x0);
    S32(s, 0x3c98, 0x0);
    S64(s, 0x3ca0, 0x0);
    S64(s, 0x3cb8, 0x0);
    S64(s, 0x3cd0, 0x0);
    S64(s, 0x3cd8, 0x0);
    S64(s, 0x3cf0, 0x0);
    SP(s, 0x3d38, 0x3d28);
    SP(s, 0x3d40, 0x3d28);
    SP(s, 0x3d88, 0x3d78);
    SP(s, 0x3d90, 0x3d78);
    Z16(s, 0x3d00);
    Z16(s, 0x3d50);
    Z16(s, 0x3da0);
    Z16(s, 0x3dc8);
    Z16(s, 0x3de8);
    Z16(s, 0x3e08);
    Z16(s, 0x3e28);
    S64(s, 0x3cf8, 0x0);
    S64(s, 0x3d10, 0x0);
    S64(s, 0x3d18, 0x0);
    S32(s, 0x3d28, 0x0);
    S64(s, 0x3d30, 0x0);
    S64(s, 0x3d48, 0x0);
    S64(s, 0x3d60, 0x0);
    S64(s, 0x3d68, 0x0);
    S32(s, 0x3d78, 0x0);
    S64(s, 0x3d80, 0x0);
    S64(s, 0x3d98, 0x0);
    S64(s, 0x3db0, 0x0);
    S64(s, 0x3db8, 0x0);
    S64(s, 0x3dc0, 0x0);
    S64(s, 0x3dd8, 0x0);
    S64(s, 0x3de0, 0x0);
    S64(s, 0x3df8, 0x0);
    S64(s, 0x3e00, 0x0);
    S64(s, 0x3e18, 0x0);
    S64(s, 0x3e20, 0x0);
    S64(s, 0x3e38, 0x0);
    S64(s, 0x3e40, 0x0);
    SP(s, 0x3e60, 0x3e50);
    SP(s, 0x3e68, 0x3e50);
    SP(s, 0x3eb0, 0x3ea0);
    SP(s, 0x3eb8, 0x3ea0);
    SP(s, 0x3f40, 0x3f30);
    SP(s, 0x3f48, 0x3f30);
    Z16(s, 0x3e78);
    Z16(s, 0x3ec8);
    Z16(s, 0x3ee8);
    Z16(s, 0x3f08);
    Z16(s, 0x3f58);
    S32(s, 0x3e50, 0x0);
    S64(s, 0x3e58, 0x0);
    S64(s, 0x3e70, 0x0);
    S64(s, 0x3e88, 0x0);
    S64(s, 0x3e90, 0x0);
    S32(s, 0x3ea0, 0x0);
    S64(s, 0x3ea8, 0x0);
    S64(s, 0x3ec0, 0x0);
    S64(s, 0x3ed8, 0x0);
    S64(s, 0x3ee0, 0x0);
    S64(s, 0x3ef8, 0x0);
    S64(s, 0x3f00, 0x0);
    S64(s, 0x3f18, 0x0);
    S64(s, 0x3f20, 0x0);
    S32(s, 0x3f30, 0x0);
    S64(s, 0x3f38, 0x0);
    S64(s, 0x3f50, 0x0);
    S64(s, 0x3f68, 0x0);
    S64(s, 0x3f70, 0x0);
    S32(s, 0x3f80, 0x0);
    S64(s, 0x3f88, 0x0);
    SP(s, 0x3f90, 0x3f80);
    SP(s, 0x3f98, 0x3f80);
    Z16(s, 0x3fa8);
    Z16(s, 0x3fd0);
    Z16(s, 0x3ff0);
    Z16(s, 0x4010);
    Z16(s, 0x4030);
    Z16(s, 0x4050);
    Z16(s, 0x4070);
    Z16(s, 0x4090);
    Z16(s, 0x40b0);
    Z16(s, 0x40d0);
    S64(s, 0x3fa0, 0x0);
    S64(s, 0x3fb8, 0x0);
    S64(s, 0x3fc0, 0x0);
    S64(s, 0x3fc8, 0x0);
    S64(s, 0x3fe0, 0x0);
    S64(s, 0x3fe8, 0x0);
    S64(s, 0x4000, 0x0);
    S64(s, 0x4008, 0x0);
    S64(s, 0x4020, 0x0);
    S64(s, 0x4028, 0x0);
    S64(s, 0x4040, 0x0);
    S64(s, 0x4048, 0x0);
    S64(s, 0x4060, 0x0);
    S64(s, 0x4068, 0x0);
    S64(s, 0x4080, 0x0);
    S64(s, 0x4088, 0x0);
    S64(s, 0x40a0, 0x0);
    S64(s, 0x40a8, 0x0);
    S64(s, 0x40c0, 0x0);
    S64(s, 0x40c8, 0x0);
    S64(s, 0x40e0, 0x0);
    S64(s, 0x40e8, 0x0);
    SP(s, 0x4108, 0x40f8);
    SP(s, 0x4110, 0x40f8);
    SP(s, 0x4138, 0x4128);
    SP(s, 0x4140, 0x4128);
    SP(s, 0x4168, 0x4158);
    SP(s, 0x4170, 0x4158);
    S32(s, 0x40f8, 0x0);
    S64(s, 0x4100, 0x0);
    S64(s, 0x4118, 0x0);
    S32(s, 0x4128, 0x0);
    S64(s, 0x4130, 0x0);
    S64(s, 0x4148, 0x0);
    S32(s, 0x4158, 0x0);
    S64(s, 0x4160, 0x0);
    S64(s, 0x4178, 0x0);
    S64(s, 0x4180, 0x0);
    S32(s, 0x4190, 0x0);
    S64(s, 0x4198, 0x0);
    SP(s, 0x41a0, 0x4190);
    SP(s, 0x41a8, 0x4190);
    S64(s, 0x41b0, 0x0);
    S64(s, 0x41c8, 0x0);
    S64(s, 0x41d0, 0x0);
    Z16(s, 0x41b8);
    return s + 0x4190;
}

// ---------------------------------------------------------------------------
// std::_Rb_tree helpers
// ---------------------------------------------------------------------------

// 0x14036a910 / 0x14036b840: _M_get_insert_hint_unique_pos (u64 keys).
void** MapU64HintPos_14036a910(void** result, char* tree, char* pos, std::uint64_t k) {
    Pos r = GetInsertHintUniquePos<std::uint64_t>(tree, pos, k);
    result[0] = r.first;
    result[1] = r.second;
    return result;
}
void** MapU64HintPos_14036b840(void** result, char* tree, char* pos, std::uint64_t k) {
    Pos r = GetInsertHintUniquePos<std::uint64_t>(tree, pos, k);
    result[0] = r.first;
    result[1] = r.second;
    return result;
}

// 0x14036bb30 / 0x14036bcc0: _M_get_insert_unique_pos (u32 keys); 0x14036bc00 (u64).
void** MapU32InsertPos_14036bb30(void** result, char* tree, std::uint32_t k) {
    Pos r = GetInsertUniquePos<std::uint32_t>(tree, k);
    result[1] = r.second;
    result[0] = r.first;
    return result;
}
void** MapU64InsertPos_14036bc00(void** result, char* tree, std::uint64_t k) {
    Pos r = GetInsertUniquePos<std::uint64_t>(tree, k);
    result[1] = r.second;
    result[0] = r.first;
    return result;
}
void** MapU32InsertPos_14036bcc0(void** result, char* tree, std::uint32_t k) {
    Pos r = GetInsertUniquePos<std::uint32_t>(tree, k);
    result[1] = r.second;
    result[0] = r.first;
    return result;
}

namespace {
// _Reuse_or_alloc_node::_M_extract; gen = {_M_root, _M_nodes}.
inline char* ReuseExtract(char** gen) {
    char* node = gen[1];
    if (node == nullptr) return nullptr;
    char* p = F<char*>(node, 0x8);
    gen[1] = p;
    if (p != nullptr) {
        if (F<char*>(p, 0x18) == node) {
            char* l = F<char*>(p, 0x10);
            F<char*>(p, 0x18) = nullptr;
            if (l != nullptr) {
                while (F<char*>(l, 0x18) != nullptr) l = F<char*>(l, 0x18);
                gen[1] = l;
                if (F<char*>(l, 0x10) != nullptr) gen[1] = F<char*>(l, 0x10);
            }
        } else {
            F<char*>(p, 0x10) = nullptr;
        }
    } else {
        gen[0] = nullptr;
    }
    return node;
}

// _M_clone_node: reuse or allocate a 0x30 node, copy the 16-byte value and color.
inline char* CloneNode(char* x, char** gen) {
    char* z = ReuseExtract(gen);
    if (z == nullptr) z = static_cast<char*>(sub_140af2030(0x30));
    std::uint64_t v[2];
    std::memcpy(v, x + 0x20, 16);
    std::memcpy(z + 0x20, v, 16);
    std::uint32_t color = F<std::uint32_t>(x, 0x0);
    F<char*>(z, 0x18) = nullptr;
    F<char*>(z, 0x10) = nullptr;
    F<std::uint32_t>(z, 0x0) = color;
    return z;
}
}  // namespace

// 0x14036b3e0: _Rb_tree<u64, pair<const u64,u64>>::_M_copy<false, _Reuse_or_alloc_node>.
char* MapU64CopyReuse(char* x, char* p, char** gen) {
    char* top = CloneNode(x, gen);
    F<char*>(top, 0x8) = p;
    try {
        if (F<char*>(x, 0x18) != nullptr) F<char*>(top, 0x18) = MapU64CopyReuse(F<char*>(x, 0x18), top, gen);
        p = top;
        x = F<char*>(x, 0x10);
        while (x != nullptr) {
            char* y = CloneNode(x, gen);
            F<char*>(p, 0x10) = y;
            F<char*>(y, 0x8) = p;
            if (F<char*>(x, 0x18) != nullptr) F<char*>(y, 0x18) = MapU64CopyReuse(F<char*>(x, 0x18), y, gen);
            p = y;
            x = F<char*>(x, 0x10);
        }
    } catch (...) {
        sub_140253260(top);
        throw;
    }
    return top;
}

// 0x14036abf0: {owner, dst}(key): token = sub_14035db60(owner, key);
// if key != 0: dst.map<u64,u64>@+0x4d8[token] = key.  Returns token.
std::uint64_t FnInvokeTokenMapAssign(void* const* functor, const std::uint64_t* pkey) {
    std::uint64_t key = *pkey;
    std::uint64_t token = sub_14035db60(functor[0], key);
    if (key == 0) return token;
    char* dst = static_cast<char*>(functor[1]);
    char* tree = dst + 0x4d8;
    char* header = tree + 8;
    char* i = LowerBound<std::uint64_t>(tree, token);
    if (i == header || token < Key<std::uint64_t>(i)) {
        char* z = static_cast<char*>(sub_140af2030(0x30));
        F<std::uint64_t>(z, 0x20) = token;
        F<std::uint64_t>(z, 0x28) = 0;
        void* r[2];
        sub_14036a910(r, tree, i, token);
        char* first = static_cast<char*>(r[0]);
        char* second = static_cast<char*>(r[1]);
        if (second == nullptr) {
            sub_140af1ff0(z, 0x30);
            i = first;
        } else {
            bool left = second == header || first != nullptr;
            if (!left) left = token < Key<std::uint64_t>(second);
            sub_140aecde0(left, z, second, header);
            F<std::uint64_t>(tree, 0x28) += 1;
            F<std::uint64_t>(z, 0x28) = key;
            return token;
        }
    }
    F<std::uint64_t>(i, 0x28) = key;
    return token;
}

// 0x14036ad50: {callbacks map*, owner, shared-state**}(u32 id): release.
void FnInvokeRelease(void* const* functor, const std::uint32_t* pid) {
    char* const* cap = reinterpret_cast<char* const*>(functor[0]);
    std::uint32_t id = *pid;
    {
        char* cbmap = cap[0];
        char* n = Find<std::uint32_t>(cbmap, id);
        if (n != nullptr) {
            // pending std::function<void()> at node+0x28: call it, then erase.
            if (F<void*>(n, 0x38) == nullptr) sub_140b99cb0();
            reinterpret_cast<void (*)(void*)>(F<void*>(n, 0x40))(n + 0x28);
            char* tree = cap[0];
            char* z = static_cast<char*>(sub_140aec890(n, tree + 8));
            using Mgr = void (*)(void*, void*, int);
            Mgr mgr = F<Mgr>(z, 0x38);
            if (mgr != nullptr) mgr(z + 0x28, z + 0x28, 3);
            sub_140af1ff0(z, 0x48);
            F<std::uint64_t>(tree, 0x28) -= 1;
            return;
        }
    }
    char* owner = cap[1];
    if (id == 0x20000000u) {
        void* ctrl = F<void*>(owner, 0x220);
        F<std::uint64_t>(owner, 0x218) = 0;
        F<std::uint64_t>(owner, 0x220) = 0;
        if (ctrl != nullptr) {
            sub_1400057b0(ctrl);
            owner = cap[1];
        }
        const std::uint64_t* pval = reinterpret_cast<const std::uint64_t*>(cap[2]);
        EraseMatching(owner + 0x228, [pval] { return *pval; });
        return;
    }
    char* n = Find<std::uint64_t>(owner + 0x440, static_cast<std::uint64_t>(id));
    if (n == nullptr) ThrowLogicError(GB_GP(const char, 0x140c2ef38));  // "Native render allocation token unavailable"
    std::uint64_t key = F<std::uint64_t>(n, 0x28);
    if (char* m = Find<std::uint64_t>(owner + 0x4a0, key)) {
        EraseNode30(owner + 0x4a0, m);
        owner = cap[1];
    }
    if (char* m = Find<std::uint64_t>(owner + 0x470, key)) {
        EraseNode30(owner + 0x470, m);
        owner = cap[1];
    }
    {
        void* z = sub_140aec890(n, owner + 0x448);
        sub_140af1ff0(z, 0x30);
        char* const* pshared = reinterpret_cast<char* const*>(cap[2]);
        F<std::uint64_t>(owner, 0x468) -= 1;
        char* shared = *pshared;
        // map<..., shared_ptr<T>> at shared+0: reset entries whose pointer == key.
        char* header = shared + 8;
        char* it = F<char*>(shared, 0x18);
        if (it != header) {
            do {
                if (key == F<std::uint64_t>(it, 0x28)) {
                    void* c = F<void*>(it, 0x30);
                    F<std::uint64_t>(it, 0x28) = 0;
                    F<std::uint64_t>(it, 0x30) = 0;
                    if (c != nullptr) sub_1400057b0(c);
                }
                it = static_cast<char*>(sub_140aec260(it));
            } while (it != header);
            shared = *reinterpret_cast<char* const*>(cap[2]);
        }
        EraseMatching(shared + 0x30, [key] { return key; });
    }
}

// 0x14036b620: {owner, dst}(): sub_1407b0fb0(owner+0x218, owner+0x240), then
// dst.map@+0x4d8 = owner.map@+0x440 (copy assignment reusing nodes).
void* FnInvokeSyncTokenMap(void* const* functor) {
    char* owner = static_cast<char*>(functor[0]);
    CheckMetadataOwner(owner);
    void* result = sub_1407b0fb0(owner + 0x218, owner + 0x240);
    char* src = static_cast<char*>(functor[0]);
    char* dst = static_cast<char*>(functor[1]);
    char* dtree = dst + 0x4d8;
    char* stree = src + 0x440;
    if (dtree == stree) return result;
    char* header = dtree + 8;
    // _Reuse_or_alloc_node gen(*this)
    char* gen[2];
    gen[0] = F<char*>(dtree, 0x10);
    gen[1] = F<char*>(dtree, 0x20);
    if (gen[0] != nullptr) {
        F<char*>(gen[0], 0x8) = nullptr;
        if (F<char*>(gen[1], 0x10) != nullptr) gen[1] = F<char*>(gen[1], 0x10);
    } else {
        gen[1] = nullptr;
    }
    // _M_impl._M_reset()
    F<char*>(dtree, 0x10) = nullptr;
    F<char*>(dtree, 0x18) = header;
    F<char*>(dtree, 0x20) = header;
    F<std::uint64_t>(dtree, 0x28) = 0;
    struct GenGuard {
        char** g;
        ~GenGuard() {
            char* x = g[0];
            while (x != nullptr) {
                sub_140253260(F<char*>(x, 0x18));
                char* l = F<char*>(x, 0x10);
                sub_140af1ff0(x, 0x30);
                x = l;
            }
        }
    } guard{gen};
    char* sroot = F<char*>(stree, 0x10);
    if (sroot != nullptr) {
        char* root = MapU64CopyReuse(sroot, header, gen);
        char* l = root;
        char* lm;
        do {
            lm = l;
            l = F<char*>(l, 0x10);
        } while (l != nullptr);
        F<char*>(dtree, 0x18) = lm;
        char* r = root;
        char* rm;
        do {
            rm = r;
            r = F<char*>(r, 0x18);
        } while (r != nullptr);
        F<char*>(dtree, 0x20) = rm;
        F<char*>(dtree, 0x10) = root;
        F<std::uint64_t>(dtree, 0x28) = F<std::uint64_t>(stree, 0x28);
    }
    return result;
}

}  // namespace gt::avatar

GB_HOOK(0x1403676b0, gt::avatar::FnInvokeCos)
GB_HOOK(0x1403676c0, gt::avatar::FnManager_1403676c0)
GB_HOOK(0x1403676f0, gt::avatar::FnInvokeSin)
GB_HOOK(0x140367700, gt::avatar::FnManager_140367700)
GB_HOOK(0x140367730, gt::avatar::FnManager_140367730)
GB_HOOK(0x140367770, gt::avatar::FnManager_140367770)
GB_HOOK(0x1403677b0, gt::avatar::FnManager_1403677b0)
GB_HOOK(0x1403677e0, gt::avatar::FnManager_1403677e0)
GB_HOOK(0x140367820, gt::avatar::FnManager_140367820)
GB_HOOK(0x140367860, gt::avatar::FnManager_140367860)
GB_HOOK(0x1403678a0, gt::avatar::FnManager_1403678a0)
GB_HOOK(0x140367930, gt::avatar::FnInvokeSurfaceResize)
GB_HOOK(0x140367a20, gt::avatar::FnInvokeSurfaceResize2)
GB_HOOK(0x140367b30, gt::avatar::FnInvokeMetadataOwner)
GB_HOOK(0x140367ba0, gt::avatar::FnInvokeMetadataHandle)
GB_HOOK(0x140367c20, gt::avatar::FnInvokeSurfaceFlag)
GB_HOOK(0x140367cf0, gt::avatar::FnInvokeMetadataPointerHandle)
GB_HOOK(0x140367da0, gt::avatar::FnInvokeVectorRelease)
GB_HOOK(0x140367de0, gt::avatar::FnInvokeTokenFor_de0)
GB_HOOK(0x140367df0, gt::avatar::FnInvokeTokenFor_df0)
GB_HOOK(0x140367e00, gt::avatar::FnInvokeRegisterKey)
GB_HOOK(0x140368150, gt::avatar::FnInvokeCameraDraw)
GB_HOOK(0x140368310, gt::avatar::FnInvokeResourceChecked)
GB_HOOK(0x140368390, gt::avatar::FnInvokeResource)
GB_HOOK(0x1403683c0, gt::avatar::FnInvokeMapAtAt)
GB_HOOK(0x1403684b0, gt::avatar::FnInvokeRawOwner)
GB_HOOK(0x140368510, gt::avatar::FnInvokeGetColor)
GB_HOOK(0x140368550, gt::avatar::FnInvokeSetColor)
GB_HOOK(0x1403685c0, gt::avatar::InitAggregate)
GB_HOOK(0x14036a910, gt::avatar::MapU64HintPos_14036a910)
GB_HOOK(0x14036abf0, gt::avatar::FnInvokeTokenMapAssign)
GB_HOOK(0x14036ad50, gt::avatar::FnInvokeRelease)
GB_HOOK(0x14036b3e0, gt::avatar::MapU64CopyReuse)
GB_HOOK(0x14036b620, gt::avatar::FnInvokeSyncTokenMap)
GB_HOOK(0x14036b840, gt::avatar::MapU64HintPos_14036b840)
GB_HOOK(0x14036bb30, gt::avatar::MapU32InsertPos_14036bb30)
GB_HOOK(0x14036bc00, gt::avatar::MapU64InsertPos_14036bc00)
GB_HOOK(0x14036bcc0, gt::avatar::MapU32InsertPos_14036bcc0)
