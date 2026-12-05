// Batch gt-0009 (work/batches.json index 8): gt-app functions at
// 0x140022be0..0x14002c470 working on the large application/game-logic
// object (state at +0xe08, game-view at +0x3b60 ...) plus offline
// self-test harness lambdas (native death / Phoenix / clothing checks).
// Translated from out/base.exe disassembly (objdump -M intel) with the
// ida-full Hex-Rays output as a hint only (it drops the variadic arguments
// of the logger calls).  Owner structs are not identified yet, so every
// field is reached through GB_FIELD with the observed offset.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);  // operator delete(void*, size_t)
void sub_140acf650(void* str);                    // std::string::_M_dispose

// original code
std::uint64_t sub_140305160(const char* fmt, ...);  // self-test logger
void sub_1402aec50(void* out_str, void* src);       // returns std::string by hidden ptr
std::uint64_t sub_140061ac0(void* game, float x, float y);
std::uint64_t sub_1405d3270(int phase, float x, float y, int finger);
void sub_1405f5300(void* obj, void* xy);
void sub_1402ade20(void* out_xy, void* p, void* a3);
void sub_14073e980(void* out_vec, void* ev);
void sub_14013ac10(void* p, void* vec);
void sub_1405f0550(void* obj);
void sub_1402ab130(void* p, void* q);
void sub_1402d2c60(void* p);
void sub_14012d0d0(void* p);
void sub_14018d0d0(void* p);
void sub_14011d390(void* p, int flag);
void sub_14028d230(void* p);
void sub_14006b9c0(void* self);
void sub_1400f3f70(void* p, int a, int b);
void sub_1400fbd40(void* p, int a);
void sub_140359370(void* p, std::uint32_t id, int a);
void sub_1401060d0(void* p, int a, int b);
std::uint8_t sub_140621c50();
std::uint32_t sub_1405c3b10();
void sub_14078a120(void* out48, std::int32_t a, std::int32_t b, std::uint32_t c, std::uint32_t d);
float sub_140153710();
[[noreturn]] void sub_140b99a80(const char* what);  // std::__throw_out_of_range
std::uint64_t sub_1405c0d60(const char* fmt, ...);  // failure log
void sub_140075c40(void* str, const char* s, void* alloc);  // std::string(const char*, const allocator&)
std::uint8_t sub_140008db0(void* p);
std::uint8_t sub_140076850(void* p, const char* s);
std::uint8_t sub_1402ad230(void* p);
void sub_1402ce100(void* out_xy, void* p);
std::uint64_t sub_1400ed0b0(void* game, float x, float y);
std::uint8_t sub_1402adcd0(void* p, void* str);
void sub_1402ae1e0(void* out_str, void* p, void* str);
void sub_140001520(void* out_str, int v);                         // std::to_string(int)
void* sub_140ad1580(void* str, std::uint64_t pos, const char* s);  // string::insert(pos, const char*)
void sub_140ad27c0(void* dst, void* src);                         // string(string&&)
void sub_14006b830(void* game, void* str);
std::uint32_t sub_14002aa40(void* cap, void* str);
std::int32_t sub_1401be3d0(void* p, std::int32_t id);
std::int32_t sub_1401be680(void* p, std::uint32_t id);
std::int32_t sub_1401be5f0(void* p, std::int32_t id);
void sub_14006c810(void* game);
void sub_140072850(void* game, std::uint32_t code);
void* sub_140aec260(void* node);  // _Rb_tree_increment
void sub_1405faaa0(void* out_xy, void* src);
void sub_1402fd4f0(void* p, float a, float b, float c);
std::uint64_t sub_140547e90(void* self);
}

namespace gt::app {

namespace {

#define F(T, base, off) GB_FIELD(T, base, off)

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

// Inlined ~std::string (normal path).
inline void DisposeInline(RawString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->cap + 1);
}

// Landing pad of a local std::vector: operator delete(begin, cap - begin).
struct VecGuard {
    char* vec;  // begin at +0, cap at +0x10
    bool armed = true;
    ~VecGuard() {
        if (!armed) return;
        char* b = F(char*, vec, 0);
        if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(F(char*, vec, 0x10) - b));
    }
};

// std::map<unsigned, unsigned>::find inlined as lower_bound(key) + check
// (rb-tree header `hdr`, root at hdr+8, node: left +0x10, right +0x18,
// key +0x20, mapped value +0x24).  Returns the node or nullptr.
inline char* MapFindU(char* hdr, std::uint32_t key) {
    char* n = F(char*, hdr, 8);
    char* y = hdr;
    while (n != nullptr) {
        if (F(std::uint32_t, n, 0x20) < key) {
            n = F(char*, n, 0x18);
        } else {
            y = n;
            n = F(char*, n, 0x10);
        }
    }
    if (y == hdr || key < F(std::uint32_t, y, 0x20)) return nullptr;
    return y;
}

// Same with a signed int key.
inline char* MapFindI(char* hdr, std::int32_t key) {
    char* n = F(char*, hdr, 8);
    char* y = hdr;
    while (n != nullptr) {
        if (F(std::int32_t, n, 0x20) < key) {
            n = F(char*, n, 0x18);
        } else {
            y = n;
            n = F(char*, n, 0x10);
        }
    }
    if (y == hdr || key < F(std::int32_t, y, 0x20)) return nullptr;
    return y;
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x14002a300: active value of a death-special item.  With *flag the game
// map at +0x3488 is asked for key 0x6a, otherwise the map at
// game_view(+0x3b60)+0xd18 for key 0x24.  Returns the mapped value or 0.
std::uint32_t DeathSpecialActive(const std::uint8_t* flag, char* game) {
    if (*flag != 0) {
        char* n = MapFindU(game + 0x3488, 0x6a);
        return n != nullptr ? F(std::uint32_t, n, 0x24) : 0;
    }
    char* view = F(char*, game, 0x3b60);
    if (view == nullptr) return 0;
    if (F(char*, view, 0xd20) == nullptr) return 0;
    char* n = MapFindU(view + 0xd18, 0x24);
    return n != nullptr ? F(std::uint32_t, n, 0x24) : 0;
}

// ---------------------------------------------------------------------------
// 0x14002a3c0: "Native clothing death FAILED" report.
std::uint64_t ReportClothingDeathFailed(const std::uint32_t* stage, char* game, char* actor,
                                        const std::uint32_t* key, const char* what) {
    std::uint32_t k = *key;
    char* n = MapFindU(game + 0x3488, k);
    std::uint32_t drawn = n != nullptr ? F(std::uint32_t, n, 0x24) : 0;
    n = MapFindU(game + 0x34b8, k);
    std::uint32_t emitted = n != nullptr ? F(std::uint32_t, n, 0x24) : 0;
    std::uint32_t killed = F(std::uint8_t, actor, 0x2f4);
    std::uint32_t state = 0;
    if (F(char*, game, 0x3d10) != nullptr) {
        n = MapFindI(game + 0x3d08, F(std::int32_t, actor, 0x20));
        if (n != nullptr) state = F(std::uint8_t, n, 0x9c);
    }
    return sub_140305160(GB_GP(const char, 0x140ba9fc0), *stage, F(std::uint32_t, game, 0xb1c), what,
                         state, killed, k, emitted, drawn);
}

// ---------------------------------------------------------------------------
// 0x14002a560: "Native Phoenix respawn FAILED" report.
std::uint64_t ReportPhoenixRespawnFailed(const std::uint32_t* stage, char* game, char* actor,
                                         const char* what) {
    std::uint32_t center = 0;
    std::uint32_t sparks = 0;
    if (F(char*, game, 0x34c0) != nullptr) {
        char* n = MapFindU(game + 0x34b8, 1);
        if (n != nullptr) center = F(std::uint32_t, n, 0x24);
        n = MapFindU(game + 0x34b8, 0x2b);
        if (n != nullptr) sparks = F(std::uint32_t, n, 0x24);
    }
    std::uint32_t state = 0;
    if (F(char*, game, 0x3d10) != nullptr) {
        char* n = MapFindI(game + 0x3d08, F(std::int32_t, actor, 0x20));
        if (n != nullptr) state = F(std::uint8_t, n, 0x9c);
    }
    return sub_140305160(GB_GP(const char, 0x140baa018), *stage, F(std::uint32_t, game, 0xb1c), what,
                         static_cast<std::uint32_t>(F(std::uint8_t, actor, 0x2f4)), state, sparks, center);
}

// ---------------------------------------------------------------------------
// 0x14002a700: "Native death special FAILED" report (lambda).  Closure:
// [0] game, [1] uint32* stage, [2]/[3] -> {bool* flag, game*}.
std::uint64_t ReportDeathSpecialFailed(void** cap, const char* what) {
    char* game = static_cast<char*>(cap[0]);
    std::uint32_t audio = 0;
    char* gv = F(char*, game, 0x3b60);
    if (gv != nullptr) audio = F(std::uint32_t, gv, 0xcd0);

    void** p3 = static_cast<void**>(cap[3]);
    char* obj3 = static_cast<char*>(p3[1]);
    char* found = nullptr;
    if (*static_cast<std::uint8_t*>(p3[0]) != 0) {
        found = MapFindU(obj3 + 0x3488, 0x6a);
    } else {
        char* v = F(char*, obj3, 0x3b60);
        if (v != nullptr && F(char*, v, 0xd20) != nullptr) found = MapFindU(v + 0xd18, 0x24);
    }
    std::uint32_t draws = found != nullptr ? F(std::uint32_t, found, 0x24) : 0;

    void** p2 = static_cast<void**>(cap[2]);
    char* obj2 = static_cast<char*>(p2[1]);
    std::uint32_t active;
    if (*static_cast<std::uint8_t*>(p2[0]) != 0) {
        std::uint64_t cnt = 0;
        for (char* e = obj2 + 0x4130; e != obj2 + 0xb130; e += 0x38) {
            if (F(std::uint32_t, e, 0) == 0x6a) ++cnt;
        }
        active = static_cast<std::uint32_t>(cnt);
    } else {
        active = 0;
        char* v = F(char*, obj2, 0x3b60);
        if (v != nullptr) {
            char** it = F(char**, v, 0x7e0);
            char** end = F(char**, v, 0x7e8);
            for (; it != end; ++it) active += (F(std::int32_t, *it, 0x140) == 0x24) ? 1u : 0u;
        }
    }
    return sub_140305160(GB_GP(const char, 0x140baa070), F(std::uint32_t, game, 0xdd0),
                         *static_cast<std::uint32_t*>(cap[1]), F(std::uint32_t, game, 0xb1c), what, active,
                         draws, audio);
}

// ---------------------------------------------------------------------------
// 0x14002a970: dummy world-lock pointer step (lambda, closure [0] = game).
std::uint64_t DummyWorldLockPointer(char** cap, const float* xy) {
    RawString s;
    sub_1402aec50(&s, *cap + 0xbb38);
    {
        StrGuard g{&s};
        sub_140305160(GB_GP(const char, 0x140baa0c0), F(std::uint32_t, *cap, 0xd1f0),
                      static_cast<double>(xy[0]), static_cast<double>(xy[1]), s.ptr);
        g.armed = false;
    }
    DisposeInline(&s);
    sub_140061ac0(*cap, xy[0], xy[1]);
    float y = xy[1];
    char* game = *cap;
    float x = xy[0];
    F(std::uint8_t, game, 0x11448) = 0;
    return sub_1405d3270(1, x, y, 0);
}

// ---------------------------------------------------------------------------
// 0x14002aa40: dialog pointer step (lambda).  Closure: [0] game,
// [1] uint32*, [2] game**.  Returns 1 when the resolved point is usable.
std::uint32_t DialogPointerStep(void** cap, void* arg) {
    char* game = static_cast<char*>(cap[0]);
    std::uint32_t v = F(std::uint32_t, game, 0xbfb4);
    void* obj = F(void*, game, 0xbd78);
    F(std::uint32_t, game, 0xd20c) = v;
    float xy[2];
    if (obj != nullptr) {
        xy[0] = 0.0f;
        xy[1] = 1.0f;
        sub_1405f5300(obj, xy);
        game = static_cast<char*>(cap[0]);
    }
    char** gp = static_cast<char**>(cap[2]);
    F(std::uint32_t, game, 0xd208) = *static_cast<std::uint32_t*>(cap[1]);
    sub_1402ade20(xy, game + 0xbb38, arg);
    float x = xy[0];
    if (0.0f > x) return 0;
    float y = xy[1];
    if (0.0f > y) return 0;
    sub_140061ac0(*gp, x, y);
    F(std::uint8_t, *gp, 0x11448) = 0;
    sub_1405d3270(1, x, y, 0);
    return 1;
}

// ---------------------------------------------------------------------------
// 0x14002ab20: injects a synthetic event (type 0x23) into the input queue at
// +0xdc00 of the game object when both +0x10e44 and +0x10ea6 are set.
// Closure: [0] actor (pos at +0x28/+0x2c), [1] game.
std::uint32_t InjectSyntheticEvent(void** cap, std::uint8_t a2, std::int32_t a3, std::int32_t a4,
                                   std::uint32_t a5) {
    alignas(16) char ev[0x58];
    std::memset(ev, 0, sizeof(ev));
    F(std::uint8_t, ev, 0x3) = a2;
    F(std::uint32_t, ev, 0x30) = a5;
    char* actor = static_cast<char*>(cap[0]);
    F(char*, ev, 0x38) = ev;
    F(std::int32_t, ev, 0x2c) = a4;
    float fx = GB_G(float, 0x140bace1c) + F(float, actor, 0x28);
    float fy = GB_G(float, 0x140bace18) + F(float, actor, 0x2c);
    char* game = static_cast<char*>(cap[1]);
    F(std::uint8_t, ev, 0x0) = 0x23;
    F(std::int32_t, ev, 0x4) = a3;
    std::uint32_t r = F(std::uint8_t, game, 0x10e44);
    F(float, ev, 0x18) = fx;
    F(float, ev, 0x1c) = fy;
    VecGuard evg{ev + 0x40};
    if (r != 0) {
        r = F(std::uint8_t, game, 0x10ea6);
        if (r != 0) {
            alignas(8) char vec[0x18];
            sub_14073e980(vec, ev);
            {
                VecGuard vg{vec};
                sub_14013ac10(game + 0xdc00, vec);
            }
        }
    }
    return r;
}

// ---------------------------------------------------------------------------
// 0x14002c3e0: destructor of an object holding five std::function members
// (at +0x80, +0x60, +0x40, +0x20, +0x00; destroyed in that order).
void DestroyFunctionSet(char* self) {
    using Mgr = void (*)(void*, void*, int);
    for (int off = 0x80; off >= 0; off -= 0x20) {
        Mgr m = F(Mgr, self, off + 0x10);
        if (m != nullptr) m(self + off, self + off, 3);
    }
}

// ---------------------------------------------------------------------------
// 0x140026e50: per-frame update of the game object (part of the app frame).
std::uint64_t GameFrameUpdate(char* self) {
    void* obj = F(void*, self, 0xc738);
    F(void*, self, 0xc738) = nullptr;
    if (obj != nullptr) {
        sub_1405f0550(obj);
        sub_140af1ff0(obj, 0xf8);
    }
    using Mgr = void (*)(void*, void*, int);
    Mgr m = F(Mgr, self, 0xc750);
    F(std::uint8_t, self, 0xc760) = 0;
    if (m != nullptr) {
        m(self + 0xc740, self + 0xc740, 3);
        F(std::uint64_t, self, 0xc750) = 0;
        F(std::uint64_t, self, 0xc758) = 0;
    }

    std::int32_t st = F(std::int32_t, self, 0xe08);
    if (st == 6) {
        F(std::int32_t, self, 0xe0c) = 0;
    } else {
        if (F(std::uint8_t, self, 0xca00) == 0) {
            sub_1400f3f70(self + 0xe90, 0, 0);
            st = F(std::int32_t, self, 0xe08);
            F(std::int32_t, self, 0xe0c) = 0;
        } else {
            F(std::int32_t, self, 0xe0c) = 0;
        }
        if (st == 2) {
            sub_1400fbd40(self + 0xd318, 0);
            st = F(std::int32_t, self, 0xe08);
        }
        if (st == 9) {
            sub_140359370(self + 0xd3c0, F(std::uint32_t, self, 0xd458), 0);
            st = F(std::int32_t, self, 0xe08);
        }
        if (st == 1) {
            sub_1401060d0(self + 0xd4e0, 0, static_cast<std::uint8_t>(F(std::uint8_t, self, 0xca00) ^ 1));
        }
    }

    void** wv = F(void**, self, 0xbab8);
    if (wv != nullptr && *wv != nullptr && F(std::uint8_t, self, 0xbb04) == 0) {
        sub_14028d230(self + 0xbaa8);
        sub_14006b9c0(self);
    }
    st = F(std::int32_t, self, 0xe08);
    if (st == 3) {
        sub_14011d390(self + 0xdaf8, 0);
        st = F(std::int32_t, self, 0xe08);
    }
    if (st == 4) {
        sub_14012d0d0(self + 0xdc00);
        st = F(std::int32_t, self, 0xe08);
    }
    if (st == 5) sub_14018d0d0(self + 0x11020);

    sub_1402ab130(self + 0xbb38, self + 0xeb80);

    if (F(std::uint64_t, self, 0xc298) != 0) {
        float before = static_cast<float>(GB_G(std::int32_t, 0x140dec2bc)) - F(float, self, 0xc35c);
        std::uint8_t b = sub_140621c50();
        std::uint32_t c = sub_1405c3b10();
        alignas(16) char tmp[0x48];
        sub_14078a120(tmp, GB_G(std::int32_t, 0x140dec2b8), GB_G(std::int32_t, 0x140dec2bc), c,
                      b);
        std::memcpy(self + 0xc308, tmp, 0x48);
        F(float, self, 0xc35c) = static_cast<float>(GB_G(std::int32_t, 0x140dec2bc)) - before;
        sub_1402d2c60(self + 0xc038);
    }

    if (F(std::int32_t, self, 0xe08) == 6 || F(std::uint8_t, self, 0xca00) != 0) sub_14012d0d0(self + 0xdc00);

    float t = sub_140153710();
    float y;
    void* src;
    if (F(std::uint64_t, self, 0xe640) != 0 && (src = F(void*, self, 0xe690)) != nullptr) {
        float xy[2];
        sub_1405faaa0(xy, src);
        y = xy[1];
    } else {
        y = 0.0f;
    }
    sub_1402fd4f0(self + 0xc778, F(float, self, 0x10eac), y, t);
    return sub_140547e90(self);
}

// ---------------------------------------------------------------------------
// 0x14002ac70: native telephone self-test step (wrench -> phonecall dialog ->
// operator / dial / choice pages -> Hang Up -> world exit and reentry).
// Phase at +0xd204, timestamps at +0xd208/+0xd2f0, "now" at +0x1cc.
// Returns 0 (wait / advanced), 1 (finished) or -1 (failure logged).

namespace {

// Local std::string that is disposed at scope end (normal and unwind path),
// like the original's _M_dispose calls right after each use.
struct LocalStr {
    RawString s;
    bool armed = false;  // set once the string object exists
    explicit LocalStr(const char* lit) {
        char alloc;
        sub_140075c40(&s, lit, &alloc);
        armed = true;
    }
    LocalStr() = default;  // filled by an out-parameter call, then armed = true
    ~LocalStr() {
        if (armed) sub_140acf650(&s);
    }
    LocalStr(const LocalStr&) = delete;
    LocalStr& operator=(const LocalStr&) = delete;
};

#define LIT(va) GB_GP(const char, va)

inline std::int32_t TelFail(std::uint64_t what_va) {
    sub_1405c0d60(LIT(0x140baa11f), GB_GP(const char, what_va));
    return -1;
}

// Calls the dialog pointer step lambda (0x14002aa40) with a button name.
inline bool PressButton(void** cl, std::uint64_t name_va) {
    std::uint8_t r;
    {
        LocalStr b(LIT(name_va));
        r = static_cast<std::uint8_t>(sub_14002aa40(cl, &b.s));
    }
    return r != 0;
}

}  // namespace

std::int32_t TelephoneSelfTestStep(char* game) {
    // map<int, Actor>::at(+0xedb8) on the map at +0xed78
    char* hdr = game + 0xed78;
    char* n = F(char*, hdr, 8);
    if (n == nullptr) sub_140b99a80(LIT(0x140baa100));
    std::int32_t key = F(std::int32_t, game, 0xedb8);
    char* node = hdr;
    while (n != nullptr) {
        if (F(std::int32_t, n, 0x20) < key) {
            n = F(char*, n, 0x18);
        } else {
            node = n;
            n = F(char*, n, 0x10);
        }
    }
    if (node == hdr || key < F(std::int32_t, node, 0x20)) sub_140b99a80(LIT(0x140baa100));

    std::uint32_t now = F(std::uint32_t, game, 0x1cc);
    char* game_copy = game;
    void* cl[3] = {game, &now, &game_copy};
    char* panel = game + 0xbb38;
    const float c = GB_G(float, 0x140bace20);   // 0.03125
    const float c32 = GB_G(float, 0x140bacf00);  // 32.0
    const float c16 = GB_G(float, 0x140bacf10);  // 16.0

    std::uint32_t phase = F(std::uint32_t, game, 0xd204);
    switch (phase) {
        case 0: {
            if (F(std::uint8_t, node, 0x2f1) == 0) return 0;
            if (now - F(std::uint32_t, game, 0xd2f0) <= 0x31f) return 0;
            float xy[2];
            sub_1402ce100(xy, game + 0xc038);
            float x = xy[0];
            if (0.0f > x) return TelFail(0x140baa108);
            float y = xy[1];
            if (0.0f > y) return TelFail(0x140baa108);
            sub_140061ac0(game_copy, x, y);
            sub_1400ed0b0(game_copy, x, y);
            F(std::uint32_t, game, 0xd204) = 1;
            F(std::uint32_t, game, 0xd208) = now;
            return 0;
        }
        case 1: {
            if (now - F(std::uint32_t, game, 0xd208) <= 0x63) return 0;
            if (F(std::int32_t, game, 0xebe8) != 0x20) return TelFail(0x140baa13a);
            float ny = F(float, node, 0x54) * c;
            float scale = F(float, game, 0x3ca0);
            float nx = c * F(float, node, 0x50);
            F(std::uint32_t, game, 0xd20c) = F(std::uint32_t, game, 0xbfb4);
            float ty = static_cast<float>(static_cast<std::uint32_t>(static_cast<std::int64_t>(ny)));
            std::uint32_t ix = static_cast<std::uint32_t>(static_cast<std::int64_t>(nx)) + 1u;
            float y = ((ty * c32 + c16) - F(float, game, 0x3cc4)) * scale;
            float tx = static_cast<float>(ix) * c32;
            float x = scale * ((tx + c16) - F(float, game, 0x3cc0));
            sub_140061ac0(game, x, y);
            F(std::uint32_t, game, 0xd204) = 2;
            return 0;
        }
        case 13:
        case 16: {
            if (sub_1402ad230(panel)) return 0;
            if (now - F(std::uint32_t, game, 0xd208) <= 0x289) return 0;
            float scale = F(float, game, 0x3ca0);
            F(std::uint32_t, game, 0xd20c) = F(std::uint32_t, game, 0xbfb4);
            float nx = c * F(float, node, 0x50);
            std::uint32_t ix = static_cast<std::uint32_t>(static_cast<std::int64_t>(nx)) + 1u;
            float x = (((static_cast<float>(ix) * c32) + c16) - F(float, game, 0x3cc0)) * scale;
            if (0.0f > x) return TelFail(0x140baa148);
            float ny = c * F(float, node, 0x54);
            float ty = static_cast<float>(static_cast<std::uint32_t>(static_cast<std::int64_t>(ny)));
            float y = (((c32 * ty) + c16) - F(float, game, 0x3cc4)) * scale;
            if (0.0f > y) return TelFail(0x140baa148);
            sub_140061ac0(game, x, y);
            sub_1400ed0b0(game_copy, x, y);
            F(std::uint32_t, game, 0xd204) += 1;
            return 0;
        }
        case 23: {
            if (sub_1402ad230(panel)) return 0;
            if (now - F(std::uint32_t, game, 0xd208) <= 0x289) return 0;
            if (F(std::uint8_t, game, 0xcc06) != 0 || F(std::int32_t, node, 0x30c) != 0) return TelFail(0x140baa158);
            sub_140305160(LIT(0x140baa180));
            F(std::uint32_t, game, 0xd204) = 0x18;
            return 1;
        }
        case 24: {
            if (F(std::int32_t, game, 0xd2b8) != 3) return 1;
            if (F(std::uint8_t, node, 0x2f1) == 0) return 0;
            if (now - F(std::uint32_t, game, 0xd2f0) <= 0x31f) return 0;
            if (F(std::int32_t, game, 0xebe8) == 0x20) {
                float scale = F(float, game, 0x3ca0);
                F(std::uint32_t, game, 0xd20c) = F(std::uint32_t, game, 0xbfb4);
                float nx = F(float, node, 0x50) * c;
                std::uint32_t ix = static_cast<std::uint32_t>(static_cast<std::int64_t>(nx)) + 1u;
                float x = (((static_cast<float>(ix) * c32) + c16) - F(float, game, 0x3cc0)) * scale;
                if (0.0f > x) return TelFail(0x140baa245);
                float ny = c * F(float, node, 0x54);
                float ty = static_cast<float>(static_cast<std::uint32_t>(static_cast<std::int64_t>(ny)));
                float y = (((c32 * ty) + c16) - F(float, game, 0x3cc4)) * scale;
                if (0.0f > y) return TelFail(0x140baa245);
                sub_140061ac0(game, x, y);
                F(std::uint8_t, game_copy, 0x11448) = 0;
                sub_1405d3270(1, x, y, 0);
                F(std::uint32_t, game, 0xd204) = 0x19;
                return 0;
            }
            float xy[2];
            sub_1402ce100(xy, game + 0xc038);
            float x = xy[0];
            if (0.0f > x) return TelFail(0x140baa236);
            float y = xy[1];
            if (0.0f > y) return TelFail(0x140baa236);
            sub_140061ac0(game_copy, x, y);
            F(std::uint8_t, game_copy, 0x11448) = 0;
            sub_1405d3270(1, x, y, 0);
            return 0;
        }
        case 26: {
            if (sub_1402ad230(panel)) return 0;
            if (now - F(std::uint32_t, game, 0xd208) <= 0x289) return 0;
            if (F(std::int32_t, node, 0x30c) != 0 || F(std::uint8_t, game, 0xcc06) != 0) return TelFail(0x140baa257);
            sub_140305160(LIT(0x140baa268));
            return 1;
        }
        default:
            break;
    }

    // Dialog-driven phases (2..12, 14, 15, 17..22, 25 and > 26).
    if (!sub_140008db0(panel)) return 0;
    if (F(std::uint32_t, game, 0xd20c) == F(std::uint32_t, game, 0xbfb4)) return 0;
    if (!sub_140076850(game + 0xbf28, LIT(0x140baa2e2))) return TelFail(0x140baa2ec);

    phase = F(std::uint32_t, game, 0xd204);
    if (phase > 0x19) return TelFail(0x140baa465);
    if (phase <= 0xb) {
        if (phase == 2) {
            sub_1400ed0b0(game, GB_G(float, 0x140bace24), GB_G(float, 0x140bace24));
            if (F(std::uint8_t, game, 0xcc06) != 0) return TelFail(0x140baa35b);
            bool ok;
            {
                LocalStr s(LIT(0x140baa313));  // "dial"
                ok = sub_1402adcd0(panel, &s.s);
            }
            if (!ok) return TelFail(0x140baa35b);
            {
                LocalStr s(LIT(0x140baa355));  // "00000"
                sub_14006b830(game, &s.s);
            }
            if (!PressButton(cl, 0x140baa376)) return TelFail(0x140baa380);  // "button_ok" / "Dial"
            F(std::uint32_t, game, 0xd204) = 3;
            return 0;
        }
        if (phase - 3 > 8) return TelFail(0x140baa465);
        std::uint32_t bit = static_cast<std::uint32_t>(1ull << phase);
        if (bit & 0xaa0) {  // 5, 7, 9, 11
            if (!PressButton(cl, 0x140baa3dc)) return TelFail(0x140baa3e9);
            F(std::uint32_t, game, 0xd204) += 1;
            return 0;
        }
        if (bit & 0x550) {  // 4, 6, 8, 10
            std::uint8_t r;
            {
                LocalStr num;
                sub_140001520(&num.s, static_cast<int>((phase >> 1) - 2));
                num.armed = true;
                void* ins = sub_140ad1580(&num.s, 0, LIT(0x140baa3bd));  // "_button_chc"
                LocalStr name;
                sub_140ad27c0(&name.s, ins);
                name.armed = true;
                r = static_cast<std::uint8_t>(sub_14002aa40(cl, &name.s));
            }
            if (r == 0) return TelFail(0x140baa3c9);
            F(std::uint32_t, game, 0xd204) += 1;
            return 0;
        }
        // phase 3
        bool ok;
        {
            LocalStr s(LIT(0x140baa30a));  // "operator"
            ok = sub_1402adcd0(panel, &s.s);
        }
        if (!ok) return TelFail(0x140baa385);
        {
            LocalStr s(LIT(0x140baa394));  // "CrAzY JiM"
            sub_14006b830(game, &s.s);
        }
        if (!PressButton(cl, 0x140baa39e)) return TelFail(0x140baa3af);  // "_button_operdial"
        F(std::uint32_t, game, 0xd204) = 4;
        return 0;
    }

    switch (phase) {
        case 12:
        case 15:
        case 22:
            if (!PressButton(cl, 0x140baa337)) return TelFail(0x140baa3f9);  // "button_cancel" / "Hang Up"
            F(std::uint32_t, game, 0xd204) += 1;
            return 0;
        case 18:
        case 19:
        case 21:
            if (!PressButton(cl, 0x140baa3dc)) return TelFail(0x140baa428);
            F(std::uint32_t, game, 0xd204) += 1;
            return 0;
        case 20:
            if (!PressButton(cl, 0x140baa442)) return TelFail(0x140baa44f);
            F(std::uint32_t, game, 0xd204) += 1;
            return 0;
        case 14:
        case 17: {
            bool fresh;
            {
                LocalStr dial(LIT(0x140baa313));  // "dial"
                if (!sub_1402adcd0(panel, &dial.s)) {
                    fresh = false;
                } else {
                    std::uint64_t len;
                    {
                        LocalStr s(LIT(0x140baa313));
                        LocalStr text;
                        sub_1402ae1e0(&text.s, panel, &s.s);
                        text.armed = true;
                        len = text.s.len;
                    }
                    fresh = (len == 0);
                }
            }
            if (!fresh) return TelFail(0x140baa401);
            {
                LocalStr s(F(std::int32_t, game, 0xd204) == 0xe ? LIT(0x140baa0f4) : LIT(0x140baa0fa));
                sub_14006b830(game, &s.s);
            }
            if (!PressButton(cl, 0x140baa376)) return TelFail(0x140baa418);  // "button_ok"
            F(std::uint32_t, game, 0xd204) += 1;
            return 0;
        }
        case 25: {
            std::uint64_t len;
            {
                LocalStr s(LIT(0x140baa313));
                LocalStr text;
                sub_1402ae1e0(&text.s, panel, &s.s);
                text.armed = true;
                len = text.s.len;
            }
            if (len != 0) return TelFail(0x140baa318);
            if (!PressButton(cl, 0x140baa337)) return TelFail(0x140baa345);
            F(std::uint32_t, game, 0xd204) = 0x1a;
            return 0;
        }
        default:  // 13, 16, 23, 24
            return TelFail(0x140baa465);
    }
}

// ---------------------------------------------------------------------------
// 0x14002ba80: native two-player punch / Soaked self-test step.  Phase at
// +0xd210, timestamp +0xd214, report count +0xd218, flag +0xd21c,
// impulse +0xd224/+0xd228.  Returns 0 (wait), 1 (done) or -1 (failure).

namespace {

inline std::int32_t PunchFail(std::uint64_t what_va) {
    sub_1405c0d60(LIT(0x140baa530), GB_GP(const char, what_va));
    return -1;
}

inline std::uint64_t LoadU64(const char* p) {
    std::uint64_t v;
    std::memcpy(&v, p, 8);
    return v;
}

// Phases 3/"after report" common tail (0x14002bd86).
inline std::int32_t PunchSoakedTail(char* game, char* self) {
    if (F(std::uint8_t, game, 0xd1ed) != 0) {
        if ((F(std::uint8_t, self, 0xbb) & 8) == 0) return 0;
        if (sub_1401be3d0(game + 0x2220, F(std::int32_t, self, 0x48)) != 5) return 0;
        if (sub_1401be5f0(game + 0x2220, 5) == 0) return 0;
        std::int32_t r = sub_1401be680(game + 0x2220, 5);
        if (r == 0) return 0;
        sub_140305160(LIT(0x140baa820), r);
    }
    F(std::uint32_t, game, 0xd210) = 4;
    F(std::uint32_t, game, 0xd214) = F(std::uint32_t, game, 0x1cc);
    return 0;
}

// 0x14002bd79: report(s) arrived.
std::int32_t PunchReportArrived(char* game, char* self, char* other, std::uint32_t reports) {
    if (F(std::uint8_t, game, 0xd21c) != 0) return PunchSoakedTail(game, self);

    sub_140305160(LIT(0x140baa660), reports, F(std::uint32_t, self, 0x35c),
                  static_cast<double>(F(float, game, 0xd224)), static_cast<double>(F(float, game, 0xd228)),
                  F(std::uint32_t, self, 0x360), F(std::uint32_t, other, 0x360), F(std::uint32_t, other, 0x35c),
                  static_cast<std::uint32_t>(F(std::uint8_t, other, 0x2f0)), F(std::uint32_t, game, 0x3c24),
                  static_cast<std::uint32_t>(F(std::uint8_t, other, 0xbd)), F(std::uint32_t, self, 0xb8));

    char* hdr = game + 0x2850;
    char* root = F(char*, game, 0x2858);
    if (root == nullptr) return PunchFail(0x140baa7a0);

    std::uint64_t s24 = 0, s2c = 0, o24 = 0, o2c = 0;
    {
        std::int32_t key = F(std::int32_t, self, 0x48);
        char* y = hdr;
        for (char* n = root; n != nullptr;) {
            if (key > F(std::int32_t, n, 0x20)) {
                n = F(char*, n, 0x18);
            } else {
                y = n;
                n = F(char*, n, 0x10);
            }
        }
        if (y != hdr && key >= F(std::int32_t, y, 0x20)) {
            s24 = LoadU64(y + 0x24);
            s2c = LoadU64(y + 0x2c);
        }
    }
    {
        std::int32_t key = F(std::int32_t, other, 0x48);
        char* y = hdr;
        for (char* n = root; n != nullptr;) {
            if (key > F(std::int32_t, n, 0x20)) {
                n = F(char*, n, 0x18);
            } else {
                y = n;
                n = F(char*, n, 0x10);
            }
        }
        if (y != hdr && key >= F(std::int32_t, y, 0x20)) {
            o24 = LoadU64(y + 0x24);
            o2c = LoadU64(y + 0x2c);
        }
    }
    if (static_cast<std::uint32_t>(s24) != 1 || static_cast<std::uint32_t>(s24 >> 32) != 1 ||
        static_cast<std::uint32_t>(s2c) == 0 || (s2c >> 32) == 0 || static_cast<std::uint32_t>(o24) != 1 ||
        static_cast<std::uint32_t>(o24 >> 32) != 1 || static_cast<std::uint32_t>(o2c) == 0 || (o2c >> 32) == 0)
        return PunchFail(0x140baa7a0);

    // r9 carries the whole 64-bit value in the original (format reads %u).
    sub_140305160(LIT(0x140baa6f0), 1u, 1u, s2c, static_cast<std::uint32_t>(s2c >> 32), 1u, 1u,
                  static_cast<std::uint32_t>(o2c), static_cast<std::uint32_t>(o2c >> 32));

    std::uint8_t soaked = F(std::uint8_t, game, 0xd1ed);
    float expect;
    if (soaked != 0) {
        expect = GB_G(float, 0x140bace28);  // -500
    } else if (F(std::uint8_t, other, 0xf5) != 0) {
        expect = GB_G(float, 0x140bace2c);  // -200
    } else {
        expect = GB_G(float, 0x140bace30);  // -400
    }
    if (F(std::int32_t, game, 0xd218) != 1 || F(std::int32_t, self, 0x35c) != 1 || !(expect == F(float, game, 0xd224)) ||
        !(0.0f == F(float, game, 0xd228)) || F(std::int32_t, self, 0x360) != 1 || F(std::int32_t, other, 0x360) != 1 ||
        F(std::int32_t, other, 0x35c) != 1 || F(std::uint8_t, other, 0x2f0) == 0 ||
        F(std::int32_t, game, 0x3c24) != 2 - static_cast<std::int32_t>(soaked))
        return PunchFail(0x140baa7d8);
    F(std::uint8_t, game, 0xd21c) = 1;
    return PunchSoakedTail(game, self);
}

}  // namespace

std::int32_t PunchSelfTestStep(char* game) {
    // map<int, Actor>::at(+0xedb8) on the map at +0xed78
    char* hdr = game + 0xed78;
    char* n = F(char*, hdr, 8);
    if (n == nullptr) sub_140b99a80(LIT(0x140baa100));
    std::int32_t key = F(std::int32_t, game, 0xedb8);
    char* self = hdr;
    while (n != nullptr) {
        if (key > F(std::int32_t, n, 0x20)) {
            n = F(char*, n, 0x18);
        } else {
            self = n;
            n = F(char*, n, 0x10);
        }
    }
    if (self == hdr || key < F(std::int32_t, self, 0x20)) sub_140b99a80(LIT(0x140baa100));

    // first remote actor (byte +0xa0 == 0)
    char* other = F(char*, game, 0xed88);
    for (;;) {
        if (other == hdr) return PunchFail(0x140baa51c);
        if (F(std::uint8_t, other, 0xa0) == 0) break;
        other = static_cast<char*>(sub_140aec260(other));
    }

    const float c = GB_G(float, 0x140bace20);    // 0.03125
    const float c32 = GB_G(float, 0x140bacf00);  // 32
    const float c16 = GB_G(float, 0x140bacf10);  // 16

    switch (F(std::uint32_t, game, 0xd210)) {
        case 0: {
            if (F(std::uint8_t, self, 0x2f1) == 0) return 0;
            if (F(std::uint32_t, game, 0x1cc) - F(std::uint32_t, game, 0xd2f0) <= 0x2bb) return 0;
            F(float, game, 0xd220) = F(float, self, 0x50);
            sub_140072850(game, 0x4000004f);
            F(std::uint32_t, game, 0xd210) = 1;
            F(std::uint32_t, game, 0xd214) = F(std::uint32_t, game, 0x1cc);
            return 0;
        }
        case 1: {
            float f = c32 + F(float, game, 0xd220);
            if (f > F(float, self, 0x50)) return 0;
            sub_14006c810(game);
            std::uint32_t now = F(std::uint32_t, game, 0x1cc);
            F(std::uint32_t, game, 0xd210) = 2;
            F(std::uint32_t, game, 0xd214) = now;
            return 0;
        }
        case 2: {
            if (F(std::uint32_t, game, 0x1cc) - F(std::uint32_t, game, 0xd214) <= 0x15d) return 0;
            if (!(0.0f == F(float, self, 0xf8))) return PunchFail(0x140baa54e);
            float x1 = F(float, self, 0x50);
            float x0 = F(float, other, 0x50);
            if (x1 >= x0) return PunchFail(0x140baa54e);
            float d = x0 - x1;
            if (d > GB_G(float, 0x140bace34)) return PunchFail(0x140baa54e);
            float tx = x0 * c;
            float ty = c * F(float, other, 0x54);
            std::int64_t ix = static_cast<std::int64_t>(tx);
            std::int64_t iy = static_cast<std::int64_t>(ty);
            std::uint32_t idx = F(std::uint32_t, game, 0xec68) * static_cast<std::uint32_t>(iy) + static_cast<std::uint32_t>(ix);
            char* tile = F(char*, game, 0xec98) + static_cast<std::uint64_t>(idx) * 0xf8;
            if (F(std::uint16_t, tile, 0x14) != 0) return PunchFail(0x140baa570);
            float scale = F(float, game, 0x3ca0);
            float fy = static_cast<float>(static_cast<std::uint32_t>(iy)) * c32;
            float fx = static_cast<float>(static_cast<std::uint32_t>(ix)) * c32;
            float y = ((fy + c16) - F(float, game, 0x3cc4)) * scale;
            float x = ((c16 + fx) - F(float, game, 0x3cc0)) * scale;
            sub_140061ac0(game, x, y);
            sub_1400ed0b0(game, x, y);
            std::uint32_t now = F(std::uint32_t, game, 0x1cc);
            F(std::uint32_t, game, 0xd210) = 3;
            F(std::uint32_t, game, 0xd214) = now;
            return 0;
        }
        case 3: {
            std::uint32_t el = F(std::uint32_t, game, 0x1cc) - F(std::uint32_t, game, 0xd214);
            if (el <= 0x1f4) {
                std::uint32_t r = F(std::uint32_t, game, 0xd218);
                if (r != 0) return PunchReportArrived(game, self, other, r);
                return 0;
            }
            std::uint32_t ev = F(std::uint32_t, self, 0x35c);
            if (ev == 1) {
                std::uint32_t r = F(std::uint32_t, game, 0xd218);
                if (r != 0) return PunchReportArrived(game, self, other, r);
                if (el <= 0xbb8) return 0;
                return PunchFail(0x140baa630);
            }
            float o54 = F(float, other, 0x54);
            float o50 = F(float, other, 0x50);
            float scale = F(float, game, 0x3ca0);
            float ty = o54 * c;
            float tx = c * o50;
            float fy = static_cast<float>(static_cast<std::uint32_t>(static_cast<std::int64_t>(ty))) * c32;
            float y = ((fy + c16) - F(float, game, 0x3cc4)) * scale;
            float fx = static_cast<float>(static_cast<std::uint32_t>(static_cast<std::int64_t>(tx))) * c32;
            float x = ((c16 + fx) - F(float, game, 0x3cc0)) * scale;
            sub_140305160(LIT(0x140baa598), ev, static_cast<double>(x), static_cast<double>(y),
                          static_cast<double>(F(float, self, 0x50)), static_cast<double>(F(float, self, 0x54)),
                          static_cast<double>(o50), static_cast<double>(o54), F(std::uint32_t, game, 0xebe8),
                          static_cast<double>(F(float, self, 0x374)),
                          static_cast<std::uint32_t>(F(std::uint8_t, game, 0xcc06)));
            return PunchFail(0x140baa608);
        }
        case 4: {
            if (F(std::uint8_t, game, 0xd1ed) == 0) {
                if (F(std::uint32_t, game, 0x1cc) - F(std::uint32_t, game, 0xd214) <= 0x15d) return 0;
                if (F(std::int32_t, game, 0xd218) != 1 || F(std::int32_t, self, 0x360) != 1 ||
                    F(std::int32_t, other, 0x360) != 1 || F(std::int32_t, other, 0x35c) != 1 ||
                    F(std::int32_t, game, 0x3c24) != 2)
                    return PunchFail(0x140baa9e0);
                sub_140305160(LIT(0x140baa940), static_cast<double>(F(float, game, 0xd224)));
                F(std::uint32_t, game, 0xd210) = 5;
                return 1;
            }
            std::uint32_t r = F(std::uint32_t, game, 0xd218);
            if (r <= 1) return 0;
            if (r != 2 || F(std::int32_t, other, 0x35c) != 2 || (F(std::uint8_t, self, 0xbb) & 8) == 0 ||
                sub_1401be3d0(game + 0x2220, F(std::int32_t, self, 0x48)) != 5 ||
                sub_1401be680(game + 0x2220, 5) == 0)
                return PunchFail(0x140baa8a8);
            if (F(std::uint32_t, game, 0x1cc) - F(std::uint32_t, game, 0xd214) <= 0x6a3) return 0;
            sub_140305160(LIT(0x140baa8d0));
            F(std::uint32_t, game, 0xd210) = 5;
            return 1;
        }
        default:
            return 1;
    }
}

}  // namespace gt::app

GB_HOOK(0x14002ba80, gt::app::PunchSelfTestStep)
GB_HOOK(0x14002ac70, gt::app::TelephoneSelfTestStep)
GB_HOOK(0x14002a300, gt::app::DeathSpecialActive)
GB_HOOK(0x14002a3c0, gt::app::ReportClothingDeathFailed)
GB_HOOK(0x14002a560, gt::app::ReportPhoenixRespawnFailed)
GB_HOOK(0x14002a700, gt::app::ReportDeathSpecialFailed)
GB_HOOK(0x14002a970, gt::app::DummyWorldLockPointer)
GB_HOOK(0x14002aa40, gt::app::DialogPointerStep)
GB_HOOK(0x14002ab20, gt::app::InjectSyntheticEvent)
GB_HOOK(0x14002c3e0, gt::app::DestroyFunctionSet)
GB_HOOK(0x140026e50, gt::app::GameFrameUpdate)
