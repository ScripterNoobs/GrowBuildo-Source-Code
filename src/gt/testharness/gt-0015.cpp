// Batch gt-0015 (work/batches.json index 14): native verification-harness
// functions in chunk 140044600.asm.
//
// Converted here (translated from the disassembly in out/cache/text.dis,
// Hex-Rays used as a hint only):
//   0x140046ad0  GrowBeats602 /dance -> /sleep -> /dance state machine lambda
//   0x140048230  "send next action" lambda (Lua OnAction / OnWepSfx calls)
//   0x1400486f0  GT_VERIFY_AVATAR_SETTINGS original-action-RPC driver
//
// The game object is the large opaque gt-app root (offsets up to 0x114d0);
// fields are reached with GB_FIELD at the observed offsets.  std::map trees
// are libstdc++ _Rb_tree nodes (left +0x10, right +0x18, key +0x20, value
// from +0x24/+0x28), header = &map + 0x8 is the end() sentinel, root at
// header + 0x8.
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

using gt::enet::RawString;

extern "C" {
// self-test PASS/FAIL logger (printf-like)
void sub_140305160(const char* fmt, ...);
// std::__throw_out_of_range(const char*)
[[noreturn]] void sub_140b99a80(const char* what);
// std::__throw_logic_error(const char*)
[[noreturn]] void sub_140b99940(const char* what);
// operator delete(void*, size_t)
void sub_140af1ff0(void* p, std::uint64_t size);
// std::__cxx11::string::_M_dispose()
void sub_140acf650(RawString* s);
// std::__cxx11::string::_M_create(size_t&, size_t)
char* sub_140ad2550(RawString* s, std::uint64_t* cap, std::uint64_t old_cap);
// std::__cxx11::string::_M_construct<true>(const char*, size_t)
void sub_1400883a0(RawString* s, const char* p, std::uint64_t n);
// std::__cxx11::string::_M_construct<const char*>(beg, end, forward_iterator_tag)
void sub_140088440(RawString* s, const char* beg, const char* end, int tag);
// std::__cxx11::string::_M_replace(pos, len1, s, len2)
RawString* sub_140acf670(RawString* s, std::uint64_t pos, std::uint64_t len1, const char* src,
                         std::uint64_t len2);
// std::__cxx11::string(const char*, const allocator&)
void sub_140075c40(RawString* s, const char* src, void* alloc);
// std::__cxx11::string::find(const char*, size_t pos, size_t n) const
std::uint64_t sub_140a3ac60(const RawString* s, const char* p, std::uint64_t pos, std::uint64_t n);
// _Rb_tree_increment
char* sub_140aec260(char* node);

void sub_140072850(void* game, std::int32_t id);
std::uint64_t sub_14006b830(void* game, RawString* text);
std::uint64_t sub_1400444f0(void** holder, const char* text);
std::uint64_t sub_1401b15e0(void* p, std::int32_t id);
std::uint32_t sub_14077cc00(void* p, std::uint32_t id);
// Lua script call: (script mgr, id, function name, zero12, std::string[3] args)
void sub_140157260(void* p, std::uint32_t id, RawString* name, void* zero12, RawString* args3);
std::uint8_t sub_140002380(void* p, RawString* packet);
std::uint8_t sub_140204c50(void* p, std::int32_t id, std::uint32_t* out3, RawString* strings3);
void sub_1402ce540(void* p);
void sub_1402ce470(void* p);
void sub_1402fa1e0(void* p);
std::uint64_t sub_140048230(void* closure);
std::uint64_t sub_1400419e0(void* game, std::int32_t* id, const char* text);
std::uint32_t sub_14021bfd0(void* p);
RawString* sub_14021c010(RawString* out, void* p);
}

namespace gt::testharness {
namespace {

template <class T>
inline T& F(void* base, std::uint64_t off) {
    return GB_FIELD(T, base, off);
}

inline char* MapRoot(char* hdr) { return GB_FIELD(char*, hdr, 0x8); }

// _Rb_tree<int,...>::_M_lower_bound from the root (signed key compare).
inline char* LowerBoundI32(char* hdr, std::int32_t key) {
    char* y = hdr;
    char* n = MapRoot(hdr);
    while (n != nullptr) {
        if (key > GB_FIELD(std::int32_t, n, 0x20)) {
            n = GB_FIELD(char*, n, 0x18);
        } else {
            y = n;
            n = GB_FIELD(char*, n, 0x10);
        }
    }
    return y;
}

// _Rb_tree<unsigned,...>::_M_upper_bound from the root.
inline char* UpperBoundU32(char* hdr, std::uint32_t key) {
    char* y = hdr;
    char* n = MapRoot(hdr);
    while (n != nullptr) {
        if (GB_FIELD(std::uint32_t, n, 0x20) <= key) {
            n = GB_FIELD(char*, n, 0x18);
        } else {
            y = n;
            n = GB_FIELD(char*, n, 0x10);
        }
    }
    return y;
}

inline void InitEmpty(RawString* s) {
    s->p = s->buf;
    s->n = 0;
    s->buf[0] = 0;
}

// inlined basic_string::_M_dispose of the original's normal paths
inline void DisposeInline(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// Exception-path destruction of locals, as the original landing pads do
// (basic_string::_M_dispose).  Disarm before the normal-path dispose.
struct StrGuard {
    RawString* s;
    bool armed;
    ~StrGuard() {
        if (armed) sub_140acf650(s);
    }
};

struct Str3Guard {
    RawString* s;   // array of 3
    int count;      // fully constructed elements
    ~Str3Guard() {
        while (count > 0) {
            --count;
            sub_140acf650(&s[count]);
        }
    }
};

struct Zero12 {
    std::uint64_t a;
    std::uint32_t b;
};

// closure of 0x140048230 (built on the stack of 0x1400486f0 at rsp+0x70)
struct ActionClosure {
    char* game;            // +0x00
    std::int32_t* id;      // +0x08
    const char** names;    // +0x10 per-step chat command table
    std::int32_t* time;    // +0x18
};
static_assert(offsetof(ActionClosure, time) == 0x18);

}  // namespace

// ---------------------------------------------------------------------------
// 0x140046ad0: GrowBeats602 state machine.  closure: [0] game*, [1] int* now.
// State at game+0xdb4, timestamps +0xdb8/+0xdcc, saved count +0xdc4.
std::uint64_t GrowBeatsDanceSleep(void** closure) {
    char* g = static_cast<char*>(closure[0]);
    std::int32_t* now = static_cast<std::int32_t*>(closure[1]);
    const std::int32_t state = F<std::int32_t>(g, 0xdb4);
    void* holder = g;  // [rsp+0x38], passed to 0x1400444f0

    if (state == 0) {
        sub_140072850(g, 13);
        RawString s;
        s.p = s.buf;
        const char* lit = GB_GP(const char, 0x140bb1c08);  // "/dance"
        sub_140088440(&s, lit, lit + 6, 0);
        {
            StrGuard guard{&s, true};
            sub_14006b830(g, &s);
            guard.armed = false;
        }
        DisposeInline(&s);
        sub_140072850(g, 13);
        F<std::int32_t>(g, 0xdb4) = 1;
        const std::int32_t t = *now;
        F<std::int32_t>(g, 0xdb8) = t;
        F<std::int32_t>(g, 0xdcc) = t;
        return 0;
    }

    if (state == 1 || state == 2) {
        const std::uint32_t limit = (state == 1) ? 0x2bbu : 0xce3u;
        if (static_cast<std::uint32_t>(*now - F<std::int32_t>(g, 0xdb8)) <= limit) return 0;
        char* hdr = g + 0x3d08;
        if (MapRoot(hdr) == nullptr) return 0;
        const std::int32_t key = F<std::int32_t>(g, 0xedb8);
        char* y = LowerBoundI32(hdr, key);
        if (y == hdr) return 0;
        if (key < GB_FIELD(std::int32_t, y, 0x20)) return 0;
        if (GB_FIELD(std::uint8_t, y, 0x9c) != (state == 1 ? 8 : 9)) return 0;
        // map::at on +0x3d38
        char* hdr2 = g + 0x3d38;
        if (MapRoot(hdr2) == nullptr) sub_140b99a80(GB_GP(const char, 0x140bb0bab));
        char* y2 = LowerBoundI32(hdr2, key);
        if (y2 == hdr2 || key < GB_FIELD(std::int32_t, y2, 0x20))
            sub_140b99a80(GB_GP(const char, 0x140bb0bab));  // "map::at"
        char* obj = GB_FIELD(char*, y2, 0x28);
        char* a = GB_FIELD(char*, obj, 0x1470);
        char* b = GB_FIELD(char*, a, 0x1200);
        if (b == nullptr) b = a;
        if (state == 1) {
            if (GB_FIELD(std::uint8_t, b, 0xea0) == 0) return 0;
            if ((sub_1401b15e0(g + 0x2220, key) >> 32) == 0) return 0;
            if (sub_14077cc00(g + 0x4058, 0x16) == 0) return 0;
            if (sub_14077cc00(g + 0x4058, 0x17) == 0) return 0;
            char* h = g + 0x3488;
            if (MapRoot(h) == nullptr) return 0;
            char* n22 = UpperBoundU32(h, 0x15);
            if (n22 == h) return 0;
            if (GB_FIELD(std::uint32_t, n22, 0x20) > 0x16) return 0;
            if (GB_FIELD(std::uint32_t, n22, 0x24) == 0) return 0;
            char* n23 = UpperBoundU32(h, 0x16);
            if (n23 == h) return 0;
            if (GB_FIELD(std::uint32_t, n23, 0x20) > 0x17) return 0;
            if (GB_FIELD(std::uint32_t, n23, 0x24) == 0) return 0;
            sub_140305160(GB_GP(const char, 0x140bb1c10));
            char* g2 = static_cast<char*>(closure[0]);
            const std::uint64_t cnt = sub_1401b15e0(g2 + 0x2220, F<std::int32_t>(g2, 0xedb8));
            F<std::uint32_t>(g2, 0xdc4) = static_cast<std::uint32_t>(cnt);
            sub_1400444f0(&holder, GB_GP(const char, 0x140bb1c86));  // "/sleep"
            F<std::int32_t>(g, 0xdb4) = 2;
        } else {
            if (GB_FIELD(std::uint8_t, b, 0xea0) != 0) return 0;
            const std::uint32_t cnt = static_cast<std::uint32_t>(sub_1401b15e0(g + 0x2220, key));
            if (F<std::uint32_t>(g, 0xdc4) >= cnt) return 0;
            const std::uint32_t v22 = sub_14077cc00(g + 0x4058, 0x16);
            const std::uint32_t v23 = sub_14077cc00(g + 0x4058, 0x17);
            if (v23 + v22 != 0) return 0;
            sub_140305160(GB_GP(const char, 0x140bb1c90));
            sub_1400444f0(&holder, GB_GP(const char, 0x140bb1c08));  // "/dance"
            F<std::int32_t>(g, 0xdb4) = 3;
        }
        const std::int32_t t = *now;
        F<std::int32_t>(g, 0xdb8) = t;
        F<std::int32_t>(g, 0xdcc) = t;
        return 0;
    }

    // states >= 3 (and negative)
    char* hdr = g + 0x3d08;
    if (MapRoot(hdr) == nullptr) return 0;
    const std::int32_t key = F<std::int32_t>(g, 0xedb8);
    char* y = LowerBoundI32(hdr, key);
    if (y == hdr) return 0;
    if (GB_FIELD(std::int32_t, y, 0x20) > key) return 0;
    if (GB_FIELD(std::uint8_t, y, 0x9c) != 8) return 0;
    if (sub_14077cc00(g + 0x4058, 0x16) == 0) return 0;
    if (sub_14077cc00(g + 0x4058, 0x17) == 0) return 0;
    char* h = g + 0x3488;
    if (MapRoot(h) == nullptr) return 0;
    char* n22 = UpperBoundU32(h, 0x15);
    if (n22 == h || GB_FIELD(std::uint32_t, n22, 0x20) > 0x16 ||
        GB_FIELD(std::uint32_t, n22, 0x24) == 0)
        return 0;
    char* n23 = UpperBoundU32(h, 0x16);
    if (n23 == h || GB_FIELD(std::uint32_t, n23, 0x20) > 0x17 ||
        GB_FIELD(std::uint32_t, n23, 0x24) == 0)
        return 0;
    if (state == 3) {
        std::uint32_t d23 = 0;
        char* m23 = UpperBoundU32(h, 0x16);
        if (m23 != h && GB_FIELD(std::uint32_t, m23, 0x20) <= 0x17)
            d23 = GB_FIELD(std::uint32_t, m23, 0x24);
        std::uint32_t d22 = 0;
        char* m22 = UpperBoundU32(h, 0x15);
        if (m22 != h && GB_FIELD(std::uint32_t, m22, 0x20) <= 0x16)
            d22 = GB_FIELD(std::uint32_t, m22, 0x24);
        sub_140305160(GB_GP(const char, 0x140bb1d00), d22, d23);
        F<std::int32_t>(closure[0], 0xdb4) = 4;
    }
    return 1;
}

// ---------------------------------------------------------------------------
// 0x140048230: sends the next action of the original-action-RPC test.
// Records the creator/emotion counters of the current id, optionally plays the
// wood-break weapon sfx (step 17), then calls the Lua "OnAction" with the
// step's chat command, and marks the game state 1 at time *closure->time.
std::uint64_t SendNextAction(ActionClosure* c) {
    char* g = c->game;
    std::int32_t* idp = c->id;

    std::int32_t creator = 0;
    {
        char* hdr = g + 0x2a10;
        if (MapRoot(hdr) != nullptr) {
            const std::int32_t key = *idp;
            char* y = LowerBoundI32(hdr, key);
            if (y != hdr && !(key < GB_FIELD(std::int32_t, y, 0x20)))
                creator = GB_FIELD(std::int32_t, y, 0x24);
        }
    }
    F<std::int32_t>(g, 0x1147c) = creator;

    std::uint32_t sum = 0;
    {
        char* hdr = g + 0x29e0;
        if (MapRoot(hdr) != nullptr) {
            const std::int32_t key = *idp;
            char* y = LowerBoundI32(hdr, key);
            if (y != hdr && key >= GB_FIELD(std::int32_t, y, 0x20)) {
                char* it = GB_FIELD(char*, y, 0x40);
                char* end = y + 0x30;
                while (it != end) {
                    sum += GB_FIELD(std::uint32_t, it, 0x24);
                    it = sub_140aec260(it);
                }
            }
        }
    }
    std::uint32_t step = F<std::uint32_t>(g, 0x11474);
    F<std::uint32_t>(g, 0x11480) = sum;

    if (step == 17) {
        RawString local[3];
        {
            Str3Guard guard{local, 0};
            char* src = g + 0x11488;
            for (int i = 0; i < 3; ++i) {
                local[i].p = local[i].buf;
                sub_1400883a0(&local[i], GB_FIELD(const char*, src, 0x20 * i),
                              GB_FIELD(std::uint64_t, src, 0x20 * i + 8));
                guard.count = i + 1;
            }
            sub_140acf670(&local[0], 0, local[0].n, GB_GP(const char, 0x140bb1562), 20);
            char* g2 = c->game;
            Zero12 z{0, 0};
            RawString name;
            char alloc;
            sub_140075c40(&name, GB_GP(const char, 0x140bb15da), &alloc);  // "OnWepSfx"
            {
                StrGuard ng{&name, true};
                sub_140157260(g2 + 0xdc00, static_cast<std::uint32_t>(*c->id), &name, &z, local);
                ng.armed = false;
            }
            DisposeInline(&name);
            guard.count = 0;
        }
        for (int i = 2; i >= 0; --i) DisposeInline(&local[i]);
        g = c->game;
        step = F<std::uint32_t>(g, 0x11474);
    }

    const char* text = c->names[step];
    RawString args[3];
    args[0].p = args[0].buf;
    if (text == nullptr) sub_140b99940(GB_GP(const char, 0x140bb20f8));
    {
        const std::uint64_t n = std::strlen(text);
        std::uint64_t len = n;
        char* dst = args[0].buf;
        if (n > 15) {
            char* p = sub_140ad2550(&args[0], &len, 0);
            args[0].p = p;
            args[0].cap = len;
            std::memcpy(p, text, n);
            dst = args[0].p;
        } else if (n == 1) {
            args[0].buf[0] = *text;
        } else if (n != 0) {
            std::memcpy(args[0].buf, text, n);
            dst = args[0].p;
        }
        dst[len] = 0;
        args[0].n = len;
    }
    InitEmpty(&args[1]);
    InitEmpty(&args[2]);
    {
        Str3Guard guard{args, 3};
        RawString name;
        name.p = name.buf;
        std::memcpy(name.buf, "OnAction", 8);
        name.buf[8] = 0;
        name.n = 8;
        Zero12 z{0, 0};
        {
            StrGuard ng{&name, true};
            sub_140157260(g + 0xdc00, static_cast<std::uint32_t>(*c->id), &name, &z, args);
            ng.armed = false;
        }
        DisposeInline(&name);
        guard.count = 0;
    }
    for (int i = 2; i >= 0; --i) DisposeInline(&args[i]);

    char* o = c->game;
    F<std::int32_t>(o, 0x11470) = 1;
    F<std::int32_t>(o, 0x11478) = *c->time;
    return reinterpret_cast<std::uint64_t>(o);
}

// ---------------------------------------------------------------------------
// 0x1400486f0: GT_VERIFY_AVATAR_SETTINGS "original action RPC" driver.
// State +0x11470 (0 start, 1 stepping, 2 wave sent, 3 checking, 5 expiry,
// 4 done), step +0x11474, time +0x11478.  Returns 1 when done/disabled,
// 0xffffffff on failure, else 0.
std::uint64_t OriginalActionRpcDriver(char* self) {
    if (std::getenv(GB_GP(const char, 0x140bb1548)) == nullptr) return 1;  // GT_VERIFY_AVATAR_SETTINGS
    const std::uint32_t state = F<std::uint32_t>(self, 0x11470);
    if (state == 4) return 1;
    if (F<std::uint8_t>(self, 0xedbc) == 0) return 0;
    char* hdr = self + 0xed78;
    if (MapRoot(hdr) == nullptr) return 0;
    const std::int32_t key = F<std::int32_t>(self, 0xedb8);
    {
        char* y = LowerBoundI32(hdr, key);
        if (y == hdr || key < GB_FIELD(std::int32_t, y, 0x20)) return 0;
    }
    std::int32_t keyCopy = key;                          // [rsp+0x4c]
    std::int32_t time = F<std::int32_t>(self, 0x1cc);    // [rsp+0x48]
    const char* names[18];                               // [rsp+0x160]
    ActionClosure clo{self, &keyCopy, names, &time};     // [rsp+0x70]

    char* y = LowerBoundI32(hdr, key);
    if (y == hdr || key < GB_FIELD(std::int32_t, y, 0x20))
        sub_140b99a80(GB_GP(const char, 0x140bb0bab));  // "map::at"
    const std::uint16_t item = GB_FIELD(std::uint16_t, y, 0x36);

    names[0] = GB_G(const char*, 0x140bb5200);   // "/dance"
    names[1] = GB_GP(const char, 0x140bb212a);   // "/shower"
    names[2] = GB_G(const char*, 0x140bb5208);   // "/rolleyes"
    names[3] = GB_GP(const char, 0x140bb213c);   // "/furious"
    names[4] = GB_G(const char*, 0x140bb5210);   // "/sleep"
    names[5] = GB_GP(const char, 0x140bb2145);   // "/omg"
    names[6] = GB_G(const char*, 0x140bb5218);   // "/yes"
    names[7] = GB_GP(const char, 0x140bb214f);   // "/idk"
    names[8] = GB_G(const char*, 0x140bb5220);   // "/fold"
    names[9] = GB_GP(const char, 0x140bb215a);   // "/no"
    names[10] = GB_G(const char*, 0x140bb51f0);  // ":P"
    names[11] = GB_GP(const char, 0x140bb215e);  // "/fp"
    names[12] = GB_G(const char*, 0x140bb5228);  // "/wave"
    names[13] = GB_GP(const char, 0x140bb216b);  // "/love"
    names[14] = GB_G(const char*, 0x140bb5230);  // "/lol"
    names[15] = GB_GP(const char, 0x140bb2176);  // "/troll"
    names[16] = GB_G(const char*, 0x140bb51f8);  // "/cheer"
    names[17] = GB_GP(const char, 0x140bb215e);  // "/fp"
    std::uint32_t emotions[18];                  // [rsp+0xb0]
    std::memcpy(emotions, GB_GP(const char, 0x140bb51b0), 64);
    emotions[16] = 0xc;
    emotions[17] = 0xf;

    if (state == 0) {
        std::uint32_t out3[3];
        if (sub_140204c50(self + 0x2220, key, out3,
                          reinterpret_cast<RawString*>(self + 0x11488)) != 0) {
            sub_1402ce540(self + 0xc038);
            sub_1402fa1e0(self + 0xc778);
            sub_140048230(&clo);
        }
        return 0;
    }

    const std::uint32_t elapsed =
        static_cast<std::uint32_t>(time) - F<std::uint32_t>(self, 0x11478);
    if (elapsed > 0x1770) {
        sub_1400419e0(self, &keyCopy, GB_GP(const char, 0x140bb2184));
        return 0xffffffffu;
    }

    if (state == 3) {
        RawString s[3];
        for (int i = 0; i < 3; ++i) InitEmpty(&s[i]);
        {
            Str3Guard guard{s, 3};
            std::uint32_t out3[3];
            if (sub_140204c50(self + 0x2220, key, out3, s) != 0) {
                bool same = false;
                std::uint64_t n = s[0].n;
                if (F<std::uint64_t>(self, 0x11490) == n &&
                    (n == 0 || std::memcmp(s[0].p, F<char*>(self, 0x11488), n) == 0)) {
                    n = s[1].n;
                    if (n == F<std::uint64_t>(self, 0x114b0) &&
                        (n == 0 || std::memcmp(s[1].p, F<char*>(self, 0x114a8), n) == 0)) {
                        n = s[2].n;
                        if (n == F<std::uint64_t>(self, 0x114d0) &&
                            (n == 0 || std::memcmp(s[2].p, F<char*>(self, 0x114c8), n) == 0))
                            same = true;
                    }
                }
                if (same) {
                    bool expire = true;
                    char* h = self + 0x3d08;
                    if (MapRoot(h) != nullptr) {
                        const std::int32_t k = keyCopy;
                        char* m = LowerBoundI32(h, k);
                        if (m != h && !(GB_FIELD(std::int32_t, m, 0x20) > k) &&
                            GB_FIELD(std::uint8_t, m, 0x9c) != 0)
                            expire = false;
                    }
                    if (expire) {
                        sub_1402ce470(self + 0xc038);
                        F<std::uint32_t>(self, 0x11470) = 5;
                        F<std::int32_t>(self, 0x11478) = time;
                    }
                }
            }
            guard.count = 0;
        }
        for (int i = 2; i >= 0; --i) sub_140acf650(&s[i]);
        return 0;
    }

    if (state > 3) {
        if (state != 5) return 0;
        if (elapsed <= 0x257) return 0;
        sub_140305160(GB_GP(const char, 0x140bb22a8), static_cast<std::uint32_t>(item == 0x6f4));
        F<std::uint32_t>(self, 0x11470) = 4;
        return 1;
    }

    if (state != 1) {
        // state 2: wait for the server's wave response
        char* h = self + 0x2a10;
        if (MapRoot(h) == nullptr) return 0;
        char* m = LowerBoundI32(h, key);
        if (m == h) return 0;
        if (GB_FIELD(std::int32_t, m, 0x20) > key) return 0;
        std::uint32_t rec[6];
        std::memcpy(rec, m + 0x24, 24);
        if (F<std::uint32_t>(self, 0x1147c) >= rec[0]) return 0;
        if (rec[1] == 7) {
            F<std::uint32_t>(self, 0x11470) = 3;
            F<std::int32_t>(self, 0x11478) = time;
            return 0;
        }
        sub_1400419e0(self, &keyCopy, GB_GP(const char, 0x140bb228b));
        return 0xffffffffu;
    }

    // state 1: verify the creator/emotion of the last action, send the next
    std::uint32_t rec[6] = {0, 0, 0, 0, 0, 0};
    {
        char* h = self + 0x2a10;
        if (MapRoot(h) != nullptr) {
            char* m = LowerBoundI32(h, key);
            if (m != h && !(key < GB_FIELD(std::int32_t, m, 0x20))) std::memcpy(rec, m + 0x24, 24);
        }
    }
    const std::uint32_t creator = rec[0];
    if (F<std::uint32_t>(self, 0x1147c) == creator) return 0;
    std::uint32_t sum = 0;
    {
        char* h = self + 0x29e0;
        if (MapRoot(h) == nullptr) return 0;
        char* m = LowerBoundI32(h, key);
        if (m == h) return 0;
        if (key < GB_FIELD(std::int32_t, m, 0x20)) return 0;
        char* it = GB_FIELD(char*, m, 0x40);
        char* end = m + 0x30;
        if (it == end) return 0;
        do {
            sum += GB_FIELD(std::uint32_t, it, 0x24);
            it = sub_140aec260(it);
        } while (end != it);
    }
    if (F<std::uint32_t>(self, 0x11480) >= sum) return 0;

    std::uint32_t step = F<std::uint32_t>(self, 0x11474);
    const std::uint32_t want = emotions[step];
    if (want != 0 && want != rec[1]) {
        sub_1400419e0(self, &keyCopy, GB_GP(const char, 0x140bb21a2));
        return 0xffffffffu;
    }

    bool simple;  // advance without the >17 tail check
    if (step == 10 || step == 13 || step - 14 <= 1) {
        std::uint32_t expect[4];
        expect[0] = 0;
        expect[1] = 14;
        expect[2] = 8;
        expect[3] = 15;
        const std::uint32_t e = (step == 10) ? 3u : expect[step - 12];
        if (rec[2] != e) {
            sub_1400419e0(self, &keyCopy, GB_GP(const char, 0x140bb21b9));
            return 0xffffffffu;
        }
        if (rec[3] != 0) {
            sub_1400419e0(self, &keyCopy, GB_GP(const char, 0x140bb21d8));
            return 0xffffffffu;
        }
        simple = true;
    } else if ((step & 0xfffffffbu) == 0) {
        if (rec[3] != 1) {
            sub_1400419e0(self, &keyCopy, GB_GP(const char, 0x140bb21d8));
            return 0xffffffffu;
        }
        simple = true;
    } else {
        if (item == 0x6f4 && (step == 11 || step == 17)) {
            if (rec[3] != 6) {
                sub_1400419e0(self, &keyCopy, GB_GP(const char, 0x140bb21d8));
                return 0xffffffffu;
            }
            if (rec[4] != 2 || rec[5] != 2 || sub_14021bfd0(self + 0x2220) == 0) {
                sub_1400419e0(self, &keyCopy, GB_GP(const char, 0x140bb2201));
                return 0xffffffffu;
            }
            RawString expectSound;  // [rsp+0x90]
            RawString scratch;      // [rsp+0x100], also the allocator slot
            if (step == 0x11) {
                sub_140075c40(&expectSound, GB_GP(const char, 0x140bb221b), &scratch);
            } else {
                const std::uint64_t n = F<std::uint64_t>(self, 0x11490);
                if (n != 0) {
                    expectSound.p = expectSound.buf;
                    sub_1400883a0(&expectSound, F<const char*>(self, 0x11488), n);
                } else {
                    sub_140075c40(&expectSound, GB_GP(const char, 0x140bb222a), &scratch);
                }
            }
            std::uint64_t pos;
            {
                StrGuard eg{&expectSound, true};
                sub_14021c010(&scratch, self + 0x2220);
                {
                    StrGuard sg{&scratch, true};
                    pos = sub_140a3ac60(&scratch, expectSound.p, 0, expectSound.n);
                    sg.armed = false;
                }
                sub_140acf650(&scratch);
                if (pos == ~std::uint64_t{0})
                    sub_1400419e0(self, &keyCopy, GB_GP(const char, 0x140bb2238));
                eg.armed = false;
            }
            sub_140acf650(&expectSound);
            if (pos == ~std::uint64_t{0}) return 0xffffffffu;
            step = F<std::uint32_t>(self, 0x11474);
        } else if (rec[3] != 0) {
            sub_1400419e0(self, &keyCopy, GB_GP(const char, 0x140bb21d8));
            return 0xffffffffu;
        }
        simple = false;
    }

    const std::uint32_t next = step + 1;
    F<std::uint32_t>(self, 0x11474) = next;
    if (simple || next <= 0x11) {
        sub_140048230(&clo);
        return 0;
    }

    // all 18 actions done: weapon sfx, then send a real /wave to the server
    Zero12 z{0, 0};  // [rsp+0x90]
    RawString s;     // [rsp+0x100]
    char alloc;      // [rsp+0x47]
    sub_140075c40(&s, GB_GP(const char, 0x140bb15da), &alloc);  // "OnWepSfx"
    {
        StrGuard sg{&s, true};
        sub_140157260(self + 0xdc00, static_cast<std::uint32_t>(keyCopy), &s, &z,
                      reinterpret_cast<RawString*>(self + 0x11488));
        sg.armed = false;
    }
    sub_140acf650(&s);
    F<std::uint32_t>(self, 0x1147c) = creator;
    sub_140075c40(&s, GB_GP(const char, 0x140bb225c), &z);  // "action|input\ntext|/wave\n"
    std::uint8_t sent;
    {
        StrGuard sg{&s, true};
        sent = sub_140002380(self + 0xdc00, &s);
        sg.armed = false;
    }
    sub_140acf650(&s);
    if (sent == 0) {
        sub_1400419e0(self, &keyCopy, GB_GP(const char, 0x140bb2275));
        return 0xffffffffu;
    }
    F<std::uint32_t>(self, 0x11470) = 2;
    F<std::int32_t>(self, 0x11478) = time;
    return 0;
}

}  // namespace gt::testharness

GB_HOOK(0x140046ad0, gt::testharness::GrowBeatsDanceSleep)
GB_HOOK(0x140048230, gt::testharness::SendNextAction)
GB_HOOK(0x1400486f0, gt::testharness::OriginalActionRpcDriver)
