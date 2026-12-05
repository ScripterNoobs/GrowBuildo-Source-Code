// Batch gt-0267 (index 266), part 3: 0x1403d7ea0 (13881 bytes), the native
// "live fishing" self-test scenario state machine (legacy packet path and the
// server-delivered Lua fishing UI path), called once per frame with the App.
//
// Translated from out/cache/text.dis (authoritative); Hex-Rays loses the
// printf arguments, the float/double values and most of phase 40.  The state
// block R is read through the .refptr at 0x140d04ab0 (= 0x140deeca0):
//   +0x00 last join press      +0x04 world entry time  +0x08 phase  +0x0c stage
//   +0x10 stage time           +0x14 selection count / +0x18 release retries
//   +0x1c/+0x20 water tile     +0x24 request base at the cast
//   +0x28 request base at the reel  +0x2c cast time  +0x30 splash time
//   +0x34 reel time            +0x38 entered  +0x39 init  +0x3a reel by fist
//   +0x3c bait count base      +0x40 starts  +0x44 stops  +0x48 splashes
//   +0x4c net id filter        +0x50 vector<std::string> live log
//   +0x68 std::map<unsigned, unsigned> inventory snapshot (header +0x70)
//   +0x98..+0xd8 boost::signals2 scoped connections
//   +0xe8 GT_LUA_FISHING_VERIFY  +0xe9 UI mounted  +0xea held  +0xeb confirming
//   +0xec pressed  +0xed released  +0xee/+0xef settle flags  +0xf0 key input
//   +0xf1/+0xf2 press/handled seen  +0xf4 active edges  +0xf8 request base
//   +0xfc completion time  +0x100 last progress print  +0x104/+0x108 ticks
//   +0x110 double peak progress  +0x118/+0x11c cast position
// Plus 0x140def174 (last status print) and 0x140def178 (sound counter).
//
// Local std::string / record / shared_ptr temporaries are RAII guards whose
// destructors call the original helpers in the original order; the shared
// range-check landing pad of phase 0 (which in the original destroys phase-40
// locals that were never constructed) is not reproduced.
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
RawString* sub_140ad0ee0(RawString* s, const char* p);                      // basic_string::append(const char*)
void sub_140ad27c0(RawString* d, RawString* s);                             // basic_string(basic_string&&)
char* sub_140ad2550(RawString* s, std::uint64_t* cap, std::uint64_t old);   // basic_string::_M_create
void sub_1400883a0(RawString* s, const char* p, std::uint64_t n);           // basic_string construct(p, n)
char* getenv(const char* name);
int fflush(void* f);
__declspec(dllimport) void* __acrt_iob_func(unsigned i);
std::uint32_t SDL_GetTicks();
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);                      // std::__throw_out_of_range_fmt
[[noreturn]] void sub_140b99a80(const char* what);                          // std::__throw_out_of_range

void sub_140001770(RawString* out, std::uint32_t v);                        // std::to_string(unsigned)
RawString* sub_140077ea0(RawString* out, RawString* lhs, RawString* rhs);   // operator+(string&&, string&&)
void sub_140075c40(RawString* s, const char* p, const void* alloc);         // string(const char*, const alloc&)
bool sub_140076850(const RawString* s, const char* p);                      // operator==(const string&, const char*)
RawString* sub_140085a30(RawString* out, const char* lhs, const RawString* rhs);  // operator+(const char*, const string&)
void sub_14008a470(void* vec, RawString* s);                                // vector<string>::_M_realloc_append
char* sub_140008d50();                                                      // app singleton
std::uint32_t sub_1405ccfa0(std::uint32_t paused);

void sub_140305160(const char* fmt, ...);                                   // self-test printf
void sub_1405c0d60(const char* fmt, ...);                                   // failure logger

std::int32_t sub_1403d0410(void* ctx, const char* reason);                  // fishing FAIL report
std::int32_t sub_1403d0640(void* ctx, std::int32_t item);                   // fishing item selection step
std::int32_t sub_1403c7980();                                               // bait item id
bool sub_1403c7a00(const RawString* text);                                  // live log contains text
char* sub_1403cff20(void* world, std::uint32_t x, std::uint32_t y);         // tile at (x, y)
void* sub_1403d3d10(void* tree, void* hint, void* key_tuple);               // map<unsigned,unsigned> emplace_hint
void sub_1403633e0(void* node);                                             // map<unsigned,unsigned> _M_erase
void sub_1403d14a0(void* rec);                                              // UI node record ctor (0x198)
void sub_1403d7940(void* rec_tail);                                         // UI node record dtor (from +0x38)
void* sub_1403d7a90(void* dst, const void* src);                            // UI node record copy assignment
void sub_1403d7cd0(void* vec);                                              // vector<UI node record> dtor
char* sub_1400786b0(void* players, std::int32_t net_id);                    // player by net id
std::int32_t sub_140744440(void* inventory, std::int32_t item);             // inventory count of item
void sub_1402ce470(void* inv_ui);
void sub_1402ce540(void* inv_ui);
float sub_1402cdf50(void* inv_ui);
void sub_1402ce160(float* out_xy, void* inv_ui);
void sub_1402cdf80(float* out_xy, void* inv_ui, std::uint64_t index);       // slot screen position
void sub_140061ac0(void* app, float x, float y);                            // pointer down
void sub_1400ed0b0(void* app, float x, float y);                            // pointer up
void sub_140073d80(void* app);                                              // jump key down
void sub_14006c8d0(void* app);                                              // jump key up
void sub_140186a10(float* out_xy, void* selector);
void sub_140186aa0(void* selector);
std::uint32_t sub_1405bf190();                                              // tick count (ms)
void sub_1405d2c10(void* input, float x, float y, std::uint32_t t);         // touch down
void sub_1405d2f40(void* input, float x, float y, std::uint32_t t);         // touch up
void sub_140077e00(void* dst_ctrl, const void* src_ctrl);                   // shared_ptr control copy (add ref)
void sub_1400057b0(void* ctrl);                                             // _Sp_counted_base::_M_release

// Lua UI pieces
void sub_1406e6d90(void* out, void* ui);                                    // UI fixture snapshot
std::uint64_t sub_140678e00(void* lua, const RawString* package);
bool sub_140675990(void* lua);
void sub_140678810(void* out_vec, void* lua, const RawString* scope);       // nodes of a scope
void sub_14067dc70(void* out, void* lua, const RawString* package);         // input capture state
void sub_1406e7140(void* out_sp, void* ui);
void sub_14019c630(void* out);
bool sub_14069cc90(void* obj, void* out);
bool sub_140579270(void* layout, void* node, float* x, float* y);

// boost::signals2 connect pieces
void sub_1400ae960(void* src_fn, void* dst_fn);
void sub_1400ae450(void* src_fn, void* dst_fn);
void sub_1400ae600(void* src_fn, void* dst_fn);
void sub_1400afbf0(void* src_fn, void* dst_fn);
void sub_14008edc0(void* out_conn, void* signal, void* slot);
void sub_14008c840(void* out_conn, void* signal, void* slot);
void sub_14008e170(void* out_conn, void* signal, void* slot);
void sub_140095810(void* out_conn, void* signal, void* slot);
void sub_1400923b0(void* out_conn, void* signal, void* slot);
void sub_140006e40(void* conn);                                             // connection::disconnect
void sub_140001cf0(void* conn, void* src);                                  // connection assign
void sub_140001ae0(void* pn);                                               // sp_counted_base::weak_release
void sub_14000f860(void* slot);
void sub_14000eef0(void* slot);
void sub_14000f010(void* slot);
void sub_140017250(void* slot);
void sub_140010640(void* slot);
void sub_140078310(void* slot);

void sub_1403cfec0();
void sub_1403cffd0();
}

namespace gt::testharness {

namespace {

inline const char* Lit(std::uint64_t va) { return GB_GP(const char, va); }

template <class T>
inline T& F(const void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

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

// shared_ptr copy of App+0xe4a8 (pointer) / +0xe4b0 (control block).
struct SharedRef {
    void* ptr;
    void* ctrl;
    explicit SharedRef(char* app) {
        ptr = F<void*>(app, 0xe4a8);
        sub_140077e00(&ctrl, app + 0xe4b0);
    }
    ~SharedRef() {
        if (ctrl != nullptr) sub_1400057b0(ctrl);
    }
    SharedRef(const SharedRef&) = delete;
    SharedRef& operator=(const SharedRef&) = delete;
};

// 16-byte {ptr, ctrl} returned by sub_1406e7140.
struct SharedOut {
    void* ptr;
    void* ctrl;
    ~SharedOut() {
        if (ctrl != nullptr) sub_1400057b0(ctrl);
    }
};

// UI node record (0x198 bytes): constructed by 0x1403d14a0, destroyed by
// 0x1403d7940(+0x38) and the string at +0x18.
struct NodeRec {
    alignas(16) unsigned char b[0x1a0];
    NodeRec() { sub_1403d14a0(b); }
    ~NodeRec() {
        sub_1403d7940(b + 0x38);
        sub_140acf650(reinterpret_cast<RawString*>(b + 0x18));
    }
    NodeRec(const NodeRec&) = delete;
    NodeRec& operator=(const NodeRec&) = delete;
    std::uint64_t head() const { return F<std::uint64_t>(b, 0); }
};

// std::vector<UI node record> filled by sub_140678810.
struct NodeVec {
    char* v[3] = {nullptr, nullptr, nullptr};
    ~NodeVec() { sub_1403d7cd0(v); }
};

// UI fixture snapshot (0x60 bytes, strings at +0x8 and +0x28).
struct Snapshot {
    alignas(16) unsigned char b[0x60];
    ~Snapshot() {
        sub_140acf650(reinterpret_cast<RawString*>(b + 0x28));
        sub_140acf650(reinterpret_cast<RawString*>(b + 0x8));
    }
};

// Avatar pose/line target (0xc0 bytes, strings at +0x20 and +0x40).
struct PoseTarget {
    alignas(16) unsigned char b[0xc0];
    PoseTarget() { sub_14019c630(b); }
    ~PoseTarget() {
        sub_140acf650(reinterpret_cast<RawString*>(b + 0x40));
        sub_140acf650(reinterpret_cast<RawString*>(b + 0x20));
    }
};

// boost::signals2 connect (same sequence as the geiger scenario).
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

void ConnectSlot(const void* vtable, CopyFn copy, ConnectFn connect, void* signal, void* conn, SlotDtor dtor) {
    std::uint64_t slot[8];
    std::uint64_t fn[4];
    slot[0] = 0;
    slot[1] = 0;
    slot[2] = 0;
    slot[3] = 0;
    fn[0] = reinterpret_cast<std::uint64_t>(vtable) | 1;
    fn[1] = 0;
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

// Screen position of a tile centre: ((tile * 32 + 16) - cam) * zoom.
inline void TileScreen(const char* app, std::uint32_t tx, std::uint32_t ty, float* x, float* y) {
    float fy = static_cast<float>(static_cast<std::int64_t>(ty));
    float fx = static_cast<float>(static_cast<std::int64_t>(tx));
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

// Lower bound in a std::map<unsigned, unsigned> (key +0x20, value +0x24).
inline char* MapLowerBound(char* header, char* node, std::uint32_t key) {
    char* lb = header;
    while (node != nullptr) {
        if (F<std::uint32_t>(node, 0x20) < key) {
            node = F<char*>(node, 0x18);
        } else {
            lb = node;
            node = F<char*>(node, 0x10);
        }
    }
    return lb;
}

// avatar render state (byte +0x9c) by net id: std::map<int, ...> at App+0x3d08.
inline std::uint32_t RenderState(char* app) {
    char* node = F<char*>(app, 0x3d10);
    if (node == nullptr) return 0;
    std::int32_t net = F<std::int32_t>(app, 0xedb8);
    char* header = app + 0x3d08;
    char* lb = header;
    while (node != nullptr) {
        if (net > F<std::int32_t>(node, 0x20)) {
            node = F<char*>(node, 0x18);
        } else {
            lb = node;
            node = F<char*>(node, 0x10);
        }
    }
    if (header == lb || net < F<std::int32_t>(lb, 0x20)) return 0;
    return F<std::uint8_t>(lb, 0x9c);
}

// First inventory entry (4 bytes, u16 item id) with the given id, or end.
inline char* FindInv(char* b, char* e, std::uint16_t id) {
    char* it = b;
    while (it != e && F<std::uint16_t>(it, 0) != id) it += 4;
    return it;
}

// Water tile test of the phase-0 search (tiles.at() inlined, 0xf8 stride).
inline bool WaterTile(char* app, std::uint32_t x, std::uint32_t y) {
    std::uint32_t idx = F<std::uint32_t>(app, 0xec68) * y + x;
    char* b = F<char*>(app, 0xec98);
    std::uint64_t n =
        static_cast<std::uint64_t>(static_cast<std::int64_t>(F<char*>(app, 0xeca0) - b) >> 3) * 0xef7bdef7bdef7bdfull;
    if (idx >= n) sub_140b99ad0(Lit(0x140c3dd40), static_cast<std::uint64_t>(idx), n);
    char* t = b + static_cast<std::uint64_t>(idx) * 0xf8;
    return (F<std::uint8_t>(t, 0x1b) & 4) != 0 && F<std::uint16_t>(t, 0x14) == 0;
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x1403d7ea0: live fishing scenario step.  Returns 0 while running, 1 on the
// final PASS, -1 on failure.
std::int32_t sub_1403d7ea0(char* app) {
    char* R = GB_G(char*, 0x140d04ab0);
    std::uint32_t now = F<std::uint32_t>(app, 0x1cc);

    if (F<std::uint8_t>(R, 0x39) == 0) {
        if (getenv(Lit(0x140c3ecce)) != nullptr) {  // "GT_LUA_FISHING_VERIFY"
            char* v = getenv(Lit(0x140c3ecce));
            DStr s;
            sub_140075c40(&s.s, v, nullptr);
            F<std::uint8_t>(R, 0xe8) = sub_140076850(&s.s, Lit(0x140c3ece4));  // "1"
        } else {
            F<std::uint8_t>(R, 0xe8) = 0;
        }
        if (getenv(Lit(0x140c3ece6)) != nullptr) {  // "GT_FISHING_REEL"
            char* v = getenv(Lit(0x140c3ece6));
            DStr s;
            sub_140075c40(&s.s, v, nullptr);
            F<std::uint8_t>(R, 0x3a) = sub_140076850(&s.s, Lit(0x140c3ecf6)) ^ 1;  // "bait"
        } else {
            F<std::uint8_t>(R, 0x3a) = 1;
        }
        // App+0xdc30 std::function = live console collector (manager
        // 0x1403cfec0, invoker 0x1403cffd0); the old functor is destroyed.
        std::uint64_t old[4];
        old[0] = F<std::uint64_t>(app, 0xdc30);
        old[1] = F<std::uint64_t>(app, 0xdc38);
        F<std::uint64_t>(app, 0xdc30) = 0;
        F<std::uint64_t>(app, 0xdc38) = 0;
        old[2] = F<std::uint64_t>(app, 0xdc40);
        old[3] = F<std::uint64_t>(app, 0xdc48);
        F<std::uint64_t>(app, 0xdc40) = reinterpret_cast<std::uint64_t>(&sub_1403cfec0);
        F<std::uint64_t>(app, 0xdc48) = reinterpret_cast<std::uint64_t>(&sub_1403cffd0);
        if (old[2] != 0) reinterpret_cast<void (*)(void*, void*, int)>(old[2])(old, old, 3);

        // First slot: boost::function built directly in the slot storage
        // (vtable 0x140c402a0, functor bytes copied from an uninitialised
        // stack temporary in the original).
        {
            std::uint64_t slot[8];
            slot[0] = 0;
            slot[1] = 0;
            slot[2] = 0;
            slot[3] = reinterpret_cast<std::uint64_t>(GB_GP(void, 0x140c402a0)) | 1;
            slot[4] = 0;
            slot[5] = 0;
            slot[6] = 0;
            SlotGuard sg{slot, sub_140010640};
            std::uint64_t c[2];
            sub_1400923b0(c, F<void*>(app, 0xe008), slot);
            sub_140006e40(R + 0x98);
            sub_140001cf0(R + 0x98, c);
            if (c[1] != 0) sub_140001ae0(reinterpret_cast<void*>(c[1]));
        }
        ConnectSlot(GB_GP(void, 0x140c402b0), sub_1400afbf0, sub_140095810, F<void*>(app, 0xdd60), R + 0xa8,
                    sub_140017250);
        ConnectSlot(GB_GP(void, 0x140c402c0), sub_1400ae600, sub_14008e170, F<void*>(app, 0xdc18), R + 0xb8,
                    sub_14000f010);
        ConnectSlot(GB_GP(void, 0x140c402d0), sub_1400ae960, sub_14008edc0, F<void*>(app, 0xde88), R + 0xc8,
                    sub_14000f860);
        ConnectSlot(GB_GP(void, 0x140c402e0), sub_1400ae450, sub_14008c840, F<void*>(app, 0xdd30), R + 0xd8,
                    sub_14000eef0);
        F<std::uint8_t>(R, 0x39) = 1;
    }

    std::uint32_t limit = F<std::uint8_t>(R, 0xe8) == 0 ? 120000u : 175000u;
    if (limit < now) {
        ::sub_1405c0d60(Lit(0x140c3ed00), F<std::uint32_t>(R, 8), F<std::uint32_t>(R, 0xc));
        char* b = F<char*>(R, 0x50);
        char* e = F<char*>(R, 0x58);
        while (e != b) {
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
        if (now - F<std::uint32_t>(R, 0) <= 0x1770) return 0;
        F<std::uint32_t>(R, 0) = now;
        float xy[2];
        ::sub_140186a10(xy, app + 0x11020);
        ::sub_140186aa0(app + 0x11020);
        std::uint32_t t = ::sub_1405bf190();
        void* input = GB_G(void*, 0x140d04a50);
        ::sub_1405d2c10(input, xy[0], xy[1], t);
        t = ::sub_1405bf190();
        ::sub_1405d2f40(input, xy[0], xy[1], t);
        ::sub_140305160(Lit(0x140c3ed38));  // "LIVE join selector default world (Enter World press)"
        state = F<std::int32_t>(app, 0xe08);
    }
    if (state != 6) return 0;
    if (F<std::uint8_t>(app, 0xedbc) == 0) return 0;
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
    F<std::int32_t>(R, 0x4c) = net_id;

    // "sound|<App+0x3c80>|t=<n>" live record when the sound counter changed.
    std::uint32_t snd = F<std::uint32_t>(app, 0x3c6c);
    if (GB_G(std::uint32_t, 0x140def178) != snd) {
        GB_G(std::uint32_t, 0x140def178) = snd;
        std::uint32_t paused = static_cast<std::uint8_t>(F<std::uint8_t>(::sub_140008d50(), 0x1e4) ^ 1);
        DStr s_600;
        sub_140001770(&s_600.s, ::sub_1405ccfa0(paused));
        DStr s_940;
        sub_140085a30(&s_940.s, Lit(0x140c3df4b), reinterpret_cast<RawString*>(app + 0x3c80));  // "sound|"
        DStr s_7a0;
        sub_140ad27c0(&s_7a0.s, sub_140ad0ee0(&s_940.s, Lit(0x140c3df3f)));  // "|t="
        DStr s_460;
        sub_140077ea0(&s_460.s, &s_7a0.s, &s_600.s);
        RawString* e = F<RawString*>(R, 0x58);
        if (e == F<RawString*>(R, 0x60)) {
            sub_14008a470(R + 0x50, &s_460.s);
        } else {
            e->p = e->buf;
            const char* src = s_460.s.p;
            std::uint64_t n = s_460.s.n;
            std::uint64_t len = n;
            if (n > 15) {
                char* p = sub_140ad2550(e, &len, 0);
                e->p = p;
                e->cap = len;
                if (len == 0) {
                    p[0] = src[0];
                } else {
                    std::memcpy(p, src, len + 1);
                }
            } else if (n == 0) {
                e->buf[0] = src[0];
            } else {
                std::memcpy(e->buf, src, n + 1);
            }
            e->n = len;
            F<RawString*>(R, 0x58) = F<RawString*>(R, 0x58) + 1;
        }
        ::sub_140305160(Lit(0x140c3dda8), s_460.s.p);  // "LIVE rx %s"
        Flush();
    }

    char* world = app + 0xec30;
    if (now - GB_G(std::uint32_t, 0x140def174) > 0xbb7) {
        std::uint32_t splash = F<std::uint32_t>(R, 0x48);
        std::uint32_t stops = F<std::uint32_t>(R, 0x44);
        GB_G(std::uint32_t, 0x140def174) = now;
        std::uint32_t starts = F<std::uint32_t>(R, 0x40);
        std::uint32_t inv_open = 0;
        if (F<std::uint64_t>(app, 0xc298) != 0) inv_open = static_cast<std::uint8_t>(F<std::uint8_t>(app, 0xc360) ^ 1);
        ::sub_140305160(Lit(0x140c3ed70), now, F<std::uint32_t>(R, 8), F<std::uint32_t>(R, 0xc),
                        F<std::uint32_t>(R, 0x14), F<std::uint32_t>(app, 0xebe8), F<std::uint32_t>(app, 0xc350),
                        inv_open, starts, stops, splash);
        Flush();
    }
    if (F<std::uint8_t>(R, 0x38) == 0) {
        F<std::uint8_t>(R, 0x38) = 1;
        F<std::uint32_t>(R, 4) = now;
        F<std::uint32_t>(R, 0x104) = SDL_GetTicks();
    }

    void* ctx_fail[3] = {app, world, player};
    struct {
        char* app;
        std::uint32_t* now;
    } ctx_sel = {app, &now};
    const float px = F<float>(player, 0x28);
    const float pw = F<float>(player, 0x30);
    const float py = F<float>(player, 0x2c);
    const float ph = F<float>(player, 0x34);
    char* inv = app + 0xeba8;

    switch (F<std::uint32_t>(R, 8)) {
    case 0: {
        if (now - F<std::uint32_t>(R, 4) <= 0x5db) return 0;
        std::int32_t bait = ::sub_1403c7980();
        if (::sub_140744440(inv, 18) == 0 || ::sub_140744440(inv, 32) == 0 || ::sub_140744440(inv, 2912) == 0 ||
            ::sub_140744440(inv, bait) == 0) {
            if (now - F<std::uint32_t>(R, 4) <= 0x1f3f) return 0;
            ::sub_1403d0410(ctx_fail, Lit(0x140c3edd0));  // "seeded tool/rod/bait missing from the actual inventory"
            return -1;
        }
        if (F<std::uint8_t>(R, 0xe8) == 0) {
            if (F<std::uint8_t>(player, 0x2c9) == 0) return 0;
        } else {
            std::uint32_t stage = F<std::uint32_t>(R, 0xc);
            if (stage == 0) {
                if (SDL_GetTicks() - F<std::uint32_t>(R, 0x104) <= 0x5db) return 0;
                if (F<std::uint8_t>(player, 0x2c9) == 0) return 0;
                ::sub_140073d80(app);
                F<std::uint8_t>(R, 0xee) = 1;
                F<std::uint32_t>(R, 0xc) = 1;
                F<std::uint32_t>(R, 0x10) = now;
                ::sub_140305160(Lit(0x140c3ee08));  // "Native Lua fishing settle: normal jump after entry grace"
                return 0;
            }
            if (stage == 1) {
                std::uint8_t air = F<std::uint8_t>(R, 0xef);
                if (air == 0) air = F<std::uint8_t>(player, 0x2c9) ^ 1;
                F<std::uint8_t>(R, 0xef) = air;
                if (now - F<std::uint32_t>(R, 0x10) <= 0x77) return 0;
                ::sub_14006c8d0(app);
                F<std::uint8_t>(R, 0xee) = 0;
                F<std::uint32_t>(R, 0xc) = 2;
                F<std::uint32_t>(R, 0x10) = now;
                return 0;
            }
            if (stage == 2) {
                std::uint32_t dt = now - F<std::uint32_t>(R, 0x10);
                if (F<std::uint8_t>(R, 0xef) != 0) {
                    if (dt <= 0x1f40) {
                        if (F<std::uint8_t>(player, 0x2c9) == 0) return 0;
                        if (0.0f != F<float>(player, 0xd0)) return 0;
                        if (0.0f != F<float>(player, 0xd4)) return 0;
                        F<std::uint32_t>(R, 0x10) = now;
                        std::uint32_t t = SDL_GetTicks();
                        F<std::uint32_t>(R, 0xc) = 3;
                        F<std::uint32_t>(R, 0x108) = t;
                        return 0;
                    }
                } else {
                    F<std::uint8_t>(R, 0xef) = F<std::uint8_t>(player, 0x2c9) ^ 1;
                    if (dt <= 0x1f40) return 0;
                }
                ::sub_1403d0410(ctx_fail, Lit(0x140c3ee48));  // "normal settlement jump did not leave the ground and land"
                return -1;
            }
            if (F<std::uint8_t>(player, 0x2c9) == 0 || 0.0f != F<float>(player, 0xd0) ||
                0.0f != F<float>(player, 0xd4)) {
                ::sub_1403d0410(ctx_fail, Lit(0x140c3ee88));  // "settlement landing did not remain stationary"
                return -1;
            }
            if (now - F<std::uint32_t>(R, 0x10) <= 0x5db) return 0;
            if (SDL_GetTicks() - F<std::uint32_t>(R, 0x108) <= 0x5db) return 0;
            ::sub_140305160(Lit(0x140c3eeb8));
        }
        // LIVE_READY and the water target beside the avatar's feet row.
        float hx = pw * 0.5f;
        float fy = py + ph;
        fy = fy - 1.0f;
        hx = hx + px;
        fy = fy * 0.03125f;
        hx = hx * 0.03125f;
        std::int64_t feet = static_cast<std::int64_t>(fy);
        std::int64_t ax = static_cast<std::int64_t>(hx);
        float tx = F<float>(player, 0x28) * 0.03125f;
        float ty = 0.03125f * F<float>(player, 0x2c);
        std::int64_t atx = static_cast<std::int64_t>(tx);
        std::int64_t aty = static_cast<std::int64_t>(ty);
        ::sub_140305160(Lit(0x140c3ef20), F<const char*>(app, 0xec78), F<std::int32_t>(app, 0xedb8),
                        static_cast<std::uint32_t>(atx), static_cast<std::uint32_t>(aty),
                        static_cast<std::uint32_t>(ax), static_cast<std::uint32_t>(feet));
        Flush();
        std::int32_t wx = static_cast<std::int32_t>(ax) + 1;
        std::uint32_t wy = static_cast<std::uint32_t>(feet) + 1;
        bool ok = false;
        if (wx < 0) {
            ::sub_1403d0410(ctx_fail, Lit(0x140c3ef90));  // "no water tile at the feet row +1 ..."
            return -1;
        }
        std::uint32_t width = F<std::uint32_t>(app, 0xec68);
        if (static_cast<std::uint32_t>(wx) < width && WaterTile(app, static_cast<std::uint32_t>(wx), wy)) ok = true;
        if (!ok) {
            wx = static_cast<std::int32_t>(ax) - 1;
            if (wx < 0 || static_cast<std::uint32_t>(wx) >= width ||
                !WaterTile(app, static_cast<std::uint32_t>(wx), wy)) {
                ::sub_1403d0410(ctx_fail, Lit(0x140c3ef90));
                return -1;
            }
        }
        F<std::int32_t>(R, 0x1c) = wx;
        F<std::uint32_t>(R, 0x20) = wy;
        char* t = ::sub_1403cff20(world, static_cast<std::uint32_t>(wx), wy);
        ::sub_140305160(Lit(0x140c3ef60), wx, wy, static_cast<std::uint32_t>(F<std::uint16_t>(t, 0x1a)),
                        static_cast<std::uint32_t>(F<std::uint16_t>(t, 0x14)));
        F<std::uint32_t>(R, 8) = 1;
        F<std::uint32_t>(R, 0xc) = 0;
        return 0;
    }
    case 1: {
        std::uint32_t stage = F<std::uint32_t>(R, 0xc);
        if (stage == 0) {
            ::sub_1402ce470(app + 0xc038);
            F<std::uint32_t>(R, 0xc) = 1;
            F<std::uint32_t>(R, 0x10) = now;
            return 0;
        }
        if (stage == 1) {
            if (now - F<std::uint32_t>(R, 0x10) <= 0x2bb) return 0;
            char* ui = app + 0xc038;
            float top = ::sub_1402cdf50(ui);
            float margin = GB_G(float, 0x140c402f4) * F<float>(app, 0xc31c);
            float limit_y = static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0)) - margin;
            float xy[2];
            if (top > limit_y) {
                ::sub_1402ce160(xy, ui);
                float x = xy[0];
                float y = xy[1];
                ::sub_140061ac0(app, x, y);
                ::sub_1400ed0b0(app, x, y);
                F<std::uint32_t>(R, 0x10) = now;
                return 0;
            }
            char* e = F<char*>(app, 0xebb8);
            char* b = F<char*>(app, 0xebb0);
            char* it = FindInv(b, e, 2912);
            if (it == e) {
                ::sub_1403d0410(ctx_fail, Lit(0x140c3efe0));  // "rod not among inventory entries"
                return -1;
            }
            ::sub_1402cdf80(xy, ui, static_cast<std::uint64_t>(static_cast<std::int64_t>(it - b) >> 2));
            float x = xy[0];
            float y = xy[1];
            ::sub_140061ac0(app, x, y);
            ::sub_1400ed0b0(app, x, y);
            F<std::uint32_t>(R, 0xc) = 2;
            F<std::uint32_t>(R, 0x10) = now;
            return 0;
        }
        if (stage == 2) {
            if (now - F<std::uint32_t>(R, 0x10) <= 0x18f) return 0;
            if (F<std::int32_t>(app, 0xc350) != 2912) {
                std::uint32_t tries = F<std::uint32_t>(R, 0x18) + 1;
                F<std::uint32_t>(R, 0x18) = tries;
                if (tries <= 4) {
                    F<std::uint32_t>(R, 0xc) = 1;
                    F<std::uint32_t>(R, 0x10) = now;
                    return 0;
                }
                ::sub_1403d0410(ctx_fail, Lit(0x140c3f000));  // "first release did not select the rod"
                return -1;
            }
            char* b = F<char*>(app, 0xebb0);
            char* e = F<char*>(app, 0xebb8);
            char* it = FindInv(b, e, 2912);
            if ((F<std::uint8_t>(it, 3) & 1) != 0) {
                ::sub_1403d0410(ctx_fail, Lit(0x140c3f028));  // "first tap already equipped the rod"
                return -1;
            }
            float xy[2];
            ::sub_1402cdf80(xy, app + 0xc038, static_cast<std::uint64_t>(static_cast<std::int64_t>(it - b) >> 2));
            float x = xy[0];
            float y = xy[1];
            ::sub_140061ac0(app, x, y);
            ::sub_1400ed0b0(app, x, y);
            F<std::uint32_t>(R, 0xc) = 3;
            F<std::uint32_t>(R, 0x10) = now;
            return 0;
        }
        if (stage == 3) {
            char* e = F<char*>(app, 0xebb8);
            char* it = FindInv(F<char*>(app, 0xebb0), e, 2912);
            if (it != e) {
                std::uint8_t flags = F<std::uint8_t>(it, 3);
                if ((flags & 1) != 0) {
                    ::sub_140305160(Lit(0x140c3f050), static_cast<std::uint32_t>(flags));  // "LIVE rod worn ..."
                    ::sub_1402ce540(app + 0xc038);
                    F<std::uint32_t>(R, 0x14) = 0;
                    F<std::uint32_t>(R, 0x18) = 0;
                    F<std::uint32_t>(R, 0xc) = 4;
                    F<std::uint32_t>(R, 0x10) = now;
                    return 0;
                }
            }
            if (now - F<std::uint32_t>(R, 0x10) <= 0x1388) return 0;
            ::sub_1403d0410(ctx_fail, Lit(0x140c3f078));  // "server did not equip the rod after the second release"
            return -1;
        }
        if (now - F<std::uint32_t>(R, 0x10) > 0x31f) {
            F<std::uint32_t>(R, 8) = 2;
            F<std::uint32_t>(R, 0xc) = 0;
        }
        return 0;
    }
    case 2: {
        if (F<std::uint32_t>(R, 0xc) == 0) {
            std::int32_t r = ::sub_1403d0640(&ctx_sel, ::sub_1403c7980());
            if (r == -1) {
                ::sub_1403d0410(ctx_fail, Lit(0x140c3f0ae));  // "bait selection"
                return r;
            }
            if (r != 1) return 0;
            F<std::uint32_t>(R, 0xc) = 1;
            F<std::uint32_t>(R, 0x10) = now;
            return 0;
        }
        if (now - F<std::uint32_t>(R, 0x10) <= 0x5db) return 0;
        F<std::int32_t>(R, 0x3c) = ::sub_140744440(inv, ::sub_1403c7980());
        // Snapshot the inventory counts into the map at R+0x68.
        ::sub_1403633e0(F<void*>(R, 0x78));
        char* b = F<char*>(app, 0xebb0);
        char* e = F<char*>(app, 0xebb8);
        F<char*>(R, 0x88) = R + 0x70;
        F<std::uint64_t>(R, 0x90) = 0;
        F<char*>(R, 0x78) = nullptr;
        F<char*>(R, 0x80) = R + 0x70;
        for (char* it = b; it != e; it += 4) {
            std::uint32_t key = F<std::uint16_t>(it, 0);
            std::uint8_t cnt = F<std::uint8_t>(it, 2);
            char* lb = MapLowerBound(R + 0x70, F<char*>(R, 0x78), key);
            if (lb == R + 0x70 || key < F<std::uint32_t>(lb, 0x20)) {
                std::uint32_t* kp = &key;
                lb = static_cast<char*>(::sub_1403d3d10(R + 0x68, lb, &kp));
            }
            F<std::uint32_t>(lb, 0x24) = cnt;
        }
        if (F<std::uint8_t>(R, 0xe8) != 0) {
            F<float>(R, 0x118) = F<float>(player, 0x28);
            float y = F<float>(player, 0x2c);
            F<float>(R, 0x11c) = y;
            ::sub_140305160(Lit(0x140c3f0c0), static_cast<double>(F<float>(player, 0x28)), static_cast<double>(y),
                            static_cast<double>(F<float>(player, 0xd0)), static_cast<double>(F<float>(player, 0xd4)),
                            static_cast<std::uint32_t>(F<std::uint8_t>(player, 0x2c9)));
        }
        F<std::uint32_t>(R, 0x24) = F<std::uint32_t>(app, 0xe030);
        float x, y;
        TileScreen(app, F<std::uint32_t>(R, 0x1c), F<std::uint32_t>(R, 0x20), &x, &y);
        ::sub_140061ac0(app, x, y);
        ::sub_1400ed0b0(app, x, y);
        F<std::uint32_t>(R, 0x2c) = now;
        ::sub_140305160(Lit(0x140c3f118), F<std::uint32_t>(R, 0x1c), F<std::uint32_t>(R, 0x20),
                        F<std::int32_t>(R, 0x3c), F<std::uint32_t>(R, 0x24), now);
        Flush();
        F<std::uint32_t>(R, 8) = 3;
        F<std::uint32_t>(R, 0xc) = 0;
        F<std::uint32_t>(R, 0x14) = 0;
        F<std::uint32_t>(R, 0x18) = 0;
        return 0;
    }
    case 3: {
        if (F<std::uint8_t>(R, 0xe8) == 0) {
            std::uint32_t starts = F<std::uint32_t>(R, 0x40);
            std::uint32_t dt = now - F<std::uint32_t>(R, 0x2c);
            if (starts == 0) {
                if (dt <= 0x1770) return 0;
                std::int32_t c = ::sub_140744440(inv, ::sub_1403c7980());
                ::sub_140305160(Lit(0x140c3f298), F<std::uint32_t>(app, 0xe030) - F<std::uint32_t>(R, 0x24), c);
                ::sub_1403d0410(ctx_fail, Lit(0x140c3f2e0));  // "no fishing start event after the bait tap"
                return -1;
            }
            if (dt <= 0x12b) return 0;
            const char* pose = F<std::uint8_t>(player, 0x2ca) == 0x11 ? Lit(0x140c3eca7) : Lit(0x140c3ecae);
            std::int32_t c = ::sub_140744440(inv, ::sub_1403c7980());
            std::int32_t base = F<std::int32_t>(R, 0x3c);
            std::uint32_t pose_id = F<std::uint8_t>(player, 0x2ca);
            ::sub_140305160(Lit(0x140c3f310), RenderState(app), pose_id, base, c, pose);
            if (F<std::uint8_t>(player, 0x2ca) != 0x11) {
                ::sub_1403d0410(ctx_fail, Lit(0x140c3f350));  // "local avatar did not enter the Fishing pose (17) ..."
                return -1;
            }
            std::int32_t c2 = ::sub_140744440(inv, ::sub_1403c7980());
            if (F<std::int32_t>(R, 0x3c) - 1 != c2) {
                ::sub_1403d0410(ctx_fail, Lit(0x140c3f398));  // "bait was not consumed by the cast"
                return -1;
            }
            F<std::uint32_t>(R, 8) = 4;
            F<std::uint32_t>(R, 0xc) = 0;
            F<std::uint32_t>(R, 0x14) = 0;
            return 0;
        }
        if (F<std::uint64_t>(R, 0x40) != 0) {
            ::sub_1403d0410(ctx_fail, Lit(0x140c3f158));  // "custom Lua cast entered the legacy fishing packet path"
            return -1;
        }
        // Wait for the accepted server-delivered Lua fishing UI.
        SharedRef sp(app);
        void* lua = sp.ptr;
        const char* pkg = Lit(0x140c3f18f);  // "example.stardew_fishing"
        if (lua != nullptr) {
            bool active;
            {
                DStr s;
                sub_140075c40(&s.s, pkg, nullptr);
                active = ::sub_140678e00(lua, &s.s) == 8 && ::sub_140675990(lua);
            }
            if (active) {
                bool label = false;
                {
                    NodeVec v;
                    {
                        DStr s;
                        sub_140075c40(&s.s, Lit(0x140c3f1a7), nullptr);  // "hud.overlay"
                        ::sub_140678810(v.v, lua, &s.s);
                    }
                    for (char* n = v.v[0]; n != v.v[1]; n += 0x198) {
                        if (sub_140076850(reinterpret_cast<RawString*>(n + 0x18), pkg) &&
                            F<std::uint64_t>(n, 0x10) != 0 &&
                            sub_140076850(reinterpret_cast<RawString*>(n + 0x38), Lit(0x140c3f1b3))) {  // "label"
                            label |= sub_140076850(reinterpret_cast<RawString*>(n + 0x78), Lit(0x140c3f1b9));  // "Fishing"
                        }
                    }
                }
                if (label) {
                    std::int32_t c = ::sub_140744440(inv, ::sub_1403c7980());
                    if (F<std::int32_t>(R, 0x3c) == c) {
                        F<std::uint32_t>(R, 8) = 0x28;
                        F<std::uint32_t>(R, 0xc) = 0;
                        F<std::uint32_t>(R, 0xf8) = F<std::uint32_t>(app, 0xe030);
                        return 0;
                    }
                    ::sub_1403d0410(ctx_fail, Lit(0x140c3f260));  // "Lua provider consumed bait before atomic completion"
                    return -1;
                }
            }
        }
        if (now - F<std::uint32_t>(R, 0x100) > 0x1f3) {
            F<std::uint32_t>(R, 0x100) = now;
            ::sub_140305160(Lit(0x140c3f1c8), static_cast<double>(F<float>(player, 0x28)),
                            static_cast<double>(F<float>(player, 0x2c)), static_cast<double>(F<float>(player, 0xd0)),
                            static_cast<double>(F<float>(player, 0xd4)),
                            static_cast<std::uint32_t>(F<std::uint8_t>(player, 0x2c9)));
            Flush();
        }
        if (now - F<std::uint32_t>(R, 0x2c) <= 0x1f40) return 0;
        ::sub_1403d0410(ctx_fail, Lit(0x140c3f220));  // "no accepted server-delivered fishing UI after actual water cast"
        return -1;
    }
    case 4: {
        if (F<std::uint32_t>(R, 0x48) != 0) {
            F<std::uint32_t>(R, 8) = 5;
            F<std::uint32_t>(R, 0xc) = 0;
            F<std::uint32_t>(R, 0x30) = now;
            return 0;
        }
        if (F<std::uint8_t>(R, 0x3a) != 0 && F<std::uint32_t>(R, 0xc) == 0) {
            std::int32_t r = ::sub_1403d0640(&ctx_sel, 18);
            if (r == -1) {
                ::sub_1403d0410(ctx_fail, Lit(0x140c3fa6e));  // "fist selection"
                return r;
            }
            if (r != 1) return 0;
            F<std::uint32_t>(R, 0xc) = 1;
            ::sub_140305160(Lit(0x140c3fa80));  // "LIVE Fist selected, waiting for the bite splash"
            Flush();
            return 0;
        }
        if (now - F<std::uint32_t>(R, 0x2c) <= 0xea60) return 0;
        ::sub_1403d0410(ctx_fail, Lit(0x140c3fab0));  // "no bite splash effect within 60 s after the cast"
        return -1;
    }
    case 5: {
        char* R2 = GB_G(char*, 0x140d04ab0);
        F<std::uint32_t>(R2, 0x28) = F<std::uint32_t>(app, 0xe030);
        float x, y;
        TileScreen(app, F<std::uint32_t>(R2, 0x1c), F<std::uint32_t>(R2, 0x20), &x, &y);
        ::sub_140061ac0(app, x, y);
        std::uint32_t ty = F<std::uint32_t>(R2, 0x20);
        std::uint32_t tx = F<std::uint32_t>(R2, 0x1c);
        std::uint32_t since = now - F<std::uint32_t>(R2, 0x30);
        const char* how = F<std::uint8_t>(R2, 0x3a) != 0 ? Lit(0x140c3ecba) : Lit(0x140c3ecc5);  // fist punch / bait tap
        F<std::uint32_t>(R2, 0x34) = now;
        ::sub_140305160(Lit(0x140c3fae8), how, tx, ty, since, now);
        Flush();
        F<std::uint32_t>(R2, 8) = 6;
        F<std::uint32_t>(R2, 0xc) = 0;
        return 0;
    }
    case 6: {
        if (now - F<std::uint32_t>(R, 0x34) <= 0x78) return 0;
        const float off = GB_G(float, 0x140c402f0);  // -100.0f
        ::sub_1400ed0b0(app, off, off);
        std::uint32_t stops = F<std::uint32_t>(R, 0x44);
        std::uint32_t dt = now - F<std::uint32_t>(R, 0x34);
        if (stops == 0) {
            if (dt <= 0x1770) return 0;
            ::sub_140305160(Lit(0x140c3fb30), F<std::uint32_t>(app, 0xe030) - F<std::uint32_t>(R, 0x28));
            ::sub_1403d0410(ctx_fail, Lit(0x140c3fb50));  // "no fishing stop event after the reel"
            return -1;
        }
        if (dt <= 0x5db) return 0;
        bool caught;
        {
            DStr s;
            sub_140075c40(&s.s, Lit(0x140c3fb75), nullptr);  // "You caught"
            caught = ::sub_1403c7a00(&s.s);
        }
        std::int32_t gained = 0;
        char* b = F<char*>(app, 0xebb0);
        char* e = F<char*>(app, 0xebb8);
        for (char* it = b; it != e; it += 4) {
            std::uint32_t key = F<std::uint16_t>(it, 0);
            std::int32_t before = 0;
            char* root = F<char*>(R, 0x78);
            if (root != nullptr) {
                char* lb = MapLowerBound(R + 0x70, root, key);
                if (lb != R + 0x70 && key >= F<std::uint32_t>(lb, 0x20)) {
                    // operator[]
                    char* lb2 = MapLowerBound(R + 0x70, root, key);
                    if (lb2 == R + 0x70 || key < F<std::uint32_t>(lb2, 0x20)) {
                        std::uint32_t* kp = &key;
                        lb2 = static_cast<char*>(::sub_1403d3d10(R + 0x68, lb2, &kp));
                        key = F<std::uint16_t>(it, 0);
                    }
                    before = F<std::int32_t>(lb2, 0x24);
                }
            }
            if (static_cast<std::uint32_t>(::sub_1403c7980()) != key) {
                std::int32_t cnt = F<std::uint8_t>(it, 2);
                if (cnt > before) gained = cnt - before + gained;
            }
        }
        bool tele;
        {
            DStr s;
            sub_140075c40(&s.s, Lit(0x140c3fb80), nullptr);  // "/teleport.wav|t="
            tele = ::sub_1403c7a00(&s.s);
        }
        bool splash;
        {
            DStr s;
            sub_140075c40(&s.s, Lit(0x140c3fb91), nullptr);  // "/splash.wav|t="
            splash = ::sub_1403c7a00(&s.s);
        }
        std::int32_t c = ::sub_140744440(inv, ::sub_1403c7980());
        std::uint32_t pose = F<std::uint8_t>(player, 0x2ca);
        std::uint32_t render = RenderState(app);
        ::sub_140305160(Lit(0x140c3fba0), static_cast<std::uint32_t>(caught), gained, static_cast<std::uint32_t>(splash),
                        static_cast<std::uint32_t>(tele), render, pose, c);
        if (!caught) {
            ::sub_1403d0410(ctx_fail, Lit(0x140c3fc10));  // "the catch text ('You caught ...') was not received"
            return -1;
        }
        if (gained <= 0) {
            ::sub_1403d0410(ctx_fail, Lit(0x140c3fc48));  // "no fish/item gained in the inventory"
            return -1;
        }
        if (!splash) {
            ::sub_1403d0410(ctx_fail, Lit(0x140c3fc70));  // "splash.wav was not received at the bite"
            return -1;
        }
        if (!tele) {
            ::sub_1403d0410(ctx_fail, Lit(0x140c3fc98));  // "teleport.wav was not received at the catch"
            return -1;
        }
        if (F<std::uint8_t>(player, 0x2ca) == 0x11) {
            ::sub_1403d0410(ctx_fail, Lit(0x140c3fcc8));  // "avatar still in the Fishing pose after the stop event"
            return -1;
        }
        const char* how = F<std::uint8_t>(R, 0x3a) != 0 ? Lit(0x140c3ecba) : Lit(0x140c3ecc5);
        ::sub_140305160(Lit(0x140c3fd00), how, gained);
        Flush();
        return 1;
    }
    case 0x28:
        break;
    default:
        return 0;
    }

    // Phase 40: server-delivered Lua fishing UI with native held input.
    if (F<std::uint64_t>(app, 0x11370) != 0) {
        ::sub_1403d0410(ctx_fail, Lit(0x140c3f3c0));  // "native Lua presentation failed"
        return -1;
    }
    Snapshot snap;
    {
        void* ui = F<void*>(app, 0xe490);
        if (ui != nullptr) {
            ::sub_1406e6d90(snap.b, ui);
        } else {
            std::memset(snap.b, 0, sizeof(snap.b));
            F<unsigned char*>(snap.b, 0x8) = snap.b + 0x18;
            F<unsigned char*>(snap.b, 0x28) = snap.b + 0x38;
        }
    }
    struct {
        std::uint64_t q0;
        std::uint64_t q8;
        std::uint8_t b10;
    } fixture;
    fixture.q0 = F<std::uint64_t>(app, 0xe4d8);
    fixture.q8 = F<std::uint64_t>(app, 0xe4e0);
    fixture.b10 = F<std::uint8_t>(app, 0xe4e8);
    DStr fx_s1;
    sub_1400883a0(&fx_s1.s, F<const char*>(app, 0xe4f0), F<std::uint64_t>(app, 0xe4f8));
    DStr fx_s2;
    sub_1400883a0(&fx_s2.s, F<const char*>(app, 0xe510), F<std::uint64_t>(app, 0xe518));
    if (F<std::uint8_t>(&fixture.q8, 4) == 0 || fixture.b10 != 0 || F<std::uint8_t>(snap.b, 0x4a) != 0 ||
        F<std::uint8_t>(snap.b, 0x48) == 0 || F<std::uint8_t>(snap.b, 0x49) == 0 ||
        F<std::uint64_t>(snap.b, 0x10) == 0) {
        ::sub_1403d0410(ctx_fail, Lit(0x140c3f3e0));  // "fishing fixture requires an accepted pinned server-delivered Lua release"
        return -1;
    }
    if (F<std::uint64_t>(R, 0x40) != 0) {
        ::sub_1403d0410(ctx_fail, Lit(0x140c3f430));  // "custom Lua cast emitted a legacy fishing start/stop packet"
        return -1;
    }
    SharedRef sp(app);
    void* lua = sp.ptr;
    if (lua == nullptr || F<std::uint64_t>(app, 0x112f8) == 0) {
        ::sub_1403d0410(ctx_fail, Lit(0x140c3f470));  // "Lua UI owner unavailable after native cast"
        return -1;
    }
    const char* pkg = Lit(0x140c3f18f);  // "example.stardew_fishing"
    alignas(16) unsigned char cap[0x20];
    {
        DStr s;
        sub_140075c40(&s.s, pkg, nullptr);
        ::sub_14067dc70(cap, lua, &s.s);
    }
    const std::uint8_t primary = cap[1];
    if (primary != 0) {
        if (F<std::uint8_t>(R, 0xea) != 0) {
            std::uint8_t k = F<std::uint8_t>(R, 0xf0);
            if (k != 0) {
                F<std::uint8_t>(R, 0xf1) = 1;
            } else {
                if (*F<std::uint8_t*>(app, 0x9b8) != 0) F<std::uint8_t>(R, 0xf2) = 1;
                k = F<std::uint8_t>(R, 0xf1);
                if (k == 0) k = F<std::uint8_t>(R, 0xf2);
            }
            F<std::uint8_t>(R, 0xec) = k;
        }
    } else if (F<std::uint8_t>(R, 0xec) != 0 && F<std::uint8_t>(R, 0xea) == 0) {
        F<std::uint8_t>(R, 0xed) = 1;
    }
    if (F<std::uint32_t>(R, 0xf8) != F<std::uint32_t>(app, 0xe030)) {
        ::sub_1403d0410(ctx_fail, Lit(0x140c3f4a0));  // "held Lua UI press leaked into native world action"
        return -1;
    }
    if (__builtin_fabsf(F<float>(player, 0x28) - F<float>(R, 0x118)) > 0.1f ||
        __builtin_fabsf(F<float>(player, 0x2c) - F<float>(R, 0x11c)) > 0.1f || F<std::uint8_t>(player, 0x2c9) == 0) {
        ::sub_1403d0410(ctx_fail, Lit(0x140c3f4d8));  // "captured reel controls moved or jumped the native player"
        return -1;
    }

    NodeRec rec_panel_a;   // panel 0x52ce78dd
    NodeRec rec_panel_b;   // panel 0xffd45aff
    NodeRec rec_progress;  // progress
    NodeRec rec_label;     // label "Fishing" / "Caught!"
    NodeRec rec_dialog;    // dialog
    std::int32_t nodes = 0;
    bool loop_fail = false;
    {
        NodeVec v;
        {
            DStr s;
            sub_140075c40(&s.s, Lit(0x140c3f1a7), nullptr);  // "hud.overlay"
            ::sub_140678810(v.v, lua, &s.s);
        }
        char* end = v.v[1];
        for (char* n = v.v[0]; n != end; n += 0x198) {
            if (!sub_140076850(reinterpret_cast<RawString*>(n + 0x18), pkg)) continue;
            if (F<std::uint64_t>(n, 0x10) == 0) {
                ::sub_1403d0410(ctx_fail, Lit(0x140c3f518));  // "fishing presentation is not owned by a native world scope"
                loop_fail = true;
                break;
            }
            if (F<std::uint8_t>(n, 0xf8) == 0 || GB_G(double, 0x140c40490) != F<double>(n, 0x110) ||
                GB_G(double, 0x140c40498) != F<double>(n, 0x118) ||
                static_cast<double>(static_cast<std::int64_t>(F<std::uint32_t>(R, 0x1c) * 32u + 16u)) !=
                    F<double>(n, 0x100) ||
                static_cast<double>(static_cast<std::int64_t>(F<std::uint32_t>(R, 0x20) * 32u + 16u)) !=
                    F<double>(n, 0x108)) {
                ::sub_1403d0410(ctx_fail, Lit(0x140c3f558));  // "fishing card lost its compact world-tile anchor"
                loop_fail = true;
                break;
            }
            RawString* kind = reinterpret_cast<RawString*>(n + 0x38);
            bool copied = false;
            if (sub_140076850(kind, Lit(0x140c3f588))) {  // "panel"
                std::uint32_t id = F<std::uint32_t>(n, 0x158);
                if (id == 0x52ce78dd) {
                    ::sub_1403d7a90(rec_panel_a.b, n);
                    copied = true;
                } else if (id == 0xffd45aff) {
                    ::sub_1403d7a90(rec_panel_b.b, n);
                    copied = true;
                }
            }
            if (!copied) {
                if (sub_140076850(kind, Lit(0x140c3f58e))) {  // "progress"
                    ::sub_1403d7a90(rec_progress.b, n);
                } else {
                    bool label_done = false;
                    if (sub_140076850(kind, Lit(0x140c3f1b3))) {  // "label"
                        RawString* text = reinterpret_cast<RawString*>(n + 0x78);
                        if (sub_140076850(text, Lit(0x140c3f1b9)) || sub_140076850(text, Lit(0x140c3f597))) {
                            ::sub_1403d7a90(rec_label.b, n);
                            label_done = true;
                        }
                    }
                    if (!label_done && sub_140076850(reinterpret_cast<RawString*>(n + 0x98), Lit(0x140c3f59f))) {
                        ::sub_1403d7a90(rec_dialog.b, n);  // "dialog"
                    }
                }
            }
            if (sub_140076850(kind, Lit(0x140c3f5a6))) {  // "button"
                ::sub_1403d0410(ctx_fail, Lit(0x140c3f5b0));  // "reel still requires a dedicated button"
                loop_fail = true;
                break;
            }
            ++nodes;
        }
    }
    if (loop_fail) return -1;

    if (nodes == 0) {
        // Presentation retired: verify the completion.
        if (F<std::uint8_t>(R, 0xe9) == 0) {
            if (now - F<std::uint32_t>(R, 0x2c) <= 0x1f40) return 0;
            ::sub_1403d0410(ctx_fail, Lit(0x140c3f7f8));  // "server-delivered fishing presentation missing ..."
            return -1;
        }
        if (F<std::uint8_t>(R, 0xea) != 0) {
            if (F<std::uint8_t>(R, 0xf0) == 0) {
                const float off = GB_G(float, 0x140c402f0);
                ::sub_1400ed0b0(app, off, off);
            } else {
                ::sub_14006c8d0(app);
            }
            F<std::uint8_t>(R, 0xea) = 0;
        }
        if (0.0 >= F<double>(R, 0x110) || F<std::uint32_t>(R, 0xf4) <= 3 || F<std::uint8_t>(R, 0xf1) == 0 ||
            F<std::uint8_t>(R, 0xf2) == 0 || F<std::uint8_t>(R, 0xed) == 0) {
            ::sub_1403d0410(ctx_fail, Lit(0x140c3f5d8));  // "fishing UI retired without authoritative progress ..."
            return -1;
        }
        if (F<std::uint32_t>(R, 0xfc) == 0) F<std::uint32_t>(R, 0xfc) = now;
        // reward item 2 count in the cast-time snapshot (map.at(2) when present)
        std::uint32_t reward_base = 0;
        {
            char* hdr = R + 0x70;
            char* root = F<char*>(R, 0x78);
            char* lb = hdr;
            for (char* x = root; x != nullptr;) {
                if (F<std::uint32_t>(x, 0x20) > 1) {
                    lb = x;
                    x = F<char*>(x, 0x10);
                } else {
                    x = F<char*>(x, 0x18);
                }
            }
            if (lb != hdr && F<std::uint32_t>(lb, 0x20) <= 2) {
                char* at = hdr;
                for (char* x = root; x != nullptr;) {
                    if (F<std::uint32_t>(x, 0x20) > 1) {
                        at = x;
                        x = F<char*>(x, 0x10);
                    } else {
                        x = F<char*>(x, 0x18);
                    }
                }
                if (at == hdr || F<std::uint32_t>(at, 0x20) > 2) sub_140b99a80(Lit(0x140c3f633));  // "map::at"
                reward_base = F<std::uint32_t>(at, 0x24);
            }
        }
        std::int32_t c = ::sub_140744440(inv, ::sub_1403c7980());
        bool deltas = false;
        if (F<std::int32_t>(R, 0x3c) - 1 == c) {
            reward_base += 3;
            if (static_cast<std::uint32_t>(::sub_140744440(inv, 2)) == reward_base) deltas = true;
        }
        if (!deltas) {
            if (now - F<std::uint32_t>(R, 0xfc) <= 0x1f3f) return 0;
            ::sub_1403d0410(ctx_fail, Lit(0x140c3f640));  // "atomic bait/reward deltas did not reach native inventory"
            return -1;
        }
        bool retained;
        {
            DStr s;
            sub_140075c40(&s.s, pkg, nullptr);
            retained = ::sub_140678e00(lua, &s.s) != 0;
            if (!retained) retained = ::sub_140675990(lua);
        }
        if (retained) {
            ::sub_1403d0410(ctx_fail, Lit(0x140c3f680));  // "completed fishing retained UI or gameplay capture"
            return -1;
        }
        SharedOut claim{nullptr, nullptr};
        {
            void* ui = F<void*>(app, 0xe490);
            if (ui != nullptr) ::sub_1406e7140(&claim, ui);
        }
        bool claimed = false;
        if (claim.ptr != nullptr) {
            DStr s;
            sub_140075c40(&s.s, pkg, nullptr);
            char* owner = **static_cast<char***>(claim.ptr);
            if (owner != nullptr) {
                std::uint64_t n = s.s.n;
                if (n == 0) {
                    claimed = true;
                } else if (F<std::uint64_t>(owner, 0x28) == n &&
                           std::memcmp(F<const char*>(owner, 0x20), s.s.p, n) == 0) {
                    claimed = true;
                }
            }
        }
        if (claimed) {
            if (now - F<std::uint32_t>(R, 0xfc) <= 0x5db) return 0;
            ::sub_1403d0410(ctx_fail, Lit(0x140c3f6b8));  // "completion reaction did not retire its avatar claim"
            return -1;
        }
        ::sub_140305160(Lit(0x140c3f6f0), F<double>(R, 0x110), static_cast<std::uint32_t>(F<std::uint8_t>(R, 0xeb)),
                        F<std::uint32_t>(R, 0xf4), static_cast<std::uint32_t>(F<std::uint8_t>(R, 0xec)),
                        static_cast<std::uint32_t>(F<std::uint8_t>(R, 0xed)));
        ::sub_140305160(Lit(0x140c3f758));
        Flush();
        return 1;
    }

    if (nodes != 7 || rec_panel_a.head() == 0 || rec_panel_b.head() == 0 || rec_progress.head() == 0 ||
        rec_label.head() == 0 || rec_dialog.head() == 0 || !::sub_140675990(lua)) {
        ::sub_1403d0410(ctx_fail, Lit(0x140c3f848));  // "actual fishing package did not create its seven anchored nodes ..."
        return -1;
    }
    SharedOut avatar{nullptr, nullptr};
    {
        void* ui = F<void*>(app, 0xe490);
        if (ui != nullptr) ::sub_1406e7140(&avatar, ui);
    }
    PoseTarget target;
    if (avatar.ptr == nullptr || !::sub_14069cc90(avatar.ptr, target.b) ||
        !sub_140076850(reinterpret_cast<RawString*>(target.b + 0x20), pkg) ||
        !sub_140076850(reinterpret_cast<RawString*>(target.b + 0x40), Lit(0x140c3f893)) ||  // "fishing"
        F<std::uint32_t>(target.b, 0x64) != F<std::uint32_t>(R, 0x1c) ||
        F<std::uint32_t>(target.b, 0x68) != F<std::uint32_t>(R, 0x20)) {
        ::sub_1403d0410(ctx_fail, Lit(0x140c3f8a0));  // "actual reel lost its native fishing pose/line target"
        return -1;
    }
    void* layout = F<void*>(app, 0x112f8);
    float bar[2], fish[2], prog[2], card[2];
    bar[0] = 0;  // only the y outputs are cleared in the original
    bar[1] = 0.0f;
    fish[1] = 0.0f;
    card[0] = 0.0f;
    card[1] = 0.0f;
    // (x, y) outputs: bar +0xbc/+0xb8, fish +0xb4/+0xb0, progress +0xac/+0xa8, card +0xa4/+0xa0
    if (!::sub_140579270(layout, F<void*>(rec_panel_a.b, 0), &bar[0], &bar[1])) return 0;
    if (!::sub_140579270(layout, F<void*>(rec_panel_b.b, 0), &fish[0], &fish[1])) return 0;
    if (!::sub_140579270(layout, F<void*>(rec_progress.b, 0), &prog[0], &prog[1])) return 0;
    if (!::sub_140579270(layout, F<void*>(rec_dialog.b, 0), &card[0], &card[1])) return 0;
    const float card_x = card[0];
    const float card_y = card[1];
    if (56.0f > card_x || 92.0f > card_y) {
        ::sub_1403d0410(ctx_fail, Lit(0x140c3f8d8));  // "compact fishing card lies outside native viewport"
        return -1;
    }
    const float right = 56.0f + card_x;
    const float bottom = 92.0f + card_y;
    if (right > static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0)) ||
        bottom > static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0))) {
        ::sub_1403d0410(ctx_fail, Lit(0x140c3f8d8));
        return -1;
    }
    {
        // Does the card cover the local avatar?
        std::uint32_t tx = F<std::uint32_t>(R, 0x1c);
        float zoom = F<float>(app, 0x3ca0);
        float dxw = F<float>(player, 0x28) - static_cast<float>(static_cast<std::int64_t>(tx * 32u + 16u));
        float sx = static_cast<float>(static_cast<std::int64_t>(tx)) * 32.0f + 16.0f - F<float>(app, 0x3cc0);
        dxw = dxw * zoom;
        sx = sx * zoom;
        float ax = sx + dxw;
        if (right > ax) {
            float aw = F<float>(player, 0x30) * zoom;
            float left = card_x - 56.0f;
            ax = ax + aw;
            if (ax > left) {
                std::uint32_t ty = F<std::uint32_t>(R, 0x20);
                float dyw = F<float>(player, 0x2c) - static_cast<float>(static_cast<std::int64_t>(ty * 32u + 16u));
                float sy = static_cast<float>(static_cast<std::int64_t>(ty)) * 32.0f + 16.0f - F<float>(app, 0x3cc4);
                dyw = dyw * zoom;
                sy = sy * zoom;
                float ay = sy + dyw;
                if (bottom > ay) {
                    float ah = zoom * F<float>(player, 0x34);
                    float top = card_y - 92.0f;
                    ah = ah + ay;
                    if (ah > top) {
                        ::sub_1403d0410(ctx_fail, Lit(0x140c3f910));  // "fishing card covers the local avatar ..."
                        return -1;
                    }
                }
            }
        }
    }
    if (F<std::uint8_t>(R, 0xe9) == 0) {
        F<std::uint8_t>(R, 0xe9) = 1;
        ::sub_140305160(Lit(0x140c3f958));  // "Native Lua fishing UI mounted: ... PASS"
        Flush();
    }
    {
        double peak = F<double>(R, 0x110);
        double progress = F<double>(rec_progress.b, 0x148);
        F<double>(R, 0x110) = progress > peak ? progress : peak;
    }
    const bool caught = sub_140076850(reinterpret_cast<RawString*>(rec_label.b + 0x78), Lit(0x140c3f597));  // "Caught!"
    F<std::uint8_t>(R, 0xeb) |= static_cast<std::uint8_t>(caught);
    const std::uint8_t active = cap[0];
    const std::uint8_t held = F<std::uint8_t>(R, 0xea);
    const std::uint8_t release_any = static_cast<std::uint8_t>((active ^ 1) | static_cast<std::uint8_t>(caught));
    bool do_release = false;
    if (release_any != 0) {
        if (held != 0) do_release = true;
    } else {
        std::uint8_t above = bar[1] > fish[1];
        if (above != held) {
            if (!(bar[1] > fish[1])) {
                do_release = true;
            } else {
                std::uint32_t edge = F<std::uint32_t>(R, 0xf4) & 2;
                F<std::uint8_t>(R, 0xf0) = static_cast<std::uint8_t>(((edge >> 1) & 1) ^ 1);
                if (edge == 0) {
                    ::sub_140073d80(app);
                } else {
                    float y = static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0)) * 0.4f;
                    ::sub_140061ac0(app, 24.0f, y);
                }
                F<std::uint8_t>(R, 0xea) = 1;
                F<std::uint32_t>(R, 0xf4) += 1;
            }
        }
    }
    if (do_release) {
        if (F<std::uint8_t>(R, 0xf0) == 0) {
            const float off = GB_G(float, 0x140c402f0);
            ::sub_1400ed0b0(app, off, off);
        } else {
            ::sub_14006c8d0(app);
        }
        F<std::uint8_t>(R, 0xea) = 0;
        if (release_any == 0) F<std::uint32_t>(R, 0xf4) += 1;
    }
    if (now - F<std::uint32_t>(R, 0x100) > 0xbb7) {
        F<std::uint32_t>(R, 0x100) = now;
        ::sub_140305160(Lit(0x140c3f9c0), static_cast<std::uint32_t>(active),
                        static_cast<std::uint32_t>(F<std::uint8_t>(R, 0xea)), F<std::uint32_t>(R, 0xf4),
                        static_cast<std::uint32_t>(primary),
                        static_cast<std::uint32_t>(*F<std::uint8_t*>(app, 0x9b8)), F<double>(rec_progress.b, 0x148),
                        F<double>(R, 0x110), static_cast<double>(bar[1]), static_cast<double>(fish[1]));
        Flush();
    }
    if (now - F<std::uint32_t>(R, 0x2c) <= 0x15f90) return 0;
    ::sub_1403d0410(ctx_fail, Lit(0x140c3fa30));  // "authoritative minigame did not complete within ninety seconds"
    return -1;
}

}  // namespace gt::testharness

GB_HOOK(0x1403d7ea0, gt::testharness::sub_1403d7ea0)
