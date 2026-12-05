// gt-0282 (batch index 281): native verification-harness lambdas around the
// world/tile/inventory UI ("Native tile-create", "Native seed ghost",
// clothing/damage/wall-hang/instrument probes), the 8-Variant list object
// (vtable 0x140c49588, 0x248 bytes), map node erase helpers, the
// NativeBackgroundFamilyHost item-database accessor and the
// GT_VERIFY_CLOTHING_TILE_CREATE state machine.
//
// Translated from Hex-Rays (ida-full) and cross-checked against the
// disassembly (text/chunks/1404005f0.asm, out/cache/text.dis).  Lambdas are
// written as free functions taking the closure (or std::function _Any_data)
// pointer in rcx exactly like the binary.
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_inventory.hpp>

using gt::inventory::CxxString;
using gt::inventory::Vec2f;

extern "C" {
void* sub_1405e9310(void* a, void* b);
void sub_140ad2440(void* dst, const void* src);                         // string::_M_assign
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);  // string::_M_create
void sub_140acf650(void* str);                                          // string::~string
void sub_140af1ff0(void* p, std::uint64_t size);                        // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);                                // operator new
void sub_1405f3ae0(void* obj, std::uint32_t a, std::uint32_t b, std::uint32_t c, std::uint32_t d);
std::uint64_t sub_1405f3f70(void* obj, std::uint32_t a, std::uint32_t b);
void sub_140088ca0(void* sig, void* variant);                           // Variant onChanged signal
std::uint64_t sub_1405d3270(std::uint32_t a1, float x, float y, std::uint32_t a4);
std::uint64_t sub_1405c0d60(const char* fmt, ...);                      // log
void sub_140305160(const char* fmt, ...);                               // log (verification)
Vec2f* sub_1402cdf80(Vec2f* out, void* obj, std::int64_t index);
Vec2f* sub_1405faaa0(Vec2f* out, void* ent);                            // GetPos2DEntity
void sub_140061ac0(void* app, float x, float y);
void sub_14006c980(void* app);
void sub_14006c810(void* app);
void sub_14006c8d0(void* app);
void* sub_1405cfad0(void* db, CxxString* name);                         // VariantDB::GetVar
void* sub_140af2120(std::uint64_t size);                                // __cxa_allocate_exception
void sub_140af2410(void* e);                                            // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);         // __cxa_throw
void sub_140075c40(CxxString* out, const char* s, void* alloc);         // string(const char*, alloc)
CxxString* sub_140ad0ee0(CxxString* s, const char* t);                  // string::append(const char*)
void sub_140ad27c0(CxxString* dst, CxxString* src);                     // string move ctor
void sub_140aa5c90(void* e, CxxString* what);                           // logic_error(const string&)
void sub_140aa5e20(void* e);                                            // ~logic_error
void sub_140abd5c0(void* e, const char* what);                          // runtime_error(const char*)
void sub_140abd840(void* e);                                            // ~runtime_error
[[noreturn]] void sub_140b99cb0();                                      // __throw_bad_function_call
[[noreturn]] void sub_140b99a80(const char* what);                      // __throw_out_of_range
std::uint32_t sub_14073eba0(void* item, std::uint64_t field);
void sub_140809320(void* p);
std::int32_t sub_140407300(void* fn);
void sub_140390570(void* out);
void sub_140820f50(void* self, void* a3);
std::int32_t sub_14073e870(void* p);
void sub_140821370(void* p);
void sub_140b724d0(void* p);
std::int32_t sub_140af2500(void* guard);                                // __cxa_guard_acquire
void sub_140af2630(void* guard);                                        // __cxa_guard_release
void sub_140622750(void* variant);                                      // Variant::~Variant
void* sub_140aec1b0(void* node);                                        // _Rb_tree_decrement
void* sub_140aec260(void* node);                                        // _Rb_tree_increment
void sub_140aecde0(bool left, void* node, void* parent, void* header);  // _Rb_tree_insert_and_rebalance
void* sub_140008d50();                                                  // GetApp()
std::uint32_t sub_1405ccfa0(std::uint32_t paused);
void sub_1402ce470(void* p);
void sub_1402ce540(void* p);
void sub_1402ce160(Vec2f* out, void* p);
float sub_1402cdf50(void* p);
std::int32_t sub_140744440(void* inventory, std::int32_t item);
void sub_1400ed0b0(void* app, float x, float y);
void sub_140073d80(void* app);
void sub_1402ce100(Vec2f* out, void* p);
float sub_1409d2380(float x, float y);                                  // hypotf
std::uint8_t sub_14073eb40(void* item, std::uint64_t field);
void sub_14006c750(void* game, std::uint32_t key);
void sub_140073d70(void* game, std::uint32_t key);
void sub_140207a20(void* result, void* base, std::uint32_t id);
void sub_140003e00(void* result, void* base, std::uint64_t index);
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);                 // __throw_out_of_range_fmt

// referenced by address only (std::function managers / invokers, signal dtor)
void sub_1404071c0();
void sub_1404106e0();
void sub_140407190();
void sub_140407160();
void sub_140407130();
void sub_140410750();
void sub_140407100();
void sub_140407330();
void sub_140407350();
void sub_140407440();
void sub_1404071f0();
void sub_14010ba20();
void sub_1400014a0();
void sub_140809420();
}

namespace gt::world {
namespace {

template <class T>
inline T& F(const void* p, std::ptrdiff_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(p) + off);
}
inline char* P(const void* p, std::ptrdiff_t off) {
    return reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(p) + off);
}
template <class Sig>
inline Sig* VSlot(const void* obj, std::ptrdiff_t off) {
    return F<Sig*>(F<void*>(obj, 0), off);
}

constexpr std::uint64_t kNoSig = 0;

// std::function storage: _Any_data (16 bytes), manager, invoker.
struct FnSlot {
    std::uint64_t data[2];
    bool (*manager)(void* dst, const void* src, int op);
    void* invoker;
};
static_assert(sizeof(FnSlot) == 0x20);

// Releases an allocated exception if its constructor throws (cleanup pad).
struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

// std::string destroyed through the original out-of-line destructor.
struct StrDtor {
    CxxString* s;
    ~StrDtor() {
        if (s != nullptr) sub_140acf650(s);
    }
};

// The inline release of a Variant's signal holder (slot 1 == 0x14010ba20 is
// devirtualised: reset vtable, release the shared count, delete 24 bytes).
void ReleaseSignal(void* sig) {
    auto fn = VSlot<void(void*)>(sig, 8);
    if (reinterpret_cast<void*>(fn) == reinterpret_cast<void*>(&sub_14010ba20)) {
        char* sp = F<char*>(sig, 0x10);
        F<char*>(sig, 0) = GB_G(char*, 0x140d08a90) + 0x10;
        if (sp != nullptr && __atomic_sub_fetch(&F<std::int32_t>(sp, 8), 1, __ATOMIC_ACQ_REL) == 0) {
            VSlot<void(void*)>(sp, 0x10)(sp);
            if (__atomic_sub_fetch(&F<std::int32_t>(sp, 0xc), 1, __ATOMIC_ACQ_REL) == 0) {
                auto d = VSlot<void(void*)>(sp, 0x18);
                if (reinterpret_cast<void*>(d) == reinterpret_cast<void*>(&sub_1400014a0))
                    VSlot<void(void*)>(sp, 8)(sp);
                else
                    d(sp);
            }
        }
        sub_140af1ff0(sig, 0x18);
    } else {
        fn(sig);
    }
}

// Inline Variant destructor of the 0x248-byte list object (vars at +8, 0x48 apart).
void DestroyVariantList(void* self) {
    F<void*>(self, 0) = GB_GP(char, 0x140c49588);
    for (char* rbx = P(self, 0x230); rbx != P(self, -0x10); rbx -= 0x48) {
        void* sig = F<void*>(rbx, 0x10);
        if (sig != nullptr) ReleaseSignal(sig);
        char* s = F<char*>(rbx, -0x10);
        if (s != rbx) sub_140af1ff0(s, F<std::uint64_t>(rbx, 0) + 1);
    }
}

}  // namespace

// 0x140407330 / 0x140407340: std::function invokers -> sub_1405e9310(*arg, a3).
void* Invoke_407330(void* /*any*/, void** arg, void* a3) { return sub_1405e9310(*arg, a3); }
void* Invoke_407340(void* /*any*/, void** arg, void* a3) { return sub_1405e9310(*arg, a3); }

// 0x140407350: invoker: copy the string argument (n+1 bytes incl. terminator)
// and assign it to the string at (*any)+0x28.
void Invoke_407350(void* /*any*/, char** arg, const CxxString* src) {
    std::uint64_t n = src->length;
    const char* data = src->ptr;
    char* obj = *arg;
    CxxString tmp;
    std::uint64_t cap = n;
    tmp.ptr = tmp.buf;
    char* dst = tmp.buf;
    if (n > 0xf) {
        dst = sub_140ad2550(&tmp, &cap, 0);
        tmp.ptr = dst;
        tmp.capacity = cap;
    }
    // copy: one byte when empty, otherwise n+1 bytes (skipped for n+1 == 0)
    if (cap == 0) {
        *dst = *data;
    } else if (cap + 1 != 0) {
        std::memcpy(dst, data, cap + 1);
    }
    tmp.length = cap;
    {
        StrDtor g{&tmp};  // landing pad: string destructor
        sub_140ad2440(obj + 0x28, &tmp);
        g.s = nullptr;    // normal path: inline dispose below
    }
    if (tmp.ptr != tmp.buf) sub_140af1ff0(tmp.ptr, tmp.capacity + 1);
}

// 0x140407440: invoker: obj = *arg; obj->f3ae0(*a3, *a4, *a5, *a6); obj->f3f70(*a5 + *a4, *a6).
std::uint64_t Invoke_407440(void* /*any*/, void** arg, const std::uint8_t* a3, const std::uint32_t* a4,
                            const std::uint32_t* a5, const std::uint32_t* a6) {
    void* obj = *arg;
    if (obj == nullptr) return reinterpret_cast<std::uint64_t>(a5);
    std::uint32_t v6 = *a6;
    std::uint32_t v4 = *a4;
    std::uint32_t v5 = *a5;
    sub_1405f3ae0(obj, *a3, v4, v5, v6);
    return sub_1405f3f70(obj, v5 + v4, v6);
}

// 0x1404074b0: Variant at +8 := (type 5, u32 1), fire its onChanged signal.
void SetVariantType5One(char* self) {
    char* sig = F<char*>(self, 0x48);
    F<std::uint32_t>(self, 8) = 5;
    F<std::uint32_t>(self, 0x18) = 1;
    if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), self + 8);
}

// 0x1404074e0: reset all 8 Variants of the list object: type 0, drop signal.
void ClearVariantList(char* self) {
    for (char* rbx = self + 0x48; rbx != self + 0x288; rbx += 0x48) {
        void* sig = F<void*>(rbx, 0);
        F<std::uint32_t>(rbx, -0x40) = 0;
        if (sig != nullptr) {
            ReleaseSignal(sig);
            F<void*>(rbx, 0) = nullptr;
        }
    }
}

// 0x1404075c0: VariantList destructor (vtable 0x140c49588).
void VariantList_Dtor(void* self) { DestroyVariantList(self); }

// 0x1404076d0: VariantList deleting destructor.
void VariantList_DeletingDtor(void* self) {
    DestroyVariantList(self);
    sub_140af1ff0(self, 0x248);
}

// 0x1404077f0: "Native tile-create FAILED" reporter lambda {World*, u32* stage}.
std::uint64_t TileCreateFail(char** c, const char* msg) {
    float v = GB_G(float, 0x140c49680);  // -100.0f
    F<std::uint8_t>(c[0], 0x11448) = 0;
    sub_1405d3270(1, v, v, 0);
    return sub_1405c0d60(GB_GP(const char, 0x140c47580), F<std::uint32_t>(c[1], 0),
                         F<std::uint32_t>(c[0], 0xcd8), msg);
}

// 0x140407850: "Native seed ghost FAILED" reporter lambda.
std::uint64_t SeedGhostFail(char** c, const char* msg) {
    float v = GB_G(float, 0x140c49680);
    F<std::uint8_t>(c[0], 0x11448) = 0;
    sub_1405d3270(1, v, v, 0);
    char* w = c[0];
    char* q = c[2];
    std::int64_t diff = (F<std::int64_t>(q, 0x128) - F<std::int64_t>(q, 0x120)) >> 2;
    std::uint32_t count = static_cast<std::uint32_t>(diff) * 0xba2e8ba3u;
    return sub_1405c0d60(GB_GP(const char, 0x140c475b0), F<std::uint32_t>(c[1], 0), F<std::uint32_t>(w, 0xc1c),
                         count, F<std::uint32_t>(w, 0x24a8), F<std::uint32_t>(w, 0x24ac),
                         F<std::uint32_t>(w, 0x24a4), msg);
}

// 0x1404078f0: "Native last splice FAILED" reporter lambda.
std::uint64_t LastSpliceFail(char** c, const char* msg) {
    float v = GB_G(float, 0x140c49680);
    F<std::uint8_t>(c[0], 0x11448) = 0;
    sub_1405d3270(1, v, v, 0);
    char* w = c[0];
    std::int64_t n = (F<std::int64_t>(w, 0xc08) - F<std::int64_t>(w, 0xc00)) >> 2;
    return sub_1405c0d60(GB_GP(const char, 0x140c47600), F<std::uint32_t>(w, 0xc1c), n,
                         static_cast<std::uint32_t>(F<std::uint8_t>(w, 0xcc06)), F<std::uint32_t>(w, 0xebe8), msg);
}

// 0x140407970: select the inventory slot holding item `item` (closure
// {inventory, World*, World**}); logs and clicks the cell.  1 = done, 0 = absent.
int TileCreateSelect(char** c, std::int32_t item) {
    char* inv = c[0];
    char* begin = F<char*>(inv, 8);
    char* end = F<char*>(inv, 0x10);
    char* it = begin;
    for (;; it += 4) {
        if (it == end) return 0;
        if (static_cast<std::int32_t>(F<std::uint16_t>(it, 0)) == item) break;
    }
    Vec2f cell;
    sub_1402cdf80(&cell, c[1] + 0xc038, (it - begin) >> 2);
    char* w = c[1];
    void* ent = F<void*>(w, 0xc2a8);
    std::uint32_t active = F<std::uint32_t>(w, 0xebe8);
    std::uint32_t selected = F<std::uint32_t>(w, 0xc350);
    double parent = 0.0;
    if (ent != nullptr) {
        Vec2f pos;
        sub_1405faaa0(&pos, ent);
        parent = static_cast<double>(pos.y);
    }
    float x = cell.x;
    float y = cell.y;
    std::int64_t index = (it - F<char*>(c[0], 8)) >> 2;
    sub_140305160(GB_GP(const char, 0x140c47648), item, index, static_cast<double>(x), static_cast<double>(y),
                  parent, selected, active);
    char** app = reinterpret_cast<char**>(c[2]);
    sub_140061ac0(*app, x, y);
    F<std::uint8_t>(*app, 0x11448) = 0;
    sub_1405d3270(1, x, y, 0);
    return 1;
}

// 0x140407b50: "Native clothing trampoline FAILED" reporter.
std::uint64_t ClothingTrampolineFail(char** c, const char* msg) {
    sub_14006c980(c[0]);
    sub_14006c810(c[0]);
    char* w = c[0];
    const std::uint32_t* s = reinterpret_cast<const std::uint32_t*>(c[2]);
    char* av = c[3];
    return sub_1405c0d60(GB_GP(const char, 0x140c476a0), F<std::uint32_t>(c[1], 0), F<std::uint32_t>(w, 0xca8), s[0],
                         s[2], s[3], s[4], s[5], s[6], s[7], s[8], static_cast<double>(F<float>(av, 0x28)),
                         static_cast<double>(F<float>(av, 0x2c)), static_cast<double>(F<float>(av, 0xd0)),
                         static_cast<double>(F<float>(av, 0xd4)), msg);
}

// 0x140407c20: "Native damage FAILED" reporter.
std::uint64_t DamageFail(char** c, const char* msg) {
    sub_14006c980(c[0]);
    sub_14006c810(c[0]);
    char* w = c[0];
    const std::uint32_t* s = reinterpret_cast<const std::uint32_t*>(c[2]);
    char* av = c[3];
    return sub_1405c0d60(GB_GP(const char, 0x140c47730), F<std::uint32_t>(c[1], 0), F<std::uint32_t>(w, 0xc88),
                         F<std::uint32_t>(w, 0xc8c), s[0], s[3], s[4], s[7], s[8], s[9],
                         static_cast<double>(F<float>(av, 0x28)), static_cast<double>(F<float>(av, 0xd0)), msg);
}

// 0x140407cc0: "Native wall hang FAILED" reporter (looks up the net-avatar
// map entry of the local avatar for its arms byte).
std::uint64_t WallHangFail(char** c, const char* msg) {
    sub_14006c980(c[0]);
    sub_14006c810(c[0]);
    sub_14006c8d0(c[0]);
    char* w = c[0];
    char* av = c[4];
    std::uint32_t ground = F<std::uint8_t>(av, 0x2c9);
    std::uint32_t arms = 0;
    char* node = F<char*>(w, 0x3d10);
    if (node != nullptr) {
        char* hdr = w + 0x3d08;
        std::int32_t key = F<std::int32_t>(av, 0x20);
        char* res = hdr;
        do {
            char* l = F<char*>(node, 0x10);
            char* r = F<char*>(node, 0x18);
            if (key > F<std::int32_t>(node, 0x20)) {
                node = r;
            } else {
                res = node;
                node = l;
            }
        } while (node != nullptr);
        if (hdr != res && key >= F<std::int32_t>(res, 0x20)) arms = F<std::uint8_t>(res, 0x9c);
    }
    const std::uint32_t* s = reinterpret_cast<const std::uint32_t*>(c[3]);
    return sub_1405c0d60(GB_GP(const char, 0x140c47798), F<std::uint32_t>(c[1], 0), F<std::uint32_t>(w, 0xc58),
                         static_cast<std::uint32_t>(F<std::uint8_t>(c[2], 0)), s[0], s[1], s[2], s[3], s[6], s[10],
                         s[11], static_cast<double>(F<float>(av, 0x28)), static_cast<double>(F<float>(av, 0x2c)),
                         static_cast<double>(F<float>(av, 0xd0)), static_cast<double>(F<float>(av, 0xd4)), arms,
                         ground, msg);
}

// 0x140407e30: "Native instrument FAILED" reporter (reads music_vol, counts
// the 512 entries at +0x4130 (stride 0x38) equal to the watched value).
void InstrumentFail(char** c, const char* msg) {
    CxxString name;
    name.ptr = name.buf;
    std::memcpy(name.buf, "music_vol", 10);
    name.length = 9;
    double music;
    {
        StrDtor guard{&name};
        char* var = static_cast<char*>(sub_1405cfad0(c[4] + 0xd5a8, &name));
        if (F<std::uint32_t>(var, 0) == 0) {
            char* sig = F<char*>(var, 0x40);
            F<std::uint32_t>(var, 0) = 1;
            F<std::uint32_t>(var, 0x10) = 0;
            if (sig == nullptr) {
                music = 0.0;
                goto have_music;
            }
            sub_140088ca0(F<void*>(sig, 8), var);
        }
        music = static_cast<double>(F<float>(var, 0x10));
    have_music:
        char* r10 = c[4];
        std::uint32_t key = F<std::uint32_t>(c[6], 0);
        std::uint64_t count = 0;
        for (char* p = r10 + 0x4130; p != r10 + 0xb130; p += 0x38) {
            if (F<std::uint32_t>(p, 0) == key) ++count;
        }
        char* ch = c[1];
        const std::uint32_t* calls = reinterpret_cast<const std::uint32_t*>(c[3]);
        sub_1405c0d60(GB_GP(const char, 0x140c47830), F<std::uint32_t>(c[0], 0),
                      static_cast<std::uint32_t>(F<std::uint16_t>(ch, 0x16)), F<std::uint32_t>(c[2], 0),
                      static_cast<std::uint32_t>(F<std::uint8_t>(ch, 0xcd)),
                      static_cast<std::uint32_t>(F<std::uint8_t>(ch, 0x95)), calls[0], F<std::uint32_t>(r10, 0xd238),
                      F<std::uint32_t>(ch, 0x334), F<std::uint32_t>(r10, 0xd240), calls[1], calls[2],
                      F<std::uint32_t>(c[5], 0), calls[3], static_cast<std::uint32_t>(count), music, msg);
        guard.s = nullptr;
    }
    if (name.ptr != name.buf) sub_140af1ff0(name.ptr, name.capacity + 1);
}

// 0x140408070: require a bound std::function; otherwise throw
// std::logic_error("NativeBackgroundFamilyHost: " + what + " service unbound").
void* RequireBound(char* fn, const char* what) {
    if (F<void*>(fn, 0x10) != nullptr) return fn;
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        char alloc;
        CxxString s80;
        sub_140075c40(&s80, GB_GP(const char, 0x140c478b6), &alloc);
        StrDtor d80{&s80};
        CxxString s60;
        sub_140ad27c0(&s60, sub_140ad0ee0(&s80, what));
        StrDtor d60{&s60};
        CxxString s40;
        sub_140ad27c0(&s40, sub_140ad0ee0(&s60, GB_GP(const char, 0x140c478d3)));
        StrDtor d40{&s40};
        sub_140aa5c90(e, &s40);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// 0x1404081a0: optional<int> field 4 of item record `index` from the item
// database service at +0x170 (low dword = engaged flag, high dword = value).
std::uint64_t FamilyHostItemField4(char* self, std::uint32_t index) {
    char* fn = static_cast<char*>(RequireBound(self + 0x170, GB_GP(const char, 0x140c478e8)));
    if (F<void*>(fn, 0x10) == nullptr) sub_140b99cb0();
    char* db = F<char* (*)(void*)>(fn, 0x18)(fn);
    if (db == nullptr) {
        void* e = sub_140af2120(0x10);
        {
            ExcGuard g{e};
            sub_140abd5c0(e, GB_GP(const char, 0x140c47910));
            g.e = nullptr;
        }
        sub_140af2760(e, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
    }
    std::uint64_t i = index;
    if (static_cast<std::int32_t>(index) < 0) return 0;
    char* base = F<char*>(db, 8);
    std::uint64_t n = static_cast<std::uint64_t>((F<char*>(db, 0x10) - base) >> 3) * 0xaf8af8af8af8af8bull;
    if (i >= n) return 0;
    char* item = base + i * 0x118;
    if (item == nullptr) return 0;
    std::uint64_t v = sub_14073eba0(item, 4);
    return (v << 32) | 1;
}

// 0x140408280: _Rb_tree::_M_erase for map<K, unique_ptr<Polymorphic>> (node 0x30).
void EraseOwnedTree(char* x) {
    while (x != nullptr) {
        EraseOwnedTree(F<char*>(x, 0x18));
        void* val = F<void*>(x, 0x28);
        char* left = F<char*>(x, 0x10);
        if (val != nullptr) VSlot<void(void*)>(val, 8)(val);
        sub_140af1ff0(x, 0x30);
        x = left;
    }
}

// 0x140408510: _Rb_tree::_M_erase for the 0x108-byte nodes (string key at
// +0x28, polymorphic object at +0xd0, nested owned tree rooted at +0xe8).
void EraseBackgroundTree(char* x) {
    while (x != nullptr) {
        char* node = x;
        EraseBackgroundTree(F<char*>(x, 0x18));
        char* sub = F<char*>(node, 0xe8);
        x = F<char*>(x, 0x10);
        while (sub != nullptr) {
            EraseOwnedTree(F<char*>(sub, 0x18));
            void* val = F<void*>(sub, 0x28);
            char* left = F<char*>(sub, 0x10);
            if (val != nullptr) VSlot<void(void*)>(val, 8)(val);
            sub_140af1ff0(sub, 0x30);
            sub = left;
        }
        void* obj = F<void*>(node, 0xd0);
        if (obj != nullptr) {
            auto d = VSlot<void(void*)>(obj, 8);
            if (reinterpret_cast<void*>(d) == reinterpret_cast<void*>(&sub_140809420)) {
                sub_140809320(obj);
                sub_140af1ff0(obj, 0x48);
            } else {
                d(obj);
            }
        }
        char* s = F<char*>(node, 0x28);
        if (s != node + 0x38) sub_140af1ff0(s, F<std::uint64_t>(node, 0x38) + 1);
        sub_140af1ff0(node, 0x108);
    }
}

// 0x140408600: map<uint32, unique_ptr<T>>::_M_emplace_hint_unique(hint,
// piecewise_construct, tuple<const uint32&>, tuple<>).
char* EmplaceHintUnique(char* tree, char* hint, std::uint32_t** keyTuple) {
    char* z = static_cast<char*>(sub_140af2030(0x30));
    char* header = tree + 8;
    std::uint32_t k = **keyTuple;
    F<void*>(z, 0x28) = nullptr;
    F<std::uint32_t>(z, 0x20) = k;
    auto key = [](char* n) { return F<std::uint32_t>(n, 0x20); };
    char* x = nullptr;  // first
    char* p = nullptr;  // second
    auto unique_pos = [&]() {
        char* cur = F<char*>(tree, 0x10);
        char* y = header;
        bool comp = true;
        while (cur != nullptr) {
            y = cur;
            comp = k < key(cur);
            cur = comp ? F<char*>(cur, 0x10) : F<char*>(cur, 0x18);
        }
        char* j = y;
        if (comp) {
            if (j == F<char*>(tree, 0x18)) {
                x = nullptr;
                p = y;
                return;
            }
            j = static_cast<char*>(sub_140aec1b0(j));
        }
        if (key(j) < k) {
            x = nullptr;
            p = y;
        } else {
            x = j;
            p = nullptr;
        }
    };
    if (hint == header) {
        if (F<std::uint64_t>(tree, 0x28) != 0 && key(F<char*>(tree, 0x20)) < k) {
            x = nullptr;
            p = F<char*>(tree, 0x20);
        } else {
            unique_pos();
        }
    } else if (k < key(hint)) {
        char* leftmost = F<char*>(tree, 0x18);
        if (hint == leftmost) {
            x = leftmost;
            p = leftmost;
        } else {
            char* before = static_cast<char*>(sub_140aec1b0(hint));
            if (key(before) < k) {
                if (F<char*>(before, 0x18) == nullptr) {
                    x = nullptr;
                    p = before;
                } else {
                    x = hint;
                    p = hint;
                }
            } else {
                unique_pos();
            }
        }
    } else if (key(hint) < k) {
        if (hint == F<char*>(tree, 0x20)) {
            x = nullptr;
            p = hint;
        } else {
            char* after = static_cast<char*>(sub_140aec260(hint));
            if (k < key(after)) {
                if (F<char*>(hint, 0x18) == nullptr) {
                    x = nullptr;
                    p = hint;
                } else {
                    x = after;
                    p = after;
                }
            } else {
                unique_pos();
            }
        }
    } else {
        x = hint;
        p = nullptr;
    }
    if (p != nullptr) {
        bool left = x != nullptr || p == header || k < key(p);
        sub_140aecde0(left, z, p, header);
        ++F<std::uint64_t>(tree, 0x28);
        return z;
    }
    sub_140af1ff0(z, 0x30);
    return x;
}

// 0x140408940: fills five empty-data std::function slots with their
// manager/invoker pairs.
FnSlot* InitFiveCallbacks(FnSlot* out) {
    using M = bool (*)(void*, const void*, int);
    out[0] = FnSlot{{0, 0}, reinterpret_cast<M>(&sub_1404071c0), reinterpret_cast<void*>(&sub_1404106e0)};
    out[1] = FnSlot{{0, 0}, reinterpret_cast<M>(&sub_140407190), reinterpret_cast<void*>(&sub_140407330)};
    out[2] = FnSlot{{0, 0}, reinterpret_cast<M>(&sub_140407160), reinterpret_cast<void*>(&sub_140407350)};
    out[3] = FnSlot{{0, 0}, reinterpret_cast<M>(&sub_140407130), reinterpret_cast<void*>(&sub_140410750)};
    out[4] = FnSlot{{0, 0}, reinterpret_cast<M>(&sub_140407100), reinterpret_cast<void*>(&sub_140407440)};
    return out;
}

// 0x1404089f0: runs the callback built by sub_140390570 through the
// lambda invoker 0x140407300 and advances the state at +0x100.
void RunStateCallback(char* self, void* /*a2*/, char* a3) {
    struct Pair {
        FnSlot a;
        FnSlot b;
    } cbs;
    sub_140390570(&cbs);
    struct CbsGuard {
        Pair* p;
        ~CbsGuard() {
            if (p != nullptr) sub_140b724d0(p);
        }
    } cg{&cbs};
    FnSlot fn;
    fn.data[0] = reinterpret_cast<std::uint64_t>(&cbs);
    fn.data[1] = 0;
    fn.manager = reinterpret_cast<bool (*)(void*, const void*, int)>(&sub_1404071f0);
    fn.invoker = reinterpret_cast<void*>(&sub_140407300);
    {
        struct FnGuard {
            FnSlot* f;
            ~FnGuard() {
                if (f->manager != nullptr) f->manager(f, f, 3);
            }
        } fg{&fn};
        std::int32_t old = F<std::int32_t>(self, 0x100);
        std::int32_t r = sub_140407300(&fn);
        F<std::int32_t>(self, 0x100) = r;
        if (old == 2) {
            if (r != 0) goto done;
            sub_140820f50(self, a3);
            r = sub_14073e870(self + 0x100);
        }
        if (r == 0) {
            sub_140821370(a3 + 0x30);
            F<std::uint8_t>(self, 0x13a) = 0;
        }
    done:;
    }
    cg.p = nullptr;
    if (cbs.b.manager != nullptr) cbs.b.manager(&cbs.b, &cbs.b, 3);
    if (cbs.a.manager != nullptr) cbs.a.manager(&cbs, &cbs, 3);
}

// 0x140408b20: Variant (type forced to 3 when unset) -> reads the 8-byte
// payload at the function-static offset (16) into *c[1].
void* ReadVariantPayload(char** c) {
    char* v = c[0];
    if (F<std::uint32_t>(v, 0) == 0) {
        char* sig = F<char*>(v, 0x40);
        F<std::uint32_t>(v, 0) = 3;
        F<std::uint64_t>(v, 0x10) = 0;
        if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), v);
    }
    std::uint8_t* guard = GB_G(std::uint8_t*, 0x140d048c0);
    std::int64_t* offset = GB_G(std::int64_t*, 0x140d09620);
    if (*guard == 0 && sub_140af2500(guard) != 0) {
        alignas(16) char tmp[0x48];
        F<std::uint8_t>(tmp, 0x30) = 0;
        F<char*>(tmp, 0x20) = tmp + 0x30;
        F<std::uint64_t>(tmp, 0x28) = 0;
        F<std::uint64_t>(tmp, 0x40) = 0;
        F<std::uint32_t>(tmp, 0) = 3;
        F<std::uint64_t>(tmp, 0x10) = 0;
        sub_140622750(tmp);
        *offset = 16;
        sub_140af2630(guard);
    }
    F<std::uint64_t>(c[1], 0) = F<std::uint64_t>(v, *offset);
    return c[1];
}

// 0x140408c10: make_unique<VariantList>(Variant(float a2), Variant(uint32 a3)).
void** MakeVariantList(void** out, float a2, std::uint32_t a3) {
    alignas(16) char t1[0x48];
    alignas(16) char t2[0x48];
    char* o = static_cast<char*>(sub_140af2030(0x248));
    F<void*>(o, 0) = GB_GP(char, 0x140c49588);
    // temporaries: t1 = Variant(float), t2 = Variant(uint32)
    F<std::uint8_t>(t1, 0x30) = 0;
    F<char*>(t1, 0x20) = t1 + 0x30;
    F<std::uint8_t>(t2, 0x30) = 0;
    F<char*>(t2, 0x20) = t2 + 0x30;
    F<std::uint64_t>(t2, 0x28) = 0;
    F<std::uint64_t>(t2, 0x40) = 0;
    F<std::uint32_t>(t2, 0) = 5;
    F<std::uint32_t>(t2, 0x10) = a3;
    F<std::uint64_t>(t1, 0x28) = 0;
    F<std::uint64_t>(t1, 0x40) = 0;
    F<std::uint32_t>(t1, 0) = 1;
    F<float>(t1, 0x10) = a2;
    for (int i = 0; i < 8; ++i) {
        char* var = o + 8 + i * 0x48;
        F<char*>(var, 0x20) = var + 0x30;
        F<std::uint8_t>(var, 0x30) = 0;
        F<std::uint64_t>(var, 0x28) = 0;
        F<std::uint64_t>(var, 0x40) = 0;
        if (i != 0) F<std::uint32_t>(var, 0) = 0;
    }
    struct Guard {
        char* o;
        char* t1;
        char* t2;
        ~Guard() {
            if (o == nullptr) return;
            for (char* v = o + 0x200; v != o - 0x40; v -= 0x48) sub_140622750(v);
            sub_140622750(t1);
            sub_140622750(t2);
            sub_140af1ff0(o, 0x248);
        }
    } g{o, t1, t2};
    F<std::uint32_t>(o, 8) = 1;
    F<std::uint64_t>(o, 0x10) = F<std::uint64_t>(t1, 8);
    std::memcpy(o + 0x18, t1 + 0x10, 16);
    sub_140ad2440(o + 0x28, t1 + 0x20);
    if (F<char*>(o, 0x48) != nullptr) sub_140088ca0(F<void*>(F<char*>(o, 0x48), 8), o + 8);
    F<std::uint32_t>(o, 0x50) = F<std::uint32_t>(t2, 0);
    std::memcpy(o + 0x60, t2 + 0x10, 16);
    F<std::uint64_t>(o, 0x58) = F<std::uint64_t>(t2, 8);
    sub_140ad2440(o + 0x70, t2 + 0x20);
    if (F<char*>(o, 0x90) != nullptr) sub_140088ca0(F<void*>(F<char*>(o, 0x90), 8), o + 0x50);
    g.o = nullptr;
    sub_140622750(t1);
    sub_140622750(t2);
    *out = o;
    return out;
}


// 0x140408f40: GT_VERIFY_CLOTHING_TILE_CREATE state machine (World*, stage).
// Returns 1 = finished/disabled, 0 = keep running, -1 = failed.
std::uint32_t ClothingTileCreateStep(char* w, std::uint32_t stageArg) {
    std::uint32_t stage = stageArg;
    if (getenv(GB_GP(const char, 0x140c47948)) == nullptr) return 1;  // "GT_VERIFY_CLOTHING_TILE_CREATE"
    char* node = F<char*>(w, 0xed80);
    char* hdr = w + 0xed78;
    if (node == nullptr) sub_140b99a80(GB_GP(const char, 0x140c47967));  // "map::at"
    std::int32_t mkey = F<std::int32_t>(w, 0xedb8);
    char* e = hdr;
    do {
        char* l = F<char*>(node, 0x10);
        char* r = F<char*>(node, 0x18);
        if (mkey > F<std::int32_t>(node, 0x20)) {
            node = r;
        } else {
            e = node;
            node = l;
        }
    } while (node != nullptr);
    if (hdr == e || mkey < F<std::int32_t>(e, 0x20)) sub_140b99a80(GB_GP(const char, 0x140c47967));

    char* app = static_cast<char*>(sub_140008d50());
    std::uint32_t now = sub_1405ccfa0(static_cast<std::uint8_t>(F<std::uint8_t>(app, 0x1e4) ^ 1));
    char* inv = w + 0xeba8;
    // lambda closures
    char* cl58[1] = {w};
    char* cl60[2] = {w, reinterpret_cast<char*>(&stage)};
    char* cl90[3] = {inv, w, reinterpret_cast<char*>(cl58)};
    const float m100 = GB_G(float, 0x140c49680);  // -100.0f

    std::uint32_t phase;
    if (F<std::uint32_t>(w, 0xcd4) == stage) {
        phase = F<std::uint32_t>(w, 0xcd8);
        if (phase == 5) return 1;
    } else {
        F<std::uint32_t>(w, 0xcd4) = stage;
        std::uint32_t c68 = F<std::uint32_t>(w, 0x3c68);
        F<std::uint32_t>(w, 0xcdc) = now;
        char snap[16];
        std::memcpy(snap, w + 0x3c58, 16);
        F<std::uint32_t>(w, 0xcd8) = 6;
        F<std::uint32_t>(w, 0xcf4) = c68;
        std::memcpy(w + 0xce4, snap, 16);
        sub_1402ce470(w + 0xc038);
        phase = F<std::uint32_t>(w, 0xcd8);
        if (phase == 5) return 1;
    }
    std::uint32_t elapsed = now - F<std::uint32_t>(w, 0xcdc);
    F<std::int32_t>(w, 0xdcc) = F<std::int32_t>(w, 0x1cc) - 0xc9;
    if (elapsed > 0x1b58) {
        sub_1400ed0b0(w, m100, m100);
        sub_1405c0d60(GB_GP(const char, 0x140c47580), stage, F<std::uint32_t>(w, 0xcd8),
                      GB_GP(const char, 0x140c4796f));  // "placement timeout"
        return 0xffffffffu;
    }
    std::int32_t item;  // r14
    std::int32_t want;  // r15
    if (stage <= 3) {
        want = 2;
        item = 2;
    } else {
        want = 14;
        item = 14;
    }
    const float k = GB_G(float, 0x140c496b8);  // 0.03125f
    std::int32_t cx = static_cast<std::int32_t>(F<float>(e, 0x50) * k);
    std::int32_t dx;
    if (stage == 1 || stage == 4)
        dx = -1;
    else
        dx = -static_cast<std::int32_t>(stage == 3) ^ 1;
    std::int32_t x = cx + dx;
    if (x < 0) goto outside;
    {
        std::uint32_t width = F<std::uint32_t>(w, 0xec68);
        if (static_cast<std::uint32_t>(x) >= width) goto outside;
        std::int64_t y64 = static_cast<std::int64_t>(k * F<float>(e, 0x54));
        std::uint32_t y = static_cast<std::uint32_t>(y64);
        if (y >= F<std::uint32_t>(w, 0xec6c)) goto outside;
        char* tile =
            F<char*>(w, 0xec98) + static_cast<std::uint64_t>(width * y + static_cast<std::uint32_t>(x)) * 0xf8;
        auto tileId = [&]() -> std::uint16_t {
            return stage <= 3 ? F<std::uint16_t>(tile, 0x14) : F<std::uint16_t>(tile, 0x16);
        };
        switch (phase) {
        case 0: {
            if (elapsed <= 0xc7) return 0;
            if (tileId() != 0) {
                TileCreateFail(cl60, GB_GP(const char, 0x140c47996));  // "fixture target not empty"
                return 0xffffffffu;
            }
            std::int32_t cnt = sub_140744440(inv, want);
            F<std::int32_t>(w, 0xce0) = cnt;
            if (cnt == 0 || TileCreateSelect(cl90, item) == 0) {
                TileCreateFail(cl60, GB_GP(const char, 0x140c479b0));  // "fixture placement item unavailable"
                return 0xffffffffu;
            }
            F<std::uint32_t>(w, 0xcd8) = 1;
            F<std::uint32_t>(w, 0xcdc) = now;
            return 0;
        }
        case 1: {
            if (elapsed <= 0xc7) return 0;
            char* ui = w + 0xc038;
            if (item == F<std::int32_t>(w, 0xebe8) && item == F<std::int32_t>(w, 0xc350)) {
                sub_1402ce540(ui);
                F<std::uint32_t>(w, 0xcd8) = 7;
                F<std::uint32_t>(w, 0xcdc) = now;
                return 0;
            }
            float parent = sub_1402cdf50(ui);
            sub_1405c0d60(GB_GP(const char, 0x140c479d8), item, F<std::uint32_t>(w, 0xc350),
                          F<std::uint32_t>(w, 0xebe8), static_cast<double>(parent));
            TileCreateFail(cl60, GB_GP(const char, 0x140c47a27));  // "real inventory selection"
            return 0xffffffffu;
        }
        case 2: {
            if (item != static_cast<std::int32_t>(tileId())) return 0;
            if (sub_140744440(inv, want) + 1 != F<std::int32_t>(w, 0xce0)) return 0;
            sub_1400ed0b0(w, m100, m100);
            F<std::uint32_t>(w, 0xcd8) = 3;
            F<std::uint32_t>(w, 0xcdc) = now;
            return 0;
        }
        case 3: {
            if (elapsed <= 0x1f3) return 0;
            std::uint32_t snap[5];
            std::memcpy(snap, w + 0x3c58, 16);
            snap[4] = F<std::uint32_t>(w, 0x3c68);
            std::uint32_t shirt = F<std::uint16_t>(e, 0x36);
            std::uint32_t lb = 0;
            if (shirt == 0x6f4) lb = (F<std::uint8_t>(e, 0xba) & 1) ^ 1;
            if (snap[0] != F<std::uint32_t>(w, 0xce4) + 1 || snap[1] != static_cast<std::uint32_t>(item) ||
                snap[2] != F<std::uint32_t>(w, 0xcec) + lb) {
                TileCreateFail(cl60, GB_GP(const char, 0x140c47a40));  // "whole original call/sound count"
                return 0xffffffffu;
            }
            std::uint32_t voice = 0;
            if (lb != 0) {
                voice = snap[3];
                if (voice == 0) {
                    TileCreateFail(cl60, GB_GP(const char, 0x140c47a60));  // "lb_sfx2 was not decoded"
                    return 0xffffffffu;
                }
            }
            std::uint32_t cold = F<std::uint8_t>(w, 0xd95);
            sub_140305160(GB_GP(const char, 0x140c47a78), stage, shirt, F<std::uint32_t>(e, 0xb8), item, lb, voice,
                          cold);
            sub_1402ce470(w + 0xc038);
            F<std::uint32_t>(w, 0xcd8) = 4;
            F<std::uint32_t>(w, 0xcdc) = now;
            return 0;
        }
        case 4:
            if (elapsed <= 0x225) return 0;
            if (TileCreateSelect(cl90, 0x12) == 0) {
                TileCreateFail(cl60, GB_GP(const char, 0x140c47aff));  // "fist restore"
                return 0xffffffffu;
            }
            F<std::uint32_t>(w, 0xcd8) = 5;
            return 1;
        case 6: {
            if (elapsed <= 0x225) return 0;
            Vec2f p;
            sub_1402ce160(&p, w + 0xc038);
            sub_140061ac0(w, p.x, p.y);
            F<std::uint32_t>(w, 0xcd8) = 8;
            F<std::uint32_t>(w, 0xcdc) = now;
            return 0;
        }
        case 7: {
            if (elapsed <= 0x225) return 0;
            float fy = static_cast<float>(static_cast<std::int64_t>(y));
            float fx = static_cast<float>(x);
            const float k32 = GB_G(float, 0x140c496c0);  // 32.0f
            const float k16 = GB_G(float, 0x140c496c4);  // 16.0f
            float scale = F<float>(w, 0x3ca0);
            float py = fy * k32;
            float px = k32 * fx;
            py = py + k16;
            py = py - F<float>(w, 0x3cc4);
            px = px + k16;
            px = px - F<float>(w, 0x3cc0);
            py = py * scale;
            px = scale * px;
            sub_140061ac0(w, px, py);
            F<std::uint32_t>(w, 0xcd8) = 2;
            F<std::uint32_t>(w, 0xcdc) = now;
            return 0;
        }
        case 8: {
            if (elapsed <= 0xc7) return 0;
            Vec2f p;
            sub_1402ce160(&p, w + 0xc038);
            const std::int32_t* hp = GB_G(std::int32_t*, 0x140d099b0);
            const float k35 = GB_G(float, 0x140c496bc);  // 0.35f
            float px = p.x;
            sub_1405d3270(2, px, static_cast<float>(*hp) * k35, 0);
            sub_1400ed0b0(w, px, static_cast<float>(*hp) * k35);
            F<std::uint32_t>(w, 0xcd8) = 0;
            F<std::uint32_t>(w, 0xcdc) = now;
            return 0;
        }
        default:  // 5 and > 8
            return 0;
        }
    }
outside:
    sub_1400ed0b0(w, m100, m100);
    sub_1405c0d60(GB_GP(const char, 0x140c47580), stage, F<std::uint32_t>(w, 0xcd8),
                  GB_GP(const char, 0x140c47981));  // "target outside world"
    return 0xffffffffu;
}


// 0x14040b610: "Seed audit FAILED" reporter lambda {World*}.
std::uint64_t SeedAuditFail(char** c, const char* msg) {
    float v = GB_G(float, 0x140c49680);
    F<std::uint8_t>(c[0], 0x11448) = 0;
    sub_1405d3270(1, v, v, 0);
    return sub_1405c0d60(GB_GP(const char, 0x140c483bc), F<std::uint32_t>(c[0], 0xbb0), msg);
}

namespace {
// Count of item `id`: inventory entry amount + the amounts of the matching
// pending entries in the std::list at owner+0xf0.
inline std::uint32_t CountItemWithPending(char** c, std::uint16_t id) {
    char* it = F<char*>(c[0], 8);
    char* end = F<char*>(c[0], 0x10);
    std::uint32_t n = 0;
    for (; it != end; it += 4) {
        if (F<std::uint16_t>(it, 0) == id) {
            n = F<std::uint8_t>(it, 2);
            break;
        }
    }
    char* head = c[1] + 0xf0;
    for (char* node = F<char*>(head, 0); node != head; node = F<char*>(node, 0)) {
        if (F<std::uint16_t>(node, 0x10) == id) n += F<std::uint8_t>(node, 0x1c);
    }
    return n;
}
}  // namespace

// 0x14040b660 / 0x14040b6e0: item counts for ids 0x1210 and 2.
std::uint32_t CountItem1210(char** c) { return CountItemWithPending(c, 0x1210); }
std::uint32_t CountItem2(char** c) { return CountItemWithPending(c, 2); }

// 0x14040b760: click at *pos: app->sub_140061ac0(pos), then release.
std::uint64_t ClickAt(char** c, const Vec2f* pos) {
    sub_140061ac0(c[0], pos->x, pos->y);
    float x = pos->x;
    float y = pos->y;
    F<std::uint8_t>(c[0], 0x11448) = 0;
    return sub_1405d3270(1, x, y, 0);
}

// 0x14040b7b0: seed failure reporter (inventory amount of the watched item).
std::uint64_t SeedStageFail(char** c, const char* msg) {
    sub_14006c810(c[0]);
    float v = GB_G(float, 0x140c49680);
    F<std::uint8_t>(c[0], 0x11448) = 0;
    sub_1405d3270(1, v, v, 0);
    char* w = c[0];
    char* av = c[2];
    double f3120 = static_cast<double>(F<float>(w, 0xc30));
    std::uint32_t c28 = F<std::uint32_t>(w, 0xc28);
    double ax = static_cast<double>(F<float>(av, 0x28));
    char* it = F<char*>(c[4], 8);
    char* end = F<char*>(c[4], 0x10);
    std::uint32_t amount = 0;
    if (it != end) {
        std::int32_t want = F<std::int32_t>(c[5], 0);
        for (; it != end; it += 4) {
            if (want == static_cast<std::int32_t>(F<std::int16_t>(it, 0))) {
                amount = F<std::uint8_t>(it, 2);
                break;
            }
        }
    }
    return sub_1405c0d60(GB_GP(const char, 0x140c483e0), F<std::uint32_t>(c[1], 0), F<std::uint32_t>(w, 0xc1c),
                         static_cast<std::uint32_t>(F<std::uint16_t>(av, 0x12)), F<std::uint32_t>(c[3], 4),
                         F<std::uint32_t>(w, 0xc24), amount, c28, ax, f3120, msg);
}


// 0x1404096f0: GT_VERIFY_CLOTHING_TRAMPOLINE (+ GT_VERIFY_CLOTHING_BOUNCY)
// state machine (World*, stage).  Returns 1 = finished/disabled,
// 0 = keep running, 0xffffffff = failed.
std::uint32_t ClothingTrampolineStep(char* w, std::uint32_t stageArg) {
    std::uint32_t stage = stageArg;
    if (getenv(GB_GP(const char, 0x140c47b30)) == nullptr) return 1;  // "GT_VERIFY_CLOTHING_TRAMPOLINE"
    char* bouncy = getenv(GB_GP(const char, 0x140c47b4e));             // "GT_VERIFY_CLOTHING_BOUNCY"
    std::uint64_t itemOff;   // r15
    std::uint64_t itemIdx;   // r14
    std::uint32_t tileItem;  // ebp
    if (bouncy != nullptr) {
        itemOff = 0x23f50;
        itemIdx = 0x20e;
        tileItem = 0x20e;
    } else {
        itemOff = 0x447f0;
        itemIdx = 0x3ea;
        tileItem = 0x3ea;
    }
    char* node = F<char*>(w, 0xed80);
    char* hdr = w + 0xed78;
    if (node == nullptr) sub_140b99a80(GB_GP(const char, 0x140c47967));  // "map::at"
    std::int32_t mkey = F<std::int32_t>(w, 0xedb8);
    char* e = hdr;
    do {
        char* l = F<char*>(node, 0x10);
        char* r = F<char*>(node, 0x18);
        if (F<std::int32_t>(node, 0x20) < mkey) {
            node = r;
        } else {
            e = node;
            node = l;
        }
    } while (node != nullptr);
    if (e == hdr || mkey < F<std::int32_t>(e, 0x20)) sub_140b99a80(GB_GP(const char, 0x140c47967));

    char* app = static_cast<char*>(sub_140008d50());
    std::uint32_t now = sub_1405ccfa0(static_cast<std::uint8_t>(F<std::uint8_t>(app, 0x1e4) ^ 1));
    alignas(16) std::uint32_t snap[12];  // +0x28e8 (16), +0x28f8 (16), +0x2908 (4)
    std::memcpy(snap, w + 0x28e8, 16);
    snap[8] = F<std::uint32_t>(w, 0x2908);
    std::memcpy(snap + 4, w + 0x28f8, 16);
    char* cl80[4] = {w, reinterpret_cast<char*>(&stage), reinterpret_cast<char*>(snap), e + 0x28};
    auto fail = [&](std::uint64_t msgVa) -> std::uint32_t {
        ClothingTrampolineFail(cl80, GB_GP(const char, msgVa));
        return 0xffffffffu;
    };

    if (F<std::uint32_t>(w, 0xca4) != stage) {
        if (F<std::uint8_t>(e, 0x2f1) == 0) return 0;
        char* tiles = F<char*>(w, 0xec98);
        std::int64_t bytes = F<char*>(w, 0xeca0) - tiles;
        if (bytes == 0) return fail(0x140c47b68);  // "actual authored terrain absent"
        std::uint64_t count = static_cast<std::uint64_t>(bytes >> 3) * 0xef7bdef7bdef7bdfull;
        std::uint32_t width = F<std::uint32_t>(w, 0xec68);
        std::uint32_t idx = 0;
        std::uint64_t i = 0;
        for (;;) {
            if (F<std::uint16_t>(tiles, i * 0xf8 + 0x14) == tileItem && idx / width == 0x18) break;
            i = static_cast<std::uint32_t>(idx + 1);
            idx = static_cast<std::uint32_t>(i);
            if (i >= count) return fail(0x140c47b68);
        }
        if (idx == 0xffffffffu) return fail(0x140c47b68);
        F<std::uint32_t>(w, 0xcac) = now;
        F<std::uint32_t>(w, 0xca4) = stage;
        F<std::uint32_t>(w, 0xca8) = 5;
        std::uint32_t res[8];
        sub_140207a20(res, w + 0x2220, F<std::uint32_t>(e, 0x48));
        float ex = F<float>(e, 0x50);
        F<float>(w, 0xccc) = ex;
        F<std::uint32_t>(w, 0xcbc) = res[0];
        std::uint32_t rem = idx % F<std::uint32_t>(w, 0xec68);
        float fx = static_cast<float>(static_cast<std::int64_t>(rem)) * GB_G(float, 0x140c496c0);  // 32.0f
        F<std::uint8_t>(w, 0xcd0) = ex > fx;
        F<std::uint32_t>(w, 0xcb0) = snap[0];
        F<std::uint32_t>(w, 0xcb4) = snap[3];
        std::uint32_t base35 = 0;
        char* t = F<char*>(w, 0x3490);
        if (t != nullptr) {
            char* th = w + 0x3488;
            char* best = th;
            do {
                char* l = F<char*>(t, 0x10);
                char* r = F<char*>(t, 0x18);
                if (F<std::uint32_t>(t, 0x20) <= 0x22) {
                    t = r;
                } else {
                    best = t;
                    t = l;
                }
            } while (t != nullptr);
            if (th != best && F<std::uint32_t>(best, 0x20) <= 0x23) base35 = F<std::uint32_t>(best, 0x24);
        }
        F<std::uint32_t>(w, 0xcb8) = base35;
        F<std::uint32_t>(w, 0xcc8) = 0xffffffffu;
        sub_1402ce540(w + 0xc038);
    }
    std::uint32_t phase = F<std::uint32_t>(w, 0xca8);
    if (phase == 4) return 1;
    std::uint32_t elapsed = now - F<std::uint32_t>(w, 0xcac);
    F<std::int32_t>(w, 0xdcc) = F<std::int32_t>(w, 0x1cc) - 0xc9;
    if (elapsed > 0x3a98) return fail(0x140c47b87);  // "real contact/return timeout"
    switch (phase) {
    case 0: {
        if (snap[0] == F<std::uint32_t>(w, 0xcb0)) return 0;
        if (snap[1] != tileItem || snap[2] != snap[0] || F<std::uint32_t>(w, 0xcb4) >= snap[3] || snap[4] == 0)
            return fail(0x140c47c28);  // "raw body/actual sound/burst/flags"
        std::uint32_t burst = bouncy == nullptr ? 0x14u : phase;  // phase == 0 here
        if (snap[5] != burst || snap[6] != 2) return fail(0x140c47c28);
        std::uint32_t rawFC = snap[8];
        if ((rawFC & 0x8000) == 0) return fail(0x140c47c28);
        if (F<float>(e, 0xfc) >= 0.0f) return fail(0x140c47c4a);  // "actual upward velocity absent"
        if (bouncy != nullptr) {
            if ((rawFC & 0x20000) == 0) return fail(0x140c47ce0);  // "actual raw bouncy status/radial power absent"
            const float* cfg = GB_G(const float*, 0x140d05110);
            float half = GB_G(float, 0x140c496c8) * cfg[3];  // 0.5f * cfg[3]
            float padded = cfg[0] - half;
            float ox = F<float>(w, 0x290c);
            float oy = F<float>(w, 0x2910);
            float mag = sub_1409d2380(ox, oy);
            float diff = __builtin_fabsf(mag - padded);
            if (diff > GB_G(float, 0x140c496e0)) return fail(0x140c47ce0);  // 0.1f
            sub_140305160(GB_GP(const char, 0x140c47c68), stage,
                          static_cast<std::uint32_t>(F<std::uint16_t>(e, 0x36)), static_cast<double>(ox),
                          static_cast<double>(oy), static_cast<double>(padded), rawFC);
        }
        char* tiles = F<char*>(w, 0xec98);
        std::uint64_t count = static_cast<std::uint64_t>((F<char*>(w, 0xeca0) - tiles) >> 3) * 0xef7bdef7bdef7bdfull;
        std::uint64_t ti = F<std::uint32_t>(w, 0x2914);
        F<std::uint32_t>(w, 0xcc8) = static_cast<std::uint32_t>(ti);
        if (ti >= count || F<std::uint16_t>(tiles, ti * 0xf8 + 0x14) != tileItem)
            return fail(0x140c47d10);  // "contacted tile identity unavailable"
        std::uint32_t res[8];
        sub_140003e00(res, w + 0x2220, ti);
        std::memcpy(w + 0xcc0, res + 1, 8);
        sub_14006c750(w, F<std::uint8_t>(w, 0xcd0) + 0x4000004fu);
        sub_140073d70(w, 0x40000050u - F<std::uint8_t>(w, 0xcd0));
        F<std::uint32_t>(w, 0xca8) = 1;
        F<std::uint32_t>(w, 0xcac) = now;
        return 0;
    }
    case 1: {
        float ex = F<float>(e, 0x50);
        float sx = F<float>(w, 0xccc);
        if (F<std::uint8_t>(w, 0xcd0) != 0) {
            if (sx > ex) return 0;
        } else {
            if (ex > sx) return 0;
        }
        sub_14006c980(w);
        sub_14006c810(w);
        F<std::uint32_t>(w, 0xca8) = 2;
        F<std::uint32_t>(w, 0xcac) = now;
        return 0;
    }
    case 2: {
        std::uint32_t a[4] = {0, 0, 0, 0};
        std::uint32_t b[4] = {0, 0, 0, 0};
        char* t = F<char*>(w, 0x3f60);
        if (t != nullptr) {
            char* th = w + 0x3f58;
            std::uint32_t key = F<std::uint32_t>(w, 0xcc8);
            char* best = th;
            do {
                char* l = F<char*>(t, 0x10);
                char* r = F<char*>(t, 0x18);
                if (F<std::uint32_t>(t, 0x20) < key) {
                    t = r;
                } else {
                    best = t;
                    t = l;
                }
            } while (t != nullptr);
            if (th != best && key >= F<std::uint32_t>(best, 0x20)) {
                std::memcpy(a, best + 0x24, 16);
                std::memcpy(b, best + 0x34, 16);
                if (a[3] != 0) return fail(0x140c47d38);  // "unexpected timed foreground SDK frame"
            }
        }
        std::uint32_t queued = b[3];
        if (queued == 0) return fail(0x140c47d60);  // "timed visual consumed the original queued flag"
        char* items = F<char*>(w, 0xeb88);
        std::uint64_t n = static_cast<std::uint64_t>((F<char*>(w, 0xeb90) - items) >> 3) * 0xaf8af8af8af8af8bull;
        if (itemIdx >= n) sub_140b99ad0(GB_GP(const char, 0x140c47d90), itemIdx, n);
        char* item = items + itemOff;
        std::uint32_t frame = b[0];
        std::uint8_t p36 = sub_14073eb40(item, 0x24);
        std::uint8_t p37 = sub_14073eb40(item, 0x25);
        if (frame != static_cast<std::uint32_t>(p37) * b[1] + p36) return 0;
        if (F<std::uint32_t>(w, 0xcc0) >= a[1]) return 0;
        if (F<std::uint32_t>(w, 0xcc4) >= a[2]) return 0;
        if (now - F<std::uint32_t>(w, 0xcac) <= 0x2bb) return 0;
        if (F<std::uint8_t>(e, 0x2f1) == 0) return 0;
        float vy = F<float>(e, 0xf8);
        if (!(vy == 0.0f)) return 0;
        // count of the SDK draws (map at +0x3488, entry 0x23)
        auto lookup35 = [&](std::uint32_t& out) -> bool {
            char* t2 = F<char*>(w, 0x3490);
            if (t2 == nullptr) return false;
            char* th2 = w + 0x3488;
            char* best2 = th2;
            do {
                char* l = F<char*>(t2, 0x10);
                char* r = F<char*>(t2, 0x18);
                if (F<std::uint32_t>(t2, 0x20) <= 0x22) {
                    t2 = r;
                } else {
                    best2 = t2;
                    t2 = l;
                }
            } while (t2 != nullptr);
            if (th2 == best2 || F<std::uint32_t>(best2, 0x20) > 0x23) return false;
            out = F<std::uint32_t>(best2, 0x24);
            return true;
        };
        std::uint32_t draws = 0;
        std::uint32_t cold;
        if (bouncy != nullptr) {
            cold = F<std::uint8_t>(w, 0xd95);
            if (!lookup35(draws)) draws = 0;
        } else {
            std::uint32_t v;
            if (!lookup35(v)) return 0;
            if (F<std::uint32_t>(w, 0xcb8) >= v) return 0;
            cold = F<std::uint8_t>(w, 0xd95);
            if (!lookup35(draws)) draws = 0;
        }
        sub_140305160(GB_GP(const char, 0x140c47de0), stage, static_cast<std::uint32_t>(F<std::uint16_t>(e, 0x36)),
                      snap[0] - F<std::uint32_t>(w, 0xcb0), snap[3] - F<std::uint32_t>(w, 0xcb4), snap[4], snap[5],
                      draws - F<std::uint32_t>(w, 0xcb8), 1u, cold);
        sub_140305160(GB_GP(const char, 0x140c47e80), stage, F<std::uint32_t>(w, 0xcc8),
                      a[1] - F<std::uint32_t>(w, 0xcc0), a[2] - F<std::uint32_t>(w, 0xcc4), 0u, frame, b[1], b[2],
                      queued, static_cast<std::uint32_t>(F<std::uint8_t>(w, 0xd95)));
        sub_1402ce470(w + 0xc038);
        F<std::uint32_t>(w, 0xca8) = 3;
        F<std::uint32_t>(w, 0xcac) = now;
        return 0;
    }
    case 3:
        if (elapsed <= 0x225) return 0;
        F<std::uint32_t>(w, 0xca8) = 4;
        return 1;
    case 5: {
        if (elapsed <= 0x4af) return 0;
        const std::uint32_t* tab = GB_GP(const std::uint32_t, 0x140c49520);
        const std::uint32_t* p = tab;
        std::uint32_t id = 0xc2;
        std::uint32_t a[4];
        std::uint32_t b[4];
        for (;;) {
            char* t = F<char*>(w, 0x3f30);
            bool found = false;
            if (t != nullptr) {
                char* th = w + 0x3f28;
                char* best = th;
                do {
                    char* l = F<char*>(t, 0x10);
                    char* r = F<char*>(t, 0x18);
                    if (F<std::uint32_t>(t, 0x20) < id) {
                        t = r;
                    } else {
                        best = t;
                        t = l;
                    }
                } while (t != nullptr);
                if (th != best && id >= F<std::uint32_t>(best, 0x20)) {
                    std::memcpy(a, best + 0x24, 16);
                    std::memcpy(b, best + 0x34, 16);
                    found = true;
                }
            }
            if (!found) {
                std::memset(a, 0, sizeof a);
                std::memset(b, 0, sizeof b);
                break;
            }
            if (a[1] == 0 || a[3] != 0) break;
            ++p;
            if (p == tab + 13) {
                sub_140073d70(w, F<std::uint8_t>(w, 0xcd0) + 0x4000004fu);
                F<std::uint32_t>(w, 0xca8) = 0;
                F<std::uint32_t>(w, 0xcac) = now;
                return 0;
            }
            id = *p;
        }
        sub_1405c0d60(GB_GP(const char, 0x140c47ba8), id, a[0], a[1], a[2], a[3], b[0], b[1]);
        return fail(0x140c47c00);  // "catalogue SDK frames absent or invalid"
    }
    default:  // 4 and > 5
        return 0;
    }
}


// 0x14040a300: GT_VERIFY_CLOTHING_DAMAGE state machine (World*, stage).
// Returns 1 = finished/disabled, 0 = keep running, 0xffffffff = failed.
std::uint32_t ClothingDamageStep(char* w, std::uint32_t stageArg) {
    std::uint32_t stage = stageArg;
    if (getenv(GB_GP(const char, 0x140c47f38)) == nullptr) return 1;  // "GT_VERIFY_CLOTHING_DAMAGE"
    char* node = F<char*>(w, 0xed80);
    char* hdr = w + 0xed78;
    if (node == nullptr) sub_140b99a80(GB_GP(const char, 0x140c47967));  // "map::at"
    std::int32_t mkey = F<std::int32_t>(w, 0xedb8);
    char* e = hdr;
    do {
        char* l = F<char*>(node, 0x10);
        char* r = F<char*>(node, 0x18);
        if (mkey > F<std::int32_t>(node, 0x20)) {
            node = r;
        } else {
            e = node;
            node = l;
        }
    } while (node != nullptr);
    if (hdr == e || mkey < F<std::int32_t>(e, 0x20)) sub_140b99a80(GB_GP(const char, 0x140c47967));

    char* app = static_cast<char*>(sub_140008d50());
    std::uint32_t now = sub_1405ccfa0(static_cast<std::uint8_t>(F<std::uint8_t>(app, 0x1e4) ^ 1));
    // per-avatar damage probe record (map at +0x27f0 keyed by the avatar id)
    alignas(16) std::uint32_t s[12];
    {
        char* t = F<char*>(w, 0x27f8);
        bool found = false;
        if (t != nullptr) {
            char* th = w + 0x27f0;
            std::int32_t k = F<std::int32_t>(e, 0x48);
            char* best = th;
            do {
                char* l = F<char*>(t, 0x10);
                char* r = F<char*>(t, 0x18);
                if (k > F<std::int32_t>(t, 0x20)) {
                    t = r;
                } else {
                    best = t;
                    t = l;
                }
            } while (t != nullptr);
            if (th != best && k >= F<std::int32_t>(best, 0x20)) {
                std::memcpy(s, best + 0x24, 44);
                found = true;
            }
        }
        if (!found) std::memset(s, 0, 44);
    }
    char* clA0[4] = {w, reinterpret_cast<char*>(&stage), reinterpret_cast<char*>(s), e + 0x28};
    auto fail = [&](std::uint64_t msgVa) -> std::uint32_t {
        DamageFail(clA0, GB_GP(const char, msgVa));
        return 0xffffffffu;
    };
    auto lookup9 = [&](std::uint32_t& out) -> bool {
        char* t = F<char*>(w, 0x3490);
        if (t == nullptr) return false;
        char* th = w + 0x3488;
        char* best = th;
        do {
            char* l = F<char*>(t, 0x10);
            char* r = F<char*>(t, 0x18);
            if (F<std::uint32_t>(t, 0x20) <= 8) {
                t = r;
            } else {
                best = t;
                t = l;
            }
        } while (t != nullptr);
        if (th == best || F<std::uint32_t>(best, 0x20) > 9) return false;
        out = F<std::uint32_t>(best, 0x24);
        return true;
    };

    if (F<std::uint32_t>(w, 0xc84) != stage) {
        if (F<std::uint8_t>(e, 0x2f1) == 0) return 0;
        F<std::uint32_t>(w, 0xc84) = stage;
        F<std::uint32_t>(w, 0xc90) = now;
        F<std::uint64_t>(w, 0xc88) = 5;  // phase 5, kind 0
        std::uint32_t res[8];
        sub_140207a20(res, w + 0x2220, F<std::uint32_t>(e, 0x48));
        F<float>(w, 0xca0) = F<float>(e, 0x50);
        F<std::uint32_t>(w, 0xc9c) = res[0];
        F<std::uint32_t>(w, 0xc94) = s[0];
        std::uint32_t v = 0;
        if (!lookup9(v)) v = 0;
        F<std::uint32_t>(w, 0xc98) = v;
        sub_1402ce540(w + 0xc038);
    }
    std::uint32_t phase = F<std::uint32_t>(w, 0xc88);
    if (phase == 4) return 1;
    F<std::int32_t>(w, 0xdcc) = F<std::int32_t>(w, 0x1cc) - 0xc9;
    std::uint32_t elapsed = now - F<std::uint32_t>(w, 0xc90);
    if (elapsed > 0x3a98) {
        sub_14006c980(w);
        sub_14006c810(w);
        sub_1405c0d60(GB_GP(const char, 0x140c47730), stage, F<std::uint32_t>(w, 0xc88), F<std::uint32_t>(w, 0xc8c),
                      s[0], s[3], s[4], s[7], s[8], s[9], static_cast<double>(F<float>(e, 0x50)),
                      static_cast<double>(F<float>(e, 0xf8)),
                      GB_GP(const char, 0x140c47f52));  // "contact/return timeout"
        return 0xffffffffu;
    }
    std::uint32_t kind = F<std::uint32_t>(w, 0xc8c);
    if (phase > 5) return 0;
    switch (phase) {
    case 0: {
        if (s[0] == F<std::uint32_t>(w, 0xc94)) return 0;
        std::uint32_t argB;     // sub_140073d70
        std::uint32_t argA;     // sub_14006c750
        std::uint32_t expect3;  // expected s[3]
        std::uint32_t mask;
        if (kind != 0) {
            argB = 0x40000050;
            argA = 0x4000004f;
            expect3 = 0;  // phase
            mask = 0x40;
        } else {
            argB = 0x4000004f;
            argA = 0x40000050;
            expect3 = 1;
            mask = 0x10000;
        }
        if (expect3 != s[3] || s[4] != 3 || s[5] == 0 || s[6] != 0x8080ffffu ||
            s[7] != static_cast<std::uint32_t>(kind == 0) * 8 || s[8] == 0 || (mask & s[9]) == 0 || s[10] != 0)
            return fail(0x140c47f70);  // "whole raw wrapper/render/particle/sound state"
        sub_14006c750(w, argA);
        sub_140073d70(w, argB);
        F<std::uint32_t>(w, 0xc88) = 1;
        F<std::uint32_t>(w, 0xc90) = now;
        return 0;
    }
    case 1: {
        bool wait;
        if (kind != 0)
            wait = F<float>(e, 0x50) > F<float>(w, 0xca0);
        else
            wait = F<float>(w, 0xca0) > F<float>(e, 0x50);
        if (wait) return 0;
        sub_14006c980(w);
        sub_14006c810(w);
        F<std::uint32_t>(w, 0xc88) = 2;
        F<std::uint32_t>(w, 0xc90) = now;
        return 0;
    }
    case 2: {
        if (elapsed <= 0x2bb) return 0;
        float vy = F<float>(e, 0xf8);
        if (!(vy == 0.0f)) return 0;
        std::uint32_t grounded = F<std::uint8_t>(e, 0x2f1);
        if (grounded == 0) return 0;
        std::uint32_t ouch = s[3];
        std::uint32_t fire;
        std::uint32_t cold;
        std::uint32_t draws = 0;
        if (kind == 0) {
            if (ouch != 1 || s[7] != 8) return fail(0x140c47fa0);  // "second hazard touched during return"
            std::uint32_t v;
            if (!lookup9(v) || F<std::uint32_t>(w, 0xc98) >= v)
                return fail(0x140c47fc8);  // "actual damage9 SDK draws absent"
            cold = F<std::uint8_t>(w, 0xd95);
            fire = 0;
        } else {
            if ((ouch | s[7]) != 0) return fail(0x140c47fa0);
            cold = F<std::uint8_t>(w, 0xd95);
            fire = grounded;
        }
        if (!lookup9(draws)) draws = 0;
        sub_140305160(GB_GP(const char, 0x140c47fe8), stage, static_cast<std::uint32_t>(F<std::uint16_t>(e, 0x36)),
                      fire, s[0] - F<std::uint32_t>(w, 0xc94), s[4], ouch, s[6], s[7], s[8],
                      draws - F<std::uint32_t>(w, 0xc98), cold);
        if (kind != 0) {
            sub_1402ce470(w + 0xc038);
            F<std::uint32_t>(w, 0xc88) = 3;
            F<std::uint32_t>(w, 0xc90) = now;
            return 0;
        }
        F<std::uint64_t>(w, 0xc88) = 0x100000005ull;  // phase 5, kind 1
        F<std::uint32_t>(w, 0xc94) = s[0];
        std::uint32_t v = kind;
        lookup9(v);
        F<std::uint32_t>(w, 0xc98) = v;
        F<std::uint32_t>(w, 0xc90) = now;
        return 0;
    }
    case 3:
        if (elapsed <= 0x225) return 0;
        F<std::uint32_t>(w, 0xc88) = 4;
        return 1;
    case 5: {
        std::uint32_t arg = kind != 0 ? 0x4000004fu : 0x40000050u;
        if (elapsed <= 0x4af) return 0;
        sub_140073d70(w, arg);
        F<std::uint32_t>(w, 0xc88) = 0;
        F<std::uint32_t>(w, 0xc90) = now;
        return 0;
    }
    default:
        return 0;
    }
}


// 0x14040ab60: GT_VERIFY_CLOTHING_WALL_HANG state machine (World*, stage).
// Returns 1 = finished/disabled, 0 = keep running, 0xffffffff = failed.
std::uint32_t ClothingWallHangStep(char* w, std::uint32_t stageArg) {
    std::uint32_t stage = stageArg;
    if (getenv(GB_GP(const char, 0x140c480b4)) == nullptr) return 1;  // "GT_VERIFY_CLOTHING_WALL_HANG"
    char* node = F<char*>(w, 0xed80);
    char* hdr = w + 0xed78;
    if (node == nullptr) sub_140b99a80(GB_GP(const char, 0x140c47967));  // "map::at"
    std::int32_t mkey = F<std::int32_t>(w, 0xedb8);
    char* e = hdr;
    do {
        char* l = F<char*>(node, 0x10);
        char* r = F<char*>(node, 0x18);
        if (mkey > F<std::int32_t>(node, 0x20)) {
            node = r;
        } else {
            e = node;
            node = l;
        }
    } while (node != nullptr);
    if (hdr == e || mkey < F<std::int32_t>(e, 0x20)) sub_140b99a80(GB_GP(const char, 0x140c47967));

    char* app = static_cast<char*>(sub_140008d50());
    std::uint32_t now = sub_1405ccfa0(static_cast<std::uint8_t>(F<std::uint8_t>(app, 0x1e4) ^ 1));
    // per-avatar wall-hang probe record (map at +0x2820 keyed by the avatar id)
    alignas(16) std::uint32_t s[12];
    {
        char* t = F<char*>(w, 0x2828);
        bool found = false;
        if (t != nullptr) {
            char* th = w + 0x2820;
            std::int32_t k = F<std::int32_t>(e, 0x48);
            char* best = th;
            do {
                char* l = F<char*>(t, 0x10);
                char* r = F<char*>(t, 0x18);
                if (k > F<std::int32_t>(t, 0x20)) {
                    t = r;
                } else {
                    best = t;
                    t = l;
                }
            } while (t != nullptr);
            if (th != best && k >= F<std::int32_t>(best, 0x20)) {
                std::memcpy(s, best + 0x24, 48);
                found = true;
            }
        }
        if (!found) std::memset(s, 0, 48);
    }
    bool gear = true;
    if (F<std::uint16_t>(e, 0x3e) != 0xe04) gear = F<std::uint16_t>(e, 0x3a) == 0xe06;
    char* clA0[5] = {w, reinterpret_cast<char*>(&stage), reinterpret_cast<char*>(&gear), reinterpret_cast<char*>(s),
                     e + 0x28};
    auto fail = [&](std::uint64_t msgVa) -> std::uint32_t {
        WallHangFail(clA0, GB_GP(const char, msgVa));
        return 0xffffffffu;
    };
    // net-avatar map at +0x3d08 keyed by the avatar id: lower bound or header
    auto findAvatar = [&](char* root) -> char* {
        char* th = w + 0x3d08;
        std::int32_t k = F<std::int32_t>(e, 0x48);
        char* best = th;
        for (char* t = root; t != nullptr;) {
            char* l = F<char*>(t, 0x10);
            char* r = F<char*>(t, 0x18);
            if (k > F<std::int32_t>(t, 0x20)) {
                t = r;
            } else {
                best = t;
                t = l;
            }
        }
        return best;
    };
    auto success2 = [&]() -> std::uint32_t {
        sub_14006c810(w);
        sub_140073d70(w, 0x40000050u);
        F<std::uint32_t>(w, 0xc58) = 2;
        F<std::uint32_t>(w, 0xc5c) = now;
        return 0;
    };

    if (F<std::uint32_t>(w, 0xc54) != stage) {
        if (F<std::uint8_t>(e, 0x2f1) == 0) return 0;
        F<std::uint32_t>(w, 0xc5c) = now;
        F<std::uint32_t>(w, 0xc54) = stage;
        F<std::uint32_t>(w, 0xc58) = 5;
        std::uint32_t res[8];
        sub_140207a20(res, w + 0x2220, F<std::uint32_t>(e, 0x48));
        F<std::uint8_t>(w, 0xc80) = 0;
        F<float>(w, 0xc78) = F<float>(e, 0x50);
        std::uint32_t init[4] = {s[0], s[1], s[6], s[10]};
        std::memcpy(w + 0xc60, init, 16);
        std::uint32_t init2[2] = {s[11], res[0]};
        std::memcpy(w + 0xc70, init2, 8);
        sub_1402ce540(w + 0xc038);
    }
    std::uint32_t phase = F<std::uint32_t>(w, 0xc58);
    if (phase == 4) return 1;
    F<std::int32_t>(w, 0xdcc) = F<std::int32_t>(w, 0x1cc) - 0xc9;
    std::uint32_t elapsed = now - F<std::uint32_t>(w, 0xc5c);
    if (elapsed > 0x3a98) return fail(0x140c480d8);  // "input/acquisition/release timeout"
    switch (phase) {
    case 0: {
        if (elapsed <= 0xf9) {
            if (!gear) return 0;
        } else {
            if (F<std::uint8_t>(w, 0xc80) == 0) {
                sub_14006c8d0(w);
                F<std::uint8_t>(w, 0xc80) = 1;
            }
            if (!gear) {
                if (now - F<std::uint32_t>(w, 0xc5c) <= 0x577) return 0;
                if (F<std::uint8_t>(e, 0x2f1) == 0) return 0;
                if (s[0] == F<std::uint32_t>(w, 0xc60)) return success2();
                return fail(0x140c48178);  // "acquired without climbing gear"
            }
        }
        if (s[0] == F<std::uint32_t>(w, 0xc60)) return 0;
        if (s[3] != 0x13 || s[4] != 0x3dcccccdu || F<std::uint32_t>(w, 0xc64) >= s[1] || s[2] == 0 || s[5] == 0)
            return fail(0x140c48100);  // "raw creator/cooldown/parent/audio"
        float vx = F<float>(e, 0xf8);
        float vy = F<float>(e, 0xfc);
        if (!(vx == 0.0f) || !(vy == 0.0f)) return fail(0x140c48128);  // "acquisition did not stop motion"
        float y = F<float>(e, 0x54);
        if (!(y >= GB_G(float, 0x140c496e8))) {  // 700.0f
            F<std::uint32_t>(w, 0xc58) = 1;
            F<std::uint32_t>(w, 0xc5c) = now;
            F<float>(w, 0xc7c) = y;
            return 0;
        }
        return fail(0x140c48148);  // "acquisition was not airborne above the floor"
    }
    case 1: {
        float x = F<float>(e, 0x50);
        const float k = GB_G(float, 0x140c496b8);  // 0.03125f
        std::uint32_t width = F<std::uint32_t>(w, 0xec68);
        float y = F<float>(e, 0x54);
        std::uint32_t col = static_cast<std::uint32_t>(static_cast<std::int64_t>(x * k));
        if (col < width) {
            char* tiles = F<char*>(w, 0xec98);
            std::uint64_t count =
                static_cast<std::uint64_t>((F<char*>(w, 0xeca0) - tiles) >> 3) * 0xef7bdef7bdef7bdfull;
            std::uint32_t rowBase = static_cast<std::uint32_t>(static_cast<std::int64_t>(k * y)) * width;
            for (;;) {
                std::uint64_t idx = static_cast<std::uint32_t>(rowBase + col);
                if (idx >= count) sub_140b99ad0(GB_GP(const char, 0x140c47d90), idx, count);
                if (F<std::uint8_t>(tiles, idx * 0xf8 + 0xcc) != 0) break;
                ++col;
                if (col == width) return fail(0x140c48198);  // "climbing fixture solid wall unavailable"
            }
        }
        if (col == width) return fail(0x140c48198);
        float fx = static_cast<float>(static_cast<std::int64_t>(static_cast<std::uint32_t>(col << 5)));
        fx = fx - F<float>(e, 0x58);
        if (fx > x) return 0;
        if (!(F<float>(e, 0xf8) == 0.0f)) return 0;
        if (!(F<float>(e, 0xfc) == 0.0f)) return 0;
        F<std::uint32_t>(w, 0xc58) = 7;
        F<std::uint32_t>(w, 0xc5c) = now;
        F<float>(w, 0xc7c) = y;
        return 0;
    }
    case 2:
        if (F<float>(e, 0x50) > F<float>(w, 0xc78)) return 0;
        sub_14006c980(w);
        F<std::uint32_t>(w, 0xc58) = 3;
        F<std::uint32_t>(w, 0xc5c) = now;
        return 0;
    case 3: {
        if (elapsed <= 0x2bb) return 0;
        if (F<std::uint8_t>(e, 0x2f1) == 0) return 0;
        if (!(F<float>(e, 0xf8) == 0.0f)) return 0;
        char* root = F<char*>(w, 0x3d10);
        if (root != nullptr) {
            char* a = findAvatar(root);
            if (a != w + 0x3d08 && !(F<std::int32_t>(a, 0x20) > F<std::int32_t>(e, 0x48)) &&
                F<std::uint8_t>(a, 0x9c) == 0x13)
                return 0;
        }
        std::uint64_t q78 = F<std::uint64_t>(w, 0x2878);
        std::uint64_t q80 = F<std::uint64_t>(w, 0x2880);
        if (static_cast<std::uint32_t>(q78) == 0) return fail(0x140c482c8);  // "actual Climbing Wall SDK frame/flip"
        std::uint32_t frame = static_cast<std::uint32_t>(q78 >> 32);
        std::uint32_t columns = static_cast<std::uint32_t>(q80 >> 32);
        if (frame != columns * 14 + 9) return fail(0x140c482c8);
        if ((static_cast<std::uint32_t>(q80) & 0x20) != 0) return fail(0x140c482c8);
        sub_140305160(GB_GP(const char, 0x140c48278), stage, q78, frame, columns, 0u);
        std::uint32_t g = gear;
        std::uint32_t cold = F<std::uint8_t>(w, 0xd95);
        std::uint32_t voice = g != 0 ? s[2] : 0u;
        sub_140305160(GB_GP(const char, 0x140c482f0), stage, static_cast<std::uint32_t>(F<std::uint16_t>(e, 0x3e)),
                      static_cast<std::uint32_t>(F<std::uint16_t>(e, 0x3a)), g, s[0] - F<std::uint32_t>(w, 0xc60),
                      s[1] - F<std::uint32_t>(w, 0xc64), voice, s[6] - F<std::uint32_t>(w, 0xc68),
                      s[10] - F<std::uint32_t>(w, 0xc6c), s[11] - F<std::uint32_t>(w, 0xc70), cold);
        sub_1402ce470(w + 0xc038);
        F<std::uint32_t>(w, 0xc58) = 4;
        return 1;
    }
    case 5:
        if (elapsed <= 0x4af) return 0;
        sub_140073d70(w, 0x4000004fu);
        F<std::uint32_t>(w, 0xc58) = 6;
        F<std::uint32_t>(w, 0xc5c) = now;
        return 0;
    case 6:
        if (GB_G(float, 0x140c496e4) + F<float>(w, 0xc78) > F<float>(e, 0x50)) return 0;  // 64.0f
        sub_140073d80(w);
        F<std::uint32_t>(w, 0xc58) = 0;
        F<std::uint32_t>(w, 0xc5c) = now;
        return 0;
    case 7: {
        if (elapsed <= 0x1f3) return 0;
        char* root = F<char*>(w, 0x3d10);
        if (root == nullptr) sub_140b99a80(GB_GP(const char, 0x140c47967));
        char* a = findAvatar(root);
        std::int32_t k = F<std::int32_t>(e, 0x48);
        if (a == w + 0x3d08 || k < F<std::int32_t>(a, 0x20)) sub_140b99a80(GB_GP(const char, 0x140c47967));
        float back = F<float>(a, 0x94);
        float front = F<float>(a, 0x98);
        std::uint32_t c68 = F<std::uint32_t>(w, 0xc68);
        std::uint32_t c6c = F<std::uint32_t>(w, 0xc6c);
        std::uint32_t c70 = F<std::uint32_t>(w, 0xc70);
        bool ok = false;
        if (c68 < s[6] && c6c < s[10] && F<std::uint32_t>(w, 0xc70) < s[11]) {
            char* a2 = findAvatar(root);
            if (a2 != w + 0x3d08 && k >= F<std::int32_t>(a2, 0x20) && F<std::uint8_t>(a2, 0x9c) == 0x13) {
                float dy = __builtin_fabsf(F<float>(e, 0x54) - F<float>(w, 0xc7c));
                const float lo = GB_G(float, 0x140c496f0);  // 245.0f
                const float hi = GB_G(float, 0x140c496f4);  // 246.0f
                if (!(dy > GB_G(float, 0x140c496ec)) && !(lo > back) && !(back > hi) && !(lo > front) &&
                    !(front > hi))
                    ok = true;
            }
        }
        if (ok) {
            if (s[1] == F<std::uint32_t>(w, 0xc64) + 1) return success2();
            return fail(0x140c48258);  // "rock_hit repeated while hanging"
        }
        sub_140305160(GB_GP(const char, 0x140c481c0), static_cast<double>(F<float>(w, 0xc7c)),
                      static_cast<double>(F<float>(e, 0x54)), static_cast<double>(back), static_cast<double>(front),
                      s[6] - c68, s[10] - c6c, s[11] - c70);
        return fail(0x140c48228);  // "retained hanging update/SDK arms/position"
    }
    default:  // 4 and > 7
        return 0;
    }
}


// 0x14040b8c0: native seed-ghost verification state machine (World*, stage).
// Returns 1 = finished, 0 = keep running, 0xffffffff = failed.
std::uint32_t SeedGhostStep(char* w, std::uint32_t stageArg) {
    std::uint32_t stage = stageArg;
    char* node = F<char*>(w, 0xed80);
    char* hdr = w + 0xed78;
    if (node == nullptr) sub_140b99a80(GB_GP(const char, 0x140c47967));  // "map::at"
    std::int32_t mkey = F<std::int32_t>(w, 0xedb8);
    char* e = hdr;
    do {
        char* l = F<char*>(node, 0x10);
        char* r = F<char*>(node, 0x18);
        if (mkey > F<std::int32_t>(node, 0x20)) {
            node = r;
        } else {
            e = node;
            node = l;
        }
    } while (node != nullptr);
    if (hdr == e || mkey < F<std::int32_t>(e, 0x20)) sub_140b99a80(GB_GP(const char, 0x140c47967));

    std::uint32_t now;
    if (F<std::uint8_t>(static_cast<char*>(sub_140008d50()), 0x1e4) != 0)
        now = F<std::uint32_t>(static_cast<char*>(sub_140008d50()), 0x1cc);
    else
        now = F<std::uint32_t>(static_cast<char*>(sub_140008d50()), 0x1d4);
    char* cl60[3] = {w, reinterpret_cast<char*>(&stage), w + 0xec30};
    const float m100 = GB_G(float, 0x140c49680);  // -100.0f
    auto ghostLog = [&](const char* msg) -> std::uint32_t {
        std::int64_t n = (F<std::int64_t>(w, 0xed58) - F<std::int64_t>(w, 0xed50)) >> 2;
        std::uint32_t count = static_cast<std::uint32_t>(n) * 0xba2e8ba3u;
        sub_1405c0d60(GB_GP(const char, 0x140c475b0), stage, F<std::uint32_t>(w, 0xc1c), count,
                      F<std::uint32_t>(w, 0x24a8), F<std::uint32_t>(w, 0x24ac), F<std::uint32_t>(w, 0x24a4), msg);
        return 0xffffffffu;
    };
    // first retained ghost record (stride 0x2c) whose kind (+4) is 4
    auto findGhost = [&]() -> char* {
        char* it = F<char*>(w, 0xed50);
        char* end = F<char*>(w, 0xed58);
        for (; it != end; it += 0x2c) {
            if (F<std::uint32_t>(it, 4) == 4) return it;
        }
        return nullptr;
    };

    if (F<std::uint32_t>(w, 0xc18) != stage) {
        std::uint32_t init[4] = {stage, static_cast<std::uint32_t>((stage & 0xfffffffbu) != 1) << 2, now,
                                 F<std::uint32_t>(w, 0x24ac)};
        std::memcpy(w + 0xc18, init, 16);
        sub_1402ce470(w + 0xc038);
    }
    std::uint32_t phase = F<std::uint32_t>(w, 0xc1c);
    if (phase == 6) return 1;
    std::uint32_t elapsed = now - F<std::uint32_t>(w, 0xc20);
    F<std::uint32_t>(w, 0xdcc) = now;
    if (elapsed > 0x2ee0) {
        sub_1400ed0b0(w, m100, m100);
        return ghostLog(GB_GP(const char, 0x140c48448));  // "real input/packet/frame timeout"
    }
    switch (phase) {
    case 0:
        if (elapsed <= 0x257) return 0;
        if (F<std::int32_t>(w, 0xebe8) != 0x12) {
            Vec2f p;
            sub_1402ce100(&p, w + 0xc038);
            sub_140061ac0(w, p.x, p.y);
            sub_1400ed0b0(w, p.x, p.y);
        }
        F<std::uint32_t>(w, 0xc1c) = 1;
        F<std::uint32_t>(w, 0xc20) = now;
        return 0;
    case 1:
        if (elapsed <= 0xc7) return 0;
        if (F<std::int32_t>(w, 0xebe8) == 0x12) {
            sub_1402ce540(w + 0xc038);
            F<std::uint32_t>(w, 0xc20) = now;
            F<std::uint32_t>(w, 0xc1c) = 2;
            return 0;
        }
        F<std::uint8_t>(w, 0x11448) = 0;
        sub_1405d3270(1, m100, m100, 0);
        return ghostLog(GB_GP(const char, 0x140c48468));  // "actual fist selection"
    case 2: {
        if (elapsed <= 0x257) return 0;
        if (F<std::uint8_t>(e, 0x2f1) == 0) return 0;
        char* tiles = F<char*>(w, 0xec98);
        std::int64_t bytes = F<char*>(w, 0xeca0) - tiles;
        std::uint64_t count = static_cast<std::uint64_t>(bytes >> 3) * 0xef7bdef7bdef7bdfull;
        std::uint32_t best = 0;
        if (bytes != 0) {
            float y = F<float>(e, 0x54);
            float x = F<float>(e, 0x50);
            float bestDist = GB_G(float, 0x140c496f8);  // 96.0f
            best = static_cast<std::uint32_t>(count);
            std::uint32_t i = 0;
            std::uint64_t ii = 0;
            do {
                char* t = tiles + ii * 0xf8;
                std::uint16_t pos = F<std::uint16_t>(t, 0);
                std::int32_t hy = static_cast<std::int32_t>(pos >> 8) << 5;
                std::int32_t lx = static_cast<std::int32_t>(pos & 0xff) << 5;
                float dy = static_cast<float>(hy) - y;
                float dx = static_cast<float>(lx) - x;
                float dist = sub_1409d2380(dx, dy);
                if (F<std::uint16_t>(t, 0x14) == 3 && F<std::uint8_t>(t, 0x1c) == 4) {
                    std::uint32_t cand = best;
                    if (bestDist > dist) cand = i;
                    bestDist = dist < bestDist ? dist : bestDist;  // minss
                    best = cand;
                }
                ii = static_cast<std::uint32_t>(i + 1);
                i = static_cast<std::uint32_t>(ii);
            } while (ii < count);
        }
        if (static_cast<std::uint64_t>(best) == count) {
            SeedGhostFail(cl60, GB_GP(const char, 0x140c4847e));  // "nearby ripe tree absent"
            return 0xffffffffu;
        }
        F<std::uint32_t>(w, 0xc2c) = best;
        std::uint16_t pos = F<std::uint16_t>(tiles, static_cast<std::uint64_t>(best) * 0xf8);
        float fy = static_cast<float>(static_cast<std::int32_t>(pos >> 8));
        float fx = static_cast<float>(static_cast<std::int32_t>(pos & 0xff));
        const float k32 = GB_G(float, 0x140c496c0);  // 32.0f
        const float k16 = GB_G(float, 0x140c496c4);  // 16.0f
        float scale = F<float>(w, 0x3ca0);
        float py = fy * k32;
        float px = k32 * fx;
        py = py + k16;
        py = py - F<float>(w, 0x3cc4);
        px = px + k16;
        px = px - F<float>(w, 0x3cc0);
        py = py * scale;
        px = scale * px;
        sub_140061ac0(w, px, py);
        sub_1400ed0b0(w, m100, m100);
        F<std::uint32_t>(w, 0xc20) = now;
        F<std::uint32_t>(w, 0xc1c) = 3;
        return 0;
    }
    case 3: {
        char* tiles = F<char*>(w, 0xec98);
        std::uint64_t count = static_cast<std::uint64_t>((F<char*>(w, 0xeca0) - tiles) >> 3) * 0xef7bdef7bdef7bdfull;
        std::uint64_t idx = F<std::uint32_t>(w, 0xc2c);
        if (idx >= count) sub_140b99ad0(GB_GP(const char, 0x140c47d90), idx, count);
        if (F<std::uint16_t>(tiles, idx * 0xf8 + 0x14) != 0) return 0;
        F<std::uint32_t>(w, 0xc1c) = 4;
        F<std::uint32_t>(w, 0xc20) = now;
        return 0;
    }
    case 4: {
        char* g = findGhost();
        if (g == nullptr) return 0;
        float gx = F<float>(g, 8);
        F<std::uint32_t>(w, 0xc28) = 0;
        F<float>(w, 0xc30) = gx;
        std::uint32_t gy = F<std::uint32_t>(g, 0xc);
        F<std::uint32_t>(w, 0xc1c) = 5;
        F<std::uint32_t>(w, 0xc28) = gy;
        F<std::uint32_t>(w, 0xc20) = now;
        return 0;
    }
    case 5: {
        if (elapsed <= 0x577) return 0;
        char* g = findGhost();
        if (g == nullptr) {
            SeedGhostFail(cl60, GB_GP(const char, 0x140c48496));  // "retained Harvest ghost absent"
            return 0xffffffffu;
        }
        float dyv = F<float>(g, 0xc) - F<float>(w, 0xc28);
        float dxv = F<float>(g, 8) - F<float>(w, 0xc30);
        float dist = sub_1409d2380(dxv, dyv);
        if (GB_G(float, 0x140c496ec) > dist) return 0;  // 1.0f
        std::uint32_t packets = F<std::uint32_t>(w, 0x24ac);
        if (F<std::uint32_t>(w, 0xc24) >= packets) return 0;
        std::uint32_t face = F<std::uint16_t>(e, 0x3c);
        std::uint32_t sdk = F<std::uint32_t>(w, 0x24a4);
        bool bad;
        std::uint32_t visible;
        if (face == 0xe7e || face == 0x11c8) {
            visible = 1;
            bad = sdk == 0;
        } else {
            bad = sdk != 0;
            visible = 0;
        }
        if (bad) {
            SeedGhostFail(cl60, GB_GP(const char, 0x140c484b8));  // "original goggles visibility/SDK submissions"
            return 0xffffffffu;
        }
        std::uint32_t cold = F<std::uint8_t>(w, 0xd95);
        sub_140305160(GB_GP(const char, 0x140c484e8), stage, face, packets, sdk, visible,
                      static_cast<std::uint32_t>(stage == 4), cold);
        sub_1402ce470(w + 0xc038);
        F<std::uint32_t>(w, 0xc1c) = 6;
        return 1;
    }
    default:
        return 0;
    }
}

}  // namespace gt::world

GB_HOOK(0x140407330, gt::world::Invoke_407330)
GB_HOOK(0x140407340, gt::world::Invoke_407340)
GB_HOOK(0x140407350, gt::world::Invoke_407350)
GB_HOOK(0x140407440, gt::world::Invoke_407440)
GB_HOOK(0x1404074b0, gt::world::SetVariantType5One)
GB_HOOK(0x1404074e0, gt::world::ClearVariantList)
GB_HOOK(0x1404075c0, gt::world::VariantList_Dtor)
GB_HOOK(0x1404076d0, gt::world::VariantList_DeletingDtor)
GB_HOOK(0x1404077f0, gt::world::TileCreateFail)
GB_HOOK(0x140407850, gt::world::SeedGhostFail)
GB_HOOK(0x1404078f0, gt::world::LastSpliceFail)
GB_HOOK(0x140407970, gt::world::TileCreateSelect)
GB_HOOK(0x140407b50, gt::world::ClothingTrampolineFail)
GB_HOOK(0x140407c20, gt::world::DamageFail)
GB_HOOK(0x140407cc0, gt::world::WallHangFail)
GB_HOOK(0x140407e30, gt::world::InstrumentFail)
GB_HOOK(0x140408070, gt::world::RequireBound)
GB_HOOK(0x1404081a0, gt::world::FamilyHostItemField4)
GB_HOOK(0x140408280, gt::world::EraseOwnedTree)
GB_HOOK(0x140408510, gt::world::EraseBackgroundTree)
GB_HOOK(0x140408600, gt::world::EmplaceHintUnique)
GB_HOOK(0x140408940, gt::world::InitFiveCallbacks)
GB_HOOK(0x1404089f0, gt::world::RunStateCallback)
GB_HOOK(0x140408b20, gt::world::ReadVariantPayload)
GB_HOOK(0x140408c10, gt::world::MakeVariantList)
GB_HOOK(0x140408f40, gt::world::ClothingTileCreateStep)
GB_HOOK(0x14040b610, gt::world::SeedAuditFail)
GB_HOOK(0x14040b660, gt::world::CountItem1210)
GB_HOOK(0x14040b6e0, gt::world::CountItem2)
GB_HOOK(0x14040b760, gt::world::ClickAt)
GB_HOOK(0x14040b7b0, gt::world::SeedStageFail)
GB_HOOK(0x1404096f0, gt::world::ClothingTrampolineStep)
GB_HOOK(0x14040a300, gt::world::ClothingDamageStep)
GB_HOOK(0x14040ab60, gt::world::ClothingWallHangStep)
GB_HOOK(0x14040b8c0, gt::world::SeedGhostStep)
