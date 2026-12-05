// Batch gt-0489 (index 488): gt-app functions at 0x14081ad10..0x140824692
// (world / tiles / rendering).  Translated from rebuild-asm/text/chunks/14081ad10.asm
// (cross-checked with out/cache/text.dis) and the ida-full Hex-Rays output.
//
// Most functions call std::function members of a context object (libstdc++
// layout: 16 bytes _Any_data, +0x10 _M_manager, +0x18 _M_invoker); an empty
// function throws through std::__throw_bad_function_call (0x140b99cb0).
//
// 0x14081ee70 / 0x14081f290 / 0x140821e20 / 0x140821f30 / 0x14081ef70 use the
// game's "checked float" arithmetic: NaN operands are propagated explicitly
// (signalling NaNs are quietened, the first operand wins between two quiet
// NaNs, a signalling second operand wins over a quiet first one) and invalid
// operations produce the canonical quiet NaN read from .rdata 0x140cbdeac
// (0x7fc00000) instead of the x86 default NaN.
//
// The five large bodies (0x14081ad10, 0x14081f410, 0x140821530, 0x140822690,
// 0x140823020) are not part of this pre-conversion pass; see the manifest.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
[[noreturn]] void sub_140b99cb0();                                    // std::__throw_bad_function_call
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);                // std::__throw_out_of_range_fmt
void* sub_140af2120(std::uint64_t size);                              // __cxa_allocate_exception
void sub_140af2410(void* exc);                                        // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);  // __cxa_throw
void sub_140aa5ba0(void* exc, const char* what);                      // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* exc);                                        // std::logic_error::~logic_error
void sub_140ac6080(void* exc, const char* what);                      // std::invalid_argument(const char*)
void sub_140ac61e0(void* exc);                                        // std::invalid_argument::~invalid_argument
void sub_140af1ff0(void* p, std::uint64_t size);                      // operator delete(void*, size_t)
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
void sub_140acf650(void* str);                                        // string::_M_dispose
void sub_1400883a0(void* str, const char* data, std::uint64_t len);   // string construct from (data, len)
int memcmp(const void* a, const void* b, std::size_t n);              // import thunk 0x1409e1468
void* sub_1407e3b80(void* out, void* rect);                           // gb_rectangle_bounds
std::uint64_t sub_14079c0b0(std::uint32_t w, std::uint32_t h, std::uint64_t tiles, float x, float y);
std::uint64_t sub_14079bfb0(std::uint32_t w, std::uint32_t h, std::uint64_t tiles, std::uint32_t x,
                            std::uint32_t y);
void sub_14079fea0(void* world, void* rect, void* out_vec, void* fn);
std::uint8_t sub_140886910(void* tile, void* fns);
void sub_140b717c0(void* fns);  // out-of-line destructor of the three-std::function aggregate
std::uint32_t sub_14073e870(void* p);
void sub_14073e880(void* p, std::uint32_t v);
std::int32_t sub_14073eba0(void* item, std::uint64_t a2);
std::uint64_t sub_1407d56e0(void* tile, std::uint16_t fg);
}

namespace gt::world {

namespace {

template <typename T>
inline T& F(void* base, std::size_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
}

inline char* At(void* base, std::size_t off) { return static_cast<char*>(base) + off; }

// Invoker of the std::function whose _M_manager is at mgr_off (invoker at +8),
// after the emptiness check.
template <typename Sig>
inline Sig* Inv(void* base, std::size_t mgr_off) {
    if (F<void*>(base, mgr_off) == nullptr) sub_140b99cb0();
    return reinterpret_cast<Sig*>(F<void*>(base, mgr_off + 8));
}

struct ExcGuard {
    void* exc;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(exc);
    }
};

// throw std::logic_error(msg); typeinfo pointer read from 0x140d06a10
[[noreturn]] void ThrowLogicError(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard guard{exc, true};
        sub_140aa5ba0(exc, msg);
        guard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// throw std::invalid_argument(msg); typeinfo pointer read from 0x140d06aa0
[[noreturn]] void ThrowInvalidArgument(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard guard{exc, true};
        sub_140ac6080(exc, msg);
        guard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// libstdc++ std::function storage
using FnManager = void (*)(void* dst, const void* src, int op);
struct Fn {
    std::uint8_t storage[16];
    FnManager manager;
    void* invoker;
};
static_assert(sizeof(Fn) == 0x20);

// GCC __cxx11 std::string layout
struct Str {
    char* ptr;
    std::uint64_t len;
    union {
        std::uint64_t cap;
        char buf[16];
    };
};
static_assert(sizeof(Str) == 0x20);

inline std::uint32_t Bits(float f) {
    std::uint32_t u;
    std::memcpy(&u, &f, 4);
    return u;
}
inline float FromBits(std::uint32_t u) {
    float f;
    std::memcpy(&f, &u, 4);
    return f;
}
inline float CanonicalNaN() { return GB_G(float, 0x140cbdeac); }

inline bool IsSpecial(std::uint32_t u) { return (~u & 0x7f800000u) == 0; }
inline bool IsNaN(std::uint32_t u) { return IsSpecial(u) && (u & 0x7fffffu) != 0; }
inline bool IsInf(std::uint32_t u) { return (u & 0x7fffffffu) == 0x7f800000u; }

// Explicit NaN propagation shared by the checked operations.
inline bool PropagateNaN(float a, float b, float* out) {
    const std::uint32_t A = Bits(a);
    const std::uint32_t D = Bits(b);
    if (IsNaN(A)) {
        if ((A & 0x400000u) == 0) {
            *out = FromBits(A | 0x400000u);
        } else if (IsNaN(D) && (D & 0x400000u) == 0) {
            *out = FromBits(D | 0x400000u);
        } else {
            *out = a;
        }
        return true;
    }
    if (IsNaN(D)) {
        *out = (D & 0x400000u) != 0 ? b : FromBits(D | 0x400000u);
        return true;
    }
    return false;
}

// checked a + b (inf + -inf -> canonical NaN)
inline float CheckedAdd(float a, float b) {
    float r;
    if (PropagateNaN(a, b, &r)) return r;
    const std::uint32_t A = Bits(a);
    const std::uint32_t D = Bits(b);
    if (IsInf(A) && IsInf(D) && A != D) return CanonicalNaN();
    return a + b;
}

// checked a * b (0 * inf -> canonical NaN)
inline float CheckedMul(float a, float b) {
    float r;
    if (PropagateNaN(a, b, &r)) return r;
    const std::uint32_t A = Bits(a) & 0x7fffffffu;
    const std::uint32_t D = Bits(b) & 0x7fffffffu;
    if ((A == 0x7f800000u && D == 0) || (D == 0x7f800000u && A == 0)) return CanonicalNaN();
    return a * b;
}

inline std::uint64_t VecCount(char* begin, char* end, std::uint64_t magic) {
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(end - begin) >> 3) * magic;
}

constexpr std::uint64_t kMagic118 = 0xaf8af8af8af8af8bull;  // 1 / 0x118 (item record)
constexpr std::uint64_t kMagicF8 = 0xef7bdef7bdef7bdfull;   // 1 / 0xf8 (world tile)

inline const char* RangeFmt(std::uint64_t va) { return GB_GP(const char, va); }

}  // namespace

// ---------------------------------------------------------------- 0x14081ea00
// Collision test of a tile rectangle (grown by a per-id padding) against the
// candidate list returned by 0x14079fea0.
std::uint32_t sub_14081ea00(std::int32_t id, std::uint64_t key, char* ctx) {
    char* r = Inv<char*(void*)>(ctx, 0x10)(ctx);
    const float x = F<float>(r, 0x28);
    const float y = F<float>(r, 0x2c);
    const float w = F<float>(r, 0x30);
    const float h = F<float>(r, 0x34);
    float pad;
    if (id == 0x12) {
        pad = Inv<float(void*)>(ctx, 0x30)(At(ctx, 0x20));
    } else if (static_cast<std::uint32_t>(id - 0x12ec) <= 4) {
        char* r2 = Inv<char*(void*)>(ctx, 0x10)(ctx);
        if (F<std::uint16_t>(r2, 0x16) != 0x12e8) return 2;
        pad = Inv<float(void*)>(ctx, 0x50)(At(ctx, 0x40)) + GB_G(float, 0x140cbdea8);
    } else {
        pad = Inv<float(void*)>(ctx, 0x50)(At(ctx, 0x40));
    }
    const float x1 = w + x;
    const float y1 = h + y;
    float rect[4] = {x - pad, y - pad, pad + x1, pad + y1};
    if (F<void*>(ctx, 0x90) != nullptr) F<void (*)(void*, float*)>(ctx, 0x98)(At(ctx, 0x80), rect);
    char* world = Inv<char*(void*)>(ctx, 0x70)(At(ctx, 0x60));

    struct Vec {
        std::uint64_t* begin;
        std::uint64_t* end;
        std::uint64_t* cap;
        ~Vec() {
            if (begin != nullptr)
                sub_140af1ff0(begin, static_cast<std::uint64_t>(reinterpret_cast<char*>(cap) -
                                                                reinterpret_cast<char*>(begin)));
        }
    } vec{nullptr, nullptr, nullptr};
    {
        struct FnHolder {
            Fn fn;
            ~FnHolder() {
                if (fn.manager != nullptr) fn.manager(&fn, &fn, 3);
            }
        } holder{};
        float copy[4] = {rect[0], rect[1], rect[2], rect[3]};
        sub_14079fea0(world, copy, &vec, &holder.fn);
    }
    std::uint32_t found = 0;
    for (std::uint64_t* p = vec.begin; p != vec.end; ++p) found |= (*p == key) ? 1u : 0u;

    char* r3 = Inv<char*(void*)>(ctx, 0x10)(ctx);
    std::uint32_t result;
    if (id == 0xe78 || id == 0x10bc)
        result = 1;
    else
        result = found | F<std::uint8_t>(r3, 0x7b);
    return result;
}

// ---------------------------------------------------------------- 0x14081edd0
std::uint64_t sub_14081edd0(char* self) {
    std::uint64_t v = Inv<std::uint64_t(void*)>(self, 0x70)(At(self, 0x60));
    std::int32_t i = Inv<std::int32_t(void*, std::uint64_t*)>(self, 0x110)(At(self, 0x100), &v);
    return Inv<std::uint64_t(void*, std::int32_t*)>(self, 0x130)(At(self, 0x120), &i);
}

// ---------------------------------------------------------------- 0x14081ee40
std::uint64_t sub_14081ee40(char* fn, char* obj) {
    std::int32_t v = F<std::int32_t>(obj, 4);
    return Inv<std::uint64_t(void*, std::int32_t*)>(fn, 0x10)(fn, &v);
}

// ---------------------------------------------------------------- 0x14081ee70
float CheckedMul_14081ee70(float a, float b) { return CheckedMul(a, b); }

// ---------------------------------------------------------------- 0x14081ef70
// Tile under the centre of a rectangle.
std::uint64_t sub_14081ef70(void* rect, char* ctx) {
    std::uint32_t bounds[4];
    sub_1407e3b80(bounds, rect);
    char* map = Inv<char*(void*)>(ctx, 0xb0)(At(ctx, 0xa0));
    const float half = GB_G(float, 0x140cbddd4);
    const float x0 = FromBits(bounds[0]);
    const float y0 = FromBits(bounds[1]);
    const float x1 = FromBits(bounds[2]);
    const float y1 = FromBits(bounds[3]);
    const float tx = (x1 - x0) * half;
    const float cx = CheckedAdd(x0, tx);
    const float ty = (y1 - y0) * half;
    const float cy = CheckedAdd(y0, ty);
    return sub_14079c0b0(F<std::uint32_t>(map, 0), F<std::uint32_t>(map, 4), F<std::uint64_t>(map, 8), cx, cy);
}

// ---------------------------------------------------------------- 0x14081f290
float sub_14081f290(char* base, std::uint32_t off) {
    const float m = GB_G(float, 0x140cbdeb0) * F<float>(base, static_cast<std::uint32_t>(off + 0xc));
    const float v = F<float>(base, off);
    return CheckedAdd(v, m);
}

// ---------------------------------------------------------------- 0x14081f3a0
std::uint32_t sub_14081f3a0(char* obj, char* ctx) {
    char* items = Inv<char*(void*)>(ctx, 0x30)(At(ctx, 0x20));
    const std::uint64_t idx = F<std::uint16_t>(obj, 0x14);
    char* begin = F<char*>(items, 8);
    const std::uint64_t n = VecCount(begin, F<char*>(items, 0x10), kMagic118);
    if (idx >= n) sub_140b99ad0(RangeFmt(0x140cbceb8), idx, n);
    return F<std::uint32_t>(begin + idx * 0x118, 4);
}

// ---------------------------------------------------------------- 0x140820f10
std::uint32_t sub_140820f10(std::int16_t id, std::uint8_t a, std::uint8_t b) {
    if (a == 0 && b == 0) return 0;
    std::uint32_t r = id == 0x694;
    r |= id == 0x778;
    r |= id == 0x115e;
    r |= id == 0x1182;
    return r;
}

// ---------------------------------------------------------------- 0x140820f50
// Respawn reset.
void sub_140820f50(char* self, char* senders) {
    if (F<std::int32_t>(self, 0xf0) == 0) {
        char* flags = At(self, 0xfc);
        std::uint32_t v = sub_14073e870(flags);
        v |= 0x2800;
        sub_14073e880(flags, v);
        char* node = F<char*>(senders, 0x10);
        if (node == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140cbd508));
        char* header = At(senders, 8);
        const std::uint32_t k = sub_14073e870(At(self, 0xf4));
        char* y = header;
        while (node != nullptr) {
            char* left = F<char*>(node, 0x10);
            char* right = F<char*>(node, 0x18);
            if (F<std::uint32_t>(node, 0x20) >= k) {
                y = node;
                node = left;
            } else {
                node = right;
            }
        }
        if (y == header || k < F<std::uint32_t>(y, 0x20)) ThrowInvalidArgument(GB_GP(const char, 0x140cbd508));
        char* sender = F<char*>(y, 0x28);
        if (sender == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140cbd508));
        F<std::uint8_t>(sender, 0x80) = 1;
    }
    if (F<void*>(self, 0x15b8) == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140cbd530));

    struct ByteStore {
        std::uint16_t off;
        std::uint8_t value;
    };
    static constexpr ByteStore kStores[] = {
        {0xe24, 0x00}, {0xe58, 0x00}, {0xe59, 0x00}, {0xe5a, 0x00}, {0xe5b, 0x00}, {0xe54, 0x00},
        {0xe55, 0x00}, {0xe56, 0x00}, {0xe57, 0x00}, {0xe50, 0x00}, {0xe51, 0x00}, {0xe52, 0x00},
        {0xe53, 0x00}, {0xe4c, 0x00}, {0xe4d, 0x00}, {0xe4e, 0x00}, {0xe4f, 0x00}, {0xe48, 0x00},
        {0xe49, 0x00}, {0xe4a, 0x00}, {0xe4b, 0x00}, {0xe44, 0x00}, {0xe45, 0x00}, {0xe46, 0x00},
        {0xe47, 0x00}, {0xec0, 0x0a}, {0xec1, 0xd7}, {0xec2, 0x23}, {0xec3, 0x3c}, {0xec4, 0x0a},
        {0xec5, 0xd7}, {0xec6, 0x23}, {0xec7, 0x3c},
    };
    for (const ByteStore& s : kStores) {
        char* t = F<char*>(self, 0x27c0);
        if (t == nullptr) t = At(self, 0x15c0);
        F<std::uint8_t>(t, s.off) = s.value;
    }
    char* t = F<char*>(self, 0x27c0);
    if (t == nullptr) t = At(self, 0x15c0);
    if (F<std::uint16_t>(t, 0) == 0x12d4) F<std::uint8_t>(t, 0x115c) = 1;
}

// ---------------------------------------------------------------- 0x140821370
std::uint64_t sub_140821370(char* self) {
    std::uint64_t arg = Inv<std::uint64_t(void*)>(self, 0x10)(self);
    Str s;
    s.ptr = s.buf;
    std::memcpy(s.buf, "LoadingMessage", 15);
    s.len = 14;
    std::uint64_t key = arg;
    std::uint64_t p = Inv<std::uint64_t(void*, std::uint64_t*, Str*)>(self, 0x30)(At(self, 0x20), &key, &s);
    if (s.ptr != s.buf) sub_140af1ff0(s.ptr, s.cap + 1);
    if (p == 0) return 0;

    Str s2;
    {
        struct StrGuard {
            Str* s;
            ~StrGuard() {
                if (s != nullptr) sub_140acf650(s);
            }
        } guard{nullptr};
        s2.ptr = s2.buf;
        std::uint64_t cap = 0x10;
        char* d = sub_140ad2550(&s2, &cap, 0);
        s2.ptr = d;
        s2.cap = cap;
        std::memcpy(d, GB_GP(const char, 0x140cbded0), 16);  // "AboutToBeDeleted"
        s2.ptr[cap] = 0;
        s2.len = cap;
        key = p;
        guard.s = &s2;
        Inv<void(void*, std::uint64_t*, Str*)>(self, 0x50)(At(self, 0x40), &key, &s2);
        guard.s = nullptr;
    }
    if (s2.ptr != s2.buf) sub_140af1ff0(s2.ptr, s2.cap + 1);

    std::int32_t i = Inv<std::int32_t(void*)>(self, 0x70)(At(self, 0x60));
    std::uint64_t q = p;
    std::uint8_t one = 1;
    std::int32_t ms = 0x258;
    std::int32_t zero = 0;
    return Inv<std::uint64_t(void*, std::uint64_t*, std::uint8_t*, std::int32_t*, std::int32_t*, std::int32_t*)>(
        self, 0x90)(At(self, 0x80), &q, &one, &ms, &zero, &i);
}

// ---------------------------------------------------------------- 0x140821d50
void sub_140821d50(std::uint16_t tile_pos, char* fns) {
    struct Query {
        std::uint8_t kind_00;
        std::uint8_t unknown_01[0x2b];
        std::uint8_t x_2c;
        std::uint8_t unknown_2d[3];
        std::uint64_t y_30;
        void* self_38;
        char* vec_begin_40;
        char* vec_end_48;
        char* vec_cap_50;
        ~Query() {
            if (vec_begin_40 != nullptr)
                sub_140af1ff0(vec_begin_40, static_cast<std::uint64_t>(vec_cap_50 - vec_begin_40));
        }
    } q;
    static_assert(offsetof(Query, x_2c) == 0x2c);
    static_assert(offsetof(Query, y_30) == 0x30);
    static_assert(offsetof(Query, vec_begin_40) == 0x40);
    std::memset(static_cast<void*>(&q), 0, sizeof(q));
    q.kind_00 = 7;
    q.x_2c = static_cast<std::uint8_t>(tile_pos);
    q.y_30 = static_cast<std::uint8_t>(tile_pos >> 8);
    q.self_38 = &q;
    std::uint64_t v = Inv<std::uint64_t(void*)>(fns, 0x10)(fns);
    Inv<void(void*, Query*, std::uint64_t*)>(fns, 0x30)(At(fns, 0x20), &q, &v);
}

// ---------------------------------------------------------------- 0x140821e20
// checked a - b / a * b / a / b; NaN result -> canonical NaN
float sub_140821e20(float a, float b, std::int32_t op) {
    float r;
    if (PropagateNaN(a, b, &r)) return r;
    if (op == 0)
        r = a - b;
    else if (op == 1)
        r = a * b;
    else
        r = a / b;
    if (r != r) r = CanonicalNaN();
    return r;
}

// ---------------------------------------------------------------- 0x140821f30
float sub_140821f30(float* a, float* b, char* ctx) {
    if (F<void*>(ctx, 0x308) != nullptr) F<void (*)(void*, float*, float*)>(ctx, 0x310)(At(ctx, 0x2f8), a, b);
    const float dx = sub_140821e20(a[0], b[0], 0);
    const float dy = sub_140821e20(a[1], b[1], 0);
    const float dy2 = sub_140821e20(dy, dy, 1);
    const float dx2 = sub_140821e20(dx, dx, 1);
    const float r = CheckedAdd(dx2, dy2);
    if (0.0f > r) return GB_FNP(float(float), 0x1409e1580)(r);  // sqrtf import thunk
    return __builtin_sqrtf(r);
}

// ---------------------------------------------------------------- 0x1408220d0
bool sub_1408220d0(std::uint32_t item_index, char* ctx) {
    const std::uint64_t idx = item_index;
    char* r = Inv<char*(void*)>(ctx, 0xc0)(At(ctx, 0xb0));
    char* items = F<char*>(r, 8);
    if (items == nullptr) ThrowLogicError(GB_GP(const char, 0x140cbd584));
    char* begin = F<char*>(items, 8);
    std::uint64_t n = VecCount(begin, F<char*>(items, 0x10), kMagic118);
    if (idx >= n) sub_140b99ad0(RangeFmt(0x140cbceb8), idx, n);
    if (sub_14073eba0(begin + idx * 0x118, 0x1c) == 0x21) return true;
    r = Inv<char*(void*)>(ctx, 0xc0)(At(ctx, 0xb0));
    items = F<char*>(r, 8);
    if (items == nullptr) ThrowLogicError(GB_GP(const char, 0x140cbd584));
    begin = F<char*>(items, 8);
    n = VecCount(begin, F<char*>(items, 0x10), kMagic118);
    if (idx >= n) sub_140b99ad0(RangeFmt(0x140cbceb8), idx, n);
    return sub_14073eba0(begin + idx * 0x118, 0x1c) == 0x29;
}

// ---------------------------------------------------------------- 0x140822240
float sub_140822240(char* self) {
    auto tile = [self]() -> char* { return F<char*>(Inv<char*(void*)>(self, 0x10)(self), 8); };
    std::int32_t esi, edi, ebp, r13, r12;
    char* t = tile();
    if (F<std::uint16_t>(t, 0x2a) == 0xdfa) {
        esi = 5; edi = 6; ebp = 6; r13 = 6;
    } else {
        esi = 1; edi = 3; ebp = 5; r13 = 4;
    }
    t = tile();
    if (F<std::uint16_t>(t, 0x2a) == 0xed0) {
        edi = 6; ebp = 6; r12 = 6;
    } else {
        r12 = r13; r13 = esi;
    }
    t = tile();
    if (F<std::uint16_t>(t, 0x20) == 0xdf6) {
        esi = 6; edi = 6; ebp = 6;
    } else {
        esi = r12; r12 = r13;
    }
    t = tile();
    if (F<std::uint16_t>(t, 0x2a) == 0xd6) {
        esi = 6;
    } else {
        ebp = edi; edi = r12;
    }
    t = tile();
    if (F<std::uint16_t>(t, 0x2a) == 0xe60) {
        esi = 6;
    } else {
        ebp = edi;
    }
    edi = 6;
    t = tile();
    if (F<std::uint16_t>(t, 0x26) != 0xe70) {
        edi = esi;
        esi = ebp;
    }
    t = tile();
    if (F<std::uint16_t>(t, 0x20) != 0x12d4) edi = esi;
    char* cur = tile();

    struct Fns {
        Fn f[3];
        int state;  // 0..3 = copies made; 4 = whole aggregate
        ~Fns() {
            if (state == 4) {
                sub_140b717c0(f);
            } else {
                for (int k = state - 1; k >= 0; --k)
                    if (f[k].manager != nullptr) f[k].manager(&f[k], &f[k], 3);
            }
        }
    } fns;
    std::memset(static_cast<void*>(fns.f), 0, sizeof(fns.f));
    fns.state = 0;
    for (int k = 0; k < 3; ++k) {
        char* src = At(self, 0x278 + 0x20 * k);
        FnManager m = F<FnManager>(src, 0x10);
        std::memset(static_cast<void*>(&fns.f[k]), 0, sizeof(Fn));
        if (m != nullptr) {
            m(&fns.f[k], src, 2);
            fns.f[k].manager = F<FnManager>(src, 0x10);
            fns.f[k].invoker = F<void*>(src, 0x18);
        }
        fns.state = k + 1;
    }
    // f[0] = lambda capturing self (manager/invoker 0x140819470 / 0x140819560)
    Fn tmp = fns.f[0];
    std::memset(fns.f[0].storage, 0, 16);
    std::memcpy(fns.f[0].storage, &self, 8);
    fns.f[0].manager = GB_G(FnManager, 0x140cbdee8);
    fns.f[0].invoker = GB_GP(void, 0x140819560);
    if (tmp.manager != nullptr) tmp.manager(&tmp, &tmp, 3);

    fns.state = 4;
    const std::uint8_t hit = sub_140886910(cur, fns.f);
    fns.state = 3;
    return hit != 0 ? GB_G(float, 0x140cbdee4) : static_cast<float>(edi) * GB_G(float, 0x140cbdf10);
}

namespace {

// tile (0xf8 bytes) of the world tile vector at +0x68/+0x70
inline char* WorldTile(char* world, std::uint32_t index) {
    char* begin = F<char*>(world, 0x68);
    const std::uint64_t n = VecCount(begin, F<char*>(world, 0x70), kMagicF8);
    const std::uint64_t i = index;
    if (i >= n) sub_140b99ad0(RangeFmt(0x140cbceb8), i, n);
    return begin + i * 0xf8;
}

inline std::uint64_t TileCoords(char* world, std::uint32_t index) {
    char* tile = WorldTile(world, index);
    const std::uint16_t pos = F<std::uint16_t>(tile, 0);
    float xy[2];
    xy[0] = static_cast<float>(static_cast<std::int32_t>(pos & 0xff)) * GB_G(float, 0x140cbdf10);
    xy[1] = static_cast<float>(static_cast<std::int32_t>(pos >> 8)) * GB_G(float, 0x140cbdf14);
    std::uint64_t r;
    std::memcpy(&r, xy, 8);
    return r;
}

}  // namespace

// ---------------------------------------------------------------- 0x140823b10
// Map-start position: walk the door list for the white door (or the door whose
// label matches `label`).  Returns two packed floats (x, y).
std::uint64_t sub_140823b10(char* list, char* label, char* ctx) {
    constexpr std::uint64_t kDefault = 0x4348000043480000ull;  // (200.0f, 200.0f)
    char* cur = F<char*>(list, 0);
    if (list == cur) return kDefault;
    char* cand = list;
    for (;;) {
        char* tile = WorldTile(list, F<std::uint32_t>(cur, 0x10));
        char* r = Inv<char*(void*)>(ctx, 0xc0)(At(ctx, 0xb0));
        char* items = F<char*>(r, 8);
        if (items == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140cbd668));
        char* ibegin = F<char*>(items, 8);
        const std::uint64_t id = F<std::uint16_t>(tile, 0x14);
        const std::uint64_t n = VecCount(ibegin, F<char*>(items, 0x10), kMagic118);
        if (id >= n) sub_140b99ad0(RangeFmt(0x140cbceb8), id, n);
        if ((F<std::uint8_t>(ibegin + id * 0x118, 0x36) & 2) == 0) {
            if (F<std::uint64_t>(label, 8) == 0) return TileCoords(list, F<std::uint32_t>(cur, 0x10));
            cand = cur;
        } else {
            tile = WorldTile(list, F<std::uint32_t>(cur, 0x10));
            if ((F<std::uint8_t>(tile, 0x1b) & 2) == 0 && F<std::uint16_t>(tile, 0x14) != 0x692 &&
                F<std::uint64_t>(label, 8) != 0) {
                if (F<std::uint8_t>(tile, 0xa0) == 0 && F<std::uint8_t>(tile, 0x1c) == 0)
                    ThrowInvalidArgument(GB_GP(const char, 0x140cbd690));
                Str s;
                s.ptr = s.buf;
                sub_1400883a0(&s, F<const char*>(tile, 0x80), F<std::uint64_t>(tile, 0x88));
                if (s.len == F<std::uint64_t>(label, 8) &&
                    (s.len == 0 || memcmp(s.ptr, F<const char*>(label, 0), s.len) == 0)) {
                    const std::uint64_t res = sub_1407d56e0(tile, F<std::uint16_t>(tile, 0));
                    sub_140acf650(&s);
                    return res;
                }
                if (s.ptr != s.buf) sub_140af1ff0(s.ptr, s.cap + 1);
            }
        }
        cur = F<char*>(cur, 0);
        if (cur == list) break;
    }
    if (cand == list) {
        if (list == F<char*>(list, 0)) return kDefault;
        if (F<void*>(ctx, 0x170) == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140cbd6b7));
        const char* fmt = GB_GP(const char, 0x140cbd6d8);  // "White door missing from map %s"
        std::uint64_t name = F<std::uint64_t>(list, 0x48);
        F<void (*)(void*, const char**, std::uint64_t*)>(ctx, 0x178)(At(ctx, 0x160), &fmt, &name);
        return kDefault;
    }
    return TileCoords(list, F<std::uint32_t>(cand, 0x10));
}

// ---------------------------------------------------------------- std::function managers of capture-less lambdas
#define GB489_MANAGER(NAME, TYPEINFO_VA)                                       \
    std::int32_t NAME(void** dst, void** src, std::int32_t op) {               \
        if (op == 0) {                                                         \
            *dst = GB_GP(void, TYPEINFO_VA);                                   \
            return 0;                                                          \
        }                                                                      \
        if (op == 1)                                                           \
            *dst = src;                                                        \
        else if (op == 2)                                                      \
            *dst = *src;                                                       \
        return 0;                                                              \
    }

// typeinfo for gt::WorldRenderer::DrawWater(...)::{lambda()#1}
GB489_MANAGER(DrawWaterLambda_Manager, 0x140cbef80)
// typeinfo for gt::ProcessTileWeAreDirectlyOverForTileEffects(...)::{lambda()#1}
GB489_MANAGER(ProcessTileEffectsLambda_Manager, 0x140cbef70)
// typeinfo for gt::PickVisualOnTheFlyBackground(...)::{lambda()#1}
GB489_MANAGER(PickVisualBackgroundLambda_Manager, 0x140cbef60)
// typeinfo for gt::PickVisualOnTheFlyProvider(...)::{lambda()#1}
GB489_MANAGER(PickVisualProviderLambda_Manager, 0x140cbef50)
// typeinfo for gt::(anonymous namespace)::acceptsSteam(...)::{lambda()#1}
GB489_MANAGER(AcceptsSteamLambda_Manager, 0x140cbec08)

#undef GB489_MANAGER

// ---------------------------------------------------------------- 0x140823fc0
std::uint64_t sub_140823fc0(std::uint64_t* p) { return *p; }

// ---------------------------------------------------------------- 0x140824010
std::uint64_t sub_140824010(char** functor) {
    char* f = *functor;
    std::uint64_t* r = Inv<std::uint64_t*(void*)>(f, 0x10)(f);
    return *r;
}

// ---------------------------------------------------------------- 0x140824040
std::uint64_t sub_140824040(char** functor) {
    char* f = F<char*>(*functor, 0x50);
    Inv<void(void*)>(f, 0x10)(f);
    f = F<char*>(*functor, 0x50);
    std::int32_t v = Inv<std::int32_t(void*)>(f, 0x30)(At(f, 0x20));
    f = F<char*>(*functor, 0x50);
    return Inv<std::uint64_t(void*, std::int32_t*)>(f, 0x50)(At(f, 0x40), &v);
}

// ---------------------------------------------------------------- 0x1408240a0
std::uint64_t sub_1408240a0(char** closure, std::uint64_t a2, std::int32_t a3, std::int32_t a4) {
    char* c = closure[0];
    std::uint64_t v = Inv<std::uint64_t(void*)>(c, 0x18)(At(c, 8));
    std::int32_t one_a = 1;
    std::uint64_t cap = reinterpret_cast<std::uint64_t>(closure[1]);
    c = closure[0];
    std::int32_t zero = 0;
    std::int32_t one_b = 1;
    std::uint64_t res =
        Inv<std::uint64_t(void*, std::uint64_t, std::uint64_t, std::uint64_t, std::int32_t*, std::int32_t*,
                          std::int32_t*)>(c, 0x38)(At(c, 0x28), v, cap, a2, &one_a, &zero, &one_b);
    if (res == 0) return 0;
    c = closure[0];
    std::uint64_t r = res;
    std::int32_t x = a3;
    std::int32_t y = a4;
    return Inv<std::uint64_t(void*, std::uint64_t*, std::int32_t*, std::int32_t*)>(c, 0x58)(At(c, 0x48), &r, &x,
                                                                                          &y);
}

// ---------------------------------------------------------------- 0x140824160
std::uint64_t sub_140824160(char* ctx, std::uint64_t a2) {
    std::uint64_t v = Inv<std::uint64_t(void*)>(ctx, 0x18)(At(ctx, 8));
    return Inv<std::uint64_t(void*, std::uint64_t, std::uint64_t)>(ctx, 0x258)(At(ctx, 0x248), v, a2);
}

// ---------------------------------------------------------------- 0x1408241b0
std::uint64_t sub_1408241b0(char** functor) {
    char* f = F<char*>(*functor, 0x88);
    if (f == nullptr) ThrowLogicError(GB_GP(const char, 0x140cbdf20));  // "sound background active clock owner unavailable"
    Inv<void(void*)>(f, 0x10)(f);
    f = F<char*>(*functor, 0x88);
    std::int32_t v = Inv<std::int32_t(void*)>(f, 0x30)(At(f, 0x20));
    f = F<char*>(*functor, 0x88);
    return Inv<std::uint64_t(void*, std::int32_t*)>(f, 0x50)(At(f, 0x40), &v);
}

// ---------------------------------------------------------------- 0x140824270
std::uint64_t sub_140824270(char** functor) {
    char* f = F<char*>(*functor, 0x88);
    if (f == nullptr) ThrowLogicError(GB_GP(const char, 0x140cbdf50));  // "provider active timing owner unavailable"
    Inv<void(void*)>(f, 0x10)(f);
    f = F<char*>(*functor, 0x88);
    std::int32_t v = Inv<std::int32_t(void*)>(f, 0x30)(At(f, 0x20));
    return Inv<std::uint64_t(void*, std::int32_t*)>(f, 0x50)(At(f, 0x40), &v);
}

// ---------------------------------------------------------------- 0x140824320
std::uint64_t sub_140824320(char* ctx) {
    char* r = Inv<char*(void*)>(ctx, 0x18)(At(ctx, 8));
    std::uint64_t world = F<std::uint64_t>(r, 8);
    if (world == 0) ThrowLogicError(GB_GP(const char, 0x140cbdf79));  // "tile info world unavailable"
    return world;
}

// ---------------------------------------------------------------- 0x1408243a0
std::uint64_t sub_1408243a0(char* ctx) {
    std::uint64_t r = Inv<std::uint64_t(void*)>(ctx, 0x50)(At(ctx, 0x40));
    if (r == 0) ThrowLogicError(GB_GP(const char, 0x140cbdf98));  // "original tile extra dereference unavailable"
    return r;
}

// ---------------------------------------------------------------- 0x140824410
bool sub_140824410(char** closure, std::int32_t a2, std::int32_t a3) {
    char* c = closure[0];
    if (F<void*>(c, 0x198) == nullptr || F<void*>(c, 0x1b8) == nullptr)
        ThrowLogicError(GB_GP(const char, 0x140cbdfc4));  // "adventure owner unavailable"
    std::int32_t v = a2;
    using Pred = std::int32_t(void*, char*, std::int32_t*);
    if (F<Pred*>(c, 0x1a0)(At(c, 0x188), closure[1], &v) != 1) return false;
    c = closure[0];
    char* cap = closure[1];
    v = a3;
    return Inv<Pred>(c, 0x1b8)(At(c, 0x1a8), cap, &v) == 0;
}

// ---------------------------------------------------------------- 0x1408244e0
void sub_1408244e0(char** self) {
    char** pair = reinterpret_cast<char**>(self[0]);
    char* ctx = pair[0];
    char* cap = pair[1];
    std::uint64_t v = Inv<std::uint64_t(void*)>(ctx, 0x18)(At(ctx, 8));
    Inv<void(void*, std::uint64_t, char*)>(ctx, 0x258)(At(ctx, 0x248), v, cap);
    const std::uint16_t val = F<std::uint16_t>(*reinterpret_cast<char**>(self[2]), 2);
    char* obj = self[1];
    F<std::uint16_t>(obj, 0x1a0) = val;
    F<std::uint16_t>(obj, 0x1a2) = 0;
}

// ---------------------------------------------------------------- 0x140824550
std::uint64_t sub_140824550(char** self) {
    char* obj = self[0];
    F<std::uint16_t>(obj, 0x1a0) = F<std::uint16_t>(*reinterpret_cast<char**>(self[1]), 2);
    F<std::uint16_t>(obj, 0x1a2) = 0;
    char** pair = reinterpret_cast<char**>(self[2]);
    char* ctx = pair[0];
    char* cap = pair[1];
    std::uint64_t v = Inv<std::uint64_t(void*)>(ctx, 0x18)(At(ctx, 8));
    return Inv<std::uint64_t(void*, std::uint64_t, char*)>(ctx, 0x258)(At(ctx, 0x248), v, cap);
}

// ---------------------------------------------------------------- 0x1408245c0
std::uint32_t sub_1408245c0(char** self) {
    char* f = self[0];
    char* items = Inv<char*(void*)>(f, 0x10)(f);
    const std::uint64_t idx = F<std::uint16_t>(self[1], 0x14);
    char* begin = F<char*>(items, 8);
    const std::uint64_t n = VecCount(begin, F<char*>(items, 0x10), kMagic118);
    if (idx >= n) sub_140b99ad0(RangeFmt(0x140cbdfe0), idx, n);
    return F<std::uint32_t>(begin + idx * 0x118, 4);
}

// ---------------------------------------------------------------- 0x140824630
// The original loads *(*(self + 0xa0) + 0x30) into rdx before invoking the
// argument-less std::function; it is passed through unchanged.
std::uint64_t sub_140824630(char** self, std::uint16_t** pos, std::int32_t dx, std::int32_t dy) {
    const std::uint64_t junk = F<std::uint64_t>(self[20], 0x30);
    const std::uint16_t p = **pos;
    char* f = self[0];
    char* map = Inv<char*(void*, std::uint64_t)>(f, 0x30)(At(f, 0x20), junk);
    const std::uint32_t lo = p & 0xff;
    const std::uint32_t hi = p >> 8;
    return sub_14079bfb0(F<std::uint32_t>(map, 0), F<std::uint32_t>(map, 4), F<std::uint64_t>(map, 8),
                         lo + static_cast<std::uint32_t>(dx), hi + static_cast<std::uint32_t>(dy));
}

}  // namespace gt::world

GB_HOOK(0x14081ea00, gt::world::sub_14081ea00)
GB_HOOK(0x14081edd0, gt::world::sub_14081edd0)
GB_HOOK(0x14081ee40, gt::world::sub_14081ee40)
GB_HOOK(0x14081ee70, gt::world::CheckedMul_14081ee70)
GB_HOOK(0x14081ef70, gt::world::sub_14081ef70)
GB_HOOK(0x14081f290, gt::world::sub_14081f290)
GB_HOOK(0x14081f3a0, gt::world::sub_14081f3a0)
// GB_HOOK(0x140820f10, gt::world::sub_140820f10)  // wave16: duplicate of src/gt/pilot/pilot.cpp, pilot version kept
GB_HOOK(0x140820f50, gt::world::sub_140820f50)
GB_HOOK(0x140821370, gt::world::sub_140821370)
GB_HOOK(0x140821d50, gt::world::sub_140821d50)
GB_HOOK(0x140821e20, gt::world::sub_140821e20)
GB_HOOK(0x140821f30, gt::world::sub_140821f30)
GB_HOOK(0x1408220d0, gt::world::sub_1408220d0)
GB_HOOK(0x140822240, gt::world::sub_140822240)
GB_HOOK(0x140823b10, gt::world::sub_140823b10)
GB_HOOK(0x140823ec0, gt::world::DrawWaterLambda_Manager)
GB_HOOK(0x140823f00, gt::world::ProcessTileEffectsLambda_Manager)
GB_HOOK(0x140823f40, gt::world::PickVisualBackgroundLambda_Manager)
GB_HOOK(0x140823f80, gt::world::PickVisualProviderLambda_Manager)
GB_HOOK(0x140823fc0, gt::world::sub_140823fc0)
GB_HOOK(0x140823fd0, gt::world::AcceptsSteamLambda_Manager)
GB_HOOK(0x140824010, gt::world::sub_140824010)
GB_HOOK(0x140824040, gt::world::sub_140824040)
GB_HOOK(0x1408240a0, gt::world::sub_1408240a0)
GB_HOOK(0x140824160, gt::world::sub_140824160)
GB_HOOK(0x1408241b0, gt::world::sub_1408241b0)
GB_HOOK(0x140824270, gt::world::sub_140824270)
GB_HOOK(0x140824320, gt::world::sub_140824320)
GB_HOOK(0x1408243a0, gt::world::sub_1408243a0)
GB_HOOK(0x140824410, gt::world::sub_140824410)
GB_HOOK(0x1408244e0, gt::world::sub_1408244e0)
GB_HOOK(0x140824550, gt::world::sub_140824550)
GB_HOOK(0x1408245c0, gt::world::sub_1408245c0)
GB_HOOK(0x140824630, gt::world::sub_140824630)
