// Batch gt-0267 (index 266), part 2: 0x1403d4860 (12498 bytes), the native
// "live geiger" self-test scenario state machine, called once per frame with
// the App object.
//
// Translated from out/cache/text.dis (authoritative); the ida-full Hex-Rays
// output drops all variadic printf arguments, several float values and the
// loop-carried band/angle registers.  Globals 0x140def060..0x140def170:
//   060 last join press time      064 world entry time     068 entered flag
//   069 init flag                 06c phase  070 stage     074 stage time
//   078 (cleared)                 080 walk start time      084/088 door tile
//   08c walk direction            090/094 radiation fixture tile
//   098 vector<std::string> seen texts (0x20 stride)
//   0b0 vector<pulse record> (0x40 stride)  0c8 next pulse index
//   0cc..0dc band counters (-1..3) 0e0 far / 0e4 near counters, 0e8 closest
//   0ec play_sfx base             0f0 (cleared)  0f4/0f8 find record fields
//   0fc find seen  100 std::string find audio path
//   120/124 charger tile  128 request base  12c inventory base
//   130/140/150/160 boost::signals2 scoped connections  170 angle check flag
//
// Pulse record (0x40): +0 u32, +8 x, +0xc y, +0x10 angle, +0x14 arg (band),
// +0x18 u8 particle active, +0x1c u32, +0x20 std::string audio path.
//
// String temporaries are DStr guards destroyed in reverse construction order
// with the original basic_string::_M_dispose (identical to the original
// normal paths and landing pads).
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

using gt::enet::RawString;

extern "C" {
void sub_140acf650(RawString* s);                                           // basic_string::_M_dispose
void sub_140af1ff0(void* p, std::uint64_t size);                            // operator delete(void*, size_t)
void sub_140ad2440(void* dst, const void* src);                             // basic_string::_M_assign
RawString* sub_140ad1580(RawString* s, std::uint64_t pos, const char* p);   // basic_string::insert(pos, const char*)
RawString* sub_140ad0ee0(RawString* s, const char* p);                      // basic_string::append(const char*)
void sub_140ad27c0(RawString* d, RawString* s);                             // basic_string(basic_string&&)
std::uint64_t sub_140a3ac60(const RawString* s, const char* p, std::uint64_t pos,
                            std::uint64_t n);                               // basic_string::find
RawString* sub_140a3af40(RawString* out, const RawString* s, std::uint64_t pos,
                         std::uint64_t n);                                  // basic_string::substr
void sub_1400883a0(RawString* s, const char* p, std::uint64_t n);           // basic_string construct(p, n)
char* getenv(const char* name);
int fflush(void* f);
__declspec(dllimport) void* __acrt_iob_func(unsigned i);

void sub_140001520(RawString* out, std::int32_t v);                         // std::to_string(int)
void sub_140001770(RawString* out, std::uint32_t v);                        // std::to_string(unsigned)
void sub_1400019a0(RawString* out, std::uint64_t v);                        // std::to_string(unsigned long long)
RawString* sub_140077ea0(RawString* out, RawString* lhs, RawString* rhs);   // operator+(string&&, string&&)
void sub_140075c40(RawString* s, const char* p, const void* alloc);         // string(const char*, const alloc&)
RawString* sub_140085a30(RawString* out, const char* lhs, const RawString* rhs);  // operator+(const char*, const string&)
RawString* sub_1402e47e0(RawString* out, void* vsnp, std::uint64_t n, const char* fmt, ...);  // __to_xstring
void sub_1402d8f40();                                                       // vsnprintf

void sub_140305160(const char* fmt, ...);                                   // self-test printf
void sub_1405c0d60(const char* fmt, ...);                                   // failure logger

void sub_1403d0390(const char* msg);                                        // geiger FAIL report
bool sub_1403d1250(const RawString* text);                                  // geiger live log contains text
std::int32_t sub_1403d09a0(void* ctx, std::int32_t item);                   // geiger item selection step
char* sub_1403cff70(void* world, std::int32_t x, std::int32_t y);           // tile at (x, y)
char* sub_1400786b0(void* players, std::int32_t net_id);                    // player by net id
std::int32_t sub_140744440(void* inventory, std::int32_t item);             // inventory count of item
void sub_1402ce470(void* inv_ui);
void sub_1402ce540(void* inv_ui);
void sub_1402cdf80(float* out_xy, void* inv_ui, std::uint64_t index);       // slot screen position
void sub_140061ac0(void* app, float x, float y);                            // pointer down
void sub_1400ed0b0(void* app, float x, float y);                            // pointer up
void sub_140073d70(void* app, std::int32_t key);                            // key down
void sub_14006c980(void* app);
void sub_14006c810(void* app);
float sub_14075f480(std::uint64_t from_xy, std::uint64_t to_xy);            // angle between two points
void sub_140186a10(float* out_xy, void* selector);
void sub_140186aa0(void* selector);
void sub_140189be0(void* obj, RawString* name);
std::uint32_t sub_1405bf190();                                              // tick count (ms)
void sub_1405d2c10(void* input, float x, float y, std::uint32_t t);         // touch down
void sub_1405d2f40(void* input, float x, float y, std::uint32_t t);         // touch up
void sub_140190400(RawString* out, void* selector);

// boost::signals2 connect pieces
void sub_1400ae960(void* src_fn, void* dst_fn);
void sub_1400ae450(void* src_fn, void* dst_fn);
void sub_1400ae600(void* src_fn, void* dst_fn);
void sub_1400afbf0(void* src_fn, void* dst_fn);
void sub_14008edc0(void* out_conn, void* signal, void* slot);
void sub_14008c840(void* out_conn, void* signal, void* slot);
void sub_14008e170(void* out_conn, void* signal, void* slot);
void sub_140095810(void* out_conn, void* signal, void* slot);
void sub_140006e40(void* conn);                                             // connection::disconnect
void sub_140001cf0(void* conn, void* src);                                  // connection assign
void sub_140001ae0(void* pn);                                               // sp_counted_base::weak_release
void sub_14000f860(void* slot);
void sub_14000eef0(void* slot);
void sub_14000f010(void* slot);
void sub_140017250(void* slot);
void sub_140078310(void* slot);                                             // slot base (tracked list) dtor

// std::function manager / invoker installed at App+0xdc30
void sub_1403cfef0();
void sub_1403d42a0();
}

namespace gt::testharness {

namespace {

inline const char* Lit(std::uint64_t va) { return GB_GP(const char, va); }

template <class T>
inline T& F(const void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

// Local std::string destroyed with the original _M_dispose on every path.
struct DStr {
    RawString s;
    DStr() {
        s.p = s.buf;
        s.buf[0] = 0;
        s.n = 0;
    }
    ~DStr() { sub_140acf650(&s); }
    DStr(const DStr&) = delete;
    DStr& operator=(const DStr&) = delete;
};

inline void Flush() { fflush(__acrt_iob_func(1)); }

inline void FmtF(RawString* out, double v) {
    sub_1402e47e0(out, reinterpret_cast<void*>(&sub_1402d8f40), 0x3a, Lit(0x140c3e029), v);  // "%f"
}

// globals
#define GV(T, VA) GB_G(T, VA)
constexpr std::uint64_t kLastJoin = 0x140def060;
constexpr std::uint64_t kEntryTime = 0x140def064;
constexpr std::uint64_t kEntered = 0x140def068;
constexpr std::uint64_t kInit = 0x140def069;
constexpr std::uint64_t kPhase = 0x140def06c;
constexpr std::uint64_t kStage = 0x140def070;
constexpr std::uint64_t kStageTime = 0x140def074;
constexpr std::uint64_t kCleared78 = 0x140def078;
constexpr std::uint64_t kWalkTime = 0x140def080;
constexpr std::uint64_t kDoorX = 0x140def084;
constexpr std::uint64_t kDoorY = 0x140def088;
constexpr std::uint64_t kDir = 0x140def08c;
constexpr std::uint64_t kTargetX = 0x140def090;
constexpr std::uint64_t kTargetY = 0x140def094;
constexpr std::uint64_t kSeenBegin = 0x140def098;
constexpr std::uint64_t kSeenEnd = 0x140def0a0;
constexpr std::uint64_t kPulseBegin = 0x140def0b0;
constexpr std::uint64_t kPulseEnd = 0x140def0b8;
constexpr std::uint64_t kPulseIndex = 0x140def0c8;
constexpr std::uint64_t kBand = 0x140def0d0;  // u32 counters, index -1..3
constexpr std::uint64_t kRed = 0x140def0d0;
constexpr std::uint64_t kYellow = 0x140def0d4;
constexpr std::uint64_t kGreen = 0x140def0d8;
constexpr std::uint64_t kFar = 0x140def0e0;
constexpr std::uint64_t kNear = 0x140def0e4;
constexpr std::uint64_t kClosest = 0x140def0e8;
constexpr std::uint64_t kSfxBase = 0x140def0ec;
constexpr std::uint64_t kCleared0f0 = 0x140def0f0;
constexpr std::uint64_t kFindRec0 = 0x140def0f4;
constexpr std::uint64_t kFindRec1c = 0x140def0f8;
constexpr std::uint64_t kFindSeen = 0x140def0fc;
constexpr std::uint64_t kFindAudio = 0x140def100;
constexpr std::uint64_t kChargerX = 0x140def120;
constexpr std::uint64_t kChargerY = 0x140def124;
constexpr std::uint64_t kReqBase = 0x140def128;
constexpr std::uint64_t kCountBase = 0x140def12c;
constexpr std::uint64_t kAngleCheck = 0x140def170;

inline std::uint64_t PulseCount() {
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(GV(char*, kPulseEnd) - GV(char*, kPulseBegin)) >> 6);
}

// Seen-text vector clear with the out-of-line _M_dispose (erase-at-end).
inline void ClearSeenDispose() {
    char* b = GV(char*, kSeenBegin);
    char* e = GV(char*, kSeenEnd);
    if (b != e) {
        char* p = b;
        do {
            char* cur = p;
            p += 0x20;
            sub_140acf650(reinterpret_cast<RawString*>(cur));
        } while (e != p);
        GV(char*, kSeenEnd) = b;
    }
}

// Seen-text vector clear with the inlined string destructor.
inline void ClearSeenInline() {
    char* e = GV(char*, kSeenEnd);
    char* b = GV(char*, kSeenBegin);
    if (b != e) {
        for (char* p = b; p != e; p += 0x20) {
            RawString* s = reinterpret_cast<RawString*>(p);
            if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
        }
        GV(char*, kSeenEnd) = b;
    }
}

// Screen position of the charger tile: ((tile * 32 + 16) - cam) * zoom.
inline void ChargerScreen(const char* app, float* x, float* y) {
    float fy = static_cast<float>(static_cast<std::int64_t>(GV(std::uint32_t, kChargerY)));
    float fx = static_cast<float>(static_cast<std::int64_t>(GV(std::uint32_t, kChargerX)));
    float zoom = F<float>(app, 0x3ca0);
    float sy = fy * 32.0f;
    float sx = fx * 32.0f;
    sy = sy + 16.0f;
    sy = sy - F<float>(app, 0x3cc4);
    sx = 16.0f + sx;
    sx = sx - F<float>(app, 0x3cc0);
    *y = sy * zoom;
    *x = sx * zoom;
}

// One boost::signals2 connect of the first-run setup: builds a slot from a
// boost::function {vtable|1, functor}, connects it and stores the connection
// in the scoped connection at `conn_va`.
using CopyFn = void (*)(void*, void*);
using ConnectFn = void (*)(void*, void*, void*);
using SlotDtor = void (*)(void*);

struct FnCopyGuard {
    std::uint64_t* fn;
    std::uint64_t* slot;
    bool armed = true;
    ~FnCopyGuard() {
        if (!armed) return;
        std::uint64_t vt = fn[0];
        if (vt != 0 && (vt & 1) == 0) {
            auto mgr = *reinterpret_cast<void (**)(void*, void*, int)>(vt & ~1ull);
            if (mgr) mgr(&fn[1], &fn[1], 2);
        }
        vt = slot[3];
        if (vt != 0 && (vt & 1) == 0) {
            auto mgr = *reinterpret_cast<void (**)(void*, void*, int)>(vt & ~1ull);
            if (mgr) mgr(&slot[4], &slot[4], 2);
        }
        sub_140078310(slot);
    }
};

struct SlotGuard {
    std::uint64_t* slot;
    SlotDtor dtor;
    ~SlotGuard() { dtor(slot); }
};

void ConnectSlot(const void* vtable, void* functor, CopyFn copy, ConnectFn connect, void* signal,
                 void* conn, SlotDtor dtor) {
    std::uint64_t slot[8];
    std::uint64_t fn[4];
    slot[0] = 0;
    slot[1] = 0;
    slot[2] = 0;
    slot[3] = 0;
    fn[0] = reinterpret_cast<std::uint64_t>(vtable) | 1;
    fn[1] = reinterpret_cast<std::uint64_t>(functor);
    {
        FnCopyGuard g{fn, slot};
        copy(fn, &slot[3]);
        g.armed = false;
    }
    std::uint64_t vt = fn[0];
    if (vt != 0 && (vt & 1) == 0) {
        auto mgr = *reinterpret_cast<void (**)(void*, void*, int)>(vt & ~1ull);
        if (mgr) mgr(&fn[1], &fn[1], 2);
    }
    SlotGuard sg{slot, dtor};
    std::uint64_t c[2];
    connect(c, signal, slot);
    sub_140006e40(conn);
    sub_140001cf0(conn, c);
    if (c[1] != 0) sub_140001ae0(reinterpret_cast<void*>(c[1]));
}

void* Fixed(std::uint64_t va) { return GB_GP(void, va); }

// Failure report for a pulse whose band/angle do not match the original
// distance band (0x1403d610a).
std::int32_t PulseBandFail(const char* rec, std::int32_t band, float angle, float d) {
    DStr s_e0;
    FmtF(&s_e0.s, static_cast<double>(angle));
    DStr s_140;
    sub_140001520(&s_140.s, band);
    DStr s_1a0;
    FmtF(&s_1a0.s, static_cast<double>(d));
    DStr s_200;
    FmtF(&s_200.s, static_cast<double>(F<float>(rec, 0x10)));
    DStr s_260;
    FmtF(&s_260.s, static_cast<double>(F<float>(rec, 0x14)));
    DStr s_240;
    sub_140ad27c0(&s_240.s, sub_140ad1580(&s_260.s, 0, Lit(0x140c3e0c5)));  // "pulse arg "
    DStr s_220;
    sub_140ad27c0(&s_220.s, sub_140ad0ee0(&s_240.s, Lit(0x140c3e0d0)));     // " angle "
    DStr s_1e0;
    sub_140077ea0(&s_1e0.s, &s_220.s, &s_200.s);
    DStr s_1c0;
    sub_140ad27c0(&s_1c0.s, sub_140ad0ee0(&s_1e0.s, Lit(0x140c3e0d8)));     // " but original band for distance "
    DStr s_180;
    sub_140077ea0(&s_180.s, &s_1c0.s, &s_1a0.s);
    DStr s_160;
    sub_140ad27c0(&s_160.s, sub_140ad0ee0(&s_180.s, Lit(0x140c3e0f9)));     // " is "
    DStr s_120;
    sub_140077ea0(&s_120.s, &s_160.s, &s_140.s);
    DStr s_100;
    sub_140ad27c0(&s_100.s, sub_140ad0ee0(&s_120.s, Lit(0x140c3e0fe)));     // " (expected angle "
    DStr s_c0;
    sub_140077ea0(&s_c0.s, &s_100.s, &s_e0.s);
    DStr s_a0;
    sub_140ad27c0(&s_a0.s, sub_140ad0ee0(&s_c0.s, Lit(0x140c3e110)));       // ")"
    ::sub_1403d0390(s_a0.s.p);
    return -1;
}

// Fail with a literal message (string temporary disposed afterwards).
std::int32_t FailLit(std::uint64_t msg_va) {
    DStr s;
    sub_140075c40(&s.s, Lit(msg_va), nullptr);
    ::sub_1403d0390(s.s.p);
    return -1;
}

// "<prefix><to_string><suffix>" failure with three temporaries.
std::int32_t FailPrefixSuffix(RawString* num, std::uint64_t prefix_va, std::uint64_t suffix_va) {
    DStr s_240;
    sub_140ad27c0(&s_240.s, sub_140ad1580(num, 0, Lit(prefix_va)));
    DStr s_220;
    sub_140ad27c0(&s_220.s, sub_140ad0ee0(&s_240.s, Lit(suffix_va)));
    ::sub_1403d0390(s_220.s.p);
    return -1;
}

// "<prefix><to_string>" failure with two temporaries.
std::int32_t FailPrefix(RawString* num, std::uint64_t prefix_va) {
    DStr s_240;
    sub_140ad27c0(&s_240.s, sub_140ad1580(num, 0, Lit(prefix_va)));
    ::sub_1403d0390(s_240.s.p);
    return -1;
}

// Selection step result handling shared by phases 5/6/7 stage 0.
inline std::int32_t SelectionStep(std::int32_t r, std::uint64_t fail_va) {
    if (r == -1) {
        DStr s;
        sub_140075c40(&s.s, Lit(fail_va), nullptr);
        ::sub_1403d0390(s.s.p);
        return r;
    }
    if (r == 0) return r;
    GV(std::uint32_t, kStage) = 1;
    return 0;
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x1403d4860: live geiger scenario step.  Returns 0 while running, 1 on the
// final PASS, -1 on failure.
std::int32_t sub_1403d4860(char* app) {
    std::uint32_t now = F<std::uint32_t>(app, 0x1cc);
    if (GV(std::uint8_t, kInit) == 0) {
        // App+0xdc30 std::function = live bubble collector (manager 0x1403cfef0,
        // invoker 0x1403d42a0); the old functor is destroyed (op 3).
        std::uint64_t old[4];
        old[0] = F<std::uint64_t>(app, 0xdc30);
        old[1] = F<std::uint64_t>(app, 0xdc38);
        F<std::uint64_t>(app, 0xdc30) = 0;
        F<std::uint64_t>(app, 0xdc38) = 0;
        old[2] = F<std::uint64_t>(app, 0xdc40);
        old[3] = F<std::uint64_t>(app, 0xdc48);
        F<std::uint64_t>(app, 0xdc40) = reinterpret_cast<std::uint64_t>(&sub_1403cfef0);
        F<std::uint64_t>(app, 0xdc48) = reinterpret_cast<std::uint64_t>(&sub_1403d42a0);
        if (old[2] != 0) reinterpret_cast<void (*)(void*, void*, int)>(old[2])(old, old, 3);

        ConnectSlot(Fixed(0x140c40200), nullptr, sub_1400ae960, sub_14008edc0, F<void*>(app, 0xde88),
                    Fixed(0x140def130), sub_14000f860);
        ConnectSlot(Fixed(0x140c40210), nullptr, sub_1400ae450, sub_14008c840, F<void*>(app, 0xdd30),
                    Fixed(0x140def140), sub_14000eef0);
        ConnectSlot(Fixed(0x140c40220), nullptr, sub_1400ae600, sub_14008e170, F<void*>(app, 0xdc18),
                    Fixed(0x140def160), sub_14000f010);
        ConnectSlot(Fixed(0x140c40230), app, sub_1400afbf0, sub_140095810, F<void*>(app, 0xdd60),
                    Fixed(0x140def150), sub_140017250);
        GV(std::uint8_t, kInit) = 1;
    }
    if (now > 0x249f0) {
        ::sub_1405c0d60(Lit(0x140c3dfb0), GV(std::uint32_t, kPhase), GV(std::uint32_t, kStage));
        char* b = GV(char*, kSeenBegin);
        char* e = GV(char*, kSeenEnd);
        while (b != e) {
            const char* p = reinterpret_cast<RawString*>(b)->p;
            b += 0x20;
            ::sub_140305160(Lit(0x140c3ddec), p);  // "LIVE seen: %s"
        }
        return -1;
    }

    std::int32_t state = F<std::int32_t>(app, 0xe08);
    if (state == 5) {
        if (F<std::uint64_t>(app, 0x110a8) == 0) return 0;
        if (F<std::uint8_t>(app, 0x1125c) == 1) return 0;
        if (now <= 0x897) return 0;
        if (now - GV(std::uint32_t, kLastJoin) <= 0x1770) return 0;
        GV(std::uint32_t, kLastJoin) = now;
        float xy[2];
        sub_140186a10(xy, app + 0x11020);
        sub_140186aa0(app + 0x11020);
        char* world = getenv(Lit(0x140c3dfe1));  // "GT_GEIGER_WORLD"
        if (world != nullptr) {
            DStr s;
            sub_140075c40(&s.s, world, nullptr);
            sub_140189be0(F<void*>(app, 0x11118), &s.s);
        }
        std::uint32_t t = sub_1405bf190();
        void* input = GB_G(void*, 0x140d04a50);
        sub_1405d2c10(input, xy[0], xy[1], t);
        t = sub_1405bf190();
        sub_1405d2f40(input, xy[0], xy[1], t);
        {
            DStr s_260;
            sub_140190400(&s_260.s, app + 0x11020);
            DStr s_240;
            sub_140a3af40(&s_240.s, &s_260.s, 0, 200);
            ::sub_140305160(Lit(0x140c3dff8), s_240.s.p);
        }
        state = F<std::int32_t>(app, 0xe08);
    }
    if (state != 6) return 0;
    std::uint8_t in_world = F<std::uint8_t>(app, 0xedbc);
    if (in_world == 0) return 0;

    // players.find(local net id) (std::map<int, ...> at App+0xed70)
    char* node = F<char*>(app, 0xed80);
    if (node == nullptr) return 0;
    char* header = app + 0xed78;
    std::int32_t net_id = F<std::int32_t>(app, 0xedb8);
    char* found = header;
    do {
        if (net_id > F<std::int32_t>(node, 0x20)) {
            node = F<char*>(node, 0x18);
        } else {
            found = node;
            node = F<char*>(node, 0x10);
        }
    } while (node != nullptr);
    if (header == found || net_id < F<std::int32_t>(found, 0x20)) return 0;
    char* player = ::sub_1400786b0(app + 0xed70, net_id);

    if (GV(std::uint8_t, kEntered) == 0) {
        GV(std::uint8_t, kEntered) = 1;
        GV(std::uint32_t, kEntryTime) = now;
    }
    const float px = F<float>(player, 0x28);
    const float pw = F<float>(player, 0x30);
    struct {
        char* app;
        std::uint32_t* now;
    } ctx = {app, &now};
    const float py = F<float>(player, 0x2c);
    const float ph = F<float>(player, 0x34);

    // Validate the newly received pulse/effect records.
    std::int32_t tgt = GV(std::int32_t, kTargetX);
    if (tgt >= 0 && GV(std::uint64_t, kPulseIndex) < PulseCount()) {
        for (;;) {
            char* rec = GV(char*, kPulseBegin) + (GV(std::uint64_t, kPulseIndex) << 6);
            float tx = static_cast<float>(tgt) * 32.0f + 16.0f;
            float ty = static_cast<float>(GV(std::int32_t, kTargetY)) * 32.0f + 16.0f;
            std::uint64_t rxy = F<std::uint64_t>(rec, 8);
            float rx = F<float>(rec, 8);
            float ry = F<float>(rec, 0xc);
            float arg = F<float>(rec, 0x14);
            float dx = rx - tx;
            float dy = ry - ty;
            float d = __builtin_sqrtf(dx * dx + dy * dy);
            if (arg == 3.0f) {
                // find effect (0,3)
                if (F<float>(rec, 0x10) != 0.0f || d > 49.0f) {
                    DStr s_260;
                    FmtF(&s_260.s, static_cast<double>(d));
                    return FailPrefix(&s_260.s, 0x140c3e030);  // "find effect not at the radiation tile centre..."
                }
                RawString* path = reinterpret_cast<RawString*>(rec + 0x20);
                if (sub_140a3ac60(path, Lit(0x140c3e06d), 0, 9) == ~0ull) {  // "magic.wav"
                    DStr s_260;
                    sub_140085a30(&s_260.s, Lit(0x140c3e078), path);
                    DStr s_240;
                    sub_140ad27c0(&s_240.s, sub_140ad0ee0(&s_260.s, Lit(0x140c3e0c2)));  // "')"
                    ::sub_1403d0390(s_240.s.p);
                    return -1;
                }
                GV(std::uint8_t, kFindSeen) = 1;
                GV(std::uint32_t, kFindRec0) = F<std::uint32_t>(rec, 0);
                sub_140ad2440(Fixed(kFindAudio), path);
                GV(std::uint32_t, kFindRec1c) = F<std::uint32_t>(rec, 0x1c);
            } else {
                // Original distance bands: >480 band 0 (red), >240 band 1,
                // >48 band 2, else band 3; >960 is band -1.  Pulses within
                // 0.5px of a band edge are ignored.
                std::int64_t band;
                float angle;
                bool skip = false;
                bool check;  // false: report a band mismatch directly
                if (d > 960.0f) {
                    band = -1;
                    if (0.5f > __builtin_fabsf(d - 960.0f)) skip = true;
                } else if (d > 480.0f) {
                    band = 0;
                    if (0.5f > d - 480.0f) skip = true;
                    else if (0.5f > __builtin_fabsf(d - 960.0f)) skip = true;
                } else if (d > 240.0f) {
                    band = 1;
                    if (0.5f > d - 240.0f) skip = true;
                    else if (0.5f > __builtin_fabsf(d - 480.0f)) skip = true;
                } else if (d > 48.0f) {
                    band = 2;
                    if (0.5f > d - 48.0f) skip = true;
                    else if (0.5f > __builtin_fabsf(d - 240.0f)) skip = true;
                } else {
                    band = 3;
                    if (0.5f > __builtin_fabsf(d - 48.0f)) skip = true;
                }
                if (!skip) {
                    if (band == 3) {
                        if (GV(std::uint8_t, kAngleCheck) == 0) {
                            return PulseBandFail(rec, 3, 0.0f, d);
                        }
                        std::uint64_t txy = (static_cast<std::uint64_t>(__builtin_bit_cast(std::uint32_t, ty)) << 32) |
                                            __builtin_bit_cast(std::uint32_t, tx);
                        angle = sub_14075f480(txy, rxy);
                        if (0.2f > __builtin_fabsf(angle)) {
                            return PulseBandFail(rec, 3, 1.0f, d);
                        }
                        check = true;
                    } else {
                        angle = 0.0f;
                        if (GV(std::uint8_t, kAngleCheck) != 0) {
                            std::uint64_t txy =
                                (static_cast<std::uint64_t>(__builtin_bit_cast(std::uint32_t, ty)) << 32) |
                                __builtin_bit_cast(std::uint32_t, tx);
                            angle = sub_14075f480(txy, rxy);
                            if (0.2f > __builtin_fabsf(angle)) angle = 1.0f;
                        }
                        check = true;
                    }
                    (void)check;
                    if (arg != static_cast<float>(static_cast<std::int32_t>(band)) || F<float>(rec, 0x10) != angle) {
                        return PulseBandFail(rec, static_cast<std::int32_t>(band), angle, d);
                    }
                    if (F<std::uint8_t>(rec, 0x18) == 0) {
                        DStr s_260;
                        sub_140001520(&s_260.s, static_cast<std::int32_t>(band));
                        return FailPrefixSuffix(&s_260.s, 0x140c3e112, 0x140c3e128);  // "pulse of band " ...
                    }
                    float closest = GV(float, kClosest);
                    GB_GP(std::uint32_t, kBand)[band] += 1;
                    if (closest > d) GV(float, kClosest) = d;
                    if (d > 128.0f) {
                        GV(std::uint32_t, kFar) += 1;
                    } else {
                        GV(std::uint32_t, kNear) += 1;
                    }
                }
            }
            std::uint64_t next = GV(std::uint64_t, kPulseIndex) + 1;
            GV(std::uint64_t, kPulseIndex) = next;
            if (next >= PulseCount()) break;
            tgt = GV(std::int32_t, kTargetX);
        }
    }

    const float cx = pw * 0.5f + px;
    const float cy = 0.5f * ph + py;
    const std::int32_t tile_x = static_cast<std::int32_t>(cx * 0.03125f);
    const std::int32_t tile_y = static_cast<std::int32_t>(cy * 0.03125f);
    char* inv = app + 0xeba8;
    char* world = app + 0xec30;
    const std::uint32_t phase = GV(std::uint32_t, kPhase);

    switch (phase) {
    case 0: {
        if (now - GV(std::uint32_t, kEntryTime) <= 0x5db) return 0;
        if (F<std::uint8_t>(player, 0x2c9) == 0) return 0;
        if (getenv(Lit(0x140c3e15a)) != nullptr) {  // "GT_GEIGER_CREATE_ONLY"
            ::sub_140305160(Lit(0x140c3e170));
            Flush();
            return 1;
        }
        std::uint32_t missing;
        if (::sub_140744440(inv, 18) == 0) {
            missing = 18;
        } else if (::sub_140744440(inv, 32) == 0) {
            missing = 32;
        } else if (::sub_140744440(inv, 2204) == 0) {
            missing = 2204;
        } else if (::sub_140744440(inv, 4654) == 0) {
            missing = 4654;
        } else {
            GV(std::int32_t, kDoorX) = tile_x;
            GV(std::int32_t, kDoorY) = tile_y;
            std::int32_t off, dir;
            if (tile_x > 49) {
                off = -28;
                dir = -1;
            } else {
                off = 28;
                dir = 1;
            }
            GV(std::int32_t, kDir) = dir;
            GV(std::int32_t, kTargetY) = tile_y;
            std::int32_t target = off + tile_x;
            GV(std::int32_t, kTargetX) = target;
            ::sub_140305160(Lit(0x140c3e1e0), F<const char*>(app, 0xec78), F<std::int32_t>(app, 0xedb8), tile_x,
                            tile_y, target, tile_y, F<std::uint32_t>(app, 0xec68), F<std::uint32_t>(app, 0xec6c));
            Flush();
            if (GV(char*, kPulseEnd) != GV(char*, kPulseBegin)) return FailLit(0x140c3e238);
            GV(std::uint32_t, kPhase) = 1;
            GV(std::uint32_t, kStage) = 0;
            return 0;
        }
        if (now - GV(std::uint32_t, kEntryTime) <= 0x1f3f) return 0;
        DStr s_260;
        sub_140001770(&s_260.s, missing);
        return FailPrefixSuffix(&s_260.s, 0x140c3e1ae, 0x140c3e1c0);  // "seeded item " ... " missing ..."
    }
    case 1: {
        std::uint32_t stage = GV(std::uint32_t, kStage);
        if (stage == 0) {
            std::int32_t r = ::sub_1403d09a0(&ctx, 2204);
            if (r == -1) {
                DStr s;
                sub_140075c40(&s.s, Lit(0x140c3e261), nullptr);  // "Geiger Counter selection"
                ::sub_1403d0390(s.s.p);
                return r;
            }
            if (r == 0) return r;
            GV(std::uint32_t, kStage) = 1;
            GV(std::uint32_t, kStageTime) = now;
            return 0;
        }
        if (stage == 1) {
            ::sub_1402ce470(app + 0xc038);
            GV(std::uint32_t, kStage) = 2;
            GV(std::uint32_t, kStageTime) = now;
            return 0;
        }
        if (stage == 2) {
            if (now - GV(std::uint32_t, kStageTime) <= 0x2bb) return 0;
            char* e = F<char*>(app, 0xebb8);
            char* b = F<char*>(app, 0xebb0);
            char* it = b;
            while (it != e && F<std::uint16_t>(it, 0) != 2204) it += 4;
            if (it == e) return FailLit(0x140c3e27a);  // "2204 vanished"
            float xy[2];
            ::sub_1402cdf80(xy, app + 0xc038, static_cast<std::uint64_t>(static_cast<std::int64_t>(it - b) >> 2));
            float x = xy[0];
            float y = xy[1];
            ::sub_140061ac0(app, x, y);
            ::sub_1400ed0b0(app, x, y);
            GV(std::uint32_t, kStage) = 3;
            GV(std::uint32_t, kStageTime) = now;
            return 0;
        }
        if (stage != 3) return 0;
        bool worn = false;
        for (std::uint32_t off = 0xc; off <= 0x1c; off += 2) {
            if (F<std::uint16_t>(player, off) == 2204) {
                worn = true;
                break;
            }
        }
        if (!worn) {
            if (now - GV(std::uint32_t, kStageTime) <= 0x1f40) return 0;
            return FailLit(0x140c3e288);  // "Geiger Counter was not worn after the second release"
        }
        ::sub_1402ce540(app + 0xc038);
        {
            DStr s;
            sub_140075c40(&s.s, Lit(0x140c3e2bd), nullptr);  // "Geiger Counting"
            bool got = ::sub_1403d1250(&s.s);
            ::sub_140305160(Lit(0x140c3e2d0), got ? Lit(0x140c3df87) : Lit(0x140c3dfa2));
        }
        Flush();
        GV(std::uint32_t, kPhase) = 2;
        GV(std::uint32_t, kStage) = 0;
        GV(std::uint32_t, kStageTime) = now;
        ClearSeenInline();
        return 0;
    }
    case 2: {
        std::uint32_t stage = GV(std::uint32_t, kStage);
        if (stage == 0) {
            if (now - GV(std::uint32_t, kStageTime) <= 0x31f) return 0;
            ::sub_140073d70(app, GV(std::int32_t, kDir) > 0 ? 0x4000004f : 0x40000050);
            std::int32_t target = GV(std::int32_t, kTargetX);
            GV(std::uint32_t, kStage) = 1;
            std::int32_t dir = GV(std::int32_t, kDir);
            GV(std::uint32_t, kWalkTime) = now;
            ::sub_140305160(Lit(0x140c3e360), dir, tile_x, target);  // "LIVE walk dir %d from tile %d toward tile %d"
            Flush();
            return 0;
        }
        if (stage == 1) {
            float target = static_cast<float>(GV(std::int32_t, kTargetX)) * 32.0f + 16.0f;
            std::int32_t dir = GV(std::int32_t, kDir);
            bool reached;
            if (dir <= 0) {
                reached = dir != 0 && cx <= 10.0f + target;
            } else {
                reached = cx >= target - 10.0f;
            }
            if (!reached) {
                if (now - GV(std::uint32_t, kWalkTime) <= 0x9c40) return 0;
                DStr s_200;
                FmtF(&s_200.s, static_cast<double>(target));
                DStr s_260;
                FmtF(&s_260.s, static_cast<double>(cx));
                DStr s_240;
                sub_140ad27c0(&s_240.s, sub_140ad1580(&s_260.s, 0, Lit(0x140c3e408)));  // "walk to ... centre "
                DStr s_220;
                sub_140ad27c0(&s_220.s, sub_140ad0ee0(&s_240.s, Lit(0x140c3e43b)));     // " target "
                DStr s_1e0;
                sub_140077ea0(&s_1e0.s, &s_220.s, &s_200.s);
                ::sub_1403d0390(s_1e0.s.p);
                return -1;
            }
            ::sub_14006c980(app);
            ::sub_14006c810(app);
            GV(std::uint32_t, kStageTime) = now;
            GV(std::uint32_t, kStage) = 2;
            ::sub_140305160(Lit(0x140c3e390), static_cast<double>(cx), static_cast<double>(target), PulseCount(),
                            GV(std::uint32_t, kRed), GV(std::uint32_t, kYellow), GV(std::uint32_t, kGreen));
            Flush();
            return 0;
        }
        if (stage != 2) return 0;
        if (GV(std::uint8_t, kFindSeen) != 0) {
            std::uint32_t red = GV(std::uint32_t, kRed);
            std::uint32_t green = GV(std::uint32_t, kGreen);
            if (red != 0 && GV(std::uint32_t, kYellow) != 0 && green != 0) {
                ::sub_140305160(Lit(0x140c3e4e0), red, GV(std::uint32_t, kYellow), green, GV(std::uint32_t, kFar),
                                GV(std::uint32_t, kNear), static_cast<double>(GV(float, kClosest)));
                Flush();
                GV(std::uint32_t, kPhase) = 3;
                GV(std::uint32_t, kStage) = 0;
                GV(std::uint32_t, kCleared0f0) = 0;
                GV(std::uint32_t, kStageTime) = now;
                return 0;
            }
            DStr s_1a0;
            sub_140001770(&s_1a0.s, green);
            DStr s_200;
            sub_140001770(&s_200.s, GV(std::uint32_t, kYellow));
            DStr s_260;
            sub_140001770(&s_260.s, GV(std::uint32_t, kRed));
            DStr s_240;
            sub_140ad27c0(&s_240.s, sub_140ad1580(&s_260.s, 0, Lit(0x140c3e498)));  // "walk did not cross ... (red "
            DStr s_220;
            sub_140ad27c0(&s_220.s, sub_140ad0ee0(&s_240.s, Lit(0x140c3e4c8)));     // " yellow "
            DStr s_1e0;
            sub_140077ea0(&s_1e0.s, &s_220.s, &s_200.s);
            DStr s_1c0;
            sub_140ad27c0(&s_1c0.s, sub_140ad0ee0(&s_1e0.s, Lit(0x140c3e4d1)));     // " green "
            DStr s_180;
            sub_140077ea0(&s_180.s, &s_1c0.s, &s_1a0.s);
            DStr s_160;
            sub_140ad27c0(&s_160.s, sub_140ad0ee0(&s_180.s, Lit(0x140c3e110)));     // ")"
            ::sub_1403d0390(s_160.s.p);
            return -1;
        }
        if (now - GV(std::uint32_t, kStageTime) <= 0x2ee0) return 0;
        DStr s_260;
        sub_1400019a0(&s_260.s, PulseCount());
        return FailPrefix(&s_260.s, 0x140c3e448);  // "no find effect (0,3) ... pulses "
    }
    case 3: {
        if (now - GV(std::uint32_t, kStageTime) <= 0x9c3) return 0;
        std::int32_t dead = ::sub_140744440(inv, 2286);
        std::int32_t live = ::sub_140744440(inv, 2204);
        if (dead != 1 || live != 0) {
            DStr s_200;
            sub_140001520(&s_200.s, dead);
            DStr s_260;
            sub_140001520(&s_260.s, live);
            DStr s_240;
            sub_140ad27c0(&s_240.s, sub_140ad1580(&s_260.s, 0, Lit(0x140c3e5a0)));  // "inventory after the find: Geiger "
            DStr s_220;
            sub_140ad27c0(&s_220.s, sub_140ad0ee0(&s_240.s, Lit(0x140c3e5c2)));     // " Dead Geiger "
            DStr s_1e0;
            sub_140077ea0(&s_1e0.s, &s_220.s, &s_200.s);
            ::sub_1403d0390(s_1e0.s.p);
            return -1;
        }
        // The dead counter (2286) must be worn and the live one (2204) gone.
        bool has_dead = false;
        for (std::uint32_t off = 0xc; off <= 0x1c; off += 2) {
            if (F<std::uint16_t>(player, off) == 2286) {
                has_dead = true;
                break;
            }
        }
        bool has_live = false;
        if (has_dead) {
            for (std::uint32_t off = 0xc; off <= 0x1c; off += 2) {
                if (F<std::uint16_t>(player, off) == 2204) {
                    has_live = true;
                    break;
                }
            }
        }
        if (!has_dead || has_live) return FailLit(0x140c3e5d0);  // "the dead counter is not the worn hand item..."
        std::uint32_t flags = F<std::uint32_t>(player, 0x90);
        if ((flags & 0x80000) == 0) {
            DStr s_260;
            sub_140001770(&s_260.s, flags);
            return FailPrefix(&s_260.s, 0x140c3e610);  // "Irradiated character flag 0x80000 missing: flags "
        }
        bool texts;
        {
            DStr s_240;
            sub_140075c40(&s_240.s, Lit(0x140c3e642), nullptr);  // "found a"
            if (!::sub_1403d1250(&s_240.s)) {
                texts = false;
            } else {
                DStr s_260;
                sub_140075c40(&s_260.s, Lit(0x140c3e64a), nullptr);  // "Irradiated"
                texts = ::sub_1403d1250(&s_260.s);
            }
        }
        if (!texts) return FailLit(0x140c3e658);  // "find/Irradiated texts not received"
        DStr s_240;
        RawString* audio = GB_GP(RawString, kFindAudio);
        s_240.s.p = s_240.s.buf;
        sub_1400883a0(&s_240.s, audio->p, audio->n);
        // particle draw counters: std::map<unsigned, unsigned> at App+0x3488, key 114
        char* hdr = app + 0x3488;
        char* n = F<char*>(app, 0x3490);
        bool ok = false;
        if (n != nullptr) {
            char* lb = hdr;
            for (char* x = n; x != nullptr;) {
                if (F<std::uint32_t>(x, 0x20) <= 0x71) {
                    x = F<char*>(x, 0x18);
                } else {
                    lb = x;
                    x = F<char*>(x, 0x10);
                }
            }
            ok = hdr != lb && F<std::uint32_t>(lb, 0x20) <= 0x72 && F<std::uint32_t>(lb, 0x24) != 0;
        }
        if (!ok) {
            DStr s_260;
            sub_140075c40(&s_260.s, Lit(0x140c3e680), nullptr);  // "no particle 114 was ever drawn by the SDK renderer"
            ::sub_1403d0390(s_260.s.p);
            return -1;
        }
        flags = F<std::uint32_t>(player, 0x90);
        char* lb = hdr;
        for (char* x = n; x != nullptr;) {
            if (F<std::uint32_t>(x, 0x20) <= 0x71) {
                x = F<char*>(x, 0x18);
            } else {
                lb = x;
                x = F<char*>(x, 0x10);
            }
        }
        std::uint32_t draws = 0;
        if (hdr != lb && F<std::uint32_t>(lb, 0x20) <= 0x72) draws = F<std::uint32_t>(lb, 0x24);
        ::sub_140305160(Lit(0x140c3e6b8), s_240.s.p, GV(std::uint32_t, kFindRec1c), draws, flags);
        Flush();
        GV(std::uint32_t, kPhase) = 4;
        GV(std::uint32_t, kStage) = 0;
        std::uint64_t count = PulseCount();
        GV(std::uint64_t, kPulseIndex) = count;
        GV(std::uint32_t, kCountBase) = static_cast<std::uint32_t>(count);
        GV(std::uint32_t, kStageTime) = now;
        return 0;
    }
    case 4: {
        if (now - GV(std::uint32_t, kStageTime) <= 0x1193) return 0;
        if (GV(std::uint32_t, kCountBase) != static_cast<std::uint32_t>(PulseCount())) {
            return FailLit(0x140c3e7c0);  // "pulse received while Irradiated and wearing the dead counter"
        }
        ::sub_140305160(Lit(0x140c3e800));
        Flush();
        GV(std::uint32_t, kPhase) = 5;
        GV(std::uint32_t, kStage) = 0;
        return 0;
    }
    case 5: {
        std::uint32_t stage = GV(std::uint32_t, kStage);
        if (stage == 0) return SelectionStep(::sub_1403d09a0(&ctx, 4654), 0x140c3e86e);  // "Geiger Charger selection"
        if (stage == 1) {
            // First empty (fg 0 and bg 0) tile at x+2, x-2, x+3, x-3 on the avatar row.
            std::int32_t width = F<std::int32_t>(app, 0xec68);
            std::int32_t cand = tile_x + 2;
            bool place = false;
            std::int32_t r9;
            if (cand <= 0) {
                cand = 1;
                r9 = -4;
                if (tile_x != -2) return FailLit(0x140c3e888);  // "no empty tile for the Geiger Charger"
            } else {
                std::int32_t plus3 = tile_x + 3;
                if (width > tile_x + 3) {
                    char* t = ::sub_1403cff70(world, cand, tile_y);
                    if (F<std::uint16_t>(t, 0x14) == 0 && F<std::uint16_t>(t, 0x16) == 0) place = true;
                }
                if (!place) {
                    cand = tile_x - 2;
                    if (cand > 0 && width > tile_x - 1) {
                        char* t = ::sub_1403cff70(world, cand, tile_y);
                        if (F<std::uint16_t>(t, 0x14) == 0 && F<std::uint16_t>(t, 0x16) == 0) place = true;
                    }
                }
                r9 = cand;
                if (!place) cand = plus3;
            }
            if (!place) {
                if (width > cand + 1) {
                    char* t = ::sub_1403cff70(world, cand, tile_y);
                    if (F<std::uint16_t>(t, 0x14) == 0 && F<std::uint16_t>(t, 0x16) == 0) place = true;
                }
            }
            if (!place) {
                cand = tile_x - 3;
                if (cand > 0 && width > r9) {
                    char* t = ::sub_1403cff70(world, cand, tile_y);
                    if (F<std::uint16_t>(t, 0x14) == 0 && F<std::uint16_t>(t, 0x16) == 0) place = true;
                }
            }
            if (!place) return FailLit(0x140c3e888);
            GV(std::int32_t, kChargerX) = cand;
            GV(std::int32_t, kChargerY) = tile_y;
            ClearSeenDispose();
            GV(std::int32_t, kCountBase) = ::sub_140744440(inv, 4654);
            float x, y;
            ChargerScreen(app, &x, &y);
            ::sub_140061ac0(app, x, y);
            ::sub_1400ed0b0(app, x, y);
            GV(std::uint32_t, kStage) = 2;
            GV(std::uint32_t, kStageTime) = now;
            GV(std::uint32_t, kReqBase) = F<std::uint32_t>(app, 0xe030);
            ::sub_140305160(Lit(0x140c3e8b0), GV(std::uint32_t, kChargerX), GV(std::uint32_t, kChargerY),
                            GV(std::int32_t, kCountBase));  // "LIVE place Geiger Charger at tile %u/%u (count %d)"
            Flush();
            return 0;
        }
        if (stage != 2) return 0;
        std::int32_t cx_tile = GV(std::int32_t, kChargerX);
        std::int32_t cy_tile = GV(std::int32_t, kChargerY);
        std::uint16_t fg = F<std::uint16_t>(::sub_1403cff70(world, cx_tile, cy_tile), 0x14);
        if (fg == 4654) {
            std::int32_t c = ::sub_140744440(inv, 4654);
            std::int32_t base = GV(std::int32_t, kCountBase);
            if (base - 1 == c) {
                std::uint32_t sent = F<std::uint32_t>(app, 0xe030) - GV(std::uint32_t, kReqBase);
                ::sub_140305160(Lit(0x140c3e8e8), cx_tile, cy_tile, base, base - 1, sent);
                Flush();
                GV(std::uint32_t, kPhase) = 6;
                GV(std::uint32_t, kStage) = 0;
                GV(std::uint32_t, kCleared78) = 0;
                return 0;
            }
        }
        if (now - GV(std::uint32_t, kStageTime) <= 0x2328) return 0;
        DStr s_260;
        sub_140001520(&s_260.s, fg);
        return FailPrefixSuffix(&s_260.s, 0x140c3e958, 0x140c3e110);  // "Geiger Charger was not placed (tile fg " ... ")"
    }
    case 6: {
        std::uint32_t stage = GV(std::uint32_t, kStage);
        if (stage == 0) return SelectionStep(::sub_1403d09a0(&ctx, 2286), 0x140c3e980);  // "Dead Geiger Counter selection"
        if (stage == 1) {
            ClearSeenDispose();
            GV(std::int32_t, kCountBase) = ::sub_140744440(inv, 2286);
            GV(std::uint32_t, kReqBase) = F<std::uint32_t>(app, 0xe030);
            GV(std::uint32_t, kSfxBase) = F<std::uint32_t>(app, 0x10e34);
            float x, y;
            ChargerScreen(app, &x, &y);
            ::sub_140061ac0(app, x, y);
            ::sub_1400ed0b0(app, x, y);
            GV(std::uint32_t, kStage) = 2;
            GV(std::uint32_t, kStageTime) = now;
            ::sub_140305160(Lit(0x140c3e9a0), GV(std::uint32_t, kChargerX), GV(std::uint32_t, kChargerY));
            Flush();
            return 0;
        }
        if (stage != 2) return 0;
        std::int32_t c = ::sub_140744440(inv, 2286);
        std::int32_t base = GV(std::int32_t, kCountBase);
        std::uint32_t dt = now - GV(std::uint32_t, kStageTime);
        if (base - 1 == c) {
            if (dt <= 0x4b0) return 0;
            std::uint32_t sfx = F<std::uint32_t>(app, 0x10e34);
            std::uint32_t sfx_base = GV(std::uint32_t, kSfxBase);
            if (sfx_base >= sfx) return FailLit(0x140c3e9d8);  // "no action|play_sfx message after the charger drop ..."
            // still wearing 2286: reports the App+0xedbc byte when found, else 0
            std::int32_t wearing = 0;
            for (std::uint32_t off = 0xc; off <= 0x1c; off += 2) {
                if (F<std::uint16_t>(player, off) == 2286) {
                    wearing = in_world;
                    break;
                }
            }
            std::int32_t ty = GV(std::int32_t, kChargerY);
            std::int32_t tx = GV(std::int32_t, kChargerX);
            std::uint32_t sfx_count = sfx - sfx_base;
            std::uint32_t sent = F<std::uint32_t>(app, 0xe030) - GV(std::uint32_t, kReqBase);
            char* t = ::sub_1403cff70(world, tx, ty);
            ::sub_140305160(Lit(0x140c3ea28), base, c, static_cast<std::uint32_t>(F<std::uint16_t>(t, 0x1a)), sent,
                            sfx_count, Lit(0x140c3ead9), wearing);
            Flush();
            GV(std::uint32_t, kPhase) = 7;
            GV(std::uint32_t, kStage) = 0;
            GV(std::uint32_t, kCleared78) = 0;
            return 0;
        }
        if (dt <= 0x2328) return 0;
        DStr s_200;
        sub_1400019a0(&s_200.s, static_cast<std::uint64_t>(
                                    static_cast<std::int64_t>(GV(char*, kSeenEnd) - GV(char*, kSeenBegin)) >> 5));
        DStr s_260;
        sub_140001520(&s_260.s, c);
        DStr s_240;
        sub_140ad27c0(&s_240.s, sub_140ad1580(&s_260.s, 0, Lit(0x140c3eaf0)));  // "charger drop did not consume ... (count "
        DStr s_220;
        sub_140ad27c0(&s_220.s, sub_140ad0ee0(&s_240.s, Lit(0x140c3eb2d)));     // ", seen "
        DStr s_1e0;
        sub_140077ea0(&s_1e0.s, &s_220.s, &s_200.s);
        DStr s_1c0;
        sub_140ad27c0(&s_1c0.s, sub_140ad0ee0(&s_1e0.s, Lit(0x140c3eb35)));     // " lines)"
        ::sub_1403d0390(s_1c0.s.p);
        return -1;
    }
    case 7: {
        std::uint32_t stage = GV(std::uint32_t, kStage);
        if (stage == 0) return SelectionStep(::sub_1403d09a0(&ctx, 18), 0x140c3eb3d);  // "Fist selection"
        if (stage == 1) {
            ClearSeenDispose();
            float x, y;
            ChargerScreen(app, &x, &y);
            ::sub_140061ac0(app, x, y);
            GV(std::uint32_t, kStage) = 2;
            GV(std::uint32_t, kStageTime) = now;
            return 0;
        }
        if (stage != 2) return 0;
        bool answered;
        {
            DStr s;
            sub_140075c40(&s.s, Lit(0x140c3eb4c), nullptr);  // "not done charging"
            answered = ::sub_1403d1250(&s.s);
        }
        const float off = GB_G(float, 0x140c402f0);  // -100.0f
        if (answered) {
            ::sub_1400ed0b0(app, off, off);
            char* t = ::sub_1403cff70(world, GV(std::int32_t, kChargerX), GV(std::int32_t, kChargerY));
            ::sub_140305160(Lit(0x140c3eb60), static_cast<std::uint32_t>(F<std::uint16_t>(t, 0x14)));
            Flush();
            GV(std::uint32_t, kPhase) = 8;
            return 0;
        }
        if (now - GV(std::uint32_t, kStageTime) <= 0x2328) return 0;
        ::sub_1400ed0b0(app, off, off);
        return FailLit(0x140c3ec00);  // "no 'not done charging' answer to the charger punch"
    }
    case 8:
        ::sub_140305160(Lit(0x140c3ec38));
        Flush();
        return 1;
    default:
        return 0;
    }
}

}  // namespace gt::testharness

GB_HOOK(0x1403d4860, gt::testharness::sub_1403d4860)
