// Batch gt-0159 (index 158): std::function<float(float)> invoker at
// 0x1402690d0 (text/chunks/140266190.asm).  Its address is stored as an
// _M_invoker by 0x1401f6aa9; the body is `movss xmm0,[rdx]; jmp cosf`, i.e.
// the stored callable is cosf (import thunk 0x1409e14f0 ->
// api-ms-win-crt-math-l1-1-0.dll!cosf, see work/import_thunks.tsv).
#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" float cosf(float x);  // resolves to the original import thunk 0x1409e14f0

namespace gt::world {

// 0x1402690d0 (9 bytes): _Function_handler<float(float), float(*)(float)>
// style invoker: (const _Any_data&, float&& x) -> cosf(x).  The functor
// storage is not read.
float CosfInvoker_1402690d0(const void* /*any_data*/, const float* x) {
    return cosf(*x);
}

}  // namespace gt::world

GB_HOOK(0x1402690d0, gt::world::CosfInvoker_1402690d0)
