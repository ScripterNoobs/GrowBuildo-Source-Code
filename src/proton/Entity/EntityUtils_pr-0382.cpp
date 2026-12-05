// Batch pr-0382 (index 381), Proton SDK shared/Entity/EntityUtils.cpp
// (LTO clones; parameter lists follow the binary, not upstream).
//
// Checked against out/cache/text.dis (0x1405f47c0..0x1405f7e30, 0x1405f9920).
//  * 0x1405f47c0  SetButtonStyleEntity(pEnt, style) constant-propagated, style 1
//  * 0x1405f4f50  SetAlphaEntity(Entity*, float)
//  * 0x1405f56d0  CL_Vec2f GetScrollProgressEntity(Entity*)      (hidden result ptr)
//  * 0x1405f5820  SetDisabledOnAllComponentsRecursively(Entity*, bool)
//  * 0x1405f5910  DisableComponentByName(Entity*, const string&, int delayMS)
//  * 0x1405f5ab0  EnableComponentByName(Entity*, const string&, int delayMS)
//  * 0x1405f5c50  EntitySetScaleBySize(Entity*, CL_Vec2f& vDestSize, bool, bool)
//  * 0x1405f5e80  EntitySetScaleBySize clone without the aspect-ratio arguments
//  * 0x1405f6040  AddHotKeyToButton(Entity*, uint32 keycode)
//                 ("SelectButtonWithCustomInput" component, vtable 0x140c8f000)
//  * 0x1405f61e0  fake click: SendFakeInputMessageToEntity (0x1405f4ff0) with
//                 msg 0 and 1 at the entity's pos2d
//  * 0x1405f62e0  IsCheckboxChecked(Entity*)
//  * 0x1405f63c0  CreateTextLabelEntity(parent, name ptr, name len, x, y, string* text)
//  * 0x1405f6680  CreateTextBoxEntity(parent, name ptr, name len, CL_Vec2f* pos,
//                 CL_Vec2f* size, string* msg, float scale, eAlignment)
//  * 0x1405f6de0  CreateOverlayRectEntity(parent, CL_Rectf*, uint32 color)
//  * 0x1405f7010  CreateOverlayRectEntity(parent, CL_Vec2f* pos, CL_Vec2f* bounds, color)
//  * 0x1405f7850  "black_overlay" fade screen helper (FadeScreen variant)
//  * 0x1405f7ba0  CreateTextButtonEntity(parent, string* name, x, y, text ptr, text len)
//  * 0x1405f9920  VariantList callback: remove FocusInput/FocusRender/FocusUpdate
//                 from the entity in Variant[0], then 0x1405f1b00(entity)
//
// Exception landing pads are reproduced with guards in the same order as
// the original cleanup code (string _M_dispose 0x140acf650, ~EntityComponent
// 0x1405ed160, sized operator delete 0x140af1ff0, ~Variant 0x140622750).
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_381_types.hpp"

using b381::Str;
using b381::Variant;
using Vec2f = ::gt::inventory::Vec2f;

extern "C" {
void* sub_140af2030(std::uint64_t size);                          // operator new
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void sub_140acf650(Str* s);                                       // string::_M_dispose
char* sub_140ad2550(Str* s, std::uint64_t* cap, std::uint64_t old);  // string::_M_create
Str* sub_140ad2440(void* dst, const Str* src);                    // string::_M_assign
void sub_140075c40(Str* out, const char* s, void* alloc);         // string(const char*)
void sub_1400883a0(Str* dst, const char* src, std::uint64_t len); // string::_M_construct
void sub_140088ca0(void* sig_impl, void* variant);                // Variant onChanged signal
Variant* sub_1405cfad0(void* db, Str* name);                      // VariantDB::GetVar
void* sub_1405e98f0(void* entity, Str* name);                     // Entity::GetComponentByName
void* sub_1405e9310(void* entity, Str* name);                     // Entity::GetEntityByName
void sub_1405e9bd0(void* entity, Str* name);                      // Entity::RemoveComponentByName
char* sub_1405e92c0(void* entity, void* comp);                    // Entity::AddComponent
void sub_1405ea620(void* entity, Str* name);                      // Entity::Entity(string)
void sub_1405eacb0(void* entity);                                 // Entity::Entity()
void sub_140ae6730(void* node, void* pos);                        // _List_node_base::_M_hook
void sub_1405eb320(void* comp);                                   // EntityComponent::EntityComponent()
void sub_1405ed160(void* comp);                                   // EntityComponent::~EntityComponent()
void sub_1405fac10(Vec2f* out, void* entity);                     // GetScale2DEntity
std::int32_t sub_1405bf190();                                     // GetTiming()
void sub_1405d3580(void* mm, void* comp, std::int32_t delayMS, Str* var, Variant* v,
                   std::int32_t timing);                          // MessageManager::SetComponentVariable
void sub_140622750(Variant* v);                                   // Variant::~Variant
void sub_140627e00(Variant* v, const Str* s);                     // Variant::Set(const string&)
void sub_1405f4ff0(void* entity, std::int32_t msg, Vec2f* pos);   // SendFakeInputMessageToEntity
void sub_1405f5820(void* entity, std::uint8_t disabled);          // (self, recursive)
char* sub_1405f63c0(void* parent, const char* name, std::uint64_t len, float x, float y,
                    Str* text);                                    // CreateTextLabelEntity
char* sub_1405f6de0(void* parent, const float* rect, std::uint32_t color);
void sub_1406280c0(void* comp);                                   // TextBoxRenderComponent()
void sub_14060f260(void* comp);                                   // RectRenderComponent()
void sub_1406160c0(void* comp);                                   // TouchHandlerComponent-like ctor (0xd8)
void sub_1406026b0(void* comp);                                   // Button2DComponent()      (0x128)
std::int64_t sub_1405f3840(void* entity, std::int32_t recursive, float alpha, std::uint32_t ms);
void sub_1405f3f70(void* entity, std::int32_t ms, std::int32_t timing);
std::uint64_t sub_1405f1b00(void* entity);
}

namespace proton {

namespace {

#define F(T, base, off) GB_FIELD(T, base, off)

struct StrGuard {
    Str* s;
    bool armed = true;
    ~StrGuard() {
        if (armed) sub_140acf650(s);
    }
};

struct MemGuard {   // operator delete of a raw allocation whose ctor did not finish
    void* p;
    std::uint64_t size;
    bool armed = true;
    ~MemGuard() {
        if (armed) sub_140af1ff0(p, size);
    }
};

struct BaseGuard {  // ~EntityComponent after the base ctor finished
    void* p;
    bool armed = true;
    ~BaseGuard() {
        if (armed) sub_1405ed160(p);
    }
};

struct VariantGuard {
    Variant* v;
    bool armed = true;
    ~VariantGuard() {
        if (armed) sub_140622750(v);
    }
};

// std::string(lit) for len <= 15 (inline buffer stores).
inline void Lit(Str* s, const char* lit, std::uint64_t n) {
    s->ptr = s->buf;
    std::memcpy(s->buf, lit, n);
    s->buf[n] = 0;
    s->length = n;
}

// Inlined ~std::string.
inline void Dispose(Str* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->capacity + 1);
}

// std::string(const char* p, size_t n) as inlined in 0x1405f7ba0
// (copies n + 1 bytes including the source terminator).
inline void CopyConstruct(Str* s, const char* p, std::uint64_t n) {
    s->ptr = s->buf;
    std::uint64_t cap = n;
    char* dst = s->buf;
    if (n > 15) {
        dst = sub_140ad2550(s, &cap, 0);
        s->ptr = dst;
        s->capacity = cap;
    }
    std::uint64_t len;
    if (cap == 0) {
        *dst = *p;
        len = cap;
    } else if (cap + 1 == 0) {
        len = ~static_cast<std::uint64_t>(0);
    } else {
        std::memcpy(dst, p, cap + 1);
        len = cap;
    }
    s->length = len;
}

inline void Changed(Variant* v, void* sig) {
    if (sig != nullptr) sub_140088ca0(F(void*, sig, 8), v);
}

inline void SetU32(Variant* v, std::uint32_t x) {
    void* sig = v->sig_on_changed;
    v->type = 5;
    std::memcpy(v->var, &x, 4);
    Changed(v, sig);
}

inline void SetFloat(Variant* v, float x) {
    void* sig = v->sig_on_changed;
    v->type = 1;
    std::memcpy(v->var, &x, 4);
    Changed(v, sig);
}

inline void SetVec2Bits(Variant* v, std::uint64_t bits) {
    v->type = 3;
    std::memcpy(v->var, &bits, 8);
    Changed(v, v->sig_on_changed);
}

inline void SetVec2(Variant* v, float x, float y) {
    void* sig = v->sig_on_changed;
    v->type = 3;
    std::memcpy(v->var, &x, 4);
    std::memcpy(v->var + 4, &y, 4);
    Changed(v, sig);
}

inline float VarF(const Variant* v, int i) {
    float f;
    std::memcpy(&f, v->var + 4 * i, 4);
    return f;
}

inline std::uint32_t VarU32(const Variant* v) {
    std::uint32_t u;
    std::memcpy(&u, v->var, 4);
    return u;
}

// Entity::AddEntity(pEnt) as inlined: link into parent's child list (+0x48).
inline void LinkChild(char* parent, char* ent) {
    F(char*, ent, 0xd0) = parent;
    char* node = static_cast<char*>(sub_140af2030(0x18));
    F(char*, node, 0x10) = ent;
    sub_140ae6730(node, parent + 0x48);
    F(std::uint64_t, parent, 0x58) += 1;
}

}  // namespace

// 0x1405f47c0
void SetButtonStyleEntity_1(char* ent)
{
    char* comp;
    {
        Str name;
        Lit(&name, "Button2D", 8);
        StrGuard g{&name};
        comp = static_cast<char*>(sub_1405e98f0(ent, &name));
        g.armed = false;
        Dispose(&name);
    }
    if (comp == nullptr) return;
    Str key;
    Lit(&key, "buttonStyle", 11);
    StrGuard g{&key};
    SetU32(sub_1405cfad0(comp + 0x40, &key), 1);
    g.armed = false;
    Dispose(&key);
}

// 0x1405f4f50
void SetAlphaEntity(char* ent, float alpha)
{
    Str key;
    Lit(&key, "alpha", 5);
    StrGuard g{&key};
    SetFloat(sub_1405cfad0(ent + 0x78, &key), alpha);
    g.armed = false;
    Dispose(&key);
}

// 0x1405f56d0
Vec2f* GetScrollProgressEntity(Vec2f* out, char* ent)
{
    char* comp;
    {
        Str name;
        Lit(&name, "Scroll", 6);
        StrGuard g{&name};
        comp = static_cast<char*>(sub_1405e98f0(ent, &name));
        g.armed = false;
        Dispose(&name);
    }
    if (comp == nullptr) {
        F(std::uint64_t, out, 0) = 0;
        return out;
    }
    Str key;
    Lit(&key, "progress2d", 10);
    StrGuard g{&key};
    Variant* v = sub_1405cfad0(comp + 0x40, &key);
    float x, y;
    if (v->type == 0) {
        void* sig = v->sig_on_changed;
        v->type = 3;
        F(std::uint64_t, v->var, 0) = 0;
        if (sig == nullptr) {
            x = 0.0f;
            y = 0.0f;
            goto done;
        }
        sub_140088ca0(F(void*, sig, 8), v);
    }
    y = VarF(v, 1);
    x = VarF(v, 0);
done:
    out->x = x;
    out->y = y;
    g.armed = false;
    Dispose(&key);
    return out;
}

// 0x1405f5820
void SetDisabledOnAllComponentsRecursively(char* ent, bool disabled)
{
    std::uint8_t d = static_cast<std::uint8_t>(disabled);
    char* head = ent + 0x60;
    for (char* node = F(char*, ent, 0x60); node != head; node = F(char*, node, 0)) {
        char* comp = F(char*, node, 0x10);
        Str key;
        Lit(&key, "disabled", 8);
        StrGuard g{&key};
        SetU32(sub_1405cfad0(comp + 0x40, &key), d);
        g.armed = false;
        Dispose(&key);
    }
    char* chead = ent + 0x48;
    for (char* node = F(char*, ent, 0x48); node != chead; node = F(char*, node, 0))
        sub_1405f5820(F(char*, node, 0x10), d);
}

namespace {

inline void SetDisabledByName(char* ent, Str* compName, std::int32_t delayMS, std::uint32_t value)
{
    char* comp = static_cast<char*>(sub_1405e98f0(ent, compName));
    if (comp == nullptr) return;
    if (delayMS == 0) {
        Str key;
        Lit(&key, "disabled", 8);
        StrGuard g{&key};
        SetU32(sub_1405cfad0(comp + 0x40, &key), value);
        g.armed = false;
        Dispose(&key);
        return;
    }
    std::int32_t timing = sub_1405bf190();
    Variant var;   // Variant(uint32): only these fields are written
    var.str.buf[0] = 0;
    var.str.ptr = var.str.buf;
    var.str.length = 0;
    var.sig_on_changed = nullptr;
    var.type = 5;
    std::memcpy(var.var, &value, 4);
    VariantGuard vg{&var};
    Str key;
    Lit(&key, "disabled", 8);
    StrGuard sg{&key};
    sub_1405d3580(GB_G(void*, 0x140d04a50), comp, delayMS, &key, &var, timing);
    sg.armed = false;
    Dispose(&key);
    vg.armed = false;
    sub_140622750(&var);
}

}  // namespace

// 0x1405f5910
void DisableComponentByName(char* ent, Str* compName, std::int32_t delayMS)
{
    SetDisabledByName(ent, compName, delayMS, 1);
}

// 0x1405f5ab0
void EnableComponentByName(char* ent, Str* compName, std::int32_t delayMS)
{
    SetDisabledByName(ent, compName, delayMS, 0);
}

// 0x1405f5c50
void EntitySetScaleBySize(char* ent, Vec2f* dest, bool preserveAspect, bool preserveOtherAxis)
{
    char* db = ent + 0x78;
    Vec2f scale;
    sub_1405fac10(&scale, ent);
    float sx, sy;   // current size2d
    {
        Str key;
        Lit(&key, "size2d", 6);
        StrGuard g{&key};
        Variant* v = sub_1405cfad0(db, &key);
        if (v->type == 0) {
            void* sig = v->sig_on_changed;
            v->type = 3;
            F(std::uint64_t, v->var, 0) = 0;
            if (sig == nullptr) {
                sx = 0.0f;
                sy = 0.0f;
                goto have;
            }
            sub_140088ca0(F(void*, sig, 8), v);
        }
        sy = VarF(v, 1);
        sx = VarF(v, 0);
    have:
        g.armed = false;
        Dispose(&key);
    }
    if (sy == 0.0f) return;
    if (sx == 0.0f) return;
    float nx, ny;
    if (!preserveAspect) {
        ny = dest->y;
        nx = dest->x;
    } else {
        float r = sx / sy;
        bool fromX = preserveOtherAxis ? (r > 1.0f) : (1.0f > r);
        if (fromX) {
            nx = dest->x;
            ny = (1.0f / r) * nx;
            dest->y = ny;
        } else {
            ny = dest->y;
            nx = r * ny;
            dest->x = nx;
        }
    }
    float scx = (nx / sx) * scale.x;
    float scy = (ny / sy) * scale.y;
    Str key;
    Lit(&key, "scale2d", 7);
    StrGuard g{&key};
    SetVec2(sub_1405cfad0(db, &key), scx, scy);
    g.armed = false;
    Dispose(&key);
}

// 0x1405f5e80
void EntitySetScaleBySize_NoAspect(char* ent, const Vec2f* dest)
{
    char* db = ent + 0x78;
    Vec2f scale;
    sub_1405fac10(&scale, ent);
    float sx, sy;
    {
        Str key;
        Lit(&key, "size2d", 6);
        StrGuard g{&key};
        Variant* v = sub_1405cfad0(db, &key);
        if (v->type == 0) {
            void* sig = v->sig_on_changed;
            v->type = 3;
            F(std::uint64_t, v->var, 0) = 0;
            if (sig == nullptr) {
                sy = 0.0f;
                sx = 0.0f;
                goto have;
            }
            sub_140088ca0(F(void*, sig, 8), v);
        }
        sx = VarF(v, 0);
        sy = VarF(v, 1);
    have:
        g.armed = false;
        Dispose(&key);
    }
    if (sy == 0.0f) return;
    if (sx == 0.0f) return;
    float scx = (dest->x / sx) * scale.x;
    float scy = (dest->y / sy) * scale.y;
    Str key;
    Lit(&key, "scale2d", 7);
    StrGuard g{&key};
    SetVec2(sub_1405cfad0(db, &key), scx, scy);
    g.armed = false;
    Dispose(&key);
}

// 0x1405f6040
char* AddHotKeyToButton(char* ent, std::uint32_t keycode)
{
    if (ent == nullptr) return nullptr;
    char* comp = static_cast<char*>(sub_140af2030(0xb0));
    {
        MemGuard mg{comp, 0xb0};
        sub_1405eb320(comp);
        BaseGuard bg{comp};
        F(void*, comp, 0) = GB_GP(char, 0x140c8f000);   // vtable SelectButtonWithCustomInputComponent
        Str name;
        name.ptr = name.buf;
        std::uint64_t cap = 27;
        char* p = sub_140ad2550(&name, &cap, 0);
        name.ptr = p;
        name.capacity = cap;
        std::memcpy(p, "SelectButtonWithCustomInput", 27);
        name.ptr[cap] = 0;
        name.length = cap;
        StrGuard sg{&name};
        sub_140ad2440(comp + 0x18, &name);
        sg.armed = false;
        bg.armed = false;
        mg.armed = false;
        Dispose(&name);
    }
    char* added = sub_1405e92c0(ent, comp);
    Str key;
    Lit(&key, "keycode", 7);
    StrGuard g{&key};
    SetU32(sub_1405cfad0(added + 0x40, &key), keycode);
    g.armed = false;
    Dispose(&key);
    return added;
}

// 0x1405f61e0
void FakeClickAnEntity_pos(char* ent)
{
    float x, y;
    {
        Str key;
        Lit(&key, "pos2d", 5);
        StrGuard g{&key};
        Variant* v = sub_1405cfad0(ent + 0x78, &key);
        if (v->type == 0) {
            void* sig = v->sig_on_changed;
            v->type = 3;
            F(std::uint64_t, v->var, 0) = 0;
            if (sig == nullptr) {
                x = 0.0f;
                y = 0.0f;
                goto have;
            }
            sub_140088ca0(F(void*, sig, 8), v);
        }
        x = VarF(v, 0);
        y = VarF(v, 1);
    have:
        g.armed = false;
        Dispose(&key);
    }
    Vec2f pos;
    pos.x = x;
    pos.y = y;
    sub_1405f4ff0(ent, 0, &pos);
    pos.x = x;
    pos.y = y;
    sub_1405f4ff0(ent, 1, &pos);
}

// 0x1405f62e0
bool IsCheckboxChecked(char* ent)
{
    if (ent == nullptr) return false;
    Str key;
    Lit(&key, "checked", 7);
    StrGuard g{&key};
    Variant* v = sub_1405cfad0(ent + 0x78, &key);
    bool r;
    if (v->type == 0) {
        void* sig = v->sig_on_changed;
        v->type = 5;
        F(std::uint32_t, v->var, 0) = 0;
        if (sig == nullptr) {
            r = false;
            goto done;
        }
        sub_140088ca0(F(void*, sig, 8), v);
    }
    r = VarU32(v) != 0;
done:
    g.armed = false;
    Dispose(&key);
    return r;
}

namespace {

// new Entity(string(name, len)) [+ parent->AddEntity] as inlined.
inline char* NewNamedEntity(char* parent, const char* name, std::uint64_t len)
{
    char* ent = static_cast<char*>(sub_140af2030(0xf8));
    MemGuard mg{ent, 0xf8};
    Str nm;
    nm.ptr = nm.buf;
    sub_1400883a0(&nm, name, len);
    StrGuard sg{&nm};
    sub_1405ea620(ent, &nm);
    mg.armed = false;
    if (parent != nullptr) LinkChild(parent, ent);
    sg.armed = false;
    Dispose(&nm);
    return ent;
}

}  // namespace

// 0x1405f63c0
char* CreateTextLabelEntity(char* parent, const char* name, std::uint64_t len, float x, float y,
                            Str* text)
{
    char* ent = NewNamedEntity(parent, name, len);
    char* comp = static_cast<char*>(sub_140af2030(0x118));
    {
        MemGuard mg{comp, 0x118};
        sub_1405eb320(comp);
        BaseGuard bg{comp};
        F(void*, comp, 0) = GB_GP(char, 0x140c8f120);   // vtable TextRenderComponent
        Str key;
        Lit(&key, "TextRender", 10);
        StrGuard sg{&key};
        sub_140ad2440(comp + 0x18, &key);
        sg.armed = false;
        bg.armed = false;
        mg.armed = false;
        Dispose(&key);
    }
    char* added = sub_1405e92c0(ent, comp);
    {
        Str key;
        Lit(&key, "text", 4);
        StrGuard g{&key};
        sub_140627e00(sub_1405cfad0(added + 0x40, &key), text);
        g.armed = false;
        Dispose(&key);
    }
    Str key;
    Lit(&key, "pos2d", 5);
    StrGuard g{&key};
    SetVec2(sub_1405cfad0(ent + 0x78, &key), x, y);
    g.armed = false;
    Dispose(&key);
    return ent;
}

// 0x1405f6680
char* CreateTextBoxEntity(char* parent, const char* name, std::uint64_t len, const Vec2f* pos,
                          const Vec2f* size, Str* msg, float scale, std::int32_t alignment)
{
    char* ent = NewNamedEntity(parent, name, len);   // parent is never null here
    char* comp = static_cast<char*>(sub_140af2030(0x178));
    {
        MemGuard mg{comp, 0x178};
        sub_1406280c0(comp);
        mg.armed = false;
    }
    char* added = sub_1405e92c0(ent, comp);
    {
        Str key;
        Lit(&key, "size2d", 6);
        StrGuard g{&key};
        SetVec2Bits(sub_1405cfad0(ent + 0x78, &key), F(std::uint64_t, size, 0));
        g.armed = false;
        Dispose(&key);
    }
    char* db = added + 0x40;
    {
        Str key;
        Lit(&key, "fontScale", 9);
        StrGuard g{&key};
        Variant* v = sub_1405cfad0(db, &key);
        void* sig = v->sig_on_changed;
        v->type = 1;
        std::memcpy(v->var, &scale, 4);
        Changed(v, sig);
        g.armed = false;
        Dispose(&key);
    }
    {
        Str key;
        Lit(&key, "text", 4);
        StrGuard g{&key};
        sub_140627e00(sub_1405cfad0(db, &key), msg);
        g.armed = false;
        Dispose(&key);
    }
    {
        Str key;
        Lit(&key, "textAlignment", 13);
        StrGuard g{&key};
        Variant* v = sub_1405cfad0(db, &key);
        v->type = 5;
        std::memcpy(v->var, &alignment, 4);
        Changed(v, v->sig_on_changed);
        g.armed = false;
        Dispose(&key);
    }
    Str key;
    Lit(&key, "pos2d", 5);
    StrGuard g{&key};
    SetVec2Bits(sub_1405cfad0(ent + 0x78, &key), F(std::uint64_t, pos, 0));
    g.armed = false;
    Dispose(&key);
    return ent;
}

// 0x1405f6de0
char* CreateOverlayRectEntity(char* parent, const float* rect, std::uint32_t color)
{
    char* ent = static_cast<char*>(sub_140af2030(0xf8));
    {
        MemGuard mg{ent, 0xf8};
        sub_1405eacb0(ent);
        mg.armed = false;
    }
    if (parent != nullptr) LinkChild(parent, ent);
    char* comp = static_cast<char*>(sub_140af2030(0xf8));
    {
        MemGuard mg{comp, 0xf8};
        sub_14060f260(comp);
        mg.armed = false;
    }
    char* db = ent + 0x78;
    sub_1405e92c0(ent, comp);
    {
        Str key;
        Lit(&key, "pos2d", 5);
        StrGuard g{&key};
        Variant* v = sub_1405cfad0(db, &key);
        std::uint64_t bits = F(std::uint64_t, rect, 0);
        v->type = 3;
        std::memcpy(v->var, &bits, 8);
        Changed(v, v->sig_on_changed);
        g.armed = false;
        Dispose(&key);
    }
    {
        Str key;
        Lit(&key, "size2d", 6);
        StrGuard g{&key};
        Variant* v = sub_1405cfad0(db, &key);
        float w = rect[2] - rect[0];
        float h = rect[3] - rect[1];
        v->type = 3;
        std::memcpy(v->var, &w, 4);
        std::memcpy(v->var + 4, &h, 4);
        Changed(v, v->sig_on_changed);
        g.armed = false;
        Dispose(&key);
    }
    Str key;
    Lit(&key, "color", 5);
    StrGuard g{&key};
    SetU32(sub_1405cfad0(db, &key), color);
    g.armed = false;
    Dispose(&key);
    return ent;
}

// 0x1405f7010
char* CreateOverlayRectEntity_PosBounds(char* parent, const Vec2f* pos, const Vec2f* bounds,
                                        std::uint32_t color)
{
    alignas(16) float rect[4];
    rect[0] = pos->x;
    rect[1] = pos->y;
    rect[2] = bounds->x + pos->x;
    rect[3] = bounds->y + pos->y;
    return sub_1405f6de0(parent, rect, color);
}

// 0x1405f7850
char* FadeScreenBlackOverlay(char* parent, float startAlpha, float targetAlpha, std::uint32_t ms,
                             bool deleteWhenDone)
{
    char alloc;
    Str key;
    Lit(&key, "black_overlay", 13);
    char* ent;
    {
        StrGuard g{&key};
        ent = static_cast<char*>(sub_1405e9310(parent, &key));
        g.armed = false;   // 13 chars: inline buffer, the original emits no dispose here
    }
    if (ent == nullptr) {
        ent = static_cast<char*>(sub_140af2030(0xf8));
        {
            MemGuard mg{ent, 0xf8};
            sub_140075c40(&key, "black_overlay", &alloc);
            StrGuard sg{&key};
            sub_1405ea620(ent, &key);
            mg.armed = false;
            LinkChild(parent, ent);
            sg.armed = false;
            Dispose(&key);
        }
        char* comp = static_cast<char*>(sub_140af2030(0xf8));
        {
            MemGuard mg{comp, 0xf8};
            sub_14060f260(comp);
            mg.armed = false;
        }
        char* db = ent + 0x78;
        sub_1405e92c0(ent, comp);
        {
            sub_140075c40(&key, "size2d", &alloc);
            StrGuard g{&key};
            Variant* v = sub_1405cfad0(db, &key);
            std::int32_t sy = *GB_G(std::int32_t*, 0x140d099b0);
            std::int32_t sx = *GB_G(std::int32_t*, 0x140d099a0);
            float fx = static_cast<float>(sx);
            float fy = static_cast<float>(sy);
            void* sig = v->sig_on_changed;
            v->type = 3;
            std::memcpy(v->var, &fx, 4);
            std::memcpy(v->var + 4, &fy, 4);
            Changed(v, sig);
            g.armed = false;
            Dispose(&key);
        }
        {
            sub_140075c40(&key, "color", &alloc);
            StrGuard g{&key};
            SetU32(sub_1405cfad0(db, &key), 0xff);
            g.armed = false;
            Dispose(&key);
        }
        {
            sub_140075c40(&key, "alpha", &alloc);
            StrGuard g{&key};
            SetFloat(sub_1405cfad0(db, &key), startAlpha);
            g.armed = false;
            Dispose(&key);
        }
    }
    sub_1405f3840(ent, 0, targetAlpha, ms);
    if (!deleteWhenDone) return ent;
    {
        sub_140075c40(&key, "ic_delete", &alloc);
        StrGuard g{&key};
        sub_140ad2440(ent + 0x28, &key);
        g.armed = false;
        Dispose(&key);
    }
    std::int32_t timing = sub_1405bf190();
    sub_1405f3f70(ent, static_cast<std::int32_t>(ms), timing);
    return ent;
}

// 0x1405f7ba0
char* CreateTextButtonEntity(char* parent, Str* name, float x, float y, const char* text,
                             std::uint64_t textLen)
{
    char* ent;
    {
        Str t;
        CopyConstruct(&t, text, textLen);
        StrGuard tg{&t};
        Str n;
        CopyConstruct(&n, name->ptr, name->length);
        StrGuard ng{&n};
        ent = sub_1405f63c0(parent, n.ptr, n.length, x, y, &t);
        ng.armed = false;
        Dispose(&n);
        tg.armed = false;
        Dispose(&t);
    }
    char* c1 = static_cast<char*>(sub_140af2030(0xd8));
    {
        MemGuard mg{c1, 0xd8};
        sub_1406160c0(c1);
        mg.armed = false;
    }
    sub_1405e92c0(ent, c1);
    char* c2 = static_cast<char*>(sub_140af2030(0x128));
    {
        MemGuard mg{c2, 0x128};
        sub_1406026b0(c2);
        mg.armed = false;
    }
    sub_1405e92c0(ent, c2);
    return ent;
}

// 0x1405f9920
std::uint64_t RemoveFocusFromVariantEntity(Variant* v)
{
    char* ent;
    if (v->type == 0) {
        void* sig = v->sig_on_changed;
        v->type = 6;
        v->pvoid = nullptr;
        if (sig == nullptr) {
            ent = nullptr;
            goto have;
        }
        sub_140088ca0(F(void*, sig, 8), v);
    }
    ent = static_cast<char*>(v->pvoid);
have:
    {
        Str key;
        Lit(&key, "FocusInput", 10);
        StrGuard g{&key};
        sub_1405e9bd0(ent, &key);
        g.armed = false;
        Dispose(&key);
    }
    {
        Str key;
        Lit(&key, "FocusRender", 11);
        StrGuard g{&key};
        sub_1405e9bd0(ent, &key);
        g.armed = false;
        Dispose(&key);
    }
    {
        Str key;
        Lit(&key, "FocusUpdate", 11);
        StrGuard g{&key};
        sub_1405e9bd0(ent, &key);
        g.armed = false;
        Dispose(&key);
    }
    return sub_1405f1b00(ent);
}

#undef F

}  // namespace proton

GB_HOOK(0x1405f47c0, proton::SetButtonStyleEntity_1)
GB_HOOK(0x1405f4f50, proton::SetAlphaEntity)
GB_HOOK(0x1405f56d0, proton::GetScrollProgressEntity)
GB_HOOK(0x1405f5820, proton::SetDisabledOnAllComponentsRecursively)
GB_HOOK(0x1405f5910, proton::DisableComponentByName)
GB_HOOK(0x1405f5ab0, proton::EnableComponentByName)
GB_HOOK(0x1405f5c50, proton::EntitySetScaleBySize)
GB_HOOK(0x1405f5e80, proton::EntitySetScaleBySize_NoAspect)
GB_HOOK(0x1405f6040, proton::AddHotKeyToButton)
GB_HOOK(0x1405f61e0, proton::FakeClickAnEntity_pos)
GB_HOOK(0x1405f62e0, proton::IsCheckboxChecked)
GB_HOOK(0x1405f63c0, proton::CreateTextLabelEntity)
GB_HOOK(0x1405f6680, proton::CreateTextBoxEntity)
GB_HOOK(0x1405f6de0, proton::CreateOverlayRectEntity)
GB_HOOK(0x1405f7010, proton::CreateOverlayRectEntity_PosBounds)
GB_HOOK(0x1405f7850, proton::FadeScreenBlackOverlay)
GB_HOOK(0x1405f7ba0, proton::CreateTextButtonEntity)
GB_HOOK(0x1405f9920, proton::RemoveFocusFromVariantEntity)

// ---------------------------------------------------------------------------
// Second part of batch pr-0382 (functions with stack VariantLists, entity
// builders and the boost::signals2 slot connections).
// ---------------------------------------------------------------------------

using b381::VList;

extern "C" {
void sub_1405e9390(void* entity, Str* name, VList* vl);           // Entity::CallFunctionRecursively
void* sub_1405cff00(void* db, Str* name);                         // VariantDB::GetFunction
void sub_14008d190(void* sig, void* vlist);                       // signal<void(VariantList*)>::operator()
void sub_1405e9b50(void* entity, void* comp);                     // Entity::RemoveComponentByAddress
char* sub_14062d9c0(void* fontMgr);                               // FontManager::GetFont (RTFont*)
void sub_1405f2fa0(void* entity);                                 // SetAlignmentEntity (constprop)
void sub_1405f2e60(void* entity, std::int32_t alignment);         // SetAlignmentEntity
void sub_1405f2f00(void* entity);                                 // SetAlignmentEntity (constprop)
char* sub_1405f0c40(void* parent, const char* name, std::uint64_t len, Str* file, float x,
                    float y, bool addBasePath);                   // CreateOverlayEntity
void sub_1405d3900(void* mm, void* entity, std::int32_t delayMS, Str* func, VList* vl,
                   std::int32_t timing);                          // MessageManager::CallEntityFunction
void sub_1400ab140(void* src_fn, void* dst_fn);                   // boost::function move/assign
void sub_14008b3b0(void* conn_out, void* sig, void* slot);        // signal::connect(slot)
void sub_140001ae0(void* counted);                                // sp_counted_base::weak_release
void sub_1400040b0(void* slot);                                   // slot::~slot
void sub_140078310(void* tracked_vec);                            // ~vector<void_weak_ptr_variant>
void sub_14060f480(void* comp);                                   // ScrollComponent()          (0x158)
void sub_1406065a0(void* comp);                                   // component ctor             (0xc0)
void sub_14060f3b0(void* comp);                                   // ScrollBarRenderComponent() (0x100)
void sub_14060f300(void* comp);                                   // RenderScissorComponent()   (0xd0)
void sub_1405f22e0(VList* vl);                                    // ResizeScrollBounds slot
void sub_1405f4310(VList* vl);                                    // text box OnSizeChanged slot
char* sub_140008d50();                                            // GetBaseApp()
}

namespace proton {

#define F(T, base, off) GB_FIELD(T, base, off)

namespace {

// boost::function (vtable word + 3-word functor) destroy through the manager
// (op 2) unless empty or trivially copyable (bit 0).
inline void DestroyFn(std::uint64_t vt, void* functor) {
    if (vt == 0 || (vt & 1) != 0) return;
    using Mgr = void (*)(void*, void*, std::int32_t);
    Mgr m = *reinterpret_cast<Mgr*>(vt & ~static_cast<std::uint64_t>(1));
    if (m != nullptr) m(functor, functor, 2);
}

// boost::signals2::slot<void(VariantList*)> as laid out on the stack:
// +0x00 vector<void_weak_ptr_variant> tracked, +0x18 boost::function.
struct Slot {
    std::uint64_t tracked[3];   // +0x00
    std::uint64_t fn_vt;        // +0x18
    std::uint64_t functor[3];   // +0x20
};
static_assert(offsetof(Slot, fn_vt) == 0x18);

struct TempFn {
    std::uint64_t vt;           // +0x00
    std::uint64_t functor[3];   // +0x08
};

struct SlotPartsGuard {   // slot ctor did not finish: ~function, ~vector
    Slot* s;
    bool armed = true;
    ~SlotPartsGuard() {
        if (!armed) return;
        DestroyFn(s->fn_vt, s->functor);
        sub_140078310(s);
    }
};

struct SlotGuard {
    Slot* s;
    bool armed = true;
    ~SlotGuard() {
        if (armed) sub_1400040b0(s);
    }
};

struct TempFnGuard {
    TempFn* f;
    bool armed = true;
    ~TempFnGuard() {
        if (armed) DestroyFn(f->vt, f->functor);
    }
};

// GetFunction(name)->sig_function.connect(&freeFn) as inlined.
inline void ConnectFree(void* fobj, void (*freeFn)(VList*)) {
    Slot slot;
    slot.tracked[0] = 0;
    slot.tracked[1] = 0;
    slot.tracked[2] = 0;
    slot.fn_vt = 0;
    SlotPartsGuard spg{&slot};
    TempFn tmp;
    tmp.vt = GB_G(std::uint64_t, 0x140d09590) | 1;
    tmp.functor[0] = reinterpret_cast<std::uint64_t>(freeFn);
    TempFnGuard tg{&tmp};
    sub_1400ab140(&tmp, &slot.fn_vt);
    tg.armed = false;
    spg.armed = false;
    SlotGuard sg{&slot};
    DestroyFn(tmp.vt, tmp.functor);
    std::uint64_t conn[2];
    sub_14008b3b0(conn, F(void*, fobj, 0x18), &slot);
    if (conn[1] != 0) sub_140001ae0(reinterpret_cast<void*>(conn[1]));
    sg.armed = false;
    sub_1400040b0(&slot);
}

inline void SetVec2Raw(Variant* v, std::uint64_t bits) {
    v->type = 3;
    F(std::uint64_t, v->var, 0) = bits;
    Changed(v, v->sig_on_changed);
}

// string(lit) via the out-of-line constructor (0x140075c40).
struct CStr {
    Str s;
    bool armed = false;
    explicit CStr(const char* lit) {
        char alloc;
        sub_140075c40(&s, lit, &alloc);
        armed = true;
    }
    ~CStr() {
        if (armed) sub_140acf650(&s);
    }
    void done() {   // inlined ~string on the normal path
        armed = false;
        Dispose(&s);
    }
    CStr(const CStr&) = delete;
    CStr& operator=(const CStr&) = delete;
};

// new Entity(name) where the name string was already built; links to parent.
inline char* NewEntityFromStr(char* parent, Str* nm, MemGuard* mg)
{
    char* ent = static_cast<char*>(mg->p);
    sub_1405ea620(ent, nm);
    mg->armed = false;
    if (parent != nullptr) LinkChild(parent, ent);
    return ent;
}

}  // namespace

// 0x1405f48b0  TypeTextLabelEntity(Entity*, int delayBeforeActionMS,
//              uint32 textTypeSpeedMS, TyperComponent::eMode, string textOverride)
void TypeTextLabelEntity(char* ent, std::int32_t delayMS, std::uint32_t speedMS,
                         std::uint32_t mode, Str* textOverride)
{
    char* textComp;
    {
        Str n;
        Lit(&n, "TextRender", 10);
        StrGuard g{&n};
        textComp = static_cast<char*>(sub_1405e98f0(ent, &n));
        g.armed = false;
        Dispose(&n);
    }
    if (textComp == nullptr) {
        CStr n("TextBoxRender");
        textComp = static_cast<char*>(sub_1405e98f0(ent, &n.s));
        n.done();
        if (textComp == nullptr) return;
    }
    void* old;
    {
        Str n;
        Lit(&n, "Typer", 5);
        StrGuard g{&n};
        old = sub_1405e98f0(ent, &n);
        g.armed = false;
        Dispose(&n);
    }
    if (old != nullptr) sub_1405e9b50(ent, old);
    char* typer = static_cast<char*>(sub_140af2030(0xc8));
    {
        MemGuard mg{typer, 0xc8};
        sub_1405eb320(typer);
        BaseGuard bg{typer};
        F(std::uint32_t, typer, 0xc0) = 0;
        F(void*, typer, 0) = GB_GP(char, 0x140c8f030);   // vtable TyperComponent
        Str n;
        Lit(&n, "Typer", 5);
        StrGuard sg{&n};
        sub_140ad2440(typer + 0x18, &n);
        sg.armed = false;
        bg.armed = false;
        mg.armed = false;
        Dispose(&n);
    }
    char* added = sub_1405e92c0(ent, typer);
    char* tdb = added + 0x40;
    {
        Str n;
        Lit(&n, "mode", 4);
        StrGuard g{&n};
        Variant* v = sub_1405cfad0(tdb, &n);
        void* sig = v->sig_on_changed;
        v->type = 5;
        F(std::uint32_t, v->var, 0) = mode;
        Changed(v, sig);
        g.armed = false;
        Dispose(&n);
    }
    {
        Str n;
        Lit(&n, "speedMS", 7);
        StrGuard g{&n};
        Variant* v = sub_1405cfad0(tdb, &n);
        void* sig = v->sig_on_changed;
        v->type = 5;
        F(std::uint32_t, v->var, 0) = speedMS;
        Changed(v, sig);
        g.armed = false;
        Dispose(&n);
    }
    char* cdb = textComp + 0x40;
    Str text;   // copy of the current text
    {
        Str n;
        Lit(&n, "text", 4);
        StrGuard g{&n};
        Variant* v = sub_1405cfad0(cdb, &n);
        text.ptr = text.buf;
        sub_1400883a0(&text, v->str.ptr, v->str.length);
        g.armed = false;
        Dispose(&n);
    }
    StrGuard tg{&text};
    if (textOverride->length != 0) {
        CStr n("text");
        sub_140627e00(sub_1405cfad0(tdb, &n.s), textOverride);
        n.done();
    } else {
        {
            CStr n("text");
            Variant* v = sub_1405cfad0(cdb, &n.s);
            CStr empty("");
            sub_140627e00(v, &empty.s);
            empty.done();
            n.done();
        }
        CStr n("text");
        sub_140627e00(sub_1405cfad0(tdb, &n.s), &text);
        n.done();
    }
    if (delayMS != 0) {
        {
            CStr n("paused");
            Variant* v = sub_1405cfad0(tdb, &n.s);
            void* sig = v->sig_on_changed;
            v->type = 5;
            F(std::uint32_t, v->var, 0) = 1;
            Changed(v, sig);
            n.done();
        }
        std::int32_t timing = sub_1405bf190();
        Variant var;   // Variant(uint32(0))
        var.str.buf[0] = 0;
        var.str.length = 0;
        var.str.ptr = var.str.buf;
        var.sig_on_changed = nullptr;
        var.type = 5;
        F(std::uint32_t, var.var, 0) = 0;
        VariantGuard vg{&var};
        CStr n("paused");
        sub_1405d3580(GB_G(void*, 0x140d04a50), added, delayMS, &n.s, &var, timing);
        n.done();
        vg.armed = false;
        sub_140622750(&var);
    }
    tg.armed = false;
    Dispose(&text);
}

// 0x1405f4ff0  SendFakeInputMessageToEntity(Entity*, eMessageType, CL_Vec2f)
void SendFakeInputMessageToEntity(char* ent, std::int32_t msg, const Vec2f* pos)
{
    VList vl;
    vl.v[0].type = 1;
    F(float, vl.v[0].var, 0) = static_cast<float>(msg);
    vl.v[1].type = 3;
    F(std::uint64_t, vl.v[1].var, 0) = F(std::uint64_t, pos, 0);
    vl.v[2].type = 5;
    F(std::uint32_t, vl.v[2].var, 0) = 11;
    char* t = F(char*, sub_140008d50(), 0x9b8);
    F(std::uint64_t, t, 0x1d0) = 0;
    F(std::uint8_t, t, 0x1b8) = 0;
    t = F(char*, sub_140008d50(), 0x9b8);
    F(std::uint8_t, t, 0x1ba) = 1;
    t = F(char*, sub_140008d50(), 0x9b8);
    Str n;
    Lit(&n, "OnInput", 7);
    StrGuard g{&n};
    std::uint64_t last;
    std::memcpy(&last, t + 0x1bc, 8);
    std::memcpy(t + 0x1c4, &last, 8);
    std::memcpy(t + 0x1bc, pos, 8);
    sub_1405e9390(ent, &n, &vl);
    g.armed = false;
    Dispose(&n);
}

// 0x1405f5300  SetScrollProgressEntity(Entity*, const CL_Vec2f& progress)
void SetScrollProgressEntity(char* ent, const Vec2f* progress)
{
    char* comp;
    {
        Str n;
        Lit(&n, "Scroll", 6);
        StrGuard g{&n};
        comp = static_cast<char*>(sub_1405e98f0(ent, &n));
        g.armed = false;
        Dispose(&n);
    }
    if (comp == nullptr) return;
    Variant tmp;   // Variant(CL_Vec2f)
    tmp.str.buf[0] = 0;
    tmp.str.ptr = tmp.str.buf;
    tmp.str.length = 0;
    F(std::uint64_t, tmp.var, 0) = F(std::uint64_t, progress, 0);
    tmp.sig_on_changed = nullptr;
    tmp.type = 3;
    VariantGuard tg{&tmp};
    VList vl;
    vl.v[0].type = 3;
    std::memcpy(&vl.v[0].pvoid, &tmp.pvoid, 8);
    std::memcpy(vl.v[0].var, tmp.var, 16);
    sub_140ad2440(&vl.v[0].str, &tmp.str);
    Changed(&vl.v[0], vl.v[0].sig_on_changed);
    tg.armed = false;
    sub_140622750(&tmp);
    Str n;
    Lit(&n, "SetProgress", 11);
    StrGuard g{&n};
    void* fo = sub_1405cff00(comp + 0x40, &n);
    sub_14008d190(F(void*, fo, 0x18), &vl);
    g.armed = false;
    Dispose(&n);
}

// 0x1405f69d0  CreateInputTextEntity(parent, name, x, y, text, sizeX, sizeY)
char* CreateInputTextEntity(char* parent, const char* name, std::uint64_t len, float x, float y,
                            Str* text, float sizeX, float sizeY)
{
    char* ent = NewNamedEntity(parent, name, len);
    char* comp = static_cast<char*>(sub_140af2030(0x170));
    {
        MemGuard mg{comp, 0x170};
        sub_1405eb320(comp);
        mg.armed = false;
    }
    {
        // InputTextRenderComponent() inlined after the base constructor.
        struct CompGuard {
            char* c;
            bool armed = true;
            ~CompGuard() {
                if (!armed) return;
                sub_140acf650(reinterpret_cast<Str*>(c + 0x150));
                sub_1405ed160(c);
                sub_140af1ff0(c, 0x170);
            }
        } cg{comp};
        F(void*, comp, 0) = GB_GP(char, 0x140c8f0f0);   // vtable InputTextRenderComponent
        Str* s150 = reinterpret_cast<Str*>(comp + 0x150);
        s150->ptr = s150->buf;
        s150->buf[0] = 0;
        s150->length = 0;
        Str n;
        Lit(&n, "InputTextRender", 15);
        StrGuard sg{&n};
        sub_140ad2440(comp + 0x18, &n);
        sg.armed = false;
        cg.armed = false;
        Dispose(&n);
    }
    char* added = sub_1405e92c0(ent, comp);
    char* touch = static_cast<char*>(sub_140af2030(0xd8));
    {
        MemGuard mg{touch, 0xd8};
        sub_1406160c0(touch);
        mg.armed = false;
    }
    sub_1405e92c0(ent, touch);
    {
        Str n;
        Lit(&n, "text", 4);
        StrGuard g{&n};
        sub_140627e00(sub_1405cfad0(added + 0x40, &n), text);
        g.armed = false;
        Dispose(&n);
    }
    char* db = ent + 0x78;
    {
        Str n;
        Lit(&n, "pos2d", 5);
        StrGuard g{&n};
        SetVec2(sub_1405cfad0(db, &n), x, y);
        g.armed = false;
        Dispose(&n);
    }
    char* font = sub_14062d9c0(sub_140008d50() + 0x2c0);
    float h = static_cast<float>(F(std::int16_t, font, 0x12));
    if (sizeX == 0.0f) sizeX = 10.0f * h;
    if (sizeY == 0.0f) sizeY = h + 6.0f;
    Str n;
    Lit(&n, "size2d", 6);
    StrGuard g{&n};
    SetVec2(sub_1405cfad0(db, &n), sizeX, sizeY);
    g.armed = false;
    Dispose(&n);
    return ent;
}

// 0x1405f7060  CreateSlider(Entity* pBG, float x, float y, float sizeX,
//              string buttonFileName, string left, string middle, string right)
// Returns the added SliderComponent.
char* CreateSlider(char* bg, float x, float y, float sizeX, Str* buttonFile, Str* left,
                   Str* middle, Str* right)
{
    float right_x = sizeX + x;
    float rect[4] = {x, y, right_x, 3.0f + y};
    sub_1405f6de0(bg, rect, 0xffffffffu);
    char* font = sub_14062d9c0(sub_140008d50() + 0x2c0);
    float h = static_cast<float>(F(std::int16_t, font, 0x12));
    float off;
    if (*GB_G(std::int32_t*, 0x140d099a0) > 480 || *GB_G(std::int32_t*, 0x140d099b0) > 480)
        off = 30.421875f + h;   // 0x140c8f188
    else
        off = 15.0f + h;        // 0x140c8f184
    float textY = y - off;
    {
        Str copy;
        copy.ptr = copy.buf;
        sub_1400883a0(&copy, left->ptr, left->length);
        StrGuard cg{&copy};
        Str n;
        Lit(&n, "txt", 3);
        StrGuard ng{&n};
        sub_1405f63c0(bg, n.ptr, 3, x, textY, &copy);
        ng.armed = false;
        Dispose(&n);
        cg.armed = false;
        Dispose(&copy);
    }
    char* mid;
    {
        Str copy;
        copy.ptr = copy.buf;
        sub_1400883a0(&copy, middle->ptr, middle->length);
        StrGuard cg{&copy};
        Str n;
        Lit(&n, "txt", 3);
        StrGuard ng{&n};
        mid = sub_1405f63c0(bg, n.ptr, 3, 0.5f * sizeX + x, textY, &copy);
        ng.armed = false;
        Dispose(&n);
        cg.armed = false;
        Dispose(&copy);
    }
    sub_1405f2fa0(mid);
    char* rgt;
    {
        Str copy;
        copy.ptr = copy.buf;
        sub_1400883a0(&copy, right->ptr, right->length);
        StrGuard cg{&copy};
        Str n;
        Lit(&n, "txt", 3);
        StrGuard ng{&n};
        rgt = sub_1405f63c0(bg, n.ptr, 3, right_x, textY, &copy);
        ng.armed = false;
        Dispose(&n);
        cg.armed = false;
        Dispose(&copy);
    }
    sub_1405f2e60(rgt, 3);
    char* sliderEnt;
    {
        MemGuard mg{sub_140af2030(0xf8), 0xf8};
        Str n;
        Lit(&n, "SliderEnt", 9);
        StrGuard ng{&n};
        sliderEnt = NewEntityFromStr(bg, &n, &mg);
        ng.armed = false;
        Dispose(&n);
    }
    char* comp = static_cast<char*>(sub_140af2030(0xf0));
    {
        MemGuard mg{comp, 0xf0};
        sub_1405eb320(comp);
        BaseGuard bg2{comp};
        F(std::uint64_t, comp, 0xe0) = 0;
        F(void*, comp, 0) = GB_GP(char, 0x140c8efd0);   // vtable SliderComponent
        CStr n("Slider");
        sub_140ad2440(comp + 0x18, &n.s);
        n.done();
        bg2.armed = false;
        mg.armed = false;
    }
    char* sliderComp = sub_1405e92c0(sliderEnt, comp);
    char* button;
    {
        Str copy;
        copy.ptr = copy.buf;
        sub_1400883a0(&copy, buttonFile->ptr, buttonFile->length);
        StrGuard cg{&copy};
        Str n;
        Lit(&n, "sliderButton", 12);
        StrGuard ng{&n};
        button = sub_1405f0c40(sliderEnt, n.ptr, 12, &copy, 0.0f, 0.0f, true);
        ng.armed = false;
        Dispose(&n);
        cg.armed = false;
        Dispose(&copy);
    }
    float s;
    if (*GB_G(std::int32_t*, 0x140d099a0) > 480 || *GB_G(std::int32_t*, 0x140d099b0) > 480)
        s = 1.0f;
    else
        s = 0.7f;
    char* bdb = button + 0x78;
    {
        Str n;
        Lit(&n, "scale2d", 7);
        StrGuard g{&n};
        Variant* v = sub_1405cfad0(bdb, &n);
        void* sig = v->sig_on_changed;
        v->type = 3;
        F(float, v->var, 0) = s;
        F(float, v->var, 4) = s;
        Changed(v, sig);
        g.armed = false;
        Dispose(&n);
    }
    float bw;
    {
        Str n;
        Lit(&n, "size2d", 6);
        StrGuard g{&n};
        Variant* v = sub_1405cfad0(bdb, &n);
        if (v->type == 0) {
            v->type = 3;
            F(std::uint64_t, v->var, 0) = 0;
            void* sig = v->sig_on_changed;
            if (sig == nullptr) {
                bw = 0.0f;
                goto have_bw;
            }
            sub_140088ca0(F(void*, sig, 8), v);
        }
        bw = F(float, v->var, 0);
    have_bw:
        g.armed = false;
        Dispose(&n);
    }
    char* sdb = sliderEnt + 0x78;
    float half = bw * 0.5f;
    {
        Str n;
        Lit(&n, "pos2d", 5);
        StrGuard g{&n};
        Variant* v = sub_1405cfad0(sdb, &n);
        void* sig = v->sig_on_changed;
        v->type = 3;
        F(float, v->var, 4) = y;
        F(float, v->var, 0) = 0.5f * half + x;
        Changed(v, sig);
        g.armed = false;
        Dispose(&n);
    }
    {
        Str n;
        Lit(&n, "size2d", 6);
        StrGuard g{&n};
        Variant* v = sub_1405cfad0(sdb, &n);
        void* sig = v->sig_on_changed;
        v->type = 3;
        F(float, v->var, 4) = 0.0f;
        F(float, v->var, 0) = sizeX - half;
        Changed(v, sig);
        g.armed = false;
        Dispose(&n);
    }
    sub_1405f2f00(button);
    CStr n("sliderButton");
    Variant* v = sub_1405cfad0(sdb, &n.s);
    void* sig = v->sig_on_changed;
    v->type = 6;
    v->pvoid = button;
    Changed(v, sig);
    n.done();
    return sliderComp;
}

// 0x1405f7e30  CreateScrollingTextBoxEntity(parent, string entName, vPos.x, vPos.y,
//              CL_Vec2f* vSize, string msg)
char* CreateScrollingTextBoxEntity(char* parent, Str* entName, float px, float py, Vec2f* vSize,
                                   Str* msg)
{
    float sx = vSize->x;
    float sy = vSize->y;
    char* scroll;
    {
        MemGuard mg{sub_140af2030(0xf8), 0xf8};
        CStr n("scroll");
        scroll = NewEntityFromStr(parent, &n.s, &mg);
        n.done();
    }
    char* sdb = scroll + 0x78;
    {
        CStr n("pos2d");
        SetVec2(sub_1405cfad0(sdb, &n.s), px, py);
        n.done();
    }
    {
        CStr n("size2d");
        SetVec2(sub_1405cfad0(sdb, &n.s), sx, sy);
        n.done();
    }
    {
        char* c = static_cast<char*>(sub_140af2030(0xd8));
        {
            MemGuard mg{c, 0xd8};
            sub_1406160c0(c);
            mg.armed = false;
        }
        sub_1405e92c0(scroll, c);
    }
    char* scrollComp;
    {
        char* c = static_cast<char*>(sub_140af2030(0x158));
        {
            MemGuard mg{c, 0x158};
            sub_14060f480(c);
            mg.armed = false;
        }
        scrollComp = sub_1405e92c0(scroll, c);
    }
    {
        char* c = static_cast<char*>(sub_140af2030(0xc0));
        {
            MemGuard mg{c, 0xc0};
            sub_1406065a0(c);
            mg.armed = false;
        }
        sub_1405e92c0(scroll, c);
    }
    {
        CStr n("fingerTracking");
        Variant* v = sub_1405cfad0(scrollComp + 0x40, &n.s);
        void* sig = v->sig_on_changed;
        v->type = 5;
        F(std::uint32_t, v->var, 0) = 1;
        Changed(v, sig);
        n.done();
    }
    {
        char* c = static_cast<char*>(sub_140af2030(0x100));
        {
            MemGuard mg{c, 0x100};
            sub_14060f3b0(c);
            mg.armed = false;
        }
        sub_1405e92c0(scroll, c);
    }
    char* child;
    {
        MemGuard mg{sub_140af2030(0xf8), 0xf8};
        CStr n("scroll_child");
        child = NewEntityFromStr(scroll, &n.s, &mg);
        n.done();
    }
    {
        char* c = static_cast<char*>(sub_140af2030(0xd0));
        {
            MemGuard mg{c, 0xd0};
            sub_14060f300(c);
            mg.armed = false;
        }
        sub_1405e92c0(scroll, c);
    }
    char* ent;
    {
        MemGuard mg{sub_140af2030(0xf8), 0xf8};
        Str nm;
        nm.ptr = nm.buf;
        sub_1400883a0(&nm, entName->ptr, entName->length);
        StrGuard sg{&nm};
        ent = NewEntityFromStr(child, &nm, &mg);
        sg.armed = false;
        Dispose(&nm);
    }
    {
        // vSize -= trunc(screen * (2, 10) / (480, 320))
        std::int32_t scrX = *GB_G(std::int32_t*, 0x140d099a0);
        std::int32_t scrY = *GB_G(std::int32_t*, 0x140d099b0);
        float ax = static_cast<float>(scrX) * 2.0f;
        float ay = static_cast<float>(scrY) * 10.0f;
        ax = ax / 480.0f;
        ay = ay / 320.0f;
        float tx = static_cast<float>(static_cast<std::int32_t>(ax));
        float ty = static_cast<float>(static_cast<std::int32_t>(ay));
        float vx = vSize->x - tx;
        float vy = vSize->y - ty;
        vSize->x = vx;
        vSize->y = vy;
    }
    char* tb = static_cast<char*>(sub_140af2030(0x178));
    {
        MemGuard mg{tb, 0x178};
        sub_1406280c0(tb);
        mg.armed = false;
    }
    char* edb = ent + 0x78;
    char* tbc = sub_1405e92c0(ent, tb);
    {
        CStr n("size2d");
        SetVec2Raw(sub_1405cfad0(edb, &n.s), F(std::uint64_t, vSize, 0));
        n.done();
    }
    char* cdb = tbc + 0x40;
    {
        CStr n("fontScale");
        Variant* v = sub_1405cfad0(cdb, &n.s);
        void* sig = v->sig_on_changed;
        v->type = 1;
        F(float, v->var, 0) = 1.0f;
        Changed(v, sig);
        n.done();
    }
    {
        CStr n("text");
        sub_140627e00(sub_1405cfad0(cdb, &n.s), msg);
        n.done();
    }
    {
        CStr n("textAlignment");
        Variant* v = sub_1405cfad0(cdb, &n.s);
        void* sig = v->sig_on_changed;
        v->type = 5;
        F(std::uint32_t, v->var, 0) = 0;
        Changed(v, sig);
        n.done();
    }
    {
        CStr n("ResizeScrollBounds");
        void* fo = sub_1405cff00(sdb, &n.s);
        ConnectFree(fo, &sub_1405f22e0);
        n.done();
    }
    Variant tmp;   // Variant(pScroll)
    tmp.str.buf[0] = 0;
    tmp.str.ptr = tmp.str.buf;
    tmp.str.length = 0;
    tmp.sig_on_changed = nullptr;
    tmp.type = 6;
    tmp.pvoid = scroll;
    VariantGuard tg{&tmp};
    VList vl;
    vl.v[0].type = 6;
    vl.v[0].pvoid = scroll;
    std::memcpy(vl.v[0].var, tmp.var, 16);
    sub_140ad2440(&vl.v[0].str, &tmp.str);
    Changed(&vl.v[0], vl.v[0].sig_on_changed);
    tg.armed = false;
    sub_140622750(&tmp);
    {
        std::int32_t timing = sub_1405bf190();
        CStr n("ResizeScrollBounds");
        sub_1405d3900(GB_G(void*, 0x140d04a50), scroll, 1, &n.s, &vl, timing);
        n.done();
    }
    {
        CStr n("OnSizeChanged");
        void* fo = sub_1405cff00(edb, &n.s);
        ConnectFree(fo, &sub_1405f4310);
        n.done();
    }
    return ent;
}

#undef F

}  // namespace proton

GB_HOOK(0x1405f48b0, proton::TypeTextLabelEntity)
GB_HOOK(0x1405f4ff0, proton::SendFakeInputMessageToEntity)
GB_HOOK(0x1405f5300, proton::SetScrollProgressEntity)
GB_HOOK(0x1405f69d0, proton::CreateInputTextEntity)
GB_HOOK(0x1405f7060, proton::CreateSlider)
GB_HOOK(0x1405f7e30, proton::CreateScrollingTextBoxEntity)
