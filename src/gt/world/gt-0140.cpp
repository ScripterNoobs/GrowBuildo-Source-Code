// Batch gt-0140 (index 139): NativeWorldView lambda managers/invokers, the
// std::_Rb_tree / std::vector / std::deque helpers they instantiate, a
// world-object member teardown and the App-singleton field getters.
// Translated from text/chunks/14024e4c0.asm (0x140250250..0x1402541d4) and
// the ida-full Hex-Rays output; every function was re-read in the assembly.
//
// libstdc++ layouts used here (GCC 16):
//   std::function: _Any_data (16 bytes), _M_manager at +0x10, _M_invoker +0x18.
//   _Rb_tree: comparator +0x00, header +0x08 (root +0x10, leftmost +0x18,
//             rightmost +0x20), node count +0x28.
//   _Rb_tree_node: left +0x10, right +0x18, value (key first) at +0x20.
//   std::__cxx11::string: ptr +0, length +8, local buffer / capacity +0x10.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_inventory.hpp>

extern "C" {
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* ex);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* tinfo, void (*dtor)(void*));  // __cxa_throw
void sub_140abd5c0(void* self, const char* what);                 // std::runtime_error(const char*)
void sub_140abd840(void* self);                                   // ~runtime_error
void sub_140aa5ba0(void* self, const char* what);                 // std::logic_error(const char*)
void sub_140aa5e20(void* self);                                   // ~logic_error
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call
[[noreturn]] void sub_140b99a30(const char* what);                // std::__throw_length_error
void* sub_140aec1b0(void* node);                                  // _Rb_tree_decrement
void* sub_140aec260(void* node);                                  // _Rb_tree_increment
void sub_140aecde0(bool left, void* node, void* parent, void* header);  // _Rb_tree_insert_and_rebalance
void* sub_140aec890(void* node, void* header);                    // _Rb_tree_rebalance_for_erase
void sub_1402393d0(void* dst, const void* src);                   // std::function copy constructor
void sub_1405d4b90(void* obj, std::uint32_t flag);
void* sub_140241220(void* tree, void* hint, std::uint32_t** keyref);  // map<u32,..>::_M_emplace_hint_unique
void* sub_14035d420(void* obj, std::uint32_t id);
void sub_1405e01a0(void* sprite, float f2, float f3, std::uint32_t a4, std::uint32_t a5,
                   std::uint64_t* p6, std::uint32_t a7, std::uint32_t a8, float a9,
                   std::uint64_t* p10, std::uint32_t a11, std::uint32_t a12, std::uint64_t a13,
                   void* a14);
std::uint64_t sub_140191930(void* a1, std::uint32_t a2, float a3, void* a4, std::uint32_t a5);
float sub_140240320(void* a1, void* pair);
void* sub_1407cda80(void* obj);
std::uint8_t* sub_140008d50();                                    // lazily created app object
std::uint8_t* sub_14030d300();
void* sub_1407926c0(void* out, void* in, void* arg);              // returns std::string by hidden ptr
void sub_140281fe0(void* out_pair, void* tree, void* hint, std::int32_t key);  // _M_get_insert_hint_unique_pos
void sub_140284ee0(void* p);
void sub_140077ce0(void* counted);                                // _Sp_counted_base::_M_release_last_use_cold
void sub_1407c73b0(void* self);                                   // devirtualised deleting dtor
void sub_1407c7e80(void* self, std::uint64_t a, std::uint32_t b);
void sub_1400111d0(void* app);                                    // App::App (0x115f0 bytes)
}

namespace gt::world {

namespace {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using i32 = std::int32_t;
using u64 = std::uint64_t;
using gt::inventory::CxxString;

template <class T>
inline T& F(void* base, std::uint64_t off) {
    return GB_FIELD(T, base, off);
}

// --- exceptions -------------------------------------------------------------

struct ExceptionAllocGuard {
    void* obj;
    ~ExceptionAllocGuard() {
        if (obj != nullptr) sub_140af2410(obj);
    }
};

// __cxa_allocate_exception(16); ctor(ex, what); __cxa_throw(ex, *tinfo_slot, dtor)
// with __cxa_free_exception when the constructor throws.
[[noreturn]] inline void ThrowStd(void (*ctor)(void*, const char*), const char* what, void* tinfo,
                                  void (*dtor)(void*)) {
    void* ex = sub_140af2120(0x10);
    {
        ExceptionAllocGuard g{ex};
        ctor(ex, what);
        g.obj = nullptr;
    }
    sub_140af2760(ex, tinfo, dtor);
}

[[noreturn]] inline void ThrowLogicError(const char* what) {
    ThrowStd(&sub_140aa5ba0, what, *GB_GP(void*, 0x140d06a10), &sub_140aa5e20);
}

[[noreturn]] inline void ThrowRuntimeError(const char* what) {
    ThrowStd(&sub_140abd5c0, what, *GB_GP(void*, 0x140d06a80), &sub_140abd840);
}

// --- std::function ----------------------------------------------------------

// std::function<R()>::operator()(): empty check then invoker(&_M_functor).
inline u64 CallFunction0(u8* fn) {
    if (F<void*>(fn, 0x10) == nullptr) sub_140b99cb0();
    return F<u64 (*)(void*)>(fn, 0x18)(fn);
}

// ~std::function (manager(functor, functor, __destroy_functor)).
inline void DestroyFunction(u8* fn) {
    auto mgr = F<void (*)(void*, void*, int)>(fn, 0x10);
    if (mgr != nullptr) mgr(fn, fn, 3);
}

// --- std::string ------------------------------------------------------------

inline void DisposeString(CxxString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->capacity + 1);
}

struct StringGuard {
    CxxString* s;
    ~StringGuard() { DisposeString(s); }
};

// --- _Rb_tree helpers -------------------------------------------------------

inline u8*& Left(u8* n) { return F<u8*>(n, 0x10); }
inline u8*& Right(u8* n) { return F<u8*>(n, 0x18); }
template <class K>
inline K& Key(u8* n) {
    return F<K>(n, 0x20);
}

struct InsertPos {
    u8* first;   // x (or existing node when second == nullptr)
    u8* second;  // parent for insertion
};

// _Rb_tree::_M_get_insert_unique_pos(k)
template <class K>
inline InsertPos GetInsertUniquePos(u8* tree, K k) {
    u8* header = tree + 8;
    u8* x = F<u8*>(tree, 0x10);
    u8* y = header;
    bool comp = true;
    while (x != nullptr) {
        y = x;
        comp = k < Key<K>(x);
        x = comp ? Left(x) : Right(x);
    }
    u8* j = y;
    if (comp) {
        if (j == F<u8*>(tree, 0x18)) return {x, y};
        j = static_cast<u8*>(sub_140aec1b0(j));
    }
    if (Key<K>(j) < k) return {x, y};
    return {j, nullptr};
}

// _Rb_tree::_M_get_insert_hint_unique_pos(pos, k)
template <class K>
inline InsertPos GetInsertHintUniquePos(u8* tree, u8* pos, K k) {
    u8* header = tree + 8;
    if (pos == header) {
        if (F<u64>(tree, 0x28) != 0 && Key<K>(F<u8*>(tree, 0x20)) < k)
            return {nullptr, F<u8*>(tree, 0x20)};
        return GetInsertUniquePos<K>(tree, k);
    }
    if (k < Key<K>(pos)) {
        if (pos == F<u8*>(tree, 0x18)) return {pos, pos};
        u8* before = static_cast<u8*>(sub_140aec1b0(pos));
        if (Key<K>(before) < k) {
            if (Right(before) == nullptr) return {nullptr, before};
            return {pos, pos};
        }
        return GetInsertUniquePos<K>(tree, k);
    }
    if (Key<K>(pos) < k) {
        if (pos == F<u8*>(tree, 0x20)) return {nullptr, F<u8*>(tree, 0x20)};
        u8* after = static_cast<u8*>(sub_140aec260(pos));
        if (k < Key<K>(after)) {
            if (Right(pos) == nullptr) return {nullptr, pos};
            return {after, after};
        }
        return GetInsertUniquePos<K>(tree, k);
    }
    return {pos, nullptr};
}

// _Rb_tree::_M_emplace_hint_unique(pos, piecewise_construct, tuple<const K&>, tuple<>)
// for a node of NodeSize bytes whose mapped value is value-initialised by init.
template <class K, u64 NodeSize, class Init>
inline u8* EmplaceHintUnique(u8* tree, u8* hint, K* const* keyref, Init init) {
    u8* z = static_cast<u8*>(sub_140af2030(NodeSize));
    init(z);
    K k = **keyref;
    Key<K>(z) = k;
    InsertPos res = GetInsertHintUniquePos<K>(tree, hint, k);
    if (res.second != nullptr) {
        u8* header = tree + 8;
        bool left = res.first != nullptr || res.second == header || k < Key<K>(res.second);
        sub_140aecde0(left, z, res.second, header);
        ++F<u64>(tree, 0x28);
        return z;
    }
    sub_140af1ff0(z, NodeSize);
    return res.first;
}

// _Rb_tree::_M_erase(x) for trivially destructible 0x30-byte nodes.
inline void EraseTrivial30(u8* x, void (*self)(u8*)) {
    while (x != nullptr) {
        self(Right(x));
        u8* y = Left(x);
        sub_140af1ff0(x, 0x30);
        x = y;
    }
}

// map<u32, TileStats>::operator[](key) on the world object (tree +0x2a0).
inline u8* TileStatsAt(u8* world, u16 id) {
    u32 key = id;
    u8* header = world + 0x2a8;
    u8* x = F<u8*>(world, 0x2b0);
    u8* y = header;
    while (x != nullptr) {
        if (Key<u32>(x) < key) {
            x = Right(x);
        } else {
            y = x;
            x = Left(x);
        }
    }
    if (y == header || key < Key<u32>(y)) {
        u32* kp = &key;
        y = static_cast<u8*>(sub_140241220(world + 0x2a0, y, &kp));
    }
    return y;
}

// Lookup in map<u32, T*> at obj+0x388; nullptr when the key is absent.
inline void* LookupObj388(u8* obj, u32 key) {
    u8* x = F<u8*>(obj, 0x390);
    if (x == nullptr) return nullptr;
    u8* header = obj + 0x388;
    u8* y = header;
    while (x != nullptr) {
        if (Key<u32>(x) < key) {
            x = Right(x);
        } else {
            y = x;
            x = Left(x);
        }
    }
    if (y != header && key >= Key<u32>(y)) return F<void*>(y, 0x28);
    return nullptr;
}

// Shared sprite-draw call (inlined twice in the original).
inline void DrawSprite(void* sprite, u8* p, u64 a13) {
    alignas(16) u64 extra[2] = {0, 0};
    u64 v18 = F<u64>(p, 0x18);
    u64 v2c = F<u64>(p, 0x2c);
    sub_1405e01a0(sprite, F<float>(p, 0x10), F<float>(p, 0x14), F<u32>(p, 0x8), F<u32>(p, 0xc), &v18,
                  F<u32>(p, 0x20), F<u32>(p, 0x24), F<float>(p, 0x28), &v2c,
                  F<u32>(p, 0x34) != 0 ? 1u : 0u, F<u32>(p, 0x38) != 0 ? 1u : 0u, a13, extra);
}

// --- App singleton ----------------------------------------------------------

struct AppAllocGuard {
    void* p;
    ~AppAllocGuard() {
        if (p != nullptr) sub_140af1ff0(p, 0x115f0);
    }
};

// Lazily constructed App object through the .refptr slot 0x140d04b70.
inline u8* AppSingleton() {
    u8* app = *GB_G(u8**, 0x140d04b70);
    if (app == nullptr) {
        app = static_cast<u8*>(sub_140af2030(0x115f0));
        {
            AppAllocGuard g{app};
            sub_1400111d0(app);
            g.p = nullptr;
        }
        *GB_G(u8**, 0x140d04b70) = app;
    }
    return app;
}

// _Sp_counted_base<_S_atomic>::_M_release()
inline void ReleaseShared(u8* cb) {
    if (F<u64>(cb, 8) == 0x100000001ull) {
        F<u64>(cb, 8) = 0;
        GB_VCALL(void(void*), cb, 0x10)(cb);
        GB_VCALL(void(void*), cb, 0x18)(cb);
    } else if (__atomic_sub_fetch(&F<i32>(cb, 8), 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(cb);
    }
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x140250250: manager, NativeWorldView::DrawSilkwormTile(gt::WorldTileData&,
// gt::ItemDatabase const&, bool)::{lambda(gt::WorldCameraImage const&)#1}.
// Heap functor of 0x28 bytes: std::function (+0x00) and a u64 (+0x20).
bool DrawSilkwormTile_CameraImageLambda_Manager(void** dest, void** src, int op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140bfbce8);
        return false;
    }
    if (op == 1) {
        *dest = *src;
    } else if (op == 2) {
        u8* from = static_cast<u8*>(*src);
        u8* to = static_cast<u8*>(sub_140af2030(0x28));
        {
            struct NodeGuard {
                void* p;
                ~NodeGuard() {
                    if (p != nullptr) sub_140af1ff0(p, 0x28);
                }
            } g{to};
            sub_1402393d0(to, from);
            g.p = nullptr;
        }
        F<u64>(to, 0x20) = F<u64>(from, 0x20);
        *dest = to;
    } else if (op == 3) {
        u8* p = static_cast<u8*>(*dest);
        if (p != nullptr) {
            DestroyFunction(p);
            sub_140af1ff0(p, 0x28);
        }
    }
    return false;
}

// 0x140250320: invoker; refreshes fields of the object at world+0x1900 from
// the app object and calls its std::function (+0x00) with the texture name
// resolved from "game/seed.rttex".
u32 SeedTextureLambda_Invoke(u8** functor) {
    u8* obj = F<u8*>(*functor, 0x1900);
    F<u32>(obj, 0x1a8) = F<u32>(sub_140008d50(), 0x1cc);
    F<u8>(obj, 0x146) = F<u8>(sub_140008d50(), 0xe570);
    F<u32>(obj, 0x138) = F<u32>(sub_140008d50(), 0xe598);
    u8 b = F<u8>(sub_14030d300(), 0x90);
    CxxString name;
    name.ptr = name.buf;
    name.length = 0xf;
    std::memcpy(name.buf, "game/seed.rttex", 15);
    name.buf[15] = 0;
    F<u8>(obj, 0x145) = b;
    StringGuard g_name{&name};
    CxxString path;
    sub_1407926c0(&path, &name, obj + 0x140);
    StringGuard g_path{&path};
    u8 flag = 0;
    if (F<void*>(obj, 0x10) == nullptr) sub_140b99cb0();
    return F<u32 (*)(void*, CxxString*, u8*)>(obj, 0x18)(obj, &path, &flag);
}

// 0x140250450: invoker of a lambda(unsigned, bool): looks the id up in the
// map at world->+0x1900 +0x388 and calls 0x1405d4b90(value-or-null, flag).
void ObjMapLambda_Invoke(u8** functor, u32* id, u8* flag) {
    u8* obj = F<u8*>(*functor, 0x1900);
    u32 f = *flag;
    void* v = LookupObj388(obj, *id);
    sub_1405d4b90(v, f);
}

// 0x1402504d0: identical second instance.
void ObjMapLambda2_Invoke(u8** functor, u32* id, u8* flag) {
    u8* obj = F<u8*>(*functor, 0x1900);
    u32 f = *flag;
    void* v = LookupObj388(obj, *id);
    sub_1405d4b90(v, f);
}

// 0x140250550: invoker; calls the captured std::function<void()> and, when
// tile statistics are enabled (world +0x848), counts one hit (+0x34) for the
// tile's item id (u16 at tile+2).
void CountedCallLambda_Invoke(u8*** functor) {
    u8** cap = *functor;
    CallFunction0(cap[0]);
    u8* world = cap[1];
    if (F<u8>(world, 0x848) == 0) return;
    u8* node = TileStatsAt(world, F<u16>(cap[2], 2));
    ++F<i32>(node, 0x34);
}

// 0x140250620: invoker returning the owner record (+0x24 of the entry found
// by 0x1407cda80) of the object at world->+0x1900.
void* OwnerRecordLambda_Invoke(u8** functor) {
    u8* obj = F<u8*>(*functor, 0x1900);
    if (F<u64>(F<u8*>(obj, 0x120), 8) != F<u64>(obj, 0x128))
        ThrowRuntimeError(GB_GP(const char, 0x140bf8668));  // "avatar resource metadata owner replaced"
    u8* r = static_cast<u8*>(sub_1407cda80(obj + 0x20));
    if (F<u8>(r, 0x20) == 0)
        ThrowLogicError(GB_GP(const char, 0x140bf8690));  // "native tree fruit dinosaur owner unavailable"
    return r + 0x24;
}

// 0x1402506e0: invoker; draws one sprite part described by `part` and counts
// one hit (+0x34) in the tile statistics.  Functor (local): {world, tile}.
void DrawSpriteLambda_Invoke(u8** functor, u8* part) {
    void* sprite = sub_14035d420(F<u8*>(functor[0], 0x1900), F<u32>(part, 0));
    if (sprite == nullptr)
        ThrowLogicError(GB_GP(const char, 0x140bf86c0));  // "tree dinosaur sprite unavailable"
    DrawSprite(sprite, part, 0);
    u8* world = functor[0];
    if (F<u8>(world, 0x848) == 0) return;
    u8* node = TileStatsAt(world, F<u16>(functor[1], 2));
    ++F<i32>(node, 0x34);
}

// 0x1402508a0: invoker; draws a sprite part with an extra u64 argument, bumps
// world +0x18f8 when the captured bool is set and records the part in the
// tile statistics.  Heap functor: {world, bool*, tile}.
void DrawSpriteCountedLambda_Invoke(u8*** functor, u8* part, u64* arg) {
    u8** cap = *functor;
    u64 a13 = *arg;
    void* sprite = sub_14035d420(F<u8*>(cap[0], 0x1900), F<u32>(part, 0));
    if (sprite == nullptr)
        ThrowLogicError(GB_GP(const char, 0x140bf86e8));  // "native tree SDK surface unavailable"
    DrawSprite(sprite, part, a13);
    u8* world = cap[0];
    if (*cap[1] != 0) ++F<i32>(world, 0x18f8);
    if (F<u8>(world, 0x848) == 0) return;
    u8* node = TileStatsAt(world, F<u16>(cap[2], 2));
    ++F<i32>(node, 0x2c);
    u32 idx = F<u32>(part, 0xc) != 0x13 ? 1u : 0u;
    F<u32>(node, 0x24 + 4 * static_cast<u64>(idx + 8)) = F<u32>(part, 0x18);
    F<u32>(node, 0x24 + 4 * static_cast<u64>(idx + 10)) = F<u32>(part, 0x8);
}

// 0x140250a80: invoker forwarding to 0x140191930 (tail call).
u64 ForwardLambda_Invoke(void** functor, void* /*unused*/, u32* a, float* b, void* c, u32* d) {
    return sub_140191930(*functor, *a, *b, c, *d);
}

// 0x140250ab0: invoker; evaluates 0x140240320(item, {item, fn()}) and stores
// the result (+0x3c) and item +0x58 (+0x38) in the tile statistics.
void ItemValueLambda_Invoke(u8*** functor, u8* item) {
    u8** cap = *functor;
    u64 r = CallFunction0(cap[0]);
    u64 pair[2] = {reinterpret_cast<u64>(item), r};
    float v = sub_140240320(item, pair);
    u8* world = cap[1];
    if (F<u8>(world, 0x848) == 0) return;
    u8* node = TileStatsAt(world, F<u16>(cap[2], 2));
    i32 w = F<i32>(item, 0x58);
    F<float>(node, 0x3c) = v;
    F<i32>(node, 0x38) = w;
}

// 0x140250bb0: map<int, u64>::_M_emplace_hint_unique (node 0x30).
u8* MapInt30_EmplaceHint(u8* tree, u8* hint, i32* const* keyref) {
    return EmplaceHintUnique<i32, 0x30>(tree, hint, keyref,
                                        [](u8* z) { F<u64>(z, 0x28) = 0; });
}

// 0x140250ee0: set<unsigned>::insert(key) (node 0x28, result unused).
void SetU32_Insert(u8* tree, u32* keyp) {
    u32 k = *keyp;
    u8* header = tree + 8;
    u8* x = F<u8*>(tree, 0x10);
    u8* y;
    bool left;
    if (x != nullptr) {
        bool comp;
        u32 ky;
        for (;;) {
            ky = Key<u32>(x);
            comp = k < ky;
            u8* next = comp ? Left(x) : Right(x);
            if (next == nullptr) break;
            x = next;
        }
        y = x;
        if (comp) {
            if (F<u8*>(tree, 0x18) != y) {
                ky = Key<u32>(static_cast<u8*>(sub_140aec1b0(y)));
                if (ky >= k) return;
            }
        } else if (ky >= k) {
            return;
        }
        left = true;
        if (y != header) left = k < Key<u32>(y);
    } else {
        if (header != F<u8*>(tree, 0x18)) {
            if (Key<u32>(static_cast<u8*>(sub_140aec1b0(header))) >= k) return;
        }
        y = header;
        left = true;
    }
    u8* z = static_cast<u8*>(sub_140af2030(0x28));
    Key<u32>(z) = k;
    sub_140aecde0(left, z, y, header);
    ++F<u64>(tree, 0x28);
}

// 0x140250fd0: _Rb_tree::_M_erase (0x30-byte nodes).
void RbErase30_A(u8* x) { EraseTrivial30(x, &RbErase30_A); }

// 0x140251180: map<int, 16 zero bytes>::_M_emplace_hint_unique (node 0x38).
u8* MapInt38_EmplaceHint(u8* tree, u8* hint, i32* const* keyref) {
    return EmplaceHintUnique<i32, 0x38>(tree, hint, keyref, [](u8* z) {
        F<u64>(z, 0x24) = 0;
        F<u64>(z, 0x2c) = 0;
    });
}

// 0x1402514b0: map<int, std::string>::_M_emplace_hint_unique (node 0x48).
u8* MapIntString_EmplaceHint(u8* tree, u8* hint, i32* const* keyref) {
    return EmplaceHintUnique<i32, 0x48>(tree, hint, keyref, [](u8* z) {
        F<u8>(z, 0x38) = 0;
        F<u8*>(z, 0x28) = z + 0x38;
        F<u64>(z, 0x30) = 0;
    });
}

// 0x140251800: _Rb_tree::_M_erase, 0x110-byte nodes holding two strings
// (+0x30, +0x58).
void RbEraseTwoStrings(u8* x) {
    while (x != nullptr) {
        RbEraseTwoStrings(Right(x));
        u8* y = Left(x);
        DisposeString(&F<CxxString>(x, 0x58));
        DisposeString(&F<CxxString>(x, 0x30));
        sub_140af1ff0(x, 0x110);
        x = y;
    }
}

// 0x140251bf0: _Rb_tree::_M_erase (0x30-byte nodes).
void RbErase30_B(u8* x) { EraseTrivial30(x, &RbErase30_B); }

// 0x140251da0: map<int, 36-byte POD>::_M_emplace_hint_unique (node 0x48).
u8* MapInt48_EmplaceHint(u8* tree, u8* hint, i32* const* keyref) {
    return EmplaceHintUnique<i32, 0x48>(tree, hint, keyref, [](u8* z) {
        F<u32>(z, 0x24) = 0;
        F<u64>(z, 0x28) = 0;
        F<u64>(z, 0x30) = 0;
        F<u64>(z, 0x34) = 0;
        F<u64>(z, 0x3c) = 0;
    });
}

// 0x1402520d0: map<int, 8-byte POD at +0x24>::_M_emplace_hint_unique (node 0x30).
u8* MapInt30b_EmplaceHint(u8* tree, u8* hint, i32* const* keyref) {
    return EmplaceHintUnique<i32, 0x30>(tree, hint, keyref,
                                        [](u8* z) { F<u64>(z, 0x24) = 0; });
}

// 0x140252400: vector<64-byte POD>::_M_realloc_append(const T&).
void Vec64_ReallocAppend(u8** vec, const u8* value) {
    u8* begin = vec[0];
    u8* end = vec[1];
    u64 bytes = static_cast<u64>(end - begin);
    u64 n = static_cast<u64>(static_cast<std::int64_t>(bytes) >> 6);
    if (n == 0x1ffffffffffffffull) sub_140b99a30(GB_GP(const char, 0x140bf870c));  // "vector::_M_realloc_append"
    u64 len = n + (n != 0 ? n : 1);
    if (len > 0x1ffffffffffffffull) len = 0x1ffffffffffffffull;
    u64 cap = len << 6;
    u8* nb = static_cast<u8*>(sub_140af2030(cap));
    std::memcpy(nb + bytes, value, 64);
    u8* d = nb;
    for (u8* s = begin; s != end; s += 64, d += 64) std::memcpy(d, s, 64);
    u8* nend = d + 64;
    if (begin != nullptr) sub_140af1ff0(begin, static_cast<u64>(vec[2] - begin));
    vec[0] = nb;
    vec[1] = nend;
    vec[2] = nb + cap;
}

// 0x140252540: _Deque_base<T>::_M_initialize_map(0) (map size 8, 0x200-byte
// buffers).  Returns the first buffer.
void* Deque_InitializeMap(u8* dq) {
    F<u64>(dq, 0x8) = 8;
    u8** map = static_cast<u8**>(sub_140af2030(0x40));
    F<u8**>(dq, 0x0) = map;
    u8** nstart = map + 3;
    u8* buf;
    try {
        try {
            buf = static_cast<u8*>(sub_140af2030(0x200));
            map[3] = buf;
        } catch (...) {
            throw;  // _M_create_nodes: no node was created yet
        }
    } catch (...) {
        sub_140af1ff0(F<void*>(dq, 0x0), F<u64>(dq, 0x8) * 8);
        F<u64>(dq, 0x0) = 0;
        F<u64>(dq, 0x8) = 0;
        throw;
    }
    F<u8**>(dq, 0x28) = nstart;
    F<u8*>(dq, 0x18) = buf;
    F<u8*>(dq, 0x20) = buf + 0x200;
    F<u8**>(dq, 0x48) = nstart;
    F<u8*>(dq, 0x38) = buf;
    F<u8*>(dq, 0x40) = buf + 0x200;
    F<u8*>(dq, 0x10) = buf;
    F<u8*>(dq, 0x30) = buf;
    return buf;
}

// 0x140252600: map<int, u64>::_M_emplace_hint_unique (node 0x30), second instance.
u8* MapInt30c_EmplaceHint(u8* tree, u8* hint, i32* const* keyref) {
    return EmplaceHintUnique<i32, 0x30>(tree, hint, keyref,
                                        [](u8* z) { F<u64>(z, 0x28) = 0; });
}

// 0x140252940: _Rb_tree::_M_erase (0x30-byte nodes).
void RbErase30_C(u8* x) { EraseTrivial30(x, &RbErase30_C); }

// 0x140252af0: _Rb_tree::_M_erase (0x30-byte nodes).
void RbErase30_D(u8* x) { EraseTrivial30(x, &RbErase30_D); }

// 0x140252ca0: map<int, 28-byte POD>::_M_emplace_hint_unique (node 0x40)
// using the out-of-line _M_get_insert_hint_unique_pos (0x140281fe0).
u8* MapInt40_EmplaceHint(u8* tree, u8* hint, i32* const* keyref) {
    u8* z = static_cast<u8*>(sub_140af2030(0x40));
    i32 k = **keyref;
    F<u64>(z, 0x34) = 0;
    F<u32>(z, 0x3c) = 0;
    F<u64>(z, 0x24) = 0;
    F<u64>(z, 0x2c) = 0;
    Key<i32>(z) = k;
    InsertPos res;
    sub_140281fe0(&res, tree, hint, k);
    if (res.second != nullptr) {
        u8* header = tree + 8;
        bool left = res.first != nullptr || res.second == header || k < Key<i32>(res.second);
        sub_140aecde0(left, z, res.second, header);
        ++F<u64>(tree, 0x28);
        return z;
    }
    sub_140af1ff0(z, 0x40);
    return res.first;
}

// 0x140252d60: _Rb_tree::_M_erase (0x30-byte nodes).
void RbErase30_E(u8* x) { EraseTrivial30(x, &RbErase30_E); }

// 0x140252f10: map<u64, 28-byte POD>::_M_emplace_hint_unique (node 0x40).
u8* MapU64_EmplaceHint(u8* tree, u8* hint, u64* const* keyref) {
    return EmplaceHintUnique<u64, 0x40>(tree, hint, keyref, [](u8* z) {
        F<u32>(z, 0x38) = 0;
        F<u64>(z, 0x28) = 0;
        F<u64>(z, 0x30) = 0;
    });
}

// 0x140253260: _Rb_tree::_M_erase (0x30-byte nodes).
void RbErase30_F(u8* x) { EraseTrivial30(x, &RbErase30_F); }

// 0x140253410: vector<unsigned char>::_M_range_insert(pos, first, last)
// (forward iterators).
void ByteVec_RangeInsert(u8** vec, u8* pos, const u8* first, const u8* last) {
    if (first == last) return;
    u8* finish = vec[1];
    u64 n = static_cast<u64>(last - first);
    if (static_cast<u64>(vec[2] - finish) >= n) {
        u64 elems_after = static_cast<u64>(finish - pos);
        if (elems_after > n) {
            u8* src = finish - n;
            for (u64 i = 0; i != n; ++i) finish[i] = src[i];
            vec[1] += n;
            std::int64_t len = src - pos;
            u8* dst = finish - len;
            if (len > 1) {
                std::memmove(dst, pos, static_cast<u64>(len));
            } else if (len == 1) {
                *dst = *pos;
            }
            if (static_cast<std::int64_t>(n) > 1) {
                std::memmove(pos, first, n);
            } else if (n == 1) {
                *pos = *first;
            }
        } else {
            const u8* mid = first + elems_after;
            u8* cur = finish;
            if (last - mid > 0) {
                std::memcpy(finish, mid, static_cast<u64>(last - mid));
                cur = vec[1];
            }
            u8* nf = cur + (n - elems_after);
            vec[1] = nf;
            if (pos != finish) {
                for (u64 i = 0; i != elems_after; ++i) nf[i] = pos[i];
                nf = vec[1];
            }
            vec[1] = nf + elems_after;
            if (static_cast<std::int64_t>(elems_after) > 1) {
                std::memmove(pos, first, elems_after);
            } else if (elems_after == 1) {
                *pos = *first;
            }
        }
        return;
    }
    u8* start = vec[0];
    u64 size = static_cast<u64>(finish - start);
    if (0x7fffffffffffffffull - size < n) sub_140b99a30(GB_GP(const char, 0x140bf8726));  // "vector::_M_range_insert"
    u64 len = size + (n >= size ? n : size);
    if (len > 0x7fffffffffffffffull) len = 0x7fffffffffffffffull;
    u8* nb = static_cast<u8*>(sub_140af2030(len));
    u8* nf = nb;
    if (pos != start) {
        u64 before = static_cast<u64>(pos - start);
        for (u64 i = 0; i != before; ++i) nb[i] = start[i];
        nf = nb + before;
    }
    nf = static_cast<u8*>(std::memcpy(nf, first, n)) + n;
    if (pos != finish) {
        u64 after = static_cast<u64>(finish - pos);
        std::memcpy(nf, pos, after);
        nf += after;
    }
    if (start != nullptr) sub_140af1ff0(start, static_cast<u64>(vec[2] - start));
    vec[0] = nb;
    vec[1] = nf;
    vec[2] = nb + len;
}

// 0x140253980: map<int, Record>::erase(key) for 0x378-byte nodes (three
// vectors at +0x2c0/+0x268/+0x210, strings at +0x80/+0x60).
void MapIntRecord_EraseKey(u8* tree, i32 key) {
    u8* x = F<u8*>(tree, 0x10);
    if (x == nullptr) return;
    u8* header = tree + 8;
    u8* y = header;
    while (x != nullptr) {
        if (key > Key<i32>(x)) {
            x = Right(x);
        } else {
            y = x;
            x = Left(x);
        }
    }
    if (y == header || key < Key<i32>(y)) return;
    u8* n = static_cast<u8*>(sub_140aec890(y, header));
    static constexpr u64 kVecs[3] = {0x2c0, 0x268, 0x210};
    for (u64 off : kVecs) {
        u8* b = F<u8*>(n, off);
        if (b != nullptr) sub_140af1ff0(b, static_cast<u64>(F<u8*>(n, off + 0x10) - b));
    }
    DisposeString(&F<CxxString>(n, 0x80));
    DisposeString(&F<CxxString>(n, 0x60));
    sub_140af1ff0(n, 0x378);
    --F<u64>(tree, 0x28);
}

// 0x140253a90: set<unsigned>::_M_get_insert_unique_pos(key) (key by value).
InsertPos* SetU32_GetInsertUniquePos(InsertPos* out, u8* tree, u32 key) {
    *out = GetInsertUniquePos<u32>(tree, key);
    return out;
}

// 0x140253b60: member teardown of a world object (reverse declaration order).
void WorldObject_DestroyMembers(u8* self) {
    sub_140284ee0(F<void*>(self, 0x15a8));
    {
        u8* b = F<u8*>(self, 0x14f0);
        if (b != nullptr) sub_140af1ff0(b, static_cast<u64>(F<u8*>(self, 0x1500) - b));
    }
    if (F<void*>(self, 0x1480) != nullptr) sub_140af1ff0(F<void*>(self, 0x1480), 0xc0);
    {
        u8* b = F<u8*>(self, 0x1458);
        if (b != nullptr) sub_140af1ff0(b, static_cast<u64>(F<u8*>(self, 0x1468) - b));
    }
    DestroyFunction(self + 0x13e8);
    DestroyFunction(self + 0x13c8);
    if (F<void*>(self, 0x12e0) != nullptr) sub_140af1ff0(F<void*>(self, 0x12e0), 0x28);
    if (F<u8*>(self, 0x12d8) != nullptr) ReleaseShared(F<u8*>(self, 0x12d8));
    if (F<u8*>(self, 0x12c0) != nullptr) ReleaseShared(F<u8*>(self, 0x12c0));
    DestroyFunction(self + 0x1298);
    u8* p = F<u8*>(self, 0x1290);
    if (p != nullptr) {
        auto dtor = GB_VCALL(void(void*), p, 0x8);
        if (dtor == &sub_1407c73b0) {
            F<u8*>(p, 0) = *GB_GP(u8*, 0x140d08070) + 0x10;
            sub_1407c7e80(p, 0, 0x51c130);
            DisposeString(&F<CxxString>(p, 0x248));
            sub_140af1ff0(p, 0x268);
        } else {
            dtor(p);
        }
    }
    DestroyFunction(self + 0x1268);
    DestroyFunction(self + 0x1248);
    DestroyFunction(self + 0x1228);
    DestroyFunction(self + 0x1208);
}

// 0x140253df0: App field: +0x1cc when App+0x1e4 is set, else +0x1d4 of the
// object returned by 0x140008d50.
u32 AppValueSelect_A() {
    u8* app = AppSingleton();
    if (F<u8>(app, 0x1e4) != 0) return F<u32>(sub_140008d50(), 0x1cc);
    return F<u32>(sub_140008d50(), 0x1d4);
}

// 0x140253e80: App +0x1cc.
u32 AppValue1CC_A() { return F<u32>(AppSingleton(), 0x1cc); }

// 0x140253ef0: App +0x1cc when App+0x1e4 is set, else App +0x1d4.
u32 AppValueSelectDirect_A() {
    u8* app = AppSingleton();
    if (F<u8>(app, 0x1e4) != 0) return F<u32>(app, 0x1cc);
    return F<u32>(app, 0x1d4);
}

// 0x140253f70: second instance of 0x140253df0.
u32 AppValueSelect_B() {
    u8* app = AppSingleton();
    if (F<u8>(app, 0x1e4) != 0) return F<u32>(sub_140008d50(), 0x1cc);
    return F<u32>(sub_140008d50(), 0x1d4);
}

// 0x140254000: second instance of 0x140253ef0.
u32 AppValueSelectDirect_B() {
    u8* app = AppSingleton();
    if (F<u8>(app, 0x1e4) != 0) return F<u32>(app, 0x1cc);
    return F<u32>(app, 0x1d4);
}

// 0x140254080: App +0x1e8.
u32 AppValue1E8_A() { return F<u32>(AppSingleton(), 0x1e8); }

// 0x1402540f0: App +0x1e8 (second instance).
u32 AppValue1E8_B() { return F<u32>(AppSingleton(), 0x1e8); }

// 0x140254160: *(*out) = App +0x1cc; returns *out.
u32* StoreAppValue1CC(u32** out) {
    u8* app = AppSingleton();
    u32* dst = *out;
    *dst = F<u32>(app, 0x1cc);
    return dst;
}

}  // namespace gt::world

GB_HOOK(0x140250250, gt::world::DrawSilkwormTile_CameraImageLambda_Manager)
GB_HOOK(0x140250320, gt::world::SeedTextureLambda_Invoke)
GB_HOOK(0x140250450, gt::world::ObjMapLambda_Invoke)
GB_HOOK(0x1402504d0, gt::world::ObjMapLambda2_Invoke)
GB_HOOK(0x140250550, gt::world::CountedCallLambda_Invoke)
GB_HOOK(0x140250620, gt::world::OwnerRecordLambda_Invoke)
GB_HOOK(0x1402506e0, gt::world::DrawSpriteLambda_Invoke)
GB_HOOK(0x1402508a0, gt::world::DrawSpriteCountedLambda_Invoke)
GB_HOOK(0x140250a80, gt::world::ForwardLambda_Invoke)
GB_HOOK(0x140250ab0, gt::world::ItemValueLambda_Invoke)
GB_HOOK(0x140250bb0, gt::world::MapInt30_EmplaceHint)
GB_HOOK(0x140250ee0, gt::world::SetU32_Insert)
GB_HOOK(0x140250fd0, gt::world::RbErase30_A)
GB_HOOK(0x140251180, gt::world::MapInt38_EmplaceHint)
GB_HOOK(0x1402514b0, gt::world::MapIntString_EmplaceHint)
GB_HOOK(0x140251800, gt::world::RbEraseTwoStrings)
GB_HOOK(0x140251bf0, gt::world::RbErase30_B)
GB_HOOK(0x140251da0, gt::world::MapInt48_EmplaceHint)
GB_HOOK(0x1402520d0, gt::world::MapInt30b_EmplaceHint)
GB_HOOK(0x140252400, gt::world::Vec64_ReallocAppend)
GB_HOOK(0x140252540, gt::world::Deque_InitializeMap)
GB_HOOK(0x140252600, gt::world::MapInt30c_EmplaceHint)
GB_HOOK(0x140252940, gt::world::RbErase30_C)
GB_HOOK(0x140252af0, gt::world::RbErase30_D)
GB_HOOK(0x140252ca0, gt::world::MapInt40_EmplaceHint)
GB_HOOK(0x140252d60, gt::world::RbErase30_E)
GB_HOOK(0x140252f10, gt::world::MapU64_EmplaceHint)
GB_HOOK(0x140253260, gt::world::RbErase30_F)
GB_HOOK(0x140253410, gt::world::ByteVec_RangeInsert)
GB_HOOK(0x140253980, gt::world::MapIntRecord_EraseKey)
GB_HOOK(0x140253a90, gt::world::SetU32_GetInsertUniquePos)
GB_HOOK(0x140253b60, gt::world::WorldObject_DestroyMembers)
GB_HOOK(0x140253df0, gt::world::AppValueSelect_A)
GB_HOOK(0x140253e80, gt::world::AppValue1CC_A)
GB_HOOK(0x140253ef0, gt::world::AppValueSelectDirect_A)
GB_HOOK(0x140253f70, gt::world::AppValueSelect_B)
GB_HOOK(0x140254000, gt::world::AppValueSelectDirect_B)
GB_HOOK(0x140254080, gt::world::AppValue1E8_A)
GB_HOOK(0x1402540f0, gt::world::AppValue1E8_B)
GB_HOOK(0x140254160, gt::world::StoreAppValue1CC)
