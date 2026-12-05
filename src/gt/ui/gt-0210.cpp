// Batch gt-0210 (0x1402d6ce0..0x1402d989c): NativeInventoryMenu helpers -
// std::function / boost::function managers and invokers of the lambdas and
// binds created in NativeInventoryMenu::Build / UpdateHandle / PetQuickTouch /
// VerifyInput (typeinfo names from RTTI), the touch input handler, the
// selection-overlay render callback and three atexit destructors.
// Translated 1:1 from text/chunks/1402ce610.asm (out/cache/text.dis) with the
// Hex-Rays output (ida-full/chunks/1402ce610.c) as a hint only.
//
// Proton Variant layout used throughout (72-byte VariantList entries):
//   +0x00 int32 type (0 unused, 1 float, 3 vector2, 5 uint32)
//   +0x10 value (float / Vec2f / uint32)
//   +0x40 FunctionObject* onChanged (signal impl at +8)
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_inventory.hpp>

using gt::inventory::CxxString;
using gt::inventory::Vec2f;

extern "C" {
void* sub_140af2030(std::uint64_t size);                              // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                      // operator delete(void*, size_t)
void* sub_140008d50();                                                // app singleton
void sub_140088ca0(void* sig, void* variant);                         // Variant onChanged signal call
void sub_140075c40(void* out_str, const char* s, void* alloc);        // std::string(const char*, const alloc&)
void sub_140acf650(void* str);                                        // std::string::_M_dispose
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);  // std::string::_M_create
void sub_140ad2440(void* str, const void* src);                       // std::string::_M_assign
void* memcpy(void* d, const void* s, std::uint64_t n);               // import thunk 0x1409e1470
int _stat64i32(const char* path, void* st);                          // import thunk 0x1409e15f0
bool sub_140a847f0(const void* a, const void* b);                     // std::type_info::operator==
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);                // std::__throw_out_of_range_fmt
[[noreturn]] void sub_140b99cb0();                                    // std::__throw_bad_function_call
void sub_1400b61f0(void* node);                                       // _Rb_tree::_M_erase
void sub_1405d7700(void* obj);
void* sub_1405faf30(void* out_vec2, void* entity, const void* offset);
void* sub_1405faaa0(void* out_vec2, void* entity);                    // entity position
void* sub_1405fa930(void* out_vec2, void* entity);                    // entity size
void sub_1405ec030(void* target, void* name, void* vlist, void* arg_name);
char* sub_1405cfad0(void* var_db, void* name);                        // VariantDB::GetVar
void* sub_1405e98f0(void* entity, void* name);                        // component by name
float sub_140616260(float x, float y);                                // vector length
std::int32_t sub_1405c3b10();
bool sub_1407e3840(void* a, void* b);
void sub_1402c74d0(void* items, std::uint32_t index, const void* pos, float scale, std::int32_t a5,
                   std::int32_t a6, std::int32_t a7, std::int32_t a8, std::int32_t a9);
char* sub_1405d58c0(void* cache, void* name, std::uint32_t flag);     // surface by file name
void sub_1405d5eb0(void* surface);
void sub_1405e09b0(void* surface, float x, float y, std::int32_t a4, std::int32_t a5, const void* scale2,
                   std::uint32_t color, std::int32_t a8, std::uint64_t* a9, std::int32_t a10,
                   std::int32_t a11, std::uint64_t a12, void* a13);
void sub_1405e01a0(void* surface, float x, float y, std::int32_t a4, std::int32_t a5, const void* scale2,
                   std::int32_t a7, std::int32_t a8, std::int32_t a9, std::uint64_t* a10,
                   std::int32_t a11, std::int32_t a12, std::uint64_t a13, void* a14);
void sub_1405ee060(void* obj, float a2, std::uint32_t a3, std::uint32_t a4);
void* sub_14030d300();                                                // singleton
void* sub_14030a6a0(void* out_str);                                   // returns std::string
void* sub_1407926c0(void* ret, void* a2, void* cfg);
void sub_14000dda0(void* cfg);                                        // out-of-line ~cfg (landing pad)
void sub_1405cd950(void* obj);
void sub_140607340(void* obj);
void sub_1402ce160(void* out_vec2, void* menu);
void sub_1402ce080(void* out_vec2, void* menu, std::uint32_t i);
void sub_1402cdf80(void* out_vec2, void* menu, std::uint32_t idx);
void sub_1402d5b40(void* menu, std::uint32_t i);
void sub_1402d2540(void* menu, std::uint32_t id, void* pos);
void sub_1402d56e0(void* menu, std::uint32_t id, std::uint32_t flag);
std::uint32_t sub_1405c4590(std::uint32_t color, std::uint32_t mod, float alpha);
std::int32_t sub_14083d080(void* item);
void sub_140788a50(void* vec, const void* elem);                      // vector<Elem>::_M_realloc_append
char* sub_1402c4840(void* items, std::uint32_t id, std::uint32_t flag);
}

namespace gt::ui {
namespace {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using i32 = std::int32_t;
using u64 = std::uint64_t;
using i64 = std::int64_t;

constexpr u64 kSlot280Magic = 0xaf8af8af8af8af8bull;  // 1/35 mod 2^64 (stride 0x118 >> 3)

// Inlined ~std::string.
inline void DisposeInline(CxxString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->capacity + 1);
}

// Local SSO std::string built by inline stores (len < 16), inline dispose.
struct SsoStr {
    CxxString s;
    SsoStr(const char* lit, u64 n) {
        s.ptr = s.buf;
        for (u64 i = 0; i < n; ++i) s.buf[i] = lit[i];
        s.buf[n] = 0;
        s.length = n;
    }
    ~SsoStr() { DisposeInline(&s); }
    SsoStr(const SsoStr&) = delete;
    SsoStr& operator=(const SsoStr&) = delete;
};

// std::string(const char*) through the original constructor; Call=true
// disposes through the out-of-line _M_dispose (as d6f70 does), otherwise inline.
template <bool Call>
struct CtorStr {
    CxxString s;
    explicit CtorStr(const char* lit) {
        char alloc;
        sub_140075c40(&s, lit, &alloc);
    }
    ~CtorStr() {
        if (Call) sub_140acf650(&s);
        else DisposeInline(&s);
    }
    CtorStr(const CtorStr&) = delete;
    CtorStr& operator=(const CtorStr&) = delete;
};

// Variant::GetFloat (+0x00 type, +0x10 value, +0x40 signal).
inline float VariantGetFloat(char* v) {
    if (GB_FIELD(i32, v, 0) == 0) {
        void* sig = GB_FIELD(void*, v, 0x40);
        GB_FIELD(i32, v, 0) = 1;
        GB_FIELD(float, v, 0x10) = 0.0f;
        if (sig == nullptr) return 0.0f;
        sub_140088ca0(GB_FIELD(void*, sig, 8), v);
    }
    return GB_FIELD(float, v, 0x10);
}

// Clamped float->int32 conversion as emitted by the original (not NaN).
inline u32 SatCvt(float f) {
    if (f >= 2147483648.0f) return 0x7fffffffu;
    if (-2147483648.0f >= f) return 0x80000000u;
    return static_cast<u32>(static_cast<i32>(f));
}

}  // namespace

// --- std::function managers (_M_manager: 0 type_info, 1 ptr, 2 clone, 3 destroy)

// 0x1402d6ce0: PetQuickTouch(unsigned)::{lambda(std::string const&,bool,bool,bool,bool)#1}
bool FnMgr_PetQuickTouchLambda(void** dest, void* src, int op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c1bba0);
        return false;
    }
    if (op == 1) *dest = src;
    return false;
}

// 0x1402d6d10: UpdateHandle()::{lambda(std::string const&)#1}::operator()::{lambda(std::string const&)#1}
bool FnMgr_UpdateHandleInnerLambda(void** dest, void* src, int op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c1bb90);
        return false;
    }
    if (op == 1) *dest = src;
    return false;
}

// 0x1402d6d40: UpdateHandle()::{lambda(std::string const&)#1}
bool FnMgr_UpdateHandleLambda1(void** dest, void* src, int op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c1bb80);
        return false;
    }
    if (op == 1) *dest = src;
    return false;
}

// 0x1402d6d70: empty functor, type_info read through .refptr 0x140d07570.
bool FnMgr_d6d70(void** dest, void* src, int op) {
    if (op == 0) {
        *dest = GB_G(void*, 0x140d07570);
        return false;
    }
    if (op == 1) *dest = src;
    return false;
}

// 0x1402d6da0: UpdateHandle()::{lambda()#1} (one captured pointer, stored locally).
bool FnMgr_UpdateHandleVoidLambda1(void** dest, void** src, int op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c1bb70);
        return false;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return false;
}

// 0x1402d6de0: invoker returning (float)*g_int (global through .refptr 0x140d099b0).
float FnInv_d6de0() {
    return static_cast<float>(*GB_G(i32*, 0x140d099b0));
}

// 0x1402d6df0: UpdateHandle()::{lambda()#2}
bool FnMgr_UpdateHandleVoidLambda2(void** dest, void* src, int op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c1bb60);
        return false;
    }
    if (op == 1) *dest = src;
    return false;
}

// 0x1402d6e20: invoker returning menu->float_2e4.
float FnInv_d6e20(void** functor) {
    return GB_FIELD(float, *functor, 0x2e4);
}

// 0x1402d6e30: UpdateHandle()::{lambda()#3}
bool FnMgr_UpdateHandleVoidLambda3(void** dest, void** src, int op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c1bb50);
        return false;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return false;
}

// 0x1402d6e70: one captured pointer, type_info read through .refptr 0x140d07560.
bool FnMgr_d6e70(void** dest, void** src, int op) {
    if (op == 0) {
        *dest = GB_G(void*, 0x140d07560);
        return false;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return false;
}

// 0x1402d6eb0: boost::function invoker of
// bind(&NativeInventoryMenu::f, menu, _1, unsigned) (heap functor):
// {pmf ptr +0, pmf adj +8, menu +0x10, unsigned +0x18}.
void BfInv_BindMf2(void** buf, void* vlist) {
    u64* b = static_cast<u64*>(*buf);
    u64 fn = b[0];
    char* self = reinterpret_cast<char*>(b[1] + b[2]);
    u32 arg = static_cast<u32>(b[3]);
    if (fn & 1) fn = *reinterpret_cast<u64*>(*reinterpret_cast<char**>(self) + fn - 1);
    reinterpret_cast<void (*)(void*, void*, u32)>(fn)(self, vlist, arg);
}

// 0x1402d6ee0: boost::function invoker of bind(&NativeInventoryMenu::f, menu, _1)
// (local functor {pmf ptr, pmf adj, menu}); rdx is forwarded unchanged.
void BfInv_BindMf1(u64* buf, void* vlist) {
    u64 fn = buf[0];
    char* self = reinterpret_cast<char*>(buf[1] + buf[2]);
    if (fn & 1) fn = *reinterpret_cast<u64*>(*reinterpret_cast<char**>(self) + fn - 1);
    reinterpret_cast<void (*)(void*, void*)>(fn)(self, vlist);
}

// 0x1402d6f00: counts message 40.
void FnInv_d6f00(void** functor, int code) {
    if (code == 40) ++GB_FIELD(i32, *functor, 0x494);
}

// 0x1402d6f20: empty (1-byte ret; not hookable, kept for reference).
void FnInv_d6f20() {}

// 0x1402d6f30: index < menu->items(+0x2b8)->size() (280-byte elements).
u32 FnInv_d6f30(void** functor, const i32* pidx) {
    i32 i = *pidx;
    u32 r = 0;
    if (i >= 0) {
        char* vec = GB_FIELD(char*, *functor, 0x2b8);
        i64 diff = GB_FIELD(char*, vec, 0x10) - GB_FIELD(char*, vec, 0x8);
        u64 n = static_cast<u64>(diff >> 3) * kSlot280Magic;
        r = static_cast<u64>(static_cast<u32>(i)) < n;
    }
    return r;
}

// --- touch handler ------------------------------------------------------

namespace {

// Builds "pos2d"/"OnInput" through the original std::string constructor and
// forwards the VariantList (d6f70 variant: out-of-line dispose).
void SendOnInputCtor(void* target, void* vlist) {
    CtorStr<true> arg(GB_GP(const char, 0x140c1af40));   // "pos2d"
    CtorStr<true> name(GB_GP(const char, 0x140c1af46));  // "OnInput"
    sub_1405ec030(target, &name.s, vlist, &arg.s);
}

// Row/column index of a point in the grid (d6f70: release and drag paths).
// row/col are the already divided cell coordinates.
inline u32 GridIndex(const char* M, float row, float col) {
    u32 idx = 0;
    if (!__builtin_isnan(row)) idx = SatCvt(row) * static_cast<u32>(GB_FIELD(const i32, M, 0x314));
    if (!__builtin_isnan(col)) idx += SatCvt(col);
    return idx;
}

}  // namespace

// 0x1402d6f70: NativeInventoryMenu touch input (OnInput VariantList:
// [0] float message, [1] Vector2 position, [2] uint32 finger).
void NativeInventoryMenu_OnTouch(char* M, char* v) {
    if (GB_FIELD(void*, M, 0x260) == nullptr) return;

    float fmsg = VariantGetFloat(v);
    i32 msg = static_cast<i32>(fmsg);

    // Variant[1].GetVector2()
    char* v1 = v + 0x48;
    if (GB_FIELD(i32, v1, 0) == 0) {
        void* sig = GB_FIELD(void*, v1, 0x40);
        GB_FIELD(i32, v1, 0) = 3;
        GB_FIELD(u64, v1, 0x10) = 0;
        if (sig != nullptr) sub_140088ca0(GB_FIELD(void*, sig, 8), v1);
    }
    Vec2f pos = GB_FIELD(Vec2f, v1, 0x10);
    if (msg == 46) return;
    const float x = pos.x;
    const float y = pos.y;

    u64 finger = 0;
    char* touch;  // app touch state (40-byte entries): +0 byte, +1 byte, +0x18 owner

    if ((static_cast<u32>(msg) & 0xfffffffdu) <= 1) {
        // Variant[2].GetUINT32()
        char* v2 = v + 0x90;
        u32 f = 0;
        bool check = true;
        if (GB_FIELD(i32, v2, 0) == 0) {
            void* sig = GB_FIELD(void*, v2, 0x40);
            GB_FIELD(i32, v2, 0) = 5;
            GB_FIELD(u32, v2, 0x10) = 0;
            if (sig == nullptr) check = false;
            else sub_140088ca0(GB_FIELD(void*, sig, 8), v2);
        }
        if (check) {
            f = GB_FIELD(u32, v2, 0x10);
            if (f > 11) return;
        }
        finger = f;
        char* slot = M + 24 * finger;

        if (GB_FIELD(u8, M, 0x328) != 0) {
            if (msg != 1) return;
            if (GB_FIELD(u8, slot, 0x348) == 0) return;
            char* app = static_cast<char*>(sub_140008d50());
            touch = GB_FIELD(char*, app, 0x9b8) + 40 * finger;
        } else {
            char* app = static_cast<char*>(sub_140008d50());
            touch = GB_FIELD(char*, app, 0x9b8) + 40 * finger;
            if (msg == 0) {
                // touch down
                GB_FIELD(i32, slot, 0x34c) = -1;
                GB_FIELD(void*, slot, 0x358) = nullptr;
                GB_FIELD(u8, slot, 0x348) = 1;
                GB_FIELD(Vec2f, slot, 0x350) = pos;

                Vec2f sz;
                sub_1405fa930(&sz, GB_FIELD(void*, M, 0x288));
                float hw = 0.5f * sz.x;
                Vec2f c;
                sub_1402ce160(&c, M);
                float l = c.x - hw;
                if (x >= l - 5.0f && (l + sz.x) + 5.0f >= x) {
                    float top = c.y - sz.y * 0.5f;
                    if (y >= top - 10.0f && top + sz.y >= y) {
                        SendOnInputCtor(GB_FIELD(void*, M, 0x260), v);
                        return;
                    }
                }

                for (u32 i = 0; i != 4; ++i) {
                    float h2 = GB_FIELD(float, M, 0x2d8) * 0.5f;
                    Vec2f ic;
                    sub_1402ce080(&ic, M, i);
                    float lx = ic.x - h2;
                    if (!(x >= lx)) continue;
                    float s3 = GB_FIELD(float, M, 0x2d8);
                    if (!(lx + s3 >= x)) continue;
                    float ty = ic.y - h2;
                    if (!(y >= ty)) continue;
                    if (!(ty + s3 >= y)) continue;
                    if (GB_FIELD(u8, touch, 0) != 0) return;
                    if (GB_FIELD(u8, touch, 1) != 0) return;
                    void* e = GB_FIELD(void*, M, 0x298 + 8 * static_cast<u64>(i));
                    GB_FIELD(void*, M, 0x358 + 24 * finger) = e;
                    GB_FIELD(void*, touch, 0x18) = e;
                    GB_FIELD(u8, touch, 0) = 1;
                    sub_1402d5b40(M, i);
                    return;
                }

                float gx = GB_FIELD(float, M, 0x2ec);
                if (x >= gx && gx + GB_FIELD(float, M, 0x2f8) >= x) {
                    float oy = 0.0f;
                    if (GB_FIELD(void*, M, 0x270) != nullptr) {
                        Vec2f o;
                        sub_1405faaa0(&o, GB_FIELD(void*, M, 0x270));
                        oy = o.y;
                    }
                    float h = GB_FIELD(float, M, 0x2e4);
                    if (y >= (oy + h) + 8.0f) {
                        float oy2 = 0.0f;
                        float h2 = h;
                        if (GB_FIELD(void*, M, 0x270) != nullptr) {
                            Vec2f o;
                            sub_1405faaa0(&o, GB_FIELD(void*, M, 0x270));
                            h2 = GB_FIELD(float, M, 0x2e4);
                            oy2 = o.y;
                        }
                        float top = (oy2 + h2) + 8.0f;
                        Vec2f gs;
                        sub_1405fa930(&gs, GB_FIELD(void*, M, 0x278));
                        if (top + gs.y >= y) {
                            char* ids = GB_FIELD(char*, M, 0x2c0);
                            u64 r8 = GB_FIELD(u32, ids, 4);
                            u64 cnt = static_cast<u64>(
                                (GB_FIELD(char*, ids, 0x10) - GB_FIELD(char*, ids, 0x8)) >> 2);
                            u64 lim = (r8 >= cnt) ? r8 : cnt;
                            float a = y;
                            if (GB_FIELD(void*, M, 0x270) != nullptr) {
                                Vec2f o;
                                sub_1405faaa0(&o, GB_FIELD(void*, M, 0x270));
                                a = y - o.y;
                            }
                            a = a - GB_FIELD(float, M, 0x2e4);
                            a = a - 8.0f;
                            Vec2f o70;
                            sub_1405faaa0(&o70, GB_FIELD(void*, M, 0x280));
                            float r0 = a - o70.y;
                            float c0 = x - GB_FIELD(float, M, 0x2ec);
                            Vec2f o90;
                            sub_1405faaa0(&o90, GB_FIELD(void*, M, 0x280));
                            float sp = GB_FIELD(float, M, 0x2d4);
                            float cell = GB_FIELD(float, M, 0x2d8);
                            float c1 = c0 - o90.x;
                            cell = cell + sp;
                            float half = sp * 0.5f;
                            r0 = r0 - half;
                            c1 = c1 - half;
                            r0 = r0 / cell;
                            c1 = c1 / cell;
                            u32 idx = GridIndex(M, r0, c1);
                            u32 val;
                            if (static_cast<u64>(idx) < lim)
                                val = (static_cast<i32>(idx) < 0) ? 0xfffffffeu : 0u;
                            else
                                val = 0xfffffffeu;
                            GB_FIELD(u32, slot, 0x34c) = val;
                        }
                    }
                }
            } else if (msg == 2) {
                if (GB_FIELD(u8, slot, 0x348) == 0) return;
            }
        }
    } else {
        if (GB_FIELD(u8, M, 0x328) != 0) return;
        char* app = static_cast<char*>(sub_140008d50());
        touch = GB_FIELD(char*, app, 0x9b8);
    }

    SendOnInputCtor(GB_FIELD(void*, M, 0x260), v);
    if (msg != 1) return;

    // touch up: swipe-free release on a grid cell selects/moves the item
    char* slot = M + 24 * finger;
    {
        char* ids = GB_FIELD(char*, M, 0x2c0);
        u64 cnt = static_cast<u64>((GB_FIELD(char*, ids, 0x10) - GB_FIELD(char*, ids, 0x8)) >> 2);
        float a = y;
        if (GB_FIELD(void*, M, 0x270) != nullptr) {
            Vec2f o;
            sub_1405faaa0(&o, GB_FIELD(void*, M, 0x270));
            a = y - o.y;
        }
        a = a - GB_FIELD(float, M, 0x2e4);
        a = a - 8.0f;
        Vec2f o70;
        sub_1405faaa0(&o70, GB_FIELD(void*, M, 0x280));
        float r0 = a - o70.y;
        float c0 = x - GB_FIELD(float, M, 0x2ec);
        Vec2f o90;
        sub_1405faaa0(&o90, GB_FIELD(void*, M, 0x280));
        float sp = GB_FIELD(float, M, 0x2d4);
        float cell = GB_FIELD(float, M, 0x2d8);
        float c1 = c0 - o90.x;
        cell = cell + sp;
        float half = sp * 0.5f;
        r0 = r0 - half;
        c1 = c1 - half;
        r0 = r0 / cell;
        c1 = c1 / cell;
        u32 idx = GridIndex(M, r0, c1);
        u64 r11 = idx;

        if (r11 < cnt && GB_FIELD(u8, slot, 0x348) != 0 && GB_FIELD(i32, slot, 0x34c) != -1 &&
            static_cast<i32>(idx) >= 0) {
            float dist = sub_140616260(x - GB_FIELD(float, slot, 0x350), y - GB_FIELD(float, slot, 0x354));
            bool hit;
            {
                void* scrollParent = GB_FIELD(void*, M, 0x278);
                CtorStr<true> sname(GB_GP(const char, 0x140c1af4e));  // "Scroll"
                char* comp = static_cast<char*>(sub_1405e98f0(scrollParent, &sname.s));
                CtorStr<true> vname(GB_GP(const char, 0x140c1af55));  // "swipeDetectDistance"
                char* var = sub_1405cfad0(comp + 0x40, &vname.s);
                float swipe = VariantGetFloat(var);
                hit = swipe > dist &&
                      (GB_FIELD(u8, touch, 0) == 0 ||
                       GB_FIELD(void*, touch, 0x18) == GB_FIELD(void*, M, 0x280));
            }
            if (hit) {
                float s = GB_FIELD(float, M, 0x2d8);
                Vec2f c;
                sub_1402cdf80(&c, M, idx);
                s = s * 0.5f;
                Vec2f p;
                p.x = c.x;
                p.y = c.y - s;
                u16 id = GB_FIELD(u16, GB_FIELD(char*, GB_FIELD(char*, M, 0x2c0), 8), r11 * 4);
                sub_1402d2540(M, id, &p);
                u16 id2 = GB_FIELD(u16, GB_FIELD(char*, GB_FIELD(char*, M, 0x2c0), 8), r11 * 4);
                sub_1402d56e0(M, id2, 1);
            }
        }
    }

    void* owner = GB_FIELD(void*, M, 0x358 + 24 * finger);
    if (owner != nullptr && GB_FIELD(u8, touch, 0) != 0 && GB_FIELD(void*, touch, 0x18) == owner) {
        GB_FIELD(void*, touch, 0x18) = nullptr;
        GB_FIELD(u8, touch, 0) = 0;
    }
    GB_FIELD(u8, slot, 0x348) = 0;
    GB_FIELD(i32, slot, 0x34c) = -1;
    GB_FIELD(u64, slot, 0x350) = 0;
    GB_FIELD(void*, M, 0x358 + 24 * finger) = nullptr;
}

// --- atexit destructors --------------------------------------------------

// 0x1402d7c80: ~vector<280-byte entry> of the global behind .refptr 0x140d09400;
// each entry owns a std::map<?, std::string> (root at +0xf8, 0x48-byte nodes).
void GlobalEntries_Destroy() {
    char* g = GB_G(char*, 0x140d09400);
    char* end = GB_FIELD(char*, g, 0x10);
    char* it = GB_FIELD(char*, g, 0x8);
    if (end != it) {
        do {
            char* n = GB_FIELD(char*, it, 0xf8);
            while (n != nullptr) {
                char* cur = n;
                sub_1400b61f0(GB_FIELD(void*, n, 0x18));
                char* s = GB_FIELD(char*, cur, 0x28);
                n = GB_FIELD(char*, n, 0x10);
                if (s != cur + 0x38) sub_140af1ff0(s, GB_FIELD(u64, cur, 0x38) + 1);
                sub_140af1ff0(cur, 0x48);
            }
            it += 0x118;
        } while (end != it);
        it = GB_FIELD(char*, g, 0x8);
    }
    if (it != nullptr) sub_140af1ff0(it, static_cast<u64>(GB_FIELD(char*, g, 0x18) - it));
}

// 0x1402d7d30: ~vector storage of the global behind .refptr 0x140d09410.
void GlobalVector_Destroy() {
    char* g = GB_G(char*, 0x140d09410);
    char* p = GB_FIELD(char*, g, 0x8);
    if (p != nullptr) sub_140af1ff0(p, static_cast<u64>(GB_FIELD(char*, g, 0x18) - p));
}

// 0x1402d7d60: invoker: y offset of menu->entity_288.
float FnInv_d7d60(void** functor) {
    u64 zero = 0;
    Vec2f out;
    sub_1405faf30(&out, GB_FIELD(void*, *functor, 0x288), &zero);
    return out.y;
}

// --- 0x1402d7da0: OnInput forwarder that tracks a press state at +0x15a ---

namespace {
void SendOnInputInline(void* target, void* vlist) {
    SsoStr arg("pos2d", 5);
    SsoStr name("OnInput", 7);
    sub_1405ec030(target, &name.s, vlist, &arg.s);
}
}  // namespace

void Forward_OnInput(char* self, char* v) {
    i32 msg;
    char* app;
    if (GB_FIELD(i32, v, 0) == 0) {
        void* sig = GB_FIELD(void*, v, 0x40);
        GB_FIELD(i32, v, 0) = 1;
        GB_FIELD(float, v, 0x10) = 0.0f;
        if (sig == nullptr) {
            app = static_cast<char*>(sub_140008d50());
            if (GB_FIELD(void*, self, 0xa0) == nullptr) return;
            msg = 0;
            goto send;
        }
        sub_140088ca0(GB_FIELD(void*, sig, 8), v);
    }
    msg = static_cast<i32>(GB_FIELD(float, v, 0x10));
    app = static_cast<char*>(sub_140008d50());
    if (GB_FIELD(void*, self, 0xa0) == nullptr) {
        if (msg == 0) return;
        goto tail;
    }
send : {
    u8 before = *GB_FIELD(u8*, app, 0x9b8);
    SendOnInputInline(GB_FIELD(void*, self, 0xa0), v);
    if (msg == 0) {
        if (GB_FIELD(void*, self, 0xa0) != nullptr && before == 0) {
            char* app2 = static_cast<char*>(sub_140008d50());
            if (*GB_FIELD(u8*, app2, 0x9b8) != 0) GB_FIELD(u8, self, 0x15a) = 1;
        }
        return;
    }
}
tail:
    if (msg == 1) GB_FIELD(u8, self, 0x15a) = 0;
}

// 0x1402d7f40: large screen (either dimension > 1023) and value <= 273.
u32 IsLargeScreenCheck() {
    if (*GB_G(i32*, 0x140d099a0) > 1023) return sub_1405c3b10() <= 273;
    if (*GB_G(i32*, 0x140d099b0) <= 1023) return 0;
    return sub_1405c3b10() <= 273;
}

// 0x1402d7f80
u32 FnInv_d7f80(void** functor, void* a2) {
    return static_cast<u8>(sub_1407e3840(*functor, a2));
}

// 0x1402d7fa0: std::array<uint16_t,4>::at on menu->obj_2c0 + 0x32.
u32 FnInv_d7fa0(void** functor, const u32* pidx) {
    char* obj = GB_FIELD(char*, *functor, 0x2c0);
    u64 i = *pidx;
    if (i > 3) sub_140b99ad0(GB_GP(const char, 0x140c1af70), i, static_cast<u64>(4));
    return GB_FIELD(u16, obj, 0x32 + 2 * i);
}

// 0x1402d7fe0: category of items.at(i).type (+4 of the 280-byte entry).
u32 FnInv_d7fe0(void** functor, const u32* pidx) {
    u64 i = *pidx;
    char* vec = GB_FIELD(char*, *functor, 0x2b8);
    char* b = GB_FIELD(char*, vec, 0x8);
    u64 n = static_cast<u64>((GB_FIELD(char*, vec, 0x10) - b) >> 3) * kSlot280Magic;
    if (i >= n) sub_140b99ad0(GB_GP(const char, 0x140c1afa8), i, n);
    i32 t = GB_FIELD(i32, b, i * 0x118 + 4);
    if (t > 21) {
        if (t > 36) {
            if (t == 37 || t == 64) return 7;
            return 8u * (t == 107);
        }
        return static_cast<u32>((static_cast<u32>(t - 22) <= 1u) | (t == 28));
    }
    if (t > 17) {
        if (t == 18) return 1;
        if (t == 19) return 3;
        return 8u * (t == 20);
    }
    if (t == 0) return 0;
    if (t == 3) return 6;
    return 5u * (t == 8);
}

// 0x1402d80e0: invoker (by-reference args) forwarding to an optional
// std::function at menu+0x238 and then to items->Draw (0x1402c74d0).
void FnInv_d80e0(char** fb, const u32* a2, const float* a3, const float* a4, const float* a5,
                 const i32* a6, const i32* a7, const i32* a8, const i32* a9) {
    u32 index = *a2;
    Vec2f p;
    p.x = *a3;
    p.y = *a4;
    i32 v9 = *a9;
    i32 v8 = *a8;
    i32 v7 = *a7;
    i32 v6 = *a6;
    float v5 = *a5;
    char* obj = *fb;
    if (GB_FIELD(void*, obj, 0x248) != nullptr) {
        i32 t6c = GB_FIELD(i32, fb, 8);
        u32 t70 = index;
        i32 t74 = v8;
        i32 t78 = v7;
        using Inv5 = void (*)(void*, void*, void*, void*, void*);
        GB_FIELD(Inv5, obj, 0x250)(obj + 0x238, &t6c, &t70, &t74, &t78);
        obj = *fb;
    }
    Vec2f pos = p;
    sub_1402c74d0(GB_FIELD(void*, obj, 0x2b8), index, &pos, v5, v6, v7, v9, GB_FIELD(i32, obj, 0x31c), v8);
}

// 0x1402d81e0: loads game/inv_select.rttex into *slot and sets its frame grid.
u64 LoadInvSelectSurface(void*** fb) {
    char* app = static_cast<char*>(sub_140008d50());
    struct Guard {
        CxxString s;
        ~Guard() { DisposeInline(&s); }
    } g;
    g.s.ptr = g.s.buf;
    u64 len = 21;
    char* p = sub_140ad2550(&g.s, &len, 0);
    g.s.ptr = p;
    g.s.capacity = len;
    static constexpr char kName[] = "game/inv_select.rttex";
    for (u64 i = 0; i < 21; ++i) p[i] = kName[i];
    g.s.ptr[len] = 0;
    void** dst = *fb;
    g.s.length = len;
    void* surf = sub_1405d58c0(app + 0x810, &g.s, 1);
    *dst = surf;
    DisposeInline(&g.s);
    g.s.ptr = g.s.buf;  // already disposed

    char** slot = reinterpret_cast<char**>(*fb);
    char* s = *slot;
    if (s != nullptr && (GB_FIELD(i32, s, 0x18) != 2000000000 || GB_FIELD(void*, s, 0x50) != nullptr)) {
        sub_1405d5eb0(s);
        using TexParamFn = void (*)(u32, u32, i32);
        TexParamFn glTexParameteri = GB_G(TexParamFn, 0x140df4ee0);  // opengl32 IAT
        glTexParameteri(0xde1, 0x2800, 0x2600);
        glTexParameteri(0xde1, 0x2801, 0x2600);
        char** slot2 = reinterpret_cast<char**>(*fb);
        GB_FIELD(u8, s, 0x70) = 0;
        char* t = *slot2;
        i32 q = GB_FIELD(i32, t, 0x24) / 44;
        GB_FIELD(i32, t, 0x74) = q;
        GB_FIELD(i32, t, 0x78) = q;
        GB_FIELD(u64, t, 0x7c) = 0x4230000042300000ull;
    } else {
        *slot = nullptr;
    }
    return 0x4230000042300000ull;
}

// 0x1402d8350: draw *surface at (x, y) with uniform scale.
void FnInv_d8350(void*** fb, const float* a2, const float* a3, const float* a4) {
    void* surf = **fb;
    if (surf == nullptr) return;
    float s = *a4;
    alignas(16) u64 zero16[2] = {0, 0};
    u64 q70 = 0;
    float sv[2] = {s, s};
    sub_1405e09b0(surf, *a2, *a3, 0, 0, sv, 0xffffffffu, 0, &q70, 0, 0, 0, zero16);
}

// 0x1402d8400: tail call into the entity at menu+0x298[index].
void FnInv_d8400(char* fb, const float* a2, const u32* a3, const u32* a4) {
    char* obj = *reinterpret_cast<char**>(fb);
    u32 idx = GB_FIELD(u32, fb, 8);
    sub_1405ee060(GB_FIELD(void*, obj, 0x298 + 8 * static_cast<u64>(idx)), *a2, *a3, *a4);
}

// 0x1402d8420: PetQuickTouch lambda: forwards (string, bool x4) to the
// singleton's virtual slot 4 unless it is the empty base implementation.
void PetQuickTouchLambda_Invoke(void* fb, const CxxString* str, const u8* a3, const u8* a4, const u8* a5,
                                const u8* a6) {
    (void)fb;
    u8 b4 = *a4;
    u8 b3 = *a3;
    u32 b6 = *a6;
    u32 b5 = *a5;
    void* single = sub_14030d300();
    using Fn = void (*)(void*, CxxString*, u32, u32, u32, u32);
    Fn fn = GB_VCALL(void(void*, CxxString*, u32, u32, u32, u32), single, 0x20);
    struct Guard {
        CxxString s;
        ~Guard() { DisposeInline(&s); }
    } c;
    c.s.ptr = c.s.buf;
    u64 n = str->length;
    const char* src = str->ptr;
    char* d = c.s.buf;
    if (n > 15) {
        d = sub_140ad2550(&c.s, &n, 0);
        c.s.ptr = d;
        c.s.capacity = n;
    }
    if (n == 0) {
        d[0] = src[0];
    } else if (n + 1 != 0) {
        memcpy(d, src, n + 1);
    }
    c.s.length = n;
    if (fn != GB_FNP(void(void*, CxxString*, u32, u32, u32, u32), 0x1405c0240))
        fn(single, &c.s, b3, b4, b5, b6);
}

// 0x1402d8560: UpdateHandle inner lambda: file exists (_stat == 0).
bool FileExistsLambda_Invoke(void* fb, char** path) {
    (void)fb;
    alignas(16) u8 st[48] = {};
    return _stat64i32(*path, st) == 0;
}

// --- 0x1402d85a0: UpdateHandle()::{lambda(std::string const&)#1} body -----

namespace {
// Local configuration object passed to 0x1407926c0.
struct HandleCfg {
    u64 head;              // +0x00 (u32 2, u8 1 at +4, flags at +5/+6)
    CxxString a;           // +0x08
    CxxString b;           // +0x28
    u8 fn_data[16];        // +0x48 std::function _Any_data
    void* manager;         // +0x58
    void* invoker;         // +0x60
};
static_assert(offsetof(HandleCfg, a) == 0x08);
static_assert(offsetof(HandleCfg, b) == 0x28);
static_assert(offsetof(HandleCfg, fn_data) == 0x48);
static_assert(offsetof(HandleCfg, manager) == 0x58);
static_assert(offsetof(HandleCfg, invoker) == 0x60);

struct CfgGuard {
    HandleCfg* c;
    bool armed = true;
    ~CfgGuard() {
        if (armed) sub_14000dda0(c);
    }
};

using Manager = void (*)(void*, void*, int);
}  // namespace

void* UpdateHandleLambda_Invoke(void* ret, void* fb, void* a3) {
    (void)fb;
    HandleCfg cfg;
    cfg.head = 0x100000002ull;
    cfg.a.ptr = cfg.a.buf;
    cfg.a.buf[0] = 0;
    cfg.a.length = 0;
    cfg.b.ptr = cfg.b.buf;
    cfg.b.buf[0] = 0;
    cfg.b.length = 0;
    cfg.manager = nullptr;
    cfg.invoker = nullptr;
    for (int i = 0; i < 16; ++i) cfg.fn_data[i] = 0;
    CfgGuard guard{&cfg};

    CxxString tmp;
    sub_14030a6a0(&tmp);
    // cfg.a = std::move(tmp)
    CxxString& A = cfg.a;
    if (tmp.ptr == tmp.buf) {
        u64 n = tmp.length;
        if (n != 0) {
            if (n == 1) A.ptr[0] = tmp.buf[0];
            else __builtin_memcpy(A.ptr, tmp.buf, n);
        }
        A.ptr[n] = 0;
        A.length = n;
    } else {
        char* old = (A.ptr == A.buf) ? nullptr : A.ptr;
        u64 oldcap = A.capacity;
        A.ptr = tmp.ptr;
        A.length = tmp.length;
        A.capacity = tmp.capacity;
        if (old != nullptr) {
            tmp.ptr = old;
            tmp.capacity = oldcap;
        } else {
            tmp.ptr = tmp.buf;
        }
    }
    tmp.ptr[0] = 0;
    DisposeInline(&tmp);

    char* app = static_cast<char*>(sub_140008d50());
    sub_140ad2440(&cfg.b, app + 0x10ec0);
    char* app2 = static_cast<char*>(sub_140008d50());
    reinterpret_cast<u8*>(&cfg.head)[6] = GB_FIELD(u8, app2, 0xe570);
    char* single = static_cast<char*>(sub_14030d300());
    u8 flag = GB_FIELD(u8, single, 0x90);

    // cfg.fn = lambda  (std::function(F).swap(*this), then destroy the temporary)
    struct {
        u8 data[16];
        void* manager;
        void* invoker;
    } old;
    for (int i = 0; i < 16; ++i) old.data[i] = cfg.fn_data[i];
    for (int i = 0; i < 16; ++i) cfg.fn_data[i] = 0;
    old.manager = cfg.manager;
    old.invoker = cfg.invoker;
    reinterpret_cast<u8*>(&cfg.head)[5] = flag;
    cfg.manager = GB_G(void*, 0x140c1bcd0);  // &FnMgr_UpdateHandleInnerLambda (0x1402d6d10)
    cfg.invoker = GB_GP(void, 0x1402d8560);
    if (old.manager != nullptr) reinterpret_cast<Manager>(old.manager)(&old, &old, 3);

    sub_1407926c0(ret, a3, &cfg);

    guard.armed = false;
    if (cfg.manager != nullptr) reinterpret_cast<Manager>(cfg.manager)(cfg.fn_data, cfg.fn_data, 3);
    DisposeInline(&cfg.b);
    DisposeInline(&cfg.a);
    return ret;
}

// 0x1402d89e0: replaces the surface at +0xc8 and resizes size2d.
void SetSurface_Invoke(char** fb, char** a2) {
    char* obj = *fb;
    char* nv = *a2;
    if (GB_FIELD(u8, obj, 0xf8) != 0) {
        char* old = GB_FIELD(char*, obj, 0xc8);
        GB_FIELD(u8, obj, 0xf8) = 0;
        if (old != nullptr) {
            auto del = GB_VCALL(void(void*), old, 8);
            if (del == GB_FNP(void(void*), 0x1405cda10)) {
                GB_FIELD(char*, old, 0) = GB_G(char*, 0x140d07e20) + 0x10;
                sub_1405cd950(old);
                sub_140af1ff0(old, 0x88);
            } else {
                del(old);
            }
        }
    }
    GB_FIELD(char*, obj, 0xc8) = nv;
    GB_FIELD(u8, obj, 0xf8) = 0;
    if (nv != nullptr && (GB_FIELD(i32, nv, 0x18) != 2000000000 || GB_FIELD(void*, nv, 0x50) != nullptr)) {
        SsoStr name("size2d", 6);
        char* var = sub_1405cfad0(GB_FIELD(char*, obj, 0x38) + 0x78, &name.s);
        Vec2f a = *GB_FIELD(Vec2f*, obj, 0xa8);
        Vec2f b = GB_FIELD(Vec2f, GB_FIELD(char*, obj, 0xc8), 0x7c);
        GB_FIELD(i32, var, 0) = 3;
        void* sig = GB_FIELD(void*, var, 0x40);
        Vec2f r;
        r.x = a.x * b.x;
        r.y = a.y * b.y;
        GB_FIELD(Vec2f, var, 0x10) = r;
        if (sig != nullptr) sub_140088ca0(GB_FIELD(void*, sig, 8), var);
    }
    sub_140607340(obj);
}

// --- boost::function managers (0 clone, 1 move, 2 destroy, 3 check type, 4 get type)

// 0x1402d8b50: bind_t<void, mf2<void,NativeInventoryMenu,VariantList*,unsigned>, ...> (heap, 32 bytes)
void BfMgr_BindMf2(void** in, void** out, int op) {
    const void* ti = GB_GP(const void, 0x140c1bb40);
    if (op != 4) {
        if (op == 0) {
            u64* src = static_cast<u64*>(*in);
            u64* p = static_cast<u64*>(sub_140af2030(32));
            p[0] = src[0];
            p[1] = src[1];
            *out = p;
            p[2] = src[2];
            p[3] = src[3];
            return;
        }
        if (op == 1) {
            *out = *in;
            *in = nullptr;
            return;
        }
        if (op == 2) {
            if (*out != nullptr) sub_140af1ff0(*out, 32);
            *out = nullptr;
            return;
        }
        if (op == 3) {
            if (sub_140a847f0(*out, ti)) {
                *out = *in;
                return;
            }
            *out = nullptr;
            return;
        }
    }
    *out = const_cast<void*>(ti);
    GB_FIELD(u16, out, 8) = 0;
}

namespace {
// Locally stored 8-byte functor.
inline void BfMgrLocal8(void** in, void** out, u32 op, const void* ti) {
    if (op != 4) {
        if (op <= 1) {
            *out = *in;
            return;
        }
        if (op == 2) return;
        if (op == 3) {
            *out = sub_140a847f0(*out, ti) ? static_cast<void*>(in) : nullptr;
            return;
        }
    }
    *out = const_cast<void*>(ti);
    GB_FIELD(u16, out, 8) = 0;
}
}  // namespace

// 0x1402d8c50: NativeInventoryMenu::Build()::{lambda(VariantList*)#1}
void BfMgr_BuildLambda1(void** in, void** out, u32 op) {
    BfMgrLocal8(in, out, op, GB_GP(const void, 0x140c1bb30));
}

// 0x1402d8cd0: bind_t<void, mf1<void,NativeInventoryMenu,VariantList*>, ...> (local, 24 bytes)
void BfMgr_BindMf1(u64* in, u64* out, u32 op) {
    const void* ti = GB_GP(const void, 0x140c1bb20);
    if (op != 4) {
        if (op <= 1) {
            out[0] = in[0];
            out[1] = in[1];
            out[2] = in[2];
            return;
        }
        if (op == 2) return;
        if (op == 3) {
            out[0] = sub_140a847f0(reinterpret_cast<void*>(out[0]), ti) ? reinterpret_cast<u64>(in) : 0;
            return;
        }
    }
    out[0] = reinterpret_cast<u64>(ti);
    GB_FIELD(u16, out, 8) = 0;
}

// 0x1402d8d60: NativeInventoryMenu::Build()::{lambda(VariantList*)#2}
void BfMgr_BuildLambda2(void** in, void** out, u32 op) {
    BfMgrLocal8(in, out, op, GB_GP(const void, 0x140c1bb10));
}

// 0x1402d8de0: NativeInventoryMenu::VerifyInput()::{lambda(unsigned)#1}
void BfMgr_VerifyInputLambda(void** in, void** out, u32 op) {
    BfMgrLocal8(in, out, op, GB_GP(const void, 0x140c1bb00));
}

// 0x1402d8e60: lambda(VariantList*): if the captured std::function<bool()>
// allows it, claim the touch slot of finger Variant[2] for menu+0x280.
void ClaimTouch_Invoke(char** fb, char* v) {
    char* obj = *fb;
    if (GB_FIELD(void*, obj, 0x20) == nullptr) sub_140b99cb0();
    using BoolInv = bool (*)(void*);
    bool ok = GB_FIELD(BoolInv, obj, 0x28)(obj + 0x10);
    if (!ok) return;
    char* app = static_cast<char*>(sub_140008d50());
    char* v2 = v + 0x90;
    char* e;
    bool zero = false;
    if (GB_FIELD(i32, v2, 0) == 0) {
        void* sig = GB_FIELD(void*, v2, 0x40);
        GB_FIELD(i32, v2, 0) = 5;
        GB_FIELD(i32, v2, 0x10) = 0;
        if (sig == nullptr) zero = true;
        else sub_140088ca0(GB_FIELD(void*, sig, 8), v2);
    }
    if (zero) {
        e = GB_FIELD(char*, app, 0x9b8) + 0;
    } else {
        i64 i = GB_FIELD(i32, v2, 0x10);
        if (static_cast<i32>(i) > 11) e = GB_FIELD(char*, app, 0x9b8) + 0x1b8;
        else e = GB_FIELD(char*, app, 0x9b8) + i * 40;
    }
    if (GB_FIELD(u8, e, 0) == 0) {
        void* owner = GB_FIELD(void*, *fb, 0x280);
        GB_FIELD(u8, e, 0) = 1;
        GB_FIELD(void*, e, 0x18) = owner;
    }
}

// --- 0x1402d8f50: selection overlay render callback -------------------------

namespace {
// 40-byte draw record stored in a std::vector (pushed through 0x140788a50).
struct DrawRec {
    i32 type;    // +0x00 (0x12 frame, -5 selection texture)
    i32 a4;      // +0x04
    i32 a8;      // +0x08
    float x;     // +0x0c
    float y;     // +0x10
    float scale; // +0x14
    u32 color;   // +0x18
    u8 b1c;      // +0x1c
    u8 pad1d[3];
    i32 i20;     // +0x20
    u8 b24;      // +0x24
    u8 pad25[3];
};
static_assert(offsetof(DrawRec, x) == 0x0c);
static_assert(offsetof(DrawRec, scale) == 0x14);
static_assert(offsetof(DrawRec, color) == 0x18);
static_assert(offsetof(DrawRec, i20) == 0x20);
static_assert(offsetof(DrawRec, b24) == 0x24);
static_assert(sizeof(DrawRec) == 0x28);

struct RecVec {
    DrawRec* b = nullptr;
    DrawRec* e = nullptr;
    DrawRec* c = nullptr;
    ~RecVec() {
        if (b != nullptr)
            sub_140af1ff0(b, static_cast<u64>(reinterpret_cast<char*>(c) - reinterpret_cast<char*>(b)));
    }
};
}  // namespace

void SelectionOverlay_OnRender(char* self, char* v) {
    char* M = GB_FIELD(char*, self, 0xa8);
    if (GB_FIELD(void*, M, 0xa0) == nullptr) return;
    if (GB_FIELD(u8, M, 0x158) == 0) {
        char* app = static_cast<char*>(sub_140008d50());
        char* node = GB_FIELD(char*, app, 0xed80);
        if (node == nullptr) return;
        char* hdr = app + 0xed78;
        i32 key = GB_FIELD(i32, app, 0xedb8);
        char* y = hdr;
        do {
            char* l = GB_FIELD(char*, node, 0x10);
            char* r = GB_FIELD(char*, node, 0x18);
            if (key <= GB_FIELD(i32, node, 0x20)) {
                y = node;
                node = l;
            } else {
                node = r;
            }
        } while (node != nullptr);
        if (y == hdr) return;
        if (key < GB_FIELD(i32, y, 0x20)) return;
    } else if (GB_FIELD(u8, M, 0x159) == 0) {
        return;
    }

    char* ent = GB_FIELD(char*, self, 0x38);
    if (GB_FIELD(i32, v, 0) == 0) {
        void* sig = GB_FIELD(void*, v, 0x40);
        GB_FIELD(i32, v, 0) = 3;
        GB_FIELD(u64, v, 0x10) = 0;
        if (sig != nullptr) sub_140088ca0(GB_FIELD(void*, sig, 8), v);
    }
    Vec2f epos;
    sub_1405faaa0(&epos, ent);
    float vy = GB_FIELD(float, v, 0x14);
    float vx = GB_FIELD(float, v, 0x10);
    char* db = ent + 0x78;
    float alpha;
    u32 colorMod;
    {
        CtorStr<false> sa(GB_GP(const char, 0x140c1aff2));  // "alpha"
        char* va = sub_1405cfad0(db, &sa.s);
        alpha = VariantGetFloat(va);
        CtorStr<false> sb(GB_GP(const char, 0x140c1aff8));  // "colorMod"
        char* vc = sub_1405cfad0(db, &sb.s);
        colorMod = GB_FIELD(u32, vc, 0);
        if (colorMod == 0) {
            GB_FIELD(i32, vc, 0) = 5;
            GB_FIELD(u32, vc, 0x10) = 0;
            void* sig = GB_FIELD(void*, vc, 0x40);
            if (sig != nullptr) {
                sub_140088ca0(GB_FIELD(void*, sig, 8), vc);
                colorMod = GB_FIELD(u32, vc, 0x10);
            }
        } else {
            colorMod = GB_FIELD(u32, vc, 0x10);
        }
    }

    i32 fidx = GB_FIELD(i32, self, 0x9c);
    if (fidx < 0) return;
    char* sub = GB_FIELD(char*, GB_FIELD(char*, self, 0xa8), 0x10);
    char* items = GB_FIELD(char*, sub, 0x2b8);
    char* ib = GB_FIELD(char*, items, 0x8);
    u64 n = static_cast<u64>((GB_FIELD(char*, items, 0x10) - ib) >> 3) * kSlot280Magic;
    u64 r8 = static_cast<u32>(fidx);
    if (r8 >= n) return;
    float py = epos.y + vy;
    float px = epos.x + vx;
    u32 color = sub_1405c4590(0xffffffffu, colorMod, alpha);
    i32 a0 = GB_FIELD(i32, self, 0xa0);
    float scale = GB_FIELD(float, sub, 0x2d0);
    i32 kind = sub_14083d080(ib + r8 * 0x118);
    Vec2f pos;
    pos.x = px;
    pos.y = py;
    sub_1402c74d0(items, GB_FIELD(u32, self, 0x9c), &pos, scale, static_cast<i32>(color), kind, 0, 0, a0);

    M = GB_FIELD(char*, self, 0xa8);
    u8 flag = (GB_FIELD(i32, self, 0x98) == GB_FIELD(i32, M, 0x100)) ? GB_FIELD(u8, M, 0x19c)
                                                                       : GB_FIELD(u8, M, 0x19e);
    i32 f2 = GB_FIELD(i32, self, 0x9c);
    RecVec vec;
    DrawRec rec;
    if (GB_FIELD(i32, M, 0x198) == f2 && f2 != 0) {
        float d = 6.0f * scale;
        rec.type = -5;
        rec.a4 = 0;
        rec.a8 = 0;
        rec.color = 0xffffffffu;
        rec.b1c = 0;
        rec.i20 = 0;
        rec.b24 = 0;
        rec.x = px - d;
        rec.y = py - d;
        rec.scale = scale;
        sub_140788a50(&vec, &rec);
        if (flag != 0) {
            float dy = -20.0f * scale;
            rec.type = 0x12;
            rec.a4 = 0x14;
            rec.a8 = 1;
            rec.color = color;
            rec.b1c = 0;
            rec.i20 = 0;
            rec.b24 = 0;
            rec.scale = scale;
            rec.x = px;
            rec.y = dy + py;
            if (vec.c == vec.e) {
                sub_140788a50(&vec, &rec);
            } else {
                *vec.e = rec;
                ++vec.e;
            }
        }
    } else {
        if (flag == 0) return;
        float dy = -20.0f * scale;
        rec.type = 0x12;
        rec.a4 = 0x14;
        rec.a8 = 1;
        rec.color = color;
        rec.b1c = 0;
        rec.i20 = 0;
        rec.b24 = 0;
        rec.scale = scale;
        rec.x = px;
        rec.y = py + dy;
        sub_140788a50(&vec, &rec);
    }

    for (DrawRec* p = vec.b; p != vec.e; ++p) {
        if (p->type == -5) {
            char* app = static_cast<char*>(sub_140008d50());
            char* tex;
            {
                CtorStr<false> s(GB_GP(const char, 0x140c1b001));  // "game/inv_select.rttex"
                tex = sub_1405d58c0(app + 0x810, &s.s, 1);
            }
            i32 q = GB_FIELD(i32, tex, 0x24) / 44;
            GB_FIELD(i32, tex, 0x74) = q;
            GB_FIELD(i32, tex, 0x78) = q;
            GB_FIELD(u64, tex, 0x7c) = 0x4230000042300000ull;
            u64 q90 = 0;
            alignas(16) u64 zero16[2] = {0, 0};
            float sv[2] = {p->scale, p->scale};
            sub_1405e01a0(tex, p->x, p->y, 0, 0, sv, 1, -1, 0, &q90, 0, 0, 0, zero16);
            continue;
        }
        if (GB_FIELD(char*, items, 0x10) - GB_FIELD(char*, items, 0x8) > 0x13b0) {
            char* t = sub_1402c4840(items, 0x12, 0);
            if (t != nullptr && (GB_FIELD(i32, t, 0x18) != 2000000000 || GB_FIELD(void*, t, 0x50) != nullptr)) {
                alignas(16) u64 zero16[2] = {0, 0};
                u64 q90 = 0;
                float sv[2] = {p->scale, p->scale};
                sub_1405e09b0(t, p->x, p->y, p->a4, p->a8, sv, p->color, 0, &q90, 0, 0, 0, zero16);
            }
        }
    }
}

// 0x1402d9890: atexit destructor of the global behind .refptr 0x140d093f0.
void GlobalObj_Destroy() {
    sub_1405d7700(GB_G(void*, 0x140d093f0));
}

}  // namespace gt::ui

GB_HOOK(0x1402d6ce0, gt::ui::FnMgr_PetQuickTouchLambda)
GB_HOOK(0x1402d6d10, gt::ui::FnMgr_UpdateHandleInnerLambda)
GB_HOOK(0x1402d6d40, gt::ui::FnMgr_UpdateHandleLambda1)
GB_HOOK(0x1402d6d70, gt::ui::FnMgr_d6d70)
GB_HOOK(0x1402d6da0, gt::ui::FnMgr_UpdateHandleVoidLambda1)
GB_HOOK(0x1402d6de0, gt::ui::FnInv_d6de0)
GB_HOOK(0x1402d6df0, gt::ui::FnMgr_UpdateHandleVoidLambda2)
GB_HOOK(0x1402d6e20, gt::ui::FnInv_d6e20)
GB_HOOK(0x1402d6e30, gt::ui::FnMgr_UpdateHandleVoidLambda3)
GB_HOOK(0x1402d6e70, gt::ui::FnMgr_d6e70)
GB_HOOK(0x1402d6eb0, gt::ui::BfInv_BindMf2)
GB_HOOK(0x1402d6ee0, gt::ui::BfInv_BindMf1)
GB_HOOK(0x1402d6f00, gt::ui::FnInv_d6f00)
GB_HOOK(0x1402d6f30, gt::ui::FnInv_d6f30)
GB_HOOK(0x1402d6f70, gt::ui::NativeInventoryMenu_OnTouch)
GB_HOOK(0x1402d7c80, gt::ui::GlobalEntries_Destroy)
GB_HOOK(0x1402d7d30, gt::ui::GlobalVector_Destroy)
GB_HOOK(0x1402d7d60, gt::ui::FnInv_d7d60)
GB_HOOK(0x1402d7da0, gt::ui::Forward_OnInput)
GB_HOOK(0x1402d7f40, gt::ui::IsLargeScreenCheck)
GB_HOOK(0x1402d7f80, gt::ui::FnInv_d7f80)
GB_HOOK(0x1402d7fa0, gt::ui::FnInv_d7fa0)
GB_HOOK(0x1402d7fe0, gt::ui::FnInv_d7fe0)
GB_HOOK(0x1402d80e0, gt::ui::FnInv_d80e0)
GB_HOOK(0x1402d81e0, gt::ui::LoadInvSelectSurface)
GB_HOOK(0x1402d8350, gt::ui::FnInv_d8350)
GB_HOOK(0x1402d8400, gt::ui::FnInv_d8400)
GB_HOOK(0x1402d8420, gt::ui::PetQuickTouchLambda_Invoke)
GB_HOOK(0x1402d8560, gt::ui::FileExistsLambda_Invoke)
GB_HOOK(0x1402d85a0, gt::ui::UpdateHandleLambda_Invoke)
GB_HOOK(0x1402d89e0, gt::ui::SetSurface_Invoke)
GB_HOOK(0x1402d8b50, gt::ui::BfMgr_BindMf2)
GB_HOOK(0x1402d8c50, gt::ui::BfMgr_BuildLambda1)
GB_HOOK(0x1402d8cd0, gt::ui::BfMgr_BindMf1)
GB_HOOK(0x1402d8d60, gt::ui::BfMgr_BuildLambda2)
GB_HOOK(0x1402d8de0, gt::ui::BfMgr_VerifyInputLambda)
GB_HOOK(0x1402d8e60, gt::ui::ClaimTouch_Invoke)
GB_HOOK(0x1402d8f50, gt::ui::SelectionOverlay_OnRender)
GB_HOOK(0x1402d9890, gt::ui::GlobalObj_Destroy)
