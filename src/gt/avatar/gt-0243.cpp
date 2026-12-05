// Batch gt-0243 (index 242): 0x14035caf0 .. 0x140361330.
//
// Native avatar / render "surface" object and its callback bundles.  Translated
// from out/cache/text.dis and text/chunks/1403564b0.asm (Hex-Rays drops the rdx
// argument of sub_14035aeb0 / sub_14035e6a0 / sub_14035cb50, mis-renders the
// std::function manager pointers that are loaded from .rdata slots and turns
// the __cxa_throw sequences into JUMPOUTs, so every function was rebuilt from
// the assembly).
//
// Layouts used (opaque, reached with GB_FIELD):
//   surface object (self of 0x14035cbb0 / 0x14035d480 / 0x14035db60 ...)
//     +0x010 / +0x018  std::function manager / invoker (silkworm texture loader)
//     +0x020           owner check source (sub_1407cda80(self+0x20))
//     +0x120 / +0x128  owner pointer / expected value (owner+8)
//     +0x130           settings block returned by 0x14035cb50
//     +0x1b0           silkworm texture slot (+0x1c8: u64 token)
//     +0x380  std::map<uint32_t, uint64_t>  token  -> key      (count +0x3a8)
//     +0x3b0  std::map<uint64_t, uint32_t>  key    -> token    (count +0x3d8)
//     +0x3e0  std::map<uint32_t, Property>  token  -> property (count +0x408)
//                Property (node+0x28, 0x48 bytes): int32 +0, int32 +4,
//                std::function +0x08, std::function +0x28
//     +0x440  std::map<uint64_t, uint64_t>  token  -> key      (count +0x468)
//     +0x470  std::map<uint64_t, uint64_t>  key    -> token    (count +0x498)
//     +0x4e8  uint32 next render object token
//   std::function: 16 bytes storage, manager (+0x10), invoker (+0x18).
//   std::_Rb_tree: comparator +0, header +8 (color, parent, left, right),
//   node_count +0x28; node key at +0x20, value at +0x28.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                           // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                   // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                           // __cxa_allocate_exception
void sub_140af2410(void* e);                                       // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);    // __cxa_throw
void sub_140abd5c0(void* e, const char* msg);                      // std::runtime_error::runtime_error(const char*)
void sub_140abd840(void* e);                                       // std::runtime_error::~runtime_error
void sub_140ac2970(void* e, const char* msg);                      // std::overflow_error::overflow_error(const char*)
void sub_140ac2ad0(void* e);                                       // std::overflow_error::~overflow_error
void sub_140aecde0(bool left, void* z, void* p, void* header);     // _Rb_tree_insert_and_rebalance
void* sub_140aec260(void* node);                                   // _Rb_tree_increment
void sub_140acf650(void* str);                                     // basic_string::_M_dispose
[[noreturn]] void sub_140b99cb0();                                 // std::__throw_bad_function_call
void* gb_memcpy(void* d, const void* s, std::uint64_t n) __asm__("memcpy");    // CRT import thunk 0x1409e1470
void* gb_memmove(void* d, const void* s, std::uint64_t n) __asm__("memmove");  // CRT import thunk 0x1409e1478

// original code
void* sub_140008d50();
void* sub_14030d300();
std::uint64_t sub_1407cda80(void* p);
void sub_1407926c0(void* out_str, void* in_str, void* cfg);
void sub_1405d73f0(void* obj);
void* sub_140245780(void* map, void* hint, void* key_tuple);       // _M_emplace_hint_unique (map +0x1a8)
void* sub_14036b3e0(void* src_root, void* parent, void* reuse);    // _Rb_tree::_M_copy (map +0x440 type)
void sub_140253260(void* node);                                    // _Rb_tree::_M_erase (same type)
void sub_14002e760(void* p);                                       // ~callback pair (0x40)
void sub_1401b1a80(void* p);                                       // ~callback bundle (0x100)
void sub_1401b1b70(void* p);                                       // ~callback bundle (0x1a0)
void sub_1401b4f30(void* p);                                       // ~surface descriptor (0x2f8)
void sub_140b7ead0(void* p);                                       // ~(vectors +0xd0, +0xb8) of 0x14035fef0's object
void* sub_14035aeb0(void* out_pair, void* src);

// this batch (called through the original entries)
void sub_14035caf0(void* owner, std::uint64_t expected);
void sub_14035dab0(void* dst, void* src);
void* sub_140360940(void* dst, void* src);
std::uint64_t sub_14035fc30(void* self);
void* sub_14035e190(void* out, void* src);
void* sub_14035e6a0(void* out, void* src);
void* sub_14035cb50(void* self);

// std::function invokers / managers used directly (lea in the original)
void sub_140368150();
void sub_1403672c0();
void sub_1403739f0();
void sub_140367de0();
void sub_140367df0();
void sub_140373aa0();
void sub_14036b620();
void sub_14036abf0();
bool sub_1403675c0(void* dst, const void* src, int op);
bool sub_140366f50(void* dst, const void* src, int op);
bool sub_140366f90(void* dst, const void* src, int op);
void sub_140368390();
void sub_1403684b0();
void sub_140373b50();
void sub_1403676b0();
void sub_1403676f0();
void sub_140373be0();
void sub_140373c90();
void sub_140373d10();
void sub_140367ba0();
}

namespace {

using FnMgr = bool (*)(void* dst, const void* src, int op);

// libstdc++ std::function: _Any_data (16 bytes), _M_manager, _M_invoker.
struct RawFn {
    std::uint64_t s0;
    std::uint64_t s1;
    FnMgr mgr;
    void* inv;
};
static_assert(sizeof(RawFn) == 0x20, "std::function layout");

struct RbNode {
    std::int32_t color;
    std::int32_t pad;
    RbNode* parent;
    RbNode* left;
    RbNode* right;
};
static_assert(offsetof(RbNode, parent) == 0x08, "rb node");
static_assert(offsetof(RbNode, left) == 0x10, "rb node");
static_assert(offsetof(RbNode, right) == 0x18, "rb node");

// std::__cxx11::basic_string
struct RawStr {
    char* p;
    std::uint64_t len;
    char buf[16];
};

inline RawFn* FnAt(void* base, std::uint64_t off) {
    return reinterpret_cast<RawFn*>(static_cast<char*>(base) + off);
}

inline void* FnPtr(void (*f)()) { return reinterpret_cast<void*>(f); }

// function(tmp).swap(*dst); ~tmp   (tmp holds the new value on entry)
inline void FnSwapIn(RawFn* dst, RawFn& t) {
    RawFn old = *dst;
    *dst = t;
    t = old;
    if (t.mgr != nullptr) t.mgr(&t, &t, 3);
}

// Same, with GCC's devirtualised "manager == known no-op destroy" skip.
inline void FnSwapInSkip(RawFn* dst, RawFn& t, FnMgr skip) {
    RawFn old = *dst;
    *dst = t;
    t = old;
    if (t.mgr != nullptr && t.mgr != skip) t.mgr(&t, &t, 3);
}

// *dst = *src   (std::function copy assignment)
inline void FnCopyAssign(RawFn* dst, RawFn* src) {
    RawFn t{0, 0, nullptr, nullptr};
    if (src->mgr != nullptr) {
        src->mgr(&t, src, 2);  // __clone_functor
        t.mgr = src->mgr;
        t.inv = src->inv;
    }
    FnSwapIn(dst, t);
}

// *dst = std::move(*src)
inline void FnMoveAssign(RawFn* dst, RawFn* src) {
    RawFn t{0, 0, nullptr, nullptr};
    FnMgr m = src->mgr;
    void* inv = src->inv;
    if (m != nullptr) {
        t.s0 = src->s0;
        t.s1 = src->s1;
        src->mgr = nullptr;
        src->inv = nullptr;
    }
    t.mgr = m;
    t.inv = inv;
    FnSwapIn(dst, t);
}

// Move assignment followed by the source's destructor, which GCC only emitted
// on the path where the old target had a manager (the source is always empty
// at that point).
inline void FnMoveAssignThenDestroySrc(RawFn* dst, RawFn* src) {
    RawFn t{0, 0, nullptr, nullptr};
    FnMgr m = src->mgr;
    void* inv = src->inv;
    if (m != nullptr) {
        t.s0 = src->s0;
        t.s1 = src->s1;
        src->mgr = nullptr;
        src->inv = nullptr;
    }
    t.mgr = m;
    t.inv = inv;
    RawFn old = *dst;
    *dst = t;
    t = old;
    if (t.mgr != nullptr) {
        t.mgr(&t, &t, 3);
        if (src->mgr != nullptr) src->mgr(src, src, 3);
    }
}

inline void FnSetLambda(RawFn* dst, std::uint64_t c0, std::uint64_t c1, FnMgr mgr, void* inv) {
    RawFn t{c0, c1, mgr, inv};
    FnSwapIn(dst, t);
}

template <typename K>
inline K& NodeKey(RbNode* n) {
    return *reinterpret_cast<K*>(reinterpret_cast<char*>(n) + 0x20);
}

template <typename K>
inline RbNode* LowerBound(RbNode* hdr, K k) {
    RbNode* y = hdr;
    RbNode* x = hdr->parent;
    while (x != nullptr) {
        if (!(NodeKey<K>(x) < k)) {
            y = x;
            x = x->left;
        } else {
            x = x->right;
        }
    }
    return y;
}

template <typename K>
inline RbNode* Find(RbNode* hdr, K k) {
    RbNode* y = LowerBound<K>(hdr, k);
    if (y == hdr || k < NodeKey<K>(y)) return nullptr;
    return y;
}

// Inserts a freshly allocated node whose key is known to be absent.  The leaf
// position of a new unique key is unique, so this yields exactly the tree the
// original's lower_bound + _M_get_insert_hint_unique_pos sequence produces.
template <typename K>
inline void InsertAbsent(char* map, RbNode* z, K k) {
    RbNode* hdr = reinterpret_cast<RbNode*>(map + 8);
    RbNode* y = hdr;
    RbNode* x = hdr->parent;
    bool comp = true;
    while (x != nullptr) {
        y = x;
        comp = k < NodeKey<K>(x);
        x = comp ? x->left : x->right;
    }
    bool left = (y == hdr) || comp;
    sub_140aecde0(left, z, y, hdr);
    ++GB_FIELD(std::uint64_t, map, 0x28);
}

// std::map<K, V>::operator[] for 0x30-byte nodes; Init writes the new node.
template <typename K, typename Init>
inline RbNode* Subscript(char* map, K k, std::uint64_t node_size, Init init) {
    RbNode* hdr = reinterpret_cast<RbNode*>(map + 8);
    RbNode* y = LowerBound<K>(hdr, k);
    if (y == hdr || k < NodeKey<K>(y)) {
        RbNode* z = static_cast<RbNode*>(sub_140af2030(node_size));
        init(reinterpret_cast<char*>(z));
        InsertAbsent<K>(map, z, k);
        y = z;
    }
    return y;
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

[[noreturn]] void ThrowOverflowError(const char* msg) {
    void* e = sub_140af2120(0x10);
    try {
        sub_140ac2970(e, msg);
    } catch (...) {
        sub_140af2410(e);
        throw;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a90), reinterpret_cast<void*>(&sub_140ac2ad0));
}

struct StrDisposeGuard {
    RawStr* s;
    ~StrDisposeGuard() {
        if (s != nullptr) sub_140acf650(s);
    }
};

}  // namespace

namespace gt::avatar {

// 0x14035caf0: owner->+8 must still be `expected`.
void CheckResourceOwner(char* owner, std::uint64_t expected) {
    if (GB_FIELD(std::uint64_t, owner, 8) != expected)
        ThrowRuntimeError(GB_GP(const char, 0x140c2e0b0));  // "avatar resource metadata owner replaced"
}

// 0x14035cb50: copy four app settings into the surface object.
char* SyncSurfaceSettings(char* self) {
    GB_FIELD(std::uint32_t, self, 0x1a8) = GB_FIELD(std::uint32_t, sub_140008d50(), 0x1cc);
    GB_FIELD(std::uint8_t, self, 0x146) = GB_FIELD(std::uint8_t, sub_140008d50(), 0xe570);
    GB_FIELD(std::uint32_t, self, 0x138) = GB_FIELD(std::uint32_t, sub_140008d50(), 0xe598);
    GB_FIELD(std::uint8_t, self, 0x145) = GB_FIELD(std::uint8_t, sub_14030d300(), 0x90);
    return self + 0x130;
}

// 0x14035cbb0: token for a key (0 -> 0), allocating token = count+1.
std::uint32_t SurfaceTokenFor(char* self, std::uint64_t key) {
    if (key == 0) return 0;
    if (RbNode* n = Find<std::uint64_t>(reinterpret_cast<RbNode*>(self + 0x3b8), key))
        return GB_FIELD(std::uint32_t, n, 0x28);
    std::uint64_t count = GB_FIELD(std::uint64_t, self, 0x3a8);
    if (count > 0xfffffffdull)
        ThrowOverflowError(GB_GP(const char, 0x140c2e0d8));  // "avatar surface token space exhausted"
    std::uint32_t token = static_cast<std::uint32_t>(count) + 1;
    RbNode* a = Subscript<std::uint32_t>(self + 0x380, token, 0x30, [&](char* z) {
        GB_FIELD(std::uint32_t, z, 0x20) = token;
        GB_FIELD(std::uint64_t, z, 0x28) = 0;
    });
    GB_FIELD(std::uint64_t, a, 0x28) = key;
    RbNode* b = Subscript<std::uint64_t>(self + 0x3b0, key, 0x30, [&](char* z) {
        GB_FIELD(std::uint32_t, z, 0x28) = 0;
        GB_FIELD(std::uint64_t, z, 0x20) = key;
    });
    GB_FIELD(std::uint32_t, b, 0x28) = token;
    return token;
}

// 0x14035d420: key of a token, 0 when unknown.
std::uint64_t SurfaceKeyForToken(char* self, std::uint32_t token) {
    RbNode* n = Find<std::uint32_t>(reinterpret_cast<RbNode*>(self + 0x388), token);
    return n != nullptr ? GB_FIELD(std::uint64_t, n, 0x28) : 0;
}

// 0x14035d480: (re)initialise the property record of a token.
char* SurfacePropertyFor(char* self, std::uint32_t token) {
    if (RbNode* n = Find<std::uint32_t>(reinterpret_cast<RbNode*>(self + 0x388), token)) {
        char* owner = GB_FIELD(char*, n, 0x28);
        if (owner != nullptr) {
            RbNode* p = Subscript<std::uint32_t>(self + 0x3e0, token, 0x70, [&](char* z) {
                GB_FIELD(std::uint32_t, z, 0x20) = token;
                for (std::uint64_t off = 0x28; off < 0x70; off += 8) GB_FIELD(std::uint64_t, z, off) = 0;
            });
            char* v = reinterpret_cast<char*>(p) + 0x28;
            GB_FIELD(std::int32_t, v, 0) = GB_FIELD(std::int32_t, owner, 0x34);
            GB_FIELD(std::int32_t, v, 4) = GB_FIELD(std::int32_t, owner, 0x74);
            std::uint64_t s = reinterpret_cast<std::uint64_t>(self);
            FnSetLambda(FnAt(v, 0x08), s, token, GB_G(FnMgr, 0x140d060d0), GB_G(void*, 0x140d060e0));
            FnSetLambda(FnAt(v, 0x28), s, token, GB_G(FnMgr, 0x140d05c40), GB_G(void*, 0x140d05c50));
            return v;
        }
    }
    ThrowRuntimeError(GB_GP(const char, 0x140c2e100));  // "avatar SDK surface property owner unavailable"
}

// 0x14035d930: {copy of *fn, lambda capturing cap}.
char* MakeCallbackPair(char* out, void* cap, RawFn* fn) {
    for (std::uint64_t off = 0; off < 0x40; off += 8) GB_FIELD(std::uint64_t, out, off) = 0;
    try {
        FnCopyAssign(FnAt(out, 0), fn);
    } catch (...) {
        sub_14002e760(out);
        throw;
    }
    FnSetLambda(FnAt(out, 0x20), reinterpret_cast<std::uint64_t>(cap), 0, GB_G(FnMgr, 0x140c2ecb8),
                FnPtr(&sub_140368150));
    return out;
}

// 0x14035dab0: std::function copy assignment.
void FunctionAssign(RawFn* dst, RawFn* src) { FnCopyAssign(dst, src); }

// 0x14035db60: render object token for a key (0 -> 0).
std::uint64_t RenderObjectTokenFor(char* self, std::uint64_t key) {
    if (key == 0) return 0;
    if (RbNode* n = Find<std::uint64_t>(reinterpret_cast<RbNode*>(self + 0x478), key))
        return GB_FIELD(std::uint64_t, n, 0x28);
    std::uint32_t c = GB_FIELD(std::uint32_t, self, 0x4e8);
    if (c == 0xffffffffu) ThrowOverflowError(GB_GP(const char, 0x140c2e130));  // "Native render object tokens exhausted"
    GB_FIELD(std::uint32_t, self, 0x4e8) = c + 1;
    std::uint64_t token = c;
    RbNode* a = Subscript<std::uint64_t>(self + 0x440, token, 0x30, [&](char* z) {
        GB_FIELD(std::uint64_t, z, 0x20) = token;
        GB_FIELD(std::uint64_t, z, 0x28) = 0;
    });
    GB_FIELD(std::uint64_t, a, 0x28) = key;
    RbNode* b = Subscript<std::uint64_t>(self + 0x470, key, 0x30, [&](char* z) {
        GB_FIELD(std::uint64_t, z, 0x28) = 0;
        GB_FIELD(std::uint64_t, z, 0x20) = key;
    });
    GB_FIELD(std::uint64_t, b, 0x28) = token;
    return token;
}

// 0x14035e190: 8-function callback bundle (0x100) bound to src.
char* BuildCallbackBundle8(char* out, char* src) {
    for (std::uint64_t off = 0; off < 0x100; off += 8) GB_FIELD(std::uint64_t, out, off) = 0;
    try {
        RawFn tmp[2];
        sub_14035aeb0(tmp, src);
        RawFn* f0 = FnAt(out, 0);
        if (tmp[1].mgr != nullptr) {
            f0->s0 = tmp[1].s0;
            f0->s1 = tmp[1].s1;
        } else {
            f0->s0 = 0;
            f0->s1 = 0;
        }
        f0->mgr = tmp[1].mgr;
        f0->inv = tmp[1].inv;
        if (tmp[0].mgr != nullptr) tmp[0].mgr(&tmp[0], &tmp[0], 3);

        sub_14035aeb0(tmp, src);
        FnMoveAssign(FnAt(out, 0xa0), &tmp[0]);
        FnMoveAssignThenDestroySrc(FnAt(out, 0xc0), &tmp[1]);
        if (tmp[0].mgr != nullptr) tmp[0].mgr(&tmp[0], &tmp[0], 3);

        std::uint64_t s = reinterpret_cast<std::uint64_t>(src);
        FnSetLambda(FnAt(out, 0x20), s, 0, GB_G(FnMgr, 0x140c2ecc0), FnPtr(&sub_1403672c0));
        FnSetLambda(FnAt(out, 0x40), s, 0, GB_G(FnMgr, 0x140c2ecc8), FnPtr(&sub_1403739f0));
        FnCopyAssign(FnAt(out, 0x60), FnAt(src, 0x2c0));
        FnCopyAssign(FnAt(out, 0x80), FnAt(src, 0x2e0));
        FnSetLambda(FnAt(out, 0xe0), s, 0, GB_G(FnMgr, 0x140c2ecd0), FnPtr(&sub_140367de0));
    } catch (...) {
        sub_1401b1a80(out);
        throw;
    }
    return out;
}

// 0x14035e6a0: 13-function callback bundle (0x1a0) bound to src.
char* BuildCallbackBundle13(char* out, char* src) {
    for (std::uint64_t off = 0; off < 0x1a0; off += 8) GB_FIELD(std::uint64_t, out, off) = 0;
    try {
        RawFn tmp[2];
        sub_14035aeb0(tmp, src);
        RawFn* f0 = FnAt(out, 0);
        if (tmp[1].mgr != nullptr) {
            f0->s0 = tmp[1].s0;
            f0->s1 = tmp[1].s1;
        } else {
            f0->s0 = 0;
            f0->s1 = 0;
        }
        f0->mgr = tmp[1].mgr;
        f0->inv = tmp[1].inv;
        if (tmp[0].mgr != nullptr) tmp[0].mgr(&tmp[0], &tmp[0], 3);

        sub_14035aeb0(tmp, src);
        FnMoveAssign(FnAt(out, 0x20), &tmp[0]);
        FnMoveAssignThenDestroySrc(FnAt(out, 0x40), &tmp[1]);
        if (tmp[0].mgr != nullptr) tmp[0].mgr(&tmp[0], &tmp[0], 3);

        RawFn bundle8[8];
        sub_14035e190(bundle8, src);
        for (int i = 0; i < 8; ++i) FnMoveAssign(FnAt(out, 0x60 + 0x20 * i), &bundle8[i]);
        sub_1401b1a80(bundle8);

        FnSetLambda(FnAt(out, 0x180), reinterpret_cast<std::uint64_t>(src), 0, GB_G(FnMgr, 0x140c2ecd8),
                    FnPtr(&sub_140367df0));
    } catch (...) {
        sub_1401b1b70(out);
        throw;
    }
    return out;
}

}  // namespace gt::avatar

namespace gt::world {

// 0x14035edf0: install the avatar callback bundles of `src` into the render
// object `dst` and copy src's token map (+0x440) into dst+0x4d8.
void InstallSurfaceCallbacks(char* src, char* dst) {
    RawFn bundle13[13];
    sub_14035e6a0(bundle13, src);
    for (int i = 0; i < 13; ++i) FnMoveAssign(FnAt(dst, 0x68 + 0x20 * i), &bundle13[i]);
    sub_1401b1b70(bundle13);

    RawFn bundle8[8];
    sub_14035e190(bundle8, src);
    for (int i = 0; i < 8; ++i) FnMoveAssign(FnAt(dst, 0x358 + 0x20 * i), &bundle8[i]);
    sub_1401b1a80(bundle8);

    std::uint64_t s = reinterpret_cast<std::uint64_t>(src);
    std::uint64_t d = reinterpret_cast<std::uint64_t>(dst);
    FnSetLambda(FnAt(dst, 0x268), s, 0, GB_G(FnMgr, 0x140c2ece8), FnPtr(&sub_140373aa0));
    {
        RawFn t{s, d, GB_G(FnMgr, 0x140c2ece0), FnPtr(&sub_14036b620)};
        FnSwapInSkip(FnAt(dst, 0x48), t, GB_G(FnMgr, 0x140d05a70));
    }
    {
        RawFn t{s, d, &sub_1403675c0, FnPtr(&sub_14036abf0)};
        FnSwapInSkip(FnAt(dst, 0x508), t, &sub_1403675c0);
    }

    // std::map copy assignment (dst+0x4d8 = src+0x440) with _Reuse_or_alloc_node.
    char* dmap = dst + 0x4d8;
    char* smap = src + 0x440;
    if (dmap == smap) return;
    struct ReuseOrAlloc {
        RbNode* root;
        RbNode* nodes;
        void* tree;
    } r;
    RbNode* hdr = reinterpret_cast<RbNode*>(dst + 0x4e0);
    r.root = GB_FIELD(RbNode*, dst, 0x4e8);
    r.nodes = GB_FIELD(RbNode*, dst, 0x4f8);
    r.tree = dmap;
    if (r.root != nullptr) {
        RbNode* l = r.nodes->left;
        r.root->parent = nullptr;
        if (l != nullptr) r.nodes = l;
    } else {
        r.nodes = nullptr;
    }
    GB_FIELD(RbNode*, dst, 0x4e8) = nullptr;
    RbNode* sroot = GB_FIELD(RbNode*, src, 0x450);
    GB_FIELD(RbNode*, dst, 0x4f0) = hdr;
    GB_FIELD(RbNode*, dst, 0x4f8) = hdr;
    GB_FIELD(std::uint64_t, dst, 0x500) = 0;
    if (sroot != nullptr) {
        RbNode* root;
        try {
            root = static_cast<RbNode*>(sub_14036b3e0(sroot, hdr, &r));
        } catch (...) {
            if (r.root != nullptr) sub_140253260(r.root);
            throw;
        }
        RbNode* x = root;
        RbNode* m;
        do {
            m = x;
            x = x->left;
        } while (x != nullptr);
        GB_FIELD(RbNode*, dst, 0x4f0) = m;
        x = root;
        do {
            m = x;
            x = x->right;
        } while (x != nullptr);
        GB_FIELD(RbNode*, dst, 0x4f8) = m;
        GB_FIELD(RbNode*, dst, 0x4e8) = root;
        GB_FIELD(std::uint64_t, dst, 0x500) = GB_FIELD(std::uint64_t, src, 0x468);
    }
    // ~_Reuse_or_alloc_node: _M_erase(_M_root)
    RbNode* x = r.root;
    while (x != nullptr) {
        sub_140253260(x->right);
        RbNode* y = x->left;
        sub_140af1ff0(x, 0x30);
        x = y;
    }
}

// 0x14035fbc0: owner check, then sub_1407cda80(self+0x20).
std::uint64_t SurfaceOwnerResource(char* self) {
    if (GB_FIELD(std::uint64_t, self, 0x128) != GB_FIELD(std::uint64_t, GB_FIELD(char*, self, 0x120), 8))
        ThrowRuntimeError(GB_GP(const char, 0x140c2e0b0));  // "avatar resource metadata owner replaced"
    return sub_1407cda80(self + 0x20);
}

namespace {
inline void InitEmptyMap(char* self, std::uint64_t map_off) {
    char* hdr = self + map_off + 8;
    GB_FIELD(std::uint32_t, hdr, 0) = 0;
    GB_FIELD(std::uint64_t, hdr, 0x08) = 0;
    GB_FIELD(char*, hdr, 0x10) = hdr;
    GB_FIELD(char*, hdr, 0x18) = hdr;
    GB_FIELD(std::uint64_t, hdr, 0x20) = 0;
}
inline void ZeroFn(char* self, std::uint64_t off) {
    for (std::uint64_t o = 0; o < 0x20; o += 8) GB_FIELD(std::uint64_t, self, off + o) = 0;
}
}  // namespace

// 0x14035fc30: default-construct the surface descriptor (0x2f8 bytes; the
// three empty std::less comparators at +0x1a8/+0x1f8/+0x2c8 are not written).
// Returns rax = self+0x2d0 like the original.
std::uint64_t SurfaceDescriptorInit(char* self) {
    for (std::uint64_t off = 0; off < 0x1a0; off += 0x20) ZeroFn(self, off);
    GB_FIELD(std::uint64_t, self, 0x1a0) = 0;
    InitEmptyMap(self, 0x1a8);
    ZeroFn(self, 0x1d8);
    InitEmptyMap(self, 0x1f8);
    ZeroFn(self, 0x228);
    ZeroFn(self, 0x248);
    ZeroFn(self, 0x268);
    ZeroFn(self, 0x288);
    ZeroFn(self, 0x2a8);
    InitEmptyMap(self, 0x2c8);
    return reinterpret_cast<std::uint64_t>(self + 0x2d0);
}

namespace {
// vector<trivial> copy into uninitialised storage at (begin,end,cap) = dst+off.
inline char* VecAlloc(char* dst, const char* src, std::uint64_t off) {
    std::uint64_t n = GB_FIELD(char*, src, off + 8) - GB_FIELD(char*, src, off);
    char* p = nullptr;
    if (n != 0) p = static_cast<char*>(sub_140af2030(n));
    GB_FIELD(char*, dst, off) = p;
    GB_FIELD(char*, dst, off + 8) = p;
    GB_FIELD(char*, dst, off + 0x10) = p + n;
    return p;
}
inline void VecFill(char* dst, const char* src, std::uint64_t off, char* p) {
    const char* b = GB_FIELD(const char*, src, off);
    std::int64_t len = GB_FIELD(const char*, src, off + 8) - b;
    char* e = p;
    if (len > 0) {
        gb_memcpy(p, b, static_cast<std::uint64_t>(len));
        e = p + len;
    }
    GB_FIELD(char*, dst, off + 8) = e;
}
inline void VecZeroHeader(char* dst, std::uint64_t off) {
    GB_FIELD(std::uint64_t, dst, off) = 0;
    GB_FIELD(std::uint64_t, dst, off + 8) = 0;
    GB_FIELD(std::uint64_t, dst, off + 0x10) = 0;
}
inline std::uint64_t VecCapBytes(const char* src, std::uint64_t off) {
    return GB_FIELD(char*, src, off + 8) - GB_FIELD(char*, src, off);
}
}  // namespace

// 0x14035fef0: copy constructor (POD header, five byte vectors, POD block).
void TileRenderDataCopy(char* dst, const char* src) {
    for (std::uint64_t off = 0; off < 0xb0; off += 8) GB_FIELD(std::uint64_t, dst, off) = GB_FIELD(std::uint64_t, src, off);
    GB_FIELD(std::uint32_t, dst, 0xb0) = GB_FIELD(std::uint32_t, src, 0xb0);

    std::uint64_t n1 = VecCapBytes(src, 0xb8);
    char* v1 = VecAlloc(dst, src, 0xb8);
    VecFill(dst, src, 0xb8, v1);

    try {
        VecZeroHeader(dst, 0xd0);
        char* v2 = VecAlloc(dst, src, 0xd0);
        VecFill(dst, src, 0xd0, v2);
    } catch (...) {
        if (v1 != nullptr) sub_140af1ff0(v1, n1);
        throw;
    }

    for (std::uint64_t off = 0xe8; off < 0x108; off += 8) GB_FIELD(std::uint64_t, dst, off) = GB_FIELD(std::uint64_t, src, off);
    GB_FIELD(std::uint32_t, dst, 0x108) = GB_FIELD(std::uint32_t, src, 0x108);

    try {
        std::uint64_t n3 = VecCapBytes(src, 0x110);
        VecZeroHeader(dst, 0x110);
        char* v3 = VecAlloc(dst, src, 0x110);
        VecFill(dst, src, 0x110, v3);
        try {
            std::uint64_t n4 = VecCapBytes(src, 0x128);
            VecZeroHeader(dst, 0x128);
            char* v4 = VecAlloc(dst, src, 0x128);
            VecFill(dst, src, 0x128, v4);
            try {
                VecZeroHeader(dst, 0x140);
                char* v5 = VecAlloc(dst, src, 0x140);
                VecFill(dst, src, 0x140, v5);
            } catch (...) {
                if (v4 != nullptr) sub_140af1ff0(v4, n4);
                throw;
            }
        } catch (...) {
            if (v3 != nullptr) sub_140af1ff0(v3, n3);
            throw;
        }
    } catch (...) {
        sub_140b7ead0(dst);
        throw;
    }
}

// 0x1403602d0: destructor of 0x14035fef0's object (vector storage only).
void TileRenderDataDestroy(char* self) {
    static constexpr std::uint64_t kVecs[5] = {0x140, 0x128, 0x110, 0xd0, 0xb8};
    for (std::uint64_t off : kVecs) {
        char* p = GB_FIELD(char*, self, off);
        if (p != nullptr) sub_140af1ff0(p, static_cast<std::uint64_t>(GB_FIELD(char*, self, off + 0x10) - p));
    }
}

// 0x140360370: move assignment of an 8-function bundle.
void CallbackBundle8MoveAssign(char* dst, char* src) {
    for (int i = 0; i < 6; ++i) FnMoveAssign(FnAt(dst, 0x20 * i), FnAt(src, 0x20 * i));
    {
        RawFn* s = FnAt(src, 0xc0);
        RawFn t{0, 0, nullptr, nullptr};
        FnMgr m = s->mgr;
        void* inv = s->inv;
        if (m != nullptr) {
            t.s0 = s->s0;
            t.s1 = s->s1;
            s->mgr = nullptr;
            s->inv = nullptr;
        }
        t.mgr = m;
        t.inv = inv;
        FnSwapInSkip(FnAt(dst, 0xc0), t, &sub_140366f50);
    }
    {
        RawFn* s = FnAt(src, 0xe0);
        RawFn t{0, 0, nullptr, nullptr};
        FnMgr m = s->mgr;
        void* inv = s->inv;
        if (m != nullptr) {
            t.s0 = s->s0;
            t.s1 = s->s1;
            s->mgr = nullptr;
            s->inv = nullptr;
        }
        t.mgr = m;
        t.inv = inv;
        FnSwapInSkip(FnAt(dst, 0xe0), t, &sub_140366f90);
    }
}

// 0x140360740: lazily load "game/selk.rttex" through the texture loader
// std::function at +0x00 and set up the silkworm resource.
char* SilkwormTexture(char* self) {
    if (GB_FIELD(std::uint64_t, self, 0x1c8) != 0) return self + 0x1b0;
    char* cfg = static_cast<char*>(sub_14035cb50(self));
    RawStr path;
    path.p = path.buf;
    static constexpr char kPath[16] = "game/selk.rttex";
    for (int i = 0; i < 16; ++i) path.buf[i] = kPath[i];
    path.len = 15;
    RawStr out;
    try {
        sub_1407926c0(&out, &path, cfg + 0x10);
    } catch (...) {
        sub_140acf650(&path);
        throw;
    }
    if (path.p != path.buf) sub_140af1ff0(path.p, GB_FIELD(std::uint64_t, path.buf, 0) + 1);
    std::uint8_t flag = 0;
    StrDisposeGuard guard{&out};
    if (GB_FIELD(void*, self, 0x10) == nullptr) sub_140b99cb0();
    using Invoker = std::uint32_t (*)(void* any, void* str, std::uint8_t* flag);
    std::uint32_t token = GB_FIELD(Invoker, self, 0x18)(self, &out, &flag);
    GB_FIELD(std::uint64_t, self, 0x1c8) = token;
    RbNode* n = Find<std::uint32_t>(reinterpret_cast<RbNode*>(self + 0x388), token);
    if (n == nullptr || GB_FIELD(char*, n, 0x28) == nullptr)
        ThrowRuntimeError(GB_GP(const char, 0x140c2e158));  // "native silkworm resource unavailable"
    char* obj = GB_FIELD(char*, n, 0x28);
    sub_1405d73f0(obj);
    std::int32_t q = GB_FIELD(std::int32_t, obj, 0x24) / 32;
    GB_FIELD(std::int32_t, obj, 0x74) = q;
    GB_FIELD(std::int32_t, obj, 0x78) = q;
    GB_FIELD(std::uint64_t, obj, 0x7c) = 0x4200000042000000ull;
    guard.s = nullptr;
    if (out.p != out.buf) sub_140af1ff0(out.p, GB_FIELD(std::uint64_t, out.buf, 0) + 1);
    return self + 0x1b0;
}

// 0x140360940: std::function copy assignment returning *this.
RawFn* FunctionAssignRet(RawFn* dst, RawFn* src) {
    FnCopyAssign(dst, src);
    return dst;
}

// 0x1403609f0: build the surface descriptor `out` for surface `surf`.
char* BuildSurfaceDescriptor(char* out, char* surf, std::uint64_t value, std::uint64_t ctx, std::uint32_t id,
                             char* callbacks) {
    sub_14035caf0(GB_FIELD(void*, surf, 0x120), GB_FIELD(std::uint64_t, surf, 0x128));
    sub_14035caf0(GB_FIELD(void*, surf, 0x120), GB_FIELD(std::uint64_t, surf, 0x128));
    std::uint64_t res = sub_1407cda80(surf + 0x20);
    sub_14035fc30(out);
    try {
        std::uint64_t s = reinterpret_cast<std::uint64_t>(surf);
        FnSetLambda(FnAt(out, 0x2a8), s, 0, GB_G(FnMgr, 0x140c2ecf8), FnPtr(&sub_140368390));
        {
            RawFn t{ctx, id, GB_G(FnMgr, 0x140c2ecf0), FnPtr(&sub_1403684b0)};
            FnSwapInSkip(FnAt(out, 0), t, GB_G(FnMgr, 0x140d05a50));
        }
        FnSetLambda(FnAt(out, 0x20), 0, 0, GB_G(FnMgr, 0x140c2ed00), FnPtr(&sub_140373b50));
        FnSetLambda(FnAt(out, 0xa0), 0, 0, GB_G(FnMgr, 0x140c2ed08), FnPtr(&sub_1403676b0));
        FnSetLambda(FnAt(out, 0xc0), 0, 0, GB_G(FnMgr, 0x140c2ed10), FnPtr(&sub_1403676f0));
        sub_14035dab0(out + 0xe0, callbacks);
        sub_140360940(out + 0x100, callbacks + 0x20);
        sub_14035dab0(out + 0x228, callbacks);
        sub_140360940(out + 0x248, callbacks + 0x20);
        FnSetLambda(FnAt(out, 0x128), s, 0, GB_G(FnMgr, 0x140c2ed18), FnPtr(&sub_140373be0));
        FnSetLambda(FnAt(out, 0x148), s, 0, GB_G(FnMgr, 0x140c2ed20), FnPtr(&sub_140373c90));
        FnSetLambda(FnAt(out, 0x168), 0, 0, GB_G(FnMgr, 0x140c2ed28), FnPtr(&sub_140373d10));
        FnCopyAssign(FnAt(out, 0x188), FnAt(out, 0x20));
        FnSetLambda(FnAt(out, 0x1d8), s, 0, GB_G(FnMgr, 0x140c2ed30), FnPtr(&sub_140367ba0));

        // map<uint32_t, uint64_t> at +0x1a8: [id] = value
        RbNode* hdr1 = reinterpret_cast<RbNode*>(out + 0x1b0);
        RbNode* y = LowerBound<std::uint32_t>(hdr1, id);
        if (y == hdr1 || id < NodeKey<std::uint32_t>(y)) {
            std::uint32_t key = id;
            std::uint32_t* key_tuple = &key;
            y = static_cast<RbNode*>(sub_140245780(out + 0x1a8, y, &key_tuple));
        }
        GB_FIELD(std::uint64_t, y, 0x28) = value;

        // map<uint32_t, uint64_t> at +0x1f8: [0x30000000] = owner resource
        RbNode* n2 = Subscript<std::uint32_t>(out + 0x1f8, 0x30000000u, 0x30, [&](char* z) {
            GB_FIELD(std::uint32_t, z, 0x20) = 0x30000000u;
            GB_FIELD(std::uint64_t, z, 0x28) = 0;
        });
        GB_FIELD(std::uint64_t, n2, 0x28) = res;

        // map<uint64_t, uint64_t> at +0x2c8: [k] = k for every key of surf's token map
        RbNode* shdr = reinterpret_cast<RbNode*>(surf + 0x448);
        for (RbNode* it = GB_FIELD(RbNode*, surf, 0x458); it != shdr; it = static_cast<RbNode*>(sub_140aec260(it))) {
            std::uint64_t k = GB_FIELD(std::uint64_t, it, 0x28);
            RbNode* n3 = Subscript<std::uint64_t>(out + 0x2c8, k, 0x30, [&](char* z) {
                GB_FIELD(std::uint64_t, z, 0x20) = k;
                GB_FIELD(std::uint64_t, z, 0x28) = 0;
            });
            GB_FIELD(std::uint64_t, n3, 0x28) = k;
        }
    } catch (...) {
        sub_1401b4f30(out);
        throw;
    }
    return out;
}

// 0x140361330: std::vector<8-byte trivial>::operator=(const vector&).
void Vector8Assign(char* self, const char* other) {
    if (other == self) return;
    char* sb = GB_FIELD(char*, other, 0);
    char* se = GB_FIELD(char*, other, 8);
    char* b = GB_FIELD(char*, self, 0);
    std::uint64_t n = static_cast<std::uint64_t>(se - sb);
    std::uint64_t cap = static_cast<std::uint64_t>(GB_FIELD(char*, self, 0x10) - b);
    if (cap < n) {
        char* p = static_cast<char*>(sub_140af2030(n));
        p = static_cast<char*>(gb_memcpy(p, sb, n));
        if (b != nullptr) sub_140af1ff0(b, cap);
        GB_FIELD(char*, self, 0) = p;
        GB_FIELD(char*, self, 0x10) = p + n;
        GB_FIELD(char*, self, 8) = p + n;
        return;
    }
    char* e = GB_FIELD(char*, self, 8);
    std::int64_t sz = e - b;
    if (static_cast<std::uint64_t>(sz) < n) {
        if (sz > 8) {
            gb_memmove(b, sb, static_cast<std::uint64_t>(sz));
            e = GB_FIELD(char*, self, 8);
            b = GB_FIELD(char*, self, 0);
            sz = e - b;
            se = GB_FIELD(char*, other, 8);
            sb = GB_FIELD(char*, other, 0);
        } else if (sz == 8) {
            GB_FIELD(std::uint64_t, b, 0) = GB_FIELD(std::uint64_t, sb, 0);
        }
        std::int64_t rem = se - (sb + sz);
        char* ne = b + n;
        if (rem > 0) {
            gb_memcpy(e, sb + sz, static_cast<std::uint64_t>(rem));
            ne = GB_FIELD(char*, self, 0) + n;
        }
        GB_FIELD(char*, self, 8) = ne;
        return;
    }
    if (static_cast<std::int64_t>(n) > 8) {
        gb_memmove(b, sb, n);
        GB_FIELD(char*, self, 8) = GB_FIELD(char*, self, 0) + n;
    } else {
        if (n == 8) GB_FIELD(std::uint64_t, b, 0) = GB_FIELD(std::uint64_t, sb, 0);
        GB_FIELD(char*, self, 8) = b + n;
    }
}

}  // namespace gt::world

GB_HOOK(0x14035caf0, gt::avatar::CheckResourceOwner)
GB_HOOK(0x14035cb50, gt::avatar::SyncSurfaceSettings)
GB_HOOK(0x14035cbb0, gt::avatar::SurfaceTokenFor)
GB_HOOK(0x14035d420, gt::avatar::SurfaceKeyForToken)
GB_HOOK(0x14035d480, gt::avatar::SurfacePropertyFor)
GB_HOOK(0x14035d930, gt::avatar::MakeCallbackPair)
GB_HOOK(0x14035dab0, gt::avatar::FunctionAssign)
GB_HOOK(0x14035db60, gt::avatar::RenderObjectTokenFor)
GB_HOOK(0x14035e190, gt::avatar::BuildCallbackBundle8)
GB_HOOK(0x14035e6a0, gt::avatar::BuildCallbackBundle13)
GB_HOOK(0x14035edf0, gt::world::InstallSurfaceCallbacks)
GB_HOOK(0x14035fbc0, gt::world::SurfaceOwnerResource)
GB_HOOK(0x14035fc30, gt::world::SurfaceDescriptorInit)
GB_HOOK(0x14035fef0, gt::world::TileRenderDataCopy)
GB_HOOK(0x1403602d0, gt::world::TileRenderDataDestroy)
GB_HOOK(0x140360370, gt::world::CallbackBundle8MoveAssign)
GB_HOOK(0x140360740, gt::world::SilkwormTexture)
GB_HOOK(0x140360940, gt::world::FunctionAssignRet)
GB_HOOK(0x1403609f0, gt::world::BuildSurfaceDescriptor)
GB_HOOK(0x140361330, gt::world::Vector8Assign)
