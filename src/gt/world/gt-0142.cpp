// gt-0142 (batch index 141): std::function _M_manager / _M_invoke instances
// for small lambdas (world / tiles / rendering subsystem).
//
// Manager ABI (libstdc++ _Function_base::_Base_manager<F>::_M_manager):
//   bool _M_manager(_Any_data& dest, const _Any_data& src, _Manager_operation op)
//   op 0 = __get_type_info  -> dest = &typeid(F)
//   op 1 = __get_functor_ptr -> dest = &src (functor stored locally)
//   op 2 = __clone_functor   -> copy 8 / 16 bytes of locally stored functor
//   op 3 = __destroy_functor -> nothing (trivial)
// Two variants occur: "2-case" (empty functor: ops 2/3 do nothing) and
// "3-case" (trivially copyable 8- or 16-byte functor).
// The type_info pointer is either the address of a local typeinfo object
// (lea) or loaded from a pointer slot in .data/.rdata (mov).
//
// Invokers: R _M_invoke(const _Any_data& functor, Args&&... args); args are
// passed by reference (pointer in rdx, r8).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#define GB_TI_LEA(TI) (static_cast<void*>(GB_GP(char, TI)))
#define GB_TI_MOV(TI) (GB_G(void*, TI))

// 2-case manager: op 0 type info, op 1 functor pointer, others nothing.
#define GB_MANAGER2(VA, TIEXPR)                                                   \
    namespace gt::world {                                                         \
    bool FunctionManager_##VA(void** dest, void* src, std::int32_t op) {          \
        if (op == 0) {                                                            \
            *dest = TIEXPR;                                                       \
            return false;                                                         \
        }                                                                         \
        if (op == 1) *dest = src;                                                 \
        return false;                                                             \
    }                                                                             \
    }                                                                             \
    GB_HOOK(VA, gt::world::FunctionManager_##VA)

// 3-case manager: op 0 type info, op 1 functor pointer, op 2 clone N bytes.
#define GB_MANAGER3(VA, TIEXPR, NBYTES)                                           \
    namespace gt::world {                                                         \
    bool FunctionManager_##VA(void** dest, void* src, std::int32_t op) {          \
        if (op == 0) {                                                            \
            *dest = TIEXPR;                                                       \
        } else if (op == 1) {                                                     \
            *dest = src;                                                          \
        } else if (op == 2) {                                                     \
            std::memcpy(dest, src, NBYTES);                                       \
        }                                                                         \
        return false;                                                             \
    }                                                                             \
    }                                                                             \
    GB_HOOK(VA, gt::world::FunctionManager_##VA)

// ---- 2-case managers --------------------------------------------------------
GB_MANAGER2(0x140255e40, GB_TI_LEA(0x140c01360))
GB_MANAGER2(0x140255eb0, GB_TI_LEA(0x140c01350))
GB_MANAGER2(0x140255f50, GB_TI_LEA(0x140c01340))
GB_MANAGER2(0x140256000, GB_TI_MOV(0x140d07d20))
GB_MANAGER2(0x1402560b0, GB_TI_LEA(0x140c01300))
GB_MANAGER2(0x140256130, GB_TI_LEA(0x140c012f0))
GB_MANAGER2(0x140256380, GB_TI_LEA(0x140c01270))
GB_MANAGER2(0x140256630, GB_TI_MOV(0x140d06f00))
GB_MANAGER2(0x140256660, GB_TI_LEA(0x140c01200))
GB_MANAGER2(0x1402566b0, GB_TI_LEA(0x140c011f0))
GB_MANAGER2(0x1402566e0, GB_TI_LEA(0x140c011e0))

// ---- 3-case managers --------------------------------------------------------
GB_MANAGER3(0x140255ee0, GB_TI_MOV(0x140d07d00), 16)
GB_MANAGER3(0x140255f80, GB_TI_MOV(0x140d07cd0), 8)
GB_MANAGER3(0x140255fc0, GB_TI_LEA(0x140c01330), 8)
GB_MANAGER3(0x140256030, GB_TI_LEA(0x140c01320), 16)
GB_MANAGER3(0x140256070, GB_TI_LEA(0x140c01310), 8)
GB_MANAGER3(0x1402560e0, GB_TI_MOV(0x140d07d40), 8)
GB_MANAGER3(0x140256160, GB_TI_MOV(0x140d07d30), 8)
GB_MANAGER3(0x1402561a0, GB_TI_LEA(0x140c012d0), 16)
GB_MANAGER3(0x1402561e0, GB_TI_LEA(0x140c012c0), 16)
GB_MANAGER3(0x140256220, GB_TI_LEA(0x140c012b0), 8)
GB_MANAGER3(0x140256260, GB_TI_LEA(0x140c012a0), 16)
GB_MANAGER3(0x1402562a0, GB_TI_LEA(0x140c01290), 16)
GB_MANAGER3(0x1402562f0, GB_TI_LEA(0x140c01280), 8)
GB_MANAGER3(0x1402563b0, GB_TI_LEA(0x140c01250), 8)
GB_MANAGER3(0x1402563f0, GB_TI_LEA(0x140c01240), 8)
GB_MANAGER3(0x140256430, GB_TI_LEA(0x140c01230), 8)
GB_MANAGER3(0x140256470, GB_TI_LEA(0x140c01220), 8)
GB_MANAGER3(0x1402564b0, GB_TI_MOV(0x140d06f20), 8)
GB_MANAGER3(0x1402564f0, GB_TI_MOV(0x140d06f30), 8)
GB_MANAGER3(0x140256530, GB_TI_LEA(0x140c01210), 8)
GB_MANAGER3(0x1402565e0, GB_TI_MOV(0x140d06f10), 8)

// ---- invokers ---------------------------------------------------------------
namespace gt::world {

struct Vec2f {
    float x;
    float y;
};
static_assert(sizeof(Vec2f) == 8);

// 0x140255e70: Vec2f(const uint16_t& packed): low byte -> x, high byte -> y,
// each converted to float and scaled by the two floats at 0x140c01510.
Vec2f Invoke_255e70(const void* /*functor*/, const std::uint16_t* packed) {
    std::uint16_t v = *packed;
    const float* scale = GB_GP(const float, 0x140c01510);
    float fx = static_cast<float>(static_cast<std::int32_t>(v & 0xff));
    float fy = static_cast<float>(static_cast<std::int32_t>(v >> 8));
    Vec2f r;
    r.x = fx * scale[0];
    r.y = fy * scale[1];
    return r;
}

// 0x140255f20: void(Obj& obj, const int& mask).
//   layout: obj +0x14 u16, +0x1a u16 flags, +0xf2 u16 result;
//   *(u16**)0x140d055c0 -> u16 base value.
void Invoke_255f20(const void* /*functor*/, void* obj, const std::int32_t* mask) {
    const std::uint16_t* basep = GB_G(const std::uint16_t*, 0x140d055c0);
    std::uint32_t m = static_cast<std::uint32_t>(*mask);
    std::uint16_t sum = static_cast<std::uint16_t>(*basep + GB_FIELD(std::uint16_t, obj, 0x14));
    std::uint16_t flags = static_cast<std::uint16_t>(~m & GB_FIELD(std::uint16_t, obj, 0x1a));
    GB_FIELD(std::uint16_t, obj, 0x1a) = flags;
    GB_FIELD(std::uint16_t, obj, 0xf2) = static_cast<std::uint16_t>(flags + sum);
}

// 0x140256120: return (*arg)->field_10 (8 bytes).
void* Invoke_256120(const void* /*functor*/, void* const* arg) {
    return GB_FIELD(void*, *arg, 0x10);
}

// 0x1402562e0: return the 8 bytes stored in the functor (locally stored value).
std::uint64_t Invoke_2562e0(const std::uint64_t* functor) {
    return *functor;
}

// 0x140256330: float(const float& x) -> inline SSE2 floorf expansion
// (constants: abs mask 0x140c014f0, 2^23 0x140c014e0, 1.0f 0x140c01500).
float Invoke_256330(const void* /*functor*/, const float* px) {
    const std::uint32_t absmask = GB_G(const std::uint32_t, 0x140c014f0);
    const float big = GB_G(const float, 0x140c014e0);
    float x = *px;
    std::uint32_t xb;
    std::memcpy(&xb, &x, 4);
    std::uint32_t ab = xb & absmask;
    float ax;
    std::memcpy(&ax, &ab, 4);
    if (!(big > ax)) return x;  // also NaN
    const std::uint32_t oneb = GB_G(const std::uint32_t, 0x140c01500);
    std::int32_t i = static_cast<std::int32_t>(x);  // cvttss2si
    float f = static_cast<float>(i);
    std::uint32_t adj = (f > x) ? oneb : 0u;  // cmpnless f, x (x not NaN here)
    float fadj;
    std::memcpy(&fadj, &adj, 4);
    f = f - fadj;
    std::uint32_t fb;
    std::memcpy(&fb, &f, 4);
    fb |= (xb & ~absmask);
    std::memcpy(&f, &fb, 4);
    return f;
}

// 0x140256570: functor holds Owner*; arg is Obj*&.
//   key = (obj->+0x10)->+0x20 (int); look up std::map<int, T*> at owner +0x1b18
//   (node: left +0x10, right +0x18, key +0x20, value +0x28) and return
//   value->+0x12b8, or 0 if obj->+0x10 is null or the key is missing.
void* Invoke_256570(void* const* functor, void* const* arg) {
    void* sub = GB_FIELD(void*, *arg, 0x10);
    if (sub == nullptr) return nullptr;
    char* owner = static_cast<char*>(*functor);
    char* node = GB_FIELD(char*, owner, 0x1b20);
    if (node == nullptr) return nullptr;
    char* header = owner + 0x1b18;
    std::int32_t key = GB_FIELD(std::int32_t, sub, 0x20);
    char* best = header;
    while (node != nullptr) {
        char* left = GB_FIELD(char*, node, 0x10);
        char* right = GB_FIELD(char*, node, 0x18);
        if (GB_FIELD(std::int32_t, node, 0x20) < key) {
            node = right;
        } else {
            best = node;
            node = left;
        }
    }
    if (header == best) return nullptr;
    if (key < GB_FIELD(std::int32_t, best, 0x20)) return nullptr;
    return GB_FIELD(void*, GB_FIELD(char*, best, 0x28), 0x12b8);
}

// 0x140256620: return &arg + 0x15c0.
void* Invoke_256620(const void* /*functor*/, char* arg) {
    return arg + 0x15c0;
}

// 0x140256690: return !(*arg)->flag_1e4 (byte xor 1, zero-extended).
std::uint32_t Invoke_256690(const void* /*functor*/, void* const* arg) {
    std::uint8_t b = GB_FIELD(std::uint8_t, *arg, 0x1e4);
    return static_cast<std::uint8_t>(b ^ 1u);
}

}  // namespace gt::world

GB_HOOK(0x140255e70, gt::world::Invoke_255e70)
GB_HOOK(0x140255f20, gt::world::Invoke_255f20)
GB_HOOK(0x140256120, gt::world::Invoke_256120)
GB_HOOK(0x1402562e0, gt::world::Invoke_2562e0)
GB_HOOK(0x140256330, gt::world::Invoke_256330)
GB_HOOK(0x140256570, gt::world::Invoke_256570)
GB_HOOK(0x140256620, gt::world::Invoke_256620)
GB_HOOK(0x140256690, gt::world::Invoke_256690)
