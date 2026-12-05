// Batch pr-0193 (index 192): Proton SDK GUI component helper.
// 0x140294130: lays out the entity at +0x38 from double params of the object at +0x98,
// then tail-calls 0x140293ad0 on that object.
#include <cstdint>
#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void sub_1405fa930(void* out, void* p);          // returns an 8-byte vec2 via hidden pointer
void sub_1405fab70(void* entity, void* vec2);    // set pos2d (by pointer)
void sub_1405faa00(void* entity, void* vec2);    // set size2d (by pointer)
std::uint64_t sub_140293ad0(void* obj);
}

namespace proton {

struct Vec2f_193 { float x, y; };

std::uint64_t sub_140294130(void* self)
{
    void* entity = GB_FIELD(void*, self, 0x38);
    Vec2f_193 out;
    sub_1405fa930(&out, GB_FIELD(void*, entity, 0xd0));
    char* params = GB_FIELD(char*, self, 0x98);
    float a = static_cast<float>(*reinterpret_cast<double*>(params + 0x30));
    a = a * GB_G(float, 0x140c152cc);  // 3.0f
    float b = static_cast<float>(*reinterpret_cast<double*>(params + 0x38));
    float t = out.x - b;
    t = t - a;
    t = (t > a) ? t : a;               // maxss t, a
    Vec2f_193 v;
    v.x = t;
    v.y = a;
    sub_1405fab70(entity, &v);
    v.x = b;
    v.y = b;
    sub_1405faa00(entity, &v);
    return sub_140293ad0(GB_FIELD(void*, self, 0x98));
}

} // namespace proton

GB_HOOK(0x140294130, proton::sub_140294130)
