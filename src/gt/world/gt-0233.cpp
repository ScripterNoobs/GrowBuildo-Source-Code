// Batch gt-0233 (index 232): world / tiles / rendering lambdas
// (0x14032f550 .. 0x140333c00).
//
// Most functions here are bodies of lambdas created by the world renderer.
// Their closures hold pointers to captured locals of the enclosing renderer
// function (tile vectors, the world map, the app object, ...), so the
// closure layouts are accessed by observed offset.  std::function objects
// built on the stack use the original manager/invoker functions; their
// layout is the libstdc++ one: {_Any_data storage[16], manager, invoker}.
//
// Recorder object (app +0x8b8): starts with a std::vector<std::string>;
// 0x140331ea0 is its inlined emplace_back(const char*), 0x14015d8b0 appends a
// std::string (rvalue).  Strings use the libstdc++ layout and the original
// out-of-line members: inline std::string code would need __throw_* helpers
// that are not mapped by name.
#include <cmath>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* e);                                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);   // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);                    // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* e);                                      // std::logic_error::~logic_error
void sub_140abd5c0(void* e, const char* what);                    // std::runtime_error::runtime_error(const char*)
void sub_140abd840(void* e);                                      // std::runtime_error::~runtime_error
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call
int rand(void);

// original code
void* sub_140008d50();                                            // app singleton
float sub_14082a070(void* tile, void* fn);
std::uint64_t sub_1408220d0(std::uint64_t id, void* obj, void* key);
std::uint64_t sub_1402c4840(void* a, std::uint64_t id, std::uint64_t flag);
float sub_140821f30(const float* a, const float* b, void* view);
std::uint64_t sub_140822690(void* obj, const float* a, const float* b, void* view);
float sub_1401911b0(float a, float b);                            // float add with NaN quieting
void sub_140001520(void* out_str, std::uint32_t v);               // to_string(unsigned)
void sub_14015d8b0(void* recorder, void* str);                    // recorder: append std::string&&
void sub_140acf650(void* str);                                    // std::string::_M_dispose
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t n1, const char* s, std::uint64_t n2);  // _M_replace
void sub_140ad2260(void* str, std::uint64_t n);                   // std::string::reserve(size_t)
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);  // std::string::_M_create
void sub_140075c40(void* str, const char* s, void* alloc);        // std::string(const char*, const allocator&)
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
[[noreturn]] void sub_140b99940(const char* what);                // std::__throw_logic_error
[[noreturn]] void sub_140b99a30(const char* what);                // std::__throw_length_error
void sub_14077bdc0(void* obj, std::int32_t id, float a, float b, float c, float d, float e, std::int32_t f,
                   void* fns3, void* fn1, std::uint64_t zero);
void* sub_1401943f0(void* app, void* name);                       // texture lookup by name
void sub_1405e01a0(void* tex, float x, float y, std::int32_t a4, std::int32_t a5, const float* pa,
                   std::int32_t a8, std::int32_t a9, float a10, const float* pb, std::int32_t b13,
                   std::int32_t b14, void* p15, void* zero16);
void sub_14082b240(void* obj, void* arg16);
void sub_1402706f0(void* vec, void* elem16);                      // vector<16-byte>::_M_realloc_append
void sub_14035caf0(void* a, void* b);
void* sub_1407cda80(void* p);
void sub_14080ad20(std::int32_t id, float f, void* p, std::int32_t n, void* fns8);
void* sub_1401d8ec0(void* app);
std::uint64_t sub_14032d470(void* fn_storage, void* args);        // invoker
void sub_14032df60(void* fn_storage, void* args);                 // invoker

// managers / invokers referenced as std::function members
void sub_14032c8a0();
void sub_140338d10();
void sub_14032ceb0();
void sub_14032c8d0();
void sub_1403392a0();
void sub_140339290();
void sub_1403392f0();
void sub_1403392e0();
void sub_140339330();
void sub_14033ea30();
void sub_140339370();
void sub_14033bd00();
void sub_140339460();
void sub_1403393b0();
void sub_1403394a0();
void sub_14033bd90();
void sub_14032d480();
void sub_14032d4c0();
}

namespace {

using Manager = std::uint64_t (*)(void* dst, void* src, int op);
using Inv1 = void (*)(void*, void*);
using Inv2 = void (*)(void*, void*, void*);
using IntFn = std::int32_t (*)(void*);

// libstdc++ std::function layout; the destructor is the inlined ~function().
struct FnSlot {
    void* s0;
    void* s1;
    Manager mgr;
    void* inv;
    ~FnSlot() {
        if (mgr != nullptr) mgr(this, this, 3);
    }
};
static_assert(sizeof(FnSlot) == 0x20);

template <class F>
inline Manager AsMgr(F* f) {
    return reinterpret_cast<Manager>(f);
}
template <class F>
inline void* AsInv(F* f) {
    return reinterpret_cast<void*>(f);
}

// frees a freshly allocated exception if its constructor throws
struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

[[noreturn]] void ThrowLogicError(const char* what) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140aa5ba0(e, what);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

[[noreturn]] void ThrowRuntimeError(const char* what) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140abd5c0(e, what);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

// libstdc++ __cxx11::basic_string<char> layout.
struct RawStr {
    char* p;
    std::uint64_t len;
    union {
        std::uint64_t cap;
        char buf[16];
    };
    void InitEmpty() {
        p = buf;
        len = 0;
        buf[0] = 0;
    }
    // inlined ~basic_string() on the normal path
    void Dispose() {
        if (p != buf) sub_140af1ff0(p, cap + 1);
    }
};
static_assert(sizeof(RawStr) == 0x20);

// _M_dispose on the unwind path of a live local string.
struct StrGuard {
    RawStr* s;
    bool armed = true;
    ~StrGuard() {
        if (armed) sub_140acf650(s);
    }
};

// Inlined move construction: dst takes src's contents, src becomes empty.
inline void StrMoveFrom(RawStr* dst, RawStr* src) {
    dst->p = dst->buf;
    if (src->p == src->buf) {
        std::uint32_t n = static_cast<std::uint32_t>(src->len + 1) & 0x3f;
        for (std::uint32_t i = 0; i < n; ++i) dst->buf[i] = src->buf[i];
    } else {
        dst->p = src->p;
        dst->cap = src->cap;
    }
    dst->len = src->len;
    src->p = src->buf;
    src->buf[0] = 0;
    src->len = 0;
}

// Inlined std::to_string(int) (reserve + __to_chars_10_impl).
inline void StrFromInt(RawStr* s, std::int32_t v) {
    static constexpr char kPairs[] =
        "0001020304050607080910111213141516171819202122232425262728293031323334353637383940414243444546474849"
        "5051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899";
    std::uint32_t neg = static_cast<std::uint32_t>(v) >> 31;
    std::uint32_t u = v < 0 ? 0u - static_cast<std::uint32_t>(v) : static_cast<std::uint32_t>(v);
    std::uint32_t digits = 1;
    for (std::uint32_t t = u;; t /= 10000u) {
        if (t < 10u) break;
        if (t < 100u) {
            digits += 1;
            break;
        }
        if (t < 1000u) {
            digits += 2;
            break;
        }
        if (t < 10000u) {
            digits += 3;
            break;
        }
        digits += 4;
    }
    std::uint64_t n = static_cast<std::uint64_t>(digits + neg);
    s->InitEmpty();
    sub_140ad2260(s, n);
    char* out = s->p;
    out[0] = '-';
    out += neg;
    std::uint32_t pos = digits - 1;
    while (u >= 100u) {
        std::uint32_t r = (u % 100u) * 2u;
        u /= 100u;
        out[pos] = kPairs[r + 1];
        out[pos - 1] = kPairs[r];
        pos -= 2;
    }
    if (u >= 10u) {
        out[0] = kPairs[u * 2];
        out[1] = kPairs[u * 2 + 1];
    } else {
        out[0] = static_cast<char>('0' + u);
    }
    s->p[n] = 0;
    s->len = n;
}

// recorder->append(prefix + number): the number string is consumed.
inline void RecordPrefixed(void* rec, RawStr* num, const char* prefix, std::uint64_t plen) {
    StrGuard ng{num};
    RawStr* r = static_cast<RawStr*>(sub_140acf670(num, 0, 0, prefix, plen));
    RawStr moved;
    StrMoveFrom(&moved, r);
    {
        StrGuard mg{&moved};
        sub_14015d8b0(rec, &moved);
        mg.armed = false;
    }
    moved.Dispose();
    ng.armed = false;
    num->Dispose();
}

// recorder vector<std::string>
struct StrVec {
    RawStr* b;
    RawStr* e;
    RawStr* c;
};

// frees the new storage of a vector reallocation when construction throws
struct StorageGuard {
    void* p;
    std::uint64_t n;
    ~StorageGuard() {
        if (p != nullptr) sub_140af1ff0(p, n);
    }
};

inline std::uint32_t Bits(float f) {
    std::uint32_t b;
    std::memcpy(&b, &f, 4);
    return b;
}
inline float FromBits(std::uint32_t b) {
    float f;
    std::memcpy(&f, &b, 4);
    return f;
}

// Inlined copy of sub_1401911b0(x, 1.0f): NaN inputs are quieted, not added.
inline float AddOne(float x) {
    std::uint32_t b = Bits(x);
    if ((~b & 0x7f800000u) == 0 && (b & 0x7fffffu) != 0) {
        if ((b & 0x400000u) == 0) return FromBits(b | 0x400000u);
        return x;
    }
    return x + 1.0f;
}

// Tile index -> map column / row (tiles are 264-byte records at map+0x68,
// map width at map+0x38).
inline std::uint64_t TileLinear(const char* tile, const char* map) {
    std::int64_t d = static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(tile) -
                                               GB_FIELD(std::uintptr_t, map, 0x68));
    return static_cast<std::uint64_t>(d >> 3) * 0xef7bdef7bdef7bdfull;
}

// Two float components of a tile position word: (low byte, high byte).
inline void TileXY(const void* tile, float scale_x, float scale_y, float* out) {
    std::uint16_t w = *static_cast<const std::uint16_t*>(tile);
    out[0] = static_cast<float>(static_cast<std::int32_t>(w & 0xff)) * scale_x;
    out[1] = static_cast<float>(static_cast<std::int32_t>(w >> 8)) * scale_y;
}

// Argument block of the 0x140332250 invokers; the second invoker's closure
// captures &res, so res must directly precede the argument block.
struct SpecialBlock {
    std::uint64_t res;
    unsigned char args[0x38];
};
static_assert(offsetof(SpecialBlock, args) == 8);

}  // namespace

namespace gt::world {

// ---------------------------------------------------------------------------
// 0x14032f550: lambda(size_t& index) -> float.  Returns 1.0 when an entry of
// type 1 already covers the tile, otherwise runs the tile's timer step.
float TileTimerStep_14032f550(void** self, const std::uint64_t* index) {
    char* C = static_cast<char*>(*self);
    std::uint64_t i = *index;
    char* tile = (*GB_FIELD(char***, C, 0x00))[i];
    char* vec = *GB_FIELD(char**, C, 0x08);
    char* it = GB_FIELD(char*, vec, 0x00);
    char* end = GB_FIELD(char*, vec, 0x08);
    if (it != end) {
        const char* mq = *GB_FIELD(char**, C, 0x18);
        std::uint64_t q = TileLinear(tile, mq) / static_cast<std::uint64_t>(GB_FIELD(std::uint32_t, mq, 0x38));
        const char* mr = *GB_FIELD(char**, C, 0x10);
        std::uint64_t r = TileLinear(tile, mr) % static_cast<std::uint64_t>(GB_FIELD(std::uint32_t, mr, 0x38));
        do {
            if (GB_FIELD(std::int32_t, it, 0x38) == 1 && GB_FIELD(std::uint32_t, it, 0x40) == static_cast<std::uint32_t>(r) &&
                GB_FIELD(std::uint32_t, it, 0x44) == static_cast<std::uint32_t>(q))
                return 1.0f;
            it += 0xf8;
        } while (end != it);
    }

    FnSlot f1{nullptr, nullptr, AsMgr(&sub_14032c8a0), AsInv(&sub_140338d10)};
    FnSlot f2{*GB_FIELD(void**, C, 0x20), nullptr, AsMgr(&sub_14032ceb0), AsInv(&sub_14032c8d0)};
    float result;
    if (GB_FIELD(std::uint8_t, tile, 0xc0) != 0) {
        std::uint32_t t = GB_FIELD(std::uint32_t, tile, 0xdc);
        std::uint32_t limit;
        if (GB_FIELD(std::uint8_t, sub_140008d50(), 0x1e4) != 0)
            limit = GB_FIELD(std::uint32_t, sub_140008d50(), 0x1cc);
        else
            limit = GB_FIELD(std::uint32_t, sub_140008d50(), 0x1d4);
        if (t < limit) {
            GB_FIELD(std::uint8_t, tile, 0xc0) = 0;
            result = 1.0f;
            GB_FIELD(std::uint32_t, tile, 0xdc) = 0;
        } else {
            result = sub_14082a070(tile, &f2);
        }
    } else {
        result = 1.0f;
    }
    return result;
}

// ---------------------------------------------------------------------------
// 0x14032f780: lambda(entry&) for tree tiles: stores the entry value into the
// tile, records "tree:<id>", runs the tile callback and reads the value back.
void TreeTileUpdate_14032f780(void** self, char* entry) {
    char* C = static_cast<char*>(*self);
    std::uint64_t i = GB_FIELD(std::uint64_t, entry, 0x00);
    float v = GB_FIELD(float, entry, 0x1c);
    GB_FIELD(float, (**GB_FIELD(char****, C, 0x00))[i], 0xd4) = v;
    char* tile = (*GB_FIELD(char***, C, 0x08))[i];
    char* vec = *GB_FIELD(char**, C, 0x10);
    char* it = GB_FIELD(char*, vec, 0x00);
    char* end = GB_FIELD(char*, vec, 0x08);
    if (it != end) {
        const char* mq = *GB_FIELD(char**, C, 0x20);
        std::uint64_t q = TileLinear(tile, mq) / static_cast<std::uint64_t>(GB_FIELD(std::uint32_t, mq, 0x38));
        const char* mr = *GB_FIELD(char**, C, 0x18);
        std::uint64_t r = TileLinear(tile, mr) % static_cast<std::uint64_t>(GB_FIELD(std::uint32_t, mr, 0x38));
        do {
            if (GB_FIELD(std::int32_t, it, 0x38) != 2 && GB_FIELD(std::uint32_t, it, 0x40) == static_cast<std::uint32_t>(r) &&
                GB_FIELD(std::uint32_t, it, 0x44) == static_cast<std::uint32_t>(q) && GB_FIELD(std::uint8_t, it, 0x48) == 0)
                return;
            it += 0xf8;
        } while (end != it);
    }

    void* rec = GB_FIELD(void*, GB_FIELD(char*, C, 0x28), 0x8b8);
    if (rec != nullptr) {
        RawStr t;
        sub_140001520(&t, GB_FIELD(std::uint16_t, tile, 0x14));
        RecordPrefixed(rec, &t, "tree:", 5);
    }

    char* fobj = GB_FIELD(char*, C, 0x30);
    std::uint8_t flag = 0;
    if (GB_FIELD(void*, fobj, 0x90) == nullptr) sub_140b99cb0();
    GB_FIELD(Inv2, fobj, 0x98)(fobj + 0x80, tile, &flag);
    std::uint64_t j = GB_FIELD(std::uint64_t, entry, 0x00);
    GB_FIELD(float, entry, 0x1c) = GB_FIELD(float, (**GB_FIELD(char****, C, 0x38))[j], 0xd4);
}

// ---------------------------------------------------------------------------
// 0x14032f9d0: lambda(uint16 id, uint8 flag) -> sheet frame count (+0x74).
std::uint32_t OverrideSheetFrames_14032f9d0(void** self, const std::uint16_t* id, const std::uint8_t* flag) {
    void* r = reinterpret_cast<void*>(sub_1402c4840(*self, *id, *flag));
    if (r == nullptr) ThrowRuntimeError("original background override tile sheet unavailable");
    return GB_FIELD(std::uint32_t, r, 0x74);
}

// ---------------------------------------------------------------------------
// 0x14032fa40: lambda(uint16& id) -> bool.
std::uint64_t HasItem_14032fa40(void** self, std::uint16_t* id) {
    char* obj = static_cast<char*>(*self);
    if (obj == nullptr) return 0;
    return static_cast<std::uint8_t>(sub_1408220d0(*id, obj + 0x60, id));
}

// ---------------------------------------------------------------------------
// 0x14032fa70: lambda(uint32& period, uint32& t) -> float: sin(2*pi*(t%period)/period).
float PhaseSin_14032fa70(void* /*self*/, const std::uint32_t* period, const std::uint32_t* t) {
    std::uint32_t p = *period;
    std::uint32_t rem = *t % p;
    float f = static_cast<float>(static_cast<std::int32_t>(rem)) / static_cast<float>(static_cast<std::int32_t>(p));
    double d = static_cast<double>(f) * 3.141592653589793;
    d = d + d;
    return static_cast<float>(std::sin(d));
}

// ---------------------------------------------------------------------------
// 0x14032fab0: lambda(uint32& n) -> rand() % n (0 when n == 0).
std::int32_t RandMod_14032fab0(void* /*self*/, const std::int32_t* n) {
    std::int32_t v = *n;
    if (v == 0) return 0;
    return rand() % v;
}

// ---------------------------------------------------------------------------
// 0x14032fae0: lambda(float& lo, float& hi) -> lo + (rand()/32767) * (hi - lo).
float RandRange_14032fae0(void* /*self*/, const float* lo, const float* hi) {
    float l = *lo;
    float h = *hi;
    float r = static_cast<float>(rand()) / 32767.0f;
    return r * (h - l) + l;
}

// ---------------------------------------------------------------------------
// 0x14032fb30: lambda(size_t& a, size_t& b, float& max_dist, float& out_dist)
// -> bool.  Line-of-sight style test between two tiles with three fallback
// probes (offsets 30/0, 30/30, 0/30 against 32/0, 32/32, 0/32).
std::uint64_t TilePathTest_14032fb30(void** self, const std::uint64_t* a, const std::uint64_t* b, const float* max_dist,
                                     float* out_dist) {
    char* C = static_cast<char*>(*self);
    char* view = GB_FIELD(char*, C, 0x08);
    if (view == nullptr) return 0;
    char* world = GB_FIELD(char*, GB_FIELD(char*, C, 0x00), 0x1900);
    if (world == nullptr) return 0;
    char** data = *GB_FIELD(char***, C, 0x10);
    float lim = *max_dist;
    char* tb = data[*b];
    char* ta = data[*a];
    float pa[2];
    float pb[2];
    float sx = GB_G(float, 0x140c27610);
    float sy = GB_G(float, 0x140c27614);
    if (GB_FIELD(void*, view, 0x328) != nullptr) {
        GB_FIELD(Inv1, view, 0x330)(view + 0x318, ta);
        TileXY(ta, sx, sy, pa);
        if (GB_FIELD(void*, view, 0x328) != nullptr) GB_FIELD(Inv1, view, 0x330)(view + 0x318, tb);
    } else {
        TileXY(ta, sx, sy, pa);
    }
    TileXY(tb, sx, sy, pb);
    float d = sub_140821f30(pa, pb, view);
    *out_dist = d;
    if (d > lim) return 0;

    char* grid = world + 0x1b0;
    pa[0] = AddOne(pa[0]);
    pa[1] = AddOne(pa[1]);
    float qa[2] = {pa[0], pa[1]};
    float qb[2] = {pb[0], pb[1]};
    std::uint64_t r = sub_140822690(grid, qa, qb, view);
    if (static_cast<std::uint8_t>(r) != 0) return r;

    qa[0] = sub_1401911b0(pa[0], 30.0f);
    qa[1] = sub_1401911b0(pa[1], 0.0f);
    qb[0] = sub_1401911b0(pb[0], 32.0f);
    qb[1] = sub_1401911b0(pb[1], 0.0f);
    r = sub_140822690(grid, qa, qb, view);
    if (static_cast<std::uint8_t>(r) != 0) return r;

    qa[0] = sub_1401911b0(pa[0], 30.0f);
    qa[1] = sub_1401911b0(pa[1], 30.0f);
    qb[0] = sub_1401911b0(pb[0], 32.0f);
    qb[1] = sub_1401911b0(pb[1], 32.0f);
    r = sub_140822690(grid, qa, qb, view);
    if (static_cast<std::uint8_t>(r) != 0) return r;

    qa[0] = sub_1401911b0(pa[0], 0.0f);
    qa[1] = sub_1401911b0(pa[1], 30.0f);
    qb[0] = sub_1401911b0(pb[0], 0.0f);
    qb[1] = sub_1401911b0(pb[1], 32.0f);
    return sub_140822690(grid, qa, qb, view);
}

// ---------------------------------------------------------------------------
// 0x14032ff30: lambda spawning a particle: records "particle:<id>" and calls
// the particle manager (app +0x1e38) with four empty std::function callbacks.
void SpawnParticle_14032ff30(void** self, const std::int32_t* id, const float* x, const float* y, const float* a,
                             const float* b, const float* c, const std::int32_t* n) {
    float vx = *x;
    float vy = *y;
    std::int32_t vid = *id;
    std::int32_t vn = *n;
    float vc = *c;
    float vb = *b;
    float va = *a;
    char* app = static_cast<char*>(*self);
    void* rec = GB_FIELD(void*, app, 0x8b8);
    if (rec != nullptr) {
        RawStr t;
        StrFromInt(&t, vid);
        RecordPrefixed(rec, &t, "particle:", 9);
        app = static_cast<char*>(*self);
    }
    FnSlot f0{nullptr, nullptr, nullptr, nullptr};
    FnSlot fns[3] = {{nullptr, nullptr, nullptr, nullptr},
                     {nullptr, nullptr, nullptr, nullptr},
                     {nullptr, nullptr, nullptr, nullptr}};
    sub_14077bdc0(app + 0x1e38, vid, vx, vy, va, vb, vc, vn, fns, &f0, 0);
}

// ---------------------------------------------------------------------------
// 0x140330540: lambda drawing the tile crack overlay: records "crack:<n>",
// looks up "game/crack.rttex" and draws it.
void DrawCrack_140330540(void** self, const float* x, const float* y, const std::int32_t* n, const std::int32_t* a5,
                         const float* a6, const float* a7, const std::int32_t* a8, const std::int32_t* a9,
                         const float* a10, const float* a11, const float* a12, const std::uint8_t* a13,
                         const std::uint8_t* a14) {
    char* app = static_cast<char*>(*self);
    std::int32_t vn = *n;
    void* rec = GB_FIELD(void*, app, 0x8b8);
    std::uint8_t v14 = *a14;
    std::uint8_t v13 = *a13;
    float v12 = *a12;
    float v11 = *a11;
    float v10 = *a10;
    float vx = *x;
    std::int32_t v9 = *a9;
    float vy = *y;
    std::int32_t v8 = *a8;
    float v7 = *a7;
    float v6 = *a6;
    std::int32_t v5 = *a5;
    if (rec != nullptr) {
        RawStr t;
        StrFromInt(&t, vn);
        RecordPrefixed(rec, &t, "crack:", 6);
        app = static_cast<char*>(*self);
    }
    void* tex;
    {
        RawStr name;
        name.p = name.buf;
        std::uint64_t n = 16;
        name.p = sub_140ad2550(&name, &n, 0);
        name.cap = n;
        std::memcpy(name.p, GB_GP(const char, 0x140c276f0), 16);  // "game/crack.rttex"
        name.p[n] = 0;
        name.len = n;
        StrGuard ng{&name};
        tex = sub_1401943f0(app, &name);
        ng.armed = false;
        name.Dispose();
    }
    if (tex == nullptr) return;
    std::uint64_t zero16[2] = {0, 0};
    float pb[2] = {v11, v12};
    float pa[2] = {v6, v7};
    sub_1405e01a0(tex, vx, vy, vn, v5, pa, v8, v9, v10, pb, v13, v14, GB_FIELD(void*, self, 0x08), zero16);
}

// ---------------------------------------------------------------------------
// 0x140330c00: lambda(rect) collecting (index, packed tile key) pairs of the
// tiles found in a rect into a vector<{u64, u32, u32}>.
void CollectTiles_140330c00(void** self, const std::uint64_t* rect, char* out) {
    char* C = static_cast<char*>(*self);
    std::uint64_t r0 = rect[0];
    std::uint64_t r1 = rect[1];
    char* list = GB_FIELD(char*, C, 0x00);
    char* b = GB_FIELD(char*, list, 0x00);
    if (b != GB_FIELD(char*, list, 0x08)) GB_FIELD(char*, list, 0x08) = b;
    alignas(16) std::uint64_t q[2] = {r0, r1};
    sub_14082b240(*GB_FIELD(void**, C, 0x08), q);
    char* l = GB_FIELD(char*, C, 0x00);
    char* end = GB_FIELD(char*, l, 0x08);
    char* beg = GB_FIELD(char*, l, 0x00);
    if (end == beg) return;
    std::uint64_t i = 0;
    do {
        const char* t = reinterpret_cast<char* const*>(beg)[i];
        alignas(16) std::uint32_t e[4];
        std::uint64_t idx = i;
        std::memcpy(&e[0], &idx, 8);
        e[3] = 0;
        e[2] = static_cast<std::uint32_t>(GB_FIELD(std::uint16_t, t, 0x00)) |
               (static_cast<std::uint32_t>(GB_FIELD(std::uint8_t, t, 0x0c)) << 16) |
               (static_cast<std::uint32_t>(GB_FIELD(std::uint8_t, t, 0x0d)) << 24);
        char* oe = GB_FIELD(char*, out, 0x08);
        if (oe != GB_FIELD(char*, out, 0x10)) {
            std::memcpy(oe, e, 16);
            GB_FIELD(char*, out, 0x08) = oe + 0x10;
        } else {
            sub_1402706f0(out, e);
            char* l2 = GB_FIELD(char*, C, 0x00);
            beg = GB_FIELD(char*, l2, 0x00);
            end = GB_FIELD(char*, l2, 0x08);
        }
        ++i;
    } while (i < static_cast<std::uint64_t>((end - beg) >> 3));
}

// ---------------------------------------------------------------------------
// 0x140330cd0: destroys the std::function members of a renderer closure
// (inlined ~function(), reverse member order).
void DestroyClosureFns_140330cd0(char* self) {
    static constexpr std::uint32_t kSlots[] = {0x258, 0x238, 0x218, 0x1f8, 0x1d8, 0x1b8, 0x198, 0x178, 0x158,
                                               0x138, 0x118, 0x0f8, 0x0d8, 0x0b8, 0x098, 0x070, 0x050, 0x030};
    for (std::uint32_t off : kSlots) {
        Manager m = GB_FIELD(Manager, self, off + 0x10);
        if (m != nullptr) m(self + off, self + off, 3);
    }
}

// ---------------------------------------------------------------------------
// 0x140330ef0: DrawObject (dinosaur): validates the owner and hands eight
// std::function callbacks to the draw routine.
void DrawDinosaur_140330ef0(void** self, std::int32_t id, float f, void* p, std::int32_t n) {
    char* world = GB_FIELD(char*, self[0], 0x1900);
    if (world == nullptr) ThrowLogicError("DrawObject dinosaur owner unavailable");
    sub_14035caf0(GB_FIELD(void*, world, 0x120), GB_FIELD(void*, world, 0x128));
    if (GB_FIELD(std::uint8_t, sub_1407cda80(world + 0x20), 0x20) == 0)
        ThrowLogicError("DrawObject dinosaur owner unavailable");
    void* c1 = self[1];
    void* c0 = self[0];
    FnSlot fns[8] = {
        {nullptr, nullptr, nullptr, nullptr},
        {c1, nullptr, AsMgr(&sub_1403392a0), AsInv(&sub_140339290)},
        {nullptr, nullptr, nullptr, nullptr},
        {c0, nullptr, AsMgr(&sub_1403392f0), AsInv(&sub_1403392e0)},
        {c0, nullptr, AsMgr(&sub_140339330), AsInv(&sub_14033ea30)},
        {c0, nullptr, AsMgr(&sub_140339370), AsInv(&sub_14033bd00)},
        {c0, nullptr, AsMgr(&sub_140339460), AsInv(&sub_1403393b0)},
        {c0, nullptr, AsMgr(&sub_1403394a0), AsInv(&sub_14033bd90)},
    };
    sub_14080ad20(id, f, p, n, fns);
}

// ---------------------------------------------------------------------------
// 0x140331ea0: recorder vector<std::string>::emplace_back(const char*).
void RecorderEmplace_140331ea0(StrVec* vec, const char* const* name) {
    RawStr* e = vec->e;
    if (e != vec->c) {
        const char* src = *name;
        e->p = e->buf;
        if (src == nullptr) sub_140b99940("basic_string: construction from null is not valid");
        std::uint64_t n = __builtin_strlen(src);
        std::uint64_t cap = n;
        if (n > 15) {
            e->p = sub_140ad2550(e, &cap, 0);
            e->cap = cap;
            std::memcpy(e->p, src, n);
        } else if (n == 1) {
            e->buf[0] = *src;
        } else if (n != 0) {
            std::memcpy(e->p, src, n);
        }
        e->p[cap] = 0;
        e->len = cap;
        vec->e = e + 1;
        return;
    }
    RawStr* old = vec->b;
    std::uint64_t size = static_cast<std::uint64_t>(e - old);
    if (size == 0x3ffffffffffffffull) sub_140b99a30("vector::_M_realloc_append");
    std::uint64_t grow = size != 0 ? size : 1;
    std::uint64_t ncap = size + grow;
    if (ncap > 0x3ffffffffffffffull) ncap = 0x3ffffffffffffffull;
    std::uint64_t bytes = ncap * 32;
    RawStr* nb = static_cast<RawStr*>(sub_140af2030(bytes));
    {
        StorageGuard g{nb, bytes};
        char alloc;
        sub_140075c40(nb + size, *name, &alloc);
        g.p = nullptr;
    }
    RawStr* d = nb;
    for (RawStr* s = old; s != e; ++s, ++d) {
        d->p = d->buf;
        if (s->p == s->buf) {
            std::memcpy(d->buf, s->buf, static_cast<std::uint32_t>(s->len + 1));
        } else {
            d->p = s->p;
            d->cap = s->cap;
        }
        d->len = s->len;
    }
    if (old != nullptr)
        sub_140af1ff0(old, static_cast<std::uint64_t>(reinterpret_cast<char*>(vec->c) - reinterpret_cast<char*>(old)));
    vec->b = nb;
    vec->e = d + 1;
    vec->c = reinterpret_cast<RawStr*>(reinterpret_cast<char*>(nb) + bytes);
}

// ---------------------------------------------------------------------------
// 0x140332250: lambda(float x, float y, int a, int b) drawing a "special".
void DrawSpecial_140332250(void** self, const float* x, const float* y, const std::int32_t* a,
                           const std::int32_t* b) {
    char* S = static_cast<char*>(*self);
    std::int32_t va = *a;
    float vy = *y;
    std::int32_t vb = *b;
    float vx = *x;
    const char* name = "special";
    void* rec = GB_FIELD(void*, GB_FIELD(char*, S, 0x10), 0x8b8);
    if (rec != nullptr) RecorderEmplace_140331ea0(static_cast<StrVec*>(rec), &name);
    char* app = GB_FIELD(char*, S, 0x00);
    if (GB_FIELD(void*, app, 0x1900) == nullptr) return;

    SpecialBlock blk;
    blk.res = reinterpret_cast<std::uint64_t>(sub_1401d8ec0(app));
    char* A = reinterpret_cast<char*>(blk.args);
    std::memset(A + 0x08, 0, 0x10);
    GB_FIELD(void*, A, 0x00) = S + 0x08;
    FnSlot fa{S + 0x08, nullptr, AsMgr(&sub_14032d480), AsInv(&sub_14032d470)};
    FnSlot fb{&blk.res, S + 0x18, AsMgr(&sub_14032d4c0), AsInv(&sub_14032df60)};
    std::uint64_t r = sub_14032d470(&fa, A);
    std::memset(A + 0x18, 0, 0x10);
    std::memset(A + 0x24, 0, 0x10);
    GB_FIELD(std::int32_t, A, 0x1c) = -1;
    GB_FIELD(std::uint8_t, A, 0x2e) = 1;
    GB_FIELD(std::uint64_t, A, 0x10) = r;
    GB_FIELD(float, A, 0x00) = vx;
    GB_FIELD(float, A, 0x04) = vy;
    GB_FIELD(std::int32_t, A, 0x08) = va;
    GB_FIELD(std::int32_t, A, 0x0c) = vb;
    sub_14032df60(&fb, A);
}

// ---------------------------------------------------------------------------
// 0x140332470: lambda drawing a tile sprite; item 3724 records "spirit".
void DrawSprite_140332470(void** self, const float* x, const float* y, const std::int32_t* a4,
                          const std::int32_t* a5, const float* a6, const float* a7, const std::int32_t* a8,
                          const std::int32_t* a9, const float* a10, const float* a11, const float* a12,
                          const std::uint8_t* a13, const std::uint8_t* a14) {
    char* S = static_cast<char*>(*self);
    std::int32_t v4 = *a4;
    float vy = *y;
    std::uint8_t v14 = *a14;
    float vx = *x;
    std::uint8_t v13 = *a13;
    float v12 = *a12;
    float v11 = *a11;
    float v10 = *a10;
    std::int32_t v9 = *a9;
    std::int32_t v8 = *a8;
    float v7 = *a7;
    float v6 = *a6;
    std::int32_t v5 = *a5;
    if (*GB_FIELD(std::uint16_t*, S, 0x10) == 0xe8c) {
        const char* name = "spirit";
        void* rec = GB_FIELD(void*, GB_FIELD(char*, S, 0x08), 0x8b8);
        if (rec != nullptr) RecorderEmplace_140331ea0(static_cast<StrVec*>(rec), &name);
    }
    char* app = GB_FIELD(char*, S, 0x00);
    if (GB_FIELD(void*, app, 0x1900) == nullptr) return;
    void* tex = sub_1401d8ec0(app);
    std::uint64_t zero16[2] = {0, 0};
    float pb[2] = {v11 + vx, v12 + vy};
    float pa[2] = {v6, v7};
    sub_1405e01a0(tex, vx, vy, v4, v5, pa, v8, v9, v10, pb, v13, v14, GB_FIELD(void*, S, 0x18), zero16);
}

// ---------------------------------------------------------------------------
// 0x1403326b0: lambda(int& h, int& m, int& s): wall clock (12-hour) from the
// app's elapsed-seconds callback; records "wallclock".
std::int32_t WallClock_1403326b0(void** self, std::int32_t* h, std::int32_t* m, std::int32_t* s) {
    const char* name = "wallclock";
    void* rec = GB_FIELD(void*, self[1], 0x8b8);
    if (rec != nullptr) RecorderEmplace_140331ea0(static_cast<StrVec*>(rec), &name);
    char* app = static_cast<char*>(self[0]);
    std::int32_t hh, mm, ss;
    if (GB_FIELD(void*, app, 0x988) != nullptr) {
        std::int32_t t = GB_FIELD(IntFn, app, 0x990)(app + 0x978);
        hh = t / 3600;
        mm = (t % 3600) / 60;
        ss = t % 60;
    } else {
        ss = 0;
        mm = 0;
        hh = 0;
    }
    *h = hh;
    *m = mm;
    *s = ss;
    std::int32_t r = *h;
    if (r > 12) {
        r -= 12;
        *h = r;
    }
    return r;
}

// ---------------------------------------------------------------------------
// 0x1403327a0: std::function copy-assignment (copy into a temporary, swap,
// destroy the temporary).
void FunctionAssign_1403327a0(FnSlot* self, const FnSlot* other) {
    alignas(16) void* tmp[4] = {nullptr, nullptr, nullptr, nullptr};
    Manager om = other->mgr;
    void* mi[2] = {nullptr, nullptr};
    if (om != nullptr) {
        om(tmp, const_cast<FnSlot*>(other), 2);
        mi[0] = reinterpret_cast<void*>(other->mgr);
        mi[1] = other->inv;
    }
    void* s0 = self->s0;
    void* s1 = self->s1;
    self->s0 = tmp[0];
    self->s1 = tmp[1];
    Manager old_m = self->mgr;
    void* old_i = self->inv;
    tmp[0] = s0;
    tmp[1] = s1;
    tmp[2] = reinterpret_cast<void*>(old_m);
    tmp[3] = old_i;
    self->mgr = reinterpret_cast<Manager>(mi[0]);
    self->inv = mi[1];
    if (old_m != nullptr) old_m(tmp, tmp, 3);
}

}  // namespace gt::world

GB_HOOK(0x14032f550, gt::world::TileTimerStep_14032f550)
GB_HOOK(0x14032f780, gt::world::TreeTileUpdate_14032f780)
GB_HOOK(0x14032f9d0, gt::world::OverrideSheetFrames_14032f9d0)
GB_HOOK(0x14032fa40, gt::world::HasItem_14032fa40)
GB_HOOK(0x14032fa70, gt::world::PhaseSin_14032fa70)
GB_HOOK(0x14032fab0, gt::world::RandMod_14032fab0)
GB_HOOK(0x14032fae0, gt::world::RandRange_14032fae0)
GB_HOOK(0x14032fb30, gt::world::TilePathTest_14032fb30)
GB_HOOK(0x14032ff30, gt::world::SpawnParticle_14032ff30)
GB_HOOK(0x140330540, gt::world::DrawCrack_140330540)
GB_HOOK(0x140330c00, gt::world::CollectTiles_140330c00)
GB_HOOK(0x140330cd0, gt::world::DestroyClosureFns_140330cd0)
GB_HOOK(0x140330ef0, gt::world::DrawDinosaur_140330ef0)
GB_HOOK(0x140331ea0, gt::world::RecorderEmplace_140331ea0)
GB_HOOK(0x140332250, gt::world::DrawSpecial_140332250)
GB_HOOK(0x140332470, gt::world::DrawSprite_140332470)
GB_HOOK(0x1403326b0, gt::world::WallClock_1403326b0)
GB_HOOK(0x1403327a0, gt::world::FunctionAssign_1403327a0)
