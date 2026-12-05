// Batch gt-0086 (0x140171560..0x140171e6d): std::function<> managers
// (_Function_handler<..>::_M_manager for locally stored lambdas) plus the
// small lambda bodies / lookup helpers that sit between them.
//
// Manager protocol (libstdc++ _Manager_operation):
//   0 __get_type_info   -> *dest = &typeid(lambda)
//   1 __get_functor_ptr -> *dest = &src (functor stored in-place)
//   2 __clone_functor   -> copy the in-place functor (8 or 16 bytes; nothing
//                          for empty lambdas, whose managers only handle 0/1)
//   3 __destroy_functor -> trivial
// All return false (xor eax,eax).  The type_info pointer is either taken as an
// address (lea, typeinfo inside the image) or loaded from a .refptr slot (mov).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace gt::inventory {
namespace {

inline char* Bytes(void* p) { return static_cast<char*>(p); }
template <typename T> inline T& At(void* base, std::uint64_t off) {
    return *reinterpret_cast<T*>(Bytes(base) + off);
}

enum : std::int32_t { kGetTypeInfo = 0, kGetFunctorPtr = 1, kCloneFunctor = 2 };

}  // namespace

// Managers: E = empty lambda (ops 0/1), P = 8-byte in-place functor,
// X = 16-byte in-place functor.  TI kind L = typeinfo via lea, R = via .refptr load.
#define GB_MGR_TI_L(TI) (*reinterpret_cast<void**>(dest) = static_cast<void*>(GB_GP(char, TI)))
#define GB_MGR_TI_R(TI) (*reinterpret_cast<void**>(dest) = GB_G(void*, TI))

#define GB_MGR_E(NAME, TIKIND, TI)                                                  \
    std::uint32_t NAME(void* dest, void* src, std::int32_t op) {                    \
        if (op == kGetTypeInfo) { GB_MGR_TI_##TIKIND(TI); return 0; }              \
        if (op == kGetFunctorPtr) *reinterpret_cast<void**>(dest) = src;           \
        return 0;                                                                   \
    }
#define GB_MGR_P(NAME, TIKIND, TI)                                                  \
    std::uint32_t NAME(void* dest, void* src, std::int32_t op) {                    \
        if (op == kGetTypeInfo) { GB_MGR_TI_##TIKIND(TI); return 0; }              \
        if (op == kGetFunctorPtr) { *reinterpret_cast<void**>(dest) = src; return 0; } \
        if (op == kCloneFunctor)                                                    \
            *reinterpret_cast<void**>(dest) = *reinterpret_cast<void**>(src);      \
        return 0;                                                                   \
    }
#define GB_MGR_X(NAME, TIKIND, TI)                                                  \
    std::uint32_t NAME(void* dest, void* src, std::int32_t op) {                    \
        if (op == kGetTypeInfo) { GB_MGR_TI_##TIKIND(TI); return 0; }              \
        if (op == kGetFunctorPtr) { *reinterpret_cast<void**>(dest) = src; return 0; } \
        if (op == kCloneFunctor) std::memcpy(dest, src, 16);                        \
        return 0;                                                                   \
    }

GB_MGR_E(Manager_1401715a0, R, 0x140d07470)
GB_MGR_E(Manager_1401715d0, R, 0x140d07410)
GB_MGR_X(Manager_140171600, R, 0x140d074a0)
GB_MGR_P(Manager_1401716a0, R, 0x140d07440)
GB_MGR_P(Manager_1401716e0, R, 0x140d074b0)
GB_MGR_P(Manager_140171730, L, 0x140be5d08)
GB_MGR_E(Manager_1401717d0, R, 0x140d07450)
GB_MGR_P(Manager_140171800, R, 0x140d07490)
GB_MGR_P(Manager_140171840, R, 0x140d07420)
GB_MGR_P(Manager_140171880, R, 0x140d07460)
GB_MGR_E(Manager_1401718c0, L, 0x140be5cf8)
GB_MGR_P(Manager_1401718f0, L, 0x140be5ce8)
GB_MGR_P(Manager_140171930, R, 0x140d07480)
GB_MGR_X(Manager_140171970, R, 0x140d07430)
GB_MGR_P(Manager_1401719b0, L, 0x140be5cd8)
GB_MGR_P(Manager_1401719f0, L, 0x140be5cc8)
GB_MGR_P(Manager_140171a40, L, 0x140be5cb8)
GB_MGR_X(Manager_140171a80, L, 0x140be5ca8)
GB_MGR_P(Manager_140171ac0, L, 0x140be5c98)
GB_MGR_P(Manager_140171b10, L, 0x140be5c88)
GB_MGR_E(Manager_140171b50, L, 0x140be5c78)
GB_MGR_P(Manager_140171b80, L, 0x140be5c68)
GB_MGR_E(Manager_140171bc0, L, 0x140be5c58)
GB_MGR_P(Manager_140171bf0, L, 0x140be5c48)
GB_MGR_P(Manager_140171ca0, L, 0x140be5c38)
GB_MGR_E(Manager_140171ce0, L, 0x140be5c28)
GB_MGR_E(Manager_140171d10, L, 0x140be5c18)
GB_MGR_P(Manager_140171d40, L, 0x140be5c08)
GB_MGR_P(Manager_140171d90, L, 0x140be5bf8)
GB_MGR_P(Manager_140171dd0, R, 0x140d073d0)
GB_MGR_P(Manager_140171e30, L, 0x140be5be8)

// 0x140171560: walk the circular list headed at owner+0xf0 (node: next at +0,
// payload at +0x10, int key at +0x20); return &payload or nullptr.  The first
// argument (rcx, lambda storage) is unused.
void* sub_140171560(void* /*functor*/, void* owner, const std::int32_t* key) {
    char* head = Bytes(owner) + 0xf0;
    char* node = At<char*>(owner, 0xf0);
    if (head == node) return nullptr;
    const std::int32_t k = *key;
    while (k != At<std::int32_t>(node, 0x20)) {
        node = At<char*>(node, 0);
        if (head == node) return nullptr;
    }
    return node + 0x10;
}

// 0x140171640: std::map<int, T>::find on (*functor)+0x1178 (header), root at
// +0x1180; node: left +0x10, right +0x18, key +0x20, value +0x28.
// Returns &value or nullptr (signed key compares).
void* sub_140171640(void** functor, void* /*unused*/, const std::int32_t* key) {
    char* obj = static_cast<char*>(*functor);
    char* node = At<char*>(obj, 0x1180);
    if (node == nullptr) return nullptr;
    char* header = obj + 0x1178;
    const std::int32_t k = *key;
    char* best = header;
    do {
        char* left = At<char*>(node, 0x10);
        char* right = At<char*>(node, 0x18);
        if (k > At<std::int32_t>(node, 0x20)) {
            node = right;
        } else {
            best = node;
            node = left;
        }
    } while (node != nullptr);
    if (header == best) return nullptr;
    return (k >= At<std::int32_t>(best, 0x20)) ? best + 0x28 : nullptr;
}

// 0x140171720
void* sub_140171720(void** functor) { return static_cast<char*>(*functor) + 0xfa8; }

// 0x140171770: linear search in a vector of 4-byte records {i16 key, u8 val}
// (begin owner+8, end owner+0x10); returns val (zero-extended) or 0.
std::uint32_t sub_140171770(void* /*functor*/, void* owner, const std::int32_t* key) {
    char* it = At<char*>(owner, 0x8);
    char* end = At<char*>(owner, 0x10);
    if (it == end) return 0;
    const std::int32_t k = *key;
    for (;;) {
        if (k == static_cast<std::int32_t>(At<std::int16_t>(it, 0)))
            return At<std::uint8_t>(it, 2);
        it += 4;
        if (end == it) return 0;
    }
}

// 0x140171a30
void sub_140171a30(void** functor) { At<std::uint8_t>(*functor, 0x3240) = 0; }

// 0x140171b00
void* sub_140171b00(void** functor) { return static_cast<char*>(*functor) + 0xf80; }

// 0x140171c30: flag byte at +0x11bc set AND map<int,..> at +0x1178 contains key.
// Original leaves exactly 0/1 in rax.
std::uint32_t sub_140171c30(void** functor, const std::int32_t* key) {
    char* obj = static_cast<char*>(*functor);
    if (At<std::uint8_t>(obj, 0x11bc) == 0) return 0;
    char* node = At<char*>(obj, 0x1180);
    if (node == nullptr) return 0;
    char* header = obj + 0x1178;
    const std::int32_t k = *key;
    char* best = header;
    do {
        char* left = At<char*>(node, 0x10);
        char* right = At<char*>(node, 0x18);
        if (k > At<std::int32_t>(node, 0x20)) {
            node = right;
        } else {
            best = node;
            node = left;
        }
    } while (node != nullptr);
    if (header == best) return 0;
    return k >= At<std::int32_t>(best, 0x20) ? 1u : 0u;
}

// 0x140171d80
std::uint32_t sub_140171d80(void** functor) { return At<std::uint8_t>(*functor, 0x11bc); }

// 0x140171e10
void* sub_140171e10(void** functor) {
    char* obj = static_cast<char*>(*functor);
    return At<std::uint8_t>(obj, 0x11bc) == 0 ? nullptr : obj + 0x1030;
}

}  // namespace gt::inventory

GB_HOOK(0x140171560, gt::inventory::sub_140171560)
GB_HOOK(0x1401715a0, gt::inventory::Manager_1401715a0)
GB_HOOK(0x1401715d0, gt::inventory::Manager_1401715d0)
GB_HOOK(0x140171600, gt::inventory::Manager_140171600)
GB_HOOK(0x140171640, gt::inventory::sub_140171640)
GB_HOOK(0x1401716a0, gt::inventory::Manager_1401716a0)
GB_HOOK(0x1401716e0, gt::inventory::Manager_1401716e0)
GB_HOOK(0x140171720, gt::inventory::sub_140171720)
GB_HOOK(0x140171730, gt::inventory::Manager_140171730)
GB_HOOK(0x140171770, gt::inventory::sub_140171770)
GB_HOOK(0x1401717d0, gt::inventory::Manager_1401717d0)
GB_HOOK(0x140171800, gt::inventory::Manager_140171800)
GB_HOOK(0x140171840, gt::inventory::Manager_140171840)
GB_HOOK(0x140171880, gt::inventory::Manager_140171880)
GB_HOOK(0x1401718c0, gt::inventory::Manager_1401718c0)
GB_HOOK(0x1401718f0, gt::inventory::Manager_1401718f0)
GB_HOOK(0x140171930, gt::inventory::Manager_140171930)
GB_HOOK(0x140171970, gt::inventory::Manager_140171970)
GB_HOOK(0x1401719b0, gt::inventory::Manager_1401719b0)
GB_HOOK(0x1401719f0, gt::inventory::Manager_1401719f0)
GB_HOOK(0x140171a30, gt::inventory::sub_140171a30)
GB_HOOK(0x140171a40, gt::inventory::Manager_140171a40)
GB_HOOK(0x140171a80, gt::inventory::Manager_140171a80)
GB_HOOK(0x140171ac0, gt::inventory::Manager_140171ac0)
GB_HOOK(0x140171b00, gt::inventory::sub_140171b00)
GB_HOOK(0x140171b10, gt::inventory::Manager_140171b10)
GB_HOOK(0x140171b50, gt::inventory::Manager_140171b50)
GB_HOOK(0x140171b80, gt::inventory::Manager_140171b80)
GB_HOOK(0x140171bc0, gt::inventory::Manager_140171bc0)
GB_HOOK(0x140171bf0, gt::inventory::Manager_140171bf0)
GB_HOOK(0x140171c30, gt::inventory::sub_140171c30)
GB_HOOK(0x140171ca0, gt::inventory::Manager_140171ca0)
GB_HOOK(0x140171ce0, gt::inventory::Manager_140171ce0)
GB_HOOK(0x140171d10, gt::inventory::Manager_140171d10)
GB_HOOK(0x140171d40, gt::inventory::Manager_140171d40)
GB_HOOK(0x140171d80, gt::inventory::sub_140171d80)
GB_HOOK(0x140171d90, gt::inventory::Manager_140171d90)
GB_HOOK(0x140171dd0, gt::inventory::Manager_140171dd0)
GB_HOOK(0x140171e10, gt::inventory::sub_140171e10)
GB_HOOK(0x140171e30, gt::inventory::Manager_140171e30)
