// Batch gt-0153 (index 152): gt-app functions at 0x1402623b0..0x140263d3e.
// Nearly all of them are std::function _M_invoke / _M_manager instances of
// lambdas that look up native world / avatar / renderer objects and throw a
// std::out_of_range / std::logic_error / std::invalid_argument with an
// "... unavailable" message when the lookup fails.  Translated from the
// objdump of out/base.exe (out/cache/text.dis) and the ida-full Hex-Rays
// output (Hex-Rays drops the float arguments of the tail calls).
//
// Observed layouts (no struct header owns them yet, so GB_FIELD is used):
//   world/app object ("base"):
//     +0x1b18  std::map<int, NetAvatar*> header (root +0x1b20, leftmost +0x1b28)
//              node: left +0x10, right +0x18, key +0x20, value +0x28
//   avatar object (map value):
//     +0x1470  renderer data block (byte array 0x1200 long, +0x1200 = optional
//              redirect pointer used instead of the block when non-null);
//              bytes +0x111c..+0x111f hold the 32-bit actor token
//     +0x12b8  std::shared_ptr<...> (ptr +0x12b8, control block +0x12c0)
//
// std::function layout (GCC): _Any_data storage[16] +0x00, _M_manager +0x10,
// _M_invoker +0x18.  Manager ops: 0 get_type_info, 1 get_functor_ptr,
// 2 clone_functor, 3 destroy_functor.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* e);                                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);   // __cxa_throw
void sub_140aa9330(void* e, const char* what);                    // std::out_of_range::out_of_range(const char*)
void sub_140aa9490(void* e);                                      // std::out_of_range::~out_of_range
void sub_140aa5ba0(void* e, const char* what);                    // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* e);                                      // std::logic_error::~logic_error
void sub_140ac6080(void* e, const char* what);                    // std::invalid_argument::invalid_argument(const char*)
void sub_140ac61e0(void* e);                                      // std::invalid_argument::~invalid_argument
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call
[[noreturn]] void sub_140b99ad0(const char* fmt, std::uint64_t n, std::uint64_t size);  // std::__throw_out_of_range_fmt
void* sub_140aec260(void* node);                                  // _Rb_tree_increment

// original code
std::uint64_t sub_1401ed840(void* self, float x, float y, void* out);
void* sub_1407e3b80(void* out_rect16, void* src);
std::uint64_t sub_14079ca10(void* rect, void* fn_a, void* fn_b, void* arg);
std::uint64_t sub_1407ca770(void* renderer, std::uint32_t index);
std::uint64_t sub_14077abe0(void* self, std::int32_t a, float f0, float f1, float f2, float f3, float f4,
                            std::int32_t b, void* fns3, std::uint64_t zero);
std::uint64_t sub_1407a9c20(void* self, std::int32_t a, void* p, float f, std::int32_t b, void* q);
std::uint64_t sub_140799140(void* actor, void* arg);
void sub_14078f4f0(void* a, void* renderer);
void sub_140790240(void* a, void* renderer);
void* sub_140008d50();                                            // app singleton
std::uint64_t sub_1405c0d60(void* self, const char* fmt, ...);
std::uint64_t sub_1401b22b0(void* self, void* arg, float f);
std::uint64_t sub_140305160(const char* fmt, ...);
std::uint64_t sub_1401c6250(void* a, void* b, void* c, void* d);
void* sub_140360740(void* self);
void* sub_140242250(void* tree, void* hint, void* key_tuple);     // map _M_emplace_hint_unique
void sub_1402393d0(void* dst_fn, const void* src_fn);             // std::function copy constructor
void sub_140001e00(void* fns3);                                   // destroys 3 std::function (reverse order)

// std::function managers / invokers of the original (only their addresses
// are stored, exactly as the original does)
std::uint64_t sub_140240a30(void*, void*, int);
void sub_140240a20();
std::uint64_t sub_140798400(void*, void*, int);
void sub_1407988a0();
}

namespace gt::avatar {
namespace {

#define F(T, p, off) GB_FIELD(T, p, off)

using Manager = std::uint64_t (*)(void*, void*, int);

// One std::function object without a destructor.
struct FnSlot {
    std::uint64_t storage[2];
    Manager manager;
    void* invoker;
};
static_assert(sizeof(FnSlot) == 0x20);

// Stand-alone std::function temporary: ~_Function_base inline.
struct RawFunction : FnSlot {
    ~RawFunction() {
        if (manager != nullptr) manager(this, this, 3);
    }
};

// Three std::function block passed to sub_14077abe0 (destroyed in reverse
// order; the cleanup pad uses sub_140001e00, which does the same).
struct FnBundle3 {
    FnSlot f[3];
    ~FnBundle3() {
        if (f[2].manager != nullptr) f[2].manager(&f[2], &f[2], 3);
        if (f[1].manager != nullptr) f[1].manager(&f[1], &f[1], 3);
        if (f[0].manager != nullptr) f[0].manager(&f[0], &f[0], 3);
    }
};
static_assert(sizeof(FnBundle3) == 0x60);

// Releases an allocated exception if its constructor throws (cleanup pad).
struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

// throw std::out_of_range(msg) with the original typeinfo/destructor.
[[noreturn]] __attribute__((noinline)) void ThrowOutOfRange(const char* msg) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140aa9330(e, msg);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
}

// throw std::logic_error(msg).
[[noreturn]] __attribute__((noinline)) void ThrowLogicError(const char* msg) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140aa5ba0(e, msg);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// throw std::invalid_argument(msg).
[[noreturn]] __attribute__((noinline)) void ThrowInvalidArgument(const char* msg) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140ac6080(e, msg);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// Renderer data of an avatar: +0x1470 block, redirected through +0x1200.
inline char* RendererData(char* avatar) {
    char* r = F(char*, avatar, 0x1470);
    char* p = F(char*, r, 0x1200);
    return p != nullptr ? p : r;
}

// Actor token as compared by the iterating lambdas: u16 at +0x111c,
// byte +0x111e << 16, byte +0x111f << 24.
inline std::uint32_t TokenW(const char* d) {
    std::uint16_t lo;
    std::memcpy(&lo, d + 0x111c, 2);
    std::uint32_t b2 = static_cast<std::uint8_t>(d[0x111e]);
    std::uint32_t b3 = static_cast<std::uint8_t>(d[0x111f]);
    return (b3 << 24) | ((b2 << 16) | lo);
}

// Actor token as assembled byte by byte by the lookup lambdas.
inline std::uint32_t TokenB(const char* d) {
    std::uint32_t b1 = static_cast<std::uint8_t>(d[0x111d]);
    std::uint32_t b2 = static_cast<std::uint8_t>(d[0x111e]);
    std::uint32_t b0 = static_cast<std::uint8_t>(d[0x111c]);
    std::uint32_t b3 = static_cast<std::uint8_t>(d[0x111f]);
    return (b3 << 24) | (((b1 << 8) | (b2 << 16)) | b0);
}

// std::map<int, ...> lower_bound walk as done inline by the original.
inline char* TreeLowerBound(char* header, char* root, std::int32_t k) {
    char* n = root;
    char* cand = header;
    while (n != nullptr) {
        char* l = F(char*, n, 0x10);
        char* r = F(char*, n, 0x18);
        if (F(std::int32_t, n, 0x20) < k) {
            n = r;
        } else {
            cand = n;
            n = l;
        }
    }
    return cand;
}

// Avatar map lookup by key (lower_bound + key check), nullptr when absent.
inline char* AvatarMapFind(char* base, std::int32_t k) {
    char* root = F(char*, base, 0x1b20);
    if (root == nullptr) return nullptr;
    char* header = base + 0x1b18;
    char* n = TreeLowerBound(header, root, k);
    if (n == header || k < F(std::int32_t, n, 0x20)) return nullptr;
    return n;
}

// Linear walk of the avatar map comparing the actor token; returns the avatar
// (node value) or nullptr when the end is reached.
inline char* AvatarMapFindByToken(char* base, std::int32_t token) {
    char* header = base + 0x1b18;
    char* n = F(char*, base, 0x1b28);
    if (n == header) return nullptr;
    for (;;) {
        char* av = F(char*, n, 0x28);
        if (static_cast<std::uint32_t>(token) == TokenW(RendererData(av))) return av;
        n = static_cast<char*>(sub_140aec260(n));
        if (header == n) return nullptr;
    }
}

}  // namespace

// 0x1402623b0: invoker; storage {const float* pos, self}: sub_1401ed840(self, pos[0x28], pos[0x2c], out).
std::uint64_t Invoke_2623b0(char** any, void* out) {
    char* pos = any[0];
    void* self = any[1];
    return sub_1401ed840(self, F(float, pos, 0x28), F(float, pos, 0x2c), out);
}

// 0x1402623d0: invoker; storage {self}: sub_1401ed840(self, *x, *y, out).
std::uint64_t Invoke_2623d0(void** any, const float* x, const float* y, void* out) {
    return sub_1401ed840(any[0], *x, *y, out);
}

// 0x1402623f0: builds two std::function temporaries and a rectangle, then
// calls sub_14079ca10.
std::uint64_t Invoke_2623f0(char*** any) {
    char** cap = *any;
    void* arg = cap[2];
    RawFunction fb;
    fb.storage[0] = reinterpret_cast<std::uint64_t>(cap[1]);
    fb.storage[1] = 0;
    fb.manager = &sub_140240a30;
    fb.invoker = reinterpret_cast<void*>(&sub_140240a20);
    char* src = cap[0];
    RawFunction fa;
    fa.storage[0] = reinterpret_cast<std::uint64_t>(src);
    fa.storage[1] = 0;
    fa.manager = &sub_140798400;
    fa.invoker = reinterpret_cast<void*>(&sub_1407988a0);
    alignas(16) std::uint8_t rect[16];
    sub_1407e3b80(rect, src);
    return sub_14079ca10(rect, &fa, &fb, arg);
}

// 0x140262500: element *idx (1-based) of the 0xf8-byte vector at base+0x68.
char* Invoke_262500(char** any, const std::uint32_t* idx) {
    std::uint32_t i = *idx;
    char* base = *any;
    if (i != 0) {
        char* begin = F(char*, base, 0x68);
        char* end = F(char*, base, 0x70);
        std::uint64_t cnt = static_cast<std::uint64_t>((end - begin) >> 3) * 0xef7bdef7bdef7bdfull;
        if (cnt >= static_cast<std::uint64_t>(i)) {
            return begin + static_cast<std::uint64_t>(i - 1) * 0xf8;
        }
    }
    ThrowOutOfRange(GB_GP(const char, 0x140c015f0));  // "jump surface token unavailable"
}

// 0x1402625a0: calls the std::function at +0x30 with 0x11c then 0xb8
// (result) or falls back to byte +0x8e, then the one at +0x10 with 0xe4.
std::uint32_t Invoke_2625a0(void* /*any*/, char* obj) {
    std::int32_t tmp;
    std::uint32_t v;
    using Inv = std::uint32_t (*)(void*, std::int32_t*);
    if (F(void*, obj, 0x40) != nullptr) {
        tmp = 0x11c;
        F(Inv, obj, 0x48)(obj + 0x30, &tmp);
        if (F(void*, obj, 0x40) != nullptr) {
            tmp = 0xb8;
            v = F(Inv, obj, 0x48)(obj + 0x30, &tmp);
            goto tail;
        }
    }
    v = F(std::uint8_t, obj, 0x8e);
tail:
    if (F(void*, obj, 0x20) != nullptr) {
        tmp = 0xe4;
        F(Inv, obj, 0x28)(obj + 0x10, &tmp);
    }
    return v;
}

// 0x140262620: storage {world, renderer}: renderer+0x1960 when *world matches.
char* Invoke_262620(char** any, char* world) {
    char* r = any[1];
    if (world == any[0]) return r + 0x1960;
    ThrowOutOfRange(GB_GP(const char, 0x140c01610));  // "native lighting world unavailable"
}

// 0x140262690: avatar with key obj+0x50 -> its +0x12b8 pointer.
void* Invoke_262690(char** any, char* obj) {
    char* base = *any;
    char* n = nullptr;
    if (F(char*, base, 0x1b20) != nullptr) n = AvatarMapFind(base, F(std::int32_t, obj, 0x50));
    if (n == nullptr) ThrowOutOfRange(GB_GP(const char, 0x140c01638));  // "native hand-spot actor unavailable"
    return F(void*, F(char*, n, 0x28), 0x12b8);
}

// 0x140262750: base+0x958 or throw.
void* Invoke_262750(char** any) {
    void* r = F(void*, *any, 0x958);
    if (r != nullptr) return r;
    ThrowOutOfRange(GB_GP(const char, 0x140c01660));  // "native clothing inventory unavailable"
}

// 0x1402627c0: (base+0x1478)+0x88 when p is base+0x1470.
void* Invoke_2627c0(char** any, void* p) {
    char* base = *any;
    if (p == F(void*, base, 0x1470)) return F(void*, F(char*, base, 0x1478), 0x88);
    ThrowOutOfRange(GB_GP(const char, 0x140c01686));  // "native punch pet unavailable"
}

// 0x140262830: renderer word via sub_1407ca770 when the avatar id matches.
std::uint64_t Invoke_262830(char*** any, const std::int32_t* id, const std::uint32_t* index) {
    std::uint32_t i = *index;
    std::int32_t k = *id;
    char* av = **any;
    if (av != nullptr && k == F(std::int32_t, av, 0x15c8)) return sub_1407ca770(F(void*, av, 0x1470), i);
    ThrowOutOfRange(GB_GP(const char, 0x140c016a8));  // "native particle renderer word unavailable"
}

// 0x1402628b0: renderer byte *index when the avatar id matches.
std::uint32_t Invoke_2628b0(char*** any, const std::int32_t* id, const std::uint32_t* index) {
    std::int32_t k = *id;
    std::uint32_t i = *index;
    char* av = **any;
    if (av == nullptr || k != F(std::int32_t, av, 0x15c8))
        ThrowOutOfRange(GB_GP(const char, 0x140c016d8));  // "native particle renderer byte unavailable"
    char* r = F(char*, av, 0x1470);
    if (i > 0x11ff) ThrowOutOfRange(GB_GP(const char, 0x140c01702));  // "renderer byte field"
    char* p = F(char*, r, 0x1200);
    if (p == nullptr) p = r;
    return static_cast<std::uint8_t>(p[i]);
}

// 0x140262970: avatar with actor token *token -> (+0x12b8)+0x28 dword.
std::uint32_t Invoke_262970(char** any, const std::int32_t* token) {
    char* av = AvatarMapFindByToken(*any, *token);
    if (av == nullptr) ThrowOutOfRange(GB_GP(const char, 0x140c01718));  // "jump particle actor unavailable"
    return F(std::uint32_t, F(char*, av, 0x12b8), 0x28);
}

// 0x140262a40: updates obj+0x2ec / +0x2f0 from a std::function<unsigned()>
// and a rectangle (float* at +0x40), copies +0x2f0 to other+0xe0.
std::uint32_t Invoke_262a40(char*** any) {
    char** cap = *any;
    char* obj = cap[0];
    char* fnobj = cap[2];
    using Inv = std::uint32_t (*)(void*);
    std::uint32_t limit = F(std::uint32_t, obj, 0x2f0);
    F(std::uint32_t, obj, 0x2ec) = F(std::uint32_t, cap[1], 0x1a4);
    std::uint32_t result;
    if (F(void*, fnobj, 0x10) == nullptr) sub_140b99cb0();
    if (F(Inv, fnobj, 0x18)(fnobj) < limit) {
        result = 0;
    } else {
        if (F(void*, fnobj, 0x10) == nullptr) sub_140b99cb0();
        std::uint32_t v = F(Inv, fnobj, 0x18)(fnobj);
        const float* p = F(const float*, fnobj, 0x40);
        if (p == nullptr) p = GB_G(const float*, 0x140d05260);
        float t = -0.5f * p[3];
        t = t + p[0];
        if (!__builtin_isnan(t)) {
            if (t >= 2147483648.0f) {
                v += 0x7fffffffu;
            } else if (-2147483648.0f >= t) {
                v += 0x80000000u;
            } else {
                v += static_cast<std::uint32_t>(static_cast<std::int32_t>(t));
            }
        }
        F(std::uint32_t, obj, 0x2f0) = v;
        result = 1;
    }
    F(std::uint32_t, cap[1], 0xe0) = F(std::uint32_t, cap[0], 0x2f0);
    return result;
}

// 0x140262b20: actor token of the avatar keyed by other+0x188, 0 if absent.
std::uint32_t Invoke_262b20(char** any) {
    char* base = any[0];
    if (F(char*, base, 0x1b20) == nullptr) return 0;
    char* n = AvatarMapFind(base, F(std::int32_t, any[1], 0x188));
    if (n == nullptr) return 0;
    return TokenB(RendererData(F(char*, n, 0x28)));
}

// 0x140262be0: actor token of the avatar keyed by (*pp)+0x20; 0 for null.
std::uint32_t Invoke_262be0(char** any, char** pp) {
    char* p = *pp;
    if (p == nullptr) return 0;
    char* base = *any;
    char* n = nullptr;
    if (F(char*, base, 0x1b20) != nullptr) n = AvatarMapFind(base, F(std::int32_t, p, 0x20));
    if (n == nullptr) ThrowOutOfRange(GB_GP(const char, 0x140c01738));  // "native clothing local identity unavailable"
    return TokenB(RendererData(F(char*, n, 0x28)));
}

// 0x140262cf0: avatar with actor token *token -> +0x12b8 pointer.
void* Invoke_262cf0(char** any, const std::int32_t* token) {
    char* av = AvatarMapFindByToken(*any, *token);
    if (av == nullptr) ThrowOutOfRange(GB_GP(const char, 0x140c01768));  // "native punch raw actor token unavailable"
    return F(void*, av, 0x12b8);
}

// 0x140262dc0: same as 0x140262b20 (separate lambda instance).
std::uint32_t Invoke_262dc0(char** any) {
    char* base = any[0];
    if (F(char*, base, 0x1b20) == nullptr) return 0;
    char* n = AvatarMapFind(base, F(std::int32_t, any[1], 0x188));
    if (n == nullptr) return 0;
    return TokenB(RendererData(F(char*, n, 0x28)));
}

// 0x140262e80: forwards to sub_14077abe0 with five floats, an int and three
// empty std::function objects.
void Invoke_262e80(void* /*any*/, void* self, const std::int32_t* a, const float* f, const std::int32_t* b) {
    FnBundle3 fns{};
    sub_14077abe0(self, *a, f[0], f[1], f[2], f[3], f[4], *b, &fns, 0);
}

// 0x140262fb0: forwards to sub_1407a9c20.
std::uint64_t Invoke_262fb0(void** any, void* self, const std::int32_t* a, void* p, const float* f,
                            const std::int32_t* b) {
    return sub_1407a9c20(self, *a, p, *f, *b, *any);
}

// 0x140262fe0: runs sub_140799140 on the constructed jump actor and refreshes
// the avatar renderer state.
std::uint8_t Invoke_262fe0(char** any) {
    char* base = any[0];
    void* arg = any[1];
    void* actor = F(void*, base, 0x12b8);
    if (actor == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140c01798));  // "constructed jump actor unavailable"
    {
        // Stack object (two empty std::string at +0x08 / +0x30, -1 at +0xa8)
        // built and destroyed around the call; nothing reads it.
        struct Local {
            std::uint8_t raw[0xe8];
        } local;
        std::memset(local.raw, 0, sizeof(local.raw));
        char* l = reinterpret_cast<char*>(local.raw);
        F(char*, l, 0x08) = l + 0x18;
        F(char*, l, 0x30) = l + 0x40;
        F(std::int64_t, l, 0xa8) = -1;
        struct Strs {
            char* l;
            ~Strs() {
                if (F(char*, l, 0x30) != l + 0x40) sub_140af1ff0(F(char*, l, 0x30), F(std::uint64_t, l, 0x40) + 1);
                if (F(char*, l, 0x08) != l + 0x18) sub_140af1ff0(F(char*, l, 0x08), F(std::uint64_t, l, 0x18) + 1);
            }
        } strs{l};
        sub_140799140(actor, arg);
    }
    sub_14078f4f0(F(void*, base, 0x1488), F(void*, base, 0x1470));
    sub_140790240(base + 0x1490, F(void*, base, 0x1470));
    std::uint8_t v = static_cast<std::uint8_t>(RendererData(base)[0xe12]);
    F(std::uint8_t, base, 0x1588) = v;
    return v;
}

// 0x140263160: dword at offset *field of the avatar's +0x12b8 block.
std::uint32_t Invoke_263160(char** any, const std::int32_t* token, const std::uint32_t* field) {
    char* av = AvatarMapFindByToken(*any, *token);
    if (av == nullptr) ThrowLogicError(GB_GP(const char, 0x140c017c0));  // "avatar update retained parent unavailable"
    std::uint32_t i = *field;
    char* d = F(char*, av, 0x12b8);
    if (i > 0x14fc) ThrowOutOfRange(GB_GP(const char, 0x140c017ea));  // "NetAvatar construction field"
    return F(std::uint32_t, d, i);
}

// 0x140263280: avatar with actor token *token -> +0x12b8 pointer.
void* Invoke_263280(char** any, const std::int32_t* token) {
    char* av = AvatarMapFindByToken(*any, *token);
    if (av == nullptr) ThrowLogicError(GB_GP(const char, 0x140c017c0));  // "avatar update retained parent unavailable"
    return F(void*, av, 0x12b8);
}

// 0x140263350: (base+0x1478)+0x88 when p is base+0x1470.
void* Invoke_263350(char** any, void* p) {
    char* base = *any;
    if (p == F(void*, base, 0x1470)) return F(void*, F(char*, base, 0x1478), 0x88);
    ThrowLogicError(GB_GP(const char, 0x140c01808));  // "avatar update embedded pet owner unavailable"
}

namespace {
// Shared body of 0x1402633c0 / 0x140263580.
inline void* RefreshWorldRect(char* w, const char* msg) {
    F(std::uint32_t, w, 0xa28) = F(std::uint32_t, sub_140008d50(), 0xe59c);
    if (F(void*, w, 0x730) == nullptr) sub_140b99cb0();
    using Inv = const float* (*)(void*);
    const float* r = F(Inv, w, 0x738)(w + 0x720);
    float v0 = r[0], v1 = r[1], v6 = r[6], v7 = r[7];
    F(float, w, 0xa50) = v0;
    F(float, w, 0xa54) = v1;
    F(float, w, 0xa58) = v6;
    F(float, w, 0xa5c) = v7;
    void* res = F(void*, w, 0xa30);
    if (res != nullptr) return res;
    ThrowLogicError(msg);
}
}  // namespace

// 0x1402633c0: world = base+0x1940.
void* Invoke_2633c0(char** any) {
    char* w = F(char*, *any, 0x1940);
    return RefreshWorldRect(w, GB_GP(const char, 0x140c01835));  // "hat transit world unavailable"
}

// 0x140263470: stores a float into the background target (devirtualised
// setter at vtable +0x50 of base+0x9a8 -> +0xb98, else +0x998 / +0x9a0).
void Invoke_263470(char** any, const float* value) {
    char* base = *any;
    float f = *value;
    char* a = F(char*, base, 0x9a8);
    if (a != nullptr) {
        char* obj = F(char*, a, 0xb98);
        if (obj != nullptr) {
            std::uint32_t bits;
            std::memcpy(&bits, &f, 4);
            using Setter = void (*)(void*, std::int32_t, std::uint32_t);
            Setter fn = GB_VCALL(void(void*, std::int32_t, std::uint32_t), obj, 0x50);
            std::uintptr_t va = GB_RUNTIME_TO_VA(fn);
            if (va == 0x14080fce0 || va == 0x14080fc00) {
                F(std::uint32_t, obj, 0x20) = bits;
            } else if (va == 0x140815870) {
                F(float, F(char*, obj, 0x8), 0x18) = f;
            } else {
                fn(obj, 0x10, bits);
            }
            return;
        }
    }
    float* d = F(float*, base, 0x998);
    if (d != nullptr) {
        *d = f;
        return;
    }
    char* b = F(char*, base, 0x9a0);
    if (b == nullptr) ThrowLogicError(GB_GP(const char, 0x140c01858));  // "Particle73 WorldRenderer+0x70 background unavailable ..."
    F(float, F(char*, b, 0x180), 0x4) = f;
}

// 0x140263580: world = base.
void* Invoke_263580(char** any) {
    return RefreshWorldRect(*any, GB_GP(const char, 0x140c018b6));  // "tile-create world unavailable"
}

// 0x140263630: avatar with actor token *token -> +0x12b8 pointer.
void* Invoke_263630(char** any, const std::int32_t* token) {
    char* av = AvatarMapFindByToken(*any, *token);
    if (av == nullptr) ThrowLogicError(GB_GP(const char, 0x140c018d8));  // "tile-create actor token unavailable"
    return F(void*, av, 0x12b8);
}

// 0x140263700: byte (std::array<uint8_t, 0x1500>::at) of the avatar's +0x12b8 block.
std::uint8_t Invoke_263700(char** any, const std::int32_t* token, const std::uint32_t* field) {
    char* av = AvatarMapFindByToken(*any, *token);
    if (av == nullptr) ThrowLogicError(GB_GP(const char, 0x140c017c0));  // "avatar update retained parent unavailable"
    std::uint64_t i = *field;
    char* d = F(char*, av, 0x12b8);
    if (i > 0x14ff) sub_140b99ad0(GB_GP(const char, 0x140c01900), i, 0x1500);
    return static_cast<std::uint8_t>(d[i]);
}

// 0x140263800: counts a key in the map at obj+0x12c0 (when obj+0x848 is set)
// and returns the captured value.
void* Invoke_263800(char*** any) {
    char** cap = *any;
    char* obj = cap[0];
    if (F(std::uint8_t, obj, 0x848) == 0) return cap[2];
    char* keyobj = cap[1];
    char* header = obj + 0x12c8;
    char* root = F(char*, obj, 0x12d0);
    char* n = header;
    bool found = false;
    if (root != nullptr) {
        std::int32_t k = F(std::int32_t, keyobj, 0x20);
        n = TreeLowerBound(header, root, k);
        found = n != header && k >= F(std::int32_t, n, 0x20);
    }
    if (!found) {
        void* key_ref = keyobj + 0x20;
        n = static_cast<char*>(sub_140242250(obj + 0x12c0, n, &key_ref));
    }
    F(std::int32_t, n, 0x24) += 1;
    return cap[2];
}

// 0x1402638d0: sub_1405c0d60(*self, *fmt, ...) (registers passed through).
std::uint64_t Invoke_2638d0(void* /*any*/, void** self, const char** fmt, void* r9) {
    return sub_1405c0d60(*self, *fmt, fmt, r9);
}

// 0x1402638e0: sub_1401b22b0(storage[0], arg, *f).
std::uint64_t Invoke_2638e0(void** any, void* arg, const float* f) {
    return sub_1401b22b0(any[0], arg, *f);
}

// 0x1402638f0 / 0x140263900: sub_140305160("%s", *text).
std::uint64_t Invoke_2638f0(void* /*any*/, const char** text) {
    return sub_140305160(GB_GP(const char, 0x140c01934), *text);
}
std::uint64_t Invoke_263900(void* /*any*/, const char** text) {
    return sub_140305160(GB_GP(const char, 0x140c01934), *text);
}

// 0x140263910: sub_1401c6250(cap[3], cap[0], cap[2], arg).
std::uint64_t Invoke_263910(void*** any, void* arg) {
    void** cap = *any;
    return sub_1401c6250(cap[3], cap[0], cap[2], arg);
}

// 0x140263930: _M_manager of a heap-stored 0x70-byte functor
// { std::function fn; uint8_t data[0x50]; }.
std::uint64_t Manager_263930(void** dest, void* const* src, int op) {
    switch (op) {
    case 0:
        *dest = GB_GP(void, 0x140c05eb8);  // typeinfo of the lambda
        break;
    case 1:
        *dest = *src;
        break;
    case 2: {
        char* s = static_cast<char*>(*src);
        char* n = static_cast<char*>(sub_140af2030(0x70));
        {
            struct Guard {
                char* p;
                ~Guard() {
                    if (p != nullptr) sub_140af1ff0(p, 0x70);
                }
            } g{n};
            sub_1402393d0(n, s);
            g.p = nullptr;
        }
        std::memcpy(n + 0x20, s + 0x20, 0x50);
        *dest = n;
        break;
    }
    case 3: {
        char* f = static_cast<char*>(*dest);
        if (f != nullptr) {
            Manager m = F(Manager, f, 0x10);
            if (m != nullptr) m(f, f, 3);
            sub_140af1ff0(f, 0x70);
        }
        break;
    }
    default:
        break;
    }
    return 0;
}

// 0x140263a30: _M_manager of a heap-stored 0x30-byte functor
// { uint64_t a; std::function fn; uint64_t b; }.
std::uint64_t Manager_263a30(void** dest, void* const* src, int op) {
    switch (op) {
    case 0:
        *dest = GB_GP(void, 0x140c05ad8);  // typeinfo of the lambda
        break;
    case 1:
        *dest = *src;
        break;
    case 2: {
        char* s = static_cast<char*>(*src);
        char* n = static_cast<char*>(sub_140af2030(0x30));
        F(std::uint64_t, n, 0) = F(std::uint64_t, s, 0);
        {
            struct Guard {
                char* p;
                ~Guard() {
                    if (p != nullptr) sub_140af1ff0(p, 0x30);
                }
            } g{n};
            sub_1402393d0(n + 8, s + 8);
            g.p = nullptr;
        }
        *dest = n;
        F(std::uint64_t, n, 0x28) = F(std::uint64_t, s, 0x28);
        break;
    }
    case 3: {
        char* f = static_cast<char*>(*dest);
        if (f != nullptr) {
            Manager m = F(Manager, f, 0x18);
            if (m != nullptr) m(f + 8, f + 8, 3);
            sub_140af1ff0(f, 0x30);
        }
        break;
    }
    default:
        break;
    }
    return 0;
}

// 0x140263b20 / 0x140263b30: sub_140360740(base+0x1900).
void* Invoke_263b20(char** any) { return sub_140360740(F(void*, *any, 0x1900)); }
void* Invoke_263b30(char** any) { return sub_140360740(F(void*, *any, 0x1900)); }

namespace {
struct SharedPtrRaw {
    void* ptr;
    char* ctrl;
};
static_assert(sizeof(SharedPtrRaw) == 0x10);

// Shared body of 0x140263b40 / 0x140263c40: copy of the avatar's +0x12b8
// shared_ptr (use count +1, trap on overflow).
inline SharedPtrRaw* CopyAvatarShared(SharedPtrRaw* result, char** any, const std::int32_t* token, const char* msg) {
    char* av = AvatarMapFindByToken(*any, *token);
    if (av == nullptr) ThrowOutOfRange(msg);
    SharedPtrRaw v;
    std::memcpy(&v, av + 0x12b8, sizeof(v));
    *result = v;
    if (v.ctrl != nullptr) {
        std::int32_t old = __atomic_fetch_add(reinterpret_cast<std::int32_t*>(v.ctrl + 8), 1, __ATOMIC_ACQ_REL);
        if (old == 0x7fffffff) __builtin_trap();
    }
    return result;
}
}  // namespace

// 0x140263b40
SharedPtrRaw* Invoke_263b40(SharedPtrRaw* result, char** any, const std::int32_t* token) {
    return CopyAvatarShared(result, any, token, GB_GP(const char, 0x140c01938));  // "native renderer actor token unavailable"
}

// 0x140263c40
SharedPtrRaw* Invoke_263c40(SharedPtrRaw* result, char** any, const std::int32_t* token) {
    return CopyAvatarShared(result, any, token, GB_GP(const char, 0x140c01960));  // "native particle actor token unavailable"
}

}  // namespace gt::avatar

GB_HOOK(0x1402623b0, gt::avatar::Invoke_2623b0)
GB_HOOK(0x1402623d0, gt::avatar::Invoke_2623d0)
GB_HOOK(0x1402623f0, gt::avatar::Invoke_2623f0)
GB_HOOK(0x140262500, gt::avatar::Invoke_262500)
GB_HOOK(0x1402625a0, gt::avatar::Invoke_2625a0)
GB_HOOK(0x140262620, gt::avatar::Invoke_262620)
GB_HOOK(0x140262690, gt::avatar::Invoke_262690)
GB_HOOK(0x140262750, gt::avatar::Invoke_262750)
GB_HOOK(0x1402627c0, gt::avatar::Invoke_2627c0)
GB_HOOK(0x140262830, gt::avatar::Invoke_262830)
GB_HOOK(0x1402628b0, gt::avatar::Invoke_2628b0)
GB_HOOK(0x140262970, gt::avatar::Invoke_262970)
GB_HOOK(0x140262a40, gt::avatar::Invoke_262a40)
GB_HOOK(0x140262b20, gt::avatar::Invoke_262b20)
GB_HOOK(0x140262be0, gt::avatar::Invoke_262be0)
GB_HOOK(0x140262cf0, gt::avatar::Invoke_262cf0)
GB_HOOK(0x140262dc0, gt::avatar::Invoke_262dc0)
GB_HOOK(0x140262e80, gt::avatar::Invoke_262e80)
GB_HOOK(0x140262fb0, gt::avatar::Invoke_262fb0)
GB_HOOK(0x140262fe0, gt::avatar::Invoke_262fe0)
GB_HOOK(0x140263160, gt::avatar::Invoke_263160)
GB_HOOK(0x140263280, gt::avatar::Invoke_263280)
GB_HOOK(0x140263350, gt::avatar::Invoke_263350)
GB_HOOK(0x1402633c0, gt::avatar::Invoke_2633c0)
GB_HOOK(0x140263470, gt::avatar::Invoke_263470)
GB_HOOK(0x140263580, gt::avatar::Invoke_263580)
GB_HOOK(0x140263630, gt::avatar::Invoke_263630)
GB_HOOK(0x140263700, gt::avatar::Invoke_263700)
GB_HOOK(0x140263800, gt::avatar::Invoke_263800)
GB_HOOK(0x1402638d0, gt::avatar::Invoke_2638d0)
GB_HOOK(0x1402638e0, gt::avatar::Invoke_2638e0)
GB_HOOK(0x1402638f0, gt::avatar::Invoke_2638f0)
GB_HOOK(0x140263900, gt::avatar::Invoke_263900)
GB_HOOK(0x140263910, gt::avatar::Invoke_263910)
GB_HOOK(0x140263930, gt::avatar::Manager_263930)
GB_HOOK(0x140263a30, gt::avatar::Manager_263a30)
GB_HOOK(0x140263b20, gt::avatar::Invoke_263b20)
GB_HOOK(0x140263b30, gt::avatar::Invoke_263b30)
GB_HOOK(0x140263b40, gt::avatar::Invoke_263b40)
GB_HOOK(0x140263c40, gt::avatar::Invoke_263c40)
