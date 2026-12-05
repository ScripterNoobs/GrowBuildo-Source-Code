// Batch gt-0301 (index 300): gt-app functions at 0x140453b20..0x14045a4a3.
//
// Byte-vector builders for the hello packet, save.dat persistence + audio
// pause/resume around the app focus state, the live verification harness
// (tile overlay / item placement / inventory selection state machines,
// spotlight + flag dumps, marker files) and the harness event log: lambdas
// that format "particle|..", "itemEffect|..", "notify|..", "tradeStart|..",
// "tradeStatus|..", "posSound|.." lines and push_back them into the
// vector<string> at +0x20 of the log object (.refptr 0x140d04af0).
//
// Translated from text/chunks/14044fc90.asm (cross-checked against the
// ida-full Hex-Rays output).  Inlined libstdc++ code (std::string operator+
// chains, std::to_string, vector<unsigned char>::push_back, std::ifstream /
// std::ofstream construction) is reproduced with the helpers in
// batch_300_types.hpp; all out-of-line pieces bind to the original runtime.
// Landing pads are reproduced with RAII guards in the original order.
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <xmmintrin.h>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_300_types.hpp"

extern "C" {
// runtime / imports
__declspec(dllimport) unsigned long __stdcall GetTickCount(void);
[[noreturn]] void sub_140b99cb0();                                     // std::__throw_bad_function_call
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);                 // std::__throw_out_of_range_fmt
void* sub_140aec1b0(void* node);                                       // _Rb_tree_decrement
void* sub_140aec260(void* node);                                       // _Rb_tree_increment
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old); // string::_M_create
std::uint64_t sub_140a3ac60(const void* str, const char* s, std::uint64_t pos,
                            std::uint64_t n);                          // string::find(const char*, pos, n)
void sub_140001520(void* out_str, std::int32_t v);                     // std::to_string(int)
int sub_1409d5840(char* buf, std::uint64_t n, const char* fmt, ...);   // snprintf
int sub_1405c0d60(const char* fmt, ...);                               // printf
void SDL_PauseAudioDevice(std::uint32_t dev, int pause_on);            // thunk 0x1409c39c8
// iostream pieces
void sub_140ae79c0(void* ios_base);                                    // ios_base::ios_base()
void sub_140ae7a60(void* ios_base);                                    // ios_base::~ios_base()
void sub_140ae89c0(void* ios, void* sb);                               // basic_ios::init
void sub_140ae8be0(void* ios, std::uint32_t state);                    // basic_ios::clear
void sub_140ab24b0(void* fb);                                          // basic_filebuf::basic_filebuf()
void* sub_140ab0a60(void* fb, const char* path, std::uint32_t mode);   // basic_filebuf::open
void* sub_140ab0eb0(void* fb);                                         // basic_filebuf::close
void sub_140ab2890(void* fb);                                          // basic_filebuf::~basic_filebuf
void sub_140aa7310(void* file);                                        // __basic_file::~__basic_file
void sub_140ace280(void* loc);                                         // locale::~locale
void sub_140ac0ba0(void* ofs);                                         // basic_ofstream::~basic_ofstream
void* sub_140aeb180(void* os, const char* s, std::int64_t n);          // __ostream_insert

// original code
void sub_140253410(gt::b300::U8Vec* v, std::uint8_t* pos, const std::uint8_t* first,
                   const std::uint8_t* last);                          // vector<u8>::_M_range_insert
void sub_14009c050(gt::b300::U8Vec* v, const std::uint8_t* first,
                   const std::uint8_t* last);                          // vector<u8> range assign
gt::b300::U8Vec* sub_140453b20(gt::b300::U8Vec* out, std::uint32_t v);  // 4 LE bytes
gt::b300::U8Vec* sub_140453c10(gt::b300::U8Vec* out, std::uint32_t v);  // 2 LE bytes
void sub_1404540d0(void* functor, std::int32_t* a, std::uint8_t* pkt, std::int32_t* b,
                   std::int32_t* c);                                   // lambda invoker (this batch)
gt::b300::NodePair* sub_140454ce0(gt::b300::NodePair* out, gt::b300::RbStrTree* t,
                                  const char* k, std::uint64_t klen);  // _M_get_insert_unique_pos
void sub_140458e70(void* node);                                        // _Rb_tree::_M_erase (this batch)
std::uint64_t sub_1405d0660(void* p, gt::b300::RawString* name, std::uint32_t flag);
void sub_14008d190(void* p, std::uint32_t v);
void* sub_14030d300();                                                 // audio manager
void sub_14030be80();
void sub_1405b66f0();
void sub_14030c4a0();
void sub_1405b6700();
std::uint64_t sub_140134fd0(void* p);
void* sub_14073e980(gt::b300::U8Vec* out, gt::b300::PacketWithExtra* pkt);  // serialize packet
bool sub_1405bd990(void* p, void* q, gt::b300::U8Vec* data, std::uint32_t one);
std::int32_t sub_14074fa90(void* a, gt::b300::PacketWithExtra* pkt, void* b, gt::b300::Fn* f1,
                           gt::b300::Fn* f2);
std::uint64_t sub_1405c51a0(std::uint32_t color, float x, float y, float w, float h);
void sub_140305160(const char* fmt, ...);                              // LogMsg
float sub_1402cdf50(void* p);
void sub_1402ce160(float* out, void* p);
void sub_1402cdf80(float* out, void* p, std::uint64_t idx);
void sub_1402ce470(void* p);
void sub_1402ce540(void* p);
void sub_140061ac0(void* app, float x, float y);
void sub_1400ed0b0(void* app, float x, float y);
std::int32_t sub_140744440(void* inv, std::int32_t id);
std::uint64_t sub_1405d3270(std::int32_t a, float x, float y, std::int32_t b);

// lambda managers / invokers (original)
bool sub_140452a90(void* dst, const void* src, int op);
void sub_14045c7e0();
void sub_14045c850();
void sub_140452c10();
void sub_14045c8e0();
}

namespace gt::testharness {

using gt::b300::Fn;
using gt::b300::FnGuard;
using gt::b300::FnManager;
using gt::b300::NodePair;
using gt::b300::PacketWithExtra;
using gt::b300::RawString;
using gt::b300::RbStrNode;
using gt::b300::RbStrTree;
using gt::b300::StrGuard;
using gt::b300::U8Vec;
using gt::b300::U8VecGuard;

namespace {

template <class T>
inline T& F(const void* base, std::int64_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(base) + off);
}

inline std::int32_t CvtTrunc(float v) { return _mm_cvttss_si32(_mm_set_ss(v)); }

inline const char* Lit(std::uint64_t va) { return GB_GP(const char, va); }

// result += tmp (vector<u8>::insert at end), then the temporary is freed.
inline void AppendTemp(U8Vec* v, U8Vec* t) {
    U8VecGuard g{t};
    sub_140253410(v, v->e, t->b, t->e);
}

// Inventory entries: 4-byte records with a u16 item id at +0.
inline const std::uint8_t* FindInvItem(const std::uint8_t* b, const std::uint8_t* e, std::int32_t id) {
    for (const std::uint8_t* p = b; p != e; p += 4)
        if (static_cast<std::int32_t>(*reinterpret_cast<const std::uint16_t*>(p)) == id) return p;
    return e;
}

// World tile vector: 0xf8-byte tiles at +0x68/+0x70, width at +0x38.
inline char* TileAt(char* w, std::uint64_t idx) {
    char* b = F<char*>(w, 0x68);
    std::uint64_t n = static_cast<std::uint64_t>(static_cast<std::int64_t>(F<char*>(w, 0x70) - b) >> 3) *
                      0xef7bdef7bdef7bdfull;
    if (idx >= n) sub_140b99ad0(Lit(0x140c55fe0), idx, n);
    return b + idx * 0xf8;
}

// Inline std::ifstream / std::ofstream support.
struct FstreamGuard {
    char* f;       // complete object
    char* ios;     // virtual basic_ios base
    char* vtt1;
    char* vtt2;
    bool istream;  // has gcount (ifstream)
    std::int64_t fb_off;
    int stage = 0;  // 1: ios_base built, 2: filebuf built, 3: complete ofstream
    ~FstreamGuard() {
        if (stage == 3) {
            sub_140ac0ba0(f);
            return;
        }
        if (stage >= 2) {
            sub_140ab2890(f + fb_off);
            F<char*>(f, 0) = vtt1;
            F<char*>(f, *reinterpret_cast<std::int64_t*>(vtt1 - 0x18)) = vtt2;
            if (istream) F<std::uint64_t>(f, 8) = 0;
        }
        if (stage >= 1) {
            F<char*>(ios, 0) = GB_G(char*, 0x140d092a0) + 0x10;
            sub_140ae7a60(ios);
        }
    }
};

}  // namespace

// ---------------------------------------------------------------------------
// 0x140453b20: vector<u8> with the 4 little-endian bytes of v (grown by
// push_back: capacities 1, 2, 4).
U8Vec* BytesU32(U8Vec* out, std::uint32_t v) {
    out->c = nullptr;
    out->b = nullptr;
    out->e = nullptr;
    U8VecGuard g{out};
    gt::b300::U8PushBack(out, static_cast<std::uint8_t>(v));
    gt::b300::U8PushBack(out, static_cast<std::uint8_t>(v >> 8));
    gt::b300::U8PushBack(out, static_cast<std::uint8_t>(v >> 16));
    gt::b300::U8PushBack(out, static_cast<std::uint8_t>(v >> 24));
    g.armed = false;
    return out;
}

// 0x140453c10: vector<u8> with the 2 little-endian bytes of v.
U8Vec* BytesU16(U8Vec* out, std::uint16_t v) {
    out->c = nullptr;
    out->b = nullptr;
    out->e = nullptr;
    U8VecGuard g{out};
    gt::b300::U8PushBack(out, static_cast<std::uint8_t>(v));
    gt::b300::U8PushBack(out, static_cast<std::uint8_t>(v >> 8));
    g.armed = false;
    return out;
}

// 0x140453cb0: save "save.dat", arm the 20 s timer, pause audio once and
// call audio manager vtable slot 0xf0 (skipped when it is one of the two
// no-op implementations).
void SaveAndPauseAudio(char* self) {
    {
        RawString name;
        name.ptr = name.buf;
        std::memcpy(name.buf, "save.dat", 8);
        name.buf[8] = 0;
        name.len = 8;
        StrGuard g{&name};
        sub_1405d0660(self + 0xd5a8, &name, 1);
    }
    if (F<std::uint8_t>(self, 0x10ea6) != 0)
        F<std::uint32_t>(self, 0xa84) = static_cast<std::uint32_t>(GetTickCount()) + 20000;
    if (F<std::uint8_t>(self, 0x858) == 0) {
        F<std::uint8_t>(self, 0x858) = 1;
        sub_14008d190(F<void*>(self, 0x88), 0);
        sub_14008d190(F<void*>(self, 0xa0), 0);
    }
    void* am = sub_14030d300();
    using Slot = void (*)(void*);
    Slot fn = GB_VCALL(void(void*), am, 0xf0);
    if (reinterpret_cast<void*>(fn) == reinterpret_cast<void*>(&sub_14030be80)) return;
    if (reinterpret_cast<void*>(fn) == reinterpret_cast<void*>(&sub_1405b66f0)) return;
    fn(am);
}

// 0x140453dc0: focus regained.  While the 20 s timer runs, send a 0x16 packet
// through the captured-app lambda and initialise +0xedc0 through two other
// std::function objects; after it expired, run the +0xe1b0 predicate.  Then
// resume audio (slot 0xf8, devirtualized SDL_PauseAudioDevice(dev, 0)).
void ResumeAfterFocus(char* self) {
    if (F<std::uint8_t>(self, 0x10ea6) != 0) {
        std::uint32_t deadline = F<std::uint32_t>(self, 0xa84);
        if (deadline < static_cast<std::uint32_t>(GetTickCount())) {
            if (F<void*>(self, 0xe1c0) == nullptr ||
                !reinterpret_cast<bool (*)(void*)>(F<void*>(self, 0xe1c8))(self + 0xe1b0)) {
                sub_140134fd0(self + 0xdc00);
            }
        } else {
            Fn f1;
            f1.storage[0] = self;
            f1.storage[1] = nullptr;
            f1.mgr = reinterpret_cast<FnManager>(GB_G(void*, 0x140c57f00));  // 0x140452a90
            f1.inv = reinterpret_cast<void*>(&sub_1404540d0);
            Fn f2;
            f2.storage[0] = nullptr;
            f2.storage[1] = nullptr;
            f2.mgr = reinterpret_cast<FnManager>(GB_G(void*, 0x140c57f08));  // 0x140452a60
            f2.inv = reinterpret_cast<void*>(&sub_14045c7e0);
            Fn f3;
            f3.storage[0] = nullptr;
            f3.storage[1] = nullptr;
            f3.mgr = reinterpret_cast<FnManager>(GB_G(void*, 0x140c57f10));  // 0x140452a30
            f3.inv = reinterpret_cast<void*>(&sub_14045c850);
            FnGuard g1{&f1};
            FnGuard g2{&f2};
            FnGuard g3{&f3};
            std::int32_t a = 4;
            std::int32_t b = 0;
            std::int32_t c = 1;
            std::uint8_t pkt[0x38];
            std::memset(pkt, 0, sizeof(pkt));
            pkt[0] = 0x16;
            sub_1404540d0(&f1, &a, pkt, &b, &c);
            if (F<std::int32_t>(self, 0xedc0) == 0) {
                if (f2.mgr == nullptr) sub_140b99cb0();
                c = reinterpret_cast<std::int32_t (*)(void*)>(f2.inv)(&f2);
                if (f3.mgr == nullptr) sub_140b99cb0();
                F<std::int32_t>(self, 0xedc0) =
                    reinterpret_cast<std::int32_t (*)(void*, std::int32_t*)>(f3.inv)(&f3, &c);
            }
        }
    }
    void* am = sub_14030d300();
    using Slot = void (*)(void*);
    Slot fn = GB_VCALL(void(void*), am, 0xf8);
    if (reinterpret_cast<void*>(fn) == reinterpret_cast<void*>(&sub_14030c4a0)) {
        std::uint32_t dev = F<std::uint32_t>(am, 0xb8);
        if (dev != 0) SDL_PauseAudioDevice(dev, 0);
    } else if (reinterpret_cast<void*>(fn) != reinterpret_cast<void*>(&sub_1405b6700)) {
        fn(am);
    }
    if (F<std::uint8_t>(self, 0x858) != 0) {
        void* p = F<void*>(self, 0xb8);
        F<std::uint8_t>(self, 0x858) = 0;
        sub_14008d190(p, 0);
    }
}

// 0x1404540d0: lambda [app](int, int, const Packet&, int): send the packet
// when connected (state 6); count sent type-3 packets at +0xe030.
void SendPacketLambda(void* const* functor, std::int32_t* /*a*/, const std::uint8_t* pkt,
                      std::int32_t* /*b*/, std::int32_t* /*c*/) {
    char* app = static_cast<char*>(functor[0]);
    PacketWithExtra p;
    std::memcpy(p.data, pkt, 0x38);
    p.hdr = p.data;
    p.extra.b = nullptr;
    p.extra.e = nullptr;
    p.extra.c = nullptr;
    if (F<std::uint8_t>(app, 0x10ea6) == 0 || F<std::int32_t>(app, 0xe628) != 6) return;
    U8VecGuard gx{&p.extra};
    U8Vec buf;
    sub_14073e980(&buf, &p);
    std::uint8_t* bb = buf.b;
    std::uint8_t* bc = buf.c;
    bool ok;
    {
        struct Free {
            std::uint8_t* b;
            std::uint8_t* c;
            ~Free() {
                if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(c - b));
            }
        } fb{bb, bc};
        ok = sub_1405bd990(app + 0xeb40, F<void*>(app, 0xeb48), &buf, 1);
    }
    if (ok && *p.hdr == 3) F<std::int32_t>(app, 0xe030) += 1;
}

// 0x140454260: dst.insert(dst.end(), src.begin(), src.end()).
void AppendBytes(U8Vec* dst, const U8Vec* src) { sub_140253410(dst, dst->e, src->b, src->e); }

// 0x140454270: hello payload: 0x30, u16 5, "Dummy", u32 a2, 0, -1,
// 0xb4b4b4ff, u16 1000, u16 a3, u16 a4.
U8Vec* BuildHelloPayload(U8Vec* v, std::uint32_t a2, std::uint32_t a3, std::uint32_t a4) {
    std::uint8_t* p = static_cast<std::uint8_t*>(sub_140af2030(1));
    v->b = p;
    v->c = p + 1;
    v->e = p + 1;
    *p = 0x30;
    U8VecGuard gv{v};
    U8Vec t;
    sub_140453c10(&t, 5);
    AppendTemp(v, &t);
    {
        static constexpr char kDummy[] = "Dummy";
        for (int i = 0; i < 5; ++i) gt::b300::U8PushBack(v, static_cast<std::uint8_t>(kDummy[i]));
    }
    sub_140453b20(&t, a2);
    AppendTemp(v, &t);
    sub_140453b20(&t, 0);
    AppendTemp(v, &t);
    sub_140453b20(&t, 0xffffffffu);
    AppendTemp(v, &t);
    sub_140453b20(&t, 0xb4b4b4ffu);
    AppendTemp(v, &t);
    sub_140453c10(&t, 1000);
    AppendTemp(v, &t);
    sub_140453c10(&t, a3);
    AppendTemp(v, &t);
    sub_140453c10(&t, a4);
    AppendTemp(v, &t);
    gv.armed = false;
    return v;
}

// 0x140454ab0: build a type-5 packet (+0x2c = a2, +0x30 = 5) whose extra data
// is {u16 a3, u32 0, u16 1} + a4, and hand it to sub_14074fa90 with two
// std::function callbacks.
std::int32_t SendType5(void* const* a1, std::uint8_t a2, std::uint16_t a3, const U8Vec* a4) {
    PacketWithExtra p;
    std::memset(p.data, 0, sizeof(p.data));
    p.data[0x2c] = a2;
    p.data[0x30] = 5;
    p.data[0] = 5;
    p.hdr = p.data;
    p.extra.b = nullptr;
    p.extra.e = nullptr;
    p.extra.c = nullptr;
    U8VecGuard gx{&p.extra};
    std::uint8_t head[8];
    std::memcpy(head, &a3, 2);
    std::memset(head + 2, 0, 4);
    std::uint16_t one = 1;
    std::memcpy(head + 6, &one, 2);
    sub_14009c050(&p.extra, head, head + 8);
    sub_140253410(&p.extra, p.extra.e, a4->b, a4->e);
    Fn fa;
    fa.storage[0] = nullptr;
    fa.storage[1] = nullptr;
    fa.mgr = reinterpret_cast<FnManager>(GB_G(void*, 0x140c57f18));  // 0x140452b80
    fa.inv = reinterpret_cast<void*>(&sub_140452c10);
    FnGuard ga{&fa};
    Fn fb;
    fb.storage[0] = nullptr;
    fb.storage[1] = nullptr;
    fb.mgr = reinterpret_cast<FnManager>(GB_G(void*, 0x140c57f20));  // 0x140452bb0
    fb.inv = reinterpret_cast<void*>(&sub_14045c8e0);
    FnGuard gb{&fb};
    return sub_14074fa90(a1[0], &p, a1[1], &fb, &fa);
}

// 0x140454ca0: full-screen fill with colour 0x29414fff.
std::uint64_t DrawScreenFill() {
    float w = static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0));
    float h = static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0));
    return sub_1405c51a0(0x29414fffu, 0.0f, 0.0f, w, h);
}

// 0x140454ce0: _Rb_tree<string, ...>::_M_get_insert_unique_pos(key) (.isra:
// key passed as data/length).
NodePair* GetInsertUniquePos(NodePair* out, RbStrTree* t, const char* k, std::uint64_t klen) {
    RbStrNode* header = &t->header;
    RbStrNode* x = header->parent;  // root
    RbStrNode* y;
    bool comp = true;
    if (x == nullptr) {
        y = header;
    } else {
        do {
            y = x;
            comp = gt::b300::StrCompare(k, klen, y->key.ptr, y->key.len) < 0;
            x = comp ? y->left : y->right;
        } while (x != nullptr);
    }
    RbStrNode* j = y;
    if (comp) {
        if (j == header->left) {  // leftmost
            out->first = nullptr;
            out->second = y;
            return out;
        }
        j = static_cast<RbStrNode*>(sub_140aec1b0(j));
    }
    if (gt::b300::StrCompare(j->key.ptr, j->key.len, k, klen) < 0) {
        out->first = nullptr;
        out->second = y;
    } else {
        out->first = j;
        out->second = nullptr;
    }
    return out;
}

// 0x140454e30: print the tile-overlay failure summary and flush stdout.
int PrintOverlayFail(char* self, const char* const* stage_name) {
    // layout: overlay stats +0x3398 (u32 at +0xa8..+0xd0), renderer +0x3388 (+0x2c, +0x30)
    std::uint32_t s_a8 = 0, s_b0 = 0, s_ac = 0, s_b4 = 0, s_b8 = 0, s_cc = 0, s_d0 = 0, s_bc = 0;
    std::uint32_t r_2c = 0, r_30 = 0;
    char* st = F<char*>(self, 0x3398);
    if (st != nullptr) {
        s_a8 = F<std::uint32_t>(st, 0xa8);   // loads
        s_b0 = F<std::uint32_t>(st, 0xb0);   // portraits
        s_ac = F<std::uint32_t>(st, 0xac);   // renders
        s_b4 = F<std::uint32_t>(st, 0xb4);   // unsupported avatar
        s_b8 = F<std::uint32_t>(st, 0xb8);   // unsupported object
        s_cc = F<std::uint32_t>(st, 0xcc);   // drawObject
        s_d0 = F<std::uint32_t>(st, 0xd0);   // layers
        s_bc = F<std::uint32_t>(st, 0xbc);   // faults
    }
    char* r = F<char*>(self, 0x3388);
    if (r != nullptr) {
        r_2c = F<std::uint32_t>(r, 0x2c);    // portraitSubmits
        r_30 = F<std::uint32_t>(r, 0x30);    // face
    }
    sub_1405c0d60(Lit(0x140c56048), GB_G(std::uint32_t, 0x140b9b7a8), GB_G(std::uint32_t, 0x140b9b7ac),
                  *stage_name, s_a8, s_b0, s_ac, r_2c, r_30, s_cc, s_d0, s_b4, s_b8, s_bc);
    return std::fflush(stdout);
}

// 0x140454f30: live item placement step (stages in 0x140b9b7ac):
// 0 = select the item in the inventory bar, 1 = find a free tile and place,
// 2 = wait until the placed tile holds the item and the count dropped.
std::int32_t LivePlaceItemStep(char* const* cap, std::int32_t id, std::int32_t* tx, std::int32_t* ty,
                               const std::int32_t* const* offsets) {
    std::uint32_t& stage = GB_G(std::uint32_t, 0x140b9b7ac);
    std::uint32_t& t0 = GB_G(std::uint32_t, 0x140b9b7b0);
    std::uint32_t& sub = GB_G(std::uint32_t, 0x140b9b7b4);
    std::uint32_t& retry = GB_G(std::uint32_t, 0x140b9b7b8);
    std::int32_t& count = GB_G(std::int32_t, 0x140b9b7d4);

    if (stage == 0) {
        void* const* sel = reinterpret_cast<void* const*>(cap[0]);
        if (sub == 0) {
            sub_1402ce470(static_cast<char*>(sel[0]) + 0xc038);
            std::uint32_t now = *static_cast<std::uint32_t*>(sel[1]);
            sub = 1;
            t0 = now;
            return 0;
        }
        std::uint32_t* clock = static_cast<std::uint32_t*>(sel[1]);
        std::uint32_t dt = *clock - t0;
        if (sub == 1) {
            if (dt <= 0x257) return 0;
            float cur = sub_1402cdf50(static_cast<char*>(sel[0]) + 0xc038);
            char* app = static_cast<char*>(sel[0]);
            float m = 3.9f * F<float>(app, 0xc31c);
            float thr = static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0)) - m;
            if (cur > thr) {
                float v[2];
                sub_1402ce160(v, app + 0xc038);
                sub_140061ac0(sel[0], v[0], v[1]);
                sub_1400ed0b0(sel[0], v[0], v[1]);
                t0 = *static_cast<std::uint32_t*>(sel[1]);
                return 0;
            }
            const std::uint8_t* b = F<const std::uint8_t*>(app, 0xebb0);
            const std::uint8_t* e = F<const std::uint8_t*>(app, 0xebb8);
            const std::uint8_t* it = FindInvItem(b, e, id);
            if (it == e) {
                sub_140305160(Lit(0x140c560f8), id,
                              static_cast<std::uint64_t>(static_cast<std::int64_t>(e - b) >> 2));
                return -1;
            }
            float v[2];
            sub_1402cdf80(v, app + 0xc038, static_cast<std::uint64_t>(static_cast<std::int64_t>(it - b) >> 2));
            sub_140061ac0(sel[0], v[0], v[1]);
            sub_1400ed0b0(sel[0], v[0], v[1]);
            std::uint32_t now = *static_cast<std::uint32_t*>(sel[1]);
            sub = 2;
            t0 = now;
            return 0;
        }
        if (sub == 2) {
            if (dt <= 0x15d) return 0;
            char* app = static_cast<char*>(sel[0]);
            if (id == F<std::int32_t>(app, 0xebe8) && F<std::int32_t>(app, 0xc350) == id) {
                sub_1402ce540(app + 0xc038);
                std::uint32_t now = *static_cast<std::uint32_t*>(sel[1]);
                sub = 3;
                t0 = now;
                return 0;
            }
            std::uint32_t r = retry;
            if (r > 3) {
                sub_140305160(Lit(0x140c56130), id, F<std::uint32_t>(app, 0xebe8), F<std::uint32_t>(app, 0xc350));
                return -1;
            }
            sub = 1;
            retry = r + 1;
            t0 = *clock;
            return 0;
        }
        if (dt > 0x257) {
            GB_G(std::uint64_t, 0x140b9b7b4) = 0;
            stage = 1;
        }
        return 0;
    }

    if (stage == 1) {
        const std::int32_t* p = offsets[0];
        const std::int32_t* pe = p + reinterpret_cast<const std::uint64_t*>(offsets)[1];
        if (p != pe) {
            std::int32_t base = *reinterpret_cast<const std::int32_t*>(cap[1]);
            char* lim = cap[2];
            char* const* pw = reinterpret_cast<char* const*>(cap[3]);
            const std::int32_t* py = reinterpret_cast<const std::int32_t*>(cap[4]);
            std::int32_t skip = GB_G(std::int32_t, 0x140b9b7c4);
            for (; p != pe; ++p) {
                std::int32_t x = *p + base;
                if (x <= 0) continue;
                if (!(x + 1 < F<std::int32_t>(lim, 0x38))) continue;
                char* w = *pw;
                std::uint64_t idx = static_cast<std::uint64_t>(F<std::uint32_t>(w, 0x38)) *
                                        static_cast<std::uint64_t>(static_cast<std::int64_t>(*py)) +
                                    static_cast<std::uint64_t>(static_cast<std::uint32_t>(x));
                char* tile = TileAt(w, idx);
                if (F<std::uint16_t>(tile, 0x14) != 0) continue;
                if (F<std::uint16_t>(tile, 0x16) != 0) continue;
                if (skip == x) continue;
                *tx = x;
                *ty = *py;
                break;
            }
        }
        if (*tx < 0) return -1;
        char* app = cap[5];
        count = sub_140744440(app + 0xeba8, id);
        GB_G(std::uint32_t, 0x140b9b808) = F<std::uint32_t>(app, 0xe030);
        float s = F<float>(app, 0x3ca0);
        float fy = static_cast<float>(static_cast<std::int64_t>(static_cast<std::uint32_t>(*ty)));
        float fx = static_cast<float>(static_cast<std::int64_t>(static_cast<std::uint32_t>(*tx)));
        fy = fy * 32.0f;
        fx = 32.0f * fx;
        fy = fy + 16.0f;
        fy = fy - F<float>(app, 0x3cc4);
        fx = fx + 16.0f;
        fx = fx - F<float>(app, 0x3cc0);
        fy = fy * s;
        fx = fx * s;
        sub_140061ac0(app, fx, fy);
        sub_1400ed0b0(cap[5], fx, fy);
        std::uint32_t now = *reinterpret_cast<const std::uint32_t*>(cap[6]);
        stage = 2;
        t0 = now;
        sub_140305160(Lit(0x140c56158), id, *tx, *ty, count);
        std::fflush(stdout);
        return 0;
    }

    char* w = *reinterpret_cast<char* const*>(cap[3]);
    std::uint64_t idx = static_cast<std::uint64_t>(F<std::uint32_t>(w, 0x38)) *
                            static_cast<std::uint64_t>(static_cast<std::int64_t>(*ty)) +
                        static_cast<std::uint64_t>(static_cast<std::int64_t>(*tx));
    char* tile = TileAt(w, idx);
    std::int32_t placed = F<std::uint16_t>(tile, 0x14);
    if (placed == id) {
        std::int32_t c = sub_140744440(cap[5] + 0xeba8, placed);
        if (count - 1 == c) {
            stage = 0;
            sub = 0;
            return 1;
        }
    }
    std::uint32_t el = *reinterpret_cast<const std::uint32_t*>(cap[6]) - t0;
    return el > 0x2328 ? -1 : 0;
}

namespace {

// "<prefix><a2>|<(int)a3>|<(int)a4>" pushed into the event log.
void ParticleLine(const char* prefix, std::uint64_t prefix_len, std::uint32_t a2, float a3, float a4) {
    RawString ys;
    sub_140001520(&ys, CvtTrunc(a4));
    StrGuard g_ys{&ys};
    RawString xs;
    sub_140001520(&xs, CvtTrunc(a3));
    StrGuard g_xs{&xs};
    RawString num;
    gt::b300::ToStringU32(&num, a2);
    StrGuard g_num{&num};
    RawString t1;
    gt::b300::CatCR(&t1, prefix, prefix_len, &num);
    StrGuard g1{&t1};
    RawString t2;
    gt::b300::CatRC(&t2, &t1, Lit(0x140c561a3), 1);
    StrGuard g2{&t2};
    RawString t3;
    gt::b300::CatRR(&t3, &t2, &xs);
    StrGuard g3{&t3};
    RawString t4;
    gt::b300::CatRC(&t4, &t3, Lit(0x140c561a3), 1);
    StrGuard g4{&t4};
    RawString line;
    gt::b300::CatRR(&line, &t4, &ys);
    StrGuard gl{&line};
    gt::b300::EventLogPushBack(&line);
}

}  // namespace

// 0x1404555d0: event "particle|<id>|<x>|<y>".
void LogParticle(void* /*functor*/, std::uint32_t id, float x, float y) {
    ParticleLine(Lit(0x140c56184), 9, id, x, y);
}

// 0x140455fc0: event "particleV2|<id>|<x>|<y>".
void LogParticleV2(void* /*functor*/, std::uint32_t id, float x, float y) {
    ParticleLine(Lit(0x140c561a5), 11, id, x, y);
}

// 0x1404569b0: event "itemEffect|<v[0]>|item<v[1]>".
void LogItemEffect(void* /*functor*/, const std::int32_t* v) {
    RawString su;
    gt::b300::ToStringU32(&su, static_cast<std::uint32_t>(v[1]));
    StrGuard g_su{&su};
    RawString si;
    gt::b300::ToStringI32(&si, v[0]);
    StrGuard g_si{&si};
    RawString t1;
    gt::b300::CatCR(&t1, Lit(0x140c561b1), 11, &si);
    StrGuard g1{&t1};
    RawString t2;
    gt::b300::CatRC(&t2, &t1, Lit(0x140c561bd), 5);
    StrGuard g2{&t2};
    RawString line;
    gt::b300::CatRR(&line, &t2, &su);
    StrGuard gl{&line};
    gt::b300::EventLogPushBack(&line);
}

// 0x140457310: event "notify|<a>|<b>|<c>|<flag>".
void LogNotify(void* /*functor*/, const RawString* a, const RawString* b, const RawString* c,
               std::uint8_t flag) {
    RawString sf;
    sub_140001520(&sf, static_cast<std::int32_t>(flag));
    StrGuard g_sf{&sf};
    RawString s;
    gt::b300::StrInitEmpty(&s);
    StrGuard g_s{&s};
    gt::b300::StrConcatInto(&s, Lit(0x140c561c3), 7, a->ptr, a->len);
    RawString t1;
    gt::b300::CatRC(&t1, &s, Lit(0x140c561a3), 1);
    StrGuard g1{&t1};
    RawString t2;
    gt::b300::CatRC(&t2, &t1, b->ptr, b->len);
    StrGuard g2{&t2};
    RawString t3;
    gt::b300::CatRC(&t3, &t2, Lit(0x140c561a3), 1);
    StrGuard g3{&t3};
    RawString t4;
    gt::b300::CatRC(&t4, &t3, c->ptr, c->len);
    StrGuard g4{&t4};
    RawString t5;
    gt::b300::CatRC(&t5, &t4, Lit(0x140c561a3), 1);
    StrGuard g5{&t5};
    RawString line;
    gt::b300::CatRR(&line, &t5, &sf);
    StrGuard gl{&line};
    gt::b300::EventLogPushBack(&line);
}

// 0x140457b20: event "tradeStart|<name>|<n>".
void LogTradeStart(void* /*functor*/, const RawString* name, std::int32_t n) {
    RawString sn;
    gt::b300::ToStringI32(&sn, n);
    StrGuard g_sn{&sn};
    RawString s;
    gt::b300::StrInitEmpty(&s);
    StrGuard g_s{&s};
    gt::b300::StrConcatInto(&s, Lit(0x140c561cb), 11, name->ptr, name->len);
    RawString t1;
    gt::b300::CatRC(&t1, &s, Lit(0x140c561a3), 1);
    StrGuard g1{&t1};
    RawString line;
    gt::b300::CatRR(&line, &t1, &sn);
    StrGuard gl{&line};
    gt::b300::EventLogPushBack(&line);
}

// 0x1404581a0: event "tradeStatus|<n>|<text>".
void LogTradeStatus(void* /*functor*/, std::int32_t n, const RawString* text) {
    RawString sn;
    gt::b300::ToStringI32(&sn, n);
    StrGuard g_sn{&sn};
    RawString t1;
    gt::b300::CatCR(&t1, Lit(0x140c561d7), 12, &sn);
    StrGuard g1{&t1};
    RawString t2;
    gt::b300::CatRC(&t2, &t1, Lit(0x140c561a3), 1);
    StrGuard g2{&t2};
    RawString line;
    gt::b300::CatRC(&line, &t2, text->ptr, text->len);
    StrGuard gl{&line};
    gt::b300::EventLogPushBack(&line);
}

// 0x140458770: event "posSound|<(int)x>|<(int)y>|<name>".
void LogPosSound(void* /*functor*/, float x, float y, const RawString* name) {
    RawString sy;
    sub_140001520(&sy, CvtTrunc(y));
    StrGuard g_sy{&sy};
    RawString sx;
    sub_140001520(&sx, CvtTrunc(x));
    StrGuard g_sx{&sx};
    RawString t1;
    gt::b300::CatCR(&t1, Lit(0x140c561e4), 9, &sx);
    StrGuard g1{&t1};
    RawString t2;
    gt::b300::CatRC(&t2, &t1, Lit(0x140c561a3), 1);
    StrGuard g2{&t2};
    RawString t3;
    gt::b300::CatRR(&t3, &t2, &sy);
    StrGuard g3{&t3};
    RawString t4;
    gt::b300::CatRC(&t4, &t3, Lit(0x140c561a3), 1);
    StrGuard g4{&t4};
    RawString line;
    gt::b300::CatRC(&line, &t4, name->ptr, name->len);
    StrGuard gl{&line};
    gt::b300::EventLogPushBack(&line);
}

// 0x140458dd0: audio statistics snapshot (15 counters at +0x1128) plus the
// live counters of the active stream (+0x1178) and the pending totals.
std::uint32_t* AudioStatsSnapshot(std::uint32_t* out, const char* a) {
    std::memcpy(out, a + 0x1128, 16);
    std::memcpy(out + 4, a + 0x1138, 16);
    std::memcpy(out + 8, a + 0x1148, 16);
    std::memcpy(out + 11, a + 0x1154, 16);
    const char* s = F<const char*>(a, 0x1178);
    if (s != nullptr) {
        std::uint32_t v2 = F<std::uint32_t>(s, 0xc0);
        std::uint32_t v3 = F<std::uint32_t>(s, 0xd4);
        std::uint32_t v0 = F<std::uint32_t>(s, 0xb4);
        std::uint32_t v1 = F<std::uint32_t>(s, 0xb8);
        out[4] += F<std::uint32_t>(s, 0xbc);
        out[0] += v0;
        out[1] += v1;
        out[2] += v2;
        out[3] += v3;
    }
    out[5] += F<std::uint32_t>(a, 0x1164);
    for (int i = 0; i < 4; ++i) out[11 + i] += F<std::uint32_t>(a, 0x10e8 + 4 * i);
    return out;
}

// 0x140458e70: _Rb_tree<string, 8-byte value>::_M_erase (node size 0x48).
void EraseStrTree(RbStrNode* x) {
    while (x != nullptr) {
        sub_140458e70(x->right);
        RbStrNode* y = x->left;
        if (x->key.ptr != x->key.buf) sub_140af1ff0(x->key.ptr, x->key.cap + 1);
        sub_140af1ff0(x, 0x48);
        x = y;
    }
}

// 0x140459150: _Rb_tree<string, ...>::_M_get_insert_hint_unique_pos (.isra).
NodePair* GetInsertHintUniquePos(NodePair* out, RbStrTree* t, RbStrNode* pos, const char* k,
                                 std::uint64_t klen) {
    using gt::b300::StrCompare;
    RbStrNode* header = &t->header;
    if (pos == header) {
        RbStrNode* rm = header->right;  // rightmost
        if (reinterpret_cast<std::uint64_t*>(t)[5] != 0 &&
            StrCompare(rm->key.ptr, rm->key.len, k, klen) < 0) {
            out->first = nullptr;
            out->second = rm;
            return out;
        }
        sub_140454ce0(out, t, k, klen);
        return out;
    }
    if (StrCompare(k, klen, pos->key.ptr, pos->key.len) < 0) {
        if (header->left == pos) {
            out->first = pos;
            out->second = pos;
            return out;
        }
        RbStrNode* before = static_cast<RbStrNode*>(sub_140aec1b0(pos));
        if (StrCompare(before->key.ptr, before->key.len, k, klen) < 0) {
            if (before->right == nullptr) {
                out->first = nullptr;
                out->second = before;
            } else {
                out->first = pos;
                out->second = pos;
            }
            return out;
        }
        sub_140454ce0(out, t, k, klen);
        return out;
    }
    if (StrCompare(pos->key.ptr, pos->key.len, k, klen) < 0) {
        if (header->right == pos) {
            out->first = nullptr;
            out->second = pos;
            return out;
        }
        RbStrNode* after = static_cast<RbStrNode*>(sub_140aec260(pos));
        if (StrCompare(k, klen, after->key.ptr, after->key.len) < 0) {
            if (pos->right == nullptr) {
                out->first = nullptr;
                out->second = pos;
            } else {
                out->first = after;
                out->second = after;
            }
            return out;
        }
        sub_140454ce0(out, t, k, klen);
        return out;
    }
    out->first = pos;
    out->second = nullptr;
    return out;
}

// 0x140459420: std::ifstream(dir + "/" + name).good().
bool FileReadable(const RawString* dir, const char* name) {
    RawString s;
    gt::b300::StrInitEmpty(&s);
    StrGuard g_s{&s};
    gt::b300::StrConcatInto(&s, dir->ptr, dir->len, Lit(0x140c561ee), 1);
    std::uint64_t n = std::strlen(name);
    RawString path;
    gt::b300::CatRC(&path, &s, name, n);
    StrGuard g_path{&path};

    // std::ifstream: istream +0 (vptr, gcount), filebuf +0x10, basic_ios +0xe0.
    alignas(16) char f[0x1e8];
    char* ios = f + 0xe0;
    char** vtt = GB_G(char**, 0x140d07de0);
    FstreamGuard g{f, ios, nullptr, nullptr, true, 0x10};
    sub_140ae79c0(ios);
    g.stage = 1;
    F<std::uint16_t>(ios, 0xe0) = 0;
    F<std::uint64_t>(ios, 0xe8) = 0;
    F<std::uint64_t>(ios, 0xf0) = 0;
    F<char*>(ios, 0) = GB_G(char*, 0x140d092a0) + 0x10;
    char* vtt1 = vtt[1];
    char* vtt2 = vtt[2];
    g.vtt1 = vtt1;
    g.vtt2 = vtt2;
    F<std::uint64_t>(ios, 0xf8) = 0;
    F<std::uint64_t>(ios, 0x100) = 0;
    F<std::uint64_t>(ios, 0xd8) = 0;
    F<char*>(f, 0) = vtt1;
    F<char*>(f, *reinterpret_cast<std::int64_t*>(vtt1 - 0x18)) = vtt2;
    F<std::uint64_t>(f, 8) = 0;
    sub_140ae89c0(f + *reinterpret_cast<std::int64_t*>(vtt1 - 0x18), nullptr);
    char* vt = GB_G(char*, 0x140d08ee0);
    F<char*>(f, 0) = vt + 0x18;
    F<char*>(ios, 0) = vt + 0x40;
    sub_140ab24b0(f + 0x10);
    g.stage = 2;
    sub_140ae89c0(ios, f + 0x10);
    void* opened = sub_140ab0a60(f + 0x10, path.ptr, 8);
    char* cios = f + *reinterpret_cast<std::int64_t*>(F<char*>(f, 0) - 0x18);
    if (opened != nullptr)
        sub_140ae8be0(cios, 0);
    else
        sub_140ae8be0(cios, F<std::uint32_t>(cios, 0x20) | 4);
    g.stage = 0;

    // ~ifstream (inlined)
    F<char*>(f, 0) = vt + 0x18;
    F<char*>(ios, 0) = vt + 0x40;
    std::uint32_t state = F<std::uint32_t>(ios, 0x20);
    F<char*>(f, 0x10) = GB_G(char*, 0x140d08e90) + 0x10;
    try {
        sub_140ab0eb0(f + 0x10);
    } catch (...) {
    }
    sub_140aa7310(f + 0x58);
    F<char*>(f, 0x10) = GB_G(char*, 0x140d08f30) + 0x10;
    sub_140ace280(f + 0x48);
    F<char*>(f, 0) = vtt1;
    F<char*>(f, *reinterpret_cast<std::int64_t*>(vtt1 - 0x18)) = vtt2;
    F<char*>(ios, 0) = GB_G(char*, 0x140d092a0) + 0x10;
    F<std::uint64_t>(f, 8) = 0;
    sub_140ae7a60(ios);
    return state == 0;
}

// 0x1404597e0: std::ofstream(dir + "/" + name) << "1\n" (marker file).
void WriteMarkerFile(const RawString* dir, const char* name) {
    RawString s;
    gt::b300::StrInitEmpty(&s);
    StrGuard g_s{&s};
    gt::b300::StrConcatInto(&s, dir->ptr, dir->len, Lit(0x140c561ee), 1);
    std::uint64_t n = std::strlen(name);
    RawString path;
    gt::b300::CatRC(&path, &s, name, n);
    StrGuard g_path{&path};

    // std::ofstream: ostream +0 (vptr), filebuf +8, basic_ios +0xd8.
    alignas(16) char f[0x1e0];
    char* ios = f + 0xd8;
    FstreamGuard g{f, ios, nullptr, nullptr, false, 8};
    sub_140ae79c0(ios);
    g.stage = 1;
    F<std::uint64_t>(ios, 0xe8) = 0;
    F<std::uint64_t>(ios, 0xf0) = 0;
    F<std::uint64_t>(ios, 0xf8) = 0;
    F<std::uint64_t>(ios, 0x100) = 0;
    F<char*>(ios, 0) = GB_G(char*, 0x140d092a0) + 0x10;
    F<std::uint16_t>(ios, 0xe0) = 0;
    char** vtt = GB_G(char**, 0x140d07df0);
    F<std::uint64_t>(ios, 0xd8) = 0;
    char* vtt1 = vtt[1];
    char* vtt2 = vtt[2];
    g.vtt1 = vtt1;
    g.vtt2 = vtt2;
    char* vb = f + *reinterpret_cast<std::int64_t*>(vtt1 - 0x18);
    F<char*>(f, 0) = vtt1;
    F<char*>(vb, 0) = vtt2;
    sub_140ae89c0(vb, nullptr);
    char* vt = GB_G(char*, 0x140d08ef0);
    F<char*>(f, 0) = vt + 0x18;
    F<char*>(ios, 0) = vt + 0x40;
    sub_140ab24b0(f + 8);
    g.stage = 2;
    sub_140ae89c0(ios, f + 8);
    void* opened = sub_140ab0a60(f + 8, path.ptr, 0x10);
    char* cios = f + *reinterpret_cast<std::int64_t*>(F<char*>(f, 0) - 0x18);
    if (opened != nullptr)
        sub_140ae8be0(cios, 0);
    else
        sub_140ae8be0(cios, F<std::uint32_t>(cios, 0x20) | 4);
    g.stage = 3;
    sub_140aeb180(f, Lit(0x140c561f0), 2);
    g.stage = 0;

    // ~ofstream (inlined)
    F<char*>(ios, 0) = vt + 0x40;
    F<char*>(f, 0) = vt + 0x18;
    F<char*>(f, 8) = GB_G(char*, 0x140d08e90) + 0x10;
    try {
        sub_140ab0eb0(f + 8);
    } catch (...) {
    }
    sub_140aa7310(f + 0x50);
    F<char*>(f, 8) = GB_G(char*, 0x140d08f30) + 0x10;
    sub_140ace280(f + 0x40);
    F<char*>(f, 0) = vtt1;
    F<char*>(f, *reinterpret_cast<std::int64_t*>(vtt1 - 0x18)) = vtt2;
    F<char*>(ios, 0) = GB_G(char*, 0x140d092a0) + 0x10;
    sub_140ae7a60(ios);
}

// 0x140459ba0: any string in [v.begin, v.end) contains needle.
std::uint32_t AnyContains(RawString* const* v, const RawString* needle) {
    RawString* end = v[1];
    for (RawString* p = v[0]; p != end; ++p) {
        if (sub_140a3ac60(p, needle->ptr, 0, needle->len) != static_cast<std::uint64_t>(-1)) return 1;
    }
    return 0;
}

// 0x140459c00: spotlight failure dump (seen console / bubble texts).
int PrintSpotlightFail(const char* const* name, const char* reason) {
    sub_1405c0d60(Lit(0x140c561f8), *name, GB_G(std::uint32_t, 0x140def5c8), GB_G(std::uint32_t, 0x140def5cc),
                  reason);
    RawString* p = GB_G(RawString*, 0x140def670);
    RawString* e = GB_G(RawString*, 0x140def678);
    for (; p != e; ++p) sub_140305160(Lit(0x140c5622a), p->ptr);
    p = GB_G(RawString*, 0x140def688);
    e = GB_G(RawString*, 0x140def690);
    for (; p != e; ++p) sub_140305160(Lit(0x140c56240), p->ptr);
    return std::fflush(stdout);
}

// 0x140459cb0: "LIVE flags <label>:" + " net<id><(local)> flags=.. recv=.." for
// every peer in the map at +0x148.
void PrintPeerFlags(char* self, const char* label) {
    RawString s;
    gt::b300::StrInitEmpty(&s);
    StrGuard g{&s};
    char* header = self + 0x148;
    for (char* nd = F<char*>(self, 0x158); nd != header; nd = static_cast<char*>(sub_140aec260(nd))) {
        const char* local = F<std::uint8_t>(nd, 0xa0) != 0 ? Lit(0x140c56255) : Lit(0x140c5625d);
        char buf[0x60];
        sub_1409d5840(buf, 0x60, Lit(0x140c5625e), F<std::int32_t>(nd, 0x20), local, F<std::uint32_t>(nd, 0xb8),
                      static_cast<std::uint32_t>(F<std::uint8_t>(nd, 0xf5)));
        std::uint64_t n = std::strlen(buf);
        if (gt::b300::kStrMax - s.len < n) sub_140b99a30(gt::b300::AppendWhat());
        sub_140ad2390(&s, buf, n);
    }
    sub_140305160(Lit(0x140c5627a), label, s.ptr);
    std::fflush(stdout);
}

// 0x140459e20: lighting state summary string.
RawString* LightingSummary(RawString* out, const float* v) {
    char buf[0xa0];
    sub_1409d5840(buf, 0xa0, Lit(0x140c56290), static_cast<double>(v[0]), static_cast<double>(v[1]),
                  static_cast<double>(v[2]), static_cast<double>(v[3]), static_cast<double>(v[4]),
                  static_cast<double>(v[5]));
    out->ptr = out->buf;
    std::uint64_t n = std::strlen(buf);
    std::uint64_t len = n;
    char* dst = out->buf;
    if (n > 15) {
        dst = sub_140ad2550(out, &len, 0);
        out->ptr = dst;
        out->cap = len;
        std::memcpy(dst, buf, n);
        dst = out->ptr;
    } else if (n == 1) {
        out->buf[0] = buf[0];
    } else if (n != 0) {
        std::memcpy(dst, buf, n);
        dst = out->ptr;
    }
    dst[len] = 0;
    out->len = len;
    return out;
}

// 0x14045a0b0: World tile at (x, y) with range check.
char* WorldTileAt(char* w, std::int32_t x, std::int32_t y) {
    std::uint64_t idx = static_cast<std::uint64_t>(F<std::uint32_t>(w, 0x38)) *
                            static_cast<std::uint64_t>(static_cast<std::int64_t>(y)) +
                        static_cast<std::uint64_t>(static_cast<std::int64_t>(x));
    return TileAt(w, idx);
}

// 0x14045a110: live inventory selection step (state in 0x140def5d4,
// retries in 0x140def5d8, timestamp in 0x140def5d0); 1 when finished.
std::int32_t LiveSelectItemStep(void* const* cap, std::int32_t id) {
    std::uint32_t& sub = GB_G(std::uint32_t, 0x140def5d4);
    std::uint32_t& t0 = GB_G(std::uint32_t, 0x140def5d0);
    std::uint32_t& retry = GB_G(std::uint32_t, 0x140def5d8);
    if (sub == 0) {
        sub_1402ce470(static_cast<char*>(cap[0]) + 0xc038);
        std::uint32_t now = *static_cast<std::uint32_t*>(cap[1]);
        sub = 1;
        t0 = now;
        return 0;
    }
    std::uint32_t* clock = static_cast<std::uint32_t*>(cap[1]);
    std::uint32_t dt = *clock - t0;
    if (sub == 1) {
        if (dt <= 0x257) return 0;
        float cur = sub_1402cdf50(static_cast<char*>(cap[0]) + 0xc038);
        char* app = static_cast<char*>(cap[0]);
        float m = 3.9f * F<float>(app, 0xc31c);
        float thr = static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0)) - m;
        if (cur > thr) {
            float v[2];
            sub_1402ce160(v, app + 0xc038);
            sub_140061ac0(cap[0], v[0], v[1]);
            sub_1400ed0b0(cap[0], v[0], v[1]);
            t0 = *static_cast<std::uint32_t*>(cap[1]);
            return 0;
        }
        const std::uint8_t* b = F<const std::uint8_t*>(app, 0xebb0);
        const std::uint8_t* e = F<const std::uint8_t*>(app, 0xebb8);
        const std::uint8_t* it = FindInvItem(b, e, id);
        if (it == e) {
            sub_140305160(Lit(0x140c560f8), id, static_cast<std::uint64_t>(static_cast<std::int64_t>(e - b) >> 2));
            return -1;
        }
        float v[2];
        sub_1402cdf80(v, app + 0xc038, static_cast<std::uint64_t>(static_cast<std::int64_t>(it - b) >> 2));
        sub_140061ac0(cap[0], v[0], v[1]);
        sub_1400ed0b0(cap[0], v[0], v[1]);
        std::uint32_t now = *static_cast<std::uint32_t*>(cap[1]);
        sub = 2;
        t0 = now;
        return 0;
    }
    if (sub == 2) {
        if (dt <= 0x15d) return 0;
        char* app = static_cast<char*>(cap[0]);
        if (F<std::int32_t>(app, 0xebe8) == id && F<std::int32_t>(app, 0xc350) == id) {
            sub_1402ce540(app + 0xc038);
            std::uint32_t now = *static_cast<std::uint32_t*>(cap[1]);
            sub = 3;
            t0 = now;
            return 0;
        }
        std::uint32_t r = retry;
        if (r > 3) {
            sub_140305160(Lit(0x140c56130), id, F<std::uint32_t>(app, 0xebe8), F<std::uint32_t>(app, 0xc350));
            return -1;
        }
        sub = 1;
        retry = r + 1;
        t0 = *clock;
        return 0;
    }
    if (dt > 0x257) {
        GB_G(std::uint64_t, 0x140def5d4) = 0;
        return 1;
    }
    return 0;
}

// 0x14045a460: lambda (const vec2&): move the camera/selection to p, clear
// +0x11448 and forward to sub_1405d3270(1, x, y, 0).
std::uint64_t MoveToPointLambda(void* const* cap, const float* p) {
    sub_140061ac0(cap[0], p[0], p[1]);
    F<std::uint8_t>(cap[0], 0x11448) = 0;
    return sub_1405d3270(1, p[0], p[1], 0);
}

}  // namespace gt::testharness

GB_HOOK(0x140453b20, gt::testharness::BytesU32)
GB_HOOK(0x140453c10, gt::testharness::BytesU16)
GB_HOOK(0x140453cb0, gt::testharness::SaveAndPauseAudio)
GB_HOOK(0x140453dc0, gt::testharness::ResumeAfterFocus)
GB_HOOK(0x1404540d0, gt::testharness::SendPacketLambda)
GB_HOOK(0x140454260, gt::testharness::AppendBytes)
GB_HOOK(0x140454270, gt::testharness::BuildHelloPayload)
GB_HOOK(0x140454ab0, gt::testharness::SendType5)
GB_HOOK(0x140454ca0, gt::testharness::DrawScreenFill)
GB_HOOK(0x140454ce0, gt::testharness::GetInsertUniquePos)
GB_HOOK(0x140454e30, gt::testharness::PrintOverlayFail)
GB_HOOK(0x140454f30, gt::testharness::LivePlaceItemStep)
GB_HOOK(0x1404555d0, gt::testharness::LogParticle)
GB_HOOK(0x140455fc0, gt::testharness::LogParticleV2)
GB_HOOK(0x1404569b0, gt::testharness::LogItemEffect)
GB_HOOK(0x140457310, gt::testharness::LogNotify)
GB_HOOK(0x140457b20, gt::testharness::LogTradeStart)
GB_HOOK(0x1404581a0, gt::testharness::LogTradeStatus)
GB_HOOK(0x140458770, gt::testharness::LogPosSound)
GB_HOOK(0x140458dd0, gt::testharness::AudioStatsSnapshot)
GB_HOOK(0x140458e70, gt::testharness::EraseStrTree)
GB_HOOK(0x140459150, gt::testharness::GetInsertHintUniquePos)
GB_HOOK(0x140459420, gt::testharness::FileReadable)
GB_HOOK(0x1404597e0, gt::testharness::WriteMarkerFile)
GB_HOOK(0x140459ba0, gt::testharness::AnyContains)
GB_HOOK(0x140459c00, gt::testharness::PrintSpotlightFail)
GB_HOOK(0x140459cb0, gt::testharness::PrintPeerFlags)
GB_HOOK(0x140459e20, gt::testharness::LightingSummary)
GB_HOOK(0x14045a0b0, gt::testharness::WorldTileAt)
GB_HOOK(0x14045a110, gt::testharness::LiveSelectItemStep)
GB_HOOK(0x14045a460, gt::testharness::MoveToPointLambda)
