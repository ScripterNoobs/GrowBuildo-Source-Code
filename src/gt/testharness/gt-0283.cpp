// Batch gt-0283 (work/batches.json index 282): gt-app functions
// 0x14040c0b0..0x140410d50 (native verification harness, instrument/battle
// world helpers and their std::function managers/invokers).
//
//  * 0x14040c0b0  "Native last splice" scripted input check (phases 0..6,
//                 Dirt seed -> Cactus 331 -> Sandstone 333).
//  * 0x14040c7f0  writes "<value>\n" to the file <*base><suffix> with an
//                 inlined std::ofstream (peer handshake files).
//  * 0x14040cc40  rebuilds the battle spawn index maps at +0xf30/+0xf60/+0xf90
//                 and returns &obj->+0xf20.
//  * 0x14040d1e0  destroys the 23 std::function members (+0x8..+0x2c8) of the
//                 battle entry callback bundle.
//  * 0x14040d490  constructs that bundle (NativeWorldView::BattleEntryContext
//                 lambdas, see the typeinfo names of the managers below).
//  * 0x14040d970  NativeWorldView::InitializeBattleSpawn helper.
//  * 0x14040dd70  NativeWorldView::UpdateBattleHighScores helper.
//  * 0x14040de50  GT_VERIFY_INSTRUMENT_PEER / _RESTORED instrument check.
//  * 0x140410640..0x140410d50  std::function _M_manager / _M_invoke instances.
//
// Translated from out/cache/text.dis; Hex-Rays only used as a hint.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

extern "C" {
// runtime (original instances)
void* sub_140af2030(std::uint64_t n);                                       // operator new
void sub_140af1ff0(void* p, std::uint64_t n);                               // operator delete(sized)
[[noreturn]] void sub_140b99a80(const char* what);                          // __throw_out_of_range
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);                      // __throw_out_of_range_fmt
[[noreturn]] void sub_140b99a30(const char* what);                          // __throw_length_error
[[noreturn]] void sub_140b99940(const char* what);                          // __throw_logic_error
std::uint64_t strlen(const char* s);
void* memcpy(void* d, const void* s, std::uint64_t n);
char* getenv(const char* name);
float floorf(float v);
char* sub_140ad2550(gt::enet::RawString* s, std::uint64_t* cap, std::uint64_t old);  // _M_create
gt::enet::RawString* sub_140ad2390(gt::enet::RawString* s, const char* p, std::uint64_t n);  // _M_append
gt::enet::RawString* sub_140ad0ee0(gt::enet::RawString* s, const char* p);  // append(const char*)
void sub_140ad27c0(gt::enet::RawString* dst, gt::enet::RawString* src);      // string(string&&)
void sub_140acf650(gt::enet::RawString* s);                                  // _M_dispose
void sub_140075c40(gt::enet::RawString* s, const char* p, void* alloc);      // string(const char*)
void sub_140001770(gt::enet::RawString* out, std::uint32_t v);               // to_string(unsigned)
void sub_140085a30(gt::enet::RawString* out, const char* l, gt::enet::RawString* r);  // const char* + string
void sub_140077ea0(gt::enet::RawString* out, gt::enet::RawString* l, gt::enet::RawString* r);  // string&& + string&&
int sub_140087f20(const char* data, std::uint64_t size, std::uint64_t pos, std::uint64_t n1,
                  const char* s, std::uint64_t n2);                          // string compare helper
void sub_140ae79c0(void* ios);                                               // ios_base::ios_base()
void sub_140ae7a60(void* ios);                                               // ios_base::~ios_base()
void sub_140ae89c0(void* ios, void* sb);                                     // basic_ios::init
void sub_140ae8be0(void* ios, std::uint32_t state);                          // basic_ios::clear
void sub_140ab24b0(void* fb);                                                // basic_filebuf::basic_filebuf()
void sub_140ab2890(void* fb);                                                // basic_filebuf::~basic_filebuf()
void* sub_140ab0a60(void* fb, const char* name, std::uint32_t mode);         // basic_filebuf::open
void* sub_140ab0eb0(void* fb);                                               // basic_filebuf::close
void sub_140aa7310(void* bf);                                                // __basic_file::~__basic_file
void sub_140ace280(void* loc);                                               // locale::~locale
void sub_140ac0ba0(void* ofs);                                               // basic_ofstream::~basic_ofstream
void* sub_140a8cca0(void* os, std::int32_t v);                               // ostream::operator<<(int)
void* sub_140aeb180(void* os, const char* s, std::int64_t n);                // __ostream_insert
void* sub_140a8b4b0(void* os, char c);                                       // ostream::put
void sub_140abde70(void* ifs, gt::enet::RawString* name, std::uint32_t mode);  // basic_ifstream(const string&, mode)
void sub_140abe600(void* ifs);                                               // basic_ifstream::~basic_ifstream
void* sub_140a88260(void* is, void* v);                                      // istream::operator>>
void sub_140aecde0(bool insert_left, void* z, void* p, void* header);        // _Rb_tree_insert_and_rebalance
void* sub_140aec260(void* node);                                             // _Rb_tree_increment

// game code
char* sub_140008d50();                                                       // app singleton
void sub_1400111d0(void* app);                                               // app constructor
void sub_1402ce470(void* p);
void sub_1402ce540(void* p);
void sub_1402ce160(float* out, void* p);
void sub_1402cdf80(float* out, void* p, std::int64_t idx);
void sub_1400ed0b0(void* app, float x, float y);                             // pointer release
void sub_140061ac0(void* app, float x, float y);                             // pointer press
void sub_1405d3270(std::int32_t a, float x, float y, void* d);
std::int32_t sub_140744440(void* inv, std::int32_t item);                    // item count
void sub_1404078f0(void* cap, const char* why);                              // last-splice failure lambda
void sub_140407e30(void* cap, const char* why);                              // instrument failure lambda
void sub_1405c0d60(const char* fmt, ...);                                    // log printf
void sub_140305160(const char* fmt, ...);                                    // printf
float sub_1409d2380(float x, float y);                                       // hypotf
void sub_1401d0bb0(void* self, void* world);
void sub_140248c20(void* node);                                              // _Rb_tree::_M_erase
void sub_140244010(void* node);                                              // _Rb_tree::_M_erase
void sub_140248dd0(void* node);                                              // _Rb_tree::_M_erase
char* sub_14024a880(void* tree, void* hint, void* args);                     // _M_emplace_hint_unique
char* sub_14024abc0(void* tree, void* hint, void* args);                     // _M_emplace_hint_unique
char* sub_140250bb0(void* tree, void* hint, void* args);                     // _M_emplace_hint_unique
void sub_140270400(void* out_pair, void* tree, void* hint, std::uint32_t key);  // _M_get_insert_hint_unique_pos
void sub_14040c7f0(const char* const* base, const char* suffix, std::int32_t value);
char* sub_14040cc40(char* self, char* world);
void sub_14040d1e0(char* bundle);
char* sub_14040d490(char* bundle, char* self, char* world, void* fn);
void* sub_140834080(void* fn);
void sub_1407cd190(void* a, void* b);
[[noreturn]] void sub_140b99cb0();                                           // __throw_bad_function_call
std::uint32_t sub_1405ccfa0(std::uint32_t a);
std::uint64_t sub_14077cc00(void* p, std::uint32_t kind);

// std::function managers / invokers referenced by the bundle constructor
void sub_140410860();
void sub_140410850();
void sub_1404108a0();
void sub_140410890();
void sub_140410910();
void sub_140410920();
void sub_140410960();
void sub_140410970();
void sub_1404109b0();
void sub_1404109c0();
void sub_140410a00();
void sub_140410a40();
void sub_140410a50();
void sub_140410a90();
void sub_140410ad0();
void sub_140410b10();
void sub_140410b80();
void sub_140410bc0();
void sub_140410c00();
void sub_140410c40();
void sub_140410c70();
void sub_140410c90();
void sub_140410cd0();
void sub_140410d10();
void sub_140410d50();
void sub_140410d90();
void sub_140410dc0();
void sub_140410de0();
void sub_140410e10();
void sub_140410e40();
void sub_140410e70();
void sub_140411120();
void sub_140411250();
void sub_1404112c0();
void sub_140411340();
void sub_1404113c0();
void sub_140411430();
void sub_140411720();
void sub_1404117b0();
void sub_140411c50();
void sub_140411c60();
void sub_140411c70();
void sub_140411d00();
void sub_140411d20();
}

namespace gt::testharness {

using gt::enet::RawString;

namespace {

template <class T>
inline T& F(const void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

#define GBS(VA) GB_GP(const char, VA)

// libstdc++ std::function manager signature (op 3 == __destroy_functor).
using FnMgr = void (*)(void* dest, void* src, int op);
using FnInv1 = void (*)(void* any, void* arg);

// std::string local: disposed with the original _M_dispose while `live`.
struct LocalStr {
    RawString s;
    bool live = false;
    LocalStr() { s.p = s.buf; }
    ~LocalStr() {
        if (live) sub_140acf650(&s);
    }
    void Dispose() {
        live = false;
        sub_140acf650(&s);
    }
    LocalStr(const LocalStr&) = delete;
    LocalStr& operator=(const LocalStr&) = delete;
};

// Inline basic_string::_M_dispose().
inline void InlineDispose(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// Lazily constructed application singleton (pointer variable reached
// through the .refptr slot at 0x140d04b70); delete on constructor unwind.
struct DeleteGuard {
    void* p;
    std::uint64_t n;
    ~DeleteGuard() {
        if (p != nullptr) sub_140af1ff0(p, n);
    }
};
inline char* App() {
    char* app = static_cast<char*>(*GB_G(void**, 0x140d04b70));
    if (app == nullptr) {
        app = static_cast<char*>(sub_140af2030(0x115f0));
        {
            DeleteGuard g{app, 0x115f0};
            sub_1400111d0(app);
            g.p = nullptr;
        }
        *GB_G(void**, 0x140d04b70) = app;
    }
    return app;
}

// std::map<int, ...> lower_bound with signed int keys at node+0x20.
inline char* LowerBoundI32(char* header, char* root, std::int32_t key) {
    char* y = header;
    char* x = root;
    while (x != nullptr) {
        if (key > F<std::int32_t>(x, 0x20)) {
            x = F<char*>(x, 0x18);
        } else {
            y = x;
            x = F<char*>(x, 0x10);
        }
    }
    return y;
}
inline char* FindI32(char* header, std::int32_t key) {
    char* y = LowerBoundI32(header, F<char*>(header, 0x8), key);
    if (y == header || key < F<std::int32_t>(y, 0x20)) return nullptr;
    return y;
}

// Same with unsigned keys.
inline char* LowerBoundU32(char* header, char* root, std::uint32_t key) {
    char* y = header;
    char* x = root;
    while (x != nullptr) {
        if (F<std::uint32_t>(x, 0x20) < key) {
            x = F<char*>(x, 0x18);
        } else {
            y = x;
            x = F<char*>(x, 0x10);
        }
    }
    return y;
}

constexpr float kNeg100 = -100.0f;

}  // namespace

// ---------------------------------------------------------------------------
// 0x14040c0b0 (1855 bytes): "Native last splice" scripted input check.
// Returns 1 when finished (PASS), 0 while running, -1 on failure.
std::int32_t sub_14040c0b0(char* a) {
    // players.at(local id)
    char* hdr = a + 0xed78;
    char* root = F<char*>(a, 0xed80);
    if (root == nullptr) sub_140b99a80(GBS(0x140c47967));  // "map::at"
    std::int32_t key = F<std::int32_t>(a, 0xedb8);
    char* node = LowerBoundI32(hdr, root, key);
    if (node == hdr || key < F<std::int32_t>(node, 0x20)) sub_140b99a80(GBS(0x140c47967));

    std::uint32_t now;
    if (F<std::uint8_t>(sub_140008d50(), 0x1e4) != 0)
        now = F<std::uint32_t>(sub_140008d50(), 0x1cc);
    else
        now = F<std::uint32_t>(sub_140008d50(), 0x1d4);

    char* cap = a;  // lambda capture [this]
    if (F<std::int32_t>(a, 0xc18) != 1) {
        F<std::uint32_t>(a, 0xc20) = now;
        std::uint64_t begin = F<std::uint64_t>(a, 0xc00);
        F<std::uint64_t>(a, 0xc18) = 1;
        if (begin != F<std::uint64_t>(a, 0xc08)) F<std::uint64_t>(a, 0xc08) = begin;
        sub_1402ce470(a + 0xc038);
    }
    std::uint32_t phase = F<std::uint32_t>(a, 0xc1c);
    if (phase == 6) return 1;
    std::uint32_t dt = now - F<std::uint32_t>(a, 0xc20);
    F<std::uint32_t>(a, 0xdcc) = now;

    auto fail = [a](const char* why) -> std::int32_t {
        std::int64_t obs = (F<std::int64_t>(a, 0xc08) - F<std::int64_t>(a, 0xc00)) >> 2;
        sub_1405c0d60(GBS(0x140c47600), F<std::uint32_t>(a, 0xc1c), obs,
                      static_cast<std::uint32_t>(F<std::uint8_t>(a, 0xcc06)), F<std::uint32_t>(a, 0xebe8), why);
        return -1;
    };

    if (dt > 0x2710) {
        sub_1400ed0b0(a, kNeg100, kNeg100);
        return fail(GBS(0x140c48560));  // "input/server confirmation timeout"
    }
    char* inv = a + 0xeba8;
    switch (phase) {
        case 0: {
            if (dt > 0x257) {
                float v[2];
                sub_1402ce160(v, a + 0xc038);
                sub_140061ac0(a, v[0], v[1]);
                F<std::uint32_t>(a, 0xc20) = now;
                F<std::uint32_t>(a, 0xc1c) = 1;
            }
            return 0;
        }
        case 1: {
            if (dt <= 0xc7) return 0;
            float v[2];
            sub_1402ce160(v, a + 0xc038);
            std::int32_t* h = GB_G(std::int32_t*, 0x140d099b0);
            float x = v[0];
            sub_1405d3270(2, x, static_cast<float>(*h) * 0.35f, nullptr);
            sub_1400ed0b0(a, x, static_cast<float>(*h) * 0.35f);
            F<std::uint32_t>(a, 0xc20) = now;
            F<std::uint32_t>(a, 0xc1c) = 2;
            return 0;
        }
        case 2: {
            if (dt <= 0xc7) return 0;
            if (sub_140744440(inv, 3) != 1) {
                sub_1404078f0(&cap, GBS(0x140c48588));  // "requires exactly one actual Dirt seed"
                return -1;
            }
            char* e = F<char*>(a, 0xebb8);
            char* b = F<char*>(a, 0xebb0);
            char* it = b;
            while (it != e && F<std::uint16_t>(it, 0) != 3) it += 4;
            if (it == e) {
                sub_1404078f0(&cap, GBS(0x140c485ae));  // "Dirt seed absent"
                return -1;
            }
            float v[2];
            sub_1402cdf80(v, a + 0xc038, (it - b) >> 2);
            float x = v[0];
            float y = v[1];
            sub_140061ac0(a, x, y);
            sub_1400ed0b0(a, x, y);
            F<std::uint32_t>(a, 0xc20) = now;
            F<std::uint32_t>(a, 0xc1c) = 3;
            return 0;
        }
        case 3: {
            if (dt <= 0xc7) return 0;
            if (F<std::int32_t>(a, 0xebe8) != 3) {
                F<std::uint8_t>(a, 0x11448) = 0;
                sub_1405d3270(1, kNeg100, kNeg100, nullptr);
                return fail(GBS(0x140c485bf));  // "actual seed selection"
            }
            sub_1402ce540(a + 0xc038);
            F<std::uint32_t>(a, 0xc20) = now;
            F<std::uint32_t>(a, 0xc1c) = 4;
            return 0;
        }
        case 4: {
            if (dt <= 0x257) return 0;
            if (F<std::uint8_t>(node, 0x2f1) == 0) return 0;
            char* tb = F<char*>(a, 0xec98);
            std::int64_t bytes = F<char*>(a, 0xeca0) - tb;
            std::uint64_t cnt = static_cast<std::uint64_t>(bytes >> 3) * 0xef7bdef7bdef7bdfull;
            F<std::uint32_t>(a, 0xc24) = static_cast<std::uint32_t>(cnt);
            std::uint64_t idx;
            if (bytes == 0) {
                idx = 0;
            } else {
                float py = F<float>(node, 0x54);
                float px = F<float>(node, 0x50);
                float best = 96.0f;
                std::uint64_t i = 0;
                do {
                    std::uint32_t ii = static_cast<std::uint32_t>(i);
                    char* t = tb + i * 0xf8;
                    std::uint16_t w = F<std::uint16_t>(t, 0);
                    float dy = static_cast<float>(static_cast<std::int32_t>((w >> 8) << 5)) - py;
                    float dx = static_cast<float>(static_cast<std::int32_t>((w & 0xff) << 5)) - px;
                    float d = sub_1409d2380(dx, dy);
                    if (F<std::uint16_t>(t, 0x14) == 0x14b && best > d) {
                        F<std::uint32_t>(a, 0xc24) = ii;
                        best = d;
                    }
                    i = static_cast<std::uint32_t>(ii + 1);
                } while (i < cnt);
                idx = F<std::uint32_t>(a, 0xc24);
            }
            if (idx == cnt) {
                sub_1404078f0(&cap, GBS(0x140c485d5));  // "nearby immature Cactus absent"
                return -1;
            }
            std::uint16_t w = F<std::uint16_t>(tb + idx * 0xf8, 0);
            float scale = F<float>(a, 0x3ca0);
            float ty = static_cast<float>(static_cast<std::int32_t>(w >> 8));
            float tx = static_cast<float>(static_cast<std::int32_t>(w & 0xff));
            float yy = ty * 32.0f + 16.0f - F<float>(a, 0x3cc4);
            float xx = 32.0f * tx + 16.0f - F<float>(a, 0x3cc0);
            sub_140061ac0(a, scale * xx, yy * scale);
            F<std::uint32_t>(a, 0xc20) = now;
            F<std::uint32_t>(a, 0xc1c) = 5;
            return 0;
        }
        case 5: {
            if (F<std::uint64_t>(a, 0xc08) == F<std::uint64_t>(a, 0xc00)) return 0;
            sub_1400ed0b0(a, kNeg100, kNeg100);
            std::int32_t* d = F<std::int32_t*>(a, 0xc00);
            std::int32_t r = 0;
            if (F<char*>(a, 0xc08) - reinterpret_cast<char*>(d) != 8 || d[0] != 1 || d[1] != 0x12 ||
                (r = sub_140744440(inv, 3)) != 0) {
                F<std::uint8_t>(a, 0x11448) = 0;
                sub_1405d3270(1, kNeg100, kNeg100, nullptr);
                return fail(GBS(0x140c485f8));  // "case13 must rebuild to Fist while retaining gesture"
            }
            char* tb = F<char*>(a, 0xec98);
            std::uint64_t n = static_cast<std::uint64_t>((F<char*>(a, 0xeca0) - tb) >> 3) * 0xef7bdef7bdef7bdfull;
            std::uint64_t i = F<std::uint32_t>(a, 0xc24);
            if (i >= n) sub_140b99ad0(GBS(0x140c47d90), i, n);  // vector::_M_range_check
            if (F<std::uint16_t>(tb + i * 0xf8, 0x14) != 0x14d) return r;
            sub_140305160(GBS(0x140c48630));  // "Native last splice: ... PASS"
            sub_1402ce470(a + 0xc038);
            F<std::uint32_t>(a, 0xc1c) = 6;
            return 1;
        }
        default:
            return 0;
    }
}

// ---------------------------------------------------------------------------
// 0x14040c7f0 (1102 bytes): { std::ofstream f(std::string(*base) + suffix);
// f << value << '\n'; } with the ofstream constructor/destructor inlined.
void sub_14040c7f0(const char* const* base, const char* suffix, std::int32_t value) {
    const char* src = *base;
    LocalStr s1;
    LocalStr s2;
    if (src == nullptr) sub_140b99940(GBS(0x140c486d0));  // "basic_string: construction from null is not valid"
    std::uint64_t len = strlen(src);
    {
        std::uint64_t t = len;
        char* p = s1.s.buf;
        if (len > 0xf) {
            p = sub_140ad2550(&s1.s, &t, 0);
            s1.s.p = p;
            s1.s.cap = t;
            memcpy(p, src, len);
            len = t;
        } else if (len == 1) {
            p[0] = src[0];
        } else if (len != 0) {
            memcpy(p, src, len);
        }
        s1.s.p[len] = 0;
        s1.s.n = len;
    }
    s1.live = true;
    std::uint64_t slen = strlen(suffix);
    if (0x7ffffffffffffffeull - s1.s.n < slen) sub_140b99a30(GBS(0x140c48702));  // "basic_string::append"
    RawString* r = sub_140ad2390(&s1.s, suffix, slen);
    // std::string(std::string&&)
    s2.s.p = s2.s.buf;
    if (r->p == r->buf) {
        std::uint32_t c = static_cast<std::uint32_t>(r->n + 1) & 0x3f;
        for (std::uint32_t i = 0; i < c; ++i) s2.s.buf[i] = r->buf[i];
    } else {
        s2.s.p = r->p;
        s2.s.cap = r->cap;
    }
    s2.s.n = r->n;
    r->p = r->buf;
    r->buf[0] = 0;
    r->n = 0;
    s2.live = true;

    // std::ofstream at B (basic_ios virtual base at B+0xd8).
    alignas(16) char B[0x1e0];
    char* ios = B + 0xd8;
    char* vt_ios = GB_G(char*, 0x140d092a0) + 0x10;
    char* vtt = GB_G(char*, 0x140d07df0);
    char* vtt1 = F<char*>(vtt, 0x8);
    char* vtt2 = F<char*>(vtt, 0x10);
    char* vt_ofs = GB_G(char*, 0x140d08ef0);
    struct Guard {
        char* B;
        char* ios;
        char* vt_ios;
        char* vtt1;
        char* vtt2;
        int stage;
        ~Guard() {
            if (stage == 3) {
                sub_140ac0ba0(B);
                return;
            }
            if (stage == 2) sub_140ab2890(B + 8);
            if (stage >= 1) {
                F<char*>(B, 0) = vtt1;
                F<char*>(B + F<std::int64_t>(vtt1, -0x18), 0) = vtt2;
                F<char*>(ios, 0) = vt_ios;
                sub_140ae7a60(ios);
            }
        }
    } g{B, ios, vt_ios, vtt1, vtt2, 0};
    sub_140ae79c0(ios);
    g.stage = 1;
    F<std::uint64_t>(ios, 0xe8) = 0;
    F<std::uint64_t>(ios, 0xf0) = 0;
    F<std::uint64_t>(ios, 0xf8) = 0;
    F<std::uint64_t>(ios, 0x100) = 0;
    F<std::uint64_t>(ios, 0xd8) = 0;
    F<char*>(ios, 0) = vt_ios;
    F<std::uint16_t>(ios, 0xe0) = 0;
    char* vb = B + F<std::int64_t>(vtt1, -0x18);
    F<char*>(B, 0) = vtt1;
    F<char*>(vb, 0) = vtt2;
    sub_140ae89c0(vb, nullptr);
    F<char*>(B, 0) = vt_ofs + 0x18;
    F<char*>(ios, 0) = vt_ofs + 0x40;
    sub_140ab24b0(B + 8);
    g.stage = 2;
    sub_140ae89c0(ios, B + 8);
    void* opened = sub_140ab0a60(B + 8, s2.s.p, 0x10);
    char* ios2 = B + F<std::int64_t>(F<char*>(B, 0), -0x18);
    if (opened == nullptr)
        sub_140ae8be0(ios2, F<std::uint32_t>(ios2, 0x20) | 4);
    else
        sub_140ae8be0(ios2, 0);
    g.stage = 3;
    s2.live = false;
    InlineDispose(&s2.s);
    s1.live = false;
    InlineDispose(&s1.s);

    char* os = static_cast<char*>(sub_140a8cca0(B, value));
    char nl = '\n';
    if (F<std::uint64_t>(os + F<std::int64_t>(F<char*>(os, 0), -0x18), 0x10) != 0)
        sub_140aeb180(os, &nl, 1);
    else
        sub_140a8b4b0(os, '\n');

    // ~basic_ofstream (inlined)
    g.stage = 0;
    F<char*>(ios, 0) = vt_ofs + 0x40;
    F<char*>(B, 0) = vt_ofs + 0x18;
    F<char*>(B, 8) = GB_G(char*, 0x140d08e90) + 0x10;
    try {
        sub_140ab0eb0(B + 8);
    } catch (...) {
    }
    sub_140aa7310(B + 0x50);
    F<char*>(B, 8) = GB_G(char*, 0x140d08f30) + 0x10;
    sub_140ace280(B + 0x40);
    F<char*>(B, 0) = vtt1;
    F<char*>(B + F<std::int64_t>(vtt1, -0x18), 0) = vtt2;
    F<char*>(ios, 0) = vt_ios;
    sub_140ae7a60(ios);
}

// ---------------------------------------------------------------------------
// 0x14040cc40 (1428 bytes): clears the maps at +0xf30/+0xf60/+0xf90 and
// rebuilds them from the world's id list (world+0x170..0x178); returns
// &self->+0xf20 (1 when more than one entry was indexed).
char* sub_14040cc40(char* a, char* w) {
    F<char*>(a, 0x10b8) = w;
    sub_1401d0bb0(a, w);
    for (char* n = F<char*>(a, 0xf40); n != nullptr;) {
        sub_140248c20(F<void*>(n, 0x18));
        char* l = F<char*>(n, 0x10);
        sub_140af1ff0(n, 0x30);
        n = l;
    }
    char* h1 = a + 0xf38;
    F<std::uint64_t>(a, 0xf40) = 0;
    F<char*>(a, 0xf48) = h1;
    F<char*>(a, 0xf50) = h1;
    F<std::uint64_t>(a, 0xf58) = 0;
    for (char* n = F<char*>(a, 0xf70); n != nullptr;) {
        sub_140244010(F<void*>(n, 0x18));
        char* l = F<char*>(n, 0x10);
        sub_140af1ff0(n, 0x30);
        n = l;
    }
    char* h2 = a + 0xf68;
    F<std::uint64_t>(a, 0xf70) = 0;
    F<char*>(a, 0xf78) = h2;
    F<char*>(a, 0xf80) = h2;
    F<std::uint64_t>(a, 0xf88) = 0;
    for (char* n = F<char*>(a, 0xfa0); n != nullptr;) {
        sub_140248dd0(F<void*>(n, 0x18));
        char* l = F<char*>(n, 0x10);
        sub_140af1ff0(n, 0x30);
        n = l;
    }
    std::int32_t* end = F<std::int32_t*>(w, 0x178);
    std::int32_t* p = F<std::int32_t*>(w, 0x170);
    char* h3 = a + 0xf98;
    F<std::uint64_t>(a, 0xfa0) = 0;
    F<char*>(a, 0xfa8) = h3;
    F<char*>(a, 0xfb0) = h3;
    F<std::uint64_t>(a, 0xfb8) = 0;
    F<std::uint32_t>(a, 0xf28) = 0;
    std::uint32_t counter = 1;
    if (p == end) {
        F<std::uint32_t>(a, 0xf20) = 0;
        return a + 0xf20;
    }
    for (; p != end; ++p) {
        std::int32_t k = *p;
        if (F<std::uint8_t>(a, 0xfd0) != 0 && k == F<std::int32_t>(a, 0xfd4)) continue;
        char* hA = a + 0x1b18;
        if (F<char*>(a, 0x1b20) == nullptr) continue;
        char* nA = LowerBoundI32(hA, F<char*>(a, 0x1b20), k);
        if (nA == hA || k < F<std::int32_t>(nA, 0x20)) continue;
        char* hB = w + 0x148;
        if (F<char*>(w, 0x150) == nullptr) continue;
        char* nB = LowerBoundI32(hB, F<char*>(w, 0x150), k);
        if (nB == hB || k < F<std::int32_t>(nB, 0x20)) continue;
        char* hC = a + 0x1090;
        if (F<char*>(a, 0x1098) == nullptr) sub_140b99a80(GBS(0x140c47967));  // "map::at"
        char* nC = LowerBoundI32(hC, F<char*>(a, 0x1098), k);
        if (nC == hC || k < F<std::int32_t>(nC, 0x20)) sub_140b99a80(GBS(0x140c47967));
        char* val = nC + 0x28;
        std::uint32_t k2 = F<std::uint32_t>(F<char*>(nA, 0x28), 0x15c8) - 0x230;

        // map<unsigned, pair<unsigned,unsigned>> at +0xf30: [counter]
        char* y = LowerBoundU32(h1, F<char*>(a, 0xf40), counter);
        if (y == h1 || counter < F<std::uint32_t>(y, 0x20)) {
            std::uint32_t* pk = &counter;
            y = sub_14024a880(a + 0xf30, y, &pk);
        }
        F<std::uint32_t>(y, 0x28) = k2;
        F<std::uint32_t>(y, 0x24) = counter + 1;

        // map<unsigned, T*> at +0xf60: [k2]
        y = LowerBoundU32(h2, F<char*>(a, 0xf70), k2);
        if (y == h2 || k2 < F<std::uint32_t>(y, 0x20)) {
            std::uint32_t* pk = &k2;
            y = sub_14024abc0(a + 0xf60, y, &pk);
        }
        F<char*>(y, 0x28) = val;

        // map<int, T*> at +0xf90: [k]
        y = LowerBoundI32(h3, F<char*>(a, 0xfa0), k);
        if (y == h3 || k < F<std::int32_t>(y, 0x20)) {
            std::int32_t* pk = &k;
            y = sub_140250bb0(a + 0xf90, y, &pk);
        }
        ++counter;
        F<char*>(y, 0x28) = val;
    }
    std::uint32_t n = counter;
    F<std::uint32_t>(a, 0xf20) = (n != 1) ? 1u : 0u;
    if (n <= 1) return a + 0xf20;
    std::uint32_t key = n - 1;
    char* y = LowerBoundU32(h1, F<char*>(a, 0xf40), key);
    if (y != h1 && !(key < F<std::uint32_t>(y, 0x20))) {
        F<std::uint32_t>(y, 0x24) = 0;
        return a + 0xf20;
    }
    char* z = static_cast<char*>(sub_140af2030(0x30));
    F<std::uint32_t>(z, 0x20) = key;
    {
        std::uint64_t zero = 0;
        __builtin_memcpy(z + 0x24, &zero, 8);
    }
    struct {
        char* first;
        char* second;
    } pos;
    sub_140270400(&pos, a + 0xf30, y, key);
    if (pos.second == nullptr) {
        sub_140af1ff0(z, 0x30);
        F<std::uint32_t>(pos.first, 0x24) = 0;
        return a + 0xf20;
    }
    bool left = pos.first != nullptr || pos.second == h1;
    if (!left) left = key < F<std::uint32_t>(pos.second, 0x20);
    sub_140aecde0(left, z, pos.second, h1);
    F<std::uint64_t>(a, 0xf58) += 1;
    F<std::uint32_t>(z, 0x24) = 0;
    return a + 0xf20;
}

// ---------------------------------------------------------------------------
// 0x14040d1e0 (681 bytes): destructor of the callback bundle: the 23
// std::function members at +0x2c8, +0x2a8, ..., +0x8 (reverse order).
void sub_14040d1e0(char* b) {
    for (std::uint32_t off = 0x2c8;; off -= 0x20) {
        FnMgr m = F<FnMgr>(b, off + 0x10);
        if (m != nullptr) m(b + off, b + off, 3);
        if (off == 0x8) break;
    }
}

// ---------------------------------------------------------------------------
// 0x14040d490 (1247 bytes): constructs the callback bundle for
// (self, world) and copies the std::function `fn` into slot +0x1e8.
char* sub_14040d490(char* b, char* a, char* w, void* fn) {
    sub_14040cc40(a, w);
    using V = void (*)();
    auto set = [b](std::uint32_t off, void* s0, void* s1, V mgr, V inv) {
        F<void*>(b, off) = s0;
        F<void*>(b, off + 0x8) = s1;
        F<V>(b, off + 0x10) = mgr;
        F<V>(b, off + 0x18) = inv;
    };
    F<char*>(b, 0x0) = a + 0xad8;
    set(0x008, a, w, &sub_140410a90, &sub_140411c60);
    set(0x028, a, nullptr, &sub_140410ad0, &sub_140411720);
    F<std::uint64_t>(b, 0x48) = 0;
    F<std::uint64_t>(b, 0x50) = 0;
    F<std::uint64_t>(b, 0x58) = 0;
    F<std::uint64_t>(b, 0x60) = 0;
    set(0x068, w, nullptr, &sub_140410920, &sub_140410910);
    set(0x088, w, nullptr, &sub_140410970, &sub_140410960);
    set(0x0a8, a, nullptr, &sub_1404109c0, &sub_1404109b0);
    set(0x0c8, a, w, &sub_140410a00, &sub_140411c50);
    set(0x0e8, a, nullptr, &sub_140410a50, &sub_140410a40);
    set(0x108, a, w, &sub_140410b80, &sub_140410b10);
    F<std::uint64_t>(b, 0x128) = 0;
    F<std::uint64_t>(b, 0x130) = 0;
    F<std::uint64_t>(b, 0x138) = 0;
    F<std::uint64_t>(b, 0x140) = 0;
    set(0x148, w, nullptr, &sub_140410bc0, &sub_1404117b0);
    set(0x168, a, nullptr, &sub_140410c00, &sub_140411250);
    set(0x188, nullptr, nullptr, &sub_140410c40, &sub_140411c70);
    set(0x1a8, a, nullptr, &sub_140410c90, &sub_140410c70);
    set(0x1c8, nullptr, nullptr, &sub_140410e70, &sub_140411d20);
    F<std::uint64_t>(b, 0x1e8) = 0;
    F<std::uint64_t>(b, 0x1f0) = 0;
    F<std::uint64_t>(b, 0x1f8) = 0;
    F<std::uint64_t>(b, 0x200) = 0;
    set(0x208, a, nullptr, &sub_140410cd0, &sub_1404112c0);
    set(0x228, a, nullptr, &sub_140410d10, &sub_140411d00);
    set(0x248, w, nullptr, &sub_140410d50, &sub_140411120);
    set(0x268, nullptr, nullptr, &sub_140410d90, &sub_140411340);
    set(0x288, nullptr, nullptr, &sub_140410de0, &sub_140410dc0);
    set(0x2a8, nullptr, nullptr, &sub_140410e10, &sub_1404113c0);
    set(0x2c8, nullptr, nullptr, &sub_140410e40, &sub_140411430);

    // this->+0x1e8 = fn (std::function copy-and-swap)
    struct alignas(16) Tmp {
        std::uint64_t s0, s1;
        FnMgr mgr;
        void* inv;
    } tmp{0, 0, nullptr, nullptr};
    FnMgr src_mgr = F<FnMgr>(fn, 0x10);
    if (src_mgr != nullptr) {
        struct Unwind {
            Tmp* t;
            char* b;
            bool armed;
            ~Unwind() {
                if (!armed) return;
                if (t->mgr != nullptr) t->mgr(t, t, 3);
                sub_14040d1e0(b);
            }
        } uw{&tmp, b, true};
        src_mgr(&tmp, fn, 2);
        uw.armed = false;
        FnMgr old_mgr = F<FnMgr>(b, 0x1f8);
        void* old_inv = F<void*>(b, 0x200);
        void* nm = F<void*>(fn, 0x10);
        void* ni = F<void*>(fn, 0x18);
        std::uint64_t o0 = F<std::uint64_t>(b, 0x1e8);
        std::uint64_t o1 = F<std::uint64_t>(b, 0x1f0);
        F<std::uint64_t>(b, 0x1e8) = tmp.s0;
        F<std::uint64_t>(b, 0x1f0) = tmp.s1;
        tmp.mgr = old_mgr;
        tmp.inv = old_inv;
        tmp.s0 = o0;
        tmp.s1 = o1;
        F<void*>(b, 0x1f8) = nm;
        F<void*>(b, 0x200) = ni;
        if (old_mgr != nullptr) old_mgr(&tmp, &tmp, 3);
    } else {
        F<std::uint64_t>(b, 0x1f8) = 0;
        F<std::uint64_t>(b, 0x200) = 0;
        F<std::uint64_t>(b, 0x1e8) = tmp.s0;
        F<std::uint64_t>(b, 0x1f0) = tmp.s1;
    }
    return b;
}

// ---------------------------------------------------------------------------
// 0x14040d970 (1017 bytes): NativeWorldView::InitializeBattleSpawn helper:
// builds a spawn record for the player (key at spawn+0x20), runs the battle
// entry bundle and the spawn callbacks.
void sub_14040d970(char* a, char* w, char* spawn) {
    std::int32_t key = F<std::int32_t>(spawn, 0x20);
    char* hdr = a + 0x1b18;
    char* root = F<char*>(a, 0x1b20);
    if (root == nullptr) sub_140b99a80(GBS(0x140c47967));  // "map::at"
    char* y = hdr;
    for (char* x = root; x != nullptr;) {
        if (key <= F<std::int32_t>(x, 0x20)) {
            y = x;
            x = F<char*>(x, 0x10);
        } else {
            x = F<char*>(x, 0x18);
        }
    }
    if (y == hdr || key < F<std::int32_t>(y, 0x20)) sub_140b99a80(GBS(0x140c47967));
    char* q = F<char*>(F<char*>(y, 0x28), 0x12b8);

    // spawn state record (stack 0x50..0x138 of the original frame)
    alignas(16) unsigned char st[0xe8];
    auto S = [&st](std::uint32_t off) -> unsigned char* { return st + (off - 0x50); };
    auto put16 = [](unsigned char* d, const void* s) { __builtin_memcpy(d, s, 16); };
    const std::uint64_t z16[2] = {0, 0};
    std::uint16_t zero16 = 0;
    __builtin_memcpy(S(0xc4), &zero16, 2);
    __builtin_memcpy(S(0xa0), &key, 4);
    __builtin_memcpy(S(0x12c), &zero16, 2);
    __builtin_memcpy(S(0x130), &q, 8);
    std::uint16_t w1b9 = F<std::uint16_t>(q, 0x1b9);
    std::uint32_t v1bc = F<std::uint32_t>(q, 0x1bc);
    put16(S(0xb4), z16);
    __builtin_memcpy(S(0xa5), &w1b9, 2);
    __builtin_memcpy(S(0xa8), &v1bc, 4);
    put16(S(0xc8), z16);
    put16(S(0xd8), z16);
    put16(S(0x108), z16);
    put16(S(0x118), z16);
    RawString* s58 = reinterpret_cast<RawString*>(S(0x58));
    RawString* s80 = reinterpret_cast<RawString*>(S(0x80));
    std::uint64_t z8 = 0;
    std::uint32_t z4 = 0;
    __builtin_memcpy(S(0x50), &z8, 8);
    s58->p = s58->buf;
    s58->buf[0] = 0;
    s58->n = 0;
    __builtin_memcpy(S(0x78), &z8, 8);
    s80->p = s80->buf;
    s80->buf[0] = 0;
    s80->n = 0;
    *S(0xa4) = 0;
    __builtin_memcpy(S(0xac), &z8, 8);
    __builtin_memcpy(S(0xe8), &z4, 4);
    __builtin_memcpy(S(0xec), &z4, 4);
    __builtin_memcpy(S(0xf0), &z4, 4);
    __builtin_memcpy(S(0x128), &z4, 4);
    F<std::uint8_t>(a, 0xfd0) = 1;
    put16(S(0xf4), GB_GP(void, 0x140c497a0));
    F<std::int32_t>(a, 0xfd4) = key;

    struct StGuard {
        char* a;
        RawString* s80;
        RawString* s58;
        bool armed;
        ~StGuard() {
            if (!armed) return;
            F<std::uint8_t>(a, 0xfd0) = 0;
            sub_140acf650(s80);
            sub_140acf650(s58);
        }
    } sg{a, s80, s58, true};

    struct alignas(16) Fn {
        std::uint64_t s0, s1;
        FnMgr mgr;
        void* inv;
    } fn{0, 0, reinterpret_cast<FnMgr>(&sub_140410860), reinterpret_cast<void*>(&sub_140410850)};
    alignas(16) char bundle[0x2f0];
    {
        struct FnGuard {
            Fn* f;
            ~FnGuard() {
                if (f->mgr != nullptr) f->mgr(f, f, 3);
            }
        } fg{&fn};
        sub_14040d490(bundle, a, w, &fn);
    }
    struct BundleGuard {
        char* b;
        bool armed;
        ~BundleGuard() {
            if (armed) sub_14040d1e0(b);
        }
    } bg{bundle, true};

    char* cb = bundle + 0x148;  // std::function<void(Spawn&)>
    auto call = [&]() {
        if (F<FnMgr>(cb, 0x10) != nullptr) F<FnInv1>(cb, 0x18)(cb, S(0x50));
    };
    if (F<std::uint8_t>(spawn, 0x88) != 0) {
        std::uint32_t v7c = F<std::uint32_t>(spawn, 0x7c);
        std::uint32_t v84 = F<std::uint32_t>(spawn, 0x84);
        std::uint32_t v80 = F<std::uint32_t>(spawn, 0x80);
        *S(0xa5) = static_cast<std::uint8_t>(v7c);
        call();
        *S(0xa6) = static_cast<std::uint8_t>(v80);
        call();
        __builtin_memcpy(S(0xa8), &v84, 4);
        call();
        // std::function<Owner*()> returned by 0x140834080 (bundle slot +0xe8)
        char* f = static_cast<char*>(sub_140834080(bundle + 0xe8));
        if (F<std::uint64_t>(f, 0x10) == 0) sub_140b99cb0();  // bad_function_call
        char* p = F<char* (*)(void*)>(f, 0x18)(f);
        if (F<std::uint8_t>(p, 4) != 0 && F<std::uint8_t>(p, 0xc) == 0) sub_1407cd190(p, bundle + 8);
    } else {
        std::uint16_t m1 = 0xffff;
        __builtin_memcpy(S(0xa5), &m1, 2);
        call();
    }
    bg.armed = false;
    sub_14040d1e0(bundle);
    sg.armed = false;
    F<std::uint8_t>(a, 0xfd0) = 0;
    InlineDispose(s80);
    InlineDispose(s58);
}

// ---------------------------------------------------------------------------
// 0x14040dd70 (215 bytes): NativeWorldView::UpdateBattleHighScores helper.
void sub_14040dd70(char* a, char* w) {
    struct alignas(16) Fn {
        std::uint64_t s0, s1;
        FnMgr mgr;
        void* inv;
    } fn{0, 0, reinterpret_cast<FnMgr>(&sub_1404108a0), reinterpret_cast<void*>(&sub_140410890)};
    alignas(16) char bundle[0x2f0];
    {
        struct FnGuard {
            Fn* f;
            ~FnGuard() {
                if (f->mgr != nullptr) f->mgr(f, f, 3);
            }
        } fg{&fn};
        sub_14040d490(bundle, a, w, &fn);
    }
    struct BundleGuard {
        char* b;
        ~BundleGuard() { sub_14040d1e0(b); }
    } bg{bundle};
    if (F<std::uint8_t>(a, 0xadc) != 0 && F<std::uint8_t>(a, 0xae4) == 0) sub_1407cd190(a + 0xad8, bundle + 8);
}

// ---------------------------------------------------------------------------
// 0x14040de50 (3428 bytes): GT_VERIFY_INSTRUMENT_PEER instrument check.
// Returns 1 when not applicable, 0 while running, -1 on failure.
std::int32_t sub_14040de50(char* a, bool live) {
    const char* peer = getenv(GBS(0x140c4872f));  // "GT_VERIFY_INSTRUMENT_PEER"
    if (peer == nullptr) return 1;
    const char* restored = getenv(GBS(0x140c48749));  // "GT_VERIFY_INSTRUMENT_RESTORED"
    std::uint32_t stage = F<std::uint32_t>(a, 0xd22c);
    std::uint32_t lo = restored != nullptr ? 1u : 5u;
    if (live) {
        std::uint32_t hi = restored != nullptr ? 2u : 6u;
        if (hi < stage) return 1;
        if (!(lo < stage)) return 0;
    } else {
        if (lo < stage) return 1;
    }
    // first player whose node byte +0xa0 is clear
    char* hdr = a + 0xed78;
    char* node = F<char*>(a, 0xed88);
    if (hdr == node) return 0;
    while (F<std::uint8_t>(node, 0xa0) != 0) {
        node = static_cast<char*>(sub_140aec260(node));
        if (hdr == node) return 0;
    }
    std::uint32_t v84 = stage;
    std::uint32_t item;
    std::uint32_t inst;
    if (stage == 6 || restored != nullptr || stage - 1 > 3) {
        item = 0x1224;
        inst = 0xe0;
    } else {
        item = GB_GP(std::uint32_t, 0x140c49510)[stage - 1];
        inst = 0x4b;
        if (item != 0x6b0) {
            inst = 0x4c;
            if (item != 0x6b2) {
                inst = 0x4a;
                if (item != 0x6ae) {
                    item = 0;
                    inst = 0;
                }
            }
        }
    }
    std::uint32_t v7c = inst;
    std::uint32_t v80 = item;
    std::uint32_t now = sub_1405ccfa0(static_cast<std::uint8_t>(F<std::uint8_t>(sub_140008d50(), 0x1e4) ^ 1));

    alignas(16) std::uint32_t music[4] = {0, 0, 0, 0};  // v68
    alignas(16) std::uint32_t sdk[4] = {0, 0, 0, 0};    // v67
    std::int32_t pkey = F<std::int32_t>(node, 0x48);
    if (F<char*>(a, 0x2738) != nullptr) {
        if (char* n = FindI32(a + 0x2730, pkey)) __builtin_memcpy(music, n + 0x24, 16);
    }
    {
        char* h = a + 0x27c0;
        char* r = F<char*>(a, 0x27c8);
        if (r != nullptr) {
            char* y = LowerBoundU32(h, r, v7c);
            if (y != h && !(v7c < F<std::uint32_t>(y, 0x20))) __builtin_memcpy(sdk, y + 0x24, 16);
        }
    }
    void* cap[7] = {&v84, node + 0x28, &v80, music, a, sdk, &v7c};
    auto fail = [&cap](const char* why) -> std::int32_t {
        sub_140407e30(cap, why);
        return -1;
    };

    if (F<std::uint32_t>(a, 0xd230) == 0) {
        __builtin_memcpy(&F<std::uint64_t>(a, 0xd238), music, 8);
        F<std::uint32_t>(a, 0xd240) = F<std::uint32_t>(node, 0x35c);
        F<std::uint32_t>(a, 0xd244) = sdk[0];
        std::uint32_t r0 = 0, r4 = 0, r5 = 0;
        if (F<char*>(a, 0x2768) != nullptr) {
            if (char* n = FindI32(a + 0x2760, pkey)) {
                r0 = F<std::uint32_t>(n, 0x24);
                r4 = F<std::uint32_t>(n, 0x34);
                r5 = F<std::uint32_t>(n, 0x38);
            }
        }
        F<std::uint32_t>(a, 0xd248) = r0;
        F<std::uint32_t>(a, 0xd24c) = r4;
        F<std::uint32_t>(a, 0xd250) = r5;
        F<std::uint32_t>(a, 0xd234) = now;
        sub_14040c7f0(&peer, GBS(0x140c48767), static_cast<std::int32_t>(v84));  // ".request"
        F<std::uint32_t>(a, 0xd230) = 1;
        return 0;
    }
    if (now - F<std::uint32_t>(a, 0xd234) > 0x2710) return fail(GBS(0x140c48770));  // "equipment/pulse/SDK deadline"

    // std::ifstream(peer + suffix) >> *out
    auto read_file = [&peer](const char* suffix, std::int32_t* out) {
        *out = 0;
        char alloc = 0;
        LocalStr s150;
        sub_140075c40(&s150.s, peer, &alloc);
        s150.live = true;
        RawString* r = sub_140ad0ee0(&s150.s, suffix);
        LocalStr s130;
        sub_140ad27c0(&s130.s, r);
        s130.live = true;
        struct Ifs {
            alignas(16) char buf[0x1f0];
            bool live = false;
            ~Ifs() {
                if (live) sub_140abe600(buf);
            }
        } f;
        sub_140abde70(f.buf, &s130.s, 8);
        f.live = true;
        s130.Dispose();
        s150.Dispose();
        sub_140a88260(f.buf, out);
        f.live = false;
        sub_140abe600(f.buf);
    };

    std::int32_t eq;
    read_file(GBS(0x140c4878d), &eq);  // ".equipped"
    if (F<std::uint32_t>(a, 0xd230) == 1) {
        if (static_cast<std::uint32_t>(eq) != v84) return 0;
        if (F<std::uint16_t>(node, 0x3e) != v80) return 0;
        if (F<std::uint8_t>(node, 0xf5) == 0) return 0;
        if (F<std::uint8_t>(node, 0xbd) != (v7c != 0 ? 0x12u : 0u)) return 0;
        sub_14040c7f0(&peer, GBS(0x140c48797), static_cast<std::int32_t>(v84));  // ".clothed"
        F<std::uint32_t>(a, 0xd230) = 2;
    }
    std::int32_t sent;
    read_file(GBS(0x140c487a0), &sent);  // ".sent"
    if (static_cast<std::uint32_t>(sent) != v84) return 0;
    if (F<std::uint16_t>(node, 0x3e) != v80) return 0;
    std::uint32_t punches = F<std::uint32_t>(node, 0x35c);
    std::uint32_t base = F<std::uint32_t>(a, 0xd240);
    if (base >= punches) return 0;
    if (punches != base + 1) return fail(GBS(0x140c487a6));  // "repeated one-shot punch"

    auto ack = [&]() -> std::int32_t {
        sub_14040c7f0(&peer, GBS(0x140c489de), static_cast<std::int32_t>(v84));  // ".ack"
        F<std::uint32_t>(a, 0xd22c) += 1;
        F<std::uint32_t>(a, 0xd230) = 0;
        return 0;
    };
    auto removal_pass = [&]() -> std::int32_t {
        sub_140305160(GBS(0x140c48980), v84);  // "Native instrument removal: ... PASS"
        return ack();
    };

    std::uint32_t ins = v7c;
    if (ins == 0) {
        if (music[0] != F<std::uint32_t>(a, 0xd238) || music[1] != F<std::uint32_t>(a, 0xd23c))
            return fail(GBS(0x140c487c0));  // "music after instrument removal"
        if (now - F<std::uint32_t>(a, 0xd234) <= 0x8fb) return 0;
        if (static_cast<std::uint32_t>(sub_14077cc00(a + 0x4058, 0x4a)) != 0)
            return fail(GBS(0x140c487e0));  // "original two-second note lifetime did not expire"
        return removal_pass();
    }
    if (music[0] != F<std::uint32_t>(a, 0xd238) + 1 || music[1] != F<std::uint32_t>(a, 0xd23c) + 1 ||
        music[2] == 0 || ins != music[3])
        return fail(GBS(0x140c48818));  // "raw music/Add/note/decoded voice"
    if (F<std::uint32_t>(a, 0xd244) >= sdk[0]) return 0;
    if (static_cast<std::uint32_t>(sub_14077cc00(a + 0x4058, ins)) == 0) return 0;

    std::uint32_t pose[6] = {0, 0, 0, 0, 0, 0};  // v69
    {
        char* h = a + 0x2760;
        std::int32_t k = F<std::int32_t>(node, 0x48);
        char* y = h;
        for (char* x = F<char*>(a, 0x2768); x != nullptr;) {
            if (k <= F<std::int32_t>(x, 0x20)) {
                y = x;
                x = F<char*>(x, 0x10);
            } else {
                x = F<char*>(x, 0x18);
            }
        }
        if (y != h && k >= F<std::int32_t>(y, 0x20)) __builtin_memcpy(pose, y + 0x24, 24);
    }
    std::uint32_t raw = pose[0];
    if (F<std::uint32_t>(a, 0xd248) >= raw) return 0;
    if (pose[1] != 8) return 0;
    std::uint32_t sprites = pose[4];
    if (F<std::uint32_t>(a, 0xd24c) >= sprites) return 0;
    std::uint32_t arms = pose[5];
    if (F<std::uint32_t>(a, 0xd250) >= arms) return 0;
    if (F<std::int32_t>(node, 0x368) != 0x17) return fail(GBS(0x140c48840));  // "actual source/target coordinates"
    float fx = floorf((0.5f * F<float>(node, 0x58) + F<float>(node, 0x50)) * 0.03125f);
    std::int32_t dx = static_cast<std::int32_t>(fx) - F<std::int32_t>(node, 0x364);
    if ((static_cast<std::uint32_t>(dx + 2) & 0xfffffffbu) != 0) return fail(GBS(0x140c48840));

    std::int32_t note;
    const char* prefix;
    if (ins == 0x4c) {
        note = (9 - dx) % 7;
        prefix = GBS(0x140c48729);  // "drum_"
    } else {
        note = 8 - dx;
        if (ins == 0x4a)
            prefix = GBS(0x140c4871c);  // "piano_"
        else
            prefix = (ins != 0x4b) ? GBS(0x140c48717) : GBS(0x140c48723);  // "sax_" / "bass_"
    }
    char alloc = 0;
    LocalStr s110;
    sub_140075c40(&s110.s, prefix, &alloc);
    s110.live = true;
    LocalStr sF0;  // copy of the expected note file of this player (+0x2790 map) or ""
    {
        char* h = a + 0x2790;
        std::int32_t k = F<std::int32_t>(node, 0x48);
        char* y = h;
        for (char* x = F<char*>(a, 0x2798); x != nullptr;) {
            if (k <= F<std::int32_t>(x, 0x20)) {
                y = x;
                x = F<char*>(x, 0x10);
            } else {
                x = F<char*>(x, 0x18);
            }
        }
        if (y != h && k >= F<std::int32_t>(y, 0x20)) {
            const char* src = F<const char*>(y, 0x28);
            std::uint64_t t = F<std::uint64_t>(y, 0x30);
            char* p = sF0.s.buf;
            sF0.s.p = p;
            if (t > 0xf) {
                p = sub_140ad2550(&sF0.s, &t, 0);
                sF0.s.p = p;
                sF0.s.cap = t;
            }
            if (t == 0)
                p[0] = src[0];
            else if (t + 1 != 0)
                memcpy(p, src, t + 1);
            sF0.s.n = t;
        } else {
            sF0.s.buf[0] = 0;
            sF0.s.n = 0;
        }
        sF0.live = true;
    }
    LocalStr s150;
    sub_140001770(&s150.s, static_cast<std::uint32_t>(note));
    s150.live = true;
    LocalStr s1b0;
    sub_140085a30(&s1b0.s, GBS(0x140c48861), &s110.s);  // "audio/notes/" + prefix
    s1b0.live = true;
    LocalStr s130;
    sub_140077ea0(&s130.s, &s1b0.s, &s150.s);
    s130.live = true;
    RawString* r = sub_140ad0ee0(&s130.s, GBS(0x140c4886e));  // ".wav"
    LocalStr sD0;
    sub_140ad27c0(&sD0.s, r);
    sD0.live = true;
    s130.Dispose();
    s1b0.Dispose();
    s150.Dispose();

    auto bail = [&](const char* why) -> std::int32_t {
        sub_140407e30(cap, why);
        sD0.Dispose();
        sF0.Dispose();
        s110.Dispose();
        return -1;
    };
    std::uint64_t n1 = sF0.s.n;
    std::uint64_t n2 = sD0.s.n;
    if (n1 < n2 || sub_140087f20(sF0.s.p, n1, n1 - n2, n2, sD0.s.p, n2) != 0)
        return bail(GBS(0x140c48873));  // "original note/file selection"
    std::uint32_t rgb = 0xffff00;
    if (v7c - 0x4a <= 2) rgb = GB_GP(std::uint32_t, 0x140c494f8)[v7c - 0x4a];
    if (sdk[1] != rgb || sdk[2] - 10 > 1 || sdk[3] != 1) return bail(GBS(0x140c488f0));  // "actual SDK color/frame"

    std::uint32_t cold = restored != nullptr ? 1u : 0u;
    sub_140305160(GBS(0x140c48890), v84, raw - F<std::uint32_t>(a, 0xd248), 8u, pose[2], pose[3],
                  sprites - F<std::uint32_t>(a, 0xd24c), arms - F<std::uint32_t>(a, 0xd250));
    sub_140305160(GBS(0x140c48908), v84, v80, v7c, static_cast<std::uint32_t>(note), music[2],
                  sdk[0] - F<std::uint32_t>(a, 0xd244), sdk[1], sdk[2], sdk[3], cold);
    sD0.Dispose();
    sF0.Dispose();
    s110.Dispose();
    if (v7c != 0) return ack();
    return removal_pass();
}

// ---------------------------------------------------------------------------
// std::function invokers (capture stored locally in _Any_data)
// 0x140410640: seconds-of-day of (app tick - captured tick) / 1000 + 12h.
std::uint32_t sub_140410640(const std::uint32_t* d) {
    char* app = App();
    std::uint32_t diff = F<std::uint32_t>(app, 0x1cc) - *d;
    return (diff / 1000u + 43200u) % 86400u;
}
// 0x1404106e0 / 0x1404107c0: &app->+0x8b8.
char* sub_1404106e0() { return App() + 0x8b8; }
char* sub_1404107c0() { return App() + 0x8b8; }
// 0x140410750: !app->+0x1e4.
std::uint32_t sub_140410750() { return static_cast<std::uint8_t>(F<std::uint8_t>(App(), 0x1e4) ^ 1); }
// 0x140410840: (*d)->+0x3240 = 0.
char* sub_140410840(char* const* d) {
    char* p = *d;
    F<std::uint8_t>(p, 0x3240) = 0;
    return p;
}
// 0x140410850 / 0x140410890: empty lambdas.
void sub_140410850() {}
void sub_140410890() {}
// 0x140410910 / 0x140410960: (*d)->+0x18c (byte).
std::uint32_t sub_140410910(char* const* d) { return F<std::uint8_t>(*d, 0x18c); }
std::uint32_t sub_140410960(char* const* d) { return F<std::uint8_t>(*d, 0x18c); }
// 0x1404109b0: &(*d)->+0xf20; 0x140410a40: &(*d)->+0xad8.
char* sub_1404109b0(char* const* d) { return *d + 0xf20; }
char* sub_140410a40(char* const* d) { return *d + 0xad8; }
// 0x140410b10: d = {self, entity}: value of self->map<int,T*>(+0xf90) at
// entity->+0x188, or null.
void* sub_140410b10(char* const* d) {
    char* a = d[0];
    char* x = F<char*>(a, 0xfa0);
    if (x == nullptr) return nullptr;
    char* h = a + 0xf98;
    std::int32_t k = F<std::int32_t>(d[1], 0x188);
    char* y = LowerBoundI32(h, x, k);
    if (h != y && k >= F<std::int32_t>(y, 0x20)) return F<void*>(y, 0x28);
    return nullptr;
}
// 0x140410c70: (*d)->std::string at +0x1188 .clear().
char* sub_140410c70(char* const* d) {
    char* p = *d;
    *F<char*>(p, 0x1188) = 0;
    F<std::uint64_t>(p, 0x1190) = 0;
    return p;
}

// ---------------------------------------------------------------------------
// std::function _M_manager instances: op 0 __get_type_info, 1
// __get_functor_ptr, 2 __clone_functor (8 or 16 bytes stored locally),
// 3 __destroy_functor (no-op).
namespace {
inline std::uint64_t ManageEmpty(void** d, void* s, int op, const void* ti) {
    if (op == 0) {
        *d = const_cast<void*>(ti);
        return 0;
    }
    if (op == 1) *d = s;
    return 0;
}
inline std::uint64_t Manage8(void** d, void** s, int op, const void* ti) {
    if (op == 0) {
        *d = const_cast<void*>(ti);
        return 0;
    }
    if (op == 1)
        *d = s;
    else if (op == 2)
        *d = *s;
    return 0;
}
inline std::uint64_t Manage16(void** d, void** s, int op, const void* ti) {
    if (op == 0) {
        *d = const_cast<void*>(ti);
        return 0;
    }
    if (op == 1) {
        *d = s;
    } else if (op == 2) {
        void* t0 = s[0];
        void* t1 = s[1];
        d[0] = t0;
        d[1] = t1;
    }
    return 0;
}
}  // namespace

// typeinfo names: NativeWorldView::InitializeBattleSpawn / UpdateBattleHighScores /
// BattleEntryContext(...) lambdas (see Hex-Rays annotations).
std::uint64_t sub_140410860(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(char, 0x140c4b5b0)); }
std::uint64_t sub_1404108a0(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(char, 0x140c4b5a0)); }
std::uint64_t sub_1404108d0(void** d, void** s, int op) { return Manage8(d, s, op, GB_GP(char, 0x140c4b590)); }
std::uint64_t sub_140410920(void** d, void** s, int op) { return Manage8(d, s, op, GB_GP(char, 0x140c4b570)); }
std::uint64_t sub_140410970(void** d, void** s, int op) { return Manage8(d, s, op, GB_GP(char, 0x140c4b560)); }
std::uint64_t sub_1404109c0(void** d, void** s, int op) { return Manage8(d, s, op, GB_GP(char, 0x140c4b550)); }
std::uint64_t sub_140410a00(void** d, void** s, int op) { return Manage16(d, s, op, GB_GP(char, 0x140c4b540)); }
std::uint64_t sub_140410a50(void** d, void** s, int op) { return Manage8(d, s, op, GB_GP(char, 0x140c4b530)); }
std::uint64_t sub_140410a90(void** d, void** s, int op) { return Manage16(d, s, op, GB_GP(char, 0x140c4b520)); }
std::uint64_t sub_140410ad0(void** d, void** s, int op) { return Manage8(d, s, op, GB_GP(char, 0x140c4b510)); }
std::uint64_t sub_140410b80(void** d, void** s, int op) { return Manage16(d, s, op, GB_G(void*, 0x140d06f80)); }
std::uint64_t sub_140410bc0(void** d, void** s, int op) { return Manage8(d, s, op, GB_GP(char, 0x140c4b500)); }
std::uint64_t sub_140410c00(void** d, void** s, int op) { return Manage8(d, s, op, GB_GP(char, 0x140c4b4f0)); }
std::uint64_t sub_140410c40(void** d, void* s, int op) { return ManageEmpty(d, s, op, GB_GP(char, 0x140c4b4e0)); }
std::uint64_t sub_140410c90(void** d, void** s, int op) { return Manage8(d, s, op, GB_GP(char, 0x140c4b4d0)); }
std::uint64_t sub_140410cd0(void** d, void** s, int op) { return Manage8(d, s, op, GB_GP(char, 0x140c4b4c0)); }
std::uint64_t sub_140410d10(void** d, void** s, int op) { return Manage8(d, s, op, GB_GP(char, 0x140c4b4b0)); }
std::uint64_t sub_140410d50(void** d, void** s, int op) { return Manage8(d, s, op, GB_G(void*, 0x140d06f70)); }

}  // namespace gt::testharness

GB_HOOK(0x14040c0b0, gt::testharness::sub_14040c0b0)
GB_HOOK(0x14040c7f0, gt::testharness::sub_14040c7f0)
GB_HOOK(0x14040cc40, gt::testharness::sub_14040cc40)
GB_HOOK(0x14040d1e0, gt::testharness::sub_14040d1e0)
GB_HOOK(0x14040d490, gt::testharness::sub_14040d490)
GB_HOOK(0x14040d970, gt::testharness::sub_14040d970)
GB_HOOK(0x14040dd70, gt::testharness::sub_14040dd70)
GB_HOOK(0x14040de50, gt::testharness::sub_14040de50)
GB_HOOK(0x140410640, gt::testharness::sub_140410640)
GB_HOOK(0x1404106e0, gt::testharness::sub_1404106e0)
GB_HOOK(0x140410750, gt::testharness::sub_140410750)
GB_HOOK(0x1404107c0, gt::testharness::sub_1404107c0)
GB_HOOK(0x140410840, gt::testharness::sub_140410840)
// 0x140410850: 1-byte entry before the next function, not patchable (kept unhooked)
GB_HOOK(0x140410860, gt::testharness::sub_140410860)
// 0x140410890: 1-byte entry before the next function, not patchable (kept unhooked)
GB_HOOK(0x1404108a0, gt::testharness::sub_1404108a0)
GB_HOOK(0x1404108d0, gt::testharness::sub_1404108d0)
GB_HOOK(0x140410910, gt::testharness::sub_140410910)
GB_HOOK(0x140410920, gt::testharness::sub_140410920)
GB_HOOK(0x140410960, gt::testharness::sub_140410960)
GB_HOOK(0x140410970, gt::testharness::sub_140410970)
GB_HOOK(0x1404109b0, gt::testharness::sub_1404109b0)
GB_HOOK(0x1404109c0, gt::testharness::sub_1404109c0)
GB_HOOK(0x140410a00, gt::testharness::sub_140410a00)
GB_HOOK(0x140410a40, gt::testharness::sub_140410a40)
GB_HOOK(0x140410a50, gt::testharness::sub_140410a50)
GB_HOOK(0x140410a90, gt::testharness::sub_140410a90)
GB_HOOK(0x140410ad0, gt::testharness::sub_140410ad0)
GB_HOOK(0x140410b10, gt::testharness::sub_140410b10)
GB_HOOK(0x140410b80, gt::testharness::sub_140410b80)
GB_HOOK(0x140410bc0, gt::testharness::sub_140410bc0)
GB_HOOK(0x140410c00, gt::testharness::sub_140410c00)
GB_HOOK(0x140410c40, gt::testharness::sub_140410c40)
GB_HOOK(0x140410c70, gt::testharness::sub_140410c70)
GB_HOOK(0x140410c90, gt::testharness::sub_140410c90)
GB_HOOK(0x140410cd0, gt::testharness::sub_140410cd0)
GB_HOOK(0x140410d10, gt::testharness::sub_140410d10)
GB_HOOK(0x140410d50, gt::testharness::sub_140410d50)
