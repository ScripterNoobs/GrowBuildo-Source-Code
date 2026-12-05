// Batch pr-0172 (index 171): three identical callback adapters.
// Each is referenced only by address (lea at 0x1401ed9db, 0x1401f82cf,
// 0x14026bed2) and is a tail call: mov rcx,rdx ; jmp sub_1405c20c0.
// The first argument is ignored; the second is forwarded as the only argument.
#include <cstdint>
#include <gb/hook.hpp>

extern "C" std::int64_t sub_1405c20c0(void* arg);

namespace proton {

std::int64_t sub_14026bd80(void* /*unused*/, void* arg) { return sub_1405c20c0(arg); }
std::int64_t sub_14026bd90(void* /*unused*/, void* arg) { return sub_1405c20c0(arg); }
std::int64_t sub_14026bda0(void* /*unused*/, void* arg) { return sub_1405c20c0(arg); }

} // namespace proton

GB_HOOK(0x14026bd80, proton::sub_14026bd80)
GB_HOOK(0x14026bd90, proton::sub_14026bd90)
GB_HOOK(0x14026bda0, proton::sub_14026bda0)
