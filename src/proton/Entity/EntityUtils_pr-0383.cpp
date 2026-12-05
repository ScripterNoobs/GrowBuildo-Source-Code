// Batch pr-0383 (index 382): Proton EntityUtils helpers (shared/Entity/EntityUtils.cpp)
// GetSize2DEntity/SetSize2DEntity, GetPos2DEntity/SetPos2DEntity,
// GetScale2DEntity/SetScale2DEntity, SetVisibleEntity, ActivateTextInputEntity,
// GetScreenPos2DEntity.  Translated from the assembly (out/cache/text.dis
// 0x1405fa930..0x1405fb167), cross-checked with Hex-Rays.  Landing pads of the
// original (dispose the temporary std::string, resume) are reproduced with a
// guard that calls the original basic_string::_M_dispose on unwind only.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_382_types.hpp"

using proton::b382::RawStr;
using proton::b382::Variant;

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);                          // operator delete(void*, size_t)
void sub_140acf650(void* str);                                            // basic_string::_M_dispose
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);   // basic_string::_M_create
Variant* sub_1405cfad0(void* vardb, RawStr* name);                        // VariantDB::GetVar
void sub_140088ca0(void* sig_impl, void* variant);                        // Variant onChanged signal call
void* sub_1405e98f0(void* ent, RawStr* name);                             // Entity::GetComponentByName
char* sub_1405cff00(void* vardb, RawStr* name);                           // VariantDB::GetFunction
void sub_14008d190(void* sig_impl, void* vlist);                          // signal<void(VariantList*)>::operator()
void* sub_1405c0e40(float* out, const void* size, std::uint32_t alignment);  // GetAlignmentOffset
float* sub_1405faaa0(float* out, void* ent);                              // GetPos2DEntity
float* sub_1405faf30(float* out, void* ent, const float* add);            // GetScreenPos2DEntity
}

namespace proton {

namespace {

struct DisposeGuard {
    RawStr* s;
    bool armed;
    ~DisposeGuard() {
        if (armed) sub_140acf650(s);
    }
};

inline void SetLiteral(RawStr& s, const char* lit, std::uint64_t len) {
    s.p = s.buf;
    std::memcpy(s.buf, lit, len);
    s.buf[len] = 0;
    s.n = len;
}

inline void FreeLocal(RawStr& s) {
    if (s.p != s.buf) sub_140af1ff0(s.p, s.cap + 1);
}

// Inlined Variant::GetVector2(): an unused Variant becomes a zero vector2
// (firing its onChanged signal when it has one).
inline void GetVector2Inline(Variant* v, float* out) {
    float x;
    float y;
    if (v->type == 0) {
        void* sig = v->sig_on_changed;
        v->type = 3;
        GB_FIELD(std::uint64_t, v->var, 0) = 0;
        if (sig == nullptr) {
            x = 0.0f;
            y = 0.0f;
            out[0] = x;
            out[1] = y;
            return;
        }
        sub_140088ca0(GB_FIELD(void*, sig, 0x8), v);
    }
    x = GB_FIELD(float, v->var, 0);
    y = GB_FIELD(float, v->var, 4);
    out[0] = x;
    out[1] = y;
}

inline float* GetVec2Var(float* result, void* ent, const char* lit, std::uint64_t len) {
    RawStr name;
    SetLiteral(name, lit, len);
    DisposeGuard g{&name, true};
    Variant* v = sub_1405cfad0(static_cast<char*>(ent) + 0x78, &name);
    GetVector2Inline(v, result);
    g.armed = false;
    FreeLocal(name);
    return result;
}

inline void SetVec2Var(void* ent, const std::uint64_t* vec, const char* lit, std::uint64_t len) {
    RawStr name;
    SetLiteral(name, lit, len);
    DisposeGuard g{&name, true};
    Variant* v = sub_1405cfad0(static_cast<char*>(ent) + 0x78, &name);
    v->type = 3;
    GB_FIELD(std::uint64_t, v->var, 0) = *vec;
    void* sig = v->sig_on_changed;
    if (sig != nullptr) sub_140088ca0(GB_FIELD(void*, sig, 0x8), v);
    g.armed = false;
    FreeLocal(name);
}

}  // namespace

// CL_Vec2f GetSize2DEntity(Entity*)  (result by hidden pointer)
float* GetSize2DEntity(float* result, void* ent) { return GetVec2Var(result, ent, "size2d", 6); }
// void SetSize2DEntity(Entity*, const CL_Vec2f&)
void SetSize2DEntity(void* ent, const std::uint64_t* v) { SetVec2Var(ent, v, "size2d", 6); }
float* GetPos2DEntity(float* result, void* ent) { return GetVec2Var(result, ent, "pos2d", 5); }
void SetPos2DEntity(void* ent, const std::uint64_t* v) { SetVec2Var(ent, v, "pos2d", 5); }
float* GetScale2DEntity(float* result, void* ent) { return GetVec2Var(result, ent, "scale2d", 7); }
void SetScale2DEntity(void* ent, const std::uint64_t* v) { SetVec2Var(ent, v, "scale2d", 7); }

// void SetVisibleEntity(Entity*, bool)
void SetVisibleEntity(void* ent, bool visible) {
    if (ent == nullptr) return;
    RawStr name;
    SetLiteral(name, "visible", 7);
    DisposeGuard g{&name, true};
    Variant* v = sub_1405cfad0(static_cast<char*>(ent) + 0x78, &name);
    v->type = 5;
    GB_FIELD(std::uint32_t, v->var, 0) = static_cast<std::uint8_t>(visible);
    void* sig = v->sig_on_changed;
    if (sig != nullptr) sub_140088ca0(GB_FIELD(void*, sig, 0x8), v);
    g.armed = false;
    FreeLocal(name);
}

// void ActivateTextInputEntity(Entity*)  (component pointer used unchecked, as upstream)
void ActivateTextInputEntity(void* ent) {
    if (ent == nullptr) return;
    RawStr name;
    SetLiteral(name, "InputTextRender", 15);
    DisposeGuard g{&name, true};
    void* comp = sub_1405e98f0(ent, &name);
    FreeLocal(name);

    // second temporary: "ActivateKeyboard" (16 chars, heap via _M_create)
    name.p = name.buf;
    std::uint64_t len = 16;
    char* p = sub_140ad2550(&name, &len, 0);
    name.p = p;
    name.cap = len;
    std::memcpy(p, "ActivateKeyboard", 16);
    name.p[len] = 0;
    name.n = len;
    char* fn = sub_1405cff00(static_cast<char*>(comp) + 0x40, &name);
    sub_14008d190(GB_FIELD(void*, fn, 0x18), nullptr);
    g.armed = false;
    FreeLocal(name);
}

// CL_Vec2f GetScreenPos2DEntity(Entity*, CL_Vec2f vRecursivePosToAdd)
float* GetScreenPos2DEntity(float* result, void* ent, const float* add) {
    float pos[2];
    sub_1405faaa0(pos, ent);
    float x = pos[0];
    float y = pos[1];
    char* db = static_cast<char*>(ent) + 0x78;

    RawStr name;
    SetLiteral(name, "alignment", 9);
    DisposeGuard g{&name, true};
    Variant* v = sub_1405cfad0(db, &name);
    std::uint32_t alignment = 0;
    bool have = true;
    if (v->type == 0) {
        void* sig = v->sig_on_changed;
        v->type = 5;
        GB_FIELD(std::uint32_t, v->var, 0) = 0;
        if (sig == nullptr) {
            have = false;
        } else {
            sub_140088ca0(GB_FIELD(void*, sig, 0x8), v);
        }
    }
    if (have) alignment = GB_FIELD(std::uint32_t, v->var, 0);
    FreeLocal(name);

    if (have && alignment != 0) {
        SetLiteral(name, "size2d", 6);
        Variant* s = sub_1405cfad0(db, &name);
        if (s->type == 0) {
            void* sig = s->sig_on_changed;
            s->type = 3;
            GB_FIELD(std::uint64_t, s->var, 0) = 0;
            if (sig != nullptr) sub_140088ca0(GB_FIELD(void*, sig, 0x8), s);
        }
        float off[2];
        sub_1405c0e40(off, s->var, alignment);
        float ox = off[0];
        float oy = off[1];
        FreeLocal(name);
        x = x - ox;
        y = y - oy;
    }
    g.armed = false;

    float sx = add[0] + x;
    float sy = add[1] + y;
    void* parent = GB_FIELD(void*, ent, 0xd0);
    if (parent != nullptr) {
        float sum[2] = {sx, sy};
        sub_1405faf30(result, parent, sum);
    } else {
        result[0] = sx;
        result[1] = sy;
    }
    return result;
}

}  // namespace proton

GB_HOOK(0x1405fa930, proton::GetSize2DEntity)
GB_HOOK(0x1405faa00, proton::SetSize2DEntity)
GB_HOOK(0x1405faaa0, proton::GetPos2DEntity)
GB_HOOK(0x1405fab70, proton::SetPos2DEntity)
GB_HOOK(0x1405fac10, proton::GetScale2DEntity)
GB_HOOK(0x1405face0, proton::SetScale2DEntity)
GB_HOOK(0x1405fad80, proton::SetVisibleEntity)
GB_HOOK(0x1405fae20, proton::ActivateTextInputEntity)
GB_HOOK(0x1405faf30, proton::GetScreenPos2DEntity)
