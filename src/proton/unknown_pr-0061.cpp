// pr-0061: two GUI helper functions (proton-sdk-engine origin, LTO-merged;
// no matching upstream Proton function identified).
//
// 0x1405fa930: Vec2f size-of-entity (hidden result ptr, entity)      [likely GetSize2DEntity]
// 0x1405faaa0: Vec2f position-of-entity (hidden result ptr, entity)  [likely GetPos2DEntity]
// 0x1405e9310: child lookup by name (entity, std::string*)           [likely GetEntityByName]
// Constant 0x140bd8700 = {0.5f, 0.5f, 0, 0}.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_inventory.hpp>

using gt::inventory::CxxString;
using gt::inventory::Vec2f;

extern "C" {
void* sub_1405fa930(Vec2f* out, void* ent);
void* sub_1405faaa0(Vec2f* out, void* ent);
void* sub_1405e9310(void* ent, CxxString* name);
void sub_14010b650(void* a, void* ent);
void* sub_140008d50();
void sub_1405d2c10(void* self, float x, float y, std::uint32_t flag);
std::int64_t sub_1405d2f40(void* self, float x, float y, std::uint32_t flag);
}

namespace proton {

// 0x14010b5b0: result = (pos(root+0x190) + pos(root+0x188)) + pos(ent) + size(ent)*0.5
// a2 points to an object whose first qword is a pointer to the owner (+0x188/+0x190 entities).
Vec2f* sub_14010b5b0(Vec2f* result, void** owner_ref, void* ent) {
    const float* half = GB_GP(const float, 0x140bd8700);
    Vec2f size;
    sub_1405fa930(&size, ent);
    float hx = size.x * half[0];
    float hy = size.y * half[1];
    Vec2f pos;
    sub_1405faaa0(&pos, ent);
    char* owner = static_cast<char*>(*owner_ref);
    Vec2f p1;
    sub_1405faaa0(&p1, *reinterpret_cast<void**>(owner + 0x190));
    Vec2f p2;
    sub_1405faaa0(&p2, *reinterpret_cast<void**>(owner + 0x188));
    float x = p1.x + p2.x;
    float y = p1.y + p2.y;
    x = x + pos.x;
    y = y + pos.y;
    x = x + hx;
    y = y + hy;
    result->x = x;
    result->y = y;
    return result;
}

// 0x14010b830: closure {owner**, arg, owner2**}; finds child "check_touch" and
// passes its centre to two calls on the global object referenced by 0x140d04a50.
std::int64_t sub_14010b830(void** ctx) {
    char* owner = static_cast<char*>(*static_cast<void**>(ctx[0]));
    CxxString name;
    name.ptr = name.buf;
    __builtin_memcpy(name.buf, "check_touch", 12);
    name.length = 11;
    void* ent = sub_1405e9310(*reinterpret_cast<void**>(owner + 0x190), &name);
    sub_14010b650(ctx[1], ent);
    char* owner2 = static_cast<char*>(*static_cast<void**>(ctx[2]));
    const float c = GB_G(const float, 0x140bd8700);
    Vec2f size;
    sub_1405fa930(&size, ent);
    float hy = size.y * c;
    float hx = size.x * c;
    Vec2f pos;
    sub_1405faaa0(&pos, ent);
    Vec2f p1;
    sub_1405faaa0(&p1, *reinterpret_cast<void**>(owner2 + 0x190));
    Vec2f p2;
    sub_1405faaa0(&p2, *reinterpret_cast<void**>(owner2 + 0x188));
    float y = ((p1.y + p2.y) + pos.y) + hy;
    float x = ((p1.x + p2.x) + pos.x) + hx;
    void* target = GB_G(void*, 0x140d04a50);
    std::uint8_t f1 = *(static_cast<std::uint8_t*>(sub_140008d50()) + 0x1e4);
    sub_1405d2c10(target, x, y, static_cast<std::uint8_t>(f1 ^ 1));
    std::uint8_t f2 = *(static_cast<std::uint8_t*>(sub_140008d50()) + 0x1e4);
    return sub_1405d2f40(target, x, y, static_cast<std::uint8_t>(f2 ^ 1));
}

}  // namespace proton

GB_HOOK(0x14010b5b0, proton::sub_14010b5b0)
GB_HOOK(0x14010b830, proton::sub_14010b830)
