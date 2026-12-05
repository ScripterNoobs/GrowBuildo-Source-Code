// Batch gt-0020 (index 19): gt-app functions at 0x1400655e0..0x14006c65a that
// operate on the large application/game-logic object (state at +0xe08,
// world view slots at +0xbab8/+0xbd30, input sets at +0xcb58/+0x113b0 ...).
// Translated from text/chunks/1400625a0.asm, out/cache/text.dis and the
// ida-full Hex-Rays output.  The owner struct is not identified yet, so every
// field is reached through GB_FIELD with the observed offset.
//
// std::function objects built on the stack by the original are reproduced as
// FnHolder (storage[2], manager, invoker - the libstdc++ layout) and call the
// ORIGINAL lambda managers/invokers; their landing pads (destroy via
// manager(op 3)) are reproduced with RAII.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                  // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);          // operator delete(void*, size_t)
void* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
void sub_140acf650(void* str);                            // string::_M_dispose
void sub_140ad2440(void* dst, const void* src);           // string::_M_assign
void* sub_140aec1b0(void* node);                          // _Rb_tree_decrement
void* sub_140aec260(void* node);                          // _Rb_tree_increment
void sub_140aecde0(std::uint8_t insert_left, void* z, void* p, void* header);  // _Rb_tree_insert_and_rebalance
[[noreturn]] void sub_140b99cb0();                        // std::__throw_bad_function_call
void sub_140ac0260(void* ofs, const char* path, int mode);  // basic_ofstream(const char*, openmode)
void* sub_140aef060(void* os, const char* s);             // operator<<(ostream&, const char*)
void sub_140ac0ba0(void* ofs);                            // ~basic_ofstream
char* getenv(const char*);
const std::uint8_t* SDL_GetKeyboardState(int* numkeys);
int SDL_GetScancodeFromKey(int key);

// original code
void sub_14008b790(void* node);
void sub_140062020(void* self, int a, int b);
void sub_1405f0550(void* obj);
std::uint64_t sub_1405d3270(int phase, float x, float y, int flags);
void sub_1405cd8e0(void* p);
bool sub_1405d57c0(void* p, void* str, int flag);
void sub_1405c0d60(const char* fmt, ...);
void sub_14032a580(void* p, std::uint32_t code, std::uint32_t down, std::uint32_t zero);
void sub_1402b4bf0(void* p, void* a2, void* self);
bool sub_140545fb0(void* self, void* a2, void* self2);
void sub_1402fbe80(void* p, void* a2, void* self);
void sub_14010f7b0(void* p, void* a2, void* self);
void sub_14011f000(void* p, void* a2, void* self);
void sub_14018e5a0(void* p, void* a2, void* self);
void sub_14028d360(void* p, void* q, std::uint32_t b, std::uint32_t one);
void* sub_1405e9310(void* p, void* a2);
void sub_1405fb170(void* str);
void sub_140305160(const char* fmt, ...);
void sub_140088ca0(void* sig, void* variant);
void sub_1405c1c30(float v);
void sub_140327c40(void* out_pair, void* map, int key);
bool sub_1402fbb70(void* p, int key);
void sub_1402d5b40(void* p, int idx);
void sub_1405faf30(void* out, void* src, void* arg);
void sub_1405faaa0(void* out, void* src);
void sub_1402ce2b0(void* p, std::uint32_t flag);
std::uint32_t sub_1402ad230(void* p);
bool sub_1402f7930(void* p);
std::uint8_t sub_1402f7730(void* p);
void sub_1402f7790(void* out, void* p);
std::uint32_t sub_140061dd0(void* self);
void sub_14006d8d0(void* self);
void sub_14009cee0(void* out_pair, void* set, const int* key);
void sub_140622750(void* variant);                        // Variant destructor
void sub_1402d6f70(void* p, void* list);
void sub_1402e62b0(void* p, void* list);
int sub_1400eeb70();
void sub_1405f1340(void* p);
void sub_1405ed760(void* p, int v);
int sub_140357c40(void* cfg);
void sub_1405cf700(void* cfg, void* key, void* variant);
void sub_14011d390(void* p, int v);
void sub_140359370(void* p, int a, int b);
void sub_1400fbd40(void* p, int v);
void sub_1401060d0(void* p, int a, int b);
void sub_140061bf0(void* self);
void sub_14006b750(void* self, int which, int key, std::uint32_t down);
void sub_14006bc10(void* self, int id);
void sub_14006beb0(void* self, int id);

// lambda managers / invokers (original)
bool sub_140097da0(void* dst, const void* src, int op);
bool sub_140097de0(void* dst, const void* src, int op);
void sub_14009adc0(void* functor, void** arg, std::uint8_t* flag);
void sub_14009b140(void* functor);
void sub_14009b0a0(void* functor);
void sub_14009af30(void* functor, void** arg, std::uint8_t* flag);
std::uint32_t sub_1400a9ed0(void* functor);
void sub_1400a8a80(void* functor, std::uint8_t* flag);
bool sub_1400a2990(void* functor);
void sub_1400a8aa0(void* functor);
}

namespace gt::app {
namespace {

using Manager = bool (*)(void* dst, const void* src, int op);

// libstdc++ std::function: _Any_data (16 bytes), _M_manager, _M_invoker.
// `armed` lies past the 32 bytes the original code sees.
struct FnHolder {
    void* storage[2];
    Manager mgr;
    void* inv;
    bool armed = true;
    ~FnHolder() {
        if (armed && mgr != nullptr) mgr(this, this, 3);
    }
    void destroy_now() {
        armed = false;
        if (mgr != nullptr) mgr(this, this, 3);
    }
};

// std::__cxx11::string layout.
struct RawString {
    char* ptr;
    std::uint64_t len;
    union {
        std::uint64_t cap;
        char buf[16];
    };
};
static_assert(sizeof(RawString) == 0x20);

// Landing pad of a local std::string: _M_dispose on unwind.
struct StrGuard {
    RawString* s;
    bool armed = true;
    ~StrGuard() {
        if (armed) sub_140acf650(s);
    }
};

// Proton Variant (0x48 bytes): type, 24 data bytes (value at +0x10),
// std::string, onChanged signal pointer.
struct VariantRaw {
    std::int32_t type;
    std::uint8_t unknown_4[4];
    std::uint8_t data[24];
    RawString str;
    void* sig;
};
static_assert(sizeof(VariantRaw) == 0x48);
static_assert(offsetof(VariantRaw, str) == 0x20);
static_assert(offsetof(VariantRaw, sig) == 0x40);

struct VariantGuard {
    VariantRaw* v;
    bool armed = true;
    ~VariantGuard() {
        if (armed) sub_140622750(v);
    }
};

#define F(T, off) GB_FIELD(T, self, off)

}  // namespace

// ---------------------------------------------------------------------------
// 0x14006b440: reset of the input/key state.  Frees the int set at +0x113b8,
// sub_140062020(self,0,0), deletes the 0xf8-byte object at +0xc738, destroys
// the std::function at +0xc740, releases the 12 key slots and resets
// +0xcc06/+0xcc08.  Returns 0xffffffff00000000 in rax like the original.
std::uint64_t ResetInputState(char* self) {
    char* n = F(char*, 0x113c0);
    while (n != nullptr) {
        sub_14008b790(GB_FIELD(void*, n, 0x18));
        char* next = GB_FIELD(char*, n, 0x10);
        sub_140af1ff0(n, 0x28);
        n = next;
    }
    F(void*, 0x113c0) = nullptr;
    F(char*, 0x113c8) = self + 0x113b8;
    F(char*, 0x113d0) = self + 0x113b8;
    F(std::uint64_t, 0x113d8) = 0;
    sub_140062020(self, 0, 0);
    void* obj = F(void*, 0xc738);
    F(void*, 0xc738) = nullptr;
    if (obj != nullptr) {
        sub_1405f0550(obj);
        sub_140af1ff0(obj, 0xf8);
    }
    Manager m = F(Manager, 0xc750);
    F(std::uint8_t, 0xc760) = 0;
    if (m != nullptr) {
        m(self + 0xc740, self + 0xc740, 3);
        F(std::uint64_t, 0xc750) = 0;
        F(std::uint64_t, 0xc758) = 0;
    }
    const float c = GB_G(float, 0x140bbaca0);  // -10000.0f
    std::int64_t off = 0;
    for (std::int64_t i = 0; i != 12; ++i) {
        bool hit = F(std::uint8_t, 0x11448 + i) != 0;
        if (!hit) {
            const std::uint8_t* e = F(std::uint8_t*, 0x9b8) + off;
            hit = e[2] != 0 || e[0] != 0;
        }
        if (hit) {
            F(std::uint8_t, 0x11448 + i) = 0;
            sub_1405d3270(1, c, c, static_cast<int>(i));
        }
        off += 0x28;
    }
    F(std::uint8_t, 0xcc06) = 0;
    F(std::uint64_t, 0xcc08) = 0xffffffff00000000ull;
    return 0xffffffff00000000ull;
}

// ---------------------------------------------------------------------------
// 0x14006b5c0: step the asset index (+0xe14) through the vector<string> at
// +0x11430 by `delta`, wraps, reloads it via sub_1405d57c0 and logs
// "Failed asset: %s" on failure.
void CycleAsset(char* self, int delta) {
    char* end = F(char*, 0x11438);
    char* begin = F(char*, 0x11430);
    if (begin == end) return;
    const int n = static_cast<int>((end - begin) >> 5);
    const int sum = delta + F(std::int32_t, 0xe14);
    F(std::int32_t, 0xe14) = (sum + n) % n;
    sub_1405cd8e0(self + 0xe18);

    char* e = F(char*, 0x11430) + (static_cast<std::int64_t>(F(std::int32_t, 0xe14)) << 5);
    std::uint64_t cap = GB_FIELD(std::uint64_t, e, 8);
    const char* src = GB_FIELD(const char*, e, 0);
    RawString s;
    s.ptr = s.buf;
    StrGuard g{&s};
    std::uint64_t outlen;
    if (cap > 0xf) {
        char* p = static_cast<char*>(sub_140ad2550(&s, &cap, 0));
        s.ptr = p;
        s.cap = cap;
        if (cap == 0) {
            *p = *src;
            outlen = cap;
        } else if (cap + 1 == 0) {
            outlen = ~0ull;
        } else {
            std::memcpy(p, src, cap + 1);
            outlen = cap;
        }
    } else if (cap == 0) {
        s.buf[0] = *src;
        outlen = cap;
    } else {
        std::memcpy(s.buf, src, cap + 1);
        outlen = cap;
    }
    s.len = outlen;
    const bool ok = sub_1405d57c0(self + 0xe18, &s, 1);
    g.armed = false;
    if (s.ptr != s.buf) sub_140af1ff0(s.ptr, s.cap + 1);
    if (!ok) {
        char* e2 = F(char*, 0x11430) + (static_cast<std::int64_t>(F(std::int32_t, 0xe14)) << 5);
        sub_1405c0d60(GB_GP(const char, 0x140bbacc0), GB_FIELD(const char*, e2, 0));
    }
}

// ---------------------------------------------------------------------------
// 0x14006b750: movement key (0..3 = a/d/w/s, 4) -> input code for the
// controller at +0x3d60.
void ForwardMovementKey(char* self, int which, int key, std::uint32_t down) {
    std::uint32_t code;
    switch (static_cast<std::uint32_t>(which)) {
        case 0: code = key == 0x61 ? 0x41u : 500006u; break;
        case 1: code = key == 0x64 ? 0x44u : 500007u; break;
        case 2:
            code = 500004u;
            if (key != 0x40000052) {
                if (key > 0x40000052)
                    code = (static_cast<std::uint32_t>(key) & 0xfffffffbu) == 0x400000e0u ? 500013u : 0x20u;
                else
                    code = key == 0x77 ? 0x57u : 0x20u;
            }
            break;
        case 3: code = key == 0x73 ? 0x53u : 500005u; break;
        case 4: code = 500036u; break;
        default: return;
    }
    void* p = F(void*, 0x3d60);
    if (p == nullptr) return;
    sub_14032a580(p, code, static_cast<std::uint8_t>(down), 0);
}

// ---------------------------------------------------------------------------
// 0x14006b830: event dispatch to the active screen.
void DispatchToActiveScreen(char* self, void* a2) {
    void** fp = F(void**, 0xbd30);
    if (fp != nullptr && *fp != nullptr && F(std::uint8_t, 0xbd70) == 0) {
        sub_1402b4bf0(self + 0xbb38, a2, self);
        return;
    }
    if (F(std::uint8_t, 0x112e0) != 0 || F(std::uint8_t, 0x112e1) != 0) return;
    std::int32_t st = F(std::int32_t, 0xe08);
    if (st == 6) {
        if (F(std::uint8_t, 0xedbc) != 0) {
            if (sub_140545fb0(self, a2, self)) return;
            st = F(std::int32_t, 0xe08);
            if (st != 6) goto other;
        }
        {
            void** q = F(void**, 0xbab8);
            if (q != nullptr && *q != nullptr) return;
            if (F(void*, 0xb6e8) != nullptr) return;
            if (F(void*, 0xb980) != nullptr) return;
            char* r = F(char*, 0xba28);
            if (r != nullptr && GB_FIELD(std::uint8_t, r, 0x1b9) != 0) return;
            if (F(void*, 0xba30) != nullptr) return;
            sub_1402fbe80(self + 0xc778, a2, self);
            return;
        }
    }
other:
    if (st == 1) {
        sub_14010f7b0(self + 0xd4e0, a2, self);
        st = F(std::int32_t, 0xe08);
    }
    if (st == 3) {
        sub_14011f000(self + 0xdaf8, a2, self);
        st = F(std::int32_t, 0xe08);
    }
    if (st == 5) sub_14018e5a0(self + 0x11020, a2, self);
}

// ---------------------------------------------------------------------------
// 0x14006b9c0
void OpenWorldMenuIfIdle(char* self) {
    if (F(std::int32_t, 0xe08) != 6) return;
    void** q = F(void**, 0xbab8);
    if (q != nullptr && *q != nullptr) return;
    void** p = F(void**, 0xbd30);
    if (p != nullptr && *p != nullptr && F(std::uint8_t, 0xbd70) == 0) return;
    if (F(void*, 0xd648) != nullptr) return;
    if (F(void*, 0xb6e8) != nullptr) return;
    if (F(void*, 0xb980) != nullptr) return;
    char* r = F(char*, 0xba28);
    if (r != nullptr && GB_FIELD(std::uint8_t, r, 0x1b9) != 0) return;
    if (F(void*, 0xba30) != nullptr) return;
    if (F(std::uint8_t, 0xedbc) == 0) return;
    sub_14028d360(self + 0xbaa8, self + 0xec78, F(std::uint8_t, 0xf160), 1);
    std::uint8_t flag = 0;
    if (F(void*, 0xb5b8) == nullptr) sub_140b99cb0();
    reinterpret_cast<void (*)(void*, std::uint8_t*)>(F(void*, 0xb5c0))(self + 0xb5a8, &flag);
}

// ---------------------------------------------------------------------------
// 0x14006bab0
void* FindInScreens(char* self, void* a2) {
    void* c = F(void*, 0xc890);
    if (c != nullptr) {
        void* r = sub_1405e9310(c, a2);
        if (r != nullptr) return r;
    }
    c = F(void*, 0xe640);
    if (c != nullptr) {
        void* r = sub_1405e9310(c, a2);
        if (r != nullptr) return r;
    }
    void* r = F(void*, 0xc298);
    if (r != nullptr) return sub_1405e9310(r, a2);
    return r;
}

// ---------------------------------------------------------------------------
// 0x14006bb20: set the hide flag (+0xe04) and update the four GUI entities
// named by the table at 0x140bbc5e0 through the original lambda.
void SetHideMode(char* self, std::uint8_t v) {
    FnHolder f{{self, nullptr}, GB_G(Manager, 0x140bbc650), reinterpret_cast<void*>(&sub_14009adc0)};
    if (F(std::uint8_t, 0xe04) == v) {
        f.armed = false;
        sub_140097da0(&f, &f, 3);
        return;
    }
    F(std::uint8_t, 0xe04) = v;
    const std::uint8_t nv = v ^ 1;
    Manager rax = &sub_140097da0;
    void** it = GB_GP(void*, 0x140bbc5e0);
    void** const stop = it + 4;
    do {
        void* val = *it;
        std::uint8_t b = nv;
        if (rax == nullptr) sub_140b99cb0();
        reinterpret_cast<void (*)(void*, void**, std::uint8_t*)>(f.inv)(&f, &val, &b);
        ++it;
        rax = f.mgr;
    } while (it != stop);
    f.armed = false;
    if (rax != nullptr) rax(&f, &f, 3);
}

// ---------------------------------------------------------------------------
// 0x14006bc10: admin hotkey 510001 "Toggling hide mode (admin only)".
std::uint32_t HandleHideModeHotkey(char* self, int id) {
    FnHolder f1{{self, nullptr}, GB_G(Manager, 0x140bbc680), reinterpret_cast<void*>(&sub_14009b140)};
    FnHolder f2{{nullptr, nullptr}, GB_G(Manager, 0x140bbc688), reinterpret_cast<void*>(&sub_14009b0a0)};
    FnHolder f3{{self, nullptr}, GB_G(Manager, 0x140bbc690), reinterpret_cast<void*>(&sub_14009af30)};
    std::uint32_t ret;
    if (id != 0x7c831) {
        ret = 0;
        f3.armed = false;
        sub_140097de0(&f3, &f3, 3);
    } else {
        RawString s;
        s.ptr = s.buf;
        std::uint64_t cap = 0x1f;
        {
            StrGuard g{&s};
            char* p = static_cast<char*>(sub_140ad2550(&s, &cap, 0));
            s.ptr = p;
            s.cap = cap;
            std::memcpy(p, GB_GP(const char, 0x140bbc660), 16);
            std::memcpy(p + 15, GB_GP(const char, 0x140bbc670), 16);
            const std::uint64_t L = cap;
            s.ptr[L] = 0;
            s.len = L;
            sub_1405fb170(&s);
            g.armed = false;
        }
        if (s.ptr != s.buf) sub_140af1ff0(s.ptr, s.cap + 1);

        const std::uint8_t old = F(std::uint8_t, 0xe04);
        F(std::uint8_t, 0xe04) = old == 0;
        const std::uint8_t flag = old != 0;
        void** it = GB_GP(void*, 0x140bbc5e0);
        void** const stop = it + 4;
        do {
            std::uint8_t b = flag;
            void* val = *it;
            if (f3.mgr == nullptr) sub_140b99cb0();
            reinterpret_cast<void (*)(void*, void**, std::uint8_t*)>(f3.inv)(&f3, &val, &b);
            ++it;
        } while (stop != it);
        if (f1.mgr == nullptr) sub_140b99cb0();
        reinterpret_cast<void (*)(void*)>(f1.inv)(&f1);
        ret = 1;
        f3.destroy_now();
    }
    f2.destroy_now();
    f1.destroy_now();
    return ret;
}

// ---------------------------------------------------------------------------
// 0x14006beb0: hotkeys 510004 (picture, not implemented), 510001 (hide mode),
// 510000 (toggle FPS).
void HandleDebugHotkey(char* self, int id) {
    if (id == 0x7c834) {
        sub_140305160(GB_GP(const char, 0x140bbace8));
        return;
    }
    if (id == 0x7c831) {
        sub_14006bc10(self, 0x7c831);
        return;
    }
    if (id != 0x7c830) return;
    sub_140305160(GB_GP(const char, 0x140bbad2c));
    std::uint8_t& b = F(std::uint8_t, 0x1b9);
    b ^= 1;
    if (b != 0) return;
    char* o = F(char*, 0xd600);
    float v;
    if (GB_FIELD(std::int32_t, o, 0) != 0) {
        v = static_cast<float>(static_cast<std::int64_t>(GB_FIELD(std::uint32_t, o, 0x10)));
    } else {
        char* sig = GB_FIELD(char*, o, 0x40);
        GB_FIELD(std::int32_t, o, 0) = 5;
        GB_FIELD(std::int32_t, o, 0x10) = 0;
        if (sig == nullptr) {
            v = 0.0f;
        } else {
            sub_140088ca0(GB_FIELD(void*, sig, 8), o);
            v = static_cast<float>(static_cast<std::int64_t>(GB_FIELD(std::uint32_t, o, 0x10)));
        }
    }
    sub_1405c1c30(v);
}

// ---------------------------------------------------------------------------
// 0x14006bf80: key down.  Keys flagged in the table at 0x140bbc420 (stride
// 24, byte +0x10) go into the std::map<int,int> at +0xcb58 (key -> action)
// with a per-action press counter at +0xcb88; the first press records the key
// at +0xcbc4 and forwards it to sub_14006b750.  The map insert is libstdc++'s
// inlined find + _M_emplace_hint_unique, mirrored branch by branch.
void HandleKeyDown(char* self, int a2, int key) {
    const std::int64_t idx = a2;
    const std::uint8_t dl = GB_GP(std::uint8_t, 0x140bbc420)[idx * 24 + 16];
    if (dl == 0) {
        if (a2 == 10) {
            if (sub_1402fbb70(self + 0xc778, 0xd)) {
                F(std::uint8_t, 0xcc04) = 1;
                F(std::int32_t, 0xcc00) = key;
            }
            return;
        }
        if (a2 > 10) {
            if (a2 == 13) sub_14006beb0(self, 0x7c830);
            return;
        }
        if (a2 == 5) {
            if (F(void*, 0xc298) == nullptr) return;
            if (F(std::uint8_t, 0xc360) != 0) return;
            if (F(std::uint8_t, 0xc361) != 0) return;
            if (F(void*, 0xc1a0) == nullptr) sub_140b99cb0();
            if (reinterpret_cast<int (*)(void*)>(F(void*, 0xc1a8))(self + 0xc190) != 0) return;
            if (F(std::uint8_t, 0xc4a8) != 0) return;
            std::uint64_t zero = 0;
            float out1[4];
            sub_1405faf30(out1, F(void*, 0xc2c0), &zero);
            void* q = F(void*, 0xc2a8);
            float x0 = out1[1];
            float x2 = F(float, 0xc35c);
            if (q != nullptr) {
                float out2[4];
                sub_1405faaa0(out2, q);
                x2 = x2 - out2[1];
            }
            const std::int32_t* gp = GB_G(std::int32_t*, 0x140d099b0);
            x2 = x2 + x0;
            const float c = F(float, 0xc31c);
            float lim = static_cast<float>(*gp);
            lim = lim - (c + c);
            sub_1402ce2b0(self + 0xc038, x2 >= lim);
            return;
        }
        const std::uint32_t k = static_cast<std::uint32_t>(a2 - 6);
        if (k > 3) return;
        if (F(void*, 0xc298) == nullptr) return;
        if (F(std::uint8_t, 0xc360) != 0) return;
        if (F(std::uint8_t, 0xc361) != 0) return;
        if (F(void*, 0xc1a0) == nullptr) sub_140b99cb0();
        if (reinterpret_cast<int (*)(void*)>(F(void*, 0xc1a8))(self + 0xc190) != 0) return;
        sub_1402d5b40(self + 0xc038, static_cast<int>(k));
        return;
    }

    char* const hdr = self + 0xcb60;
    char* const root = F(char*, 0xcb68);
    char* r15 = root;
    char* r8;
    char* node;
    std::uint8_t il = dl;
    std::int32_t ecx;
    const std::int32_t v = a2;
    struct Pair { void* first; char* second; } pr;

    if (root == nullptr) {
        node = static_cast<char*>(sub_140af2030(0x28));
        GB_FIELD(std::int32_t, node, 0x20) = key;
        GB_FIELD(std::int32_t, node, 0x24) = v;
        if (F(std::uint64_t, 0xcb80) != 0) {
            r8 = F(char*, 0xcb78);
            if (key > GB_FIELD(std::int32_t, r8, 0x20)) goto L_c12e;
        }
        goto L_c0ec;
    }
    {
        r8 = hdr;
        char* x = root;
        do {
            char* left = GB_FIELD(char*, x, 0x10);
            char* right = GB_FIELD(char*, x, 0x18);
            if (key > GB_FIELD(std::int32_t, x, 0x20)) {
                x = right;
            } else {
                r8 = x;
                x = left;
            }
        } while (x != nullptr);
    }
    if (r8 == hdr) goto L_c470;
    if (key >= GB_FIELD(std::int32_t, r8, 0x20)) return;
    r15 = self + 0xcb58;
    node = static_cast<char*>(sub_140af2030(0x28));
    GB_FIELD(std::int32_t, node, 0x20) = key;
    GB_FIELD(std::int32_t, node, 0x24) = v;
    if (key < GB_FIELD(std::int32_t, r8, 0x20)) goto L_c3b0;
    if (key <= GB_FIELD(std::int32_t, r8, 0x20)) goto L_c408;
    if (F(char*, 0xcb78) == r8) goto L_c13e;
    {
        char* nx = static_cast<char*>(sub_140aec260(r8));
        if (key >= GB_FIELD(std::int32_t, nx, 0x20)) {
            sub_140327c40(&pr, r15, key);
            r8 = pr.second;
            goto L_c45f;
        }
        if (GB_FIELD(char*, r8, 0x18) == nullptr) goto L_c13e;
        r8 = nx;
        goto L_c240;
    }
L_c3b0:
    if (F(char*, 0xcb70) == r8) goto L_c240;
    {
        char* pv = static_cast<char*>(sub_140aec1b0(r8));
        if (key <= GB_FIELD(std::int32_t, pv, 0x20)) {
            sub_140327c40(&pr, r15, key);
            r8 = pr.second;
            goto L_c45f;
        }
        if (GB_FIELD(char*, pv, 0x18) != nullptr) goto L_c240;
        r8 = pv;
        goto L_c12e;
    }
L_c470:
    node = static_cast<char*>(sub_140af2030(0x28));
    GB_FIELD(std::int32_t, node, 0x20) = key;
    GB_FIELD(std::int32_t, node, 0x24) = v;
    if (F(std::uint64_t, 0xcb80) != 0) {
        r8 = F(char*, 0xcb78);
        if (key > GB_FIELD(std::int32_t, r8, 0x20)) goto L_c12e;
    }
    r8 = r15;
    {
        std::uint8_t r9b;
        for (;;) {
            ecx = GB_FIELD(std::int32_t, r8, 0x20);
            char* nx = GB_FIELD(char*, r8, 0x18);
            r9b = 0;
            if (key < ecx) {
                nx = GB_FIELD(char*, r8, 0x10);
                r9b = dl;
            }
            if (nx == nullptr) break;
            r8 = nx;
        }
        if (r9b == 0) goto L_c125;
        if (r8 == F(char*, 0xcb70)) goto L_c12e;
        goto L_c0fc;
    }
L_c0ec:
    r8 = hdr;
    if (hdr == F(char*, 0xcb70)) goto L_c240;
L_c0fc:
    ecx = GB_FIELD(std::int32_t, sub_140aec1b0(r8), 0x20);
L_c125:
    if (key <= ecx) goto L_c408;
L_c12e:
    il = r8 == hdr;
    if (il != 0) goto L_c240;
L_c13e:
    il = key < GB_FIELD(std::int32_t, r8, 0x20);
L_c240:
    sub_140aecde0(il, node, r8, hdr);
    F(std::uint64_t, 0xcb80) += 1;
L_c26a: {
    const std::int32_t old = F(std::int32_t, 0xcb88 + idx * 4);
    F(std::int32_t, 0xcb88 + idx * 4) = old + 1;
    if (old != 0) return;
    F(std::int32_t, 0xcbc4 + idx * 4) = key;
    sub_14006b750(self, v, key, 1);
    return;
}
L_c408:
    sub_140af1ff0(node, 0x28);
    goto L_c26a;
L_c45f:
    if (r8 == nullptr) goto L_c408;
    il = (r8 == hdr) | (pr.first != nullptr);
    if (il != 0) goto L_c240;
    goto L_c13e;
}

// ---------------------------------------------------------------------------
// 0x14006c590: true when the world is idle (state 6, no dialogs/menus open)
// and the global at 0x140ded888 is null.  Returns the original eax.
std::uint64_t IsWorldIdle(char* self) {
    if (F(std::int32_t, 0xe08) != 6) return 0;
    void** q = F(void**, 0xbab8);
    if (q != nullptr && *q != nullptr) return 0;
    std::uint32_t r = sub_1402ad230(self + 0xbb38);
    if (static_cast<std::uint8_t>(r) != 0) return 0;
    if (F(void*, 0xd648) != nullptr) return r;
    if (F(void*, 0xb6e8) != nullptr) return r;
    if (F(void*, 0xb980) != nullptr) return r;
    char* p = F(char*, 0xba28);
    if (p != nullptr && GB_FIELD(std::uint8_t, p, 0x1b9) != 0) return r;
    if (F(void*, 0xba30) != nullptr) return r;
    if (F(void*, 0xc590) != nullptr) return r;
    r = static_cast<std::uint8_t>(r);
    if (sub_1402f7930(self + 0xc778)) return r;
    return GB_G(void*, 0x140ded888) == nullptr ? 1u : 0u;
}

// ---------------------------------------------------------------------------
// 0x1400655e0: native reply watch (GT_VERIFY_REPLY_WATCH diagnostics).
void UpdateReplyWatch(char* self, std::uint8_t a2) {
    const std::uint8_t old = F(std::uint8_t, 0xc973);
    FnHolder f0{{nullptr, nullptr}, GB_G(Manager, 0x140bbab28), reinterpret_cast<void*>(&sub_1400a9ed0)};
    FnHolder f1{{self, nullptr}, GB_G(Manager, 0x140bbab30), reinterpret_cast<void*>(&sub_1400a8a80)};
    FnHolder f2{{self, nullptr}, GB_G(Manager, 0x140bbab38), reinterpret_cast<void*>(&sub_1400a2990)};
    FnHolder f3{{self, nullptr}, GB_G(Manager, 0x140bbab40), reinterpret_cast<void*>(&sub_1400a8aa0)};
    std::uint8_t flag;
    std::uint32_t edi;
    if (a2 != 0 && (edi = F(std::uint32_t, 0xedc0)) != 0) {
        const std::uint32_t now = sub_1400a9ed0(&f0);
        if (edi + 500 >= now) {
            flag = 0;
            if (f1.mgr == nullptr) sub_140b99cb0();
            reinterpret_cast<void (*)(void*, std::uint8_t*)>(f1.inv)(&f1, &flag);
        } else {
            flag = 1;
            if (f1.mgr == nullptr) sub_140b99cb0();
            reinterpret_cast<void (*)(void*, std::uint8_t*)>(f1.inv)(&f1, &flag);
            const std::uint32_t t = F(std::uint32_t, 0xedc0);
            if (t != 0) {
                const std::uint32_t lim = t + 7000;
                if (f0.mgr == nullptr) sub_140b99cb0();
                if (lim < reinterpret_cast<std::uint32_t (*)(void*)>(f0.inv)(&f0)) {
                    if (f2.mgr == nullptr) sub_140b99cb0();
                    if (!reinterpret_cast<bool (*)(void*)>(f2.inv)(&f2)) {
                        if (f3.mgr == nullptr) sub_140b99cb0();
                        reinterpret_cast<void (*)(void*)>(f3.inv)(&f3);
                    }
                }
            }
        }
    } else {
        flag = 0;
        sub_1400a8a80(&f1, &flag);
    }

    const char* const watch = GB_GP(const char, 0x140bba421);  // "GT_VERIFY_REPLY_WATCH"
    if (getenv(watch) != nullptr) {
        const bool cur = F(std::uint8_t, 0xc973) != 0;
        const bool was = old != 0;
        if (cur != was) {
            const std::uint8_t r = sub_1402f7730(self + 0xc778);
            const std::uint32_t renderer = F(std::uint8_t, 0xc973) != 0;
            sub_140305160(GB_GP(const char, 0x140bba4a0), F(std::uint32_t, 0xedc0), renderer,
                          static_cast<std::uint32_t>(r), static_cast<std::uint32_t>(a2));
        }
    }
    if (getenv(watch) != nullptr && F(std::uint8_t, 0xc973) != 0 && F(std::int32_t, 0xc34) != 3) {
        std::uint32_t t[4];
        sub_1402f7790(t, self + 0xc778);
        std::uint32_t v = F(std::uint32_t, 0xc34);
        if (t[0] != 0 && t[2] != 0) {
            v |= t[1] == 0 ? 1u : 2u;
            F(std::uint32_t, 0xc34) = v;
        }
        if (v == 3) {
            const char* path = getenv(GB_GP(const char, 0x140bba4dd));  // "GT_VERIFY_REPLY_WARN_FILE"
            if (path != nullptr) {
                alignas(16) unsigned char ofs[0x400];
                sub_140ac0260(ofs, path, 16);
                struct OfsGuard {
                    void* o;
                    ~OfsGuard() { sub_140ac0ba0(o); }
                } og{ofs};
                sub_140aef060(ofs, GB_GP(const char, 0x140bba4f7));  // "SDK Blink visible0/1\n"
            }
            sub_140305160(GB_GP(const char, 0x140bba510), F(std::uint32_t, 0xedc0));
        }
    }
    f3.destroy_now();
    f2.destroy_now();
    f1.destroy_now();
    f0.destroy_now();
}

// ---------------------------------------------------------------------------
// 0x140065a60: leave the start screen into mode 0..3 (once, guarded by
// +0x220d).
void EnterStartupMode(char* self, int mode) {
    if (F(std::uint8_t, 0x220d) != 0) return;
    if (mode == 0) {
        F(std::int32_t, 0xe0c) = 3;
        F(std::uint8_t, 0x220d) = 1;
        const int t = sub_1400eeb70();
        void* o = F(void*, 0xeb8);
        F(std::int32_t, 0x2204) = t;
        sub_1405f1340(o);
        sub_1405ed760(F(void*, 0xeb8), 0);
        char* const cfg = self + 0xd5a8;
        const int n = sub_140357c40(cfg);
        VariantRaw var;
        var.str.buf[0] = 0;
        var.str.ptr = var.str.buf;
        RawString key;
        std::memcpy(key.buf, "swearFil", 8);
        var.str.len = 0;
        var.sig = nullptr;
        var.type = 5;
        GB_FIELD(std::int32_t, &var, 0x10) = 1;
        key.ptr = key.buf;
        std::memcpy(key.buf + 7, "lter", 4);
        key.buf[11] = 0;
        key.len = 11;
        {
            VariantGuard vg{&var};
            StrGuard sg{&key};
            sub_1405cf700(cfg, &key, &var);
            sg.armed = false;
            vg.armed = false;
        }
        if (key.ptr != key.buf) sub_140af1ff0(key.ptr, key.cap + 1);
        sub_140622750(&var);
        if (n > 0) {
            F(std::int32_t, 0xe08) = 3;
            sub_14011d390(self + 0xdaf8, 1);
        } else {
            F(std::int32_t, 0xe08) = 9;
            sub_140359370(self + 0xd3c0, 0, 1);
        }
        return;
    }
    if (mode == 1) {
        F(std::int32_t, 0xe0c) = 1;
        F(std::uint8_t, 0x220d) = 1;
        const int t = sub_1400eeb70();
        void* o = F(void*, 0xeb8);
        F(std::int32_t, 0x2204) = t;
        sub_1405f1340(o);
        sub_1405ed760(F(void*, 0xeb8), 0);
        F(std::int32_t, 0xe08) = 1;
        sub_1401060d0(self + 0xd4e0, 1, 1);
        return;
    }
    if (mode == 2) {
        F(std::int32_t, 0xe0c) = 2;
        F(std::uint8_t, 0x220d) = 1;
        const int t = sub_1400eeb70();
        void* o = F(void*, 0xeb8);
        F(std::int32_t, 0x2204) = t;
        sub_1405f1340(o);
        sub_1405ed760(F(void*, 0xeb8), 0);
        F(std::int32_t, 0xe08) = 2;
        sub_1400fbd40(self + 0xd318, 1);
        return;
    }
    F(std::uint8_t, 0x220d) = 1;
    const int t = sub_1400eeb70();
    void* o = F(void*, 0xeb8);
    F(std::int32_t, 0x2204) = t;
    sub_1405f1340(o);
    sub_1405ed760(F(void*, 0xeb8), 0);
    if (mode == 3) sub_140061bf0(self);
}

namespace {

// Inlined std::set<int>::insert(first, last) of the set at `src_hdr` into
// the set at +0x113b0 (header +0x113b8); `flag` is the nonzero byte the
// original passes as insert_left.
void MergeKeySet(char* self, char* src_hdr, std::uint8_t flag, bool cmp_greater_form) {
    (void)cmp_greater_form;  // both original loops compare signed key < node key
    char* const T = self + 0x113b8;
    for (char* n = GB_FIELD(char*, src_hdr, 0x10); n != src_hdr;
         n = static_cast<char*>(sub_140aec260(n))) {
        const std::int32_t k = GB_FIELD(std::int32_t, n, 0x20);
        char* pos;
        std::uint8_t il;
        std::int32_t ek;
        if (F(std::uint64_t, 0x113d8) != 0) {
            pos = F(char*, 0x113d0);
            if (k > GB_FIELD(std::int32_t, pos, 0x20)) goto L_e4c;
        }
        {
            char* x = F(char*, 0x113c0);
            if (x == nullptr) {
                if (F(char*, 0x113c8) != T) {
                    char* pv = static_cast<char*>(sub_140aec1b0(T));
                    if (k <= GB_FIELD(std::int32_t, pv, 0x20)) continue;
                }
                pos = T;
                il = flag;
                goto L_e58;
            }
            std::uint8_t left;
            for (;;) {
                pos = x;
                ek = GB_FIELD(std::int32_t, pos, 0x20);
                char* nx = GB_FIELD(char*, pos, 0x18);
                left = 0;
                if (k < ek) {
                    nx = GB_FIELD(char*, pos, 0x10);
                    left = flag;
                }
                if (nx == nullptr) break;
                x = nx;
            }
            if (left != 0) {
                if (F(char*, 0x113c8) == pos) goto L_e4c;
                ek = GB_FIELD(std::int32_t, sub_140aec1b0(pos), 0x20);
            }
            if (k <= ek) continue;
        }
    L_e4c:
        il = flag;
        if (pos != T) il = k < GB_FIELD(std::int32_t, pos, 0x20);
    L_e58: {
        char* z = static_cast<char*>(sub_140af2030(0x28));
        GB_FIELD(std::int32_t, z, 0x20) = GB_FIELD(std::int32_t, n, 0x20);
        sub_140aecde0(il, z, pos, T);
        F(std::uint64_t, 0x113d8) = F(std::uint64_t, 0x113d8) + 1;
    }
    }
}

void InitEmptyString(RawString& s) {
    s.ptr = s.buf;
    s.buf[0] = 0;
    s.len = 0;
}

// Proton Variant::operator= as inlined in the original: type, 24 data
// bytes, string assign, then the onChanged signal.
void AssignVariant(VariantRaw* dst, const VariantRaw* src) {
    dst->type = src->type;
    std::memcpy(dst->data, src->data, 24);
    sub_140ad2440(&dst->str, &src->str);
    char* sig = static_cast<char*>(dst->sig);
    if (sig != nullptr) sub_140088ca0(GB_FIELD(void*, sig, 8), dst);
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x140065d20: on a focus change (sub_140061dd0) re-collects the held keys
// (key sets +0xcaf8/+0xcb28 and the SDL keyboard state for the 12 keys at
// 0x140bba980) into the set at +0x113b0 and replays the 12 touch slots as
// VariantList(1.0f, vec2, slot) events, then sub_14006d8d0 and
// sub_140062020(self,0,0).
void RefreshHeldInput(char* self) {
    const std::uint32_t eax = sub_140061dd0(self);
    const std::uint8_t bpl = static_cast<std::uint8_t>(eax);
    const std::uint8_t prev = F(std::uint8_t, 0x113ad);
    if (bpl != 0 && prev == 0) {
        MergeKeySet(self, self + 0xcb00, bpl, false);
        MergeKeySet(self, self + 0xcb30, bpl, true);

        const std::uint8_t* state = SDL_GetKeyboardState(nullptr);
        const std::int32_t* kp = GB_GP(const std::int32_t, 0x140bba980);
        const std::int32_t* const kend = kp + 12;
        do {
            int key = *kp;
            const int sc = SDL_GetScancodeFromKey(key);
            ++kp;
            if (state[static_cast<std::int64_t>(sc)] != 0) {
                unsigned char out[16];
                sub_14009cee0(out, self + 0x113b0, &key);
            }
        } while (kp != kend);

        std::uint8_t* r13 = reinterpret_cast<std::uint8_t*>(self + 0xc380);
        std::int64_t r12 = 0;
        for (std::int64_t i = 0; i != 12; ++i, r12 += 0x28, r13 += 0x18) {
            const char* e = F(char*, 0x9b8) + r12;
            if (F(std::uint8_t, 0x11448 + i) == 0 && GB_FIELD(std::uint8_t, e, 2) == 0) continue;
            F(std::uint8_t, 0x113e0 + i) = 1;

            VariantRaw t40, t90, te0;
            VariantRaw list[8];
            InitEmptyString(t40.str);
            t40.sig = nullptr;
            t40.type = 1;
            GB_FIELD(float, &t40, 0x10) = 1.0f;
            InitEmptyString(t90.str);
            t90.sig = nullptr;
            t90.type = 3;
            GB_FIELD(std::uint64_t, &t90, 0x10) = GB_FIELD(std::uint64_t, e, 4);
            InitEmptyString(te0.str);
            te0.sig = nullptr;
            te0.type = 5;
            GB_FIELD(std::int32_t, &te0, 0x10) = static_cast<std::int32_t>(i);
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
            } tg{&t40, &t90, &te0};
            struct ListGuard {
                VariantRaw* l;
                bool armed = true;
                ~ListGuard() {
                    if (armed)
                        for (int j = 7; j >= 0; --j) sub_140622750(&l[j]);
                }
            } lg{list};

            list[0].type = 1;
            AssignVariant(&list[0], &t40);
            AssignVariant(&list[1], &t90);
            AssignVariant(&list[2], &te0);
            tg.armed = false;
            sub_140622750(&te0);
            sub_140622750(&t90);
            sub_140622750(&t40);
            if (*r13 != 0) sub_1402d6f70(self + 0xc038, list);
            sub_1402e62b0(self + 0xc698, list);
            lg.armed = false;
            for (int j = 7; j >= 0; --j) sub_140622750(&list[j]);
        }
    }
    if (bpl != 0 || prev != 0) sub_14006d8d0(self);
    F(std::uint8_t, 0x113ad) = bpl;
    sub_140062020(self, 0, 0);
}

#undef F

}  // namespace gt::app

GB_HOOK(0x14006b440, gt::app::ResetInputState)
GB_HOOK(0x14006b5c0, gt::app::CycleAsset)
GB_HOOK(0x14006b750, gt::app::ForwardMovementKey)
GB_HOOK(0x14006b830, gt::app::DispatchToActiveScreen)
GB_HOOK(0x14006b9c0, gt::app::OpenWorldMenuIfIdle)
GB_HOOK(0x14006bab0, gt::app::FindInScreens)
GB_HOOK(0x14006bb20, gt::app::SetHideMode)
GB_HOOK(0x14006bc10, gt::app::HandleHideModeHotkey)
GB_HOOK(0x14006beb0, gt::app::HandleDebugHotkey)
GB_HOOK(0x14006bf80, gt::app::HandleKeyDown)
GB_HOOK(0x14006c590, gt::app::IsWorldIdle)
GB_HOOK(0x1400655e0, gt::app::UpdateReplyWatch)
GB_HOOK(0x140065a60, gt::app::EnterStartupMode)
GB_HOOK(0x140065d20, gt::app::RefreshHeldInput)
