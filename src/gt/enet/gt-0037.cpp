// Batch gt-0037 (index 36): std::function plumbing for small lambdas in the
// 0x1400a28b0..0x1400a3396 range.  Most functions are
// std::_Function_handler<...>::_M_manager instances for locally stored,
// trivially copyable functors (one or two captured pointers); the rest are
// the matching _M_invoke bodies.  Translated 1:1 from the machine code.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_platform.hpp>  // gt::platform::PacketBuf, ByteVector

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                         // __cxa_allocate_exception
void sub_140af2410(void* e);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);                   // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* e);                                     // std::logic_error::~logic_error

// original code
void* sub_14073e980(void* out_vec, void* packet);  // serialize packet -> byte vector
std::uint8_t sub_1405bd990(void* self, void* pos, void* vec, std::int32_t n);
}

namespace gt::enet {

using gt::platform::ByteVector;
using gt::platform::PacketBuf;

// ---------------------------------------------------------------------------
// _M_manager(_Any_data& dest, const _Any_data& src, _Manager_operation op)
//   op 0: dest = &typeid(Functor); op 1: dest = &src;
//   op 2: copy the 8/16-byte functor ("3op" variants only); op 3: nothing.
// Always returns false (xor eax,eax).
// ---------------------------------------------------------------------------
#define GB37_TI_LEA(VA) (static_cast<const void*>(GB_GP(const char, VA)))
#define GB37_TI_PTR(VA) (static_cast<const void*>(GB_G(void* const, VA)))

#define GB37_MANAGER_3OP_8(NAME, TI)                                          \
    bool NAME(void** dest, void* const* src, std::int32_t op) {               \
        if (op == 0) {                                                        \
            *dest = const_cast<void*>(TI);                                    \
            return false;                                                     \
        }                                                                     \
        if (op == 1) {                                                        \
            *dest = const_cast<void**>(src);                                  \
            return false;                                                     \
        }                                                                     \
        if (op == 2) *dest = *src;                                            \
        return false;                                                         \
    }

#define GB37_MANAGER_3OP_16(NAME, TI)                                         \
    bool NAME(void** dest, void* const* src, std::int32_t op) {               \
        if (op == 0) {                                                        \
            *dest = const_cast<void*>(TI);                                    \
            return false;                                                     \
        }                                                                     \
        if (op == 1) {                                                        \
            *dest = const_cast<void**>(src);                                  \
            return false;                                                     \
        }                                                                     \
        if (op == 2) __builtin_memcpy(dest, src, 16);                         \
        return false;                                                         \
    }

#define GB37_MANAGER_2OP(NAME, TI)                                            \
    bool NAME(void** dest, void* const* src, std::int32_t op) {               \
        if (op == 0) {                                                        \
            *dest = const_cast<void*>(TI);                                    \
            return false;                                                     \
        }                                                                     \
        if (op == 1) *dest = const_cast<void**>(src);                         \
        return false;                                                         \
    }

GB37_MANAGER_2OP(sub_1400a28b0, GB37_TI_LEA(0x140bcc7e8))
GB37_MANAGER_3OP_16(sub_1400a28e0, GB37_TI_PTR(0x140d07c30))
GB37_MANAGER_2OP(sub_1400a2920, GB37_TI_LEA(0x140bcc7d8))
GB37_MANAGER_3OP_8(sub_1400a2950, GB37_TI_LEA(0x140bcc7c8))
GB37_MANAGER_3OP_8(sub_1400a29b0, GB37_TI_LEA(0x140bcc7b8))
GB37_MANAGER_3OP_8(sub_1400a29f0, GB37_TI_LEA(0x140bcc7a8))
GB37_MANAGER_3OP_8(sub_1400a2a40, GB37_TI_LEA(0x140bcc798))
GB37_MANAGER_3OP_8(sub_1400a2a90, GB37_TI_LEA(0x140bcc788))
GB37_MANAGER_3OP_8(sub_1400a2af0, GB37_TI_LEA(0x140bcc778))
GB37_MANAGER_3OP_8(sub_1400a2b50, GB37_TI_LEA(0x140bcc768))
GB37_MANAGER_3OP_8(sub_1400a2bb0, GB37_TI_LEA(0x140bcc748))
GB37_MANAGER_3OP_8(sub_1400a2c00, GB37_TI_LEA(0x140bcc738))
GB37_MANAGER_3OP_8(sub_1400a2c40, GB37_TI_LEA(0x140bcc728))
GB37_MANAGER_3OP_16(sub_1400a2c80, GB37_TI_LEA(0x140bcc708))
GB37_MANAGER_3OP_8(sub_1400a2cd0, GB37_TI_LEA(0x140bcc6f8))
GB37_MANAGER_3OP_8(sub_1400a2d10, GB37_TI_LEA(0x140bcc6e8))
GB37_MANAGER_3OP_16(sub_1400a2d50, GB37_TI_LEA(0x140bcc6d8))
GB37_MANAGER_3OP_16(sub_1400a2d90, GB37_TI_LEA(0x140bcc6c8))
GB37_MANAGER_3OP_8(sub_1400a2e80, GB37_TI_LEA(0x140bcc6b8))
GB37_MANAGER_3OP_8(sub_1400a2ee0, GB37_TI_LEA(0x140bcc6a8))
GB37_MANAGER_3OP_16(sub_1400a2fb0, GB37_TI_LEA(0x140bcc688))
GB37_MANAGER_3OP_16(sub_1400a3020, GB37_TI_LEA(0x140bcc668))
GB37_MANAGER_3OP_8(sub_1400a3060, GB37_TI_LEA(0x140bcc658))
GB37_MANAGER_2OP(sub_1400a30a0, GB37_TI_LEA(0x140bcc638))
GB37_MANAGER_3OP_8(sub_1400a30d0, GB37_TI_LEA(0x140bcc628))

// ---------------------------------------------------------------------------
// _M_invoke bodies.  The functor is stored in place, so `functor` points at
// the captured pointer(s).
// ---------------------------------------------------------------------------

// 0x1400a2990: obj+0xb6e8 non-null ? (byte obj+0xb938) ^ 1 : 0.
std::uint32_t sub_1400a2990(char* const* functor) {
    const char* obj = *functor;
    std::uint32_t r = 0;
    if (GB_FIELD(const std::uint64_t, obj, 0xb6e8) != 0)
        r = static_cast<std::uint32_t>(GB_FIELD(const std::uint8_t, obj, 0xb938)) ^ 1u;
    return r;
}

// 0x1400a2a30 / 0x1400a2a80: returns the captured pointer itself.
void* sub_1400a2a30(void* const* functor) { return *functor; }
void* sub_1400a2a80(void* const* functor) { return *functor; }

// 0x1400a2ad0 / 0x1400a2b30: (float)(int field + 2) * constant at 0x140bccdd0.
float sub_1400a2ad0(char* const* functor) {
    std::int32_t v = GB_FIELD(const std::int32_t, *functor, 0x198) + 2;
    return static_cast<float>(v) * GB_G(const float, 0x140bccdd0);
}
float sub_1400a2b30(char* const* functor) {
    std::int32_t v = GB_FIELD(const std::int32_t, *functor, 0x194) + 2;
    return static_cast<float>(v) * GB_G(const float, 0x140bccdd0);
}

// 0x1400a2b90: (byte +0x1c == 1) & byte +0xa0 (only al is defined).
std::uint8_t sub_1400a2b90(char* const* functor) {
    const char* obj = *functor;
    std::uint8_t eq = GB_FIELD(const std::uint8_t, obj, 0x1c) == 1 ? 1 : 0;
    return static_cast<std::uint8_t>(eq & GB_FIELD(const std::uint8_t, obj, 0xa0));
}

// 0x1400a2bf0 / 0x1400a2cc0: qword at obj+0xeb48.
void* sub_1400a2bf0(char* const* functor) { return GB_FIELD(void* const, *functor, 0xeb48); }
void* sub_1400a2cc0(char* const* functor) { return GB_FIELD(void* const, *functor, 0xeb48); }

// 0x1400a2dd0: does the 4-byte-element vector at obj+0xebb0 contain an
// element whose low uint16 equals *key?  (std::find, unrolled by GCC.)
bool sub_1400a2dd0(char* const* functor, const std::int32_t* key) {
    const char* obj = *functor;
    const std::uint8_t* end = GB_FIELD(const std::uint8_t* const, obj, 0xebb8);
    const std::uint8_t* p = GB_FIELD(const std::uint8_t* const, obj, 0xebb0);
    if (end == p) return false;
    const std::int32_t k = *key;
    for (; p != end; p += 4) {
        if (k == static_cast<std::int32_t>(*reinterpret_cast<const std::uint16_t*>(p))) break;
    }
    return end != p;
}

// 0x1400a2ec0: byte +0xcd ? byte +0x95 : 0.
std::uint32_t sub_1400a2ec0(char* const* functor) {
    const char* obj = *functor;
    std::uint32_t r = 0;
    if (GB_FIELD(const std::uint8_t, obj, 0xcd) != 0) r = GB_FIELD(const std::uint8_t, obj, 0x95);
    return r;
}

// 0x1400a2f20: captures-by-reference struct {obj, const float*, const int*, const int*}.
void sub_1400a2f20(char** const* functor) {
    char** cap = *functor;
    char* obj = cap[0];
    const float* lim = reinterpret_cast<const float*>(cap[1]);
    float t = GB_G(const float, 0x140bccdd4) * GB_FIELD(float, obj, 0x30);
    t = t + GB_FIELD(float, obj, 0x28);
    const bool above = t > *lim;  // comiss + seta
    GB_FIELD(std::uint32_t, obj, 0x34c) = 0x3e4ccccdu;  // 0.2f
    const std::int32_t* a = reinterpret_cast<const std::int32_t*>(cap[2]);
    const std::int32_t* b = reinterpret_cast<const std::int32_t*>(cap[3]);
    std::int32_t va = *a;
    GB_FIELD(std::uint8_t, obj, 0x2c8) = above ? 1 : 0;
    GB_FIELD(std::int32_t, obj, 0x344) = va;
    GB_FIELD(std::int32_t, obj, 0x348) = *b;
    GB_FIELD(std::int32_t, obj, 0x33c) = *a;
    std::int32_t vb = *b;
    GB_FIELD(std::int32_t, obj, 0x334) += 1;
    GB_FIELD(std::uint32_t, obj, 0x2cc) |= 0xa00u;
    GB_FIELD(std::int32_t, obj, 0x340) = vb;
}

// 0x1400a2f90: functor {dst16*, flag*}: copy the 16-byte argument, set flag.
void sub_1400a2f90(char* const* functor, const std::uint8_t* arg) {
    __builtin_memcpy(functor[0], arg, 16);
    *reinterpret_cast<std::uint8_t*>(functor[1]) = 1;
}

// 0x1400a2ff0: functor {obj, const float[2]*}: distance from (obj+0x28,
// obj+0x2c) to the captured point.
float sub_1400a2ff0(char* const* functor) {
    const char* obj = functor[0];
    const float* v = reinterpret_cast<const float*>(functor[1]);
    float dy = GB_FIELD(const float, obj, 0x2c) - v[1];
    float dx = GB_FIELD(const float, obj, 0x28) - v[0];
    dy = dy * dy;
    dx = dx * dx;
    return __builtin_sqrtf(dx + dy);
}

namespace {
struct VecGuard37 {
    ByteVector v;
    ~VecGuard37() {
        if (v.begin != nullptr) sub_140af1ff0(v.begin, static_cast<std::uint64_t>(v.cap - v.begin));
    }
};
struct PacketExtraGuard37 {
    ByteVector* v;
    ~PacketExtraGuard37() {
        if (v->begin != nullptr) sub_140af1ff0(v->begin, static_cast<std::uint64_t>(v->cap - v->begin));
    }
};
struct ExcGuard37 {
    void* e;
    ~ExcGuard37() {
        if (e != nullptr) sub_140af2410(e);
    }
};
}  // namespace

// 0x1400a3110: pet battle packet handler: requires message type 4 (game
// update message), copies the 0x38-byte header into a stack packet and, when
// enabled (+0x10ea6) in state 6 (+0xe628), serializes it and appends it to
// the outgoing list at +0xeb40; counts type-3 packets at +0xe030.
void sub_1400a3110(char* const* functor, const std::int32_t* type, const std::uint8_t* header) {
    char* obj = *functor;
    if (*type != 4) {
        void* e = sub_140af2120(0x10);
        {
            ExcGuard37 g{e};
            // "pet battle packet uses the game update message"
            sub_140aa5ba0(e, GB_GP(const char, 0x140bca2a0));
            g.e = nullptr;
        }
        sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
    }
    PacketBuf pkt;
    pkt.header = reinterpret_cast<std::uint8_t*>(pkt.inline_header);
    pkt.extra.begin = nullptr;
    pkt.extra.end = nullptr;
    pkt.extra.cap = nullptr;
    __builtin_memcpy(pkt.inline_header, header, 0x38);
    PacketExtraGuard37 pg{&pkt.extra};
    if (GB_FIELD(std::uint8_t, obj, 0x10ea6) == 0) return;
    if (GB_FIELD(std::int32_t, obj, 0xe628) != 6) return;
    std::uint8_t r;
    {
        VecGuard37 tmp;
        sub_14073e980(&tmp.v, &pkt);
        r = sub_1405bd990(obj + 0xeb40, GB_FIELD(void*, obj, 0xeb48), &tmp.v, 1);
    }
    if (r != 0 && *pkt.header == 3) GB_FIELD(std::int32_t, obj, 0xe030) += 1;
}

// 0x1400a32f0: when enabled (+0x10ea6) in state 6 (+0xe628), serializes the
// packet and inserts it into the list at +0xeb40 at position *pos.
void sub_1400a32f0(char* const* functor, void* packet, void* const* pos) {
    char* obj = *functor;
    if (GB_FIELD(std::uint8_t, obj, 0x10ea6) == 0) return;
    if (GB_FIELD(std::int32_t, obj, 0xe628) != 6) return;
    void* p = *pos;
    VecGuard37 tmp;
    sub_14073e980(&tmp.v, packet);
    sub_1405bd990(obj + 0xeb40, p, &tmp.v, 1);
}

}  // namespace gt::enet

GB_HOOK(0x1400a28b0, gt::enet::sub_1400a28b0)
GB_HOOK(0x1400a28e0, gt::enet::sub_1400a28e0)
GB_HOOK(0x1400a2920, gt::enet::sub_1400a2920)
GB_HOOK(0x1400a2950, gt::enet::sub_1400a2950)
GB_HOOK(0x1400a2990, gt::enet::sub_1400a2990)
GB_HOOK(0x1400a29b0, gt::enet::sub_1400a29b0)
GB_HOOK(0x1400a29f0, gt::enet::sub_1400a29f0)
GB_HOOK(0x1400a2a30, gt::enet::sub_1400a2a30)
GB_HOOK(0x1400a2a40, gt::enet::sub_1400a2a40)
GB_HOOK(0x1400a2a80, gt::enet::sub_1400a2a80)
GB_HOOK(0x1400a2a90, gt::enet::sub_1400a2a90)
GB_HOOK(0x1400a2ad0, gt::enet::sub_1400a2ad0)
GB_HOOK(0x1400a2af0, gt::enet::sub_1400a2af0)
GB_HOOK(0x1400a2b30, gt::enet::sub_1400a2b30)
GB_HOOK(0x1400a2b50, gt::enet::sub_1400a2b50)
GB_HOOK(0x1400a2b90, gt::enet::sub_1400a2b90)
GB_HOOK(0x1400a2bb0, gt::enet::sub_1400a2bb0)
GB_HOOK(0x1400a2bf0, gt::enet::sub_1400a2bf0)
GB_HOOK(0x1400a2c00, gt::enet::sub_1400a2c00)
GB_HOOK(0x1400a2c40, gt::enet::sub_1400a2c40)
GB_HOOK(0x1400a2c80, gt::enet::sub_1400a2c80)
GB_HOOK(0x1400a2cc0, gt::enet::sub_1400a2cc0)
GB_HOOK(0x1400a2cd0, gt::enet::sub_1400a2cd0)
GB_HOOK(0x1400a2d10, gt::enet::sub_1400a2d10)
GB_HOOK(0x1400a2d50, gt::enet::sub_1400a2d50)
GB_HOOK(0x1400a2d90, gt::enet::sub_1400a2d90)
GB_HOOK(0x1400a2dd0, gt::enet::sub_1400a2dd0)
GB_HOOK(0x1400a2e80, gt::enet::sub_1400a2e80)
GB_HOOK(0x1400a2ec0, gt::enet::sub_1400a2ec0)
GB_HOOK(0x1400a2ee0, gt::enet::sub_1400a2ee0)
GB_HOOK(0x1400a2f20, gt::enet::sub_1400a2f20)
GB_HOOK(0x1400a2f90, gt::enet::sub_1400a2f90)
GB_HOOK(0x1400a2fb0, gt::enet::sub_1400a2fb0)
GB_HOOK(0x1400a2ff0, gt::enet::sub_1400a2ff0)
GB_HOOK(0x1400a3020, gt::enet::sub_1400a3020)
GB_HOOK(0x1400a3060, gt::enet::sub_1400a3060)
GB_HOOK(0x1400a30a0, gt::enet::sub_1400a30a0)
GB_HOOK(0x1400a30d0, gt::enet::sub_1400a30d0)
GB_HOOK(0x1400a3110, gt::enet::sub_1400a3110)
GB_HOOK(0x1400a32f0, gt::enet::sub_1400a32f0)
