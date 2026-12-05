// Batch gt-0023 (work/batches.json index 22): native cross-server travel
// fixture of the verification harness and two inlined libstdc++ helpers it
// uses (std::function copy-assignment, std::map<int, T>::at).
//
// The fixture state machine lives in the large gt-app client object; fields
// are accessed with GB_FIELD at the observed offsets:
//   +0x1cc   u32   fixture tick
//   +0xe08   i32   screen id
//   +0x3ca0  float camera zoom
//   +0x4050, +0xc298, +0xc890  pointers (avatar / HUD / map objects)
//   +0xb524  u32   phase, +0xb528 u32 phase start tick (stored as one u64)
//   +0xb52c  i32   remembered NetID, +0xb530 float remembered zoom
//   +0xd5a8  variant map (sub_1405cfad0 = operator[](const std::string&))
//   +0xec78  world name string, +0xed70 std::map<int, ...>, +0xed98 size
//   +0xedb8  i32   local NetID, +0xedbc u8 flag
//   +0x11020 sub-object
#include <cmath>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// self-test PASS/progress logger (printf-like)
void sub_140305160(const char* fmt, ...);
// variadic log (printf-like)
int sub_1405c0d60(const char* fmt, ...);
// std::__throw_out_of_range(const char*)
[[noreturn]] void sub_140b99a80(const char* what);
void sub_14018e7f0(void* p, int key);
void sub_140072850(void* game, int key);
void sub_14006c750(void* game, int key);
void sub_140071a60(void* game, float amount);
void sub_140075d10(void* game, float amount);
void sub_140075c40(void* str, const char* s, void* alloc);  // std::string(const char*, alloc)
void sub_140acf650(void* str);                              // std::string::~string
void sub_14006b830(void* game, void* str);
bool sub_140076850(void* str, const char* s);               // std::string == const char*
void* sub_1405cfad0(void* map, void* key);
void sub_140088ca0(void* p, void* variant);
void* sub_1400786b0(void* map, int key);
}

namespace gt::testharness {
namespace {

using u8 = std::uint8_t;

struct StringGuard {
    void* str;
    ~StringGuard() { sub_140acf650(str); }
};

using FnMgr = void* (*)(void* dest, const void* src, int op);

// Temporary std::function (_Any_data + manager + invoker).
struct FnTmp {
    alignas(16) std::uint64_t data[2];
    FnMgr mgr;
    void* inv;
    ~FnTmp() {
        if (mgr != nullptr) mgr(this, this, 3);  // __destroy_functor
    }
};

inline void StorePhase(u8* g, std::uint32_t phase, std::uint32_t tick) {
    std::uint64_t v = static_cast<std::uint64_t>(phase) | (static_cast<std::uint64_t>(tick) << 32);
    std::memcpy(g + 0xb524, &v, 8);
}

inline int Fail(const char* reason) {
    sub_1405c0d60(GB_GP(const char, 0x140bbcb20), reason);  // "Native cross-server travel FAIL: %s"
    return -1;
}

}  // namespace

// std::function<...>::operator=(const function&): function(other).swap(*this).
void Function_CopyAssign(u8* self, const u8* other) {
    FnTmp tmp;
    tmp.data[0] = 0;
    tmp.data[1] = 0;
    tmp.mgr = nullptr;
    tmp.inv = nullptr;
    std::uint64_t newMgr = 0;
    std::uint64_t newInv = 0;
    FnMgr m = GB_FIELD(FnMgr, const_cast<u8*>(other), 0x10);
    if (m != nullptr) {
        m(&tmp, other, 2);  // __clone_functor
        newMgr = GB_FIELD(std::uint64_t, const_cast<u8*>(other), 0x10);
        newInv = GB_FIELD(std::uint64_t, const_cast<u8*>(other), 0x18);
    }
    std::uint64_t oldData[2];
    std::memcpy(oldData, self, 16);
    std::memcpy(self, tmp.data, 16);
    FnMgr oldMgr = GB_FIELD(FnMgr, self, 0x10);
    void* oldInv = GB_FIELD(void*, self, 0x18);
    tmp.data[0] = oldData[0];
    tmp.data[1] = oldData[1];
    tmp.mgr = oldMgr;
    tmp.inv = oldInv;
    GB_FIELD(std::uint64_t, self, 0x10) = newMgr;
    GB_FIELD(std::uint64_t, self, 0x18) = newInv;
}

// std::map<int, T>::at(int): lower_bound, throw out_of_range("map::at").
void* IntMap_At(u8* map, int key) {
    u8* n = GB_FIELD(u8*, map, 0x10);
    if (n != nullptr) {
        u8* header = map + 8;
        u8* y = header;
        do {
            u8* left = GB_FIELD(u8*, n, 0x10);
            u8* right = GB_FIELD(u8*, n, 0x18);
            if (key > GB_FIELD(std::int32_t, n, 0x20)) {
                n = right;
            } else {
                y = n;
                n = left;
            }
        } while (n != nullptr);
        if (header != y && GB_FIELD(std::int32_t, y, 0x20) <= key) return y + 0x28;
    }
    sub_140b99a80(GB_GP(const char, 0x140bbcac7));  // "map::at"
}

// Native cross-server travel and camera fixture step.
// Returns 0 = keep running, 1 = done (PASS), -1 = FAIL.
int CrossServerTravelFixture(u8* g) {
    std::uint32_t phase = GB_FIELD(std::uint32_t, g, 0xb524);
    std::uint32_t tick = GB_FIELD(std::uint32_t, g, 0x1cc);
    std::uint32_t& lastPhase = GB_G(std::uint32_t, 0x140b9b0b0);
    if (phase != lastPhase) {
        lastPhase = phase;
        // "Native cross-server fixture phase %u at %u (screen %d, zoom %.6f)"
        sub_140305160(GB_GP(const char, 0x140bbcad0), phase, tick, GB_FIELD(std::int32_t, g, 0xe08),
                      static_cast<double>(GB_FIELD(float, g, 0x3ca0)));
    }
    if (tick > 0x61a8) return Fail(GB_GP(const char, 0x140bbcb12));  // "timeout"

    alignas(8) u8 str[32];
    u8 alloc;
    switch (GB_FIELD(std::uint32_t, g, 0xb524)) {
    case 0:
        if (GB_FIELD(std::int32_t, g, 0xe08) != 5 || tick <= 0x707) return 0;
        sub_14018e7f0(g + 0x11020, 13);
        GB_FIELD(std::uint32_t, g, 0xb524) = 1;
        return 0;
    case 1: {
        if (GB_FIELD(std::int32_t, g, 0xe08) != 6) return 0;
        if (GB_FIELD(std::int32_t, g, 0xedb8) < 0) return 0;
        if (1.99f > GB_FIELD(float, g, 0x3ca0)) return 0;
        sub_140072850(g, 13);
        sub_140075c40(str, GB_GP(const char, 0x140bbcb44), &alloc);  // "/warpto /CrossTarget81"
        {
            StringGuard guard{str};
            sub_14006b830(g, str);
        }
        sub_140072850(g, 13);
        GB_FIELD(std::uint32_t, g, 0xb524) = 2;
        return 0;
    }
    case 2:
        if (GB_FIELD(std::int32_t, g, 0xe08) != 4) return 0;
        if (GB_FIELD(u8, g, 0xedbc) != 0 || GB_FIELD(void*, g, 0xc890) != nullptr ||
            GB_FIELD(void*, g, 0xc298) != nullptr || GB_FIELD(void*, g, 0x4050) != nullptr)
            return Fail(GB_GP(const char, 0x140bbcb5b));  // "source world/HUD cleanup"
        StorePhase(g, 3, tick);
        return 0;
    case 3: {
        if (GB_FIELD(std::int32_t, g, 0xe08) != 6) return 0;
        std::int32_t netId = GB_FIELD(std::int32_t, g, 0xedb8);
        if (netId < 0) return 0;
        if (!sub_140076850(g + 0xec78, GB_GP(const char, 0x140bbcb74)) ||  // "CLUSTER"
            GB_FIELD(std::uint64_t, g, 0xed98) != 2 || GB_FIELD(void*, g, 0xc890) == nullptr ||
            GB_FIELD(void*, g, 0xc298) == nullptr)
            return Fail(GB_GP(const char, 0x140bbcb7c));  // "destination map/avatar/HUD"
        u8* v = static_cast<u8*>(sub_1400786b0(g + 0xed70, netId));
        float x = GB_FIELD(float, v, 0x28);
        if (x == 190.0f) {
            float y = GB_FIELD(float, v, 0x2c);
            if (!(231.0f > y) && !(y > 251.0f)) {
                GB_FIELD(std::int32_t, g, 0xb52c) = netId;
                StorePhase(g, 4, tick);
                return 0;
            }
        }
        if (tick - GB_FIELD(std::uint32_t, g, 0xb528) <= 0x7d0) return 0;
        return Fail(GB_GP(const char, 0x140bbcb97));  // "destination target position"
    }
    case 4:
        if (tick - GB_FIELD(std::uint32_t, g, 0xb528) <= 0x4af) return 0;
        GB_FIELD(float, g, 0xb530) = GB_FIELD(float, g, 0x3ca0);
        sub_140072850(g, 0x4000003c);
        StorePhase(g, 5, tick);
        return 0;
    case 5: {
        if (tick - GB_FIELD(std::uint32_t, g, 0xb528) <= 0x63) return 0;
        sub_14006c750(g, 0x4000003c);
        float zoom = GB_FIELD(float, g, 0x3ca0);
        if (!(GB_FIELD(float, g, 0xb530) < zoom))
            return Fail(GB_GP(const char, 0x140bbcbb3));  // "held F3 input"
        sub_140071a60(g, 120.0f);
        float expected = 0.1f * zoom + zoom;
        if (std::fabs(GB_FIELD(float, g, 0x3ca0) - expected) > 3e-6f)
            return Fail(GB_GP(const char, 0x140bbcbc1));  // "wheel input immediate"
        sub_140075d10(g, 0.01f);
        GB_FIELD(float, g, 0xb530) = GB_FIELD(float, g, 0x3ca0);
        sub_140075c40(str, GB_GP(const char, 0x140bbcbd7), &alloc);  // "rememberZoom"
        {
            StringGuard guard{str};
            u8* var = static_cast<u8*>(sub_1405cfad0(g + 0xd5a8, str));
            u8* sig = GB_FIELD(u8*, var, 0x40);
            GB_FIELD(std::int32_t, var, 0) = 5;
            GB_FIELD(std::int32_t, var, 0x10) = 1;
            if (sig != nullptr) sub_140088ca0(GB_FIELD(void*, sig, 8), var);
        }
        sub_140072850(g, 13);
        sub_140075c40(str, GB_GP(const char, 0x140bbcb44), &alloc);  // "/warpto /CrossTarget81"
        {
            StringGuard guard{str};
            sub_14006b830(g, str);
        }
        sub_140072850(g, 13);
        StorePhase(g, 6, tick);
        return 0;
    }
    case 6:
        if (tick - GB_FIELD(std::uint32_t, g, 0xb528) <= 0x577) return 0;
        if (GB_FIELD(std::int32_t, g, 0xedb8) != GB_FIELD(std::int32_t, g, 0xb52c) ||
            !(GB_FIELD(float, g, 0xb530) == GB_FIELD(float, g, 0x3ca0)))
            // "same-world warp callback restores remembered zoom and keeps NetID"
            return Fail(GB_GP(const char, 0x140bbcca8));
        sub_140305160(GB_GP(const char, 0x140bbcbe8));  // "... : PASS"
        GB_FIELD(std::uint32_t, g, 0xb524) = 7;
        return 1;
    default:
        return 1;
    }
}

}  // namespace gt::testharness

GB_HOOK(0x140078600, gt::testharness::Function_CopyAssign)
GB_HOOK(0x1400786b0, gt::testharness::IntMap_At)
GB_HOOK(0x140078730, gt::testharness::CrossServerTravelFixture)
