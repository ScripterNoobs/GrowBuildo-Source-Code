// Batch gt-0250 (index 249, avatar / players / pets): 0x140381730..0x140383850.
//
// Mostly std::function closure managers/invokers of the lambdas created in
//   NativeWorldParticles::NativeWorldParticles(NativeAvatarResources&,
//       gt::ParticleSystem&, gt::ItemDatabase const&,
//       std::function<gt::WorldCamera const*()>, std::function<float(std::string const&)>)
// (typeinfo names from RTTI), the native pet / particle owner bridges
// ("native ... owner unavailable" errors), several std::map _M_erase
// instantiations, a std::map<uint32, ShoeEntry>::operator[] user and a few
// small constructors/destructors of std::function bundles.
//
// Translated from text/chunks/140377a20.asm (Hex-Rays drops float args of
// sub_14075f560 and mis-renders the noreturn throw paths as loops/JUMPOUT).
//
// Raw layouts used (opaque objects, reached with GB_FIELD):
//   closure storage[0]       -> owner object `self`
//   self+0x708               -> particle registry; +0x388 std::map<uint32, T*> header
//   registry node +0x28      -> particle object: +0x24/+0x28 int size,
//                               +0x74/+0x78 int, +0x7c/+0x80 float
//   self+0x388 / +0x418      -> std::map headers (shoe-surface maps)
//   self+0x15a98             -> pet app: +0x1470 u64 id, +0x1478 -> +0x88, +0x15c8 u32
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>
#include <gt/types_options.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                       // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);               // operator delete(void*, size_t)
void sub_140acf650(void* str);                                 // basic_string::_M_dispose
void* sub_140af2120(std::uint64_t size);                       // __cxa_allocate_exception
void sub_140af2410(void* e);                                   // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* tinfo, void (*dtor)(void*));  // __cxa_throw
[[noreturn]] void sub_140b99cb0();                             // std::__throw_bad_function_call
gt::RbNodeBase* sub_140aec1b0(gt::RbNodeBase* n);              // _Rb_tree_decrement
gt::RbNodeBase* sub_140aec260(gt::RbNodeBase* n);              // _Rb_tree_increment
void sub_140aecde0(bool insert_left, gt::RbNodeBase* z, gt::RbNodeBase* p,
                   gt::RbNodeBase* header);                    // _Rb_tree_insert_and_rebalance
void sub_140aa9330(void* e, const char* what);   // exception ctor (typeinfo via 0x140d06a60)
void sub_140aa9490(void* e);                     // its destructor
void sub_140aa5ba0(void* e, const char* what);   // exception ctor (typeinfo via 0x140d06a10)
void sub_140aa5e20(void* e);                     // its destructor

// original code
char* sub_140008d50();
std::uint64_t sub_14035d420(void* self, std::uint32_t id);
std::uint64_t sub_14035d480(void* self, std::uint32_t id);
void sub_14035d930(void* self, void* registry, void* camera_fn);
void sub_14002e760(void* self);
float sub_14075f560(void* fns, float a, float b);
std::uint32_t sub_14075f4c0(void* fns, std::uint32_t a, std::uint32_t b);
void sub_140001e00(void* fns);
std::uint64_t sub_1405d4b90(void* particle, std::uint32_t flag);
void sub_140284ee0(void* p);
void sub_1401cddf0(void* p);
void sub_140382670(gt::RbNodeBase* n);
void sub_140382820(gt::RbNodeBase* n);
void sub_140382bf0(gt::RbNodeBase* n);
void sub_140382e20(gt::RbNodeBase* n);
void sub_1403933b0();
void sub_14038d6f0();
void sub_14038bb20();
void sub_14038c9c0();
void sub_14038d410();
}

namespace gt::avatar {
namespace {

using gt::RbNodeBase;
using gt::enet::RawStdFunction;
using gt::enet::StdFunctionManager;

constexpr int kGetTypeInfo = 0;
constexpr int kGetFunctorPtr = 1;
constexpr int kCloneFunctor = 2;
constexpr int kDestroyFunctor = 3;

inline std::uint32_t NodeKey(const RbNodeBase* n) { return GB_FIELD(std::uint32_t, n, 0x20); }

// lower_bound on a std::map<uint32_t, ...> given its header node.
inline RbNodeBase* LowerBound(RbNodeBase* header, std::uint32_t key) {
    RbNodeBase* y = header;
    RbNodeBase* x = header->parent;
    while (x != nullptr) {
        if (NodeKey(x) < key) {
            x = x->right;
        } else {
            y = x;
            x = x->left;
        }
    }
    return y;
}

// Frees an allocated exception object if its constructor throws.
struct ExcGuard {
    void* e;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(e);
    }
};

[[noreturn]] void ThrowA60(std::uint64_t what_va_unused, const char* what) {
    (void)what_va_unused;
    void* e = sub_140af2120(16);
    ExcGuard g{e, true};
    sub_140aa9330(e, what);
    g.armed = false;
    sub_140af2760(e, GB_G(void*, 0x140d06a60), &sub_140aa9490);
}

// Destroys a std::function (manager op 3) when it holds a target.
struct FnGuard {
    RawStdFunction* f;
    ~FnGuard() {
        if (f->manager != nullptr) f->manager(f, f, kDestroyFunctor);
    }
};

inline void DestroyFn(RawStdFunction* f) {
    if (f->manager != nullptr) f->manager(f, f, kDestroyFunctor);
}

// _M_manager of a locally stored, trivially copyable lambda without state
// to clone (ops 2/3 do nothing).
inline bool ManagerNoClone(void** dest, void* src, int op, std::uint64_t typeinfo_va_unused,
                           void* typeinfo) {
    (void)typeinfo_va_unused;
    if (op == kGetTypeInfo) {
        *dest = typeinfo;
        return false;
    }
    if (op == kGetFunctorPtr) *dest = src;
    return false;
}

// _M_manager of a locally stored lambda capturing one pointer.
inline bool ManagerClone8(void** dest, void** src, int op, void* typeinfo) {
    if (op == kGetTypeInfo) {
        *dest = typeinfo;
        return false;
    }
    if (op == kGetFunctorPtr) {
        *dest = src;
    } else if (op == kCloneFunctor) {
        *dest = *src;
    }
    return false;
}

// Bundle of three empty std::function objects passed to 0x14075f4c0/0x14075f560.
struct FnTriple {
    RawStdFunction f[3];
};
static_assert(sizeof(FnTriple) == 0x60);

struct FnTripleGuard {
    FnTriple* p;
    bool armed;
    ~FnTripleGuard() {
        if (armed) sub_140001e00(p);
    }
};

inline void DestroyTriple(FnTriple* t) {
    DestroyFn(&t->f[2]);
    DestroyFn(&t->f[1]);
    DestroyFn(&t->f[0]);
}

// Particle object registered under `key` in the registry at self+0x708.
inline char* FindParticle(char* self, std::uint32_t key, const char* what) {
    char* reg = GB_FIELD(char*, self, 0x708);
    RbNodeBase* header = reinterpret_cast<RbNodeBase*>(reg + 0x388);
    if (header->parent != nullptr) {
        RbNodeBase* n = LowerBound(header, key);
        if (n != header && !(key < NodeKey(n))) {
            char* particle = GB_FIELD(char*, n, 0x28);
            if (particle != nullptr) return particle;
        }
    }
    ThrowA60(0, what);
}

// Shared body of 0x140381f50 / 0x140383850.
inline char* RefreshCameraState(char* self) {
    GB_FIELD(std::uint32_t, self, 0xa28) = GB_FIELD(std::uint32_t, sub_140008d50(), 0xe59c);
    RawStdFunction* fn = &GB_FIELD(RawStdFunction, self, 0x720);
    if (fn->manager == nullptr) sub_140b99cb0();
    auto inv = reinterpret_cast<const std::uint32_t* (*)(void*)>(fn->invoker);
    const std::uint32_t* r = inv(fn);
    std::uint32_t v0 = r[0], v1 = r[1], v2 = r[6], v3 = r[7];  // shufps 0xe4 of [r] and [r+0x10]
    std::uint32_t* out = &GB_FIELD(std::uint32_t, self, 0xa50);
    out[0] = v0;
    out[1] = v1;
    out[2] = v2;
    out[3] = v3;
    return self + 0xa28;
}

template <class F>
inline void EraseTree(RbNodeBase* x, F drop, void (*recurse)(RbNodeBase*)) {
    while (x != nullptr) {
        recurse(x->right);
        RbNodeBase* y = x->left;
        drop(x);
        x = y;
    }
}

}  // namespace

// ---- std::function managers of NativeWorldParticles ctor lambdas ----------

// 0x140381730: lambda()#6
bool LambdaVoid6_Manager(void** dest, void* src, int op) {
    return ManagerNoClone(dest, src, op, 0, GB_GP(void, 0x140c334e0));
}

// 0x140381760: invoker of a lambda returning self+0xa18 after filling it.
char* Lambda_FillA18_Invoke(char** closure) {
    char* self = *closure;
    std::uint64_t v = GB_FIELD(std::uint64_t, self, 0x718);
    char* r = self + 0xa18;
    GB_FIELD(std::uint32_t, r, 0) = 0x10000000;
    GB_FIELD(std::uint64_t, r, 8) = v;
    return r;
}

// 0x140381780: lambda(unsigned int)#1
bool LambdaUInt1_Manager(void** dest, void* src, int op) {
    return ManagerNoClone(dest, src, op, 0, GB_GP(void, 0x140c33510));
}

// 0x1403817b0: lambda()#3
bool LambdaVoid3_Manager(void** dest, void* src, int op) {
    return ManagerNoClone(dest, src, op, 0, GB_GP(void, 0x140c33520));
}

// 0x1403817e0: lambda(float,float)#1
bool LambdaFloatFloat1_Manager(void** dest, void* src, int op) {
    return ManagerNoClone(dest, src, op, 0, GB_GP(void, 0x140c33540));
}

// 0x140381810: lambda()#1
bool LambdaVoid1_Manager(void** dest, void* src, int op) {
    return ManagerNoClone(dest, src, op, 0, GB_GP(void, 0x140c33550));
}

// 0x140381840: initialises a block of std::function members (all bound to
// `owner`) and returns it.
std::uint64_t* InitCallbackBlock(std::uint64_t* o, std::uint64_t owner) {
    std::uint64_t mgr20 = GB_G(std::uint64_t, 0x140c33758);
    o[0] = owner;
    o[1] = owner;
    o[6] = 0; o[7] = 0;            // +0x30
    o[10] = 0; o[11] = 0;          // +0x50
    o[14] = 0; o[15] = 0;          // +0x70
    o[22] = 0; o[23] = 0;          // +0xb0
    o[34] = 0; o[35] = 0;          // +0x110
    o[2] = 0; o[3] = 0;            // +0x10
    o[8] = 0; o[9] = 0;            // +0x40
    o[12] = 0; o[13] = 0;          // +0x60
    o[16] = 0; o[17] = 0;          // +0x80
    o[24] = 0; o[25] = 0;          // +0xc0
    o[36] = 0; o[37] = 0;          // +0x120
    o[4] = mgr20;                  // +0x20
    o[5] = reinterpret_cast<std::uint64_t>(&sub_1403933b0);
    o[18] = owner;                 // +0x90
    o[19] = 0;
    o[20] = GB_G(std::uint64_t, 0x140c33760);  // +0xa0
    o[21] = reinterpret_cast<std::uint64_t>(&sub_14038d6f0);
    o[26] = owner;                 // +0xd0
    o[27] = 0;
    o[28] = GB_G(std::uint64_t, 0x140c33768);  // +0xe0
    o[29] = reinterpret_cast<std::uint64_t>(&sub_14038bb20);
    o[30] = owner;                 // +0xf0
    o[31] = 0;
    o[32] = GB_G(std::uint64_t, 0x140c33770);  // +0x100
    o[33] = reinterpret_cast<std::uint64_t>(&sub_14038c9c0);
    return o;
}

// 0x140381990: returns the constant 0x6000000.
std::uint32_t Const6000000() { return 0x6000000; }

// 0x1403819a0: lambda()#2
bool LambdaVoid2_Manager(void** dest, void** src, int op) {
    return ManagerClone8(dest, src, op, GB_GP(void, 0x140c33530));
}
// 0x1403819e0: lambda()#4
bool LambdaVoid4_Manager(void** dest, void** src, int op) {
    return ManagerClone8(dest, src, op, GB_GP(void, 0x140c33500));
}
// 0x140381a20: lambda()#5
bool LambdaVoid5_Manager(void** dest, void** src, int op) {
    return ManagerClone8(dest, src, op, GB_GP(void, 0x140c334f0));
}
// 0x140381a60: lambda()#8
bool LambdaVoid8_Manager(void** dest, void** src, int op) {
    return ManagerClone8(dest, src, op, GB_GP(void, 0x140c334a0));
}
// 0x140381aa0: lambda()#9
bool LambdaVoid9_Manager(void** dest, void** src, int op) {
    return ManagerClone8(dest, src, op, GB_GP(void, 0x140c33490));
}
// 0x140381ae0: lambda(unsigned int,int,int)#1
bool LambdaUIntIntInt1_Manager(void** dest, void** src, int op) {
    return ManagerClone8(dest, src, op, GB_GP(void, 0x140c33480));
}
// 0x140381b20: lambda(unsigned int,int,int)#2
bool LambdaUIntIntInt2_Manager(void** dest, void** src, int op) {
    return ManagerClone8(dest, src, op, GB_GP(void, 0x140c33470));
}
// 0x140381b60: lambda(unsigned int,bool)#1
bool LambdaUIntBool1_Manager(void** dest, void** src, int op) {
    return ManagerClone8(dest, src, op, GB_GP(void, 0x140c33460));
}
// 0x140381ba0: lambda(gt::AvatarSpecializedApp&, std::string const&)#1
bool LambdaAppString1_Manager(void** dest, void** src, int op) {
    return ManagerClone8(dest, src, op, GB_GP(void, 0x140c335c8));
}

// ---- pet owner bridges -------------------------------------------------------

// 0x140381be0: rendered pet owner for id *key.
std::uint64_t RenderedPetOwner_Invoke(char** closure, const std::uint32_t* key) {
    char* app = GB_FIELD(char*, *closure, 0x15a98);
    std::uint32_t expect = GB_FIELD(std::uint32_t, app, 0x15c8) + 0xef0;
    if (*key == expect) {
        return GB_FIELD(std::uint64_t, GB_FIELD(char*, app, 0x1478), 0x88);
    }
    ThrowA60(0, GB_GP(const char, 0x140c319a0));  // "native rendered pet owner unavailable"
}

// 0x140381c60: pet avatar-copy owner for *key.
std::uint32_t PetAvatarCopyOwner_Invoke(char** closure, const std::uint64_t* key) {
    char* app = GB_FIELD(char*, *closure, 0x15a98);
    if (*key == GB_FIELD(std::uint64_t, app, 0x1470)) {
        return GB_FIELD(std::uint32_t, app, 0x15c8);
    }
    ThrowA60(0, GB_GP(const char, 0x140c319c8));  // "native pet avatar-copy owner unavailable"
}

// 0x140381cd0: lambda(unsigned int,int,int): particle size.
std::int32_t ParticleSize_Invoke(char** closure, const std::uint32_t* key, const std::int32_t* w,
                                 const std::int32_t* h) {
    char* p = FindParticle(*closure, *key, GB_GP(const char, 0x140c319f8));
    std::int32_t hv = *h;
    std::int32_t wv = *w;
    std::int32_t base = GB_FIELD(std::int32_t, p, 0x24);
    GB_FIELD(float, p, 0x7c) = static_cast<float>(wv);
    GB_FIELD(float, p, 0x80) = static_cast<float>(hv);
    GB_FIELD(std::int32_t, p, 0x74) = base / wv;
    std::int32_t q = base / hv;
    GB_FIELD(std::int32_t, p, 0x78) = q;
    return q;
}

// 0x140381de0: lambda(unsigned int,int,int): particle frame grid.
std::int32_t ParticleFrame_Invoke(char** closure, const std::uint32_t* key, const std::int32_t* w,
                                  const std::int32_t* h) {
    char* p = FindParticle(*closure, *key, GB_GP(const char, 0x140c31a20));
    std::int32_t hv = *h;
    std::int32_t wv = *w;
    std::int32_t a = GB_FIELD(std::int32_t, p, 0x24);
    GB_FIELD(std::int32_t, p, 0x74) = wv;
    GB_FIELD(std::int32_t, p, 0x78) = hv;
    std::int32_t q0 = a / wv;
    std::int32_t q1 = GB_FIELD(std::int32_t, p, 0x28) / hv;
    GB_FIELD(float, p, 0x7c) = static_cast<float>(q0);
    GB_FIELD(float, p, 0x80) = static_cast<float>(q1);
    return q1;
}

// 0x140381ef0: calls the std::function at owner+0x1d8 and returns field +8
// of its result.
std::uint64_t Owner1d8_Invoke(char** closure) {
    char* o = *closure;
    RawStdFunction* fn = &GB_FIELD(RawStdFunction, o, 0x1d8);
    if (fn->manager == nullptr) sub_140b99cb0();
    char* r = reinterpret_cast<char* (*)(void*)>(fn->invoker)(fn);
    return GB_FIELD(std::uint64_t, r, 8);
}

// 0x140381f20: calls the std::function at owner+0x148 and returns *result.
std::uint32_t Owner148_Invoke(char** closure) {
    char* o = *closure;
    RawStdFunction* fn = &GB_FIELD(RawStdFunction, o, 0x148);
    if (fn->manager == nullptr) sub_140b99cb0();
    const std::uint32_t* r = reinterpret_cast<const std::uint32_t* (*)(void*)>(fn->invoker)(fn);
    return *r;
}

// 0x140381f50: closure invoker of RefreshCameraState.
char* RefreshCameraState_Invoke(char** closure) { return RefreshCameraState(*closure); }

// 0x140381fb0: forwards a 6-float pet line to the std::function at app+0x15cd8.
std::uint64_t PetLineEndpoint_Invoke(char** closure, const std::uint32_t* v) {
    char* app = *closure;
    RawStdFunction* fn = &GB_FIELD(RawStdFunction, app, 0x15cd8);
    if (fn->manager == nullptr) {
        void* e = sub_140af2120(16);
        ExcGuard g{e, true};
        sub_140aa5ba0(e, GB_GP(const char, 0x140c31a48));  // "native pet line endpoint unavailable"
        g.armed = false;
        sub_140af2760(e, GB_G(void*, 0x140d06a10), &sub_140aa5e20);
    }
    std::uint32_t a[6];
    a[0] = v[0];
    a[1] = v[1];
    a[2] = v[2];
    a[3] = v[3];
    a[4] = v[4];
    a[5] = v[5];
    using Inv = std::uint64_t (*)(void*, void*, void*, void*, void*, void*, void*);
    return reinterpret_cast<Inv>(fn->invoker)(fn, &a[0], &a[1], &a[2], &a[3], &a[4], &a[5]);
}

// 0x140382090: id (64-bit, high half must be 0) -> sub_14035d480 when the
// map at owner+0x388 holds a non-null entry.
std::uint64_t ShoeSurfaceById64_Invoke(char** closure, const std::uint64_t* id) {
    std::uint64_t v = *id;
    if ((v >> 32) != 0) return 0;
    char* o = *closure;
    RbNodeBase* header = reinterpret_cast<RbNodeBase*>(o + 0x388);
    if (header->parent == nullptr) return 0;
    std::uint32_t key = static_cast<std::uint32_t>(v);
    RbNodeBase* n = LowerBound(header, key);
    if (n == header) return 0;
    if (key < NodeKey(n)) return 0;
    if (GB_FIELD(std::uint64_t, n, 0x28) == 0) return 0;
    return sub_14035d480(o, key);
}

// 0x140382110: same with a 32-bit id.
std::uint64_t ShoeSurfaceById32_Invoke(char** closure, const std::uint32_t* id) {
    char* o = *closure;
    RbNodeBase* header = reinterpret_cast<RbNodeBase*>(o + 0x388);
    if (header->parent == nullptr) return 0;
    std::uint32_t key = *id;
    RbNodeBase* n = LowerBound(header, key);
    if (n == header) return 0;
    if (key < NodeKey(n)) return 0;
    if (GB_FIELD(std::uint64_t, n, 0x28) == 0) return 0;
    return sub_14035d480(o, key);
}

// 0x140382190: refreshes the per-id entry of the map at owner+0x410
// (std::map<uint32_t, {int, std::string, int, int}>::operator[]) from the
// surface record in the map at owner+0x380.
std::uint64_t ShoeSurfaceRefresh_Invoke(char** closure, const std::uint64_t* id) {
    std::uint64_t v = *id;
    if ((v >> 32) != 0) return 0;
    char* o = *closure;
    std::uint32_t key = static_cast<std::uint32_t>(v);
    std::uint64_t r = sub_14035d420(o, key);
    if (r == 0) return r;

    RbNodeBase* h1 = reinterpret_cast<RbNodeBase*>(o + 0x388);
    char* src = nullptr;
    if (h1->parent != nullptr) {
        RbNodeBase* n = LowerBound(h1, key);
        if (n != h1 && !(key < NodeKey(n))) src = GB_FIELD(char*, n, 0x28);
    }
    if (src == nullptr) ThrowA60(0, GB_GP(const char, 0x140c31a70));  // "avatar shoe SDK surface unavailable"

    RbNodeBase* header = reinterpret_cast<RbNodeBase*>(o + 0x418);
    RbNodeBase*& root = header->parent;
    RbNodeBase*& leftmost = header->left;
    RbNodeBase*& rightmost = header->right;
    std::uint64_t& count = GB_FIELD(std::uint64_t, o, 0x438);

    RbNodeBase* pos = LowerBound(header, key);
    RbNodeBase* node;
    if (pos != header && !(key < NodeKey(pos))) {
        node = pos;
    } else {
        // _M_emplace_hint_unique(pos, piecewise_construct, {key}, {})
        RbNodeBase* z = static_cast<RbNodeBase*>(sub_140af2030(0x58));
        GB_FIELD(std::uint32_t, z, 0x20) = key;
        GB_FIELD(std::uint64_t, z, 0x28) = 0;
        GB_FIELD(std::uint64_t, z, 0x30) = 0;
        GB_FIELD(std::uint64_t, z, 0x38) = 0;
        GB_FIELD(std::uint64_t, z, 0x40) = 0;
        GB_FIELD(std::uint64_t, z, 0x48) = 0;
        GB_FIELD(std::uint64_t, z, 0x50) = 0;
        GB_FIELD(char*, z, 0x30) = reinterpret_cast<char*>(z) + 0x40;
        GB_FIELD(std::uint64_t, z, 0x50) = 0x2000000020ull;

        // _M_get_insert_hint_unique_pos(pos, key) -> (x, p)
        RbNodeBase* px = nullptr;
        RbNodeBase* pp = nullptr;
        bool unique_pos = false;
        if (pos == header) {
            if (count != 0 && NodeKey(rightmost) < key) {
                px = nullptr;
                pp = rightmost;
            } else {
                unique_pos = true;
            }
        } else if (key < NodeKey(pos)) {
            if (pos == leftmost) {
                px = leftmost;
                pp = leftmost;
            } else {
                RbNodeBase* before = sub_140aec1b0(pos);
                if (NodeKey(before) < key) {
                    if (before->right == nullptr) {
                        px = nullptr;
                        pp = before;
                    } else {
                        px = pos;
                        pp = pos;
                    }
                } else {
                    unique_pos = true;
                }
            }
        } else if (NodeKey(pos) < key) {
            if (pos == rightmost) {
                px = nullptr;
                pp = rightmost;
            } else {
                RbNodeBase* after = sub_140aec260(pos);
                if (key < NodeKey(after)) {
                    if (pos->right == nullptr) {
                        px = nullptr;
                        pp = pos;
                    } else {
                        px = after;
                        pp = after;
                    }
                } else {
                    unique_pos = true;
                }
            }
        } else {
            px = pos;
            pp = nullptr;
        }
        if (unique_pos) {
            // _M_get_insert_unique_pos(key)
            RbNodeBase* x = root;
            RbNodeBase* y = header;
            bool comp = true;
            while (x != nullptr) {
                y = x;
                comp = key < NodeKey(x);
                x = comp ? x->left : x->right;
            }
            RbNodeBase* j = y;
            bool done = false;
            if (comp) {
                if (j == leftmost) {
                    px = nullptr;
                    pp = y;
                    done = true;
                } else {
                    j = sub_140aec1b0(j);
                }
            }
            if (!done) {
                if (NodeKey(j) < key) {
                    px = nullptr;
                    pp = y;
                } else {
                    px = j;
                    pp = nullptr;
                }
            }
        }
        if (pp != nullptr) {
            bool insert_left = px != nullptr || pp == header || key < NodeKey(pp);
            sub_140aecde0(insert_left, z, pp, header);
            ++count;
            node = z;
        } else {
            sub_140acf650(reinterpret_cast<char*>(z) + 0x30);
            sub_140af1ff0(z, 0x58);
            node = px;
        }
    }

    std::int32_t state = GB_FIELD(std::int32_t, src, 0x18);
    char* value = reinterpret_cast<char*>(node) + 0x28;
    if (state == 2000000000) {
        if (GB_FIELD(std::uint64_t, src, 0x50) != 0) state = 1;
    } else {
        state = 1;
    }
    GB_FIELD(std::int32_t, node, 0x28) = state;
    *GB_FIELD(char*, node, 0x30) = 0;
    GB_FIELD(std::uint64_t, node, 0x38) = 0;
    GB_FIELD(std::int32_t, node, 0x50) = GB_FIELD(std::int32_t, src, 0x24);
    GB_FIELD(std::int32_t, node, 0x54) = GB_FIELD(std::int32_t, src, 0x28);
    return reinterpret_cast<std::uint64_t>(value);
}

// ---- std::map _M_erase instantiations ------------------------------------------

// 0x140382670: nodes of 0x30 bytes, trivial value.
void EraseTree30(RbNodeBase* x) {
    EraseTree(x, [](RbNodeBase* n) { sub_140af1ff0(n, 0x30); }, &sub_140382670);
}

// 0x140382820: map<std::string, {u64, std::function}>; nodes of 0x68 bytes.
void EraseTreeStringFn(RbNodeBase* x) {
    EraseTree(
        x,
        [](RbNodeBase* n) {
            RawStdFunction* fn = &GB_FIELD(RawStdFunction, n, 0x48);
            if (fn->manager != nullptr) fn->manager(fn, fn, kDestroyFunctor);
            char* s = GB_FIELD(char*, n, 0x20);
            if (s != reinterpret_cast<char*>(n) + 0x30) {
                sub_140af1ff0(s, GB_FIELD(std::uint64_t, n, 0x30) + 1);
            }
            sub_140af1ff0(n, 0x68);
        },
        &sub_140382820);
}

// 0x140382bf0: nodes of 0x58 bytes, value at +0x38 released by sub_140284ee0.
void EraseTree58(RbNodeBase* x) {
    EraseTree(
        x,
        [](RbNodeBase* n) {
            sub_140284ee0(GB_FIELD(void*, n, 0x38));
            sub_140af1ff0(n, 0x58);
        },
        &sub_140382bf0);
}

// 0x140382e20: map<K, std::unique_ptr<T>> with sizeof(T) == 0x1c8.
void EraseTreeUniquePtr1c8(RbNodeBase* x) {
    EraseTree(
        x,
        [](RbNodeBase* n) {
            void* p = GB_FIELD(void*, n, 0x28);
            if (p != nullptr) {
                sub_1401cddf0(p);
                sub_140af1ff0(p, 0x1c8);
            }
            sub_140af1ff0(n, 0x30);
        },
        &sub_140382e20);
}

// ---- constructors / small wrappers ------------------------------------------------

namespace {
struct BaseGuard {
    void* self;
    bool armed;
    ~BaseGuard() {
        if (armed) sub_14002e760(self);
    }
};
}  // namespace

// 0x140383160: constructor: base init, then wraps the std::function at
// self+0x20 in a heap lambda {app, previous function}.
char* WrappedCameraFnCtor(char* self, char* app) {
    sub_14035d930(self, GB_FIELD(void*, app, 0x708), app + 0x720);
    BaseGuard bg{self, true};
    RawStdFunction* cur = &GB_FIELD(RawStdFunction, self, 0x20);

    RawStdFunction tmp{};
    FnGuard tmp_guard{&tmp};
    RawStdFunction lamfn{};
    FnGuard lam_guard{&lamfn};
    StdFunctionManager m = nullptr;
    void* inv = nullptr;
    if (cur->manager != nullptr) {
        cur->manager(&tmp, cur, kCloneFunctor);
        tmp.manager = cur->manager;
        tmp.invoker = cur->invoker;
        m = cur->manager;
        if (m != nullptr) {
            m(&lamfn, &tmp, kCloneFunctor);
            inv = tmp.invoker;
            m = tmp.manager;
            lamfn.manager = m;
            lamfn.invoker = inv;
        }
    }

    std::uint64_t* h = static_cast<std::uint64_t*>(sub_140af2030(0x28));
    h[3] = 0;
    h[4] = reinterpret_cast<std::uint64_t>(inv);
    h[0] = reinterpret_cast<std::uint64_t>(app);
    h[1] = 0;
    h[2] = 0;
    if (m != nullptr) {
        std::uint64_t s0 = lamfn.storage[0], s1 = lamfn.storage[1];
        h[3] = reinterpret_cast<std::uint64_t>(m);
        lamfn.manager = nullptr;
        lamfn.invoker = nullptr;
        h[1] = s0;
        h[2] = s1;
    }

    RawStdFunction old;
    old.storage[0] = cur->storage[0];
    old.storage[1] = cur->storage[1];
    cur->storage[0] = reinterpret_cast<std::uint64_t>(h);
    cur->storage[1] = 0;
    old.manager = cur->manager;
    old.invoker = cur->invoker;
    cur->manager = GB_G(StdFunctionManager, 0x140c33778);
    cur->invoker = reinterpret_cast<void*>(&sub_14038d410);
    bg.armed = false;
    if (old.manager != nullptr) {
        old.manager(&old, &old, kDestroyFunctor);
        DestroyFn(&lamfn);
    }
    return self;  // lam_guard, tmp_guard destroy lamfn (empty) and tmp
}

// 0x1403833c0: lambda(float,float): sub_14075f560 on an empty function triple.
float FloatFloat_Invoke(void* closure, const float* a, const float* b) {
    (void)closure;
    FnTriple t{};
    FnTripleGuard g{&t, true};
    float r = sub_14075f560(&t, *a, *b);
    g.armed = false;
    DestroyTriple(&t);
    return r;
}

// 0x1403834a0: lambda(unsigned int): sub_14075f4c0(.., 0, *a).
std::uint32_t UInt_Invoke(void* closure, const std::uint32_t* a) {
    (void)closure;
    FnTriple t{};
    FnTripleGuard g{&t, true};
    std::uint32_t r = sub_14075f4c0(&t, 0, *a);
    g.armed = false;
    DestroyTriple(&t);
    return r;
}

// 0x140383570: lambda(unsigned int, unsigned int): sub_14075f4c0(.., *a, *b).
std::uint32_t UIntUInt_Invoke(void* closure, const std::uint32_t* a, const std::uint32_t* b) {
    (void)closure;
    FnTriple t{};
    FnTripleGuard g{&t, true};
    std::uint32_t r = sub_14075f4c0(&t, *a, *b);
    g.armed = false;
    DestroyTriple(&t);
    return r;
}

// 0x140383640: lambda(unsigned int,bool)#1: particle smoothing.
std::uint64_t ParticleSmoothing_Invoke(char** closure, const std::uint32_t* key,
                                       const std::uint8_t* on) {
    char* p = FindParticle(*closure, *key, GB_GP(const char, 0x140c31aa8));
    return sub_1405d4b90(p, *on);
}

// 0x140383710: destroys the eleven std::function members of a 0x160-byte
// callback block, last to first.
void CallbackBlock11_Destroy(char* o) {
    for (int off = 0x140; off >= 0; off -= 0x20) {
        DestroyFn(&GB_FIELD(RawStdFunction, o, off));
    }
}

// 0x140383850: member form of RefreshCameraState.
char* RefreshCameraState_Member(char* self) { return RefreshCameraState(self); }

}  // namespace gt::avatar

GB_HOOK(0x140381730, gt::avatar::LambdaVoid6_Manager)
GB_HOOK(0x140381760, gt::avatar::Lambda_FillA18_Invoke)
GB_HOOK(0x140381780, gt::avatar::LambdaUInt1_Manager)
GB_HOOK(0x1403817b0, gt::avatar::LambdaVoid3_Manager)
GB_HOOK(0x1403817e0, gt::avatar::LambdaFloatFloat1_Manager)
GB_HOOK(0x140381810, gt::avatar::LambdaVoid1_Manager)
GB_HOOK(0x140381840, gt::avatar::InitCallbackBlock)
GB_HOOK(0x140381990, gt::avatar::Const6000000)
GB_HOOK(0x1403819a0, gt::avatar::LambdaVoid2_Manager)
GB_HOOK(0x1403819e0, gt::avatar::LambdaVoid4_Manager)
GB_HOOK(0x140381a20, gt::avatar::LambdaVoid5_Manager)
GB_HOOK(0x140381a60, gt::avatar::LambdaVoid8_Manager)
GB_HOOK(0x140381aa0, gt::avatar::LambdaVoid9_Manager)
GB_HOOK(0x140381ae0, gt::avatar::LambdaUIntIntInt1_Manager)
GB_HOOK(0x140381b20, gt::avatar::LambdaUIntIntInt2_Manager)
GB_HOOK(0x140381b60, gt::avatar::LambdaUIntBool1_Manager)
GB_HOOK(0x140381ba0, gt::avatar::LambdaAppString1_Manager)
GB_HOOK(0x140381be0, gt::avatar::RenderedPetOwner_Invoke)
GB_HOOK(0x140381c60, gt::avatar::PetAvatarCopyOwner_Invoke)
GB_HOOK(0x140381cd0, gt::avatar::ParticleSize_Invoke)
GB_HOOK(0x140381de0, gt::avatar::ParticleFrame_Invoke)
GB_HOOK(0x140381ef0, gt::avatar::Owner1d8_Invoke)
GB_HOOK(0x140381f20, gt::avatar::Owner148_Invoke)
GB_HOOK(0x140381f50, gt::avatar::RefreshCameraState_Invoke)
GB_HOOK(0x140381fb0, gt::avatar::PetLineEndpoint_Invoke)
GB_HOOK(0x140382090, gt::avatar::ShoeSurfaceById64_Invoke)
GB_HOOK(0x140382110, gt::avatar::ShoeSurfaceById32_Invoke)
GB_HOOK(0x140382190, gt::avatar::ShoeSurfaceRefresh_Invoke)
GB_HOOK(0x140382670, gt::avatar::EraseTree30)
GB_HOOK(0x140382820, gt::avatar::EraseTreeStringFn)
GB_HOOK(0x140382bf0, gt::avatar::EraseTree58)
GB_HOOK(0x140382e20, gt::avatar::EraseTreeUniquePtr1c8)
GB_HOOK(0x140383160, gt::avatar::WrappedCameraFnCtor)
GB_HOOK(0x1403833c0, gt::avatar::FloatFloat_Invoke)
GB_HOOK(0x1403834a0, gt::avatar::UInt_Invoke)
GB_HOOK(0x140383570, gt::avatar::UIntUInt_Invoke)
GB_HOOK(0x140383640, gt::avatar::ParticleSmoothing_Invoke)
GB_HOOK(0x140383710, gt::avatar::CallbackBlock11_Destroy)
GB_HOOK(0x140383850, gt::avatar::RefreshCameraState_Member)
