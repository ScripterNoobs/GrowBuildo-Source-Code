// Batch gt-0209 (index 208), second file: the larger NativeInventoryMenu
// functions that the first pass (gt-0209.cpp) deferred.  Translated from the
// original disassembly (out/cache/text.dis); Hex-Rays only as a guide.
//
//   0x1402d56e0  select an item for the quick bar (slots +0x32..+0x38 of the
//                inventory object +0x2c0), click sound, item-use / equip
//                notifications through +0x78 / +0x90 / +0xa8
//   0x1402d5b40  quick-slot / pet-battle handler: copies the pet-battle
//                callback set (+0x178..+0x238) into a local struct of seven
//                std::function objects, sends "SendPetBattlePacket", then
//                falls back to the regular quick-slot selection
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>
#include <gt/types_inventory.hpp>

using gt::enet::RawStdFunction;
using gt::enet::StdFunctionManager;
using gt::inventory::CxxString;
using gt::inventory::Vec2f;

// ---- original libstdc++ / runtime ------------------------------------------
extern "C" void sub_140acf650(CxxString* self);                              // basic_string::_M_dispose
extern "C" void sub_140075c40(CxxString* out, const char* s, void* alloc);   // string(const char*)
extern "C" void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
extern "C" [[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call
extern "C" void sub_140159020(RawStdFunction* dst, const RawStdFunction* src);  // std::function copy ctor
extern "C" bool sub_1400a0a60(void* dest, const void* src, int op);         // a std::function manager

// ---- original game / engine functions ----------------------------------------
extern "C" std::uint32_t sub_14073eba0(void* item, std::uint64_t what);
extern "C" void* sub_14030d300();                                            // audio manager singleton
extern "C" void sub_1405c0240();                                             // default (no-op) play slot
extern "C" std::uint32_t sub_1400eeb70();                                    // current tick (ms)
extern "C" void sub_140164b00(void* p, std::uint32_t id);
extern "C" std::uint64_t sub_1407c2cd0(RawStdFunction* callbacks, void* out);
extern "C" std::uint32_t sub_140809a20(void* p, std::uint32_t key);
extern "C" void sub_14080a880(void* p, std::uint32_t key, std::uint32_t value);
extern "C" RawStdFunction* sub_1407c2bf0(RawStdFunction* fn, const char* name);
extern "C" std::int32_t sub_14073e870(void* p);
extern "C" void sub_1405ee060(void* entity, float f, std::int32_t a3, std::int32_t a4);
extern "C" Vec2f* sub_1402ce080(Vec2f* out, void* self, std::uint32_t idx);
extern "C" void sub_1402d2540(void* self, std::uint32_t item, Vec2f* pos);
extern "C" void sub_1402d56e0(void* self, std::uint32_t item, std::uint8_t from_user);
extern "C" void sub_1402d8400();                                             // lambda invoker
extern "C" void sub_1402d8420();                                             // lambda invoker

// used by 0x1402d2540
extern "C" void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
extern "C" void sub_1405ea620(void* entity, CxxString* name);                // Entity::Entity(string)
extern "C" void sub_1405f0550(void* entity);                                 // Entity::~Entity
extern "C" std::uint32_t sub_14073eb40(void* item, std::uint64_t what);
extern "C" CxxString* sub_14073ec30(CxxString* out, void* item, std::uint32_t what);
extern "C" std::uint32_t sub_14073ead0(void* item, std::uint64_t what);
extern "C" CxxString* sub_140ad0ee0(CxxString* self, const char* s);         // append(const char*)
extern "C" void sub_140ad27c0(CxxString* dst, CxxString* src);               // string(string&&)
extern "C" CxxString* sub_140ad0f30(CxxString* self, const char* p, std::uint64_t n);  // _M_append
extern "C" CxxString* sub_140acf670(CxxString* self, std::uint64_t pos, std::uint64_t n1, const char* s,
                                    std::uint64_t n2);                       // _M_replace
extern "C" void sub_140ad2440(void* self, const CxxString* other);            // _M_assign
extern "C" void* sub_1400883a0(CxxString* self, const char* p, std::uint64_t n);
extern "C" void sub_140001770(CxxString* out, std::uint32_t v);              // to_string
extern "C" void sub_1405f2ba0(std::uint32_t* font_id, float* scale, float size);
extern "C" void* sub_140008d50();
extern "C" void* sub_14062d8d0(std::uint32_t font_id, void* fonts);
extern "C" Vec2f* sub_1405c8140(Vec2f* out, void* font, CxxString* text, float scale);
extern "C" float sub_1405c4810(float v);
extern "C" float sub_1405c47e0(float v);
extern "C" void* sub_1405f63c0(void* parent, const char* name, std::uint64_t name_len, float x, float y,
                               CxxString* text);
extern "C" void sub_1405f2600(void* entity, std::uint32_t font_id, float scale);
extern "C" void sub_1405f29c0(void* entity, std::int32_t a2);
extern "C" std::int32_t sub_1405bf190();
extern "C" void sub_1405ee5e0(void* entity, std::int32_t a2, std::int32_t a3, float a4, std::int32_t a5);
extern "C" void sub_1405f3ae0(void* entity, std::int32_t a2, std::int32_t a3, std::int32_t a4, std::int32_t a5);
extern "C" void sub_1405f3f70(void* entity, std::int32_t a2, std::int32_t a3);
extern "C" void* sub_1405f7010(void* parent, Vec2f* pos, Vec2f* size, std::int32_t a4);
extern "C" void sub_1405c0d60(const char* fmt, ...);                         // LogMsg
extern "C" void sub_140ae6750(void* node);                                   // _List_node_base::_M_unhook
extern "C" void sub_140ae6730(void* node, void* list);                       // _List_node_base::_M_hook

// used by 0x1402cfcd0 (ItemRender::OnAdd)
extern "C" void* sub_1405cf700(void* vardb, CxxString* name, void* def);     // VariantDB::GetVarWithDefault
extern "C" void sub_140622750(void* variant);                               // Variant::~Variant
extern "C" void* sub_1405cfad0(void* vardb, CxxString* name);               // VariantDB::GetVar
extern "C" void* sub_140623680(void* variant);                              // Variant::GetSigOnChanged
extern "C" void* sub_1405cff00(void* vardb, CxxString* name);               // VariantDB::GetFunction
extern "C" void sub_14010e220(void* fn, void* slot_fn);
extern "C" void sub_1400ab140(void* fn, void* slot_fn);
extern "C" void sub_140001b10(void* slot, void* tracked);
extern "C" void sub_14010eac0(void* conn_out, void* signal, void* slot);
extern "C" void sub_140097750(void* conn_out, void* signal, std::int32_t* group, void* slot);
extern "C" void sub_140001ae0(void* counted);
extern "C" void sub_1400f9330(void* slot);
extern "C" void sub_1400040b0(void* slot);
extern "C" void sub_140078310(void* slot);

// used by 0x1402d0c10
extern "C" void sub_1405e9390(void* entity, CxxString* name, void* vlist);   // Entity::CallFunctionRecursively
extern "C" void* sub_1405e98f0(void* entity, CxxString* name);              // Entity::GetComponentByName
extern "C" Vec2f* sub_1405faaa0(Vec2f* out, void* entity);
extern "C" Vec2f* sub_1405fa930(Vec2f* out, void* entity);
extern "C" void sub_1405faa00(void* entity, const void* v);
extern "C" void sub_1402d0690(void* self);
extern "C" float sub_1402d7d60(RawStdFunction* f);                           // lambda invoker
extern "C" void sub_1402d85a0();
extern "C" void sub_1402dbb00();
extern "C" void sub_1402d6de0();
extern "C" void sub_1402d6e20();
extern "C" void sub_1402d89e0();

// used by 0x1402ce610
extern "C" void sub_140088ca0(void* sig, void* variant);                     // Variant onChanged signal
extern "C" std::uint32_t sub_1405c4590(std::uint32_t base, std::uint32_t mod, float alpha);
extern "C" std::uint32_t sub_14083d080(void* item);
extern "C" void sub_1402c74d0(void* items, std::uint32_t id, Vec2f* pos, float scale, std::uint32_t color,
                              std::uint32_t a6, std::uint32_t a7, std::int32_t a8, std::uint32_t a9);
extern "C" void sub_1402cd1c0(void* self, Vec2f* pos);
extern "C" [[noreturn]] void sub_140b99ad0(const char* fmt, ...);            // std::__throw_out_of_range_fmt
extern "C" void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
extern "C" void sub_140af2410(void* e);                                      // __cxa_free_exception
extern "C" [[noreturn]] void sub_140af2760(void* e, void* tinfo, void (*dtor)(void*));  // __cxa_throw
extern "C" void sub_140aa9330(void* e, const char* msg);                     // std::out_of_range::out_of_range
extern "C" void sub_140aa9490(void* e);                                      // std::out_of_range::~out_of_range
extern "C" void sub_140abd5c0(void* e, const char* msg);                     // std::runtime_error::runtime_error
extern "C" void sub_140abd840(void* e);                                      // std::runtime_error::~runtime_error
extern "C" bool sub_140099110(void* dest, const void* src, int op);         // a std::function manager
extern "C" void sub_1402d8350();
extern "C" void sub_1402d80e0();
extern "C" void sub_1402d7fa0();
extern "C" void sub_1402d7fe0();
extern "C" void sub_1402d6b00();
extern "C" void sub_1402d6f30();
extern "C" void sub_1402d6b90();
extern "C" void sub_1402d81e0();

namespace gt::inventory {

namespace {

template <class T>
inline T& At(const void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

using PlayFn = void* (*)(void* am, CxxString* file, std::int32_t a3, std::int32_t a4, std::int32_t a5,
                         std::int32_t a6);

// Quick-bar entries: vector of 4-byte records whose first word is an item id.
inline std::uint8_t* FindWord(std::uint8_t* b, std::uint8_t* e, std::int16_t w) {
    while (b != e) {
        if (*reinterpret_cast<std::int16_t*>(b) == w) return b;
        b += 4;
    }
    return e;
}

// layout: local struct of seven std::function objects (0xe0 bytes) passed to
// 0x1407c2cd0 / 0x1407c2bf0.
struct PetBattleCallbacks {
    RawStdFunction f[7];
};
static_assert(sizeof(PetBattleCallbacks) == 0xe0);

struct CallbacksGuard {
    PetBattleCallbacks* cb;
    ~CallbacksGuard() {
        for (int i = 6; i >= 0; --i) {
            RawStdFunction* f = &cb->f[i];
            if (f->manager != nullptr) f->manager(f, f, 3);
        }
    }
};

struct StrGuard {
    CxxString* s;
    ~StrGuard() { sub_140acf650(s); }
};

struct MemGuard {
    void* p;
    std::uint64_t size;
    bool armed;
    ~MemGuard() {
        if (armed) sub_140af1ff0(p, size);
    }
};

// dst = std::function(src) as the original inline code does it: clone into a
// zeroed temporary, swap, destroy the previous target functor.
inline void AssignCopy(RawStdFunction* dst, const RawStdFunction* src, bool skip_a0a60) {
    RawStdFunction tmp;
    tmp.storage[0] = 0;
    tmp.storage[1] = 0;
    tmp.manager = nullptr;
    tmp.invoker = nullptr;
    StdFunctionManager nm = nullptr;
    void* ni = nullptr;
    if (src->manager != nullptr) {
        src->manager(&tmp, src, 2);
        nm = src->manager;
        ni = src->invoker;
    }
    std::uint64_t s0 = dst->storage[0], s1 = dst->storage[1];
    dst->storage[0] = tmp.storage[0];
    dst->storage[1] = tmp.storage[1];
    tmp.storage[0] = s0;
    tmp.storage[1] = s1;
    tmp.manager = dst->manager;
    tmp.invoker = dst->invoker;
    dst->manager = nm;
    dst->invoker = ni;
    if (tmp.manager != nullptr) {
        if (skip_a0a60 && tmp.manager == &sub_1400a0a60) return;
        tmp.manager(&tmp, &tmp, 3);
    }
}

// dst = lambda {s0, s1} with the given manager/invoker.
inline void AssignLambda(RawStdFunction* dst, std::uint64_t s0, std::uint64_t s1, StdFunctionManager m, void* inv) {
    RawStdFunction tmp;
    tmp.storage[0] = dst->storage[0];
    tmp.storage[1] = dst->storage[1];
    tmp.manager = dst->manager;
    tmp.invoker = dst->invoker;
    dst->storage[0] = s0;
    dst->storage[1] = s1;
    dst->manager = m;
    dst->invoker = inv;
    if (tmp.manager != nullptr) tmp.manager(&tmp, &tmp, 3);
}

inline void RequireCallable(const RawStdFunction* f) {
    if (f->manager == nullptr) sub_140b99cb0();
}

struct PetOut {
    void* p;              // +0x00
    std::int32_t i;       // +0x08
};

// Body of 0x1402d5b40 while the callback struct is alive; returns the low
// byte of 0x1407c2cd0's result (r13b in the original).
bool RunPetBattle(std::uint8_t* self, std::uint32_t idx) {
    PetBattleCallbacks cb;
    std::memset(&cb, 0, sizeof(cb));
    CallbacksGuard guard{&cb};

    sub_140159020(&cb.f[0], &At<RawStdFunction>(self, 0x178));
    AssignCopy(&cb.f[1], &At<RawStdFunction>(self, 0x198), false);
    AssignCopy(&cb.f[2], &At<RawStdFunction>(self, 0x1b8), false);
    AssignCopy(&cb.f[5], &At<RawStdFunction>(self, 0x1f8), false);
    AssignCopy(&cb.f[6], &At<RawStdFunction>(self, 0x218), true);
    AssignLambda(&cb.f[3], reinterpret_cast<std::uint64_t>(self), static_cast<std::uint64_t>(idx),
                 GB_G(StdFunctionManager, 0x140c1af18), reinterpret_cast<void*>(&sub_1402d8400));
    AssignLambda(&cb.f[4], 0, 0, GB_G(StdFunctionManager, 0x140c1af20),
                 reinterpret_cast<void*>(&sub_1402d8420));

    PetOut out;
    out.p = nullptr;
    out.i = 0;
    const bool found = static_cast<std::uint8_t>(sub_1407c2cd0(&cb.f[0], &out)) != 0;
    if (!found) return false;

    const std::int32_t base = out.i;
    void* pet = out.p;
    const std::uint32_t key = static_cast<std::uint32_t>(base + 0x16b8);
    if (idx == sub_140809a20(pet, key)) return true;
    if (idx == 3 && sub_140809a20(pet, static_cast<std::uint32_t>(base + 0x27c)) == 0) return true;
    sub_14080a880(pet, key, idx);

    {
        RawStdFunction* f = sub_1407c2bf0(&cb.f[3], GB_GP(const char, 0x140c1a12d));  // "OneTimeBobEntity"
        std::int32_t a = static_cast<std::int32_t>(0xc1200000u);                      // -10.0f
        std::int32_t b = 0;
        std::int32_t c = 100;
        RequireCallable(f);
        reinterpret_cast<void (*)(RawStdFunction*, void*, void*, void*)>(f->invoker)(f, &a, &b, &c);
    }
    {
        RawStdFunction* f = sub_1407c2bf0(&cb.f[4], GB_GP(const char, 0x140c1a13e));  // "AudioManager::Play"
        std::int32_t alloc_dummy;
        CxxString s;
        sub_140075c40(&s, GB_GP(const char, 0x140c1a151), &alloc_dummy);              // "audio/click.wav"
        StrGuard sg{&s};
        std::uint8_t b5c = 0, b60 = 0, b64 = 1, b68 = 0;
        RequireCallable(f);
        reinterpret_cast<void (*)(RawStdFunction*, CxxString*, void*, void*, void*, void*)>(f->invoker)(
            f, &s, &b5c, &b60, &b64, &b68);
    }
    const std::int32_t pet_id = sub_14073e870(static_cast<std::uint8_t*>(pet) + 8);
    RawStdFunction* net_avatar = sub_1407c2bf0(&cb.f[5], GB_GP(const char, 0x140c1a161));  // "NetAvatar+0x28"
    RawStdFunction* local = sub_1407c2bf0(&cb.f[0], GB_GP(const char, 0x140c1a170));       // "GetLocalPlayer"
    RequireCallable(local);
    std::int32_t player = reinterpret_cast<std::int32_t (*)(RawStdFunction*)>(local->invoker)(local);
    RequireCallable(net_avatar);
    const std::int32_t av =
        reinterpret_cast<std::int32_t (*)(RawStdFunction*, std::int32_t*)>(net_avatar->invoker)(net_avatar, &player);
    RawStdFunction* send =
        sub_1407c2bf0(&cb.f[6], GB_GP(const char, 0x140c1a180));  // "GameLogicComponent::SendPetBattlePacket"
    std::int32_t p58 = 10;
    std::int32_t p5c = pet_id;
    std::int32_t p60 = av;
    std::int32_t p64 = 0;
    std::int32_t p68 = static_cast<std::int32_t>(idx + 1);
    std::int32_t p6c = 0;
    std::int32_t p80 = 0;
    RequireCallable(send);
    reinterpret_cast<void (*)(RawStdFunction*, void*, void*, void*, void*, void*, void*, void*)>(send->invoker)(
        send, &p58, &p5c, &p60, &p64, &p68, &p6c, &p80);
    return true;
}

}  // namespace

// 0x1402d2540: item label above the quick bar ("InventoryLabels" container
// +0x268, "InventoryItemLabel" text and "InventoryItemLabelBG" rect).
void NativeInventoryMenu_ShowItemLabel(std::uint8_t* self, std::uint32_t item, const Vec2f* pos) {
    if (At<void*>(self, 0x268) == nullptr) {
        void* ent = sub_140af2030(0xf8);
        MemGuard mg{ent, 0xf8, true};
        std::uint8_t alloc_dummy;
        CxxString s;
        sub_140075c40(&s, GB_GP(const char, 0x140c19f31), &alloc_dummy);  // "InventoryLabels"
        StrGuard sg{&s};
        sub_1405ea620(ent, &s);
        mg.armed = false;
        void* old = At<void*>(self, 0x268);
        At<void*>(self, 0x268) = ent;
        if (old != nullptr) {
            sub_1405f0550(old);
            sub_140af1ff0(old, 0xf8);
        }
    }
    if (item == 0) return;
    void* items = At<void*>(self, 0x2b8);
    std::uint8_t* ibegin = At<std::uint8_t*>(items, 0x8);
    std::uint8_t* iend = At<std::uint8_t*>(items, 0x10);
    const std::uint64_t count =
        static_cast<std::uint64_t>(static_cast<std::int64_t>(iend - ibegin) >> 3) * 0xaf8af8af8af8af8bULL;
    if (!(static_cast<std::uint64_t>(item) < count)) return;

    std::uint8_t* itm = ibegin + static_cast<std::uint64_t>(item) * 0x118;
    const std::uint32_t kind = sub_14073eba0(itm, 0);
    CxxString name;
    bool built = false;
    if ((kind & 1) != 0 && (sub_14073eb40(itm, 0x37) & 8) != 0) {
        // table of 22 x {uint32 base, uint32 count, const char* name}
        const std::uint8_t* e = GB_GP(const std::uint8_t, 0x140c1aa40);
        const std::uint8_t* end = e + 0x160;
        for (; e != end; e += 0x10) {
            if (kind - *reinterpret_cast<const std::uint32_t*>(e) < *reinterpret_cast<const std::uint32_t*>(e + 4)) {
                std::uint8_t alloc_dummy;
                CxxString tmp;
                sub_140075c40(&tmp, *reinterpret_cast<const char* const*>(e + 8), &alloc_dummy);
                StrGuard tg{&tmp};
                CxxString* r = sub_140ad0ee0(&tmp, GB_GP(const char, 0x140c19f41));  // " Seed"
                sub_140ad27c0(&name, r);
                built = true;
                break;
            }
        }
        if (!built) {
            std::uint8_t alloc_dummy;
            sub_140075c40(&name, GB_GP(const char, 0x140c19f47), &alloc_dummy);  // "WHAT!?!"
        }
    } else {
        sub_14073ec30(&name, itm, 0x10);
    }
    StrGuard name_guard{&name};

    const std::uint32_t rarity = sub_14073ead0(itm, 0x60);
    if (rarity <= 0x3e6) {
        CxxString s60;
        sub_140001770(&s60, rarity);
        StrGuard g60{&s60};
        CxxString* r1 = sub_140acf670(&s60, 0, 0, GB_GP(const char, 0x140c19f4f), 12);  // " (Rarity: `$"
        CxxString s80;
        sub_140ad27c0(&s80, r1);
        StrGuard g80{&s80};
        CxxString* r2 = sub_140ad0ee0(&s80, GB_GP(const char, 0x140c19f5c));  // "``)"
        CxxString sa0;
        sub_140ad27c0(&sa0, r2);
        StrGuard ga0{&sa0};
        sub_140ad0f30(&name, sa0.ptr, sa0.length);
    }

    std::uint32_t font_id;
    float scale;
    sub_1405f2ba0(&font_id, &scale, GB_G(float, 0x140c1ae78));
    void* fonts = sub_140008d50();
    void* font = sub_14062d8d0(font_id, static_cast<std::uint8_t*>(fonts) + 0x2c0);
    Vec2f size;
    sub_1405c8140(&size, font, &name, scale);
    const float pad = sub_1405c4810(GB_G(float, 0x140c1aea4));
    const float lift = sub_1405c47e0(GB_G(float, 0x140c1ae7c));
    const float sx = size.x;
    const float sy = size.y;
    const float x1 = GB_G(float, 0x140c1ae80) * sx + pos->x;
    const float lowclamp = (x1 < 0.0f) ? 0.0f : x1;  // cmpnltss + andps
    const float maxx = static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0)) - sx;
    const float x = (maxx < lowclamp) ? maxx : lowclamp;  // minss
    const float y = pos->y - (lift + sy);

    void* label;
    {
        CxxString text;
        text.ptr = text.buf;
        sub_1400883a0(&text, name.ptr, name.length);
        StrGuard gtx{&text};
        std::uint8_t alloc_dummy;
        CxxString lname;
        sub_140075c40(&lname, GB_GP(const char, 0x140c19f60), &alloc_dummy);  // "InventoryItemLabel"
        StrGuard gl{&lname};
        label = sub_1405f63c0(At<void*>(self, 0x268), lname.ptr, lname.length, x, y, &text);
    }

    const float bx = x - pad;
    const float twice = pad + pad;
    const float by = y - pad;
    const float bw = sx + twice;
    const float bh = twice + sy;
    sub_1405f2600(label, font_id, scale);
    sub_1405f29c0(label, 0xb4);
    {
        const std::int32_t t0 = sub_1405bf190();
        sub_1405ee5e0(label, 300, 0, GB_G(float, 0x140c1ae38), t0);
    }
    const std::int32_t t = sub_1405bf190();
    sub_1405f3ae0(label, 0, 500, 2000, t);
    sub_1405f3f70(label, 2500, t);

    Vec2f bpos{bx, by};
    Vec2f bsize{bw, bh};
    void* bg = sub_1405f7010(At<void*>(self, 0x268), &bpos, &bsize, 0xb4);
    {
        std::uint8_t alloc_dummy;
        CxxString bgname;
        sub_140075c40(&bgname, GB_GP(const char, 0x140c19f73), &alloc_dummy);  // "InventoryItemLabelBG"
        StrGuard gb{&bgname};
        sub_140ad2440(static_cast<std::uint8_t*>(bg) + 0x28, &bgname);
    }

    // move the label to the end of the container's child list (std::list at +0x48, size +0x58)
    std::uint8_t* parent = At<std::uint8_t*>(self, 0x268);
    void* head = parent + 0x48;
    void* node = At<void*>(parent, 0x48);
    for (;;) {
        if (node == head) {
            sub_1405c0d60(GB_GP(const char, 0x140c19f88));  // "Unable to find entity to remove"
            break;
        }
        if (At<void*>(node, 0x10) == label) {
            At<std::uint64_t>(parent, 0x58) -= 1;
            sub_140ae6750(node);
            sub_140af1ff0(node, 0x18);
            void* n = sub_140af2030(0x18);
            At<void*>(n, 0x10) = label;
            sub_140ae6730(n, head);
            At<std::uint64_t>(parent, 0x58) += 1;
            break;
        }
        node = At<void*>(node, 0);
    }

    {
        const std::int32_t t0 = sub_1405bf190();
        sub_1405ee5e0(bg, 300, 0, GB_G(float, 0x140c1ae38), t0);
    }
    const std::int32_t t2 = sub_1405bf190();
    sub_1405f3ae0(bg, 0, 500, 2000, t2);
    sub_1405f3f70(bg, 2500, t2);
}

namespace {

// layout: Proton Variant (0x48 bytes) as built on the stack by ItemRender::OnAdd.
struct DefaultVariant {
    std::int32_t type;            // +0x00
    std::uint8_t unknown_04[0xc];
    std::uint8_t value[16];       // +0x10
    CxxString str;                // +0x20
    void* sig;                    // +0x40
};
static_assert(offsetof(DefaultVariant, value) == 0x10);
static_assert(offsetof(DefaultVariant, str) == 0x20);
static_assert(offsetof(DefaultVariant, sig) == 0x40);
static_assert(sizeof(DefaultVariant) == 0x48);

struct VariantGuard {
    DefaultVariant* v;
    ~VariantGuard() {
        if (v != nullptr) sub_140622750(v);
    }
};

inline void VariantReset(DefaultVariant* v, std::int32_t type) {
    v->str.ptr = v->str.buf;
    v->str.buf[0] = 0;
    v->str.length = 0;
    v->sig = nullptr;
    v->type = type;
}

inline void SetDefault(void* vardb, CxxString* name, DefaultVariant* v) {
    VariantGuard vg{v};
    StrGuard sg{name};
    sub_1405cf700(vardb, name, v);
}

inline void InlineName(CxxString* s, const char* text, std::uint64_t n) {
    s->ptr = s->buf;
    std::memcpy(s->buf, text, n);
    s->buf[n] = 0;
    s->length = n;
}

// layout: boost::function (vtable word with bit 0 = trivial, 24-byte buffer).
struct BoostFunction {
    std::uintptr_t vtable;        // +0x00
    std::uint64_t storage[3];     // +0x08
};
static_assert(sizeof(BoostFunction) == 0x20);

using BoostManager = void (*)(void* in, void* out, std::int32_t op);

inline void BoostFunctionDestroy(std::uintptr_t vt, void* storage) {
    if (vt != 0 && (vt & 1) == 0) {
        BoostManager m = *reinterpret_cast<BoostManager*>(vt & ~static_cast<std::uintptr_t>(1));
        if (m != nullptr) m(storage, storage, 2);
    }
}

// layout: boost::signals2::slot on the stack: tracked-object vector (+0x00),
// boost::function at +0x18.
struct SignalSlot {
    std::uint64_t tracked[3];     // +0x00
    BoostFunction fn;             // +0x18
    std::uint8_t unknown_38[0x18];
};
static_assert(offsetof(SignalSlot, fn) == 0x18);

struct SlotPartialGuard {
    BoostFunction* tmp;   // may be null once destroyed
    SignalSlot* slot;
    bool armed;
    ~SlotPartialGuard() {
        if (!armed) return;
        if (tmp != nullptr) BoostFunctionDestroy(tmp->vtable, tmp->storage);
        BoostFunctionDestroy(slot->fn.vtable, slot->fn.storage);
        sub_140078310(slot);
    }
};

struct SlotFullGuard {
    SignalSlot* slot;
    void (*dtor)(void*);
    bool armed;
    ~SlotFullGuard() {
        if (armed) dtor(slot);
    }
};

struct Connection {
    void* px;
    void* pn;
};

}  // namespace

// 0x1402cfcd0: (anonymous namespace)::ItemRender::OnAdd(Entity*) (vtable slot 2).
void ItemRender_OnAdd(std::uint8_t* self, std::uint8_t* parent) {
    At<void*>(self, 0x38) = parent;
    void* db = parent + 0x78;
    void* own_db = self + 0x40;
    DefaultVariant v;
    CxxString name;
    std::uint8_t alloc_dummy;

    VariantReset(&v, 3);
    At<std::uint64_t>(v.value, 0) = 0;
    InlineName(&name, "pos2d", 5);
    SetDefault(db, &name, &v);

    VariantReset(&v, 3);
    At<std::uint64_t>(v.value, 0) = 0x4200000042000000ULL;
    InlineName(&name, "size2d", 6);
    SetDefault(db, &name, &v);

    VariantReset(&v, 3);
    At<std::uint64_t>(v.value, 0) = 0x3f8000003f800000ULL;
    InlineName(&name, "scale2d", 7);
    SetDefault(db, &name, &v);

    VariantReset(&v, 1);
    At<std::uint32_t>(v.value, 0) = 0;
    InlineName(&name, "rotation", 8);
    SetDefault(db, &name, &v);

    VariantReset(&v, 3);
    At<std::uint64_t>(v.value, 0) = 0x3f0000003f000000ULL;
    {
        VariantGuard vg{&v};
        sub_140075c40(&name, GB_GP(const char, 0x140c19eaa), &alloc_dummy);  // "rotationCenter"
        vg.v = nullptr;
    }
    SetDefault(db, &name, &v);

    struct Def {
        std::uint64_t literal;
        std::int32_t type;
        std::uint32_t value;
        bool own;
    };
    static constexpr Def defs[] = {
        {0x140c19eb9, 5, 0xffffffffu, false},  // "color"
        {0x140c19cca, 5, 0xffffffffu, false},  // "colorMod"
        {0x140c19cc4, 1, 0x3f800000u, false},  // "alpha"
        {0x140c19ebf, 5, 1u, false},           // "visible"
        {0x140c19ec7, 5, 0u, true},            // "flipX"
        {0x140c19ecd, 5, 0u, true},            // "flipY"
    };
    for (const Def& d : defs) {
        VariantReset(&v, d.type);
        At<std::uint32_t>(v.value, 0) = d.value;
        const char* lit = reinterpret_cast<const char*>(::gb_image_base + (d.literal - GB_IMAGE_BASE));
        {
            VariantGuard vg{&v};
            sub_140075c40(&name, lit, &alloc_dummy);
            vg.v = nullptr;
        }
        SetDefault(d.own ? own_db : db, &name, &v);
    }

    // "scale2d" onChanged -> bind(&ItemRender::<0x1402c3db0>, this, _1)
    {
        CxxString key;
        std::uint8_t a2c;
        sub_140075c40(&key, GB_GP(const char, 0x140c19ed3), &a2c);  // "scale2d"
        StrGuard kg{&key};
        void* var = sub_1405cfad0(db, &key);
        std::uint8_t* sigholder = static_cast<std::uint8_t*>(sub_140623680(var));
        BoostFunction fn;
        fn.vtable = reinterpret_cast<std::uintptr_t>(GB_GP(char, 0x140c1ad30)) | 1;
        fn.storage[0] = GB_G(std::uint64_t, 0x140d049d0);
        fn.storage[1] = 0;
        fn.storage[2] = reinterpret_cast<std::uint64_t>(self);
        SignalSlot slot;
        slot.tracked[0] = slot.tracked[1] = slot.tracked[2] = 0;
        slot.fn.vtable = 0;
        {
            SlotPartialGuard pg{&fn, &slot, true};
            sub_14010e220(&fn, &slot.fn);
            pg.armed = false;
        }
        BoostFunctionDestroy(fn.vtable, fn.storage);
        SlotFullGuard fg{&slot, &sub_1400f9330, true};
        sub_140001b10(&slot, self + 8);
        Connection conn;
        sub_14010eac0(&conn, At<void*>(sigholder, 8), &slot);
        if (conn.pn != nullptr) sub_140001ae0(conn.pn);
    }

    // "OnRender" -> bind(&ItemRender::<0x1402c8030>, this, _1), group 1
    {
        CxxString key;
        std::uint8_t a2b;
        sub_140075c40(&key, GB_GP(const char, 0x140c19edb), &a2b);  // "OnRender"
        StrGuard kg{&key};
        std::uint8_t* func = static_cast<std::uint8_t*>(sub_1405cff00(db, &key));
        BoostFunction fn;
        fn.storage[1] = 0;
        fn.storage[0] = GB_G(std::uint64_t, 0x140d049e0);
        fn.vtable = reinterpret_cast<std::uintptr_t>(GB_GP(char, 0x140c1ad40)) | 1;
        fn.storage[2] = reinterpret_cast<std::uint64_t>(self);
        SignalSlot slot;
        slot.tracked[0] = slot.tracked[1] = slot.tracked[2] = 0;
        slot.fn.vtable = 0;
        {
            SlotPartialGuard pg{&fn, &slot, true};
            sub_1400ab140(&fn, &slot.fn);
            pg.armed = false;
        }
        BoostFunctionDestroy(fn.vtable, fn.storage);
        SlotFullGuard fg{&slot, &sub_1400040b0, true};
        sub_140001b10(&slot, self + 8);
        std::int32_t group = 1;
        Connection conn;
        sub_140097750(&conn, At<void*>(func, 0x18), &group, &slot);
        if (conn.pn != nullptr) sub_140001ae0(conn.pn);
    }
}

namespace {

// layout: Proton VariantList (8 Variants, 0x240 bytes) on the stack.
struct StackVariantList {
    DefaultVariant v[8];
};
static_assert(sizeof(StackVariantList) == 0x240);

struct VariantListGuard {
    StackVariantList* l;
    ~VariantListGuard() {
        for (int i = 7; i >= 0; --i) sub_140622750(&l->v[i]);
    }
};

inline void VariantListInit(StackVariantList* l) {
    for (int i = 0; i < 8; ++i) VariantReset(&l->v[i], 0);
}

struct FunctionsGuard {
    RawStdFunction* f;
    int n;
    ~FunctionsGuard() {
        for (int i = n - 1; i >= 0; --i) {
            if (f[i].manager != nullptr) f[i].manager(&f[i], &f[i], 3);
        }
    }
};

inline void SetFn(RawStdFunction* f, std::uint64_t s0, std::uint64_t mgr_slot_va, void* inv) {
    f->storage[0] = s0;
    f->storage[1] = 0;
    f->manager = *reinterpret_cast<StdFunctionManager*>(::gb_image_base + (mgr_slot_va - GB_IMAGE_BASE));
    f->invoker = inv;
}

using HandleLoadFn = CxxString* (*)(CxxString* ret, RawStdFunction* f, CxxString* file);
using HandleMakeFn = void* (*)(RawStdFunction* f, CxxString* tex);
using FloatFn = float (*)(RawStdFunction* f);
using ApplyFn = void (*)(RawStdFunction* f, void** ent);

}  // namespace

// 0x1402d0c10: per-frame update of the inventory panel: "OnUpdate" on +0x268
// and +0x260, scroll handle textures, panel heights and positions.
void NativeInventoryMenu_Update(std::uint8_t* self) {
    if (void* e268 = At<void*>(self, 0x268); e268 != nullptr) {
        StackVariantList vl;
        VariantListInit(&vl);
        VariantListGuard vg{&vl};
        std::uint8_t alloc_dummy;
        CxxString name;
        sub_140075c40(&name, GB_GP(const char, 0x140c19ee4), &alloc_dummy);  // "OnUpdate"
        StrGuard sg{&name};
        sub_1405e9390(e268, &name, &vl);
    }

    void* e260 = At<void*>(self, 0x260);
    if (e260 == nullptr) return;

    StackVariantList vl;
    VariantListInit(&vl);
    VariantListGuard vg{&vl};
    {
        std::uint8_t alloc_dummy;
        CxxString name;
        sub_140075c40(&name, GB_GP(const char, 0x140c19ee4), &alloc_dummy);  // "OnUpdate"
        StrGuard sg{&name};
        sub_1405e9390(e260, &name, &vl);
    }

    if (void* e288 = At<void*>(self, 0x288); e288 != nullptr) {
        void* overlay;
        {
            std::uint8_t alloc_dummy;
            CxxString name;
            sub_140075c40(&name, GB_GP(const char, 0x140c19eed), &alloc_dummy);  // "OverlayRender"
            StrGuard sg{&name};
            overlay = sub_1405e98f0(e288, &name);
        }
        if (overlay != nullptr) {
            RawStdFunction f[6];
            SetFn(&f[0], 0, 0x140c1ae48, reinterpret_cast<void*>(&sub_1402d85a0));
            SetFn(&f[1], 0, 0x140c1ae50, reinterpret_cast<void*>(&sub_1402dbb00));
            SetFn(&f[2], reinterpret_cast<std::uint64_t>(self), 0x140c1ae58, reinterpret_cast<void*>(&sub_1402d7d60));
            SetFn(&f[3], 0, 0x140c1ae60, reinterpret_cast<void*>(&sub_1402d6de0));
            SetFn(&f[4], reinterpret_cast<std::uint64_t>(self), 0x140c1ae68, reinterpret_cast<void*>(&sub_1402d6e20));
            SetFn(&f[5], reinterpret_cast<std::uint64_t>(overlay), 0x140c1ae70,
                  reinterpret_cast<void*>(&sub_1402d89e0));
            FunctionsGuard fg{f, 6};

            float x6;
            if (At<std::uint8_t>(self, 0x340) != 0) {
                x6 = sub_1402d7d60(&f[2]);
            } else {
                for (int k = 0; k < 2; ++k) {
                    std::uint8_t alloc_dummy;
                    CxxString file;
                    sub_140075c40(&file,
                                  k == 0 ? GB_GP(const char, 0x140c19efb)    // "interface/handle_up.rttex"
                                         : GB_GP(const char, 0x140c19f15),   // "interface/handle_down.rttex"
                                  &alloc_dummy);
                    StrGuard fgs{&file};
                    RequireCallable(&f[0]);
                    CxxString tex;
                    reinterpret_cast<HandleLoadFn>(f[0].invoker)(&tex, &f[0], &file);
                    StrGuard tgs{&tex};
                    RequireCallable(&f[1]);
                    void* h = reinterpret_cast<HandleMakeFn>(f[1].invoker)(&f[1], &tex);
                    At<void*>(self, k == 0 ? 0x330 : 0x338) = h;
                }
                At<std::uint8_t>(self, 0x340) = 1;
                RequireCallable(&f[2]);
                x6 = reinterpret_cast<FloatFn>(f[2].invoker)(&f[2]);
            }

            RequireCallable(&f[3]);
            float x7 = reinterpret_cast<FloatFn>(f[3].invoker)(&f[3]);
            RequireCallable(&f[4]);
            float x0 = reinterpret_cast<FloatFn>(f[4].invoker)(&f[4]) * GB_G(float, 0x140c1ae3c) + x7;
            void* handle;
            bool apply = true;
            if (x6 >= x0) {
                At<std::uint8_t>(self, 0x341) = 0;
                handle = At<void*>(self, 0x330);
            } else {
                RequireCallable(&f[3]);
                x7 = reinterpret_cast<FloatFn>(f[3].invoker)(&f[3]);
                RequireCallable(&f[4]);
                x0 = reinterpret_cast<FloatFn>(f[4].invoker)(&f[4]) * GB_G(float, 0x140c1ae3c) + x7;
                if (x0 > x6) {
                    At<std::uint8_t>(self, 0x341) = 1;
                    handle = At<void*>(self, 0x338);
                } else {
                    apply = false;
                    handle = nullptr;
                }
            }
            if (apply && handle != nullptr) {
                void* arg = handle;
                RequireCallable(&f[5]);
                reinterpret_cast<ApplyFn>(f[5].invoker)(&f[5], &arg);
            }
        }
    }

    if (At<void*>(self, 0x290) != nullptr) {
        Vec2f s;
        sub_1405faaa0(&s, At<void*>(self, 0x290));
        float total = s.y;
        void* e = At<void*>(At<void*>(self, 0x290), 0xd0);
        while (e != nullptr) {
            Vec2f t;
            sub_1405faaa0(&t, e);
            e = At<void*>(e, 0xd0);
            total = total + t.y;
        }
        At<float>(self, 0x258) = total;
    }

    void* e270 = At<void*>(self, 0x270);
    const float off = At<float>(self, 0x2e4);
    float h;
    if (e270 != nullptr) {
        Vec2f s;
        sub_1405faaa0(&s, e270);
        h = s.y;
    } else {
        h = 0.0f;
    }
    const float used = h + off;
    const float avail = static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0)) - used;
    const float c40 = GB_G(float, 0x140c1ae40);
    const float y = (c40 < avail) ? avail : c40;  // cmpltss / andps / andnps / orps
    const float target = y - GB_G(float, 0x140c1ae44);
    Vec2f p{At<float>(self, 0x2f0), y};
    sub_1405faa00(At<void*>(self, 0x290), &p);
    Vec2f cur;
    sub_1405fa930(&cur, At<void*>(self, 0x278));
    if (!(cur.y == target)) {
        Vec2f p2;
        p2.y = target;
        p2.x = At<float>(self, 0x2f8);
        sub_1405faa00(At<void*>(self, 0x278), &p2);
        sub_1402d0690(self);
    }
}

namespace {

// Inline Variant::GetVector2 / GetFloat / GetUINT32 of the original: an unused
// variant becomes the requested type with a zero value (onChanged fires).
inline void VariantDefault(std::uint8_t* var, std::int32_t type, bool qword) {
    if (At<std::int32_t>(var, 0) == 0) {
        void* sig = At<void*>(var, 0x40);
        At<std::int32_t>(var, 0) = type;
        if (qword) {
            At<std::uint64_t>(var, 0x10) = 0;
        } else {
            At<std::uint32_t>(var, 0x10) = 0;
        }
        if (sig != nullptr) sub_140088ca0(At<void*>(sig, 8), var);
    }
}

struct ExceptionFreeGuard {
    void* e;
    bool armed;
    ~ExceptionFreeGuard() {
        if (armed) sub_140af2410(e);
    }
};

[[noreturn]] void ThrowOutOfRange(const char* msg) {
    void* e = sub_140af2120(16);
    ExceptionFreeGuard g{e, true};
    sub_140aa9330(e, msg);
    g.armed = false;
    sub_140af2760(e, GB_G(void*, 0x140d06a60), &sub_140aa9490);
}

[[noreturn]] void ThrowRuntimeError(const char* msg) {
    void* e = sub_140af2120(16);
    ExceptionFreeGuard g{e, true};
    sub_140abd5c0(e, msg);
    g.armed = false;
    sub_140af2760(e, GB_G(void*, 0x140d06a80), &sub_140abd840);
}

// Same as AssignCopy, with an explicit "known trivial" manager whose destroy is skipped.
inline void AssignCopySkip(RawStdFunction* dst, const RawStdFunction* src, const void* skip) {
    RawStdFunction tmp;
    tmp.storage[0] = 0;
    tmp.storage[1] = 0;
    tmp.manager = nullptr;
    tmp.invoker = nullptr;
    StdFunctionManager nm = nullptr;
    void* ni = nullptr;
    if (src->manager != nullptr) {
        src->manager(&tmp, src, 2);
        nm = src->manager;
        ni = src->invoker;
    }
    std::uint64_t s0 = dst->storage[0], s1 = dst->storage[1];
    dst->storage[0] = tmp.storage[0];
    dst->storage[1] = tmp.storage[1];
    tmp.storage[0] = s0;
    tmp.storage[1] = s1;
    tmp.manager = dst->manager;
    tmp.invoker = dst->invoker;
    dst->manager = nm;
    dst->invoker = ni;
    if (tmp.manager != nullptr && reinterpret_cast<const void*>(tmp.manager) != skip) tmp.manager(&tmp, &tmp, 3);
}

inline void AssignLambdaSkip(RawStdFunction* dst, std::uint64_t s0, std::uint64_t s1, StdFunctionManager m, void* inv,
                             const void* skip) {
    RawStdFunction tmp;
    tmp.storage[0] = dst->storage[0];
    tmp.storage[1] = dst->storage[1];
    tmp.manager = dst->manager;
    tmp.invoker = dst->invoker;
    dst->storage[0] = s0;
    dst->storage[1] = s1;
    dst->manager = m;
    dst->invoker = inv;
    if (tmp.manager != nullptr && reinterpret_cast<const void*>(tmp.manager) != skip) tmp.manager(&tmp, &tmp, 3);
}

// layout: local struct of twelve std::function objects (0x180 bytes) passed to
// 0x1407c2cd0 / 0x1407c2bf0 by 0x1402ce610.
struct QuickSlotCallbacks {
    RawStdFunction f[12];
};
static_assert(sizeof(QuickSlotCallbacks) == 0x180);

// Pet-battle part of 0x1402ce610; returns r12b of the original (true: done).
bool RenderPetSlot(std::uint8_t* self, std::uint32_t idx, float X, float Y, std::uint32_t color) {
    QuickSlotCallbacks cb;
    std::memset(&cb, 0, sizeof(cb));
    FunctionsGuard guard{cb.f, 12};
    RawStdFunction* C = cb.f;

    AssignCopySkip(&C[0], &At<RawStdFunction>(self, 0x178), nullptr);
    AssignCopySkip(&C[1], &At<RawStdFunction>(self, 0x198), nullptr);
    AssignCopySkip(&C[2], &At<RawStdFunction>(self, 0x1b8), nullptr);
    AssignCopySkip(&C[6], &At<RawStdFunction>(self, 0x1d8), reinterpret_cast<const void*>(&sub_140099110));
    const std::uint64_t me = reinterpret_cast<std::uint64_t>(self);
    AssignLambdaSkip(&C[3], me, 0, GB_G(StdFunctionManager, 0x140c1ae08), reinterpret_cast<void*>(&sub_1402d7fa0),
                     nullptr);
    AssignLambdaSkip(&C[4], me, 0, GB_G(StdFunctionManager, 0x140c1ae10), reinterpret_cast<void*>(&sub_1402d7fe0),
                     nullptr);
    AssignLambdaSkip(&C[5], static_cast<std::uint64_t>(color), 0, GB_G(StdFunctionManager, 0x140c1ae18),
                     reinterpret_cast<void*>(&sub_1402d6b00), nullptr);
    AssignLambdaSkip(&C[7], me, 0, GB_G(StdFunctionManager, 0x140c1ae20), reinterpret_cast<void*>(&sub_1402d6f30),
                     nullptr);
    AssignLambdaSkip(&C[8], me, 0, GB_G(StdFunctionManager, 0x140c1ae28), reinterpret_cast<void*>(&sub_1402d6b90),
                     nullptr);
    AssignLambdaSkip(&C[9], me, static_cast<std::uint64_t>(idx), GB_G(StdFunctionManager, 0x140c1ae00),
                     reinterpret_cast<void*>(&sub_1402d80e0), GB_G(void*, 0x140d060c0));
    std::uint64_t local98 = 0;
    AssignLambdaSkip(&C[10], reinterpret_cast<std::uint64_t>(&local98), 0, GB_G(StdFunctionManager, 0x140c1ae30),
                     reinterpret_cast<void*>(&sub_1402d81e0), nullptr);
    AssignLambdaSkip(&C[11], reinterpret_cast<std::uint64_t>(&local98), 0, GB_G(StdFunctionManager, 0x140c1adf8),
                     reinterpret_cast<void*>(&sub_1402d8350), GB_G(void*, 0x140d060a0));

    RawStdFunction* f = sub_1407c2bf0(&C[3], GB_GP(const char, 0x140c19cd3));  // "GetQuickToolInSlot"
    std::int32_t arg = static_cast<std::int32_t>(idx);
    RequireCallable(f);
    const std::int32_t tool = reinterpret_cast<std::int32_t (*)(RawStdFunction*, std::int32_t*)>(f->invoker)(f, &arg);
    f = sub_1407c2bf0(&C[4], GB_GP(const char, 0x140c19ce6));  // "GetItemBoxColorFromItemInfo"
    arg = tool;
    RequireCallable(f);
    reinterpret_cast<void* (*)(RawStdFunction*, std::int32_t*)>(f->invoker)(f, &arg);
    f = sub_1407c2bf0(&C[5], GB_GP(const char, 0x140c19d02));  // "ColorCombine"
    RequireCallable(f);
    std::int32_t v6c = reinterpret_cast<std::int32_t (*)(RawStdFunction*)>(f->invoker)(f);

    PetOut out;
    out.p = nullptr;
    out.i = 0;
    const bool found = static_cast<std::uint8_t>(sub_1407c2cd0(&C[0], &out)) != 0;
    if (!found) return false;
    void* pet = out.p;
    const std::int32_t base = out.i;
    const std::int32_t sidx = static_cast<std::int32_t>(idx);
    if (sidx < 0) {
        // "ToolSelectComponent pet-battle slot index is negative (original reads before the player block)"
        ThrowOutOfRange(GB_GP(const char, 0x140c19d10));
    }

    std::int32_t r13;
    std::int32_t r14;
    std::int32_t r15;
    std::int32_t item_id;  // 0x68
    bool range_branch = true;
    if (sidx > 2) {
        r13 = static_cast<std::int32_t>(sub_140809a20(pet, static_cast<std::uint32_t>(base + 0x16b4)));
        const std::uint32_t t = sub_140809a20(pet, static_cast<std::uint32_t>(base + 0x27c));
        item_id = 0x1e2;
        if (t != 0) {
            r14 = 0;
            r15 = 3;
        } else {
            r14 = 8;
            r15 = 7;
        }
    } else {
        const std::int32_t off = 0x10 + 4 * sidx;
        item_id = static_cast<std::int32_t>(sub_140809a20(pet, static_cast<std::uint32_t>(off + base)));
        r13 = static_cast<std::int32_t>(sub_140809a20(pet, static_cast<std::uint32_t>(off + base + 0x248)));
        f = sub_1407c2bf0(&C[6], GB_GP(const char, 0x140c19d70));  // "GetBattlePetDefList()->GetPetByItemID"
        std::int32_t a94 = item_id;
        RequireCallable(f);
        std::uint8_t* def = static_cast<std::uint8_t*>(
            reinterpret_cast<void* (*)(RawStdFunction*, std::int32_t*)>(f->invoker)(f, &a94));
        if (def == nullptr) {
            // "Original GetPetByItemID returned null (def+0x28 dereference)"
            ThrowRuntimeError(GB_GP(const char, 0x140c19d98));
        }
        r14 = 0;
        r15 = 6;
        if (At<std::int32_t>(def, 0xb4) == 3) {
            r14 = 8;
            r15 = 7;
            range_branch = false;
        }
    }
    if (range_branch && static_cast<std::uint32_t>(r13 + 0x5db) > 0x7ce) {
        r13 = (r13 + 500) / 1000;
    } else {
        if (sub_14073e870(static_cast<std::uint8_t*>(pet) + 4) == 0x2d) {
            r14 = 8;
            r15 = 7;
        }
        r13 = 0;
    }

    const std::uint32_t v58 = sub_140809a20(pet, static_cast<std::uint32_t>(base + 0x16b8));
    f = sub_1407c2bf0(&C[7], GB_GP(const char, 0x140c19dd8));  // "ItemInfoManager::GetItemByIDSafe"
    std::int32_t a94 = item_id;
    RequireCallable(f);
    const std::uint8_t ok =
        static_cast<std::uint8_t>(reinterpret_cast<std::uint64_t (*)(RawStdFunction*, std::int32_t*)>(f->invoker)(f, &a94));
    if (ok == 0) return true;

    if (r13 > 0) {
        r14 = 8;
        r15 = 7;
    }
    RawStdFunction* render = sub_1407c2bf0(&C[9], GB_GP(const char, 0x140c19df9));  // "RenderGUIItem"
    f = sub_1407c2bf0(&C[8], GB_GP(const char, 0x140c19e07));                      // "g_inventoryInfo+4"
    RequireCallable(f);
    const float info4 = reinterpret_cast<float (*)(RawStdFunction*)>(f->invoker)(f);
    std::int32_t v78 = item_id;
    float v7c = X;
    float v80 = Y;
    float v84 = info4;
    std::int32_t v88 = v6c;
    std::int32_t v8c = r15;
    std::int32_t v90 = r13;
    std::int32_t v94 = r14;
    RequireCallable(render);
    reinterpret_cast<void (*)(RawStdFunction*, void*, void*, void*, void*, void*, void*, void*, void*)>(render->invoker)(
        render, &v78, &v7c, &v80, &v84, &v88, &v8c, &v90, &v94);

    if (idx == v58) {
        f = sub_1407c2bf0(&C[10], GB_GP(const char, 0x140c19e20));  // "inv_select frame size (App+0x9b8)"
        RequireCallable(f);
        const std::uint64_t packed = reinterpret_cast<std::uint64_t (*)(RawStdFunction*)>(f->invoker)(f);
        float lo, hi;
        const std::uint32_t lo_bits = static_cast<std::uint32_t>(packed);
        const std::uint32_t hi_bits = static_cast<std::uint32_t>(packed >> 32);
        std::memcpy(&lo, &lo_bits, 4);
        std::memcpy(&hi, &hi_bits, 4);
        const float c32 = GB_G(float, 0x140c1adf0);
        const float chalf = GB_G(float, 0x140c1adc0);
        const float w = (lo - c32) * chalf;
        const float h = (hi - c32) * chalf;
        RequireCallable(&C[8]);
        const float s = reinterpret_cast<float (*)(RawStdFunction*)>(C[8].invoker)(&C[8]);
        const float ws = w * s;
        const float hs = h * s;
        RawStdFunction* anim = sub_1407c2bf0(&C[11], GB_GP(const char, 0x140c19e42));  // "inv_select SurfaceAnim"
        float a8c = X - ws;
        float a90 = Y - hs;
        float a94f = s;
        RequireCallable(anim);
        reinterpret_cast<void (*)(RawStdFunction*, float*, float*, float*)>(anim->invoker)(anim, &a8c, &a90, &a94f);
    }
    return true;
}

}  // namespace

// 0x1402ce610: render the item of quick slot `idx` at the slot entity
// (+0x298 + 8*idx) offset by the Vector2 variant `offset`.
void NativeInventoryMenu_RenderQuickSlot(std::uint8_t* self, std::uint8_t* offset, std::uint32_t idx) {
    void* items = At<void*>(self, 0x2b8);
    if (items == nullptr) return;
    std::uint8_t* inv = At<std::uint8_t*>(self, 0x2c0);
    if (inv == nullptr) return;
    const std::uint64_t id = At<std::uint16_t>(inv, 0x32 + 2 * static_cast<std::uint64_t>(idx));
    {
        const std::uint64_t count = static_cast<std::uint64_t>(
                                        static_cast<std::int64_t>(At<std::uint8_t*>(items, 0x10) - At<std::uint8_t*>(items, 0x8)) >> 3) *
                                    0xaf8af8af8af8af8bULL;
        if (!(id < count)) return;
    }
    std::uint8_t* slot = self + 8 * static_cast<std::uint64_t>(idx);
    Vec2f spos;
    sub_1405faaa0(&spos, At<void*>(slot, 0x298));
    VariantDefault(offset, 3, true);
    const float oy = At<float>(offset, 0x14);
    const float ox = At<float>(offset, 0x10);

    float alpha;
    std::uint32_t color_mod;
    {
        void* ent = At<void*>(slot, 0x298);
        std::uint8_t a94;
        CxxString sa;
        sub_140075c40(&sa, GB_GP(const char, 0x140c19cc4), &a94);  // "alpha"
        StrGuard ga{&sa};
        std::uint8_t* va = static_cast<std::uint8_t*>(sub_1405cfad0(static_cast<std::uint8_t*>(ent) + 0x78, &sa));
        VariantDefault(va, 1, false);
        alpha = At<float>(va, 0x10);
        void* ent2 = At<void*>(slot, 0x298);
        std::uint8_t a98;
        CxxString sc;
        sub_140075c40(&sc, GB_GP(const char, 0x140c19cca), &a98);  // "colorMod"
        StrGuard gc{&sc};
        std::uint8_t* vc = static_cast<std::uint8_t*>(sub_1405cfad0(static_cast<std::uint8_t*>(ent2) + 0x78, &sc));
        VariantDefault(vc, 5, false);
        color_mod = At<std::uint32_t>(vc, 0x10);
    }
    const float Y = spos.y + oy;
    const float X = spos.x + ox;
    const std::uint32_t color = sub_1405c4590(0xffffffffu, color_mod, alpha);

    if (At<void*>(self, 0x188) != nullptr) {
        if (RenderPetSlot(self, idx, X, Y, color)) return;
    }

    void* items2 = At<void*>(self, 0x2b8);
    std::uint8_t* inv2 = At<std::uint8_t*>(self, 0x2c0);
    std::uint8_t* ibegin = At<std::uint8_t*>(items2, 0x8);
    const std::uint64_t count = static_cast<std::uint64_t>(
                                    static_cast<std::int64_t>(At<std::uint8_t*>(items2, 0x10) - ibegin) >> 3) *
                                0xaf8af8af8af8af8bULL;
    if (id >= count) {
        // "vector::_M_range_check: __n (which is %zu) >= this->size() (which is %zu)"
        sub_140b99ad0(GB_GP(const char, 0x140c19e60), id, count);
    }
    const std::uint32_t extra = sub_14083d080(ibegin + id * 0x118);
    const std::uint32_t id32 = static_cast<std::uint32_t>(id);
    std::uint8_t* e = At<std::uint8_t*>(inv2, 0x10);
    std::uint8_t* p = At<std::uint8_t*>(inv2, 0x8);
    while (p != e && static_cast<std::uint32_t>(*reinterpret_cast<std::uint16_t*>(p)) != id32) p += 4;
    std::uint32_t b2 = 0, bit = 0, use_id = 0;
    if (p != e) {
        b2 = p[2];
        bit = p[3] & 1u;
        use_id = id32;
    }
    Vec2f pos{X, Y};
    sub_1402c74d0(At<void*>(self, 0x2b8), use_id, &pos, At<float>(self, 0x2d0), color, extra, bit,
                  At<std::int32_t>(self, 0x31c), b2);
    if (At<std::uint32_t>(self, 0x318) != id32) return;
    if (At<void*>(self, 0x168) == nullptr) sub_140b99cb0();
    if (At<std::int32_t (*)(void*)>(self, 0x170)(self + 0x158) != 0) return;
    Vec2f pos2{X, Y};
    sub_1402cd1c0(self, &pos2);
}

// 0x1402d56e0
void NativeInventoryMenu_SelectQuickItem(std::uint8_t* self, std::uint32_t item, std::uint8_t from_user) {
    if (item == 0) return;
    void* items = At<void*>(self, 0x2b8);
    std::uint8_t* ibegin = At<std::uint8_t*>(items, 0x8);
    std::uint8_t* iend = At<std::uint8_t*>(items, 0x10);
    const std::uint64_t count =
        static_cast<std::uint64_t>(static_cast<std::int64_t>(iend - ibegin) >> 3) * 0xaf8af8af8af8af8bULL;
    if (!(static_cast<std::uint64_t>(item) < count)) return;

    if (item != 0x70 && item != 0x3d4) {
        std::uint8_t* inv = At<std::uint8_t*>(self, 0x2c0);
        if (item == 0x12 || item == 0x20) {
            At<std::int16_t>(inv, 0x32) = static_cast<std::int16_t>(item);
        } else {
            const std::uint32_t t = sub_14073eba0(ibegin + static_cast<std::uint64_t>(item) * 0x118, 4);
            bool skip;
            if (t > 0x40) {
                skip = (t == 0x6b);
            } else if (t > 0x13) {
                skip = ((0x100000020001ULL >> (t - 0x14)) & 1) != 0;
            } else {
                skip = false;
            }
            if (!skip) {
                const std::int32_t it = static_cast<std::int32_t>(item);
                const std::int16_t w0 = At<std::int16_t>(inv, 0x32);
                const std::int16_t w1 = At<std::int16_t>(inv, 0x34);
                const std::int16_t w2 = At<std::int16_t>(inv, 0x36);
                if (it != w0 && it != w1 && it != w2) {
                    const std::int16_t w3 = At<std::int16_t>(inv, 0x38);
                    const std::uint32_t d36 = At<std::uint32_t>(inv, 0x36);
                    if (it != w3) {
                        std::uint64_t slot;
                        if (w1 == 0) {
                            slot = 1;
                        } else if (w2 == 0) {
                            slot = 2;
                        } else if (w3 == 0) {
                            slot = 3;
                        } else {
                            At<std::uint32_t>(inv, 0x34) = d36;
                            At<std::int16_t>(inv, 0x38) = static_cast<std::int16_t>(item);
                            slot = 0;
                        }
                        if (slot != 0) At<std::int16_t>(inv, 0x32 + 2 * slot) = static_cast<std::int16_t>(item);
                    }
                }
            }
        }
    }

    {
        void* am = sub_14030d300();
        CxxString s;
        s.ptr = s.buf;
        std::memcpy(s.buf, "audio/click.wav", 16);
        s.length = 15;
        PlayFn fn = GB_VCALL(void*(void*, CxxString*, std::int32_t, std::int32_t, std::int32_t, std::int32_t),
                             am, 0x20);
        if (reinterpret_cast<void*>(fn) != reinterpret_cast<void*>(&sub_1405c0240)) {
            fn(am, &s, 0, 0, 1, 0);
            if (s.ptr != s.buf) sub_140af1ff0(s.ptr, s.capacity + 1);
        }
    }

    bool special = false;
    if (from_user != 0 && At<std::uint8_t>(self, 0x329) == 0 && At<std::uint32_t>(self, 0x318) == item) {
        if (At<void*>(self, 0x168) == nullptr) sub_140b99cb0();
        if (At<std::int32_t (*)(void*)>(self, 0x170)(self + 0x158) == 0) {
            const std::uint32_t t =
                sub_14073eba0(At<std::uint8_t*>(At<void*>(self, 0x2b8), 0x8) + static_cast<std::uint64_t>(item) * 0x118, 4);
            bool ok;
            if (t == 0x14 || t == 0x6b || item == 0x1164) {
                ok = true;
            } else if (item > 0x1164) {
                if (item > 0x12f6) {
                    ok = false;
                } else if (item <= 0x12eb) {
                    ok = (item & 0xfffffffdu) == 0x1204;
                } else {
                    ok = ((0x555ULL >> (item - 0x12ec)) & 1) != 0;
                }
            } else if (item > 0x1104) {
                ok = item == 0x1162;
            } else if (item > 0x10c9) {
                ok = ((0x500000000000005ULL >> (item - 0x10ca)) & 1) != 0;
            } else {
                ok = item == 0x3d4 || item == 0x704 || item == 0xf2;
            }
            if (ok) special = true;
        }
    }

    if (special) {
        if (sub_1400eeb70() < At<std::uint32_t>(self, 0x468)) return;
        const std::uint32_t now = sub_1400eeb70();
        At<std::uint32_t>(self, 0x468) = now + 0x14d;
        sub_140164b00(At<void*>(self, 0xa8), item);
        std::uint8_t* inv = At<std::uint8_t*>(self, 0x2c0);
        std::uint8_t* e = At<std::uint8_t*>(inv, 0x10);
        std::uint8_t* p = FindWord(At<std::uint8_t*>(inv, 0x8), e, 0x12);
        if (p != e) {
            At<std::int16_t>(inv, 0x32) = 0x12;
            At<std::int32_t>(self, 0x490) += 1;
            sub_140164b00(At<void*>(self, 0x90), 0x12);
            At<std::uint32_t>(self, 0x318) = 0x12;
            return;
        }
    }

    At<std::int32_t>(self, 0x490) += 1;
    sub_140164b00(At<void*>(self, 0x90), item);
    void* p78 = At<void*>(self, 0x78);
    At<std::uint32_t>(self, 0x318) = item;
    sub_140164b00(p78, item);
}

// 0x1402d5b40
void NativeInventoryMenu_QuickSlotPressed(std::uint8_t* self, std::uint32_t idx) {
    if (At<void*>(self, 0x188) != nullptr) {
        if (RunPetBattle(self, idx)) return;
    }

    std::uint8_t* inv = At<std::uint8_t*>(self, 0x2c0);
    std::uint32_t item = At<std::uint16_t>(inv, 0x32 + 2 * static_cast<std::uint64_t>(idx));
    std::uint8_t* e = At<std::uint8_t*>(inv, 0x10);
    std::uint8_t* b = At<std::uint8_t*>(inv, 0x8);
    bool done = false;
    if (b != e) {
        std::uint8_t* p32 = FindWord(b, e, 0x20);
        std::uint8_t* p18 = FindWord(b, e, 0x12);
        if (At<std::uint32_t>(self, 0x318) == item && idx == 0) {
            if (p18 != e && item == 0x20) {
                sub_1405ee060(At<void*>(self, 0x298), GB_G(float, 0x140c1af10), 0, 100);
                item = 0x12;
                done = true;
            } else if (p32 != e && item == 0x12) {
                sub_1405ee060(At<void*>(self, 0x298), GB_G(float, 0x140c1af10), 0, 100);
                item = 0x20;
                done = true;
            }
        }
    }

    if (!done) {
        bool layout;
        if (item != 0) {
            layout = (item != 0x12) & (item != 0x20);
            sub_1405ee060(At<void*>(self, 0x298 + 8 * static_cast<std::uint64_t>(idx)), GB_G(float, 0x140c1af10), 0,
                          100);
        } else {
            void* am = sub_14030d300();
            PlayFn fn = GB_VCALL(void*(void*, CxxString*, std::int32_t, std::int32_t, std::int32_t, std::int32_t),
                                 am, 0x20);
            std::int32_t alloc_dummy;
            CxxString s;
            sub_140075c40(&s, GB_GP(const char, 0x140c1a151), &alloc_dummy);  // "audio/click.wav"
            StrGuard sg{&s};
            if (reinterpret_cast<void*>(fn) != reinterpret_cast<void*>(&sub_1405c0240)) fn(am, &s, 0, 0, 1, 0);
            layout = true;
        }
        if (layout) {
            const float k = GB_G(float, 0x140c1adc0) * At<float>(self, 0x2d8);
            Vec2f pos;
            sub_1402ce080(&pos, self, idx);
            Vec2f v;
            v.x = pos.x;
            v.y = pos.y - k;
            sub_1402d2540(self, item, &v);
        }
    }
    sub_1402d56e0(self, item, 0);
}

}  // namespace gt::inventory

GB_HOOK(0x1402d56e0, gt::inventory::NativeInventoryMenu_SelectQuickItem)
GB_HOOK(0x1402d5b40, gt::inventory::NativeInventoryMenu_QuickSlotPressed)
GB_HOOK(0x1402d2540, gt::inventory::NativeInventoryMenu_ShowItemLabel)
GB_HOOK(0x1402cfcd0, gt::inventory::ItemRender_OnAdd)
GB_HOOK(0x1402d0c10, gt::inventory::NativeInventoryMenu_Update)
GB_HOOK(0x1402ce610, gt::inventory::NativeInventoryMenu_RenderQuickSlot)
