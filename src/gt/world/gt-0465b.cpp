// Batch gt-0465 (index 464), second file: owner-checked particle / app
// helpers that throw std::runtime_error ("... owner unavailable") when a
// std::function owner is empty, the particle frame release, the particle
// system destructor and the function-local static table of nine
// std::function objects.
//
// Translated from the disassembly (out/cache/text.dis), cross-checked with
// Hex-Rays (rebuild-asm/ida-full/chunks/1407aa060.c).
//
// Exception construction: the original allocates the exception, builds the
// message strings ("Particle " + name + suffix, or name + suffix) with
// std::string(const char*), append and the move constructor, constructs the
// exception from the final string, disposes the strings and throws.  Its
// landing pads dispose the live strings and then free the exception object;
// the RAII guards below reproduce that order.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_464_types.hpp"

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
void sub_140af1fd0(void* p);                                     // operator delete (one-arg variant)
void* sub_140af2120(std::uint64_t size);                         // __cxa_allocate_exception
void sub_140af2410(void* e);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
[[noreturn]] void sub_140b99cb0();                               // std::__throw_bad_function_call
int sub_140af2500(void* guard);                                  // __cxa_guard_acquire
void sub_140af2630(void* guard);                                 // __cxa_guard_release
int sub_140001460(void (*fn)());                                 // atexit
void* sub_140aec260(void* node);                                 // _Rb_tree_increment
void* sub_140aec890(void* node, void* header);                   // _Rb_tree_rebalance_for_erase
void sub_140075c40(void* str, const char* s, void* alloc);       // std::string(const char*, const alloc&)
void* sub_140ad0ee0(void* str, const char* s);                   // std::string::append(const char*)
void sub_140ad27c0(void* str, void* src);                        // std::string(std::string&&)
void sub_140acf650(void* str);                                   // std::string::_M_dispose
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);  // std::string::_M_create
void sub_140ac60b0(void* e, void* str);                          // exception ctor (const std::string&), dtor 0x140ac61e0
void sub_140ac6080(void* e, const char* what);                   // exception ctor (const char*), dtor 0x140ac61e0
void sub_140ac61e0(void* e);                                     // its destructor
void sub_140aa5ba0(void* e, const char* what);                   // std::logic_error(const char*)
void sub_140aa5e20(void* e);                                     // ~logic_error()
std::uint64_t strlen(const char* s);                             // import thunk 0x1409e1260
void* memcpy(void* d, const void* s, std::uint64_t n);           // import thunk 0x1409e1470
// game code
void sub_1407a4c20(void* node);                                  // _M_erase of the 0xb0-node map
void sub_140792d50(std::uint64_t pos, void* name, void* owner);  // pos: two floats by value
void* sub_1405cfad0(void* map, void* key);                       // settings map lookup/insert
void sub_140088ca0(void* src, void* variant);                    // fills a settings variant
void sub_14008afb0();                                            // known invoker (address only)
void sub_1407b2360();                                            // static destructor (this batch)
float sub_1407a5c00(std::uint64_t id, void* table);              // BaseApp tick dispatch
std::int32_t sub_1407a7e70(void* self, std::int32_t off);        // emitter property get (raw bits)
void sub_1407a7ee0(void* self, std::int32_t off, std::uint32_t bits);  // emitter property set
void sub_1407a7fa0(void* self);
void sub_1407ab9d0(void* self, void* ctx);                       // this batch: emit
void* sub_140af2030(std::uint64_t size);                         // operator new(size_t)
[[noreturn]] void sub_140b99a30(const char* what);               // std::__throw_length_error
void sub_1400057b0(void* ctrl);                                  // _Sp_counted_base::_M_release
void sub_140077ce0(void* ctrl);                                  // _Sp_counted_base::_M_release_last_use_cold
void sub_14008a950(void* count, void* other);                    // __shared_count copy-assign
void sub_14079e630(void* obj, void* ctx);                        // ctor of the shared object
void sub_1407926c0(void* out_str, const char* name, void* provider);  // resolves an asset path (returns std::string)
float sub_14075f560(void* rng, float lo, float hi);              // random float in [lo, hi]
void sub_14075c3c0(void* self, void* src);                       // ctor of a 0xd0-byte object
void sub_1401d0260(void* self);                                  // its non-deleting destructor
}

namespace gt::world {

namespace {

using Manager = void (*)(void* dst, void* src, int op);
using VoidFn = void (*)(void*);
using PtrFn = void* (*)(void*);

struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

// A std::string slot in the original frame (32 bytes) disposed on unwind.
struct StrSlot {
    b464::RawString s;
    bool live = false;
    ~StrSlot() {
        if (live) sub_140acf650(&s);
    }
};

// throw runtime_error(std::string(name) + suffix)
[[noreturn]] void ThrowNameSuffix(const char* name, const char* suffix) {
    void* e = sub_140af2120(0x10);
    ExcGuard g{e};
    {
        char alloc;
        StrSlot s1;
        sub_140075c40(&s1.s, name, &alloc);
        s1.live = true;
        void* r = sub_140ad0ee0(&s1.s, suffix);
        StrSlot s2;
        sub_140ad27c0(&s2.s, r);
        s2.live = true;
        sub_140ac60b0(e, &s2.s);
    }
    g.e = nullptr;
    sub_140af2760(e, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// throw runtime_error(std::string("Particle ") + name + suffix)
[[noreturn]] void ThrowParticleSuffix(const char* name, const char* suffix) {
    void* e = sub_140af2120(0x10);
    ExcGuard g{e};
    {
        char alloc;
        StrSlot s1;
        sub_140075c40(&s1.s, GB_GP(const char, 0x140cb0cc8), &alloc);  // "Particle "
        s1.live = true;
        void* r = sub_140ad0ee0(&s1.s, name);
        StrSlot s2;
        sub_140ad27c0(&s2.s, r);
        s2.live = true;
        r = sub_140ad0ee0(&s2.s, suffix);
        StrSlot s3;
        sub_140ad27c0(&s3.s, r);
        s3.live = true;
        sub_140ac60b0(e, &s3.s);
    }
    g.e = nullptr;
    sub_140af2760(e, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

[[noreturn]] void ThrowRuntimeLiteral(const char* what) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140ac6080(e, what);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

inline void DestroyFunction(char* fn) {
    Manager m = GB_FIELD(Manager, fn, 0x10);
    if (m != nullptr) m(fn, fn, 3);
}

inline std::uint64_t PackFloats(float a, float b) {
    std::uint32_t ua, ub;
    __builtin_memcpy(&ua, &a, 4);
    __builtin_memcpy(&ub, &b, 4);
    return static_cast<std::uint64_t>(ua) | (static_cast<std::uint64_t>(ub) << 32);
}

// Inlined std::string(const char*) into `s` followed by
// sub_140792d50(pos, &s, owner) and the string destructor.
void PlaySoundAt(std::uint64_t pos, const char* sound, void* owner) {
    b464::RawString s;
    s.ptr = s.buf;
    std::uint64_t len = strlen(sound);
    std::uint64_t cap = len;
    char* d;
    if (len > 0xf) {
        s.ptr = sub_140ad2550(&s, &cap, 0);
        s.cap = cap;
        memcpy(s.ptr, sound, len);
        len = cap;
        d = s.ptr;
    } else if (len == 1) {
        s.buf[0] = sound[0];
        d = s.buf;
    } else if (len == 0) {
        d = s.buf;
    } else {
        memcpy(s.buf, sound, len);
        len = cap;
        d = s.ptr;
    }
    d[len] = 0;
    s.len = len;
    struct Guard {
        b464::RawString* s;
        ~Guard() {
            if (s != nullptr) sub_140acf650(s);
        }
    } g{&s};
    sub_140792d50(pos, &s, owner);
    g.s = nullptr;
    if (s.ptr != s.buf) sub_140af1ff0(s.ptr, s.cap + 1);
}

// lower_bound in a std::map<std::uint32_t, T> (key +0x20).
inline char* LowerBoundU32(char* header, char* root, std::uint32_t key) {
    char* best = header;
    char* n = root;
    while (n != nullptr) {
        if (GB_FIELD(std::uint32_t, n, 0x20) < key) {
            n = GB_FIELD(char*, n, 0x18);
        } else {
            best = n;
            n = GB_FIELD(char*, n, 0x10);
        }
    }
    return best;
}

}  // namespace

// 0x1407aa8c0: particle system destructor body.  Removes from the owner's
// frame map (owner at +0x48, map header +0x48, root +0x50, count +0x68) every
// entry whose pointer matches one of this object's frames (map header +0x58,
// begin +0x68), then destroys the frame map (nodes 0xb0 bytes, storage at
// +0x28) and the std::function members at +0x20 and +0x00.
void ParticleSystemDestroy_7aa8c0(char* self) {
    char* header = self + 0x58;
    for (char* it = GB_FIELD(char*, self, 0x68); it != header;
         it = static_cast<char*>(sub_140aec260(it))) {
        char* owner = GB_FIELD(char*, self, 0x48);
        char* root = GB_FIELD(char*, owner, 0x50);
        if (root == nullptr) break;
        char* oh = owner + 0x48;
        std::uint32_t key = GB_FIELD(std::uint32_t, it, 0x20);
        char* y = LowerBoundU32(oh, root, key);
        if (oh != y && key >= GB_FIELD(std::uint32_t, y, 0x20) &&
            GB_FIELD(void*, y, 0x28) == GB_FIELD(void*, it, 0x28)) {
            void* n = sub_140aec890(y, oh);
            sub_140af1ff0(n, 0x30);
            GB_FIELD(std::uint64_t, owner, 0x68) -= 1;
        }
    }
    char* n = GB_FIELD(char*, self, 0x60);
    while (n != nullptr) {
        sub_1407a4c20(GB_FIELD(void*, n, 0x18));
        void* storage = GB_FIELD(void*, n, 0x28);
        char* left = GB_FIELD(char*, n, 0x10);
        if (storage != nullptr) sub_140af1fd0(storage);
        sub_140af1ff0(n, 0xb0);
        n = left;
    }
    DestroyFunction(self + 0x20);
    DestroyFunction(self);
}

// 0x1407ab180: releases particle frame `id`: notifies the std::function
// <void(unsigned const&)> at +0x20, copies the 0x80-byte frame back into the
// map node, unregisters it from the owner's map and frees the storage.
// Throws "Particle frame release owner unavailable" when the frame is unknown.
void ParticleFrameRelease_7ab180(char* self, std::uint32_t id) {
    if (GB_FIELD(void*, self, 0x30) != nullptr) {
        std::uint32_t arg = id;
        using Fn = void (*)(void*, std::uint32_t*);
        GB_FIELD(Fn, self, 0x38)(self + 0x20, &arg);
    }
    char* root = GB_FIELD(char*, self, 0x60);
    if (root == nullptr) ThrowRuntimeLiteral(GB_GP(const char, 0x140cb0288));
    char* header = self + 0x58;
    char* node = LowerBoundU32(header, root, id);
    if (header == node || id < GB_FIELD(std::uint32_t, node, 0x20)) ThrowRuntimeLiteral(GB_GP(const char, 0x140cb0288));
    char* frame = GB_FIELD(char*, node, 0x28);
    if (frame == nullptr) ThrowRuntimeLiteral(GB_GP(const char, 0x140cb0288));
    char* owner = GB_FIELD(char*, self, 0x48);
    __builtin_memcpy(node + 0x30, frame, 0x80);
    char* oroot = GB_FIELD(char*, owner, 0x50);
    if (oroot != nullptr) {
        char* oh = owner + 0x48;
        char* y = LowerBoundU32(oh, oroot, id);
        if (oh != y && id >= GB_FIELD(std::uint32_t, y, 0x20) && GB_FIELD(char*, y, 0x28) == frame) {
            void* n = sub_140aec890(y, oh);
            sub_140af1ff0(n, 0x30);
            GB_FIELD(std::uint64_t, owner, 0x68) -= 1;
            frame = GB_FIELD(char*, node, 0x28);
            GB_FIELD(void*, node, 0x28) = nullptr;
            if (frame == nullptr) return;
            sub_140af1fd0(frame);
            return;
        }
    }
    GB_FIELD(void*, node, 0x28) = nullptr;
    sub_140af1fd0(frame);
}

// 0x1407b3150: App graphic-detail accessor.  With the known App invoker
// (0x14008afb0) it copies App+0xe598 to App+0xa90, reads the
// "graphic_detail" float from the settings map at App+0xd5a8 into App+0xa94
// and returns App+0xa90; any other invoker is tail-called.
void* GraphicDetail_7b3150(const char* name) {
    char* fn = GB_G(char*, 0x140d04ff0);
    if (GB_FIELD(void*, fn, 0x10) == nullptr) ThrowNameSuffix(name, GB_GP(const char, 0x140cb0cf8));
    PtrFn inv = GB_FIELD(PtrFn, fn, 0x18);
    if (reinterpret_cast<void*>(inv) != reinterpret_cast<void*>(&sub_14008afb0)) return inv(fn);
    char* app = GB_FIELD(char*, fn, 0x0);
    GB_FIELD(std::uint32_t, app, 0xa90) = GB_FIELD(std::uint32_t, app, 0xe598);
    b464::RawString key;
    key.ptr = key.buf;
    __builtin_memcpy(key.buf, "graphic_detail", 15);
    key.len = 0xe;
    struct Guard {
        b464::RawString* s;
        ~Guard() {
            if (s != nullptr) sub_140acf650(s);
        }
    } g{&key};
    char* v = static_cast<char*>(sub_1405cfad0(app + 0xd5a8, &key));
    float value;
    if (GB_FIELD(std::int32_t, v, 0x0) == 0) {
        void* src = GB_FIELD(void*, v, 0x40);
        GB_FIELD(std::int32_t, v, 0x0) = 1;
        GB_FIELD(std::int32_t, v, 0x10) = 0;
        if (src == nullptr) {
            value = 0.0f;
        } else {
            sub_140088ca0(GB_FIELD(void*, src, 0x8), v);
            value = GB_FIELD(float, v, 0x10);
        }
    } else {
        value = GB_FIELD(float, v, 0x10);
    }
    app = GB_FIELD(char*, fn, 0x0);
    GB_FIELD(float, app, 0xa94) = value;
    g.s = nullptr;
    if (key.ptr != key.buf) {
        sub_140af1ff0(key.ptr, key.cap + 1);
        app = GB_FIELD(char*, fn, 0x0);
    }
    return app + 0xa90;
}

// 0x1407b3330: positioned audio: runs the std::function<void()> owner at
// self, then plays `sound` at (x, y).
void PositionedAudio_7b3330(char* self, const char* name, float x, float y, const char* sound) {
    std::uint64_t pos = PackFloats(x, y);
    if (self == nullptr || GB_FIELD(void*, self, 0x10) == nullptr)
        ThrowNameSuffix(name, GB_GP(const char, 0x140cb0d10));
    GB_FIELD(VoidFn, self, 0x18)(self);
    PlaySoundAt(pos, sound, self);
}

// 0x1407b3510: resolves the net object of `obj` (int id at +0x30) through the
// owner's map (std::function at owner+0x90 returning the registry; map header
// +0x78, root +0x80, key int +0x20, value +0x28) and returns the actor from
// the std::function<T*()> at owner+0x00, or null.
void* NetObjectActor_7b3510(char* obj, char* owner, const char* name) {
    if (owner == nullptr || GB_FIELD(void*, owner, 0xa0) == nullptr)
        ThrowNameSuffix(name, GB_GP(const char, 0x140cb0d34));
    char* reg = static_cast<char*>(GB_FIELD(PtrFn, owner, 0xa8)(owner + 0x90));
    char* n = GB_FIELD(char*, reg, 0x80);
    if (n == nullptr) return nullptr;
    char* header = reg + 0x78;
    std::int32_t key = GB_FIELD(std::int32_t, obj, 0x30);
    char* best = header;
    while (n != nullptr) {
        if (key > GB_FIELD(std::int32_t, n, 0x20)) {
            n = GB_FIELD(char*, n, 0x18);
        } else {
            best = n;
            n = GB_FIELD(char*, n, 0x10);
        }
    }
    if (header == best) return nullptr;
    if (key < GB_FIELD(std::int32_t, best, 0x20)) return nullptr;
    if (GB_FIELD(void*, best, 0x28) == nullptr) return nullptr;
    if (GB_FIELD(void*, owner, 0x10) == nullptr) ThrowNameSuffix(name, GB_GP(const char, 0x140cb0d58));
    return GB_FIELD(PtrFn, owner, 0x18)(owner);
}

// 0x1407b36f0: camera owner: tail-calls the std::function at +0x10.
void* CameraOwner_7b36f0(char* self, const char* name) {
    if (GB_FIELD(void*, self, 0x20) == nullptr) ThrowNameSuffix(name, GB_GP(const char, 0x140cb0d77));
    return GB_FIELD(PtrFn, self, 0x28)(self + 0x10);
}

// 0x1407b37d0: IAPManager::SyncPurchases: status text, refresh, status 15.
void IAPSyncPurchases_7b37d0(char* self) {
    if (GB_FIELD(void*, self, 0x10) == nullptr || GB_FIELD(void*, self, 0x30) == nullptr ||
        GB_FIELD(void*, self, 0x50) == nullptr) {
        void* e = sub_140af2120(0x10);
        {
            ExcGuard g{e};
            sub_140aa5ba0(e, GB_GP(const char, 0x140cb0d98));  // "IAPManager::SyncPurchases owner unavailable"
            g.e = nullptr;
        }
        sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
    }
    {
        b464::RawString s;
        std::uint64_t cap = 0x14;
        s.ptr = s.buf;
        s.ptr = sub_140ad2550(&s, &cap, 0);
        s.cap = cap;
        __builtin_memcpy(s.ptr, "Syncing purchases...", 20);
        s.ptr[cap] = 0;
        s.len = cap;
        struct Guard {
            b464::RawString* s;
            ~Guard() {
                if (s != nullptr) sub_140acf650(s);
            }
        } g{&s};
        if (GB_FIELD(void*, self, 0x10) == nullptr) sub_140b99cb0();
        using Fn = void (*)(void*, void*);
        GB_FIELD(Fn, self, 0x18)(self, &s);
        g.s = nullptr;
        if (s.ptr != s.buf) sub_140af1ff0(s.ptr, s.cap + 1);
    }
    if (GB_FIELD(void*, self, 0x30) == nullptr) sub_140b99cb0();
    GB_FIELD(VoidFn, self, 0x38)(self + 0x20);
    std::int32_t status = 0xf;
    if (GB_FIELD(void*, self, 0x50) == nullptr) sub_140b99cb0();
    using StatusFn = void (*)(void*, std::int32_t*);
    GB_FIELD(StatusFn, self, 0x58)(self + 0x40, &status);
}

// 0x1407b3920: particle positioned audio: runs the owner std::function at
// self, then plays `sound` at (x, y) (x/y in xmm1/xmm2, sound r9, name stack).
void ParticlePositionedAudio_7b3920(char* self, float x, float y, const char* sound, const char* name) {
    std::uint64_t pos = PackFloats(x, y);
    if (self == nullptr || GB_FIELD(void*, self, 0x10) == nullptr)
        ThrowParticleSuffix(name, GB_GP(const char, 0x140cb0d10));
    GB_FIELD(VoidFn, self, 0x18)(self);
    PlaySoundAt(pos, sound, self);
}

// 0x1407b3b50: particle child pool: forwards to the std::function at +0x50.
void* ParticleChildPool_7b3b50(char* self, const char* name, void* a3) {
    if (self == nullptr || GB_FIELD(void*, self, 0x60) == nullptr)
        ThrowParticleSuffix(name, GB_GP(const char, 0x140cb0dc4));
    using Fn = void* (*)(void*, const char*, void*, const char*);
    return GB_FIELD(Fn, self, 0x68)(self + 0x50, name, a3, name);
}

// 0x1407b3c90: function-local static: nine zero-initialised std::function
// objects at 0x140df0fc0, destroyed at exit by 0x1407b2360.
void* StaticFunctions_7b3c90() {
    if (*reinterpret_cast<volatile std::uint8_t*>(GB_GP(std::uint8_t, 0x140df10e0)) == 0 &&
        sub_140af2500(GB_GP(std::uint8_t, 0x140df10e0)) != 0) {
        std::uint64_t* p = GB_GP(std::uint64_t, 0x140df0fc0);
        for (int i = 0; i < 0x120 / 8; ++i) p[i] = 0;
        sub_140001460(&sub_1407b2360);
        sub_140af2630(GB_GP(std::uint8_t, 0x140df10e0));
    }
    return GB_GP(void, 0x140df0fc0);
}

// 0x1407b3df0: asserts that the particle camera owner (+0x10 function) is set.
void ParticleCameraOwnerCheck_7b3df0(char* self, const char* name) {
    if (GB_FIELD(void*, self, 0x20) == nullptr) ThrowParticleSuffix(name, GB_GP(const char, 0x140cb0d77));
}


namespace {

// Inlined Meyers-singleton construction shared with 0x1407b3c90.
inline void InitStaticFunctions() {
    if (*reinterpret_cast<volatile std::uint8_t*>(GB_GP(std::uint8_t, 0x140df10e0)) == 0 &&
        sub_140af2500(GB_GP(std::uint8_t, 0x140df10e0)) != 0) {
        std::uint64_t* p = GB_GP(std::uint64_t, 0x140df0fc0);
        for (int i = 0; i < 0x120 / 8; ++i) p[i] = 0;
        sub_140001460(&sub_1407b2360);
        sub_140af2630(GB_GP(std::uint8_t, 0x140df10e0));
    }
}

inline std::uint32_t FloatBits(float f) {
    std::uint32_t u;
    __builtin_memcpy(&u, &f, 4);
    return u;
}

inline float BitsFloat(std::int32_t i) {
    float f;
    __builtin_memcpy(&f, &i, 4);
    return f;
}

inline char* EmitterState(char* self) {
    char* st = GB_FIELD(char*, self, 0x160);
    return st != nullptr ? st : self;
}

// Inlined shared_ptr control-block release (GCC fast path).
inline void ReleaseShared(char* ctrl) {
    if (GB_FIELD(std::uint64_t, ctrl, 0x8) == 0x100000001ull) {
        GB_FIELD(std::uint64_t, ctrl, 0x8) = 0;
        GB_VCALL(void(void*), ctrl, 0x10)(ctrl);
        GB_VCALL(void(void*), ctrl, 0x18)(ctrl);
    } else if (__atomic_sub_fetch(&GB_FIELD(std::int32_t, ctrl, 0x8), 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(ctrl);
    }
}

// Use-count increment with GCC's overflow trap (ud2).
inline void AddRef(char* ctrl) {
    if (__atomic_fetch_add(&GB_FIELD(std::int32_t, ctrl, 0x8), 1, __ATOMIC_SEQ_CST) == 0x7fffffff)
        __builtin_trap();
}

}  // namespace

// 0x1407b2ec0: BaseApp tick through the static std::function table.
float BaseAppTick_7b2ec0(std::uint32_t id, const char* name) {
    InitStaticFunctions();
    if (GB_G(void*, 0x140df0fd0) == nullptr) ThrowParticleSuffix(name, GB_GP(const char, 0x140cb0cd8));
    return sub_1407a5c00(id, GB_GP(void, 0x140df0fc0));
}

// 0x1407b0cd0: emitter timing update: subtracts the frame time
// (ctx std::function at +0x20 -> int ms at +4, / 1000) from the emit timer
// (+0x2c) and lifetime (+0x24); emits (0x1407ab9d0) when the timer expires,
// rerolls the interval through the RNG function at ctx+0x230 and disables the
// emitter when its count (+0x1c) or lifetime runs out.
void EmitterUpdate_7b0cd0(char* self, char* ctx) {
    if (*reinterpret_cast<std::uint8_t*>(EmitterState(self)) == 0) return;
    if (sub_1407a7e70(self, 0x60) == 0) return;
    if (GB_FIELD(void*, ctx, 0x30) == nullptr) ThrowRuntimeLiteral(GB_GP(const char, 0x140cb0628));
    char* timing = static_cast<char*>(GB_FIELD(PtrFn, ctx, 0x38)(ctx + 0x20));
    float ms = static_cast<float>(GB_FIELD(std::int32_t, timing, 0x4));
    char* st = EmitterState(self);
    float dt = ms / GB_G(float, 0x140cb0a70);
    float timer = GB_FIELD(float, st, 0x2c) - dt;
    sub_1407a7ee0(self, 0x2c, FloatBits(timer));
    if (timer <= 0.0f) {
        sub_1407ab9d0(self, ctx);
        sub_1407a7ee0(self, 0x1c, static_cast<std::uint32_t>(sub_1407a7e70(self, 0x1c) - 1));
        if (GB_FIELD(std::uint8_t, EmitterState(self), 0x3c) != 0) {
            if (GB_FIELD(void*, ctx, 0x240) == nullptr) ThrowRuntimeLiteral(GB_GP(const char, 0x140cb0650));
            std::int32_t lo = sub_1407a7e70(self, 0x34);
            std::int32_t hi = sub_1407a7e70(self, 0x38);
            if (GB_FIELD(void*, ctx, 0x240) == nullptr) sub_140b99cb0();
            using RngFn = float (*)(void*, std::int32_t*, std::int32_t*);
            float r = GB_FIELD(RngFn, ctx, 0x248)(ctx + 0x230, &lo, &hi);
            sub_1407a7ee0(self, 0x30, FloatBits(r));
        }
        sub_1407a7ee0(self, 0x2c, static_cast<std::uint32_t>(sub_1407a7e70(self, 0x30)));
    }
    char* off;
    if (sub_1407a7e70(self, 0x1c) <= 0) {
        char* s2 = GB_FIELD(char*, self, 0x160);
        if (s2 != nullptr) {
            if (GB_FIELD(std::uint8_t, s2, 0x20) == 0) {
                off = s2;
                goto disable;
            }
        } else if (GB_FIELD(std::uint8_t, self, 0x20) == 0) {
            off = self;
            goto disable;
        }
    }
    {
        float life = BitsFloat(sub_1407a7e70(self, 0x24)) - dt;
        sub_1407a7ee0(self, 0x24, FloatBits(life));
        if (__builtin_isnan(life)) return;
        if (life > 0.0f) return;
        char* s2 = GB_FIELD(char*, self, 0x160);
        if (s2 == nullptr) {
            if (GB_FIELD(std::uint8_t, self, 0x28) != 0) return;
            off = self;
        } else {
            if (GB_FIELD(std::uint8_t, s2, 0x28) != 0) return;
            off = s2;
        }
    }
disable:
    *reinterpret_cast<std::uint8_t*>(off) = 0;
    sub_1407a7ee0(self, 0x64, 0);
    sub_1407a7fa0(self);
}

// 0x1407b0fb0: returns the cached shared object (shared_ptr at self+0x00/+0x08);
// creates it on first use (make_shared: 0x58-byte control block, vtable
// 0x140cb0930, object at +0x10 built by 0x14079e630 from ctx), appends a copy
// to the vector<shared_ptr> at self+0x10 and stores it in the cache.
void* SharedObject_7b0fb0(void** self, char* ctx) {
    char* old = static_cast<char*>(self[1]);
    char* obj = static_cast<char*>(self[0]);
    if (old != nullptr) {
        AddRef(old);
    } else if (obj != nullptr) {
        return obj;
    }
    if (old == nullptr || obj == nullptr) {
        struct OldGuard {
            char* c;
            ~OldGuard() {
                if (c != nullptr) sub_1400057b0(c);
            }
        } og{old};
        if (GB_FIELD(void*, ctx, 0x110) != nullptr) {
            alignas(16) std::uint8_t result[0xe0];
            std::uint64_t n = 0x18;
            using Fn = void (*)(void*, void*, std::uint64_t*);
            GB_FIELD(Fn, ctx, 0x118)(result, ctx + 0x100, &n);
        }
        char* ctrl = static_cast<char*>(sub_140af2030(0x58));
        GB_FIELD(std::uint64_t, ctrl, 0x8) = 0x100000001ull;
        GB_FIELD(void*, ctrl, 0x0) = GB_GP(void, 0x140cb0930);
        obj = ctrl + 0x10;
        {
            struct AllocGuard {
                void* p;
                ~AllocGuard() {
                    if (p != nullptr) sub_140af1ff0(p, 0x58);
                }
            } ag{ctrl};
            sub_14079e630(obj, ctx);
            ag.p = nullptr;
        }
        og.c = nullptr;
        if (old != nullptr) sub_1400057b0(old);
        struct LocalGuard {
            char* c;
            ~LocalGuard() {
                if (c != nullptr) sub_1400057b0(c);
            }
        } lg{ctrl};
        char** end = reinterpret_cast<char**>(self[3]);
        if (static_cast<void*>(end) != self[4]) {
            end[0] = obj;
            end[1] = ctrl;
            AddRef(ctrl);
            self[3] = reinterpret_cast<char*>(self[3]) + 0x10;
        } else {
            char* begin = static_cast<char*>(self[2]);
            std::int64_t bytes = reinterpret_cast<char*>(end) - begin;
            std::uint64_t count = static_cast<std::uint64_t>(bytes >> 4);
            if (count == 0x7ffffffffffffffull) sub_140b99a30(GB_GP(const char, 0x140cb0671));
            std::uint64_t grow = count != 0 ? count : 1;
            std::uint64_t ncap = count + grow;
            if (ncap > 0x7ffffffffffffffull) ncap = 0x7ffffffffffffffull;
            std::uint64_t nbytes = ncap << 4;
            char* nb = static_cast<char*>(sub_140af2030(nbytes));
            GB_FIELD(char*, nb, bytes) = obj;
            GB_FIELD(char*, nb, bytes + 8) = ctrl;
            AddRef(ctrl);
            char* nend;
            if (reinterpret_cast<char*>(end) == begin) {
                nend = nb + 0x10;
                if (begin != nullptr)
                    sub_140af1ff0(begin, static_cast<std::uint64_t>(static_cast<char*>(self[4]) - begin));
            } else {
                std::uint64_t n = ((reinterpret_cast<std::uint64_t>(end) - 0x10 -
                                    reinterpret_cast<std::uint64_t>(begin)) >> 4) + 1;
                for (std::uint64_t i = 0; i < n; ++i) __builtin_memcpy(nb + i * 0x10, begin + i * 0x10, 0x10);
                nend = nb + (reinterpret_cast<char*>(end) - begin) + 0x10;
                sub_140af1ff0(begin, static_cast<std::uint64_t>(static_cast<char*>(self[4]) - begin));
            }
            self[2] = nb;
            self[3] = nend;
            self[4] = nb + nbytes;
        }
        self[0] = obj;
        void* tmp[2] = {obj, ctrl};
        sub_14008a950(&self[1], &tmp[1]);
        lg.c = nullptr;
        old = ctrl;
    }
    ReleaseShared(old);
    return obj;
}


namespace {

// Inlined std::find over a std::vector<int32_t> (begin +0x70, end +0x78).
inline bool HasId(char* obj, std::int32_t id) {
    std::int32_t* end = GB_FIELD(std::int32_t*, obj, 0x78);
    std::int32_t* p = GB_FIELD(std::int32_t*, obj, 0x70);
    for (; p != end; ++p)
        if (*p == id) break;
    return p != end;
}

}  // namespace

// 0x1407b1540: collision lock test.  Returns true when the lock owner
// (`item`, kind 3, or the extra data of the selected world tile) lets `id`
// pass: lock flag bit 7 of self+0x1a, owner id at +0xc, or `id` listed in
// the owner's access vector.  Tiles are 0xf8-byte entries of the vector at
// world+0x68; ctx+0xb0 is the world whose extras are built on demand
// (0x14075c3c0, 0xd0-byte object), otherwise they come from the maps at
// ctx+0x88 (tile -> index) and ctx+0x58 (tile -> extra).
bool CollisionLock_7b1540(char* self, char* item, std::int32_t id, char* world, char* ctx) {
    if (item != nullptr && GB_FIELD(std::uint8_t, item, 0x8) == 3) {
        if ((GB_FIELD(std::uint8_t, self, 0x1a) & 0x80) != 0) return true;
        if (id == GB_FIELD(std::int32_t, item, 0xc)) return true;
        return HasId(item, id);
    }
    std::uint64_t idx = GB_FIELD(std::uint16_t, self, 0x18);
    char* base;
    std::uint64_t count;
    if (idx == 0) {
        std::int32_t sel = GB_FIELD(std::int32_t, world, 0xe8);
        if (sel < 0) return false;
        base = GB_FIELD(char*, world, 0x68);
        count = static_cast<std::uint64_t>((GB_FIELD(char*, world, 0x70) - base) >> 3) * 0xef7bdef7bdef7bdfull;
        std::uint64_t t = static_cast<std::uint32_t>(sel);
        if (t >= count) ThrowRuntimeLiteral(GB_GP(const char, 0x140cb0690));
        char* tile = base + t * 0xf8;
        if (world == GB_FIELD(char*, ctx, 0xb0)) {
            idx = GB_FIELD(std::uint16_t, tile, 0x2);
        } else {
            char* n = GB_FIELD(char*, ctx, 0x90);
            if (n == nullptr) ThrowRuntimeLiteral(GB_GP(const char, 0x140cb06c0));
            char* header = ctx + 0x88;
            char* best = header;
            while (n != nullptr) {
                if (GB_FIELD(char*, n, 0x20) < tile) {
                    n = GB_FIELD(char*, n, 0x18);
                } else {
                    best = n;
                    n = GB_FIELD(char*, n, 0x10);
                }
            }
            if (header == best || tile < GB_FIELD(char*, best, 0x20))
                ThrowRuntimeLiteral(GB_GP(const char, 0x140cb06c0));
            idx = GB_FIELD(std::uint16_t, best, 0x28);
        }
    } else {
        base = GB_FIELD(char*, world, 0x68);
        count = static_cast<std::uint64_t>((GB_FIELD(char*, world, 0x70) - base) >> 3) * 0xef7bdef7bdef7bdfull;
    }
    if (idx >= count) ThrowRuntimeLiteral(GB_GP(const char, 0x140cb0690));
    char* tile = base + idx * 0xf8;
    if (world == GB_FIELD(char*, ctx, 0xb0)) {
        if (GB_FIELD(std::uint8_t, tile, 0x1c) == 0) ThrowRuntimeLiteral(GB_GP(const char, 0x140cb06e8));
        char* obj = static_cast<char*>(sub_140af2030(0xd0));
        {
            struct Pad {
                void* p;
                ~Pad() {
                    if (p != nullptr) sub_140af1ff0(p, 0xd0);
                }
            } pad{obj};
            sub_14075c3c0(obj, tile);
            pad.p = nullptr;
        }
        bool r;
        if ((GB_FIELD(std::uint8_t, tile, 0x1a) & 0x80) != 0 || id == GB_FIELD(std::int32_t, obj, 0xc)) {
            r = true;
        } else {
            r = HasId(obj, id);
        }
        auto fn = GB_VCALL(void(void*), obj, 0x8);
        if (fn == GB_FNP(void(void*), 0x1401d02e0)) {
            sub_1401d0260(obj);
            sub_140af1ff0(obj, 0xd0);
        } else {
            fn(obj);
        }
        return r;
    }
    char* n = GB_FIELD(char*, ctx, 0x60);
    if (n == nullptr) ThrowRuntimeLiteral(GB_GP(const char, 0x140cb06e8));
    char* header = ctx + 0x58;
    char* best = header;
    while (n != nullptr) {
        if (GB_FIELD(char*, n, 0x20) < tile) {
            n = GB_FIELD(char*, n, 0x18);
        } else {
            best = n;
            n = GB_FIELD(char*, n, 0x10);
        }
    }
    if (header == best || tile < GB_FIELD(char*, best, 0x20)) ThrowRuntimeLiteral(GB_GP(const char, 0x140cb06e8));
    char* extra = GB_FIELD(char*, best, 0x28);
    if (extra == nullptr) ThrowRuntimeLiteral(GB_GP(const char, 0x140cb06e8));
    if (tile != nullptr && (GB_FIELD(std::uint8_t, tile, 0x1a) & 0x80) != 0) return true;
    if (id == GB_FIELD(std::int32_t, extra, 0xc)) return true;
    return HasId(extra, id);
}


// 0x1407b3f20: initial motion of a spawned particle effect by effect kind.
// Writes velocity (+0xc/+0x10), spin (+0x14), scale/gravity (+0x18/+0x1c),
// lifetime (+0x20), parameter (+0x2c) into `out` and plays the launch,
// splat and metal-destroy sounds.  Returns whether the kind is handled.
// Random values come from 0x14075f560(rng, lo, hi) with rng = *ctx; the
// particle system (positioned-audio owner) is ctx[7].
bool InitEffectMotion_7b3f20(char* out, std::int32_t kind, float x, float y, float angle, float speed,
                             void** ctx) {
    std::uint32_t c = static_cast<std::uint32_t>(kind - 23);
    if (c <= 0x2c && ((0x180002a02841ull >> c) & 1) != 0) return true;
    c = static_cast<std::uint32_t>(kind - 27);
    if (c > 0x2e || ((0x64000084fc01ull >> c) & 1) == 0) return false;
    void* rng = ctx[0];
    std::uint32_t sel = static_cast<std::uint32_t>(kind - 37);
    switch (sel) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 36: {
        float a = angle * 3.14159274f / 180.0f;
        float cs = GB_FNP(float(float), 0x1409e14f0)(a);  // cosf thunk (kept separate from sinf, no sincosf)
        float sn = GB_FNP(float(float), 0x1409e1570)(a);  // sinf thunk
        float vx = cs * speed;
        float vy = sn * speed;
        GB_FIELD(float, out, 0x20) = 10.0f;
        if (sel != 36) {
            GB_FIELD(std::uint32_t, out, 0x2c) = sel;
            GB_FIELD(std::int32_t, out, 0x0) = 0x25;
        }
        GB_FIELD(std::uint64_t, out, 0x18) = 0x3f8000003e800000ull;  // 0.25f, 1.0f
        GB_FIELD(float, out, 0xc) = vx;
        GB_FIELD(float, out, 0x10) = vy;
        ParticlePositionedAudio_7b3920(static_cast<char*>(ctx[7]), x, y, GB_GP(const char, 0x140cb0ddc),
                                       sel != 36 ? GB_GP(const char, 0x140cb0ded)    // "37 launch"
                                                 : GB_GP(const char, 0x140cb0e3c));  // "73 launch"
        return true;
    }
    case 4: {
        GB_FIELD(float, out, 0x20) = 2.0f;
        float v;
        std::int32_t p;
        if (0.0f > speed) {
            if (-2147483648.0f >= speed) {
                p = 0x7fffffff;
            } else {
                p = static_cast<std::int32_t>(-speed);
            }
            GB_FIELD(std::int32_t, out, 0x2c) = p;
            v = sub_14075f560(rng, 40.0f, 170.0f);
        } else {
            if (__builtin_isnan(speed)) {
                p = 0;
            } else if (speed >= 2147483648.0f) {
                p = 0x7fffffff;
            } else {
                p = static_cast<std::int32_t>(speed);
            }
            GB_FIELD(std::int32_t, out, 0x2c) = p;
            v = sub_14075f560(rng, 170.0f, 220.0f);
        }
        float a = angle * 3.14159274f / 180.0f;
        float cs = GB_FNP(float(float), 0x1409e14f0)(a);  // cosf thunk (kept separate from sinf, no sincosf)
        float sn = GB_FNP(float(float), 0x1409e1570)(a);  // sinf thunk
        float vy = sn * v;
        float vx = cs * v;
        GB_FIELD(float, out, 0xc) = vx;
        GB_FIELD(float, out, 0x10) = vy;
        float s = sub_14075f560(rng, 0.7f, 1.2f);
        GB_FIELD(float, out, 0x1c) = 1.0f;
        GB_FIELD(float, out, 0x18) = s;
        return true;
    }
    case 5:
    case 8: {
        GB_FIELD(std::uint8_t, out, 0x34) = 0;
        ParticlePositionedAudio_7b3920(static_cast<char*>(ctx[7]), x, y, GB_GP(const char, 0x140cb0df7),
                                       GB_GP(const char, 0x140cb0e07));  // "42/45 splat"
        GB_FIELD(float, out, 0x20) = sub_14075f560(rng, 20.0f, 30.0f);
        float s = sub_14075f560(rng, 0.5f, 1.2f);
        GB_FIELD(float, out, 0x1c) = 1.0f;
        GB_FIELD(float, out, 0x18) = s;
        GB_FIELD(float, out, 0x14) = sub_14075f560(rng, 0.0f, 360.0f);
        return true;
    }
    case 13: {
        GB_FIELD(float, out, 0x10) = sub_14075f560(rng, -10.0f, 10.0f);
        float w;
        if (angle > 90.0f && 270.0f > angle) {
            w = -sub_14075f560(rng, 5.0f, 25.0f);
        } else {
            w = sub_14075f560(rng, 5.0f, 25.0f);
        }
        GB_FIELD(float, out, 0xc) = w;
        float u = sub_14075f560(rng, 5.0f, 10.0f);
        GB_FIELD(float, out, 0x18) = 0.1f;
        GB_FIELD(float, out, 0x20) = u;
        return true;
    }
    case 32:
        GB_FIELD(std::uint64_t, out, 0xc) = 0;
        GB_FIELD(std::uint64_t, out, 0x1c) = 0x3f8000003f800000ull;  // 1.0f, 1.0f
        GB_FIELD(std::int32_t, out, 0x14) = 0;
        if (angle == 1.0f)
            ParticlePositionedAudio_7b3920(static_cast<char*>(ctx[7]), x, y, GB_GP(const char, 0x140cb0e13),
                                           GB_GP(const char, 0x140cb0e2b));  // "69 metal_destroy"
        return true;
    case 35: {
        GB_FIELD(std::int32_t, out, 0x18) = 0;
        std::int32_t p;
        if (__builtin_isnan(speed)) {
            p = 0;
        } else if (speed >= 2147483648.0f) {
            p = 0x7fffffff;
        } else if (-2147483648.0f >= speed) {
            p = static_cast<std::int32_t>(0x80000000u);
        } else {
            p = static_cast<std::int32_t>(speed);
        }
        GB_FIELD(std::int32_t, out, 0x2c) = p;
        GB_FIELD(std::int32_t, out, 0x1c) = 0;
        GB_FIELD(float, out, 0x20) = sub_14075f560(rng, 0.75f, 1.0f);
        return true;
    }
    default: {
        GB_FIELD(float, out, 0x20) = 2.0f;
        float v = sub_14075f560(rng, -1.0f, 1.0f);
        float a = angle * 3.14159274f / 180.0f;
        float cs = GB_FNP(float(float), 0x1409e14f0)(a);  // cosf thunk (kept separate from sinf, no sincosf)
        float sn = GB_FNP(float(float), 0x1409e1570)(a);  // sinf thunk
        float vx = cs * speed;
        float vy = sn * speed;
        GB_FIELD(float, out, 0x18) = v;
        vy = vy - 150.0f;
        GB_FIELD(float, out, 0x1c) = 0.5f;
        GB_FIELD(std::int32_t, out, 0x14) = 0;
        GB_FIELD(float, out, 0xc) = vx;
        GB_FIELD(float, out, 0x10) = vy;
        return true;
    }
    }
}


// 0x1407ab350: plays an emission sound at `pos` with a volume that falls off
// with the distance to the camera rectangle.  ctx is the emission context:
//   +0x478 std::function GameLogic getter (returns object with u32 id at +4)
//   +0x500 map<u32, float[4]*> camera rectangles (header +0x500, root +0x508)
//   +0x3b8 std::function<void()> called before the distance is used
//   +0x458 std::function application getter (+0x10 file provider, +0x68 set)
//   +0x528 std::function VariantDB lookup (app, key) -> variant
//   +0x548 std::function audio manager getter (+0x00 play binding,
//          +0x20 volume binding)
void EmissionSound_7ab350(float* pos, const char* sound, char* ctx) {
    using Fn0 = void* (*)(void*);
    if (GB_FIELD(void*, ctx, 0x488) == nullptr) ThrowRuntimeLiteral(GB_GP(const char, 0x140cb02b8));
    char* g = static_cast<char*>(GB_FIELD(Fn0, ctx, 0x490)(ctx + 0x478));
    char* header = ctx + 0x500;
    char* root = GB_FIELD(char*, ctx, 0x508);
    if (root == nullptr) ThrowRuntimeLiteral(GB_GP(const char, 0x140cb02e0));
    std::uint32_t key = GB_FIELD(std::uint32_t, g, 0x4);
    char* y = LowerBoundU32(header, root, key);
    if (header == y || key < GB_FIELD(std::uint32_t, y, 0x20)) ThrowRuntimeLiteral(GB_GP(const char, 0x140cb02e0));
    float* rect = GB_FIELD(float*, y, 0x28);
    if (rect == nullptr) ThrowRuntimeLiteral(GB_GP(const char, 0x140cb02e0));
    float x0 = rect[0];
    float y0 = rect[1];
    float w = rect[2];
    float h = rect[3];
    if (GB_FIELD(void*, ctx, 0x488) == nullptr) sub_140b99cb0();
    g = static_cast<char*>(GB_FIELD(Fn0, ctx, 0x490)(ctx + 0x478));
    root = GB_FIELD(char*, ctx, 0x508);
    if (root == nullptr) ThrowRuntimeLiteral(GB_GP(const char, 0x140cb02e0));
    key = GB_FIELD(std::uint32_t, g, 0x4);
    y = LowerBoundU32(header, root, key);
    if (header == y || key < GB_FIELD(std::uint32_t, y, 0x20)) ThrowRuntimeLiteral(GB_GP(const char, 0x140cb02e0));
    float* cam = GB_FIELD(float*, y, 0x28);
    if (cam == nullptr) ThrowRuntimeLiteral(GB_GP(const char, 0x140cb02e0));
    float ww = (w + x0) - x0;
    float hh = (h + y0) - y0;
    float hw = ww * 0.5f;
    float dy = ((0.5f * hh + cam[1]) - pos[1]) / (hh + 192.0f);
    float dx = ((cam[0] + hw) - pos[0]) / (hw + 192.0f);
    if (GB_FIELD(void*, ctx, 0x3c8) != nullptr) GB_FIELD(VoidFn, ctx, 0x3d0)(ctx + 0x3b8);
    float d = dy * dy + dx * dx;
    float v = 1.0f - __builtin_sqrtf(d);
    if (v > 1.0f) {
        v = 1.0f;
    } else if (0.0f > v) {
        return;
    }
    if (GB_FIELD(void*, ctx, 0x468) == nullptr || GB_FIELD(void*, ctx, 0x538) == nullptr)
        ThrowRuntimeLiteral(GB_GP(const char, 0x140cb0308));
    void* app = GB_FIELD(Fn0, ctx, 0x470)(ctx + 0x458);
    char* var;
    {
        b464::RawString k;
        k.ptr = k.buf;
        __builtin_memcpy(k.buf, "sfx_vol", 8);
        k.len = 7;
        struct Guard {
            b464::RawString* s;
            ~Guard() {
                if (s != nullptr) sub_140acf650(s);
            }
        } sg{&k};
        if (GB_FIELD(void*, ctx, 0x538) == nullptr) sub_140b99cb0();
        using LookupFn = char* (*)(void*, void*, void*);
        var = GB_FIELD(LookupFn, ctx, 0x540)(ctx + 0x528, app, &k);
        sg.s = nullptr;
        if (k.ptr != k.buf) sub_140af1ff0(k.ptr, k.cap + 1);
    }
    if (GB_FIELD(std::int32_t, var, 0x0) == 0) {
        GB_FIELD(std::uint64_t, var, 0x0) = 1;
        if (GB_FIELD(void*, var, 0x18) == nullptr) {
            v = v * 0.0f;
            goto play;
        }
        GB_FIELD(VoidFn, var, 0x20)(var + 0x8);
    }
    v = v * GB_FIELD(float, var, 0x4);
    if (v > 1.0f) {
        v = 1.0f;
    } else if (0.0f > v) {
        return;
    }
play:
    if (GB_FIELD(void*, ctx, 0x558) == nullptr) ThrowRuntimeLiteral(GB_GP(const char, 0x140cb0340));
    {
        char* am = static_cast<char*>(GB_FIELD(Fn0, ctx, 0x560)(ctx + 0x548));
        // Local std::function<unsigned(const std::string&)> copy of the play binding.
        alignas(16) std::uint64_t fn[4] = {0, 0, 0, 0};
        struct FnGuard {
            std::uint64_t* f;
            ~FnGuard() {
                Manager m = reinterpret_cast<Manager>(f[2]);
                if (m != nullptr) m(f, f, 3);
            }
        } fg{fn};
        Manager m = GB_FIELD(Manager, am, 0x10);
        if (m == nullptr) ThrowRuntimeLiteral(GB_GP(const char, 0x140cb0368));
        m(fn, am, 2);
        fn[2] = GB_FIELD(std::uint64_t, am, 0x10);
        fn[3] = GB_FIELD(std::uint64_t, am, 0x18);
        if (GB_FIELD(void*, am, 0x10) == nullptr) ThrowRuntimeLiteral(GB_GP(const char, 0x140cb0368));
        if (GB_FIELD(void*, ctx, 0x468) == nullptr) sub_140b99cb0();
        char* app2 = static_cast<char*>(GB_FIELD(Fn0, ctx, 0x470)(ctx + 0x458));
        if (GB_FIELD(void*, app2, 0x68) == nullptr) ThrowRuntimeLiteral(GB_GP(const char, 0x140cb0390));
        b464::RawString path;
        sub_1407926c0(&path, sound, app2 + 0x10);
        struct Guard {
            b464::RawString* s;
            ~Guard() {
                if (s != nullptr) sub_140acf650(s);
            }
        } pg{&path};
        if (fn[2] == 0) sub_140b99cb0();
        using PlayFn = std::uint32_t (*)(void*, void*);
        std::uint32_t id = reinterpret_cast<PlayFn>(fn[3])(fn, &path);
        if (GB_FIELD(void*, ctx, 0x558) == nullptr) sub_140b99cb0();
        char* am2 = static_cast<char*>(GB_FIELD(Fn0, ctx, 0x560)(ctx + 0x548));
        if (GB_FIELD(void*, am2, 0x30) == nullptr) ThrowRuntimeLiteral(GB_GP(const char, 0x140cb03b8));
        std::uint32_t a = id;
        float b = v;
        using VolFn = void (*)(void*, std::uint32_t*, float*);
        GB_FIELD(VolFn, am2, 0x38)(am2 + 0x20, &a, &b);
        pg.s = nullptr;
        if (path.ptr != path.buf) sub_140af1ff0(path.ptr, path.cap + 1);
    }
}

}  // namespace gt::world

GB_HOOK(0x1407aa8c0, gt::world::ParticleSystemDestroy_7aa8c0)
GB_HOOK(0x1407ab180, gt::world::ParticleFrameRelease_7ab180)
GB_HOOK(0x1407b3150, gt::world::GraphicDetail_7b3150)
GB_HOOK(0x1407b3330, gt::world::PositionedAudio_7b3330)
GB_HOOK(0x1407b3510, gt::world::NetObjectActor_7b3510)
GB_HOOK(0x1407b36f0, gt::world::CameraOwner_7b36f0)
GB_HOOK(0x1407b37d0, gt::world::IAPSyncPurchases_7b37d0)
GB_HOOK(0x1407b3920, gt::world::ParticlePositionedAudio_7b3920)
GB_HOOK(0x1407b3b50, gt::world::ParticleChildPool_7b3b50)
GB_HOOK(0x1407b3c90, gt::world::StaticFunctions_7b3c90)
GB_HOOK(0x1407b3df0, gt::world::ParticleCameraOwnerCheck_7b3df0)
GB_HOOK(0x1407b2ec0, gt::world::BaseAppTick_7b2ec0)
GB_HOOK(0x1407b0cd0, gt::world::EmitterUpdate_7b0cd0)
GB_HOOK(0x1407b0fb0, gt::world::SharedObject_7b0fb0)
GB_HOOK(0x1407b1540, gt::world::CollisionLock_7b1540)
GB_HOOK(0x1407b3f20, gt::world::InitEffectMotion_7b3f20)
GB_HOOK(0x1407ab350, gt::world::EmissionSound_7ab350)
