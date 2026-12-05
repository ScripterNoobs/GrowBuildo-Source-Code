// Batch gt-0279 (work/batches.json index 278): gt-app functions at
// 0x1403fe730..0x1404005e3 ("world / tiles / rendering").
//
// Mostly std::function _M_invoke bodies of the lambdas that the
// Background_Pineapple renderer / NativeBackgroundFamilyHost (vtable
// 0x140c44698, report_appmap.md) register with the SDK background code, plus
// a few NativeBackgroundFamilyHost members (deleting destructor, surface
// member destruction, UpdateSFXVolume, OnAudioEnabled).
//
// Translated from text/chunks/1403f4b40.asm (lines 7932..9900) and
// out/cache/text.dis; Hex-Rays (ida-full) only as a hint - it dropped the
// float arguments of sub_1405e01a0 / sub_1405c51a0 / sub_140813590 and
// misread sub_1409e15f0 (the _stat64i32 import thunk).
//
// Common shapes:
//  * the closure stores one pointer ("owner"); owner+0x60 is a
//    std::function<Surfaces*()> (manager +0x70, invoker +0x78) that yields
//    the SDK surface provider; a missing function or a null result throws
//    std::runtime_error("Background_Pineapple::Render: avatar/SDK surface
//    resources unavailable").
//  * the provider holds a std::map<uint32_t, Surface*> (header +0x388,
//    root +0x390; node key +0x20, value +0x28).
//  * std::_Rb_tree nodes: left +0x10, right +0x18, key +0x20.
//  * NativeBackgroundFamilyHost holds std::map<uint32_t, Family> at +0x198
//    (root +0x1a0); per-object Background* at node+0xd0, inner
//    std::map<uint32_t, Obj*> at node+0xe0 (root +0xe8, size +0x100).
//
// std::string objects are handled as their raw GCC __cxx11 layout and the
// inline code of the original (copy / move / dispose) is reproduced by hand,
// calling the original out-of-line members where the original calls them.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace gt::world::bg0279 {

// GCC std::__cxx11::basic_string<char> raw layout.
struct RawStr {
    char* ptr;
    std::uint64_t len;
    union {
        std::uint64_t cap;
        char buf[16];
    };
};
static_assert(sizeof(RawStr) == 0x20);

// One std::function slot (GCC): _Any_data +0x00, _M_manager +0x10,
// _M_invoker +0x18.
using FnManager = void (*)(void*, void*, int);
struct FnSlot {
    std::uint64_t storage[2];
    FnManager manager;
    void* invoker;
};
static_assert(sizeof(FnSlot) == 0x20);

// Parameter block built by 0x1403fed60 (function-local static at
// 0x140def280) and 0x1403ff360 (stack) and destroyed by 0x14000dda0.
struct BgParams {
    std::int32_t kind_0;     // 2
    std::uint8_t flag_4;     // 1
    std::uint8_t flag_5;     // audio manager +0x90
    std::uint8_t flag_6;     // App +0xe570
    std::uint8_t unknown_7;
    RawStr str_8;            // result of sub_14030a6a0
    RawStr str_28;           // copy of App +0x10ec0
    FnSlot fn_48;            // file-exists predicate
};
static_assert(offsetof(BgParams, flag_4) == 0x4);
static_assert(offsetof(BgParams, flag_5) == 0x5);
static_assert(offsetof(BgParams, flag_6) == 0x6);
static_assert(offsetof(BgParams, str_8) == 0x8);
static_assert(offsetof(BgParams, str_28) == 0x28);
static_assert(offsetof(BgParams, fn_48) == 0x48);
static_assert(sizeof(BgParams) == 0x68);

}  // namespace gt::world::bg0279

using gt::world::bg0279::BgParams;
using gt::world::bg0279::RawStr;

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                              // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                      // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                              // __cxa_allocate_exception
void sub_140af2410(void* e);                                          // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* tinfo, void* dtor);    // __cxa_throw
int sub_140af2500(void* guard);                                       // __cxa_guard_acquire
void sub_140af2630(void* guard);                                      // __cxa_guard_release
int sub_140001460(void (*fn)());                                      // atexit
void sub_140abd5c0(void* e, const char* what);                        // std::runtime_error(const char*)
void sub_140abd840(void* e);                                          // ~runtime_error
void sub_140aa5ba0(void* e, const char* what);                        // std::logic_error(const char*)
void sub_140aa5e20(void* e);                                          // ~logic_error
char* sub_140ad2550(void* self, std::uint64_t* cap, std::uint64_t old);  // basic_string::_M_create
void sub_140ad2440(void* self, const void* other);                    // basic_string::_M_assign
std::uint64_t sub_140a3aed0(const void* self, int ch, std::uint64_t pos);  // basic_string::rfind(char, pos)
void sub_140075c40(void* self, const char* s, void* alloc);           // basic_string(const char*, const alloc&)
void sub_140acf650(void* self);                                       // ~basic_string
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);                // std::__throw_out_of_range_fmt
void* sub_140aec890(void* node, void* header);                        // _Rb_tree_rebalance_for_erase

// imports
void* memcpy(void* d, const void* s, std::uint64_t n);
int _stat64i32(const char* path, void* st);

// original code
void* sub_140008d50();                                                // App singleton
void* sub_14030d300();                                                // audio manager singleton
void sub_14030a6a0(RawStr* out);                                      // builds a std::string
void sub_14000dda0(BgParams* p);                                      // ~BgParams
void sub_1403f1ca0();                                                 // atexit: ~static BgParams
void* sub_1407926c0(void* result, void* arg, BgParams* p);
void* sub_14035d420(void* provider, std::uint32_t token);
void sub_1405e01a0(void* surf, float a2, float a3, std::uint32_t a4, std::uint32_t a5,
                   const void* a6, std::uint32_t a7, std::uint32_t a8, float a9,
                   const void* a10, std::uint32_t a11, std::uint32_t a12, std::uint64_t a13,
                   const void* a14);
void sub_1405c51a0(std::int32_t id, float x, float y, float w, float h);
std::uint64_t sub_1405d4b90(void* surf, std::uint32_t flag);
void* sub_1403d3d10(void* tree, void* hint, void* key_tuple);         // map<u32,int>::_M_emplace_hint_unique
std::uint64_t sub_1403faf30(void* owner);
void* sub_1407cda80(void* p);
std::uint32_t sub_1405d57c0(void* self, RawStr* s, std::uint32_t flag);
void sub_140408510(void* root);                                       // map::_M_erase(root)
std::uint8_t sub_140392390();
void sub_140813590(void* bg, float volume);
void sub_140628ce0(void* p);
void sub_14080f520(void* self, std::uint8_t on);
// lambda invokers referenced by address
bool sub_1403fec20(void* functor, const char* const* path);
bool sub_1403fec60(void* functor, const char* const* path);
}

namespace gt::world {
namespace {

using bg0279::FnManager;
using bg0279::FnSlot;

#define F(T, p, off) GB_FIELD(T, p, off)

using PtrInvoker = void* (*)(void*);
using BoolInvoker = void (*)(void*, std::uint8_t*);

struct ExcGuard {
    void* obj;
    ~ExcGuard() {
        if (obj != nullptr) sub_140af2410(obj);
    }
};

[[noreturn]] void ThrowRuntimeError(const char* what) {
    void* e = sub_140af2120(16);
    {
        ExcGuard g{e};
        sub_140abd5c0(e, what);
        g.obj = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

[[noreturn]] void ThrowLogicError(const char* what) {
    void* e = sub_140af2120(16);
    {
        ExcGuard g{e};
        sub_140aa5ba0(e, what);
        g.obj = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// "Background_Pineapple::Render: avatar/SDK surface resources unavailable"
inline const char* MsgResourcesUnavailable() { return GB_GP(const char, 0x140c44f10); }
// "background SDK surface unavailable"
inline const char* MsgSurfaceUnavailable() { return GB_GP(const char, 0x140c44fa0); }
// "background tile sheet surface unavailable"
inline const char* MsgTileSheetUnavailable() { return GB_GP(const char, 0x140c45088); }
// "NativeBackgroundFamilyHost: unknown object id"
inline const char* MsgUnknownObjectId() { return GB_GP(const char, 0x140c45188); }

// owner+0x60: std::function<void*()> yielding the SDK surface provider.
void* SurfaceProvider(char* owner) {
    if (F(void*, owner, 0x70) == nullptr) ThrowRuntimeError(MsgResourcesUnavailable());
    auto invoke = F(PtrInvoker, owner, 0x78);
    void* provider = invoke(owner + 0x60);
    if (provider == nullptr) ThrowRuntimeError(MsgResourcesUnavailable());
    return provider;
}

// std::map<uint32_t, ...>::find on a tree whose header is at `header`
// (root at header+8).  Returns the node or nullptr.
char* MapFind(char* header, std::uint32_t key) {
    char* y = header;
    char* x = F(char*, header, 0x8);
    while (x != nullptr) {
        if (F(std::uint32_t, x, 0x20) < key) {
            x = F(char*, x, 0x18);
        } else {
            y = x;
            x = F(char*, x, 0x10);
        }
    }
    if (y == header) return nullptr;
    if (key < F(std::uint32_t, y, 0x20)) return nullptr;
    return y;
}

// provider map (+0x388) lookup -> Surface* (node+0x28), may be null.
char* ProviderSurface(void* provider, std::uint32_t key) {
    char* node = MapFind(static_cast<char*>(provider) + 0x388, key);
    if (node == nullptr) return nullptr;
    return F(char*, node, 0x28);
}

// Inline std::string copy-construction of the original (copies len + 1
// bytes, i.e. including the terminator of the source).
void CopyConstruct(RawStr* d, const RawStr* s) {
    std::uint64_t len = s->len;
    const char* src = s->ptr;
    d->ptr = d->buf;
    std::uint64_t n;
    if (len <= 15) {
        if (len == 0) {
            d->buf[0] = *src;
        } else {
            memcpy(d->buf, src, len + 1);
        }
        n = len;
    } else {
        std::uint64_t cap = len;
        char* p = sub_140ad2550(d, &cap, 0);
        d->ptr = p;
        d->cap = cap;
        if (cap == 0) {
            *p = *src;
            n = cap;
        } else if (cap + 1 == 0) {
            n = ~0ull;
        } else {
            memcpy(p, src, cap + 1);
            n = cap;
        }
    }
    d->len = n;
}

// Inline dispose of a std::string.
void Dispose(RawStr* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->cap + 1);
}

// Inline `dst = std::move(src)` followed by ~src (src is a temporary).
void MoveAssignAndDispose(RawStr* d, RawStr* s) {
    char* dp = d->ptr;
    char* sp;
    if (s->ptr != s->buf) {
        if (dp == d->buf) {
            d->ptr = s->ptr;
            d->len = s->len;
            d->cap = s->cap;
            s->ptr = s->buf;
        } else {
            std::uint64_t old_cap = d->cap;
            d->ptr = s->ptr;
            d->len = s->len;
            d->cap = s->cap;
            if (dp != nullptr) {
                s->ptr = dp;
                s->cap = old_cap;
            } else {
                s->ptr = s->buf;
            }
        }
        sp = s->ptr;
    } else {
        std::uint64_t n = s->len;
        if (n != 0) {
            if (n == 1) {
                d->ptr[0] = s->buf[0];
            } else {
                memcpy(d->ptr, s->buf, n);
            }
            n = s->len;
        }
        d->ptr[n] = 0;
        d->len = n;
        sp = s->ptr;
    }
    sp[0] = 0;
    Dispose(s);
}

// Inline `fn = <stateless lambda>`: move the old functor into a temporary,
// install the new manager/invoker, destroy the old one.
void AssignFunction(FnSlot* fn, FnManager manager, void* invoker) {
    FnSlot tmp;
    tmp.storage[0] = fn->storage[0];
    tmp.storage[1] = fn->storage[1];
    fn->storage[0] = 0;
    fn->storage[1] = 0;
    tmp.manager = fn->manager;
    tmp.invoker = fn->invoker;
    fn->manager = manager;
    fn->invoker = invoker;
    if (tmp.manager != nullptr) tmp.manager(&tmp, &tmp, 3);
}

// write7: the stack instance (0x1403ff360) is initialised with one qword
// store that also clears byte +7; the static one (0x1403fed60) is not.
void InitParams(BgParams* p, bool write7) {
    p->kind_0 = 2;
    p->flag_4 = 1;
    p->flag_5 = 0;
    p->flag_6 = 0;
    if (write7) p->unknown_7 = 0;
    p->str_8.ptr = p->str_8.buf;
    p->str_8.buf[0] = 0;
    p->str_8.len = 0;
    p->str_28.ptr = p->str_28.buf;
    p->str_28.buf[0] = 0;
    p->str_28.len = 0;
    p->fn_48.manager = nullptr;
    p->fn_48.invoker = nullptr;
    p->fn_48.storage[0] = 0;
    p->fn_48.storage[1] = 0;
}

struct ParamsGuard {
    BgParams* p;
    ~ParamsGuard() { sub_14000dda0(p); }
};

struct StrGuard {
    RawStr* s;
    ~StrGuard() { sub_140acf650(s); }
};

}  // namespace

// 0x1403fe730: lambda(uint32_t id) -> surface->value_74.
std::uint32_t BgSurfaceValue74(char** closure, const std::uint32_t* id) {
    char* owner = *closure;
    std::uint32_t key = *id;
    void* provider = SurfaceProvider(owner);
    char* surf = ProviderSurface(provider, key);
    if (surf == nullptr) ThrowRuntimeError(MsgSurfaceUnavailable());
    return F(std::uint32_t, surf, 0x74);
}

// 0x1403fe830: lambda() -> owner->ptr_ac8 (throws when null).
void* BgOwnerPtrAc8(char** closure) {
    void* p = F(void*, *closure, 0xac8);
    if (p == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140c44e68));
    return p;
}

// 0x1403fe8a0: lambda() -> SDK surface provider.
void* BgSurfaceProvider(char** closure) {
    return SurfaceProvider(*closure);
}

// 0x1403fe910: lambda(uint32_t id, int w, int h): set the surface scale.
std::uint32_t BgSurfaceSetSize(char** closure, const std::uint32_t* id, const std::int32_t* w,
                               const std::int32_t* h) {
    char* owner = *closure;
    std::int32_t hv = *h;
    std::int32_t wv = *w;
    std::uint32_t key = *id;
    void* provider = SurfaceProvider(owner);
    char* surf = ProviderSurface(provider, key);
    if (surf == nullptr) ThrowRuntimeError(MsgSurfaceUnavailable());
    std::int32_t base = F(std::int32_t, surf, 0x24);
    F(float, surf, 0x7c) = static_cast<float>(wv);
    F(float, surf, 0x80) = static_cast<float>(hv);
    F(std::int32_t, surf, 0x74) = base / wv;
    std::int32_t q = base / hv;
    F(std::int32_t, surf, 0x78) = q;
    return static_cast<std::uint32_t>(q);
}

// 0x1403fea30: factory lambda -> std::unique_ptr<T> (0xc0-byte object with
// two vtable pointers and four std::string members).
void** BgCreateObject(void** result) {
    char* o = static_cast<char*>(sub_140af2030(0xc0));
    F(void*, o, 0x0) = GB_GP(char, 0x140c47240);
    F(void*, o, 0x8) = GB_G(char*, 0x140d07e30) + 0x10;
    for (int off = 0x10; off <= 0x70; off += 0x20) {
        RawStr* s = reinterpret_cast<RawStr*>(o + off);
        s->ptr = s->buf;
        s->len = 0;
        s->buf[0] = 0;
    }
    F(std::uint64_t, o, 0x90) = 0x10cc00000578ull;
    F(std::uint64_t, o, 0x98) = 0;
    F(std::uint64_t, o, 0xa0) = 0;
    F(std::uint8_t, o, 0xa8) = 0;
    F(std::uint32_t, o, 0xb0) = 0;
    F(std::uint8_t, o, 0xb4) = 0;
    F(float, o, 0xb8) = 1.0f;
    *result = o;
    return result;
}

// 0x1403feb10: lambda() -> owner's cached App-variables holder (owner+0xa78,
// created on demand from the std::function at owner+0x40).
void** BgAppVariables(char** closure) {
    char* owner = *closure;
    void** cached = F(void**, owner, 0xa78);
    if (cached != nullptr) return cached;
    if (F(void*, owner, 0x50) == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140c44fc8));
    void* vars = F(PtrInvoker, owner, 0x58)(owner + 0x40);
    if (vars == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140c44fc8));
    char* o2 = *closure;
    void** holder = static_cast<void**>(sub_140af2030(8));
    void** old = F(void**, o2, 0xa78);
    *holder = vars;
    F(void**, o2, 0xa78) = holder;
    if (old == nullptr) return holder;
    sub_140af1ff0(old, 8);
    return F(void**, *closure, 0xa78);
}

// 0x1403febe0: lambda(const float rect[4], int id).
void BgDrawRect(void* /*closure*/, const float* rect, const std::int32_t* id) {
    float h = rect[3] - rect[1];
    float w = rect[2] - rect[0];
    sub_1405c51a0(*id, rect[0], rect[1], w, h);
}

// 0x1403fec20 / 0x1403fec60: lambda(const std::string& path) -> file exists.
bool BgFileExists(void* /*closure*/, const char* const* path) {
    alignas(16) std::uint64_t st[6] = {0, 0, 0, 0, 0, 0};
    return _stat64i32(*path, st) == 0;
}
bool BgFileExists2(void* /*closure*/, const char* const* path) {
    alignas(16) std::uint64_t st[6] = {0, 0, 0, 0, 0, 0};
    return _stat64i32(*path, st) == 0;
}

// 0x1403feca0: lambda() -> provider render settings (provider+0x140),
// refreshed from App / audio manager.
char* BgRenderSettings(char** closure) {
    char* r = static_cast<char*>(SurfaceProvider(*closure));
    F(std::uint32_t, r, 0x1a8) = F(std::uint32_t, sub_140008d50(), 0x1cc);
    F(std::uint8_t, r, 0x146) = F(std::uint8_t, sub_140008d50(), 0xe570);
    F(std::uint32_t, r, 0x138) = F(std::uint32_t, sub_140008d50(), 0xe598);
    F(std::uint8_t, r, 0x145) = F(std::uint8_t, sub_14030d300(), 0x90);
    return r + 0x140;
}

// 0x1403fed60: lambda() -> const BgParams& (function-local static).
BgParams* BgStaticParams(void* /*closure*/) {
    BgParams* p;
    if (GB_G(volatile std::uint8_t, 0x140def300) == 0) {
        int acquired = sub_140af2500(GB_GP(void, 0x140def300));
        p = GB_G(BgParams*, 0x140d09610);
        if (acquired != 0) {
            InitParams(p, false);
            sub_140001460(&sub_1403f1ca0);
            sub_140af2630(GB_GP(void, 0x140def300));
        }
    } else {
        p = GB_G(BgParams*, 0x140d09610);
    }
    char* app = static_cast<char*>(sub_140008d50());
    p->flag_6 = F(std::uint8_t, app, 0xe570);
    p->flag_5 = F(std::uint8_t, sub_14030d300(), 0x90);
    RawStr tmp;
    sub_14030a6a0(&tmp);
    MoveAssignAndDispose(&p->str_8, &tmp);
    app = static_cast<char*>(sub_140008d50());
    sub_140ad2440(&p->str_28, app + 0x10ec0);
    AssignFunction(&p->fn_48, GB_G(FnManager, 0x140c47518), reinterpret_cast<void*>(&sub_1403fec20));
    return p;
}

// 0x1403ff130: lambda(const DrawArgs& a): draw a background surface.
void BgDrawSurface(char** closure, const char* a) {
    char* owner = *closure;
    F(std::uint64_t, owner, 0xb50) += 1;
    std::uint64_t token = F(std::uint64_t, a, 0x0);
    if ((token >> 32) != 0) ThrowRuntimeError(GB_GP(const char, 0x140c44ff0));
    void* provider = SurfaceProvider(owner);
    char* surf = static_cast<char*>(sub_14035d420(provider, static_cast<std::uint32_t>(token)));
    if (surf == nullptr) ThrowRuntimeError(MsgSurfaceUnavailable());
    char* node = MapFind(*closure + 0xb70, static_cast<std::uint32_t>(token));
    if (node != nullptr) {
        std::int32_t scale = F(std::int32_t, node, 0x24);
        float fs = static_cast<float>(scale);
        if (!(fs == F(float, surf, 0x7c) && fs == F(float, surf, 0x80))) {
            std::int32_t base = F(std::int32_t, surf, 0x24);
            F(float, surf, 0x7c) = fs;
            F(float, surf, 0x80) = fs;
            std::int32_t q = base / scale;
            F(std::int32_t, surf, 0x74) = q;
            F(std::int32_t, surf, 0x78) = q;
        }
    }
    alignas(16) std::uint64_t zero16[2] = {0, 0};
    std::uint64_t v18 = F(std::uint64_t, a, 0x18);
    std::uint64_t v2c = F(std::uint64_t, a, 0x2c);
    std::uint32_t b38 = F(std::uint32_t, a, 0x38) != 0 ? 1u : 0u;
    std::uint32_t b34 = F(std::uint32_t, a, 0x34) != 0 ? 1u : 0u;
    sub_1405e01a0(surf, F(float, a, 0x10), F(float, a, 0x14), F(std::uint32_t, a, 0x8),
                  F(std::uint32_t, a, 0xc), &v18, F(std::uint32_t, a, 0x20),
                  F(std::uint32_t, a, 0x24), F(float, a, 0x28), &v2c, b34, b38, 0, zero16);
}

// 0x1403ff360: lambda(arg) -> result built by sub_1407926c0 from a fresh
// BgParams (hidden struct-return pointer).
void* BgBuildWithParams(void* result, void* /*closure*/, void* arg) {
    BgParams p;
    InitParams(&p, true);
    ParamsGuard guard{&p};
    RawStr tmp;
    sub_14030a6a0(&tmp);
    MoveAssignAndDispose(&p.str_8, &tmp);
    char* app = static_cast<char*>(sub_140008d50());
    sub_140ad2440(&p.str_28, app + 0x10ec0);
    app = static_cast<char*>(sub_140008d50());
    p.flag_6 = F(std::uint8_t, app, 0xe570);
    std::uint8_t snd = F(std::uint8_t, sub_14030d300(), 0x90);
    p.flag_5 = snd;
    AssignFunction(&p.fn_48, GB_G(FnManager, 0x140c47520), reinterpret_cast<void*>(&sub_1403fec60));
    sub_1407926c0(result, arg, &p);
    return result;
}

// 0x1403ff7a0: lambda(const std::string& name) -> extension after the last
// '.', or "" when there is none (hidden struct-return pointer).
RawStr* BgFileExtension(RawStr* result, void* /*closure*/, const RawStr* name) {
    RawStr local;
    CopyConstruct(&local, name);
    StrGuard guard{&local};
    std::uint64_t pos = sub_140a3aed0(&local, '.', ~0ull);
    if (pos == ~0ull) {
        std::uint64_t alloc_slot;
        sub_140075c40(result, GB_GP(const char, 0x140c45033), &alloc_slot);
        return result;
    }
    std::uint64_t start = pos + 1;
    std::uint64_t size = local.len;
    if (size < start) {
        sub_140b99ad0(GB_GP(const char, 0x140c45050), GB_GP(const char, 0x140c45034), start, size);
    }
    std::uint64_t n = size - start;
    const char* src = local.ptr + start;
    char* dst = result->buf;
    result->ptr = dst;
    std::uint64_t cap = n;
    if (n > 15) {
        dst = sub_140ad2550(result, &cap, 0);
        result->ptr = dst;
        result->cap = cap;
        memcpy(dst, src, n);
        n = cap;
        dst = result->ptr;
    } else if (n == 1) {
        result->buf[0] = *src;
    } else if (n != 0) {
        memcpy(dst, src, n);
        n = cap;
        dst = result->ptr;
    }
    dst[n] = 0;
    result->len = n;
    return result;
}

// 0x1403ff990: lambda(uint64_t id, bool flag) -> tile sheet surface call.
std::uint64_t BgTileSheetSetFlag(char** closure, const std::uint64_t* id, const std::uint8_t* flag) {
    std::uint8_t f = *flag;
    std::uint32_t key = static_cast<std::uint32_t>(*id);
    void* provider = SurfaceProvider(*closure);
    char* surf = ProviderSurface(provider, key);
    if (surf == nullptr) ThrowRuntimeError(MsgTileSheetUnavailable());
    return sub_1405d4b90(surf, f);
}

// 0x1403ffa90: lambda(uint32_t id, bool flag) -> surface call.
std::uint64_t BgSurfaceSetFlag(char** closure, const std::uint32_t* id, const std::uint8_t* flag) {
    std::uint8_t f = *flag;
    std::uint32_t key = *id;
    void* provider = SurfaceProvider(*closure);
    char* surf = ProviderSurface(provider, key);
    if (surf == nullptr) ThrowRuntimeError(MsgSurfaceUnavailable());
    return sub_1405d4b90(surf, f);
}

// 0x1403ffb90: lambda(uint64_t id, int scale): set the tile sheet scale and
// remember it in owner's std::map<uint32_t, int> (+0xb68).
std::uint64_t BgTileSheetSetScale(char** closure, const std::uint64_t* id, const std::int32_t* scale) {
    std::int32_t s = *scale;
    std::uint32_t key = static_cast<std::uint32_t>(*id);
    void* provider = SurfaceProvider(*closure);
    char* surf = ProviderSurface(provider, key);
    if (surf == nullptr) ThrowRuntimeError(MsgTileSheetUnavailable());
    std::int32_t base = F(std::int32_t, surf, 0x24);
    std::uint32_t key_slot = key;
    float fs = static_cast<float>(s);
    std::int32_t q = base / s;
    F(float, surf, 0x7c) = fs;
    F(float, surf, 0x80) = fs;
    F(std::int32_t, surf, 0x74) = q;
    F(std::int32_t, surf, 0x78) = q;
    char* owner = *closure;
    char* header = owner + 0xb70;
    char* y = header;
    char* x = F(char*, header, 0x8);
    while (x != nullptr) {
        if (F(std::uint32_t, x, 0x20) < key) {
            x = F(char*, x, 0x18);
        } else {
            y = x;
            x = F(char*, x, 0x10);
        }
    }
    std::uint64_t ret = reinterpret_cast<std::uint64_t>(header);
    if (y == header || key < F(std::uint32_t, y, 0x20)) {
        std::uint32_t* key_ptr = &key_slot;
        y = static_cast<char*>(sub_1403d3d10(owner + 0xb68, y, &key_ptr));
        ret = reinterpret_cast<std::uint64_t>(y);
    }
    F(std::int32_t, y, 0x24) = s;
    return ret;
}

// 0x1403ffd30: lambda() -> sub_1403faf30(owner).
std::uint64_t BgForwardFaf30(void** closure) {
    return sub_1403faf30(*closure);
}

// 0x1403ffd40: lambda() -> AvatarRenderer pet renderer data (+0x24).
char* BgPetRendererData(char** closure) {
    char* r = static_cast<char*>(SurfaceProvider(*closure));
    char* owner_ref = F(char*, r, 0x120);
    if (F(void*, r, 0x128) != F(void*, owner_ref, 0x8)) {
        ThrowRuntimeError(GB_GP(const char, 0x140c450b8));  // "avatar resource metadata owner replaced"
    }
    char* pet = static_cast<char*>(sub_1407cda80(r + 0x20));
    if (F(std::uint8_t, pet, 0x20) == 0) {
        ThrowLogicError(GB_GP(const char, 0x140c450e0));  // "... pet renderer (+8) unavailable"
    }
    return pet + 0x24;
}

// 0x1403ffe30 / 0x1403fff30: (self, const std::string& s, bool b) ->
// sub_1405d57c0(self + 0x10, copy of s, b).
std::uint32_t BgCallWithStringCopy(char* self, const RawStr* s, std::uint8_t b) {
    RawStr local;
    CopyConstruct(&local, s);
    std::uint32_t r;
    {
        StrGuard guard{&local};
        r = sub_1405d57c0(self + 0x10, &local, b);
    }
    return r;
}
std::uint32_t BgCallWithStringCopy2(char* self, const RawStr* s, std::uint8_t b) {
    RawStr local;
    CopyConstruct(&local, s);
    std::uint32_t r;
    {
        StrGuard guard{&local};
        r = sub_1405d57c0(self + 0x10, &local, b);
    }
    return r;
}

// 0x140400030: NativeBackgroundFamilyHost deleting destructor.
void NativeBackgroundFamilyHost_DeletingDtor(char* self) {
    F(void*, self, 0x0) = GB_G(char*, 0x140d08210) + 0x10;
    void* member = F(void*, self, 0x1c8);
    if (member != nullptr) GB_VCALL(void(void*), member, 0x8)(member);
    sub_140408510(F(void*, self, 0x1a0));
    for (int off = 0x170; off >= 0x10; off -= 0x20) {
        FnSlot* fn = reinterpret_cast<FnSlot*>(self + off);
        if (fn->manager != nullptr) fn->manager(fn, fn, 3);
    }
    sub_140af1ff0(self, 0x1d8);
}

// 0x1404001d0: destroy one surface member (id = object | member << 32).
void NativeBackgroundFamilyHost_DestroyMember(char* self, std::uint64_t id) {
    char* family = MapFind(self + 0x198, static_cast<std::uint32_t>(id));
    if (family == nullptr) ThrowLogicError(MsgUnknownObjectId());
    char* inner_header = family + 0xe0;
    std::uint32_t member_key = static_cast<std::uint32_t>(id >> 32);
    char* node = MapFind(inner_header, member_key);
    if (node == nullptr) ThrowLogicError(GB_GP(const char, 0x140c451b8));  // "... destroyed twice"
    char* n = static_cast<char*>(sub_140aec890(node, inner_header));
    void* obj = F(void*, n, 0x28);
    if (obj != nullptr) GB_VCALL(void(void*), obj, 0x8)(obj);
    sub_140af1ff0(n, 0x30);
    F(std::uint64_t, family, 0x100) -= 1;
}

// 0x140400340: copy of the C_ONE_THOUSAND startup owner value (16 bytes).
void* NativeBackgroundFamilyHost_StartupOwner(void* result) {
    if (sub_140392390() == 0) ThrowLogicError(GB_GP(const char, 0x140c451f8));
    const std::uint64_t* src = GB_G(const std::uint64_t*, 0x140d04fb0);
    std::uint64_t lo = src[0];
    std::uint64_t hi = src[1];
    static_cast<std::uint64_t*>(result)[0] = lo;
    static_cast<std::uint64_t*>(result)[1] = hi;
    return result;
}

// 0x1404003b0: NativeBackgroundFamilyHost::UpdateSFXVolume(id, volume).
void NativeBackgroundFamilyHost_UpdateSFXVolume(char* self, std::uint32_t id, float volume) {
    char* family = MapFind(self + 0x198, id);
    if (family == nullptr) ThrowLogicError(MsgUnknownObjectId());
    void* bg = F(void*, family, 0xd0);
    if (bg == nullptr) ThrowLogicError(GB_GP(const char, 0x140c45240));
    sub_140813590(bg, volume);
}

// 0x140400490: NativeBackgroundFamilyHost::OnAudioEnabled(id): audio off.
void NativeBackgroundFamilyHost_OnAudioEnabled(char* self, std::uint32_t id) {
    char* family = MapFind(self + 0x198, id);
    if (family == nullptr) ThrowLogicError(MsgUnknownObjectId());
    char* bg = F(char*, family, 0xd0);
    if (bg == nullptr) ThrowLogicError(GB_GP(const char, 0x140c45298));
    char* sub = F(char*, bg, 0x28);
    if (F(void*, sub, 0x150) != nullptr) {
        std::uint8_t arg = 0;
        F(BoolInvoker, sub, 0x158)(sub + 0x140, &arg);
    }
    char* snd = F(char*, bg, 0x40);
    auto fn = GB_VCALL(void(void*, std::uint8_t), snd, 0x10);
    if (reinterpret_cast<void*>(fn) != reinterpret_cast<void*>(&sub_14080f520)) {
        fn(snd, 0);
        return;
    }
    if (F(std::uint8_t, snd, 0xb4) != 0) {
        F(std::uint32_t, snd, 0xb0) = 0;
        sub_140628ce0(snd + 0x8);
        F(std::uint8_t, snd, 0xb4) = 0;
    }
}

}  // namespace gt::world

GB_HOOK(0x1403fe730, gt::world::BgSurfaceValue74)
GB_HOOK(0x1403fe830, gt::world::BgOwnerPtrAc8)
GB_HOOK(0x1403fe8a0, gt::world::BgSurfaceProvider)
GB_HOOK(0x1403fe910, gt::world::BgSurfaceSetSize)
GB_HOOK(0x1403fea30, gt::world::BgCreateObject)
GB_HOOK(0x1403feb10, gt::world::BgAppVariables)
GB_HOOK(0x1403febe0, gt::world::BgDrawRect)
GB_HOOK(0x1403fec20, gt::world::BgFileExists)
GB_HOOK(0x1403fec60, gt::world::BgFileExists2)
GB_HOOK(0x1403feca0, gt::world::BgRenderSettings)
GB_HOOK(0x1403fed60, gt::world::BgStaticParams)
GB_HOOK(0x1403ff130, gt::world::BgDrawSurface)
GB_HOOK(0x1403ff360, gt::world::BgBuildWithParams)
GB_HOOK(0x1403ff7a0, gt::world::BgFileExtension)
GB_HOOK(0x1403ff990, gt::world::BgTileSheetSetFlag)
GB_HOOK(0x1403ffa90, gt::world::BgSurfaceSetFlag)
GB_HOOK(0x1403ffb90, gt::world::BgTileSheetSetScale)
GB_HOOK(0x1403ffd30, gt::world::BgForwardFaf30)
GB_HOOK(0x1403ffd40, gt::world::BgPetRendererData)
GB_HOOK(0x1403ffe30, gt::world::BgCallWithStringCopy)
GB_HOOK(0x1403fff30, gt::world::BgCallWithStringCopy2)
GB_HOOK(0x140400030, gt::world::NativeBackgroundFamilyHost_DeletingDtor)
GB_HOOK(0x1404001d0, gt::world::NativeBackgroundFamilyHost_DestroyMember)
GB_HOOK(0x140400340, gt::world::NativeBackgroundFamilyHost_StartupOwner)
GB_HOOK(0x1404003b0, gt::world::NativeBackgroundFamilyHost_UpdateSFXVolume)
GB_HOOK(0x140400490, gt::world::NativeBackgroundFamilyHost_OnAudioEnabled)
