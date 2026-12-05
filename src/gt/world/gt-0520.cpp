// Batch gt-0520 (index 519): 0x1408d2a70 .. 0x1408dcc6d, avatar render
// helpers ("world / tiles / rendering").  Pending pre-conversion.
//
// Converted here: the small accessors (item-metadata record handles, std::map
// lookups of renderer owners, std::function invokers/managers of lambdas in
// gt::(anonymous)::generic(GenericAvatarRenderObject&, ...)), the arm-sheet
// get-or-create (std::map<uint32_t, T*> + factory std::function) and its
// setter, the wind/jet tile lookup and the per-frame scroll update.
// Translated from text/chunks/1408d2a70.asm, cross-checked with Hex-Rays.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_519_types.hpp"

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2030(std::uint64_t size);                              // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                      // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                              // __cxa_allocate_exception
void sub_140af2410(void* exc);                                        // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);  // __cxa_throw
[[noreturn]] void sub_140b99cb0();                                    // std::__throw_bad_function_call
void sub_140ac6080(void* exc, const char* what);                      // runtime_error(const char*)
void sub_140ac61e0(void* exc);                                        // ~runtime_error()
void* sub_140aec1b0(void* node);                                      // _Rb_tree_decrement
void* sub_140aec260(void* node);                                      // _Rb_tree_increment
void sub_140aecde0(bool insert_left, void* node, void* parent, void* header);  // _Rb_tree_insert_and_rebalance

// game code
void* sub_1407a9fa0(void* result, void* tree, std::uint32_t key);
void* sub_1407d28c0(void* result, void* tree, std::uint64_t key);    // _M_get_insert_unique_pos (uint64 key)
std::uint32_t sub_1407ca770(void* obj, std::uint64_t field);    // _M_get_insert_unique_pos (uint32 key)
std::uint8_t sub_14073eb40(void* record, std::uint32_t field);
std::uint64_t sub_1407a6a30(void* a1, std::uint32_t a2, std::uint32_t a3, std::uint64_t a4,
                            std::uint64_t a5, std::int32_t a6, std::int32_t a7, std::int32_t a8,
                            std::uint64_t a9, std::int32_t a10, void* a11);
void* sub_140408070(void* self, const char* name);
void sub_1408ca6b0(void* rec, void* app, void* view, std::int32_t a4, std::int32_t a5);
void* sub_14079c0b0(std::uint32_t a, std::uint32_t b, std::uint64_t c, float x, float y);
std::uint32_t sub_14073e870(const void* p);
std::int32_t sub_14073eba0(void* record, std::uint64_t field);
std::int32_t sub_1405c4660(std::uint32_t a, std::uint32_t b);
std::uint64_t sub_1407a6de0(std::uint64_t a1, std::uint32_t a2, std::uint32_t a3, std::uint64_t a4, std::uint64_t a5,
                   std::int32_t a6, float a7, std::uint64_t a8, std::int32_t a9, std::int32_t a10, void* a11);
void* sub_1408d4ff0(void* self, void* owner);
void* sub_1408d50b0(void* self, void* owner);
void* sub_1408d5170(std::uint32_t key, void* owner);
void* sub_1408d4c10(void* owner);
void* sub_1408d4d20(void* owner);
void* sub_1408d4c90(void* store, void* begin, std::uint32_t index);
}

namespace gt::world {

using b519::MapNodeU32;
using b519::MapNodeU64;
using b519::MetaHandle;
using b519::MetaStore;
using b519::NodePair;
using b519::RbTreeU64;

namespace {

// Function pointer stored at base+off.
template <class F>
inline F& FnAt(const void* base, std::uintptr_t off) {
    return *reinterpret_cast<F*>(reinterpret_cast<std::uintptr_t>(base) + off);
}

// Frees the allocated exception object when an exception escapes before
// __cxa_throw (cleanup landing pad of the original).
struct ExcGuard {
    void* exc;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(exc);
    }
};

// throw std::runtime_error(what);
[[noreturn]] __attribute__((noinline)) void ThrowRuntimeError(const char* what) {
    void* exc = sub_140af2120(0x10);
    ExcGuard guard{exc, true};
    sub_140ac6080(exc, what);
    guard.armed = false;
    sub_140af2760(exc, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// Bounds-checked record address: store non-null, begin snapshot still valid,
// index < (end - begin) / 0x118 (exact division by 35 after >> 3, as compiled).
inline bool RecordAt(const MetaStore* store, std::uint8_t* begin, std::uint64_t index,
                     std::uint8_t** out) {
    if (store == nullptr || store->begin != begin) return false;
    std::uint64_t n = static_cast<std::uint64_t>(
                          static_cast<std::int64_t>(store->end - begin) >> 3) *
                      0xaf8af8af8af8af8bull;
    if (index >= n) return false;
    *out = begin + index * 0x118;
    return true;
}

// std::map<uint32_t, T*>::lower_bound on the tree whose header is at `header`.
inline MapNodeU32* LowerBoundU32(MapNodeU32* header, std::uint32_t key) {
    MapNodeU32* x = header->parent;
    MapNodeU32* y = header;
    while (x != nullptr) {
        if (x->key >= key) {
            y = x;
            x = x->left;
        } else {
            x = x->right;
        }
    }
    return y;
}

// Map lookup of a renderer owner: key = uint32 at key_ptr, header at owner+hoff.
inline void* FindOwner(void* owner, std::uintptr_t hoff, const std::uint32_t* key_ptr, const char* what) {
    MapNodeU32* header = reinterpret_cast<MapNodeU32*>(reinterpret_cast<std::uint8_t*>(owner) + hoff);
    if (header->parent != nullptr) {
        std::uint32_t key = *key_ptr;
        MapNodeU32* y = LowerBoundU32(header, key);
        if (y != header && key >= y->key) {
            if (y->value != nullptr) return y->value;
        }
    }
    ThrowRuntimeError(what);
}

// Raw std::_Rb_tree<K, pair<const K, T*>> access: node key K at +0x20,
// mapped pointer at +0x28 (node size 0x30).  `tree` is the _Rb_tree object:
// header +0x08 (root +0x10, leftmost +0x18, rightmost +0x20), count +0x28.
template <class K>
inline K& NodeKey(void* n) {
    return GB_FIELD(K, n, 0x20);
}
inline void*& NodeValue(void* n) {
    return GB_FIELD(void*, n, 0x28);
}

template <class K>
inline void* TreeLowerBound(std::uint8_t* tree, K key) {
    void* header = tree + 0x08;
    void* x = GB_FIELD(void*, tree, 0x10);
    void* y = header;
    while (x != nullptr) {
        if (NodeKey<K>(x) >= key) {
            y = x;
            x = GB_FIELD(void*, x, 0x10);
        } else {
            x = GB_FIELD(void*, x, 0x18);
        }
    }
    return y;
}

// Inlined _M_emplace_hint_unique(pos, key, value): allocates the node,
// _M_get_insert_hint_unique_pos (falling back to the out-of-line
// _M_get_insert_unique_pos `unique_pos`), then inserts or drops the node.
// Returns the resulting iterator.
template <class K>
void* TreeEmplaceHintUnique(std::uint8_t* tree, void* pos, K key, void* value,
                            void* (*unique_pos)(void*, void*, K)) {
    void* header = tree + 0x08;
    void* z = sub_140af2030(0x30);
    NodeKey<K>(z) = key;
    NodeValue(z) = value;
    NodePair res;
    if (pos == header) {
        void* rightmost = GB_FIELD(void*, tree, 0x20);
        if (GB_FIELD(std::uint64_t, tree, 0x28) != 0 && NodeKey<K>(rightmost) < key) {
            res.first = nullptr;
            res.second = rightmost;
        } else {
            unique_pos(&res, tree, key);
        }
    } else if (key < NodeKey<K>(pos)) {
        if (pos == GB_FIELD(void*, tree, 0x18)) {
            res.first = pos;
            res.second = pos;
        } else {
            void* before = sub_140aec1b0(pos);
            if (NodeKey<K>(before) < key) {
                if (GB_FIELD(void*, before, 0x18) == nullptr) {
                    res.first = nullptr;
                    res.second = before;
                } else {
                    res.first = pos;
                    res.second = pos;
                }
            } else {
                unique_pos(&res, tree, key);
            }
        }
    } else if (NodeKey<K>(pos) < key) {
        if (pos == GB_FIELD(void*, tree, 0x20)) {
            res.first = nullptr;
            res.second = pos;
        } else {
            void* after = sub_140aec260(pos);
            if (key < NodeKey<K>(after)) {
                if (GB_FIELD(void*, pos, 0x18) == nullptr) {
                    res.first = nullptr;
                    res.second = pos;
                } else {
                    res.first = after;
                    res.second = after;
                }
            } else {
                unique_pos(&res, tree, key);
            }
        }
    } else {
        res.first = pos;
        res.second = nullptr;
    }
    if (res.second != nullptr) {
        void* parent = res.second;
        bool left = res.first != nullptr || parent == header || key < NodeKey<K>(parent);
        sub_140aecde0(left, z, parent, header);
        GB_FIELD(std::uint64_t, tree, 0x28) += 1;
        return z;
    }
    sub_140af1ff0(z, 0x30);
    return res.first;
}

// Arm-sheet map of the avatar renderer owner (std::map<uint32_t, T*> at
// owner+0x1a0) with a factory std::function<T*(unsigned)> at owner+0x1d0.
// Inlined lower_bound + factory call + lower_bound + _M_emplace_hint_unique.
MapNodeU32* ArmSheetNode(std::uint32_t key, std::uint8_t* owner) {
    std::uint8_t* tree = owner + 0x1a0;
    void* header = tree + 0x08;
    void* it = TreeLowerBound<std::uint32_t>(tree, key);
    if (it == header || key < NodeKey<std::uint32_t>(it)) {
        if (GB_FIELD(void*, owner, 0x1e0) == nullptr) ThrowRuntimeError("Arm sheet state unavailable");
        std::uint32_t arg = key;
        void* value = FnAt<void* (*)(void*, std::uint32_t*)>(owner, 0x1e8)(owner + 0x1d0, &arg);
        if (value == nullptr) ThrowRuntimeError("Arm sheet state unavailable");
        it = TreeLowerBound<std::uint32_t>(tree, key);
        if (it == header || key < NodeKey<std::uint32_t>(it)) {
            void* (*up)(void*, void*, std::uint32_t) = &sub_1407a9fa0;
            void* r = TreeEmplaceHintUnique<std::uint32_t>(tree, it, key, value, up);
            // A dropped node yields res.first; the original throws if that is end().
            if (r == header) ThrowRuntimeError("Arm sheet state unavailable");
            it = r;
        }
    }
    return static_cast<MapNodeU32*>(it);
}

}  // namespace

// 0x1408d3840: std::_Rb_tree<uint64_t, ...>::_M_get_insert_unique_pos.
NodePair* MapU64GetInsertUniquePos(NodePair* result, RbTreeU64* tree, std::uint64_t key) {
    MapNodeU64* header = &tree->header_head;
    MapNodeU64* x = header->parent;
    MapNodeU64* y;
    MapNodeU64* j;
    std::uint64_t jkey;
    if (x != nullptr) {
        bool comp;
        for (;;) {
            y = x;
            jkey = y->key;
            comp = key < jkey;
            x = comp ? y->left : y->right;
            if (x == nullptr) break;
        }
        j = y;
        if (!comp) goto check;
    } else {
        y = header;
    }
    if (y == header->left) {
        result->second = y;
        result->first = nullptr;
        return result;
    }
    j = static_cast<MapNodeU64*>(sub_140aec1b0(y));
    jkey = j->key;
check:
    if (jkey < key) {
        result->second = y;
        result->first = nullptr;
    } else {
        result->second = nullptr;
        result->first = j;
    }
    return result;
}
GB_HOOK(0x1408d3840, gt::world::MapU64GetInsertUniquePos)

// 0x1408d4870: frontpack metadata record (store, begin, index).
std::uint8_t* FrontpackMetaRecord(MetaStore* store, std::uint8_t* begin, std::uint32_t index) {
    std::uint8_t* rec;
    if (!RecordAt(store, begin, index, &rec)) ThrowRuntimeError("Frontpack metadata storage unavailable");
    return rec;
}
GB_HOOK(0x1408d4870, gt::world::FrontpackMetaRecord)

// 0x1408d4900: per-frame scroll of 28-byte entries; entries leaving the
// window are respawned by sub_1408ca6b0 and repositioned.
void ScrollEntriesUpdate(std::uint8_t* self) {
    if (GB_FIELD(std::uint32_t, self, 0x38) == 0) return;
    const float k_lo = GB_G(float, 0x140ccca58);
    const float k_hi = GB_G(float, 0x140ccca5c);
    const float k_respawn = GB_G(float, 0x140ccca60);
    std::uint64_t off = 0;
    std::uint32_t i = 0;
    for (;;) {
        void* app = GB_FIELD(void*, self, 0x08);
        std::uint8_t* entries = GB_FIELD(std::uint8_t*, self, 0x40);
        std::int32_t a5 = GB_FIELD(std::int32_t, self, 0x18);
        std::int32_t a4 = GB_FIELD(std::int32_t, self, 0x14);
        float* view = GB_FIELD(float*, self, 0x58);
        using DeltaFn = float (*)(void*);
        DeltaFn vf = GB_VCALL(float(void*), app, 0xa0);
        float dt;
        if (reinterpret_cast<void*>(vf) == GB_G(void*, 0x140d051f0)) {
            std::uint8_t* fn = static_cast<std::uint8_t*>(
                sub_140408070(static_cast<std::uint8_t*>(app) + 0x90, GB_GP(const char, 0x140ccc73f)));
            if (GB_FIELD(void*, fn, 0x10) == nullptr) sub_140b99cb0();
            dt = FnAt<float (*)(void*)>(fn, 0x18)(fn);
        } else {
            dt = vf(app);
        }
        float v9 = view[9];
        float* rec = reinterpret_cast<float*>(entries + off);
        float r4 = rec[4];
        float pos = dt * rec[2] + rec[0];
        rec[0] = pos;
        float v11 = view[11];
        float lo = (v9 * k_lo * r4 + v11) / r4;
        bool ok = false;
        if (!(lo > pos)) {
            float hi = ((view[13] - v11) * k_hi + v11) / r4;
            ok = hi >= pos;
        }
        ++i;
        off += 0x1c;
        if (!ok) {
            sub_1408ca6b0(rec, app, view, a4, a5);
            float b = view[11];
            rec[0] = ((view[13] - b) * k_respawn + b) / rec[4];
        }
        if (i >= GB_FIELD(std::uint32_t, self, 0x38)) return;
    }
}
GB_HOOK(0x1408d4900, gt::world::ScrollEntriesUpdate)

// 0x1408d4a80: std::function manager of the empty lambda #1 in
// gt::(anonymous)::generic(GenericAvatarRenderObject&, float, float, int,
// unsigned x4, AvatarRenderArmContext&) (functor stored locally).
std::uint64_t GenericLambda1Manager(void** dest, void** source, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140ccd3b0);  // &typeid(lambda)
        return 0;
    }
    if (op == 1) {
        *dest = source;
    } else if (op == 2) {
        *dest = *source;
    }
    return 0;
}
GB_HOOK(0x1408d4a80, gt::world::GenericLambda1Manager)

// 0x1408d4ac0: lambda invoker: fetch a record through the std::function at
// ctx+0x128, run the optional hook at ctx+0x168, then return
// record->fn(+0x08) if set, else the uint32 at record+0.
std::uint64_t GenericLambdaValueInvoke(std::uint8_t** closure) {
    std::uint8_t* ctx = *closure;
    if (GB_FIELD(void*, ctx, 0x138) == nullptr) sub_140b99cb0();
    std::uint8_t* rec = FnAt<std::uint8_t* (*)(void*)>(ctx, 0x140)(ctx + 0x128);
    std::uint8_t* c2 = *closure;
    if (GB_FIELD(void*, c2, 0x178) != nullptr) FnAt<void (*)(void*)>(c2, 0x180)(c2 + 0x168);
    if (GB_FIELD(void*, rec, 0x18) != nullptr)
        return FnAt<std::uint64_t (*)(void*)>(rec, 0x20)(rec + 0x08);
    return GB_FIELD(std::uint32_t, rec, 0x00);
}
GB_HOOK(0x1408d4ac0, gt::world::GenericLambdaValueInvoke)

// 0x1408d4b30: lambda invoker: call ctx+0x20 (required), then return ctx+0x160().
std::uint64_t GenericLambdaChainInvoke(std::uint8_t** closure) {
    std::uint8_t* ctx = *closure;
    if (GB_FIELD(void*, ctx, 0x30) == nullptr) sub_140b99cb0();
    FnAt<void (*)(void*)>(ctx, 0x38)(ctx + 0x20);
    ctx = *closure;
    if (GB_FIELD(void*, ctx, 0x170) == nullptr) sub_140b99cb0();
    return FnAt<std::uint64_t (*)(void*)>(ctx, 0x178)(ctx + 0x160);
}
GB_HOOK(0x1408d4b30, gt::world::GenericLambdaChainInvoke)

// 0x1408d4b80: shirt metadata record from a retained handle.
std::uint8_t* ShirtMetaRecord(const MetaHandle* h) {
    std::uint8_t* rec;
    if (!RecordAt(h->store, h->begin, h->index, &rec)) ThrowRuntimeError("Shirt metadata storage unavailable");
    return rec;
}
GB_HOOK(0x1408d4b80, gt::world::ShirtMetaRecord)

// 0x1408d4c10: arm camera owner = owner->fn(+0x100)(), must be non-null.
void* ArmCameraOwner(std::uint8_t* owner) {
    if (GB_FIELD(void*, owner, 0x110) != nullptr) {
        void* r = FnAt<void* (*)(void*)>(owner, 0x118)(owner + 0x100);
        if (r != nullptr) return r;
    }
    ThrowRuntimeError("Arm camera owner unavailable");
}
GB_HOOK(0x1408d4c10, gt::world::ArmCameraOwner)

// 0x1408d4c90: arm metadata record (store, begin, index).
std::uint8_t* ArmMetaRecord(MetaStore* store, std::uint8_t* begin, std::uint32_t index) {
    std::uint8_t* rec;
    if (!RecordAt(store, begin, index, &rec)) ThrowRuntimeError("Arm metadata unavailable or invalidated");
    return rec;
}
GB_HOOK(0x1408d4c90, gt::world::ArmMetaRecord)

// 0x1408d4d20: arm metadata manager = owner->fn(+0xb0)().
std::uint64_t ArmMetaManager(std::uint8_t* owner) {
    if (GB_FIELD(void*, owner, 0xc0) == nullptr) ThrowRuntimeError("Arm metadata manager unavailable");
    return FnAt<std::uint64_t (*)(void*)>(owner, 0xc8)(owner + 0xb0);
}
GB_HOOK(0x1408d4d20, gt::world::ArmMetaManager)

// 0x1408d4d90: lambda (closure of 8 captured pointers): draw a shirt layer
// with fields 0x24/0x25 of the retained shirt record.
std::uint64_t ShirtLayerDraw(void** cap, std::int32_t base, std::int32_t a3) {
    const MetaHandle* h = static_cast<const MetaHandle*>(cap[0]);
    std::uint8_t* rec;
    if (!RecordAt(h->store, h->begin, h->index, &rec)) ThrowRuntimeError("Shirt metadata storage unavailable");
    std::uint8_t f24 = sub_14073eb40(rec, 0x24);
    std::uint32_t tile = static_cast<std::uint32_t>(base) + *static_cast<std::uint32_t*>(cap[1]) + f24;
    h = static_cast<const MetaHandle*>(cap[0]);
    if (!RecordAt(h->store, h->begin, h->index, &rec)) ThrowRuntimeError("Shirt metadata storage unavailable");
    std::uint8_t f25 = sub_14073eb40(rec, 0x25);
    std::int32_t a10 = *static_cast<std::int32_t*>(cap[6]);
    float y = *static_cast<float*>(cap[4]);
    std::uint64_t a5;
    std::memcpy(&a5, static_cast<std::uint8_t*>(cap[5]) + 0x54, 8);
    float x = *static_cast<float*>(cap[3]);
    void* a1 = *static_cast<void**>(cap[2]);
    std::uint32_t xb, yb;
    std::memcpy(&xb, &x, 4);
    std::memcpy(&yb, &y, 4);
    std::uint64_t pos = static_cast<std::uint64_t>(xb) | (static_cast<std::uint64_t>(yb) << 32);
    return sub_1407a6a30(a1, tile, f25, pos, a5, 2, a3, 0, 0, a10,
                         static_cast<std::uint8_t*>(cap[7]) + 0xe0);
}
GB_HOOK(0x1408d4d90, gt::world::ShirtLayerDraw)

// 0x1408d4f30: robe renderer owner (map at owner+0x88, key = uint32 at self+8).
void* RobeRendererOwner(const std::uint8_t* self, std::uint8_t* owner) {
    return FindOwner(owner, 0x88, &GB_FIELD(const std::uint32_t, self, 0x8), "Robe renderer owner unavailable");
}
GB_HOOK(0x1408d4f30, gt::world::RobeRendererOwner)

// 0x1408d4ff0: arm render data owner (map at owner+0x88, key = uint32 at self+8).
void* ArmRenderDataOwner(const std::uint8_t* self, std::uint8_t* owner) {
    return FindOwner(owner, 0x88, &GB_FIELD(const std::uint32_t, self, 0x8), "Arm render data owner unavailable");
}
GB_HOOK(0x1408d4ff0, gt::world::ArmRenderDataOwner)

// 0x1408d50b0: arm renderer owner (map at owner+0xd8, key = uint32 at self+4).
void* ArmRendererOwner(const std::uint8_t* self, std::uint8_t* owner) {
    return FindOwner(owner, 0xd8, &GB_FIELD(const std::uint32_t, self, 0x4), "Arm renderer owner unavailable");
}
GB_HOOK(0x1408d50b0, gt::world::ArmRendererOwner)

// 0x1408d5170: arm sheet state for `key`, created on demand.
void* ArmSheetState(std::uint32_t key, std::uint8_t* owner) {
    MapNodeU32* it = ArmSheetNode(key, owner);
    if (it->value == nullptr) ThrowRuntimeError("Arm sheet state unavailable");
    return it->value;
}
GB_HOOK(0x1408d5170, gt::world::ArmSheetState)

// 0x1408d5610: set the arm sheet frame (key = uint32 at self+0x60) and push
// it through the sheet's change callback and the smoothing provider.
void ArmSheetSetFrame(const std::uint8_t* self, std::uint32_t frame, std::uint8_t flag, std::uint8_t* owner) {
    std::uint32_t key = GB_FIELD(std::uint32_t, self, 0x60);
    MapNodeU32* it = ArmSheetNode(key, owner);
    std::uint8_t* state = static_cast<std::uint8_t*>(it->value);
    if (state == nullptr) ThrowRuntimeError("Arm sheet state unavailable");
    GB_FIELD(std::uint32_t, state, 0x0) = frame;
    if (GB_FIELD(void*, state, 0x18) != nullptr) {
        std::uint32_t arg = frame;
        FnAt<void (*)(void*, std::uint32_t*)>(state, 0x20)(state + 0x8, &arg);
    }
    if (GB_FIELD(void*, owner, 0x200) == nullptr) ThrowRuntimeError("Arm smoothing provider unavailable");
    std::uint32_t karg = key;
    std::uint8_t farg = flag;
    FnAt<void (*)(void*, std::uint32_t*, std::uint8_t*)>(owner, 0x208)(owner + 0x1f0, &karg, &farg);
}
GB_HOOK(0x1408d5610, gt::world::ArmSheetSetFrame)

namespace {
inline float BitsToFloat(std::uint32_t b) {
    float f;
    std::memcpy(&f, &b, 4);
    return f;
}
inline std::uint64_t PackFloats(float lo, float hi) {
    std::uint32_t a, b;
    std::memcpy(&a, &lo, 4);
    std::memcpy(&b, &hi, 4);
    return static_cast<std::uint64_t>(a) | (static_cast<std::uint64_t>(b) << 32);
}
// Frame count of an arm sheet state: state->fn(+0x28)() if set, else +4.
inline std::int32_t SheetFrames(std::uint8_t* st) {
    if (GB_FIELD(void*, st, 0x38) != nullptr) return FnAt<std::int32_t (*)(void*)>(st, 0x40)(st + 0x28);
    return GB_FIELD(std::int32_t, st, 0x4);
}
}  // namespace

// 0x1408d5b20: draw the arm sleeve (and for sleeve kinds 0/2/4/6/10 the
// second sleeve frame) of the arm render data `self`.
void ArmSleeveDraw(std::uint8_t* self, float a2, float a3, float a4, float a5, std::int32_t a6,
                   std::uint32_t a7, std::uint64_t* a8, std::uint8_t a9, std::uint8_t* owner) {
    if (static_cast<std::uint8_t>(a7) <= 0xe0) return;
    if (GB_FIELD(std::uint16_t, sub_1408d4ff0(self, owner), 0xa) == 0) return;
    if (GB_FIELD(void*, owner, 0xc0) == nullptr) ThrowRuntimeError("Arm metadata manager unavailable");
    std::uint8_t* mgr = FnAt<std::uint8_t* (*)(void*)>(owner, 0xc8)(owner + 0xb0);
    std::uint8_t* rd = static_cast<std::uint8_t*>(sub_1408d4ff0(self, owner));
    MetaStore* store = GB_FIELD(MetaStore*, mgr, 0x8);
    std::uint8_t* rec;
    if (store == nullptr || !RecordAt(store, store->begin, GB_FIELD(std::uint16_t, rd, 0xa), &rec))
        ThrowRuntimeError("Arm metadata unavailable or invalidated");
    std::int32_t kind = sub_14073eba0(rec, 8);
    if (kind == 1) return;
    std::uint8_t* begin2 = nullptr;
    std::uint8_t* mgr2 = static_cast<std::uint8_t*>(sub_1408d4d20(owner));
    std::uint32_t idx2 = static_cast<std::uint32_t>(GB_FIELD(std::uint16_t, sub_1408d4ff0(self, owner), 0xa)) + 1;
    MetaStore* store2 = GB_FIELD(MetaStore*, mgr2, 0x8);
    if (store2 != nullptr) begin2 = store2->begin;
    sub_1408d4c10(owner);
    const float k7 = GB_G(float, 0x140ccd424);
    const float k14 = GB_G(float, 0x140ccd3c0);
    float e68 = BitsToFloat(sub_14073e870(self + 0x68));
    float e64 = BitsToFloat(sub_14073e870(self + 0x64));
    std::uint64_t pos = PackFloats(k7 * e64 + a2 + e64 * k14 * a4, a3 - k14 * e68);
    std::uint32_t sheet = GB_FIELD(std::uint32_t, sub_1408d50b0(self, owner), 0x60);
    std::int32_t frames = SheetFrames(static_cast<std::uint8_t*>(sub_1408d5170(sheet, owner)));
    if (store2 == nullptr) ThrowRuntimeError("Arm metadata unavailable or invalidated");
    std::uint8_t* begin2b = store2->begin;
    if (begin2 != begin2b || !RecordAt(store2, begin2b, idx2, &rec))
        ThrowRuntimeError("Arm metadata unavailable or invalidated");
    std::int32_t color = sub_1405c4660(static_cast<std::uint32_t>(sub_14073eba0(rec, 0x48)), a7);
    float scale = a5 * GB_FIELD(float, sub_1408d4ff0(self, owner), 0x16c);
    if (frames == 0) ThrowRuntimeError("Arm sleeve has zero frame divisor");
    std::int64_t n = static_cast<std::int64_t>(kind);
    std::int64_t d = static_cast<std::int64_t>(frames);
    sub_1407a6de0(sheet, static_cast<std::uint32_t>(n % d), static_cast<std::uint32_t>(n / d), pos, *a8, color,
                  scale, 0x3f80000000000000ull, a6, 0, owner + 0x100);
    if (kind != 10 && (static_cast<std::uint32_t>(kind) & 0xfffffff9u) != 0) return;
    sub_1408d4c10(owner);
    e68 = BitsToFloat(sub_14073e870(self + 0x68));
    e64 = BitsToFloat(sub_14073e870(self + 0x64));
    pos = PackFloats(k7 * e64 + a2 + e64 * k14 * a4, a3 - k14 * e68);
    if (a9 == 0) sheet = GB_FIELD(std::uint32_t, sub_1408d50b0(self, owner), 0x60);
    frames = SheetFrames(static_cast<std::uint8_t*>(sub_1408d5170(sheet, owner)));
    rec = static_cast<std::uint8_t*>(sub_1408d4c90(store2, begin2b, idx2));
    color = sub_1405c4660(static_cast<std::uint32_t>(sub_14073eba0(rec, 0x4c)), a7);
    scale = a5 * GB_FIELD(float, sub_1408d4ff0(self, owner), 0x16c);
    if (frames == 0) ThrowRuntimeError("Arm sleeve has zero frame divisor");
    std::int64_t n2 = static_cast<std::int64_t>(static_cast<std::uint32_t>(kind + 1));
    d = static_cast<std::int64_t>(frames);
    sub_1407a6de0(sheet, static_cast<std::uint32_t>(n2 % d), static_cast<std::uint32_t>(n2 / d), pos, *a8, color,
                  scale, 0x3f80000000000000ull, a6, 0, owner + 0x100);
}
GB_HOOK(0x1408d5b20, gt::world::ArmSleeveDraw)

// 0x1408d9850: lambda: tile id under the midpoint of two packed float pairs
// of the (possibly redirected) avatar object.
std::uint32_t WindJetTileId(void** cap) {
    std::uint8_t* ctx = static_cast<std::uint8_t*>(cap[0]);
    if (GB_FIELD(void*, ctx, 0x30) == nullptr) ThrowRuntimeError("Wind/jet tile map unavailable");
    std::uint32_t* map = FnAt<std::uint32_t* (*)(void*)>(ctx, 0x38)(ctx + 0x20);
    std::uint8_t* obj = static_cast<std::uint8_t*>(cap[1]);
    std::uint8_t* o = GB_FIELD(std::uint8_t*, obj, 0x1200);
    if (o == nullptr) o = obj;
    const float half = GB_G(float, 0x140ccd4e0);
    float f_dec, f_df0, f_df4, f_df8;
    std::memcpy(&f_dec, o + 0xdec, 4);
    std::memcpy(&f_df0, o + 0xdf0, 4);
    std::memcpy(&f_df4, o + 0xdf4, 4);
    std::memcpy(&f_df8, o + 0xdf8, 4);
    float x = (f_dec + f_df4) * half;
    float y = (f_df0 + f_df8) * half;
    ctx = static_cast<std::uint8_t*>(cap[0]);
    if (GB_FIELD(void*, ctx, 0x50) != nullptr) FnAt<void (*)(void*)>(ctx, 0x58)(ctx + 0x40);
    void* tile = sub_14079c0b0(map[0], map[1], GB_FIELD(std::uint64_t, map, 0x8), x, y);
    if (tile == nullptr) ThrowRuntimeError("Original wind/jet tile dereference unavailable");
    return GB_FIELD(std::uint16_t, tile, 0x14);
}
GB_HOOK(0x1408d9850, gt::world::WindJetTileId)

// 0x1408dbc00: lambda (closure of 14 captured pointers): draw the front base
// sleeve frame.  The sheet state comes from a std::map<uint64_t, T*> at
// owner+0x2f8 with factory std::function at owner+0x328.
std::uint64_t FrontBaseSleeveDraw(void** cap, std::int32_t a2) {
    std::uint8_t* ctx = *static_cast<std::uint8_t**>(cap[0]);
    if (GB_FIELD(void*, ctx, 0xf0) == nullptr ||
        FnAt<void* (*)(void*)>(ctx, 0xf8)(ctx + 0xe0) == nullptr)
        ThrowRuntimeError("Front base camera unavailable");
    void** c1 = static_cast<void**>(cap[1]);
    const float k7 = GB_G(float, 0x140ccd424);
    const float k14 = GB_G(float, 0x140ccd3c0);
    std::uint8_t* tree_owner = static_cast<std::uint8_t*>(cap[4]);
    std::uint8_t* o = static_cast<std::uint8_t*>(c1[0]);
    float o54 = GB_FIELD(float, o, 0x54);
    float x = k7 * o54 + *static_cast<float*>(c1[1]) + o54 * k14 * *static_cast<float*>(cap[2]);
    float y = *static_cast<float*>(c1[2]) - k14 * GB_FIELD(float, o, 0x58);
    std::uint64_t key = GB_FIELD(std::uint32_t, cap[3], 0x60);
    std::uint64_t pos = PackFloats(x, y);
    std::uint8_t* tree = tree_owner + 0x2f8;
    void* header = tree + 0x08;
    void* it = TreeLowerBound<std::uint64_t>(tree, key);
    if (it == header || key < NodeKey<std::uint64_t>(it)) {
        if (GB_FIELD(void*, tree_owner, 0x338) == nullptr) ThrowRuntimeError("Front base sleeve divisor unavailable");
        std::uint64_t arg = key;
        void* value = FnAt<void* (*)(void*, std::uint64_t*)>(tree_owner, 0x340)(tree_owner + 0x328, &arg);
        it = header;
        if (value != nullptr) {
            it = TreeLowerBound<std::uint64_t>(tree, key);
            if (it == header || key < NodeKey<std::uint64_t>(it)) {
                void* (*up)(void*, void*, std::uint64_t) = &sub_1407d28c0;
                it = TreeEmplaceHintUnique<std::uint64_t>(tree, it, key, value, up);
            }
        }
        if (it == static_cast<std::uint8_t*>(cap[4]) + 0x300) ThrowRuntimeError("Front base sleeve divisor unavailable");
    }
    std::uint8_t* st = static_cast<std::uint8_t*>(NodeValue(it));
    if (st == nullptr) ThrowRuntimeError("Front base sleeve divisor unavailable");
    std::int64_t frames;
    if (GB_FIELD(void*, st, 0x38) == nullptr) {
        frames = GB_FIELD(std::int32_t, st, 0x4);
        if (static_cast<std::int32_t>(frames) == 0) ThrowRuntimeError("Front base sleeve divisor unavailable");
    } else {
        if (FnAt<std::int32_t (*)(void*)>(st, 0x40)(st + 0x28) == 0)
            ThrowRuntimeError("Front base sleeve divisor unavailable");
        st = static_cast<std::uint8_t*>(NodeValue(it));
        if (GB_FIELD(void*, st, 0x38) == nullptr)
            frames = GB_FIELD(std::int32_t, st, 0x4);
        else
            frames = FnAt<std::int32_t (*)(void*)>(st, 0x40)(st + 0x28);
    }
    std::uint32_t index = *static_cast<std::uint32_t*>(cap[6]);
    MetaStore* store = *static_cast<MetaStore**>(cap[5]);
    std::uint8_t* rec;
    if (store == nullptr || !RecordAt(store, store->begin, index, &rec))
        ThrowRuntimeError("Front base metadata unavailable");
    std::int32_t raw = sub_14073eba0(rec, a2 == 0 ? 0x48 : 0x4c);
    std::uint8_t* owner = static_cast<std::uint8_t*>(cap[4]);
    if (GB_FIELD(void*, owner, 0x398) != nullptr) {
        std::uint32_t extra = *static_cast<std::uint32_t*>(cap[7]);
        std::int32_t c = raw;
        FnAt<void (*)(void*, std::int32_t*, std::uint32_t*)>(owner, 0x3a0)(owner + 0x388, &c, &extra);
    }
    std::int32_t color = sub_1405c4660(static_cast<std::uint32_t>(raw), *static_cast<std::uint32_t*>(cap[7]));
    void** c9 = static_cast<void**>(cap[9]);
    float scale = *static_cast<float*>(cap[8]);
    std::uint8_t* fn = static_cast<std::uint8_t*>(c9[0]);
    std::uint32_t farg = GB_FIELD(std::uint32_t, c9[1], 0x3c);
    if (GB_FIELD(void*, fn, 0x10) == nullptr) sub_140b99cb0();
    void* src = FnAt<void* (*)(void*, std::uint32_t*)>(fn, 0x18)(fn, &farg);
    scale = scale * BitsToFloat(sub_1407ca770(src, 0xe58));
    std::int64_t n = static_cast<std::int64_t>(a2 + *static_cast<std::int32_t*>(cap[10]));
    return sub_1407a6de0(key, static_cast<std::uint32_t>(n % frames), static_cast<std::uint32_t>(n / frames), pos,
                         *static_cast<std::uint64_t*>(cap[11]), color, scale, 0x3f80000000000000ull,
                         *static_cast<std::int32_t*>(cap[12]), 0, static_cast<std::uint8_t*>(cap[13]) + 0xe0);
}
GB_HOOK(0x1408dbc00, gt::world::FrontBaseSleeveDraw)

// 0x1408dc2f0: held item retained record (store +0x28, begin +0x30, index +0x18).
std::uint8_t* HeldItemRecord(const std::uint8_t* self) {
    std::uint8_t* rec;
    if (!RecordAt(GB_FIELD(MetaStore*, self, 0x28), GB_FIELD(std::uint8_t*, self, 0x30),
                  GB_FIELD(std::uint32_t, self, 0x18), &rec))
        ThrowRuntimeError("Held item retained record unavailable");
    return rec;
}
GB_HOOK(0x1408dc2f0, gt::world::HeldItemRecord)

}  // namespace gt::world
