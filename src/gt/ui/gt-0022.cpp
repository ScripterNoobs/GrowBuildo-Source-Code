// Batch gt-0022 (work/batches.json index 21): gt-app functions at
// 0x14006e2c0..0x1400785f9.  Input routing of the large application object
// (key-down handler, wheel zoom, navigation / GrowID / main-menu / wheel
// verification fixtures of the test harness), a few global destructors and
// inlined libstdc++ / boost helpers (std::string construction and concat,
// std::function move-assign, vector<string>::push_back, shared_ptr /
// intrusive_ptr reference counting, __to_chars_10_impl).
//
// Translated from out/base.exe disassembly (objdump -M intel) with the
// ida-full Hex-Rays output as a hint.  The owner object is not identified, all
// fields are reached through GB_FIELD with the observed offsets:
//   +0x1cc / +0x1d4  u32 tick (alternate tick when sub_1405bf190 != 0)
//   +0xe08  i32 screen state, +0xe10 u8, +0x220d u8, +0x9b8 touch slots
//   +0x3ca0 float camera zoom, +0xca10.. fixture counters
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <new>
#include <string>
#include <utility>
#include <xmmintrin.h>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime / CRT
void* sub_140af2030(std::uint64_t size);                                     // operator new
void sub_140af1ff0(void* p, std::uint64_t size);                             // operator delete(void*, size_t)
void* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);   // string::_M_create
void sub_140acf650(void* str);                                               // string::_M_dispose
void sub_140ad2440(void* dst, const void* src);                              // string::_M_assign
void sub_140ad2260(void* str, std::uint64_t n);                              // string::reserve
void* sub_140ad2390(void* str, const char* p, std::uint64_t n);              // string::_M_append
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t n1, const char* p, std::uint64_t n2);  // _M_replace
[[noreturn]] void sub_140b99a30(const char* what);                           // __throw_length_error
[[noreturn]] void sub_140b99940(const char* what);                           // __throw_logic_error
[[noreturn]] void sub_140b99cb0();                                           // __throw_bad_function_call
std::uint64_t sub_140a3ac60(const void* str, const char* s, std::uint64_t pos, std::uint64_t n);  // string::find
char* getenv(const char*);

// original code
void sub_140071430(void* g, float amount, float x, float y);
void sub_140071a60(void* g, float amount);
void sub_140075d10(void* g, float amount);
void sub_140072850(void* g, int key);
void sub_140075c40(void* str, const char* s, void* alloc);
std::uint32_t sub_140076850(const void* str, const char* s);  // al = equal
void sub_14008d190(void* sig, void* list);
void sub_140622750(void* variant);
void sub_140088ca0(void* sig, void* variant);
bool sub_140545fb0(void* g);
bool sub_140546210(void* g);
bool sub_1402ad230(void* p);
void sub_1405fac10(void* out, void* p);
void sub_1405faaa0(void* out, void* p);
void sub_1401d94c0(void* p, float amount, int flag);
void sub_14006b440(void* g);
void sub_1405c0470(void* p);
void sub_14006d8d0(void* g);
void sub_1405c0d60(const char* fmt, ...);
void sub_140305160(const char* fmt, ...);
void sub_140297e00(void* p);
void sub_1405e9bd0(void* p, void* str);
void sub_1405fab70(void* p, void* v);
void* sub_1405cfad0(void* map, void* key);
void sub_140627f00(void* var, void* v);
void* sub_1402e5470(void* p, const char* name);
void sub_1402ec640(void* p);
void* sub_1405e9310(void* entity, void* name);
void sub_14009cee0(void* out, void* set, int* key);
std::uint32_t sub_140857740(int key);
void sub_14032a580(void* p, std::uint32_t code, std::uint32_t down, std::uint32_t zero);
bool sub_1402fbb70(void* p, int key);
bool sub_1402f7930(void* p);
void sub_1402fa1e0(void* p);
void sub_14006de40(void* g, void* str);
void sub_14006b9c0(void* g);
void sub_140062020(void* g, int key, int flag);
bool sub_140061dd0(void* g);
void sub_14018e7f0(void* p, int key);
void sub_14015a1d0(void* p, int key);
void sub_140105c90(void* p);
void sub_1400fb620(void* p);
void sub_140357130(void* p);
void sub_14011ebc0(void* p);
void sub_14006b5c0(void* g, int dir);
void sub_14011f4e0(void* p, int key);
void sub_1403597c0(void* p, int key);
void sub_1403551f0(void* p, float v);
void sub_14010fc90(void* p, int key);
void sub_1400fb4a0(void* p, int key);
void sub_1400f8760(void* p, float v);
void sub_140061bf0(void* g);
void sub_14006ca50(void* g);
void sub_1402b5330(void* p, int key);
bool sub_1403c17f0(void* p, int key);
void sub_140398a50(void* p);
int sub_1405bf190(void* g);
void sub_14011d390(void* p, int v);
void sub_14005f470(void* g, int v);
void sub_1401060d0(void* p, int a, int b);
void sub_1400f9450(void* p);
void sub_140110400(void* out_str, void* p);
void sub_1401044c0(void* p, void* str);
bool sub_1400041d0(void* g);
std::uint32_t sub_1400eeb70();
void sub_1400ef860(void* out, void* p, int idx);
void sub_140061ac0(void* g, float x, float y);
void sub_1400ed0b0(void* g, float x, float y);
float sub_1400ef930(void* p, int idx);
void sub_1400ed070(float x, float y, int flag);
void sub_1405d3270(int phase, float x, float y, int flags);
bool sub_1400efa60(void* p);
bool sub_1400efb90(void* p);
bool sub_1400efa20(void* p);
bool sub_140621c50();
bool sub_14010cf70(void* p);
void sub_140026e50(void* g);
void sub_1402ae1e0(void* out_str, void* p, void* key);
bool sub_1402adcd0(void* p, void* key);
void sub_1402ae580(void* p);
void sub_1402ade20(void* out, void* p, void* key);
void sub_14006cb90(void* capture, void* pos);
void sub_14028aa20(void* out, void* p, void* key);
void sub_14006b830(void* g, void* str);
float sub_140153450(void* p);
void sub_140153570(void* out, void* p);
void sub_1401531a0(void* p);
float sub_140153710();
float sub_1401536d0(void* p);
void sub_1402fa4f0(void* p);
void sub_1402fc220(void* p, int v);
void sub_140151f20(void* out, void* p);
void sub_1400883a0(void* str, const char* p, std::uint64_t n);
void sub_1407d1f70(void* fns);
void sub_140b6d4e0(void* fns);
void sub_140b6df20(void* p);
void sub_14008a470(void* vec, const void* str);
void sub_1400b61f0(void* node);
void sub_140005120(void* record);
void sub_14012d5c0(void* p, void* record, int flag);
int sub_140af2500(void* guard);   // __cxa_guard_acquire
void sub_140af2630(void* guard);  // __cxa_guard_release
int sub_140001460(void (*fn)());  // atexit
void sub_1400754e0();
void sub_140075590();
void sub_14009c180(void* vec, std::uint64_t n);
std::uint32_t sub_140157e70(void* p, int a, int b, int c, std::uint32_t f5, std::uint32_t f6, std::uint32_t a7,
                            std::uint32_t a8, std::uint32_t a9);
void sub_1402d4f40(void* p, void* roles, void* labels, int n, std::uint64_t zero);
void sub_1402da300(void* out_str, void* p);
void sub_1405f30f0(void* entity, void* str);
void sub_1402da470(void* p);
void sub_1402fc130(void* p);
void sub_1402d2350(void* p);
void sub_140328170(void* p);
void sub_140102c90(void* p, float v);
void sub_1405fa930(void* out, void* p);
void sub_140328ec0(void* p, float v);
std::uint64_t sub_1403220d0(int key, std::uint32_t mod);
void sub_140329750(void* p, std::uint64_t keycode);
std::uint64_t sub_140322430(void* p, std::uint32_t code, std::uint32_t mods);
void sub_14006bf80(void* g, int action, int key);
bool sub_14006c590(void* g);
}

namespace gt::ui {
namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;

#define F(T, off) GB_FIELD(T, g, off)

// std::__cxx11::string layout.
struct RawString {
    char* ptr;
    u64 len;
    union {
        u64 cap;
        char buf[16];
    };
};
static_assert(sizeof(RawString) == 0x20);

// Local std::string whose landing pad disposes it once it is constructed.
struct TmpStr {
    alignas(16) RawString s;
    bool live = false;
    TmpStr() = default;
    TmpStr(const TmpStr&) = delete;
    ~TmpStr() {
        if (live) sub_140acf650(&s);
    }
    void make(const char* text) {
        u8 alloc;
        sub_140075c40(&s, text, &alloc);
        live = true;
    }
    void dispose() {
        live = false;
        sub_140acf650(&s);
    }
};

// Proton Variant (0x48 bytes): type, 24 data bytes (value at +0x10),
// std::string, onChanged signal pointer.
struct VariantRaw {
    std::int32_t type;
    u8 unknown_4[4];
    u8 data[24];
    RawString str;
    void* sig;
};
static_assert(sizeof(VariantRaw) == 0x48);
static_assert(offsetof(VariantRaw, str) == 0x20);
static_assert(offsetof(VariantRaw, sig) == 0x40);

void InitEmptyString(RawString& s) {
    s.ptr = s.buf;
    s.buf[0] = 0;
    s.len = 0;
}

// Proton Variant::operator= as inlined: type, 24 data bytes, string assign,
// then the onChanged signal.
void AssignVariant(VariantRaw* dst, const VariantRaw* src) {
    dst->type = src->type;
    std::memcpy(dst->data, src->data, 24);
    sub_140ad2440(&dst->str, &src->str);
    char* sig = static_cast<char*>(dst->sig);
    if (sig != nullptr) sub_140088ca0(GB_FIELD(void*, sig, 8), dst);
}

// libstdc++ std::function storage: _Any_data, _M_manager, _M_invoker.
using FnMgr = void (*)(void* dst, const void* src, int op);
using InvokeBool = void (*)(void* functor, u8* arg);
using InvokeVoid = void (*)(void* functor);
using InvokeInt = std::int32_t (*)(void* functor);
struct FnRaw {
    alignas(16) u64 data[2];
    FnMgr mgr;
    void* inv;
};
static_assert(sizeof(FnRaw) == 0x20);

// Hidden-ptr results of the original helpers (vec2 / rect-like outputs).
struct alignas(16) OutBuf {
    float f[8];
};

// std::map<int, ...> lookup as inlined (lower_bound + !(key < found)).
// Node: left +0x10, right +0x18, key +0x20.
char* MapFindInt(char* header, char* root, int key) {
    char* y = header;
    char* n = root;
    while (n != nullptr) {
        char* left = GB_FIELD(char*, n, 0x10);
        char* right = GB_FIELD(char*, n, 0x18);
        if (key > GB_FIELD(std::int32_t, n, 0x20)) {
            n = right;
        } else {
            y = n;
            n = left;
        }
    }
    if (y != header && key >= GB_FIELD(std::int32_t, y, 0x20)) return y;
    return nullptr;
}

// std::string == const char* through the original (tests al like callers do).
bool StrEq(const void* str, const char* text) { return static_cast<u8>(sub_140076850(str, text)) != 0; }
bool StrEq(const void* str, u64 va) { return StrEq(str, GB_GP(const char, va)); }

}  // namespace

// ---------------------------------------------------------------------------
// 0x140071430: wheel-zoom event.  Sends VariantList(46.0f, vec2(x,y), 0u,
// -, vec2(amount,0)) through the signal at +0x10 and, while the world screen
// (6) is idle, applies amount*0.1*scale as camera zoom (sub_1401d94c0).
void WheelZoom(char* g, float amount, float x, float y) {
    VariantRaw t30, t80, td0;
    VariantRaw list[8];

    InitEmptyString(td0.str);
    td0.sig = nullptr;
    td0.type = 1;
    GB_FIELD(std::uint32_t, &td0, 0x10) = 0x42380000u;  // 46.0f
    InitEmptyString(t80.str);
    t80.sig = nullptr;
    t80.type = 3;
    GB_FIELD(float, &t80, 0x10) = x;
    GB_FIELD(float, &t80, 0x14) = y;
    InitEmptyString(t30.str);
    t30.sig = nullptr;
    t30.type = 5;
    GB_FIELD(std::uint32_t, &t30, 0x10) = 0;
    for (int j = 0; j < 8; ++j) {
        InitEmptyString(list[j].str);
        list[j].sig = nullptr;
        if (j != 0) list[j].type = 0;
    }

    struct TempsGuard {
        VariantRaw* a;
        VariantRaw* b;
        VariantRaw* c;
        bool armed = true;
        ~TempsGuard() {
            if (armed) {
                sub_140622750(c);
                sub_140622750(b);
                sub_140622750(a);
            }
        }
    } tg{&td0, &t80, &t30};
    struct ListGuard {
        VariantRaw* l;
        ~ListGuard() {
            for (int j = 7; j >= 0; --j) sub_140622750(&l[j]);
        }
    } lg{list};

    list[0].type = 1;
    AssignVariant(&list[0], &td0);
    AssignVariant(&list[1], &t80);
    AssignVariant(&list[2], &t30);
    tg.armed = false;
    sub_140622750(&t30);
    sub_140622750(&t80);
    sub_140622750(&td0);

    list[4].type = 3;
    GB_FIELD(float, &list[4], 0x10) = amount;
    GB_FIELD(float, &list[4], 0x14) = 0.0f;
    if (list[4].sig != nullptr) sub_140088ca0(GB_FIELD(void*, list[4].sig, 8), &list[4]);

    sub_14008d190(F(void*, 0x10), list);

    if (F(std::int32_t, 0xe08) != 6) return;
    if (F(u8, 0xedbc) != 0) {
        if (sub_140545fb0(g)) return;
        if (F(std::int32_t, 0xe08) != 6) return;
    }
    if (sub_1402ad230(g + 0xbb38)) return;
    void** p = F(void**, 0xbab8);
    if (p != nullptr && *p != nullptr) return;
    if (F(void*, 0xd648) != nullptr) return;
    if (F(void*, 0xb6e8) != nullptr) return;
    if (F(void*, 0xb980) != nullptr) return;
    char* d = F(char*, 0xba28);
    if (d != nullptr && GB_FIELD(u8, d, 0x1b9) != 0) return;
    if (F(void*, 0xba30) != nullptr) return;
    OutBuf out;
    sub_1405fac10(&out, F(void*, 0x3c28));
    float z = GB_G(float, 0x140bbc724) * out.f[0];  // 0.1f
    if (0.0f > amount) z = -z;
    sub_1401d94c0(g + 0x2220, z, 1);
}

// 0x140071a60: wheel zoom at the position of touch slot 0.
void WheelZoomAtCursor(char* g, float amount) {
    char* t = F(char*, 0x9b8);
    float y = GB_FIELD(float, t, 8);
    float x = GB_FIELD(float, t, 4);
    sub_140071430(g, amount, x, y);
}

// ---------------------------------------------------------------------------
// 0x140072850: key-down dispatch by screen state (+0xe08).
void HandleKeyDownState(char* g, int key) {
    int keyv = key;
    if (F(u8, 0x112e0) != 0 || F(u8, 0x112e1) != 0) return;
    {
        void** p = F(void**, 0xbd30);
        if (p != nullptr && *p != nullptr && F(u8, 0xbd70) == 0) {
            sub_1402b5330(g + 0xbb38, key);
            return;
        }
    }
    if (F(u8, 0xbaa0) != 0 && sub_1402ad230(g + 0xbb38)) return;
    if (F(void*, 0xb6e8) != nullptr && F(u8, 0xb901) != 0) {
        char* c = F(char*, 0xba28);
        if (c != nullptr) {
            if (sub_1403c17f0(c, key)) return;
            if (key != 27 || F(void*, 0xb6e8) == nullptr) return;
        } else if (key != 27) {
            return;
        }
        if (F(u8, 0xb938) != 0) return;
        if (F(void*, 0xb980) != nullptr) return;
        char* a = F(char*, 0xba28);
        if (a != nullptr && GB_FIELD(u8, a, 0x1b9) != 0) return;
        if (F(void*, 0xba30) != nullptr) return;
        void** p = F(void**, 0xbab8);
        if (p != nullptr && *p != nullptr) return;
        if (F(void*, 0xd648) != nullptr) return;
        sub_140398a50(g + 0xb578);
        return;
    }

    std::int32_t e = F(std::int32_t, 0xe08);
    if (e == 6) {
        if (sub_140061dd0(g)) {
            sub_140062020(g, keyv, 1);
            return;
        }
        if (sub_140546210(g)) {
            void** p = F(void**, 0xbab8);
            if (p == nullptr || *p == nullptr) {
                if (F(void*, 0xd648) == nullptr) {
                    if (F(void*, 0xb6e8) != nullptr) {
                        if (F(void*, 0x113c0) == nullptr) return;
                    } else {
                        bool blocked = F(void*, 0xb980) != nullptr;
                        if (!blocked) {
                            char* a = F(char*, 0xba28);
                            if ((a != nullptr && GB_FIELD(u8, a, 0x1b9) != 0) || F(void*, 0xba30) != nullptr)
                                blocked = true;
                        }
                        if (!blocked) {
                            sub_140062020(g, keyv, 1);
                            return;
                        }
                        // 0x140072f41
                        if (F(void*, 0x113c0) == nullptr) goto check_b980;
                    }
                    goto tree;
                }
            }
        }
        // 0x140072b1e
        if (F(void*, 0x113c0) == nullptr) goto check_b6e8;
    tree:
        if (MapFindInt(g + 0x113b8, F(char*, 0x113c0), keyv) != nullptr) return;
    check_b6e8:
        if (F(void*, 0xb6e8) != nullptr) return;
    check_b980:
        if (F(void*, 0xb980) != nullptr) return;
        {
            char* a = F(char*, 0xba28);
            if (a != nullptr && GB_FIELD(u8, a, 0x1b9) != 0) return;
        }
        if (F(void*, 0xba30) != nullptr) return;
        if (keyv == 27) {
            if (sub_1402f7930(g + 0xc778)) {
                sub_1402fa1e0(g + 0xc778);
            } else {
                void** p = F(void**, 0xbab8);
                if (p != nullptr && *p != nullptr) {
                    TmpStr s;
                    s.make(GB_GP(const char, 0x140bbb976));  // "Back"
                    sub_14006de40(g, &s.s);
                    s.dispose();
                } else {
                    sub_14006b9c0(g);
                }
            }
            return;
        }
        {
            void** p = F(void**, 0xbab8);
            if (p != nullptr && *p != nullptr) return;
        }
        if (sub_1402fbb70(g + 0xc778, keyv)) return;
        alignas(16) u8 res[16];
        sub_14009cee0(res, g + 0xcaf8, &keyv);
        if (res[8] == 0) return;
        void* r10 = F(void*, 0x3d60);
        if (r10 == nullptr) return;
        std::uint32_t code = sub_140857740(keyv);
        sub_14032a580(r10, code, 1, 0);
        return;
    }
    if (e == 5) {
        sub_14018e7f0(g + 0x11020, key);
        return;
    }
    if (e == 4) {
        if (key == 27) sub_14015a1d0(g + 0xdc00, key);
        return;
    }
    if (key == 0x4000003b) {
        if (e == 1) {
            sub_140105c90(g + 0xd4e0);
            e = F(std::int32_t, 0xe08);
        }
        if (e == 2) {
            sub_1400fb620(g + 0xd318);
            e = F(std::int32_t, 0xe08);
        }
        if (e == 9) {
            sub_140357130(g + 0xd3c0);
            e = F(std::int32_t, 0xe08);
        }
        if (e == 3) sub_14011ebc0(g + 0xdaf8);
        F(std::int32_t, 0xe08) = 7;
        sub_14006b5c0(g, 0);
        return;
    }
    if (e == 3) {
        sub_14011f4e0(g + 0xdaf8, key);
        return;
    }
    if (e == 9) {
        char* p = g + 0xd3c0;
        if (key == 27) {
            sub_1403597c0(p, key);
        } else if (key == 0x4000004a) {
            sub_1403551f0(p, 0.0f);
        } else if (key == 0x4000004d) {
            sub_1403551f0(p, GB_G(float, 0x140bbc6b4));  // 1.0f
        }
        return;
    }
    if (e == 1) {
        sub_14010fc90(g + 0xd4e0, key);
        return;
    }
    if (e == 2) {
        switch (key) {
        case 27:
            sub_1400fb4a0(g + 0xd318, key);
            break;
        case 0x40000051:
        case 0x4000004e:
            sub_140071a60(g, GB_G(float, 0x140bbc744));  // -120.0f
            break;
        case 0x40000052:
        case 0x4000004b:
            sub_140071a60(g, GB_G(float, 0x140bbc748));  // 120.0f
            break;
        case 0x4000004a:
            sub_1400f8760(g + 0xd318, 0.0f);
            break;
        case 0x4000004d:
            sub_1400f8760(g + 0xd318, GB_G(float, 0x140bbc6b4));  // 1.0f
            break;
        default:
            break;
        }
        return;
    }
    if (key == 27) {
        if (e == 0) {
            sub_140061bf0(g);
            return;
        }
        sub_14006ca50(g);
        return;
    }
    if (e == 7) {
        if (key == 0x4000004f) {
            sub_14006b5c0(g, 1);
        } else if (key == 0x40000050) {
            sub_14006b5c0(g, -1);
        }
        return;
    }
    if (e == 0) return;
    if (key != 13) return;
    sub_14006ca50(g);
}

// ---------------------------------------------------------------------------
// 0x140073000: native navigation-input fixture (counter +0xca10, last tick
// +0xca14).  Returns 0 = keep running, 1 = PASS, -1 = FAIL.
int NavigationInputFixture(char* g) {
    const char* const fmt = GB_GP(const char, 0x140bbb9cd);  // "Navigation input: %s"
    u32 tick = sub_1405bf190(g) != 0 ? F(u32, 0x1d4) : F(u32, 0x1cc);
    u32 st = F(u32, 0xca10);
    u32 dt = tick - F(u32, 0xca14);
    auto fail = [&](u64 va) {
        sub_1405c0d60(fmt, GB_GP(const char, va));
        return -1;
    };
    auto advance = [&]() {
        F(u32, 0xca10) += 1;
        F(u32, 0xca14) = tick;
    };
    auto escape = [&]() {
        sub_140072850(g, 27);
        advance();
        return 0;
    };
    switch (st) {
    case 0:
        if (tick <= 0x4af) return 0;
        sub_140072850(g, 0x40000051);
        sub_140072850(g, 0x40000052);
        sub_140072850(g, 13);
        advance();
        return 0;
    case 1:
        if (dt <= 0x27) return 0;
        if (F(std::int32_t, 0xe08) != 0 || F(u8, 0xe10) != 0)
            return fail(0x140bbb9a0);  // "Main Enter/arrows must not activate a button"
        F(std::int32_t, 0xe08) = 3;
        sub_14011d390(g + 0xdaf8, 1);
        advance();
        return 0;
    case 2:
    case 4:
    case 7:
        if (dt <= 0x4f) return 0;
        return escape();
    case 3:
        if (dt <= 0x27) return 0;
        if (F(std::int32_t, 0xe08) != 0) return fail(0x140bbb9e2);  // "Online opening Escape"
        sub_14005f470(g, 0);
        advance();
        return 0;
    case 5:
        if (dt <= 0x27) return 0;
        if (F(std::int32_t, 0xe08) == 3) return escape();
        return fail(0x140bbb9f8);  // "Connect opening Escape"
    case 6:
        if (dt <= 0x257) return 0;
        if (F(std::int32_t, 0xe08) != 0) return fail(0x140bbba10);  // "Online return from canceled connection"
        F(std::int32_t, 0xe08) = 1;
        sub_1401060d0(g + 0xd4e0, 0, 1);
        sub_1400f9450(g + 0xd4e0);
        advance();
        return 0;
    case 8: {
        if (dt <= 0x4f) return 0;
        u64 pos;
        {
            TmpStr s;
            sub_140110400(&s.s, g + 0xd4e0);
            s.live = true;
            pos = sub_140a3ac60(&s.s, GB_GP(const char, 0x140bbba37), 0, 15);  // "\"personal\":true"
            s.dispose();
        }
        if (pos != ~u64{0}) {
            advance();
            return 0;
        }
        return fail(0x140bbba48);  // "Personal Escape bypassed delayed focus"
    }
    case 9:
        if (dt <= 0x1f3) return 0;
        return escape();
    case 10: {
        if (dt <= 0x13) return 0;
        u64 pos;
        {
            TmpStr s;
            sub_140110400(&s.s, g + 0xd4e0);
            s.live = true;
            pos = sub_140a3ac60(&s.s, GB_GP(const char, 0x140bbba6f), 0, 16);  // "\"personal\":false"
            s.dispose();
        }
        if (pos != ~u64{0}) return escape();
        return fail(0x140bbba80);  // "Personal Escape did not Cancel"
    }
    case 11:
        if (dt <= 0x27) return 0;
        if (F(std::int32_t, 0xe08) == 1) {
            F(u32, 0xca14) = tick;
            F(u32, 0xca10) = 12;
            return 0;
        }
        return fail(0x140bbbaa0);  // "Escape bypassed Options100ms button restoration"
    case 12:
        if (dt <= 0x77) return 0;
        return escape();
    case 13:
        if (dt <= 0x257) return 0;
        if (F(std::int32_t, 0xe08) != 0 || GB_G(u64, 0x140ded888) != 0 || F(u8, 0xe10) != 0)
            return fail(0x140bbbad0);  // "navigation/focus cleanup"
        F(std::int32_t, 0xe08) = 1;
        sub_1401060d0(g + 0xd4e0, 0, 1);
        advance();
        return 0;
    case 14: {
        if (dt <= 0x257) return 0;
        {
            TmpStr s;
            s.make(GB_GP(const char, 0x140bbbae9));  // "support"
            sub_1401044c0(g + 0xd4e0, &s.s);
            s.dispose();
        }
        if (sub_1400041d0(g)) {
            advance();
            return 0;
        }
        return fail(0x140bbbaf1);  // "Options URL fixture"
    }
    case 15:
        if (dt <= 0x27) return 0;
        return escape();
    case 16: {
        if (dt <= 0xc7) return 0;
        void* p = F(void*, 0xd648);
        if (F(std::int32_t, 0xe08) != 0 || p == nullptr || F(void*, 0xd650) == nullptr || F(u8, 0xda5c) == 0)
            return fail(0x140bbbb08);  // "Options Back must depart with its popup"
        OutBuf v40, v38, v30;
        sub_1405faaa0(&v40, p);
        if (0.0f == v40.f[0]) return fail(0x140bbbb08);
        sub_1405faaa0(&v38, F(void*, 0xd650));
        sub_1405faaa0(&v30, F(void*, 0xd648));
        if (!(v30.f[0] == v38.f[0]) || !(v30.f[1] == v38.f[1])) return fail(0x140bbbb08);
        advance();
        return 0;
    }
    case 17:
        if (dt <= 0x18f) return 0;
        if (F(void*, 0xd648) != nullptr || sub_1400041d0(g) || F(u8, 0xe10) != 0)
            return fail(0x140bbbbc4);  // "Options popup/page500 cleanup"
        sub_140305160(GB_GP(const char, 0x140bbbb30));  // "Navigation input: ... PASS"
        return 1;
    default:
        return 0;
    }
}

// ---------------------------------------------------------------------------
// 0x1400736b0: main-menu button input fixture (step +0x113fc, last tick
// +0x11400, button count +0xf00).  Returns 0 / 1 = PASS / -1 = FAIL.
int MainInputFixture(char* g) {
    const char* const fmt = GB_GP(const char, 0x140bbbc60);  // "Main input verification failed: %s"
    auto fail = [&](u64 va) {
        sub_1405c0d60(fmt, GB_GP(const char, va));
        return -1;
    };
    char* const buttons = g + 0xe90;
    const std::int32_t n = F(std::int32_t, 0xf00);
    const std::int32_t base = static_cast<std::int32_t>(static_cast<u32>(n) * 6u);
    const std::int32_t end = static_cast<std::int32_t>(static_cast<u32>(base) + 6u);
    const int alt = sub_1405bf190(g);
    std::int32_t s = F(std::int32_t, 0x113fc);
    const u32 tick = alt != 0 ? F(u32, 0x1d4) : F(u32, 0x1cc);
    OutBuf out;

    if (s == 0) {
        if (sub_1400eeb70() - F(u32, 0x2200) <= 0x707) return s;
        s = F(std::int32_t, 0x113fc);
        if (s != 0) goto have_step;
        if (end == 0) goto quit_check;
        F(u32, 0x11400) = tick;
        if (base > 0) goto gesture;
        if (n == 0) goto press_about;
        goto after_about;
    }
have_step:
    if (end == s) {
        if (base + 2 == end) goto about_release;
        if (end != base + 4) goto quit_check;
        goto back_check;
    }
    if (tick - F(u32, 0x11400) <= 0x4f) return 0;
    F(u32, 0x11400) = tick;
    if (base > s) goto gesture;
    if (base == s) goto press_about;
    if (base + 1 == s) {
        if (F(std::int32_t, 0xe08) == 0 && F(u8, 0x220d) == 0) {
            sub_1400ef860(&out, buttons, 2);
            sub_1400ed0b0(g, out.f[0], out.f[1]);
            goto next;
        }
        return fail(0x140bbbd28);  // "About activated before release"
    }
after_about:
    if (base + 2 == s) goto about_release;
    if (base + 3 == s) {
        sub_140072850(g, 27);
        goto next;
    }
    if (base + 4 == s) goto back_check;
    if (base + 5 == s) {
        if (F(u8, 0xe10) != 0 || F(u8, 0x220d) != 0) return fail(0x140bbbe20);  // "Quit activated on press ..."
        float v = sub_1400ef930(buttons, 3);
        if (std::fabs(v - GB_G(float, 0x140bbc6c0)) > GB_G(float, 0x140bbc74c)) return fail(0x140bbbe20);
        sub_1400ef860(&out, buttons, 3);
        sub_1400ed0b0(g, out.f[0], out.f[1]);
        goto next;
    }
quit_check:
    if (F(u8, 0xe10) == 0) {
        if (tick - F(u32, 0x11400) > 0x28) return fail(0x140bbbec0);  // "Quit waited for its exit animation"
        return 0;
    }
    if (F(u8, 0x220d) == 0 || sub_1400efa20(buttons)) return fail(0x140bbbec0);
    sub_140305160(GB_GP(const char, 0x140bbbe58));  // "All four Main buttons: ... PASS"
    return 1;

press_about:
    sub_1400ef860(&out, buttons, 2);
    sub_140061ac0(g, out.f[0], out.f[1]);
    goto next;

gesture: {
    const std::int32_t q = s / 6;
    sub_1400ef860(&out, buttons, q);
    if (F(std::int32_t, 0xe08) != 0 || F(u8, 0x220d) != 0 || F(u8, 0xe10) != 0)
        return fail(0x140bbbc30);  // "a cancelled gesture activated a menu button"
    const u32 r = static_cast<u32>(s) - static_cast<u32>(q) * 6u;
    const float off = GB_G(float, 0x140bbc750);  // -10000.0f
    switch (r) {
    case 0: {
        const float x = out.f[0];
        const float y = out.f[1];
        sub_1405d3270(3, x, y, 0);
        float v = sub_1400ef930(buttons, q);
        if (std::fabs(v - GB_G(float, 0x140bbc6b4)) > GB_G(float, 0x140bbc74c))
            return fail(0x140bbbc83);  // "idle movement dimmed a label"
        sub_140061ac0(g, x, y);
        goto next;
    }
    case 1: {
        float v = sub_1400ef930(buttons, q);
        if (std::fabs(v - GB_G(float, 0x140bbc6c0)) > GB_G(float, 0x140bbc74c))
            return fail(0x140bbbca0);  // "held label is not half alpha"
        sub_1400ed070(off, off, 0);
        goto next;
    }
    case 2: {
        float v = sub_1400ef930(buttons, q);
        if (std::fabs(v - GB_G(float, 0x140bbc6b4)) > GB_G(float, 0x140bbc74c))
            return fail(0x140bbbcc0);  // "dragging out did not restore label alpha"
        sub_1400ed0b0(g, off, off);
        goto next;
    }
    case 3:
        sub_140061ac0(g, off, off);
        goto next;
    case 4:
        sub_1400ed070(out.f[0], out.f[1], 0);
        goto next;
    default: {
        float v = sub_1400ef930(buttons, q);
        if (std::fabs(v - GB_G(float, 0x140bbc6c0)) > GB_G(float, 0x140bbc74c))
            return fail(0x140bbbcf0);  // "release-style drag-in feedback differs from enum 0"
        sub_14006b440(g);
        goto next;
    }
    }
}

about_release:
    if (F(std::int32_t, 0xe08) != 2) return fail(0x140bbbd48);  // "About did not activate after release"
    if (F(u8, 0x220d) == 0) return 0;
    if (sub_1400eeb70() - F(u32, 0x2204) > 0x1f3) goto next;
    return 0;

back_check: {
    const std::int32_t e = F(std::int32_t, 0xe08);
    if (e != 0) return fail(0x140bbbd6d);  // "Back did not rebuild Main"
    if (sub_1400eeb70() - F(u32, 0x2200) <= 0x707) return e;
    if (!sub_1400efa60(buttons)) return -1;
    if (!sub_1400efb90(buttons)) return -1;
    if (sub_140621c50()) {
        sub_1400ef860(&out, buttons, 3);
        sub_140061ac0(g, out.f[0], out.f[1]);
        goto next;
    }
    sub_1401060d0(g + 0xd4e0, 0, 1);
    const bool ok = sub_14010cf70(g + 0xd4e0);
    sub_140105c90(g + 0xd4e0);
    if (!ok) return fail(0x140bbbd88);  // "mobile Options visibility/layout"
    sub_140305160(GB_GP(const char, 0x140bbbdb0));  // "Mobile Main input: PASS (...)"
    return 1;
}

next:
    F(std::int32_t, 0x113fc) += 1;
    return 0;
}

// 0x140073cd0: GT_VERIFY_CLOTHING_RECONNECT: remember the world for the
// reconnect check, otherwise latch the tick and send Escape.
void ClothingReconnectOrEscape(char* g) {
    char* env = getenv(GB_GP(const char, 0x140bbbef8));  // "GT_VERIFY_CLOTHING_RECONNECT"
    u32 tick = F(u32, 0x1cc);
    if (env != nullptr && F(u32, 0xa54) == 0) {
        F(u32, 0xa58) = tick;
        F(u32, 0xa54) = 1;
        sub_140ad2440(g + 0xa60, g + 0xec78);
        F(u32, 0xa80) = F(u32, 0xedb8);
        F(u32, 0xa5c) = F(u32, 0xf150);
        return;
    }
    F(u32, 0xca04) = tick;
    F(u8, 0xca01) = 1;
    sub_140072850(g, 27);
}

// 0x140073d80 / 0x140073d90: key-down helpers (Space / Escape).
void SendSpaceKey(char* g) { sub_140072850(g, 0x20); }
void SendEscapeKey(char* g) { sub_140072850(g, 0x1b); }

// ---------------------------------------------------------------------------
// 0x140073da0: native GrowID dialog fixture (step +0xca1c, last tick
// +0xca20, dialog generation +0xca24).  Returns 0 / 1 = PASS / -1 = FAIL.
int GrowIdFixture(char* g) {
    u32 tick = F(u32, 0x1cc);
    struct Capture {
        char* g;
        u32* tick;
    } cap{g, &tick};
    const char* const fmt = GB_GP(const char, 0x140bbbf40);  // "Native GrowID verification: %s"
    char* const dlg = g + 0xbb38;
    char* const menu = g + 0xbaa8;
    auto fail = [&](u64 va) {
        sub_1405c0d60(fmt, GB_GP(const char, va));
        return -1;
    };
    auto advance = [&]() {
        F(u32, 0xca1c) += 1;
        F(u32, 0xca20) = tick;
    };
    auto escape = [&]() {
        sub_140072850(g, 27);
        advance();
        return 0;
    };
    auto dialogOpen = [&]() {
        void** p = F(void**, 0xbd30);
        return p != nullptr && *p != nullptr && F(u8, 0xbd70) == 0;
    };
    const u32 st = F(u32, 0xca1c);
    switch (st) {
    case 0:
        if (F(std::int32_t, 0xe08) == 5 && tick > 0x897) {
            sub_14018e7f0(g + 0x11020, 13);
            F(u32, 0xca1c) += 1;
        }
        return 0;
    case 1: {
        char* root = F(char*, 0xed80);
        if (root == nullptr) return 0;
        char* y = MapFindInt(g + 0xed78, root, F(std::int32_t, 0xedb8));
        if (y == nullptr) return 0;
        if (F(std::int32_t, 0xe08) != 6) return 0;
        if (GB_FIELD(u8, y, 0x2f1) == 0) return 0;
        return escape();
    }
    case 2:
    case 5: {
        if (tick - F(u32, 0xca20) <= 0x257) return 0;
        TmpStr s;
        s.make(GB_GP(const char, 0x140bbae70));  // "growID"
        OutBuf o;
        sub_14028aa20(&o, menu, &s.s);
        sub_140061ac0(g, o.f[0], o.f[1]);
        F(u8, 0x11448) = 0;
        sub_1405d3270(1, o.f[0], o.f[1], 0);
        advance();
        s.dispose();
        return 0;
    }
    case 3:
        if (!dialogOpen()) return 0;
        if (tick - F(u32, 0xca20) <= 0x4af) return 0;
        if (!StrEq(g + 0xbf28, GB_GP(const char, 0x140bbbf15)))  // "growid_apply"
            return fail(0x140bbbf22);  // "original registration script"
        F(u32, 0xca24) = F(u32, 0xbfb4);
        sub_140072850(g, 27);
        if (!(dialogOpen() && GB_G(u64, 0x140ded888) == 0))
            return fail(0x140bbbf60);  // "first Escape must dismiss focused keyboard"
        sub_140072850(g, 27);
        if (dialogOpen()) return fail(0x140bbbf90);  // "second Escape must cancel dialog"
        advance();
        return 0;
    case 4:
        if (tick - F(u32, 0xca20) <= 0x31f) return 0;
        if (!sub_1402ad230(dlg) && F(u8, 0xf160) == 0 && F(u32, 0xca24) == F(u32, 0xbfb4)) return escape();
        return fail(0x140bbbfb8);  // "Cancel submitted/reopened registration"
    case 6: {
        if (!dialogOpen()) return 0;
        if (tick - F(u32, 0xca20) <= 0x4af) return 0;
        const char* fields[8] = {
            GB_G(const char*, 0x140bbc758), GB_GP(const char, 0x140bbbfe5),  // logon, NativeID79
            GB_G(const char*, 0x140bbc760), GB_GP(const char, 0x140bbbff9),  // password, birdtree73
            GB_G(const char*, 0x140bbc768), GB_GP(const char, 0x140bbc014),  // password_verify, wrongtree73
            GB_G(const char*, 0x140bbc770), GB_GP(const char, 0x140bbc026),  // email, native@example.invalid
        };
        for (int i = 0; i < 8; i += 2) {
            bool ok;
            {
                TmpStr k;
                k.make(fields[i]);
                ok = sub_1402adcd0(dlg, &k.s);
                k.dispose();
            }
            if (!ok) return fail(0x140bbc03d);  // "missing input field"
            TmpStr v;
            v.make(fields[i + 1]);
            sub_14006b830(g, &v.s);
            v.dispose();
        }
        F(u32, 0xca24) = F(u32, 0xbfb4);
        sub_1402ae580(F(void*, 0xbd78));
        TmpStr s;
        s.make(GB_GP(const char, 0x140bbc051));  // "button_ok"
        OutBuf o;
        sub_1402ade20(&o, dlg, &s.s);
        const float x = o.f[0];
        const float y = o.f[1];
        sub_140061ac0(g, x, y);
        F(u8, 0x11448) = 0;
        sub_1405d3270(1, x, y, 0);
        advance();
        s.dispose();
        return 0;
    }
    case 7: {
        if (!dialogOpen()) return 0;
        if (F(u32, 0xca24) == F(u32, 0xbfb4)) return 0;
        if (tick - F(u32, 0xca20) <= 0x577) return 0;
        sub_140026e50(g);
        if (F(u8, 0xf160) != 0) return fail(0x140bbc060);  // "error form did not retain values"
        bool bad;
        {
            TmpStr k1, v1;
            k1.make(GB_GP(const char, 0x140bbbfdf));  // "logon"
            sub_1402ae1e0(&v1.s, dlg, &k1.s);
            v1.live = true;
            if (!StrEq(&v1.s, GB_GP(const char, 0x140bbbfe5))) {  // "NativeID79"
                bad = true;
            } else {
                TmpStr k2, v2;
                k2.make(GB_GP(const char, 0x140bbbff0));  // "password"
                sub_1402ae1e0(&v2.s, dlg, &k2.s);
                v2.live = true;
                if (!StrEq(&v2.s, GB_GP(const char, 0x140bbbff9))) {  // "birdtree73"
                    bad = true;
                } else {
                    TmpStr k3, v3;
                    k3.make(GB_GP(const char, 0x140bbc004));  // "password_verify"
                    sub_1402ae1e0(&v3.s, dlg, &k3.s);
                    v3.live = true;
                    if (StrEq(&v3.s, GB_GP(const char, 0x140bbc014))) {  // "wrongtree73"
                        TmpStr k4, v4;
                        k4.make(GB_GP(const char, 0x140bbc020));  // "email"
                        sub_1402ae1e0(&v4.s, dlg, &k4.s);
                        v4.live = true;
                        bad = !StrEq(&v4.s, GB_GP(const char, 0x140bbc026));  // "native@example.invalid"
                    } else {
                        bad = true;
                    }
                }
            }
        }
        if (bad) return fail(0x140bbc060);
        {
            TmpStr s;
            s.make(GB_GP(const char, 0x140bbc004));  // "password_verify"
            sub_1402adcd0(dlg, &s.s);
            s.dispose();
        }
        for (int i = 11; i != 0; --i) sub_140072850(g, 8);
        {
            TmpStr s;
            s.make(GB_GP(const char, 0x140bbbff9));  // "birdtree73"
            sub_14006b830(g, &s.s);
            s.dispose();
        }
        F(u32, 0xca24) = F(u32, 0xbfb4);
        sub_1402ae580(F(void*, 0xbd78));
        TmpStr s;
        s.make(GB_GP(const char, 0x140bbc051));  // "button_ok"
        OutBuf o;
        sub_1402ade20(&o, dlg, &s.s);
        sub_14006cb90(&cap, &o);
        s.dispose();
        return 0;
    }
    case 8: {
        if (!dialogOpen()) return 0;
        if (F(u32, 0xca24) == F(u32, 0xbfb4)) return 0;
        if (F(u8, 0xf160) == 0) return 0;
        if (tick - F(u32, 0xca20) <= 0x577) return 0;
        TmpStr s1;
        s1.make(GB_GP(const char, 0x140bbbfdf));  // "logon"
        OutBuf o1;
        sub_1402ade20(&o1, dlg, &s1.s);
        if (o1.f[0] >= 0.0f) {
            s1.dispose();
            return fail(0x140bbc090);  // "success script must have Continue only"
        }
        TmpStr s2;
        s2.make(GB_GP(const char, 0x140bbc051));  // "button_ok"
        OutBuf o2;
        sub_1402ade20(&o2, dlg, &s2.s);
        if (o2.f[0] >= 0.0f) {
            s2.dispose();
            s1.dispose();
            return fail(0x140bbc090);
        }
        s2.dispose();
        s1.dispose();
        sub_1402ae580(F(void*, 0xbd78));
        s2.make(GB_GP(const char, 0x140bbc081));  // "button_cancel"
        OutBuf o3;
        sub_1402ade20(&o3, dlg, &s2.s);
        sub_14006cb90(&cap, &o3);
        s2.dispose();
        return 0;
    }
    case 9:
        if (tick - F(u32, 0xca20) <= 0x31f) return 0;
        if (sub_1402ad230(dlg)) return fail(0x140bbc0b7);  // "Continue dialog cleanup"
        return escape();
    case 10: {
        if (tick - F(u32, 0xca20) <= 0x257) return 0;
        TmpStr s1;
        s1.make(GB_GP(const char, 0x140bbae86));  // "mainStore"
        OutBuf o1;
        sub_14028aa20(&o1, menu, &s1.s);
        if (0.0f > o1.f[0]) {
            s1.dispose();
            return fail(0x140bbc0cf);  // "registered pause branch"
        }
        TmpStr s2;
        s2.make(GB_GP(const char, 0x140bbae70));  // "growID"
        OutBuf o2;
        sub_14028aa20(&o2, menu, &s2.s);
        if (o2.f[0] >= 0.0f) {
            s2.dispose();
            s1.dispose();
            return fail(0x140bbc0cf);
        }
        s2.dispose();
        s1.dispose();
        s2.make(GB_GP(const char, 0x140bbb976));  // "Back"
        OutBuf o3;
        sub_14028aa20(&o3, menu, &s2.s);
        sub_140061ac0(g, o3.f[0], o3.f[1]);
        F(u8, 0x11448) = 0;
        sub_1405d3270(1, o3.f[0], o3.f[1], 0);
        advance();
        s2.dispose();
        return 0;
    }
    case 11: {
        if (tick - F(u32, 0xca20) <= 0x257) return 0;
        void** p = F(void**, 0xbab8);
        if ((p != nullptr && *p != nullptr) || GB_G(u64, 0x140ded888) != 0)
            return fail(0x140bbc190);  // "keyboard/menu cleanup"
        sub_140305160(GB_GP(const char, 0x140bbc0e8));  // "Native GrowID: ... PASS"
        F(u32, 0xca1c) += 1;
        return 1;
    }
    default:
        return 1;
    }
}

// ---------------------------------------------------------------------------
// 0x140076020: wheel-routing fixture (step +0xc9ec, last tick +0xc9f0,
// chat scroll +0xc9f4).  Returns 0 / 1 = PASS / -1 = FAIL.
int WheelRoutingFixture(char* g) {
    const char* const fmt = GB_GP(const char, 0x140bbc840);  // "Wheel routing: %s"
    auto fail = [&](u64 va) {
        sub_1405c0d60(fmt, GB_GP(const char, va));
        return -1;
    };
    const u32 st = F(u32, 0xc9ec);
    const u32 tick = F(u32, 0x1cc);
    auto advance = [&]() {
        F(u32, 0xc9ec) += 1;
        F(u32, 0xc9f0) = tick;
    };
    if (st == 0) {
        sub_14005f470(g, 0);
        sub_1401531a0(g + 0xdc00);
        F(std::int32_t, 0xe08) = 6;
        const float f7 = sub_140153710();
        const float f0 = sub_1401536d0(g + 0xdc00);
        const float a = F(float, 0x10eac);
        sub_1402fa4f0(g + 0xc778);
        F(u8, 0xc970) = 0;
        F(u64, 0xc978) = 0;
        F(u64, 0xc980) = 0;
        F(float, 0xc96c) = f0;
        F(float, 0xc960) = a;
        F(float, 0xc964) = f7;
        sub_1402fc220(g + 0xc778, 1);
        advance();
        return 0;
    }
    if (tick - F(u32, 0xc9f0) <= 0x2bb) return 0;
    if (st == 1) {
        const float v0 = sub_140153450(F(void*, 0xe688));
        if (GB_G(float, 0x140bbe818) > v0) return fail(0x140bbc822);  // "fixture log was not committed"
        OutBuf pos;
        sub_140153570(&pos.f[0], g + 0xdc00);
        sub_140151f20(&pos.f[2], g + 0xdc00);
        const std::int32_t sw = *GB_G(std::int32_t*, 0x140d099a0);
        const std::int32_t sh = *GB_G(std::int32_t*, 0x140d099b0);
        pos.f[4] = static_cast<float>(sw) * GB_G(float, 0x140bbe850);
        pos.f[5] = static_cast<float>(sh) * GB_G(float, 0x140bbe854);
        for (int p = 0; p < 6; p += 2) {
            char* t = F(char*, 0x9b8);
            const float o4 = GB_FIELD(float, t, 4);
            const float o8 = GB_FIELD(float, t, 8);
            GB_FIELD(float, t, 4) = pos.f[p];
            GB_FIELD(float, t, 8) = pos.f[p + 1];
            GB_FIELD(float, t, 0xc) = o4;
            GB_FIELD(float, t, 0x10) = o8;
            const float* tab = GB_GP(const float, 0x140bbe6a0);
            for (int i = 0; i < 7; ++i) {
                const float zoomStep = GB_G(float, 0x140bbe81c) - F(float, 0x3ca0);
                const float w = tab[i];
                sub_1401d94c0(g + 0x2220, zoomStep, 1);
                const float chat = sub_140153450(F(void*, 0xe688));
                char* t2 = F(char*, 0x9b8);
                sub_140071430(g, w, GB_FIELD(float, t2, 4), GB_FIELD(float, t2, 8));
                const float sel = (w < 0.0f) ? GB_G(float, 0x140bbe810) : GB_G(float, 0x140bbe814);
                if (std::fabs(F(float, 0x3ca0) - sel) > GB_G(float, 0x140bbe830))
                    return fail(0x140bbc858);  // "original immediate10% wheel zoom"
                const float chat2 = sub_140153450(F(void*, 0xe688));
                if (!(chat == chat2)) return fail(0x140bbc880);  // "world wheel zoom also scrolled chat"
            }
        }
        const float z0 = F(float, 0x3ca0);
        sub_140075d10(g, GB_G(float, 0x140bbe834));  // 0.01f
        const float expect = GB_G(float, 0x140bbe838) * z0 + z0;
        if (std::fabs(F(float, 0x3ca0) - expect) > GB_G(float, 0x140bbe830))
            return fail(0x140bbc8a4);  // "pinch zoom"
        OutBuf o;
        sub_1405fac10(&o, F(void*, 0x3c28));
        sub_1401d94c0(g + 0x2220, GB_G(float, 0x140bbe83c) * o.f[0], 1);
        const float v1 = sub_140153450(F(void*, 0xe688));
        if (GB_G(float, 0x140bbe818) > v1) return fail(0x140bbc8af);  // "pinch/held zoom changed chat"
        F(float, 0xc9f4) = sub_140153450(F(void*, 0xe688));
        OutBuf q;
        sub_140153570(&q, g + 0xdc00);
        sub_140061ac0(g, q.f[0], q.f[1]);
        advance();
        return 0;
    }
    if (st == 2) {
        if (F(u8, 0xcc06) != 0) return fail(0x140bbc8d0);  // "chat drag press reached world punch"
        OutBuf q;
        sub_140153570(&q, g + 0xdc00);
        sub_1405d3270(2, q.f[0], GB_G(float, 0x140bbe840) + q.f[1], 0);
        advance();
        return 0;
    }
    if (st == 3) {
        OutBuf q;
        sub_140153570(&q, g + 0xdc00);
        sub_1400ed0b0(g, q.f[0], GB_G(float, 0x140bbe840) + q.f[1]);
        advance();
        return 0;
    }
    const float v = sub_140153450(F(void*, 0xe688));
    if (v >= F(float, 0xc9f4)) return fail(0x140bbc8f4);  // "chat drag stopped scrolling"
    if (F(u8, 0xcc06) != 0 || GB_FIELD(u8, F(char*, 0x9b8), 2) != 0)
        return fail(0x140bbc9a6);  // "chat drag release"
    sub_140305160(GB_GP(const char, 0x140bbc910));  // "Wheel routing:21 ... PASS"
    return 1;
}

// ---------------------------------------------------------------------------
// 0x140075d10: pinch zoom on the world screen (camera scale * 3 * amount).
void PinchZoom(char* g, float amount) {
    if (F(std::int32_t, 0xe08) != 6) return;
    if (sub_1402ad230(g + 0xbb38)) return;
    void** p = F(void**, 0xbab8);
    if (p != nullptr && *p != nullptr) return;
    if (F(void*, 0xd648) != nullptr) return;
    if (F(void*, 0xb6e8) != nullptr) return;
    if (F(void*, 0xb980) != nullptr) return;
    char* d = F(char*, 0xba28);
    if (d != nullptr && GB_FIELD(u8, d, 0x1b9) != 0) return;
    if (F(void*, 0xba30) != nullptr) return;
    if (sub_1402f7930(g + 0xc778)) return;
    OutBuf o;
    sub_1405fac10(&o, F(void*, 0x3c28));
    const float k = GB_G(float, 0x140bbe7f8) * o.f[0];  // 3.0f
    sub_1401d94c0(g + 0x2220, amount * k, 1);
}

// 0x140075e10: mobile inventory modal release check (lambda; captures
// game, &obj, &touch, value, value).  Returns err == nullptr.
bool MobileInventoryRelease(void** cap, const char* err) {
    sub_14006b440(cap[0]);
    sub_1405c0470(*static_cast<void**>(cap[1]));
    char* g = static_cast<char*>(cap[0]);
    sub_140297e00(g + 0xbb38);
    g = static_cast<char*>(cap[0]);
    if (F(u64, 0xb5d8) != 0) {
        u8 b = 0;
        GB_FIELD(InvokeBool, g, 0xb5e0)(g + 0xb5c8, &b);
    }
    {
        TmpStr s;
        s.s.ptr = s.s.buf;
        std::memcpy(s.s.buf, "ic_pos2d", 8);
        s.s.buf[8] = 0;
        s.s.len = 8;
        s.live = true;
        sub_1405e9bd0(*static_cast<void**>(cap[2]), &s.s);
        s.dispose();
    }
    sub_1405fab70(*static_cast<void**>(cap[2]), cap[3]);
    {
        char* map = static_cast<char*>(cap[0]) + 0xd5a8;
        TmpStr s;
        s.s.ptr = s.s.buf;
        u64 n = 0x16;
        char* p = static_cast<char*>(sub_140ad2550(&s.s, &n, 0));
        s.s.ptr = p;
        s.s.cap = n;
        std::memcpy(p, GB_GP(const char, 0x140bbe800), 16);  // "defaultInventory"
        std::memcpy(p + 14, "ryHeight", 8);
        s.s.ptr[n] = 0;
        s.s.len = n;
        s.live = true;
        void* var = sub_1405cfad0(map, &s.s);
        sub_140627f00(var, cap[4]);
        s.dispose();
    }
    g = static_cast<char*>(cap[0]);
    char* touch = g + 0xc698;
    if (F(u64, 0xc6c0) != 0) GB_FIELD(InvokeVoid, g, 0xc6c8)(g + 0xc6b0);
    if (sub_1402e5470(touch, GB_GP(const char, 0x140bbc7b2)) != nullptr)  // "TouchControlsBG"
        sub_1402ec640(touch);
    if (err != nullptr) sub_1405c0d60(GB_GP(const char, 0x140bbc7c8), err);  // "Mobile inventory modal release: FAIL (%s)"
    return err == nullptr;
}

// 0x140075fd0: mobile touch release isolation check (lambda).
bool MobileTouchRelease(void** cap, const char* err) {
    sub_14006b440(cap[0]);
    sub_1405c0470(*static_cast<void**>(cap[1]));
    sub_14006d8d0(cap[0]);
    if (err != nullptr) sub_1405c0d60(GB_GP(const char, 0x140bbc7f8), err);  // "Mobile touch release isolation: FAIL (%s)"
    return err == nullptr;
}

// ---------------------------------------------------------------------------
// Global destructors (atexit) of two vectors of 0x118-byte records, each
// holding a std::map<int, std::string> root at +0xf8, and of two PODs.
namespace {
void DestroyRecordVector(u64 beginVa, u64 endVa, u64 capVa) {
    char* const end = GB_G(char*, endVa);
    char* it = GB_G(char*, beginVa);
    if (end != it) {
        do {
            char* n = GB_FIELD(char*, it, 0xf8);
            while (n != nullptr) {
                char* node = n;
                sub_1400b61f0(GB_FIELD(void*, n, 0x18));
                char* str = GB_FIELD(char*, node, 0x28);
                n = GB_FIELD(char*, n, 0x10);
                if (str != node + 0x38) sub_140af1ff0(str, GB_FIELD(u64, node, 0x38) + 1);
                sub_140af1ff0(node, 0x48);
            }
            it += 0x118;
        } while (end != it);
        it = GB_G(char*, beginVa);
    }
    if (it != nullptr) sub_140af1ff0(it, static_cast<u64>(GB_G(char*, capVa) - it));
}
}  // namespace

void DestroyRecordVectorB88() { DestroyRecordVector(0x140dedb88, 0x140dedb90, 0x140dedb98); }
void DestroyRecordVectorB08() { DestroyRecordVector(0x140dedb08, 0x140dedb10, 0x140dedb18); }

void FreeVectorB48() {
    char* p = GB_G(char*, 0x140dedb48);
    if (p != nullptr) sub_140af1ff0(p, static_cast<u64>(GB_G(char*, 0x140dedb58) - p));
}
void FreeVectorAc8() {
    char* p = GB_G(char*, 0x140dedac8);
    if (p != nullptr) sub_140af1ff0(p, static_cast<u64>(GB_G(char*, 0x140dedad8) - p));
}

// 0x1400755c0: every entity named in the table at 0x140bbe680 (4 names) is
// found in one of the three roots and its "visible" variant (created as
// uint32 0 when unset) equals `expected`.  Captured: pointer to the game.
u64 NamedEntitiesVisible(char** pg, int expected) {
    const char* const* names = GB_GP(const char* const, 0x140bbe680);
    for (int i = 0; i < 4; ++i) {
        const char* nm = names[i];
        char* g = *pg;
        TmpStr s;
        s.make(nm);
        char* e = nullptr;
        char* root = F(char*, 0xc890);
        if (root != nullptr) e = static_cast<char*>(sub_1405e9310(root, &s.s));
        if (e == nullptr) {
            root = F(char*, 0xe640);
            if (root != nullptr) e = static_cast<char*>(sub_1405e9310(root, &s.s));
        }
        if (e == nullptr) {
            root = F(char*, 0xc298);
            if (root == nullptr) {
                s.dispose();
                return 0;
            }
            e = static_cast<char*>(sub_1405e9310(root, &s.s));
            s.dispose();
            if (e == nullptr) return 0;
        } else {
            s.dispose();
        }
        s.s.ptr = s.s.buf;
        std::memcpy(s.s.buf, "visible", 8);
        s.s.len = 7;
        s.live = true;
        VariantRaw* v = static_cast<VariantRaw*>(sub_1405cfad0(e + 0x78, &s.s));
        u32 val;
        if (v->type == 0) {
            void* sig = v->sig;
            v->type = 5;
            GB_FIELD(u32, v, 0x10) = 0;
            if (sig != nullptr) {
                sub_140088ca0(GB_FIELD(void*, sig, 8), v);
                val = GB_FIELD(u32, v, 0x10);
            } else {
                val = 0;
            }
        } else {
            val = GB_FIELD(u32, v, 0x10);
        }
        s.dispose();
        if (static_cast<u32>(expected) != val) return 0;
    }
    return 1;
}

// 0x140075c40: std::string(const char*) (throws logic_error on null).
void StringFromCStr(RawString* s, const char* p) {
    char* d = s->buf;
    s->ptr = d;
    if (p == nullptr) sub_140b99940(GB_GP(const char, 0x140bbc780));
    const u64 n = std::strlen(p);
    u64 c = n;
    if (n > 15) {
        d = static_cast<char*>(sub_140ad2550(s, &c, 0));
        s->ptr = d;
        s->cap = c;
    } else if (n == 1) {
        s->buf[0] = *p;
        d[1] = 0;
        s->len = 1;
        return;
    } else if (n == 0) {
        d[0] = 0;
        s->len = 0;
        return;
    }
    std::memcpy(d, p, n);
    s->ptr[c] = 0;
    s->len = c;
}

// 0x1400765a0: copy constructor of an 0x188-byte record of 11 strings.
void CopyStringRecord(char* dst, const char* src) {
    static constexpr std::uint16_t kStr[11] = {0x8,  0x28, 0x48, 0x68,  0x88, 0xa8,
                                               0xc8, 0xe8, 0x108, 0x140, 0x168};
    struct Guard {
        char* dst;
        int built = 0;
        ~Guard() {
            for (int i = built - 1; i >= 0; --i) sub_140acf650(dst + kStr[i]);
        }
    } guard{dst};
    auto copy = [&](int i) {
        char* d = dst + kStr[i];
        const char* sp = src + kStr[i];
        GB_FIELD(char*, d, 0) = d + 0x10;
        sub_1400883a0(d, GB_FIELD(const char*, sp, 0), GB_FIELD(u64, sp, 8));
        guard.built = i + 1;
    };
    GB_FIELD(std::uint16_t, dst, 0) = GB_FIELD(std::uint16_t, src, 0);
    for (int i = 0; i < 9; ++i) copy(i);
    GB_FIELD(u64, dst, 0x128) = GB_FIELD(u64, src, 0x128);
    std::memcpy(dst + 0x130, src + 0x130, 16);
    copy(9);
    GB_FIELD(u32, dst, 0x160) = GB_FIELD(u32, src, 0x160);
    copy(10);
    guard.built = 0;
}

// 0x140076850: std::string == const char*.
// eax as the original: 0 / 1, or memcmp's result with al = (result == 0).
u32 StringEqCStr(const RawString* s, const char* p) {
    const u64 len = s->len;
    if (len != std::strlen(p)) return 0;
    if (len == 0) return 1;
    const u32 r = static_cast<u32>(std::memcmp(s->ptr, p, len));
    return (r & 0xffffff00u) | (r == 0 ? 1u : 0u);
}

// 0x1400776c0: std::vector<std::string>::~vector.
void DestroyStringVector(RawString** v) {
    RawString* end = v[1];
    RawString* it = v[0];
    if (end != it) {
        do {
            if (it->ptr != it->buf) sub_140af1ff0(it->ptr, it->cap + 1);
            ++it;
        } while (end != it);
        it = v[0];
    }
    if (it != nullptr) {
        char* cap = reinterpret_cast<char*>(v[2]);
        sub_140af1ff0(it, static_cast<u64>(cap - reinterpret_cast<char*>(it)));
    }
}

// 0x140077730: builds 7 std::function objects (lambdas of the harness):
// fn0 {}, fn1 {a}, fn2 {}, fn3 {}, fn4 {b, c}, fn5 {b}, fn6 {b}.
void* BuildHarnessFunctions(FnRaw* out, void* a, void* b, void* c) {
    auto set = [&](int k, u64 d0, u64 d1, u64 mgrSlotVa, u64 invVa) {
        out[k].data[0] = d0;
        out[k].data[1] = d1;
        out[k].mgr = GB_G(FnMgr, mgrSlotVa);
        out[k].inv = GB_GP(void, invVa);
    };
    const u64 ua = reinterpret_cast<u64>(a);
    const u64 ub = reinterpret_cast<u64>(b);
    const u64 uc = reinterpret_cast<u64>(c);
    set(0, 0, 0, 0x140bbe888, 0x1400aa9c0);
    set(1, ua, 0, 0x140bbe8a0, 0x1400aa3f0);
    set(2, 0, 0, 0x140bbe890, 0x1400aa380);
    set(3, 0, 0, 0x140bbe898, 0x1400aac10);
    set(4, ub, uc, 0x140bbe8a8, 0x1400aa440);
    set(5, ub, 0, 0x140bbe8b0, 0x1400aaca0);
    set(6, ub, 0, 0x140bbe8b8, 0x1400aad50);
    return out;
}

// 0x140077860: runs the native UI harness: builds the function table,
// hands it to sub_1407d1f70 and invokes the completion functor.
void RunNativeHarness(char* g) {
    struct FnGuard {
        FnRaw fn;
        ~FnGuard() {
            if (fn.mgr != nullptr) fn.mgr(&fn, &fn, 3);
        }
    } done;
    done.fn.data[0] = reinterpret_cast<u64>(g);
    done.fn.data[1] = 0;
    done.fn.mgr = GB_G(FnMgr, 0x140bbe8c0);
    done.fn.inv = GB_GP(void, 0x14009b2f0);
    struct TableGuard {
        FnRaw fns[7];
        bool armed = true;
        ~TableGuard() {
            if (armed) sub_140b6d4e0(fns);
        }
    } table;
    BuildHarnessFunctions(table.fns, g, g + 0x2220, g + 0xdc00);
    sub_1407d1f70(table.fns);
    u8 b6 = 0;
    u8 b7 = 0;
    if (done.fn.mgr == nullptr) sub_140b99cb0();
    reinterpret_cast<void (*)(void*, u8*, u8*)>(done.fn.inv)(&done.fn, &b6, &b7);
    table.armed = false;
    for (int k = 6; k >= 0; --k)
        if (table.fns[k].mgr != nullptr) table.fns[k].mgr(&table.fns[k], &table.fns[k], 3);
}

// 0x140077a20: std::__detail::__to_chars_10_impl<unsigned>.
void ToChars10U32(char* first, u32 len, u32 val) {
    static constexpr char kDigits[201] =
        "0001020304050607080910111213141516171819"
        "2021222324252627282930313233343536373839"
        "4041424344454647484950515253545556575859"
        "6061626364656667686970717273747576777879"
        "8081828384858687888990919293949596979899";
    if (val > 0x63) {
        u32 pos = len - 1;
        u32 prev;
        do {
            const u32 num = (val % 100) * 2;
            prev = val;
            val /= 100;
            first[pos] = kDigits[num + 1];
            first[pos - 1] = kDigits[num];
            pos -= 2;
        } while (prev > 0x270f);
    }
    if (val > 9) {
        first[1] = kDigits[2 * val + 1];
        first[0] = kDigits[2 * val];
    } else {
        first[0] = static_cast<char>('0' + val);
    }
}

// 0x140077b60: std::to_string(unsigned long) body: reserve + __to_chars_10.
void StringFromU64(RawString* s, u64 len, u64 val) {
    static constexpr char kDigits[201] =
        "0001020304050607080910111213141516171819"
        "2021222324252627282930313233343536373839"
        "4041424344454647484950515253545556575859"
        "6061626364656667686970717273747576777879"
        "8081828384858687888990919293949596979899";
    sub_140ad2260(s, len);
    char* first = s->ptr;
    if (val > 0x63) {
        u32 pos = static_cast<u32>(len) - 1;
        u64 prev;
        do {
            const u64 num = val % 100;
            prev = val;
            val /= 100;
            first[pos] = kDigits[num * 2 + 1];
            first[pos - 1] = kDigits[num * 2];
            pos -= 2;
        } while (prev > 0x270f);
    }
    if (val > 9) {
        first[1] = kDigits[val * 2 + 1];
        first[0] = kDigits[val * 2];
    } else {
        first[0] = static_cast<char>('0' + val);
    }
    s->ptr[len] = 0;
    s->len = len;
}

// 0x140077cd0: virtual call through slot 1 (tail call).
u64 VirtualSlot1(void* p) { return GB_VCALL(u64(void*), p, 8)(p); }

// 0x140077ce0: boost::detail::sp_counted_base::release() after use_count
// reached zero: dispose(), then weak_release() -> destroy().
u64 SpCountedDisposeAndWeakRelease(char* p) {
    u64 r = GB_VCALL(u64(void*), p, 0x10)(p);
    if (__atomic_sub_fetch(reinterpret_cast<std::int32_t*>(p + 0xc), 1, __ATOMIC_SEQ_CST) == 0)
        return GB_VCALL(u64(void*), p, 0x18)(p);
    return r;
}

// 0x140077d20: shared_count with an empty sp_counted_impl (use=1, weak=1).
void* MakeEmptySharedCount(u64* sp) {
    sp[0] = 0;
    sp[1] = 0;
    u64* c = static_cast<u64*>(sub_140af2030(0x18));
    c[2] = 0;
    c[1] = 0x100000001ull;
    sp[1] = reinterpret_cast<u64>(c);
    c[0] = reinterpret_cast<u64>(GB_G(char*, 0x140d08500) + 0x10);
    return c;
}

// 0x140077da0: attach a source object (+0xb8) and call its slot 3; on unwind
// sub_140b6df20 cleans the half-initialised object.
u64 AttachSource(char* self, char* src) {
    GB_FIELD(char*, self, 0xa8) = self;
    GB_FIELD(u64, self, 0xa0) = 10;
    GB_FIELD(u64, self, 0xb0) = 0;
    GB_FIELD(char*, self, 0xb8) = src;
    struct Guard {
        char* self;
        bool armed = true;
        ~Guard() {
            if (armed && GB_FIELD(void*, self, 0xa8) != nullptr) sub_140b6df20(self);
        }
    } guard{self};
    u64 r = GB_VCALL(u64(void*), src, 0x18)(src);
    guard.armed = false;
    return r;
}

// 0x140077e00: intrusive_ptr copy (atomic add_ref with overflow trap).
void* IntrusiveCopy(void** dst, void* const* src) {
    char* p = static_cast<char*>(*src);
    *dst = p;
    if (p != nullptr) {
        if (__atomic_fetch_add(reinterpret_cast<std::int32_t*>(p + 8), 1, __ATOMIC_SEQ_CST) == 0x7fffffff)
            __builtin_trap();
    }
    return p;
}

// 0x140077e20 / 0x140078400 / 0x140078480: std::function::operator=(function&&).
FnRaw* FunctionMoveAssign(FnRaw* self, FnRaw* other) {
    const FnMgr m = other->mgr;
    u64 tmp0 = 0;
    u64 tmp1 = 0;
    void* const inv = other->inv;
    if (m != nullptr) {
        tmp0 = other->data[0];
        tmp1 = other->data[1];
        other->mgr = nullptr;
        other->inv = nullptr;
    }
    FnRaw dead;
    dead.data[0] = self->data[0];
    dead.data[1] = self->data[1];
    self->data[0] = tmp0;
    self->data[1] = tmp1;
    dead.mgr = self->mgr;
    dead.inv = self->inv;
    self->mgr = m;
    self->inv = inv;
    if (dead.mgr != nullptr) dead.mgr(&dead, &dead, 3);
    return self;
}

// 0x140078310: ~vector of boost::signals2 tracked objects
// (variant<weak_ptr<trackable_pointee>, weak_ptr<void>, foreign_void_weak_ptr>).
void DestroyTrackedVector(char** v) {
    char* const end = v[1];
    char* it = v[0];
    if (end != it) {
        do {
            const std::int32_t w = GB_FIELD(std::int32_t, it, 0);
            const std::int32_t which = w ^ (w >> 31);
            if (which == 2) {
                char* p = GB_FIELD(char*, it, 8);
                if (p != nullptr) GB_VCALL(void(void*), p, 8)(p);
            } else {
                char* c = GB_FIELD(char*, it, 0x10);
                if (c != nullptr &&
                    __atomic_sub_fetch(reinterpret_cast<std::int32_t*>(c + 0xc), 1, __ATOMIC_SEQ_CST) == 0) {
                    void (*destroy)(void*) = GB_VCALL(void(void*), c, 0x18);
                    if (reinterpret_cast<char*>(destroy) == GB_GP(char, 0x1400014a0)) {
                        GB_VCALL(void(void*), c, 8)(c);
                    } else {
                        destroy(c);
                    }
                }
            }
            it += 0x18;
        } while (end != it);
        it = v[0];
    }
    if (it != nullptr) sub_140af1ff0(it, static_cast<u64>(v[2] - it));
}

// 0x140078500: std::vector<std::string>::push_back(const std::string&).
void StringVectorPushBack(char* vec, const RawString* src) {
    RawString* d = GB_FIELD(RawString*, vec, 8);
    if (d == GB_FIELD(RawString*, vec, 0x10)) {
        sub_14008a470(vec, src);
        return;
    }
    u64 n = src->len;
    char* dp = d->buf;
    d->ptr = dp;
    const char* sp = src->ptr;
    u64 cnt;
    if (n > 15) {
        dp = static_cast<char*>(sub_140ad2550(d, &n, 0));
        d->ptr = dp;
        d->cap = n;
        if (n == 0) goto single;
        cnt = n + 1;
        if (cnt == 0) {
            d->len = ~u64{0};
            GB_FIELD(char*, vec, 8) += 0x20;
            return;
        }
    } else {
        cnt = n + 1;
        if (n == 0) goto single;
    }
    std::memcpy(dp, sp, cnt);
    d->len = n;
    GB_FIELD(char*, vec, 8) += 0x20;
    return;
single:
    dp[0] = sp[0];
    d->len = n;
    GB_FIELD(char*, vec, 8) += 0x20;
}

// 0x140077ea0: std::operator+(std::string&&, std::string&&) as inlined by
// libstdc++: append rhs to lhs, or insert lhs in front of rhs when only rhs
// has the capacity, then move the result.
RawString* StringConcatMove(RawString* res, RawString* lhs, RawString* rhs) {
    const u64 ls = lhs->len;
    const u64 rs = rhs->len;
    const u64 size = rs + ls;
    bool useRhs;
    if (lhs->ptr == lhs->buf) {
        if (size <= 15 || rhs->ptr == rhs->buf) {
            useRhs = false;
            goto append_nocheck;
        }
        useRhs = rhs->cap >= size;
    } else if (lhs->cap >= size || rhs->ptr == rhs->buf) {
        useRhs = false;
    } else {
        useRhs = rhs->cap >= size;
    }
    RawString* p;
    if (useRhs) {
        p = static_cast<RawString*>(sub_140acf670(rhs, 0, 0, lhs->ptr, ls));
        goto move;
    }
    if (0x7ffffffffffffffeull - ls < rs) sub_140b99a30(GB_GP(const char, 0x140bbcab2));  // "basic_string::append"
append_nocheck:
    p = static_cast<RawString*>(sub_140ad2390(lhs, rhs->ptr, rs));
move:
    res->ptr = res->buf;
    if (p->ptr == p->buf) {
        std::memcpy(res->buf, p->buf, p->len + 1);
    } else {
        res->ptr = p->ptr;
        res->cap = p->cap;
    }
    res->len = p->len;
    p->ptr = p->buf;
    p->buf[0] = 0;
    p->len = 0;
    return res;
}

// ---------------------------------------------------------------------------
// 0x1400768b0: native OnSetBux fixture (inventory "RECYCLE"/"TRASH" button
// roles).  Builds a default 0x188-byte bux record ("DummyBux"), passes a copy
// to sub_14012d5c0, lazily initialises two function-local statics (role
// table 0x140dedb00 with a vector of 33 records, label block 0x140dedac0),
// then drives sub_140157e70 events and checks the button label.  Returns the
// last status (eax of the deciding call), 0 on a failed check.
u32 OnSetBuxFixture(char* g) {
    struct Record {
        alignas(16) u8 raw[0x188];
    };
    struct RecordGuard {
        Record* r;
        bool armed = false;
        ~RecordGuard() {
            if (armed) sub_140005120(r);
        }
    };
    auto initStr = [](Record& r, u32 off) {
        RawString* s = reinterpret_cast<RawString*>(r.raw + off);
        s->ptr = s->buf;
        s->buf[0] = 0;
        s->len = 0;
    };
    Record rec;
    GB_FIELD(std::uint16_t, rec.raw, 0) = 0;
    for (u32 off : {0x8u, 0x28u, 0x48u, 0x68u, 0x88u}) initStr(rec, off);
    {
        RawString* s = reinterpret_cast<RawString*>(rec.raw + 0xa8);
        s->ptr = s->buf;
        s->buf[0] = '0';
        s->buf[1] = '0';
        s->buf[2] = 0;
        s->len = 2;
    }
    for (u32 off : {0xc8u, 0xe8u, 0x108u}) initStr(rec, off);
    GB_FIELD(u64, rec.raw, 0x128) = 0;
    std::memcpy(rec.raw + 0x130, GB_GP(const u8, 0x140bbe860), 16);
    {
        RawString* s = reinterpret_cast<RawString*>(rec.raw + 0x140);
        s->ptr = s->buf;
        s->buf[0] = '0';
        s->buf[1] = 0;
        s->len = 1;
    }
    GB_FIELD(u32, rec.raw, 0x160) = 0;
    initStr(rec, 0x168);
    RecordGuard recGuard{&rec, true};
    sub_140acf670(rec.raw + 8, 0, 0, GB_GP(const char, 0x140bbc9b8), 8);  // "DummyBux"
    {
        Record copy;
        CopyStringRecord(reinterpret_cast<char*>(copy.raw), reinterpret_cast<const char*>(rec.raw));
        RecordGuard copyGuard{&copy, true};
        sub_14012d5c0(g + 0xdc00, copy.raw, 0);
        copyGuard.armed = false;
        sub_140005120(copy.raw);
    }

    // function-local statics
    if (GB_G(u8, 0x140dedab0) == 0 && sub_140af2500(GB_GP(void, 0x140dedab0)) != 0) {
        GB_G(u8, 0x140dedb02) = 0;
        GB_G(std::uint16_t, 0x140dedb00) = 0;
        GB_G(u64, 0x140dedb08) = 0;
        GB_G(u64, 0x140dedb10) = 0;
        GB_G(u64, 0x140dedb18) = 0;
        GB_G(u64, 0x140dedb20) = 0;
        sub_140001460(&sub_1400754e0);
        sub_140af2630(GB_GP(void, 0x140dedab0));
    }
    if (GB_G(u8, 0x140dedaa8) == 0 && sub_140af2500(GB_GP(void, 0x140dedaa8)) != 0) {
        GB_G(u8, 0x140dedac0) = 0;
        GB_G(u64, 0x140dedac8) = 0;
        GB_G(u64, 0x140dedad0) = 0;
        GB_G(std::uint16_t, 0x140dedaf0) = 0;
        GB_G(u64, 0x140dedae0) = 0;
        GB_G(u64, 0x140dedae8) = 0;
        GB_G(u32, 0x140dedac4) = 0;
        GB_G(u64, 0x140dedad8) = 0;
        std::memcpy(GB_GP(u8, 0x140dedaf2), "\x12\0\0\0\0\0\0\0", 8);  // unaligned u64 = 0x12
        sub_140001460(&sub_140075590);
        sub_140af2630(GB_GP(void, 0x140dedaa8));
    }

    // roles.resize(33)
    {
        char* const end = GB_G(char*, 0x140dedb10);
        char* const begin = GB_G(char*, 0x140dedb08);
        const std::int64_t bytes = end - begin;
        if (bytes <= 0x2300) {
            const u64 cnt = static_cast<u64>(bytes >> 3) * 0xaf8af8af8af8af8bull;
            sub_14009c180(GB_GP(void, 0x140dedb08), 0x21 - cnt);
        } else if (bytes > 0x2418) {
            char* const keep = begin + 0x2418;
            if (end != keep) {
                char* it = keep;
                do {
                    char* n = GB_FIELD(char*, it, 0xf8);
                    while (n != nullptr) {
                        char* node = n;
                        sub_1400b61f0(GB_FIELD(void*, n, 0x18));
                        char* str = GB_FIELD(char*, node, 0x28);
                        n = GB_FIELD(char*, n, 0x10);
                        if (str != node + 0x38) sub_140af1ff0(str, GB_FIELD(u64, node, 0x38) + 1);
                        sub_140af1ff0(node, 0x48);
                    }
                    it += 0x118;
                } while (end != it);
                GB_G(char*, 0x140dedb10) = keep;
            }
        }
    }

    char* const inv = g + 0xc038;
    char* const counter = g + 0xc778;
    char* const touch = g + 0xdc00;
    auto label = [&](u64 va) -> u32 {
        TmpStr t;
        sub_1402da300(&t.s, inv);
        t.live = true;
        u32 r = sub_140076850(&t.s, GB_GP(const char, va));
        t.dispose();
        return r;
    };
    auto applyCounter = [&](float x) {
        F(float, 0xc980) = x;
        std::int32_t v;
        if (x >= GB_G(float, 0x140bbe874)) {
            v = 0x7fffffff;
        } else if (GB_G(float, 0x140bbe878) >= x) {
            v = static_cast<std::int32_t>(0x80000000u);
        } else {
            v = _mm_cvtt_ss2si(_mm_set_ss(x));
        }
        return v;
    };

    GB_G(u32, 0x140dedac4) = 0x10;
    u32 r = sub_140157e70(touch, 1000, 1, 1, 0x47a8bfe0u, 0x3f800000u, 0, 0, 0);
    if (static_cast<u8>(r) == 0) return r;
    if (F(u8, 0xebf4) == 0 || F(u8, 0xebf5) == 0) return 0;
    sub_1402d4f40(inv, GB_GP(void, 0x140dedb00), GB_GP(void, 0x140dedac0), 0x12, 0);
    r = label(0x140bbc9c1);  // "RECYCLE"
    if (static_cast<u8>(r) == 0) return r;
    {
        const std::int32_t c = F(std::int32_t, 0xebf0);
        const float f12 = sub_140153710();
        const float f0 = sub_1401536d0(touch);
        const float f1 = F(float, 0x10eac);
        sub_1402fa4f0(counter);
        F(float, 0xc964) = f12;
        F(std::int32_t, 0xc978) = c;
        F(float, 0xc96c) = f0;
        const float x = static_cast<float>(c);
        F(float, 0xc960) = f1;
        const std::int32_t v = applyCounter(x);
        F(std::int32_t, 0xc97c) = v;
        F(u32, 0xc984) = 0;
        F(u8, 0xc970) = 0;
        sub_1402fc220(counter, 1);
    }
    r = sub_140157e70(touch, 0x3e9, 0, 0, 0, 0xbe800000u, 0, 0, 1);
    if (static_cast<u8>(r) == 0) return r;
    {
        TmpStr t;
        sub_1402da300(&t.s, inv);
        t.live = true;
        if (!StrEq(&t.s, 0x140bbc9c9) || F(u8, 0xebf5) != 0) {  // "TRASH"
            t.dispose();
            return 0;
        }
        t.dispose();
    }
    r = sub_140157e70(touch, 0x11, 1, -1, 0x4728c080u, 0x3e800000u, 0, 0, 0);
    if (static_cast<u8>(r) == 0) return r;
    {
        TmpStr t;
        sub_1402da300(&t.s, inv);
        t.live = true;
        if (!StrEq(&t.s, 0x140bbc9c1) || F(u8, 0xebf5) != 0) {  // "RECYCLE"
            t.dispose();
            return 0;
        }
        t.dispose();
    }
    {
        TmpStr retained;
        retained.make(GB_GP(const char, 0x140bbc9cf));  // "DummyRetained"
        char* root = F(char*, 0xc298);
        if (root != nullptr) {
            RawString name;
            name.ptr = name.buf;
            std::memcpy(name.buf, "TEXT_TRASH", 11);
            name.len = 10;
            void* e = sub_1405e9310(root, &name);
            if (e != nullptr) sub_1405f30f0(e, &retained.s);
        }
        retained.dispose();
    }
    r = sub_140157e70(touch, 0x12, 1, 1, 0xbf800000u, 0x3f800000u, 0, 0, 0);
    if (static_cast<u8>(r) == 0) return r;
    {
        TmpStr t;
        sub_1402da300(&t.s, inv);
        t.live = true;
        r = sub_140076850(&t.s, GB_GP(const char, 0x140bbc9cf));  // "DummyRetained"
        t.dispose();
        if (static_cast<u8>(r) == 0) return r;
    }
    if (F(void*, 0xc298) != nullptr) sub_1402da470(inv);
    r = label(0x140bbc9c1);  // "RECYCLE"
    if (static_cast<u8>(r) == 0) return r;
    r = sub_140157e70(touch, -1, 1, 1, 0x42700000u, 0x3f800000u, 0, 1, 0);
    if (static_cast<u8>(r) == 0) return r;
    r = label(0x140bbc9c1);
    if (static_cast<u8>(r) == 0) return r;
    sub_1402fc130(counter);
    r = sub_140157e70(touch, 0x17, 1, 1, 0x42700000u, 0x3f800000u, 0, 0, 0);
    if (static_cast<u8>(r) == 0) return r;
    if (F(void*, 0xc890) != nullptr && F(u8, 0xc971) != 0) {
        if (F(void*, 0xc7b8) != nullptr)
            F(std::int32_t, 0xc978) = GB_FIELD(InvokeInt, g, 0xc7c0)(g + 0xc7a8);
        F(u8, 0xc971) = 0;
        const float x = static_cast<float>(F(std::int32_t, 0xc978));
        const std::int32_t v = applyCounter(x);
        F(std::int32_t, 0xc97c) = v;
        F(u32, 0xc984) = 0;
        F(u8, 0xc970) = 0;
        sub_1402fc220(counter, 1);
    }
    if (!(F(float, 0xc980) == GB_G(float, 0x140bbe880))) return 0;  // 23.0f
    sub_1402fa4f0(counter);
    sub_1402d2350(inv);
    r = sub_140157e70(touch, 0x7b, 1, 1, 0x43c80000u, 0x3f800000u, 0xf, 0, 0);
    if (static_cast<u8>(r) == 0) return r;
    sub_1402d4f40(inv, GB_GP(void, 0x140dedb00), GB_GP(void, 0x140dedac0), 0x12, 0);
    r = label(0x140bbc9c9);  // "TRASH"
    if (static_cast<u8>(r) == 0) return r;
    sub_1402d2350(inv);
    sub_14015a1d0(touch, 0);
    sub_140305160(GB_GP(const char, 0x140bbc9e0));  // "Native OnSetBux: ... PASS"
    return r;
}

// ---------------------------------------------------------------------------
// 0x140071a80: SDL key-down event (key, modifier mask, repeat flag).  Handles
// the online-menu text field (state 1), key repeat latching, user hotkey
// bindings (+0xd7f0 vector of {key, mods}), then the per-screen dispatch also
// found in 0x140072850 plus the world-screen key binding path.
void KeyDownEvent(char* g, int key, u32 modArg, u8 repeat) {
    const std::uint16_t mod = static_cast<std::uint16_t>(modArg);
    int keyv = key;

    if (F(std::int32_t, 0xe08) == 1) {
        if (F(u8, 0xd9fc) != 0) {
            if (F(void*, 0xd9e0) == nullptr) return;
        } else if (F(void*, 0xd9e0) == nullptr) {
            goto common;
        }
        if (F(u8, 0xd9fd) != 0) return;
        if (F(std::int32_t, 0xd9d8) != 0) return;
        if (sub_1400eeb70() - F(u32, 0xd9f8) <= 0x1f3) return;
        char* const field = g + 0xd4e0;
        if (key == 27) {
            if (repeat != 0) return;
            if (F(u8, 0xd980) != 0) {
                if (F(void*, 0xd9e0) == nullptr) return;
                if (F(u8, 0xd9fd) != 0) return;
                F(u8, 0xd980) = 0;
                F(u8, 0xd990) = 0;
            } else if (F(u8, 0xd998) != 0) {
                char* c = F(char*, 0xd9a0);
                if (c != nullptr) sub_140af1ff0(c, static_cast<u64>(F(char*, 0xd9b0) - c));
                F(u8, 0xd998) = 0;
            } else {
                F(std::int32_t, 0xd9d8) = 2;
                return;
            }
            *F(u8*, 0xd9b8) = 0;
            F(u64, 0xd9c0) = 0;
            sub_140328170(field);
            return;
        }
        if (F(u8, 0xd980) == 0) {
            switch (key) {
            case 0x4000004a:  // Home
                sub_140102c90(field, 0.0f);
                return;
            case 0x4000004b: {  // PageUp
                OutBuf o;
                sub_1405fa930(&o, F(void*, 0xd9e8));
                sub_140328ec0(field, -o.f[1]);
                return;
            }
            case 0x4000004d:  // End
                sub_140102c90(field, GB_G(float, 0x140bbc6b4));
                return;
            case 0x4000004e: {  // PageDown
                OutBuf o;
                sub_1405fa930(&o, F(void*, 0xd9e8));
                sub_140328ec0(field, o.f[1]);
                return;
            }
            case 0x40000051: {  // Down
                const float h = static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0));
                sub_140328ec0(field, h / GB_G(float, 0x140bbc740));
                return;
            }
            case 0x40000052: {  // Up
                const float h = static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0));
                sub_140328ec0(field, -(h / GB_G(float, 0x140bbc740)));
                return;
            }
            default:
                return;
            }
        }
        if (repeat != 0) return;
        const u64 r = sub_1403220d0(key, static_cast<u32>(mod));
        F(u8, 0xd990) = 0;
        if (static_cast<u32>(key) - 0x400000e0u <= 7) {
            if (static_cast<std::uint16_t>(r >> 32) != 0) return;
            F(std::int32_t, 0xd994) = key;
            F(u8, 0xd990) = 1;
            return;
        }
        sub_140329750(field, r);
        return;
    }

common:
    if (repeat != 0) {
        if (F(std::int32_t, 0xcc00) == key) {
            F(u8, 0xcc04) = 1;
            return;
        }
        F(std::int32_t, 0xcc00) = 0;
        F(u8, 0xcc04) = 0;
        if (key == 27) return;
    } else {
        F(std::int32_t, 0xcc00) = 0;
        F(u8, 0xcc04) = 0;
    }
    {
        const u32 side = static_cast<u32>(key) - 0x400000e4u;
        u64 idx = static_cast<u32>(key) - 0x400000e0u;
        int k2 = key - 4;
        if (side < 4) {
            idx = side;
        } else {
            k2 = key;
        }
        std::uint16_t m = mod & 0x4fc3;
        if ((mod & 0xc0) != 0) m |= 0xc0;
        if ((m & 0x300) != 0) m |= 0x300;
        if ((m & 0x3) != 0) m |= 0x3;
        if ((m & 0xc00) != 0) m |= 0xc00;
        if (idx <= 7) m &= static_cast<std::uint16_t>(~GB_GP(const std::uint16_t, 0x140bbc590)[idx]);
        char* const end = F(char*, 0xd7f8);
        char* p = F(char*, 0xd7f0);
        for (; p != end; p += 8) {
            if (GB_FIELD(std::int32_t, p, 0) == k2 && GB_FIELD(std::uint16_t, p, 4) == m) break;
        }
        if (p != end && GB_G(u64, 0x140ded888) == 0 && !sub_1402ad230(g + 0xbb38) &&
            F(void*, 0xb6e8) == nullptr && F(void*, 0xb980) == nullptr) {
            char* a = F(char*, 0xba28);
            if (!(a != nullptr && GB_FIELD(u8, a, 0x1b9) != 0) && F(void*, 0xba30) == nullptr &&
                F(void*, 0xc590) == nullptr && !sub_140061dd0(g) && !sub_140546210(g)) {
                if (repeat != 0) return;
                if (F(u64, 0xdae8) == 0) return;
                GB_FIELD(InvokeVoid, g, 0xdaf0)(g + 0xdad8);
                return;
            }
        }
    }

    keyv = key;
    if (F(u8, 0x112e0) != 0 || F(u8, 0x112e1) != 0) return;
    {
        void** p = F(void**, 0xbd30);
        if (p != nullptr && *p != nullptr && F(u8, 0xbd70) == 0) {
            sub_1402b5330(g + 0xbb38, key);
            return;
        }
    }
    if (F(u8, 0xbaa0) != 0 && sub_1402ad230(g + 0xbb38)) return;
    if (F(void*, 0xb6e8) != nullptr && F(u8, 0xb901) != 0) {
        char* c = F(char*, 0xba28);
        if (c != nullptr) {
            if (sub_1403c17f0(c, key)) return;
            if (key != 27 || F(void*, 0xb6e8) == nullptr) return;
        } else if (key != 27) {
            return;
        }
        if (F(u8, 0xb938) != 0) return;
        if (F(void*, 0xb980) != nullptr) return;
        char* a = F(char*, 0xba28);
        if (a != nullptr && GB_FIELD(u8, a, 0x1b9) != 0) return;
        if (F(void*, 0xba30) != nullptr) return;
        void** p = F(void**, 0xbab8);
        if (p != nullptr && *p != nullptr) return;
        if (F(void*, 0xd648) != nullptr) return;
        sub_140398a50(g + 0xb578);
        return;
    }

    {
        std::int32_t e = F(std::int32_t, 0xe08);
        if (e == 6) {
            if (sub_140061dd0(g)) {
                sub_140062020(g, key, 1);
                return;
            }
            if (sub_140546210(g)) {
                void** p = F(void**, 0xbab8);
                if (p == nullptr || *p == nullptr) {
                    if (F(void*, 0xd648) == nullptr) {
                        if (F(void*, 0xb6e8) != nullptr) {
                            if (F(void*, 0x113c0) == nullptr) return;
                            goto tree;
                        }
                        bool blocked = F(void*, 0xb980) != nullptr;
                        if (!blocked) {
                            char* a = F(char*, 0xba28);
                            if ((a != nullptr && GB_FIELD(u8, a, 0x1b9) != 0) || F(void*, 0xba30) != nullptr)
                                blocked = true;
                        }
                        if (!blocked) {
                            sub_140062020(g, key, 1);
                            return;
                        }
                        if (F(void*, 0x113c0) == nullptr) goto check_b980;
                        goto tree;
                    }
                }
            }
            if (F(void*, 0x113c0) == nullptr) goto check_b6e8;
        tree:
            if (MapFindInt(g + 0x113b8, F(char*, 0x113c0), key) != nullptr) return;
        check_b6e8:
            if (F(void*, 0xb6e8) != nullptr) return;
        check_b980:
            if (F(void*, 0xb980) != nullptr) return;
            {
                char* a = F(char*, 0xba28);
                if (a != nullptr && GB_FIELD(u8, a, 0x1b9) != 0) return;
            }
            if (F(void*, 0xba30) != nullptr) return;
            if (key == 27) {
                if (sub_1402f7930(g + 0xc778)) {
                    sub_1402fa1e0(g + 0xc778);
                    return;
                }
                void** p = F(void**, 0xbab8);
                if (p != nullptr && *p != nullptr) {
                    TmpStr s;
                    s.make(GB_GP(const char, 0x140bbb976));  // "Back"
                    sub_14006de40(g, &s.s);
                    s.dispose();
                    return;
                }
                sub_14006b9c0(g);
                return;
            }
            {
                void** p = F(void**, 0xbab8);
                if (p != nullptr && *p != nullptr) return;
            }
            if (sub_1402f7930(g + 0xc778)) {
                sub_1402fbb70(g + 0xc778, key);
                return;
            }
            if (static_cast<u8>(sub_14006c590(g)) != 1) return;
            if (repeat != 0) return;
            alignas(16) u8 res[16];
            sub_14009cee0(res, g + 0xcb28, &keyv);
            if (res[8] == 0) return;
            const u64 r = sub_1403220d0(key, static_cast<u32>(mod));
            const std::uint16_t hm = static_cast<std::uint16_t>(r >> 32);
            const u64 b = sub_140322430(g + 0xd6a0, static_cast<u32>(r), static_cast<u32>(hm));
            if (static_cast<u8>(b) == 0) return;
            const std::int32_t action = static_cast<std::int32_t>(static_cast<std::int64_t>(b) >> 32);
            if (hm == 0xc0 && action == 0xd && key == 0x66) return;
            sub_14006bf80(g, action, key);
            return;
        }
        if (e == 5) {
            sub_14018e7f0(g + 0x11020, key);
            return;
        }
        if (e == 4) {
            if (key == 27) sub_14015a1d0(g + 0xdc00, key);
            return;
        }
        if (key == 0x4000003b) {
            if (e == 1) {
                sub_140105c90(g + 0xd4e0);
                e = F(std::int32_t, 0xe08);
            }
            if (e == 2) {
                sub_1400fb620(g + 0xd318);
                e = F(std::int32_t, 0xe08);
            }
            if (e == 9) {
                sub_140357130(g + 0xd3c0);
                e = F(std::int32_t, 0xe08);
            }
            if (e == 3) sub_14011ebc0(g + 0xdaf8);
            F(std::int32_t, 0xe08) = 7;
            sub_14006b5c0(g, 0);
            return;
        }
        if (e == 3) {
            sub_14011f4e0(g + 0xdaf8, key);
            return;
        }
        if (e == 9) {
            char* p = g + 0xd3c0;
            if (key == 27) {
                sub_1403597c0(p, key);
            } else if (key == 0x4000004a) {
                sub_1403551f0(p, 0.0f);
            } else if (key == 0x4000004d) {
                sub_1403551f0(p, GB_G(float, 0x140bbc6b4));
            }
            return;
        }
        if (e == 1) {
            sub_14010fc90(g + 0xd4e0, key);
            return;
        }
        if (e == 2) {
            switch (key) {
            case 27:
                sub_1400fb4a0(g + 0xd318, key);
                break;
            case 0x40000051:
            case 0x4000004e:
                sub_140071a60(g, GB_G(float, 0x140bbc744));  // -120.0f
                break;
            case 0x40000052:
            case 0x4000004b:
                sub_140071a60(g, GB_G(float, 0x140bbc748));  // 120.0f
                break;
            case 0x4000004a:
                sub_1400f8760(g + 0xd318, 0.0f);
                break;
            case 0x4000004d:
                sub_1400f8760(g + 0xd318, GB_G(float, 0x140bbc6b4));
                break;
            default:
                break;
            }
            return;
        }
        if (key == 27) {
            if (e == 0) {
                sub_140061bf0(g);
                return;
            }
            sub_14006ca50(g);
            return;
        }
        if (e == 7) {
            if (key == 0x4000004f) {
                sub_14006b5c0(g, 1);
            } else if (key == 0x40000050) {
                sub_14006b5c0(g, -1);
            }
            return;
        }
        if (key != 13) return;
        if (e == 0) return;
        sub_14006ca50(g);
    }
}

}  // namespace gt::ui

GB_HOOK(0x140071430, gt::ui::WheelZoom)
GB_HOOK(0x140071a60, gt::ui::WheelZoomAtCursor)
GB_HOOK(0x140071a80, gt::ui::KeyDownEvent)
GB_HOOK(0x140072850, gt::ui::HandleKeyDownState)
GB_HOOK(0x140073000, gt::ui::NavigationInputFixture)
GB_HOOK(0x1400736b0, gt::ui::MainInputFixture)
GB_HOOK(0x140073cd0, gt::ui::ClothingReconnectOrEscape)
GB_HOOK(0x140073d80, gt::ui::SendSpaceKey)
GB_HOOK(0x140073d90, gt::ui::SendEscapeKey)
GB_HOOK(0x140073da0, gt::ui::GrowIdFixture)
GB_HOOK(0x140075400, gt::ui::DestroyRecordVectorB88)
GB_HOOK(0x1400754b0, gt::ui::FreeVectorB48)
GB_HOOK(0x1400754e0, gt::ui::DestroyRecordVectorB08)
GB_HOOK(0x140075590, gt::ui::FreeVectorAc8)
GB_HOOK(0x1400755c0, gt::ui::NamedEntitiesVisible)
GB_HOOK(0x140075c40, gt::ui::StringFromCStr)
GB_HOOK(0x140075d10, gt::ui::PinchZoom)
GB_HOOK(0x140075e10, gt::ui::MobileInventoryRelease)
GB_HOOK(0x140075fd0, gt::ui::MobileTouchRelease)
GB_HOOK(0x140076020, gt::ui::WheelRoutingFixture)
GB_HOOK(0x1400765a0, gt::ui::CopyStringRecord)
GB_HOOK(0x140076850, gt::ui::StringEqCStr)
GB_HOOK(0x1400768b0, gt::ui::OnSetBuxFixture)
GB_HOOK(0x1400776c0, gt::ui::DestroyStringVector)
GB_HOOK(0x140077730, gt::ui::BuildHarnessFunctions)
GB_HOOK(0x140077860, gt::ui::RunNativeHarness)
GB_HOOK(0x140077a20, gt::ui::ToChars10U32)
GB_HOOK(0x140077b60, gt::ui::StringFromU64)
GB_HOOK(0x140077cd0, gt::ui::VirtualSlot1)
GB_HOOK(0x140077ce0, gt::ui::SpCountedDisposeAndWeakRelease)
GB_HOOK(0x140077d20, gt::ui::MakeEmptySharedCount)
GB_HOOK(0x140077da0, gt::ui::AttachSource)
GB_HOOK(0x140077e00, gt::ui::IntrusiveCopy)
GB_HOOK(0x140077e20, gt::ui::FunctionMoveAssign)
GB_HOOK(0x140077ea0, gt::ui::StringConcatMove)
GB_HOOK(0x140078310, gt::ui::DestroyTrackedVector)
GB_HOOK(0x140078400, gt::ui::FunctionMoveAssign)
GB_HOOK(0x140078480, gt::ui::FunctionMoveAssign)
GB_HOOK(0x140078500, gt::ui::StringVectorPushBack)
