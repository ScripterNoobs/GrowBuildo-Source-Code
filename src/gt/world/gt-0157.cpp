// Batch gt-0157 (index 156): two small world/tile-rendering helpers,
// translated 1:1 from text/chunks/140266190.asm.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" float atan2f(float y, float x);   // original import thunk 0x1409e14d0

namespace gt::world {

// layout of the closure captured by 0x140268ff0 (only referenced indirectly):
//   +0x00 -> output record, +0x08 -> source object, +0x10 -> float*
struct Closure_140268ff0 {
    std::uint8_t* out;     // +0x00
    std::uint8_t* src;     // +0x08
    const float* scalar;   // +0x10
};

// 0x140268ff0 (99 bytes): fills an output record from source +0x1aa0/+0x1aa4,
// a scalar duplicated into +8/+0xc, clears +0x10, and stores two globals
// (ints reached through pointers at 0x140d099a0 / 0x140d099b0) converted to
// float at +0x20/+0x24. rax = output record.
void* sub_140268ff0(Closure_140268ff0** pself) {
    Closure_140268ff0* c = *pself;
    std::uint8_t* src = c->src;
    std::uint8_t* out = c->out;
    const float* scalar = c->scalar;
    *reinterpret_cast<float*>(out + 0x0) = *reinterpret_cast<const float*>(src + 0x1aa0);
    *reinterpret_cast<float*>(out + 0x4) = *reinterpret_cast<const float*>(src + 0x1aa4);
    float s = *scalar;
    const std::int32_t* pB = GB_G(const std::int32_t*, 0x140d099b0);
    *reinterpret_cast<std::uint64_t*>(out + 0x10) = 0;
    std::int32_t b = *pB;
    const std::int32_t* pA = GB_G(const std::int32_t*, 0x140d099a0);
    *reinterpret_cast<float*>(out + 0x8) = s;
    *reinterpret_cast<float*>(out + 0xc) = s;
    std::int32_t a = *pA;
    *reinterpret_cast<float*>(out + 0x20) = static_cast<float>(a);
    *reinterpret_cast<float*>(out + 0x24) = static_cast<float>(b);
    return out;
}

// 0x140269060 (50 bytes): angle in degrees of the vector (b -> a):
// atan2f(a.y - b.y, a.x - b.x) * 180.0f / pi (float math). rcx unused.
float sub_140269060(void* /*unused*/, const float* a, const float* b) {
    float dx = a[0] - b[0];
    float dy = a[1] - b[1];
    float r = atan2f(dy, dx);
    r = r * 180.0f;
    return r / 3.14159274101257324f;
}

}  // namespace gt::world

GB_HOOK(0x140268ff0, gt::world::sub_140268ff0)
GB_HOOK(0x140269060, gt::world::sub_140269060)
