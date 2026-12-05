// Batch gt-0456 (index 455): gt-app functions at 0x14078e200..0x140791f87.
//
// Avatar network-construction / clothing-owner helpers: std::function
// invokers and a manager of gt::AvatarClothingOwner lambdas (typeinfo
// "gt::AvatarClothingOwner::UpdateFromActor(gt::AvatarRenderHandoffContext&)
// ::{lambda()#1}"), bounded-RNG helpers ("Malformed RNG provider"),
// NetAvatar construction field accessors (raw byte record of 0x1500 bytes
// with an optional redirect pointer at +0x1200), std::map emplace-hint
// instantiations, the clothing render-effect owner refresh and the adventure
// tile selection helpers.
//
// Translated from out/cache/text.dis and the ida-full Hex-Rays output.  All
// Hex-Rays JUMPOUTs are noreturn throw helpers followed by their landing pads;
// landing pads (exception-object release, std::function destruction, local
// std::string disposal, unique_ptr<emitter> deletion, local map erase) are
// reproduced with RAII in the same order.  Game objects are reached through
// GB_FIELD with observed offsets (no owning header exists yet).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_455_types.hpp"

using gt::avatar::b455::FnManager;
using gt::avatar::b455::RbNodeBase;
using gt::avatar::b455::RbTree;
using gt::avatar::b455::StdFunctionRep;
using gt::avatar::b455::StdStringRep;

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* ex);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);  // __cxa_throw
void sub_140ac6080(void* self, const char* msg);                  // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                                   // ~invalid_argument
void sub_140aa9330(void* self, const char* msg);                  // std::out_of_range(const char*)
void sub_140aa9490(void* self);                                   // ~out_of_range
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);            // std::__throw_out_of_range_fmt
[[noreturn]] void sub_140b99a30(const char* what);                // std::__throw_length_error
void* sub_140aec1b0(void* node);                                  // _Rb_tree_decrement
void* sub_140aec260(void* node);                                  // _Rb_tree_increment
void sub_140aecde0(bool left, void* node, void* parent, void* header);  // _Rb_tree_insert_and_rebalance
void sub_140acf650(void* str);                                    // string::_M_dispose
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t n1, const char* s,
                    std::uint64_t n2);                            // string::_M_replace
void sub_140239b00(void* dst, const void* src);                   // std::function copy constructor

// game
std::uint32_t sub_1407ca770(void* rec, std::uint32_t off);                       // raw u32 field read (bounds 0x11fc)
std::uint64_t sub_1407ca810(void* rec, std::uint32_t off, std::uint32_t value);  // raw u32 field write
std::uint32_t sub_1407a7e70(void* emitter, std::uint32_t off);                   // emitter u32 field read
void sub_1407ab180(void* owner, std::uint32_t id);
void sub_1407a7ee0(void* emitter, std::uint32_t off, std::uint32_t value);
void sub_140b72b20(void* emitter);  // unique_ptr<emitter> deleter (dtor + delete 0x170)
void sub_14077bdc0(void* ctx, std::int32_t kind, float a, float b, float c, std::int32_t z0,
                   std::int32_t z1, std::int32_t z2, void* p8, void* fn, void* p10);
void sub_140799140(void* actor, void* arg);
void sub_140820f50(void* actor, void* request);
void sub_1400949b0(void* root);  // _Rb_tree<...>::_M_erase (0x30-byte nodes)
void sub_1402822b0(void* out_pair, void* tree, void* hint, std::uint32_t key);  // _M_get_insert_hint_unique_pos

// this batch (called through the original entries)
std::uint32_t sub_14078e200(void* closure);
void sub_14078e250(void* closure, const std::uint32_t* value);
void sub_14078e130();  // invoker, address only
void sub_14078e180();  // invoker, address only
void* sub_14078e9a0(void* tree, void* hint, void* key_tuple);
void* sub_14078eee0(void* tree, void* hint, std::uint32_t key, void** value);
std::uint32_t sub_14078f4f0(void* out, void* rec);
std::uint64_t sub_14078fab0(void* in, void* rec);
std::uint32_t sub_14078ffa0(void* out, void* rec);
std::uint32_t sub_140790240(void* out, void* rec);
std::uint64_t sub_140790b10(void* in, void* rec);
void* sub_140790f70(void* self);
std::uint32_t sub_1407907d0(void* self);
void sub_140791bd0(void* self, std::uint32_t kind, std::int32_t value);
}

namespace gt::avatar {
namespace {

// ---------------------------------------------------------------- helpers

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

[[noreturn]] void ThrowInvalidArgument(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140ac6080(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

[[noreturn]] void ThrowOutOfRange(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140aa9330(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
}

// Destroys a local std::function (manager op 3) on every exit.
struct FnGuard {
    StdFunctionRep* f;
    ~FnGuard() {
        if (f->manager != nullptr)
            reinterpret_cast<FnManager>(f->manager)(f, f, 3);
    }
};

// Disposes a local std::string on unwind (original landing pads call _M_dispose).
struct StrGuard {
    StdStringRep* s;
    ~StrGuard() {
        if (s != nullptr) sub_140acf650(s);
    }
};

inline void StrInitEmpty(StdStringRep* s) {
    s->ptr = s->buf;
    s->buf[0] = 0;
    s->size = 0;
}

inline void StrDisposeInline(StdStringRep* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->capacity + 1);
}

// Unaligned scalar access.
template <class T>
inline T Ld(const void* p) {
    T v;
    std::memcpy(&v, p, sizeof(T));
    return v;
}
template <class T>
inline void St(void* p, T v) {
    std::memcpy(p, &v, sizeof(T));
}

// NetAvatar raw record: an optional redirect pointer at +0x1200 replaces the
// inline 0x1200-byte storage.
inline char* Raw(void* rec) {
    char* r = GB_FIELD(char*, rec, 0x1200);
    return r != nullptr ? r : static_cast<char*>(rec);
}

inline std::uint32_t LoadU32Bytes(const char* p, std::uint32_t off) {
    const auto* b = reinterpret_cast<const std::uint8_t*>(p) + off;
    return static_cast<std::uint32_t>(b[0]) | (static_cast<std::uint32_t>(b[2]) << 16) |
           (static_cast<std::uint32_t>(b[1]) << 8) | (static_cast<std::uint32_t>(b[3]) << 24);
}

// Byte-wise little-endian store, the redirect re-resolved before every byte.
inline void StoreU32Bytes(void* rec, std::uint32_t off, std::uint32_t v) {
    Raw(rec)[off] = static_cast<char>(v);
    Raw(rec)[off + 1] = static_cast<char>(v >> 8);
    Raw(rec)[off + 2] = static_cast<char>(v >> 16);
    Raw(rec)[off + 3] = static_cast<char>(v >> 24);
}

// std::function move-assignment from a lambda capturing `cap` (one pointer):
// swap with a temporary, then destroy the temporary's old target.
inline void AssignLambda(char* fn_ptr, void* cap, void* manager, void* invoker) {
    auto* fn = reinterpret_cast<StdFunctionRep*>(fn_ptr);
    StdFunctionRep tmp;
    tmp.storage[0] = fn->storage[0];
    tmp.storage[1] = fn->storage[1];
    fn->storage[0] = cap;
    fn->storage[1] = nullptr;
    tmp.manager = fn->manager;
    tmp.invoker = fn->invoker;
    fn->manager = manager;
    fn->invoker = invoker;
    if (tmp.manager != nullptr) reinterpret_cast<FnManager>(tmp.manager)(&tmp, &tmp, 3);
}

// std::vector<T*>::size()/sizeof(T)==248 for the adventure tile vector.
inline std::uint64_t TileCount(const char* owner) {
    const char* b = GB_FIELD(const char*, owner, 0x68);
    const char* e = GB_FIELD(const char*, owner, 0x70);
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(e - b) >> 3) * 0xef7bdef7bdef7bdfull;
}

// ---- _Rb_tree insert-position helpers (inlined libstdc++ algorithm) ----

struct InsertPos {
    RbNodeBase* x;
    RbNodeBase* p;
};

template <class KeyLess, class NodeLess>
InsertPos GetInsertUniquePos(RbTree* t, KeyLess key_less, NodeLess node_less) {
    RbNodeBase* x = t->header.parent;
    RbNodeBase* y = &t->header;
    bool comp = true;
    while (x != nullptr) {
        y = x;
        comp = key_less(x);
        x = comp ? x->left : x->right;
    }
    RbNodeBase* j = y;
    if (comp) {
        if (j == t->header.left) return {x, y};
        j = static_cast<RbNodeBase*>(sub_140aec1b0(j));
    }
    if (node_less(j)) return {x, y};
    return {j, nullptr};
}

template <class KeyLess, class NodeLess>
InsertPos GetInsertHintUniquePos(RbTree* t, RbNodeBase* pos, KeyLess key_less, NodeLess node_less) {
    RbNodeBase* header = &t->header;
    if (pos == header) {
        if (t->count > 0 && node_less(t->header.right)) return {nullptr, t->header.right};
        return GetInsertUniquePos(t, key_less, node_less);
    }
    if (key_less(pos)) {
        if (pos == t->header.left) return {t->header.left, t->header.left};
        auto* before = static_cast<RbNodeBase*>(sub_140aec1b0(pos));
        if (node_less(before)) {
            if (before->right == nullptr) return {nullptr, before};
            return {pos, pos};
        }
        return GetInsertUniquePos(t, key_less, node_less);
    }
    if (node_less(pos)) {
        if (pos == t->header.right) return {nullptr, t->header.right};
        auto* after = static_cast<RbNodeBase*>(sub_140aec260(pos));
        if (key_less(after)) {
            if (pos->right == nullptr) return {nullptr, pos};
            return {after, after};
        }
        return GetInsertUniquePos(t, key_less, node_less);
    }
    return {pos, nullptr};
}

// unique_ptr<emitter> deleter as inlined into 0x14078eee0 (noexcept: a throw
// from the callees ends in __cxa_call_terminate like the original).
void DestroyEmitterViaGetter(char* e) noexcept {
    if (GB_FIELD(void*, e, 0x168) != nullptr) {
        std::uint32_t id = sub_1407a7e70(e, 0xa4);
        if (id != 0) {
            sub_1407ab180(GB_FIELD(void*, e, 0x168), id);
            sub_1407a7ee0(e, 0xa4, 0);
        }
    }
    sub_140af1ff0(e, 0x170);
}

// Same deleter as inlined into 0x140790470 (field read inlined).
void DestroyEmitterInline(char* e) noexcept {
    void* owner = GB_FIELD(void*, e, 0x168);
    if (owner != nullptr) {
        char* r = GB_FIELD(char*, e, 0x160);
        if (r == nullptr) r = e;
        std::uint32_t id = GB_FIELD(std::uint32_t, r, 0xa4);
        if (id != 0) {
            sub_1407ab180(owner, id);
            sub_1407a7ee0(e, 0xa4, 0);
        }
    }
    sub_140af1ff0(e, 0x170);
}

// unique_ptr<emitter> held across throwing calls; unwinds through the
// original out-of-line deleter.
struct EmitterGuard {
    void* p;
    ~EmitterGuard() {
        if (p != nullptr) sub_140b72b20(p);
    }
};

}  // namespace

// ------------------------------------------------------------ functions

// 0x14078e200: std::function<uint32()> invoker - u32 at raw +0x1150 of the
// owner's NetAvatar record (+0x1470).
std::uint32_t RawField1150Get(void** closure) {
    char* owner = static_cast<char*>(*closure);
    char* rec = GB_FIELD(char*, owner, 0x1470);
    return LoadU32Bytes(Raw(rec), 0x1150);
}

// 0x14078e250: std::function<void(uint32)> invoker - cache at +0x1548 and
// write raw +0x1150 bytewise.
void RawField1150Set(void** closure, const std::uint32_t* value) {
    std::uint32_t v = *value;
    char* owner = static_cast<char*>(*closure);
    GB_FIELD(std::uint32_t, owner, 0x1548) = v;
    char* rec = GB_FIELD(char*, owner, 0x1470);
    StoreU32Bytes(rec, 0x1150, v);
}

// 0x14078e2c0: invoker of a lambda capturing a std::function<int()> RNG by
// reference: rng() % n, 0 for n == 0.
std::int32_t RngModInvoker(void** closure, const std::uint32_t* n_ptr) {
    std::int32_t n = static_cast<std::int32_t>(*n_ptr);
    if (n == 0) return 0;
    auto* rng = static_cast<StdFunctionRep*>(*closure);
    if (rng->manager == nullptr) sub_140b99cb0();
    std::int32_t v = reinterpret_cast<std::int32_t (*)(void*)>(rng->invoker)(rng);
    if (n == -1 && v == static_cast<std::int32_t>(0x80000000u))
        ThrowInvalidArgument(GB_GP(const char, 0x140cac800));  // "Malformed RNG provider"
    return v % n;
}

// 0x14078e360: uniform integer in [lo, hi) from a std::function<int()> RNG;
// lo when the range is empty.
std::int32_t RngRange(std::int32_t lo, std::int32_t hi, StdFunctionRep* rng) {
    if (lo == hi) return lo;
    std::int32_t span = static_cast<std::int32_t>(static_cast<std::uint32_t>(hi) - static_cast<std::uint32_t>(lo));
    if (rng->manager == nullptr) sub_140b99cb0();
    std::int32_t v = reinterpret_cast<std::int32_t (*)(void*)>(rng->invoker)(rng);
    if (span == -1 && v == static_cast<std::int32_t>(0x80000000u))
        ThrowInvalidArgument(GB_GP(const char, 0x140cac800));  // "Malformed RNG provider"
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(v % span) + static_cast<std::uint32_t>(lo));
}

// 0x14078e400: deleting destructor of a 0xf8-byte object with trivial dtor.
void DeleteObjF8(void* p) { sub_140af1ff0(p, 0xf8); }

// 0x14078e410: destroys the std::strings at +0x40 and +0x18.
void DestroyTwoStrings(char* self) {
    auto* s1 = reinterpret_cast<StdStringRep*>(self + 0x40);
    if (s1->ptr != s1->buf) sub_140af1ff0(s1->ptr, s1->capacity + 1);
    auto* s0 = reinterpret_cast<StdStringRep*>(self + 0x18);
    if (s0->ptr != s0->buf) sub_140af1ff0(s0->ptr, s0->capacity + 1);
}

// 0x14078e460: deleting destructor of a second 0xf8-byte type.
void DeleteObjF8b(void* p) { sub_140af1ff0(p, 0xf8); }

// 0x14078e470: std::function manager of
// AvatarClothingOwner::UpdateFromActor(AvatarRenderHandoffContext&)::{lambda()#1}
// (heap-stored, 0x28 bytes: one qword capture + a std::function).
bool UpdateFromActorLambdaManager(void** dst, void* const* src, std::int32_t op) {
    switch (op) {
        case 0:
            *dst = GB_GP(char, 0x140cad648);  // &typeid(lambda)
            break;
        case 1:
            *dst = *src;
            break;
        case 2: {
            char* from = static_cast<char*>(*src);
            char* copy = static_cast<char*>(sub_140af2030(0x28));
            struct DelGuard {
                void* p;
                ~DelGuard() {
                    if (p != nullptr) sub_140af1ff0(p, 0x28);
                }
            } g{copy};
            GB_FIELD(std::uint64_t, copy, 0) = GB_FIELD(std::uint64_t, from, 0);
            sub_140239b00(copy + 8, from + 8);
            g.p = nullptr;
            *dst = copy;
            break;
        }
        case 3: {
            char* p = static_cast<char*>(*dst);
            if (p != nullptr) {
                void* mgr = GB_FIELD(void*, p, 0x18);
                if (mgr != nullptr) reinterpret_cast<FnManager>(mgr)(p + 8, p + 8, 3);
                sub_140af1ff0(p, 0x28);
            }
            break;
        }
        default:
            break;
    }
    return false;
}

// 0x14078e550: invoker - std::array<uint8, 0x1500>::at(i) = v.
void RawByteSet(void*** closure, const std::uint32_t* index, const std::uint8_t* value) {
    std::uint64_t i = *index;
    std::uint8_t v = *value;
    char* data = static_cast<char*>(**closure);
    if (i > 0x14ff) sub_140b99ad0(GB_GP(const char, 0x140cac818), i, static_cast<std::uint64_t>(0x1500));
    data[i] = static_cast<char>(v);
}

// 0x14078e590: invoker - std::array<uint8, 0x1500>::at(i).
std::uint32_t RawByteGet(void*** closure, const std::uint32_t* index) {
    char* data = static_cast<char*>(**closure);
    std::uint64_t i = *index;
    if (i > 0x14ff) sub_140b99ad0(GB_GP(const char, 0x140cac818), i, static_cast<std::uint64_t>(0x1500));
    return static_cast<std::uint8_t>(data[i]);
}

// 0x14078e5d0: invoker - u32 NetAvatar construction field.
std::uint32_t ConstructionFieldGetInvoker(void*** closure, const std::uint32_t* index) {
    std::uint32_t i = *index;
    char* data = static_cast<char*>(**closure);
    if (i > 0x14fc) ThrowOutOfRange(GB_GP(const char, 0x140cac84c));  // "NetAvatar construction field"
    return Ld<std::uint32_t>(data + i);
}

// 0x14078e640: lambda(float a, float b) capturing {owner, const float*}:
// emits event 0x22 through the owner's std::function hooks (+0x128 context
// provider, +0x148 emitter) or the built-in emitter sub_14077bdc0.
void EmitEvent22(void** closure, float a, float b) {
    char* obj = static_cast<char*>(closure[0]);
    void* ctx;
    if (GB_FIELD(void*, obj, 0x138) != nullptr) {
        ctx = reinterpret_cast<void* (*)(void*)>(GB_FIELD(void*, obj, 0x140))(obj + 0x128);
        obj = static_cast<char*>(closure[0]);
    } else {
        ctx = GB_FIELD(void*, obj, 0x18);
    }
    const float* pf = static_cast<const float*>(closure[1]);
    if (GB_FIELD(void*, obj, 0x158) != nullptr) {
        std::int32_t kind = 0x22;
        float fa = a;
        float fb = *pf;
        float fc = b;
        std::int32_t z0 = 0;
        std::int32_t z1 = 0;
        std::int32_t z2 = 0;
        reinterpret_cast<void (*)(void*, void*, std::int32_t*, float*, float*, float*, std::int32_t*,
                                  std::int32_t*, std::int32_t*)>(GB_FIELD(void*, obj, 0x160))(
            obj + 0x148, ctx, &kind, &fa, &fb, &fc, &z0, &z1, &z2);
        return;
    }
    StdFunctionRep tmp{};
    FnGuard g{&tmp};
    sub_14077bdc0(ctx, 0x22, a, *pf, b, 0, 0, 0, obj + 0x20, &tmp, nullptr);
}

// 0x14078e820: rng() % n with the RNG std::function passed by pointer.
std::int32_t RngMod(std::uint32_t n_in, StdFunctionRep* rng) {
    std::int32_t n = static_cast<std::int32_t>(n_in);
    if (n == 0) return 0;
    if (rng->manager == nullptr) sub_140b99cb0();
    std::int32_t v = reinterpret_cast<std::int32_t (*)(void*)>(rng->invoker)(rng);
    if (n == -1 && v == static_cast<std::int32_t>(0x80000000u))
        ThrowInvalidArgument(GB_GP(const char, 0x140cac800));  // "Malformed RNG provider"
    return v % n;
}

// 0x14078e8c0: binds the raw +0x1150 getter/setter lambdas (capturing `cap`)
// into the std::function pair at target+0x08 / target+0x28.
void BindRawField1150Accessors(void* cap, char* target) {
    AssignLambda(target + 0x08, cap, GB_G(void*, 0x140cad728), reinterpret_cast<void*>(&sub_14078e200));
    AssignLambda(target + 0x28, cap, GB_G(void*, 0x140cad730), reinterpret_cast<void*>(&sub_14078e250));
}

// 0x14078e9a0: std::map<std::pair<uint32,uint32>, uint64>::_M_emplace_hint_unique
// (piecewise_construct, forward_as_tuple(key&&), tuple<>).
void* PairMapEmplaceHint(RbTree* t, RbNodeBase* hint, std::uint64_t** key_tuple) {
    char* node = static_cast<char*>(sub_140af2030(0x30));
    GB_FIELD(std::uint64_t, node, 0x28) = 0;
    GB_FIELD(std::uint64_t, node, 0x20) = **key_tuple;
    const std::uint32_t k0 = GB_FIELD(std::uint32_t, node, 0x20);
    const std::uint32_t k1 = GB_FIELD(std::uint32_t, node, 0x24);
    auto key_less = [&](RbNodeBase* n) {
        std::uint32_t n0 = GB_FIELD(std::uint32_t, n, 0x20);
        return k0 < n0 || (k0 == n0 && k1 < GB_FIELD(std::uint32_t, n, 0x24));
    };
    auto node_less = [&](RbNodeBase* n) {
        std::uint32_t n0 = GB_FIELD(std::uint32_t, n, 0x20);
        return n0 < k0 || (n0 == k0 && GB_FIELD(std::uint32_t, n, 0x24) < k1);
    };
    InsertPos r = GetInsertHintUniquePos(t, hint, key_less, node_less);
    if (r.p != nullptr) {
        bool left = r.x != nullptr || r.p == &t->header || key_less(r.p);
        sub_140aecde0(left, node, r.p, &t->header);
        ++t->count;
        return node;
    }
    sub_140af1ff0(node, 0x30);
    return r.x;
}

// 0x14078edf0: copies every entry of the map at self+0x1598 (u32 -> u64)
// into dst's pair map (+0x30) keyed by {self+0x15c8, key}.
void CopyEmitterIdsToPairMap(char* self, char* dst) {
    auto* src_header = reinterpret_cast<RbNodeBase*>(self + 0x15a0);
    auto* it = GB_FIELD(RbNodeBase*, self, 0x15b0);
    if (src_header == it) return;
    auto* header = reinterpret_cast<RbNodeBase*>(dst + 0x38);
    do {
        std::uint32_t k0 = GB_FIELD(std::uint32_t, self, 0x15c8);
        std::uint32_t k1 = GB_FIELD(std::uint32_t, it, 0x20);
        std::uint64_t value = GB_FIELD(std::uint64_t, it, 0x28);
        std::uint32_t key[2] = {k0, k1};
        RbNodeBase* y = header;
        RbNodeBase* x = GB_FIELD(RbNodeBase*, dst, 0x40);
        while (x != nullptr) {
            std::uint32_t n0 = GB_FIELD(std::uint32_t, x, 0x20);
            if (n0 < k0 || (k0 == n0 && GB_FIELD(std::uint32_t, x, 0x24) < k1)) {
                x = x->right;
            } else {
                y = x;
                x = x->left;
            }
        }
        if (header == y || k0 < GB_FIELD(std::uint32_t, y, 0x20) ||
            (k0 == GB_FIELD(std::uint32_t, y, 0x20) && k1 < GB_FIELD(std::uint32_t, y, 0x24))) {
            std::uint64_t* kp = reinterpret_cast<std::uint64_t*>(key);
            y = static_cast<RbNodeBase*>(sub_14078e9a0(dst + 0x30, y, &kp));
        }
        GB_FIELD(std::uint64_t, y, 0x28) = value;
        it = static_cast<RbNodeBase*>(sub_140aec260(it));
    } while (src_header != it);
}

// 0x14078eee0: std::map<uint32, unique_ptr<Emitter>>::_M_emplace_hint_unique
// (key, unique_ptr&&).
void* EmitterMapEmplaceHint(RbTree* t, RbNodeBase* hint, std::uint32_t key, void** value) {
    char* node = static_cast<char*>(sub_140af2030(0x30));
    GB_FIELD(std::uint32_t, node, 0x20) = key;
    void* v = *value;
    *value = nullptr;
    GB_FIELD(void*, node, 0x28) = v;
    auto key_less = [&](RbNodeBase* n) { return key < GB_FIELD(std::uint32_t, n, 0x20); };
    auto node_less = [&](RbNodeBase* n) { return GB_FIELD(std::uint32_t, n, 0x20) < key; };
    InsertPos r = GetInsertHintUniquePos(t, hint, key_less, node_less);
    if (r.p != nullptr) {
        bool left = r.x != nullptr || r.p == &t->header || key_less(r.p);
        sub_140aecde0(left, node, r.p, &t->header);
        ++t->count;
        return node;
    }
    char* e = GB_FIELD(char*, node, 0x28);
    if (e != nullptr) DestroyEmitterViaGetter(e);
    sub_140af1ff0(node, 0x30);
    return r.x;
}

// 0x14078f240: u32 NetAvatar construction field (bounds 0x14fc).
std::uint32_t ConstructionFieldGet(char* data, std::uint32_t off) {
    if (off > 0x14fc) ThrowOutOfRange(GB_GP(const char, 0x140cac84c));  // "NetAvatar construction field"
    return Ld<std::uint32_t>(data + off);
}

// 0x14078f2a0: u32 character raw field (bounds 0x1fc, redirect at +0x200).
std::uint32_t CharacterRawFieldGet(char* rec, std::uint32_t off) {
    if (off > 0x1fc) ThrowOutOfRange(GB_GP(const char, 0x140cac869));  // "character raw field"
    char* p = GB_FIELD(char*, rec, 0x200);
    if (p == nullptr) p = rec;
    return Ld<std::uint32_t>(p + off);
}

// 0x14078f310: bytewise u32 NetAvatar construction field store; returns v >> 24.
std::uint32_t ConstructionFieldSet(char* data, std::uint32_t off, std::uint32_t v) {
    if (off > 0x14fc) ThrowOutOfRange(GB_GP(const char, 0x140cac84c));  // "NetAvatar construction field"
    data[off] = static_cast<char>(v);
    data[off + 1] = static_cast<char>(v >> 8);
    data[off + 2] = static_cast<char>(v >> 16);
    data[off + 3] = static_cast<char>(v >> 24);
    return v >> 24;
}

// 0x14078f390: initialises a NetBase component from its SDK owner (`cfg`:
// ids at +0/+4/+8, std::function init at +0x10, std::function phase
// callback(char&, out) at +0x30).
std::uint32_t NetBaseComponentInit(char* out, char* cfg) {
    if (GB_FIELD(void*, cfg, 0x20) == nullptr)
        ThrowInvalidArgument(GB_GP(const char, 0x140cac880));  // "NetBase SDK component owner unavailable"
    std::int32_t id0 = GB_FIELD(std::int32_t, cfg, 0);
    St<std::uint64_t>(out + 0x14, 0);
    St<std::uint64_t>(out + 0x1c, 0);
    GB_FIELD(std::int32_t, out, 0) = id0;
    std::memset(out + 4, 0, 16);
    GB_FIELD(std::int32_t, out, 0x24) = GB_FIELD(std::int32_t, cfg, 8);
    if (GB_FIELD(void*, cfg, 0x40) != nullptr) {
        char phase = 0x45;  // 'E'
        reinterpret_cast<void (*)(void*, char*, void*)>(GB_FIELD(void*, cfg, 0x48))(cfg + 0x30, &phase, out);
    }
    if (GB_FIELD(void*, cfg, 0x20) == nullptr) sub_140b99cb0();
    reinterpret_cast<void (*)(void*, void*)>(GB_FIELD(void*, cfg, 0x28))(cfg + 0x10, out);
    GB_FIELD(std::uint8_t, out, 0x2c) = 0;
    GB_FIELD(std::int32_t, out, 0x28) = -1;
    std::memset(out + 4, 0, 16);
    if (GB_FIELD(void*, cfg, 0x40) != nullptr) {
        char phase = 0x4c;  // 'L'
        reinterpret_cast<void (*)(void*, char*, void*)>(GB_FIELD(void*, cfg, 0x48))(cfg + 0x30, &phase, out);
    }
    sub_140acf670(out + 0x2890, 0, GB_FIELD(std::uint64_t, out, 0x2898), GB_GP(const char, 0x140cac8a8), 0);
    GB_FIELD(std::int32_t, out, 0x24) = GB_FIELD(std::int32_t, cfg, 8);
    std::int32_t id1 = GB_FIELD(std::int32_t, cfg, 4);
    St<std::uint64_t>(out + 0x7c, 0);
    GB_FIELD(std::int32_t, out, 0) = id1;
    St<std::uint64_t>(out + 0x0c, 0x4248000042480000ull);
    St<std::uint64_t>(out + 0x1c, 0x4219d89e40f26c9bull);
    GB_FIELD(std::uint16_t, out, 0x84) = 1;
    GB_FIELD(std::uint64_t, out, 0x88) = 0;
    return 1;
}

// 0x14078f4f0: reads the avatar appearance block from the NetAvatar record.
std::uint32_t AppearanceRead(char* out, char* rec) {
    const char* src = Raw(rec);
    for (int i = 0; i < 8; ++i) St<std::uint16_t>(out + 8 + 2 * i, Ld<std::uint16_t>(src + 2 * i));
    St<std::uint16_t>(out + 0x18, Ld<std::uint16_t>(src + 0x10));
    GB_FIELD(std::uint32_t, out, 0x1c) = sub_1407ca770(rec, 0x1168);
    GB_FIELD(std::uint32_t, out, 0x20) = sub_1407ca770(rec, 0x116c);
    GB_FIELD(std::uint32_t, out, 0x30) = sub_1407ca770(rec, 0xddc);
    GB_FIELD(std::uint32_t, out, 0x34) = sub_1407ca770(rec, 0xde0);
    GB_FIELD(std::uint32_t, out, 0x40) = sub_1407ca770(rec, 0xdec);
    GB_FIELD(std::uint32_t, out, 0x38) = sub_1407ca770(rec, 0xdf0);
    GB_FIELD(std::uint32_t, out, 0x44) = sub_1407ca770(rec, 0xdf4);
    GB_FIELD(std::uint32_t, out, 0x3c) = sub_1407ca770(rec, 0xdf8);
    GB_FIELD(std::uint32_t, out, 0x24) = sub_1407ca770(rec, 0xe28);
    GB_FIELD(std::uint32_t, out, 0x28) = sub_1407ca770(rec, 0xe84);
    GB_FIELD(std::uint32_t, out, 0x2c) = sub_1407ca770(rec, 0xe88);
    GB_FIELD(std::uint32_t, out, 0x48) = sub_1407ca770(rec, 0xeb8);
    GB_FIELD(std::uint32_t, out, 0x4c) = sub_1407ca770(rec, 0xebc);
    GB_FIELD(std::uint8_t, out, 0x50) = Raw(rec)[0xe11] != 0;
    GB_FIELD(std::uint32_t, out, 0x54) = sub_1407ca770(rec, 0xe64);
    GB_FIELD(std::uint8_t, out, 0x58) = Raw(rec)[0xe7c];
    GB_FIELD(std::uint32_t, out, 0x5c) = sub_1407ca770(rec, 0xe44);
    GB_FIELD(std::uint32_t, out, 0x60) = sub_1407ca770(rec, 0xe48);
    GB_FIELD(std::uint32_t, out, 0x64) = sub_1407ca770(rec, 0xe4c);
    GB_FIELD(std::uint32_t, out, 0x68) = sub_1407ca770(rec, 0xe50);
    GB_FIELD(std::uint32_t, out, 0x6c) = sub_1407ca770(rec, 0xe54);
    GB_FIELD(std::uint32_t, out, 0x70) = sub_1407ca770(rec, 0xe58);
    GB_FIELD(std::uint8_t, out, 0x74) = Raw(rec)[0xe24];
    GB_FIELD(std::uint8_t, out, 0x75) = Raw(rec)[0xe60];
    GB_FIELD(std::uint8_t, out, 0x76) = Raw(rec)[0xe38];
    GB_FIELD(std::uint8_t, out, 0x77) = Raw(rec)[0xe61];
    GB_FIELD(std::uint8_t, out, 0x88) = Raw(rec)[0xe62];
    GB_FIELD(std::uint32_t, out, 0x78) = sub_1407ca770(rec, 0xe2c);
    GB_FIELD(std::uint32_t, out, 0x7c) = sub_1407ca770(rec, 0xe68);
    GB_FIELD(std::uint32_t, out, 0x80) = sub_1407ca770(rec, 0xe3c);
    GB_FIELD(std::uint32_t, out, 0x84) = sub_1407ca770(rec, 0xe40);
    GB_FIELD(std::uint32_t, out, 0x8c) = sub_1407ca770(rec, 0x1124);
    GB_FIELD(std::uint8_t, out, 0x90) = Raw(rec)[0x1128];
    GB_FIELD(std::uint32_t, out, 0x94) = sub_1407ca770(rec, 0xe00);
    GB_FIELD(std::uint32_t, out, 0x9c) = sub_1407ca770(rec, 0xe30);
    GB_FIELD(std::uint32_t, out, 0xa0) = sub_1407ca770(rec, 0xe34);
    GB_FIELD(std::uint32_t, out, 0xa4) = sub_1407ca770(rec, 0xe90);
    GB_FIELD(std::uint32_t, out, 0xa8) = sub_1407ca770(rec, 0xe94);
    GB_FIELD(std::uint32_t, out, 0xac) = sub_1407ca770(rec, 0xec0);
    GB_FIELD(std::uint32_t, out, 0xb0) = sub_1407ca770(rec, 0xec4);
    GB_FIELD(std::uint32_t, out, 0xb4) = sub_1407ca770(rec, 0xec8);
    std::uint32_t last = sub_1407ca770(rec, 0xecc);
    bool is6 = GB_FIELD(std::uint8_t, out, 0x74) == 6;
    GB_FIELD(std::uint32_t, out, 0xb8) = last;
    GB_FIELD(std::uint8_t, out, 0x98) = is6;
    return last;
}

// 0x14078fab0: writes the appearance block back into the NetAvatar record.
std::uint64_t AppearanceWrite(char* in, char* rec) {
    for (int i = 0; i < 18; ++i) Raw(rec)[i] = in[8 + i];
    sub_1407ca810(rec, 0x1168, GB_FIELD(std::uint32_t, in, 0x1c));
    sub_1407ca810(rec, 0x116c, GB_FIELD(std::uint32_t, in, 0x20));
    sub_1407ca810(rec, 0xddc, GB_FIELD(std::uint32_t, in, 0x30));
    sub_1407ca810(rec, 0xde0, GB_FIELD(std::uint32_t, in, 0x34));
    sub_1407ca810(rec, 0xdec, GB_FIELD(std::uint32_t, in, 0x40));
    sub_1407ca810(rec, 0xdf0, GB_FIELD(std::uint32_t, in, 0x38));
    sub_1407ca810(rec, 0xdf4, GB_FIELD(std::uint32_t, in, 0x44));
    sub_1407ca810(rec, 0xdf8, GB_FIELD(std::uint32_t, in, 0x3c));
    sub_1407ca810(rec, 0xe28, GB_FIELD(std::uint32_t, in, 0x24));
    sub_1407ca810(rec, 0xe84, GB_FIELD(std::uint32_t, in, 0x28));
    sub_1407ca810(rec, 0xe88, GB_FIELD(std::uint32_t, in, 0x2c));
    sub_1407ca810(rec, 0xeb8, GB_FIELD(std::uint32_t, in, 0x48));
    sub_1407ca810(rec, 0xebc, GB_FIELD(std::uint32_t, in, 0x4c));
    {
        char* r = Raw(rec);
        std::uint8_t v = GB_FIELD(std::uint8_t, in, 0x50);
        if (v != static_cast<std::uint8_t>(r[0xe11] != 0)) r[0xe11] = static_cast<char>(v);
    }
    sub_1407ca810(rec, 0xe64, GB_FIELD(std::uint32_t, in, 0x54));
    Raw(rec)[0xe7c] = in[0x58];
    sub_1407ca810(rec, 0xe44, GB_FIELD(std::uint32_t, in, 0x5c));
    sub_1407ca810(rec, 0xe48, GB_FIELD(std::uint32_t, in, 0x60));
    sub_1407ca810(rec, 0xe4c, GB_FIELD(std::uint32_t, in, 0x64));
    sub_1407ca810(rec, 0xe50, GB_FIELD(std::uint32_t, in, 0x68));
    sub_1407ca810(rec, 0xe54, GB_FIELD(std::uint32_t, in, 0x6c));
    sub_1407ca810(rec, 0xe58, GB_FIELD(std::uint32_t, in, 0x70));
    Raw(rec)[0xe24] = in[0x74];
    Raw(rec)[0xe60] = in[0x75];
    Raw(rec)[0xe38] = in[0x76];
    Raw(rec)[0xe61] = in[0x77];
    Raw(rec)[0xe62] = in[0x88];
    sub_1407ca810(rec, 0xe2c, GB_FIELD(std::uint32_t, in, 0x78));
    sub_1407ca810(rec, 0xe68, GB_FIELD(std::uint32_t, in, 0x7c));
    sub_1407ca810(rec, 0xe3c, GB_FIELD(std::uint32_t, in, 0x80));
    sub_1407ca810(rec, 0xe40, GB_FIELD(std::uint32_t, in, 0x84));
    sub_1407ca810(rec, 0x1124, GB_FIELD(std::uint32_t, in, 0x8c));
    Raw(rec)[0x1128] = in[0x90];
    sub_1407ca810(rec, 0xe00, GB_FIELD(std::uint32_t, in, 0x94));
    sub_1407ca810(rec, 0xe30, GB_FIELD(std::uint32_t, in, 0x9c));
    sub_1407ca810(rec, 0xe34, GB_FIELD(std::uint32_t, in, 0xa0));
    sub_1407ca810(rec, 0xe90, GB_FIELD(std::uint32_t, in, 0xa4));
    sub_1407ca810(rec, 0xe94, GB_FIELD(std::uint32_t, in, 0xa8));
    sub_1407ca810(rec, 0xec0, GB_FIELD(std::uint32_t, in, 0xac));
    sub_1407ca810(rec, 0xec4, GB_FIELD(std::uint32_t, in, 0xb0));
    sub_1407ca810(rec, 0xec8, GB_FIELD(std::uint32_t, in, 0xb4));
    return sub_1407ca810(rec, 0xecc, GB_FIELD(std::uint32_t, in, 0xb8));
}

// 0x14078ffa0: extended appearance read (base block + avatar stats).
std::uint32_t AppearanceReadExtended(char* out, char* rec) {
    sub_14078f4f0(out, rec);
    GB_FIELD(std::uint32_t, out, 0xbc) = sub_1407ca770(rec, 0xdfc);
    GB_FIELD(std::uint32_t, out, 0xc0) = sub_1407ca770(rec, 0xe00);
    GB_FIELD(std::uint32_t, out, 0xc4) = sub_1407ca770(rec, 0xddc);
    GB_FIELD(std::uint32_t, out, 0xc8) = sub_1407ca770(rec, 0xde0);
    GB_FIELD(std::uint32_t, out, 0xcc) = sub_1407ca770(rec, 0xde4);
    GB_FIELD(std::uint32_t, out, 0xd0) = sub_1407ca770(rec, 0xde8);
    GB_FIELD(std::uint32_t, out, 0xd4) = sub_1407ca770(rec, 0xdd4);
    GB_FIELD(std::uint32_t, out, 0xd8) = sub_1407ca770(rec, 0x1150);
    GB_FIELD(std::uint32_t, out, 0xdc) = sub_1407ca770(rec, 0x111c);
    GB_FIELD(std::uint8_t, out, 0x120) = Raw(rec)[0xe0b];
    GB_FIELD(std::uint32_t, out, 0x124) = sub_1407ca770(rec, 0xdd0);
    GB_FIELD(std::uint32_t, out, 0x128) = sub_1407ca770(rec, 0xe3c);
    GB_FIELD(std::uint32_t, out, 0x12c) = sub_1407ca770(rec, 0xe40);
    GB_FIELD(std::uint32_t, out, 0x130) = sub_1407ca770(rec, 0x112c);
    GB_FIELD(std::uint32_t, out, 0x134) = sub_1407ca770(rec, 0x1134);
    GB_FIELD(std::uint8_t, out, 0x138) = Raw(rec)[0xe24];
    GB_FIELD(std::uint8_t, out, 0x139) = Raw(rec)[0xea1];
    GB_FIELD(std::uint8_t, out, 0x13a) = Raw(rec)[0xe10];
    GB_FIELD(std::uint8_t, out, 0x13b) = Raw(rec)[0xe0f];
    GB_FIELD(std::uint32_t, out, 0x13c) = sub_1407ca770(rec, 0xdec);
    GB_FIELD(std::uint32_t, out, 0x140) = sub_1407ca770(rec, 0xdf0);
    GB_FIELD(std::uint32_t, out, 0x144) = sub_1407ca770(rec, 0xdf4);
    GB_FIELD(std::uint32_t, out, 0x148) = sub_1407ca770(rec, 0xdf8);
    GB_FIELD(std::uint32_t, out, 0x14c) = sub_1407ca770(rec, 0xdc8);
    GB_FIELD(std::uint32_t, out, 0x150) = sub_1407ca770(rec, 0xdcc);
    GB_FIELD(std::uint32_t, out, 0x154) = sub_1407ca770(rec, 0xe84);
    GB_FIELD(std::uint32_t, out, 0x158) = sub_1407ca770(rec, 0xe88);
    GB_FIELD(std::uint32_t, out, 0x15c) = sub_1407ca770(rec, 0xe18);
    GB_FIELD(std::uint32_t, out, 0x160) = sub_1407ca770(rec, 0xe90);
    GB_FIELD(std::uint32_t, out, 0x164) = sub_1407ca770(rec, 0xe94);
    GB_FIELD(std::uint32_t, out, 0x168) = sub_1407ca770(rec, 0xeac);
    std::uint32_t last = sub_1407ca770(rec, 0xe58);
    GB_FIELD(std::uint32_t, out, 0x16c) = last;
    return last;
}

// 0x140790240: reads the character state block (+0x08..+0x57) from the record.
std::uint32_t CharacterStateRead(char* out, char* rec) {
    GB_FIELD(std::uint32_t, out, 0x08) = LoadU32Bytes(Raw(rec), 0xdc8);
    GB_FIELD(std::uint32_t, out, 0x0c) = sub_1407ca770(rec, 0xdcc);
    GB_FIELD(std::uint32_t, out, 0x10) = sub_1407ca770(rec, 0xdd0);
    GB_FIELD(std::uint32_t, out, 0x14) = sub_1407ca770(rec, 0xdd4);
    GB_FIELD(std::uint32_t, out, 0x18) = sub_1407ca770(rec, 0xdd8);
    GB_FIELD(std::uint32_t, out, 0x1c) = sub_1407ca770(rec, 0x1120);
    GB_FIELD(std::uint32_t, out, 0x20) = sub_1407ca770(rec, 0xee8);
    GB_FIELD(std::uint32_t, out, 0x24) = sub_1407ca770(rec, 0xe18);
    GB_FIELD(std::uint32_t, out, 0x28) = sub_1407ca770(rec, 0xe04);
    GB_FIELD(std::uint8_t, out, 0x2c) = Raw(rec)[0xee4];
    GB_FIELD(std::uint8_t, out, 0x2d) = Raw(rec)[0xe0a];
    GB_FIELD(std::uint8_t, out, 0x2e) = Raw(rec)[0xe10];
    GB_FIELD(std::uint8_t, out, 0x2f) = Raw(rec)[0xe0e];
    GB_FIELD(std::uint8_t, out, 0x30) = Raw(rec)[0xe0f];
    GB_FIELD(std::uint8_t, out, 0x31) = Raw(rec)[0xe0c];
    GB_FIELD(std::uint8_t, out, 0x32) = Raw(rec)[0xe0b];
    GB_FIELD(std::uint8_t, out, 0x33) = Raw(rec)[0xe0d];
    GB_FIELD(std::uint8_t, out, 0x34) = Raw(rec)[0xe15];
    GB_FIELD(std::uint8_t, out, 0x35) = Raw(rec)[0xea1];
    std::uint32_t v = sub_1407ca770(rec, 0xdfc);
    std::uint32_t* p = GB_FIELD(std::uint32_t*, out, 0x40);
    GB_FIELD(std::uint32_t, out, 0x38) = v;
    *p = sub_1407ca770(rec, 0xe00);
    GB_FIELD(std::uint32_t, out, 0x48) = sub_1407ca770(rec, 0xe98);
    GB_FIELD(std::uint32_t, out, 0x4c) = sub_1407ca770(rec, 0xe9c);
    GB_FIELD(std::uint32_t, out, 0x50) = sub_1407ca770(rec, 0xde4);
    std::uint32_t last = sub_1407ca770(rec, 0xde8);
    GB_FIELD(std::uint32_t, out, 0x54) = last;
    return last;
}

// 0x140790470: binds the native clothing pointer token and rebuilds the
// embedded emitter map (self+0x1598, key = raw record offset) for the ten
// emitter slots listed at 0x140cad6e0.
void BindNativeClothingToken(char* self, std::uint32_t token) {
    if (GB_FIELD(std::uint32_t, self, 0x15c8) == 0 || token == 0)
        ThrowInvalidArgument(GB_GP(const char, 0x140cac8b0));  // "native clothing pointer token unavailable"
    GB_FIELD(std::uint8_t, GB_FIELD(char*, self, 0x1488), 0x51) = 1;
    std::uint32_t v = sub_1407ca770(GB_FIELD(char*, self, 0x1470), 0xeb8);
    GB_FIELD(std::uint32_t, GB_FIELD(char*, self, 0x1488), 0x48) = v;
    sub_140790240(self + 0x1490, GB_FIELD(char*, self, 0x1470));
    char* rec = GB_FIELD(char*, self, 0x1470);
    GB_FIELD(std::uint8_t, self, 0x1588) = static_cast<std::uint8_t>(Raw(rec)[0xe12]);
    GB_FIELD(std::uint64_t, self, 0x14e8) = GB_FIELD(std::uint64_t, self, 0x15d0);
    GB_FIELD(char*, self, 0x1510) = self + 0x1518;
    StoreU32Bytes(rec, 0x111c, token);

    const std::uint32_t* slot = GB_GP(const std::uint32_t, 0x140cad6e0);
    const std::uint32_t* slot_end = slot + 10;
    auto* map = reinterpret_cast<RbTree*>(self + 0x1598);
    auto* header = reinterpret_cast<RbNodeBase*>(self + 0x15a0);
    for (; slot != slot_end; ++slot) {
        char* d = GB_FIELD(char*, self, 0x1470);
        std::uint32_t off = *slot;
        unsigned char copy[0x15c];
        std::memcpy(copy, Raw(d) + off, 0x15c);
        char* e = static_cast<char*>(sub_140af2030(0x170));
        std::memcpy(e, copy, 0x15c);
        std::memset(e + 0x160, 0, 16);
        char* addr = Raw(d) + off;
        EmitterGuard g{e};
        if (static_cast<std::uint64_t>(off) - 0x10a5 <= 0x15b)
            ThrowInvalidArgument(GB_GP(const char, 0x140cac8e0));  // "embedded emitter requires complete storage"
        GB_FIELD(char*, e, 0x160) = addr;
        RbNodeBase* y = header;
        RbNodeBase* x = GB_FIELD(RbNodeBase*, self, 0x15a8);
        while (x != nullptr) {
            if (GB_FIELD(std::uint32_t, x, 0x20) < off) {
                x = x->right;
            } else {
                y = x;
                x = x->left;
            }
        }
        if (header != y && !(off < GB_FIELD(std::uint32_t, y, 0x20))) {
            g.p = nullptr;
            sub_140af1ff0(e, 0x170);
            continue;
        }
        sub_14078eee0(map, y, off, &g.p);
        char* left = static_cast<char*>(g.p);
        if (left != nullptr) {
            g.p = nullptr;
            DestroyEmitterInline(left);
        }
    }
}

// 0x1407907d0: refreshes the cached appearance/state blocks and the cached
// raw u32 fields (+0x1548 <- raw 0x1150, +0x1544 <- raw 0xc50, +0x1538 <- raw 0xe09).
std::uint32_t RefreshCachedState(char* self) {
    sub_14078f4f0(GB_FIELD(char*, self, 0x1488), GB_FIELD(char*, self, 0x1470));
    sub_140790240(self + 0x1490, GB_FIELD(char*, self, 0x1470));
    char* rec = GB_FIELD(char*, self, 0x1470);
    GB_FIELD(std::uint8_t, self, 0x1588) = static_cast<std::uint8_t>(Raw(rec)[0xe12]);
    char* r = Raw(rec);
    GB_FIELD(std::uint32_t, self, 0x1548) = LoadU32Bytes(r, 0x1150);
    std::uint32_t v = LoadU32Bytes(r, 0xc50);
    GB_FIELD(std::uint32_t, self, 0x1544) = v;
    std::uint8_t b = static_cast<std::uint8_t>(r[0xe09]);
    GB_FIELD(std::uint8_t, self, 0x1538) = b;
    return b;
}

// 0x1407908c0: refreshes the blocks and pushes the +0x13c8 provider value
// (or the cached +0x13c0) into raw 0x1150.
std::uint32_t RefreshAndPushField1150(char* self) {
    sub_14078f4f0(GB_FIELD(char*, self, 0x1488), GB_FIELD(char*, self, 0x1470));
    sub_140790240(self + 0x1490, GB_FIELD(char*, self, 0x1470));
    char* rec = GB_FIELD(char*, self, 0x1470);
    GB_FIELD(std::uint8_t, self, 0x1588) = static_cast<std::uint8_t>(Raw(rec)[0xe12]);
    std::uint32_t v;
    if (GB_FIELD(void*, self, 0x13d8) != nullptr) {
        v = reinterpret_cast<std::uint32_t (*)(void*)>(GB_FIELD(void*, self, 0x13e0))(self + 0x13c8);
        rec = GB_FIELD(char*, self, 0x1470);
    } else {
        v = GB_FIELD(std::uint32_t, self, 0x13c0);
    }
    GB_FIELD(std::uint32_t, self, 0x1548) = v;
    StoreU32Bytes(rec, 0x1150, v);
    return v >> 24;
}

// 0x1407909a0: runs the constructed jump actor (+0x12b8) then refreshes.
std::uint32_t RunJumpActorAndRefresh(char* self, void* arg) {
    void* actor = GB_FIELD(void*, self, 0x12b8);
    if (actor == nullptr)
        ThrowInvalidArgument(GB_GP(const char, 0x140cac910));  // "constructed jump actor unavailable"
    {
        // Local scratch object of the original (zeroed, two empty
        // std::strings at +0x08/+0x30, -1 at +0xa8); it is not passed to
        // any callee and only destroyed again.
        alignas(16) unsigned char scratch[0xe8];
        std::memset(scratch, 0, sizeof scratch);
        auto* s0 = reinterpret_cast<StdStringRep*>(scratch + 0x08);
        auto* s1 = reinterpret_cast<StdStringRep*>(scratch + 0x30);
        St<std::uint64_t>(scratch + 0xa8, ~0ull);
        s0->ptr = s0->buf;
        s1->ptr = s1->buf;
        StrGuard g0{s0};
        StrGuard g1{s1};
        sub_140799140(actor, arg);
        g1.s = nullptr;
        g0.s = nullptr;
        StrDisposeInline(s1);
        StrDisposeInline(s0);
    }
    sub_14078f4f0(GB_FIELD(char*, self, 0x1488), GB_FIELD(char*, self, 0x1470));
    sub_140790240(self + 0x1490, GB_FIELD(char*, self, 0x1470));
    char* rec = GB_FIELD(char*, self, 0x1470);
    std::uint8_t b = static_cast<std::uint8_t>(Raw(rec)[0xe12]);
    GB_FIELD(std::uint8_t, self, 0x1588) = b;
    return b;
}

// 0x140790b10: writes the character state block back into the record.
std::uint64_t CharacterStateWrite(char* in, char* rec) {
    StoreU32Bytes(rec, 0xdc8, GB_FIELD(std::uint32_t, in, 0x08));
    StoreU32Bytes(rec, 0xdcc, GB_FIELD(std::uint32_t, in, 0x0c));
    StoreU32Bytes(rec, 0xdd0, GB_FIELD(std::uint32_t, in, 0x10));
    StoreU32Bytes(rec, 0xdd4, GB_FIELD(std::uint32_t, in, 0x14));
    StoreU32Bytes(rec, 0xdd8, GB_FIELD(std::uint32_t, in, 0x18));
    StoreU32Bytes(rec, 0x1120, GB_FIELD(std::uint32_t, in, 0x1c));
    StoreU32Bytes(rec, 0xee8, GB_FIELD(std::uint32_t, in, 0x20));
    StoreU32Bytes(rec, 0xe18, GB_FIELD(std::uint32_t, in, 0x24));
    sub_1407ca810(rec, 0xe04, GB_FIELD(std::uint32_t, in, 0x28));
    Raw(rec)[0xee4] = in[0x2c];
    Raw(rec)[0xe0a] = in[0x2d];
    Raw(rec)[0xe10] = in[0x2e];
    Raw(rec)[0xe0e] = in[0x2f];
    Raw(rec)[0xe0f] = in[0x30];
    Raw(rec)[0xe0c] = in[0x31];
    Raw(rec)[0xe0b] = in[0x32];
    Raw(rec)[0xe0d] = in[0x33];
    Raw(rec)[0xe15] = in[0x34];
    Raw(rec)[0xea1] = in[0x35];
    sub_1407ca810(rec, 0xdfc, GB_FIELD(std::uint32_t, in, 0x38));
    sub_1407ca810(rec, 0xe00, *GB_FIELD(std::uint32_t*, in, 0x40));
    sub_1407ca810(rec, 0xe98, GB_FIELD(std::uint32_t, in, 0x48));
    sub_1407ca810(rec, 0xe9c, GB_FIELD(std::uint32_t, in, 0x4c));
    sub_1407ca810(rec, 0xde4, GB_FIELD(std::uint32_t, in, 0x50));
    return sub_1407ca810(rec, 0xde8, GB_FIELD(std::uint32_t, in, 0x54));
}

// 0x140790f70: flushes cached avatar state into the NetAvatar record and
// copies the renderer block (0x22c bytes) to raw +0xef0.
void* FlushStateToRecord(char* self) {
    void* parent = GB_FIELD(void*, self, 0x14e8);
    if (parent != nullptr && parent != GB_FIELD(void*, self, 0x15d0))
        ThrowInvalidArgument(GB_GP(const char, 0x140cac938));  // "native renderer parent token unavailable"
    sub_14078fab0(GB_FIELD(char*, self, 0x1488), GB_FIELD(char*, self, 0x1470));
    sub_140790b10(self + 0x1490, GB_FIELD(char*, self, 0x1470));
    char* rec = GB_FIELD(char*, self, 0x1470);
    std::uint32_t tok = 0;
    if (GB_FIELD(void*, self, 0x14e8) != nullptr) tok = GB_FIELD(std::uint32_t, self, 0x15d8);
    StoreU32Bytes(rec, 0x111c, tok);
    rec = GB_FIELD(char*, self, 0x1470);
    Raw(rec)[0xe09] = static_cast<char>(GB_FIELD(std::uint8_t, self, 0x1538));
    rec = GB_FIELD(char*, self, 0x1470);
    StoreU32Bytes(rec, 0xc50, GB_FIELD(std::uint32_t, self, 0x1544));
    rec = GB_FIELD(char*, self, 0x1470);
    StoreU32Bytes(rec, 0xed0, GB_FIELD(std::uint32_t, self, 0x153c));
    rec = GB_FIELD(char*, self, 0x1470);
    StoreU32Bytes(rec, 0xed4, GB_FIELD(std::uint32_t, self, 0x1540));
    rec = GB_FIELD(char*, self, 0x1470);
    char* r = Raw(rec);
    GB_FIELD(std::uint32_t, self, 0x1548) = LoadU32Bytes(r, 0x1150);
    char* o = GB_FIELD(char*, GB_FIELD(char*, self, 0x1478), 0x88);
    char* src = GB_FIELD(char*, o, 0x238);
    if (src == nullptr) src = o + 8;
    char* dst = Raw(rec) + 0xef0;
    if (dst != src) return std::memmove(dst, src, 0x22c);
    return o + 8;
}

// 0x140791270: refreshes the extended appearance block (+0x12e8), rebinds the
// +0x13c8/+0x13e8 accessor std::functions and rebuilds the render-effect
// pointer vector (+0x1458) from the ids at +0x14f0 looked up in `effects`
// (std::map<uint64, Effect*>).
char* RefreshRenderEffects(char* self, char* effects, bool flush) {
    if (flush) sub_140790f70(self);
    char* ext = self + 0x12e8;
    sub_14078ffa0(ext, GB_FIELD(char*, self, 0x1470));
    AssignLambda(self + 0x13c8, self, GB_G(void*, 0x140cad740), reinterpret_cast<void*>(&sub_14078e130));
    AssignLambda(self + 0x13e8, self, GB_G(void*, 0x140cad748), reinterpret_cast<void*>(&sub_14078e180));
    char* vb = GB_FIELD(char*, self, 0x1458);
    if (vb != GB_FIELD(char*, self, 0x1460)) GB_FIELD(char*, self, 0x1460) = vb;
    auto* it = GB_FIELD(std::uint64_t*, self, 0x14f0);
    auto* end = GB_FIELD(std::uint64_t*, self, 0x14f8);
    auto* header = reinterpret_cast<RbNodeBase*>(effects + 8);
    for (; it != end; ++it) {
        RbNodeBase* x = GB_FIELD(RbNodeBase*, effects, 0x10);
        void* value = nullptr;
        if (x != nullptr) {
            std::uint64_t key = *it;
            RbNodeBase* y = header;
            while (x != nullptr) {
                if (GB_FIELD(std::uint64_t, x, 0x20) >= key) {
                    y = x;
                    x = x->left;
                } else {
                    x = x->right;
                }
            }
            if (header != y && key >= GB_FIELD(std::uint64_t, y, 0x20)) value = GB_FIELD(void*, y, 0x28);
        }
        if (value == nullptr)
            ThrowInvalidArgument(GB_GP(const char, 0x140cac980));  // "native clothing render-effect owner unavailable"
        void** fin = GB_FIELD(void**, self, 0x1460);
        void** cap = GB_FIELD(void**, self, 0x1468);
        if (fin != cap) {
            *fin = value;
            GB_FIELD(void**, self, 0x1460) = fin + 1;
            continue;
        }
        // std::vector<void*>::_M_realloc_append
        char* old_begin = GB_FIELD(char*, self, 0x1458);
        std::int64_t bytes = reinterpret_cast<char*>(fin) - old_begin;
        std::uint64_t n = static_cast<std::uint64_t>(bytes >> 3);
        if (n == 0x0fffffffffffffffull) sub_140b99a30(GB_GP(const char, 0x140cac961));  // "vector::_M_realloc_append"
        std::uint64_t grow = n != 0 ? n : 1;
        std::uint64_t len = n + grow;
        if (len > 0x0fffffffffffffffull) len = 0x0fffffffffffffffull;
        std::uint64_t size = len << 3;
        char* nb = static_cast<char*>(sub_140af2030(size));
        *reinterpret_cast<void**>(nb + bytes) = value;
        if (bytes != 0) std::memcpy(nb, old_begin, static_cast<std::uint64_t>(bytes));
        char* ne = nb + bytes + 8;
        if (old_begin != nullptr)
            sub_140af1ff0(old_begin, static_cast<std::uint64_t>(reinterpret_cast<char*>(cap) - old_begin));
        GB_FIELD(char*, self, 0x1458) = nb;
        GB_FIELD(char*, self, 0x1460) = ne;
        GB_FIELD(char*, self, 0x1468) = nb + size;
    }
    return ext;
}

// 0x1407915a0: issues a respawn request to the actor owner (+0x12b8): the
// request carries a map {self+0x15d8 + 0x1600 -> self+0x12c8} and empty
// fields; then refreshes the cached state.
void RequestRespawn(char* self, bool flush) {
    if (GB_FIELD(void*, self, 0x12b8) == nullptr)
        ThrowInvalidArgument(GB_GP(const char, 0x140cac9b0));  // "Respawn actor owner unavailable"
    if (flush) sub_140790f70(self);

    alignas(16) unsigned char req[0x118];
    auto* map = reinterpret_cast<RbTree*>(req);
    map->header.color = 0;
    map->header.parent = nullptr;
    map->header.left = &map->header;
    map->header.right = &map->header;
    map->count = 0;
    struct MapGuard {
        RbTree* m;
        ~MapGuard() { sub_1400949b0(m->header.parent); }
    } mg{map};

    void* owner_value = GB_FIELD(void*, self, 0x12c8);
    if (owner_value != nullptr) {
        std::uint32_t key = GB_FIELD(std::uint32_t, self, 0x15d8) + 0x1600;
        char* node = static_cast<char*>(sub_140af2030(0x30));
        GB_FIELD(void*, node, 0x28) = owner_value;
        GB_FIELD(std::uint32_t, node, 0x20) = key;
        struct {
            RbNodeBase* x;
            RbNodeBase* p;
        } res;
        sub_1402822b0(&res, map, &map->header, key);
        if (res.p != nullptr) {
            bool left = res.x != nullptr || res.p == &map->header;
            if (!left) left = key < GB_FIELD(std::uint32_t, res.p, 0x20);
            sub_140aecde0(left, node, res.p, &map->header);
            ++map->count;
        } else {
            sub_140af1ff0(node, 0x30);
        }
    }

    auto* s0 = reinterpret_cast<StdStringRep*>(req + 0x38);
    auto* s1 = reinterpret_cast<StdStringRep*>(req + 0x60);
    St<std::uint16_t>(req + 0x10c, 0);
    St<std::uint16_t>(req + 0xa4, 0);
    St<std::uint64_t>(req + 0x30, 0);
    s0->ptr = s0->buf;
    s0->buf[0] = 0;
    s0->size = 0;
    St<std::uint64_t>(req + 0x58, 0);
    s1->ptr = s1->buf;
    s1->buf[0] = 0;
    s1->size = 0;
    St<std::uint32_t>(req + 0x80, 0);
    St<std::uint16_t>(req + 0x84, 0);
    req[0x86] = 0;
    St<std::uint32_t>(req + 0x88, 0);
    St<std::uint64_t>(req + 0x8c, 0);
    St<std::uint32_t>(req + 0xc8, 0);
    St<std::uint32_t>(req + 0xcc, 0);
    St<std::uint32_t>(req + 0xd0, 0);
    St<std::uint32_t>(req + 0x108, 0);
    St<std::uint64_t>(req + 0x110, 0);
    std::memset(req + 0x94, 0, 16);
    std::memset(req + 0xa8, 0, 16);
    std::memset(req + 0xb8, 0, 16);
    std::memcpy(req + 0xd4, GB_GP(const unsigned char, 0x140cad750), 16);
    std::memset(req + 0xe8, 0, 16);
    std::memset(req + 0xf8, 0, 16);
    struct ReqStrGuard {
        StdStringRep* a;
        StdStringRep* b;
        ~ReqStrGuard() {
            sub_140acf650(b);
            sub_140acf650(a);
        }
    } sg{s0, s1};

    sub_140820f50(GB_FIELD(void*, self, 0x12b8), req);
    sub_1407907d0(self);
}

// 0x1407918e0: invoker of a lambda capturing {Owner** , std::function<void()>}:
// flushes the owner state, then runs the continuation when set.
void FlushThenContinue(char** closure) {
    char* cap = *closure;
    sub_140790f70(*reinterpret_cast<void**>(cap));
    if (GB_FIELD(void*, cap, 0x18) != nullptr)
        reinterpret_cast<void (*)(void*)>(GB_FIELD(void*, cap, 0x20))(cap + 8);
}

// 0x140791920: physics upstream library setup (three std::function owners at
// +0x68, +0x88, +0xa8).
void PhysicsLibrarySetup(char* self, std::int32_t a, std::int32_t b) {
    if (GB_FIELD(void*, self, 0x78) == nullptr || GB_FIELD(void*, self, 0x98) == nullptr ||
        GB_FIELD(void*, self, 0xb8) == nullptr)
        ThrowInvalidArgument(GB_GP(const char, 0x140cac9d0));  // "physics upstream library owners unavailable"
    {
        std::int32_t v = a;
        reinterpret_cast<void (*)(void*, std::int32_t*)>(GB_FIELD(void*, self, 0x80))(self + 0x68, &v);
    }
    {
        std::int32_t k = 0x462ea9;
        std::int32_t v = a;
        std::int32_t k2 = 0x524000;
        if (GB_FIELD(void*, self, 0xb8) == nullptr) sub_140b99cb0();
        reinterpret_cast<void (*)(void*, std::int32_t*, std::int32_t*, std::int32_t*)>(GB_FIELD(void*, self, 0xc0))(
            self + 0xa8, &k, &v, &k2);
    }
    {
        StdStringRep s;
        s.ptr = s.buf;
        std::memcpy(s.buf, "solid", 6);
        s.size = 5;
        std::int32_t v = b;
        StrGuard g{&s};
        if (GB_FIELD(void*, self, 0x98) == nullptr) sub_140b99cb0();
        reinterpret_cast<void (*)(void*, std::int32_t*, StdStringRep*)>(GB_FIELD(void*, self, 0xa0))(self + 0x88, &v,
                                                                                                       &s);
        g.s = nullptr;
        StrDisposeInline(&s);
    }
    std::int32_t k = 0x48bee5;
    std::int32_t v = b;
    std::int32_t k2 = 0x524000;
    if (GB_FIELD(void*, self, 0xb8) == nullptr) sub_140b99cb0();
    reinterpret_cast<void (*)(void*, std::int32_t*, std::int32_t*, std::int32_t*)>(GB_FIELD(void*, self, 0xc0))(
        self + 0xa8, &k, &v, &k2);
}

// 0x140791ac0: initialises an adventure request record from a template.
std::uint32_t AdventureRequestInit(char* out, const char* in) {
    unsigned char t[16];
    std::memcpy(t, in, 16);
    std::memcpy(out, t, 16);
    std::memcpy(t, in + 0x10, 16);
    St<std::uint64_t>(out, 0x51bb7c);
    std::memcpy(out + 0x10, t, 16);
    std::memcpy(t, in + 0x30, 16);
    St<std::uint64_t>(out + 0x80, 1);
    std::memcpy(out + 0x30, t, 16);
    St<std::uint64_t>(out + 0xb8, 0);
    St<std::uint16_t>(out + 0xc0, 1);
    std::memset(out + 0x20, 0, 16);
    std::memset(out + 0x88, 0, 16);
    std::memset(out + 0x98, 0, 16);
    std::memset(out + 0xa8, 0, 16);
    std::memset(out + 0x40, 0, 16);
    std::memset(out + 0x50, 0, 16);
    std::memset(out + 0x60, 0, 16);
    std::memset(out + 0x70, 0, 16);
    return 1;
}

// 0x140791b30: adventure tile by index (-1 -> nullptr).
char* AdventureTileAt(char* owner, std::int32_t index) {
    if (index == -1) return nullptr;
    if (index < 0 ||
        static_cast<std::uint64_t>(static_cast<std::uint32_t>(index)) >= TileCount(owner))
        ThrowOutOfRange(GB_GP(const char, 0x140cac9fc));  // "adventure tile index"
    return GB_FIELD(char*, owner, 0x68) + static_cast<std::uint64_t>(static_cast<std::uint32_t>(index)) * 0xf8;
}

namespace {
// Adventure UI event passed to the std::function at +0x70.
struct AdventureEvent {
    std::uint32_t kind;     // +0x00
    std::uint32_t value_4;  // +0x04
    std::uint32_t value_8;  // +0x08
    std::uint32_t value_c;  // +0x0c
    float x;                // +0x10
    float y;                // +0x14
    std::uint32_t value_18; // +0x18
    float weight;           // +0x1c
    StdStringRep text;      // +0x20
};
static_assert(offsetof(AdventureEvent, x) == 0x10);
static_assert(offsetof(AdventureEvent, weight) == 0x1c);
static_assert(offsetof(AdventureEvent, text) == 0x20);
}  // namespace

// 0x140791bd0: posts a tile-highlight event for tile `index` (grid width at
// (*self)+0x38).
void PostTileEvent(char* self, std::uint32_t kind, std::int32_t index) {
    char* cfg = GB_FIELD(char*, self, 0);
    alignas(16) AdventureEvent ev;
    ev.kind = 0;
    ev.value_4 = kind;
    ev.value_8 = 0;
    ev.value_c = 0;
    std::int32_t width = GB_FIELD(std::int32_t, cfg, 0x38);
    std::int32_t q = index / width;
    std::int32_t r = index % width;
    ev.value_18 = 0;
    StrInitEmpty(&ev.text);
    float fx = static_cast<float>(static_cast<std::uint8_t>(r));
    float fy = static_cast<float>(static_cast<std::uint8_t>(q));
    fx = fx * GB_G(const float, 0x140cad770);
    fy = fy * GB_G(const float, 0x140cad774);
    fx = fx + GB_G(const float, 0x140cad780);
    fy = fy + GB_G(const float, 0x140cad784);
    ev.x = fx;
    ev.y = fy;
    float w = 0.0f;
    if (kind == 1) w = GB_G(const float, 0x140cad760);
    ev.weight = w;
    if (GB_FIELD(void*, self, 0x80) != nullptr) {
        StrGuard g{&ev.text};
        reinterpret_cast<void (*)(void*, AdventureEvent*)>(GB_FIELD(void*, self, 0x88))(self + 0x70, &ev);
        g.s = nullptr;
        StrDisposeInline(&ev.text);
    }
}

// 0x140791cb0: posts a text event (kind 1) carrying `text`.
void PostTextEvent(char* self, const char* text) {
    alignas(16) AdventureEvent ev;
    ev.value_8 = 0;
    StrInitEmpty(&ev.text);
    ev.kind = 1;
    ev.value_4 = 0;
    ev.value_c = GB_FIELD(std::uint32_t, self, 0xc);
    ev.x = 0.0f;
    ev.y = 0.0f;
    ev.value_18 = 0;
    ev.weight = 0.0f;
    StrGuard g{&ev.text};
    std::uint64_t n = std::strlen(text);
    sub_140acf670(&ev.text, 0, 0, text, n);
    if (GB_FIELD(void*, self, 0x80) != nullptr)
        reinterpret_cast<void (*)(void*, AdventureEvent*)>(GB_FIELD(void*, self, 0x88))(self + 0x70, &ev);
    g.s = nullptr;
    StrDisposeInline(&ev.text);
}

namespace {
constexpr std::uint16_t kSelectableTile = 0x1286;

inline void TileClearSelected(char* t) {
    std::uint16_t chk = *GB_G(const std::uint16_t*, 0x140d055c0);
    std::uint16_t f = static_cast<std::uint16_t>(GB_FIELD(std::uint16_t, t, 0x1a) & 0xffbf);
    GB_FIELD(std::uint16_t, t, 0x1a) = f;
    GB_FIELD(std::uint16_t, t, 0xf2) = static_cast<std::uint16_t>(f + chk + kSelectableTile);
}

inline void TileSetSelected(char* t) {
    std::uint16_t chk = *GB_G(const std::uint16_t*, 0x140d055c0);
    std::uint16_t f = static_cast<std::uint16_t>(GB_FIELD(std::uint16_t, t, 0x1a) | 0x40);
    GB_FIELD(std::uint16_t, t, 0x1a) = f;
    GB_FIELD(std::uint16_t, t, 0xf2) = static_cast<std::uint16_t>(f + chk + kSelectableTile);
}
}  // namespace

// 0x140791d70: moves the adventure tile selection (self+0x14) to `index`
// (-1 clears), updating the tile flags/checksum and posting events through
// `ctx` ({owner, enabled byte at +8}).
void SelectAdventureTile(char* self, std::int32_t index, char* ctx) {
    char* owner = GB_FIELD(char*, ctx, 0);
    if (index == -1) {
        if (GB_FIELD(std::uint8_t, ctx, 8) == 0) return;
        std::int32_t old = GB_FIELD(std::int32_t, self, 0x14);
        if (old == -1) return;
        if (old < 0) ThrowOutOfRange(GB_GP(const char, 0x140cac9fc));  // "adventure tile index"
        char* base = GB_FIELD(char*, owner, 0x68);
        std::uint64_t oi = static_cast<std::uint32_t>(old);
        if (oi >= TileCount(owner)) ThrowOutOfRange(GB_GP(const char, 0x140cac9fc));
        char* t = base + oi * 0xf8;
        if (t == nullptr || GB_FIELD(std::uint16_t, t, 0x14) != kSelectableTile) {
            GB_FIELD(std::int32_t, self, 0x14) = -1;
            return;
        }
        TileClearSelected(t);
        sub_140791bd0(ctx, 1, old);
        GB_FIELD(std::int32_t, self, 0x14) = index;
        return;
    }
    if (index < 0) ThrowOutOfRange(GB_GP(const char, 0x140cac9fc));  // "adventure tile index"
    char* base = GB_FIELD(char*, owner, 0x68);
    std::uint64_t n = TileCount(owner);
    std::uint64_t ni = static_cast<std::uint32_t>(index);
    if (ni >= n) ThrowOutOfRange(GB_GP(const char, 0x140cac9fc));
    if (GB_FIELD(std::uint8_t, ctx, 8) == 0) return;
    char* nt = base + ni * 0xf8;
    std::int32_t old = GB_FIELD(std::int32_t, self, 0x14);
    if (old != -1) {
        if (old < 0) ThrowOutOfRange(GB_GP(const char, 0x140cac9fc));
        std::uint64_t oi = static_cast<std::uint32_t>(old);
        if (oi >= n) ThrowOutOfRange(GB_GP(const char, 0x140cac9fc));
        char* t = base + oi * 0xf8;
        if (t != nullptr && GB_FIELD(std::uint16_t, t, 0x14) == kSelectableTile) {
            TileClearSelected(t);
            sub_140791bd0(ctx, 1, old);
        }
    }
    GB_FIELD(std::int32_t, self, 0x14) = index;
    if (nt != nullptr && GB_FIELD(std::uint16_t, nt, 0x14) == kSelectableTile) {
        TileSetSelected(nt);
        sub_140791bd0(ctx, 1, index);
    }
}

}  // namespace gt::avatar

GB_HOOK(0x14078e200, gt::avatar::RawField1150Get)
GB_HOOK(0x14078e250, gt::avatar::RawField1150Set)
GB_HOOK(0x14078e2c0, gt::avatar::RngModInvoker)
GB_HOOK(0x14078e360, gt::avatar::RngRange)
GB_HOOK(0x14078e400, gt::avatar::DeleteObjF8)
GB_HOOK(0x14078e410, gt::avatar::DestroyTwoStrings)
GB_HOOK(0x14078e460, gt::avatar::DeleteObjF8b)
GB_HOOK(0x14078e470, gt::avatar::UpdateFromActorLambdaManager)
GB_HOOK(0x14078e550, gt::avatar::RawByteSet)
GB_HOOK(0x14078e590, gt::avatar::RawByteGet)
GB_HOOK(0x14078e5d0, gt::avatar::ConstructionFieldGetInvoker)
GB_HOOK(0x14078e640, gt::avatar::EmitEvent22)
GB_HOOK(0x14078e820, gt::avatar::RngMod)
GB_HOOK(0x14078e8c0, gt::avatar::BindRawField1150Accessors)
GB_HOOK(0x14078e9a0, gt::avatar::PairMapEmplaceHint)
GB_HOOK(0x14078edf0, gt::avatar::CopyEmitterIdsToPairMap)
GB_HOOK(0x14078eee0, gt::avatar::EmitterMapEmplaceHint)
GB_HOOK(0x14078f240, gt::avatar::ConstructionFieldGet)
GB_HOOK(0x14078f2a0, gt::avatar::CharacterRawFieldGet)
GB_HOOK(0x14078f310, gt::avatar::ConstructionFieldSet)
GB_HOOK(0x14078f390, gt::avatar::NetBaseComponentInit)
GB_HOOK(0x14078f4f0, gt::avatar::AppearanceRead)
GB_HOOK(0x14078fab0, gt::avatar::AppearanceWrite)
GB_HOOK(0x14078ffa0, gt::avatar::AppearanceReadExtended)
GB_HOOK(0x140790240, gt::avatar::CharacterStateRead)
GB_HOOK(0x140790470, gt::avatar::BindNativeClothingToken)
GB_HOOK(0x1407907d0, gt::avatar::RefreshCachedState)
GB_HOOK(0x1407908c0, gt::avatar::RefreshAndPushField1150)
GB_HOOK(0x1407909a0, gt::avatar::RunJumpActorAndRefresh)
GB_HOOK(0x140790b10, gt::avatar::CharacterStateWrite)
GB_HOOK(0x140790f70, gt::avatar::FlushStateToRecord)
GB_HOOK(0x140791270, gt::avatar::RefreshRenderEffects)
GB_HOOK(0x1407915a0, gt::avatar::RequestRespawn)
GB_HOOK(0x1407918e0, gt::avatar::FlushThenContinue)
GB_HOOK(0x140791920, gt::avatar::PhysicsLibrarySetup)
GB_HOOK(0x140791ac0, gt::avatar::AdventureRequestInit)
GB_HOOK(0x140791b30, gt::avatar::AdventureTileAt)
GB_HOOK(0x140791bd0, gt::avatar::PostTileEvent)
GB_HOOK(0x140791cb0, gt::avatar::PostTextEvent)
GB_HOOK(0x140791d70, gt::avatar::SelectAdventureTile)
