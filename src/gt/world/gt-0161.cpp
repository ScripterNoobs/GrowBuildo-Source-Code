// gt-0161: one function, referenced only by address (lea at 0x1401f6acd, stored
// into a table of callbacks alongside 0x140269060 / 0x1402690d0 / 0x14026bca0).
// Original: movss xmm0,[rdx] ; jmp sinf (import thunk 0x1409e1570).
#include <cstdint>
#include <cmath>
#include <gb/hook.hpp>

namespace gt::world {

// rcx is unused; rdx points to the float argument. Result in xmm0.
float sub_140269110(void* /*unused_rcx*/, const float* value)
{
    return ::sinf(*value);
}

} // namespace gt::world

GB_HOOK(0x140269110, gt::world::sub_140269110)
