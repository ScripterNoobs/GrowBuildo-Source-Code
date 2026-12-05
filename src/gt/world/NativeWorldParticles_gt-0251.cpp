// Batch gt-0251 (index 250): gt-app functions at 0x1403838b0..0x14038b8cd.
// Mostly std::function managers/invokers of the lambdas created in
// NativeWorldParticles::NativeWorldParticles(NativeAvatarResources&,
//   gt::ParticleSystem&, const gt::ItemDatabase&,
//   std::function<const gt::WorldCamera*()>,
//   std::function<float(const std::string&)>)
// (typeinfo names from the RTTI objects the managers return), App-singleton
// accessors and one callback-bundle constructor (0x1403864e0).
//
// Translated from out/cache/text.dis with the ida-full Hex-Rays output as a
// hint.  The large member functions (emitter map, update passes, destructor)
// live in NativeWorldParticlesCore_gt-0251.cpp; see work/manifest/batch_250.json.
//
// Layout notes (offsets only):
//  * std::function (GCC, 0x20 bytes): +0x00 functor storage (16 bytes),
//    +0x10 _M_manager(dst, src, op), +0x18 _M_invoker.  op 0 typeinfo,
//    1 get pointer, 2 clone, 3 destroy.
//  * App singleton: refptr 0x140d04b70 -> 0x140dec030, 0x115f0 bytes,
//    constructor 0x1400111d0, getter 0x140008d50.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);              // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);      // operator delete(void*, size_t)

// original code
void sub_1400111d0(void* app);                         // App::App()
char* sub_140008d50();                                 // App singleton getter
char* sub_14030d300();
std::uint64_t sub_1401b2150(void* self);               // destructor of the 0x1a0 callback bundle

// std::function managers / invokers referenced by 0x1403864e0
std::uint64_t sub_14038bca0(void*, void*, std::int32_t);
std::uint64_t sub_14038bcd0(void*, void*, std::int32_t);
std::uint64_t sub_14038bd10(void*, void*, std::int32_t);
std::uint64_t sub_14038bd60(void*, void*, std::int32_t);
std::uint64_t sub_14038bdb0(void*, void*, std::int32_t);
std::uint64_t sub_14038b600(void*, void*, std::int32_t);
void sub_140393520();
void sub_140393590();
void sub_14038bd00();
void sub_14038bd50();
void sub_14038bda0();
}

namespace gt::world {
namespace {

template <typename T>
inline T& F(void* p, std::ptrdiff_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(p) + off);
}

// App singleton through the original refptr slot (0x140d04b70 -> 0x140dec030).
// Landing pad of the original: delete the half-built object and resume.
struct AppAllocGuard {
    void* p;
    ~AppAllocGuard() {
        if (p != nullptr) sub_140af1ff0(p, 0x115f0);
    }
};
inline char* App() {
    char* app = static_cast<char*>(*GB_G(void**, 0x140d04b70));
    if (app == nullptr) {
        app = static_cast<char*>(sub_140af2030(0x115f0));
        AppAllocGuard g{app};
        sub_1400111d0(app);
        g.p = nullptr;
        *GB_G(void**, 0x140d04b70) = app;
    }
    return app;
}

// Manager of a locally stored, trivially copyable 8-byte functor.
inline std::uint64_t Manager8(void** dest, void** src, std::int32_t op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}

// Manager of a locally stored, trivially copyable 16-byte functor.
inline std::uint64_t Manager16(void** dest, void** src, std::int32_t op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        dest[0] = src[0];
        dest[1] = src[1];
    }
    return 0;
}

// Manager of an empty locally stored functor (clone/destroy are no-ops).
inline std::uint64_t ManagerEmpty(void** dest, void* src, std::int32_t op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return 0;
    }
    if (op == 1) {
        *dest = src;
        return 0;
    }
    return 0;
}

struct BundleGuard {
    void* p;
    ~BundleGuard() {
        if (p != nullptr) sub_1401b2150(p);
    }
};

struct Fn {
    void* storage[2];
    std::uint64_t (*mgr)(void*, void*, std::int32_t);
    void* inv;
};
static_assert(sizeof(Fn) == 0x20);

}  // namespace

// ---------------------------------------------------------------------------
// 0x1403864e0: constructs a bundle of std::function callbacks bound to the
// owner `owner` (captured `this`).  Returns self.
void* sub_1403864e0(char* self, char* owner) {
    // +0x00 / +0x20: captureless lambdas
    F<void*>(self, 0x10) = reinterpret_cast<void*>(&sub_14038bca0);
    F<void*>(self, 0x18) = reinterpret_cast<void*>(&sub_140393520);
    F<std::uint64_t>(self, 0x70) = 0;
    F<std::uint64_t>(self, 0x60) = 0;
    F<std::uint64_t>(self, 0x68) = 0;
    F<void*>(self, 0x30) = reinterpret_cast<void*>(&sub_14038bcd0);
    F<void*>(self, 0x38) = reinterpret_cast<void*>(&sub_140393590);
    F<std::uint64_t>(self, 0x78) = 0;
    F<std::uint64_t>(self, 0xb8) = 0;
    F<std::uint64_t>(self, 0xc0) = 0;
    F<std::uint64_t>(self, 0xd8) = 0;
    F<std::uint64_t>(self, 0xe0) = 0;
    F<std::uint64_t>(self, 0xf8) = 0;
    F<std::uint64_t>(self, 0x100) = 0;
    F<std::uint64_t>(self, 0x118) = 0;
    F<std::uint64_t>(self, 0x120) = 0;
    F<std::uint64_t>(self, 0x140) = 0;
    F<std::uint64_t>(self, 0x148) = 0;
    F<std::uint64_t>(self, 0x150) = 0;
    F<std::uint64_t>(self, 0x168) = 0;
    F<std::uint64_t>(self, 0x170) = 0;
    F<std::uint64_t>(self, 0x188) = 0;
    F<std::uint64_t>(self, 0x190) = 0;
    F<char*>(self, 0xa0) = owner;
    static constexpr std::ptrdiff_t kZero16[] = {0xa8, 0xc8, 0xe8, 0x108, 0x130, 0x158, 0x178, 0x00, 0x20};
    for (std::ptrdiff_t off : kZero16) {
        F<std::uint64_t>(self, off) = 0;
        F<std::uint64_t>(self, off + 8) = 0;
    }
    // +0x40: functor {owner}
    F<char*>(self, 0x40) = owner;
    F<std::uint64_t>(self, 0x48) = 0;
    F<char*>(self, 0x128) = owner + 0x648;
    F<void*>(self, 0x50) = reinterpret_cast<void*>(&sub_14038bd10);
    F<void*>(self, 0x58) = reinterpret_cast<void*>(&sub_14038bd00);
    // +0x80: functor {owner}
    F<char*>(self, 0x80) = owner;
    F<std::uint64_t>(self, 0x88) = 0;
    F<void*>(self, 0x90) = reinterpret_cast<void*>(&sub_14038bd60);
    F<void*>(self, 0x98) = reinterpret_cast<void*>(&sub_14038bd50);

    // +0x130 = copy of owner's std::function at +0xb90 (std::function copy +
    // swap; the moved-out temporary is destroyed).
    Fn tmp{};
    Fn& src = F<Fn>(owner, 0xb90);
    Fn& dst = F<Fn>(self, 0x130);
    if (src.mgr != nullptr) {
        BundleGuard guard{self};
        src.mgr(tmp.storage, src.storage, 2);
        guard.p = nullptr;
        Fn old = dst;
        dst.storage[0] = tmp.storage[0];
        dst.storage[1] = tmp.storage[1];
        dst.mgr = src.mgr;
        dst.inv = src.inv;
        if (old.mgr != nullptr && old.mgr != &::sub_14038b600) old.mgr(old.storage, old.storage, 3);
    } else {
        dst.mgr = nullptr;
        dst.inv = nullptr;
        dst.storage[0] = tmp.storage[0];
        dst.storage[1] = tmp.storage[1];
    }

    // +0x178: functor {owner}, swapped in; old value destroyed.
    F<char*>(self, 0x150) = owner + 0x5e8;
    Fn& f = F<Fn>(self, 0x178);
    Fn old = f;
    f.storage[0] = owner;
    f.storage[1] = nullptr;
    f.mgr = &sub_14038bdb0;
    f.inv = reinterpret_cast<void*>(&sub_14038bda0);
    if (old.mgr != nullptr) old.mgr(old.storage, old.storage, 3);
    return self;
}

// ---------------------------------------------------------------------------
// App-singleton accessors (std::function invokers; `fn` = _Any_data whose
// first word is the captured NativeWorldParticles*).

// 0x14038afc0
void* sub_14038afc0(char** fn) {
    char* app = App();
    std::int32_t v = F<std::int32_t>(app, 0x1cc);
    F<std::int32_t>(*fn, 0xa10) = v;
    char* a = sub_140008d50();
    std::int32_t w = F<std::int32_t>(a, 0x1e8);
    char* p = *fn + 0xa10;
    F<std::int32_t>(p, 4) = w;
    return p;
}

// 0x14038b050
std::uint32_t sub_14038b050() {
    char* app = App();
    return static_cast<std::uint8_t>(F<std::uint8_t>(app, 0x1e4) ^ 1);
}

// 0x14038b0c0
std::uint32_t sub_14038b0c0(void* /*fn*/, const std::int32_t* which) {
    std::int32_t w = *which;
    char* app = App();
    if (w != 0) return F<std::uint32_t>(app, 0x1d4);
    return F<std::uint32_t>(app, 0x1cc);
}

// 0x14038b150
void* sub_14038b150(char** fn) {
    char* obj = F<char*>(*fn, 0x708);
    char* app = App();
    F<std::int32_t>(obj, 0x1a8) = F<std::int32_t>(app, 0x1cc);
    F<std::uint8_t>(obj, 0x146) = F<std::uint8_t>(sub_140008d50(), 0xe570);
    F<std::int32_t>(obj, 0x138) = F<std::int32_t>(sub_140008d50(), 0xe598);
    F<std::uint8_t>(obj, 0x145) = F<std::uint8_t>(sub_14030d300(), 0x90);
    return obj + 0x130;
}

// 0x14038b200
std::uint32_t sub_14038b200() {
    char* app = App();
    return F<std::uint32_t>(app, 0x1d4);
}

// 0x14038b270
std::uint32_t sub_14038b270() {
    char* app = App();
    if (F<std::uint8_t>(app, 0x1e4) == 0) return F<std::uint32_t>(sub_140008d50(), 0x1d4);
    return F<std::uint32_t>(sub_140008d50(), 0x1cc);
}

// Simple invokers returning a member address / constant.
void* sub_14038b380(char** fn) { return *fn + 0xa90; }
void* sub_14038b4d0(char** fn) { return *fn + 0xc00; }
void* sub_14038b520(char** fn) { return *fn + 0xc28; }
std::uint32_t sub_14038b570() { return 4; }
void* sub_14038b5e0(char** fn) { return F<char*>(*fn, 0x708) + 0x1b0; }

// 0x14038b6a0: invoker of lambda(unsigned, float, float).
float sub_14038b6a0(void* /*fn*/, const std::uint32_t* idx, const float* scale, const float* limit) {
    float base = static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0));
    float lim = *limit;
    float r = *scale;
    std::uint32_t i = *idx;
    char* tbl = sub_140008d50() + 0x2c0;
    *GB_G(char**, 0x140d04f40) = tbl;
    *GB_G(std::int32_t*, 0x140d04df0) = 3;
    using Lookup = char* (*)(std::uint32_t, char*, std::int32_t, void*);
    Lookup lookup = *GB_G(Lookup*, 0x140d04f50);
    char* e = nullptr;
    if (lookup != nullptr) e = lookup(i, tbl, 3, *GB_G(void**, 0x140d04ea0));
    if (e == nullptr) {
        e = tbl + static_cast<std::uint64_t>(i) * 0x1a8;
        if (i >= 3) e = tbl;
    }
    float d = static_cast<float>(static_cast<std::int32_t>(F<std::int16_t>(e, 0x12))) * r;
    base = base / d;
    if (lim > base) r = base / lim;
    return r;
}

// std::function managers of the NativeWorldParticles constructor lambdas
// (typeinfo from refptr slot or direct RTTI object, as in the original).
std::uint64_t sub_14038b300(void** d, void** s, std::int32_t op) {  // UlSL_E (refptr 0x140d07600)
    return Manager8(d, s, op, *GB_G(void**, 0x140d07600));
}
std::uint64_t sub_14038b340(void** d, void** s, std::int32_t op) {  // UljfE_
    return Manager8(d, s, op, GB_GP(void, 0x140c35e28));
}
std::uint64_t sub_14038b390(void** d, void** s, std::int32_t op) {  // UlvE8_
    return Manager8(d, s, op, *GB_G(void**, 0x140d07680));
}
std::uint64_t sub_14038b3d0(void** d, void** s, std::int32_t op) {  // UlSL_j...
    return Manager8(d, s, op, *GB_G(void**, 0x140d07610));
}
std::uint64_t sub_14038b410(void** d, void** s, std::int32_t op) {  // UljfE0_
    return Manager8(d, s, op, GB_GP(void, 0x140c35e18));
}
std::uint64_t sub_14038b450(void** d, void** s, std::int32_t op) {  // UlvE9_
    return Manager8(d, s, op, GB_GP(void, 0x140c35e08));
}
std::uint64_t sub_14038b490(void** d, void** s, std::int32_t op) {  // UlvE10_
    return Manager8(d, s, op, *GB_G(void**, 0x140d07650));
}
std::uint64_t sub_14038b4e0(void** d, void** s, std::int32_t op) {  // UlvE11_
    return Manager8(d, s, op, *GB_G(void**, 0x140d07660));
}
std::uint64_t sub_14038b530(void** d, void** s, std::int32_t op) {  // UlvE12_
    return Manager8(d, s, op, GB_GP(void, 0x140c35df8));
}
std::uint64_t sub_14038b580(void** d, void* s, std::int32_t op) {  // UlvE13_
    return ManagerEmpty(d, s, op, GB_GP(void, 0x140c35de8));
}
std::uint64_t sub_14038b5b0(void** d, void* s, std::int32_t op) {  // UlRN...
    return ManagerEmpty(d, s, op, *GB_G(void**, 0x140d075f0));
}
std::uint64_t sub_14038b600(void** d, void** s, std::int32_t op) {  // UlvE14_
    return Manager8(d, s, op, *GB_G(void**, 0x140d07670));
}
std::uint64_t sub_14038b640(void** d, void* s, std::int32_t op) {  // UlvE15_
    return ManagerEmpty(d, s, op, GB_GP(void, 0x140c35dd8));
}
std::uint64_t sub_14038b670(void** d, void* s, std::int32_t op) {  // UlvE16_
    return ManagerEmpty(d, s, op, GB_GP(void, 0x140c35dc8));
}
std::uint64_t sub_14038b780(void** d, void* s, std::int32_t op) {  // UljffE_
    return ManagerEmpty(d, s, op, *GB_G(void**, 0x140d07630));
}
std::uint64_t sub_14038b7b0(void** d, void** s, std::int32_t op) {  // UljSL_ (16-byte functor)
    return Manager16(d, s, op, *GB_G(void**, 0x140d07620));
}
std::uint64_t sub_14038b7f0(void** d, void** s, std::int32_t op) {  // UljffS.. (16-byte functor)
    return Manager16(d, s, op, *GB_G(void**, 0x140d07640));
}
std::uint64_t sub_14038b830(void** d, void* s, std::int32_t op) {  // UlvE17_
    return ManagerEmpty(d, s, op, GB_GP(void, 0x140c35db8));
}
std::uint64_t sub_14038b860(void** d, void** s, std::int32_t op) {  // UlfE_
    return Manager8(d, s, op, GB_GP(void, 0x140c35da8));
}
std::uint64_t sub_14038b8a0(void** d, void* s, std::int32_t op) {  // UlvE18_
    return ManagerEmpty(d, s, op, GB_GP(void, 0x140c35d98));
}

}  // namespace gt::world

GB_HOOK(0x1403864e0, gt::world::sub_1403864e0)
GB_HOOK(0x14038afc0, gt::world::sub_14038afc0)
GB_HOOK(0x14038b050, gt::world::sub_14038b050)
GB_HOOK(0x14038b0c0, gt::world::sub_14038b0c0)
GB_HOOK(0x14038b150, gt::world::sub_14038b150)
GB_HOOK(0x14038b200, gt::world::sub_14038b200)
GB_HOOK(0x14038b270, gt::world::sub_14038b270)
GB_HOOK(0x14038b300, gt::world::sub_14038b300)
GB_HOOK(0x14038b340, gt::world::sub_14038b340)
GB_HOOK(0x14038b380, gt::world::sub_14038b380)
GB_HOOK(0x14038b390, gt::world::sub_14038b390)
GB_HOOK(0x14038b3d0, gt::world::sub_14038b3d0)
GB_HOOK(0x14038b410, gt::world::sub_14038b410)
GB_HOOK(0x14038b450, gt::world::sub_14038b450)
GB_HOOK(0x14038b490, gt::world::sub_14038b490)
GB_HOOK(0x14038b4d0, gt::world::sub_14038b4d0)
GB_HOOK(0x14038b4e0, gt::world::sub_14038b4e0)
GB_HOOK(0x14038b520, gt::world::sub_14038b520)
GB_HOOK(0x14038b530, gt::world::sub_14038b530)
GB_HOOK(0x14038b570, gt::world::sub_14038b570)
GB_HOOK(0x14038b580, gt::world::sub_14038b580)
GB_HOOK(0x14038b5b0, gt::world::sub_14038b5b0)
GB_HOOK(0x14038b5e0, gt::world::sub_14038b5e0)
GB_HOOK(0x14038b600, gt::world::sub_14038b600)
GB_HOOK(0x14038b640, gt::world::sub_14038b640)
GB_HOOK(0x14038b670, gt::world::sub_14038b670)
GB_HOOK(0x14038b6a0, gt::world::sub_14038b6a0)
GB_HOOK(0x14038b780, gt::world::sub_14038b780)
GB_HOOK(0x14038b7b0, gt::world::sub_14038b7b0)
GB_HOOK(0x14038b7f0, gt::world::sub_14038b7f0)
GB_HOOK(0x14038b830, gt::world::sub_14038b830)
GB_HOOK(0x14038b860, gt::world::sub_14038b860)
GB_HOOK(0x14038b8a0, gt::world::sub_14038b8a0)
