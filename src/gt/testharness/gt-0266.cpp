// Batch gt-0266 (batch index 265): 22 gt-app functions 0x1403cfec0..0x1403d14a0
// (test/verification harness: live fishing / geiger verification, App::
// VerifyFishingNetwork lambdas, live log helpers).
//
// Translated from text/chunks/1403c5a80.asm (Hex-Rays used as a hint only;
// it mis-resolves the .refptr indirection at 0x140d04ab0 into absolute
// globals at 0x140deeca0+).
//
// Live fishing state (object pointed to by the .refptr 0x140d04ab0, the
// static at 0x140deeca0), fields touched here:
//   +0x08 u32 phase, +0x0c u32 stage, +0x10 u32 last tick, +0x14 u32 select
//   state, +0x18 u32 select retries, +0x40/+0x44/+0x48 u32 counters
//   (fishing starts / stops / splash), +0x50 vector<std::string> "seen" log,
//   +0x78 _Rb_tree root (0x28-byte nodes), +0x98..+0xe0 five
//   boost::signals2::scoped_connection, +0xea/+0xee/+0xf0 u8 flags,
//   +0x118/+0x11c float cast position.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

using gt::enet::RawString;

extern "C" {
// runtime / std helpers (original instances)
void sub_140af1ff0(void* p, std::uint64_t n);                                  // operator delete(sized)
[[noreturn]] void sub_140b99a30(const char* what);                             // __throw_length_error
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);                         // __throw_out_of_range_fmt
void sub_140acf650(RawString* s);                                              // basic_string::_M_dispose
void sub_140ad2260(RawString* s, std::uint64_t n);                             // basic_string::reserve
RawString* sub_140ad2390(RawString* s, const char* p, std::uint64_t n);        // basic_string::_M_append
char* sub_140ad2550(RawString* s, std::uint64_t* cap, std::uint64_t old);      // basic_string::_M_create
void sub_14008a470(void* vec, const RawString* s);                             // vector<string>::_M_realloc_append
std::uint64_t sub_140a3ac60(const RawString* s, const char* p, std::uint64_t pos, std::uint64_t n);  // string::find
bool sub_140a847f0(const void* a, const void* b);                              // type_info::operator==
void* gb_memcpy(void* d, const void* s, std::uint64_t n) __asm__("memcpy");    // CRT import thunk 0x1409e1470
int fflush(void* f);
__declspec(dllimport) void* __acrt_iob_func(unsigned i);

// original code
void sub_140305160(const char* fmt, ...);                                      // printf
void sub_1405c0d60(const char* fmt, ...);                                      // log error printf
void sub_14006c8d0(void* app);
void sub_1400ed0b0(void* app, float x, float y);                               // pointer release
void sub_140061ac0(void* app, float x, float y);                               // pointer move
void sub_1402ce160(float* out, void* p);
void sub_1402cdf80(float* out, void* p, std::uint64_t idx);
float sub_1402cdf50(void* p);
void sub_1402ce470(void* p);
void sub_1402ce540(void* p);
void sub_140006e40(void* conn);                                                // signals2 connection::disconnect
void sub_1403633e0(void* node);                                                // _Rb_tree::_M_erase (0x28 nodes)
void sub_1400014a0();                                                          // sp_counted_base::destroy (default)
char* sub_1403d12d0(void* self);
}

namespace gt::testharness {

namespace {

template <class T>
inline T& F(void* p, std::ptrdiff_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(p) + off);
}

// The live fishing state object (through the .refptr at 0x140d04ab0).
inline char* LiveState() { return GB_G(char*, 0x140d04ab0); }

// Local std::string disposed with the original _M_dispose when unwinding,
// freed inline on the normal path (as the original epilogue does).
struct LocalStr {
    RawString s;
    bool armed = true;
    LocalStr() {
        s.buf[0] = 0;
        s.p = s.buf;
        s.n = 0;
    }
    ~LocalStr() {
        if (armed) sub_140acf650(&s);
    }
    void Release() {
        armed = false;
        if (s.p != s.buf) sub_140af1ff0(s.p, s.cap + 1);
    }
};

// Inlined vector<string>::push_back(const string&) on the vector at vec.
inline void PushBackCopy(char* vec, const RawString* src) {
    char* end = F<char*>(vec, 0x8);
    if (end == F<char*>(vec, 0x10)) {
        sub_14008a470(vec, src);
        return;
    }
    RawString* d = reinterpret_cast<RawString*>(end);
    std::uint64_t n = src->n;
    char* dp = d->buf;
    d->p = dp;
    const char* sp = src->p;
    std::uint64_t tmp = n;
    std::uint64_t len;
    if (n > 0xf) {
        dp = sub_140ad2550(d, &tmp, 0);
        d->p = dp;
        d->cap = tmp;
        if (tmp != 0) {
            if (tmp + 1 == 0) {
                len = ~0ull;
            } else {
                gb_memcpy(dp, sp, tmp + 1);
                len = tmp;
            }
        } else {
            *dp = *sp;
            len = tmp;
        }
    } else if (n != 0) {
        gb_memcpy(dp, sp, n + 1);
        len = tmp;
    } else {
        *dp = *sp;
        len = tmp;
    }
    d->n = len;
    F<char*>(vec, 0x8) += 0x20;
}

// Shared body of 0x1403cffd0 / 0x1403d01b0: "<tag>|" + msg appended to the
// live "seen" vector, printed as "LIVE rx %s", stdout flushed.
inline void LiveRx(const RawString* msg, const char* tag) {
    std::uint64_t n = msg->n;
    const char* p = msg->p;
    LocalStr s;
    sub_140ad2260(&s.s, n + 8);
    if (s.s.n + 0x8000000000000009ull <= 7) sub_140b99a30(GB_GP(const char, 0x140c3dd8a));  // "basic_string::append"
    sub_140ad2390(&s.s, tag, 8);
    if (0x7ffffffffffffffeull - s.s.n < n) sub_140b99a30(GB_GP(const char, 0x140c3dd8a));
    sub_140ad2390(&s.s, p, n);
    PushBackCopy(LiveState() + 0x50, &s.s);
    sub_140305160(GB_GP(const char, 0x140c3dda8), s.s.p);  // "LIVE rx %s"
    fflush(__acrt_iob_func(1));
    s.Release();
}

// Shared body of 0x1403d0cf0..0x1403d1000: boost::function functor_manager
// of an empty, locally stored lambda (ops: 0 clone / 1 move / 2 destroy do
// nothing, 3 check_functor_type, 4+ get_functor_type).
inline void EmptyLambdaManager(void* in_buffer, void** out_buffer, std::uint32_t op, const void* ti) {
    if (op == 4) {
        out_buffer[0] = const_cast<void*>(ti);
        F<std::uint16_t>(out_buffer, 0x8) = 0;
        return;
    }
    if (op <= 1 || op == 2) return;
    if (op == 3) {
        bool eq = sub_140a847f0(out_buffer[0], ti);
        out_buffer[0] = eq ? in_buffer : nullptr;
        return;
    }
    out_buffer[0] = const_cast<void*>(ti);
    F<std::uint16_t>(out_buffer, 0x8) = 0;
}

// Inlined boost::signals2::scoped_connection destructor at conn.
inline void ScopedConnectionDtor(char* conn) {
    sub_140006e40(conn);
    char* pn = F<char*>(conn, 0x8);
    if (pn != nullptr && __atomic_sub_fetch(&F<std::int32_t>(pn, 0xc), 1, __ATOMIC_ACQ_REL) == 0) {
        void** vt = F<void**>(pn, 0);
        using Fn = void (*)(void*);
        Fn destroy = reinterpret_cast<Fn>(vt[3]);
        if (reinterpret_cast<void*>(destroy) == reinterpret_cast<void*>(&sub_1400014a0))
            reinterpret_cast<Fn>(vt[1])(pn);
        else
            destroy(pn);
    }
}

// Shared body of 0x1403d0640 / 0x1403d09a0: select inventory item `item`
// through the inventory UI (App+0xc038) and confirm it.  tick/state/retries
// are the three consecutive u32 of the respective state block.
inline std::int32_t SelectItemStep(void** ctx, std::uint32_t item, std::uint32_t* tick,
                                   std::uint32_t* state, std::uint32_t* retries) {
    std::uint32_t st = *state;
    if (st == 0) {
        sub_1402ce470(static_cast<char*>(ctx[0]) + 0xc038);
        std::uint32_t now = *static_cast<std::uint32_t*>(ctx[1]);
        *state = 1;
        *tick = now;
        return 0;
    }
    std::uint32_t* nowp = static_cast<std::uint32_t*>(ctx[1]);
    std::uint32_t dt = *nowp - *tick;
    if (st == 1) {
        if (dt <= 0x257) return 0;
        float f = sub_1402cdf50(static_cast<char*>(ctx[0]) + 0xc038);
        char* app = static_cast<char*>(ctx[0]);
        float thr = static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0)) - GB_G(float, 0x140c402f4) * F<float>(app, 0xc31c);
        float v[2];
        if (f > thr) {
            sub_1402ce160(v, app + 0xc038);
            float x = v[0], y = v[1];
            sub_140061ac0(ctx[0], x, y);
            sub_1400ed0b0(ctx[0], x, y);
            *tick = *static_cast<std::uint32_t*>(ctx[1]);
            return 0;
        }
        char* b = F<char*>(app, 0xebb0);
        char* e = F<char*>(app, 0xebb8);
        char* it = b;
        while (it != e && static_cast<std::uint32_t>(F<std::uint16_t>(it, 0)) != item) it += 4;
        if (it == e) {
            // "SELECT FAIL id%u: not among %zu inventory entries"
            sub_140305160(GB_GP(const char, 0x140c3ded0), item, static_cast<std::uint64_t>((e - b) >> 2));
            return -1;
        }
        sub_1402cdf80(v, app + 0xc038, static_cast<std::uint64_t>((it - b) >> 2));
        float x = v[0], y = v[1];
        sub_140061ac0(ctx[0], x, y);
        sub_1400ed0b0(ctx[0], x, y);
        std::uint32_t now = *static_cast<std::uint32_t*>(ctx[1]);
        *state = 2;
        *tick = now;
        return 0;
    }
    if (st != 2) {
        if (dt > 0x257) {
            *state = 0;
            *retries = 0;
            return 1;
        }
        return 0;
    }
    if (dt <= 0x15d) return 0;
    char* app = static_cast<char*>(ctx[0]);
    std::uint32_t active = F<std::uint32_t>(app, 0xebe8);
    if (active == item) {
        std::uint32_t selected = F<std::uint32_t>(app, 0xc350);
        if (selected == active) {
            sub_1402ce540(app + 0xc038);
            std::uint32_t now = *static_cast<std::uint32_t*>(ctx[1]);
            *state = 3;
            *tick = now;
            return 0;
        }
        std::uint32_t r = *retries;
        if (r > 3) {
            // "SELECT FAIL id%u: active=%u selected=%u"
            sub_140305160(GB_GP(const char, 0x140c3df08), item, active, selected);
            return -1;
        }
        *state = 1;
        *retries = r + 1;
        *tick = *nowp;
        return 0;
    }
    std::uint32_t r = *retries;
    if (r > 3) {
        sub_140305160(GB_GP(const char, 0x140c3df08), item, active, F<std::uint32_t>(app, 0xc350));
        return -1;
    }
    *state = 1;
    *retries = r + 1;
    *tick = *nowp;
    return 0;
}

}  // namespace

// 0x1403cfec0 (45 bytes): std::function _M_manager of a locally stored empty
// lambda (typeinfo 0x140c40290).
bool LambdaManager_c40290(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        dest[0] = GB_GP(char, 0x140c40290);
        return false;
    }
    if (op == 1) dest[0] = src;
    return false;
}

// 0x1403cfef0 (45 bytes): same, typeinfo 0x140c401f0.
bool LambdaManager_c401f0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        dest[0] = GB_GP(char, 0x140c401f0);
        return false;
    }
    if (op == 1) dest[0] = src;
    return false;
}

// 0x1403cff20 (76 bytes): tiles.at(y * width + x) with 32-bit index
// arithmetic (map: width +0x38, 0xf8-byte tiles vector at +0x68).
char* TileAtU32(char* map, std::uint32_t x, std::uint32_t y) {
    std::uint32_t idx = y * F<std::uint32_t>(map, 0x38) + x;
    char* b = F<char*>(map, 0x68);
    std::uint64_t n = static_cast<std::uint64_t>((F<char*>(map, 0x70) - b) >> 3) * 0xef7bdef7bdef7bdfull;
    if (static_cast<std::uint64_t>(idx) >= n)
        sub_140b99ad0(GB_GP(const char, 0x140c3dd40), static_cast<std::uint64_t>(idx), n);
    return b + static_cast<std::uint64_t>(idx) * 0xf8;
}

// 0x1403cff70 (82 bytes): same with signed 64-bit index arithmetic.
char* TileAtI64(char* map, std::int32_t x, std::int32_t y) {
    std::uint64_t idx = static_cast<std::uint64_t>(F<std::uint32_t>(map, 0x38)) * static_cast<std::uint64_t>(static_cast<std::int64_t>(y)) +
                        static_cast<std::uint64_t>(static_cast<std::int64_t>(x));
    char* b = F<char*>(map, 0x68);
    std::uint64_t n = static_cast<std::uint64_t>((F<char*>(map, 0x70) - b) >> 3) * 0xef7bdef7bdef7bdfull;
    if (idx >= n) sub_140b99ad0(GB_GP(const char, 0x140c3dd40), idx, n);
    return b + idx * 0xf8;
}

// 0x1403cffd0 (467 bytes): live log "console|<msg>".
void LiveRxConsole(void* /*functor*/, const RawString* msg) {
    LiveRx(msg, GB_GP(const char, 0x140c3dd9f));  // "console|"
}

// 0x1403d01b0 (467 bytes): live log "overlay|<msg>".
void LiveRxOverlay(void* /*functor*/, const RawString* msg) {
    LiveRx(msg, GB_GP(const char, 0x140c3ddb3));  // "overlay|"
}

// 0x1403d0390 (113 bytes): live geiger failure report.
int LiveGeigerFail(const char* reason) {
    // "Native live geiger FAIL phase%u stage%u: %s"
    sub_1405c0d60(GB_GP(const char, 0x140c3ddc0), GB_G(std::uint32_t, 0x140def06c), GB_G(std::uint32_t, 0x140def070),
                  reason);
    char* it = GB_G(char*, 0x140def098);
    char* end = GB_G(char*, 0x140def0a0);
    while (it != end) {
        const char* p = F<const char*>(it, 0);
        it += 0x20;
        sub_140305160(GB_GP(const char, 0x140c3ddec), p);  // "LIVE seen: %s"
    }
    return fflush(__acrt_iob_func(1));
}

// 0x1403d0410 (548 bytes): live fishing failure report.  ctx = {app,
// local player (+0x188 net id), character}.
int LiveFishingFail(void** ctx, const char* reason) {
    char* g = LiveState();
    if (F<std::uint8_t>(g, 0xee) != 0) {
        sub_14006c8d0(ctx[0]);
        F<std::uint8_t>(g, 0xee) = 0;
    }
    if (F<std::uint8_t>(g, 0xea) != 0) {
        void* app = ctx[0];
        if (F<std::uint8_t>(g, 0xf0) != 0) {
            sub_14006c8d0(app);
        } else {
            float c = GB_G(float, 0x140c402f0);
            sub_1400ed0b0(app, c, c);
        }
        F<std::uint8_t>(g, 0xea) = 0;
    }
    // "Native live fishing FAIL phase%u stage%u: %s"
    sub_1405c0d60(GB_GP(const char, 0x140c3de00), F<std::uint32_t>(g, 0x8), F<std::uint32_t>(g, 0xc), reason);
    char* it = F<char*>(g, 0x50);
    char* end = F<char*>(g, 0x58);
    while (it != end) {
        const char* p = F<const char*>(it, 0);
        it += 0x20;
        sub_140305160(GB_GP(const char, 0x140c3ddec), p);  // "LIVE seen: %s"
    }
    char* ch = static_cast<char*>(ctx[2]);
    char* app = static_cast<char*>(ctx[0]);
    std::uint32_t splash = F<std::uint32_t>(g, 0x48);
    std::uint32_t grounded = F<std::uint8_t>(ch, 0x2c9);
    double py = static_cast<double>(F<float>(ch, 0x2c));
    std::uint32_t stops = F<std::uint32_t>(g, 0x44);
    double vy = static_cast<double>(F<float>(ch, 0xd4));
    double px = static_cast<double>(F<float>(ch, 0x28));
    std::uint32_t render_state = F<std::uint8_t>(ch, 0x2ca);
    double vx = static_cast<double>(F<float>(ch, 0xd0));
    char* node = F<char*>(app, 0x3d10);
    double cy = static_cast<double>(F<float>(g, 0x11c));
    double cx = static_cast<double>(F<float>(g, 0x118));
    std::uint32_t starts = F<std::uint32_t>(g, 0x40);
    std::uint32_t sent = F<std::uint32_t>(app, 0xe030);
    std::uint32_t active = F<std::uint32_t>(app, 0xebe8);
    std::uint32_t pose = 0;
    if (node != nullptr) {
        // std::map<int, ...> at App+0x3d08: find(local net id)
        char* hdr = app + 0x3d08;
        char* cand = hdr;
        std::int32_t key = F<std::int32_t>(static_cast<char*>(ctx[1]), 0x188);
        while (node != nullptr) {
            if (key > F<std::int32_t>(node, 0x20)) {
                node = F<char*>(node, 0x18);
            } else {
                cand = node;
                node = F<char*>(node, 0x10);
            }
        }
        if (cand != hdr && key >= F<std::int32_t>(cand, 0x20)) pose = F<std::uint8_t>(cand, 0x9c);
    }
    // "LIVE state: pose%u renderState%u active%u fishing starts%u stops%u splash%u
    //  requestsSent%u position(%.3f,%.3f) cast(%.3f,%.3f) velocity(%.3f,%.3f) grounded%d"
    sub_140305160(GB_GP(const char, 0x140c3de30), pose, render_state, active, starts, stops, splash, sent, px, py, cx, cy,
                  vx, vy, grounded);
    return fflush(__acrt_iob_func(1));
}

// 0x1403d0640 (852 bytes): fishing-rod selection step (state block in the
// live fishing state at +0x10/+0x14/+0x18).  ctx = {app, &tick}.
std::int32_t FishingSelectItemStep(void** ctx, std::uint32_t item) {
    char* g = LiveState();
    return SelectItemStep(ctx, item, &F<std::uint32_t>(g, 0x10), &F<std::uint32_t>(g, 0x14),
                          &F<std::uint32_t>(g, 0x18));
}

// 0x1403d09a0 (833 bytes): same for the geiger state block at
// 0x140def074/0x140def078/0x140def07c.
std::int32_t GeigerSelectItemStep(void** ctx, std::uint32_t item) {
    return SelectItemStep(ctx, item, GB_GP(std::uint32_t, 0x140def074), GB_GP(std::uint32_t, 0x140def078),
                          GB_GP(std::uint32_t, 0x140def07c));
}

// 0x1403d0cf0..0x1403d1000 (106 bytes each): boost::function managers of
// App::VerifyFishingNetwork lambdas (typeinfo addresses below).
void VerifyFishingLambdaManager_c40280(void* in, void** out, std::uint32_t op) {
    EmptyLambdaManager(in, out, op, GB_GP(char, 0x140c40280));
}
void VerifyFishingLambdaManager_c40270(void* in, void** out, std::uint32_t op) {
    EmptyLambdaManager(in, out, op, GB_GP(char, 0x140c40270));
}
void VerifyFishingLambdaManager_c40260(void* in, void** out, std::uint32_t op) {
    EmptyLambdaManager(in, out, op, GB_GP(char, 0x140c40260));
}
void VerifyFishingLambdaManager_c40250(void* in, void** out, std::uint32_t op) {
    EmptyLambdaManager(in, out, op, GB_GP(char, 0x140c40250));
}
void VerifyFishingLambdaManager_c40240(void* in, void** out, std::uint32_t op) {
    EmptyLambdaManager(in, out, op, GB_GP(char, 0x140c40240));
}
void VerifyFishingLambdaManager_c401e0(void* in, void** out, std::uint32_t op) {
    EmptyLambdaManager(in, out, op, GB_GP(char, 0x140c401e0));
}
void VerifyFishingLambdaManager_c401d0(void* in, void** out, std::uint32_t op) {
    EmptyLambdaManager(in, out, op, GB_GP(char, 0x140c401d0));
}
void VerifyFishingLambdaManager_c401c0(void* in, void** out, std::uint32_t op) {
    EmptyLambdaManager(in, out, op, GB_GP(char, 0x140c401c0));
}

// 0x1403d1070 (467 bytes): destructor of the live fishing state object.
void LiveFishingStateDtor(void* /*unused*/) {
    char* g = LiveState();
    ScopedConnectionDtor(g + 0xd8);
    ScopedConnectionDtor(g + 0xc8);
    ScopedConnectionDtor(g + 0xb8);
    ScopedConnectionDtor(g + 0xa8);
    ScopedConnectionDtor(g + 0x98);
    for (char* n = F<char*>(g, 0x78); n != nullptr;) {
        sub_1403633e0(F<void*>(n, 0x18));
        char* left = F<char*>(n, 0x10);
        sub_140af1ff0(n, 0x28);
        n = left;
    }
    char* end = F<char*>(g, 0x58);
    char* it = F<char*>(g, 0x50);
    if (end != it) {
        do {
            RawString* s = reinterpret_cast<RawString*>(it);
            if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
            it += 0x20;
        } while (end != it);
        it = F<char*>(g, 0x50);
    }
    if (it != nullptr) sub_140af1ff0(it, static_cast<std::uint64_t>(F<char*>(g, 0x60) - it));
}

// 0x1403d1250 (121 bytes): true when any geiger "seen" log line
// (vector<string> at 0x140def098) contains needle.
bool LiveGeigerSeen(const RawString* needle) {
    std::uint64_t i = 0;
    char* b = GB_G(char*, 0x140def098);
    if (GB_G(char*, 0x140def0a0) == b) return false;
    for (;;) {
        if (sub_140a3ac60(reinterpret_cast<RawString*>(b + (i << 5)), needle->p, 0, needle->n) != ~0ull) return true;
        b = GB_G(char*, 0x140def098);
        ++i;
        if (i >= static_cast<std::uint64_t>((GB_G(char*, 0x140def0a0) - b) >> 5)) return false;
    }
}

namespace {
// Landing pad of 0x1403d12d0: _M_create may throw, the "button" string at
// +0x00 is disposed.
struct StrGuard {
    RawString* s;
    ~StrGuard() {
        if (s) sub_140acf650(s);
    }
};
}  // namespace

// 0x1403d12d0 (460 bytes): default construction of a 0x160-byte button
// style record ("button", "world_menu.actions", "plain", "left", "small").
// Returns self+0x138 in rax as the original does.
char* ButtonStyleCtor(char* self) {
    RawString* s0 = reinterpret_cast<RawString*>(self);
    F<std::uint16_t>(self, 0x14) = 0x6e6f;  // "on"
    s0->p = self + 0x10;
    F<std::uint32_t>(self, 0x10) = 0x74747562;  // "butt"
    F<std::uint8_t>(self, 0x16) = 0;
    s0->n = 6;
    RawString* s1 = reinterpret_cast<RawString*>(self + 0x20);
    s1->p = self + 0x30;
    std::uint64_t cap = 0x12;
    {
        StrGuard guard{s0};
        char* p = sub_140ad2550(s1, &cap, 0);
        guard.s = nullptr;
        s1->p = p;
        F<std::uint64_t>(self, 0x30) = cap;
        F<std::uint16_t>(p, 0x10) = 0x736e;  // "ns"
        __builtin_memcpy(p, GB_GP(const char, 0x140c40340), 16);  // "world_menu.actio"
    }
    s1->p[cap] = 0;
    s1->n = cap;
    F<char*>(self, 0x40) = self + 0x50;
    F<char*>(self, 0x60) = self + 0x70;
    F<char*>(self, 0x80) = self + 0x90;
    __builtin_memcpy(self + 0xd8, GB_GP(const char, 0x140c40300), 16);
    __builtin_memcpy(self + 0xe8, GB_GP(const char, 0x140c40310), 8);
    F<std::uint64_t>(self, 0xf0) = 0;
    F<char*>(self, 0xa0) = self + 0xb0;
    F<std::uint8_t>(self, 0x50) = 0;
    F<std::uint64_t>(self, 0x48) = 0;
    F<std::uint32_t>(self, 0x70) = 0x69616c70;  // "plai"
    F<std::uint8_t>(self, 0x74) = 0x6e;          // "n"
    F<std::uint8_t>(self, 0x75) = 0;
    F<std::uint64_t>(self, 0x68) = 5;
    F<std::uint32_t>(self, 0x90) = 0x7466656c;  // "left"
    F<std::uint8_t>(self, 0x94) = 0;
    F<std::uint64_t>(self, 0x88) = 4;
    F<std::uint8_t>(self, 0xb0) = 0;
    F<std::uint64_t>(self, 0xa8) = 0;
    F<std::uint8_t>(self, 0xc0) = 0;
    F<std::uint64_t>(self, 0xc8) = 0;
    F<std::uint64_t>(self, 0xd0) = 0;
    __builtin_memcpy(self + 0xf8, GB_GP(const char, 0x140c40320), 16);
    F<std::uint64_t>(self, 0x118) = 0xffffffff00000000ull;
    F<std::uint64_t>(self, 0x120) = 0x1014b6e91e8ull;
    F<char*>(self, 0x128) = self + 0x138;
    F<std::uint32_t>(self, 0x138) = 0x6c616d73;  // "smal"
    F<std::uint8_t>(self, 0x13c) = 0x6c;          // "l"
    F<std::uint8_t>(self, 0x13d) = 0;
    F<std::uint64_t>(self, 0x130) = 5;
    F<std::uint64_t>(self, 0x148) = 0;
    __builtin_memcpy(self + 0x108, GB_GP(const char, 0x140c40330), 8);
    F<std::uint64_t>(self, 0x110) = 0;
    F<std::uint64_t>(self, 0x150) = 0;
    F<std::uint64_t>(self, 0x158) = 0;
    return self + 0x138;
}

namespace {
// Landing pad of 0x1403d14a0: the string at +0x18 is disposed.
struct StrGuard18 {
    char* self;
    ~StrGuard18() {
        if (self) sub_140acf650(reinterpret_cast<RawString*>(self + 0x18));
    }
};
}  // namespace

// 0x1403d14a0 (83 bytes): construction of a record {u128 zero, std::string
// at +0x18 (empty)} followed by the button style at +0x38; returns the
// callee's rax.
char* ButtonRecordCtor(char* self) {
    F<std::uint8_t>(self, 0x28) = 0;
    F<std::uint64_t>(self, 0x10) = 0;
    F<char*>(self, 0x18) = self + 0x28;
    F<std::uint64_t>(self, 0x20) = 0;
    F<std::uint64_t>(self, 0x0) = 0;
    F<std::uint64_t>(self, 0x8) = 0;
    StrGuard18 guard{self};
    char* r = sub_1403d12d0(self + 0x38);
    guard.self = nullptr;
    return r;
}

}  // namespace gt::testharness

GB_HOOK(0x1403cfec0, gt::testharness::LambdaManager_c40290)
GB_HOOK(0x1403cfef0, gt::testharness::LambdaManager_c401f0)
GB_HOOK(0x1403cff20, gt::testharness::TileAtU32)
GB_HOOK(0x1403cff70, gt::testharness::TileAtI64)
GB_HOOK(0x1403cffd0, gt::testharness::LiveRxConsole)
GB_HOOK(0x1403d01b0, gt::testharness::LiveRxOverlay)
GB_HOOK(0x1403d0390, gt::testharness::LiveGeigerFail)
GB_HOOK(0x1403d0410, gt::testharness::LiveFishingFail)
GB_HOOK(0x1403d0640, gt::testharness::FishingSelectItemStep)
GB_HOOK(0x1403d09a0, gt::testharness::GeigerSelectItemStep)
GB_HOOK(0x1403d0cf0, gt::testharness::VerifyFishingLambdaManager_c40280)
GB_HOOK(0x1403d0d60, gt::testharness::VerifyFishingLambdaManager_c40270)
GB_HOOK(0x1403d0dd0, gt::testharness::VerifyFishingLambdaManager_c40260)
GB_HOOK(0x1403d0e40, gt::testharness::VerifyFishingLambdaManager_c40250)
GB_HOOK(0x1403d0eb0, gt::testharness::VerifyFishingLambdaManager_c40240)
GB_HOOK(0x1403d0f20, gt::testharness::VerifyFishingLambdaManager_c401e0)
GB_HOOK(0x1403d0f90, gt::testharness::VerifyFishingLambdaManager_c401d0)
GB_HOOK(0x1403d1000, gt::testharness::VerifyFishingLambdaManager_c401c0)
GB_HOOK(0x1403d1070, gt::testharness::LiveFishingStateDtor)
GB_HOOK(0x1403d1250, gt::testharness::LiveGeigerSeen)
GB_HOOK(0x1403d12d0, gt::testharness::ButtonStyleCtor)
GB_HOOK(0x1403d14a0, gt::testharness::ButtonRecordCtor)
