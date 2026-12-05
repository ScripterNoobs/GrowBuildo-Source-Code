// Batch gt-0465 (index 464): 0x1407aa060 .. 0x1407b3f20.
//
// Pre-conversion pass: the small and medium helpers of the batch are
// converted here; the large world/tiles rendering bodies stay original for
// now (see work/manifest/batch_464.json).
//
// Identified from typeinfo objects returned by the std::function managers:
//   0x1407b2320 manager of gt::ParticleEmitter::EmitParticle(
//               gt::ParticleEmissionContext&)::{lambda(int)#2}::operator()
//               const(int)::{lambda()#1}
//   0x1407b2480 manager of gt::particle_extra::(anon)::RandomBelow(
//               gt::AvatarActionRandom const&, int)::{lambda()#1}
//
// std::function layout (GCC): _Any_data storage[16] +0x00, _M_manager +0x10,
// _M_invoker +0x18.  Manager ops: 0 get_type_info, 1 get_functor_ptr,
// 2 clone_functor, 3 destroy_functor.
// _Sp_counted_base: vtable +0x00, use_count +0x08, weak_count +0x0c;
// vtable slot +0x10 _M_dispose, +0x18 _M_destroy.
// (layouts: opaque, GB_FIELD by observed offset)
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                         // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                         // __cxa_allocate_exception
void sub_140af2410(void* e);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
[[noreturn]] void sub_140b99cb0();                               // std::__throw_bad_function_call
void sub_140077ce0(void* ctrl);                                  // _Sp_counted_base::_M_release_last_use_cold
void sub_140ac6080(void* e, const char* what);                   // exception ctor (const char*), dtor 0x140ac61e0
void sub_140ac61e0(void* e);                                     // its destructor
void sub_140aa9330(void* e, const char* what);                   // exception ctor (const char*), dtor 0x140aa9490
void sub_140aa9490(void* e);                                     // its destructor
void sub_140acf650(void* str);                                   // std::string::_M_dispose
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);  // std::string::_M_create
std::uint64_t strlen(const char* s);                             // import thunk 0x1409e1260
void* memcpy(void* d, const void* s, std::uint64_t n);           // import thunk 0x1409e1470
// game code
void sub_1407b25d0(void* node);                                  // this batch: map node subtree erase
void sub_140373390(void* tree, void* node);                      // _Rb_tree::_M_erase of another map
std::uint64_t sub_1407a6de0(void* self, std::uint32_t a2, std::uint32_t a3, std::uint64_t p4,
                            std::uint64_t p5, std::int32_t a6, float a7, std::uint64_t a8,
                            std::int32_t a9, std::int32_t a10, void* a11);
std::uint64_t sub_14077abe0(void* self, std::uint32_t a2, float a3, float a4, float a5, float a6,
                            float a7, std::int32_t a8, void* a9, void* a10);
void sub_140792d50(std::uint64_t pos, void* name, void* owner);  // pos: two floats by value
void sub_14075c3c0(void* self, void* src);                       // ctor of a 0xd0-byte object
void sub_1401d0260(void* self);                                  // its non-deleting destructor
}

namespace gt::world {

namespace {

using Manager = void (*)(void* dst, void* src, int op);
using VoidFn = void (*)(void*);
using U64Fn = std::uint64_t (*)(void*);

// Inlined ~std::function: destroy_functor through the manager when present.
inline void DestroyFunction(char* fn) {
    Manager m = GB_FIELD(Manager, fn, 0x10);
    if (m != nullptr) m(fn, fn, 3);
}

// Inlined shared_ptr<T>::~shared_ptr control-block release (GCC fast path).
inline void ReleaseShared(char* ctrl) {
    if (GB_FIELD(std::uint64_t, ctrl, 0x8) == 0x100000001ull) {
        GB_FIELD(std::uint64_t, ctrl, 0x8) = 0;
        GB_VCALL(void(void*), ctrl, 0x10)(ctrl);
        GB_VCALL(void(void*), ctrl, 0x18)(ctrl);
    } else if (__atomic_sub_fetch(&GB_FIELD(std::int32_t, ctrl, 0x8), 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(ctrl);
    }
}

// Releases an allocated exception if its constructor throws (cleanup pad).
struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

// std::string (GCC __cxx11) as laid out in the original's frames.
struct LocalString {
    char* ptr;
    std::uint64_t len;
    union {
        char buf[16];
        std::uint64_t cap;
    };
};

// Landing pad of a local std::string: _M_dispose on unwind.
struct StringGuard {
    LocalString* s;
    ~StringGuard() {
        if (s != nullptr) sub_140acf650(s);
    }
};

}  // namespace

// 0x1407b12b0: destructor body: vector<shared_ptr<...>> at +0x40 (elements
// 16 bytes, control block at +8), then the map at +0x10 (nodes 0x38 bytes,
// shared_ptr control block at node +0x30).
void Destroy_7b12b0(char* self) {
    char* end = GB_FIELD(char*, self, 0x48);
    char* it = GB_FIELD(char*, self, 0x40);
    if (end != it) {
        for (; it != end; it += 0x10) {
            char* ctrl = GB_FIELD(char*, it, 0x8);
            if (ctrl != nullptr) ReleaseShared(ctrl);
        }
        it = GB_FIELD(char*, self, 0x40);
    }
    if (it != nullptr) sub_140af1ff0(it, static_cast<std::uint64_t>(GB_FIELD(char*, self, 0x50) - it));
    char* node = GB_FIELD(char*, self, 0x20);
    while (node != nullptr) {
        char* cur = node;
        sub_140373390(self + 0x10, GB_FIELD(void*, node, 0x18));
        char* ctrl = GB_FIELD(char*, cur, 0x30);
        node = GB_FIELD(char*, node, 0x10);
        if (ctrl != nullptr) ReleaseShared(ctrl);
        sub_140af1ff0(cur, 0x38);
    }
}

// 0x1407b13f0: out = {owned unique_ptr (0xd0-byte object), raw pointer}.
// When ctx+0xb0 == key2 a new object is built from src (if src+0x1c is set);
// otherwise the map at ctx+0x58 (key at node+0x20, value at node+0x28) is
// searched with lower_bound(src).
void Resolve_7b13f0(void** out, char* src, void* key2, char* ctx) {
    out[0] = nullptr;
    out[1] = nullptr;
    if (GB_FIELD(void*, ctx, 0xb0) == key2) {
        void* obj = nullptr;
        if (GB_FIELD(std::uint8_t, src, 0x1c) != 0) {
            obj = sub_140af2030(0xd0);
            struct Pad {
                void* p;
                void** out;
                ~Pad() {
                    if (p == nullptr) return;
                    sub_140af1ff0(p, 0xd0);
                    void* o = out[0];
                    if (o != nullptr) GB_VCALL(void(void*), o, 0x8)(o);
                }
            } pad{obj, out};
            sub_14075c3c0(obj, src);
            pad.p = nullptr;
            void* old = out[0];
            out[0] = obj;
            if (old != nullptr) {
                auto fn = GB_VCALL(void(void*), old, 0x8);
                if (fn == GB_FNP(void(void*), 0x1401d02e0)) {
                    sub_1401d0260(old);
                    sub_140af1ff0(old, 0xd0);
                } else {
                    fn(old);
                }
                obj = out[0];
            }
        }
        out[1] = obj;
        return;
    }
    char* n = GB_FIELD(char*, ctx, 0x60);
    if (n == nullptr) return;
    char* hdr = ctx + 0x58;
    char* best = hdr;
    std::uint64_t key = reinterpret_cast<std::uint64_t>(src);
    while (n != nullptr) {
        if (GB_FIELD(std::uint64_t, n, 0x20) < key) {
            n = GB_FIELD(char*, n, 0x18);
        } else {
            best = n;
            n = GB_FIELD(char*, n, 0x10);
        }
    }
    if (hdr != best && key >= GB_FIELD(std::uint64_t, best, 0x20)) out[1] = GB_FIELD(void*, best, 0x28);
}

// 0x1407b2320: _M_manager of EmitParticle(...)::{lambda(int)#2}::operator()::{lambda()#1}.
int EmitParticleInnerLambda_Manager(void** dst, void** src, int op) {
    if (op == 0) {
        *dst = GB_GP(void, 0x140cb1f98);
        return 0;
    }
    if (op == 1) {
        *dst = src;
    } else if (op == 2) {
        *dst = *src;
    }
    return 0;
}

// 0x1407b2360: static destructor of nine std::function globals.
void DestroyFunctions_7b2360() {
    DestroyFunction(GB_GP(char, 0x140df10c0));
    DestroyFunction(GB_GP(char, 0x140df10a0));
    DestroyFunction(GB_GP(char, 0x140df1080));
    DestroyFunction(GB_GP(char, 0x140df1060));
    DestroyFunction(GB_GP(char, 0x140df1040));
    DestroyFunction(GB_GP(char, 0x140df1020));
    DestroyFunction(GB_GP(char, 0x140df1000));
    DestroyFunction(GB_GP(char, 0x140df0fe0));
    DestroyFunction(GB_GP(char, 0x140df0fc0));
}

// 0x1407b2480: _M_manager of particle_extra::RandomBelow(...)::{lambda()#1}.
int RandomBelowLambda_Manager(void** dst, void** src, int op) {
    if (op == 0) {
        *dst = GB_GP(void, 0x140cb1f88);
        return 0;
    }
    if (op == 1) {
        *dst = src;
    } else if (op == 2) {
        *dst = *src;
    }
    return 0;
}

// 0x1407b24c0: static destructor of the std::function the .refptr at
// 0x140d04ff0 points to.
void DestroyFunction_7b24c0() {
    char* fn = GB_G(char*, 0x140d04ff0);
    DestroyFunction(fn);
}

// 0x1407b24f0: packed three-way float compare.
// unordered -> 0x1010000, b > a -> 1, a == b -> 0x10100, else 0x10000.
std::uint32_t CompareFloats_7b24f0(float a, float b) {
    if (__builtin_isunordered(a, b)) return 0x1010000u;
    if (b > a) return 1u;
    if (a == b) return 0x10100u;
    return 0x10000u;
}

// 0x1407b2520: clears the int at +0 when the float at +0x20 is <= 0 (NaN keeps it).
void ClearIfNonPositive_7b2520(char* self) {
    float v = GB_FIELD(float, self, 0x20);
    if (v <= 0.0f) GB_FIELD(std::int32_t, self, 0x0) = 0;
}

// 0x1407b2550: invoker of a lambda capturing an object by pointer: calls the
// std::function at +0x20, then tail-calls the std::function at +0x160.
std::uint64_t InvokeTwo_7b2550(char** closure) {
    char* o = *closure;
    if (GB_FIELD(void*, o, 0x30) == nullptr) sub_140b99cb0();
    GB_FIELD(VoidFn, o, 0x38)(o + 0x20);
    o = *closure;
    if (GB_FIELD(void*, o, 0x170) == nullptr) sub_140b99cb0();
    return GB_FIELD(U64Fn, o, 0x178)(o + 0x160);
}

// 0x1407b25a0: invoker of a lambda capturing an object by pointer: tail-calls
// the std::function at +0x40.
std::uint64_t InvokeOne_7b25a0(char** closure) {
    char* o = *closure;
    if (GB_FIELD(void*, o, 0x50) == nullptr) sub_140b99cb0();
    return GB_FIELD(U64Fn, o, 0x58)(o + 0x40);
}

// 0x1407b25d0: _Rb_tree::_M_erase for nodes of 0x68 bytes holding two
// std::function values (+0x28, +0x48).  The original unrolls the recursion
// eight levels deep before calling itself; the order of erasures is the same.
void EraseSubtree_7b25d0(char* x) {
    while (x != nullptr) {
        sub_1407b25d0(GB_FIELD(void*, x, 0x18));
        char* left = GB_FIELD(char*, x, 0x10);
        DestroyFunction(x + 0x48);
        DestroyFunction(x + 0x28);
        sub_140af1ff0(x, 0x68);
        x = left;
    }
}

// 0x1407b29a0: static destructor of the map whose root is at 0x140df0f90.
void DestroyMap_7b29a0() {
    char* x = GB_G(char*, 0x140df0f90);
    while (x != nullptr) {
        sub_1407b25d0(GB_FIELD(void*, x, 0x18));
        char* left = GB_FIELD(char*, x, 0x10);
        DestroyFunction(x + 0x48);
        DestroyFunction(x + 0x28);
        sub_140af1ff0(x, 0x68);
        x = left;
    }
}

// 0x1407b2a20: writes a 2D position to out+4/out+8 from the tile/object at
// src (+0x4,+0x8 origin, +0xc,+0x10 size, +0x85 flip byte, +0x1100/+0x1104
// offset).
char* ComputePosition_7b2a20(char* out, char* src, float dx, float dy, std::int32_t shift) {
    const float half = GB_G(float, 0x140cb1fa8);
    std::int32_t flip = GB_FIELD(std::uint8_t, src, 0x85);
    float x = dx + (GB_FIELD(float, src, 0xc) * half + GB_FIELD(float, src, 0x4));
    float y = half * GB_FIELD(float, src, 0x10) + GB_FIELD(float, src, 0x8);
    y = y + dy;
    x = x - static_cast<float>(static_cast<std::int32_t>(static_cast<std::uint32_t>(flip) << (shift & 31)));
    GB_FIELD(float, out, 0x4) = x;
    GB_FIELD(float, out, 0x8) = y;
    GB_FIELD(float, out, 0x4) = static_cast<float>(1 - 2 * flip) * GB_FIELD(float, src, 0x1100) + x;
    GB_FIELD(float, out, 0x8) = y + GB_FIELD(float, src, 0x1104);
    return out;
}

namespace {
inline std::uint64_t PackFloats(float a, float b) {
    std::uint32_t ua, ub;
    __builtin_memcpy(&ua, &a, 4);
    __builtin_memcpy(&ub, &b, 4);
    return static_cast<std::uint64_t>(ua) | (static_cast<std::uint64_t>(ub) << 32);
}
}  // namespace

// 0x1407b2ab0: forwards to 0x1407a6de0 with the float pairs packed and the
// owner's +0x10 sub-object as the last argument.
std::uint64_t Forward_7b2ab0(char* self, void* target, std::uint32_t a3, std::uint32_t a4, float f5,
                             float f6, float f7, float f8, std::int32_t i9, float f10, std::int32_t i11) {
    return sub_1407a6de0(target, a3, a4, PackFloats(f5, f6), PackFloats(f7, f8), i9, f10, 0, i11, 0,
                         self + 0x10);
}

// 0x1407b2b30: tries the std::function at **self (bool(unsigned, float x5,
// int)); falls back to 0x14077abe0 when it is empty or returns false.
std::uint64_t TryDraw_7b2b30(void** self, std::uint32_t id, float a3, float a4, float a5, float a6,
                             float a7) {
    char* fn = *static_cast<char**>(self[0]);
    if (fn != nullptr && GB_FIELD(void*, fn, 0x10) != nullptr) {
        std::uint32_t p_id = id;
        float p3 = a3, p4 = a4, p5 = a5, p6 = a6, p7 = a7;
        std::int32_t p8 = 0;
        using Inv = std::uint64_t (*)(void*, std::uint32_t*, float*, float*, float*, float*, float*,
                                      std::int32_t*);
        std::uint64_t r = GB_FIELD(Inv, fn, 0x18)(fn, &p_id, &p3, &p4, &p5, &p6, &p7, &p8);
        if (static_cast<std::uint8_t>(r) != 0) return r;
    }
    return sub_14077abe0(self[1], id, a3, a4, a5, a6, a7, 0, self[2], *static_cast<void**>(self[3]));
}

// 0x1407b2c80: calls the std::function<void()> at (*self)+0x28, then
// 0x140792d50({x, y}, std::string(name), owner).  Throws when the owner
// function is missing:
// "ParticleSystem::Add composite requires the positioned audio owner".
void AddComposite_7b2c80(char** self, float x, float y, const char* name) {
    char* fn = GB_FIELD(char*, *self, 0x28);
    if (fn == nullptr || GB_FIELD(void*, fn, 0x10) == nullptr) {
        void* e = sub_140af2120(0x10);
        {
            ExcGuard g{e};
            sub_140ac6080(e, GB_GP(const char, 0x140cb0c20));
            g.e = nullptr;
        }
        sub_140af2760(e, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
    }
    std::uint64_t pos = PackFloats(x, y);
    GB_FIELD(VoidFn, fn, 0x18)(fn);
    void* owner = GB_FIELD(void*, *self, 0x28);
    // Inlined std::string(const char*) (strlen, _M_create, memcpy).
    LocalString s;
    s.ptr = s.buf;
    std::uint64_t len = strlen(name);
    std::uint64_t cap = len;
    char* d;
    if (len > 0xf) {
        s.ptr = sub_140ad2550(&s, &cap, 0);
        d = s.ptr;
        s.cap = cap;
        memcpy(d, name, len);
        len = cap;
        d = s.ptr;
    } else if (len == 1) {
        s.buf[0] = name[0];
        d = s.buf;
    } else if (len == 0) {
        d = s.buf;
    } else {
        memcpy(s.buf, name, len);
        len = cap;
        d = s.ptr;
    }
    d[len] = 0;
    s.len = len;
    {
        StringGuard g{&s};
        sub_140792d50(pos, &s, owner);
        g.s = nullptr;
    }
    if (s.ptr != s.buf) sub_140af1ff0(s.ptr, s.cap + 1);
}

// 0x1407b2df0: returns the 56-byte pool entry `index`, from the vector at
// +0x38 when present, otherwise from the embedded array at +0xd8 (512 entries).
char* PoolEntry_7b2df0(char* self, std::int32_t index) {
    std::int64_t i = index;
    char** vec = GB_FIELD(char**, self, 0x38);
    void* e;
    const char* msg;
    if (vec != nullptr) {
        std::uint64_t n = static_cast<std::uint64_t>((vec[1] - vec[0]) >> 3) * 0x6db6db6db6db6db7ull;
        if (static_cast<std::uint64_t>(i) < n) return vec[0] + i * 0x38;
        msg = GB_GP(const char, 0x140cb0c68);  // "V1 selected pool pointer outside native storage"
    } else {
        if (static_cast<std::uint64_t>(i) <= 0x1ff) return self + i * 0x38 + 0xd8;
        msg = GB_GP(const char, 0x140cb0c98);  // "V1 embedded pool pointer outside native storage"
    }
    e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140aa9330(e, msg);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
}

}  // namespace gt::world

GB_HOOK(0x1407b12b0, gt::world::Destroy_7b12b0)
GB_HOOK(0x1407b13f0, gt::world::Resolve_7b13f0)
GB_HOOK(0x1407b2320, gt::world::EmitParticleInnerLambda_Manager)
GB_HOOK(0x1407b2360, gt::world::DestroyFunctions_7b2360)
GB_HOOK(0x1407b2480, gt::world::RandomBelowLambda_Manager)
GB_HOOK(0x1407b24c0, gt::world::DestroyFunction_7b24c0)
// GB_HOOK(0x1407b24f0, gt::world::CompareFloats_7b24f0)  // wave15: already hooked by src/gt/pilot/pilot.cpp
// GB_HOOK(0x1407b2520, gt::world::ClearIfNonPositive_7b2520)  // wave15: already hooked by src/gt/pilot/pilot.cpp
GB_HOOK(0x1407b2550, gt::world::InvokeTwo_7b2550)
GB_HOOK(0x1407b25a0, gt::world::InvokeOne_7b25a0)
GB_HOOK(0x1407b25d0, gt::world::EraseSubtree_7b25d0)
GB_HOOK(0x1407b29a0, gt::world::DestroyMap_7b29a0)
GB_HOOK(0x1407b2a20, gt::world::ComputePosition_7b2a20)
GB_HOOK(0x1407b2ab0, gt::world::Forward_7b2ab0)
GB_HOOK(0x1407b2b30, gt::world::TryDraw_7b2b30)
GB_HOOK(0x1407b2c80, gt::world::AddComposite_7b2c80)
GB_HOOK(0x1407b2df0, gt::world::PoolEntry_7b2df0)
