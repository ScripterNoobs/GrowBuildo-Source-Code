// Batch gt-0458 (index 457): 0x140793350 .. 0x140798716.
//
// Pre-conversion pass. Contents:
//   * tile icon cache of the world renderer (0x140793350, 0x1407958a0): a
//     std::vector<void*> of icon textures at +0xe8 indexed by foreground item
//     id, filled through std::function members of the owner
//     (+0x08 path lookup, +0x48 texture load, +0x68 texture configure,
//     +0x88 icon size, +0xc8 missing-item report);
//   * small tile/clock helpers (0x1407939c0 .. 0x140793b50);
//   * the damage feedback lambdas (0x140793c00, 0x1407941d0) that play
//     "audio/ouch.wav" / "audio/burn.wav" and spawn particles;
//   * trampoline / bouncy tile callbacks (0x140794720, 0x140794d50) and the
//     tile growth clock (0x1407953a0, 0x140795790);
//   * std::function managers / invokers of lambdas whose names come from the
//     typeinfo objects the managers return (gt::HandleOrdinaryPlacement,
//     gt::ApplyItemEffect, gt::GetTileWeAreStandingOn, gt::UpdateFromNetAvatar,
//     gt::AvatarClothingOwner::BindActorHandoff).
//
// All objects are opaque here (layout: GB_FIELD by observed offset).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_457_types.hpp"

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* e);                                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);   // __cxa_throw
void sub_140ac6080(void* e, const char* what);                    // std::runtime_error::runtime_error
void sub_140ac61e0(void* e);                                      // std::runtime_error::~runtime_error
void sub_140aa5ba0(void* e, const char* what);                    // std::logic_error::logic_error
void sub_140aa5e20(void* e);                                      // std::logic_error::~logic_error
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);            // std::__throw_out_of_range_fmt
[[noreturn]] void sub_140b99a30(const char* what);                // std::__throw_length_error
void sub_1400057b0(void* ctrl);                                   // _Sp_counted_base::_M_release

void sub_140088440(void* str, const char* beg, const char* end);  // string::_M_construct<const char*>
void sub_140075c40(void* str, const char* s, void* alloc);        // string(const char*, const allocator&)
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t n1, const char* s,
                    std::uint64_t n2);                            // string::_M_replace
void* sub_140ad2390(void* str, const char* s, std::uint64_t n);   // string::_M_append

void* sub_140793310(void* db, std::int32_t id);                   // item record by id (stride 0x118)
void sub_14073ed60(void* out_str, void* item);                    // item texture file name
void sub_140741100(void* out_str, void* item);                    // item name
std::uint32_t sub_14073eba0(void* item, std::uint64_t field);     // item scalar field
std::uint32_t sub_14073e870(void* p);                             // packed uint32 read
void sub_14073e880(void* p, std::uint32_t v);                     // packed uint32 write
void sub_1407ca810(void* base, std::uint32_t off, std::uint32_t v);
std::uint32_t sub_1407ca770(void* base, std::uint32_t off);
std::uint64_t sub_14077abe0(void* self, std::int32_t a, float f0, float f1, float f2, float f3, float f4,
                            std::int32_t b, void* p, std::uint64_t zero);
void sub_140793350(void* self, std::uint32_t id);
void sub_1407946b0(void* tile, std::int32_t add, void* clock_fn);
void sub_140794720(void* self, std::int32_t item_id, std::uint32_t x, std::uint32_t y, void* ctx);
void sub_1407953a0(void* tile, void* clock_fn);
float sub_1401911b0(float a, float b);
void sub_14078e640(void* ctx, float a, float b);
}
float gb_atan2f(float y, float x) __asm__("atan2f");  // CRT import thunk 0x1409e14d0
float gb_cosf(float x) __asm__("cosf");               // CRT import thunk 0x1409e14f0
float gb_sinf(float x) __asm__("sinf");               // CRT import thunk 0x1409e1570

namespace gt::world {
namespace {

using gt::b457::FnInv;
using gt::b457::FnSet;

// libstdc++ std::__cxx11::basic_string layout.
struct Str {
    char* p;
    std::uint64_t len;
    union {
        char buf[16];
        std::uint64_t cap;
    };
};
static_assert(sizeof(Str) == 0x20);

inline void Dispose(Str* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

struct StrGuard {
    Str* s;
    ~StrGuard() { Dispose(s); }
};

inline void InitEmpty(Str* s) {
    s->p = s->buf;
    s->len = 0;
    s->buf[0] = 0;
}

// Inlined string move construction from a temporary returned by reference.
inline void MoveFrom(Str* dst, Str* src) {
    dst->p = dst->buf;
    if (src->p == src->buf) {
        std::memcpy(dst->buf, src->buf, (src->len + 1) & 0x3f);
    } else {
        dst->p = src->p;
        dst->cap = src->cap;
    }
    dst->len = src->len;
    src->len = 0;
    src->buf[0] = 0;
    src->p = src->buf;
}

struct ExcGuard {
    void* e;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(e);
    }
};

[[noreturn]] void ThrowRuntime(const char* msg) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e, true};
        sub_140ac6080(e, msg);
        g.armed = false;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

[[noreturn]] void ThrowLogic(const char* msg) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e, true};
        sub_140aa5ba0(e, msg);
        g.armed = false;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

inline char* P(void* p) { return static_cast<char*>(p); }

// The pointer variable at 0x140d055c0 points at the global tile origin word.
inline std::uint16_t* OriginWord() { return GB_G(std::uint16_t*, 0x140d055c0); }

// std::function<int()> invocation with the bad_function_call check.
inline std::uint32_t CallU32(void* fn) {
    if (!FnSet(fn)) sub_140b99cb0();
    return FnInv<std::uint32_t(void*)>(fn)(fn);
}

inline void* VecBegin(void* self) { return GB_FIELD(void*, self, 0xe8); }
inline std::uint64_t VecSize(void* self) {
    return static_cast<std::uint64_t>(GB_FIELD(char*, self, 0xf0) - GB_FIELD(char*, self, 0xe8)) >> 3;
}

// Callback at +0xc8: (const bool& found, const int& id, const std::string& name).
inline void ReportMissing(char* self, bool found, std::int32_t id, Str* name) {
    bool b = found;
    std::int32_t i = id;
    FnInv<void(void*, bool*, std::int32_t*, Str*)>(self + 0xc8)(self + 0xc8, &b, &i, name);
}

}  // namespace

// 0x140793350: load the icon texture of item `id` into slot id+1 of the icon
// vector (falls back to slot id when the load fails).
void IconCacheLoadIcon(void* self_, std::uint16_t id) {
    char* self = P(self_);
    const std::uint32_t uid = id;
    void* item = sub_140793310(GB_FIELD(void*, self, 0), static_cast<std::int32_t>(uid));
    if (item == nullptr) {
        if (!FnSet(self + 0xc8)) return;
        Str name;
        InitEmpty(&name);
        StrGuard gn{&name};
        ReportMissing(self, true, static_cast<std::int32_t>(uid), &name);
        return;
    }
    Str file;  // 0x70
    sub_14073ed60(&file, item);
    StrGuard gfile{&file};
    if (!FnSet(self + 0x28)) sub_140b99cb0();
    Str ext;  // 0x50
    FnInv<void(Str*, void*, Str*)>(self + 0x28)(&ext, self + 0x28, &file);
    StrGuard gext{&ext};

    void** slot;
    {
        std::uint64_t idx = static_cast<std::uint16_t>(uid + 1);
        std::uint64_t size = VecSize(self);
        if (idx >= size)
            sub_140b99ad0(GB_GP(const char, 0x140cacbd0), idx, size);
        std::uint64_t n = static_cast<std::uint32_t>(static_cast<std::uint32_t>(file.len) - 1 -
                                                     static_cast<std::uint32_t>(ext.len));
        slot = static_cast<void**>(VecBegin(self)) + idx;
        if (n > file.len) n = file.len;
        Str base;  // 0x110
        base.p = base.buf;
        sub_140088440(&base, file.p, file.p + n);
        StrGuard gbase{&base};
        Str* r = static_cast<Str*>(sub_140acf670(&base, 0, 0, GB_GP(const char, 0x140cacc1a), 5));
        Str s1;  // 0xf0
        MoveFrom(&s1, r);
        StrGuard g1{&s1};
        if (static_cast<std::uint64_t>(s1.len + 0x8000000000000007ull) <= 5)
            sub_140b99a30(GB_GP(const char, 0x140caca7e));
        r = static_cast<Str*>(sub_140ad2390(&s1, GB_GP(const char, 0x140cacc20), 6));
        Str s2;  // 0xd0
        MoveFrom(&s2, r);
        StrGuard g2{&s2};
        if (0x7ffffffffffffffeull - s2.len < ext.len) sub_140b99a30(GB_GP(const char, 0x140caca7e));
        r = static_cast<Str*>(sub_140ad2390(&s2, ext.p, ext.len));
        Str s3;  // 0xb0
        MoveFrom(&s3, r);
        StrGuard g3{&s3};
        if (!FnSet(self + 0x08)) sub_140b99cb0();
        Str path;  // 0x90
        FnInv<void(Str*, void*, Str*)>(self + 0x08)(&path, self + 0x08, &s3);
        StrGuard gpath{&path};
        if (!FnSet(self + 0x48)) sub_140b99cb0();
        *slot = FnInv<void*(void*, Str*)>(self + 0x48)(self + 0x48, &path);
    }
    if (*slot == nullptr) {
        std::uint64_t idx = static_cast<std::uint16_t>(uid);
        std::uint64_t size = VecSize(self);
        if (idx >= size) sub_140b99ad0(GB_GP(const char, 0x140cacbd0), idx, size);
        *slot = static_cast<void**>(VecBegin(self))[idx];
        return;
    }
    void* tex = *slot;
    bool flag = false;
    if (!FnSet(self + 0x68)) sub_140b99cb0();
    FnInv<void(void*, void**, bool*)>(self + 0x68)(self + 0x68, &tex, &flag);
    if (sub_14073eba0(item, 0x28) - 1u > 8u) return;
    void* t = *slot;
    std::int32_t w = 32;
    std::int32_t h = 32;
    if (!FnSet(self + 0x88)) sub_140b99cb0();
    FnInv<void(void*, void**, std::int32_t*, std::int32_t*)>(self + 0x88)(self + 0x88, &t, &w, &h);
}
GB_HOOK(0x140793350, gt::world::IconCacheLoadIcon)

// 0x1407939c0: tile+0xf2 = origin + tile+0x14 + tile+0x1a
std::uint32_t TileUpdateKey(void* tile) {
    std::uint16_t v = static_cast<std::uint16_t>(GB_FIELD(std::uint16_t, tile, 0x1a) +
                                                 GB_FIELD(std::uint16_t, tile, 0x14));
    v = static_cast<std::uint16_t>(v + *OriginWord());
    GB_FIELD(std::uint16_t, tile, 0xf2) = v;
    return v;
}
GB_HOOK(0x1407939c0, gt::world::TileUpdateKey)

// 0x1407939e0
bool TileKeyDiffers(std::int16_t a, std::int16_t b, std::int16_t key) {
    std::uint16_t v = static_cast<std::uint16_t>(static_cast<std::uint16_t>(b) + *OriginWord());
    v = static_cast<std::uint16_t>(v + static_cast<std::uint16_t>(a));
    return v != static_cast<std::uint16_t>(key);
}
GB_HOOK(0x1407939e0, gt::world::TileKeyDiffers)

// 0x140793a00: set tile+0x14 and recompute tile+0xf2; returns the origin pointer.
std::uint16_t* TileSetLow(void* tile, std::int16_t v) {
    std::uint16_t* o = OriginWord();
    GB_FIELD(std::int16_t, tile, 0x14) = v;
    std::uint16_t k = static_cast<std::uint16_t>(static_cast<std::uint16_t>(v) + *o);
    k = static_cast<std::uint16_t>(k + GB_FIELD(std::uint16_t, tile, 0x1a));
    GB_FIELD(std::uint16_t, tile, 0xf2) = k;
    return o;
}
GB_HOOK(0x140793a00, gt::world::TileSetLow)

namespace {
// clock() + int(-0.5 * jitter[3] + jitter[0]) with saturation; jitter
// defaults to the table behind the pointer variable at 0x140d05260.
inline std::uint32_t ClockWithJitter(char* clock_fn) {
    std::uint32_t t = FnInv<std::uint32_t(void*)>(clock_fn)(clock_fn);
    float* j = GB_FIELD(float*, clock_fn, 0x40);
    if (j == nullptr) j = GB_G(float*, 0x140d05260);
    float v = -0.5f * j[3];
    v = v + j[0];
    if (v == v) {
        if (v >= 2147483648.0f)
            t += 0x7fffffffu;
        else if (-2147483648.0f >= v)
            t += 0x80000000u;
        else
            t += static_cast<std::uint32_t>(static_cast<std::int32_t>(v));
    }
    return t;
}
}  // namespace

// 0x140793a20: returns 0 while clock() < self+0xe0, else re-arms self+0xe0.
std::int32_t TimerElapsedRearm(void* self, void* clock_fn) {
    std::uint32_t due = GB_FIELD(std::uint32_t, self, 0xe0);
    char* fn = P(clock_fn);
    if (!FnSet(fn)) sub_140b99cb0();
    if (FnInv<std::uint32_t(void*)>(fn)(fn) < due) return 0;
    if (!FnSet(fn)) sub_140b99cb0();
    GB_FIELD(std::uint32_t, self, 0xe0) = ClockWithJitter(fn);
    return 1;
}
GB_HOOK(0x140793a20, gt::world::TimerElapsedRearm)

// 0x140793ae0: initialise a 0x58-byte event record (kind 0x19).
void* InitEvent19(void* rec, float a, float b, float c, float d, std::int32_t v14, std::int32_t v8) {
    char* r = P(rec);
    std::memset(r + 0x10, 0, 16);
    std::memset(r, 0, 16);
    std::memset(r + 0x20, 0, 16);
    GB_FIELD(std::int32_t, r, 0x08) = v8;
    GB_FIELD(std::uint64_t, r, 0x30) = 0;
    GB_FIELD(void*, r, 0x38) = r;
    GB_FIELD(std::uint64_t, r, 0x40) = 0;
    GB_FIELD(std::uint64_t, r, 0x48) = 0;
    GB_FIELD(std::uint64_t, r, 0x50) = 0;
    GB_FIELD(std::uint8_t, r, 0x00) = 0x19;
    GB_FIELD(std::int32_t, r, 0x14) = v14;
    GB_FIELD(float, r, 0x18) = a;
    GB_FIELD(float, r, 0x1c) = b;
    GB_FIELD(float, r, 0x20) = c;
    GB_FIELD(float, r, 0x24) = d;
    return rec;
}
GB_HOOK(0x140793ae0, gt::world::InitEvent19)

// 0x140793b50: same as 0x140793a20 with an explicit due time; result to obj+0x2f0.
std::int32_t TimerElapsedRearmAt(std::uint32_t due, void* clock_fn, void* obj) {
    char* fn = P(clock_fn);
    if (!FnSet(fn)) sub_140b99cb0();
    if (FnInv<std::uint32_t(void*)>(fn)(fn) < due) return 0;
    if (!FnSet(fn)) sub_140b99cb0();
    GB_FIELD(std::uint32_t, obj, 0x2f0) = ClockWithJitter(fn);
    return 1;
}
GB_HOOK(0x140793b50, gt::world::TimerElapsedRearmAt)

namespace {
// "audio/burn.wav" / "audio/ouch.wav" as a local std::string (14 chars).
inline void MakeHurtSound(Str* s, bool burned) {
    const char* src = burned ? GB_GP(const char, 0x140cacc36) : GB_GP(const char, 0x140cacc27);
    s->p = s->buf;
    s->buf[14] = 0;
    s->len = 14;
    std::memcpy(s->buf, src, 8);
    std::memcpy(s->buf + 6, src + 6, 8);
}
}  // namespace

// 0x140793c00: damage feedback lambda (local avatar). cap[0] = avatar,
// cap[1] = context.
void DamageFeedbackLocal(void** cap, std::uint8_t burned) {
    Str snd;
    MakeHurtSound(&snd, burned != 0);
    StrGuard gs{&snd};
    char* ctx = P(cap[1]);
    if (FnSet(ctx + 0x88)) {
        char* av = P(cap[0]);
        float y = GB_FIELD(float, av, 0x2c);
        float x = GB_FIELD(float, av, 0x28);
        float ly = y;
        float lx = x;
        FnInv<void(void*, float*, float*, Str*)>(ctx + 0x88)(ctx + 0x88, &lx, &ly, &snd);
        Dispose(&snd);
        snd.p = snd.buf;
        ctx = P(cap[1]);
    }
    char* av = P(cap[0]);
    std::uint32_t flag;
    if (GB_FIELD(std::uint8_t, av, 0x78) == 0) {
        flag = static_cast<std::uint8_t>(burned ^ 1);
    } else {
        std::uint32_t d = GB_FIELD(std::uint32_t, av, 0x2cc);
        if (burned != 0) {
            GB_FIELD(std::uint32_t, av, 0x2cc) = d | 0x40;
            flag = 0;
        } else {
            GB_FIELD(std::uint32_t, av, 0x2cc) = d | 0x10000;
            flag = 1;
        }
    }
    char* tgt = GB_FIELD(char*, ctx, 0);
    if (GB_FIELD(std::uint8_t, tgt, 0x74) == 6) return;
    std::uint32_t ybits = GB_FIELD(std::uint32_t, ctx, 0x1c);
    std::uint8_t quiet = GB_FIELD(std::uint8_t, ctx, 0x20);
    std::uint32_t xbits = GB_FIELD(std::uint32_t, ctx, 0x18);
    float f14 = GB_FIELD(float, ctx, 0x14);
    void* emitter = GB_FIELD(void*, ctx, 0x08);
    std::uint32_t t = GB_FIELD(std::uint32_t, ctx, 0x10);
    GB_FIELD(std::uint8_t, tgt, 0x74) = 3;
    GB_FIELD(std::uint32_t, tgt, 0x24) = flag;
    GB_FIELD(std::uint32_t, tgt, 0x78) = 0;
    if (FnSet(ctx + 0xa8)) t = FnInv<std::uint32_t(void*)>(ctx + 0xa8)(ctx + 0xa8);
    GB_FIELD(std::uint32_t, tgt, 0x2c) = 0x8080ffffu;
    GB_FIELD(std::uint32_t, tgt, 0x28) = t + 400;
    if (burned != 0 || quiet != 0) return;
    float h = gt::b457::AddIeee(gt::b457::BitsF(xbits), gt::b457::BitsF(ybits)) * 0.5f;
    for (int i = 8; i != 0; --i)
        sub_14077abe0(emitter, 9, f14, h, 0.0f, 1.0f, 0.0f, 0, ctx + 0x28, 0);
}
GB_HOOK(0x140793c00, gt::world::DamageFeedbackLocal)

// 0x1407941d0: damage feedback lambda (net avatar). cap[0] = net avatar,
// cap[1] = context.
void DamageFeedbackNet(void** cap, std::uint8_t burned) {
    Str snd;
    MakeHurtSound(&snd, burned != 0);
    StrGuard gs{&snd};
    char* ctx = P(cap[1]);
    if (!FnSet(ctx + 0x10)) ThrowLogic(GB_GP(const char, 0x140cacc48));
    FnInv<void(void*, void*, Str*)>(ctx + 0x10)(ctx + 0x10, cap[0], &snd);
    Dispose(&snd);
    snd.p = snd.buf;

    char* av = P(cap[0]);
    if (sub_14073e870(av + 0xf0) == 0) {
        std::uint32_t bit = burned == 0 ? 0x10000u : 0x40u;
        std::uint32_t v = sub_14073e870(av + 0xfc);
        sub_14073e880(av + 0xfc, bit | v);
        av = P(cap[0]);
    }
    char* base = av + 0x15c0;
    char* r = GB_FIELD(char*, av, 0x27c0);
    if (r != nullptr) {
        if (GB_FIELD(std::uint8_t, r, 0xe24) == 6) return;
    } else {
        r = base;
        if (GB_FIELD(std::uint8_t, av, 0x23e4) == 6) return;
    }
    std::uint8_t flag = static_cast<std::uint8_t>(burned ^ 1);
    char* ctx2 = GB_FIELD(char*, P(cap[1]), 0x08);
    GB_FIELD(std::uint8_t, r, 0xe24) = 3;
    sub_1407ca810(base, 0xe28, flag);
    sub_1407ca810(base, 0xe2c, 0);
    char* tm = GB_FIELD(char*, ctx2, 0x150);
    if (tm == nullptr) ThrowLogic(GB_GP(const char, 0x140cacc70));
    if (!FnSet(tm)) sub_140b99cb0();
    FnInv<void(void*)>(tm)(tm);
    tm = GB_FIELD(char*, ctx2, 0x150);
    if (!FnSet(tm + 0x20)) sub_140b99cb0();
    std::uint32_t now = FnInv<std::uint32_t(void*)>(tm + 0x20)(tm + 0x20);
    tm = GB_FIELD(char*, ctx2, 0x150);
    std::uint32_t arg = now;
    if (!FnSet(tm + 0x40)) sub_140b99cb0();
    std::uint32_t w = FnInv<std::uint32_t(void*, std::uint32_t*)>(tm + 0x40)(tm + 0x40, &arg);
    sub_1407ca810(base, 0xe84, w + 400);
    sub_1407ca810(base, 0xe88, 0x8080ffffu);
    if (flag == 0) return;
    r = GB_FIELD(char*, av, 0x27c0);
    if (r == nullptr) r = base;
    if (GB_FIELD(std::uint8_t, r, 0xe11) != 0) return;
    for (int i = 8; i != 0; --i) {
        if (!FnSet(ctx2 + 0x80)) ThrowLogic(GB_GP(const char, 0x140cacc98));
        void* emitter = FnInv<void*(void*)>(ctx2 + 0x80)(ctx2 + 0x80);
        std::uint32_t rr = sub_1407ca770(base, 0xdf8);
        std::uint32_t ss = sub_1407ca770(base, 0xddc);
        std::uint32_t pp = sub_1407ca770(base, 0xdf0);
        float h = gt::b457::AddIeee(gt::b457::BitsF(pp), gt::b457::BitsF(rr)) * 0.5f;
        sub_14077abe0(emitter, 9, gt::b457::BitsF(ss), h, 0.0f, 1.0f, 0.0f, 0, ctx2 + 0xa8, 0);
    }
}
GB_HOOK(0x1407941d0, gt::world::DamageFeedbackNet)

// 0x1407946b0: tile+0xe8 = clock() + delay
void TileSetEffectTimer(void* tile, std::int32_t delay, void* clock_fn) {
    char* fn = P(clock_fn);
    if (!FnSet(fn)) ThrowRuntime(GB_GP(const char, 0x140caccc0));
    std::uint32_t t = FnInv<std::uint32_t(void*)>(fn)(fn);
    GB_FIELD(std::uint32_t, tile, 0xe8) = static_cast<std::uint32_t>(delay) + t;
}
GB_HOOK(0x1407946b0, gt::world::TileSetEffectTimer)

// 0x140794720: trampoline tile callback.
void TrampolineCallback(void* self_, std::int32_t item_id, std::uint32_t x, std::uint32_t y, void* ctx_) {
    char* self = P(self_);
    char* ctx = P(ctx_);
    char* map;
    if (FnSet(ctx + 0xe8))
        map = FnInv<char*(void*)>(ctx + 0xe8)(ctx + 0xe8);
    else
        map = GB_FIELD(char*, ctx, 0);
    char* tile = nullptr;
    if (static_cast<std::int32_t>(x | y) >= 0) {
        std::uint32_t w = GB_FIELD(std::uint32_t, map, 0x38);
        if (x < w && y < GB_FIELD(std::uint32_t, map, 0x3c)) {
            char* tb = GB_FIELD(char*, map, 0x68);
            std::uint64_t cnt = static_cast<std::uint64_t>((GB_FIELD(char*, map, 0x70) - tb) >> 3) *
                                0xef7bdef7bdef7bdfull;
            std::uint64_t idx = static_cast<std::uint64_t>(y) * w + x;
            if (idx < cnt) tile = tb + idx * 0xf8;
        }
    }
    void* db;
    if (FnSet(ctx + 0x108))
        db = FnInv<void*(void*)>(ctx + 0x108)(ctx + 0x108);
    else
        db = GB_FIELD(void*, ctx, 0x08);
    void* item = sub_140793310(db, item_id);
    if (item == nullptr) return;
    if (static_cast<std::uint8_t>(sub_14073eba0(item, 4)) != 0x18) {
        if (static_cast<std::uint8_t>(sub_14073eba0(item, 4)) != 7) return;
    }
    if (!FnSet(ctx + 0x80)) ThrowRuntime(GB_GP(const char, 0x140cacce8));
    char* av = GB_FIELD(char*, ctx, 0xe0);
    std::uint32_t cur;
    if (av != nullptr)
        cur = sub_14073e870(av + 0x124);
    else
        cur = GB_FIELD(std::uint32_t, self, 0x2dc);
    char* clock = ctx + 0x80;
    if (cur < FnInv<std::uint32_t(void*)>(clock)(clock)) {
        if (!FnSet(clock)) sub_140b99cb0();
        std::uint32_t t = FnInv<std::uint32_t(void*)>(clock)(clock) + 150;
        av = GB_FIELD(char*, ctx, 0xe0);
        bool simple = true;
        if (av == nullptr) {
            GB_FIELD(std::uint32_t, self, 0x2dc) = t;
        } else {
            sub_14073e880(av + 0x124, t);
            if (GB_FIELD(void*, ctx, 0xe0) != nullptr && FnSet(ctx + 0xc0)) {
                simple = false;
                Str name;
                sub_140741100(&name, item);
                StrGuard gn{&name};
                void* a = GB_FIELD(void*, ctx, 0xe0);
                if (!FnSet(ctx + 0xc0)) sub_140b99cb0();
                FnInv<void(void*, void*, Str*)>(ctx + 0xc0)(ctx + 0xc0, a, &name);
            }
        }
        if (simple && FnSet(ctx + 0xa0)) {
            Str name;
            sub_140741100(&name, item);
            StrGuard gn{&name};
            float py, px;
            char* a = GB_FIELD(char*, ctx, 0xe0);
            if (a != nullptr) {
                std::uint32_t v8 = sub_14073e870(a + 8);
                std::uint32_t v4 = sub_14073e870(a + 4);
                py = gt::b457::BitsF(v8);
                px = gt::b457::BitsF(v4);
            } else {
                py = GB_FIELD(float, self, 0x2c);
                px = GB_FIELD(float, self, 0x28);
            }
            float lx = px;
            float ly = py;
            if (!FnSet(ctx + 0xa0)) sub_140b99cb0();
            FnInv<void(void*, float*, float*, Str*)>(ctx + 0xa0)(ctx + 0xa0, &lx, &ly, &name);
        }
    }
    if (tile == nullptr) ThrowRuntime(GB_GP(const char, 0x140cacd10));
    av = GB_FIELD(char*, ctx, 0xe0);
    GB_FIELD(std::uint8_t, tile, 0xe4) = 1;
    if (av != nullptr)
        GB_FIELD(std::uint8_t, av, 0x1358) = 2;
    else
        GB_FIELD(std::uint8_t, GB_FIELD(char*, ctx, 0x10), 0x90) = 2;
    if (static_cast<std::int32_t>(GB_FIELD(std::uint16_t, tile, 0x14)) == item_id) {
        std::uint32_t d = sub_14073eba0(item, 0x6c);
        sub_1407946b0(tile, static_cast<std::int32_t>(d), clock);
        if (item_id == 0x3ea) {
            float k32 = GB_G(float, 0x140cad770);
            float fx = sub_1401911b0(static_cast<float>(static_cast<std::int32_t>(x)) * k32,
                                     GB_G(float, 0x140cad780));
            float fy = sub_1401911b0(static_cast<float>(static_cast<std::int32_t>(y)) * GB_G(float, 0x140cad770),
                                     GB_G(float, 0x140cad780));
            struct {
                void* ctx;
                float* y;
            } lam;
            float ly = fy;
            lam.ctx = ctx;
            lam.y = &ly;
            float a = sub_1401911b0(fx, GB_G(float, 0x140cad7a8));
            sub_14078e640(&lam, a, GB_G(float, 0x140cad7ac));
            float b = sub_1401911b0(fx, GB_G(float, 0x140cad7b0));
            sub_14078e640(&lam, b, 0.0f);
        }
    }
    std::uint32_t old;
    char* a = GB_FIELD(char*, ctx, 0xe0);
    if (a == nullptr) {
        if (GB_FIELD(std::uint8_t, self, 0x78) == 0) return;
        old = GB_FIELD(std::uint32_t, self, 0x2cc);
        GB_FIELD(std::uint32_t, self, 0x2cc) = old | 0x8000;
        GB_FIELD(std::int32_t, self, 0x2e0) = item_id;
        GB_FIELD(std::uint32_t, self, 0x33c) = x;
        GB_FIELD(std::uint32_t, self, 0x340) = y;
    } else {
        if (sub_14073e870(a + 0xf0) != 0) return;
        old = sub_14073e870(a + 0xfc);
        sub_14073e880(a + 0xfc, old | 0x8000);
        a = GB_FIELD(char*, ctx, 0xe0);
        if (a == nullptr) {
            GB_FIELD(std::int32_t, self, 0x2e0) = item_id;
            GB_FIELD(std::uint32_t, self, 0x33c) = x;
            GB_FIELD(std::uint32_t, self, 0x340) = y;
        } else {
            sub_14073e880(a + 0x120, static_cast<std::uint32_t>(item_id));
            a = GB_FIELD(char*, ctx, 0xe0);
            if (a == nullptr) {
                GB_FIELD(std::uint32_t, self, 0x33c) = x;
                GB_FIELD(std::uint32_t, self, 0x340) = y;
            } else {
                sub_14073e880(a + 0xac, x);
                a = GB_FIELD(char*, ctx, 0xe0);
                if (a == nullptr)
                    GB_FIELD(std::uint32_t, self, 0x340) = y;
                else
                    sub_14073e880(a + 0xb0, y);
            }
        }
    }
    if (static_cast<std::uint8_t>(sub_14073eba0(item, 4)) != 0x18) return;
    std::uint32_t v = old | 0x28000;
    a = GB_FIELD(char*, ctx, 0xe0);
    if (a != nullptr) {
        sub_14073e880(a + 0xfc, v);
        a = GB_FIELD(char*, ctx, 0xe0);
        if (a != nullptr) {
            GB_FIELD(std::uint8_t, a, 0xb9) = 1;
            GB_FIELD(std::uint8_t, GB_FIELD(char*, ctx, 0xe0), 0x108) = 0;
            GB_FIELD(std::uint8_t, GB_FIELD(char*, ctx, 0xe0), 0xf8) = 0;
            return;
        }
    } else {
        GB_FIELD(std::uint32_t, self, 0x2cc) = v;
    }
    GB_FIELD(std::uint8_t, self, 0x2da) = 0;
    GB_FIELD(std::uint16_t, self, 0x2d8) = 1;
}
GB_HOOK(0x140794720, gt::world::TrampolineCallback)

// 0x140794d50: bouncy tile callback; writes the bounce vector to *out_x/*out_y
// and runs the trampoline callback for the tile's foreground item.
void BouncyCallback(void* self_, std::uint16_t* tile, float* out_x, float* out_y, void* ctx_) {
    char* self = P(self_);
    char* ctx = P(ctx_);
    const float k32 = GB_G(float, 0x140cad770);
    std::uint16_t w = tile[0];
    float tx = static_cast<float>(static_cast<std::int32_t>(w & 0xff)) * k32;
    float ty = static_cast<float>(static_cast<std::int32_t>(w >> 8)) * k32;
    tx = gt::b457::AddIeee(tx, GB_G(float, 0x140cad780));
    ty = gt::b457::AddIeee(ty, GB_G(float, 0x140cad780));
    float px, py, sx, sy;
    char* av = GB_FIELD(char*, ctx, 0xe0);
    if (av != nullptr) {
        std::uint32_t c = sub_14073e870(av + 0xc);
        std::uint32_t d = sub_14073e870(av + 0x10);
        std::uint32_t p4 = sub_14073e870(av + 4);
        std::uint32_t p8 = sub_14073e870(av + 8);
        px = gt::b457::BitsF(p4);
        py = gt::b457::BitsF(p8);
        sx = gt::b457::BitsF(c);
        sy = gt::b457::BitsF(d);
    } else {
        px = GB_FIELD(float, self, 0x28);
        py = GB_FIELD(float, self, 0x2c);
        sx = GB_FIELD(float, self, 0x30);
        sy = GB_FIELD(float, self, 0x34);
    }
    const float half = GB_G(float, 0x140cad790);
    float cx = gt::b457::AddIeee(sx * half, px);
    float cy = gt::b457::AddIeee(sy * half, py);
    cy = cy - ty;
    cx = cx - tx;
    float ang = gb_atan2f(cy, cx);
    float c;
    if (FnSet(ctx + 0x170)) {
        float a = ang;
        c = FnInv<float(void*, float*)>(ctx + 0x170)(ctx + 0x170, &a);
    } else {
        c = gb_cosf(ang);
    }
    float* f = GB_FIELD(float*, ctx, 0x168);
    if (f == nullptr) f = GB_G(float*, 0x140d05110);
    *out_x = (f[0] - f[3] * half) * c;
    float s;
    if (FnSet(ctx + 0x190)) {
        float a = ang;
        s = FnInv<float(void*, float*)>(ctx + 0x190)(ctx + 0x190, &a);
    } else {
        s = gb_sinf(ang);
    }
    *out_y = (f[0] - half * f[3]) * s;
    char* db;
    if (FnSet(ctx + 0x108))
        db = FnInv<char*(void*)>(ctx + 0x108)(ctx + 0x108);
    else
        db = GB_FIELD(char*, ctx, 0x08);
    char* items = GB_FIELD(char*, db, 0x08);
    std::uint64_t idx = tile[10];
    std::uint64_t cnt =
        static_cast<std::uint64_t>((GB_FIELD(char*, db, 0x10) - items) >> 3) * 0xaf8af8af8af8af8bull;
    if (idx >= cnt) ThrowRuntime(GB_GP(const char, 0x140cacd48));
    std::uint32_t id = sub_14073eba0(items + idx * 0x118, 0);
    std::uint16_t w2 = tile[0];
    sub_140794720(self, static_cast<std::int32_t>(id), w2 & 0xff, w2 >> 8, ctx);
    char* a = GB_FIELD(char*, ctx, 0xe0);
    if (a != nullptr) {
        GB_FIELD(std::uint8_t, a, 0xb8) = 0;
        a = GB_FIELD(char*, ctx, 0xe0);
        if (GB_FIELD(std::uint8_t, a, 0x1054) == 3) GB_FIELD(std::uint8_t, a, 0x1054) = 0;
    } else {
        char* o = GB_FIELD(char*, ctx, 0x10);
        GB_FIELD(std::uint8_t, self, 0x2c9) = 0;
        std::uint8_t st = GB_FIELD(std::uint8_t, o, 0x74);
        if (st == 3) {
            GB_FIELD(std::uint8_t, o, 0x74) = 0;
            st = GB_FIELD(std::uint8_t, GB_FIELD(char*, ctx, 0x10), 0x74);
        }
        GB_FIELD(std::uint8_t, self, 0x2ca) = st;
    }
}
GB_HOOK(0x140794d50, gt::world::BouncyCallback)

// 0x1407953a0: advance a tile's growth / provider clock by whole seconds.
void TileGrowthTick(void* tile_, void* clock_fn) {
    char* t = P(tile_);
    char* fn = P(clock_fn);
    std::uint32_t kind = GB_FIELD(std::uint8_t, t, 0x08);
    std::uint32_t e = kind - 14;
    if (e > 0x1f) {
        if ((kind & 0xfb) == 0x30) return;
    } else if ((0xa0400413u >> e) & 1u) {
        return;
    }
    if (!FnSet(fn)) ThrowRuntime(GB_GP(const char, 0x140cacd78));
    std::uint32_t now = FnInv<std::uint32_t(void*)>(fn)(fn);
    std::uint32_t last = GB_FIELD(std::uint32_t, t, 0x88);
    if (!FnSet(fn)) sub_140b99cb0();
    std::uint32_t now2 = FnInv<std::uint32_t(void*)>(fn)(fn);
    std::uint32_t d = now - last;
    std::uint32_t q = d / 1000u;
    std::uint32_t rem = d - q * 1000u;
    std::uint32_t nb = now2 - rem;
    std::uint8_t k2 = GB_FIELD(std::uint8_t, t, 0x08);
    std::uint8_t k = static_cast<std::uint8_t>(k2 - 27);
    if (k > 0x17) {
        std::uint32_t acc = q + GB_FIELD(std::uint32_t, t, 0x8c);
        GB_FIELD(std::uint32_t, t, 0x88) = nb;
        GB_FIELD(std::uint32_t, t, 0x8c) = acc;
        if (k2 != 0x37) return;
        if (acc == 0) return;
        std::int32_t m = GB_FIELD(std::int32_t, t, 0x90);
        if (m <= 0) return;
        char* end = GB_FIELD(char*, t, 0x78);
        std::uint32_t* v = GB_FIELD(std::uint32_t*, t, 0x70);
        if (end != reinterpret_cast<char*>(v)) {
            std::int64_t sz = end - reinterpret_cast<char*>(v);
            if (sz <= 4) ThrowRuntime(GB_GP(const char, 0x140cacd9f));
            v[1] += acc * static_cast<std::uint32_t>(m);
            if (sz > 8) {
                if (sz <= 12) ThrowRuntime(GB_GP(const char, 0x140cacd9f));
                v[3] += GB_FIELD(std::uint32_t, t, 0x90) * GB_FIELD(std::uint32_t, t, 0x8c);
                if (sz > 16) {
                    std::uint64_t n = static_cast<std::uint64_t>(sz >> 2);
                    std::uint64_t i = 3;
                    for (;;) {
                        std::uint64_t c = i;
                        i += 2;
                        if (i >= n) ThrowRuntime(GB_GP(const char, 0x140cacd9f));
                        v[i] += GB_FIELD(std::uint32_t, t, 0x90) * GB_FIELD(std::uint32_t, t, 0x8c);
                        if (!(c + 3 < n)) break;
                    }
                }
            }
        }
        GB_FIELD(std::uint32_t, t, 0x8c) = 0;
        return;
    }
    if (!((0xffffffffff7ff7feull >> k) & 1ull)) {
        GB_FIELD(std::uint32_t, t, 0x88) = nb;
        std::uint32_t c = GB_FIELD(std::uint32_t, t, 0x8c);
        GB_FIELD(std::uint32_t, t, 0x8c) = c >= q ? c - q : 0;
        return;
    }
    if (k2 != 0x1f || GB_FIELD(std::uint8_t, t, 0x95) == 0) {
        GB_FIELD(std::uint32_t, t, 0x8c) += q;
        GB_FIELD(std::uint32_t, t, 0x88) = nb;
        return;
    }
    std::uint32_t A = GB_FIELD(std::uint32_t, t, 0x98);
    std::uint32_t f9 = GB_FIELD(std::uint8_t, t, 0x09);
    std::uint32_t B = GB_FIELD(std::uint32_t, t, 0x9c);
    std::uint32_t over = q >= A ? q - A : 0;
    std::uint32_t C = GB_FIELD(std::uint32_t, t, 0xa4);
    GB_FIELD(std::uint32_t, t, 0x98) = q >= A ? 0 : A - q;
    std::uint32_t r9 = f9;
    bool store_a4;  // true: go through 0x1407955bc
    bool check_cap = true;
    if (q < B) {
        GB_FIELD(std::uint32_t, t, 0x9c) = B - q;
        goto check_c;
    }
    GB_FIELD(std::uint32_t, t, 0x9c) = 0;
    if (over >= q - B) goto check_c;
    over = q - B;
    if (C != 0) goto with_c;
    store_a4 = true;
    goto stage2;
check_c:
    if (C != 0) goto with_c;
    if (over == 0) {
        check_cap = false;
        store_a4 = false;
    } else {
        store_a4 = true;
    }
    goto stage2;
with_c:
    over = q + C;
    GB_FIELD(std::uint32_t, t, 0xa4) = over;
    store_a4 = false;
stage2:
    if (store_a4) {
        GB_FIELD(std::uint32_t, t, 0xa4) = over;
        if (over < q) GB_FIELD(std::uint32_t, t, 0x90) += q - over;
    }
    if (check_cap) {
        r9 = f9;
        if (over > 0x15180) {
            r9 = f9 | 1;
            GB_FIELD(std::uint8_t, t, 0x09) = static_cast<std::uint8_t>(r9);
        }
    }
    {
        std::int32_t left = static_cast<std::int32_t>(GB_FIELD(std::uint32_t, t, 0x0c) - q);
        if (left <= 0) {
            GB_FIELD(std::uint32_t, t, 0x0c) = 0;
            GB_FIELD(std::uint8_t, t, 0x94) = 0;
        } else {
            GB_FIELD(std::int32_t, t, 0x0c) = left;
        }
    }
    if ((f9 & 1) != 0) {
        GB_FIELD(std::uint8_t, t, 0x94) = 0;
        GB_FIELD(std::uint32_t, t, 0x88) = nb;
        return;
    }
    std::uint32_t prev = GB_FIELD(std::uint32_t, t, 0x8c);
    std::uint32_t s = q + prev;
    GB_FIELD(std::uint32_t, t, 0x8c) = s;
    if (s <= 0x1a5e00) {
        if (s <= 0x1517f || over != 0) {
            GB_FIELD(std::uint32_t, t, 0x88) = nb;
            return;
        }
    } else {
        GB_FIELD(std::uint8_t, t, 0x09) = static_cast<std::uint8_t>(r9 | 1);
        if (over != 0) {
            GB_FIELD(std::uint32_t, t, 0x88) = nb;
            return;
        }
    }
    std::uint32_t res = q;
    GB_FIELD(std::uint32_t, t, 0x88) = nb;
    if (prev < 0x15180) res = s - 0x15180;
    std::int32_t total = static_cast<std::int32_t>(res + GB_FIELD(std::uint32_t, t, 0x90));
    if (total > 0x15180) total = 0x15180;
    GB_FIELD(std::int32_t, t, 0x90) = total;
}
GB_HOOK(0x1407953a0, gt::world::TileGrowthTick)

// 0x140795790: fruit bloom progress in [0, 1] (NaN passes through).
float FruitBloomProgress(void** cap, void* tile, void* clock_fn) {
    char* fg = P(cap[0]);
    char* db = P(cap[1]);
    std::uint64_t idx = GB_FIELD(std::uint16_t, fg, 0x14);
    char* items = GB_FIELD(char*, db, 0x08);
    std::uint64_t cnt =
        static_cast<std::uint64_t>((GB_FIELD(char*, db, 0x10) - items) >> 3) * 0xaf8af8af8af8af8bull;
    if (idx >= cnt) ThrowRuntime(GB_GP(const char, 0x140cacdc0));
    std::uint64_t field = (static_cast<std::uint16_t>(idx | 2) == 0xc82) ? 0x6c : 0x54;
    std::uint32_t total = sub_14073eba0(items + idx * 0x118, field);
    float denom;
    if (total == 0)
        denom = GB_G(float, 0x140cad7b4);
    else
        denom = static_cast<float>(static_cast<std::int32_t>(total));
    sub_1407953a0(tile, clock_fn);
    float v = static_cast<float>(static_cast<std::int64_t>(GB_FIELD(std::uint32_t, tile, 0x8c)));
    v = v / denom;
    const float one = GB_G(float, 0x140cad760);
    return (one < v) ? one : v;
}
GB_HOOK(0x140795790, gt::world::FruitBloomProgress)

// 0x1407958a0: icon texture of foreground item `id` (+ variant), loading the
// item's tile sheet on first use.
void* IconCacheGet(void* self_, std::uint32_t id, std::uint8_t variant) {
    char* self = P(self_);
    const std::uint32_t even = id & 0xfffe;
    const std::uint32_t ev32 = id & 0xfffffffe;
    {
        auto* vec = reinterpret_cast<void***>(self + 0xe8);
        std::uint64_t need = static_cast<std::uint64_t>(even + 2);
        std::uint64_t size = VecSize(self);
        if (size < need) {
            void** begin = vec[0];
            void** end = vec[1];
            void** cap = vec[2];
            std::uint64_t n = need - size;
            if (static_cast<std::uint64_t>(cap - end) >= n) {
                *end = nullptr;
                void** e2 = end + 1;
                if (n - 1 != 0) {
                    void** stop = e2 + (n - 1);
                    std::memset(e2, 0, reinterpret_cast<char*>(stop) - reinterpret_cast<char*>(end) - 8);
                    e2 = stop;
                }
                vec[1] = e2;
            } else {
                if (0x0fffffffffffffffull - size < n) sub_140b99a30(GB_GP(const char, 0x140cacde9));
                std::uint64_t grow = size >= n ? size : n;
                std::uint64_t ncap = (size + grow) * 8;
                char* nb = static_cast<char*>(sub_140af2030(ncap));
                std::uint64_t used = static_cast<std::uint64_t>(reinterpret_cast<char*>(end) -
                                                                reinterpret_cast<char*>(begin));
                GB_FIELD(void*, nb, used) = nullptr;
                if (n - 1 != 0) std::memset(nb + used + 8, 0, (n - 1) * 8);
                if (used != 0) std::memcpy(nb, begin, used);  // memcpy import thunk 0x1409e1470
                if (begin != nullptr)
                    sub_140af1ff0(begin, static_cast<std::uint64_t>(reinterpret_cast<char*>(cap) -
                                                                    reinterpret_cast<char*>(begin)));
                vec[0] = reinterpret_cast<void**>(nb);
                vec[1] = reinterpret_cast<void**>(nb) + need;
                vec[2] = reinterpret_cast<void**>(nb + ncap);
            }
        }
    }
    const std::uint64_t slot_idx = static_cast<std::uint16_t>(ev32);
    void** base = static_cast<void**>(VecBegin(self));
    if (base[slot_idx] == nullptr) {
        void* item = sub_140793310(GB_FIELD(void*, self, 0), static_cast<std::int32_t>(even));
        if (item == nullptr) {
            if (FnSet(self + 0xc8)) {
                Str name;
                InitEmpty(&name);
                StrGuard gn{&name};
                ReportMissing(self, false, static_cast<std::int32_t>(even), &name);
            }
        } else {
            Str path;  // 0x70
            {
                Str file;  // 0x90
                sub_14073ed60(&file, item);
                StrGuard gfile{&file};
                Str* r = static_cast<Str*>(sub_140acf670(&file, 0, 0, GB_GP(const char, 0x140cacc1a), 5));
                Str full;  // 0xb0
                MoveFrom(&full, r);
                StrGuard gfull{&full};
                if (!FnSet(self + 0x08)) sub_140b99cb0();
                FnInv<void(Str*, void*, Str*)>(self + 0x08)(&path, self + 0x08, &full);
            }
            StrGuard gpath{&path};
            std::uint64_t size = VecSize(self);
            if (slot_idx >= size) sub_140b99ad0(GB_GP(const char, 0x140cacbd0), slot_idx, size);
            void** slot = static_cast<void**>(VecBegin(self)) + slot_idx;
            if (!FnSet(self + 0x48)) sub_140b99cb0();
            void* tex = FnInv<void*(void*, Str*)>(self + 0x48)(self + 0x48, &path);
            *slot = tex;
            if (tex == nullptr) {
                if (FnSet(self + 0xc8)) ReportMissing(self, false, static_cast<std::int32_t>(even), &path);
                {
                    Str sheet;  // 0x90
                    char alloc;
                    sub_140075c40(&sheet, GB_GP(const char, 0x140cace03), &alloc);
                    StrGuard gsheet{&sheet};
                    if (!FnSet(self + 0x08)) sub_140b99cb0();
                    Str sp;  // 0xb0
                    FnInv<void(Str*, void*, Str*)>(self + 0x08)(&sp, self + 0x08, &sheet);
                    StrGuard gsp{&sp};
                    if (!FnSet(self + 0x48)) sub_140b99cb0();
                    *slot = FnInv<void*(void*, Str*)>(self + 0x48)(self + 0x48, &sp);
                }
                if (*slot != nullptr) {
                    void* t = *slot;
                    bool flag = false;
                    if (!FnSet(self + 0x68)) sub_140b99cb0();
                    FnInv<void(void*, void**, bool*)>(self + 0x68)(self + 0x68, &t, &flag);
                }
                char* db = GB_FIELD(char*, self, 0);
                char* items = GB_FIELD(char*, db, 0x08);
                std::uint64_t cnt = static_cast<std::uint64_t>((GB_FIELD(char*, db, 0x10) - items) >> 3) *
                                    0xaf8af8af8af8af8bull;
                if (slot_idx >= cnt) sub_140b99ad0(GB_GP(const char, 0x140cacbd0), slot_idx, cnt);
                char* it = items + slot_idx * 0x118;
                sub_14073e880(it + 0x28, 1);
                GB_FIELD(std::uint16_t, it, 0x24) = 0x300;
            } else {
                void* t = tex;
                bool flag = false;
                if (!FnSet(self + 0x68)) sub_140b99cb0();
                FnInv<void(void*, void**, bool*)>(self + 0x68)(self + 0x68, &t, &flag);
                if (sub_14073eba0(item, 0x28) - 1u <= 8u) {
                    std::int32_t sz = static_cast<std::uint16_t>(ev32) == 0x139c ? 64 : 32;
                    void* t2 = *slot;
                    std::int32_t w = sz;
                    std::int32_t h = sz;
                    if (!FnSet(self + 0x88)) sub_140b99cb0();
                    FnInv<void(void*, void**, std::int32_t*, std::int32_t*)>(self + 0x88)(self + 0x88, &t2, &w,
                                                                                          &h);
                }
            }
        }
        base = static_cast<void**>(VecBegin(self));
    }
    if (variant != 0 && base[static_cast<std::uint16_t>(ev32 + 1)] == nullptr) {
        sub_140793350(self, even);
        base = static_cast<void**>(VecBegin(self));
    }
    return base[static_cast<std::uint32_t>(variant + even)];
}
GB_HOOK(0x1407958a0, gt::world::IconCacheGet)

}  // namespace gt::world

// ---------------------------------------------------------------------------
// std::function managers and invokers.
namespace gt::world {
namespace {

// Locally stored functor: 0 type_info, 1 functor ptr, 2 clone (copy), 3 nop.
template <class T>
inline bool ManagerLocal(void** dest, void* source, std::int32_t op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return false;
    }
    if (op == 1) {
        *dest = source;
    } else if (op == 2) {
        std::memcpy(dest, source, sizeof(T));
    }
    return false;
}

struct Pair16 {
    std::uint64_t a, b;
};

// Heap-stored 16-byte functor {object, shared_ptr control block}.
inline bool ManagerSharedHeap(void** dest, void** source, std::int32_t op, void* ti) {
    if (op == 0) {
        *dest = ti;
    } else if (op == 1) {
        *dest = *source;
    } else if (op == 2) {
        char* src = static_cast<char*>(*source);
        char* p = static_cast<char*>(sub_140af2030(16));
        std::memcpy(p, src, 16);
        char* ctrl = GB_FIELD(char*, p, 8);
        if (ctrl != nullptr) {
            std::int32_t old = __atomic_fetch_add(reinterpret_cast<std::int32_t*>(ctrl + 8), 1, __ATOMIC_ACQ_REL);
            if (old == 0x7fffffff) __builtin_trap();
        }
        *dest = p;
    } else if (op == 3) {
        char* p = static_cast<char*>(*dest);
        if (p != nullptr) {
            void* ctrl = GB_FIELD(void*, p, 8);
            if (ctrl != nullptr) sub_1400057b0(ctrl);
            sub_140af1ff0(p, 16);
        }
    }
    return false;
}

}  // namespace

// gt::AvatarClothingOwner::BindActorHandoff(...)::{lambda(unsigned int)#1} and
// its siblings: managers of {T*, shared_ptr<...>} closures.
bool BindActorHandoffManager1(void** dest, void** source, std::int32_t op) {
    return ManagerSharedHeap(dest, source, op, GB_GP(void, 0x140cad678));
}
GB_HOOK(0x140796ca0, gt::world::BindActorHandoffManager1)

bool BindActorHandoffManager2(void** dest, void** source, std::int32_t op) {
    return ManagerSharedHeap(dest, source, op, GB_GP(void, 0x140cad668));
}
GB_HOOK(0x140796d70, gt::world::BindActorHandoffManager2)

bool BindActorHandoffManager3(void** dest, void** source, std::int32_t op) {
    return ManagerSharedHeap(dest, source, op, GB_GP(void, 0x140cad658));
}
GB_HOOK(0x140796e40, gt::world::BindActorHandoffManager3)

// gt::HandleOrdinaryPlacement(...)::{lambda()#1}: returns the captured uint.
std::uint32_t HandleOrdinaryPlacementLambda1Invoke(const std::uint32_t* functor) { return *functor; }
// not hooked: entry too small to patch (--check)

bool HandleOrdinaryPlacementLambda1Manager(void** dest, void* source, std::int32_t op) {
    return ManagerLocal<std::uint32_t>(dest, source, op, GB_GP(void, 0x140caf6b0));
}
GB_HOOK(0x140798250, gt::world::HandleOrdinaryPlacementLambda1Manager)

std::uint32_t HandleOrdinaryPlacementLambda2Invoke(const std::uint32_t* functor) { return *functor; }
// not hooked: entry too small to patch (--check)

bool HandleOrdinaryPlacementLambda2Manager(void** dest, void* source, std::int32_t op) {
    return ManagerLocal<std::uint32_t>(dest, source, op, GB_GP(void, 0x140caf6a0));
}
GB_HOOK(0x1407982a0, gt::world::HandleOrdinaryPlacementLambda2Manager)

void Nullsub_1407982e0() {}
// not hooked: entry too small to patch (--check)

// gt::ApplyItemEffect(...)::{lambda()#1}
bool ApplyItemEffectLambda1Manager(void** dest, void* source, std::int32_t op) {
    return ManagerLocal<std::uint64_t>(dest, source, op, GB_GP(void, 0x140caf640));
}
GB_HOOK(0x1407982f0, gt::world::ApplyItemEffectLambda1Manager)

// 16-byte local functor; type_info read through the pointer variable at 0x140d07870.
bool LocalFunctor16Manager(void** dest, void* source, std::int32_t op) {
    return ManagerLocal<Pair16>(dest, source, op, GB_G(void*, 0x140d07870));
}
GB_HOOK(0x140798330, gt::world::LocalFunctor16Manager)

// gt::ApplyItemEffect(...)::{lambda()#2}
bool ApplyItemEffectLambda2Manager(void** dest, void* source, std::int32_t op) {
    return ManagerLocal<std::uint64_t>(dest, source, op, GB_GP(void, 0x140caf630));
}
GB_HOOK(0x140798370, gt::world::ApplyItemEffectLambda2Manager)

// invoker: [p] { return p->+0x20 (uint32); }
std::uint32_t ReadCapturedU32At20(void* const* functor) { return GB_FIELD(std::uint32_t, *functor, 0x20); }
GB_HOOK(0x1407983b0, gt::world::ReadCapturedU32At20)

// gt::GetTileWeAreStandingOn(gt::SpawnData const&, ...)::{lambda()#1}
bool GetTileWeAreStandingOnSpawnManager(void** dest, void* source, std::int32_t op) {
    return ManagerLocal<std::uint64_t>(dest, source, op, GB_GP(void, 0x140caf620));
}
GB_HOOK(0x1407983c0, gt::world::GetTileWeAreStandingOnSpawnManager)

// gt::GetTileWeAreStandingOn(gt::NetAvatarConstructOwner const&, ...)::{lambda()#1}
bool GetTileWeAreStandingOnNetManager(void** dest, void* source, std::int32_t op) {
    return ManagerLocal<std::uint64_t>(dest, source, op, GB_GP(void, 0x140caf610));
}
GB_HOOK(0x140798400, gt::world::GetTileWeAreStandingOnNetManager)

// gt::UpdateFromNetAvatar(...)::{lambda()#1}
bool UpdateFromNetAvatarLambda1Manager(void** dest, void* source, std::int32_t op) {
    return ManagerLocal<std::uint64_t>(dest, source, op, GB_GP(void, 0x140caf600));
}
GB_HOOK(0x140798440, gt::world::UpdateFromNetAvatarLambda1Manager)

void Nullsub_140798480() {}
// not hooked: entry too small to patch (--check)

void Nullsub_140798490() {}
// not hooked: entry too small to patch (--check)

// invoker: [o] { auto v = o->fn20(); return o->fn40(v); }
std::uint64_t ChainU32Invoke(char* const* functor) {
    char* o = *functor;
    if (!FnSet(o + 0x20)) sub_140b99cb0();
    std::uint32_t v = FnInv<std::uint32_t(void*)>(o + 0x20)(o + 0x20);
    if (!FnSet(o + 0x40)) sub_140b99cb0();
    return FnInv<std::uint64_t(void*, std::uint32_t*)>(o + 0x40)(o + 0x40, &v);
}
GB_HOOK(0x1407984a0, gt::world::ChainU32Invoke)

// invoker: [flag, o](const Rec62& r) { *flag = 1; return o->fn80(r copy); }
std::uint64_t ForwardRecordInvoke(void* const* functor, const unsigned char* rec) {
    alignas(16) unsigned char local[0x40];
    std::memcpy(local, rec, 0x3e);
    char* o = static_cast<char*>(functor[1]);
    *static_cast<std::uint8_t*>(functor[0]) = 1;
    if (!FnSet(o + 0x80)) sub_140b99cb0();
    return FnInv<std::uint64_t(void*, void*)>(o + 0x80)(o + 0x80, local);
}
GB_HOOK(0x1407984e0, gt::world::ForwardRecordInvoke)

std::uint64_t ChainU32Invoke2(char* const* functor) {
    char* o = *functor;
    if (!FnSet(o + 0x20)) sub_140b99cb0();
    std::uint32_t v = FnInv<std::uint32_t(void*)>(o + 0x20)(o + 0x20);
    if (!FnSet(o + 0x40)) sub_140b99cb0();
    return FnInv<std::uint64_t(void*, std::uint32_t*)>(o + 0x40)(o + 0x40, &v);
}
GB_HOOK(0x140798550, gt::world::ChainU32Invoke2)

// 0x140798590: raw tile geometry for a tile key (std::map<uint64, Geo20> at
// +0x48 with an optional override std::function at +0xd0).
struct Geo20 {
    unsigned char bytes[20];
};
Geo20* RawTileGeometry(Geo20* out, void* owner_, std::uint64_t key) {
    char* owner = P(owner_);
    if (key != 0 && FnSet(owner + 0xd0)) {
        FnInv<void(Geo20*, void*)>(owner + 0xd0)(out, owner + 0xd0);
        return out;
    }
    char* node = GB_FIELD(char*, owner, 0x50);
    if (node == nullptr) ThrowRuntime(GB_GP(const char, 0x140cad800));
    char* header = owner + 0x48;
    char* y = header;
    do {
        char* l = GB_FIELD(char*, node, 0x10);
        char* r = GB_FIELD(char*, node, 0x18);
        if (GB_FIELD(std::uint64_t, node, 0x20) < key) {
            node = r;
        } else {
            y = node;
            node = l;
        }
    } while (node != nullptr);
    if (header == y || key < GB_FIELD(std::uint64_t, y, 0x20)) ThrowRuntime(GB_GP(const char, 0x140cad800));
    unsigned char v16[16];
    std::memcpy(v16, y + 0x28, 16);
    std::uint32_t v4 = GB_FIELD(std::uint32_t, y, 0x38);
    std::memcpy(out->bytes + 0x10, &v4, 4);
    std::memcpy(out->bytes, v16, 16);
    return out;
}
GB_HOOK(0x140798590, gt::world::RawTileGeometry)

// 0x140798690: invoker [o] { if (o->fn0) o->fn0(); return o->fn20(); }
void* RendererTileMapInvoke(char* const* functor) {
    char* o = *functor;
    if (!FnSet(o + 0x20)) ThrowRuntime(GB_GP(const char, 0x140cad830));
    if (FnSet(o)) {
        FnInv<void(void*)>(o)(o);
        o = *functor;
        if (!FnSet(o + 0x20)) sub_140b99cb0();
    }
    return FnInv<void*(void*)>(o + 0x20)(o + 0x20);
}
GB_HOOK(0x140798690, gt::world::RendererTileMapInvoke)

}  // namespace gt::world
