// Batch gt-0030 (index 29): std::function<...> _M_manager / _M_invoke instantiations
// for lambdas stored locally (captures fit in the _Any_data buffer).
// _M_manager(_Any_data& dest, const _Any_data& src, _Manager_operation op):
//   op 0 (__get_type_info)   -> dest = &typeid(lambda)
//   op 1 (__get_functor_ptr) -> dest = &src
//   op 2 (__clone_functor)   -> dest = src (8 or 16 bytes), only for copyable captures
//   op 3 (__destroy_functor) -> nothing
// Always returns false (0 in eax).
// Invokers read the captured pointer (an App-like object, layout unknown) at fixed offsets.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace gt::options {

// Manager with clone of an 8-byte capture; typeinfo address via lea.
#define GB_MGR3(VA, TI)                                                          \
    std::uint32_t sub_##VA(void** dest, void** src, std::int32_t op) {           \
        if (op == 0) { *dest = (void*)GB_GP(const char, 0x##TI); return 0; }     \
        if (op == 1) { *dest = src; return 0; }                                  \
        if (op == 2) { *dest = *src; }                                           \
        return 0;                                                                \
    }
// Manager without a clone case (op 2/3 do nothing).
#define GB_MGR2(VA, TI)                                                          \
    std::uint32_t sub_##VA(void** dest, void** src, std::int32_t op) {           \
        if (op == 0) { *dest = (void*)GB_GP(const char, 0x##TI); return 0; }     \
        if (op == 1) { *dest = src; }                                            \
        return 0;                                                                \
    }
// Manager whose typeinfo pointer is loaded from a pointer slot (mov rax,[rel slot]).
#define GB_MGRL(VA, SLOT)                                                        \
    std::uint32_t sub_##VA(void** dest, void** src, std::int32_t op) {           \
        if (op == 0) { *dest = GB_G(void*, 0x##SLOT); return 0; }                \
        if (op == 1) { *dest = src; return 0; }                                  \
        if (op == 2) { *dest = *src; }                                           \
        return 0;                                                                \
    }

GB_MGRL(140097c10, 140d07c40)
GB_MGR3(140097c60, 140bca098)
GB_MGR3(140097ca0, 140bca088)
GB_MGR2(140097ce0, 140bca078)   // typeinfo: App::PunchWorld(...)::{lambda#16}::operator()::{lambda#1}
GB_MGR2(140097d10, 140bca068)
GB_MGR2(140097d40, 140bca048)
GB_MGR2(140097d70, 140bca038)
GB_MGR3(140097da0, 140bca028)
GB_MGR3(140097de0, 140bca018)
GB_MGR2(140097e20, 140bca008)
GB_MGR3(140097e50, 140bc9ff8)
GB_MGR3(140097e90, 140bc9fe8)
GB_MGR3(140097ee0, 140bc9fd8)
GB_MGR3(140097f70, 140bc9fc8)
GB_MGR3(140097fb0, 140bc9fb8)
GB_MGR3(140097ff0, 140bc9fa8)
GB_MGR3(140098030, 140bc9f98)
GB_MGR3(140098070, 140bc9f88)
GB_MGR3(1400980b0, 140bc9f78)
GB_MGR2(1400980f0, 140bc9f68)
GB_MGR3(140098120, 140bc9f58)
GB_MGR3(140098160, 140bc9f48)
GB_MGR3(1400981a0, 140bc9f38)
GB_MGR2(1400981e0, 140bc9ee0)
GB_MGR3(140098210, 140bc9ed0)
GB_MGR2(140098250, 140bc9ec0)
GB_MGR2(140098280, 140bc9eb0)
GB_MGR2(1400982b0, 140bc9ea0)
GB_MGR3(1400982f0, 140bc9e90)
GB_MGR3(1400983e0, 140bc9e60)
GB_MGR3(1400984a0, 140bc9e50)
GB_MGRL(140098570, 140d07c70)

// 0x140098330: manager for a 16-byte capture (clone = movdqu/movups copy).
std::uint32_t sub_140098330(void** dest, void** src, std::int32_t op) {
    if (op == 0) { *dest = (void*)GB_GP(const char, 0x140bc9e70); return 0; }
    if (op == 1) { *dest = src; return 0; }
    if (op == 2) { std::memcpy(dest, src, 16); }
    return 0;
}

// 0x140097c50: invoker returning the captured 8-byte value (mov rax,[rcx]).
std::uint64_t sub_140097c50(const std::uint64_t* functor) {
    return *functor;
}

// 0x140097ed0: invoker: captured object pointer, return u32 at +0xc688.
std::uint32_t sub_140097ed0(void* const* functor) {
    return GB_FIELD(std::uint32_t, *functor, 0xc688);
}

// 0x140097f20: invoker: scan vector<4-byte entry{int16 id; uint8 val; pad}> in
// [+0xebb0,+0xebb8) for sign-extended id == int at +0xebe8; on hit write the
// 3-byte result {int16, uint8} to *out and return 1, else 0.
std::uint32_t sub_140097f20(void* const* functor, std::uint8_t* out) {
    std::uint8_t* obj = static_cast<std::uint8_t*>(*functor);
    const std::uint8_t* it  = GB_FIELD(const std::uint8_t*, obj, 0xebb0);
    const std::uint8_t* end = GB_FIELD(const std::uint8_t*, obj, 0xebb8);
    if (it == end) return 0;
    const std::int32_t key = GB_FIELD(std::int32_t, obj, 0xebe8);
    for (;;) {
        std::int16_t id16;
        std::memcpy(&id16, it, 2);
        const std::int32_t id = id16;
        if (key == id) {
            const std::uint8_t v = it[2];
            std::memcpy(out, &id16, 2);
            out[2] = v;
            return 1;
        }
        it += 4;
        if (end == it) return 0;
    }
}

// 0x1400982e0: invoker(const bool&): *(obj+0x10e40) = (*arg != 0); returns obj in rax.
void* sub_1400982e0(void* const* functor, const std::uint8_t* arg) {
    void* obj = *functor;
    GB_FIELD(std::uint8_t, obj, 0x10e40) = (*arg != 0);
    return obj;
}

// std::map<int, V> lower_bound (header at +0xed78, root at +0xed80, node key at
// +0x20) for the int key at +0xedb8.
static inline std::uint8_t* map_lower_bound_edb8(std::uint8_t* obj) {
    std::uint8_t* header = obj + 0xed78;
    std::uint8_t* node = GB_FIELD(std::uint8_t*, obj, 0xed80);
    const std::int32_t key = GB_FIELD(std::int32_t, obj, 0xedb8);
    std::uint8_t* result = header;
    while (node != nullptr) {
        std::uint8_t* left  = GB_FIELD(std::uint8_t*, node, 0x10);
        std::uint8_t* right = GB_FIELD(std::uint8_t*, node, 0x18);
        if (key > GB_FIELD(std::int32_t, node, 0x20)) {
            node = right;
        } else {
            result = node;
            node = left;
        }
    }
    return result;
}

static inline bool map_contains_edb8(std::uint8_t* obj) {
    if (GB_FIELD(std::uint8_t*, obj, 0xed80) == nullptr) return false;
    std::uint8_t* n = map_lower_bound_edb8(obj);
    if (obj + 0xed78 == n) return false;
    return !(GB_FIELD(std::int32_t, n, 0x20) > GB_FIELD(std::int32_t, obj, 0xedb8));
}

// 0x140098370 / 0x140098420: invoker (capture = pointer to object pointer):
// returns map.find(key) != map.end().
bool sub_140098370(void* const* const* functor) {
    return map_contains_edb8(static_cast<std::uint8_t*>(**functor));
}

bool sub_140098420(void* const* const* functor) {
    return map_contains_edb8(static_cast<std::uint8_t*>(**functor));
}

// 0x1400984e0: invoker returning a 2-byte value (al=[node+0xa2], ah=[node+0xa3])
// of the found map node, or 0 when absent.
std::uint16_t sub_1400984e0(void* const* const* functor) {
    std::uint8_t* obj = static_cast<std::uint8_t*>(**functor);
    if (GB_FIELD(std::uint8_t*, obj, 0xed80) == nullptr) return 0;
    std::uint8_t* n = map_lower_bound_edb8(obj);
    if (n == obj + 0xed78) return 0;
    if (GB_FIELD(std::int32_t, n, 0x20) > GB_FIELD(std::int32_t, obj, 0xedb8)) return 0;
    const std::uint8_t lo = GB_FIELD(std::uint8_t, n, 0xa2);
    const std::uint8_t hi = GB_FIELD(std::uint8_t, n, 0xa3);
    return static_cast<std::uint16_t>(lo | (static_cast<std::uint16_t>(hi) << 8));
}

#undef GB_MGR3
#undef GB_MGR2
#undef GB_MGRL

}  // namespace gt::options

GB_HOOK(0x140097c10, gt::options::sub_140097c10)
GB_HOOK(0x140097c50, gt::options::sub_140097c50)
GB_HOOK(0x140097c60, gt::options::sub_140097c60)
GB_HOOK(0x140097ca0, gt::options::sub_140097ca0)
GB_HOOK(0x140097ce0, gt::options::sub_140097ce0)
GB_HOOK(0x140097d10, gt::options::sub_140097d10)
GB_HOOK(0x140097d40, gt::options::sub_140097d40)
GB_HOOK(0x140097d70, gt::options::sub_140097d70)
GB_HOOK(0x140097da0, gt::options::sub_140097da0)
GB_HOOK(0x140097de0, gt::options::sub_140097de0)
GB_HOOK(0x140097e20, gt::options::sub_140097e20)
GB_HOOK(0x140097e50, gt::options::sub_140097e50)
GB_HOOK(0x140097e90, gt::options::sub_140097e90)
GB_HOOK(0x140097ed0, gt::options::sub_140097ed0)
GB_HOOK(0x140097ee0, gt::options::sub_140097ee0)
GB_HOOK(0x140097f20, gt::options::sub_140097f20)
GB_HOOK(0x140097f70, gt::options::sub_140097f70)
GB_HOOK(0x140097fb0, gt::options::sub_140097fb0)
GB_HOOK(0x140097ff0, gt::options::sub_140097ff0)
GB_HOOK(0x140098030, gt::options::sub_140098030)
GB_HOOK(0x140098070, gt::options::sub_140098070)
GB_HOOK(0x1400980b0, gt::options::sub_1400980b0)
GB_HOOK(0x1400980f0, gt::options::sub_1400980f0)
GB_HOOK(0x140098120, gt::options::sub_140098120)
GB_HOOK(0x140098160, gt::options::sub_140098160)
GB_HOOK(0x1400981a0, gt::options::sub_1400981a0)
GB_HOOK(0x1400981e0, gt::options::sub_1400981e0)
GB_HOOK(0x140098210, gt::options::sub_140098210)
GB_HOOK(0x140098250, gt::options::sub_140098250)
GB_HOOK(0x140098280, gt::options::sub_140098280)
GB_HOOK(0x1400982b0, gt::options::sub_1400982b0)
GB_HOOK(0x1400982e0, gt::options::sub_1400982e0)
GB_HOOK(0x1400982f0, gt::options::sub_1400982f0)
GB_HOOK(0x140098330, gt::options::sub_140098330)
GB_HOOK(0x140098370, gt::options::sub_140098370)
GB_HOOK(0x1400983e0, gt::options::sub_1400983e0)
GB_HOOK(0x140098420, gt::options::sub_140098420)
GB_HOOK(0x1400984a0, gt::options::sub_1400984a0)
GB_HOOK(0x1400984e0, gt::options::sub_1400984e0)
GB_HOOK(0x140098570, gt::options::sub_140098570)
