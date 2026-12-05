// Batch gt-0302 (index 301): gt-app functions at 0x14045a4b0 .. 0x1404645e0.
//
// Pre-conversion pass. Translated from text/chunks/14045a4b0.asm and the
// ida-full Hex-Rays output. Most functions belong to the offline
// verification harness of App (App::VerifyNewUserNetwork /
// App::VerifySpotlightNetwork, names from the typeinfo objects the
// std::function / boost::function managers return): small lambda managers,
// callbacks that record received "LIVE rx" / "NEWUSER rx" events into the
// harness state and log them, the atexit destructors of the two harness
// state objects, and a few dialog/text helpers.
//
// Harness state objects (layout: opaque, GB_FIELD by observed offset):
//   *[0x140d04b30] == 0x140def5c0:
//     +0x048 vector<T> storage (begin, -, end_of_storage at +0x58)
//     +0x0b0 vector<string> "console" lines
//     +0x0c8 vector<string> "bubble" lines
//     +0x0e0 vector<string> "dialog" lines
//     +0x0f8 / +0x108 {ptr, ctrl} pairs (released via sub_140006e40 + weak release)
//   0x140def760 (direct): +0x00 int phase, +0x18 vector<string> (0x140def778),
//     +0x30..+0x80 six {ptr, ctrl} pairs, counters at 0x140def7f0/7f4/7f8,
//     strings at 0x140def800/820/840/860.
//
// The three very large functions of the batch (0x14045a4b0, 0x14045c9f0,
// 0x140461750: harness state machines of 8-12 KB) are left for a dedicated pass.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_301_types.hpp"

using gt::app::b301::RawStr;
using gt::app::b301::RawStrVec;
using gt::app::b301::Rec20;

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                                // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                        // operator delete(void*, size_t)
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);  // string::_M_create
RawStr* sub_140ad2390(void* str, const char* s, std::uint64_t n);       // string::_M_append
void sub_140ad2260(void* str, std::uint64_t n);                         // string::reserve
void sub_140ad2440(void* dst, const void* src);                         // string::_M_assign
RawStr* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t len1, const char* s,
                      std::uint64_t len2);                              // string::_M_replace
void sub_1400883a0(void* str, const char* src, std::uint64_t len);      // string::_M_construct<true>
void sub_140075c40(void* str, const char* s, void* alloc);              // string(const char*, const alloc&)
void sub_140001520(void* out_str, std::int32_t v);                      // std::to_string(int)
[[noreturn]] void sub_140b99a30(const char* what);                      // std::__throw_length_error
[[noreturn]] void sub_140b99940(const char* what);                      // std::__throw_logic_error
bool sub_140a847f0(const void* self, const void* other);                // std::type_info::operator==
void sub_14008a470(void* vec, const void* str);                         // vector<string>::_M_realloc_append
void sub_14015d8b0(void* vec, void* str);                               // vector<string>::emplace_back(&&)
void sub_1400014a0(void* ctrl);                                         // sp_counted_base::destroy (default)
std::uint64_t sub_1409e1260(const char* s) __asm__("strlen");          // strlen (CRT import thunk)
void* sub_1409e1470(void* d, const void* s, std::uint64_t n) __asm__("memcpy");  // memcpy (CRT import thunk)
void* __acrt_iob_func(unsigned idx);
int fflush(void* f);

// original code
void sub_1400111d0(void* app);                                          // application object constructor
char* sub_140008d50();                                                  // GetApp()
void sub_140305160(const char* fmt, ...);                               // self-test logger
void sub_1405c0d60(const char* fmt, ...);                               // failure log
void sub_140006e40(void* p);
void sub_140061ac0(void* game, float x, float y);
void sub_1405d3270(int phase, float x, float y, int finger);
void sub_1405f7850(void* ent, float a, float b, std::int32_t c, std::int32_t d);
void sub_1405f3f70(void* entity, std::int32_t a2, std::int32_t a3);
void* sub_1405e98f0(void* ent, void* name);                             // child entity by name
char* sub_1405cfad0(void* map, void* key);                              // variant lookup
void sub_14045f700(const char* tag, const RawStr* msg);
}

namespace gt::app {
namespace {

using u8 = std::uint8_t;

// ---- std::string helpers (inline libstdc++ code of the original) ---------

struct LocalStr {
    RawStr s;
    LocalStr() {
        s.p = s.buf;
        s.len = 0;
        s.buf[0] = 0;
    }
    ~LocalStr() {
        if (s.p != s.buf) sub_140af1ff0(s.p, s.cap + 1);
    }
    LocalStr(const LocalStr&) = delete;
    LocalStr& operator=(const LocalStr&) = delete;
};

inline void FreeStr(RawStr* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// Construct n bytes of src into an empty local string (inline
// basic_string(const char*, size_t) / substr copy).
inline void ConstructN(RawStr* s, const char* src, std::uint64_t n) {
    std::uint64_t cap = n;
    if (n > 0xf) {
        char* d = sub_140ad2550(s, &cap, 0);
        s->p = d;
        s->cap = cap;
        sub_1409e1470(d, src, n);
    } else if (n == 1) {
        s->buf[0] = src[0];
    } else if (n != 0) {
        sub_1409e1470(s->buf, src, n);
    }
    s->p[cap] = 0;
    s->len = cap;
}

// basic_string(basic_string&&) from the reference returned by _M_append.
inline void MoveOut(RawStr* dst, RawStr* src) {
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

// append(const char*, n) with the inline _M_check_length.
inline RawStr* AppendChecked(RawStr* s, const char* p, std::uint64_t n) {
    if (0x7ffffffffffffffeull - s->len < n) sub_140b99a30(GB_GP(const char, 0x140c580d1));
    return sub_140ad2390(s, p, n);
}

// operator+(string&&, string&&)
inline RawStr* PlusRR(RawStr* lhs, RawStr* rhs) {
    std::uint64_t size = lhs->len + rhs->len;
    bool use_rhs;
    if (lhs->p == lhs->buf)
        use_rhs = size > 0xf && rhs->p != rhs->buf;
    else
        use_rhs = lhs->cap < size && rhs->p != rhs->buf;
    if (use_rhs && rhs->cap >= size) return sub_140acf670(rhs, 0, 0, lhs->p, lhs->len);
    return AppendChecked(lhs, rhs->p, rhs->len);
}

// vector<string>::~vector
inline void DestroyStrVec(RawStrVec* v) {
    RawStr* e = v->end;
    RawStr* b = v->begin;
    if (e != b) {
        do {
            FreeStr(b);
            ++b;
        } while (e != b);
        b = v->begin;
    }
    if (b != nullptr)
        sub_140af1ff0(b, static_cast<std::uint64_t>(reinterpret_cast<char*>(v->cap) -
                                                    reinterpret_cast<char*>(b)));
}

// sp_counted_base::weak_release (devirtualized _M_destroy check)
inline void WeakRelease(void* ctrl) {
    if (ctrl == nullptr) return;
    if (__atomic_sub_fetch(&GB_FIELD(std::int32_t, ctrl, 0xc), 1, __ATOMIC_ACQ_REL) != 0) return;
    auto destroy = GB_VCALL(void(void*), ctrl, 0x18);
    if (destroy == &sub_1400014a0)
        GB_VCALL(void(void*), ctrl, 0x8)(ctrl);
    else
        destroy(ctrl);
}

inline void ReleasePair(u8* pair) {
    sub_140006e40(pair);
    WeakRelease(GB_FIELD(void*, pair, 0x8));
}

inline u8* HarnessState() { return GB_G(u8*, 0x140d04b30); }

// ---- App singleton (inline GetApp) ----------------------------------------

struct DeleteGuard {
    void* p;
    std::uint64_t n;
    ~DeleteGuard() {
        if (p != nullptr) sub_140af1ff0(p, n);
    }
};

inline u8* LazyApp() {
    u8* app = static_cast<u8*>(*GB_G(void**, 0x140d04b70));
    if (app == nullptr) {
        app = static_cast<u8*>(sub_140af2030(0x115f0));
        {
            DeleteGuard g{app, 0x115f0};
            sub_1400111d0(app);
            g.p = nullptr;
        }
        *GB_G(void**, 0x140d04b70) = app;
    }
    return app;
}

// boost::function functor_manager of an empty in-place functor:
// op 0..2 (clone/move/destroy) nothing, 3 check_functor_type, >=4 get_functor_type_tag.
inline void BoostEmptyManager(void* in_buffer, void* out_buffer, std::uint32_t op, const void* ti) {
    if (op == 4) {
        GB_FIELD(const void*, out_buffer, 0) = ti;
        GB_FIELD(std::uint16_t, out_buffer, 8) = 0;
        return;
    }
    if (op <= 2) return;
    if (op != 3) {
        GB_FIELD(const void*, out_buffer, 0) = ti;
        GB_FIELD(std::uint16_t, out_buffer, 8) = 0;
        return;
    }
    bool same = sub_140a847f0(GB_FIELD(const void*, out_buffer, 0), ti);
    GB_FIELD(void*, out_buffer, 0) = same ? in_buffer : nullptr;
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x14045c7e0: [] { return !GetApp()->flag_1e4; }
std::uint32_t AppFlag1e4Inverted() {
    u8* app = LazyApp();
    return static_cast<u8>(app[0x1e4] ^ 1);
}

// 0x14045c850: [](int which) { return which ? app->value_1d4 : app->value_1cc; }
std::uint32_t AppTimeSelect(void* /*functor*/, const std::int32_t* which) {
    u8* app = static_cast<u8*>(*GB_G(void**, 0x140d04b70));
    std::int32_t w = *which;
    if (app == nullptr) app = LazyApp();
    if (w != 0) return GB_FIELD(std::uint32_t, app, 0x1d4);
    return GB_FIELD(std::uint32_t, app, 0x1cc);
}

// 0x14045c8e0
std::uint32_t AppTimeByFlag() {
    u8* app = LazyApp();
    if (app[0x1e4] != 0) return GB_FIELD(std::uint32_t, app, 0x1cc);
    return GB_FIELD(std::uint32_t, app, 0x1d4);
}

// 0x14045c960: same, the value is re-read through GetApp().
std::uint32_t AppTimeByFlag2() {
    u8* app = LazyApp();
    if (app[0x1e4] != 0) return GB_FIELD(std::uint32_t, sub_140008d50(), 0x1cc);
    return GB_FIELD(std::uint32_t, sub_140008d50(), 0x1d4);
}

// 0x14045ea00: std::function _M_manager of
// App::VerifySpotlightNetwork()::{lambda(std::string const&)#1} (empty, local).
std::uint32_t SpotlightLambda1_Manager(void** dest, void* source, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c5aca0);
        return 0;
    }
    if (op == 1) *dest = source;
    return 0;
}

// 0x14045ea30: std::function<bool()> invoker; captures {A*, B*}.
// A->+0xe08 == 6 and B's std::map<int,...> at +0x148 contains key B->+0x188.
bool SpotlightLambda_Invoke(void* const* cap) {
    if (GB_FIELD(std::int32_t, cap[0], 0xe08) != 6) return false;
    u8* b = static_cast<u8*>(cap[1]);
    u8 r = b[0x18c];
    if (r == 0) return false;
    u8* node = GB_FIELD(u8*, b, 0x150);
    if (node == nullptr) return false;
    u8* header = b + 0x148;
    std::int32_t key = GB_FIELD(std::int32_t, b, 0x188);
    u8* y = header;
    do {
        u8* left = GB_FIELD(u8*, node, 0x10);
        u8* right = GB_FIELD(u8*, node, 0x18);
        if (key > GB_FIELD(std::int32_t, node, 0x20)) {
            node = right;
        } else {
            y = node;
            node = left;
        }
    } while (node != nullptr);
    if (header == y) return false;
    return key >= GB_FIELD(std::int32_t, y, 0x20);
}

// 0x14045eab0: std::function _M_manager of
// App::VerifyNewUserNetwork()::{lambda(std::string const&)#2} (empty, local).
std::uint32_t NewUserLambdaStr0_Manager(void** dest, void* source, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c5abe0);
        return 0;
    }
    if (op == 1) *dest = source;
    return 0;
}

// 0x14045eae0: console line callback: harness.console.push_back(line); log; fflush(stdout).
int LiveRxConsole(void* /*functor*/, const RawStr* line) {
    RawStrVec* v = reinterpret_cast<RawStrVec*>(HarnessState() + 0xb0);
    RawStr* end = v->end;
    if (end == v->cap) {
        sub_14008a470(v, line);
    } else {
        std::uint64_t n = line->len;
        char* d = end->buf;
        end->p = d;
        const char* s = line->p;
        std::uint64_t cap = n;
        if (n > 0xf) {
            d = sub_140ad2550(end, &cap, 0);
            end->p = d;
            end->cap = cap;
            if (cap != 0) sub_1409e1470(d, s, cap + 1);
            else *d = *s;
        } else if (n != 0) {
            sub_1409e1470(d, s, n + 1);
        } else {
            *d = *s;
        }
        end->len = cap;
        reinterpret_cast<RawStrVec*>(HarnessState() + 0xb0)->end += 1;
    }
    sub_140305160(GB_GP(const char, 0x140c58080), line->p);
    return fflush(__acrt_iob_func(1));
}

// 0x14045ec10: new-user walk failure report: log, then every received line (max 200 chars).
int NewUserWalkFail(const char* reason) {
    sub_1405c0d60(GB_GP(const char, 0x140c58098), GB_G(std::int32_t, 0x140def760), reason);
    RawStr* it = GB_G(RawStr*, 0x140def778);
    RawStr* end = GB_G(RawStr*, 0x140def780);
    for (; it != end; ++it) {
        std::uint64_t n = it->len;
        if (n > 200) n = 200;
        LocalStr t;
        ConstructN(&t.s, it->p, n);
        sub_140305160(GB_GP(const char, 0x140c580be), t.s.p);
    }
    return fflush(__acrt_iob_func(1));
}

// 0x14045eee0 .. 0x14045f1f0: boost::function managers of empty functors.
void SpotlightLambdaIntStrIntBool_Manager(void* in, void* out, std::uint32_t op) {
    BoostEmptyManager(in, out, op, GB_GP(void, 0x140c5ac90));
}
void SpotlightLambdaStr0_Manager(void* in, void* out, std::uint32_t op) {
    BoostEmptyManager(in, out, op, GB_GP(void, 0x140c5ac80));
}
void NewUserLambdaIntStrIntBool_Manager(void* in, void* out, std::uint32_t op) {
    BoostEmptyManager(in, out, op, GB_GP(void, 0x140c5abd0));
}
void NewUserLambdaStr3_Manager(void* in, void* out, std::uint32_t op) {
    BoostEmptyManager(in, out, op, GB_GP(void, 0x140c5abc0));
}
void NewUserLambdaStr4_Manager(void* in, void* out, std::uint32_t op) {
    BoostEmptyManager(in, out, op, GB_GP(void, 0x140c5abb0));
}
void NewUserLambdaStr3Bool_Manager(void* in, void* out, std::uint32_t op) {
    BoostEmptyManager(in, out, op, GB_GP(void, 0x140c5aba0));
}
void NewUserLambdaVoid_Manager(void* in, void* out, std::uint32_t op) {
    BoostEmptyManager(in, out, op, GB_GP(void, 0x140c5ab90));
}
void NewUserLambdaStrInt_Manager(void* in, void* out, std::uint32_t op) {
    BoostEmptyManager(in, out, op, GB_GP(void, 0x140c5ab80));
}

// 0x14045f260: bubble callback: harness.bubbles.push_back(to_string(id) + "|" + text); log.
int LiveRxBubble(void* /*functor*/, std::int32_t id, const RawStr* text) {
    {
        LocalStr num;
        sub_140001520(&num.s, id);
        RawStr* r = sub_140ad2390(&num.s, GB_GP(const char, 0x140c580cf), 1);
        LocalStr a;
        MoveOut(&a.s, r);
        r = AppendChecked(&a.s, text->p, text->len);
        LocalStr b;
        MoveOut(&b.s, r);
        sub_14015d8b0(HarnessState() + 0xc8, &b.s);
    }
    sub_140305160(GB_GP(const char, 0x140c580e6), id, text->p);
    return fflush(__acrt_iob_func(1));
}

// 0x14045f700: records "<tag>|<msg>" into the new-user receive list and logs
// the message (max 240 chars, '\n' shown as '|').
void NewUserRx(const char* tag, const RawStr* msg) {
    {
        LocalStr a;
        ConstructN(&a.s, tag, sub_1409e1260(tag));
        RawStr* r = AppendChecked(&a.s, GB_GP(const char, 0x140c580cf), 1);
        LocalStr b;
        MoveOut(&b.s, r);
        r = AppendChecked(&b.s, msg->p, msg->len);
        LocalStr c;
        MoveOut(&c.s, r);
        sub_14015d8b0(GB_GP(void, 0x140def778), &c.s);
    }
    std::uint64_t n = msg->len;
    if (n > 240) n = 240;
    LocalStr shown;
    ConstructN(&shown.s, msg->p, n);
    for (char* q = shown.s.p; q != shown.s.p + shown.s.len; ++q)
        if (*q == '\n') *q = '|';
    sub_140305160(GB_GP(const char, 0x140c580fc), tag, shown.s.p);
    fflush(__acrt_iob_func(1));
}

// 0x14045fc40 / 0x14045fc50
void NewUserRxConsole(void* /*functor*/, const RawStr* msg) {
    sub_14045f700(GB_GP(const char, 0x140c5810e), msg);
}
void NewUserRxOverlay(void* /*functor*/, const RawStr* msg) {
    sub_14045f700(GB_GP(const char, 0x140c58116), msg);
}

// 0x14045fc60
void NewUserWorldJoinFailed() {
    ++GB_G(std::int32_t, 0x140def7f8);
    LocalStr empty;
    sub_14045f700(GB_GP(const char, 0x140c5811e), &empty.s);
}

// 0x14045fcd0: NewUserRx("bubble", to_string(id) + "|" + text)
void NewUserRxBubble(void* /*functor*/, std::int32_t id, const RawStr* text) {
    LocalStr num;
    sub_140001520(&num.s, id);
    RawStr* r = sub_140ad2390(&num.s, GB_GP(const char, 0x140c580cf), 1);
    LocalStr a;
    MoveOut(&a.s, r);
    r = AppendChecked(&a.s, text->p, text->len);
    LocalStr b;
    MoveOut(&b.s, r);
    sub_14045f700(GB_GP(const char, 0x140c5812e), &b.s);
}

// 0x140460140: atexit destructor of the harness state at *[0x140d04b30].
void HarnessState_Destroy() {
    u8* s = HarnessState();
    ReleasePair(s + 0x108);
    ReleasePair(s + 0xf8);
    DestroyStrVec(reinterpret_cast<RawStrVec*>(s + 0xe0));
    DestroyStrVec(reinterpret_cast<RawStrVec*>(s + 0xc8));
    DestroyStrVec(reinterpret_cast<RawStrVec*>(s + 0xb0));
    u8* p = GB_FIELD(u8*, s, 0x48);
    if (p != nullptr)
        sub_140af1ff0(p, static_cast<std::uint64_t>(GB_FIELD(u8*, s, 0x58) - p));
}

// 0x140460320: atexit destructor of the new-user harness state at 0x140def760.
void NewUserState_Destroy() {
    FreeStr(GB_GP(RawStr, 0x140def860));
    FreeStr(GB_GP(RawStr, 0x140def840));
    FreeStr(GB_GP(RawStr, 0x140def820));
    FreeStr(GB_GP(RawStr, 0x140def800));
    ReleasePair(GB_GP(u8, 0x140def7e0));
    ReleasePair(GB_GP(u8, 0x140def7d0));
    ReleasePair(GB_GP(u8, 0x140def7c0));
    ReleasePair(GB_GP(u8, 0x140def7b0));
    ReleasePair(GB_GP(u8, 0x140def7a0));
    ReleasePair(GB_GP(u8, 0x140def790));
    DestroyStrVec(GB_GP(RawStrVec, 0x140def778));
}

// 0x1404605b0
void NewUserRxDialog(void* /*functor*/, const RawStr* msg) {
    ++GB_G(std::int32_t, 0x140def7f0);
    sub_140ad2440(GB_GP(void, 0x140def840), msg);
    sub_14045f700(GB_GP(const char, 0x140c58135), msg);
}

// 0x1404605f0: notification callback.
void NewUserRxNotification(void* /*functor*/, const RawStr* icon, const RawStr* text,
                           const RawStr* sound, std::uint8_t tutorial) {
    ++GB_G(std::int32_t, 0x140def7f4);
    sub_140ad2440(GB_GP(void, 0x140def800), icon);
    sub_140ad2440(GB_GP(void, 0x140def820), text);
    LocalStr t;
    sub_140001520(&t.s, static_cast<std::int32_t>(tutorial));
    const char* ip = icon->p;
    std::uint64_t il = icon->len;
    LocalStr a;
    sub_140ad2260(&a.s, il + 5);
    AppendChecked(&a.s, GB_GP(const char, 0x140c5813c), 5);
    AppendChecked(&a.s, ip, il);
    RawStr* r = AppendChecked(&a.s, GB_GP(const char, 0x140c58142), 6);
    LocalStr b;
    MoveOut(&b.s, r);
    r = AppendChecked(&b.s, text->p, text->len);
    LocalStr c;
    MoveOut(&c.s, r);
    r = AppendChecked(&c.s, GB_GP(const char, 0x140c58149), 7);
    LocalStr d;
    MoveOut(&d.s, r);
    r = AppendChecked(&d.s, sound->p, sound->len);
    LocalStr e;
    MoveOut(&e.s, r);
    r = AppendChecked(&e.s, GB_GP(const char, 0x140c58151), 10);
    LocalStr f;
    MoveOut(&f.s, r);
    r = PlusRR(&f.s, &t.s);
    LocalStr g;
    MoveOut(&g.s, r);
    sub_14045f700(GB_GP(const char, 0x140c5815c), &g.s);
}

// 0x140460df0: NewUserRx("worldValidated", name + " id=" + to_string(id))
void NewUserRxWorldValidated(void* /*functor*/, const RawStr* name, std::int32_t id) {
    LocalStr num;
    sub_140001520(&num.s, id);
    const char* np = name->p;
    std::uint64_t nl = name->len;
    LocalStr a;
    sub_140ad2260(&a.s, nl + 4);
    AppendChecked(&a.s, np, nl);
    AppendChecked(&a.s, GB_GP(const char, 0x140c58169), 4);
    RawStr* r = PlusRR(&a.s, &num.s);
    LocalStr c;
    MoveOut(&c.s, r);
    sub_14045f700(GB_GP(const char, 0x140c5816e), &c.s);
}

// 0x140461320: pointer-release callback: game press at (x, y), clears
// game+0x11448, then emits the pointer event.
void DialogPointerRelease(void* const* cap, const float* xy) {
    sub_140061ac0(cap[0], xy[0], xy[1]);
    GB_FIELD(u8, cap[0], 0x11448) = 0;
    sub_1405d3270(1, xy[0], xy[1], 0);
}

// 0x140461370: dialog callback: harness.dialogs.push_back(text); log (max 320 chars).
int LiveRxDialog(void* /*functor*/, const RawStr* text) {
    u8* s = HarnessState();
    RawStr* end = GB_FIELD(RawStr*, s, 0xe8);
    if (end == GB_FIELD(RawStr*, s, 0xf0)) {
        sub_14008a470(s + 0xe0, text);
    } else {
        end->p = end->buf;
        sub_1400883a0(end, text->p, text->len);
        GB_FIELD(RawStr*, s, 0xe8) += 1;
    }
    std::uint64_t n = text->len;
    if (n > 0x140) n = 0x140;
    {
        LocalStr t;
        ConstructN(&t.s, text->p, n);
        sub_140305160(GB_GP(const char, 0x140c5817d), t.s.p);
    }
    return fflush(__acrt_iob_func(1));
}

// 0x1404614d0: text of the first child named "TextBoxRender" / "TextRender"
// (its "text" variant), or "" when none (or entity null).
RawStr* GetDialogEntityText(RawStr* result, void* ent) {
    if (ent != nullptr) {
        for (std::uint64_t i = 0;; i = 8) {
            const char* nm = GB_G(const char*, 0x140c5ac70 + i);
            void* child;
            {
                LocalStr name;
                if (nm == nullptr) sub_140b99940(GB_GP(const char, 0x140c58190));
                ConstructN(&name.s, nm, sub_1409e1260(nm));
                child = sub_1405e98f0(ent, &name.s);
            }
            if (child != nullptr) {
                LocalStr key;
                std::uint64_t alloc;
                sub_140075c40(&key.s, GB_GP(const char, 0x140c581c2), &alloc);
                char* var = sub_1405cfad0(static_cast<u8*>(child) + 0x40, &key.s);
                std::uint64_t len = GB_FIELD(std::uint64_t, var, 0x28);
                result->p = result->buf;
                sub_1400883a0(result, GB_FIELD(const char*, var, 0x20), len);
                return result;
            }
            if (i == 8) break;
        }
    }
    result->buf[0] = 0;
    result->p = result->buf;
    result->len = 0;
    return result;
}

// 0x1404616a0: reset a dialog entity: fade (0,0,400,1), schedule, clear its name string at +0x28.
void DialogEntityReset(void* ent) {
    if (ent == nullptr) return;
    sub_1405f7850(ent, 0.0f, 0.0f, 400, 1);
    char* app = sub_140008d50();
    sub_1405f3f70(ent, 400, static_cast<u8>(static_cast<u8>(app[0x1e4]) ^ 1));
    LocalStr empty;
    sub_140ad2440(static_cast<u8*>(ent) + 0x28, &empty.s);
}

// 0x1404645e0: map<uint32_t, Rec20> lookup at obj+0x91f0 with key
// sub + 2*(x + stride*y); returns a zeroed record when absent.
Rec20* LookupTileRecord(Rec20* result, void* obj, std::int32_t x, std::int32_t y, std::uint8_t sub,
                        std::int32_t stride) {
    u8* node = GB_FIELD(u8*, obj, 0x91f8);
    if (node != nullptr) {
        u8* header = static_cast<u8*>(obj) + 0x91f0;
        u8* best = header;
        std::uint32_t key = static_cast<std::uint32_t>(sub) +
                            static_cast<std::uint32_t>(y * stride + x) * 2u;
        do {
            u8* left = GB_FIELD(u8*, node, 0x10);
            u8* right = GB_FIELD(u8*, node, 0x18);
            if (GB_FIELD(std::uint32_t, node, 0x20) < key) {
                node = right;
            } else {
                best = node;
                node = left;
            }
        } while (node != nullptr);
        if (header != best && key >= GB_FIELD(std::uint32_t, best, 0x20)) {
            std::memcpy(result, best + 0x24, 0x14);
            return result;
        }
    }
    result->w[4] = 0;
    result->w[0] = 0;
    result->w[1] = 0;
    result->w[2] = 0;
    result->w[3] = 0;
    return result;
}

}  // namespace gt::app

GB_HOOK(0x14045c7e0, gt::app::AppFlag1e4Inverted)
GB_HOOK(0x14045c850, gt::app::AppTimeSelect)
GB_HOOK(0x14045c8e0, gt::app::AppTimeByFlag)
GB_HOOK(0x14045c960, gt::app::AppTimeByFlag2)
GB_HOOK(0x14045ea00, gt::app::SpotlightLambda1_Manager)
GB_HOOK(0x14045ea30, gt::app::SpotlightLambda_Invoke)
GB_HOOK(0x14045eab0, gt::app::NewUserLambdaStr0_Manager)
GB_HOOK(0x14045eae0, gt::app::LiveRxConsole)
GB_HOOK(0x14045ec10, gt::app::NewUserWalkFail)
GB_HOOK(0x14045eee0, gt::app::SpotlightLambdaIntStrIntBool_Manager)
GB_HOOK(0x14045ef50, gt::app::SpotlightLambdaStr0_Manager)
GB_HOOK(0x14045efc0, gt::app::NewUserLambdaIntStrIntBool_Manager)
GB_HOOK(0x14045f030, gt::app::NewUserLambdaStr3_Manager)
GB_HOOK(0x14045f0a0, gt::app::NewUserLambdaStr4_Manager)
GB_HOOK(0x14045f110, gt::app::NewUserLambdaStr3Bool_Manager)
GB_HOOK(0x14045f180, gt::app::NewUserLambdaVoid_Manager)
GB_HOOK(0x14045f1f0, gt::app::NewUserLambdaStrInt_Manager)
GB_HOOK(0x14045f260, gt::app::LiveRxBubble)
GB_HOOK(0x14045f700, gt::app::NewUserRx)
GB_HOOK(0x14045fc40, gt::app::NewUserRxConsole)
GB_HOOK(0x14045fc50, gt::app::NewUserRxOverlay)
GB_HOOK(0x14045fc60, gt::app::NewUserWorldJoinFailed)
GB_HOOK(0x14045fcd0, gt::app::NewUserRxBubble)
GB_HOOK(0x140460140, gt::app::HarnessState_Destroy)
GB_HOOK(0x140460320, gt::app::NewUserState_Destroy)
GB_HOOK(0x1404605b0, gt::app::NewUserRxDialog)
GB_HOOK(0x1404605f0, gt::app::NewUserRxNotification)
GB_HOOK(0x140460df0, gt::app::NewUserRxWorldValidated)
GB_HOOK(0x140461320, gt::app::DialogPointerRelease)
GB_HOOK(0x140461370, gt::app::LiveRxDialog)
GB_HOOK(0x1404614d0, gt::app::GetDialogEntityText)
GB_HOOK(0x1404616a0, gt::app::DialogEntityReset)
GB_HOOK(0x1404645e0, gt::app::LookupTileRecord)
