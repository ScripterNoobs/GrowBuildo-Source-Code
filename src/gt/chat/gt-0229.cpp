// Batch gt-0229 (index 228, 0x1403183a0 .. 0x14031e504).
//
// Converted here (checked against out/cache/text.dis):
//  * 0x14031dec0  uninitialized copy of a fixed array of 15 byte vectors
//                 (std::vector of trivially copyable data, 0x18-byte elements):
//                 operator new + memcpy per element, cleanup landing pad destroys
//                 the already built elements in reverse and resumes unwinding.
//  * 0x14031e0a0  status completion helper: settles two status records
//                 (+0x00/+0x10/+0x40 and +0x48/+0x58/+0x88) via 0x140088ca0 and
//                 reports (code, flag) through one of two std::function members
//                 of the owner (+0x100 or, for codes 510000/510001/510004, +0x120).
//  * 0x14031e290  key binding validation message (label key_name_a): returns the
//                 original string literal explaining why an SDL keycode/modifier
//                 combination cannot be bound, or nullptr.
//
// Not converted in this pass (see work/manifest/batch_228.json): 0x1403183a0.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void* sub_140af2030(std::uint64_t size);              // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);      // operator delete(void*, size_t)
void sub_140088ca0(void* target, void* status);
[[noreturn]] void sub_140b99cb0();                    // std::__throw_bad_function_call
const char* SDL_GetKeyName(std::int32_t key);           // import thunk 0x1409c3a38
}

namespace gt::chat {

namespace {

// std::vector<T> (trivially copyable T) as laid out by libstdc++.
struct RawByteVector {
    std::uint8_t* begin;   // +0x00
    std::uint8_t* end;     // +0x08
    std::uint8_t* cap;     // +0x10
};
static_assert(sizeof(RawByteVector) == 0x18);

// Destroys dst[0 .. *built) in reverse when an exception leaves the copy loop.
struct CopyGuard {
    RawByteVector* base;
    RawByteVector* const* cur;
    bool done;
    ~CopyGuard() {
        if (done) return;
        RawByteVector* p = *cur;
        while (p != base) {
            --p;
            if (p->begin != nullptr)
                sub_140af1ff0(p->begin, static_cast<std::uint64_t>(p->cap - p->begin));
        }
    }
};

}  // namespace

// 0x14031dec0
void CopyVectorArray15(RawByteVector* dst, const RawByteVector* src) {
    RawByteVector* cur = dst;
    CopyGuard guard{dst, &cur, false};
    for (int i = 0; i < 15; ++i) {
        std::int64_t n = src->end - src->begin;
        cur->begin = nullptr;
        cur->cap = nullptr;
        std::uint8_t* p = nullptr;
        if (n != 0) p = static_cast<std::uint8_t*>(sub_140af2030(static_cast<std::uint64_t>(n)));
        cur->begin = p;
        cur->end = p;
        cur->cap = p + n;
        std::int64_t m = src->end - src->begin;
        if (m > 0) {
            std::uint8_t* r = static_cast<std::uint8_t*>(std::memcpy(p, src->begin, static_cast<std::size_t>(m)));
            cur->end = r + m;
        }
        ++src;
        ++cur;
    }
    guard.done = true;
}

// 0x14031e0a0
// layout (status record): +0x00 int32 state, +0x10 int32 code, +0x40 ptr (target at +8),
//                         +0x48 int32 state2, +0x58 int32 flag2, +0x88 ptr (target at +8)
// layout (owner, *self):   +0x100 std::function<..(int&, int&)>, +0x120 same.
void CompleteStatus(void** self, char* st) {
    std::int32_t code;
    std::int32_t flag;
    bool special;
    void* owner;

    if (GB_FIELD(std::int32_t, st, 0x0) == 0) {
        void* p = GB_FIELD(void*, st, 0x40);
        GB_FIELD(std::int32_t, st, 0x0) = 5;
        GB_FIELD(std::int32_t, st, 0x10) = 0;
        if (p == nullptr) {
            if (GB_FIELD(std::int32_t, st, 0x48) != 0) {
                flag = GB_FIELD(std::int32_t, st, 0x58) != 0;
                code = 0;
            } else {
                void* q = GB_FIELD(void*, st, 0x88);
                GB_FIELD(std::int32_t, st, 0x48) = 5;
                flag = 0;
                GB_FIELD(std::int32_t, st, 0x58) = 0;
                code = 0;
                if (q != nullptr) {
                    sub_140088ca0(GB_FIELD(void*, q, 0x8), st + 0x48);
                    flag = GB_FIELD(std::int32_t, st, 0x58) != 0;
                }
            }
            goto plain;
        }
        sub_140088ca0(GB_FIELD(void*, p, 0x8), st);
    }

    code = GB_FIELD(std::int32_t, st, 0x10);
    special = static_cast<std::uint32_t>(code - 510000) <= 1u || code == 510004;
    if (GB_FIELD(std::int32_t, st, 0x48) != 0) {
        flag = GB_FIELD(std::int32_t, st, 0x58) != 0;
    } else {
        void* q = GB_FIELD(void*, st, 0x88);
        GB_FIELD(std::int32_t, st, 0x48) = 5;
        GB_FIELD(std::int32_t, st, 0x58) = 0;
        flag = 0;
        if (q != nullptr) {
            sub_140088ca0(GB_FIELD(void*, q, 0x8), st + 0x48);
            flag = GB_FIELD(std::int32_t, st, 0x58) != 0;
        }
    }
    if (special) {
        owner = *self;
        if (GB_FIELD(void*, owner, 0x130) != nullptr) {
            std::int32_t a = code;
            std::int32_t b = flag;
            using Invoker = void (*)(void*, std::int32_t*, std::int32_t*);
            GB_FIELD(Invoker, owner, 0x138)(static_cast<char*>(owner) + 0x120, &a, &b);
        }
        return;
    }

plain:
    owner = *self;
    {
        std::int32_t a = code;
        std::int32_t b = flag;
        if (GB_FIELD(void*, owner, 0x110) == nullptr) sub_140b99cb0();
        using Invoker = void (*)(void*, std::int32_t*, std::int32_t*);
        GB_FIELD(Invoker, owner, 0x118)(static_cast<char*>(owner) + 0x100, &a, &b);
    }
}

// 0x14031e290  key_name_a
namespace {
inline bool BindingFlag(std::int32_t index) {
    std::uint8_t* table = GB_G(std::uint8_t*, 0x140d04f00);
    return table[static_cast<std::int64_t>(index) * 24 + 0x10] != 0;
}
}  // namespace

const char* KeyBindingProblem(std::int32_t index, std::int32_t key, std::uint16_t mod) {
    const char* const kChooseKey = GB_GP(const char, 0x140c244c0);   // "Choose a keyboard key."
    const char* const kClient = GB_GP(const char, 0x140c244f8);      // "This key is reserved by the client."
    const char* const kSystem = GB_GP(const char, 0x140c24520);      // "This shortcut is reserved by the system."
    const char* const kSingle = GB_GP(const char, 0x140c24550);      // "Choose a single key for this binding."
    const char* const kChat = GB_GP(const char, 0x140c24576);        // "This key opens chat commands."
    const char* const kEnter = GB_GP(const char, 0x140c24598);       // "Enter is reserved for chat and menus."
    const char* const kAddKey = GB_GP(const char, 0x140c244d7);      // "Add a key to this modifier."

    if (key == 0) return kChooseKey;
    if (*SDL_GetKeyName(key) == '\0') return kChooseKey;
    if (key == 0x1b || key == 0x4000003b) return kClient;
    if ((mod & 0x4c00) != 0) return kSystem;
    if (key == 0x400000e3) return kSystem;
    if (key == 0x4000003d) goto l330;
    if (key == 0x7f) {
        if ((mod & 0xc0) != 0) goto l330;
        bool f = BindingFlag(index);
        if ((mod & 0x3c0) != 0) return f ? kSingle : nullptr;
        if (!f) return nullptr;
        goto l3bc;
    }
    if (key == 0xd || key == 0x40000058) {
        if (mod == 0 && index == 10) return nullptr;
        return kEnter;
    }
    // 0x14031e3fb
    if ((mod & 0x3c0) != 0) {
        if (BindingFlag(index)) return kSingle;
        goto l41b;
    }
    if (key > 0x60) {
        if (key == 0x40000054) return kChat;
        if (!BindingFlag(index)) goto l41b;
        goto l3bc;
    }
    if (key <= 0x2d) goto l4bc;
    {
        std::uint64_t bit = 1ull << ((key - 0x2e) & 0x3f);
        if ((bit & 0x4000000013002ull) != 0) return kChat;
        if ((bit & 1) == 0) goto l4bc;
        if ((mod & 3) != 0) return kChat;
        if (mod == 0) return nullptr;
        return BindingFlag(index) ? kSingle : nullptr;
    }

l330:
    if ((mod & 0x300) != 0) return kSystem;
    if ((mod & 0x3c0) != 0) return BindingFlag(index) ? kSingle : nullptr;
l4bc:
    if (!BindingFlag(index)) return nullptr;
l3bc:
    return mod != 0 ? kSingle : nullptr;
l41b:
    return static_cast<std::uint32_t>(key - 0x400000e0) <= 7u ? kAddKey : nullptr;
}

}  // namespace gt::chat

GB_HOOK(0x14031dec0, gt::chat::CopyVectorArray15)
GB_HOOK(0x14031e0a0, gt::chat::CompleteStatus)
GB_HOOK(0x14031e290, gt::chat::KeyBindingProblem)
