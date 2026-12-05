// Batch gt-0089 (index 88): std::function plumbing for NativeConnectMenu
// lambdas (ZoomMenusToDefaultSizes, NativeLogTextScale, HandleTankPacket and
// an inventory-info helper) in the 0x140172ee0..0x14017383f range.
// Managers are std::_Function_handler<...>::_M_manager instances:
//   op 0 (__get_type_info):   dest = &typeid(Functor)
//   op 1 (__get_functor_ptr): dest = &src (locally stored functor)
//   op 2 (__clone_functor):   copy functor (3-op variants only)
//   op 3 (__destroy_functor): nothing (heap variant: sized delete)
// All return false (xor eax,eax).  Translated 1:1 from the machine code.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                         // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                         // __cxa_allocate_exception
void sub_140af2410(void* e);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
void sub_140aa9330(void* e, const char* what);                   // std::out_of_range::out_of_range(const char*)
void sub_140aa9490(void* e);                                     // std::out_of_range::~out_of_range

// original code
void* sub_140008d50();                                           // lazily created global singleton
void sub_140161010(void* self, float a, float b, void* p);
void sub_140166880(void* self, void* msg, std::uint32_t v);
std::uint64_t sub_14073eba0(void* item, std::uint64_t field);
void sub_14008c280(void* node);                                   // rb-tree _M_erase(right subtree)
std::int64_t sub_140305160(const char* fmt, ...);                 // printf to stderr
}

namespace gt::ui {

#define F(T, P, OFF) GB_FIELD(T, P, OFF)
#define GB_TI_LEA(VA) (static_cast<void*>(GB_GP(char, VA)))
#define GB_TI_PTR(VA) (GB_G(void*, VA))

#define GB_MANAGER_3OP_16(NAME, TI)                                \
    bool NAME(void** dest, void* const* src, std::int32_t op) {    \
        if (op == 0) {                                             \
            *dest = TI;                                            \
            return false;                                          \
        }                                                          \
        if (op == 1) {                                             \
            *dest = const_cast<void**>(src);                       \
        } else if (op == 2) {                                      \
            std::memcpy(dest, src, 16);                            \
        }                                                          \
        return false;                                              \
    }

#define GB_MANAGER_3OP_8(NAME, TI)                                 \
    bool NAME(void** dest, void* const* src, std::int32_t op) {    \
        if (op == 0) {                                             \
            *dest = TI;                                            \
            return false;                                          \
        }                                                          \
        if (op == 1) {                                             \
            *dest = const_cast<void**>(src);                       \
        } else if (op == 2) {                                      \
            *dest = *src;                                          \
        }                                                          \
        return false;                                              \
    }

#define GB_MANAGER_2OP(NAME, TI)                                   \
    bool NAME(void** dest, void* const* src, std::int32_t op) {    \
        if (op == 0) {                                             \
            *dest = TI;                                            \
            return false;                                          \
        }                                                          \
        if (op == 1) {                                             \
            *dest = const_cast<void**>(src);                       \
        }                                                          \
        return false;                                              \
    }

GB_MANAGER_3OP_16(Manager_172ee0, GB_TI_PTR(0x140d07500))
GB_MANAGER_3OP_16(Manager_172f20, GB_TI_PTR(0x140d07510))
// typeinfo NativeConnectMenu::ZoomMenusToDefaultSizes(...)::{lambda()#4}
GB_MANAGER_2OP(ZoomMenusToDefaultSizes_Lambda4_Manager, GB_TI_LEA(0x140be5848))
GB_MANAGER_2OP(Manager_172f90, GB_TI_PTR(0x140d07520))
GB_MANAGER_2OP(Manager_172fc0, GB_TI_PTR(0x140d07530))
// NativeLogTextScale lambdas
GB_MANAGER_2OP(NativeLogTextScale_Lambda1_Manager, GB_TI_LEA(0x140be5838))
GB_MANAGER_2OP(NativeLogTextScale_Lambda2_Manager, GB_TI_LEA(0x140be5828))
GB_MANAGER_2OP(NativeLogTextScale_Lambda3_Manager, GB_TI_LEA(0x140be5818))
GB_MANAGER_2OP(NativeLogTextScale_Lambda4_Manager, GB_TI_LEA(0x140be5808))
GB_MANAGER_2OP(NativeLogTextScale_LambdaF1_Manager, GB_TI_LEA(0x140be57f8))
GB_MANAGER_2OP(NativeLogTextScale_Lambda5_Manager, GB_TI_LEA(0x140be57e8))
GB_MANAGER_3OP_8(NativeLogTextScale_Lambda6_Manager, GB_TI_LEA(0x140be57d8))
GB_MANAGER_2OP(NativeLogTextScale_Lambda7_Manager, GB_TI_LEA(0x140be57c8))
GB_MANAGER_2OP(NativeLogTextScale_Lambda8_Manager, GB_TI_LEA(0x140be57b8))

// 0x140172ff0 / 0x140173280: int32 global through the .refptr slot 0x140d099a0.
std::int32_t Invoke_172ff0(const void*) { return *GB_G(std::int32_t*, 0x140d099a0); }
std::int32_t Invoke_173280(const void*) { return *GB_G(std::int32_t*, 0x140d099a0); }
// 0x140173030: int32 global through the .refptr slot 0x140d099b0.
std::int32_t Invoke_173030(const void*) { return *GB_G(std::int32_t*, 0x140d099b0); }
// 0x140173070 / 0x140173240: return 1.
std::int32_t Invoke_173070(const void*) { return 1; }
std::int32_t Invoke_173240(const void*) { return 1; }

// 0x1401730e0: NativeLogTextScale lambda(float): scale = min(1, limit / *value)
// where limit = (float)global / (float)(int16)res->+0x12.
float Invoke_1730e0(const void*, const float* value) {
    float limit = static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0));
    float v = *value;
    char* res = static_cast<char*>(sub_140008d50()) + 0x2c0;
    *GB_G(void**, 0x140d04f40) = res;
    *GB_G(std::int32_t*, 0x140d04df0) = 3;
    using HookFn = void* (*)(void*, void*, std::int32_t, void*);
    HookFn fn = *GB_G(HookFn*, 0x140d04f50);
    if (fn != nullptr) {
        void* r = fn(nullptr, res, 3, *GB_G(void**, 0x140d04ea0));
        if (r != nullptr) res = static_cast<char*>(r);
    }
    limit = limit / static_cast<float>(F(std::int16_t, res, 0x12));
    if (v > limit) return limit / v;
    return GB_G(float, 0x140be5d78);  // 1.0f
}

// 0x1401732c0: closure {bool* flag, obj*, float* a, float* b}.
void Invoke_1732c0(void* const* fn, void* arg) {
    void** c = static_cast<void**>(*fn);
    if (*static_cast<char*>(c[0]) == 0) return;
    float b = *static_cast<float*>(c[3]);
    float a = *static_cast<float*>(c[2]);
    sub_140161010(F(void*, c[1], 0x3c0), a, b, arg);
}

// 0x140173300: functor {obj*}; args (?, const float[2]&, p).
void Invoke_173300(void* const* fn, void*, const float* xy, void* p) {
    float b = xy[1];
    float a = xy[0];
    sub_140161010(F(void*, *fn, 0x18), a, b, p);
}

// 0x140173320: NativeConnectMenu::HandleTankPacket(...)::{lambda(const std::string&)#1}
// manager, heap-stored 32-byte functor.
bool HandleTankPacket_Lambda1_Manager(void** dest, void* const* src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_TI_LEA(0x140be5d58);
        return false;
    }
    if (op == 1) {
        *dest = *src;
    } else if (op == 2) {
        const char* s = static_cast<const char*>(*src);
        void* p = sub_140af2030(0x20);
        std::memcpy(p, s, 32);
        *dest = p;
    } else if (op == 3) {
        void* p = *dest;
        if (p != nullptr) sub_140af1ff0(p, 0x20);
    }
    return false;
}

// 0x1401733b0 & co: log "%s" with the string argument.
std::int64_t Invoke_LogS(const void*, char* const* s) {
    return sub_140305160(GB_GP(const char, 0x140be3120), *s);
}
// 0x1401733c0: log (fmt, int).
std::int64_t Invoke_1733c0(const void*, char* const* fmt, const std::int32_t* v) {
    return sub_140305160(*fmt, *v);
}
#define GB_LOG_S(NAME) \
    std::int64_t NAME(const void* f, char* const* s) { return Invoke_LogS(f, s); }
GB_LOG_S(Invoke_1733d0)
GB_LOG_S(Invoke_1733e0)
GB_LOG_S(Invoke_1733f0)
GB_LOG_S(Invoke_173400)
GB_LOG_S(Invoke_173410)
GB_LOG_S(Invoke_173420)
GB_LOG_S(Invoke_173430)
GB_LOG_S(Invoke_173440)

// item vector at owner+0xf88/+0xf90, stride 0x118.
static inline std::uint64_t ItemCount(char* owner, char** begin) {
    char* b = F(char*, owner, 0xf88);
    char* e = F(char*, owner, 0xf90);
    *begin = b;
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(e - b) >> 3) * 0xaf8af8af8af8af8bull;
}

// 0x140173450: push an item id into a 4-slot int16 recent list at dst+0x32.
void Invoke_173450(void* const* fn, char* dst, const std::int32_t* idp) {
    std::int32_t id = *idp;
    if (id == 0) return;
    char* begin;
    std::uint64_t n = ItemCount(static_cast<char*>(*fn), &begin);
    std::uint32_t uid = static_cast<std::uint32_t>(id);
    if (uid >= n) return;
    if (id == 0x70 || id == 0x3d4) return;
    if (id == 0x12 || id == 0x20) {
        F(std::int16_t, dst, 0x32) = static_cast<std::int16_t>(id);
        return;
    }
    std::uint32_t t = static_cast<std::uint32_t>(sub_14073eba0(begin + static_cast<std::uint64_t>(uid) * 0x118, 4));
    if (t > 0x40) {
        if (t == 0x6b) return;
    } else if (t > 0x13) {
        if ((0x100000020001ull >> (t - 0x14)) & 1) return;
    }
    if (id == F(std::int16_t, dst, 0x32)) return;
    std::int16_t s1 = F(std::int16_t, dst, 0x34);
    if (id == s1) return;
    std::int16_t s2 = F(std::int16_t, dst, 0x36);
    if (id == s2) return;
    std::int16_t s3 = F(std::int16_t, dst, 0x38);
    std::uint32_t s23 = F(std::uint32_t, dst, 0x36);
    if (id == s3) return;
    std::uint64_t idx;
    if (s1 == 0) {
        idx = 1;
    } else if (s2 == 0) {
        idx = 2;
    } else if (s3 == 0) {
        idx = 3;
    } else {
        F(std::uint32_t, dst, 0x34) = s23;
        F(std::int16_t, dst, 0x38) = static_cast<std::int16_t>(id);
        return;
    }
    F(std::int16_t, dst, 0x32 + idx * 2) = static_cast<std::int16_t>(id);
}

// 0x140173580: std::map<K, std::string> at obj+0x3208 (header) cleared.
void Invoke_173580(void* const* fn) {
    char* obj = static_cast<char*>(*fn);
    char* node = F(char*, obj, 0x3210);
    while (node != nullptr) {
        sub_14008c280(F(void*, node, 0x18));
        char* next = F(char*, node, 0x10);
        char* p = F(char*, node, 0x20);
        if (p != node + 0x30) sub_140af1ff0(p, F(std::uint64_t, node, 0x30) + 1);
        sub_140af1ff0(node, 0x40);
        node = next;
    }
    F(void*, obj, 0x3210) = nullptr;
    F(void*, obj, 0x3218) = obj + 0x3208;
    F(void*, obj, 0x3220) = obj + 0x3208;
    F(std::uint64_t, obj, 0x3228) = 0;
}

// 0x140173610: vector reset and deallocation (begin/end/cap zeroed first).
void Invoke_173610(void* const* fn) {
    char* v = static_cast<char*>(*fn);
    char* b = F(char*, v, 0x00);
    char* cap = F(char*, v, 0x10);
    F(char*, v, 0x00) = nullptr;
    F(char*, v, 0x08) = nullptr;
    F(char*, v, 0x10) = nullptr;
    if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(cap - b));
}

// 0x140173650 / 0x1401736a0: field +4 / +8 of item[*idx], 0 when out of range.
static inline std::uint32_t ItemField(void* const* fn, const std::int32_t* idxp, std::uint64_t off) {
    std::int32_t idx = *idxp;
    if (idx < 0) return 0;
    char* begin;
    std::uint64_t n = ItemCount(static_cast<char*>(*fn), &begin);
    std::uint64_t i = static_cast<std::uint32_t>(idx);
    if (i >= n) return 0;
    char* item = begin + i * 0x118;
    if (item == nullptr) return 0;
    return F(std::uint32_t, item, off);
}
std::uint32_t Invoke_173650(void* const* fn, const std::int32_t* idx) { return ItemField(fn, idx, 4); }
std::uint32_t Invoke_1736a0(void* const* fn, const std::int32_t* idx) { return ItemField(fn, idx, 8); }

namespace {
struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};
}  // namespace

// 0x1401736f0: inventory-info float by offset key; throws
// std::out_of_range("menu inventory-info offset") otherwise.
float Invoke_1736f0(void* const* fn, const std::int32_t* key) {
    switch (static_cast<std::uint32_t>(*key)) {
    case 0x9c: return F(float, fn[0], 0xa50);
    case 0x94: return F(float, fn[0], 0xa48);
    case 0x98: return F(float, fn[0], 0xa4c);
    case 0x1c: return F(float, *static_cast<void**>(fn[1]), 0x2e4);
    case 0x44: return F(float, *static_cast<void**>(fn[1]), 0x320);
    default: break;
    }
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        sub_140aa9330(e, GB_GP(const char, 0x140be3123));
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
}

// 0x1401737e0: build a 0x20-byte message on the stack and send it.
void Invoke_1737e0(void* const* fn, void*, const std::int32_t* id, const std::int32_t* flag,
                   const std::uint64_t* value) {
    alignas(8) unsigned char msg[0x20];
    char* obj = static_cast<char*>(fn[1]);
    void* target = F(void*, *static_cast<void**>(fn[0]), 0x100);
    std::int16_t id16 = static_cast<std::int16_t>(*id);
    std::uint8_t fl = static_cast<std::uint8_t>(*flag);
    std::uint64_t val = *value;
    std::uint32_t arg = F(std::uint32_t, obj, 0x11b8);
    std::memcpy(msg + 0x0c, &fl, 1);
    std::memcpy(msg + 0x00, &id16, 2);
    msg[0x0d] = 0;
    std::uint64_t z64 = 0;
    std::uint32_t z32 = 0;
    std::memcpy(msg + 0x10, &z64, 8);
    std::memcpy(msg + 0x04, &val, 8);
    std::memcpy(msg + 0x18, &z32, 4);
    sub_140166880(target, msg, arg);
}

}  // namespace gt::ui

GB_HOOK(0x140172ee0, gt::ui::Manager_172ee0)
GB_HOOK(0x140172f20, gt::ui::Manager_172f20)
GB_HOOK(0x140172f60, gt::ui::ZoomMenusToDefaultSizes_Lambda4_Manager)
GB_HOOK(0x140172f90, gt::ui::Manager_172f90)
GB_HOOK(0x140172fc0, gt::ui::Manager_172fc0)
GB_HOOK(0x140172ff0, gt::ui::Invoke_172ff0)
GB_HOOK(0x140173000, gt::ui::NativeLogTextScale_Lambda1_Manager)
GB_HOOK(0x140173030, gt::ui::Invoke_173030)
GB_HOOK(0x140173040, gt::ui::NativeLogTextScale_Lambda2_Manager)
GB_HOOK(0x140173070, gt::ui::Invoke_173070)
GB_HOOK(0x140173080, gt::ui::NativeLogTextScale_Lambda3_Manager)
GB_HOOK(0x1401730b0, gt::ui::NativeLogTextScale_Lambda4_Manager)
GB_HOOK(0x1401730e0, gt::ui::Invoke_1730e0)
GB_HOOK(0x1401731a0, gt::ui::NativeLogTextScale_LambdaF1_Manager)
GB_HOOK(0x1401731d0, gt::ui::NativeLogTextScale_Lambda5_Manager)
GB_HOOK(0x140173200, gt::ui::NativeLogTextScale_Lambda6_Manager)
GB_HOOK(0x140173240, gt::ui::Invoke_173240)
GB_HOOK(0x140173250, gt::ui::NativeLogTextScale_Lambda7_Manager)
GB_HOOK(0x140173280, gt::ui::Invoke_173280)
GB_HOOK(0x140173290, gt::ui::NativeLogTextScale_Lambda8_Manager)
GB_HOOK(0x1401732c0, gt::ui::Invoke_1732c0)
GB_HOOK(0x140173300, gt::ui::Invoke_173300)
GB_HOOK(0x140173320, gt::ui::HandleTankPacket_Lambda1_Manager)
GB_HOOK(0x1401733b0, gt::ui::Invoke_LogS)
GB_HOOK(0x1401733c0, gt::ui::Invoke_1733c0)
GB_HOOK(0x1401733d0, gt::ui::Invoke_1733d0)
GB_HOOK(0x1401733e0, gt::ui::Invoke_1733e0)
GB_HOOK(0x1401733f0, gt::ui::Invoke_1733f0)
GB_HOOK(0x140173400, gt::ui::Invoke_173400)
GB_HOOK(0x140173410, gt::ui::Invoke_173410)
GB_HOOK(0x140173420, gt::ui::Invoke_173420)
GB_HOOK(0x140173430, gt::ui::Invoke_173430)
GB_HOOK(0x140173440, gt::ui::Invoke_173440)
GB_HOOK(0x140173450, gt::ui::Invoke_173450)
GB_HOOK(0x140173580, gt::ui::Invoke_173580)
GB_HOOK(0x140173610, gt::ui::Invoke_173610)
GB_HOOK(0x140173650, gt::ui::Invoke_173650)
GB_HOOK(0x1401736a0, gt::ui::Invoke_1736a0)
GB_HOOK(0x1401736f0, gt::ui::Invoke_1736f0)
GB_HOOK(0x1401737e0, gt::ui::Invoke_1737e0)
