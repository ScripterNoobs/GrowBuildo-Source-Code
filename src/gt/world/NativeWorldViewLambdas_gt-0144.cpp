// Batch gt-0144 (index 143): NativeWorldView lambda bodies and std::function
// managers at 0x140256ee0..0x140258afd (text/chunks/14024e4c0.asm).
// Translated from the objdump of out/base.exe (the Hex-Rays output of this
// range is full of JUMPOUTs after the noreturn std::__throw_* calls).
//
// std::function layout (GCC): _Any_data storage[16] +0x00, _M_manager +0x10,
// _M_invoker +0x18.  Manager ops: 0 get_type_info, 1 get_functor_ptr,
// 2 clone_functor, 3 destroy_functor.  Lambda names come from the typeinfo
// name strings (NativeWorldView::ApplyAcceleration / MoveActor lambdas).
//
// Objects are opaque here (no owning struct header yet); fields are reached by
// observed offset:
//   world view +0x1940 -> render state (+0xa28 u32 tick copy, +0x720
//   std::function returning a 32-byte block, +0xa50 16-byte copy of it),
//   +0x1960 returned sub-object, +0x1b40, +0x958 (vector<4-byte> at +8/+0x10).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                  // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);          // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                  // __cxa_allocate_exception
void sub_140af2410(void* e);                              // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);            // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* e);                              // std::logic_error::~logic_error
[[noreturn]] void sub_140b99cb0();                        // std::__throw_bad_function_call
[[noreturn]] void sub_140b99ad0(const char* fmt, std::uint64_t n, std::uint64_t size);  // std::__throw_out_of_range_fmt

// original code
void* sub_140008d50();                                    // singleton getter (lazy new 0x115f0)
void* sub_140241220(void* tree, void* hint, void* key_tuple);  // map _M_emplace_hint_unique(piecewise, tuple<key&>)
std::int32_t sub_14073eba0(void* item, std::int32_t field);
std::int32_t sub_14073eb40(void* item, std::int32_t field);
void* sub_14082ae00(void* ctx);
void sub_14082ae80(void* ctx, void* target, std::int32_t a, std::int32_t b, float scale, std::int32_t color);
float sub_1401911b0(float a, float b);
float sub_1401912c0(float a, float b);
void sub_140787fe0(float h, float s, float v, std::int32_t* r, std::int32_t* g, std::int32_t* b);
void sub_1407a6de0(void* obj, std::int32_t a, std::int32_t b, std::uint64_t pos, std::uint64_t scale,
                   std::int32_t c, std::int32_t d, std::uint64_t e, std::int32_t f, std::int32_t g, void* h);
std::uint64_t sub_1407a65a0(void* p, std::uint64_t pos);
}

namespace gt::world {

namespace {

#define F(T, B, OFF) GB_FIELD(T, B, OFF)

struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

// new std::logic_error(msg) thrown with the original typeinfo/dtor.
[[noreturn]] void ThrowLogic(const char* msg) {
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140aa5ba0(e, msg);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

inline void FnCheck(char* base, std::uint64_t off) {
    if (F(void*, base, off + 0x10) == nullptr) sub_140b99cb0();
}

template <class R, class... A>
inline R FnCall(char* base, std::uint64_t off, A... a) {
    using Fp = R (*)(void*, A...);
    return F(Fp, base, off + 0x18)(base + off, a...);
}

inline std::uint32_t Bits(float f) {
    std::uint32_t u;
    std::memcpy(&u, &f, 4);
    return u;
}
inline std::uint64_t Pack(float x, float y) {
    return static_cast<std::uint64_t>(Bits(x)) | (static_cast<std::uint64_t>(Bits(y)) << 32);
}

// Inlined render-state refresh: +0xa28 = singleton->+0xe59c, then +0xa50 =
// {r[0..8), r[0x18..0x20)} of the 32-byte block returned by the std::function
// at +0x720 (movups/movups/shufps $0xe4).  Returns the block pointer.
inline char* SyncState(char* v) {
    char* g = static_cast<char*>(sub_140008d50());
    F(std::uint32_t, v, 0xa28) = F(std::uint32_t, g, 0xe59c);
    FnCheck(v, 0x720);
    char* r = FnCall<char*>(v, 0x720);
    std::uint64_t lo, hi;
    std::memcpy(&lo, r, 8);
    std::memcpy(&hi, r + 0x18, 8);
    std::memcpy(v + 0xa50, &lo, 8);
    std::memcpy(v + 0xa58, &hi, 8);
    return r;
}

inline std::int32_t IndexOf248(char* world, char* elem) {
    std::int64_t d = static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(elem) -
                                               reinterpret_cast<std::uintptr_t>(F(char*, world, 0x68)));
    return static_cast<std::int32_t>(static_cast<std::uint64_t>(d >> 3) * 0xef7bdef7bdef7bdfull);
}

// vector<Item(0x118)>::at(idx) of the db returned by the std::function at fx+0.
inline char* ItemAt(char* fx, std::uint32_t idx) {
    FnCheck(fx, 0);
    char* db = FnCall<char*>(fx, 0);
    char* b = F(char*, db, 8);
    std::int64_t d = static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(F(char*, db, 0x10)) -
                                               reinterpret_cast<std::uintptr_t>(b));
    std::uint64_t size = static_cast<std::uint64_t>(d >> 3) * 0xaf8af8af8af8af8bull;
    if (idx >= size) sub_140b99ad0(GB_GP(const char, 0x140bfc530), idx, size);
    return b + static_cast<std::uint64_t>(idx) * 0x118;
}

inline bool ManagerLocal(void** dest, void** src, std::int32_t op, void* ti) {
    if (op == 0) { *dest = ti; return false; }
    if (op == 1) { *dest = src; return false; }
    if (op == 2) { *dest = *src; }
    return false;
}

inline bool ManagerHeap(void** dest, void** src, std::int32_t op, void* ti, std::uint64_t size) {
    switch (op) {
    case 0: *dest = ti; break;
    case 1: *dest = *src; break;
    case 2: {
        void* s = *src;
        void* p = sub_140af2030(size);
        std::memcpy(p, s, size);
        *dest = p;
        break;
    }
    case 3:
        if (*dest != nullptr) sub_140af1ff0(*dest, size);
        break;
    default: break;
    }
    return false;
}

}  // namespace

// 0x140256ee0: ++**counter; drand48-style LCG step on the state behind the
// pointer at 0x140d04bc0; returns state >> 17.
std::uint64_t sub_140256ee0(std::int32_t** counter) {
    std::uint64_t* st = GB_G(std::uint64_t*, 0x140d04bc0);
    **counter += 1;
    std::uint64_t v = (0x5deece66dull * *st + 0xb) & 0xffffffffffffull;
    *st = v;
    return v >> 17;
}

// 0x140256f20: ApplyAcceleration(...)::{lambda()#2} manager
bool sub_140256f20(void** dest, void** src, std::int32_t op) {
    return ManagerLocal(dest, src, op, GB_GP(void, 0x140c00ed0));
}

// 0x140256f60: returns the first stored qword.
std::uint64_t sub_140256f60(const std::uint64_t* p) { return *p; }

// 0x140256f70: ApplyAcceleration(...)::{lambda()#4} manager
bool sub_140256f70(void** dest, void** src, std::int32_t op) {
    return ManagerLocal(dest, src, op, GB_GP(void, 0x140c00eb0));
}

// 0x140256fb0: ApplyAcceleration(...)::{lambda()#5} manager (empty lambda)
bool sub_140256fb0(void** dest, void* src, std::int32_t op) {
    if (op == 0) { *dest = GB_GP(void, 0x140c00ea0); return false; }
    if (op == 1) *dest = src;
    return false;
}

// 0x140256fe0: ApplyAcceleration(...)::{lambda()#7} manager
bool sub_140256fe0(void** dest, void** src, std::int32_t op) {
    return ManagerLocal(dest, src, op, GB_GP(void, 0x140c00e80));
}

// 0x140257020: refresh state of (*fn)->+0x1940; returns (*fn)+0x1960.
char* sub_140257020(char** fn) {
    char* v = F(char*, fn[0], 0x1940);
    SyncState(v);
    return fn[0] + 0x1960;
}

// 0x140257090: ++*fn[0]; refresh fn[1]->+0x1940; returns fn[1]+0x1960.
char* sub_140257090(char** fn) {
    *reinterpret_cast<std::int32_t*>(fn[0]) += 1;
    char* v = F(char*, fn[1], 0x1940);
    SyncState(v);
    return fn[1] + 0x1960;
}

// 0x140257100: forwards (fn[1], elem, index-of-elem) to the std::function at
// fn[0]+0x88.
std::uint64_t sub_140257100(char** fn, void*, char* elem) {
    char* o = fn[0];
    char* a = fn[1];
    char* elem_slot = elem;
    std::int32_t idx = IndexOf248(F(char*, o, 0), elem);
    FnCheck(o, 0x88);
    return FnCall<std::uint64_t>(o, 0x88, static_cast<void*>(a), &elem_slot, &idx);
}

// 0x140257170: cap[0]->+0x2c9 = (cap[1]->+0xb8 != 0); forwards (cap[0], byte)
// to the std::function at cap[2]+0x68.
std::uint64_t sub_140257170(char*** fn, void*, const std::uint8_t* flag) {
    char** cap = fn[0];
    std::uint8_t b = *flag;
    char* a = cap[0];
    char* f = cap[2];
    F(bool, a, 0x2c9) = F(std::uint8_t, cap[1], 0xb8) != 0;
    FnCheck(f, 0x68);
    return FnCall<std::uint64_t>(f, 0x68, static_cast<void*>(a), &b);
}

// 0x1402571c0
std::uint64_t sub_1402571c0(char** fn, void*, char* elem, std::uint64_t a4, std::uint64_t a5) {
    char* o = fn[0];
    char* a = fn[1];
    std::int32_t idx = IndexOf248(F(char*, o, 0), elem);
    FnCheck(o, 0xa8);
    return FnCall<std::uint64_t>(o, 0xa8, static_cast<void*>(a), static_cast<void*>(elem), &idx, a4, a5);
}

// 0x140257230
std::uint64_t sub_140257230(char** fn, void*, const std::int32_t* a3, const std::int32_t* a4,
                            const std::int32_t* a5) {
    std::int32_t v4 = *a4;
    char* a = fn[1];
    std::int32_t v5 = *a5;
    char* o = fn[0];
    std::int32_t v3 = *a3;
    FnCheck(o, 0xc8);
    return FnCall<std::uint64_t>(o, 0xc8, static_cast<void*>(a), &v3, &v4, &v5);
}

// 0x140257290: forwards (elem, index-of-elem) to the std::function at fn[0]+0x108.
std::uint64_t sub_140257290(char** fn, char* elem) {
    char* o = fn[0];
    std::int32_t idx = IndexOf248(F(char*, o, 0), elem);
    FnCheck(o, 0x108);
    return FnCall<std::uint64_t>(o, 0x108, static_cast<void*>(elem), &idx);
}

// 0x1402572f0: refresh (*fn)->+0x1940; returns its +0xa28.
char* sub_1402572f0(char** fn) {
    char* v = F(char*, fn[0], 0x1940);
    SyncState(v);
    return v + 0xa28;
}

// 0x140257350: same as 0x140257020.
char* sub_140257350(char** fn) {
    char* v = F(char*, fn[0], 0x1940);
    SyncState(v);
    return fn[0] + 0x1960;
}

// 0x1402573c0: refresh fn[0]; returns its +0xa28.
char* sub_1402573c0(char** fn) {
    char* v = fn[0];
    SyncState(v);
    return v + 0xa28;
}

// 0x140257420: refresh fn[0]; returns fn[1]+0x1960.
char* sub_140257420(char** fn) {
    char* v = fn[0];
    SyncState(v);
    return fn[1] + 0x1960;
}

// 0x140257480: refresh fn[0] (rax = the std::function result).
char* sub_140257480(char** fn) {
    return SyncState(fn[0]);
}

// 0x1402574d0: same as 0x1402572f0.
char* sub_1402574d0(char** fn) {
    char* v = F(char*, fn[0], 0x1940);
    SyncState(v);
    return v + 0xa28;
}

// 0x140257530: same as 0x140257480.
char* sub_140257530(char** fn) {
    return SyncState(fn[0]);
}

// 0x140257580: &cap->+8 vector<0x118>[elem->+0x14 (u16)] or throw.
char* sub_140257580(char*** fn, char* elem) {
    std::uint64_t idx = F(std::uint16_t, elem, 0x14);
    char* p = F(char*, fn[0], 8);
    char* b = F(char*, p, 8);
    std::int64_t d = static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(F(char*, p, 0x10)) -
                                               reinterpret_cast<std::uintptr_t>(b));
    std::uint64_t size = static_cast<std::uint64_t>(d >> 3) * 0xaf8af8af8af8af8bull;
    if (idx < size) {
        std::uintptr_t r = reinterpret_cast<std::uintptr_t>(b) + idx * 0x118;
        if (r != 0) return reinterpret_cast<char*>(r);
    }
    ThrowLogic(GB_GP(const char, 0x140bfc360));  // "vertical contact metadata unavailable"
}

// 0x140257610
char* sub_140257610(void*, char** p) {
    char* r = F(char*, p[0], 8);
    if (r != nullptr) return r;
    ThrowLogic(GB_GP(const char, 0x140bfc388));  // "horizontal contact world unavailable"
}

// 0x140257670: std::array<u16, 9>::at(*idx) of (*fn)->+0x18 (+0x20 data).
std::uint64_t sub_140257670(char** fn, void*, const std::int32_t* idx) {
    std::uint64_t i = static_cast<std::uint64_t>(static_cast<std::int64_t>(*idx));
    char* o = F(char*, fn[0], 0x18);
    if (o == nullptr) ThrowLogic(GB_GP(const char, 0x140bfc3b0));  // "horizontal clothing owner unavailable"
    if (i > 8) sub_140b99ad0(GB_GP(const char, 0x140bfc3d8), i, 9);
    return F(std::uint16_t, o, 0x20 + i * 2);
}

// 0x1402576f0
char* sub_1402576f0(char** fn, char* p) {
    char* a = fn[1];
    if (F(char*, p, 8) == fn[0]) return a + 0x1960;
    ThrowLogic(GB_GP(const char, 0x140bfc410));  // "floor current world unavailable"
}

// 0x140257760
char* sub_140257760(char** fn) {
    char* o = F(char*, fn[0], 0x1b40);
    if (o != nullptr) return F(char*, F(char*, o, 0), 0xf8);
    ThrowLogic(GB_GP(const char, 0x140bfc430));  // "controller arcade owner unavailable"
}

// 0x1402577d0: copies four bytes of the arcade object when it matches *token.
std::uint8_t* sub_1402577d0(char** fn, char* const* token, std::uint8_t* o_a0, std::uint8_t* o_ac,
                            std::uint8_t* o_b8, std::uint8_t* o_c4) {
    char* a = F(char*, F(char*, F(char*, fn[0], 0x1b40), 0), 0xf8);
    if (a != *token) ThrowLogic(GB_GP(const char, 0x140bfc454));  // "controller arcade token"
    std::uint8_t b8 = F(std::uint8_t, a, 0xb8);
    std::uint8_t c4 = F(std::uint8_t, a, 0xc4);
    std::uint8_t ac = F(std::uint8_t, a, 0xac);
    std::uint8_t a0 = F(std::uint8_t, a, 0xa0);
    *o_a0 = a0;
    *o_ac = ac;
    *o_b8 = b8;
    *o_c4 = c4;
    return o_c4;
}

// 0x140257870: 1-based tile lookup in (*fn)->+0x68 vector<0xf8>; returns
// (u16 +0 << 16) | u16 +0x1a.
std::uint64_t sub_140257870(char** fn, const std::uint32_t* id) {
    std::uint32_t n = *id;
    char* o = fn[0];
    if (n != 0) {
        char* b = F(char*, o, 0x68);
        std::int64_t d = static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(F(char*, o, 0x70)) -
                                                   reinterpret_cast<std::uintptr_t>(b));
        std::uint64_t size = static_cast<std::uint64_t>(d >> 3) * 0xef7bdef7bdef7bdfull;
        if (size >= n) {
            char* e = b + static_cast<std::uint64_t>(n - 1u) * 0xf8;
            std::uint32_t r = (static_cast<std::uint32_t>(F(std::uint16_t, e, 0)) << 16) |
                              F(std::uint16_t, e, 0x1a);
            return r;
        }
    }
    ThrowLogic(GB_GP(const char, 0x140bfc470));  // "local parent physical tile unavailable"
}

// 0x140257910
char* sub_140257910(char** fn) {
    char* v = F(char*, fn[0], 0x1940);
    if (v == nullptr) ThrowLogic(GB_GP(const char, 0x140bfc497));  // "local parent game unavailable"
    SyncState(v);
    return v + 0xa28;
}

// 0x1402579c0
char* sub_1402579c0(char** fn) {
    char* v = F(char*, fn[0], 0x1940);
    if (v == nullptr) ThrowLogic(GB_GP(const char, 0x140bfc4b8));  // "CheckData game owner unavailable"
    return SyncState(v);
}

// 0x140257a70: refresh, verify *owner == state, then find the entry whose
// int16 +0 equals *id in the vector<4-byte> at (*fn)->+0x958.
char* sub_140257a70(char** fn, char* const* owner, const std::int32_t* id) {
    std::int32_t key = *id;
    char* want = *owner;
    char* v = F(char*, fn[0], 0x1940);
    SyncState(v);
    v += 0xa28;
    if (want == v) {
        char* o = F(char*, fn[0], 0x958);
        if (o != nullptr) {
            char* end = F(char*, o, 0x10);
            for (char* it = F(char*, o, 8); it != end; it += 4) {
                if (key == static_cast<std::int32_t>(F(std::int16_t, it, 0))) return it;
            }
            return nullptr;
        }
    }
    ThrowLogic(GB_GP(const char, 0x140bfc4e0));  // "punch inventory owner unavailable"
}

// 0x140257bf0
char* sub_140257bf0(char*** fn) {
    char** cap = fn[0];
    char* v = cap[0];
    SyncState(v);
    if (F(char*, v, 0xa30) == cap[1]) return cap[2] + 0x1960;
    ThrowLogic(GB_GP(const char, 0x140bfc508));  // "acceleration current world unavailable"
}

// 0x140257ca0: per-tile draw lambda (captures: world, tile, color source, draw
// context with std::functions at +0x00.. +0x150).
void sub_140257ca0(char*** fn, const std::int32_t* idp, const float* a3, const float* a4) {
    char** cap = fn[0];
    std::int32_t id = *idp;
    char* obj = cap[0];
    if (F(std::uint8_t, obj, 0x848) != 0) {
        std::uint32_t key = F(std::uint16_t, cap[1], 2);
        char* hdr = obj + 0x2a8;
        char* res = hdr;
        char* n = F(char*, obj, 0x2b0);
        while (n != nullptr) {
            if (F(std::uint32_t, n, 0x20) < key) {
                n = F(char*, n, 0x18);
            } else {
                res = n;
                n = F(char*, n, 0x10);
            }
        }
        if (res == hdr || key < F(std::uint32_t, res, 0x20)) {
            std::uint32_t* kp = &key;
            res = static_cast<char*>(sub_140241220(obj + 0x2a0, res, &kp));
        }
        F(std::int32_t, res, 0x30) += 1;
        F(std::int32_t, res, 0x40) = id;
    }
    if (id <= 0) return;

    char* src = cap[2];
    char* fx = cap[3];
    char* item = ItemAt(fx, static_cast<std::uint32_t>(id));
    struct Ctx {
        char* fx;
        const float* a4;
        const float* a3;
    } ctx{fx, a4, a3};

    if (sub_14073eba0(item, 4) == 0x13 && id != 0x263 && id != 0x1167) {
        FnCheck(fx, 0x40);
        void* v = FnCall<void*>(fx, 0x40);
        void* vslot = v;
        FnCheck(fx, 0x80);
        if (FnCall<std::int32_t>(fx, 0x80, &vslot) == 1) {
            void* v2 = v;
            std::int32_t w = 16, h = 16;
            FnCheck(fx, 0xa0);
            FnCall<void>(fx, 0xa0, &v2, &w, &h);
            void* v3 = v;
            std::uint8_t z = 0;
            FnCheck(fx, 0xc0);
            FnCall<void>(fx, 0xc0, &v3, &z);
        }
        std::int32_t c0 = sub_14073eba0(item, 0x48);
        sub_14082ae00(fx);
        std::int32_t k0 = sub_14073eb40(item, 0x44);
        float x = sub_1401911b0(a4[0], a3[0]);
        float y = sub_1401911b0(a4[1], a3[1]);
        sub_1407a6de0(v, k0, 0, Pack(x, y), 0x3f19999a3f19999aull, c0, 0, 0, 0, 0, fx + 0xe0);
        std::int32_t q = sub_14073eba0(item, 0x4c);
        std::int32_t m1 = -1;
        float s06 = 0.6f;  // 0x3f19999a
        FnCheck(fx, 0x60);
        std::int32_t c1 = FnCall<std::int32_t>(fx, 0x60, &q, &m1, &s06);
        sub_14082ae00(fx);
        std::int32_t k1 = sub_14073eb40(item, 0x45);
        x = sub_1401911b0(a4[0], a3[0]);
        y = sub_1401911b0(a4[1], a3[1]);
        sub_1407a6de0(v, k1, 1, Pack(x, y), 0x3f19999a3f19999aull, c1, 0, 0, 0, 0, fx + 0xe0);
        return;
    }

    void* tgt;
    std::int32_t col, row;  // r14, r15
    if ((sub_14073eb40(item, 0x37) & 8) != 0) {
        std::int32_t two = 2;
        std::uint8_t z = 0;
        FnCheck(fx, 0x20);
        row = 7;
        col = 12;
        tgt = FnCall<void*>(fx, 0x20, &two, &z);
    } else {
        std::int32_t idc = id;
        std::uint8_t one = 1;
        FnCheck(fx, 0x20);
        tgt = FnCall<void*>(fx, 0x20, &idc, &one);
        col = sub_14073eb40(item, 0x24);
        row = sub_14073eb40(item, 0x25);
        switch (static_cast<std::uint32_t>(sub_14073eba0(item, 0x28))) {
        case 1:
        case 6: break;
        case 2:
        case 5:
            col += 4;
            row += 1;
            break;
        case 3:
        case 7:
        case 8:
        case 9: col += 3; break;
        case 4: col += 4; break;
        default:
            row = 0;
            col = 0;
            break;
        }
        if (sub_14073eba0(item, 4) == 0x14) {
            if (sub_14073eba0(item, 0x40) == 3) row = row + row;
        }
        if (sub_14073eba0(item, 0) == 0xc80 || sub_14073eba0(item, 0) == 0xc58) col += 1;
    }

    std::int32_t color = -1;
    if (sub_14073eba0(item, 0x1c) == 0x19) {
        float one = GB_G(float, 0x140c01500);
        std::int32_t b8, c0, c8;
        sub_140787fe0(F(float, src, 0x10), one, one, &b8, &c0, &c8);
        std::uint32_t c = static_cast<std::uint32_t>(c0) << 16;
        c += static_cast<std::uint32_t>(c8) << 24;
        c += static_cast<std::uint32_t>(b8) << 8;
        c |= 0xffu;
        color = static_cast<std::int32_t>(c);
    }
    if (sub_14073eba0(item, 0x1c) == 0x24) {
        char* it2 = ItemAt(fx, static_cast<std::uint32_t>(id) + 1u);
        color = sub_14073eba0(it2, 0x4c);
    }
    if (id == 0x65a)
        ThrowLogic(GB_GP(const char, 0x140bfc580));  // "original tree fruit Battle flag null-object dereference unavailable"

    std::int32_t kind = sub_14073eba0(item, 0x1c);
    std::uint32_t kk = static_cast<std::uint32_t>(kind - 0x14);
    if (kk <= 0x13) {
        if (((0xc0085u >> kk) & 1u) != 0 && (sub_14073eb40(item, 0x37) & 8) == 0) {
            char* it2 = ItemAt(fx, static_cast<std::uint32_t>(id) + 1u);
            std::int32_t c = sub_14073eba0(it2, 0x48);
            float s = GB_G(float, 0x140c01524);
            sub_14082ae80(&ctx, tgt, col, row, s, c);
            std::int32_t c2 = -1;
            if (sub_14073eba0(item, 0x1c) != 0x26) c2 = sub_14073eba0(it2, 0x4c);
            sub_14082ae80(&ctx, tgt, col + 1, row, s, c2);
            return;
        }
        if (kind == 0x1a) {
            float s = GB_G(float, 0x140c01524);
            sub_14082ae80(&ctx, tgt, col, row + 1, s, color);
        }
    } else if (kind == 6 && static_cast<std::uint32_t>(sub_14073eba0(item, 0x6c) - 0x19) <= 1u) {
        void* p = sub_14082ae00(fx);
        float x = sub_1401911b0(a3[0], a4[0]);
        float a3y = a3[1];
        float a4y = a4[1];
        float t = sub_1401912c0(GB_G(float, 0x140c0152c), GB_G(float, 0x140c01528));
        t = sub_1401911b0(t, a3y);
        float y = sub_1401911b0(t, a4y);
        std::uint64_t pair = sub_1407a65a0(p, Pack(x, y));
        FnCheck(fx, 0x120);
        void* r = FnCall<void*>(fx, 0x120);
        std::int32_t s = sub_14073eba0(item, 0);
        char* q = static_cast<char*>(sub_14082ae00(fx));
        float t2 = sub_1401912c0(F(float, q, 8), GB_G(float, 0x140c01520));
        t2 = sub_1401912c0(t2, GB_G(float, 0x140c01528));
        void* rslot = r;
        std::int32_t sslot = s;
        std::int32_t zero = 0;
        float tslot = t2;
        FnCheck(fx, 0x140);
        FnCall<void>(fx, 0x140, &rslot, &sslot, &tslot, &pair, &zero);
        return;
    }
    float s = GB_G(float, 0x140c01524);
    sub_14082ae80(&ctx, tgt, col, row, s, color);
    if (id == 0x7fc) sub_14082ae80(&ctx, tgt, col + 1, row, s, color);
}

// Heap-stored lambda managers (MoveActor / tile lambdas; sizes from new/delete).
// 0x140258660
bool sub_140258660(void** dest, void** src, std::int32_t op) {
    return ManagerHeap(dest, src, op, GB_GP(void, 0x140c014d0), 0x20);
}
// 0x1402586f0: MoveActor(...)::{lambda(WorldTileMap&, float x4, vector<WorldTileData*>&, int x3)#1}
bool sub_1402586f0(void** dest, void** src, std::int32_t op) {
    return ManagerHeap(dest, src, op, GB_GP(void, 0x140c01450), 0x30);
}
// 0x140258790
bool sub_140258790(void** dest, void** src, std::int32_t op) {
    return ManagerHeap(dest, src, op, GB_GP(void, 0x140c01420), 0x20);
}
// 0x140258820
bool sub_140258820(void** dest, void** src, std::int32_t op) {
    return ManagerHeap(dest, src, op, GB_GP(void, 0x140c013e0), 0x18);
}
// 0x1402588b0
bool sub_1402588b0(void** dest, void** src, std::int32_t op) {
    return ManagerHeap(dest, src, op, GB_GP(void, 0x140c013d0), 0x30);
}
// 0x140258950
bool sub_140258950(void** dest, void** src, std::int32_t op) {
    return ManagerHeap(dest, src, op, GB_GP(void, 0x140c01390), 0x18);
}
// 0x1402589e0
bool sub_1402589e0(void** dest, void** src, std::int32_t op) {
    return ManagerHeap(dest, src, op, GB_GP(void, 0x140c01380), 0x18);
}
// 0x140258a70
bool sub_140258a70(void** dest, void** src, std::int32_t op) {
    return ManagerHeap(dest, src, op, GB_GP(void, 0x140c01370), 0x18);
}

#undef F

}  // namespace gt::world

GB_HOOK(0x140256ee0, gt::world::sub_140256ee0)
GB_HOOK(0x140256f20, gt::world::sub_140256f20)
GB_HOOK(0x140256f60, gt::world::sub_140256f60)
GB_HOOK(0x140256f70, gt::world::sub_140256f70)
GB_HOOK(0x140256fb0, gt::world::sub_140256fb0)
GB_HOOK(0x140256fe0, gt::world::sub_140256fe0)
GB_HOOK(0x140257020, gt::world::sub_140257020)
GB_HOOK(0x140257090, gt::world::sub_140257090)
GB_HOOK(0x140257100, gt::world::sub_140257100)
GB_HOOK(0x140257170, gt::world::sub_140257170)
GB_HOOK(0x1402571c0, gt::world::sub_1402571c0)
GB_HOOK(0x140257230, gt::world::sub_140257230)
GB_HOOK(0x140257290, gt::world::sub_140257290)
GB_HOOK(0x1402572f0, gt::world::sub_1402572f0)
GB_HOOK(0x140257350, gt::world::sub_140257350)
GB_HOOK(0x1402573c0, gt::world::sub_1402573c0)
GB_HOOK(0x140257420, gt::world::sub_140257420)
GB_HOOK(0x140257480, gt::world::sub_140257480)
GB_HOOK(0x1402574d0, gt::world::sub_1402574d0)
GB_HOOK(0x140257530, gt::world::sub_140257530)
GB_HOOK(0x140257580, gt::world::sub_140257580)
GB_HOOK(0x140257610, gt::world::sub_140257610)
GB_HOOK(0x140257670, gt::world::sub_140257670)
GB_HOOK(0x1402576f0, gt::world::sub_1402576f0)
GB_HOOK(0x140257760, gt::world::sub_140257760)
GB_HOOK(0x1402577d0, gt::world::sub_1402577d0)
GB_HOOK(0x140257870, gt::world::sub_140257870)
GB_HOOK(0x140257910, gt::world::sub_140257910)
GB_HOOK(0x1402579c0, gt::world::sub_1402579c0)
GB_HOOK(0x140257a70, gt::world::sub_140257a70)
GB_HOOK(0x140257bf0, gt::world::sub_140257bf0)
GB_HOOK(0x140257ca0, gt::world::sub_140257ca0)
GB_HOOK(0x140258660, gt::world::sub_140258660)
GB_HOOK(0x1402586f0, gt::world::sub_1402586f0)
GB_HOOK(0x140258790, gt::world::sub_140258790)
GB_HOOK(0x140258820, gt::world::sub_140258820)
GB_HOOK(0x1402588b0, gt::world::sub_1402588b0)
GB_HOOK(0x140258950, gt::world::sub_140258950)
GB_HOOK(0x1402589e0, gt::world::sub_1402589e0)
GB_HOOK(0x140258a70, gt::world::sub_140258a70)
