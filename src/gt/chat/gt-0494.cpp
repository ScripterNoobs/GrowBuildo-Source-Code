// Batch gt-0494 (index 493): 0x14083cb00 .. 0x14083db30.
//
// 0x14083cb00  _Rb_tree::_M_erase of the global map<std::string, std::function>
//              (node 0x60 bytes). The original unrolls the recursion eight
//              levels deep (LTO); the plain loop below visits and frees nodes
//              in exactly the same order and recurses through the original entry.
// 0x14083ced0  _M_get_insert_unique_pos(string key) of that map (root at
//              0x140df1130, header 0x140df1128, leftmost 0x140df1138); key
//              compare = memcmp (thunk 0x1409e1468) + length difference clamped to int.
// 0x14083d030  id predicate (3498, 3770, 3772, 3286, 3412, 3414, 3280, 3284).
// 0x14083d080 / 0x14083d120  type -> category mappings of the int at +4.
// 0x14083d180  builds a two-character colour code std::string (backtick + one
//              of '4', '1', '6', '#', 'b') into a hidden-result std::string.
// 0x14083d260  wander update (step dt); 0x14083db30 its initialiser, which
//              runs up to 100 steps of 0.1. Both use the context's virtual
//              random (slot +0x20), length (slot +0x80) and
//              "TurnAngleToward_Degrees" (slot +0x88). The original inlines the
//              default implementations (0x1407bcee0, 0x1407bcf50, 0x1407c3b20)
//              when the slot holds them (LTO devirtualisation); calling the slot
//              is identical, since those inlined bodies are the slot functions.
//              Float constants read from .rdata 0x140cc1800..0x140cc1844.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include "../../include_pending/batch_493_types.hpp"

extern "C" {
void sub_14083cb00(gt::chat::FnMapNode* node);
void sub_14083d260(gt::chat::WanderState* self, void* ctx, float dt);
int memcmp(const void* a, const void* b, std::size_t n);  // import thunk 0x1409e1468
gt::chat::FnMapNode* sub_140aec1b0(gt::chat::FnMapNode* node);    // _Rb_tree_decrement
void sub_140af1ff0(void* p, std::size_t size);                     // operator delete(void*, size_t)
void* sub_140075c40(void* str, const char* s, const void* alloc);  // std::string(const char*, const alloc&)
std::uint8_t sub_14083bd60(float x, float y, float scale, std::uint8_t flag, void* ctx, float dx,
                           float dy);
}

namespace gt::chat {

// ---------------------------------------------------------------- 0x14083cb00
void FnMap_Erase(FnMapNode* x) {
    while (x != nullptr) {
        sub_14083cb00(x->right_18);
        void (*mgr)(void*, void*, int) = x->fn_manager_50;
        FnMapNode* y = x->left_10;
        if (mgr != nullptr) mgr(x->fn_storage_40, x->fn_storage_40, 3);  // __destroy_functor
        if (x->key_data_20 != x->key_sso_30)
            sub_140af1ff0(x->key_data_20, *reinterpret_cast<std::uint64_t*>(x->key_sso_30) + 1);
        sub_140af1ff0(x, 0x60);
        x = y;
    }
}

// ---------------------------------------------------------------- 0x14083ced0
FnMapInsertPos* FnMap_GetInsertUniquePos(FnMapInsertPos* result, const char* key, std::uint64_t len) {
    std::uint8_t* tree = GB_GP(std::uint8_t, 0x140df1120);
    FnMapNode* header = reinterpret_cast<FnMapNode*>(tree + 8);
    FnMapNode* x = *reinterpret_cast<FnMapNode**>(tree + 0x10);
    FnMapNode* y = nullptr;
    FnMapNode* j;
    const char* kd;
    std::uint64_t kl;

    if (x == nullptr) {
        j = header;
    } else {
        kd = x->key_data_20;
        kl = x->key_len_28;
        for (;;) {
            bool go_left;
            std::uint64_t n = kl <= len ? kl : len;
            int r = 0;
            if (n != 0) r = memcmp(key, kd, n);
            if (r != 0) {
                go_left = r < 0;
            } else {
                std::int64_t d = static_cast<std::int64_t>(len - kl);
                if (d > 0x7fffffff)
                    go_left = false;
                else if (d < -0x80000000ll)
                    go_left = true;
                else
                    go_left = static_cast<std::int32_t>(d) < 0;
            }
            FnMapNode* next = go_left ? x->left_10 : x->right_18;
            if (next == nullptr) {
                if (!go_left) {
                    y = x;
                    j = x;
                    goto compare;
                }
                j = x;
                break;
            }
            x = next;
            kd = x->key_data_20;
            kl = x->key_len_28;
        }
    }

    // went left (or empty root): if j is leftmost, insert there
    if (*reinterpret_cast<FnMapNode**>(tree + 0x18) == j) {
        result->first = nullptr;
        result->second = j;
        return result;
    }
    y = j;
    j = sub_140aec1b0(j);
    kd = j->key_data_20;
    kl = j->key_len_28;

compare: {
    std::uint64_t n = kl <= len ? kl : len;
    int c = 0;
    if (n != 0) c = memcmp(kd, key, n);
    if (c == 0) {
        std::int64_t d = static_cast<std::int64_t>(kl - len);
        if (d > 0x7fffffff) {
            result->first = j;
            result->second = nullptr;
            return result;
        }
        if (d < -0x80000000ll) {
            result->first = nullptr;
            result->second = y;
            return result;
        }
        c = static_cast<std::int32_t>(d);
    }
    if (c < 0) {
        result->first = nullptr;
        result->second = y;
    } else {
        result->first = j;
        result->second = nullptr;
    }
    return result;
}
}

// ---------------------------------------------------------------- 0x14083d030
bool IsIdInSet_14083d030(std::int32_t id) {
    bool r = ((id - 3770) & -3) == 0 || id == 3498;
    if (r) return r;
    r = (id | 2) == 3414 || id == 3286;
    if (r) return r;
    return (id | 4) == 3284;
}

// ---------------------------------------------------------------- 0x14083d080
std::int32_t Category_14083d080(const void* obj) {
    std::int32_t v = GB_FIELD(const std::int32_t, obj, 4);
    if (v > 21) {
        if (v <= 36) return static_cast<std::uint8_t>((static_cast<std::uint32_t>(v - 22) <= 1) | (v == 28));
        if (v == 37 || v == 64) return 7;
        return (v == 107) << 3;
    }
    if (v > 17) {
        if (v == 18) return 1;
        if (v == 19) return 3;
        return (v == 20) << 3;
    }
    if (v == 0) return 0;
    if (v == 3) return 6;
    return (v == 8) * 5;
}

// ---------------------------------------------------------------- 0x14083d120
std::int32_t Category_14083d120(const void* obj) {
    std::int32_t v = GB_FIELD(const std::int32_t, obj, 4);
    if (v <= 17) {
        if (v == 0) return 0;
        if (v == 3) return 6;
        return (v == 8) * 5;
    }
    if (static_cast<std::uint32_t>(v) > 0x1c) return 0;
    std::int32_t r = static_cast<std::int32_t>((0x10c40000u >> v) & 1);
    if (r != 0) return r;
    if (v == 19) return 3;
    return (v == 20) << 3;
}

// ---------------------------------------------------------------- 0x14083d180
void* ColourCodeString(void* result, std::uint8_t code) {
    char alloc = 0;  // std::allocator<char> temporary
    if (code == 2) {
        sub_140075c40(result, GB_GP(const char, 0x140cc0a04), &alloc);  // backtick '6'
        return result;
    }
    if (code > 2) {
        if (code == 3)
            sub_140075c40(result, GB_GP(const char, 0x140cc0a07), &alloc);  // backtick '#'
        else
            sub_140075c40(result, GB_GP(const char, 0x140cc0a0a), &alloc);  // backtick 'b'
        return result;
    }
    std::uint8_t* s = static_cast<std::uint8_t*>(result);
    *reinterpret_cast<std::uint8_t**>(s) = s + 0x10;
    *reinterpret_cast<std::uint16_t*>(s + 0x10) = code != 0 ? 0x3160 : 0x3460;  // backtick '1' / '4'
    s[0x12] = 0;
    *reinterpret_cast<std::uint64_t*>(s + 8) = 2;
    return result;
}

// ---------------------------------------------------------------- 0x14083d260
namespace {
constexpr float kInv2p31 = 4.656612873077393e-10f;  // 0x140cc1800

inline std::int32_t CtxRandom(void* ctx) { return GB_VCALL(std::int32_t(void*), ctx, 0x20)(ctx); }
}  // namespace

void Wander_Update(WanderState* self, void* ctx, float dt) {
    float t = self->timer_20 - dt;
    self->timer_20 = t;
    if (t <= 0.0f) {  // NaN keeps the current velocity (comiss/jna + jpe)
        std::int32_t r = CtxRandom(ctx);
        self->timer_20 = ((static_cast<float>(r) * kInv2p31) * 3.0f + 0.0f) *
                             (static_cast<float>(self->level_28 + 50) / 50.0f) +
                         self->timer_20;
        r = CtxRandom(ctx);
        self->vel_x_08 = (((static_cast<float>(r) * kInv2p31) * 60.0f - 30.0f) *
                          static_cast<float>(250 - self->level_28)) /
                         50.0f;
        if (!self->flag_26) {
            r = CtxRandom(ctx);
            self->vel_y_0c = (((static_cast<float>(r) * kInv2p31) * 20.0f - 10.0f) *
                              static_cast<float>(250 - self->level_28)) /
                             50.0f;
        } else {
            r = CtxRandom(ctx);
            if (r % 100 <= 49) {
                r = CtxRandom(ctx);
                self->vel_y_0c = (((static_cast<float>(r) * kInv2p31) * 10.0f - 10.0f) *
                                  static_cast<float>(self->level_28)) /
                                 50.0f;
            }
        }
    }

    float x;
    if (sub_14083bd60(self->x_00, self->y_04, self->scale_18, self->flag_26, ctx, self->vel_x_08 * dt,
                      0.0f) != 0) {
        x = self->vel_x_08 * dt + self->x_00;
        self->x_00 = x;
    } else {
        std::int32_t r = CtxRandom(ctx);
        float v = (((static_cast<float>(r) * kInv2p31) * 30.0f + 0.0f) *
                   static_cast<float>(250 - self->level_28)) /
                  50.0f;
        self->vel_x_08 = 0.0f < self->vel_x_08 ? -v : v;
        x = self->x_00;
    }

    float vy;
    float vy0 = self->vel_y_0c;
    float y = self->y_04;
    float sc = self->scale_18;
    if (self->flag_26) {
        float nvy = 8.0f * dt + vy0;
        self->vel_y_0c = nvy;
        std::uint8_t ok = sub_14083bd60(x, y, sc, 1, ctx, 0.0f, nvy * dt);
        vy = self->vel_y_0c;
        if (ok != 0) {
            self->y_04 = dt * vy + self->y_04;
        } else if (vy > 0.0f) {
            self->vel_y_0c = 0.0f;
            vy = 0.0f;
        }
    } else {
        std::uint8_t ok = sub_14083bd60(x, y, sc, 0, ctx, 0.0f, vy0 * dt);
        vy = self->vel_y_0c;
        if (ok != 0) {
            self->y_04 = dt * vy + self->y_04;
        } else {
            float saved = vy;
            std::int32_t r = CtxRandom(ctx);
            float v = (((static_cast<float>(r) * kInv2p31) * 10.0f + 0.0f) *
                       static_cast<float>(250 - self->level_28)) /
                      50.0f;
            vy = 0.0f < saved ? -v : v;
            self->vel_y_0c = vy;
        }
    }

    float target = 0.0f;
    if (!self->flag_26) target = vy;
    PackedVec2 vel{self->vel_x_08, vy};
    float len = GB_VCALL(float(void*, PackedVec2), ctx, 0x80)(ctx, vel);
    float step = dt * len;
    if (0.0f > target) target = target + 360.0f;
    self->angle_1c =
        GB_VCALL(float(void*, float, float, float), ctx, 0x88)(ctx, self->angle_1c, target, step);
}

// ---------------------------------------------------------------- 0x14083db30
void Wander_Init(WanderState* self, void* ctx) {
    std::int32_t lvl = self->level_28;
    self->angle_1c = 0.0f;
    std::memcpy(&self->x_00, &self->home_x_10, 8);
    float s;
    if (lvl > 49)
        s = static_cast<float>(lvl - 50) / 150.0f + 1.1f;
    else
        s = static_cast<float>(lvl) / 50.0f + 0.1f;
    self->scale_18 = 2.0f < s ? 2.0f : s;

    std::int32_t r = CtxRandom(ctx);
    self->vel_x_08 = (((static_cast<float>(r) * kInv2p31) * 60.0f - 30.0f) *
                      static_cast<float>(250 - self->level_28)) /
                     50.0f;
    r = CtxRandom(ctx);
    float f = static_cast<float>(250 - self->level_28);
    if (self->flag_26) {
        self->vel_y_0c = 0.0f;
    } else {
        self->vel_y_0c = (((static_cast<float>(r) * kInv2p31) * 20.0f - 10.0f) * f) / 50.0f;
    }
    r = CtxRandom(ctx);
    self->timer_20 = ((static_cast<float>(r) * kInv2p31) * 4.0f + 0.0f) *
                     (static_cast<float>(self->level_28) / 20.0f);
    for (int n = 100; n != 0; --n) {
        if (!self->active_24) break;
        sub_14083d260(self, ctx, 0.1f);
    }
}

}  // namespace gt::chat

GB_HOOK(0x14083cb00, gt::chat::FnMap_Erase)
GB_HOOK(0x14083ced0, gt::chat::FnMap_GetInsertUniquePos)
GB_HOOK(0x14083d030, gt::chat::IsIdInSet_14083d030)
GB_HOOK(0x14083d080, gt::chat::Category_14083d080)
GB_HOOK(0x14083d120, gt::chat::Category_14083d120)
GB_HOOK(0x14083d180, gt::chat::ColourCodeString)
GB_HOOK(0x14083d260, gt::chat::Wander_Update)
GB_HOOK(0x14083db30, gt::chat::Wander_Init)
