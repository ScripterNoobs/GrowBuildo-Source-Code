// Batch gt-0259 (work/batches.json index 258): gt-app functions
// 0x1403a6a90..0x1403ad1ac.  Translated from out/cache/text.dis
// (text/chunks/1403a6a90.asm) with the ida-full Hex-Rays output as a guide.
//
//   0x1403a85c0 / 0x1403a8670  std::function invokers of two button lambdas
//                (captures: owner, expected +0x1a8 value, int, std::string).
//   0x1403a9790  copies a VariantList (8 Proton Variants) and calls
//                sub_1405ec030(entity@+0x30, "OnInput", &list, "pos2d") unless +0x38.
//   0x1403a9970  VariantList(Variant(vec2(0,0))) -> sub_1405ec2b0(entity@+0x30,
//                "OnRender", &list, "pos2d").
//   0x1403a9d50  render pass of the store/trade screen (+0xb578 .. +0xbb38).
//   0x1403acac0..0x1403ad1ac  libstdc++ std::function _M_manager functions of
//                locally stored lambdas (op 0 typeinfo, op 1 functor ptr,
//                op 2 clone) and small bool/int invokers reading the app
//                object through the captured pointer.
//
// Proton Variant is 0x48 bytes: type, m_pVoid, 16 bytes m_var, std::string,
// onChanged signal pointer.  The VariantList holds 8 Variants (0x240 bytes).
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;

struct RawString {                // std::__cxx11::string
    char* ptr;
    u64 len;
    union {
        u64 cap;
        char buf[16];
    };
};
static_assert(sizeof(RawString) == 0x20);

struct VariantRaw {               // proton Variant
    std::int32_t type;            // +0x00
    u8 unknown_4[4];
    void* pvoid;                  // +0x08
    u8 data[16];                  // +0x10  m_var
    RawString str;                // +0x20
    void* sig;                    // +0x40  onChanged signal
};
static_assert(offsetof(VariantRaw, pvoid) == 0x08);
static_assert(offsetof(VariantRaw, data) == 0x10);
static_assert(offsetof(VariantRaw, str) == 0x20);
static_assert(offsetof(VariantRaw, sig) == 0x40);
static_assert(sizeof(VariantRaw) == 0x48);

}  // namespace

extern "C" {
void sub_140af1ff0(void* p, u64 size);              // operator delete(void*, size_t)
void sub_140acf650(void* str);                      // string::_M_dispose
void sub_140ad2440(void* dst, const void* src);     // string::_M_assign
void sub_140622750(void* variant);                  // Variant::~Variant
void sub_140088ca0(void* sig, void* variant);       // onChanged(variant)
void sub_1405ec2b0(void* entity, RawString* name, VariantRaw* list, RawString* var);
void sub_1405ec030(void* entity, RawString* name, VariantRaw* list, RawString* var);
u32 sub_1400eeb70();                                // tick count
void sub_140397cf0(void* owner, void* str, u64 arg);
void sub_1403987e0(void* owner);
void sub_140398a50(void* owner);
bool sub_1402ad230(void* p);
void sub_14039b980(void* p);
void sub_1403a9970(void* p);
void sub_1403c1ec0(void* p);
void sub_1405e3160();
void sub_1405c51a0(u32 color, float x, float y, float w, float h);
void sub_1402b39b0(void* p);
int strcmp(const char*, const char*);
}

namespace {

inline void InitEmptyString(RawString& s) {
    s.ptr = s.buf;
    s.buf[0] = 0;
    s.len = 0;
}

inline void InitString(RawString& s, const char* text, u64 n) {
    s.ptr = s.buf;
    std::memcpy(s.buf, text, n + 1);
    s.len = n;
}

inline void DestroyStringInline(RawString& s) {
    if (s.ptr != s.buf) sub_140af1ff0(s.ptr, s.cap + 1);
}

struct StringGuard {               // landing pad: string::_M_dispose
    RawString* s;
    bool armed;
    ~StringGuard() {
        if (armed) sub_140acf650(s);
    }
};

// Destroys the first `count` Variants of a list backwards (landing pads and
// the normal ~VariantList path).
struct PartialListGuard {
    VariantRaw* l;
    int count;
    ~PartialListGuard() {
        for (int j = count - 1; j >= 0; --j) sub_140622750(&l[j]);
    }
};

struct TempGuard {
    VariantRaw* t;
    bool armed;
    ~TempGuard() {
        if (armed) sub_140622750(t);
    }
};

using BoolInvoker = bool (*)(void*);
using ResultInvoker = void (*)(void*, void*);

// Common precondition of the two button lambdas (0x1403a85c0 / 0x1403a8670).
inline bool ButtonLambdaReady(char* owner, void* expected) {
    if (GB_FIELD(void*, owner, 0x1a8) != expected) return false;
    if (GB_FIELD(void*, owner, 0x178) == nullptr) return false;
    if (GB_FIELD(void*, owner, 0x170) == nullptr) return false;
    if (GB_FIELD(u8, owner, 0x3c0) != 0) return false;
    u32 t = sub_1400eeb70();
    if (t - GB_FIELD(u32, owner, 0x2a0) < GB_FIELD(u32, owner, 0x2a4)) return false;
    if (GB_FIELD(u8, owner, 0x1bc) == 0) return false;
    if (GB_FIELD(void*, owner, 0x100) != nullptr) {
        // std::function<bool()> at +0xf0 (invoker at +0x108)
        auto inv = GB_FIELD(BoolInvoker, owner, 0x108);
        if (!inv(owner + 0xf0)) return false;
    }
    return true;
}

}  // namespace

namespace gt::inventory {

// 0x1403a85c0
void ButtonLambdaA_Invoke(void** functor) {
    char* cap = static_cast<char*>(*functor);
    char* owner = GB_FIELD(char*, cap, 0);
    if (!ButtonLambdaReady(owner, GB_FIELD(void*, cap, 8))) return;
    sub_140397cf0(GB_FIELD(void*, cap, 0), cap + 0x18, GB_FIELD(u64, cap, 0x10));
}

// 0x1403a8670
void ButtonLambdaB_Invoke(void** functor) {
    char* cap = static_cast<char*>(*functor);
    char* owner = GB_FIELD(char*, cap, 0);
    if (!ButtonLambdaReady(owner, GB_FIELD(void*, cap, 8))) return;
    u32 v = GB_FIELD(u32, cap, 0x10);
    char* o = GB_FIELD(char*, cap, 0);
    if (v == 0) {
        if (strcmp(GB_FIELD(const char*, cap, 0x18), GB_GP(const char, 0x140c36a8b)) != 0)  // "Buy"
            sub_140398a50(o);
        else
            sub_1403987e0(o);
        return;
    }
    if (GB_FIELD(void*, o, 0xe0) != nullptr) {
        // std::function at +0xd0 returning a small struct (3 flag bytes read)
        u8 res[20];
        auto inv = GB_FIELD(ResultInvoker, o, 0xe8);
        inv(res, o + 0xd0);
        if (res[0] != 0 || res[1] != 0 || res[2] != 0) return;
        o = GB_FIELD(char*, cap, 0);
        v = GB_FIELD(u32, cap, 0x10);
    }
    GB_FIELD(u32, o, 0x1b8) = v;
}

// 0x1403a9790
void SendOnInputPos2d(char* self, const VariantRaw* src) {
    if (GB_FIELD(void*, self, 0x30) == nullptr) return;
    if (GB_FIELD(u8, self, 0x38) != 0) return;
    VariantRaw list[8];
    {
        PartialListGuard lg{list, 0};
        for (int j = 0; j < 8; ++j) {
            VariantRaw* d = &list[j];
            const VariantRaw* s = &src[j];
            d->str.buf[0] = 0;
            d->str.ptr = d->str.buf;
            d->str.len = 0;
            d->type = s->type;
            d->sig = nullptr;
            d->pvoid = s->pvoid;
            std::memcpy(d->data, s->data, 16);
            {
                StringGuard sg{&d->str, true};
                sub_140ad2440(&d->str, &s->str);
                sg.armed = false;
            }
            lg.count = j + 1;
            if (d->sig != nullptr) sub_140088ca0(GB_FIELD(void*, d->sig, 8), d);
        }
        RawString var;
        RawString name;
        InitString(name, "OnInput", 7);
        InitString(var, "pos2d", 5);
        {
            StringGuard gv{&var, true};
            StringGuard gn{&name, true};
            sub_1405ec030(GB_FIELD(void*, self, 0x30), &name, list, &var);
            gn.armed = false;
            gv.armed = false;
        }
        DestroyStringInline(name);
        DestroyStringInline(var);
    }
}

// 0x1403a9970
void SendOnRenderPos2d(char* self) {
    if (GB_FIELD(void*, self, 0x30) == nullptr) return;
    VariantRaw temp;               // Variant(vec2(0,0)); pVoid / upper m_var uninitialised in the original
    VariantRaw list[8];
    std::memset(&temp, 0, sizeof temp);
    InitEmptyString(temp.str);
    temp.sig = nullptr;
    temp.type = 3;
    for (int j = 0; j < 8; ++j) {
        InitEmptyString(list[j].str);
        list[j].sig = nullptr;
        if (j != 0) list[j].type = 0;
    }
    {
        PartialListGuard lg{list, 8};
        {
            TempGuard tg{&temp, true};
            list[0].type = 3;
            list[0].pvoid = temp.pvoid;
            std::memcpy(list[0].data, temp.data, 16);
            sub_140ad2440(&list[0].str, &temp.str);
            if (list[0].sig != nullptr) sub_140088ca0(GB_FIELD(void*, list[0].sig, 8), &list[0]);
            tg.armed = false;
        }
        sub_140622750(&temp);

        RawString var;
        RawString name;
        InitString(name, "OnRender", 8);
        InitString(var, "pos2d", 5);
        {
            StringGuard gv{&var, true};
            StringGuard gn{&name, true};
            sub_1405ec2b0(GB_FIELD(void*, self, 0x30), &name, list, &var);
            gn.armed = false;
            gv.armed = false;
        }
        DestroyStringInline(name);
        DestroyStringInline(var);
    }
}

// 0x1403a9d50
void StoreScreen_Render(char* self) {
    char* p_bb38 = self + 0xbb38;
    char* p_b578 = self + 0xb578;
    char* p_b950 = self + 0xb950;
    char* p_b9a8 = self + 0xb9a8;
    if (GB_FIELD(u8, self, 0xbaa0) != 0 && GB_FIELD(void*, self, 0xb6e8) != nullptr &&
        sub_1402ad230(p_bb38)) {
        sub_14039b980(p_b578);
        sub_1403a9970(p_b950);
        sub_1403c1ec0(p_b9a8);
        sub_1405e3160();
        float w = static_cast<float>(*GB_G(const std::int32_t*, 0x140d099a0));
        float h = static_cast<float>(*GB_G(const std::int32_t*, 0x140d099b0));
        sub_1405c51a0(0x92, 0.0f, 0.0f, w, h);
        sub_1402b39b0(p_bb38);
        return;
    }
    sub_1402b39b0(p_bb38);
    sub_14039b980(p_b578);
    sub_1403a9970(p_b950);
    sub_1403c1ec0(p_b9a8);
}

// --- std::function managers of locally stored lambdas -----------------------
// op 0: __get_type_info, op 1: __get_functor_ptr, op 2: __clone_functor.
template <u64 TI>
u64 LambdaManager(void** dst, void** src, int op) {
    if (op == 0) {
        *dst = GB_GP(void, TI);
    } else if (op == 1) {
        *dst = src;
    } else if (op == 2) {
        *dst = *src;
    }
    return 0;
}

// Same for empty lambdas: the clone is a no-op.
template <u64 TI>
u64 EmptyLambdaManager(void** dst, void** src, int op) {
    if (op == 0) {
        *dst = GB_GP(void, TI);
    } else if (op == 1) {
        *dst = src;
    }
    return 0;
}

// 0x1403acd60: typeinfo reached through the pointer stored at 0x140d07c60.
u64 LambdaManager_acd60(void** dst, void** src, int op) {
    if (op == 0) {
        *dst = GB_G(void*, 0x140d07c60);
    } else if (op == 1) {
        *dst = src;
    } else if (op == 2) {
        *dst = *src;
    }
    return 0;
}

// 0x1403acc70: returns a 12-byte struct by hidden pointer.
u8* BuildState_acc70(u8* result, char** functor) {
    char* app = *functor;
    result[0] = 0;
    char* p = GB_FIELD(char*, app, 0xba28);
    result[2] = 0;
    GB_FIELD(u32, result, 4) = 2;
    result[8] = 0;
    if (p != nullptr && GB_FIELD(u8, p, 0x1b9) != 0) {
        u8 v = GB_FIELD(u8, p, 0x1ba);
        if (v != 0) {
            result[1] = v;
            return result;
        }
    }
    u8 d = 0;
    if (GB_FIELD(void*, app, 0xba30) != nullptr) d = GB_FIELD(u8, app, 0xba48) ^ 1;
    result[1] = d;
    return result;
}

// 0x1403acd10
std::int64_t GetInt_ebf0(char** functor) {
    return GB_FIELD(std::int32_t, *functor, 0xebf0);
}

// 0x1403acf10
u32 Pred_acf10(char** functor) {
    char* app = *functor;
    if (GB_FIELD(void*, app, 0xb6e8) == nullptr) return 0;
    return static_cast<u32>(GB_FIELD(u8, app, 0xb938)) ^ 1u;
}

// 0x1403acf70 / 0x1403ad0a0 (identical code).  On the fall-through path the
// original only sets dl, so bits 8..31 of eax keep the low dword of the
// pointer read from +0xbd30.
u32 Pred_acf70(char** functor) {
    char* app = *functor;
    void** p = GB_FIELD(void**, app, 0xbd30);
    u32 edx = static_cast<u32>(reinterpret_cast<std::uintptr_t>(p));
    if (p != nullptr && *p != nullptr) {
        edx = 1;
        if (GB_FIELD(u8, app, 0xbd70) == 0) return edx;
    }
    return (edx & ~0xffu) | (GB_FIELD(void*, app, 0xb6e8) != nullptr ? 1u : 0u);
}

// 0x1403acff0
void Nop_acff0() {}

// 0x1403ad120: setne al - upper bits of rax keep the app pointer.
u64 Pred_ad120(char** functor) {
    char* app = *functor;
    u64 rax = reinterpret_cast<std::uintptr_t>(app);
    return (rax & ~0xffull) | (GB_FIELD(void*, app, 0xc8b8) != nullptr ? 1u : 0u);
}

}  // namespace gt::inventory

GB_HOOK(0x1403a85c0, gt::inventory::ButtonLambdaA_Invoke)
GB_HOOK(0x1403a8670, gt::inventory::ButtonLambdaB_Invoke)
GB_HOOK(0x1403a9790, gt::inventory::SendOnInputPos2d)
GB_HOOK(0x1403a9970, gt::inventory::SendOnRenderPos2d)
GB_HOOK(0x1403a9d50, gt::inventory::StoreScreen_Render)
GB_HOOK(0x1403acac0, gt::inventory::LambdaManager<0x140c3a370>)
GB_HOOK(0x1403acb00, gt::inventory::EmptyLambdaManager<0x140c3a360>)
GB_HOOK(0x1403acb30, gt::inventory::LambdaManager<0x140c3a350>)
GB_HOOK(0x1403acb70, gt::inventory::LambdaManager<0x140c3a340>)
GB_HOOK(0x1403acbb0, gt::inventory::LambdaManager<0x140c3a330>)
GB_HOOK(0x1403acbf0, gt::inventory::LambdaManager<0x140c3a320>)
GB_HOOK(0x1403acc30, gt::inventory::LambdaManager<0x140c3a310>)
GB_HOOK(0x1403acc70, gt::inventory::BuildState_acc70)
GB_HOOK(0x1403accd0, gt::inventory::LambdaManager<0x140c3a300>)
GB_HOOK(0x1403acd10, gt::inventory::GetInt_ebf0)
GB_HOOK(0x1403acd20, gt::inventory::LambdaManager<0x140c3a2f0>)
GB_HOOK(0x1403acd60, gt::inventory::LambdaManager_acd60)
GB_HOOK(0x1403acda0, gt::inventory::LambdaManager<0x140c3a2e0>)
GB_HOOK(0x1403acde0, gt::inventory::LambdaManager<0x140c3a2d0>)
GB_HOOK(0x1403ace20, gt::inventory::LambdaManager<0x140c3a2c0>)
GB_HOOK(0x1403ace60, gt::inventory::LambdaManager<0x140c3a2b0>)
GB_HOOK(0x1403acea0, gt::inventory::EmptyLambdaManager<0x140c3a2a0>)
GB_HOOK(0x1403aced0, gt::inventory::LambdaManager<0x140c3a290>)
GB_HOOK(0x1403acf10, gt::inventory::Pred_acf10)
GB_HOOK(0x1403acf30, gt::inventory::LambdaManager<0x140c3a280>)
GB_HOOK(0x1403acf70, gt::inventory::Pred_acf70)
GB_HOOK(0x1403acfb0, gt::inventory::LambdaManager<0x140c3a270>)
// 0x1403acff0 not hooked: 1-byte entry, no room for the jmp patch.
GB_HOOK(0x1403ad000, gt::inventory::EmptyLambdaManager<0x140c3a260>)
GB_HOOK(0x1403ad030, gt::inventory::LambdaManager<0x140c3a250>)
GB_HOOK(0x1403ad070, gt::inventory::EmptyLambdaManager<0x140c3a240>)
GB_HOOK(0x1403ad0a0, gt::inventory::Pred_acf70)
GB_HOOK(0x1403ad0e0, gt::inventory::LambdaManager<0x140c3a230>)
GB_HOOK(0x1403ad120, gt::inventory::Pred_ad120)
GB_HOOK(0x1403ad130, gt::inventory::LambdaManager<0x140c3a220>)
GB_HOOK(0x1403ad170, gt::inventory::LambdaManager<0x140c3a210>)
