// Batch gt-0340 (index 339): gt-app functions at 0x14054bae0 .. 0x14054c570.
//
// Pre-conversion pass. Translated from text/chunks/140541540.asm (asm_line
// 8621..9330) with the ida-full Hex-Rays output as a hint.  The functions
// belong to the offline "native Lua instance" verification harness (names
// from the log strings at 0x140c7d2f8 / 0x140c7d340 / 0x140c7d378):
//   0x14054bae0  instance-id validator ([A-Z0-9], 1..24 chars)
//   0x14054bb30  configure role/stage/sync-dir/instance id, connect two slots
//   0x14054c040  LUA_INSTANCE_PHASE logger (+ fflush(stdout))
//   0x14054c0a0  lambda: flush pending dword 0x140df0224 into an object
//   0x14054c0d0  lambda: position-consistency check over a 0x198-stride vector
//   0x14054c3b0  lambda: DUNGEONDEMO auto-send state machine
//   0x14054c570  copy constructor of a record with 7 strings and a shared_ptr
#include <cmath>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_339_types.hpp"

using gt::b339::F;
using gt::b339::Float2;
using gt::b339::RawString;
using gt::b339::SlotBuildGuard;
using gt::b339::SlotGuard;
using gt::b339::StrDisposeGuard;

extern "C" {
// runtime (original instances)
std::int64_t sub_140a3aa60(const void* str, const char* chars, std::uint64_t pos,
                           std::uint64_t n);                         // string::find_first_not_of
void* sub_140ad2440(void* dst, const void* src);                     // string::_M_assign
void* sub_140ad1160(void* dst, const char* s);                       // string::assign(const char*)
void sub_140075c40(void* str, const char* s, void* alloc);           // string(const char*, alloc)
void sub_1400883a0(void* str, const char* p, std::uint64_t n);       // string::_M_construct(p, p+n)
void sub_140001ae0(void* counted);                                   // sp_counted_base weak release
// CRT imports (original import thunks); asm labels keep GCC from treating
// them as builtins.
int gb339_memcmp(const void* a, const void* b, std::uint64_t n) __asm__("memcmp");
void* gb339_memset(void* p, int c, std::uint64_t n) __asm__("memset");
int gb339_stat64i32(const char* path, void* st) __asm__("_stat64i32");
void* __acrt_iob_func(unsigned int index);
int gb339_fflush(void* stream) __asm__("fflush");
// original code
std::uint8_t sub_140076850(const void* str, const char* s);          // string == const char*
std::uint32_t sub_14078cb00(const char* path);
void* sub_14078cb50(const char* path, char* out);
void sub_1405c0d60(const char* fmt, ...);                             // failure log
std::uint64_t sub_140305160(const char* fmt, ...);                    // harness logger
void sub_1400ae0f0(void* src_fn, void* dst_fn);                       // boost::function move
void sub_14008c3c0(void* out_conn, void* sig, void* slot);            // signal::connect
void sub_140006e40(void* conn);                                       // connection::disconnect
void sub_140001cf0(void* dst_conn, void* src_conn);                   // connection move-assign
void sub_14006c750(void* obj, std::uint32_t v);
std::uint32_t sub_1405f3040(void* ent);
void sub_1405fa930(void* out_vec2, void* ent);
void sub_1405c0e40(void* out_vec2, void* in_vec2, std::uint32_t v);
void sub_1405faaa0(void* out_vec2, void* ent);
std::uint32_t sub_140579270(void* p, std::uint64_t key, float* out_x, float* out_y);
std::uint64_t sub_1407a65a0(void* xf, std::uint64_t vec2);
void sub_1400022a0(void* p);
void sub_140184b70(void* p, void* str);
}

namespace gt::testharness {

// 0x14054bae0: non-empty, at most 24 chars, only [A-Z0-9].
bool IsValidInstanceId(const RawString* s) {
    std::uint64_t n = s->n;
    if (n == 0 || n > 0x18) return false;
    return sub_140a3aa60(s, GB_GP(const char, 0x140c7d2a8), 0, 0x24) == -1;
}

// 0x14054bb30
std::uint32_t ConfigureNativeLuaInstance(std::uint8_t* app, RawString* role, RawString* stage,
                                         RawString* sync_dir, RawString* instance_id) {
    const char* const s_partner = GB_GP(const char, 0x140c7d2cd);
    const char* const s_leader = GB_GP(const char, 0x140c7d2d5);
    const char* const s_initial = GB_GP(const char, 0x140c7d2dc);
    const char* const s_resume = GB_GP(const char, 0x140c7d2e4);
    const char* const s_verify = GB_GP(const char, 0x140c7d2eb);

    std::uint32_t ret = GB_G(std::uint8_t, 0x140deff80);
    bool fail = false;
    if (ret != 0) {
        fail = true;
    } else if (!((role->n == 6 && gb339_memcmp(role->p, s_leader, 6) == 0) ||
                 sub_140076850(role, s_partner) != 0)) {
        fail = true;
    } else if (!((stage->n == 7 && gb339_memcmp(stage->p, s_initial, 7) == 0) ||
                 sub_140076850(stage, s_resume) != 0 || sub_140076850(stage, s_verify) != 0)) {
        fail = true;
    } else {
        std::uint64_t dir_n = sync_dir->n;
        if (dir_n == 0) {
            fail = true;
        } else {
            std::uint32_t ok = sub_14078cb00(sync_dir->p);
            if (static_cast<std::uint8_t>(ok) == 0 || dir_n > 0x103) {
                fail = true;
            } else {
                std::uint8_t is_verify = sub_140076850(stage, s_verify);
                std::uint64_t id_n = instance_id->n;
                bool check_id;
                if (is_verify == 0) {
                    check_id = id_n != 0;
                } else {
                    if (id_n == 0) fail = true;
                    check_id = true;
                }
                if (!fail && check_id) {
                    if (!IsValidInstanceId(instance_id)) {
                        fail = true;
                    } else if (sub_140076850(stage, s_initial) != 0 && instance_id->n != 0) {
                        fail = true;
                    }
                }
                if (!fail) {
                    char path[0x104];
                    alignas(8) std::uint32_t st[12];  // struct _stat64i32
                    gb339_memset(path, 0, 0x104);
                    for (int i = 0; i < 12; ++i) st[i] = 0;
                    if (sub_14078cb50(sync_dir->p, path) != nullptr && gb339_stat64i32(path, st) == 0 &&
                        (F<std::uint16_t>(st, 6) & 0xf000) == 0x4000) {
                        sub_140ad2440(GB_GP(void, 0x140deff90), role);
                        const char* peer = s_partner;
                        if (sub_140076850(role, s_leader) == 0) peer = s_leader;
                        sub_140ad1160(GB_GP(void, 0x140deffb0), peer);
                        GB_G(std::uint8_t, 0x140deff81) = sub_140076850(role, s_leader);
                        sub_140ad2440(GB_GP(void, 0x140deffd0), stage);
                        sub_140ad1160(GB_GP(void, 0x140defff0), path);
                        sub_140ad2440(GB_GP(void, 0x140df0010), instance_id);

                        static constexpr std::uint64_t kSigOff[2] = {0xe290, 0xdc88};
                        static constexpr std::uint64_t kFnVt[2] = {0x140c7ebd0, 0x140c7ebe0};
                        static constexpr std::uint64_t kConn[2] = {0x140df00c0, 0x140df00d0};
                        for (int k = 0; k < 2; ++k) {
                            // tmp: boost::function (+0) reused as connection output.
                            alignas(16) std::uint8_t tmp[0x20];
                            // slot: tracked vector (+0x0..+0x18), boost::function (+0x18).
                            alignas(16) std::uint8_t slot[0x40];
                            std::memset(slot, 0, 0x20);
                            F<std::uint64_t>(tmp, 0) =
                                reinterpret_cast<std::uint64_t>(gb_image_base + (kFnVt[k] - GB_IMAGE_BASE)) | 1;
                            {
                                SlotBuildGuard g{tmp, slot, true};
                                sub_1400ae0f0(tmp, slot + 0x18);
                                gt::b339::DestroyBoostFunction(tmp);
                                g.armed = false;
                            }
                            SlotGuard gs{slot, true};
                            sub_14008c3c0(tmp, F<void*>(app, kSigOff[k]), slot);
                            void* conn = gb_image_base + (kConn[k] - GB_IMAGE_BASE);
                            sub_140006e40(conn);
                            sub_140001cf0(conn, tmp);
                            void* counted = F<void*>(tmp, 8);
                            if (counted != nullptr) sub_140001ae0(counted);
                            gs.armed = false;
                            sub_14000ecb0(slot);
                        }
                        ret = ok;
                        GB_G(std::uint8_t, 0x140deff80) = 1;
                    } else {
                        sub_1405c0d60(GB_GP(const char, 0x140c7d340));
                    }
                    return ret;
                }
            }
        }
    }
    (void)fail;
    sub_1405c0d60(GB_GP(const char, 0x140c7d2f8));
    return 0;
}

// 0x14054c040: LUA_INSTANCE_PHASE role=%s stage=%s phase=%u
int LogInstancePhase(std::uint64_t* src, std::uint32_t phase) {
    const char* stage = GB_G(const char*, 0x140deffd0);
    std::uint64_t v = *src;
    GB_G(std::uint64_t, 0x140df0120) = 0;
    GB_G(std::uint64_t, 0x140df00f8) = v;
    GB_G(std::uint32_t, 0x140df01e0) = phase;
    sub_140305160(GB_GP(const char, 0x140c7d378), GB_G(const char*, 0x140deff90), stage, phase);
    return gb339_fflush(__acrt_iob_func(1));
}

// 0x14054c0a0
void FlushPendingValue(void** cl) {
    std::uint32_t v = GB_G(std::uint32_t, 0x140df0224);
    if (v != 0) {
        sub_14006c750(*cl, v);
        GB_G(std::uint32_t, 0x140df0224) = 0;
    }
}

// 0x14054c0d0
std::uint32_t CheckPositions(void** cl) {
    std::uint32_t r = *static_cast<std::uint8_t*>(cl[0]);
    if (static_cast<std::uint8_t>(r) == 0) return r;
    std::uint8_t* o1 = static_cast<std::uint8_t*>(cl[1]);
    std::uint8_t* end = F<std::uint8_t*>(o1, 0xb30);
    std::uint8_t* it = F<std::uint8_t*>(o1, 0xb28);
    if (end == it) return 0;
    std::uint8_t* x = **static_cast<std::uint8_t***>(cl[2]);
    alignas(16) std::uint8_t snap[0x50];
    std::memcpy(snap, x + 0x198, 0x50);
    r = snap[0];
    if (static_cast<std::uint8_t>(r) == 0) return r;
    std::uint8_t* g = static_cast<std::uint8_t*>(cl[3]);
    if (F<std::uint64_t>(snap, 8) != static_cast<std::uint64_t>(F<std::uint32_t>(g, 0x10e30))) return 0;
    std::uint8_t* node = F<std::uint8_t*>(g, 0xc890);
    float acc_y = 0.0f;  // xmm7
    float acc_x = 0.0f;  // xmm6
    double d = F<double>(snap, 0x20);
    struct alignas(16) {
        float f[4];
        std::uint64_t z;
    } xf;
    xf.z = 0;
    xf.f[0] = static_cast<float>(F<double>(snap, 0x10));
    xf.f[1] = static_cast<float>(F<double>(snap, 0x18));
    xf.f[2] = static_cast<float>(d);
    xf.f[3] = static_cast<float>(d);
    Float2 a{}, b{}, c{};
    if (node != nullptr) {
        do {
            std::uint32_t k = sub_1405f3040(node);
            sub_1405fa930(&a, node);
            sub_1405c0e40(&c, &a, k);
            sub_1405faaa0(&b, node);
            node = F<std::uint8_t*>(node, 0xd0);
            acc_x = acc_x + (b.x - c.x);
            acc_y = acc_y + (b.y - c.y);
        } while (node != nullptr);
        it = F<std::uint8_t*>(static_cast<std::uint8_t*>(cl[1]), 0xb28);
        end = F<std::uint8_t*>(static_cast<std::uint8_t*>(cl[1]), 0xb30);
        if (it == end) return r;
    }
    for (;;) {
        g = static_cast<std::uint8_t*>(cl[3]);
        float ox = 0.0f;
        float oy = 0.0f;
        r = sub_140579270(F<void*>(g, 0x112f8), F<std::uint64_t>(it, 0), &ox, &oy);
        if (static_cast<std::uint8_t>(r) == 0) return 0;
        if (it[0x15f] != 0) {
            Float2 in{static_cast<float>(F<double>(it, 0x128)), static_cast<float>(F<double>(it, 0x130))};
            std::uint64_t packed;
            std::memcpy(&packed, &in, 8);
            std::uint64_t res = sub_1407a65a0(&xf, packed);
            Float2 p;
            std::memcpy(&p, &res, 8);
            float t = static_cast<float>(F<double>(it, 0x138) * d * 0.5);
            t = t + p.x;
            t = t + acc_x;
            if (std::fabs(ox - t) > 0.1f) return 0;
            float u = static_cast<float>(0.5 * (d * F<double>(it, 0x140)));
            u = u + p.y;
            u = u + acc_y;
            if (std::fabs(oy - u) > 0.1f) return 0;
        }
        it += 0x198;
        if (it == end) return r;
    }
}

// 0x14054c3b0
std::uint32_t DungeonDemoTick(void** cl) {
    std::uint32_t r = F<std::uint8_t>(cl[0], 0x49);
    if (static_cast<std::uint8_t>(r) == 0) return r;
    r = F<std::uint8_t>(cl[1], 0xf);
    if (static_cast<std::uint8_t>(r) == 0) return r;
    r = *static_cast<std::uint8_t*>(cl[2]);
    if (static_cast<std::uint8_t>(r) != 0) {
        GB_G(std::uint8_t, 0x140deff85) = 0;
        return r;
    }
    if (*static_cast<std::uint8_t*>(cl[3]) != 0) {
        if (GB_G(std::uint8_t, 0x140deff85) != 0) return 0;
        std::uint32_t v = GB_G(std::uint32_t, 0x140df0224);
        if (v != 0) {
            sub_14006c750(*static_cast<void**>(cl[4]), v);
            GB_G(std::uint32_t, 0x140df0224) = 0;
        }
        sub_1400022a0(static_cast<std::uint8_t*>(cl[5]) + 0xdc00);
        GB_G(std::uint8_t, 0x140deff85) = 1;
        GB_G(std::uint64_t, 0x140df0108) = *static_cast<std::uint64_t*>(cl[6]);
        return 0;
    }
    std::uint8_t* game = static_cast<std::uint8_t*>(cl[5]);
    if (F<std::int32_t>(game, 0xe08) != 5) return 0;
    if (F<std::uint64_t>(game, 0x110a8) == 0) return 0;
    if (F<std::uint8_t>(game, 0x1125c) != 0) return 0;
    std::uint64_t now = *static_cast<std::uint64_t*>(cl[6]);
    if (now - GB_G(std::uint64_t, 0x140df0108) <= 0x2bb) return 0;
    std::uint64_t last = GB_G(std::uint64_t, 0x140df0100);
    if (last != 0 && now - last <= 0xbb8) return 0;
    RawString s;
    std::uint8_t alloc;
    sub_140075c40(&s, GB_GP(const char, 0x140c7d3a5), &alloc);  // "DUNGEONDEMO"
    {
        StrDisposeGuard g{&s, true};
        sub_140184b70(game + 0x11020, &s);
        g.armed = false;
    }
    sub_140acf650(&s);
    GB_G(std::uint8_t, 0x140deff85) = 0;
    GB_G(std::uint64_t, 0x140df0100) = *static_cast<std::uint64_t*>(cl[6]);
    return 0;
}

// 0x14054c570: copy constructor (strings at +0x00..+0xa0 and +0x128,
// trivially copied block +0xc0..+0x128, shared_ptr at +0x150/+0x158).
void CopyRecord(std::uint8_t* self, const std::uint8_t* src) {
    struct Guard {
        std::uint8_t* self;
        int n;
        ~Guard() {
            for (int i = n - 1; i >= 0; --i) sub_140acf650(self + 0x20 * i);
        }
    } g{self, 0};
    for (int i = 0; i < 6; ++i) {
        std::uint64_t off = 0x20 * static_cast<std::uint64_t>(i);
        F<char*>(self, off) = reinterpret_cast<char*>(self + off + 0x10);
        sub_1400883a0(self + off, F<const char*>(src, off), F<std::uint64_t>(src, off + 8));
        g.n = i + 1;
    }
    std::memcpy(self + 0xc0, src + 0xc0, 0x50);   // +0xc0..+0x110
    F<std::uint64_t>(self, 0x110) = F<std::uint64_t>(src, 0x110);
    F<std::uint64_t>(self, 0x118) = F<std::uint64_t>(src, 0x118);
    F<std::uint64_t>(self, 0x120) = F<std::uint64_t>(src, 0x120);
    F<char*>(self, 0x128) = reinterpret_cast<char*>(self + 0x138);
    sub_1400883a0(self + 0x128, F<const char*>(src, 0x128), F<std::uint64_t>(src, 0x130));
    g.n = 0;
    F<std::uint64_t>(self, 0x148) = F<std::uint64_t>(src, 0x148);
    F<std::uint64_t>(self, 0x150) = F<std::uint64_t>(src, 0x150);
    std::uint8_t* cb = F<std::uint8_t*>(src, 0x158);
    F<std::uint8_t*>(self, 0x158) = cb;
    if (cb != nullptr) {
        if (__atomic_fetch_add(&F<std::int32_t>(cb, 8), 1, __ATOMIC_ACQ_REL) == 0x7fffffff) __builtin_trap();
    }
}

}  // namespace gt::testharness

GB_HOOK(0x14054bae0, gt::testharness::IsValidInstanceId)
GB_HOOK(0x14054bb30, gt::testharness::ConfigureNativeLuaInstance)
GB_HOOK(0x14054c040, gt::testharness::LogInstancePhase)
GB_HOOK(0x14054c0a0, gt::testharness::FlushPendingValue)
GB_HOOK(0x14054c0d0, gt::testharness::CheckPositions)
GB_HOOK(0x14054c3b0, gt::testharness::DungeonDemoTick)
GB_HOOK(0x14054c570, gt::testharness::CopyRecord)
