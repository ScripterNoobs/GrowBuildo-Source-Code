// Batch gt-0076 (index 75): four small gt-app functions near 0x140151e80.
// Translated 1:1 from text/chunks/140146930.asm (Hex-Rays used as a hint).
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_inventory.hpp>   // Vec2f

using gt::inventory::Vec2f;

extern "C" std::uint64_t sub_140123d00(void* p);
extern "C" Vec2f* sub_1405fa930(Vec2f* out, void* entity);
extern "C" std::int32_t sub_1405f3040(void* entity);
extern "C" Vec2f* sub_1405c0e40(Vec2f* out, const Vec2f* in, std::int32_t v);
extern "C" Vec2f* sub_1405faaa0(Vec2f* out, void* entity);

namespace gt::chat {

// 0x140151e80: 48-bit LCG (drand48 constants). The state lives behind the
// pointer stored at 0x140d04bc0.
std::uint64_t sub_140151e80() {
    std::uint64_t* state = GB_G(std::uint64_t*, 0x140d04bc0);
    std::uint64_t v = (0x5deece66dULL * *state + 0xb) & 0xffffffffffffULL;
    *state = v;
    return v >> 17;
}

// 0x140151eb0: function-object manager style callback (dest, src, op).
// op 0 -> store address of the original object at 0x140bdf798,
// op 1 -> copy src pointer, other -> nothing. Always returns 0.
std::uint64_t sub_140151eb0(void** dest, void* src, std::int32_t op) {
    if (op == 0) {
        *dest = const_cast<char*>(GB_GP(const char, 0x140bdf798));
        return 0;
    }
    if (op == 1) *dest = src;
    return 0;
}

// 0x140151ee0: call 0x140123d00 on +0xa38; if byte +0xaa8 == 0 also on
// +0xa40 (tail call, its result is returned).
std::uint64_t sub_140151ee0(std::uint8_t* self) {
    std::uint64_t r = sub_140123d00(*reinterpret_cast<void**>(self + 0xa38));
    if (*(self + 0xaa8) != 0) return r;
    return sub_140123d00(*reinterpret_cast<void**>(self + 0xa40));
}

// 0x140151f20: hidden-result Vec2f computed from the entity at +0xa90:
//   result = (faaa0(e) - c0e40(fa930(e), f3040(e))) + fa930(e) * k
// with k = the two floats at 0x140bdf810; zero when the entity is null.
Vec2f* sub_140151f20(Vec2f* result, std::uint8_t* self) {
    void* e = *reinterpret_cast<void**>(self + 0xa90);
    if (e == nullptr) {
        *reinterpret_cast<std::uint64_t*>(result) = 0;
        return result;
    }
    Vec2f p;
    sub_1405fa930(&p, e);
    const float* k = GB_GP(const float, 0x140bdf810);
    float sx = p.x * k[0];
    float sy = p.y * k[1];
    std::int32_t n = sub_1405f3040(*reinterpret_cast<void**>(self + 0xa90));
    Vec2f q;
    sub_1405fa930(&q, *reinterpret_cast<void**>(self + 0xa90));
    Vec2f a;
    sub_1405c0e40(&a, &q, n);
    Vec2f b;
    sub_1405faaa0(&b, *reinterpret_cast<void**>(self + 0xa90));
    float dx = b.x - a.x;
    float dy = b.y - a.y;
    result->x = dx + sx;
    result->y = dy + sy;
    return result;
}

}  // namespace gt::chat

GB_HOOK(0x140151e80, gt::chat::sub_140151e80)
GB_HOOK(0x140151eb0, gt::chat::sub_140151eb0)
GB_HOOK(0x140151ee0, gt::chat::sub_140151ee0)
GB_HOOK(0x140151f20, gt::chat::sub_140151f20)
