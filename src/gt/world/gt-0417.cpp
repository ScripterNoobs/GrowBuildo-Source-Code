// Batch gt-0417 (work/batches.json index 416): gt-app functions at
// 0x14069f820..0x1406a98e0 around the native motion integrator, the audio
// backend expiry maps, the scene description validators and the particle
// emitter validators.  Names of messages come from the original string
// literals; no RTTI class names are attached to these functions.
// Translated from out/cache/text.dis (objdump of .text); Hex-Rays (ida-full)
// only as a hint.
//
// Converted here:
//   0x14069ff80  motion slot: advance integrator to clock (or reset on new world)
//   0x1406a0590  store motion drop prediction when the identity matches
//   0x1406a0780  copy the motion state record out (returns 1 when present)
//   0x1406a0880  audio backend: expire / tick pending entries (map at +0x168)
//   0x1406a0ab0  bump terrain revision ("terrain revision exhausted")
//   0x1406a0b20  predicate: object live && enabled && +0x80 != 0
//   0x1406a2920  audio backend: remove entries by (name, id)
//   0x1406a2bb0  audio backend: remove entries by name
//   0x1406a37b0  audio backend: advance clock and expire entries
//   0x1406a3a80  map<u64,...>::_M_get_insert_unique_pos
//   0x1406a3b40  validate and store the scene view description
//   0x1406a3dd0  json-like value: require object
//   0x1406a3e30  json-like value: number as double
//   0x1406a3ef0  json-like value: positive integer
//   0x1406a3f60  scene registration record destructor
//   0x1406a5900  static map<...> _M_erase (node 0x40) for the list at 0x140df0dd0
//   0x1406a5960  map<int,...>::_M_get_insert_unique_pos
//   0x1406a5a20  forwarder into 0x1406a2bb0
//   0x1406a5a30  forwarder into 0x1406a2920
//   0x1406a69e0  __inplace_stable_sort by int key at +0xe8
//   0x1406a7500  __stable_sort_adaptive_resize (pointer elements)
//   0x1406a9360  validate particle emitter parameters
//   0x1406a9640  validate particle region parameters
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_416_types.hpp"

extern "C" {
// runtime
void* sub_140af2120(std::uint64_t size);                         // __cxa_allocate_exception
void sub_140af2410(void* ex);                                    // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor); // __cxa_throw
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
void sub_140ac6080(void* self, const char* msg);                 // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                                  // std::invalid_argument::~invalid_argument
void sub_140aa5ba0(void* self, const char* msg);                 // std::logic_error(const char*)
void sub_140aa5e20(void* self);                                  // std::logic_error::~logic_error
void sub_140ac2970(void* self, const char* msg);                 // std exception ctor (typeinfo *0x140d06a90)
void sub_140ac2ad0(void* self);                                  // its destructor
void* sub_140aec1b0(void* node);                                 // _Rb_tree_decrement
void* sub_140aec260(void* node);                                 // _Rb_tree_increment
void* sub_140aec890(void* node, void* header);                   // _Rb_tree_rebalance_for_erase
void sub_140ad2440(void* str, const void* src);                  // string::_M_assign(const string&)
void sub_140077ce0(void* ctrl);                                  // _Sp_counted_base::_M_release (slow path)
int gb416_memcmp(const void* a, const void* b, std::uint64_t n) __asm__("memcmp");    // import thunk
void* gb416_memmove(void* d, const void* s, std::uint64_t n) __asm__("memmove");      // import thunk

// original code
void sub_140493710(std::uint32_t ok, const char* msg);            // throws invalid_argument(msg) unless ok
void sub_14069ac80(double x, double lo, double hi, const char* msg);  // throws unless finite and in [lo, hi]
void sub_140699de0(void* prediction);                            // validates a drop prediction
void sub_140645fe0(void* owner, void* name, std::uint64_t handle);
void sub_14008c280(void* node);                                  // _M_erase of the same map (right subtree)
void sub_1406a34f0(void* self);                                  // audio backend reset
std::uint64_t sub_1406a0ab0(void* self);                         // converted below
void sub_1406a2920(void* self, void* key, std::uint64_t id);     // converted below
void sub_1406a2bb0(void* self, void* key);                       // converted below
void sub_1406a5a50(void* first, void* last, void* buf);
void sub_1406a6120(void* first, void* middle, void* last, std::int64_t len1, std::int64_t len2, void* buf);
void sub_1406a6b20(void* first, void* middle, void* last, std::int64_t len1, std::int64_t len2, void* buf,
                   std::int64_t buf_size);
void sub_1406a6350(void* first, void* middle, void* last, std::int64_t len1, std::int64_t len2);
void sub_1406a69e0(void* first, void* last);                     // converted below
void sub_1406a7500(void* first, void* last, void* buf, std::int64_t buf_size);  // converted below
void sub_1406a9360(void* params, std::uint32_t is_secondary);    // converted below
}

namespace gt::world {

namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;
using i64 = std::int64_t;
using b416::InsertPos;
using b416::MotionSlot;
using b416::RbNode;
using b416::RbTree;

template <class T>
inline T& F(const void* base, std::uint64_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(base) + off);
}

inline char* P(const void* base, std::uint64_t off) {
    return reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(base) + off);
}

constexpr double kDblMax = 1.7976931348623157e308;

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

[[noreturn]] void ThrowWith(void (*ctor)(void*, const char*), const char* msg, void* ti, void* dtor) {
    void* ex = sub_140af2120(0x10);
    ExFreeGuard g{ex};
    ctor(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, ti, dtor);
}

// std::invalid_argument(<original literal at msg_va>)
[[noreturn]] void ThrowInvalid(const char* msg) {
    ThrowWith(&sub_140ac6080, msg, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// Destroy a std::string member at `str` (ptr at +0, local buffer at +0x10).
inline void DisposeString(char* str) {
    char* p = F<char*>(str, 0);
    if (p != str + 0x10) sub_140af1ff0(p, F<u64>(str, 0x10) + 1);
}

// Pair range check as inlined in the particle validators:
// ucomisd |x| vs DBL_MAX (jb fail), comisd lo > x (ja fail), comisd x > hi (ja fail).
inline bool InRange(double x, double lo, double hi) {
    double ax = __builtin_fabs(x);
    if (!(kDblMax >= ax)) return false;
    if (lo > x) return false;
    if (x > hi) return false;
    return true;
}

using CbRemoved = void (*)(void* fn, u64* key);              // std::function<void(u64)> invoker
using CbKeep = u8 (*)(void* fn, u64* key);                   // std::function<bool(u64)> invoker
using CbTick = void (*)(void* fn, u64* key, void* payload);  // std::function<void(u64, T const&)> invoker

// Erase node `node` (0x98 bytes, strings at +0x28 and +0x60) from the map with header `hdr`.
inline void EraseEntry98(char* node, char* hdr) {
    char* n = static_cast<char*>(sub_140aec890(node, hdr));
    DisposeString(n + 0x60);
    DisposeString(n + 0x28);
    sub_140af1ff0(n, 0x98);
}

// Erase node `node` (0x88 bytes, string at +0x40) from the map with header `hdr`.
inline void EraseEntry88(char* node, char* hdr) {
    char* n = static_cast<char*>(sub_140aec890(node, hdr));
    DisposeString(n + 0x40);
    sub_140af1ff0(n, 0x88);
}

// Inlined body shared by 0x1406a0880 and 0x1406a37b0 after the reentry check:
// walk the pending map at +0x168; entries whose deadline (+0x58) is not past
// the clock (+0x8) and that the keep-callback (+0xd0) does not reject receive
// the tick callback (+0xf0); all others get the removed-callback (+0xb0,
// exceptions swallowed) and are erased.
inline void ExpirePending(char* obj) {
    char* node = F<char*>(obj, 0x178);
    char* hdr = obj + 0x168;
    while (node != hdr) {
        bool erase = F<u64>(obj, 0x8) >= F<u64>(node, 0x58);
        if (!erase && F<u64>(obj, 0xe0) != 0) {
            u64 key = F<u64>(node, 0x50);
            F<u8>(obj, 0x1c0) = 1;
            u8 keep;
            try {
                keep = F<CbKeep>(obj, 0xe8)(obj + 0xd0, &key);
            } catch (...) {
                F<u8>(obj, 0x1c0) = 0;
                throw;
            }
            F<u8>(obj, 0x1c0) = 0;
            erase = keep == 0;
        }
        if (!erase) {
            if (F<u64>(obj, 0x100) != 0) {
                u64 key = F<u64>(node, 0x50);
                F<u8>(obj, 0x1c0) = 1;
                try {
                    F<CbTick>(obj, 0x108)(obj + 0xf0, &key, node + 0x60);
                } catch (...) {
                    F<u8>(obj, 0x1c0) = 0;
                    throw;
                }
                F<u8>(obj, 0x1c0) = 0;
            }
            node = static_cast<char*>(sub_140aec260(node));
            continue;
        }
        u64 key = F<u64>(node, 0x50);
        u8 saved = F<u8>(obj, 0x1c0);
        F<u8>(obj, 0x1c0) = 1;
        if (F<u64>(obj, 0xc0) != 0) {
            try {
                F<CbRemoved>(obj, 0xc8)(obj + 0xb0, &key);
            } catch (...) {
            }
        }
        F<u8>(obj, 0x1c0) = saved;
        char* next = static_cast<char*>(sub_140aec260(node));
        EraseEntry98(node, hdr);
        F<u64>(obj, 0x188) -= 1;
        node = next;
    }
}

// Inlined body of 0x1406a2920 / 0x1406a2bb0.  `key` is {const char* ptr, u64 len}.
inline void RemoveByName(char** self, char* key, bool match_id, u64 id) {
    char* obj = *self;
    u8 hit_flag = F<u8>(obj, 0x1c0);
    if (hit_flag != 0) ThrowInvalid(GB_GP(const char, 0x140c9861c));  // "audio backend reentry"

    char* node = F<char*>(obj, 0x1a8);
    char* hdr = obj + 0x198;
    if (node != hdr) {
        while (node != hdr) {
            u64 len = F<u64>(node, 0x48);
            bool match = len == F<u64>(key, 0x8) &&
                         (len == 0 || gb416_memcmp(F<char*>(node, 0x40), F<char*>(key, 0), len) == 0) &&
                         (!match_id || F<u64>(node, 0x30) == id);
            if (!match) {
                node = static_cast<char*>(sub_140aec260(node));
                continue;
            }
            if (hit_flag == 0) hit_flag = F<u8>(node, 0x81);
            char* next = static_cast<char*>(sub_140aec260(node));
            EraseEntry88(node, hdr);
            F<u64>(obj, 0x1b8) -= 1;
            obj = *self;
            hdr = obj + 0x198;
            node = next;
        }
        if (hit_flag != 0) {
            sub_1406a0ab0(self);
            obj = *self;
        }
    }

    node = F<char*>(obj, 0x178);
    hdr = obj + 0x168;
    while (node != hdr) {
        u64 len = F<u64>(node, 0x30);
        bool match = len == F<u64>(key, 0x8) &&
                     (len == 0 || gb416_memcmp(F<char*>(node, 0x28), F<char*>(key, 0), len) == 0) &&
                     (!match_id || F<u64>(node, 0x48) == id);
        if (!match) {
            node = static_cast<char*>(sub_140aec260(node));
            continue;
        }
        u64 k = F<u64>(node, 0x50);
        u8 saved = F<u8>(obj, 0x1c0);
        char* owner = obj;
        F<u8>(obj, 0x1c0) = 1;
        if (F<u64>(obj, 0xc0) != 0) {
            try {
                F<CbRemoved>(obj, 0xc8)(obj + 0xb0, &k);
            } catch (...) {
            }
            owner = *self;
        }
        F<u8>(obj, 0x1c0) = saved;
        char* next = static_cast<char*>(sub_140aec260(node));
        EraseEntry98(node, owner + 0x168);
        obj = *self;
        F<u64>(owner, 0x188) -= 1;
        hdr = obj + 0x168;
        node = next;
    }
}

}  // namespace

// 0x14069ff80: advance the motion integrator of `*slot_ref` to `clock`
// (ms); a different `world` drops the state (0xe8-byte object, string at
// +0x18) instead.  Returns the slot (rax).
MotionSlot* MotionAdvance(MotionSlot** slot_ref, u64 world, u64 clock) {
    if (static_cast<i64>(world | clock) < 0)
        ThrowInvalid(GB_GP(const char, 0x140c98540));  // "motion world/clock exceeds signed range"
    MotionSlot* slot = *slot_ref;
    if (slot->world_08 == world) {
        u64 last = slot->clock_10;
        if (clock < last) ThrowInvalid(GB_GP(const char, 0x140c98568));  // "motion clock moved backwards"
        char* st = static_cast<char*>(slot->state_00);
        if (st != nullptr) {
            u64 dt = clock - last;
            if (dt > 0xfa) dt = 0xfa;
            double t_all = static_cast<double>(static_cast<i64>(dt)) / 1000.0;
            double pos_x = F<double>(st, 0x48) * t_all + F<double>(st, 0x38);
            double vmax = F<double>(st, 0x60);
            double v0 = vmax < F<double>(st, 0x50) ? vmax : F<double>(st, 0x50);  // minsd
            double acc = F<double>(st, 0x58);
            double t_acc;
            double t_rest = t_all;
            if (acc > 0.0) {
                t_acc = (vmax - v0) / acc;
                t_acc = t_acc < t_rest ? t_acc : t_rest;  // minsd
                if (t_acc > 0.0)
                    t_rest = t_rest - t_acc;
                else
                    t_acc = 0.0;
            } else {
                t_acc = t_rest;
                t_rest = t_rest - t_rest;
            }
            double v1 = acc * t_acc;
            double half = acc * 0.5;
            half = half * t_acc;
            v1 = v1 + v0;
            double d0 = v0 * t_acc;
            v1 = v1 < vmax ? v1 : vmax;  // minsd
            half = half * t_acc;
            double d1 = t_rest * v1;
            double pos_y = half + d0;
            pos_y = pos_y + F<double>(st, 0x40);
            pos_y = pos_y + d1;
            double nx = 1048576.0;
            if (1048576.0 > pos_x) nx = pos_x > 0.0 ? pos_x : 0.0;  // maxsd
            F<double>(st, 0x38) = nx;
            double ny = 1048576.0;
            if (1048576.0 > pos_y) ny = pos_y > 0.0 ? pos_y : 0.0;  // maxsd
            F<double>(st, 0x40) = ny;
            double nv = 4096.0;
            if (4096.0 > v1) nv = v1 > -4096.0 ? v1 : -4096.0;  // maxsd
            F<double>(st, 0x50) = nv;
        }
    } else {
        char* old = static_cast<char*>(slot->state_00);
        slot->state_00 = nullptr;
        if (old != nullptr) {
            DisposeString(old + 0x18);
            sub_140af1ff0(old, 0xe8);
            slot = *slot_ref;
        }
    }
    slot->world_08 = world;
    slot->clock_10 = clock;
    return slot;
}

// 0x1406a0590: when the motion state behind **self has id `id` and name
// `name` ({ptr,len}), validate the drop prediction and store its 0x88 bytes
// at state+0x38.  Returns 1 when stored, 0 when the identity differs.
u32 MotionStoreDropPrediction(char*** self, char* name, u64 id, double* pred) {
    char* st = **self;
    if (st == nullptr || F<u64>(st, 0) != id) return 0;
    u64 len = F<u64>(st, 0x20);
    if (len != F<u64>(name, 0x8)) return 0;
    if (len != 0 && gb416_memcmp(F<char*>(st, 0x18), F<char*>(name, 0), len) != 0) return 0;
    sub_140699de0(pred);
    bool ok = false;
    if (!(__builtin_fabs(pred[14]) > 4096.0) && !(__builtin_fabs(pred[15]) > 4096.0)) {
        double v = pred[16];
        if (!(0.0 > v) && !(v > 250.0)) {
            double r = v;
            if (4503599627370496.0 > __builtin_fabs(v)) {
                double t = static_cast<double>(static_cast<i64>(v));
                if (!(t <= v)) t = t - 1.0;  // cmpnlesd + and 1.0
                r = __builtin_copysign(t, v);
            }
            ok = v == r;
        }
    }
    if (!ok) ThrowInvalid(GB_GP(const char, 0x140c985d8));  // "motion drop prediction exceeds bounds"
    char* dst = **self;
    for (u64 off = 0; off < 0x88; off += 8) F<u64>(dst, 0x38 + off) = F<u64>(pred, off);
    return 1;
}

// 0x1406a0780: copy the motion state record behind **self into `out`.
u32 MotionCopyState(char*** self, char* out) {
    char* st = **self;
    if (st == nullptr) return 0;
    F<u64>(out, 0x00) = F<u64>(st, 0x00);
    F<u64>(out, 0x08) = F<u64>(st, 0x08);
    F<u64>(out, 0x10) = F<u64>(st, 0x10);
    sub_140ad2440(out + 0x18, st + 0x18);
    for (u64 off = 0x38; off < 0xb8; off += 8) F<u64>(out, off) = F<u64>(st, off);
    F<u64>(out, 0xb8) = F<u64>(st, 0xb8);
    u8 b = F<u8>(st, 0xc0);
    F<u64>(out, 0xc8) = F<u64>(st, 0xc8);
    u64 d0 = F<u64>(st, 0xd0);
    F<u8>(out, 0xc0) = b;
    F<u64>(out, 0xd0) = d0;
    F<u64>(out, 0xd8) = F<u64>(st, 0xd8);
    F<u64>(out, 0xe0) = F<u64>(st, 0xe0);
    return 1;
}

// 0x1406a0880: audio backend tick - expire pending entries.
void AudioBackendExpire(char* obj) {
    if (F<u8>(obj, 0x1c0) != 0)
        ThrowWith(&sub_140aa5ba0, GB_GP(const char, 0x140c9861c),  // "audio backend reentry"
                  GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
    ExpirePending(obj);
}

// 0x1406a0ab0: ++revision at (*self)+0x10; throws at the wrap.
u64 TerrainBumpRevision(char** self) {
    char* obj = *self;
    u64 rev = F<u64>(obj, 0x10);
    if (rev == ~0ull)
        ThrowWith(&sub_140ac2970, GB_GP(const char, 0x140c98632),  // "terrain revision exhausted"
                  GB_G(void*, 0x140d06a90), reinterpret_cast<void*>(&sub_140ac2ad0));
    rev += 1;
    F<u64>(obj, 0x10) = rev;
    return rev;
}

// 0x1406a0b20
u32 IsActiveWithPayload(char** self) {
    char* obj = *self;
    if (F<u64>(obj, 0) == 0) return 0;
    u32 en = F<u8>(obj, 0x18);
    if (en == 0) return 0;
    return F<u64>(obj, 0x80) != 0 ? 1u : 0u;
}

// 0x1406a2920
void AudioBackendRemoveByNameId(char** self, char* key, u64 id) { RemoveByName(self, key, true, id); }

// 0x1406a2bb0
void AudioBackendRemoveByName(char** self, char* key) { RemoveByName(self, key, false, 0); }

// 0x1406a37b0: audio backend: set clock and expire entries.
void AudioBackendAdvance(char** self, u64 clock) {
    sub_140493710(static_cast<u8>(F<u8>(*self, 0x1c0) ^ 1), GB_GP(const char, 0x140c9861c));  // "audio backend reentry"
    if (static_cast<i64>(clock) < 0)
        ThrowInvalid(GB_GP(const char, 0x140c986a0));  // "scene world/clock exceeds signed range"
    char* obj = *self;
    if (F<u64>(obj, 0) == 1) {
        sub_140493710(clock >= F<u64>(obj, 0x8) ? 1u : 0u, GB_GP(const char, 0x140c986c7));  // "scene clock moved backwards"
        obj = *self;
    } else {
        sub_1406a34f0(self);
        obj = *self;
        F<u64>(obj, 0) = 1;
    }
    F<u64>(obj, 0x8) = clock;
    if (F<u8>(obj, 0x1c0) != 0)
        ThrowWith(&sub_140aa5ba0, GB_GP(const char, 0x140c9861c),
                  GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
    ExpirePending(obj);
}

// 0x1406a3a80: _Rb_tree<u64,...>::_M_get_insert_unique_pos
InsertPos* MapU64GetInsertUniquePos(InsertPos* result, RbTree* tree, u64 key) {
    RbNode* x = tree->header_08.parent_08;
    RbNode* y;
    RbNode* j;
    u64 k;
    if (x == nullptr) {
        y = &tree->header_08;
    } else {
        bool comp;
        do {
            y = x;
            k = F<u64>(y, 0x20);
            comp = key < k;
            x = comp ? y->left_10 : y->right_18;
        } while (x != nullptr);
        j = y;
        if (!comp) goto check;
    }
    if (y == tree->header_08.left_10) {
        result->second_08 = y;
        result->first_00 = nullptr;
        return result;
    }
    j = static_cast<RbNode*>(sub_140aec1b0(y));
    k = F<u64>(j, 0x20);
check:
    if (k < key) {
        result->second_08 = y;
        result->first_00 = nullptr;
    } else {
        result->second_08 = nullptr;
        result->first_00 = j;
    }
    return result;
}

// 0x1406a3b40: validate the scene view description `v` and store its 0x58
// bytes at (*self)+0x18.
char* SceneSetView(char** self, char* v) {
    sub_140493710(F<u64>(*self, 0) != 0 ? 1u : 0u, GB_GP(const char, 0x140c986e8));  // "scene requires live native world"
    u32 ok = 0;
    {
        double a0 = __builtin_fabs(F<double>(v, 0x08));
        if (kDblMax >= a0 && 1048576.0 >= a0) {
            double x10 = F<double>(v, 0x10);
            double a1 = __builtin_fabs(x10);
            if (kDblMax >= a1 && 1048576.0 >= a1) {
                double x18 = F<double>(v, 0x18);
                double a2 = __builtin_fabs(x18);
                if (kDblMax >= a2 && 1048576.0 >= a2) {
                    double x20 = F<double>(v, 0x20);
                    double a3 = __builtin_fabs(x20);
                    if (kDblMax >= a3 && 1048576.0 >= a3) {
                        if (x18 > F<double>(v, 0x08)) ok = x20 > x10 ? 1u : 0u;
                    }
                }
            }
        }
    }
    sub_140493710(ok, GB_GP(const char, 0x140c98709));  // "invalid scene view bounds"
    double z = F<double>(v, 0x38);
    if (!(kDblMax >= __builtin_fabs(z)) || !(z > 0.0) || !(64.0 >= z) || !(F<double>(v, 0x28) > 0.0) ||
        !(65536.0 >= F<double>(v, 0x28)) || !(F<double>(v, 0x30) > 0.0) || !(65536.0 >= F<double>(v, 0x30)))
        ThrowInvalid(GB_GP(const char, 0x140c98723));  // "invalid scene viewport"
    if (static_cast<u32>(F<u32>(v, 0x50) - 1) > 0xff || static_cast<u32>(F<u32>(v, 0x54) - 1) > 0xff)
        ThrowInvalid(GB_GP(const char, 0x140c98740));  // "scene map exceeds bounded grid"
    if (F<u8>(v, 0x1) != 0) {
        double a = __builtin_fabs(F<double>(v, 0x40));
        double b = 0;
        bool good = kDblMax >= a && 1048576.0 >= a;
        if (good) {
            b = __builtin_fabs(F<double>(v, 0x48));
            good = kDblMax >= b && 1048576.0 >= b;
        }
        if (!good) ThrowInvalid(GB_GP(const char, 0x140c98760));  // "invalid scene player observation"
    }
    char* dst = *self;
    for (u64 off = 0; off < 0x58; off += 8) F<u64>(dst, 0x18 + off) = F<u64>(v, off);
    return dst;
}

// 0x1406a3dd0: value at `v` (type tag at +0x30) must be an object (6).
char* SceneRequireObject(char* v) {
    if (F<u8>(v, 0x30) != 6) ThrowInvalid(GB_GP(const char, 0x140c98788));  // "scene resource requires object"
    return v;
}

// 0x1406a3e30: numeric value (3 = double, 2 = int64) as double.
double SceneRequireNumber(char* v) {
    u8 tag = F<u8>(v, 0x30);
    if (tag == 3) {
        double d = F<double>(v, 0);
        if (!(kDblMax >= __builtin_fabs(d)))
            ThrowInvalid(GB_GP(const char, 0x140c987d0));  // "scene/audio requires finite number"
        return d;
    }
    if (tag == 2) return static_cast<double>(F<i64>(v, 0));
    ThrowInvalid(GB_GP(const char, 0x140c987a8));  // "scene/audio requires numeric field"
}

// 0x1406a3ef0: positive integer value.
i64 SceneRequirePositiveInt(char* v) {
    if (F<u8>(v, 0x30) == 2) {
        i64 x = F<i64>(v, 0);
        if (x > 0) return x;
    }
    ThrowInvalid(GB_GP(const char, 0x140c987f8));  // "scene handle/scope requires positive integer"
}

// 0x1406a3f60: destructor of a registration record: unregister every
// handle from owner (+0x10) under name (+0x20), free the vectors, the name
// and the shared_ptr at +0x18.  Exceptions from the unregister calls are
// swallowed.
void SceneRegistrationDestroy(char* self) {
    u64 h = F<u64>(self, 0x40);
    if (h != 0) {
        try {
            sub_140645fe0(F<void*>(self, 0x10), self + 0x20, h);
        } catch (...) {
        }
    }
    h = F<u64>(self, 0x48);
    if (h != 0) {
        try {
            sub_140645fe0(F<void*>(self, 0x10), self + 0x20, h);
        } catch (...) {
        }
    }
    u64* it = F<u64*>(self, 0x50);
    u64* end = F<u64*>(self, 0x58);
    for (; it != end; ++it) {
        try {
            sub_140645fe0(F<void*>(self, 0x10), self + 0x20, *it);
        } catch (...) {
        }
    }
    it = F<u64*>(self, 0x68);
    u64* vbeg = F<u64*>(self, 0x70);
    if (it != vbeg) {
        end = vbeg;
        for (; it != end; ++it) {
            try {
                sub_140645fe0(F<void*>(self, 0x10), self + 0x20, *it);
            } catch (...) {
            }
        }
        vbeg = F<u64*>(self, 0x68);
    }
    if (vbeg != nullptr)
        sub_140af1ff0(vbeg, static_cast<u64>(F<char*>(self, 0x78) - reinterpret_cast<char*>(vbeg)));
    char* v1 = F<char*>(self, 0x50);
    if (v1 != nullptr) sub_140af1ff0(v1, static_cast<u64>(F<char*>(self, 0x60) - v1));
    DisposeString(self + 0x20);
    char* ctrl = F<char*>(self, 0x18);
    if (ctrl == nullptr) return;
    if (F<u64>(ctrl, 8) == 0x100000001ull) {
        F<u64>(ctrl, 8) = 0;
        GB_VCALL(void(void*), ctrl, 0x10)(ctrl);
        GB_VCALL(void(void*), ctrl, 0x18)(ctrl);
    } else if (__atomic_sub_fetch(&F<i32>(ctrl, 8), 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(ctrl);
    }
}

// 0x1406a5900: _M_erase of the static map whose root is at 0x140df0dd0
// (node 0x40, string value at +0x20).
void StaticMapErase() {
    char* node = GB_G(char*, 0x140df0dd0);
    while (node != nullptr) {
        sub_14008c280(F<void*>(node, 0x18));
        char* next = F<char*>(node, 0x10);
        DisposeString(node + 0x20);
        sub_140af1ff0(node, 0x40);
        node = next;
    }
}

// 0x1406a5960: _Rb_tree<int,...>::_M_get_insert_unique_pos
InsertPos* MapI32GetInsertUniquePos(InsertPos* result, RbTree* tree, i32 key) {
    RbNode* x = tree->header_08.parent_08;
    RbNode* y;
    RbNode* j;
    i32 k;
    if (x == nullptr) {
        y = &tree->header_08;
    } else {
        bool comp;
        do {
            y = x;
            k = F<i32>(y, 0x20);
            comp = key < k;
            x = comp ? y->left_10 : y->right_18;
        } while (x != nullptr);
        j = y;
        if (!comp) goto check;
    }
    if (y == tree->header_08.left_10) {
        result->second_08 = y;
        result->first_00 = nullptr;
        return result;
    }
    j = static_cast<RbNode*>(sub_140aec1b0(y));
    k = F<i32>(j, 0x20);
check:
    if (key > k) {
        result->second_08 = y;
        result->first_00 = nullptr;
    } else {
        result->second_08 = nullptr;
        result->first_00 = j;
    }
    return result;
}

// 0x1406a5a20
void ForwardRemoveByName(char** self) {
    char* p = *self;
    sub_1406a2bb0(F<void*>(p, 0), p + 0x10);
}

// 0x1406a5a30
void ForwardRemoveByNameId(char** self, u64* id) {
    char* p = *self;
    sub_1406a2920(F<void*>(p, 0), p + 0x10, *id);
}

// 0x1406a69e0: std::__inplace_stable_sort over pointers, key = int32 at +0xe8.
void InplaceStableSortByE8(char** first, char** last) {
    i64 bytes = reinterpret_cast<char*>(last) - reinterpret_cast<char*>(first);
    if (bytes > 0x70) {
        i64 half = bytes >> 4;
        char** middle = first + half;
        sub_1406a69e0(first, middle);
        sub_1406a69e0(middle, last);
        sub_1406a6350(first, middle, last, half, last - middle);
        return;
    }
    if (first == last) return;
    char** i = first + 1;
    if (i == last) return;
    i64 n = 8;
    for (; i != last; ++i, n += 8) {
        char* val = *i;
        i32 k = F<i32>(val, 0xe8);
        if (k < F<i32>(*first, 0xe8)) {
            char** dst = reinterpret_cast<char**>(reinterpret_cast<char*>(i) + 8 - n);
            if (n > 8)
                gb416_memmove(dst, first, static_cast<u64>(n));
            else if (n == 8)
                *dst = *first;
            *first = val;
        } else {
            char* prev = i[-1];
            char** hole = i;
            if (k < F<i32>(prev, 0xe8)) {
                char** p = i - 1;
                do {
                    p[1] = prev;
                    hole = p;
                    prev = p[-1];
                    --p;
                } while (k < F<i32>(prev, 0xe8));
            }
            *hole = val;
        }
    }
}

// 0x1406a7500: std::__stable_sort_adaptive_resize (pointer elements).
void StableSortAdaptiveResize(char** first, char** last, char** buf, i64 buf_size) {
    i64 len = last - first;
    i64 half = (len + 1) / 2;
    char** middle = first + half;
    i64 len2 = last - middle;
    if (half > buf_size) {
        sub_1406a7500(first, middle, buf, buf_size);
        sub_1406a7500(middle, last, buf, buf_size);
        sub_1406a6b20(first, middle, last, half, len2, buf, buf_size);
    } else {
        sub_1406a5a50(first, middle, buf);
        sub_1406a5a50(middle, last, buf);
        sub_1406a6120(first, middle, last, half, len2, buf);
    }
}

// 0x1406a9360: validate particle emitter parameters (`secondary` selects the
// 2000 ms lifetime bound instead of 10000 ms).
void ParticleValidateEmitter(char* p, u8 secondary) {
    u32 life = F<u32>(p, 0);
    u32 limit = secondary == 0 ? 10000u : 2000u;
    if (life <= 0xf || limit < life || life < F<u32>(p, 0x4))
        ThrowInvalid(GB_GP(const char, 0x140c98b40));  // "particle lifetime/fade exceeds bounds"
    if (!InRange(F<double>(p, 0x08), -4096.0, 4096.0) || !InRange(F<double>(p, 0x10), -4096.0, 4096.0))
        ThrowInvalid(GB_GP(const char, 0x140c98b68));  // "particle velocity exceeds bounds"
    if (!InRange(F<double>(p, 0x18), 0.0, 4096.0) || !InRange(F<double>(p, 0x20), 0.0, 4096.0))
        ThrowInvalid(GB_GP(const char, 0x140c98b90));  // "particle velocity spread exceeds bounds"
    sub_14069ac80(F<double>(p, 0x28), -8192.0, 8192.0, GB_GP(const char, 0x140c98bb8));  // gravity
    if (!InRange(F<double>(p, 0x30), 0.125, 256.0) || !InRange(F<double>(p, 0x38), 0.125, 256.0))
        ThrowInvalid(GB_GP(const char, 0x140c98bd8));  // "particle size exceeds bounds"
    sub_14069ac80(F<double>(p, 0x40), 0.125, 128.0, GB_GP(const char, 0x140c98bf8));  // streak length
    sub_14069ac80(F<double>(p, 0x48), 0.125, 8.0, GB_GP(const char, 0x140c98c20));    // aspect
    sub_14069ac80(F<double>(p, 0x50), 0.0, 1.0, GB_GP(const char, 0x140c98c3f));      // glow
    if (F<u32>(p, 0x60) > 2) ThrowInvalid(GB_GP(const char, 0x140c98c5c));  // "unknown particle shape"
}

// 0x1406a9640: validate a particle system description.
void ParticleValidateSystem(char* p) {
    sub_1406a9360(p, 0);
    sub_1406a9360(p + 0xb8, 1);
    if (F<u32>(p, 0x120) > 8 || static_cast<u32>(F<u32>(p, 0x90) - 1) > 0x7ff ||
        static_cast<u32>(F<u32>(p, 0xb0) + 0x8000) > 0xffff)
        ThrowInvalid(GB_GP(const char, 0x140c98c78));  // "particle pool/order exceeds bounds"
    u8 normalized = F<u8>(p, 0x98);
    double hi = normalized != 0 ? 2.0 : 1048576.0;
    double lo = normalized != 0 ? -2.0 : -1048576.0;
    if (!InRange(F<double>(p, 0x68), lo, hi) || !InRange(F<double>(p, 0x70), lo, hi))
        ThrowInvalid(GB_GP(const char, 0x140c98ca0));  // "particle region origin exceeds bounds"
    sub_14069ac80(F<double>(p, 0x78), 0.0, normalized != 0 ? 4.0 : 1048576.0,
                  GB_GP(const char, 0x140c98cc8));  // region width
    sub_14069ac80(F<double>(p, 0x80), 0.0, F<u8>(p, 0x98) != 0 ? 4.0 : 1048576.0,
                  GB_GP(const char, 0x140c98cf0));  // region height
    sub_14069ac80(F<double>(p, 0x88), 0.0, 2000.0, GB_GP(const char, 0x140c98d16));  // rate
    sub_14069ac80(F<double>(p, 0xa8), 0.0, 1.0, GB_GP(const char, 0x140c98d38));     // restitution
    if (F<u8>(p, 0x9b) != 0)
        sub_14069ac80(F<double>(p, 0xa0), 0.0, 1048576.0, GB_GP(const char, 0x140c98d60));  // occlusion plane
    if (F<u32>(p, 0xb4) > 2) ThrowInvalid(GB_GP(const char, 0x140c98d90));  // "unknown particle collision policy"
}

}  // namespace gt::world

GB_HOOK(0x14069ff80, gt::world::MotionAdvance)
GB_HOOK(0x1406a0590, gt::world::MotionStoreDropPrediction)
GB_HOOK(0x1406a0780, gt::world::MotionCopyState)
GB_HOOK(0x1406a0880, gt::world::AudioBackendExpire)
GB_HOOK(0x1406a0ab0, gt::world::TerrainBumpRevision)
GB_HOOK(0x1406a0b20, gt::world::IsActiveWithPayload)
GB_HOOK(0x1406a2920, gt::world::AudioBackendRemoveByNameId)
GB_HOOK(0x1406a2bb0, gt::world::AudioBackendRemoveByName)
GB_HOOK(0x1406a37b0, gt::world::AudioBackendAdvance)
GB_HOOK(0x1406a3a80, gt::world::MapU64GetInsertUniquePos)
GB_HOOK(0x1406a3b40, gt::world::SceneSetView)
GB_HOOK(0x1406a3dd0, gt::world::SceneRequireObject)
GB_HOOK(0x1406a3e30, gt::world::SceneRequireNumber)
GB_HOOK(0x1406a3ef0, gt::world::SceneRequirePositiveInt)
GB_HOOK(0x1406a3f60, gt::world::SceneRegistrationDestroy)
GB_HOOK(0x1406a5900, gt::world::StaticMapErase)
GB_HOOK(0x1406a5960, gt::world::MapI32GetInsertUniquePos)
GB_HOOK(0x1406a5a20, gt::world::ForwardRemoveByName)
GB_HOOK(0x1406a5a30, gt::world::ForwardRemoveByNameId)
GB_HOOK(0x1406a69e0, gt::world::InplaceStableSortByE8)
GB_HOOK(0x1406a7500, gt::world::StableSortAdaptiveResize)
GB_HOOK(0x1406a9360, gt::world::ParticleValidateEmitter)
GB_HOOK(0x1406a9640, gt::world::ParticleValidateSystem)
