// Batch gt-0011 (batch index 10): offline verification harness code of the
// native movement/clothing tests plus small helper lambdas and destructors.
// Translated 1:1 from text/chunks/14002eb80.asm (Hex-Rays used as a hint
// only; it collapses the lambda captures and the per-path failure strings).
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
[[noreturn]] void sub_140b99a80(const char* what);  // std::__throw_out_of_range
std::uint64_t sub_140305160(const char* fmt, ...);  // log
std::uint64_t sub_1405c0d60(const char* fmt, ...);  // failure log
std::uint64_t sub_140af1ff0(void* p, std::uint64_t size);  // operator delete(void*, size_t)
std::uint64_t sub_1402cdf80(void* result_xy, void* base, std::uint64_t index);
std::uint64_t sub_140061ac0(void* obj, float x, float y);
std::uint64_t sub_1405d3270(int phase, float x, float y, int flags);
std::uint64_t sub_1405faaa0(void* result_xy, void* src);
std::uint64_t sub_1405fa930(void* result_xy, void* src);
std::uint32_t sub_1401be5f0(void* self, std::uint32_t id);
std::uint32_t sub_1401be680(void* self, std::uint32_t id);
std::uint64_t sub_14006c980(void* obj);
std::uint64_t sub_14006c810(void* obj);
std::uint64_t sub_14006c8d0(void* obj);
std::uint64_t sub_14006c750(void* obj, std::uint32_t flags);
std::uint64_t sub_140072850(void* obj, std::int32_t mode);
void* sub_1400786b0(void* table, std::uint32_t id);
std::uint64_t sub_14002dbf0(void* obj, std::uint32_t stage, std::uint32_t held);
std::uint64_t sub_140031100(void* obj, std::uint32_t stage, std::uint32_t held);
std::uint64_t sub_14002eb80(void* obj, std::uint32_t stage, std::uint32_t held);
std::uint64_t sub_140036b40(void* closure, const char* what);
std::uint64_t sub_140036d60(void* closure, std::uint32_t id);
std::uint64_t sub_140036e20(void* closure);
std::uint64_t sub_140036ef0(void* closure, std::uint32_t id);
void** sub_1402397d0(void* map, std::uint32_t id);
std::uint32_t sub_14073e870(void* p);
std::uint32_t sub_1407ca770(void* p, std::uint32_t off);
std::uint64_t sub_1402ce160(void* result_xy, void* base);
std::uint64_t sub_1400ed070(float x, float y, int flags);
std::uint64_t sub_1400ed0b0(void* obj, float x, float y);
std::uint64_t sub_140073cd0(void* obj);
char* getenv(const char* name);
std::uint64_t sub_140207a20(void* result, void* base, std::uint32_t id);
std::uint64_t sub_140207bb0(void* result, void* base, std::uint32_t id);
std::uint64_t sub_140002440(void* result, void* base, std::uint32_t id);
char* sub_140008d50();
std::uint32_t sub_1405ccfa0(std::uint32_t flag);
}

namespace gt::testharness {

namespace {

struct Vec2 {
    float x, y;
};

template <class T>
T& F(const void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

// Inlined std::map<int, T>::at lookup (rb-tree header at `hdr`, root at
// hdr+8, node: left +0x10, right +0x18, key +0x20).  Throws "map::at"
// through the original __throw_out_of_range with the caller's literal.
char* MapAtInt(char* hdr, std::int32_t key, const char* what) {
    char* n = F<char*>(hdr, 0x8);
    if (!n) sub_140b99a80(what);
    char* y = hdr;
    while (n) {
        if (key > F<std::int32_t>(n, 0x20)) {
            n = F<char*>(n, 0x18);
        } else {
            y = n;
            n = F<char*>(n, 0x10);
        }
    }
    if (y == hdr || key < F<std::int32_t>(y, 0x20)) sub_140b99a80(what);
    return y;
}

// upper_bound(50) on a std::map<unsigned, ...> starting at `n`.
char* UpperBound50(char* n, char* hdr) {
    char* y = hdr;
    while (n) {
        if (F<std::uint32_t>(n, 0x20) <= 0x32u) {
            n = F<char*>(n, 0x18);
        } else {
            y = n;
            n = F<char*>(n, 0x10);
        }
    }
    return y;
}

// Capture block of the jump-test failure lambda (0x140036b40).
struct JumpFailClosure {
    std::uint32_t* tick;    // +0x00
    char* obj;              // +0x08
    char* player;           // +0x10
    std::uint32_t* stage;   // +0x18
};

}  // namespace

// 0x140036b40: failure reporter lambda of the clothing jump test.
std::uint64_t JumpTestFail(JumpFailClosure* c, const char* what) {
    char* p = c->player;
    std::uint32_t tick = *c->tick;
    sub_140305160(GB_GP(const char, 0x140bacf20), tick - F<std::uint32_t>(c->obj, 0xb38), tick,
                  static_cast<double>(F<float>(p, 0x28)), static_cast<double>(F<float>(p, 0x2c)),
                  static_cast<double>(F<float>(p, 0xd0)), static_cast<double>(F<float>(p, 0xd4)),
                  static_cast<std::uint32_t>(F<std::uint8_t>(p, 0x2c9)));
    char* obj = c->obj;
    char* it = F<char*>(obj, 0xebb0);
    char* end = F<char*>(obj, 0xebb8);
    std::uint32_t item = F<std::uint32_t>(obj, 0xdd0);
    std::uint32_t bag = 0xff;
    for (; it != end; it += 4) {
        if (static_cast<std::uint32_t>(F<std::uint16_t>(it, 0)) == item) {
            bag = F<std::uint8_t>(it, 3);
            break;
        }
    }
    char* hdr = obj + 0x3d38;
    char* pl = c->player;
    std::uint32_t id18 = F<std::uint16_t>(pl, 0x18);
    std::int32_t key = F<std::int32_t>(pl, 0x20);
    char* n1 = MapAtInt(hdr, key, GB_GP(const char, 0x140bacf72));
    std::uint32_t back = F<std::uint8_t>(F<char*>(F<char*>(n1, 0x28), 0x12b8), 0x174);
    char* n2 = MapAtInt(hdr, key, GB_GP(const char, 0x140bacf72));
    return sub_140305160(GB_GP(const char, 0x140bacf80), *c->stage, F<std::uint32_t>(obj, 0xb34), what,
                         F<std::uint32_t>(pl, 0x90), F<std::uint32_t>(pl, 0x32c),
                         F<std::uint32_t>(F<char*>(F<char*>(n2, 0x28), 0x12b8), 0xa8), back, id18,
                         item, bag);
}

// 0x140036d60: lambda: find `id` in the u16-keyed vector (4-byte entries) of
// **holder and, when found, move the object to that entry's point.
// Returns the original's rax in every path.
std::uint64_t MoveToEntryById(void** cap, std::uint32_t id) {
    char* holder = static_cast<char*>(cap[0]);
    char* data = F<char*>(holder, 0x8);
    std::uint64_t bytes = static_cast<std::uint64_t>(F<char*>(holder, 0x10) - data);
    if (bytes == 0) return reinterpret_cast<std::uint64_t>(holder);
    std::uint64_t count = static_cast<std::uint64_t>(static_cast<std::int64_t>(bytes) >> 2);
    std::uint64_t idx = 0;
    while (static_cast<std::uint32_t>(F<std::uint16_t>(data, idx * 4)) != id) {
        idx = static_cast<std::uint32_t>(idx + 1);
        if (idx >= count) return idx;
    }
    Vec2 pt;
    sub_1402cdf80(&pt, static_cast<char*>(cap[1]) + 0xc038, idx);
    float x = pt.x, y = pt.y;
    sub_140061ac0(cap[1], x, y);
    F<std::uint8_t>(cap[1], 0x11448) = 0;
    return sub_1405d3270(1, x, y, 0);
}

// 0x140036e20: lambda: move the object to a point derived from two linked
// objects (+0xc2a8 optional, +0xc2c0).
std::uint64_t MoveToLinkedPoint(void** cap) {
    char* o = static_cast<char*>(cap[0]);
    Vec2 a;
    float y;
    void* first = F<void*>(o, 0xc2a8);
    if (first) {
        sub_1405faaa0(&a, first);
        y = a.y;
    } else {
        y = 0.0f;
    }
    sub_1405fa930(&a, F<void*>(o, 0xc2c0));
    float t = GB_G(const float, 0x140bb0a70) * a.y;
    Vec2 b;
    y = y - t;
    sub_1405faaa0(&b, F<void*>(o, 0xc2c0));
    y = y + b.y;
    float x = 0.0f + b.x;
    sub_140061ac0(cap[0], x, y);
    F<std::uint8_t>(cap[0], 0x11448) = 0;
    return sub_1405d3270(1, x, y, 0);
}

// 0x140036ef0: lambda: item check against the per-item table at 0x140bb0980.
// rax: 0 on every rejection, else eax of sub_1401be680 with al = (eax != 0).
std::uint64_t ItemPairCheck(void** cap, std::int32_t id) {
    char* o = static_cast<char*>(cap[0]);
    if (id != F<std::int32_t>(o, 0xebec)) return 0;
    std::int32_t* v = static_cast<std::int32_t*>(cap[1]);
    if (v[0] != id) return 0;
    if (v[1] != id) return 0;
    if (v[2] == 0) return 0;
    std::uint32_t rel = static_cast<std::uint32_t>(id - 0x13d6);
    std::uint32_t want = static_cast<std::uint32_t>(v[3]);
    std::uint32_t expect = 0;
    if (rel <= 0x76) expect = GB_GP(const std::uint8_t, 0x140bb0980)[rel];
    if (want != expect) return 0;
    if (sub_1401be5f0(o + 0x2220, want) == 0) return 0;
    std::uint32_t r = sub_1401be680(o + 0x2220, want);
    return (r & 0xffffff00u) | (r != 0 ? 1u : 0u);
}

// 0x140036f80: failure lambda of the controller 4260 test.
std::uint64_t Controller4260Fail(void** cap, const char* what) {
    sub_14006c980(cap[0]);
    sub_14006c810(cap[0]);
    char* p = static_cast<char*>(cap[2]);
    return sub_1405c0d60(GB_GP(const char, 0x140bacff0), *static_cast<std::uint32_t*>(cap[1]),
                         F<std::uint32_t>(cap[0], 0xd20), static_cast<double>(F<float>(p, 0x28)),
                         static_cast<double>(F<float>(p, 0xd0)), what);
}

// 0x140036ff0: failure lambda of the surf test.
std::uint64_t SurfFail(void** cap, const char* what) {
    sub_14006c980(cap[0]);
    sub_14006c810(cap[0]);
    sub_14006c8d0(cap[0]);
    char* p = static_cast<char*>(cap[2]);
    char* s3 = static_cast<char*>(cap[3]);
    std::uint32_t* s4 = static_cast<std::uint32_t*>(cap[4]);
    return sub_1405c0d60(GB_GP(const char, 0x140bad030), *static_cast<std::uint32_t*>(cap[1]),
                         F<std::uint32_t>(cap[0], 0xd44), what, static_cast<double>(F<float>(p, 0x28)),
                         static_cast<double>(F<float>(p, 0x2c)), static_cast<double>(F<float>(p, 0xd0)),
                         static_cast<double>(F<float>(p, 0xd4)), F<std::uint32_t>(s3, 0xc),
                         F<std::uint32_t>(s3, 0x10), s4[2], s4[1],
                         *static_cast<std::uint32_t*>(cap[5]) - s4[0]);
}

namespace {
void DestroyTestState(char* self) {
    char* p = F<char*>(self, 0x298);
    if (p) sub_140af1ff0(p, static_cast<std::uint64_t>(F<char*>(self, 0x2a8) - p));
    p = F<char*>(self, 0x240);
    if (p) sub_140af1ff0(p, static_cast<std::uint64_t>(F<char*>(self, 0x250) - p));
    p = F<char*>(self, 0x1e8);
    if (p) sub_140af1ff0(p, static_cast<std::uint64_t>(F<char*>(self, 0x1f8) - p));
    p = F<char*>(self, 0x58);
    if (p != self + 0x68) sub_140af1ff0(p, F<std::uint64_t>(self, 0x68) + 1);
    p = F<char*>(self, 0x38);
    if (p != self + 0x48) sub_140af1ff0(p, F<std::uint64_t>(self, 0x48) + 1);
}
}  // namespace

// 0x1400370c0: destructor (three vectors, two std::strings).
void TestStateDtor(char* self) { DestroyTestState(self); }

// 0x140037160: deleting destructor (object size 0x350).
void TestStateDeletingDtor(char* self) {
    DestroyTestState(self);
    sub_140af1ff0(self, 0x350);
}

// 0x140037200: failure lambda of the held controller test.
std::uint64_t HeldControllerFail(void** cap, const char* what) {
    sub_14006c980(cap[0]);
    sub_14006c810(cap[0]);
    sub_14006c750(cap[0], 0x400000e2);
    return sub_1405c0d60(GB_GP(const char, 0x140bad090), *static_cast<std::uint32_t*>(cap[1]),
                         F<std::uint32_t>(cap[0], 0xd04), F<std::uint32_t>(cap[2], 0x334), what);
}

// 0x140037260: per-tick driver of the native clothing jump test; dispatches
// other item ids to their own test drivers.
std::uint64_t ClothingJumpTestTick(char* obj, std::uint32_t stage, bool held) {
    std::uint32_t item = F<std::uint32_t>(obj, 0xdd0);
    if (item == 0xc22 || item == 0x149e) return sub_140031100(obj, stage, held);
    if (item == 0x12d4) return sub_14002eb80(obj, stage, held);
    if (item == 0x48e || item == 0x68a || (item & 0xfffffff7u) == 0xc20 ||
        ((item - 0x78e) & 0xfffffffdu) == 0)
        return sub_14002dbf0(obj, stage, held);
    if (item != 0x9c && item != 0x15e && item != 0x688) return 1;

    std::uint32_t stage_slot = stage;  // the lambda captures its address
    std::uint32_t tick;
    std::uint32_t elapsed;
    char* p;
    JumpFailClosure fail;
    if (F<std::uint32_t>(obj, 0xb30) == stage) {
        if (F<std::uint32_t>(obj, 0xb34) == 8) return 1;
        p = static_cast<char*>(sub_1400786b0(obj + 0xed70, F<std::uint32_t>(obj, 0xedb8)));
        tick = F<std::uint32_t>(obj, 0x1cc);
        fail = {&tick, obj, p, &stage_slot};
        elapsed = tick - F<std::uint32_t>(obj, 0xb38);
        F<std::uint32_t>(obj, 0xdcc) = tick;
        if (elapsed > 0x1f40) {
            sub_140036b40(&fail, GB_GP(const char, 0x140bad0cb));
            return 0xffffffffu;
        }
    } else {
        elapsed = 0;
        p = static_cast<char*>(sub_1400786b0(obj + 0xed70, F<std::uint32_t>(obj, 0xedb8)));
        tick = F<std::uint32_t>(obj, 0x1cc);
        fail = {&tick, obj, p, &stage_slot};
        F<std::uint32_t>(obj, 0xb30) = stage;
        F<std::uint32_t>(obj, 0xb34) = 0;
        F<std::uint32_t>(obj, 0xb38) = tick;
        F<std::uint32_t>(obj, 0xdcc) = tick;
    }

    std::uint32_t extra = 0;
    if (held) extra = (F<std::uint8_t>(p, 0x90) >> 1) & 1;

    char* node = MapAtInt(obj + 0x3d38, F<std::int32_t>(p, 0x20), GB_GP(const char, 0x140bacf72));
    char* st = F<char*>(F<char*>(node, 0x28), 0x12b8);
    std::uint32_t count = F<std::uint32_t>(st, 0xa8);
    std::uint8_t f174 = F<std::uint8_t>(st, 0x174);
    std::uint8_t fdd = F<std::uint8_t>(st, 0xdd);
    std::uint8_t f108 = F<std::uint8_t>(st, 0x108);

    const char* why;
    std::uint32_t phase = F<std::uint32_t>(obj, 0xb34);
    switch (phase) {
        case 0: {
            if (F<std::uint8_t>(p, 0x2c9) == 0) return 0;
            std::uint32_t flags = F<std::uint32_t>(p, 0x90);
            if (held) {
                if ((flags & 2) == 0) return 0;
            } else {
                if ((flags & 2) != 0) return 0;
            }
            sub_14006c8d0(obj);
            F<std::uint32_t>(obj, 0xb3c) = F<std::uint32_t>(p, 0x32c);
            sub_140072850(obj, 0x20);
            F<std::uint32_t>(obj, 0xb34) = 1;
            F<std::uint32_t>(obj, 0xb38) = tick;
            return 0;
        }
        case 1:
            if (elapsed <= 0xc7) return 0;
            why = GB_GP(const char, 0x140bad128);
            if (F<std::uint8_t>(p, 0x2c9) != 0) break;
            if (F<std::uint32_t>(obj, 0xb3c) + 1 != F<std::uint32_t>(p, 0x32c) || count != 1) break;
            if ((f108 | fdd) != 0) break;
            sub_140305160(GB_GP(const char, 0x140bad0e8), stage, F<const char*>(obj, 0x3c80),
                          F<std::uint32_t>(obj, 0x3c7c));
            sub_14006c8d0(obj);
            sub_140072850(obj, 0x20);
            F<std::uint32_t>(obj, 0xb34) = 2;
            F<std::uint32_t>(obj, 0xb38) = tick;
            return 0;
        case 2:
            if (elapsed <= 0xc7) return 0;
            why = GB_GP(const char, 0x140bad150);
            if (F<std::uint32_t>(p, 0x32c) != extra + F<std::uint32_t>(obj, 0xb3c) + 1) break;
            if ((fdd | f174 | f108) != 0) break;
            if (extra + 1 != count) break;
            sub_14006c8d0(obj);
            sub_140072850(obj, 0x20);
            F<std::uint32_t>(obj, 0xb34) = 3;
            F<std::uint32_t>(obj, 0xb38) = tick;
            return 0;
        case 3:
            if (elapsed <= 0x63) return 0;
            why = GB_GP(const char, 0x140bad188);
            if (F<std::uint32_t>(p, 0x32c) != F<std::uint32_t>(obj, 0xb3c) + extra + 1) break;
            sub_14006c8d0(obj);
            F<std::uint32_t>(obj, 0xb34) = 4;
            F<std::uint32_t>(obj, 0xb38) = tick;
            return 0;
        case 4:
            if (F<std::uint8_t>(p, 0x2c9) == 0) return 0;
            why = GB_GP(const char, 0x140bad1a8);
            if (f174 != static_cast<std::uint8_t>(extra)) break;
            if (count != 0) break;
            F<std::uint32_t>(obj, 0xb3c) = F<std::uint32_t>(p, 0x32c);
            sub_140072850(obj, 0x20);
            F<std::uint32_t>(obj, 0xb34) = 5;
            F<std::uint32_t>(obj, 0xb38) = tick;
            return 0;
        case 5:
            if (elapsed <= 0xc7) return 0;
            why = GB_GP(const char, 0x140bad1d1);
            if (F<std::uint8_t>(p, 0x2c9) != 0) break;
            if (F<std::uint32_t>(p, 0x32c) != F<std::uint32_t>(obj, 0xb3c) + 1) break;
            sub_14006c8d0(obj);
            sub_140072850(obj, 0x20);
            F<std::uint32_t>(obj, 0xb34) = 6;
            F<std::uint32_t>(obj, 0xb38) = tick;
            return 0;
        case 6:
            if (elapsed <= 0xc7) return 0;
            why = GB_GP(const char, 0x140bad1ed);
            if (F<std::uint32_t>(p, 0x32c) != extra + F<std::uint32_t>(obj, 0xb3c) + 1) break;
            if (extra + 1 != count) break;
            sub_14006c8d0(obj);
            F<std::uint32_t>(obj, 0xb34) = 7;
            F<std::uint32_t>(obj, 0xb38) = tick;
            return 0;
        case 7: {
            if (F<std::uint8_t>(p, 0x2c9) == 0) return 0;
            if (held && F<std::uint16_t>(p, 0x18) == 0xc28) {
                why = GB_GP(const char, 0x140bad208);
                char* hdr = obj + 0x3488;
                char* root = F<char*>(obj, 0x3490);
                if (!root) break;
                char* n = UpperBound50(root, hdr);
                if (n == hdr) break;
                if (F<std::uint32_t>(n, 0x20) > 0x33u) break;
                if (F<std::uint32_t>(n, 0x24) == 0) break;
                char* m = UpperBound50(root, hdr);
                std::uint32_t draws = 0;
                if (m != hdr && F<std::uint32_t>(m, 0x20) <= 0x33u) draws = F<std::uint32_t>(m, 0x24);
                sub_140305160(GB_GP(const char, 0x140bad240), stage, draws);
                item = F<std::uint32_t>(obj, 0xdd0);
            }
            sub_140305160(GB_GP(const char, 0x140bad2a0), item, stage, static_cast<std::uint32_t>(held),
                          extra);
            F<std::uint32_t>(obj, 0xb34) = 8;
            F<std::uint32_t>(obj, 0xb38) = tick;
            return 1;
        }
        default:
            return phase == 8 ? 1 : 0;
    }
    sub_140036b40(&fail, why);
    return 0xffffffffu;
}

// 0x1400385d0: find `id` in the u16-keyed vector (4-byte entries) of `vec`
// and move **holder to that entry's point; 1 when found, else 0.
std::uint64_t MoveToEntryById2(char* vec, void** holder, char* base, std::uint32_t id) {
    char* begin = F<char*>(vec, 0x8);
    char* end = F<char*>(vec, 0x10);
    char* it = begin;
    for (; it != end; it += 4) {
        if (static_cast<std::uint32_t>(F<std::uint16_t>(it, 0)) == id) break;
    }
    if (it == end) return 0;
    Vec2 pt;
    sub_1402cdf80(&pt, base + 0xc038, static_cast<std::uint64_t>((it - begin) >> 2));
    float x = pt.x, y = pt.y;
    sub_140061ac0(*holder, x, y);
    F<std::uint8_t>(*holder, 0x11448) = 0;
    sub_1405d3270(1, x, y, 0);
    return 1;
}

// 0x1400386f0: destructor (three vectors).
void ThreeVectorDtor(char* self) {
    char* p = F<char*>(self, 0x1b8);
    if (p) sub_140af1ff0(p, static_cast<std::uint64_t>(F<char*>(self, 0x1c8) - p));
    p = F<char*>(self, 0x160);
    if (p) sub_140af1ff0(p, static_cast<std::uint64_t>(F<char*>(self, 0x170) - p));
    p = F<char*>(self, 0x108);
    if (p) sub_140af1ff0(p, static_cast<std::uint64_t>(F<char*>(self, 0x118) - p));
}

namespace {
inline void Z16(char* b, std::uintptr_t off) {
    F<std::uint64_t>(b, off) = 0;
    F<std::uint64_t>(b, off + 8) = 0;
}
}  // namespace

// 0x140038760: constructor (vtable from the pointer at 0x140d08290 + 0x10,
// "us" locale string, zeroed state).  Stores follow the original order
// because several of them overlap.  rax = 0x100 on return.
std::uint64_t TestObjectCtor(char* s) {
    F<std::uint16_t>(s, 0x1e) = 0;
    F<std::uint32_t>(s, 0x8) = 0xffffffffu;
    F<std::uint16_t>(s, 0x1c) = 0;
    F<char*>(s, 0x0) = GB_G(char*, 0x140d08290) + 0x10;
    F<char*>(s, 0x38) = s + 0x48;
    F<char*>(s, 0x58) = s + 0x68;
    F<std::uint16_t>(s, 0x68) = 0x7375;
    F<std::uint64_t>(s, 0x78) = 0xffffffff00000000ull;
    F<std::uint64_t>(s, 0x80) = 0xffffffffull;
    F<std::uint64_t>(s, 0x20) = 0xffffffffffffffffull;
    F<std::uint8_t>(s, 0x48) = 0;
    F<std::uint64_t>(s, 0x40) = 0;
    F<std::uint8_t>(s, 0x6a) = 0;
    F<std::uint64_t>(s, 0x60) = 2;
    F<std::uint64_t>(s, 0x8c) = 0;
    F<std::uint64_t>(s, 0xc4) = 0;
    F<std::uint16_t>(s, 0x88) = 0;
    F<std::uint16_t>(s, 0xcc) = 0;
    Z16(s, 0xc);
    Z16(s, 0x28);
    Z16(s, 0x94);
    Z16(s, 0xa4);
    Z16(s, 0xb4);
    Z16(s, 0xd0);
    Z16(s, 0x15c);
    Z16(s, 0x16c);
    Z16(s, 0x17c);
    Z16(s, 0x18c);
    for (std::uint32_t i = 0; i < 0x80; i += 0x40) {
        Z16(s, i + 0xe0);
        Z16(s, i + 0xf0);
        Z16(s, i + 0x100);
        Z16(s, i + 0x110);
    }
    F<std::uint64_t>(s, 0x1a0) = 0;
    F<char*>(s, 0x1e0) = s + 0x1a8;
    F<char*>(s, 0x238) = s + 0x200;
    F<char*>(s, 0x290) = s + 0x258;
    F<std::uint64_t>(s, 0x1d8) = 0;
    F<std::uint64_t>(s, 0x1e8) = 0;
    F<std::uint64_t>(s, 0x1f0) = 0;
    F<std::uint64_t>(s, 0x1f8) = 0;
    F<std::uint64_t>(s, 0x230) = 0;
    F<std::uint64_t>(s, 0x240) = 0;
    F<std::uint64_t>(s, 0x248) = 0;
    F<std::uint64_t>(s, 0x250) = 0;
    F<std::uint64_t>(s, 0x288) = 0;
    F<std::uint64_t>(s, 0x298) = 0;
    F<std::uint64_t>(s, 0x2a0) = 0;
    F<std::uint64_t>(s, 0x2a8) = 0;
    F<std::uint64_t>(s, 0x2b0) = 0;
    F<std::uint16_t>(s, 0x2b8) = 0;
    F<std::uint16_t>(s, 0xe0) = 0xbb64;
    F<std::uint8_t>(s, 0xe2) = 0x51;
    Z16(s, 0x1a8);
    Z16(s, 0x1b8);
    Z16(s, 0x1c8);
    Z16(s, 0x200);
    Z16(s, 0x210);
    Z16(s, 0x220);
    Z16(s, 0x258);
    Z16(s, 0x268);
    Z16(s, 0x278);
    Z16(s, 0x155);
    Z16(s, 0x165);
    Z16(s, 0x175);
    Z16(s, 0x185);
    for (std::uint32_t i = 0; i < 0x80; i += 0x40) {
        Z16(s, i + 0xe4);
        Z16(s, i + 0xf4);
        Z16(s, i + 0x104);
        Z16(s, i + 0x114);
    }
    F<std::uint64_t>(s, 0x2c0) = 0;
    F<std::uint16_t>(s, 0x2c8) = 0x100;
    F<std::uint8_t>(s, 0x2ca) = 0;
    F<std::uint32_t>(s, 0x2cc) = 0;
    F<std::uint8_t>(s, 0x2d0) = 0;
    F<std::uint32_t>(s, 0x2d4) = 0;
    F<std::uint16_t>(s, 0x2d8) = 0;
    F<std::uint8_t>(s, 0x2da) = 0;
    F<std::uint64_t>(s, 0x2dc) = 0;
    F<std::uint8_t>(s, 0x2f4) = 0;
    F<std::uint64_t>(s, 0x308) = 0xffffffffffffffffull;
    F<std::uint32_t>(s, 0x310) = 0;
    F<std::uint64_t>(s, 0x314) = 0;
    F<std::uint64_t>(s, 0x31c) = 0;
    F<std::uint64_t>(s, 0x324) = 0;
    F<std::uint64_t>(s, 0x33c) = 0xffffffffffffffffull;
    F<std::uint64_t>(s, 0x344) = 0;
    F<std::uint32_t>(s, 0x34c) = 0;
    Z16(s, 0x2e4);
    F<std::uint64_t>(s, 0x2f8) = 0xffffffffffffffffull;
    F<std::uint64_t>(s, 0x300) = 0xffffffffffffffffull;
    Z16(s, 0x32c);
    return 0x100;
}


// 0x140037af0: per-tick driver of the native artifact equipment test.
std::uint64_t ArtifactTestTick(char* obj) {
    const char* fmt = GB_GP(const char, 0x140bad393);
    const std::uint8_t* table = GB_GP(const std::uint8_t, 0x140bb0980);
    std::uint32_t old = F<std::uint32_t>(obj, 0xdd4);
    std::uint32_t item = F<std::uint32_t>(obj, 0xdd0);
    std::uint32_t now = F<std::uint32_t>(obj, 0x1cc);
    std::uint32_t pid = F<std::uint32_t>(obj, 0xedb8);
    std::uint32_t cur = old != 0 ? old : item;
    void* entry_cap[2] = {obj + 0xeba8, obj};

    std::uint32_t rel = item - 0x13d6;
    std::uint8_t type = 0;
    bool classified = false;
    if (rel <= 0x76) {
        type = table[rel];
        if (type != 0) {
            if (old == 0) {
                classified = true;
            } else {
                std::uint32_t rel2 = old - 0x13d6;
                classified = rel2 <= 0x76 && table[rel2] != 0;
            }
        }
    }
    if (!classified) {
        sub_1405c0d60(fmt, GB_GP(const char, 0x140bad370));
        return 0xffffffffu;
    }

    {
        char* begin = F<char*>(obj, 0xebb0);
        char* end = F<char*>(obj, 0xebb8);
        bool ok = false;
        if (begin != end) {
            char* it = begin;
            while (it != end && static_cast<std::uint32_t>(F<std::uint16_t>(it, 0)) != item) it += 4;
            if (it != end && F<std::uint8_t>(it, 2) == 5) {
                if (old == 0) {
                    ok = true;
                } else {
                    char* jt = begin;
                    while (jt != end && static_cast<std::uint32_t>(F<std::uint16_t>(jt, 0)) != old) jt += 4;
                    ok = jt != end && F<std::uint8_t>(jt, 2) == 7;
                }
            }
        }
        if (!ok) {
            sub_1405c0d60(fmt, GB_GP(const char, 0x140bad3b1));
            return 0xffffffffu;
        }
    }

    char* bits = obj + 0x2220;
    void* self_cap[2] = {obj, nullptr};  // only cap[0] is read by 0x140036e20
    char* pl = *reinterpret_cast<char**>(sub_1402397d0(obj + 0x3d30, pid));
    std::uint32_t vals[4];
    vals[0] = sub_14073e870(F<char*>(pl, 0x12b8) + 0x1ec);
    vals[1] = sub_1407ca770(F<char*>(pl, 0x1470), 0xc50);
    char* c = F<char*>(pl, 0x1470);
    char* a = F<char*>(c, 0x1200);
    if (!a) a = c;
    vals[2] = F<std::uint8_t>(a, 0xc54);
    vals[3] = sub_1407ca770(c, 0xcb4);
    char unused_6f;
    void* check_cap[3] = {obj, vals, &unused_6f};
    std::uint32_t since = F<std::uint32_t>(obj, 0xdcc);

    if (F<std::uint8_t>(obj, 0xd95) != 0) {
        if (since != 0) {
            if (now - since > 0x1f40) {
                sub_1405c0d60(fmt, GB_GP(const char, 0x140bad3d0));
                return 0xffffffffu;
            }
        } else {
            F<std::uint32_t>(obj, 0xdcc) = now;
        }
        if (!static_cast<std::uint8_t>(sub_140036ef0(check_cap, cur))) return 0;
        std::uint32_t r = cur - 0x13d6;
        std::uint32_t t = 0;
        if (r <= 0x76) t = table[r];
        std::uint32_t n = sub_1401be680(bits, t);
        sub_140305160(GB_GP(const char, 0x140bad400), cur, t, n);
        return 1;
    }

    std::uint32_t elapsed = now - since;
    if (since != 0 && elapsed > 0x1f40) {
        std::uint32_t r = cur - 0x13d6;
        std::uint32_t t = 0;
        if (r <= 0x76) t = table[r];
        std::uint32_t n680 = sub_1401be680(bits, t);
        std::uint32_t n5f0 = sub_1401be5f0(bits, t);
        sub_140305160(GB_GP(const char, 0x140bad498), F<std::uint32_t>(obj, 0xdc8),
                      F<std::uint32_t>(obj, 0xebec), vals[0], vals[1], vals[2], vals[3], n5f0, n680);
        sub_1405c0d60(fmt, GB_GP(const char, 0x140bad4e4));
        return 0xffffffffu;
    }

    std::uint32_t state = F<std::uint32_t>(obj, 0xdc8);
    switch (state) {
        case 0: {
            Vec2 v;
            sub_1402ce160(&v, obj + 0xc038);
            float x = v.x;
            sub_140061ac0(obj, v.x, v.y);
            std::int32_t* g = GB_G(std::int32_t*, 0x140d099b0);
            sub_1400ed070(x, static_cast<float>(*g) * GB_G(const float, 0x140bb09f8), 0);
            sub_1400ed0b0(obj, x, static_cast<float>(*g) * GB_G(const float, 0x140bb09f8));
            F<std::uint32_t>(obj, 0xdc8) = 1;
            F<std::uint32_t>(obj, 0xdcc) = now;
            return 0;
        }
        case 1:
            if (elapsed <= 0x12b) return 0;
            if ((vals[1] | vals[0] | F<std::uint32_t>(obj, 0xebec) | vals[2]) != 0) {
                sub_1405c0d60(fmt, GB_GP(const char, 0x140bad4f2));
                return 0xffffffffu;
            }
            sub_140036d60(entry_cap, item);
            F<std::uint32_t>(obj, 0xdc8) = 2;
            F<std::uint32_t>(obj, 0xdcc) = now;
            return 0;
        case 2:
        case 7:
        case 9:
        case 11: {
            if (elapsed <= 0x1d) return 0;
            std::uint32_t id = state == 11 ? old : item;
            if (id != F<std::uint32_t>(obj, 0xc350)) {
                sub_1405c0d60(fmt, GB_GP(const char, 0x140bad510));
                return 0xffffffffu;
            }
            sub_140036d60(entry_cap, id);
            F<std::uint32_t>(obj, 0xdc8) += 1;
            F<std::uint32_t>(obj, 0xdcc) = now;
            return 0;
        }
        case 3: {
            if (static_cast<std::uint8_t>(sub_140036ef0(check_cap, item)) != 1) return 0;
            if (elapsed <= 0x2bb) return 0;
            std::uint32_t n = sub_1401be680(bits, type);
            sub_140305160(GB_GP(const char, 0x140bad538), item, static_cast<std::uint32_t>(type), n);
            sub_140036e20(self_cap);
            sub_140072850(obj, 0x4000004f);
            F<std::uint32_t>(obj, 0xdc8) = 4;
            F<std::uint32_t>(obj, 0xdcc) = now;
            return 0;
        }
        case 4:
            if (elapsed <= 0x18f) return 0;
            if (static_cast<std::uint8_t>(sub_140036ef0(check_cap, item)) != 0) {
                char* p = static_cast<char*>(sub_1400786b0(obj + 0xed70, pid));
                if (!(F<float>(p, 0xd0) <= 0.0f)) {
                    sub_14006c810(obj);
                    sub_140072850(obj, 0x40000050);
                    F<std::uint32_t>(obj, 0xdc8) = 5;
                    F<std::uint32_t>(obj, 0xdcc) = now;
                    return 0;
                }
            }
            sub_1405c0d60(fmt, GB_GP(const char, 0x140bad5a8));
            return 0xffffffffu;
        case 5:
            if (elapsed <= 0x18f) return 0;
            if (static_cast<std::uint8_t>(sub_140036ef0(check_cap, item)) != 0) {
                char* p = static_cast<char*>(sub_1400786b0(obj + 0xed70, pid));
                if (!(F<float>(p, 0xd0) >= 0.0f)) {
                    sub_14006c980(obj);
                    sub_140072850(obj, 0x20);
                    F<std::uint32_t>(obj, 0xdc8) = 6;
                    F<std::uint32_t>(obj, 0xdcc) = now;
                    return 0;
                }
            }
            sub_1405c0d60(fmt, GB_GP(const char, 0x140bad5c2));
            return 0xffffffffu;
        case 6:
            if (elapsed <= 0xb3) return 0;
            if (static_cast<std::uint8_t>(sub_140036ef0(check_cap, item)) != 0) {
                char* p = static_cast<char*>(sub_1400786b0(obj + 0xed70, pid));
                if (F<std::uint8_t>(p, 0x2c9) == 0) {
                    sub_14006c8d0(obj);
                    sub_140036e20(self_cap);
                    sub_140305160(GB_GP(const char, 0x140bad5e0), item);
                    F<std::uint32_t>(obj, 0xdc8) = 16;
                    F<std::uint32_t>(obj, 0xdcc) = now;
                    return 0;
                }
            }
            sub_1405c0d60(fmt, GB_GP(const char, 0x140bad640));
            return 0xffffffffu;
        case 8: {
            if ((vals[1] | vals[0] | F<std::uint32_t>(obj, 0xebec) | vals[2]) != 0) return 0;
            std::uint32_t n = sub_1401be5f0(bits, type);
            if (elapsed <= 0x4af) return 0;
            if (n != 0) return 0;
            sub_140305160(GB_GP(const char, 0x140bad660), item);
            sub_140036d60(entry_cap, item);
            F<std::uint32_t>(obj, 0xdc8) = 9;
            F<std::uint32_t>(obj, 0xdcc) = now;
            return 0;
        }
        case 10: {
            std::uint8_t ok = static_cast<std::uint8_t>(sub_140036ef0(check_cap, item));
            if (elapsed <= 0x2bb) return 0;
            if (ok != 1) return 0;
            if (old == 0) break;  // -> shared tail with case 12 (state 13)
            sub_140036d60(entry_cap, old);
            F<std::uint32_t>(obj, 0xdc8) = 11;
            F<std::uint32_t>(obj, 0xdcc) = now;
            return 0;
        }
        case 12: {
            if (static_cast<std::uint8_t>(sub_140036ef0(check_cap, old)) != 1) return 0;
            if (elapsed <= 0x95f) return 0;
            std::uint32_t r = old - 0x13d6;
            if (!(r <= 0x76 && table[r] == type)) {
                if (sub_1401be5f0(bits, type) != 0) {
                    sub_1405c0d60(fmt, GB_GP(const char, 0x140bad750));
                    return 0xffffffffu;
                }
            }
            sub_140305160(GB_GP(const char, 0x140bad6c8), item, old);
            break;
        }
        case 13:
            if (elapsed <= 0x12b) return 0;
            F<std::uint32_t>(obj, 0xdc8) = 14;
            F<std::uint32_t>(obj, 0xdcc) = now;
            sub_140073cd0(obj);
            return 0;
        case 14:
            if (F<std::uint32_t>(obj, 0xd2b8) != 3) return 0;
            if (!static_cast<std::uint8_t>(sub_140036ef0(check_cap, cur))) return 0;
            sub_140305160(GB_GP(const char, 0x140bad780), cur,
                          old == 0 ? GB_GP(const char, 0x140bad369) : GB_GP(const char, 0x140bad35c));
            return 1;
        case 16:
            if (elapsed <= 0x12b) return 0;
            sub_140036d60(entry_cap, item);
            F<std::uint32_t>(obj, 0xdc8) = 7;
            F<std::uint32_t>(obj, 0xdcc) = now;
            return 0;
        default:
            return 0;
    }
    // states 10 (no previous artifact) and 12 (after the PASS log)
    sub_140036e20(self_cap);
    F<std::uint32_t>(obj, 0xdc8) = 13;
    F<std::uint32_t>(obj, 0xdcc) = now;
    return 0;
}

// 0x140038ab0: per-tick driver of the rune 5238/5234 clothing test (enabled by
// the GT_VERIFY_CLOTHING_RUNE environment variable).
std::uint64_t RuneTestTick(char* obj, std::uint32_t stage, bool held) {
    const char* fmt = GB_GP(const char, 0x140bad894);
    const char* map_at = GB_GP(const char, 0x140bacf72);
    if (!getenv(GB_GP(const char, 0x140bad858))) return 1;
    char* node = MapAtInt(obj + 0xed78, F<std::int32_t>(obj, 0xedb8), map_at);
    std::uint32_t res70[8];
    sub_140207a20(res70, obj + 0x2220, F<std::uint32_t>(node, 0x48));
    std::uint32_t id = res70[0];
    if (id == 0) return 0;
    std::uint32_t now = F<std::uint32_t>(obj, 0x1cc);

    bool start;
    if (id == F<std::uint32_t>(obj, 0xb94) && stage == F<std::uint32_t>(obj, 0xb8c)) {
        std::uint32_t st = F<std::uint32_t>(obj, 0xb90);
        if (st == 5) return 1;
        F<std::uint32_t>(obj, 0xdcc) = now;
        start = st == 0;
    } else {
        F<std::uint32_t>(obj, 0xb94) = id;
        F<std::uint32_t>(obj, 0xb8c) = stage;
        F<std::uint32_t>(obj, 0xb90) = 0;
        F<std::uint8_t>(obj, 0xbac) = 0;
        F<std::uint32_t>(obj, 0xdcc) = now;
        start = true;
    }
    if (start) {
        if ((F<std::uint16_t>(obj, 0xebd6) == 0x1472) != held) return 0;
        F<std::uint32_t>(obj, 0xb9c) = F<std::uint32_t>(node, 0x344);
        F<float>(obj, 0xba8) = F<float>(node, 0x50);
        std::uint32_t v = 0;
        char* hdr = obj + 0x3fe8;
        char* n = F<char*>(obj, 0x3ff0);
        if (n) {
            std::int32_t key = F<std::int32_t>(node, 0x48);
            char* y = hdr;
            while (n) {
                if (key > F<std::int32_t>(n, 0x20)) {
                    n = F<char*>(n, 0x18);
                } else {
                    y = n;
                    n = F<char*>(n, 0x10);
                }
            }
            if (y != hdr && key >= F<std::int32_t>(y, 0x20)) v = F<std::uint32_t>(y, 0x24);
        }
        F<std::uint32_t>(obj, 0xba0) = v;
        sub_140072850(obj, 0x4000004f);
        F<std::uint32_t>(obj, 0xb90) = 1;
        F<std::uint32_t>(obj, 0xb98) = now;
        return 0;
    }

    if (now - F<std::uint32_t>(obj, 0xb98) > 0x2710) {
        sub_1405c0d60(fmt, GB_GP(const char, 0x140bad870));
        return 0xffffffffu;
    }
    std::uint64_t res60[2];
    sub_140207bb0(res60, obj + 0x2220, F<std::uint32_t>(node, 0x48));
    std::uint32_t st = F<std::uint32_t>(obj, 0xb90);
    std::uint32_t lo = static_cast<std::uint32_t>(res60[0]);
    std::uint32_t hi = static_cast<std::uint32_t>(res60[0] >> 32);
    std::uint32_t x68 = static_cast<std::uint32_t>(res60[1]);

    if (st == 1) {
        if (hi != 0x1476) return 0;
        sub_14006c810(obj);
        F<std::uint32_t>(obj, 0xb90) = 2;
        F<std::uint32_t>(obj, 0xb98) = now;
        return 0;
    }
    if (st == 2) {
        if (!held && F<std::uint32_t>(obj, 0xb9c) < F<std::uint32_t>(node, 0x344)) {
            sub_14006c810(obj);
            sub_14006c980(obj);
            sub_140305160(GB_GP(const char, 0x140bad8b0), stage,
                          static_cast<std::uint32_t>(F<std::uint16_t>(obj, 0xebd6)),
                          static_cast<std::uint32_t>(F<std::uint8_t>(obj, 0xd95)));
            F<std::uint32_t>(obj, 0xb90) = 4;
            F<std::uint32_t>(obj, 0xb98) = now;
            return 0;
        }
        if (hi != 0x1476) {
            sub_1405c0d60(fmt, GB_GP(const char, 0x140bad920));
            return 0xffffffffu;
        }
        std::uint8_t* b = F<std::uint8_t*>(obj, 0xec78);
        std::uint8_t* e = b + F<std::uint64_t>(obj, 0xec80);
        std::uint32_t sum = 0;
        std::uint32_t expect;
        if (e == b) {
            expect = 1;
        } else {
            std::uint8_t s = 0;
            do {
                s = static_cast<std::uint8_t>(s + *b);
                ++b;
            } while (e != b);
            sum = s;
            expect = sum % 3u + 1;
        }
        if (lo != expect) {
            sub_1405c0d60(fmt, GB_GP(const char, 0x140bad948));
            return 0xffffffffu;
        }
        char* g = sub_140008d50();
        std::uint32_t off = sub_1405ccfa0(static_cast<std::uint8_t>(F<std::uint8_t>(g, 0x1e4) ^ 1));
        if (x68 - 0x3fd - off <= 0x1de) F<std::uint8_t>(obj, 0xbac) = 1;
        if (!held) return 0;
        if (F<std::uint32_t>(node, 0x344) != F<std::uint32_t>(obj, 0xb9c) || F<std::uint32_t>(node, 0x310) != 0 ||
            F<std::uint8_t>(node, 0x31c) != 0) {
            sub_1405c0d60(fmt, GB_GP(const char, 0x140bad970));
            return 0xffffffffu;
        }
        if (now - F<std::uint32_t>(obj, 0xb98) <= 0xd47) return 0;
        if (F<std::uint8_t>(obj, 0xbac) == 0) return 0;
        if (!(F<float>(node, 0xf8) == 0.0f)) return 0;
        std::uint32_t t[8];
        sub_140002440(t, obj + 0x2220, F<std::uint32_t>(node, 0x48));
        if (F<std::uint32_t>(obj, 0xba0) < t[0] && t[2] == lo && t[3] == lo && t[4] == lo) {
            sub_140305160(GB_GP(const char, 0x140bad998), stage, t[2], lo, lo, t[0],
                          static_cast<std::uint32_t>(F<std::uint8_t>(obj, 0xd95)));
            sub_140305160(GB_GP(const char, 0x140bada00), stage, sum, lo,
                          static_cast<std::uint32_t>(F<std::uint8_t>(obj, 0xd95)));
            F<std::uint32_t>(obj, 0xba4) = t[5];
            sub_140072850(obj, 0x40000050);
            F<std::uint32_t>(obj, 0xb90) = 3;
            F<std::uint32_t>(obj, 0xb98) = now;
            return 0;
        }
        sub_1405c0d60(fmt, GB_GP(const char, 0x140bada78));
        return 0xffffffffu;
    }
    if (st == 3) {
        float lim = GB_G(const float, 0x140bb0a60) + F<float>(obj, 0xba8);
        if (F<float>(node, 0x50) > lim) return 0;
        sub_14006c980(obj);
        F<std::uint32_t>(obj, 0xb90) = 4;
        F<std::uint32_t>(obj, 0xb98) = now;
        return 0;
    }
    if (st != 4) return 0;
    if (F<std::uint32_t>(node, 0x310) != 0) return 0;
    if (F<std::uint8_t>(node, 0x31c) != 0) return 0;
    if (!(F<float>(node, 0xf8) == 0.0f)) return 0;
    if (hi == 0x1476) return 0;
    char* n3 = MapAtInt(obj + 0x3d08, F<std::int32_t>(node, 0x48), map_at);
    if (now - F<std::uint32_t>(obj, 0xb98) <= 0x2bb) return 0;
    float k = GB_G(const float, 0x140bb09fc);
    float sx = F<float>(n3, 0xd4);
    if (k > sx) return 0;
    float sy = F<float>(n3, 0xd8);
    if (k > sy) return 0;
    float tx = F<float>(n3, 0xdc);
    float ty = F<float>(n3, 0xe0);
    if (held) {
        std::uint32_t t[8];
        sub_140002440(t, obj + 0x2220, F<std::uint32_t>(node, 0x48));
        if (F<std::uint32_t>(obj, 0xba4) >= t[5]) return 0;
        if ((t[2] | t[3] | t[4]) != 0) return 0;
        sub_140305160(GB_GP(const char, 0x140badab8), stage,
                      static_cast<std::uint32_t>(F<std::uint8_t>(obj, 0xd95)));
    }
    sub_140305160(GB_GP(const char, 0x140badb18), stage, static_cast<double>(sx), static_cast<double>(sy),
                  static_cast<double>(tx), static_cast<double>(ty), F<std::uint32_t>(node, 0x310),
                  static_cast<std::uint32_t>(F<std::uint8_t>(node, 0x31c)),
                  static_cast<std::uint32_t>(F<std::uint8_t>(obj, 0xd95)));
    F<std::uint32_t>(obj, 0xb90) = 5;
    F<std::uint32_t>(obj, 0xb98) = now;
    return 1;
}

}  // namespace gt::testharness

GB_HOOK(0x140036b40, gt::testharness::JumpTestFail)
GB_HOOK(0x140036d60, gt::testharness::MoveToEntryById)
GB_HOOK(0x140036e20, gt::testharness::MoveToLinkedPoint)
GB_HOOK(0x140036ef0, gt::testharness::ItemPairCheck)
GB_HOOK(0x140036f80, gt::testharness::Controller4260Fail)
GB_HOOK(0x140036ff0, gt::testharness::SurfFail)
GB_HOOK(0x1400370c0, gt::testharness::TestStateDtor)
GB_HOOK(0x140037160, gt::testharness::TestStateDeletingDtor)
GB_HOOK(0x140037200, gt::testharness::HeldControllerFail)
GB_HOOK(0x140037260, gt::testharness::ClothingJumpTestTick)
GB_HOOK(0x140037af0, gt::testharness::ArtifactTestTick)
GB_HOOK(0x140038ab0, gt::testharness::RuneTestTick)
GB_HOOK(0x1400385d0, gt::testharness::MoveToEntryById2)
GB_HOOK(0x1400386f0, gt::testharness::ThreeVectorDtor)
GB_HOOK(0x140038760, gt::testharness::TestObjectCtor)
