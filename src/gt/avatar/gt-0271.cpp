// gt-0271: std::function<> _M_manager instances for locally stored functors
// (op 0 = __get_type_info, 1 = __get_functor_ptr, 2 = __clone_functor,
// 3 = __destroy_functor; all return false) plus a few tiny invokers/getters.
// Translated 1:1 from text/chunks/1403dd500.asm.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace gt::avatar {

// Variant A (45 bytes): trivially destructible empty/pointer functor; only
// ops 0 and 1 write.  Op 0 stores the address of the original typeinfo.
#define GT0271_MANAGER_A(VA, TI)                                                      std::int32_t FunctionManager_##VA(void** dest, void* src, std::int32_t op) {         if (op == 0) {                                                                       *dest = const_cast<char*>(GB_GP(const char, TI));                                return 0;                                                                    }                                                                                if (op == 1) *dest = src;                                                        return 0;                                                                    }

// Variant B (61 bytes): 8-byte functor stored locally, op 2 copies it.
#define GT0271_MANAGER_B(VA, TI)                                                      std::int32_t FunctionManager_##VA(void** dest, void** src, std::int32_t op) {        if (op == 0) {                                                                       *dest = const_cast<char*>(GB_GP(const char, TI));                                return 0;                                                                    }                                                                                if (op == 1) {                                                                       *dest = src;                                                                     return 0;                                                                    }                                                                                if (op == 2) *dest = *src;                                                       return 0;                                                                    }

// Variant C (61 bytes): 16-byte functor stored locally, op 2 copies 16 bytes.
#define GT0271_MANAGER_C(VA, TI)                                                      std::int32_t FunctionManager_##VA(void** dest, void** src, std::int32_t op) {        if (op == 0) {                                                                       *dest = const_cast<char*>(GB_GP(const char, TI));                                return 0;                                                                    }                                                                                if (op == 1) {                                                                       *dest = src;                                                                     return 0;                                                                    }                                                                                if (op == 2) std::memcpy(dest, src, 16);                                         return 0;                                                                    }

GT0271_MANAGER_A(0x1403e79b0, 0x140c43730)
GT0271_MANAGER_A(0x1403e79f0, 0x140c436b8)
GT0271_MANAGER_A(0x1403e7a60, 0x140c43720)
GT0271_MANAGER_A(0x1403e7a90, 0x140c435e8)
GT0271_MANAGER_A(0x1403e7ac0, 0x140c43608)
GT0271_MANAGER_A(0x1403e7af0, 0x140c43618)
GT0271_MANAGER_A(0x1403e7b20, 0x140c43628)
GT0271_MANAGER_A(0x1403e7b50, 0x140c43638)
GT0271_MANAGER_A(0x1403e7fc0, 0x140c43468)
GT0271_MANAGER_A(0x1403e7ff0, 0x140c433f0)
GT0271_MANAGER_A(0x1403e8020, 0x140c43558)
GT0271_MANAGER_A(0x1403e80a0, 0x140c43538)
GT0271_MANAGER_B(0x1403e7a20, 0x140c435c8)
GT0271_MANAGER_B(0x1403e7bc0, 0x140c436f8)
GT0271_MANAGER_B(0x1403e7c00, 0x140c436e8)
GT0271_MANAGER_B(0x1403e7c50, 0x140c436d8)
GT0271_MANAGER_B(0x1403e7c90, 0x140c436c8)
GT0271_MANAGER_B(0x1403e7d30, 0x140c43668)
GT0271_MANAGER_B(0x1403e7d80, 0x140c43648)
GT0271_MANAGER_B(0x1403e7dd0, 0x140c435f8)
GT0271_MANAGER_B(0x1403e7e20, 0x140c435d8)
GT0271_MANAGER_B(0x1403e7e60, 0x140c435b8)
GT0271_MANAGER_B(0x1403e7ea0, 0x140c435a8)
GT0271_MANAGER_B(0x1403e7ee0, 0x140c43598)
GT0271_MANAGER_B(0x1403e7f20, 0x140c43588)
GT0271_MANAGER_B(0x1403e7f60, 0x140c43578)
GT0271_MANAGER_B(0x1403e8050, 0x140c43548)
GT0271_MANAGER_C(0x1403e7cf0, 0x140c43678)

// 0x1403e79a0 (6 bytes): returns 2.
std::int32_t ReturnTwo_1403e79a0() { return 2; }
// 0x1403e79e0 (6 bytes): returns 1.
std::int32_t ReturnOne_1403e79e0() { return 1; }
// 0x1403e7d70 (6 bytes): returns 1.
std::int32_t ReturnOne_1403e7d70() { return 1; }

// 0x1403e7b80 (62 bytes): functor holds a pointer to an object whose
// vector<T*> at +0x8/+0x10 is scanned for the first non-null element; that
// element (or null) is stored at +0x48 and &vector at +0x50.  rax keeps the
// scan iterator.
void** sub_1403e7b80(void*** functor) {
    char* obj = reinterpret_cast<char*>(*functor);
    void** it = *reinterpret_cast<void***>(obj + 0x8);
    void** end = *reinterpret_cast<void***>(obj + 0x10);
    void* found = nullptr;
    if (it != end) {
        for (;;) {
            found = *it;
            if (found != nullptr) break;
            ++it;
            if (end == it) break;
        }
    }
    *reinterpret_cast<void**>(obj + 0x48) = found;
    *reinterpret_cast<void**>(obj + 0x50) = obj + 0x8;
    return it;
}

// 0x1403e7c40 (11 bytes): clears byte +0xe5b1 of the captured object.
void sub_1403e7c40(void** functor) {
    reinterpret_cast<std::uint8_t*>(*functor)[0xe5b1] = 0;
}

// 0x1403e7cd0 / 0x1403e7ce0 / 0x1403e7fb0: empty functions (1-byte ret; too
// small to patch, kept unhooked).
void Nop_1403e7cd0() {}
void Nop_1403e7ce0() {}
void Nop_1403e7fb0() {}

// 0x1403e7dc0 (8 bytes): returns the qword at 0x140d04a50.
std::uint64_t sub_1403e7dc0() { return GB_G(std::uint64_t, 0x140d04a50); }

// 0x1403e7e10 (11 bytes): reads the pointer at 0x140d09940 and returns the
// byte it points to, zero-extended.
std::uint32_t sub_1403e7e10() {
    const std::uint8_t* p = GB_G(const std::uint8_t*, 0x140d09940);
    return *p;
}

// 0x1403e7fa0 (11 bytes): increments the i32 at +0xa88 of the captured object.
void sub_1403e7fa0(void** functor) {
    std::int32_t* v = reinterpret_cast<std::int32_t*>(reinterpret_cast<char*>(*functor) + 0xa88);
    *v = *v + 1;
}

// 0x1403e8090 (10 bytes): returns captured object + 0x109.
char* sub_1403e8090(void** functor) {
    return reinterpret_cast<char*>(*functor) + 0x109;
}

}  // namespace gt::avatar

GB_HOOK(0x1403e79b0, gt::avatar::FunctionManager_0x1403e79b0)
GB_HOOK(0x1403e79f0, gt::avatar::FunctionManager_0x1403e79f0)
GB_HOOK(0x1403e7a60, gt::avatar::FunctionManager_0x1403e7a60)
GB_HOOK(0x1403e7a90, gt::avatar::FunctionManager_0x1403e7a90)
GB_HOOK(0x1403e7ac0, gt::avatar::FunctionManager_0x1403e7ac0)
GB_HOOK(0x1403e7af0, gt::avatar::FunctionManager_0x1403e7af0)
GB_HOOK(0x1403e7b20, gt::avatar::FunctionManager_0x1403e7b20)
GB_HOOK(0x1403e7b50, gt::avatar::FunctionManager_0x1403e7b50)
GB_HOOK(0x1403e7fc0, gt::avatar::FunctionManager_0x1403e7fc0)
GB_HOOK(0x1403e7ff0, gt::avatar::FunctionManager_0x1403e7ff0)
GB_HOOK(0x1403e8020, gt::avatar::FunctionManager_0x1403e8020)
GB_HOOK(0x1403e80a0, gt::avatar::FunctionManager_0x1403e80a0)
GB_HOOK(0x1403e7a20, gt::avatar::FunctionManager_0x1403e7a20)
GB_HOOK(0x1403e7bc0, gt::avatar::FunctionManager_0x1403e7bc0)
GB_HOOK(0x1403e7c00, gt::avatar::FunctionManager_0x1403e7c00)
GB_HOOK(0x1403e7c50, gt::avatar::FunctionManager_0x1403e7c50)
GB_HOOK(0x1403e7c90, gt::avatar::FunctionManager_0x1403e7c90)
GB_HOOK(0x1403e7d30, gt::avatar::FunctionManager_0x1403e7d30)
GB_HOOK(0x1403e7d80, gt::avatar::FunctionManager_0x1403e7d80)
GB_HOOK(0x1403e7dd0, gt::avatar::FunctionManager_0x1403e7dd0)
GB_HOOK(0x1403e7e20, gt::avatar::FunctionManager_0x1403e7e20)
GB_HOOK(0x1403e7e60, gt::avatar::FunctionManager_0x1403e7e60)
GB_HOOK(0x1403e7ea0, gt::avatar::FunctionManager_0x1403e7ea0)
GB_HOOK(0x1403e7ee0, gt::avatar::FunctionManager_0x1403e7ee0)
GB_HOOK(0x1403e7f20, gt::avatar::FunctionManager_0x1403e7f20)
GB_HOOK(0x1403e7f60, gt::avatar::FunctionManager_0x1403e7f60)
GB_HOOK(0x1403e8050, gt::avatar::FunctionManager_0x1403e8050)
GB_HOOK(0x1403e7cf0, gt::avatar::FunctionManager_0x1403e7cf0)
GB_HOOK(0x1403e79a0, gt::avatar::ReturnTwo_1403e79a0)
GB_HOOK(0x1403e79e0, gt::avatar::ReturnOne_1403e79e0)
GB_HOOK(0x1403e7d70, gt::avatar::ReturnOne_1403e7d70)
GB_HOOK(0x1403e7b80, gt::avatar::sub_1403e7b80)
GB_HOOK(0x1403e7c40, gt::avatar::sub_1403e7c40)
GB_HOOK(0x1403e7dc0, gt::avatar::sub_1403e7dc0)
GB_HOOK(0x1403e7e10, gt::avatar::sub_1403e7e10)
GB_HOOK(0x1403e7fa0, gt::avatar::sub_1403e7fa0)
GB_HOOK(0x1403e8090, gt::avatar::sub_1403e8090)
