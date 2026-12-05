// Batch gt-0209 (index 208): gt-app functions 0x1402ce610 .. 0x1402d6ca0,
// NativeInventoryMenu (typeinfo names of its Build / PetQuickRender /
// PetQuickTouch lambdas are referenced by the std::function managers below).
// Translated from the original disassembly (out/cache/text.dis) with the
// ida-full Hex-Rays output as a guide.
//
//   0x1402d0690  resize the item grid: row count from the item vector
//                (+0x2c0), select tab 18 if the current one is missing,
//                then refresh the scroll entity (+0x278)
//   0x1402d1860  "OnRender" on entity +0x260 with VariantList(Vec2(0,0)), "pos2d"
//   0x1402d1c40  "OnRender" on entity +0x268 with VariantList(Vec2(0,0)), "pos2d"
//   0x1402d2020  create an item entity (name) with an "ItemRender" component
//   0x1402d2230  lambda invoker: forwards to the global game object (+0x810)
//   0x1402d22b0  lambda invoker: forwards (byte, uint, ptr) to 0x14000e630
//   0x1402d2350  reset: bar height, 12 drag slots, delete entities +0x260/+0x268
//   0x1402d4f40  init: store parameters, layout, "defaultInventoryHeight"
//   0x1402d53d0  finish a pending drag: clamp the panel position, update
//                "TouchDrag", store "defaultInventoryHeight"
//   0x1402d68a0 .. 0x1402d6ca0  std::function managers / invokers of the
//                NativeInventoryMenu lambdas
//
// Every std::string is handled like the original inline code; out-of-line
// libstdc++ members bind to the ORIGINAL instances.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_inventory.hpp>

using gt::inventory::CxxString;
using gt::inventory::Vec2f;

// ---- original libstdc++ / runtime ------------------------------------------
extern "C" char* sub_140ad2550(CxxString* self, std::uint64_t* capacity, std::uint64_t old_capacity);  // _M_create
extern "C" void sub_140acf650(CxxString* self);                                                        // _M_dispose
extern "C" void sub_140ad2440(CxxString* self, const CxxString* other);                               // _M_assign
extern "C" void* sub_1400883a0(CxxString* self, const char* p, std::uint64_t n);                      // _M_construct
extern "C" void sub_140075c40(CxxString* out, const char* s, void* alloc);                             // string(const char*)
extern "C" void sub_140af1ff0(void* p, std::uint64_t size);                                            // operator delete(void*, size_t)
extern "C" void* sub_140af2030(std::uint64_t size);                                                    // operator new(size_t)
extern "C" void sub_140ae6730(void* node, void* list);                                                 // _List_node_base::_M_hook

// ---- original game / engine functions ----------------------------------------
extern "C" void sub_140088ca0(void* sig, void* variant);                       // Variant onChanged signal
extern "C" void sub_140622750(void* variant);                                  // Variant::~Variant
extern "C" void sub_1405ec2b0(void* entity, CxxString* name, void* vlist, CxxString* name2);
extern "C" void sub_1400111d0(void* game);                                     // ctor of the 0x115f0-byte global
extern "C" std::uint64_t sub_1405d58c0(void* p, void* a2, std::uint32_t a3);
extern "C" std::uint64_t sub_14000e630(void* game, std::uint32_t b, std::uint32_t u, void* p);
extern "C" Vec2f* sub_1405faaa0(Vec2f* out, void* entity);
extern "C" Vec2f* sub_1405fa930(Vec2f* out, void* entity);
extern "C" void sub_1405fab70(void* entity, const void* v);
extern "C" void sub_1405faa00(void* entity, const void* v);
extern "C" void sub_1405f0550(void* entity);                                   // Entity::~Entity
extern "C" void sub_1405ea620(void* entity, CxxString* name);                  // Entity::Entity(string)
extern "C" void sub_1405eb320(void* component);                                // EntityComponent::EntityComponent
extern "C" void sub_1405ed160(void* component);                                // EntityComponent::~EntityComponent
extern "C" void sub_1405e92c0(void* entity, void* component);                  // AddComponent
extern "C" void* sub_1405e98f0(void* entity, CxxString* name);                 // GetComponentByName
extern "C" void* sub_1405cfad0(void* vardb, CxxString* name);                  // VariantDB::GetVar
extern "C" void* sub_1405cf700(void* vardb, CxxString* name, void* def);       // VariantDB::GetVarWithDefault
extern "C" void sub_140089660(void* p);
extern "C" std::uint32_t sub_1400eeb70();
extern "C" void sub_1402ce2b0(void* self, std::uint32_t flag);
extern "C" std::uint32_t sub_140621c50();
extern "C" std::uint32_t sub_1405c3b10();
extern "C" void* sub_14078a120(void* out, std::int32_t w, std::int32_t h, std::uint32_t rot, std::uint32_t flag);
extern "C" void sub_1402d2350(void* self);
extern "C" void sub_1402d2c60(void* self);
extern "C" void sub_1405eea60(void* entity, CxxString* name, const void* v, std::uint32_t ms,
                              std::uint32_t a5, std::uint32_t a6);
extern "C" void sub_1405f22e0(void* vlist);
extern "C" void sub_1405f56d0(void* out, void* entity);
extern "C" void sub_1405f5300(void* entity, void* v);
extern "C" void sub_140164b00(void* p, std::uint32_t id);

namespace gt::inventory {

namespace {

template <class T>
inline T& At(const void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}
inline std::uint8_t* P8(const void* base, std::uintptr_t off) {
    return reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(base) + off);
}

// layout: Proton Variant (0x48 bytes).
struct ProtonVariant {
    std::int32_t type;            // +0x00  (1 = FLOAT, 3 = VECTOR2, 6 = ENTITY)
    std::uint8_t unknown_04[4];
    void* pvoid;                  // +0x08
    std::uint8_t var[16];         // +0x10
    CxxString str;                // +0x20
    void* sig;                    // +0x40  boost::signal* onChanged
};
static_assert(offsetof(ProtonVariant, pvoid) == 0x08);
static_assert(offsetof(ProtonVariant, var) == 0x10);
static_assert(offsetof(ProtonVariant, str) == 0x20);
static_assert(offsetof(ProtonVariant, sig) == 0x40);
static_assert(sizeof(ProtonVariant) == 0x48);

inline void VariantChanged(ProtonVariant* v) {
    if (v->sig != nullptr) sub_140088ca0(At<void*>(v->sig, 8), v);
}

struct StrGuard {
    CxxString* s;
    ~StrGuard() { sub_140acf650(s); }
};

// operator delete(p, size) on unwinding while armed.
struct MemGuard {
    void* p;
    std::uint64_t size;
    bool armed;
    ~MemGuard() {
        if (armed) sub_140af1ff0(p, size);
    }
};

inline void StrInitN(CxxString* s, const char* text, std::uint64_t n) {
    s->ptr = s->buf;
    if (n > 0xF) {
        std::uint64_t cap = n;
        char* p = sub_140ad2550(s, &cap, 0);
        s->ptr = p;
        s->capacity = cap;
        std::memcpy(p, text, n);
        n = cap;
    } else {
        std::memcpy(s->buf, text, n);
    }
    s->ptr[n] = 0;
    s->length = n;
}

inline std::int32_t ScreenW() { return *GB_G(std::int32_t*, 0x140d099a0); }
inline std::int32_t ScreenH() { return *GB_G(std::int32_t*, 0x140d099b0); }

// VariantList: 8 default-constructed Variants (0x240 bytes).
inline void VariantListInit(std::uint8_t* base) {
    for (int i = 0; i < 8; ++i) {
        ProtonVariant* v = reinterpret_cast<ProtonVariant*>(base + 0x48 * i);
        v->str.ptr = v->str.buf;
        v->str.length = 0;
        v->str.buf[0] = 0;
        v->sig = nullptr;
        v->type = 0;
    }
}
inline void VariantListDestroy(std::uint8_t* base) {
    for (int i = 7; i >= 0; --i) sub_140622750(base + 0x48 * i);
}
struct VariantListGuard {
    std::uint8_t* base;
    ~VariantListGuard() { VariantListDestroy(base); }
};
struct VariantGuard {
    void* v;
    ~VariantGuard() { sub_140622750(v); }
};

// Variant::operator=(const Variant&)
inline void VariantAssign(ProtonVariant* dst, const ProtonVariant* src) {
    dst->type = src->type;
    dst->pvoid = src->pvoid;
    std::memcpy(dst->var, src->var, 16);
    sub_140ad2440(&dst->str, &src->str);
    VariantChanged(dst);
}

// The lazily created global game object (0x115f0 bytes), reached through the
// original .refptr slot 0x140d04b70.
inline void* GameObject() {
    void* g = **GB_GP(void**, 0x140d04b70);
    if (g == nullptr) {
        g = sub_140af2030(0x115f0);
        MemGuard mg{g, 0x115f0, true};
        sub_1400111d0(g);
        mg.armed = false;
        **GB_GP(void**, 0x140d04b70) = g;
    }
    return g;
}

// Common body of 0x1402d1860 / 0x1402d1c40.
void CallOnRenderPos2d(void* target) {
    alignas(16) std::uint8_t vl[0x240];
    alignas(16) ProtonVariant tmp;
    // Variant(CL_Vec2f(0, 0)); +0x08 and +0x18 are not written by the
    // original (stack contents).
    tmp.str.ptr = tmp.str.buf;
    tmp.str.length = 0;
    tmp.str.buf[0] = 0;
    tmp.sig = nullptr;
    tmp.type = 3;
    At<std::uint64_t>(tmp.var, 0) = 0;
    VariantListInit(vl);
    VariantListGuard g{vl};
    {
        VariantGuard tg{&tmp};
        VariantAssign(reinterpret_cast<ProtonVariant*>(vl), &tmp);
    }
    CxxString pos2d;
    StrInitN(&pos2d, "pos2d", 5);
    StrGuard g1{&pos2d};
    CxxString on_render;
    StrInitN(&on_render, "OnRender", 8);
    StrGuard g2{&on_render};
    sub_1405ec2b0(target, &on_render, vl, &pos2d);
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x1402d0690: resize the item grid entity (+0x280) and refresh +0x278.
void NativeInventoryMenu_UpdateGridSize(void* self) {
    if (At<void*>(self, 0x280) == nullptr) return;
    void* vec = At<void*>(self, 0x2c0);
    if (vec == nullptr) return;
    std::uint8_t* end = At<std::uint8_t*>(vec, 0x10);
    std::uint8_t* begin = At<std::uint8_t*>(vec, 0x8);
    std::int64_t count;
    if (end == begin) {
        count = 0;
    } else {
        std::int32_t cur = At<std::int32_t>(self, 0x318);
        std::uint8_t* it = begin;
        while (it != end && static_cast<std::int32_t>(At<std::int16_t>(it, 0)) != cur) it += 4;
        if (it == end) {
            std::uint8_t* it2 = begin;
            while (it2 != end && At<std::int16_t>(it2, 0) != 0x12) it2 += 4;
            if (it2 != end) {
                sub_140164b00(At<void*>(self, 0x90), 0x12);
                vec = At<void*>(self, 0x2c0);
                At<std::int32_t>(self, 0x318) = 0x12;
                end = At<std::uint8_t*>(vec, 0x10);
                begin = At<std::uint8_t*>(vec, 0x8);
            }
        }
        count = (end - begin) >> 2;
    }
    std::uint64_t n = At<std::uint32_t>(vec, 0x4);
    std::int32_t cols = At<std::int32_t>(self, 0x314);
    float s2d4 = At<float>(self, 0x2d4);
    float cell = At<float>(self, 0x2d8) + s2d4;
    if (n < static_cast<std::uint64_t>(count)) n = static_cast<std::uint64_t>(count);
    std::uint64_t rows = n / static_cast<std::uint64_t>(static_cast<std::int64_t>(cols)) + 1;
    Vec2f size;
    size.x = static_cast<float>(cols) * cell;
    size.y = static_cast<float>(static_cast<std::int64_t>(rows)) * cell + s2d4;

    alignas(16) std::uint8_t vl[0x240];
    alignas(16) ProtonVariant tmp;
    std::memcpy(vl, &size, sizeof(size));  // vl[0x00..0x08] holds the size first
    sub_1405faa00(At<void*>(self, 0x280), vl);

    // Variant(Entity*) (type 6); +0x10..+0x20 are not written (stack contents).
    tmp.str.ptr = tmp.str.buf;
    tmp.str.length = 0;
    tmp.str.buf[0] = 0;
    tmp.sig = nullptr;
    tmp.type = 6;
    tmp.pvoid = At<void*>(self, 0x278);
    VariantListInit(vl);
    VariantListGuard g{vl};
    {
        VariantGuard tg{&tmp};
        VariantAssign(reinterpret_cast<ProtonVariant*>(vl), &tmp);
    }
    sub_1405f22e0(vl);
    sub_1405f56d0(&tmp, At<void*>(self, 0x278));
    sub_1405f5300(At<void*>(self, 0x278), &tmp);
}

// ---------------------------------------------------------------------------
// 0x1402d1860
void NativeInventoryMenu_RenderEntity260(void* self) {
    if (At<void*>(self, 0x260) == nullptr) return;
    CallOnRenderPos2d(At<void*>(self, 0x260));
}

// 0x1402d1c40
void NativeInventoryMenu_RenderEntity268(void* self) {
    if (At<void*>(self, 0x268) == nullptr) return;
    CallOnRenderPos2d(At<void*>(self, 0x268));
}

// ---------------------------------------------------------------------------
// 0x1402d2020: create an item entity named (name, len) under self's child
// list and attach an "ItemRender" component.  Returns nullptr when index is
// out of range of the 0x118-byte item vector of `items`.
void* NativeInventoryMenu_CreateItemEntity(void* self, const char* name, std::uint64_t len, void* items,
                                           std::uint32_t index, const void* pos, std::uint8_t flag) {
    std::int64_t diff = At<std::int64_t>(items, 0x10) - At<std::int64_t>(items, 0x8);
    std::uint64_t count = static_cast<std::uint64_t>(diff >> 3) * 0xaf8af8af8af8af8bull;
    if (static_cast<std::uint64_t>(index) >= count) return nullptr;

    void* entity = sub_140af2030(0xf8);
    CxxString tmp;
    tmp.ptr = tmp.buf;
    {
        MemGuard mg{entity, 0xf8, true};
        sub_1400883a0(&tmp, name, len);
        StrGuard sg{&tmp};
        sub_1405ea620(entity, &tmp);
        mg.armed = false;
        At<void*>(entity, 0xd0) = self;
        void* node = sub_140af2030(0x18);
        At<void*>(node, 0x10) = entity;
        sub_140ae6730(node, P8(self, 0x48));
        ++At<std::uint64_t>(self, 0x58);
    }
    sub_1405fab70(entity, pos);

    void* comp = sub_140af2030(0xb0);
    {
        MemGuard mg{comp, 0xb0, true};
        sub_1405eb320(comp);
        mg.armed = false;
    }
    At<void*>(comp, 0x98) = items;
    At<void*>(comp, 0x0) = GB_GP(void, 0x140c1ad10);
    At<std::uint32_t>(comp, 0xa8) = 0;
    At<std::uint32_t>(comp, 0xa0) = index;
    At<std::uint8_t>(comp, 0xa4) = flag;
    StrInitN(&tmp, "ItemRender", 10);
    {
        struct CompGuard {
            void* c;
            CxxString* s;
            bool armed;
            ~CompGuard() {
                if (!armed) return;
                sub_140acf650(s);
                sub_1405ed160(c);
                sub_140af1ff0(c, 0xb0);
            }
        } cg{comp, &tmp, true};
        sub_140ad2440(static_cast<CxxString*>(static_cast<void*>(P8(comp, 0x18))), &tmp);
        cg.armed = false;
    }
    sub_140acf650(&tmp);
    sub_1405e92c0(entity, comp);
    return entity;
}

// ---------------------------------------------------------------------------
// 0x1402d2230: lambda invoker forwarding to (game + 0x810).
std::uint64_t NativeInventoryMenu_InvokeGame810(void* functor, void* arg) {
    (void)functor;
    void* g = GameObject();
    return sub_1405d58c0(P8(g, 0x810), arg, 0);
}

// 0x1402d22b0: lambda invoker forwarding (bool, uint, ptr) to 0x14000e630.
std::uint64_t NativeInventoryMenu_InvokeGameE630(void* functor, const std::uint8_t* b, const std::uint32_t* u,
                                                 void* p) {
    (void)functor;
    std::uint32_t uv = *u;
    std::uint32_t bv = *b;
    void* g = GameObject();
    return sub_14000e630(g, bv, uv, p);
}

// ---------------------------------------------------------------------------
// 0x1402d2350: reset the menu state.
void NativeInventoryMenu_Reset(void* self) {
    void* e = At<void*>(self, 0x290);
    if (e != nullptr) {
        Vec2f v;
        sub_1405faaa0(&v, e);
        float h = v.y;
        for (void* it = At<void*>(At<void*>(self, 0x290), 0xd0); it != nullptr;) {
            sub_1405faaa0(&v, it);
            it = At<void*>(it, 0xd0);
            h = h + v.y;
        }
        At<float>(self, 0x258) = h;
    }
    std::uint64_t off = 0;
    for (std::uint8_t* slot = P8(self, 0x348); slot != P8(self, 0x468); slot += 0x18, off += 0x28) {
        void* p = At<void*>(slot, 0x10);
        if (p != nullptr) {
            void* g = GameObject();
            std::uint8_t* rec = At<std::uint8_t*>(g, 0x9b8) + off;
            if (rec[0] != 0 && p == At<void*>(rec, 0x18)) {
                At<void*>(rec, 0x18) = nullptr;
                rec[0] = 0;
            }
        }
        slot[0] = 0;
        At<std::int32_t>(slot, 0x4) = -1;
        At<void*>(slot, 0x8) = nullptr;
        At<void*>(slot, 0x10) = nullptr;
    }
    void* b = At<void*>(self, 0x268);
    At<void*>(self, 0x268) = nullptr;
    if (b != nullptr) {
        sub_1405f0550(b);
        sub_140af1ff0(b, 0xf8);
    }
    void* a = At<void*>(self, 0x260);
    At<void*>(self, 0x260) = nullptr;
    if (a != nullptr) {
        sub_1405f0550(a);
        sub_140af1ff0(a, 0xf8);
    }
    At<void*>(self, 0x290) = nullptr;
    At<std::uint8_t>(self, 0x329) = 0;
    At<std::uint8_t>(self, 0x470) = 0;
    std::memset(P8(self, 0x270), 0, 0x20);
    std::memset(P8(self, 0x298), 0, 0x20);
}

// ---------------------------------------------------------------------------
// 0x1402d4f40: initialise the menu.
void NativeInventoryMenu_Init(void* self, void* a2, void* a3, std::int32_t a4, void* vardb) {
    sub_1402d2350(self);
    At<void*>(self, 0x2b8) = a2;
    At<std::int32_t>(self, 0x318) = a4;
    At<void*>(self, 0x2c0) = a3;
    At<void*>(self, 0x2c8) = vardb;
    std::uint32_t desktop = static_cast<std::uint8_t>(sub_140621c50());
    std::uint32_t rot = sub_1405c3b10();
    alignas(16) std::uint8_t layout[0x48];
    sub_14078a120(layout, ScreenW(), ScreenH(), rot, desktop);
    void* db = At<void*>(self, 0x2c8);
    std::memcpy(P8(self, 0x2d0), layout, 0x48);
    At<float>(self, 0x324) = static_cast<float>(ScreenH()) - At<float>(self, 0x2e4);
    if (db != nullptr) {
        ProtonVariant* var;
        {
            CxxString key;
            StrInitN(&key, "defaultInventoryHeight", 22);
            StrGuard kg{&key};
            var = static_cast<ProtonVariant*>(sub_1405cfad0(db, &key));
        }
        if (var->type == 0) {
            alignas(16) ProtonVariant def;
            void* db2 = At<void*>(self, 0x2c8);
            def.str.ptr = def.str.buf;
            def.str.buf[0] = 0;
            def.str.length = 0;
            def.sig = nullptr;
            def.type = 1;
            At<float>(def.var, 0) = At<float>(self, 0x324);
            {
                VariantGuard dg{&def};
                CxxString name;
                std::uint8_t alloc;
                sub_140075c40(&name, GB_GP(const char, 0x140c1a11c), &alloc);  // "defaultInvHeight"
                StrGuard ng{&name};
                ProtonVariant* old = static_cast<ProtonVariant*>(sub_1405cf700(db2, &name, &def));
                float x;
                if (old->type == 0) {
                    old->type = 1;
                    At<float>(old->var, 0) = 0.0f;
                    if (old->sig != nullptr) {
                        sub_140088ca0(At<void*>(old->sig, 8), old);
                        x = At<float>(old->var, 0);
                    } else {
                        x = 0.0f;
                    }
                } else {
                    x = At<float>(old->var, 0);
                }
                var->type = 1;
                At<float>(var->var, 0) = x;
                VariantChanged(var);
            }
            if (var->type == 0) {
                var->type = 1;
                At<float>(var->var, 0) = 0.0f;
                if (var->sig == nullptr) {
                    At<float>(self, 0x324) = 0.0f;
                    goto done_height;
                }
                sub_140088ca0(At<void*>(var->sig, 8), var);
            }
        }
        At<float>(self, 0x324) = At<float>(var->var, 0);
    }
done_height:
    At<std::uint8_t>(self, 0x328) = 0;
    sub_1402d2c60(self);
    if (At<void*>(self, 0x2c8) == nullptr) return;
    {
        float top = At<float>(self, 0x2e4) + At<float>(self, 0x2f4);
        Vec2f p;
        p.x = 0.0f;
        p.y = static_cast<float>(ScreenH()) - top;
        sub_1405fab70(At<void*>(self, 0x270), &p);
    }
    if (At<void*>(self, 0x60) != nullptr) {
        std::uint8_t b1 = 1;
        std::uint8_t b0 = 0;
        At<void (*)(void*, std::uint8_t*, std::uint8_t*)>(self, 0x68)(P8(self, 0x50), &b1, &b0);
    } else {
        void* e = At<void*>(self, 0x270);
        float h = static_cast<float>(ScreenH());
        float m = At<float>(self, 0x324);
        Vec2f p;
        p.x = 0.0f;
        p.y = (h < m) ? h : m;  // minss
        CxxString name;
        StrInitN(&name, "pos2d", 5);
        StrGuard ng{&name};
        sub_1405eea60(e, &name, &p, 500, 1, 0);
    }
}

// ---------------------------------------------------------------------------
// 0x1402d53d0: finish a pending drag (+0x470).
void NativeInventoryMenu_FinishDrag(void* self) {
    if (At<std::uint8_t>(self, 0x470) == 0) return;
    void* e = At<void*>(self, 0x270);
    At<std::uint8_t>(self, 0x470) = 0;
    Vec2f v;
    float cur;
    if (e != nullptr) {
        sub_1405faaa0(&v, e);
        cur = v.y;
    } else {
        cur = 0.0f;
    }
    sub_1405fa930(&v, At<void*>(self, 0x288));
    float h = static_cast<float>(ScreenH());
    float s2e4 = At<float>(self, 0x2e4);
    float sy = v.y;
    float t = h - (At<float>(self, 0x2f4) + s2e4);
    float off;
    if (sy + t > cur) {
        off = t - cur;
    } else {
        off = 0.0f;
    }
    if (cur > h - sy) {
        off = (h - cur) + GB_G(float, 0x140c1ae90) * sy;
    }
    float h2 = h - s2e4;
    if (cur > h2 - sy) {
        if (sy + h2 > cur) off = h2 - cur;
    }
    off = off + cur;
    Vec2f p;
    p.x = 0.0f;
    p.y = off;
    sub_1405fab70(At<void*>(self, 0x270), &p);
    void* comp;
    {
        CxxString name;
        StrInitN(&name, "TouchDrag", 9);
        StrGuard ng{&name};
        comp = sub_1405e98f0(At<void*>(self, 0x288), &name);
    }
    float nx = 0.0f + At<float>(comp, 0xe0);
    float ny = static_cast<float>(-static_cast<double>(off - cur)) + At<float>(comp, 0xe4);
    At<float>(comp, 0xe0) = nx;
    At<float>(comp, 0xe4) = ny;
    void* db = At<void*>(self, 0x2c8);
    At<float>(self, 0x324) = off;
    if (db != nullptr) {
        {
            CxxString key;
            StrInitN(&key, "defaultInventoryHeight", 22);
            StrGuard kg{&key};
            ProtonVariant* var = static_cast<ProtonVariant*>(sub_1405cfad0(db, &key));
            float val = At<float>(self, 0x324);
            var->type = 1;
            At<float>(var->var, 0) = val;
            VariantChanged(var);
        }
        sub_140089660(At<void*>(self, 0x128));
    }
    if (sub_1400eeb70() - At<std::uint32_t>(self, 0x46c) <= 0x95u) {
        sub_1402ce2b0(self, static_cast<std::uint8_t>(At<std::uint8_t>(self, 0x341) ^ 1));
    }
}

// ---------------------------------------------------------------------------
// std::function plumbing of the NativeInventoryMenu lambdas.
// _M_manager(dest, src, op): 0 = __get_type_info, 1 = __get_functor_ptr,
// 2 = __clone_functor (locally stored functors only), others: nothing.

// Screen width / height getters (_M_invoke of empty lambdas).
std::int32_t Lambda_ScreenW(const void*) { return *GB_G(std::int32_t*, 0x140d099a0); }
std::int32_t Lambda_ScreenH(const void*) { return *GB_G(std::int32_t*, 0x140d099b0); }
std::int32_t Lambda_ReturnOne(const void*) { return 1; }

namespace {
// Manager of an empty lambda (no clone step).
template <std::uint64_t TI>
std::uint64_t ManagerEmpty(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, TI);
        return 0;
    }
    if (op == 1) *dest = src;
    return 0;
}
// Manager of an 8-byte locally stored lambda.
template <std::uint64_t TI>
std::uint64_t ManagerLocal8(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, TI);
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}
}  // namespace

std::uint64_t Build_L1_Manager(void** d, void* s, std::int32_t op) { return ManagerEmpty<0x140c1bc90>(d, s, op); }
std::uint64_t Build_L2_Manager(void** d, void* s, std::int32_t op) { return ManagerEmpty<0x140c1bc80>(d, s, op); }
std::uint64_t Build_L3_Manager(void** d, void* s, std::int32_t op) { return ManagerEmpty<0x140c1bc70>(d, s, op); }
std::uint64_t Build_L4_Manager(void** d, void* s, std::int32_t op) { return ManagerEmpty<0x140c1bc60>(d, s, op); }
std::uint64_t Build_L5_Manager(void** d, void* s, std::int32_t op) { return ManagerEmpty<0x140c1bc50>(d, s, op); }
std::uint64_t Build_L6_Manager(void** d, void* s, std::int32_t op) { return ManagerEmpty<0x140c1bc40>(d, s, op); }
std::uint64_t Build_L7_Manager(void** d, void* s, std::int32_t op) { return ManagerEmpty<0x140c1bc30>(d, s, op); }
std::uint64_t Build_L8_Manager(void** d, void** s, std::int32_t op) { return ManagerLocal8<0x140c1bc20>(d, s, op); }
std::uint64_t PetQuickRender_LInt1_Manager(void** d, void** s, std::int32_t op) {
    return ManagerLocal8<0x140c1bc10>(d, s, op);
}
std::uint64_t PetQuickRender_LUInt1_Manager(void** d, void** s, std::int32_t op) {
    return ManagerLocal8<0x140c1bc00>(d, s, op);
}
std::uint64_t PetQuickRender_LInt2_Manager(void** d, void** s, std::int32_t op) {
    return ManagerLocal8<0x140c1bbe0>(d, s, op);
}
std::uint64_t PetQuickRender_LVoid2_Manager(void** d, void** s, std::int32_t op) {
    return ManagerLocal8<0x140c1bbd0>(d, s, op);
}
std::uint64_t PetQuickRender_LVoid3_Manager(void** d, void** s, std::int32_t op) {
    return ManagerLocal8<0x140c1bbc0>(d, s, op);
}

// 0x1402d6b00: _M_invoke of PetQuickRender lambda(void)#1 (captures a uint).
std::uint32_t PetQuickRender_LVoid1_Invoke(const std::uint32_t* functor) { return *functor; }

// 0x1402d6b10: its manager (4-byte local functor).
std::uint64_t PetQuickRender_LVoid1_Manager(void** dest, std::uint32_t* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c1bbf0);
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *reinterpret_cast<std::uint32_t*>(dest) = *src;
    }
    return 0;
}

// 0x1402d6b90: _M_invoke of a lambda capturing `this`: float at this+0x2d0.
float Lambda_LayoutValue2d0(void* const* functor) { return At<float>(*functor, 0x2d0); }

namespace {
// Manager of a 16-byte locally stored lambda.
std::uint64_t ManagerLocal16(void** dest, std::uint8_t* src, std::int32_t op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return 0;
    }
    if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::memcpy(dest, src, 16);
    }
    return 0;
}
}  // namespace

// 0x1402d6be0: typeinfo pointer read through the .refptr slot 0x140d07590.
std::uint64_t Lambda16_D07590_Manager(void** d, std::uint8_t* s, std::int32_t op) {
    if (op == 0) {
        *d = GB_G(void*, 0x140d07590);
        return 0;
    }
    return ManagerLocal16(d, s, op, nullptr);
}

// 0x1402d6c60: typeinfo pointer read through the .refptr slot 0x140d07580.
std::uint64_t Lambda8_D07580_Manager(void** d, void** s, std::int32_t op) {
    if (op == 0) {
        *d = GB_G(void*, 0x140d07580);
        return 0;
    }
    if (op == 1) {
        *d = s;
    } else if (op == 2) {
        *d = *s;
    }
    return 0;
}

// 0x1402d6ca0: PetQuickTouch(unsigned int)::{lambda(float,int,int)#1} manager.
std::uint64_t PetQuickTouch_L1_Manager(void** d, std::uint8_t* s, std::int32_t op) {
    return ManagerLocal16(d, s, op, GB_GP(void, 0x140c1bbb0));
}

}  // namespace gt::inventory

GB_HOOK(0x1402d0690, gt::inventory::NativeInventoryMenu_UpdateGridSize)
GB_HOOK(0x1402d1860, gt::inventory::NativeInventoryMenu_RenderEntity260)
GB_HOOK(0x1402d1c40, gt::inventory::NativeInventoryMenu_RenderEntity268)
GB_HOOK(0x1402d2020, gt::inventory::NativeInventoryMenu_CreateItemEntity)
GB_HOOK(0x1402d2230, gt::inventory::NativeInventoryMenu_InvokeGame810)
GB_HOOK(0x1402d22b0, gt::inventory::NativeInventoryMenu_InvokeGameE630)
GB_HOOK(0x1402d2350, gt::inventory::NativeInventoryMenu_Reset)
GB_HOOK(0x1402d4f40, gt::inventory::NativeInventoryMenu_Init)
GB_HOOK(0x1402d53d0, gt::inventory::NativeInventoryMenu_FinishDrag)
GB_HOOK(0x1402d68a0, gt::inventory::Lambda_ScreenW)
GB_HOOK(0x1402d68b0, gt::inventory::Build_L1_Manager)
GB_HOOK(0x1402d68e0, gt::inventory::Lambda_ScreenH)
GB_HOOK(0x1402d68f0, gt::inventory::Build_L2_Manager)
GB_HOOK(0x1402d6920, gt::inventory::Lambda_ReturnOne)
GB_HOOK(0x1402d6930, gt::inventory::Build_L3_Manager)
GB_HOOK(0x1402d6960, gt::inventory::Build_L4_Manager)
GB_HOOK(0x1402d6990, gt::inventory::Build_L5_Manager)
GB_HOOK(0x1402d69c0, gt::inventory::Lambda_ReturnOne)
GB_HOOK(0x1402d69d0, gt::inventory::Build_L6_Manager)
GB_HOOK(0x1402d6a00, gt::inventory::Lambda_ScreenW)
GB_HOOK(0x1402d6a10, gt::inventory::Build_L7_Manager)
GB_HOOK(0x1402d6a40, gt::inventory::Build_L8_Manager)
GB_HOOK(0x1402d6a80, gt::inventory::PetQuickRender_LInt1_Manager)
GB_HOOK(0x1402d6ac0, gt::inventory::PetQuickRender_LUInt1_Manager)
// 0x1402d6b00 not hooked: 3-byte entry (build.py --check: cannot patch)
GB_HOOK(0x1402d6b10, gt::inventory::PetQuickRender_LVoid1_Manager)
GB_HOOK(0x1402d6b50, gt::inventory::PetQuickRender_LInt2_Manager)
GB_HOOK(0x1402d6b90, gt::inventory::Lambda_LayoutValue2d0)
GB_HOOK(0x1402d6ba0, gt::inventory::PetQuickRender_LVoid2_Manager)
GB_HOOK(0x1402d6be0, gt::inventory::Lambda16_D07590_Manager)
GB_HOOK(0x1402d6c20, gt::inventory::PetQuickRender_LVoid3_Manager)
GB_HOOK(0x1402d6c60, gt::inventory::Lambda8_D07580_Manager)
GB_HOOK(0x1402d6ca0, gt::inventory::PetQuickTouch_L1_Manager)
