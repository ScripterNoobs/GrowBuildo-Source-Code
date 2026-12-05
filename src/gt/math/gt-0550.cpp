// gt-0550: mingw-w64 libm sincosf / sincos (combined sin+cos of one argument).
// Both call the original sinf/cosf (sin/cos) entries in order and store the
// results through the two output pointers; xmm6 preserves the argument.
// The callees are declared under asm-label aliases on purpose so GCC does not
// recognise sin+cos and fold the pair back into a call to sincos itself.
#include <gb/hook.hpp>

extern "C" float gb_orig_sinf(float x) __asm__("sinf");   // 0x1409e1570
extern "C" float gb_orig_cosf(float x) __asm__("cosf");   // 0x1409e14f0
extern "C" double gb_orig_sin(double x) __asm__("sin");   // 0x1409e1568
extern "C" double gb_orig_cos(double x) __asm__("cos");   // 0x1409e14e8

namespace gt::math {

void sincosf(float x, float* sinp, float* cosp)
{
    *sinp = gb_orig_sinf(x);
    *cosp = gb_orig_cosf(x);
}

void sincos(double x, double* sinp, double* cosp)
{
    *sinp = gb_orig_sin(x);
    *cosp = gb_orig_cos(x);
}

} // namespace gt::math

GB_HOOK(0x1409e1690, gt::math::sincosf)
GB_HOOK(0x1409e16d0, gt::math::sincos)
