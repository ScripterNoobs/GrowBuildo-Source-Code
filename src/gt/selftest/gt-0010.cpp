// Batch gt-0010 (index 9): native clothing/death self-test helpers.
// Translated 1:1 from the original machine code (out/cache/text.dis) with the
// Hex-Rays output of ida-full/140022be0.c as a hint.  The object fields are
// accessed by observed offset; no owner header exists for this object yet.
//
// std::map<K,V> nodes (libstdc++ _Rb_tree): left +0x10, right +0x18,
// key +0x20, mapped value +0x24 (u32 maps) or +0x28 (record maps).
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
std::int64_t sub_140305160(const char* fmt, ...);                 // log printf
void sub_1401b16c0(void* out, void* base, std::uint32_t id);
float sub_1402356a0(void* obj, std::int32_t id);
void sub_14002a3c0(std::uint32_t* stage, void* self, void* record, std::uint32_t* type,
                   const char* reason);
void sub_1402ce540(void* obj);
void sub_1402ce470(void* obj);
void sub_140072850(void* self, std::int32_t code);
std::int32_t sub_14077cc00(void* obj, std::uint32_t type);
void sub_140075c40(void* str, const char* s, void* alloc);         // std::string(const char*, alloc)
void sub_14028aa20(float* out, void* obj, void* str);
void sub_140acf650(void* str);                                     // std::string::~string
void sub_140061ac0(void* self, float x, float y);
void sub_1400ed0b0(void* self, float x, float y);
[[noreturn]] void sub_140b99a80(const char* what);                 // std::__throw_out_of_range
void sub_14009cac0(void* node);                                    // _Rb_tree::_M_erase
void sub_14009c910(void* node);                                    // _Rb_tree::_M_erase
void sub_140af1ff0(void* p, std::uint64_t size);                   // operator delete(void*, size_t)
}

namespace gt::selftest {

using u8 = std::uint8_t;

namespace {

inline u8* Node(u8* n, int off) { return GB_FIELD(u8*, n, off); }

// std::map<unsigned, unsigned>::find on the header at `header`; nullptr = end().
u8* FindU32(u8* header, std::uint32_t key) {
    u8* x = Node(header, 0x8);
    u8* y = header;
    while (x != nullptr) {
        if (GB_FIELD(std::uint32_t, x, 0x20) < key) {
            x = Node(x, 0x18);
        } else {
            y = x;
            x = Node(x, 0x10);
        }
    }
    if (y == header || key < GB_FIELD(std::uint32_t, y, 0x20)) return nullptr;
    return y;
}

// std::map<int, ...>::find on the header at `header`; nullptr = end().
u8* FindI32(u8* header, std::int32_t key) {
    u8* x = Node(header, 0x8);
    u8* y = header;
    while (x != nullptr) {
        if (key > GB_FIELD(std::int32_t, x, 0x20)) {
            x = Node(x, 0x18);
        } else {
            y = x;
            x = Node(x, 0x10);
        }
    }
    if (y == header || key < GB_FIELD(std::int32_t, y, 0x20)) return nullptr;
    return y;
}

inline std::uint32_t ValueU32Or0(u8* header, std::uint32_t key) {
    u8* n = FindU32(header, key);
    return n != nullptr ? GB_FIELD(std::uint32_t, n, 0x24) : 0;
}

struct StringGuard {
    void* str;
    ~StringGuard() { sub_140acf650(str); }
};

using FnMgr = void (*)(void*, void*, int);

// std::function destructor: manager(&f, &f, __destroy_functor).
inline void DestroyFunction(u8* self, int off) {
    if (FnMgr m = GB_FIELD(FnMgr, self, off + 0x10)) m(self + off, self + off, 3);
}

// Inlined _Rb_tree::_M_erase of a map with 0x30-byte nodes.
inline void EraseMap(u8* self, int rootOff, void (*eraseSub)(void*)) {
    u8* n = GB_FIELD(u8*, self, rootOff);
    while (n != nullptr) {
        eraseSub(Node(n, 0x18));
        u8* left = Node(n, 0x10);
        sub_140af1ff0(n, 0x30);
        n = left;
    }
}

}  // namespace

// 0x14002d950: lambda logging a failed native clothing emotion check.
// closure: [0] self, [1] -> key holder (+0x20 int), [2] -> {base, obj(+0x20)},
// [3] -> -> object with map<u32,u32> at +0x34b8.
std::int64_t ClothingEmotionFailedLog(void** closure, const char* what) {
    u8* obj = *static_cast<u8**>(closure[3]);
    u8* hdr = obj + 0x34b8;
    std::uint32_t emit4 = 0, emit7 = 0, emit6 = 0, emit8 = 0;
    if (Node(hdr, 0x8) != nullptr) {
        emit4 = ValueU32Or0(hdr, 4);
        emit7 = ValueU32Or0(hdr, 7);
        emit6 = ValueU32Or0(hdr, 6);
        emit8 = ValueU32Or0(hdr, 8);
    }
    void** pair = static_cast<void**>(closure[2]);
    alignas(16) u8 raw[32];
    sub_1401b16c0(raw, static_cast<u8*>(pair[0]) + 0x2220,
                  GB_FIELD(std::uint32_t, pair[1], 0x20));
    u8* self = static_cast<u8*>(closure[0]);
    std::uint32_t rawEE8 = GB_FIELD(std::uint32_t, raw, 0x10);
    std::uint32_t emotion = 0;
    if (Node(self + 0x3e08, 0x8) != nullptr) {
        u8* n = FindI32(self + 0x3e08, GB_FIELD(std::int32_t, closure[1], 0x20));
        if (n != nullptr) emotion = GB_FIELD(std::uint32_t, n, 0x24);
    }
    return sub_140305160(GB_GP(const char, 0x140baae00), GB_FIELD(std::uint32_t, self, 0xaa0),
                         what, emotion, rawEE8, emit8, emit6, emit7, emit4);
}

// 0x14002dbf0: native clothing death / respawn timeline step.
// Returns 1 (not applicable / finished), 0 (waiting / advanced), -1 (failed).
std::int32_t ClothingDeathStep(u8* p, std::uint32_t stage, bool worn) {
    std::uint32_t stageLocal = stage;  // address passed to the failure reporter
    if (GB_FIELD(u8, p, 0xd97) == 0) return 1;
    const std::int32_t item = GB_FIELD(std::int32_t, p, 0xdd0);
    const bool notA = (item != 0x48e) && (item != 0xc28);
    const bool notB = notA && (item != 0x68a) && (item != 0xc20);
    bool check = notB && (((std::uint32_t)(item - 0x78e) & 0xfffffffdu) != 0);
    if (check) return 1;
    std::uint32_t elapsed = GB_FIELD(std::uint32_t, p, 0xb18);
    if (elapsed == stage && GB_FIELD(std::int32_t, p, 0xb1c) == 8) return 1;

    u8* rec = FindI32(p + 0xed78, GB_FIELD(std::int32_t, p, 0xedb8));
    if (rec == nullptr) sub_140b99a80(GB_GP(const char, 0x140baa100));  // "map::at"

    const std::uint32_t now = GB_FIELD(std::uint32_t, p, 0x1cc);
    u8* val = rec + 0x28;
    if (elapsed == stage) {
        elapsed = now - GB_FIELD(std::uint32_t, p, 0xb20);
    } else {
        GB_FIELD(std::uint32_t, p, 0xb18) = stage;
        elapsed = 0;
        GB_FIELD(std::uint32_t, p, 0xb1c) = 0;
        GB_FIELD(std::uint32_t, p, 0xb20) = now;
    }

    std::int32_t variant = GB_FIELD(std::int32_t, p, 0xdd4);
    bool dl;
    if (variant != 0 && stage > 2) {
        dl = (variant != 0xc28) && (variant != 0x48e);
    } else {
        dl = notA;
        variant = item;
    }
    bool checkSrc;       // r9
    std::uint32_t type;  // ebp
    if (!dl) {
        check = worn; checkSrc = false; type = 0x33;
    } else if (variant == 0x68a || variant == 0xc20) {
        check = worn; checkSrc = true; type = 0x2b;
    } else if (variant == 0x78e) {
        check = worn; checkSrc = false; type = 0x63;
    } else if (variant == 0x790) {
        check = worn; checkSrc = true; type = 0x64;
    } else if (!notA) {
        check = false; checkSrc = false; type = 0x33;
    } else if (!notB) {
        check = false; checkSrc = true; type = 0x2b;
    } else {
        type = (item == 0x78e) ? 0x63 : 0x64;
        checkSrc = item != 0x78e;
    }
    std::uint32_t typeLocal = type;
    GB_FIELD(std::uint32_t, p, 0xdcc) = now;

    const char* reason;
    if (elapsed > 0x2328) {
        reason = GB_GP(const char, 0x140baae57);  // "death timeline timeout"
        goto fail;
    }

    switch (GB_FIELD(std::int32_t, p, 0xb1c)) {
    case 0: {
        if (GB_FIELD(u8, rec, 0x2f1) == 0) return 0;
        if (GB_FIELD(u8, rec, 0x31c) != 0) return 0;
        std::uint32_t src = GB_FIELD(std::uint16_t, rec, 0x40);
        if (worn) {
            if (src != (std::uint32_t)variant) return 0;
        } else if (src != 0) {
            return 0;
        }
        sub_1402ce540(p + 0xc038);
        GB_FIELD(std::uint64_t, p, 0xb1c) = 1ull | ((std::uint64_t)now << 32);
        return 0;
    }
    case 1: {
        if (elapsed <= 0x18f) return 0;
        float eac = sub_1402356a0(p + 0x2220, GB_FIELD(std::int32_t, rec, 0x48));
        if (checkSrc) {
            if (eac > 0.0f) return 0;
            if (!(0.0f >= eac)) {
                reason = GB_GP(const char, 0x140baae70);  // "unordered timed43 source state"
                goto fail;
            }
        }
        std::uint64_t packed = 2ull | ((std::uint64_t)now << 32);
        std::uint32_t jump = GB_FIELD(std::uint32_t, rec, 0x354);
        GB_FIELD(std::uint32_t, p, 0xb3c) = jump;
        sub_140305160(GB_GP(const char, 0x140baae90), item, stage, type, (double)eac, jump);
        GB_FIELD(std::uint32_t, p, 0xb24) = ValueU32Or0(p + 0x34b8, type);
        GB_FIELD(std::uint32_t, p, 0xb28) = ValueU32Or0(p + 0x3488, type);
        GB_FIELD(std::uint32_t, p, 0xb2c) = GB_FIELD(std::uint32_t, rec, 0x344);
        sub_140072850(p, 0x1b);
        GB_FIELD(std::uint64_t, p, 0xb1c) = packed;
        return 0;
    }
    case 2: {
        if (elapsed <= 0x257) return 0;
        std::int64_t* q = GB_FIELD(std::int64_t*, p, 0xbab8);
        if (q == nullptr || *q == 0 || GB_FIELD(u8, p, 0xbb04) != 0) {
            reason = GB_GP(const char, 0x140baaed7);  // "pause did not open"
            goto fail;
        }
        alignas(16) u8 str[32];
        char alloc;
        float pos[2];
        sub_140075c40(str, GB_GP(const char, 0x140baaeea), &alloc);  // "Respawn"
        {
            StringGuard guard{str};
            sub_14028aa20(pos, p + 0xbaa8, str);
        }
        sub_140061ac0(p, pos[0], pos[1]);
        sub_1400ed0b0(p, pos[0], pos[1]);
        GB_FIELD(std::uint64_t, p, 0xb1c) = 3ull | ((std::uint64_t)now << 32);
        return 0;
    }
    case 3: {
        if (GB_FIELD(u8, rec, 0x31c) == 0) return 0;
        if (GB_FIELD(std::uint32_t, p, 0xb2c) >= GB_FIELD(std::uint32_t, rec, 0x344)) return 0;
        if (GB_FIELD(std::uint32_t, rec, 0x354) != GB_FIELD(std::uint32_t, p, 0xb3c)) {
            reason = GB_GP(const char, 0x140baaef8);  // "death effect not isolated from jump source"
            goto fail;
        }
        if (checkSrc) {
            float eac = sub_1402356a0(p + 0x2220, GB_FIELD(std::int32_t, rec, 0x48));
            if (!(0.0f >= eac)) {
                reason = GB_GP(const char, 0x140baaef8);
                goto fail;
            }
        }
        if (check) {
            if (Node(p + 0x34b8, 0x8) == nullptr) return 0;
            u8* n = FindU32(p + 0x34b8, type);
            if (n == nullptr) return 0;
            if (GB_FIELD(std::uint32_t, p, 0xb24) >= GB_FIELD(std::uint32_t, n, 0x24)) return 0;
            if (Node(p + 0x3488, 0x8) == nullptr) return 0;
            n = FindU32(p + 0x3488, type);
            if (n == nullptr) return 0;
            if (GB_FIELD(std::uint32_t, p, 0xb28) >= GB_FIELD(std::uint32_t, n, 0x24)) return 0;
            if (type == 0x33) {
                std::uint32_t want = (variant == 0xc28) ? 1u : 0u;
                u8* it = p + 0x4130;
                u8* end = p + 0xb130;
                for (;;) {
                    if (GB_FIELD(std::int32_t, it, 0) == 0x33 &&
                        GB_FIELD(std::uint32_t, it, 0x2c) == want)
                        break;
                    it += 0x38;
                    if (end == it) return 0;
                }
            } else {
                if (sub_14077cc00(p + 0x4058, type) == 0) return 0;
            }
        } else {
            if (GB_FIELD(std::uint32_t, p, 0xb24) != ValueU32Or0(p + 0x34b8, type)) {
                reason = GB_GP(const char, 0x140baaf28);  // "unequipped death emitted clothing source"
                goto fail;
            }
        }
        if (elapsed <= 0x383) return 0;
        GB_FIELD(std::uint32_t, p, 0xb1c) = 4;
        GB_FIELD(std::uint32_t, p, 0xb20) = now;
        return 0;
    }
    case 4:
        if (elapsed <= 0x18f) return 0;
        GB_FIELD(std::uint32_t, p, 0xb24) = ValueU32Or0(p + 0x34b8, type);
        GB_FIELD(std::uint32_t, p, 0xb1c) = 5;
        GB_FIELD(std::uint32_t, p, 0xb20) = now;
        return 0;
    case 5:
        if (elapsed <= 0x15d) return 0;
        if (GB_FIELD(std::uint32_t, p, 0xb24) != ValueU32Or0(p + 0x34b8, type)) {
            reason = GB_GP(const char, 0x140baaf58);  // "death clothing source continued after first second"
            goto fail;
        }
        GB_FIELD(std::uint32_t, p, 0xb1c) = 6;
        GB_FIELD(std::uint32_t, p, 0xb20) = now;
        return 0;
    case 6: {
        if (GB_FIELD(u8, rec, 0x31c) != 0) return 0;
        if (GB_FIELD(std::int32_t, rec, 0x310) != 0) return 0;
        if (GB_FIELD(u8, rec, 0x2f1) == 0) return 0;
        if (Node(p + 0x3d08, 0x8) != nullptr) {
            u8* n = FindI32(p + 0x3d08, GB_FIELD(std::int32_t, rec, 0x48));
            if (n != nullptr && GB_FIELD(u8, n, 0x9c) == 6) return 0;
        }
        if (!check) {
            if (sub_14077cc00(p + 0x4058, type) != 0) return 0;
        }
        sub_140305160(GB_GP(const char, 0x140baaf90), item, stage, (std::uint32_t)(u8)worn,
                      (std::uint32_t)(u8)check, type, (std::uint32_t)(variant == 0xc28));
        sub_1402ce470(p + 0xc038);
        GB_FIELD(std::uint32_t, p, 0xb1c) = 7;
        GB_FIELD(std::uint32_t, p, 0xb20) = now;
        return 0;
    }
    case 7:
        if (elapsed <= 0x257) return 0;
        if ((stage == 2 || stage == 5) && item == 0x78e) {
            sub_140072850(p, 0x4000004f);
            sub_140305160(GB_GP(const char, 0x140bab038));
        }
        GB_FIELD(std::uint32_t, p, 0xb1c) = 8;
        return 1;
    default:
        return 0;
    }

fail:
    sub_14002a3c0(&stageLocal, p, val, &typeLocal, reason);
    return -1;
}

// 0x14002e760: destructor of a pair of std::function objects (+0x00, +0x20).
void FunctionPair_Destroy(u8* self) {
    DestroyFunction(self, 0x20);
    DestroyFunction(self, 0x00);
}

// 0x14002e7a0: zero-initialising constructor (std::function members and two
// empty std::map headers at +0x88 and +0xd8).  Returns self + 0xd8 (rax).
u8* HarnessCallbacks_Init(u8* c) {
    GB_FIELD(std::uint64_t, c, 0x10) = 0;
    GB_FIELD(u8*, c, 0x98) = c + 0x88;
    GB_FIELD(u8*, c, 0xa0) = c + 0x88;
    GB_FIELD(std::uint64_t, c, 0x18) = 0;
    GB_FIELD(std::uint64_t, c, 0x30) = 0;
    GB_FIELD(std::uint64_t, c, 0x38) = 0;
    GB_FIELD(std::uint64_t, c, 0x50) = 0;
    GB_FIELD(std::uint64_t, c, 0x58) = 0;
    GB_FIELD(std::uint64_t, c, 0x70) = 0;
    GB_FIELD(std::uint64_t, c, 0x78) = 0;
    GB_FIELD(std::uint32_t, c, 0x88) = 0;
    GB_FIELD(std::uint64_t, c, 0x90) = 0;
    GB_FIELD(std::uint64_t, c, 0xa8) = 0;
    GB_FIELD(std::uint64_t, c, 0xc0) = 0;
    GB_FIELD(std::uint64_t, c, 0xc8) = 0;
    GB_FIELD(std::uint32_t, c, 0xd8) = 0;
    GB_FIELD(std::uint64_t, c, 0xe0) = 0;
    GB_FIELD(u8*, c, 0xe8) = c + 0xd8;
    GB_FIELD(u8*, c, 0xf0) = c + 0xd8;
    GB_FIELD(std::uint64_t, c, 0xf8) = 0;
    GB_FIELD(std::uint64_t, c, 0x110) = 0;
    GB_FIELD(std::uint64_t, c, 0x118) = 0;
    GB_FIELD(std::uint64_t, c, 0x130) = 0;
    GB_FIELD(std::uint64_t, c, 0x138) = 0;
    static constexpr int kZero16[] = {0x00, 0x20, 0x40, 0x60, 0xb0, 0x100, 0x120, 0x140};
    for (int off : kZero16) {
        GB_FIELD(std::uint64_t, c, off) = 0;
        GB_FIELD(std::uint64_t, c, off + 8) = 0;
    }
    GB_FIELD(std::uint64_t, c, 0x150) = 0;
    GB_FIELD(std::uint64_t, c, 0x158) = 0;
    return c + 0xd8;
}

// 0x14002e8e0: destructor matching HarnessCallbacks_Init.
void HarnessCallbacks_Destroy(u8* c) {
    DestroyFunction(c, 0x140);
    DestroyFunction(c, 0x120);
    DestroyFunction(c, 0x100);
    EraseMap(c, 0xe0, sub_14009cac0);
    DestroyFunction(c, 0xb0);
    EraseMap(c, 0x90, sub_14009c910);
    DestroyFunction(c, 0x60);
    DestroyFunction(c, 0x40);
    DestroyFunction(c, 0x20);
    DestroyFunction(c, 0x00);
}

// 0x14002ea20: destructor of the variant with an extra std::function at +0x160.
void HarnessCallbacksEx_Destroy(u8* c) {
    DestroyFunction(c, 0x160);
    DestroyFunction(c, 0x140);
    DestroyFunction(c, 0x120);
    DestroyFunction(c, 0x100);
    EraseMap(c, 0xe0, sub_14009cac0);
    DestroyFunction(c, 0xb0);
    EraseMap(c, 0x90, sub_14009c910);
    DestroyFunction(c, 0x60);
    DestroyFunction(c, 0x40);
    DestroyFunction(c, 0x20);
    DestroyFunction(c, 0x00);
}

}  // namespace gt::selftest

GB_HOOK(0x14002d950, gt::selftest::ClothingEmotionFailedLog)
GB_HOOK(0x14002dbf0, gt::selftest::ClothingDeathStep)
GB_HOOK(0x14002e760, gt::selftest::FunctionPair_Destroy)
GB_HOOK(0x14002e7a0, gt::selftest::HarnessCallbacks_Init)
GB_HOOK(0x14002e8e0, gt::selftest::HarnessCallbacks_Destroy)
GB_HOOK(0x14002ea20, gt::selftest::HarnessCallbacksEx_Destroy)
