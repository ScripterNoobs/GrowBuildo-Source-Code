// Batch gt-0281 (work/batches.json index 280): gt-app functions at
// 0x140403b00..0x14040732d ("world / tiles / rendering").
//
// Continuation of gt::NativeBackgroundFamilyHost (vtable 0x140c44698, see
// NativeBackgroundFamilyHost_gt-0280.cpp) plus WorldRenderer::ForceBackground
// (0x140404e60, name from its own diagnostics) and the std::function
// lambdas it and the SDK glue use.
//
//   host vslot 25  0x140403b00  WorldCamera()->q[0]        (u64)
//   host vslot 30  0x140403b40  WorldCamera()->f[+0x08]     (float)
//   host vslot 31  0x140403b80  WorldCamera()->f[+0x0c]     (float)
//   host vslot 36  0x140403bc0  WorldCamera()->f[+0x20]     (float)
//   host vslot 37  0x140403c00  WorldCamera()->f[+0x24]     (float)
//   host vslot 32  0x140403c40  WorldCamera() rect {x, y, x+w, y+h} (sret)
//   host vslot 26  0x140403ca0  particle image surface -> foreign sheet 0x0b1f0000
//   host vslot 42  0x140403d90  "zoomSave" app variable (float)
//   host vslot  9  0x140403f60  load surface resource (name, raw flag)
//                  0x140404380  same, constprop raw=false ("smart file")
//   host vslot 28  0x140404710  LoopingSound member (+0x34) initialisation
//   host vslot  4  0x140406e00  (re)create Background base of an object
//   0x140404e60  WorldRenderer::ForceBackground(world, a3, id, flag)
//   0x140406590/600/670/6e0  lambda invokers: App()->u32 +0x1e8
//   0x140406750  lambda invoker: App()->float +0x1ec
//   0x1404067c0  lambda invoker -> 0x14000e630(App(), u8, u32, a4)
//   0x140406860  ForceBackground TileExtra field lambda (TileExtra+N)
//   0x140406ba0  TileExtra snapshot lambda (renderer +0xb08)
//   0x140406fc0..0x1404072a0  std::function managers of empty / pointer /
//                small-value lambdas (typeinfo for op 0, functor ptr op 1)
//   0x140407090/0a0/0b0  empty functions (ret)
//   0x1404072d0/300  invokers forwarding to a captured std::function<int(int)>
//
// Translated from the assembly (objdump -M intel of out/base.exe); Hex-Rays
// dropped several arguments (r8 of 0x14080b380 in 0x140406e00, edx of
// 0x140001770 in 0x140404e60) and mis-typed the 0x140406750 return (xmm0).
//
// WorldRenderer layout (opaque, offsets used here):
//   +0x000 std::function camera getter (manager +0x10, invoker +0x18)
//   +0x0a0 std::function world getter (manager +0xb0, invoker +0xb8)
//   +0xac8 a3, +0xad0 world fallback, +0xb08..+0xb30 TileExtra snapshot
//   +0xb98 unique_ptr<Background>, +0xba0 u32 current background id,
//   +0xba4 u64 camera value (two floats, unaligned)
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                              // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                      // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                              // __cxa_allocate_exception
void sub_140af2410(void* e);                                          // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* tinfo, void* dtor);    // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);                        // std::logic_error(const char*)
void sub_140aa5c90(void* e, const void* what);                        // std::logic_error(const string&)
void sub_140aa5e20(void* e);                                          // ~logic_error
void sub_140abd5c0(void* e, const char* what);                        // std::runtime_error(const char*)
void sub_140abd6b0(void* e, const void* what);                        // std::runtime_error(const string&)
void sub_140abd840(void* e);                                          // ~runtime_error
void sub_140aa9330(void* e, const char* what);                        // std::out_of_range(const char*)
void sub_140aa9490(void* e);                                          // ~out_of_range
[[noreturn]] void sub_140b99cb0();                                    // std::__throw_bad_function_call
[[noreturn]] void sub_140b99940(const char* what);                    // std::__throw_logic_error
[[noreturn]] void sub_140b99a30(const char* what);                    // std::__throw_length_error
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);                // std::__throw_out_of_range_fmt
// std::string out-of-line members (GCC __cxx11 ABI)
void sub_140acf650(void* str);                                        // _M_dispose
void sub_140075c40(void* str, const char* s, void* alloc);            // string(const char*, alloc)
void* sub_140ad0ee0(void* str, const char* s);                        // append(const char*)
void sub_140ad27c0(void* dst, void* src);                             // string(string&&)
void* sub_140ad1580(void* str, std::uint64_t pos, const char* s);     // insert(pos, const char*)
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t n1, const char* s,
                    std::uint64_t n2);                                // _M_replace
void* sub_140ad2390(void* str, const char* s, std::uint64_t n);       // _M_append
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // _M_create
void sub_1400883a0(void* str, const char* p, std::uint64_t n);        // string(p, n) (copy)
void sub_140001520(void* out, std::int32_t v);                        // std::to_string(int)
void sub_140001770(void* out, std::uint32_t v);                       // std::to_string(unsigned)
void sub_140b95ff9(void* out, std::uint32_t v);                       // std::to_string(unsigned)
void sub_140077ea0(void* out, void* lhs, void* rhs);                  // operator+(string&&, string&)
// imports
std::uint64_t strlen(const char* s);
void* memcpy(void* dst, const void* src, std::size_t n);

// original code
void* sub_140408070(void* fn, const char* name);    // std::function seam: throws if unbound
void* sub_14081a000(void* fn, const char* name);    // std::function seam (renderer side)
char* sub_140401060(void* host, std::uint64_t id);  // object lookup (by low 32 bits)
char* sub_140401430(void* host, std::uint64_t handle);  // surface member lookup
void sub_140809320(void* bg);                       // ~Background (complete)
void sub_14080b380(void* bg, void* name_span, void* service);  // Background::Background
void* sub_1405cfad0(void* variant_db, void* name);  // VariantDB::GetVar
void sub_140088ca0(void* sig, void* variant);       // variant changed signal
void* sub_1407926c0(void* out, void* name, void* smart_file);  // resolve resource path (sret)
std::uint8_t sub_1405d57c0(void* surface, void* path, std::uint8_t raw);
void sub_140628e10(void* p, void* a, void* b, void* c, void* d, std::int32_t flag);
void sub_14075c3c0(void* out, void* tile);          // TileExtra copy
void sub_1401d0260(void* tile_extra);               // ~TileExtra copy
void sub_1400111d0(void* app);                      // App::App
std::uint64_t sub_14000e630(void* app, std::uint8_t a, std::uint32_t b, void* c);
void sub_14081a130(void* bg_slot, void* fn_table);
void* sub_140815ce0(void* fn_table, std::int32_t n);
char* sub_140814440(void* bg_slot);                 // checked Background* of the slot
void sub_1408c49c0(void* elem, std::uint32_t a, std::uint64_t b);
void sub_14080b310(void* p, std::int32_t a, std::int32_t b, std::uint32_t v);
void sub_14088c5b0(void* p, void* v, void* q);
void sub_14088d870(void* p, std::int32_t v, void* q);
void sub_14088c630(void* p, std::int32_t v, void* q);
int sub_1409d5840(char* buf, std::uint64_t n, const char* fmt, ...);  // snprintf
}

namespace gt::world::fb0281 {
namespace {

#define F(T, p, off) GB_FIELD(T, p, off)

inline bool IsFn(const void* fn, std::uint64_t va) { return fn == GB_GP(const void, va); }

struct Str {
    char* p;
    std::uint64_t len;
    union {
        std::uint64_t cap;
        char buf[16];
    };
};
static_assert(sizeof(Str) == 0x20);

// Disposes through the original out-of-line _M_dispose (normal and unwind).
struct StrAcf {
    Str* s;
    ~StrAcf() { sub_140acf650(s); }
};

// _M_dispose on unwinding only; the normal path frees inline like the binary.
struct StrUnwind {
    Str* s;
    bool armed = true;
    ~StrUnwind() {
        if (armed) sub_140acf650(s);
    }
    void Release() {
        armed = false;
        if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
    }
};

struct ExcGuard {
    void* obj;
    ~ExcGuard() {
        if (obj != nullptr) sub_140af2410(obj);
    }
};

struct NewGuard {
    void* p;
    std::uint64_t size;
    ~NewGuard() {
        if (p != nullptr) sub_140af1ff0(p, size);
    }
};

[[noreturn]] void ThrowLogicError(const char* what) {
    void* e = sub_140af2120(16);
    {
        ExcGuard g{e};
        sub_140aa5ba0(e, what);
        g.obj = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

[[noreturn]] void ThrowRuntimeError(const char* what) {
    void* e = sub_140af2120(16);
    {
        ExcGuard g{e};
        sub_140abd5c0(e, what);
        g.obj = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

[[noreturn]] void ThrowOutOfRange(const char* what) {
    void* e = sub_140af2120(16);
    {
        ExcGuard g{e};
        sub_140aa9330(e, what);
        g.obj = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
}

// "NativeBackgroundFamilyHost: " + "Background base lifetime" + " service unbound"
[[noreturn]] void ThrowServiceUnbound() {
    void* e = sub_140af2120(16);
    {
        ExcGuard g{e};
        char alloc;
        Str s1;
        sub_140075c40(&s1, GB_GP(const char, 0x140c456b5), &alloc);
        StrAcf d1{&s1};
        void* r = sub_140ad0ee0(&s1, GB_GP(const char, 0x140c456d2));
        Str s2;
        sub_140ad27c0(&s2, r);
        StrAcf d2{&s2};
        r = sub_140ad0ee0(&s2, GB_GP(const char, 0x140c456eb));
        Str s3;
        sub_140ad27c0(&s3, r);
        StrAcf d3{&s3};
        sub_140aa5c90(e, &s3);
        g.obj = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// basic_string(const char*) as inlined by GCC.
void StrFromCStr(Str* s, const char* src) {
    s->p = s->buf;
    if (src == nullptr) sub_140b99940(GB_GP(const char, 0x140c45710));
    std::uint64_t n = strlen(src);
    std::uint64_t cap = n;
    if (n > 15) {
        char* d = sub_140ad2550(s, &cap, 0);
        s->p = d;
        s->cap = cap;
        memcpy(d, src, n);
        n = cap;
    } else if (n == 1) {
        s->buf[0] = src[0];
    } else if (n != 0) {
        memcpy(s->buf, src, n);
    }
    s->p[n] = 0;
    s->len = n;
}

// basic_string(basic_string&&) as inlined by GCC.
inline void StrMoveConstruct(Str* dst, Str* src) {
    dst->p = dst->buf;
    if (src->p != src->buf) {
        dst->p = src->p;
        dst->cap = src->cap;
    } else {
        std::uint32_t n = static_cast<std::uint32_t>(src->len + 1) & 0x3f;
        for (std::uint32_t i = 0; i < n; ++i) dst->buf[i] = src->buf[i];
    }
    dst->len = src->len;
    src->p = src->buf;
    src->buf[0] = 0;
    src->len = 0;
}

inline char* Seam(char* fnobj, const char* name) {
    char* fn = static_cast<char*>(sub_140408070(fnobj, name));
    if (F(void*, fn, 0x10) == nullptr) sub_140b99cb0();
    return fn;
}

using PtrInvoker = char* (*)(void*);
using BoolInvoker = std::uint8_t (*)(void*);
using IntInvoker = std::int32_t (*)(void*);
using CtorInvoker = void (*)(void**, void*, void*, std::int32_t*);
using IntArgInvoker = std::uint64_t (*)(void*, std::int32_t*);

// WorldCamera (GetCamera() 0x24fc58) seam at host +0xf0.
inline char* Camera(char* host) {
    char* fn = Seam(host + 0xf0, GB_GP(const char, 0x140c45608));
    return F(PtrInvoker, fn, 0x18)(fn);
}

// ---------------------------------------------------------------------------
// host vslots 25/30/31/36/37/32: WorldCamera accessors
std::uint64_t CameraQ0(char* host) { return F(std::uint64_t, Camera(host), 0x0); }
float CameraF08(char* host) { return F(float, Camera(host), 0x8); }
float CameraF0C(char* host) { return F(float, Camera(host), 0xc); }
float CameraF20(char* host) { return F(float, Camera(host), 0x20); }
float CameraF24(char* host) { return F(float, Camera(host), 0x24); }

struct Rect4f {
    float v[4];
};
Rect4f* CameraRect(Rect4f* out, char* host) {
    char* cam = Camera(host);
    float x = F(float, cam, 0x0);
    float y = F(float, cam, 0x4);
    float w = F(float, cam, 0x18);
    float h = F(float, cam, 0x1c);
    out->v[0] = x;
    out->v[1] = y;
    out->v[2] = w + x;
    out->v[3] = h + y;
    return out;
}

// host vslot 26: wrap the ParticleSystem image surface as the foreign sheet.
std::uint64_t ParticleSheet(char* host) {
    char* fn = Seam(host + 0x110, GB_GP(const char, 0x140c45630));
    char* img = F(PtrInvoker, fn, 0x18)(fn);
    if (img == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140c45670));
    if (F(char*, host, 0x1d0) != img) {
        void* vt = GB_G(void*, 0x140c47538);
        void* q1 = GB_GP(void, 0x140c46e20);
        void** obj = static_cast<void**>(sub_140af2030(0x18));
        void* old = F(void*, host, 0x1c8);
        obj[2] = img;
        F(void*, host, 0x1c8) = obj;
        obj[0] = vt;
        obj[1] = q1;
        if (old != nullptr) GB_VCALL(void(void*), old, 0x8)(old);
        F(char*, host, 0x1d0) = img;
    }
    return 0xb1f0000;
}

// host vslot 42: app variable "zoomSave" as float.
float ZoomSave(char* host) {
    char* svc = F(char*, host, 0x8);
    if (svc == nullptr) ThrowServiceUnbound();
    char* fn = Seam(svc + 0x40, GB_GP(const char, 0x140c456fc));
    void** app_vars = reinterpret_cast<void**>(F(PtrInvoker, fn, 0x18)(fn));
    char* var;
    {
        Str name;
        name.p = name.buf;
        name.cap = 0x657661536d6f6f7aull;  // "zoomSave"
        name.buf[8] = 0;
        name.len = 8;
        StrUnwind g{&name};
        var = static_cast<char*>(sub_1405cfad0(*app_vars, &name));
        g.Release();
    }
    if (F(std::int32_t, var, 0x0) == 0) {
        char* sig = F(char*, var, 0x40);
        F(std::int32_t, var, 0x0) = 1;
        F(std::int32_t, var, 0x10) = 0;
        if (sig == nullptr) return 0.0f;
        sub_140088ca0(F(void*, sig, 0x8), var);
    }
    return F(float, var, 0x10);
}

// Shared body of 0x140403f60 / 0x140404380 after the path string is built.
std::uint64_t LoadSurfaceTail(char* host, std::uint64_t handle, const char* name, std::uint8_t raw,
                              Str* path, StrUnwind* gpath) {
    char* surf = sub_140401430(host, handle);
    void* vfn = reinterpret_cast<void*>(GB_VCALL(std::uint8_t(void*, void*, std::uint8_t), surf, 0x18));
    std::uint8_t ok;
    {
        Str copy;
        copy.p = copy.buf;
        sub_1400883a0(&copy, path->p, path->len);
        StrUnwind gc{&copy};
        if (IsFn(vfn, 0x1403ffe30) || IsFn(vfn, 0x1403fff30)) {
            Str copy2;
            copy2.p = copy2.buf;
            sub_1400883a0(&copy2, copy.p, copy.len);
            StrUnwind gc2{&copy2};
            ok = sub_1405d57c0(surf + 0x10, &copy2, raw);
            gc2.Release();
        } else {
            ok = reinterpret_cast<std::uint8_t (*)(void*, void*, std::uint8_t)>(vfn)(surf, &copy, raw);
        }
        gc.Release();
    }
    if (ok == 0) {
        void* e = sub_140af2120(16);
        {
            ExcGuard g{e};
            char alloc;
            Str s1;
            sub_140075c40(&s1, GB_GP(const char, 0x140c45750), &alloc);
            StrAcf d1{&s1};
            void* r = sub_140ad0ee0(&s1, name);
            Str s2;
            sub_140ad27c0(&s2, r);
            StrAcf d2{&s2};
            sub_140abd6b0(e, &s2);
            g.obj = nullptr;
        }
        sub_140af2760(e, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
    }
    gpath->Release();
    return 1;
}

// "smart file" resolution of the resource name into `path`.
void SmartFilePath(char* host, const char* name, Str* path) {
    char* fn = Seam(host + 0x10, GB_GP(const char, 0x140c45742));
    void* smart = F(PtrInvoker, fn, 0x18)(fn);
    Str tmp;
    StrFromCStr(&tmp, name);
    StrUnwind gt{&tmp};
    sub_1407926c0(path, &tmp, smart);
    gt.Release();
}

// host vslot 9: load the resource `name` into surface member `handle`;
// `raw` skips the smart-file path resolution.
std::uint64_t LoadSurfaceResource(char* host, std::uint64_t handle, const char* name, std::uint8_t raw) {
    Str path;
    if (raw != 0) {
        StrFromCStr(&path, name);
    } else {
        SmartFilePath(host, name, &path);
    }
    StrUnwind gp{&path};
    return LoadSurfaceTail(host, handle, name, raw, &path, &gp);
}

// 0x140404380: constprop of the above with raw = false.
std::uint64_t LoadSurfaceResourceFile(char* host, std::uint64_t handle, const char* name) {
    Str path;
    SmartFilePath(host, name, &path);
    StrUnwind gp{&path};
    return LoadSurfaceTail(host, handle, name, 0, &path, &gp);
}

// host vslot 28: LoopingSound member (Background+0x34) set-up.
void LoopingSoundInit(char* host, std::uint64_t handle, const char* a3, const char* a4, const char* a5,
                      const char* a6, std::uint8_t flag) {
    if (static_cast<std::uint32_t>(handle >> 32) != 0x34) ThrowLogicError(GB_GP(const char, 0x140c45780));
    char* obj = sub_140401060(host, handle);
    char* bg = F(char*, obj, 0xa8);
    if (bg == nullptr) ThrowLogicError(GB_GP(const char, 0x140c457c8));
    char* sound = F(char*, bg, 0x40);
    void* vfn = reinterpret_cast<void*>(GB_VCALL(void(void*), sound, 0x20));
    char* fn = Seam(host + 0x10, GB_GP(const char, 0x140c45742));
    void* smart = F(PtrInvoker, fn, 0x18)(fn);

    Str s60;
    StrFromCStr(&s60, a6);
    StrUnwind g60{&s60};
    Str s40;
    sub_1407926c0(&s40, &s60, smart);
    StrUnwind g40{&s40};
    Str s80;
    StrFromCStr(&s80, a5);
    StrUnwind g80{&s80};
    Str sa0;
    StrFromCStr(&sa0, a4);
    StrUnwind ga0{&sa0};
    Str sc0;
    StrFromCStr(&sc0, a3);
    StrUnwind gc0{&sc0};
    if (IsFn(vfn, 0x140813a60)) {
        Str c140;
        c140.p = c140.buf;
        sub_1400883a0(&c140, s40.p, s40.len);
        StrUnwind g140{&c140};
        Str c120;
        c120.p = c120.buf;
        sub_1400883a0(&c120, s80.p, s80.len);
        StrUnwind g120{&c120};
        Str c100;
        c100.p = c100.buf;
        sub_1400883a0(&c100, sa0.p, sa0.len);
        StrUnwind g100{&c100};
        Str ce0;
        ce0.p = ce0.buf;
        sub_1400883a0(&ce0, sc0.p, sc0.len);
        StrUnwind ge0{&ce0};
        sub_140628e10(sound + 8, &ce0, &c100, &c120, &c140, flag);
        ge0.Release();
        g100.Release();
        g120.Release();
        g140.Release();
    } else {
        reinterpret_cast<void (*)(void*, void*, void*, void*, void*, std::int32_t)>(vfn)(sound, &sc0, &sa0,
                                                                                        &s80, &s40, flag);
    }
    gc0.Release();
    ga0.Release();
    g80.Release();
    g40.Release();
    g60.Release();
}

// ---------------------------------------------------------------------------
// WorldRenderer::ForceBackground

struct RawFn {
    std::uint64_t st[2];
    void* manager;
    void* invoker;
};
static_assert(sizeof(RawFn) == 0x20);

using FnManager = std::uint64_t (*)(void*, void*, std::int32_t);
using StrInvoker = void (*)(void*, void*);

struct alignas(16) FnTable {
    RawFn f[5];
    RawFn trace;
};

inline std::uint64_t DestroyFn(RawFn* f, std::uint64_t rax) {
    if (f->manager != nullptr) return reinterpret_cast<FnManager>(f->manager)(f, f, 3);
    return rax;
}

inline std::uint64_t DestroyTable(FnTable* t) {
    std::uint64_t rax = 0;
    rax = DestroyFn(&t->trace, rax);
    rax = DestroyFn(&t->f[4], rax);
    rax = DestroyFn(&t->f[3], rax);
    rax = DestroyFn(&t->f[2], rax);
    rax = DestroyFn(&t->f[1], rax);
    rax = DestroyFn(&t->f[0], rax);
    return rax;
}

struct FnTableGuard {
    FnTable* t;
    bool armed = true;
    ~FnTableGuard() {
        if (armed) DestroyTable(t);
    }
};

inline void Trace(RawFn* trace, Str* msg) {
    if (trace->manager != nullptr) reinterpret_cast<StrInvoker>(trace->invoker)(trace, msg);
}

// string(lit); trace(msg); _M_dispose
void TraceMsg(RawFn* trace, const char* lit) {
    char alloc;
    Str s;
    sub_140075c40(&s, lit, &alloc);
    StrAcf d{&s};
    Trace(trace, &s);
}

inline char* RendererSeam(RawFn* f, const char* name) {
    char* fn = static_cast<char*>(sub_14081a000(f, name));
    if (F(void*, fn, 0x10) == nullptr) sub_140b99cb0();
    return fn;
}

// Inlined 0x1408102c0 (SetColor): colour floats at +0x80/+0x84/+0x88, then
// re-apply to every 0x30-byte element of the vector at +0x1a8.
void ColorReapply(char* bg) {
    char* b = F(char*, bg, 0x1a8);
    if (b == F(char*, bg, 0x1b0)) return;
    std::uint64_t i = 0;
    do {
        sub_1408c49c0(b + i * 0x30, F(std::uint32_t, bg, 0x350), F(std::uint64_t, bg, 0x348));
        b = F(char*, bg, 0x1a8);
        ++i;
    } while (i < static_cast<std::uint64_t>((F(char*, bg, 0x1b0) - b) >> 4) * 0xaaaaaaaaaaaaaaabull);
}

using ColorFn = void (*)(void*, std::int32_t, std::int32_t, std::int32_t);
using ByteFn = void (*)(void*, std::int32_t, std::int32_t);

void SetColor(char* slot, std::int32_t r, std::int32_t g, std::int32_t b, std::uint64_t rg_bits,
              std::uint32_t b_bits) {
    char* bg = sub_140814440(slot);
    ColorFn fn = GB_VCALL(void(void*, std::int32_t, std::int32_t, std::int32_t), bg, 0x78);
    if (IsFn(reinterpret_cast<void*>(fn), 0x1408102c0)) {
        F(std::uint64_t, bg, 0x80) = rg_bits;
        F(std::uint32_t, bg, 0x88) = b_bits;
        ColorReapply(bg);
    } else {
        fn(bg, r, g, b);
    }
}

// vslot 9 (+0x48) byte setter; 0x140810260 stores byte[off+0x10], 0x140810290
// is the std::array<,0xa4>::at variant that throws for these offsets.
void SetByte(char* slot, std::int32_t off, bool via_refptr) {
    char* bg = sub_140814440(slot);
    ByteFn fn = GB_VCALL(void(void*, std::int32_t, std::int32_t), bg, 0x48);
    void* p = reinterpret_cast<void*>(fn);
    bool direct = via_refptr ? (p == GB_G(void*, 0x140d04de0)) : IsFn(p, 0x140810260);
    if (direct) {
        F(std::uint8_t, bg, off + 0x10) = 1;
    } else if (IsFn(p, 0x140810290)) {
        sub_140b99ad0(GB_GP(const char, 0x140c459a0), static_cast<std::uint64_t>(off),
                      static_cast<std::uint64_t>(0xa4));
    } else {
        fn(bg, off, 1);
    }
}

void SetupFromTile(FnTable* t, char* slot, std::int32_t n, const char* lit) {
    void* p = sub_140815ce0(&t->f[0], n);
    char* bg = sub_140814440(slot);
    GB_VCALL(void(void*, void*), bg, 0x80)(bg, p);
    TraceMsg(&t->trace, lit);
}

void RefreshScale(char* slot) {
    char* bg = sub_140814440(slot);
    auto fn = GB_VCALL(void(void*, std::int32_t, std::uint32_t), bg, 0x50);
    void* p = reinterpret_cast<void*>(fn);
    if (IsFn(p, 0x140815870)) {
        F(std::uint32_t, F(char*, bg, 0x8), 0x18) = 0x3f800000;
    } else if (IsFn(p, 0x14080fc00) || IsFn(p, 0x14080fce0)) {
        F(std::uint32_t, bg, 0x20) = 0x3f800000;
    } else {
        fn(bg, 0x10, 0x3f800000);
    }
}

std::int64_t ForceBackground(char* r, void* world, void* a3, std::uint32_t id, std::uint8_t flag) {
    if (a3 != nullptr) F(void*, r, 0xac8) = a3;
    F(void*, r, 0xad0) = world;
    if (F(void*, r, 0x10) == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140c44e8d));
    char* cam = F(PtrInvoker, r, 0x18)(r);
    F(std::uint64_t, r, 0xba4) = F(std::uint64_t, cam, 0x8);

    FnTable t;
    t.f[0] = RawFn{{flag, 0}, GB_G(void*, 0x140c47540), GB_GP(void, 0x1403fce40)};
    t.f[1] = RawFn{{reinterpret_cast<std::uint64_t>(world), 0}, GB_G(void*, 0x140c47548),
                   GB_GP(void, 0x1403fce20)};
    t.f[2] = RawFn{{reinterpret_cast<std::uint64_t>(r), reinterpret_cast<std::uint64_t>(world)},
                   GB_G(void*, 0x140c47550), GB_GP(void, 0x1403fde60)};
    t.f[3] = RawFn{{reinterpret_cast<std::uint64_t>(r), 0}, GB_G(void*, 0x140c47558), GB_GP(void, 0x140406860)};
    t.f[4] = RawFn{{reinterpret_cast<std::uint64_t>(r), 0}, GB_G(void*, 0x140c47560), GB_GP(void, 0x1403fdfe0)};
    t.trace = RawFn{{0, 0}, nullptr, nullptr};
    FnTableGuard tg{&t};

    // trace("ForceBackground(" + to_string(id) + ")")
    {
        Str s0;
        sub_140001520(&s0, static_cast<std::int32_t>(id));
        StrUnwind g0{&s0};
        Str* r1 = static_cast<Str*>(sub_140acf670(&s0, 0, 0, GB_GP(const char, 0x140c4581c), 0x10));
        Str s1;
        StrMoveConstruct(&s1, r1);
        StrUnwind g1{&s1};
        if (s1.len == 0x7ffffffffffffffeull) sub_140b99a30(GB_GP(const char, 0x140c4582d));
        Str* r2 = static_cast<Str*>(sub_140ad2390(&s1, GB_GP(const char, 0x140c45842), 1));
        Str s2;
        StrMoveConstruct(&s2, r2);
        StrUnwind g2{&s2};
        Trace(&t.trace, &s2);
        g2.Release();
        g1.Release();
        g0.Release();
    }

    char* slot = r + 0xb98;
    if (id == F(std::uint32_t, r, 0xba0)) {
        if (id == 0x1c) {
            TraceMsg(&t.trace, GB_GP(const char, 0x140c45844));
            sub_14081a130(slot, &t.f[0]);
        } else if (id == 0x1d) {
            TraceMsg(&t.trace, GB_GP(const char, 0x140c4584f));
            SetupFromTile(&t, slot, 0xef8, GB_GP(const char, 0x140c45860));
        } else if (id == 0x22) {
            TraceMsg(&t.trace, GB_GP(const char, 0x140c45884));
            SetupFromTile(&t, slot, 0x1388, GB_GP(const char, 0x140c45890));
        } else {
            tg.armed = false;
            return static_cast<std::int64_t>(DestroyTable(&t));
        }
        RefreshScale(slot);
        tg.armed = false;
        return static_cast<std::int64_t>(DestroyTable(&t));
    }

    {
        char* fn = RendererSeam(&t.f[0], GB_GP(const char, 0x140c458b1));
        std::uint8_t locked = F(BoolInvoker, fn, 0x18)(fn);
        if (locked != 0) {
            TraceMsg(&t.trace, GB_GP(const char, 0x140c458c4));
            tg.armed = false;
            return static_cast<std::int64_t>(DestroyTable(&t));
        }
    }

    F(std::uint32_t, r, 0xba0) = id;
    if (F(void*, slot, 0x0) != nullptr) {
        TraceMsg(&t.trace, GB_GP(const char, 0x140c458d0));
        void* old = F(void*, slot, 0x0);
        F(void*, slot, 0x0) = nullptr;
        if (old != nullptr) GB_VCALL(void(void*), old, 0x8)(old);
    }

    std::uint32_t idx = id - 1;
    char* entry;
    std::uint32_t size;
    if (idx <= 0x22) {
        entry = GB_GP(char, 0x140b9b2e0) + (static_cast<std::uint64_t>(idx) << 5);
        size = F(std::uint32_t, entry, 0x14);
    } else {
        entry = GB_GP(char, 0x140c47300);
        size = 0xd8;
    }
    {
        Str a;
        sub_140001770(&a, size);
        StrAcf da{&a};
        void* q = sub_140ad1580(&a, 0, GB_GP(const char, 0x140c458f1));
        Str c;
        sub_140ad27c0(&c, q);
        StrAcf dc{&c};
        q = sub_140ad0ee0(&c, GB_GP(const char, 0x140c45842));
        Str e;
        sub_140ad27c0(&e, q);
        StrAcf de{&e};
        Trace(&t.trace, &e);
    }

    std::int32_t weather;
    std::uint8_t kind = F(std::uint8_t, entry, 0x18);
    if (kind == 1) {
        char* fn = RendererSeam(&t.f[1], GB_GP(const char, 0x140c458ff));
        weather = F(IntInvoker, fn, 0x18)(fn);
        TraceMsg(&t.trace, GB_GP(const char, 0x140c458ff));
    } else {
        weather = (kind == 2) ? 0x1e : 0;
    }

    {
        char hex[16];
        sub_1409d5840(hex, 0x10, GB_GP(const char, 0x140c4591b), F(std::uint32_t, entry, 0x10));
        char alloc;
        Str c;
        sub_140075c40(&c, hex, &alloc);
        StrAcf dc{&c};
        const char* name = F(const char*, entry, 0x8);
        Str s40;
        sub_140075c40(&s40, name, &alloc);
        StrAcf d40{&s40};
        void* q = sub_140ad0ee0(&s40, GB_GP(const char, 0x140c45920));
        Str s60;
        sub_140ad27c0(&s60, q);
        StrAcf d60{&s60};
        q = sub_140ad0ee0(&s60, name);
        Str s80;
        sub_140ad27c0(&s80, q);
        StrAcf d80{&s80};
        q = sub_140ad0ee0(&s80, GB_GP(const char, 0x140c45923));
        Str sa0;
        sub_140ad27c0(&sa0, q);
        StrAcf da0{&sa0};
        Str e;
        sub_140077ea0(&e, &sa0, &c);
        StrAcf de{&e};
        Trace(&t.trace, &e);
    }

    {
        char* fn = static_cast<char*>(sub_14081a000(&t.f[4], GB_GP(const char, 0x140c45925)));
        std::int32_t warg = weather;
        if (F(void*, fn, 0x10) == nullptr) sub_140b99cb0();
        void* out;
        F(CtorInvoker, fn, 0x18)(&out, fn, entry, &warg);
        void* nw = out;
        void* old = F(void*, slot, 0x0);
        out = nullptr;
        F(void*, slot, 0x0) = nw;
        if (old != nullptr) {
            GB_VCALL(void(void*), old, 0x8)(old);
            if (out != nullptr) GB_VCALL(void(void*), out, 0x8)(out);
            nw = F(void*, slot, 0x0);
        }
        if (nw == nullptr) ThrowLogicError(GB_GP(const char, 0x140c45940));
    }

    switch (id) {
        case 0x15: {
            char* bg = sub_140814440(slot);
            ByteFn fn = GB_VCALL(void(void*, std::int32_t, std::int32_t), bg, 0x48);
            if (IsFn(reinterpret_cast<void*>(fn), 0x140810260) || IsFn(reinterpret_cast<void*>(fn), 0x140810290)) {
                F(std::uint8_t, bg, 0x80) = 1;
            } else {
                fn(bg, 0x70, 1);
            }
            TraceMsg(&t.trace, GB_GP(const char, 0x140c45965));
            break;
        }
        case 0x18:
            TraceMsg(&t.trace, GB_GP(const char, 0x140c45972));
            SetColor(slot, 0xff, 0, 0xff, 0x3f800000ull, 0x3f800000u);
            break;
        case 0x19:
            TraceMsg(&t.trace, GB_GP(const char, 0x140c45986));
            SetColor(slot, 0xff, 0x80, 0x40, 0x3f0080813f800000ull, 0x3e808081u);
            SetByte(slot, 0xdc, false);
            TraceMsg(&t.trace, GB_GP(const char, 0x140c459d4));
            break;
        case 0x1a:
            TraceMsg(&t.trace, GB_GP(const char, 0x140c459e1));
            SetColor(slot, 0x40, 0xff, 0x40, 0x3f8000003e808081ull, 0x3e808081u);
            break;
        case 0x1b:
            TraceMsg(&t.trace, GB_GP(const char, 0x140c459f5));
            SetColor(slot, 0, 0xff, 0xff, 0x3f80000000000000ull, 0x3f800000u);
            break;
        case 0x1c:
            sub_14081a130(slot, &t.f[0]);
            break;
        case 0x1d:
            SetupFromTile(&t, slot, 0xef8, GB_GP(const char, 0x140c45860));
            break;
        case 0x1f:
            SetByte(slot, 0xdd, true);
            TraceMsg(&t.trace, GB_GP(const char, 0x140c45a09));
            TraceMsg(&t.trace, GB_GP(const char, 0x140c459e1));
            SetColor(slot, 0x40, 0xff, 0x40, 0x3f8000003e808081ull, 0x3e808081u);
            SetByte(slot, 0xdc, true);
            TraceMsg(&t.trace, GB_GP(const char, 0x140c459d4));
            break;
        case 0x22:
            SetupFromTile(&t, slot, 0x1388, GB_GP(const char, 0x140c45890));
            break;
        default:
            break;
    }

    // SetScale(vtable+0x18)
    TraceMsg(&t.trace, GB_GP(const char, 0x140c45a16));
    {
        char* bg = sub_140814440(slot);
        auto fn = GB_VCALL(void(void*, void*), bg, 0x20);
        void* p = reinterpret_cast<void*>(fn);
        if (IsFn(p, 0x14080f1c0)) {
            char* o = F(char*, bg, 0x8);
            std::uint64_t v = F(std::uint64_t, r, 0xba4);
            GB_VCALL(void(void*, void*), o, 0x30)(o, &v);
        } else if (IsFn(p, 0x14080fbe0)) {
            if (F(std::uint8_t, bg, 0x1d) != 0) {
                sub_14080b310(bg + 0x10, 0x184, 0x1c, F(std::uint32_t, r, 0xba4));
                sub_14080b310(bg + 0x10, 0x184, 0x20, F(std::uint32_t, r, 0xba4));
            }
        } else if (IsFn(p, 0x14080f8b0)) {
            sub_14088c5b0(bg + 0x10, r + 0xba4, bg + 0xe0);
        } else {
            fn(bg, r + 0xba4);
        }
    }

    // Init(1)(vtable+0xc)
    TraceMsg(&t.trace, GB_GP(const char, 0x140c45a2c));
    {
        char* bg = sub_140814440(slot);
        auto fn = GB_VCALL(void(void*, std::int32_t), bg, 0x18);
        void* p = reinterpret_cast<void*>(fn);
        if (IsFn(p, 0x14080f1b0)) {
            char* o = F(char*, bg, 0x8);
            GB_VCALL(void(void*, std::int32_t), o, 0x10)(o, 1);
        } else if (IsFn(p, 0x14080ff80)) {
            sub_14088d870(bg + 0x10, 1, bg + 0x348);
        } else if (IsFn(p, 0x140810380)) {
            sub_14088c630(bg + 0x10, 1, bg + 0xe0);
        } else {
            fn(bg, 1);
        }
    }
    tg.armed = false;
    return static_cast<std::int64_t>(DestroyTable(&t));
}

// ---------------------------------------------------------------------------
// App singleton lambdas

inline char* App() {
    char* app = static_cast<char*>(*GB_G(void**, 0x140d04b70));
    if (app == nullptr) {
        app = static_cast<char*>(sub_140af2030(0x115f0));
        {
            NewGuard g{app, 0x115f0};
            sub_1400111d0(app);
            g.p = nullptr;
        }
        *GB_G(void**, 0x140d04b70) = app;
    }
    return app;
}

std::uint32_t AppU32_1e8_a(void*) { return F(std::uint32_t, App(), 0x1e8); }
std::uint32_t AppU32_1e8_b(void*) { return F(std::uint32_t, App(), 0x1e8); }
std::uint32_t AppU32_1e8_c(void*) { return F(std::uint32_t, App(), 0x1e8); }
std::uint32_t AppU32_1e8_d(void*) { return F(std::uint32_t, App(), 0x1e8); }
float AppF32_1ec(void*) { return F(float, App(), 0x1ec); }

std::uint64_t AppCall_14000e630(void*, const std::uint8_t* a, const std::uint32_t* b, void* c) {
    char* app = static_cast<char*>(*GB_G(void**, 0x140d04b70));
    std::uint32_t vb = *b;
    std::uint8_t va = *a;
    if (app == nullptr) app = App();
    return sub_14000e630(app, va, vb, c);
}

// ---------------------------------------------------------------------------
// TileExtra lambdas (capture: WorldRenderer*)

struct alignas(16) TileExtraCopy {
    unsigned char bytes[0xd0];
};

struct TileExtraGuard {
    TileExtraCopy* t;
    bool armed = true;
    ~TileExtraGuard() {
        if (armed) sub_1401d0260(t);
    }
};

// Inline ~TileExtra copy (normal path): vector +0x70, strings +0x50/+0x30/+0x10.
void TileExtraRelease(TileExtraCopy* t) {
    unsigned char* b = t->bytes;
    char* v = F(char*, b, 0x70);
    if (v != nullptr) sub_140af1ff0(v, static_cast<std::uint64_t>(F(char*, b, 0x80) - v));
    static constexpr int kStr[3] = {0x50, 0x30, 0x10};
    for (int off : kStr) {
        char* p = F(char*, b, off);
        if (p != reinterpret_cast<char*>(b + off + 0x10)) sub_140af1ff0(p, F(std::uint64_t, b, off + 0x10) + 1);
    }
}

// World of the renderer: +0xa0 std::function, fallback +0xad0; returns the tile.
char* TileForToken(char* r, std::uint32_t token) {
    char* world = nullptr;
    if (F(void*, r, 0xb0) != nullptr) world = F(PtrInvoker, r, 0xb8)(r + 0xa0);
    if (world == nullptr) {
        world = F(char*, r, 0xad0);
        if (world == nullptr) ThrowRuntimeError(GB_GP(const char, 0x140c44f57));
    }
    std::uint64_t i = static_cast<std::uint64_t>(token) - 1;
    if (token == 0) ThrowOutOfRange(GB_GP(const char, 0x140c45a78));
    char* begin = F(char*, world, 0x68);
    std::uint64_t count =
        static_cast<std::uint64_t>((F(char*, world, 0x70) - begin) >> 3) * 0xef7bdef7bdef7bdfull;
    if (i >= count) ThrowOutOfRange(GB_GP(const char, 0x140c45a78));
    char* tile = begin + i * 0xf8;
    if (F(std::uint8_t, tile, 0xa0) == 0) ThrowLogicError(GB_GP(const char, 0x140c45ab0));
    return tile;
}

std::uint32_t TileExtraField(char** cl, const std::uint32_t* token, const std::uint32_t* field) {
    char* r = *cl;
    std::uint32_t fld = *field;
    std::uint32_t tok = *token;
    char* tile = TileForToken(r, tok);
    TileExtraCopy te;
    sub_14075c3c0(&te, tile);
    TileExtraGuard gte{&te};
    std::uint32_t v;
    switch (fld) {
        case 8: v = F(std::uint32_t, te.bytes, 0xc); break;
        case 24: v = F(std::uint32_t, te.bytes, 0x88); break;
        case 28: v = F(std::uint32_t, te.bytes, 0x8c); break;
        case 36: v = F(std::uint32_t, te.bytes, 0x90); break;
        default: {
            void* e = sub_140af2120(16);
            {
                ExcGuard g{e};
                Str s1;
                sub_140b95ff9(&s1, fld);
                StrAcf d1{&s1};
                void* q = sub_140ad1580(&s1, 0, GB_GP(const char, 0x140c45af0));
                Str s2;
                sub_140ad27c0(&s2, q);
                StrAcf d2{&s2};
                q = sub_140ad0ee0(&s2, GB_GP(const char, 0x140c45b20));
                Str s3;
                sub_140ad27c0(&s3, q);
                StrAcf d3{&s3};
                sub_140aa5c90(e, &s3);
                g.obj = nullptr;
            }
            sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
        }
    }
    gte.armed = false;
    TileExtraRelease(&te);
    return v;
}

char* TileExtraSnapshot(char** cl, const std::uint32_t* token) {
    char* r = *cl;
    std::uint32_t tok = *token;
    char* tile = TileForToken(r, tok);
    TileExtraCopy te;
    sub_14075c3c0(&te, tile);
    TileExtraGuard gte{&te};
    char* dst = *cl;
    alignas(16) unsigned char snap[0x28] = {};
    F(std::uint16_t, snap, 0x4) = F(std::uint16_t, te.bytes, 0x8);
    F(std::uint32_t, snap, 0x8) = F(std::uint32_t, te.bytes, 0xc);
    F(std::uint64_t, snap, 0x18) = F(std::uint64_t, te.bytes, 0x88);
    F(std::uint8_t, snap, 0x20) = F(std::uint8_t, te.bytes, 0x94);
    F(std::uint32_t, snap, 0x24) = F(std::uint32_t, te.bytes, 0x90);
    F(std::uint64_t, dst, 0xb08) = F(std::uint64_t, snap, 0x0);
    F(std::uint64_t, dst, 0xb10) = F(std::uint64_t, snap, 0x8);
    F(std::uint64_t, dst, 0xb18) = F(std::uint64_t, snap, 0x10);
    F(std::uint64_t, dst, 0xb20) = F(std::uint64_t, snap, 0x18);
    F(std::uint64_t, dst, 0xb28) = F(std::uint64_t, snap, 0x20);
    gte.armed = false;
    TileExtraRelease(&te);
    return *cl + 0xb08;
}

// ---------------------------------------------------------------------------
// host vslot 4: (re)create the Background base of object `id`.
void RecreateBackground(char* host, std::uint64_t id) {
    char* obj = sub_140401060(host, id);
    void* bg = sub_140af2030(0x48);
    {
        NewGuard g{bg, 0x48};
        void* svc = F(void*, host, 0x8);
        if (svc == nullptr) ThrowServiceUnbound();
        struct {
            char* p;
            std::uint64_t n;
        } name{obj + 0x24, 0x80};
        sub_14080b380(bg, &name, svc);
        g.p = nullptr;
    }
    void* old = F(void*, obj, 0xa8);
    F(void*, obj, 0xa8) = bg;
    if (old != nullptr) {
        void* fn = reinterpret_cast<void*>(GB_VCALL(void(void*), old, 0x8));
        if (IsFn(fn, 0x140809420)) {
            sub_140809320(old);
            sub_140af1ff0(old, 0x48);
        } else {
            GB_VCALL(void(void*), old, 0x8)(old);
        }
    }
}

// ---------------------------------------------------------------------------
// std::function managers (op 0: typeinfo, op 1: functor pointer, op 2: clone)
template <std::uint64_t TI>
std::uint64_t ManagerLocal(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, TI);
    } else if (op == 1) {
        *dest = src;
    }
    return 0;
}

std::uint64_t Manager_140406fc0(void** d, void* s, std::int32_t op) { return ManagerLocal<0x140c49648>(d, s, op); }
std::uint64_t Manager_140406ff0(void** d, void* s, std::int32_t op) { return ManagerLocal<0x140c49638>(d, s, op); }
std::uint64_t Manager_140407020(void** d, void* s, std::int32_t op) { return ManagerLocal<0x140c49628>(d, s, op); }
std::uint64_t Manager_140407100(void** d, void* s, std::int32_t op) { return ManagerLocal<0x140c495c8>(d, s, op); }
std::uint64_t Manager_140407130(void** d, void* s, std::int32_t op) { return ManagerLocal<0x140c495d8>(d, s, op); }
std::uint64_t Manager_140407160(void** d, void* s, std::int32_t op) { return ManagerLocal<0x140c495e8>(d, s, op); }
std::uint64_t Manager_140407190(void** d, void* s, std::int32_t op) { return ManagerLocal<0x140c495f8>(d, s, op); }
std::uint64_t Manager_1404071c0(void** d, void* s, std::int32_t op) { return ManagerLocal<0x140c49608>(d, s, op); }
std::uint64_t Manager_140407270(void** d, void* s, std::int32_t op) { return ManagerLocal<0x140c49568>(d, s, op); }
std::uint64_t Manager_1404072a0(void** d, void* s, std::int32_t op) { return ManagerLocal<0x140c49558>(d, s, op); }

// 4-byte stored functor
std::uint64_t Manager_140407050(void** dest, std::uint32_t* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c49658);
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        F(std::uint32_t, dest, 0) = *src;
    }
    return 0;
}

// 8-byte stored functors
template <std::uint64_t TI>
std::uint64_t ManagerQ(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, TI);
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}
std::uint64_t Manager_1404070c0(void** d, void** s, std::int32_t op) { return ManagerQ<0x140c49618>(d, s, op); }
std::uint64_t Manager_1404071f0(void** d, void** s, std::int32_t op) { return ManagerQ<0x140c495b8>(d, s, op); }

// 16-byte stored functor
std::uint64_t Manager_140407230(void** dest, std::uint64_t* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c495a8);
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::uint64_t lo = src[0];
        std::uint64_t hi = src[1];
        F(std::uint64_t, dest, 0) = lo;
        F(std::uint64_t, dest, 8) = hi;
    }
    return 0;
}

// 0x140407090 / 0x1404070a0 / 0x1404070b0: single `ret` (1-byte entries,
// not patchable; kept unhooked).
[[maybe_unused]] void Nop_140407090() {}
[[maybe_unused]] void Nop_1404070a0() {}
[[maybe_unused]] void Nop_1404070b0() {}

// Invokers forwarding to the std::function<R(int)> at captured +0x20 with 0.
std::uint64_t ForwardZero(char** cl) {
    char* o = *cl;
    std::int32_t zero = 0;
    if (F(void*, o, 0x30) == nullptr) sub_140b99cb0();
    return F(IntArgInvoker, o, 0x38)(o + 0x20, &zero);
}
std::uint64_t ForwardZero_1404072d0(char** cl) { return ForwardZero(cl); }
std::uint64_t ForwardZero_140407300(char** cl) { return ForwardZero(cl); }

#undef F

}  // namespace
}  // namespace gt::world::fb0281

GB_HOOK(0x140403b00, gt::world::fb0281::CameraQ0)
GB_HOOK(0x140403b40, gt::world::fb0281::CameraF08)
GB_HOOK(0x140403b80, gt::world::fb0281::CameraF0C)
GB_HOOK(0x140403bc0, gt::world::fb0281::CameraF20)
GB_HOOK(0x140403c00, gt::world::fb0281::CameraF24)
GB_HOOK(0x140403c40, gt::world::fb0281::CameraRect)
GB_HOOK(0x140403ca0, gt::world::fb0281::ParticleSheet)
GB_HOOK(0x140403d90, gt::world::fb0281::ZoomSave)
GB_HOOK(0x140403f60, gt::world::fb0281::LoadSurfaceResource)
GB_HOOK(0x140404380, gt::world::fb0281::LoadSurfaceResourceFile)
GB_HOOK(0x140404710, gt::world::fb0281::LoopingSoundInit)
GB_HOOK(0x140404e60, gt::world::fb0281::ForceBackground)
GB_HOOK(0x140406590, gt::world::fb0281::AppU32_1e8_a)
GB_HOOK(0x140406600, gt::world::fb0281::AppU32_1e8_b)
GB_HOOK(0x140406670, gt::world::fb0281::AppU32_1e8_c)
GB_HOOK(0x1404066e0, gt::world::fb0281::AppU32_1e8_d)
GB_HOOK(0x140406750, gt::world::fb0281::AppF32_1ec)
GB_HOOK(0x1404067c0, gt::world::fb0281::AppCall_14000e630)
GB_HOOK(0x140406860, gt::world::fb0281::TileExtraField)
GB_HOOK(0x140406ba0, gt::world::fb0281::TileExtraSnapshot)
GB_HOOK(0x140406e00, gt::world::fb0281::RecreateBackground)
GB_HOOK(0x140406fc0, gt::world::fb0281::Manager_140406fc0)
GB_HOOK(0x140406ff0, gt::world::fb0281::Manager_140406ff0)
GB_HOOK(0x140407020, gt::world::fb0281::Manager_140407020)
GB_HOOK(0x140407050, gt::world::fb0281::Manager_140407050)
GB_HOOK(0x1404070c0, gt::world::fb0281::Manager_1404070c0)
GB_HOOK(0x140407100, gt::world::fb0281::Manager_140407100)
GB_HOOK(0x140407130, gt::world::fb0281::Manager_140407130)
GB_HOOK(0x140407160, gt::world::fb0281::Manager_140407160)
GB_HOOK(0x140407190, gt::world::fb0281::Manager_140407190)
GB_HOOK(0x1404071c0, gt::world::fb0281::Manager_1404071c0)
GB_HOOK(0x1404071f0, gt::world::fb0281::Manager_1404071f0)
GB_HOOK(0x140407230, gt::world::fb0281::Manager_140407230)
GB_HOOK(0x140407270, gt::world::fb0281::Manager_140407270)
GB_HOOK(0x1404072a0, gt::world::fb0281::Manager_1404072a0)
GB_HOOK(0x1404072d0, gt::world::fb0281::ForwardZero_1404072d0)
GB_HOOK(0x140407300, gt::world::fb0281::ForwardZero_140407300)
