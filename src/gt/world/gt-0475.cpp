// Batch gt-0475 (index 474): 0x1407e42e0 .. 0x1407ea750.
// Particle/frame-pool owners of the world renderer, the "V1 pool" particle
// lambdas of BindRecoveredPetBattleOwners (head punch, flurry, beam spray,
// shotgun, tinted launch, punch-start), the std::function managers of the
// BindRecoveredPetBattleOwners lambdas, and the Steam event service
// (addParticle / playPositioned / getItem) helpers.
// Translated from the assembly (out/cache/text.dis), cross-checked with
// Hex-Rays.  0x1407e5e90 / 0x1407e5eb0 are owned by src/gt/pilot/pilot.cpp.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

using gt::enet::RawStdFunction;
using gt::enet::RawString;

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2120(std::uint64_t size);                                // __cxa_allocate_exception
void sub_140af2410(void* exc);                                          // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);    // __cxa_throw
[[noreturn]] void sub_140b99cb0();                                      // std::__throw_bad_function_call
void sub_140ac6080(void* exc, const char* what);                        // runtime_error(const char*)
void sub_140ac60b0(void* exc, RawString* what);                         // runtime_error(const std::string&)
void sub_140ac61e0(void* exc);                                          // ~runtime_error()
void sub_140aa9330(void* exc, const char* what);                        // out_of_range(const char*)
void sub_140aa9490(void* exc);                                          // ~out_of_range()
void* sub_140af2030(std::uint64_t size);                                // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                        // operator delete(void*, size_t)
std::uint64_t sub_1409e1260(const char* s) __asm__("strlen");             // strlen (CRT import thunk)
void* sub_1409e1470(void* dst, const void* src, std::uint64_t n) __asm__("memcpy");  // memcpy (CRT import thunk)
char* sub_140ad2550(RawString* self, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
void sub_140acf650(RawString* self);                                    // ~string()
void sub_140075c40(RawString* self, const char* s, void* alloc);        // string(const char*, const alloc&)
RawString* sub_140ad0ee0(RawString* self, const char* s);               // string::append(const char*)
void sub_140ad27c0(RawString* self, RawString* src);                    // string(string&&)

// game code
std::uint32_t sub_14073e870(void* p);
void sub_14073e880(void* p, std::uint32_t v);
void sub_1407d2cc0(void* renderer, std::uint32_t id, float lo, float hi, std::int32_t level,
                   std::uint64_t pair, std::uint64_t extra);
std::uint64_t sub_14077abe0(void* pool, std::uint32_t id, float x, float y, float a5, float a6,
                            std::uint32_t a7, std::uint32_t a8, void* p9, void* p10);
float sub_14075f480(std::uint64_t a, std::uint64_t b);
float sub_1407a7e30(float dx, float dy);
std::uint8_t sub_14080a9d0(void* a, void* owners);
void sub_14080aab0(void* a, std::uint32_t v, void* owners);
std::int32_t sub_140886650(void* a0, void* a1, char* begin, char* end, void* a3);
void sub_140741100(RawString* dst, void* record);
}

namespace gt::world {

namespace {

template <class T>
inline T& F(void* base, std::uint64_t off) {
    return *reinterpret_cast<T*>(static_cast<std::uint8_t*>(base) + off);
}

inline RawStdFunction* Fn(void* base, std::uint64_t off) {
    return reinterpret_cast<RawStdFunction*>(static_cast<std::uint8_t*>(base) + off);
}

template <class R, class... A>
inline R Invoke(RawStdFunction* fn, A... args) {
    return reinterpret_cast<R (*)(RawStdFunction*, A...)>(fn->invoker)(fn, args...);
}

// std::function returning a struct > 8 bytes: invoker(result*, functor).
inline void InvokeRet(RawStdFunction* fn, void* result) {
    reinterpret_cast<void (*)(void*, RawStdFunction*)>(fn->invoker)(result, fn);
}

struct ExcGuard {
    void* exc;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(exc);
    }
};

// throw std::runtime_error(msg)   (typeinfo pointer read from 0x140d06aa0)
[[noreturn]] __attribute__((noinline)) void ThrowRuntimeError(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard guard{exc, true};
        sub_140ac6080(exc, msg);
        guard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// throw std::out_of_range(msg)   (typeinfo pointer read from 0x140d06a60)
[[noreturn]] __attribute__((noinline)) void ThrowOutOfRange(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard guard{exc, true};
        sub_140aa9330(exc, msg);
        guard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
}

// ~string on scope exit (normal and unwind).
struct StringGuard {
    RawString* s;
    ~StringGuard() { sub_140acf650(s); }
};

inline std::uint32_t FloatBits(float f) {
    std::uint32_t u;
    std::memcpy(&u, &f, 4);
    return u;
}

// std::map<unsigned, T*> lower_bound (header at `header`, root at header+8).
// Node: left +0x10, right +0x18, key +0x20, value +0x28.
inline std::uint8_t* MapLowerBoundU32(std::uint8_t* header, std::uint32_t key) {
    std::uint8_t* node = F<std::uint8_t*>(header, 0x8);
    std::uint8_t* best = header;
    while (node != nullptr) {
        if (F<std::uint32_t>(node, 0x20) < key) {
            node = F<std::uint8_t*>(node, 0x18);
        } else {
            best = node;
            node = F<std::uint8_t*>(node, 0x10);
        }
    }
    return best;
}

inline std::uint8_t* MapLowerBoundI32(std::uint8_t* header, std::int32_t key) {
    std::uint8_t* node = F<std::uint8_t*>(header, 0x8);
    std::uint8_t* best = header;
    while (node != nullptr) {
        if (key > F<std::int32_t>(node, 0x20)) {
            node = F<std::uint8_t*>(node, 0x18);
        } else {
            best = node;
            node = F<std::uint8_t*>(node, 0x10);
        }
    }
    return best;
}

// Manager body of a lambda stored locally in _Any_data.
// op 0 __get_type_info, 1 __get_functor_ptr, 2 __clone_functor (8-byte functor).
inline std::uint64_t ManagerLocal8(void** dest, void** src, std::int32_t op, void* tinfo) {
    if (op == 0) {
        *dest = tinfo;
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}

// Same for an empty (captureless) lambda: clone copies nothing.
inline std::uint64_t ManagerEmpty(void** dest, void** src, std::int32_t op, void* tinfo) {
    if (op == 0) {
        *dest = tinfo;
    } else if (op == 1) {
        *dest = src;
    }
    return 0;
}

}  // namespace

// --- Particle111 ----------------------------------------------------------------

// Particle 111 render step: needs the net-object owner (owners+0xd0) to hold a
// record for the actor id at self+0x30, then draws through the retained actor
// binding (owners+0x198) with the avatar position temporarily replaced.
void Particle111Render_1407e42e0(std::uint8_t* self, std::uint8_t* owners) {
    if (!(F<float>(self, 0x18) > 0.0f)) return;
    RawStdFunction* netobj = Fn(owners, 0xd0);
    if (netobj->manager == nullptr)
        ThrowRuntimeError(GB_GP(const char, 0x140cb5d78));  // "Particle111 net-object owner unavailable"
    std::uint8_t* objs = Invoke<std::uint8_t*>(netobj);
    if (F<void*>(objs, 0x80) == nullptr) return;
    std::uint8_t* header = objs + 0x78;
    std::int32_t key = F<std::int32_t>(self, 0x30);
    std::uint8_t* best = MapLowerBoundI32(header, key);
    if (header == best) return;
    if (key < F<std::int32_t>(best, 0x20)) return;
    if (F<void*>(best, 0x28) == nullptr) return;

    std::uint8_t* bind = F<std::uint8_t*>(owners, 0x198);
    if (bind == nullptr || Fn(bind, 0x0)->manager == nullptr)
        ThrowRuntimeError(GB_GP(const char, 0x140cb5da8));  // "Particle111 retained actor binding unavailable"
    std::uint64_t actor[2];
    InvokeRet(Fn(bind, 0x0), actor);
    std::uint32_t id = static_cast<std::uint32_t>(actor[0]);
    std::uint8_t* av = reinterpret_cast<std::uint8_t*>(actor[1]);
    if (Fn(bind, 0x40)->manager != nullptr) Invoke<void>(Fn(bind, 0x40), av);

    float scale = static_cast<float>(static_cast<std::uint8_t>(sub_14073e870(av + 0x218))) * 0.5f;
    if (1.0f > scale) return;

    std::uint8_t* py = av + 0x1010;
    std::uint8_t* px = av + 0x100c;
    std::uint32_t old_y = sub_14073e870(py);
    std::uint32_t old_x = sub_14073e870(px);
    sub_14073e880(px, F<std::uint32_t>(self, 0x4));
    sub_14073e880(py, FloatBits(32.0f + F<float>(self, 0x8)));

    if (Fn(bind, 0x20)->manager == nullptr)
        ThrowRuntimeError(GB_GP(const char, 0x140cb5dd8));  // "Particle111 avatar renderer owner unavailable"
    std::uint64_t r1[4];
    InvokeRet(Fn(bind, 0x20), r1);
    std::uint8_t* rec = reinterpret_cast<std::uint8_t*>(r1[0]);
    std::uint8_t* flags_owner = reinterpret_cast<std::uint8_t*>(r1[1]);
    F<std::uint32_t>(rec, 0x3c) = id;
    std::uint32_t arg_id = id;
    std::uint32_t arg_c = 0xdd4;
    RawStdFunction* ffn = Fn(flags_owner, 0x8);
    if (ffn->manager == nullptr) sub_140b99cb0();
    std::uint32_t e = Invoke<std::uint32_t>(ffn, &arg_id, &arg_c);
    F<std::uint32_t>(rec, 0x38) = ((e >> 20) & 2) | ((e >> 22) & 1);
    if (Fn(bind, 0x20)->manager == nullptr) sub_140b99cb0();
    std::uint64_t r2[4];
    InvokeRet(Fn(bind, 0x20), r2);

    float h = F<float>(self, 0x18);
    std::int32_t level = static_cast<std::int32_t>(static_cast<std::int64_t>(scale));
    float pair[2] = {h, h};
    if (Fn(bind, 0x60)->manager != nullptr) {
        std::int32_t a_level = level;
        std::uint32_t a_id = id;
        float a_lo = -4.0f;
        float a_hi = 4.0f;
        Invoke<void>(Fn(bind, 0x60), &a_id, &a_lo, &a_hi, &a_level, pair);
    } else {
        std::uint64_t packed;
        std::memcpy(&packed, pair, 8);
        sub_1407d2cc0(reinterpret_cast<void*>(r2[0]), id, -4.0f, 4.0f, level, packed, r2[2]);
    }
    sub_14073e880(px, old_x);
    sub_14073e880(py, old_y);
}

// --- frame pools ----------------------------------------------------------------

// V1 frame pool: element (0x38 bytes) of the external vector at self+0x38, or
// of the embedded array (512 entries at self+0xd8) when there is none.
std::uint8_t* V1FramePoolAt_1407e4680(std::uint8_t* self, std::uint32_t index) {
    std::uint64_t idx = index;
    std::uint8_t** vec = F<std::uint8_t**>(self, 0x38);
    if (vec != nullptr) {
        std::uint8_t* begin = vec[0];
        std::uint64_t count =
            static_cast<std::uint64_t>((vec[1] - begin) >> 3) * 0x6db6db6db6db6db7ull;
        if (idx >= count) ThrowOutOfRange(GB_GP(const char, 0x140cb5e08));  // "V1 frame pool storage unavailable"
        return begin + idx * 0x38;
    }
    if (static_cast<std::int32_t>(index) > 0x1ff)
        ThrowOutOfRange(GB_GP(const char, 0x140cb5e30));  // "V1 embedded frame pool storage unavailable"
    return self + 0xd8 + idx * 0x38;
}

// V2 frame pool: map<unsigned, vector<T*>*> at owner+0x2d8 keyed by self+0x44.
void* V2FramePoolAt_1407e4750(std::uint8_t* self, std::uint32_t index, std::uint8_t* owner) {
    std::uint8_t* header = owner + 0x2d8;
    if (F<void*>(header, 0x8) != nullptr) {
        std::uint32_t key = F<std::uint32_t>(self, 0x44);
        std::uint8_t* best = MapLowerBoundU32(header, key);
        if (header != best && key >= F<std::uint32_t>(best, 0x20)) {
            void*** vec = F<void***>(best, 0x28);
            if (vec != nullptr) {
                void** begin = vec[0];
                std::uint64_t count = static_cast<std::uint64_t>(vec[1] - begin);
                if (static_cast<std::uint64_t>(index) < count) {
                    void* r = begin[index];
                    if (r != nullptr) return r;
                }
            }
        }
    }
    ThrowOutOfRange(GB_GP(const char, 0x140cb5e60));  // "V2 frame pool storage unavailable"
}

// --- BindRecoveredPetBattleOwners lambda managers ------------------------------

// {lambda(int)#1}
std::uint64_t Manager_1407e7640(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cb7a80));
}
// {lambda(gt::ClientPetBattleStorage&)#1}
std::uint64_t Manager_1407e7680(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cb7a70));
}
// {lambda(gt::ClientPetBattleStorage&, gt::ePetStatusType, int)#1}
std::uint64_t Manager_1407e76c0(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cb7a60));
}
// {lambda(gt::ClientPetBattleStorage&, int, gt::ePetStatusType, int, int)#1}
std::uint64_t Manager_1407e7700(void** dest, void** src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140cb7a30));
}
// {lambda(gt::ClientPetBattleStorage&, int, gt::ePetStatusType)#1}
std::uint64_t Manager_1407e7730(void** dest, void** src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140cb7a20));
}
// {lambda(gt::ClientPetBattleStorage&, int, int, int, int)#1}
std::uint64_t Manager_1407e7760(void** dest, void** src, std::int32_t op) {
    return ManagerLocal8(dest, src, op, GB_GP(void, 0x140cb7a10));
}

// --- V1 particle pool lambdas -------------------------------------------------
// closure[0] = owners: std::function overrides at +0x118 (replace) and +0x138
// (observe), pool map<unsigned, ParticlePool*> at +0xf0, particle context at
// +0x88.  Arguments of the std::functions are passed by reference.

namespace {

// Arguments passed by value (float extras), shared body.
std::uint64_t PoolV1(std::uint8_t** closure, std::uint32_t key, std::uint32_t a3, float f4, float f5,
                     float f6, float f7, std::uint32_t last, const char* msg) {
    std::uint8_t* owners = *closure;
    if (Fn(owners, 0x118)->manager != nullptr) {
        std::uint32_t k = key;
        std::uint32_t b = a3;
        float c = f4, d = f5, e = f6, g = f7;
        std::uint32_t z1 = 0;
        std::uint32_t z0 = last;
        return Invoke<std::uint64_t>(Fn(owners, 0x118), &k, &b, &c, &d, &e, &g, &z1, &z0);
    }
    std::uint8_t* header = owners + 0xf0;
    if (F<void*>(header, 0x8) == nullptr) ThrowRuntimeError(msg);
    std::uint8_t* node = MapLowerBoundU32(header, key);
    if (header == node || key < F<std::uint32_t>(node, 0x20)) ThrowRuntimeError(msg);
    void* pool = F<void*>(node, 0x28);
    if (pool == nullptr) ThrowRuntimeError(msg);
    if (Fn(owners, 0x138)->manager != nullptr) {
        std::uint32_t k = key;
        std::uint32_t b = a3;
        float c = f4, d = f5, e = f6, g = f7;
        std::uint32_t z1 = 0;
        std::uint32_t z0 = last;
        Invoke<std::uint64_t>(Fn(owners, 0x138), &k, &b, &c, &d, &e, &g, &z1, &z0);
        pool = F<void*>(node, 0x28);
        owners = *closure;
    }
    return sub_14077abe0(pool, a3, f4, f5, f6, f7, 0, last, owners + 0x88, nullptr);
}

}  // namespace

std::uint64_t HeadPunchV1_1407e77a0(std::uint8_t** closure, std::uint32_t id, std::uint32_t a3, float f4,
                                    float f5, float f6, float f7) {
    return PoolV1(closure, id, a3, f4, f5, f6, f7, 0, GB_GP(const char, 0x140cb6860));
}

std::uint64_t TargetFlurryV1_1407e7a60(std::uint8_t** closure, std::uint32_t id, std::uint32_t a3, float f4,
                                       float f5, float f6, float f7) {
    return PoolV1(closure, id, a3, f4, f5, f6, f7, 0, GB_GP(const char, 0x140cb6880));
}

std::uint64_t BeamSprayV1_1407e7d20(std::uint8_t** closure, std::uint32_t id, std::uint32_t a3, float f4,
                                    float f5, float f6, float f7) {
    return PoolV1(closure, id + 0x7c, a3, f4, f5, f6, f7, 0, GB_GP(const char, 0x140cb68a8));
}

std::uint64_t ShotgunV1_1407e7fe0(std::uint8_t** closure, std::uint32_t id, std::uint32_t a3, float f4,
                                  float f5, float f6, float f7) {
    return PoolV1(closure, id + 0x7c, a3, f4, f5, f6, f7, 0, GB_GP(const char, 0x140cb68c7));
}

// Closure with four captured float pointers (closure[1..4]).
std::uint64_t TintedLaunchV1_1407e82a0(std::uint8_t** closure, std::uint32_t id, std::uint32_t a3) {
    std::uint32_t key = id + 0x7c;
    std::uint8_t* owners = closure[0];
    auto P = [closure](int i) { return *reinterpret_cast<float*>(closure[i]); };
    if (Fn(owners, 0x118)->manager != nullptr) {
        float g = P(4), e = P(3), d = P(2), c = P(1);
        std::uint32_t k = key;
        std::uint32_t b = a3;
        std::uint32_t z1 = 0, z0 = 0;
        return Invoke<std::uint64_t>(Fn(owners, 0x118), &k, &b, &c, &d, &e, &g, &z1, &z0);
    }
    const char* msg = GB_GP(const char, 0x140cb68e8);  // "Tinted launch V1 pool unavailable"
    std::uint8_t* header = owners + 0xf0;
    if (F<void*>(header, 0x8) == nullptr) ThrowRuntimeError(msg);
    std::uint8_t* node = MapLowerBoundU32(header, key);
    if (header == node || key < F<std::uint32_t>(node, 0x20)) ThrowRuntimeError(msg);
    void* pool = F<void*>(node, 0x28);
    if (pool == nullptr) ThrowRuntimeError(msg);
    if (Fn(owners, 0x138)->manager != nullptr) {
        float g = P(4), e = P(3), d = P(2), c = P(1);
        std::uint32_t k = key;
        std::uint32_t b = a3;
        std::uint32_t z1 = 0, z0 = 0;
        Invoke<std::uint64_t>(Fn(owners, 0x138), &k, &b, &c, &d, &e, &g, &z1, &z0);
        pool = F<void*>(node, 0x28);
        owners = closure[0];
    }
    float y = P(2);
    float x = P(1);
    float e4 = P(4);
    float e3 = P(3);
    return sub_14077abe0(pool, a3, x, y, e3, e4, 0, 0, owners + 0x88, nullptr);
}

// Closure with three captured float pointers; the fifth particle value is the
// by-value argument f4.
std::uint64_t PunchStartMuzzleV1_1407e8560(std::uint8_t** closure, std::uint32_t id, std::uint32_t a3,
                                           float f4) {
    std::uint32_t key = id + 0x7c;
    std::uint8_t* owners = closure[0];
    auto P = [closure](int i) { return *reinterpret_cast<float*>(closure[i]); };
    if (Fn(owners, 0x118)->manager != nullptr) {
        float g = P(3), d = P(2), c = P(1);
        float e = f4;
        std::uint32_t k = key;
        std::uint32_t b = a3;
        std::uint32_t z1 = 0, z0 = 0;
        return Invoke<std::uint64_t>(Fn(owners, 0x118), &k, &b, &c, &d, &e, &g, &z1, &z0);
    }
    const char* msg = GB_GP(const char, 0x140cb6910);  // "Punch-start muzzle V1 pool unavailable"
    std::uint8_t* header = owners + 0xf0;
    if (F<void*>(header, 0x8) == nullptr) ThrowRuntimeError(msg);
    std::uint8_t* node = MapLowerBoundU32(header, key);
    if (header == node || key < F<std::uint32_t>(node, 0x20)) ThrowRuntimeError(msg);
    void* pool = F<void*>(node, 0x28);
    if (pool == nullptr) ThrowRuntimeError(msg);
    if (Fn(owners, 0x138)->manager != nullptr) {
        float g = P(3), d = P(2), c = P(1);
        float e = f4;
        std::uint32_t k = key;
        std::uint32_t b = a3;
        std::uint32_t z1 = 0, z0 = 0;
        Invoke<std::uint64_t>(Fn(owners, 0x138), &k, &b, &c, &d, &e, &g, &z1, &z0);
        pool = F<void*>(node, 0x28);
        owners = closure[0];
    }
    float y = P(2);
    float x = P(1);
    float e3 = P(3);
    return sub_14077abe0(pool, a3, x, y, f4, e3, 0, 0, owners + 0x88, nullptr);
}

std::uint64_t PunchStartParticle_1407e8820(std::uint8_t** closure, std::uint32_t id, std::uint32_t a3,
                                           float f4, float f5, float f6, float f7, std::uint32_t a8) {
    return PoolV1(closure, id + 0x7c, a3, f4, f5, f6, f7, a8, GB_GP(const char, 0x140cb6938));
}

// --- avatar distance lambda -------------------------------------------------------
// closure: [0] = NetAvatar (record source at +0x1200 when present), [1] = &x,
// [2] = &y, [3] = owners (std::function overrides).  Returns the distance from
// the avatar position (bytes +0xe90 / +0xe94) to (x, y).
float AvatarDistance_1407e8ae0(void** closure) {
    std::uint8_t* av = static_cast<std::uint8_t*>(closure[0]);
    std::uint8_t* src = F<std::uint8_t*>(av, 0x1200);
    if (src == nullptr) src = av;
    float* px = static_cast<float*>(closure[1]);
    std::uint32_t pos_x;
    std::uint32_t pos_y;
    std::memcpy(&pos_x, src + 0xe90, 4);
    std::memcpy(&pos_y, src + 0xe94, 4);
    float xy[2] = {*px, *static_cast<float*>(closure[2])};
    std::uint8_t* owners = static_cast<std::uint8_t*>(closure[3]);
    if (Fn(owners, 0x2a8)->manager != nullptr) {
        float a_xy[2] = {xy[0], xy[1]};
        std::uint32_t a_pos[2] = {pos_x, pos_y};
        Invoke<void>(Fn(owners, 0x2a8), a_pos, a_xy);
        px = static_cast<float*>(closure[1]);
        av = static_cast<std::uint8_t*>(closure[0]);
    } else if (Fn(owners, 0x158)->manager != nullptr) {
        Invoke<void>(Fn(owners, 0x158));
        px = static_cast<float*>(closure[1]);
        av = static_cast<std::uint8_t*>(closure[0]);
    }
    std::uint64_t packed_xy;
    std::memcpy(&packed_xy, xy, 8);
    sub_14075f480(static_cast<std::uint64_t>(pos_x) | (static_cast<std::uint64_t>(pos_y) << 32), packed_xy);

    src = F<std::uint8_t*>(av, 0x1200);
    if (src == nullptr) src = av;
    float sx;
    float sy;
    std::memcpy(&sx, src + 0xe90, 4);
    std::memcpy(&sy, src + 0xe94, 4);
    float dx = *px - sx;
    float dy = *static_cast<float*>(closure[2]) - sy;
    owners = static_cast<std::uint8_t*>(closure[3]);
    if (Fn(owners, 0x2c8)->manager != nullptr) {
        float a_dx = dx;
        float a_dy = dy;
        Invoke<void>(Fn(owners, 0x2c8), &a_dx, &a_dy);
    } else if (Fn(owners, 0x178)->manager != nullptr) {
        Invoke<void>(Fn(owners, 0x178));
    }
    return sub_1407a7e30(dx, dy);
}

// --- storage deque lookup ---------------------------------------------------------
// std::deque of 0x8058-byte records (one per buffer); returns the record whose
// int at +8 equals *key, or nullptr.
std::uint8_t* FindStorageRecord_1407e8d20(std::uint8_t** closure, const std::int32_t* key) {
    std::uint8_t* dq = *closure;
    std::uint8_t* cur = F<std::uint8_t*>(dq, 0x10);
    std::uint8_t* finish = F<std::uint8_t*>(dq, 0x30);
    if (cur == finish) return nullptr;
    std::int32_t k = *key;
    std::uint8_t* last = F<std::uint8_t*>(dq, 0x20);
    std::uint8_t** node = F<std::uint8_t**>(dq, 0x28);
    for (;;) {
        if (k == F<std::int32_t>(cur, 0x8)) return cur;
        cur += 0x8058;
        if (cur == last) {
            cur = node[1];
            if (finish == cur) return nullptr;
            ++node;
            last = cur + 0x8058;
        } else if (finish == cur) {
            return nullptr;
        }
    }
}

// --- Steam event service ------------------------------------------------------------

void SteamEventNotify_1407ea2f0(std::uint8_t** closure, std::uint8_t* a2, const std::uint32_t* a3) {
    std::uint8_t* owners = *closure;
    std::uint32_t v = *a3;
    if (Fn(owners, 0x200)->manager != nullptr) Invoke<void>(Fn(owners, 0x200));
    if (*a2 != 0 && sub_14080a9d0(a2, owners) != 0) sub_14080aab0(a2, v, owners);
}

std::int32_t SteamEventDispatch_1407ea350(void** self, const char* name, void* arg) {
    std::uint64_t n = sub_1409e1260(name) + 1;
    char* buf = static_cast<char*>(sub_140af2030(n));
    struct BufGuard {
        char* p;
        std::uint64_t n;
        ~BufGuard() { sub_140af1ff0(p, n); }
    } guard{buf, n};
    sub_1409e1470(buf, name, n);
    return sub_140886650(self[0], self[1], buf, buf + n, arg);
}

// Returns the service std::function, throwing
// runtime_error("Steam event service unavailable: " + name) when it is empty.
RawStdFunction* SteamEventService_1407ea3e0(RawStdFunction* fn, const char* name) {
    if (fn->manager != nullptr) return fn;
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard eguard{exc, true};
        RawString prefix;
        char alloc;
        sub_140075c40(&prefix, GB_GP(const char, 0x140cb69e8), &alloc);  // "Steam event service unavailable: "
        StringGuard g1{&prefix};
        RawString msg;
        sub_140ad27c0(&msg, sub_140ad0ee0(&prefix, name));
        StringGuard g2{&msg};
        sub_140ac60b0(exc, &msg);
        eguard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

std::uint64_t SteamAddParticle_1407ea4c0(std::uint8_t* self, const std::uint16_t* tile, std::uint32_t id,
                                         float a4, float a5) {
    std::uint16_t t = *tile;
    float y = static_cast<float>(static_cast<std::uint8_t>(t >> 8)) * 32.0f + 16.0f;
    float x = static_cast<float>(static_cast<std::uint8_t>(t)) * 32.0f + 16.0f;
    RawStdFunction* fn = SteamEventService_1407ea3e0(Fn(self, 0xa0), GB_GP(const char, 0x140cb6a0a));  // "addParticle"
    std::uint32_t a_id = id;
    std::uint32_t z58 = 0;
    float a_y = y;
    std::uint32_t z54 = 0;
    float a_x = x;
    float a_4 = a4;
    float a_5 = a5;
    if (fn->manager == nullptr) sub_140b99cb0();
    return Invoke<std::uint64_t>(fn, &a_id, &a_x, &a_y, &a_4, &a_5, &z58, &z54);
}

namespace {

// Inline std::string(const char*) construction.
void MakeString(RawString* s, const char* text) {
    s->p = s->buf;
    std::uint64_t n = sub_1409e1260(text);
    std::uint64_t len = n;
    char* d;
    if (n > 0xf) {
        d = sub_140ad2550(s, &len, 0);
        s->p = d;
        s->cap = len;
        sub_1409e1470(d, text, n);
        n = len;
        d = s->p;
    } else if (n == 1) {
        s->buf[0] = *text;
        d = s->buf;
    } else if (n == 0) {
        d = s->buf;
    } else {
        sub_1409e1470(s->buf, text, n);
        n = len;
        d = s->p;
    }
    d[n] = 0;
    s->n = n;
}

}  // namespace

void SteamPlayPositioned_1407ea5d0(std::uint8_t* self, const std::uint16_t* tile, const char* name) {
    std::uint16_t t = *tile;
    float y = static_cast<float>(static_cast<std::uint8_t>(t >> 8)) * 32.0f + 16.0f;
    float x = static_cast<float>(static_cast<std::uint8_t>(t)) * 32.0f + 16.0f;
    RawStdFunction* fn =
        SteamEventService_1407ea3e0(Fn(self, 0x80), GB_GP(const char, 0x140cb6a16));  // "playPositioned"
    RawString s;
    MakeString(&s, name);
    StringGuard g{&s};
    float a_x = x;
    float a_y = y;
    if (fn->manager == nullptr) sub_140b99cb0();
    Invoke<void>(fn, &a_x, &a_y, &s);
}

void SteamPlayItem_1407ea750(std::uint8_t* self, const std::uint16_t* tile) {
    std::uint16_t t = *tile;
    float y = static_cast<float>(static_cast<std::uint8_t>(t >> 8)) * 32.0f + 16.0f;
    float x = static_cast<float>(static_cast<std::uint8_t>(t)) * 32.0f + 16.0f;
    RawStdFunction* get = SteamEventService_1407ea3e0(Fn(self, 0x40), GB_GP(const char, 0x140cb6a25));  // "getItem"
    std::uint16_t item = tile[10];
    if (get->manager == nullptr) sub_140b99cb0();
    void* rec = Invoke<void*>(get, &item);
    if (rec == nullptr) ThrowOutOfRange(GB_GP(const char, 0x140cb6a30));  // "Steam event item record unavailable"
    RawStdFunction* play =
        SteamEventService_1407ea3e0(Fn(self, 0x80), GB_GP(const char, 0x140cb6a16));  // "playPositioned"
    RawString s;
    sub_140741100(&s, rec);
    StringGuard g{&s};
    float a_x = x;
    float a_y = y;
    if (play->manager == nullptr) sub_140b99cb0();
    Invoke<void>(play, &a_x, &a_y, &s);
}

}  // namespace gt::world

GB_HOOK(0x1407e42e0, gt::world::Particle111Render_1407e42e0)
GB_HOOK(0x1407e4680, gt::world::V1FramePoolAt_1407e4680)
GB_HOOK(0x1407e4750, gt::world::V2FramePoolAt_1407e4750)
GB_HOOK(0x1407e7640, gt::world::Manager_1407e7640)
GB_HOOK(0x1407e7680, gt::world::Manager_1407e7680)
GB_HOOK(0x1407e76c0, gt::world::Manager_1407e76c0)
GB_HOOK(0x1407e7700, gt::world::Manager_1407e7700)
GB_HOOK(0x1407e7730, gt::world::Manager_1407e7730)
GB_HOOK(0x1407e7760, gt::world::Manager_1407e7760)
GB_HOOK(0x1407e77a0, gt::world::HeadPunchV1_1407e77a0)
GB_HOOK(0x1407e7a60, gt::world::TargetFlurryV1_1407e7a60)
GB_HOOK(0x1407e7d20, gt::world::BeamSprayV1_1407e7d20)
GB_HOOK(0x1407e7fe0, gt::world::ShotgunV1_1407e7fe0)
GB_HOOK(0x1407e82a0, gt::world::TintedLaunchV1_1407e82a0)
GB_HOOK(0x1407e8560, gt::world::PunchStartMuzzleV1_1407e8560)
GB_HOOK(0x1407e8820, gt::world::PunchStartParticle_1407e8820)
GB_HOOK(0x1407e8ae0, gt::world::AvatarDistance_1407e8ae0)
GB_HOOK(0x1407e8d20, gt::world::FindStorageRecord_1407e8d20)
GB_HOOK(0x1407ea2f0, gt::world::SteamEventNotify_1407ea2f0)
GB_HOOK(0x1407ea350, gt::world::SteamEventDispatch_1407ea350)
GB_HOOK(0x1407ea3e0, gt::world::SteamEventService_1407ea3e0)
GB_HOOK(0x1407ea4c0, gt::world::SteamAddParticle_1407ea4c0)
GB_HOOK(0x1407ea5d0, gt::world::SteamPlayPositioned_1407ea5d0)
GB_HOOK(0x1407ea750, gt::world::SteamPlayItem_1407ea750)
