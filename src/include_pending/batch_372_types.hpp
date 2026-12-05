// batch pr-0373 (index 372): no new shared layouts. The function operates on
// column-major 4x4 float matrices (four unaligned __m128 columns, 64 bytes).
#pragma once
