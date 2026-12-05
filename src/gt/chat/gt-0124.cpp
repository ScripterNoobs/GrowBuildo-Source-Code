// Batch gt-0124 (work/batches.json index 123): one gt-app function,
// 0x140213aa0..0x140214b72 ("tile effects" pass for one world object).
// Translated from rebuild-asm/text/chunks/140209770.asm (line 7357 ff.) and
// out/cache/text.dis; Hex-Rays (54 warnings) was used only as a hint: it
// dropped the two float arguments of 0x14079c0b0, merged the stack slots
// 0x60/0x80 and mixed up the rsi (world) register in several paths.
//
// Parameters: self (rcx), msg (rdx), a3 (r8), a4 (r9), a5 (stack).
//   self+0x1b10  std::map<int, X*>   (header +0x1b18, root +0x1b20); map.at(msg+0x20)
//   X+0x12b8     world object W
//   self+0x1940  pointer; +0x5e8 of it is captured into the context struct
//
// Stack objects (layouts are libstdc++ std::function / std::map):
//   rsp+0x50   {0, a4}        captured by reference by B.fn_b0
//   rsp+0xa0   Ctx (0x98)     four std::function + &B, &A, self[0x1940]+0x5e8
//   rsp+0x140  A (0xc0)       filled by 0x140207cf0(self, a3, &A); dtor = 0x14019cca0
//   rsp+0x200  B (0x160)      dtor = 0x14002e8e0
// Error strings (original literals): "map::at", "tile-effects world owner
// unavailable", "tile-effects world name owner unavailable", "original
// unchecked world-name byte unavailable", "tile-effects deadly owner
// unavailable", vector::_M_range_check.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                                // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                        // operator delete(void*, size_t)
void sub_140acf650(void* str);                                          // string::_M_dispose
void sub_1400883a0(void* str, const char* src, std::uint64_t len);     // string::_M_construct<true>
[[noreturn]] void sub_140b99cb0();                                      // std::__throw_bad_function_call
[[noreturn]] void sub_140b99a80(const char* what);                      // std::__throw_out_of_range
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);                  // std::__throw_out_of_range_fmt
void* sub_140af2120(std::uint64_t size);                                // __cxa_allocate_exception
void sub_140af2410(void* e);                                            // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* tinfo, void* dtor);      // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);                          // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* e);                                            // std::logic_error::~logic_error
void sub_140aa9330(void* e, const char* what);                          // std::out_of_range::out_of_range(const char*)
void sub_140aa9490(void* e);                                            // std::out_of_range::~out_of_range

// original code
void sub_140207cf0(void* self, void* a3, void* a_obj);
void* sub_1407e3b80(float* out_rect, void* world);       // {x, y, x+w, y+h}
void* sub_14079c0b0(std::uint32_t a, std::uint32_t b, std::uint64_t c, float cx, float cy);
std::uint32_t sub_14073e870(void* p);                    // *(u32*)p
void sub_14073e880(void* p, std::uint32_t v);            // *(u32*)p = v
std::uint8_t sub_1407b1a10(void* obj, std::uint32_t v, void* owner, std::int32_t zero, void* a_obj);
std::uint32_t sub_140826330(void* holder);
void* sub_1408262b0(void* b_obj);
std::uint32_t sub_14073eba0(void* item, std::uint64_t off);
// _Rb_tree::_M_erase of the maps in A and B
void sub_1402420a0(void* node);
void sub_140241ef0(void* node);
void sub_140241d40(void* node);
void sub_14009cac0(void* node);
void sub_14009c910(void* node);

// lambda managers / invokers of the std::function objects
bool sub_1402756b0(void* dst, const void* src, int op);
void sub_1402756a0();
bool sub_14024c6e0(void* dst, const void* src, int op);
void sub_14024e3a0();
bool sub_14024c720(void* dst, const void* src, int op);
void sub_14024e410();
bool sub_14024c760(void* dst, const void* src, int op);
void sub_14024f9f0();
bool sub_140276ad0(void* dst, const void* src, int op);
void sub_140276e40();
bool sub_140823f00(void* dst, const void* src, int op);
void sub_140824040();
}

namespace gt::chat {

namespace {
template <class T>
inline T& F(void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

// libstdc++ std::__cxx11::string layout.
struct RawString {
    char* ptr;
    std::uint64_t len;
    union {
        char buf[16];
        std::uint64_t cap;
    };
};
static_assert(sizeof(RawString) == 0x20);

// libstdc++ std::function layout: _Any_data[16], manager, invoker.
using Manager = bool (*)(void*, const void*, int);
struct FnHolder {
    void* data[2];
    Manager manager;
    void* invoker;
};
static_assert(sizeof(FnHolder) == 0x20);

inline void DestroyFn(void* f) {
    Manager m = F<Manager>(f, 0x10);
    if (m != nullptr) m(f, f, 3);
}

// Context struct at rsp+0xa0 (sub_140826330 reads ctx+0x50).
struct Ctx {
    FnHolder fn_a;            // +0x00 world-pos lookup   (0x14024c6e0 / 0x14024e3a0)
    FnHolder fn_b;            // +0x20 world-name owner   (0x14024c720 / 0x14024e410)
    void* b_obj;              // +0x40 &B
    void* a_obj;              // +0x48 &A
    std::uint64_t value_50;   // +0x50 self[0x1940] + 0x5e8
    FnHolder fn_c;            // +0x58 (0x14024c760 / 0x14024f9f0)
    FnHolder fn_d;            // +0x78 deadly owner       (0x140276ad0 / 0x140276e40)
};
static_assert(sizeof(Ctx) == 0x98);
static_assert(offsetof(Ctx, b_obj) == 0x40);
static_assert(offsetof(Ctx, value_50) == 0x50);
static_assert(offsetof(Ctx, fn_c) == 0x58);
static_assert(offsetof(Ctx, fn_d) == 0x78);

struct CtxGuard {
    Ctx* c;
    ~CtxGuard() {
        DestroyFn(&c->fn_d);
        DestroyFn(&c->fn_c);
        DestroyFn(&c->fn_b);
        DestroyFn(&c->fn_a);
    }
};

// _Rb_tree::~_Rb_tree as inlined: _M_erase(right) loop over the left spine.
inline void EraseTree(std::uint8_t* x, void (*erase)(void*), std::uint64_t node_size) {
    while (x != nullptr) {
        erase(F<void*>(x, 0x18));
        std::uint8_t* y = x;
        x = F<std::uint8_t*>(x, 0x10);
        sub_140af1ff0(y, node_size);
    }
}

// Empty std::map at `m` (comparator byte at +0, header at +8).
inline void InitMap(std::uint8_t* m) {
    std::uint8_t* hdr = m + 8;
    F<std::uint32_t>(hdr, 0x00) = 0;   // color
    F<void*>(hdr, 0x08) = nullptr;     // parent (root)
    F<void*>(hdr, 0x10) = hdr;         // leftmost
    F<void*>(hdr, 0x18) = hdr;         // rightmost
    F<std::uint64_t>(hdr, 0x20) = 0;   // count
}

inline void ZeroFn(std::uint8_t* f) {
    F<void*>(f, 0x00) = nullptr;
    F<void*>(f, 0x08) = nullptr;
    F<void*>(f, 0x10) = nullptr;
    F<void*>(f, 0x18) = nullptr;
}

// A (rsp+0x140): fn +0x0, maps +0x20/+0x50/+0x80, qword +0xb0.  Same body as 0x14019cca0.
struct AGuard {
    std::uint8_t* a;
    ~AGuard() {
        EraseTree(F<std::uint8_t*>(a, 0x90), &sub_1402420a0, 0x30);
        EraseTree(F<std::uint8_t*>(a, 0x60), &sub_140241ef0, 0x30);
        EraseTree(F<std::uint8_t*>(a, 0x30), &sub_140241d40, 0x38);
        DestroyFn(a + 0x00);
    }
};

// B (rsp+0x200): fns +0x0/+0x20/+0x40/+0x60, map +0x80, fn +0xb0, map +0xd0,
// fns +0x100/+0x120/+0x140.  Same body as 0x14002e8e0.
struct BGuard {
    std::uint8_t* b;
    ~BGuard() {
        DestroyFn(b + 0x140);
        DestroyFn(b + 0x120);
        DestroyFn(b + 0x100);
        EraseTree(F<std::uint8_t*>(b, 0xe0), &sub_14009cac0, 0x30);
        DestroyFn(b + 0xb0);
        EraseTree(F<std::uint8_t*>(b, 0x90), &sub_14009c910, 0x30);
        DestroyFn(b + 0x60);
        DestroyFn(b + 0x40);
        DestroyFn(b + 0x20);
        DestroyFn(b + 0x00);
    }
};

struct StrGuard {
    RawString* s;
    ~StrGuard() {
        if (s != nullptr) sub_140acf650(s);
    }
};

struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

[[noreturn]] void ThrowLogicError(const char* what) {
    void* e = sub_140af2120(0x10);
    ExcGuard g{e};
    sub_140aa5ba0(e, what);
    g.e = nullptr;
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

[[noreturn]] void ThrowOutOfRange(const char* what) {
    void* e = sub_140af2120(0x10);
    ExcGuard g{e};
    sub_140aa9330(e, what);
    g.e = nullptr;
    sub_140af2760(e, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
}

// obj+0xe8 = sub_140826330(std::function{&ctx}) + add; then the temporary
// std::function (rsp+0x80) is destroyed.
inline void SetDeadline(Ctx* ctx, std::uint8_t* obj, std::uint32_t add) {
    FnHolder tmp;
    tmp.data[0] = ctx;
    tmp.data[1] = nullptr;
    tmp.manager = &sub_140823f00;
    tmp.invoker = reinterpret_cast<void*>(&sub_140824040);
    struct G {
        FnHolder* f;
        ~G() { DestroyFn(f); }
    } g{&tmp};
    F<std::uint32_t>(obj, 0xe8) = sub_140826330(&tmp) + add;
}

// fn_b() -> object; its +0x8 is the world-name owner.
inline std::uint8_t* WorldNameOwner(Ctx* ctx) {
    using InvB = std::uint8_t* (*)(const void*);
    std::uint8_t* r = reinterpret_cast<InvB>(ctx->fn_b.invoker)(&ctx->fn_b);
    return F<std::uint8_t*>(r, 0x8);
}
}  // namespace

// ---------------------------------------------------------------------------
// 0x140213aa0
void sub_140213aa0(std::uint8_t* self, std::uint8_t* msg, void* a3, std::uint64_t a4, std::uint64_t a5) {
    // self->map.at(msg[0x20])
    std::uint8_t* node = F<std::uint8_t*>(self, 0x1b20);
    if (node == nullptr) sub_140b99a80(GB_GP(const char, 0x140bf20ca));
    std::int32_t key = F<std::int32_t>(msg, 0x20);
    std::uint8_t* header = self + 0x1b18;
    std::uint8_t* best = header;
    do {
        if (key > F<std::int32_t>(node, 0x20)) {
            node = F<std::uint8_t*>(node, 0x18);
        } else {
            best = node;
            node = F<std::uint8_t*>(node, 0x10);
        }
    } while (node != nullptr);
    if (header == best || key < F<std::int32_t>(best, 0x20)) sub_140b99a80(GB_GP(const char, 0x140bf20ca));

    std::uint8_t* world = F<std::uint8_t*>(F<std::uint8_t*>(best, 0x28), 0x12b8);
    {
        std::uint64_t v;
        std::memcpy(&v, msg + 0x28, 8);
        std::memcpy(world + 4, &v, 8);
    }

    std::uint64_t ref_50[2];                      // rsp+0x50
    ref_50[0] = 0;
    ref_50[1] = a4;

    alignas(16) std::uint8_t b_obj[0x160];        // rsp+0x200
    ZeroFn(b_obj + 0x00);
    ZeroFn(b_obj + 0x20);
    ZeroFn(b_obj + 0x40);
    ZeroFn(b_obj + 0x60);
    InitMap(b_obj + 0x80);
    F<void*>(b_obj, 0xb0) = ref_50;
    F<void*>(b_obj, 0xb8) = nullptr;
    F<Manager>(b_obj, 0xc0) = &sub_1402756b0;
    F<void*>(b_obj, 0xc8) = reinterpret_cast<void*>(&sub_1402756a0);
    InitMap(b_obj + 0xd0);
    ZeroFn(b_obj + 0x100);
    ZeroFn(b_obj + 0x120);
    ZeroFn(b_obj + 0x140);
    BGuard b_guard{b_obj};

    alignas(16) std::uint8_t a_obj[0xc0];         // rsp+0x140
    ZeroFn(a_obj + 0x00);
    InitMap(a_obj + 0x20);
    InitMap(a_obj + 0x50);
    InitMap(a_obj + 0x80);
    F<std::uint64_t>(a_obj, 0xb0) = 0;
    AGuard a_guard{a_obj};

    sub_140207cf0(self, a3, a_obj);

    Ctx ctx;                                      // rsp+0xa0
    ctx.fn_a.data[0] = self;
    ctx.fn_a.data[1] = nullptr;
    ctx.fn_a.manager = &sub_14024c6e0;
    ctx.fn_a.invoker = reinterpret_cast<void*>(&sub_14024e3a0);
    ctx.fn_b.data[0] = self;
    ctx.fn_b.data[1] = nullptr;
    ctx.fn_b.manager = &sub_14024c720;
    ctx.fn_b.invoker = reinterpret_cast<void*>(&sub_14024e410);
    ctx.b_obj = b_obj;
    ctx.a_obj = a_obj;
    ctx.value_50 = F<std::uint64_t>(self, 0x1940) + 0x5e8;
    ctx.fn_c.data[0] = world;
    ctx.fn_c.data[1] = a3;
    ctx.fn_c.manager = &sub_14024c760;
    ctx.fn_c.invoker = reinterpret_cast<void*>(&sub_14024f9f0);
    ctx.fn_d.data[0] = nullptr;
    ctx.fn_d.data[1] = nullptr;
    ctx.fn_d.manager = nullptr;
    ctx.fn_d.invoker = nullptr;
    CtxGuard ctx_guard{&ctx};

    {
        std::uint64_t* cap = static_cast<std::uint64_t*>(sub_140af2030(0x18));
        cap[1] = reinterpret_cast<std::uint64_t>(msg);
        cap[0] = a5;
        cap[2] = reinterpret_cast<std::uint64_t>(a3);
        ctx.fn_d.data[0] = cap;
        ctx.fn_d.data[1] = nullptr;
        ctx.fn_d.manager = &sub_140276ad0;
        ctx.fn_d.invoker = reinterpret_cast<void*>(&sub_140276e40);
    }

    void* deadly_field = world + 0x1384;          // rsp+0x38
    sub_14073e880(deadly_field, 0);
    float rect[4];
    sub_1407e3b80(rect, world);
    if (ctx.fn_a.manager == nullptr) sub_140b99cb0();
    std::uint8_t* pos;
    {
        using InvA = std::uint8_t* (*)(const void*);
        pos = reinterpret_cast<InvA>(ctx.fn_a.invoker)(&ctx.fn_a);
    }
    float cy = (rect[3] - rect[1]) * GB_G(float, 0x140bf3b54) + rect[1];   // 0.5f
    float cx = (rect[2] - rect[0]) * GB_G(float, 0x140bf3b54) + rect[0];
    std::uint8_t* obj = static_cast<std::uint8_t*>(
        sub_14079c0b0(F<std::uint32_t>(pos, 0), F<std::uint32_t>(pos, 4), F<std::uint64_t>(pos, 8), cx, cy));
    if (obj == nullptr) return;

    // layout: obj +0x4/+0x8/+0xc/+0x10 f32 bounds, +0x14 u16 id, +0x16 u16 item index,
    //         +0xc8 i32 kind, +0xe4 u8, +0xe8 u32 deadline, +0xf0 u8
    std::uint32_t id;
    {
        std::int32_t kind = F<std::int32_t>(obj, 0xc8);
        if (kind != 3 && kind != 6) {
            id = F<std::uint16_t>(obj, 0x14);
            std::uint32_t d = id - 0x12e2;
            if (d > 4) goto check_id;
            if (((0x15u >> d) & 1u) == 0) goto check_item;
        }
        std::uint32_t v = sub_14073e870(world + 0x104);
        if (ctx.fn_b.manager == nullptr) sub_140b99cb0();
        std::uint8_t* owner = WorldNameOwner(&ctx);
        if (owner == nullptr) ThrowLogicError(GB_GP(const char, 0x140bf20d8));
        if (sub_1407b1a10(obj, v, owner, 0, ctx.a_obj) == 0) F<std::uint8_t>(obj, 0xe4) = 1;
        id = F<std::uint16_t>(obj, 0x14);
    }
check_id:
    if (static_cast<std::uint16_t>(id) == 0x125a) {
        F<std::uint8_t>(obj, 0xe4) = 1;
        goto check_item;
    }
    if (static_cast<std::uint16_t>(id) == 0x1478) {
        void* ref = &ctx;                         // rsp+0x60
        std::uint32_t e = F<std::uint32_t>(obj, 0xe8);
        std::uint32_t t = sub_140826330(&ref);
        if (t < e) {
            e = F<std::uint32_t>(obj, 0xe8);
            t = sub_140826330(&ref);
            if (e != t) goto check_item;
        }
        SetDeadline(&ctx, obj, 3000);
        goto check_item;
    }
    if (static_cast<std::uint16_t>(id) != 0x1476) goto check_item;

    {
        if (ctx.fn_b.manager == nullptr) sub_140b99cb0();
        std::uint32_t sum = 0;                    // ebp (low byte used)
        std::uint32_t i = 0;                      // edi
        for (;;) {
            std::uint8_t* owner = WorldNameOwner(&ctx);
            if (owner == nullptr) ThrowLogicError(GB_GP(const char, 0x140bf2100));
            RawString s60;                        // rsp+0x60
            s60.ptr = s60.buf;
            StrGuard g60{&s60};
            sub_1400883a0(&s60, F<const char*>(owner, 0x48), F<std::uint64_t>(owner, 0x50));
            if (!(i < static_cast<std::uint32_t>(s60.len))) {
                g60.s = nullptr;
                sub_140acf650(&s60);
                break;
            }
            if (ctx.fn_b.manager == nullptr) sub_140b99cb0();
            std::uint8_t* owner2 = WorldNameOwner(&ctx);
            if (owner2 == nullptr) ThrowLogicError(GB_GP(const char, 0x140bf2100));
            RawString s80;                        // rsp+0x80
            s80.ptr = s80.buf;
            StrGuard g80{&s80};
            sub_1400883a0(&s80, F<const char*>(owner2, 0x48), F<std::uint64_t>(owner2, 0x50));
            if (s80.len < static_cast<std::uint64_t>(i)) ThrowOutOfRange(GB_GP(const char, 0x140bf2130));
            std::uint8_t c = static_cast<std::uint8_t>(s80.ptr[i]);
            g80.s = nullptr;
            if (s80.ptr != s80.buf) sub_140af1ff0(s80.ptr, s80.cap + 1);
            g60.s = nullptr;
            if (s60.ptr != s60.buf) sub_140af1ff0(s60.ptr, s60.cap + 1);
            sum += c;
            i += 1;
            if (ctx.fn_b.manager == nullptr) sub_140b99cb0();
        }
        std::uint8_t s8 = static_cast<std::uint8_t>(sum);
        sub_14073e880(deadly_field, static_cast<std::uint8_t>(s8 % 3 + 1));

        void* ref = &ctx;                         // rsp+0x60
        std::uint32_t e = F<std::uint32_t>(obj, 0xe8);
        std::uint32_t t = sub_140826330(&ref);
        if (t >= e) {
            SetDeadline(&ctx, obj, 3000);
            goto check_item;
        }
        e = F<std::uint32_t>(obj, 0xe8);
        t = sub_140826330(&ref);
        if (e == t) {
            SetDeadline(&ctx, obj, 3000);
            goto check_item;
        }
        e = F<std::uint32_t>(obj, 0xe8);
        t = sub_140826330(&ref);
        if (t < e) {
            e = F<std::uint32_t>(obj, 0xe8);
            t = sub_140826330(&ref);
            if (static_cast<std::int32_t>(e - t) > 0x5db) goto check_item;
        }
        e = F<std::uint32_t>(obj, 0xe8);
        t = sub_140826330(&ref);
        if (t >= e) goto check_item;
        e = F<std::uint32_t>(obj, 0xe8);
        t = sub_140826330(&ref);
        if (static_cast<std::int32_t>(e - t) <= 0x3e8) goto check_item;

        if (F<std::uint16_t>(world, 0x1e6) == 0x1472 || sub_14073e870(world + 0xf0) != 0) {
            e = F<std::uint32_t>(obj, 0xe8);
            t = sub_140826330(&ref);
            if (t < e) {
                e = F<std::uint32_t>(obj, 0xe8);
                t = sub_140826330(&ref);
                if (static_cast<std::int32_t>(e - t) > 0x3fc) goto check_item;
            }
            SetDeadline(&ctx, obj, 1500);
            goto check_item;
        }

        sub_1407e3b80(rect, world);
        if (!(F<float>(obj, 0xc) > rect[0])) goto check_item;
        if (!(rect[2] > F<float>(obj, 0x4))) goto check_item;
        if (!(F<float>(obj, 0x10) > rect[1])) goto check_item;
        if (!(rect[3] > F<float>(obj, 0x8))) goto check_item;
        if (ctx.fn_d.manager == nullptr) ThrowLogicError(GB_GP(const char, 0x140bf2160));
        using InvD = void (*)(const void*, void*, void*);
        reinterpret_cast<InvD>(ctx.fn_d.invoker)(&ctx.fn_d, world, obj);
    }

check_item:
    if (F<std::uint16_t>(obj, 0x16) != 0) {
        std::uint8_t* h = static_cast<std::uint8_t*>(sub_1408262b0(ctx.b_obj));
        std::uint8_t* begin = F<std::uint8_t*>(h, 0x8);
        std::uint64_t idx = F<std::uint16_t>(obj, 0x16);
        std::uint8_t* end = F<std::uint8_t*>(h, 0x10);
        std::uint64_t count = static_cast<std::uint64_t>((end - begin) >> 3) * 0xaf8af8af8af8af8bull;
        if (idx >= count) sub_140b99ad0(GB_GP(const char, 0x140bf2038), idx, count);
        std::uint8_t* item = begin + idx * 0x118;
        if (sub_14073eba0(item, 4) == 0x16) {
            if (sub_14073eba0(item, 0x28) == 5) {
                if (ctx.fn_c.manager == nullptr) sub_140b99cb0();
                using InvC = void* (*)(const void*);
                if (reinterpret_cast<InvC>(ctx.fn_c.invoker)(&ctx.fn_c) == obj) return;
            }
            F<std::uint8_t>(obj, 0xf0) = 1;
        }
    }
    // ctx_guard, a_guard, b_guard destroy Ctx, A, B in this order.
}

}  // namespace gt::chat

GB_HOOK(0x140213aa0, gt::chat::sub_140213aa0)
