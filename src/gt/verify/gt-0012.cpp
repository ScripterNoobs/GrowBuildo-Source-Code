// Batch gt-0012 (work/batches.json index 11): two GT_VERIFY_* in-game
// verification controllers of the test/verification harness.
//   0x1400392c0  Controller4260Step   "Native controller4260 ..." / "Native pickup4260 ..."
//   0x140039ae0  SurfControllerStep   "Native surf ..."  (GT_VERIFY_CLOTHING_SURF)
// Both are state machines over fields of the big app object (rcx) and the
// local-player record found in the std::map<int, ...> at +0xed78 (key +0xedb8).
// Translated from the disassembly (out/cache/text.dis); Hex-Rays dropped most
// variadic log arguments and mis-rendered several comiss NaN cases.
//
// Return values: 1 = done/not applicable, 0 = still running, 0xffffffff = failed
// (eax only; the 64-bit rax is zero-extended in the original).
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
char* getenv(const char*);                                   // import thunk 0x1409e1638
unsigned long strtoul(const char*, char**, int);             // import thunk 0x1409e1670
[[noreturn]] void sub_140b99a80(const char* what);           // throws std::out_of_range
void* sub_140008d50();
std::uint32_t sub_1405ccfa0(std::uint32_t flag);
void sub_140305160(const char* fmt, ...);                    // log (PASS lines)
void sub_1405c0d60(const char* fmt, ...);                    // log (FAILED lines)
void sub_14006c980(void* self);
void sub_14006c810(void* self);
void sub_14006c8d0(void* self);
void sub_14006c750(void* self, std::int32_t key);
std::uint64_t sub_140072850(void* self, std::int32_t key);
void sub_1402ce540(void* p);
void sub_1402ce470(void* p);
void sub_140036f80(void* ctx, const char* reason);           // controller4260 failure log
void sub_140036ff0(void* ctx, const char* reason);           // surf failure log
void* sub_1401a7920(void* out16, void* p);
void* sub_1401a7970(void* out44, void* p, std::int32_t id);
void* sub_140207a20(void* out20, void* p, std::int32_t id);
std::int32_t sub_14073e870(void* p);
}

namespace gt::verify {

namespace {

template <class T>
inline T& F(void* base, std::uintptr_t off) { return GB_FIELD(T, base, off); }

// std::map<int, V>::at as inlined in the original: header at `hdr`
// (root at hdr+8), node key at +0x20; throws "map::at" when missing.
inline std::uint8_t* MapAtNode(std::uint8_t* hdr, std::int32_t key) {
    std::uint8_t* x = F<std::uint8_t*>(hdr, 0x8);
    if (x == nullptr) sub_140b99a80(GB_GP(const char, 0x140bacf72));
    std::uint8_t* y = hdr;
    do {
        std::uint8_t* left = F<std::uint8_t*>(x, 0x10);
        std::uint8_t* right = F<std::uint8_t*>(x, 0x18);
        if (key > F<std::int32_t>(x, 0x20)) {
            x = right;
        } else {
            y = x;
            x = left;
        }
    } while (x != nullptr);
    if (hdr == y || key < F<std::int32_t>(y, 0x20)) sub_140b99a80(GB_GP(const char, 0x140bacf72));
    return y;
}

inline float AbsF(float v) { return __builtin_fabsf(v); }

}  // namespace

// 0x1400392c0
std::uint64_t Controller4260Step(std::uint8_t* self, std::uint32_t stage_arg, std::uint8_t keyed) {
    std::uint32_t stage = stage_arg;  // address taken (ctx)
    if (F<std::int32_t>(self, 0xdd0) != 0x10a4) return 1;

    std::uint8_t* node = MapAtNode(self + 0xed78, F<std::int32_t>(self, 0xedb8));

    void* app = sub_140008d50();
    std::uint32_t cold = sub_1405ccfa0(static_cast<std::uint8_t>(F<std::uint8_t>(app, 0x1e4) ^ 1));
    char* gate = getenv(GB_GP(const char, 0x140badb70));

    void* ctx[3];
    ctx[0] = self;
    ctx[1] = &stage;
    ctx[2] = node + 0x28;

    if (F<std::uint32_t>(self, 0xd1c) != stage) {
        float x = F<float>(node, 0x50);
        std::uint32_t width = F<std::uint32_t>(self, 0xec68);
        F<std::uint32_t>(self, 0xd1c) = stage;
        F<std::uint32_t>(self, 0xd20) = 0;
        float limit = static_cast<float>(static_cast<std::int64_t>(width)) * 16.0f;
        F<std::uint32_t>(self, 0xd24) = cold;
        F<std::uint8_t>(self, 0xd2c) = x > limit;
        sub_140305160(GB_GP(const char, 0x140badb90), stage, static_cast<std::uint32_t>(keyed), cold,
                      F<std::uint32_t>(self, 0x1cc));
        sub_1402ce540(self + 0xc038);
    }

    std::uint32_t phase = F<std::uint32_t>(self, 0xd20);
    if (phase == 5) return 1;

    std::uint32_t diff = cold - F<std::uint32_t>(self, 0xd24);
    F<std::uint32_t>(self, 0xdcc) = F<std::uint32_t>(self, 0x1cc) - 0xc9;
    if (diff > 0x55f0) {
        sub_14006c980(self);
        sub_14006c810(self);
        double x = static_cast<double>(F<float>(node, 0x50));
        double vx = static_cast<double>(F<float>(node, 0xf8));
        sub_1405c0d60(GB_GP(const char, 0x140bacff0), stage, F<std::uint32_t>(self, 0xd20), x, vx,
                      GB_GP(const char, 0x140badbd8));
        return 0xffffffffu;
    }

    if (keyed == 0) {
        if (diff <= 0x4af) return 0;
        if (!(F<float>(node, 0xf8) == 0.0f)) {
            sub_140036f80(ctx, GB_GP(const char, 0x140badbf0));
            return 0xffffffffu;
        }
        if (gate != nullptr) {
            if (F<std::uint8_t>(self, 0xd95) != 0) {
                char* saved = getenv(GB_GP(const char, 0x140badc18));
                if (saved == nullptr) {
                    sub_140036f80(ctx, GB_GP(const char, 0x140badc98));
                    return 0xffffffffu;
                }
                std::uint32_t gems = F<std::uint32_t>(self, 0xebf0);
                std::uint32_t want = static_cast<std::uint32_t>(strtoul(saved, nullptr, 10));
                if (gems < want) {
                    sub_140036f80(ctx, GB_GP(const char, 0x140badc98));
                    return 0xffffffffu;
                }
                sub_140305160(GB_GP(const char, 0x140badc40), saved, F<std::uint32_t>(self, 0xebf0));
            }
            if (stage == 2) {
                std::uint32_t req_now = F<std::uint32_t>(self, 0x2564);
                std::uint32_t req_then = F<std::uint32_t>(self, 0xd3c);
                if (req_then >= req_now) {
                    sub_140036f80(ctx, GB_GP(const char, 0x140badd48));
                    return 0xffffffffu;
                }
                std::uint32_t obj_then = F<std::uint32_t>(self, 0xd30);
                std::uint64_t obj_now = F<std::uint64_t>(self, 0xed30);
                if (obj_now >= obj_then) {
                    sub_140036f80(ctx, GB_GP(const char, 0x140badd48));
                    return 0xffffffffu;
                }
                std::uint32_t gems_now = F<std::uint32_t>(self, 0xebf0);
                std::uint32_t gems_then = F<std::uint32_t>(self, 0xd34);
                if (!(gems_then < gems_now)) {
                    sub_140036f80(ctx, GB_GP(const char, 0x140badd48));
                    return 0xffffffffu;
                }
                sub_140305160(GB_GP(const char, 0x140badcd8), 2u, req_then, req_now, obj_then,
                              static_cast<std::uint32_t>(obj_now), gems_then, gems_now);
            }
        }
        sub_140305160(GB_GP(const char, 0x140badd88), stage,
                      static_cast<std::uint32_t>(F<std::uint8_t>(self, 0xd95)));
        sub_1402ce470(self + 0xc038);
        F<std::uint32_t>(self, 0xd20) = 5;
        return 1;
    }

    switch (phase) {
    case 0:
        sub_140072850(self, static_cast<std::int32_t>(F<std::uint8_t>(self, 0xd2c)) + 0x4000004f);
        F<std::uint32_t>(self, 0xd24) = cold;
        F<std::uint32_t>(self, 0xd20) = 1;
        return 0;

    case 1: {
        if (diff <= 0xc7) return 0;
        sub_14006c980(self);
        sub_14006c810(self);
        if (gate != nullptr) {
            std::uint32_t req = F<std::uint32_t>(self, 0x2564);
            std::uint32_t cb = F<std::uint32_t>(self, 0x2560);
            std::uint32_t obj = F<std::uint32_t>(self, 0xed30);
            std::uint32_t gems = F<std::uint32_t>(self, 0xebf0);
            F<std::uint32_t>(self, 0xd30) = obj;
            F<std::uint32_t>(self, 0xd34) = gems;
            F<std::uint32_t>(self, 0xd38) = cb;
            F<std::uint32_t>(self, 0xd3c) = req;
        }
        float x = F<float>(node, 0x50);
        F<std::uint32_t>(self, 0xd24) = cold;
        F<std::uint32_t>(self, 0xd20) = 2;
        F<float>(self, 0xd28) = x;
        return 0;
    }

    case 2: {
        if (diff <= 0x4af) return 0;
        if (stage == 1 && cold <= 0x4073) return 0;
        std::uint32_t keys[4];
        sub_1401a7920(keys, self + 0x2220);
        std::uint32_t left = keys[0];
        std::uint32_t right = keys[1];
        std::uint32_t sdk[11];
        sub_1401a7970(sdk, self + 0x2220, F<std::int32_t>(node, 0x48));
        if ((left | right) != 0) {
            sub_140036f80(ctx, GB_GP(const char, 0x140baddf8));
            return 0xffffffffu;
        }
        std::uint8_t facing = F<std::uint8_t>(self, 0xd2c);
        if (F<std::uint8_t>(node, 0x2f0) != facing) {
            sub_140036f80(ctx, GB_GP(const char, 0x140baddf8));
            return 0xffffffffu;
        }
        float vx = F<float>(node, 0xf8);
        if (facing != 0) {
            if (vx >= 0.0f) {
                sub_140036f80(ctx, GB_GP(const char, 0x140baddf8));
                return 0xffffffffu;
            }
        } else {
            if (0.0f >= vx) {
                sub_140036f80(ctx, GB_GP(const char, 0x140baddf8));
                return 0xffffffffu;
            }
        }
        if (stage != 1) {
            float d = AbsF(F<float>(node, 0x50) - F<float>(self, 0xd28));
            if (20.0f > d) {
                sub_140036f80(ctx, GB_GP(const char, 0x140bade19));
                return 0xffffffffu;
            }
        }
        if (gate != nullptr) {
            std::uint32_t obj_then = F<std::uint32_t>(self, 0xd30);
            if (obj_then == 0) {
                sub_140036f80(ctx, GB_GP(const char, 0x140badeb0));
                return 0xffffffffu;
            }
            std::uint32_t cb_now = F<std::uint32_t>(self, 0x2560);
            std::uint32_t cb_then = F<std::uint32_t>(self, 0xd38);
            if (cb_then >= cb_now) {
                sub_140036f80(ctx, GB_GP(const char, 0x140badeb0));
                return 0xffffffffu;
            }
            std::uint32_t req_now = F<std::uint32_t>(self, 0x2564);
            if (F<std::uint32_t>(self, 0xd3c) != req_now) {
                sub_140036f80(ctx, GB_GP(const char, 0x140badeb0));
                return 0xffffffffu;
            }
            if (static_cast<std::uint64_t>(obj_then) != F<std::uint64_t>(self, 0xed30)) {
                sub_140036f80(ctx, GB_GP(const char, 0x140badeb0));
                return 0xffffffffu;
            }
            std::uint32_t gems_then = F<std::uint32_t>(self, 0xd34);
            if (F<std::uint32_t>(self, 0xebf0) != gems_then) {
                sub_140036f80(ctx, GB_GP(const char, 0x140badeb0));
                return 0xffffffffu;
            }
            sub_140305160(GB_GP(const char, 0x140bade38), stage, cb_now - cb_then, req_now, obj_then, gems_then);
        }
        sub_140305160(GB_GP(const char, 0x140badef0), stage, 0u, 0u,
                      static_cast<std::uint32_t>(F<std::uint8_t>(node, 0x2f0)),
                      static_cast<double>(F<float>(node, 0xf8)), cold, sdk[1], sdk[2],
                      static_cast<std::uint32_t>(F<std::uint8_t>(self, 0xd95)));
        sub_140072850(self, 0x40000050 - static_cast<std::int32_t>(F<std::uint8_t>(self, 0xd2c)));
        F<std::uint32_t>(self, 0xd24) = cold;
        F<std::uint32_t>(self, 0xd20) = 3;
        return 0;
    }

    case 3: {
        if (diff <= 0xc7) return 0;
        sub_14006c980(self);
        sub_14006c810(self);
        float x = F<float>(node, 0x50);
        F<std::uint32_t>(self, 0xd24) = cold;
        F<std::uint32_t>(self, 0xd20) = 4;
        F<float>(self, 0xd28) = x;
        return 0;
    }

    case 4: {
        if (diff <= 0x4af) return 0;
        std::uint32_t keys[4];
        sub_1401a7920(keys, self + 0x2220);
        if ((keys[0] | keys[1]) != 0) {
            sub_140036f80(ctx, GB_GP(const char, 0x140badfd0));
            return 0xffffffffu;
        }
        std::uint8_t facing = F<std::uint8_t>(self, 0xd2c);
        if (F<std::uint8_t>(node, 0x2f0) == facing) {
            sub_140036f80(ctx, GB_GP(const char, 0x140badfd0));
            return 0xffffffffu;
        }
        float vx = F<float>(node, 0xf8);
        if (facing != 0) {
            if (0.0f >= vx) {
                sub_140036f80(ctx, GB_GP(const char, 0x140badfd0));
                return 0xffffffffu;
            }
        } else {
            if (vx >= 0.0f) {
                sub_140036f80(ctx, GB_GP(const char, 0x140badfd0));
                return 0xffffffffu;
            }
        }
        float d = AbsF(F<float>(node, 0x50) - F<float>(self, 0xd28));
        if (20.0f > d) {
            sub_140036f80(ctx, GB_GP(const char, 0x140badfd0));
            return 0xffffffffu;
        }
        // The format has a 4th specifier (cold%u); the original passes only
        // three arguments, so the last value is whatever is in that stack slot.
        sub_140305160(GB_GP(const char, 0x140badf68), stage, static_cast<double>(vx),
                      static_cast<std::uint32_t>(F<std::uint8_t>(self, 0xd95)));
        if (gate != nullptr) {
            if (F<std::uint32_t>(self, 0xd3c) != F<std::uint32_t>(self, 0x2564) ||
                static_cast<std::uint64_t>(F<std::uint32_t>(self, 0xd30)) != F<std::uint64_t>(self, 0xed30) ||
                F<std::uint32_t>(self, 0xebf0) != F<std::uint32_t>(self, 0xd34)) {
                sub_140036f80(ctx, GB_GP(const char, 0x140badff8));
                return 0xffffffffu;
            }
            F<std::uint32_t>(self, 0xd38) = F<std::uint32_t>(self, 0x2560);
        }
        sub_1402ce470(self + 0xc038);
        F<std::uint32_t>(self, 0xd20) = 5;
        return 1;
    }

    default:
        return 0;
    }
}

// 0x140039ae0
std::uint64_t SurfControllerStep(std::uint8_t* self, std::int32_t stage_arg) {
    std::int32_t stage = stage_arg;  // address taken (ctx)
    if (getenv(GB_GP(const char, 0x140bae030)) == nullptr) return 1;

    std::uint8_t* node = MapAtNode(self + 0xed78, F<std::int32_t>(self, 0xedb8));

    // sub_140207a20 result: [0] present, [3] water, [4] surf (32-byte slot).
    std::uint32_t res[8];
    sub_140207a20(res, self + 0x2220, F<std::int32_t>(node, 0x48));
    if (res[0] == 0) return 0;

    std::uint8_t* node2 = MapAtNode(self + 0x3d38, F<std::int32_t>(node, 0x48));
    std::uint8_t* player = F<std::uint8_t*>(F<std::uint8_t*>(node2, 0x28), 0x12b8);

    // Contiguous locals read through ctx by sub_140036ff0 (tick at [0],
    // stamp/hand/grounded at [1..3]).
    std::uint32_t loc[4];
    std::uint32_t stamp = static_cast<std::uint32_t>(sub_14073e870(player + 0x9c));
    std::uint32_t tick = F<std::uint32_t>(self, 0x1cc);
    bool board = true;
    loc[1] = stamp;
    std::uint32_t hand = F<std::uint16_t>(player, 0x1e2);
    std::uint32_t grounded = F<std::uint8_t>(player, 0xb8);
    loc[0] = tick;
    loc[2] = hand;
    loc[3] = grounded;
    if (((hand - 0x12d6u) & 0xfffffffbu) != 0)
        board = static_cast<std::uint16_t>(hand | 4u) == 0x12dc;

    std::uint8_t* tiles = F<std::uint8_t*>(self, 0xec98);
    std::uint64_t bytes = static_cast<std::uint64_t>(F<std::uint8_t*>(self, 0xeca0) - tiles);
    std::uint32_t idx = 0;
    if (bytes != 0) {
        std::uint64_t count =
            static_cast<std::uint64_t>(static_cast<std::int64_t>(bytes) >> 3) * 0xef7bdef7bdef7bdfull;
        std::uint32_t i = 0;
        std::uint64_t j = 0;
        do {
            bool water = F<std::uint16_t>(tiles + j * 0xf8, 0x16) == 0x144e;
            std::uint32_t n = i + 1;
            if (water) idx = i;
            i = n;
            j = n;
        } while (j < count);
    }
    if (idx == 0) {
        sub_1405c0d60(GB_GP(const char, 0x140bae048));
        return 0xffffffffu;
    }

    const float* cam = GB_G(float*, 0x140d05160);
    std::uint32_t width = F<std::uint32_t>(self, 0xec68);
    float g0 = cam[0];
    float g3 = cam[3];

    void* ctx[6];
    ctx[0] = self;
    ctx[1] = &stage;
    ctx[2] = node + 0x28;
    ctx[3] = res;
    ctx[4] = &loc[1];
    ctx[5] = &loc[0];

    float target;
    if (F<std::int32_t>(self, 0xd40) != stage) {
        F<std::int32_t>(self, 0xd40) = stage;
        F<std::uint32_t>(self, 0xd4c) = 0;
        sub_1402ce540(self + 0xc038);
        std::uint32_t t = loc[0];
        F<std::uint32_t>(self, 0xd44) = 0;
        F<std::uint32_t>(self, 0xd48) = t;
        F<std::uint32_t>(self, 0xdcc) = t - 0xc9;
        target = static_cast<float>(static_cast<std::int64_t>(idx % width)) * 32.0f + 6.0f;
    } else {
        std::uint32_t phase = F<std::uint32_t>(self, 0xd44);
        if (phase == 6) return 1;
        std::uint32_t elapsed = tick - F<std::uint32_t>(self, 0xd48);
        F<std::uint32_t>(self, 0xdcc) = tick - 0xc9;
        if (elapsed > 0x2ee0) {
            sub_140036ff0(ctx, GB_GP(const char, 0x140bae080));
            return 0xffffffffu;
        }
        float duration = g0 + g3 * -0.5f;
        target = static_cast<float>(static_cast<std::int64_t>(idx % width)) * 32.0f + 6.0f;

        switch (phase) {
        case 0:
        case 4:
            break;  // approach the target column below

        case 1:
            if (F<std::uint8_t>(node, 0x2f1) == 0) return 0;
            if (!(F<float>(node, 0xf8) == 0.0f)) return 0;
            if ((res[3] | res[4]) != 0) {
                sub_140036ff0(ctx, GB_GP(const char, 0x140bae094));
                return 0xffffffffu;
            }
            sub_140072850(self, 0x20);
            sub_140072850(self, 0x4000004f);
            F<std::uint32_t>(self, 0xd44) = 2;
            F<std::uint32_t>(self, 0xd48) = loc[0];
            return 0;

        case 2: {
            float far = target + 96.0f;
            if (F<float>(node, 0x50) >= far) {
                sub_14006c810(self);
                sub_14006c8d0(self);
            }
            if (res[3] == 0) return 0;
            sub_14006c810(self);
            sub_14006c8d0(self);
            std::uint32_t s = loc[1];
            std::uint8_t on_ground = F<std::uint8_t>(node, 0x2f1);
            F<std::uint32_t>(self, 0xd50) = s;
            std::uint32_t surf = res[4];
            if (on_ground != 0) {
                if (board) {
                    sub_140036ff0(ctx, GB_GP(const char, 0x140bae0e0));
                    return 0xffffffffu;
                }
                if (surf != 0) {
                    sub_140036ff0(ctx, GB_GP(const char, 0x140bae168));
                    return 0xffffffffu;
                }
            } else {
                if ((surf != 0) != board) {
                    sub_140036ff0(ctx, GB_GP(const char, 0x140bae0b8));
                    return 0xffffffffu;
                }
                if (!board) {
                    if (surf != 0) {
                        sub_140036ff0(ctx, GB_GP(const char, 0x140bae168));
                        return 0xffffffffu;
                    }
                } else if (surf == 0) {
                    sub_140036ff0(ctx, GB_GP(const char, 0x140bae0e0));
                    return 0xffffffffu;
                }
            }
            sub_140305160(GB_GP(const char, 0x140bae108), stage, loc[2], res[3], surf, loc[3], s,
                          static_cast<double>(duration),
                          static_cast<std::uint32_t>(F<std::uint8_t>(self, 0xd95)));
            F<std::uint32_t>(self, 0xd44) = 3;
            F<std::uint32_t>(self, 0xd48) = loc[0];
            return 0;
        }

        case 3: {
            std::uint32_t entry = F<std::uint32_t>(self, 0xd50);
            std::uint32_t age = tick - entry;
            if (board) {
                if (res[4] != 0) {
                    if (loc[3] != 0 || entry != loc[1]) {
                        sub_140036ff0(ctx, GB_GP(const char, 0x140bae190));
                        return 0xffffffffu;
                    }
                    F<std::uint32_t>(self, 0xd4c) += 1;
                    return 0;
                }
                float agef = static_cast<float>(static_cast<std::int64_t>(age));
                if (duration >= agef || F<std::uint32_t>(self, 0xd4c) <= 9u) {
                    sub_140036ff0(ctx, GB_GP(const char, 0x140bae1b8));
                    return 0xffffffffu;
                }
            }
            std::uint32_t water = res[3];
            if (water == 0) {
                sub_140036ff0(ctx, GB_GP(const char, 0x140bae1f8));
                return 0xffffffffu;
            }
            if (F<std::uint8_t>(node, 0x2f1) == 0) return 0;
            sub_140305160(GB_GP(const char, 0x140bae220), stage, loc[2], age, static_cast<double>(duration),
                          F<std::uint32_t>(self, 0xd4c), water, res[4], loc[3],
                          static_cast<std::uint32_t>(F<std::uint8_t>(self, 0xd95)));
            F<std::uint32_t>(self, 0xd44) = 4;
            F<std::uint32_t>(self, 0xd48) = loc[0];
            return 0;
        }

        case 5:
            if (!(F<float>(node, 0xf8) == 0.0f)) return 0;
            if (F<std::uint8_t>(node, 0x2f1) == 0) return 0;
            if ((res[3] | res[4]) != 0) return 0;
            sub_1402ce470(self + 0xc038);
            F<std::uint32_t>(self, 0xd44) = 6;
            F<std::uint32_t>(self, 0xd48) = loc[0];
            return 1;

        default:
            return 0;
        }
    }

    // Approach the target column (new stage, phases 0 and 4).
    float d = target - F<float>(node, 0x50);
    if (!(AbsF(d) > 4.0f)) {
        sub_14006c980(self);
        sub_14006c810(self);
        F<std::uint32_t>(self, 0xd44) = F<std::uint32_t>(self, 0xd44) == 0 ? 1u : 5u;
        F<std::uint32_t>(self, 0xd48) = loc[0];
    } else if (0.0f > d) {
        sub_14006c750(self, 0x4000004f);
        sub_140072850(self, 0x40000050);
    } else {
        sub_14006c750(self, 0x40000050);
        sub_140072850(self, 0x4000004f);
    }
    return 0;
}

}  // namespace gt::verify

GB_HOOK(0x1400392c0, gt::verify::Controller4260Step)
GB_HOOK(0x140039ae0, gt::verify::SurfControllerStep)
