// Batch gt-0384 (work/batches.json index 383): Proton EntityUtils checkbox
// helpers (upstream shared/Entity/EntityUtils.cpp, LTO-specialised, built
// into the gt-app range).  Translated from
// rebuild-asm/text/chunks/1405f47c0.asm lines 9481-10175; Hex-Rays dropped
// the float argument of OneTimeBobEntity and the arguments of the
// string::_M_dispose calls.
//
//   0x1405ff2f0  SetCheckBoxChecked(Entity*, bool bChecked)  (bShowAnim dropped by LTO)
//   0x1405ffe90  OnCheckboxToggle(VariantList*)
//
// Callees: 0x1405ee060 OneTimeBobEntity(ent, -10.0f, 0, 100),
//          0x1405cfad0 VariantDB::GetVar, 0x1405ea280
//          AnimateStopEntityAndSetFrame(ent, frame, 0), 0x1405f62e0
//          IsCheckboxChecked.  StringFromStartMatches is inlined (32-bit index).
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include "../../include_pending/batch_383_types.hpp"

using gt::inventory::CxxString;
using gt::ui::b383::Entity;
using gt::ui::b383::ListNode;
using gt::ui::b383::Variant;
using gt::ui::b383::VariantList;

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);                             // operator delete(void*, size_t)
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
void sub_140acf650(void* str);                                               // string::_M_dispose
void sub_1400883a0(void* str, const char* src, std::uint64_t len);          // string::_M_construct
void sub_140075c40(void* str, const char* s, void* alloc);                  // string(const char*, const allocator&)
// original code
void sub_140088ca0(void* sig, void* variant);                              // signal operator()(Variant*)
Variant* sub_1405cfad0(void* db, void* key);                               // VariantDB::GetVar(const string&)
void sub_1405ee060(void* ent, float f, std::int32_t a3, std::int32_t a4);  // OneTimeBobEntity
void sub_1405ea280(void* ent, std::int32_t frame, std::int32_t a3);        // AnimateStopEntityAndSetFrame
std::uint8_t sub_1405f62e0(void* ent);                                     // IsCheckboxChecked
void sub_1405ff2f0(void* ent, std::uint8_t checked);                       // SetCheckBoxChecked (this batch)
}

namespace gt::ui {
namespace {

inline void str_init_local(CxxString* s) { s->ptr = s->buf; }

// inline ~basic_string: free the heap buffer if not the local one
inline void str_free_inline(CxxString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->capacity + 1);
}

// inlined StringFromStartMatches(str, prefix): 32-bit running index
inline bool starts_with(const CxxString* str, const CxxString* prefix) {
    std::uint64_t plen = prefix->length;
    if (plen == 0) return true;
    std::uint64_t slen = str->length;
    if (slen == 0) return false;
    std::uint32_t i = 0;
    std::uint64_t idx = 0;
    for (;;) {
        if (static_cast<std::uint8_t>(str->ptr[idx]) != static_cast<std::uint8_t>(prefix->ptr[idx])) return false;
        ++i;
        idx = i;
        if (idx >= plen) return true;
        if (idx >= slen) return false;
    }
}

inline void sig_fire(void* sig, Variant* v) {
    sub_140088ca0(*reinterpret_cast<void**>(static_cast<char*>(sig) + 8), v);
}

// inlined Variant::GetUINT32()
inline std::uint32_t variant_get_uint32(Variant* v) {
    if (v->type == 0) {
        v->type = 5;
        *reinterpret_cast<std::uint32_t*>(v->var) = 0;
        if (v->sig != nullptr) sig_fire(v->sig, v);
    }
    return *reinterpret_cast<std::uint32_t*>(v->var);
}

// Children of `parent` whose name starts with "input_checkicon|" or
// "input_checkbox|" and whose "checked" var is non-zero.
std::uint32_t count_checked_children(Entity* parent) {
    ListNode* end = &parent->children;
    std::uint32_t checked = 0;
    for (ListNode* it = parent->children.next; it != end; it = it->next) {
        Entity* kid = static_cast<Entity*>(it->value);

        // inline-constructed literal "input_checkicon|" (16 chars via _M_create,
        // bytes from 0x140c8f870)
        CxxString lit;
        str_init_local(&lit);
        std::uint64_t cap = 0x10;
        lit.ptr = sub_140ad2550(&lit, &cap, 0);
        lit.capacity = cap;
        std::memcpy(lit.ptr, "input_checkicon|", 16);
        lit.ptr[cap] = 0;
        lit.length = cap;

        CxxString name;
        str_init_local(&name);
        sub_1400883a0(&name, kid->name.ptr, kid->name.length);

        bool match;
        if (starts_with(&name, &lit)) {
            match = true;
        } else {
            CxxString lit2;
            std::uint8_t alloc;
            sub_140075c40(&lit2, "input_checkbox|", &alloc);
            CxxString name2;
            str_init_local(&name2);
            sub_1400883a0(&name2, kid->name.ptr, kid->name.length);
            match = starts_with(&name2, &lit2);
            sub_140acf650(&name2);
            sub_140acf650(&lit2);
        }
        str_free_inline(&name);
        str_free_inline(&lit);

        if (match) {
            CxxString key;
            std::uint8_t alloc;
            sub_140075c40(&key, "checked", &alloc);
            Variant* v = sub_1405cfad0(kid->shared_db, &key);
            std::uint32_t val = variant_get_uint32(v);
            sub_140acf650(&key);
            checked += (val != 0) ? 1u : 0u;
        }
    }
    return checked;
}

// parent->GetVar(name)->GetUINT32(), preceded by the discarded GetVar of the
// "if (GetParent()->GetVar(name))" test.
std::uint32_t parent_get_uint32(Entity* self, const char* nm) {
    std::uint8_t alloc;
    CxxString key;
    sub_140075c40(&key, nm, &alloc);
    sub_1405cfad0(self->parent->shared_db, &key);
    sub_140acf650(&key);

    Entity* parent = self->parent;
    sub_140075c40(&key, nm, &alloc);
    Variant* v = sub_1405cfad0(parent->shared_db, &key);
    std::uint32_t val = variant_get_uint32(v);
    sub_140acf650(&key);
    return val;
}

// StringFromStartMatches(self->GetName(), "input_checkicon|")
bool self_is_checkicon(Entity* self) {
    CxxString lit;
    std::uint8_t alloc;
    sub_140075c40(&lit, "input_checkicon|", &alloc);
    CxxString name;
    str_init_local(&name);
    sub_1400883a0(&name, self->name.ptr, self->name.length);
    bool r = starts_with(&name, &lit);
    str_free_inline(&name);
    str_free_inline(&lit);
    return r;
}

// GetVar(name)->Set(type, raw32): sig read before the writes, then fired
void set_var32(Entity* self, const char* nm, std::int32_t type, std::uint32_t raw, bool dispose_call) {
    CxxString key;
    std::uint8_t alloc;
    sub_140075c40(&key, nm, &alloc);
    Variant* v = sub_1405cfad0(self->shared_db, &key);
    void* sig = v->sig;
    v->type = type;
    *reinterpret_cast<std::uint32_t*>(v->var) = raw;
    if (sig != nullptr) sig_fire(sig, v);
    if (dispose_call)
        sub_140acf650(&key);
    else
        str_free_inline(&key);
}

}  // namespace

// 0x1405ff2f0
void SetCheckBoxChecked(Entity* self, std::uint8_t bChecked) {
    sub_1405ee060(self, -10.0f, 0, 100);  // OneTimeBobEntity (float at 0x140c8f868)
    if (bChecked == 0) {
        if (self->parent != nullptr) {
            std::uint32_t minCheck = parent_get_uint32(self, "min_checks");
            if (minCheck != 0) {
                Entity* parent = self->parent;
                if (parent->children.next == &parent->children) return;
                std::uint32_t checked = count_checked_children(parent);
                if (checked <= minCheck) return;
            }
        }
        set_var32(self, "checked", 5, 0, false);
        if (self_is_checkicon(self)) {
            set_var32(self, "alpha", 1, 0x3e99999au, true);  // 0.3f
            return;
        }
        sub_1405ea280(self, 0, 0);
        return;
    }

    if (self->parent != nullptr) {
        std::uint32_t maxCheck = parent_get_uint32(self, "max_checks");
        if (maxCheck != 0) {
            Entity* parent = self->parent;
            if (parent->children.next != &parent->children) {
                std::uint32_t checked = count_checked_children(parent);
                if (checked >= maxCheck) return;
            }
        }
    }
    set_var32(self, "checked", 5, 1, false);
    if (self_is_checkicon(self)) {
        set_var32(self, "alpha", 1, 0x3f800000u, true);  // 1.0f
        return;
    }
    sub_1405ea280(self, 1, 0);
}

// 0x1405ffe90
void OnCheckboxToggle(VariantList* list) {
    Variant* v = &list->v[1];
    if (v->type == 0) {  // inlined Variant::GetEntity()
        void* sig = v->sig;
        v->type = 6;
        v->pvoid = nullptr;
        if (sig != nullptr) sig_fire(sig, v);
    }
    void* ent = v->pvoid;
    std::uint8_t checked = sub_1405f62e0(ent);
    sub_1405ff2f0(ent, static_cast<std::uint8_t>(checked ^ 1));
}

}  // namespace gt::ui

GB_HOOK(0x1405ff2f0, gt::ui::SetCheckBoxChecked)
GB_HOOK(0x1405ffe90, gt::ui::OnCheckboxToggle)
