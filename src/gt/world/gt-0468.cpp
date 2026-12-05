// Batch gt-0468 (index 467): 0x1407bd090 .. 0x1407c0720.
//
// gt::particle_extra::ParticleOwnerBinding helpers (names from the typeinfo
// strings the lambda managers 0x1407bcc40.. return) and NativeWorldFish /
// particle plain-image helpers.  Pre-conversion pass: translated from the
// assembly (out/cache/text.dis), cross-checked with Hex-Rays.
//
// Layout of the binding object (opaque, GB_FIELD by observed offset):
//   +0x128  std::function: GetGameLogic owner service (manager +0x138,
//           invoker +0x140)
//   +0x148  pointer: world (tiles vector begin +0x68 / end +0x70,
//           record stride 0xf8)
//   +0x170  pointer: item database (items vector begin +0x08 / end +0x10,
//           record stride 0x118)
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2120(std::uint64_t size);                              // __cxa_allocate_exception
void sub_140af2410(void* exc);                                        // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);  // __cxa_throw
std::int32_t sub_140af2500(void* guard);                              // __cxa_guard_acquire
void sub_140af2630(void* guard);                                      // __cxa_guard_release
std::int32_t sub_140001460(void* fn);                                 // atexit
void sub_140aa5ba0(void* exc, const char* what);                      // std::logic_error(const char*)
void sub_140aa5e20(void* exc);                                        // ~logic_error()
void sub_140ac6080(void* exc, const char* what);                      // std::runtime_error(const char*)
void sub_140ac60b0(void* exc, void* what_str);                        // std::runtime_error(const std::string&)
void sub_140ac61e0(void* exc);                                        // ~runtime_error()
void sub_140075c40(void* str, const char* s, void* alloc);            // std::string(const char*, const alloc&)
void* sub_140ad0ee0(void* str, const char* s);                        // std::string::append(const char*)
void sub_140ad27c0(void* str, void* src);                             // std::string(std::string&&)
void sub_140acf650(void* str);                                        // ~basic_string()
void* sub_140aec1b0(void* node);                                      // std::_Rb_tree_decrement
[[noreturn]] void sub_140b99cb0();                                    // std::__throw_bad_function_call

// game code
std::int32_t sub_14073eba0(void* item, std::int32_t field);
std::int16_t sub_14073ead0(void* item, std::int32_t field);
void sub_1407bcb20(void* p);  // static std::function destructor (atexit)
void sub_1407bcb50(void* p);  // static std::function destructor (atexit)
}

namespace gt::world {

namespace {

struct ExcGuard {
    void* exc;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(exc);
    }
};

// throw std::logic_error(msg)   (typeinfo pointer read from 0x140d06a10)
[[noreturn]] void ThrowLogicError(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard guard{exc, true};
        sub_140aa5ba0(exc, msg);
        guard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// throw std::runtime_error(msg)   (typeinfo pointer read from 0x140d06aa0)
[[noreturn]] void ThrowRuntimeError(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard guard{exc, true};
        sub_140ac6080(exc, msg);
        guard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// std::string temporary bound to the original out-of-line members.
struct OwnedString {
    alignas(8) std::uint8_t raw[32];
    explicit OwnedString(const char* s) {
        char alloc;
        sub_140075c40(raw, s, &alloc);
    }
    struct Move {};
    OwnedString(Move, void* src) { sub_140ad27c0(raw, src); }
    ~OwnedString() { sub_140acf650(raw); }
    OwnedString(const OwnedString&) = delete;
    OwnedString& operator=(const OwnedString&) = delete;
};

// libstdc++ std::function storage (32 bytes).
struct StdFunction {
    std::uint8_t functor[16];
    void* manager;  // bool (*)(Any_data*, const Any_data*, int op)
    void* invoker;
};
static_assert(offsetof(StdFunction, manager) == 0x10);
static_assert(offsetof(StdFunction, invoker) == 0x18);
static_assert(sizeof(StdFunction) == 0x20);

using ManagerFn = bool(void* dest, void* src, std::int32_t op);

// std::map<std::uint64_t, ...> node: left +0x10, right +0x18, key +0x20.
inline void* NodeLeft(void* n) { return GB_FIELD(void*, n, 0x10); }
inline void* NodeRight(void* n) { return GB_FIELD(void*, n, 0x18); }
inline std::uint64_t NodeKey(void* n) { return GB_FIELD(std::uint64_t, n, 0x20); }

struct NodePair {
    void* first;
    void* second;
};

}  // namespace

// 0x1407bd120: ParticleOwnerBinding lambda(const std::string&) #1 invoker.
// Returns std::string by value (hidden result pointer): forwards to the owner
// std::function at +0x88 (manager +0x98, invoker +0xa0).
void* ParticleOwnerBinding_StringLambda_1407bd120(void* result, void** closure, void* name) {
    std::uint8_t* owner = static_cast<std::uint8_t*>(*closure);
    if (GB_FIELD(void*, owner, 0x98) == nullptr) sub_140b99cb0();
    using Inv = void(void*, void*, void*);
    reinterpret_cast<Inv*>(GB_FIELD(void*, owner, 0xa0))(result, owner + 0x88, name);
    return result;
}
GB_HOOK(0x1407bd120, gt::world::ParticleOwnerBinding_StringLambda_1407bd120)

// 0x1407bd280: std::_Rb_tree<std::uint64_t, ...>::_M_get_insert_unique_pos.
// Returns pair<_Base_ptr, _Base_ptr> through the hidden result pointer.
NodePair* RbTreeGetInsertUniquePos_1407bd280(NodePair* result, std::uint8_t* tree, std::uint64_t key) {
    void* x = GB_FIELD(void*, tree, 0x10);  // root
    void* y;
    void* j;
    std::uint64_t jkey;
    if (x != nullptr) {
        bool comp;
        for (;;) {
            y = x;
            jkey = NodeKey(y);
            comp = key < jkey;
            x = comp ? NodeLeft(y) : NodeRight(y);
            if (x == nullptr) break;
        }
        j = y;
        if (!comp) goto check;
    } else {
        y = tree + 0x8;  // header
    }
    {
        void* leftmost = GB_FIELD(void*, tree, 0x18);
        if (y == leftmost) {
            result->second = leftmost;
            result->first = nullptr;
            return result;
        }
        j = sub_140aec1b0(y);
        jkey = NodeKey(j);
    }
check:
    if (jkey >= key) {
        result->second = nullptr;
        result->first = j;
    } else {
        result->second = y;
        result->first = nullptr;
    }
    return result;
}
GB_HOOK(0x1407bd280, gt::world::RbTreeGetInsertUniquePos_1407bd280)

// 0x1407bd340: ParticleOwnerBinding World* getter: GetGameLogic() via the
// owner std::function at +0x128, World* at +0x8 of the result.
void* ParticleOwnerBinding_GetWorld_1407bd340(void** closure) {
    std::uint8_t* owner = static_cast<std::uint8_t*>(*closure);
    if (GB_FIELD(void*, owner, 0x138) != nullptr) {
        using Inv = std::uint8_t*(void*);
        std::uint8_t* logic = reinterpret_cast<Inv*>(GB_FIELD(void*, owner, 0x140))(owner + 0x128);
        void* world = GB_FIELD(void*, logic, 0x8);
        if (world != nullptr) return world;
    } else {
        void* exc = sub_140af2120(0x10);
        {
            ExcGuard guard{exc, true};
            {
                OwnedString s1(GB_GP(const char, 0x140cb2220));  // "Particle owner binding: "
                void* r1 = sub_140ad0ee0(s1.raw, GB_GP(const char, 0x140cb2239));  // "GetGameLogic"
                OwnedString s2(OwnedString::Move{}, r1);
                void* r2 = sub_140ad0ee0(s2.raw, GB_GP(const char, 0x140cb2246));  // " service unavailable"
                OwnedString s3(OwnedString::Move{}, r2);
                sub_140ac60b0(exc, s3.raw);
            }
            guard.armed = false;
        }
        sub_140af2760(exc, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
    }
    // "Particle191/208 GetGameLogic()+0x74 World* unavailable"
    ThrowLogicError(GB_GP(const char, 0x140cb2260));
}
GB_HOOK(0x1407bd340, gt::world::ParticleOwnerBinding_GetWorld_1407bd340)

// 0x1407bdbf0: NativeWorldFish FindNextTileOfType: scan world tiles from
// *cursor for a tile whose foreground item (u16 at +0x14) has type
// (item +0x4) == item_type.  Returns the tile index and stores index+1 in
// *cursor, or returns 0xffffffff and stores 0.
std::uint64_t NativeWorldFish_FindNextTileOfType_1407bdbf0(std::uint8_t* self, std::int32_t item_type,
                                                         std::int32_t* cursor) {
    std::uint8_t* world = GB_FIELD(std::uint8_t*, self, 0x148);
    std::uint8_t* items;
    if (world == nullptr || (items = GB_FIELD(std::uint8_t*, self, 0x170)) == nullptr)
        ThrowLogicError(GB_GP(const char, 0x140cb22c0));  // "NativeWorldFish: no world bound"
    std::uint8_t* tiles = GB_FIELD(std::uint8_t*, world, 0x68);
    std::uint64_t count = static_cast<std::uint64_t>(
                              static_cast<std::int64_t>(GB_FIELD(std::uint8_t*, world, 0x70) - tiles) >> 3) *
                          0xef7bdef7bdef7bdfull;
    std::uint64_t idx = static_cast<std::uint64_t>(static_cast<std::int64_t>(*cursor));
    if (idx < count) {
        std::uint8_t* tile = tiles + idx * 0xf8;
        do {
            std::uint64_t fg = GB_FIELD(std::uint16_t, tile, 0x14);
            if (static_cast<std::uint16_t>(fg) != 0) {
                std::uint8_t* rec = GB_FIELD(std::uint8_t*, items, 0x8);
                std::uint64_t n = static_cast<std::uint64_t>(
                                      static_cast<std::int64_t>(GB_FIELD(std::uint8_t*, items, 0x10) - rec) >> 3) *
                                  0xaf8af8af8af8af8bull;
                if (fg >= n)
                    // "FindNextTileOfType: item record outside the table ..."
                    ThrowLogicError(GB_GP(const char, 0x140cb22e0));
                if (GB_FIELD(std::int32_t, rec + fg * 0x118, 0x4) == item_type) {
                    *cursor = static_cast<std::int32_t>(idx + 1);
                    return idx;
                }
            }
            ++idx;
            tile += 0xf8;
        } while (idx < count);
    }
    *cursor = 0;
    return 0xffffffffull;
}
GB_HOOK(0x1407bdbf0, gt::world::NativeWorldFish_FindNextTileOfType_1407bdbf0)

// 0x1407bdd40: NativeWorldFish item info for item id (hidden result):
//   +0 found byte, +4 item field 28, +8 item field 36 (u16).
std::uint8_t* NativeWorldFish_ItemInfo_1407bdd40(std::uint8_t* result, std::uint8_t* self, std::int32_t item_id) {
    GB_FIELD(std::uint16_t, result, 0x8) = 0;
    std::uint8_t* items = GB_FIELD(std::uint8_t*, self, 0x170);
    GB_FIELD(std::uint8_t, result, 0x0) = 0;
    GB_FIELD(std::int32_t, result, 0x4) = 0;
    if (items == nullptr)
        ThrowLogicError(GB_GP(const char, 0x140cb2340));  // "NativeWorldFish: no item database bound"
    if (item_id >= 0) {
        std::uint8_t* rec = GB_FIELD(std::uint8_t*, items, 0x8);
        std::uint64_t n = static_cast<std::uint64_t>(
                              static_cast<std::int64_t>(GB_FIELD(std::uint8_t*, items, 0x10) - rec) >> 3) *
                          0xaf8af8af8af8af8bull;
        std::uint64_t id = static_cast<std::uint32_t>(item_id);
        if (id < n) {
            std::uint8_t* item = rec + id * 0x118;
            if (item != nullptr) {
                GB_FIELD(std::uint8_t, result, 0x0) = 1;
                GB_FIELD(std::int32_t, result, 0x4) = sub_14073eba0(item, 0x1c);
                GB_FIELD(std::int16_t, result, 0x8) = sub_14073ead0(item, 0x24);
            }
        }
    }
    return result;
}
GB_HOOK(0x1407bdd40, gt::world::NativeWorldFish_ItemInfo_1407bdd40)

// 0x1407bf6d0: function-local static std::function (object pointer read from
// 0x140d09480, guard pointer from 0x140d048a0); returns its address.
StdFunction* StaticFunctionA_1407bf6d0() {
    std::uint8_t* guard = GB_G(std::uint8_t*, 0x140d048a0);
    if (*guard != 0) return GB_G(StdFunction*, 0x140d09480);
    std::int32_t r = sub_140af2500(guard);
    StdFunction* obj = GB_G(StdFunction*, 0x140d09480);
    if (r == 0) return obj;
    std::memset(obj->functor, 0, 16);
    obj->manager = nullptr;
    obj->invoker = nullptr;
    sub_140001460(reinterpret_cast<void*>(&sub_1407bcb50));
    sub_140af2630(GB_G(std::uint8_t*, 0x140d048a0));
    return obj;
}
GB_HOOK(0x1407bf6d0, gt::world::StaticFunctionA_1407bf6d0)

namespace {

// Lazy initialisation of the static std::function at [0x140d09470]
// (guard [0x140d04890], destructor 0x1407bcb20).  Returns the object.
inline StdFunction* StaticFunctionB(std::uint8_t* guard) {
    if (*guard != 0) return GB_G(StdFunction*, 0x140d09470);
    std::int32_t r = sub_140af2500(guard);
    StdFunction* obj = GB_G(StdFunction*, 0x140d09470);
    if (r == 0) return obj;
    std::memset(obj->functor, 0, 16);
    obj->manager = nullptr;
    obj->invoker = nullptr;
    sub_140001460(reinterpret_cast<void*>(&sub_1407bcb20));
    sub_140af2630(guard);
    return obj;
}

}  // namespace

// 0x1407bf750: std::exchange(static_function, std::move(*value)): moves the
// old static std::function into *result, moves *value into the static and
// destroys the temporary through its manager (op 3).
StdFunction* StaticFunctionBExchange_1407bf750(StdFunction* result, StdFunction* value) {
    std::uint8_t* guard = GB_G(std::uint8_t*, 0x140d04890);
    StdFunction* obj = StaticFunctionB(guard);
    // result = std::move(*obj)
    result->manager = nullptr;
    std::memset(result->functor, 0, 16);
    result->invoker = obj->invoker;
    if (obj->manager != nullptr) {
        std::uint8_t f[16];
        std::memcpy(f, obj->functor, 16);
        result->manager = obj->manager;
        obj->manager = nullptr;
        obj->invoker = nullptr;
        std::memcpy(result->functor, f, 16);
    }
    obj = StaticFunctionB(guard);
    // tmp = std::move(*value); swap(tmp, *obj)
    void* mgr = value->manager;
    void* inv = value->invoker;
    StdFunction tmp;
    std::memset(tmp.functor, 0, 16);
    tmp.manager = nullptr;
    if (mgr != nullptr) {
        std::memcpy(tmp.functor, value->functor, 16);
        value->manager = nullptr;
        value->invoker = nullptr;
    }
    std::uint8_t old_functor[16];
    std::memcpy(old_functor, obj->functor, 16);
    std::memcpy(obj->functor, tmp.functor, 16);
    void* old_mgr = obj->manager;
    void* old_inv = obj->invoker;
    std::memcpy(tmp.functor, old_functor, 16);
    obj->manager = mgr;
    obj->invoker = inv;
    tmp.manager = old_mgr;
    tmp.invoker = old_inv;
    if (old_mgr != nullptr) reinterpret_cast<ManagerFn*>(old_mgr)(&tmp, &tmp, 3);
    return result;
}
GB_HOOK(0x1407bf750, gt::world::StaticFunctionBExchange_1407bf750)

namespace {

// cvttss2si with explicit NaN / range handling as in the original.
inline std::int32_t ScaledColour(float v, std::uint32_t nan_value, std::uint32_t hi_value, std::uint32_t lo_value,
                                 std::uint32_t add) {
    if (v != v) return static_cast<std::int32_t>(nan_value);
    if (v >= 2147483648.0f) return static_cast<std::int32_t>(hi_value);
    if (-2147483648.0f >= v) return static_cast<std::int32_t>(lo_value);
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(static_cast<std::int32_t>(v)) + add);
}

}  // namespace

// 0x1407c0500: particle plain-image draw description for particle types
// 0xdd..0xeb.  Returns 1 (eax) when *out was filled, else 0.
std::uint32_t ParticlePlainImage_1407c0500(const std::uint8_t* particle, std::uint8_t* out) {
    std::int32_t colour;
    float v0, v1, v2, v3;
    switch (GB_FIELD(std::uint32_t, particle, 0x0)) {
    case 0xdd:
    case 0xe8:
        GB_FIELD(std::uint8_t, out, 0x24) = 0;
        GB_FIELD(std::uint32_t, out, 0x0) = 0;
        GB_FIELD(std::uint64_t, out, 0x14) = 0;
        GB_FIELD(std::uint16_t, out, 0x1c) = 0;
        GB_FIELD(std::uint32_t, out, 0x20) = 1;
        GB_FIELD(std::uint8_t, out, 0x1e) = 0;
        std::memset(out + 0x4, 0, 16);
        return 1;
    case 0xde:
        // "Particle222 plain image: ... needs sinf/cosf; use the contextual draw"
        ThrowRuntimeError(GB_GP(const char, 0x140cb2800));
    case 0xe1: {
        v0 = GB_FIELD(float, particle, 0x4);
        v1 = GB_FIELD(float, particle, 0x8);
        v2 = GB_FIELD(float, particle, 0x18);
        v3 = GB_FIELD(float, particle, 0x14);
        float s = 255.0f * GB_FIELD(float, particle, 0x1c);
        colour = ScaledColour(s, 0x64ff6400u, 0xe4ff63ffu, 0xe4ff6400u, 0x64ff6400u);
        break;
    }
    case 0xe3:
        // "Particle227 plain image: the original draws the tile sheet 2734; ..."
        ThrowRuntimeError(GB_GP(const char, 0x140cb2888));
    case 0xe4:
        // "Particle228 plain image: the original draws the world image surface ..."
        ThrowRuntimeError(GB_GP(const char, 0x140cb28e8));
    case 0xeb: {
        v0 = GB_FIELD(float, particle, 0x4);
        v1 = GB_FIELD(float, particle, 0x8);
        v2 = GB_FIELD(float, particle, 0x18);
        v3 = GB_FIELD(float, particle, 0x14);
        float s = 200.0f * GB_FIELD(float, particle, 0x1c);
        colour = ScaledColour(s, 0xffffff00u, 0x7ffffeffu, 0x7fffff00u, 0xffffff00u);
        break;
    }
    default:
        return 0;
    }
    GB_FIELD(std::int32_t, out, 0x14) = colour;
    GB_FIELD(std::uint32_t, out, 0x0) = 12;
    GB_FIELD(std::uint32_t, out, 0x18) = 2;
    GB_FIELD(std::uint16_t, out, 0x1c) = 0;
    GB_FIELD(std::uint8_t, out, 0x1e) = 1;
    GB_FIELD(std::uint32_t, out, 0x20) = 1;
    GB_FIELD(std::uint8_t, out, 0x24) = 0;
    const float v[4] = {v0, v1, v2, v3};
    std::memcpy(out + 0x4, v, 16);
    return 1;
}
GB_HOOK(0x1407c0500, gt::world::ParticlePlainImage_1407c0500)

}  // namespace gt::world
