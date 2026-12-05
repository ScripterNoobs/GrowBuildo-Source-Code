// Batch gt-0559 (index 558): 0x140b95200 .. 0x140b97820.
// Mostly out-of-line destructors of objects holding std::function / std::map
// members, std::function invokers that throw, and a few small helpers.
// Translated 1:1 from text/chunks/140b90d00.asm (cross-checked with Hex-Rays).
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime (bound to the original instances)
void sub_140af1ff0(void* p, std::uint64_t size);                // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                        // __cxa_allocate_exception
void sub_140af2410(void* exc);                                  // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);  // __cxa_throw
[[noreturn]] void sub_140b99cb0();                              // std::__throw_bad_function_call
void sub_140075c40(void* dst, const char* s, const void* alloc);        // string(const char*, alloc)
void* sub_140ad0ee0(void* str, const char* s);                  // string::append(const char*)
void* sub_140ad1580(void* str, std::uint64_t pos, const char* s);  // string::insert(pos, const char*)
void sub_140ad27c0(void* dst, void* src);                       // string(string&&)
void sub_140acf650(void* str);                                  // ~string()
void sub_140158c50(void* dst, const char* p, std::uint64_t n);  // string(const char*, size_t)
void sub_140aa5c90(void* exc, void* what);                      // logic_error(const string&)
void sub_140aa5e20(void* exc);                                  // ~logic_error()
void sub_140ac6080(void* exc, const char* what);                // runtime_error(const char*)
void sub_140ac60b0(void* exc, void* what);                      // runtime_error(const string&)
void sub_140ac61e0(void* exc);                                  // ~runtime_error()
int sub_1409d5840(char* buf, std::uint64_t n, const char* fmt, ...);  // snprintf

// game code
void sub_1402441c0(void* node);
void sub_14009cac0(void* node);
void sub_14009c910(void* node);
void sub_1400057b0(void* p);
void sub_140793a00(void* self, std::uint32_t kind);
void* sub_140793310(void* src, std::uint32_t kind);
std::int32_t sub_14073eba0(void* obj, std::int32_t field);
void sub_1407e21b0(void* self, void* obj);
std::uint64_t sub_140791fe0(void* self, std::int32_t flag);
void sub_1407ab180(void* obj, std::int32_t value);
void sub_1407c30d0(void* tree, void* node);
void sub_1401d02e0(void* obj);
void sub_14080fb40(void* obj);
void sub_1408cac70(void* obj);
}

namespace gt::avatar {

namespace {

// libstdc++ std::function: _Any_data[16], _M_manager (+0x10), _M_invoker (+0x18).
using Manager = bool (*)(void*, const void*, int);

// ~function() of the member at self+off: manager(op 3 = __destroy_functor).
inline void DestroyFunction(void* self, std::uintptr_t off) {
    void* f = reinterpret_cast<char*>(self) + off;
    Manager m = GB_FIELD(Manager, f, 0x10);
    if (m != nullptr) m(f, f, 3);
}

// std::_Rb_tree node: color/parent/left (+0x10)/right (+0x18), value from +0x20.
struct TreeNode {
    std::uint8_t unknown_0[0x10];
    TreeNode* left;
    TreeNode* right;
};
static_assert(offsetof(TreeNode, left) == 0x10);
static_assert(offsetof(TreeNode, right) == 0x18);

// Inlined _Rb_tree::_M_erase: recurse right via the out-of-line helper,
// then free the node (0x30 bytes) and continue with the left child.
inline void EraseTree(TreeNode* n, void (*erase)(void*)) {
    while (n != nullptr) {
        erase(n->right);
        TreeNode* next = n->left;
        sub_140af1ff0(n, 0x30);
        n = next;
    }
}

// libstdc++ __cxx11::string storage (32 bytes).
struct RawString {
    char* ptr;
    std::uint64_t len;
    union {
        std::uint64_t cap;
        char buf[16];
    };
};
static_assert(sizeof(RawString) == 0x20);

inline void FreeString(RawString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->cap + 1);
}

struct StrDtor {
    void* s;
    ~StrDtor() { sub_140acf650(s); }
};

// Frees the allocated exception object when an exception escapes before
// __cxa_throw (cleanup landing pad of the original).
struct ExcGuard {
    void* exc;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(exc);
    }
};

// throw std::logic_error(std::string(prefix) + middle + suffix);
[[noreturn]] void ThrowLogicError3(const char* prefix, const char* middle, const char* suffix) {
    void* exc = sub_140af2120(0x10);
    ExcGuard guard{exc, true};
    {
        char alloc;
        RawString s1;
        sub_140075c40(&s1, prefix, &alloc);
        StrDtor d1{&s1};
        RawString s2;
        sub_140ad27c0(&s2, sub_140ad0ee0(&s1, middle));
        StrDtor d2{&s2};
        RawString s3;
        sub_140ad27c0(&s3, sub_140ad0ee0(&s2, suffix));
        StrDtor d3{&s3};
        sub_140aa5c90(exc, &s3);
    }
    guard.armed = false;
    sub_140af2760(exc, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

}  // namespace

// 0x140b95200: destroys the std::function / std::map members of the owning
// object in reverse member order (inlined destructor).
void Destroy_140b95200(void* self) {
    DestroyFunction(self, 0x50);
    DestroyFunction(self, 0x30);
    DestroyFunction(self, 0x10);
}
GB_HOOK(0x140b95200, gt::avatar::Destroy_140b95200)

// 0x140b95550: destroys the std::function / std::map members of the owning
// object in reverse member order (inlined destructor).
void Destroy_140b95550(void* self) {
    DestroyFunction(self, 0x80);
    DestroyFunction(self, 0x60);
    DestroyFunction(self, 0x40);
    DestroyFunction(self, 0x20);
    DestroyFunction(self, 0x0);
}
GB_HOOK(0x140b95550, gt::avatar::Destroy_140b95550)

// 0x140b955e0: destroys the std::function / std::map members of the owning
// object in reverse member order (inlined destructor).
void Destroy_140b955e0(void* self) {
    DestroyFunction(self, 0xa0);
    DestroyFunction(self, 0x80);
    DestroyFunction(self, 0x60);
    DestroyFunction(self, 0x40);
    DestroyFunction(self, 0x20);
    DestroyFunction(self, 0x0);
}
GB_HOOK(0x140b955e0, gt::avatar::Destroy_140b955e0)

// 0x140b9568a: destroys the std::function / std::map members of the owning
// object in reverse member order (inlined destructor).
void Destroy_140b9568a(void* self) {
    DestroyFunction(self, 0x20);
    DestroyFunction(self, 0x0);
}
GB_HOOK(0x140b9568a, gt::avatar::Destroy_140b9568a)

// 0x140b956c8: destroys the std::function / std::map members of the owning
// object in reverse member order (inlined destructor).
void Destroy_140b956c8(void* self) {
    DestroyFunction(self, 0x100);
    DestroyFunction(self, 0xe0);
    DestroyFunction(self, 0xc0);
    DestroyFunction(self, 0xa0);
    DestroyFunction(self, 0x80);
    DestroyFunction(self, 0x60);
    DestroyFunction(self, 0x40);
    DestroyFunction(self, 0x20);
    DestroyFunction(self, 0x0);
}
GB_HOOK(0x140b956c8, gt::avatar::Destroy_140b956c8)

// 0x140b957cc: destroys the std::function / std::map members of the owning
// object in reverse member order (inlined destructor).
void Destroy_140b957cc(void* self) {
    DestroyFunction(self, 0x120);
    DestroyFunction(self, 0x100);
    DestroyFunction(self, 0xe0);
    DestroyFunction(self, 0xc0);
    DestroyFunction(self, 0xa0);
    DestroyFunction(self, 0x80);
    DestroyFunction(self, 0x60);
    DestroyFunction(self, 0x40);
    DestroyFunction(self, 0x20);
    DestroyFunction(self, 0x0);
}
GB_HOOK(0x140b957cc, gt::avatar::Destroy_140b957cc)

// 0x140b958ee: destroys the std::function / std::map members of the owning
// object in reverse member order (inlined destructor).
void Destroy_140b958ee(void* self) {
    DestroyFunction(self, 0x188);
    DestroyFunction(self, 0x168);
    DestroyFunction(self, 0x148);
    DestroyFunction(self, 0x128);
    DestroyFunction(self, 0x108);
    DestroyFunction(self, 0xe8);
    DestroyFunction(self, 0xc8);
    DestroyFunction(self, 0xa8);
    DestroyFunction(self, 0x88);
    DestroyFunction(self, 0x68);
    DestroyFunction(self, 0x48);
    DestroyFunction(self, 0x28);
    DestroyFunction(self, 0x8);
}
GB_HOOK(0x140b958ee, gt::avatar::Destroy_140b958ee)

// 0x140b95a6c: destroys the std::function / std::map members of the owning
// object in reverse member order (inlined destructor).
void Destroy_140b95a6c(void* self) {
    DestroyFunction(self, 0xe0);
    DestroyFunction(self, 0xc0);
    DestroyFunction(self, 0xa0);
    DestroyFunction(self, 0x80);
    DestroyFunction(self, 0x60);
    DestroyFunction(self, 0x40);
    DestroyFunction(self, 0x20);
    DestroyFunction(self, 0x0);
}
GB_HOOK(0x140b95a6c, gt::avatar::Destroy_140b95a6c)

// 0x140b95b52: destroys the std::function / std::map members of the owning
// object in reverse member order (inlined destructor).
void Destroy_140b95b52(void* self) {
    DestroyFunction(self, 0x40);
    DestroyFunction(self, 0x20);
    DestroyFunction(self, 0x0);
}
GB_HOOK(0x140b95b52, gt::avatar::Destroy_140b95b52)

// 0x140b96150: destroys the std::function / std::map members of the owning
// object in reverse member order (inlined destructor).
void Destroy_140b96150(void* self) {
    DestroyFunction(self, 0x200);
    DestroyFunction(self, 0x1e0);
    DestroyFunction(self, 0x1c0);
    DestroyFunction(self, 0x1a0);
    DestroyFunction(self, 0x180);
    DestroyFunction(self, 0x160);
    DestroyFunction(self, 0x140);
    DestroyFunction(self, 0x120);
    DestroyFunction(self, 0x100);
    DestroyFunction(self, 0xe0);
    DestroyFunction(self, 0xc0);
    DestroyFunction(self, 0xa0);
    DestroyFunction(self, 0x80);
    DestroyFunction(self, 0x60);
    DestroyFunction(self, 0x40);
    DestroyFunction(self, 0x20);
    DestroyFunction(self, 0x0);
}
GB_HOOK(0x140b96150, gt::avatar::Destroy_140b96150)

// 0x140b96700: destroys the std::function / std::map members of the owning
// object in reverse member order (inlined destructor).
void Destroy_140b96700(void* self) {
    DestroyFunction(self, 0x318);
    DestroyFunction(self, 0x2f8);
    EraseTree(GB_FIELD(TreeNode*, self, 0x2d8), sub_1402441c0);
    DestroyFunction(self, 0x2a8);
    DestroyFunction(self, 0x288);
    DestroyFunction(self, 0x268);
    DestroyFunction(self, 0x248);
    DestroyFunction(self, 0x228);
    EraseTree(GB_FIELD(TreeNode*, self, 0x208), sub_14009cac0);
    DestroyFunction(self, 0x1d8);
    EraseTree(GB_FIELD(TreeNode*, self, 0x1b8), sub_14009c910);
    DestroyFunction(self, 0x188);
    DestroyFunction(self, 0x168);
    DestroyFunction(self, 0x148);
    DestroyFunction(self, 0x128);
    DestroyFunction(self, 0x100);
    DestroyFunction(self, 0xe0);
    DestroyFunction(self, 0xc0);
    DestroyFunction(self, 0xa0);
    DestroyFunction(self, 0x80);
    DestroyFunction(self, 0x60);
    DestroyFunction(self, 0x40);
    DestroyFunction(self, 0x20);
    DestroyFunction(self, 0x0);
}
GB_HOOK(0x140b96700, gt::avatar::Destroy_140b96700)

// 0x140b969f0: destroys the std::function / std::map members of the owning
// object in reverse member order (inlined destructor).
void Destroy_140b969f0(void* self) {
    DestroyFunction(self, 0x318);
    DestroyFunction(self, 0x2f8);
    EraseTree(GB_FIELD(TreeNode*, self, 0x2d8), sub_1402441c0);
    DestroyFunction(self, 0x2a8);
    DestroyFunction(self, 0x288);
    DestroyFunction(self, 0x268);
    DestroyFunction(self, 0x248);
    DestroyFunction(self, 0x228);
    EraseTree(GB_FIELD(TreeNode*, self, 0x208), sub_14009cac0);
    DestroyFunction(self, 0x1d8);
    EraseTree(GB_FIELD(TreeNode*, self, 0x1b8), sub_14009c910);
    DestroyFunction(self, 0x188);
    DestroyFunction(self, 0x168);
    DestroyFunction(self, 0x148);
    DestroyFunction(self, 0x128);
    DestroyFunction(self, 0x100);
    DestroyFunction(self, 0xe0);
    DestroyFunction(self, 0xc0);
    DestroyFunction(self, 0xa0);
    DestroyFunction(self, 0x80);
    DestroyFunction(self, 0x60);
    DestroyFunction(self, 0x40);
    DestroyFunction(self, 0x20);
    DestroyFunction(self, 0x0);
}
GB_HOOK(0x140b969f0, gt::avatar::Destroy_140b969f0)

// 0x140b96ce0: destroys the std::function / std::map members of the owning
// object in reverse member order (inlined destructor).
void Destroy_140b96ce0(void* self) {
    DestroyFunction(self, 0x288);
    DestroyFunction(self, 0x268);
    DestroyFunction(self, 0x248);
    DestroyFunction(self, 0x228);
    EraseTree(GB_FIELD(TreeNode*, self, 0x208), sub_14009cac0);
    DestroyFunction(self, 0x1d8);
    EraseTree(GB_FIELD(TreeNode*, self, 0x1b8), sub_14009c910);
    DestroyFunction(self, 0x188);
    DestroyFunction(self, 0x168);
    DestroyFunction(self, 0x148);
    DestroyFunction(self, 0x128);
    DestroyFunction(self, 0x100);
    DestroyFunction(self, 0xe0);
    DestroyFunction(self, 0xc0);
    DestroyFunction(self, 0xa0);
    DestroyFunction(self, 0x80);
    DestroyFunction(self, 0x60);
    DestroyFunction(self, 0x40);
    DestroyFunction(self, 0x20);
    DestroyFunction(self, 0x0);
}
GB_HOOK(0x140b96ce0, gt::avatar::Destroy_140b96ce0)

// 0x140b96f4a: destroys the std::function / std::map members of the owning
// object in reverse member order (inlined destructor).
void Destroy_140b96f4a(void* self) {
    DestroyFunction(self, 0x2f8);
    EraseTree(GB_FIELD(TreeNode*, self, 0x2d8), sub_1402441c0);
    DestroyFunction(self, 0x2a8);
    DestroyFunction(self, 0x288);
    DestroyFunction(self, 0x268);
    DestroyFunction(self, 0x248);
    DestroyFunction(self, 0x228);
    EraseTree(GB_FIELD(TreeNode*, self, 0x208), sub_14009cac0);
    DestroyFunction(self, 0x1d8);
    EraseTree(GB_FIELD(TreeNode*, self, 0x1b8), sub_14009c910);
    DestroyFunction(self, 0x188);
    DestroyFunction(self, 0x168);
    DestroyFunction(self, 0x148);
    DestroyFunction(self, 0x128);
    DestroyFunction(self, 0x100);
    DestroyFunction(self, 0xe0);
    DestroyFunction(self, 0xc0);
    DestroyFunction(self, 0xa0);
    DestroyFunction(self, 0x80);
    DestroyFunction(self, 0x60);
    DestroyFunction(self, 0x40);
    DestroyFunction(self, 0x20);
    DestroyFunction(self, 0x0);
}
GB_HOOK(0x140b96f4a, gt::avatar::Destroy_140b96f4a)

// 0x140b9721c: destroys the std::function / std::map members of the owning
// object in reverse member order (inlined destructor).
void Destroy_140b9721c(void* self) {
    DestroyFunction(self, 0x2f8);
    EraseTree(GB_FIELD(TreeNode*, self, 0x2d8), sub_1402441c0);
    DestroyFunction(self, 0x2a8);
    DestroyFunction(self, 0x288);
    DestroyFunction(self, 0x268);
    DestroyFunction(self, 0x248);
    DestroyFunction(self, 0x228);
    EraseTree(GB_FIELD(TreeNode*, self, 0x208), sub_14009cac0);
    DestroyFunction(self, 0x1d8);
    EraseTree(GB_FIELD(TreeNode*, self, 0x1b8), sub_14009c910);
    DestroyFunction(self, 0x188);
    DestroyFunction(self, 0x168);
    DestroyFunction(self, 0x148);
    DestroyFunction(self, 0x128);
    DestroyFunction(self, 0x100);
    DestroyFunction(self, 0xe0);
    DestroyFunction(self, 0xc0);
    DestroyFunction(self, 0xa0);
    DestroyFunction(self, 0x80);
    DestroyFunction(self, 0x60);
    DestroyFunction(self, 0x40);
    DestroyFunction(self, 0x20);
    DestroyFunction(self, 0x0);
}
GB_HOOK(0x140b9721c, gt::avatar::Destroy_140b9721c)

// 0x140b95260: resets the object for a new kind `kind` (u16) taken from `src`.
std::uint64_t ResetForKind_140b95260(void* self, std::uint16_t kind, void* src) {
    ++GB_G(std::int32_t, 0x140df0f10);
    char* base = static_cast<char*>(self);
    std::uint64_t begin_a8 = GB_FIELD(std::uint64_t, base, 0xa8);
    GB_FIELD(std::uint8_t, base, 0xc0) = 0;
    if (begin_a8 != GB_FIELD(std::uint64_t, base, 0xb0)) GB_FIELD(std::uint64_t, base, 0xb0) = begin_a8;
    char* str80 = GB_FIELD(char*, base, 0x80);
    GB_FIELD(std::uint8_t, base, 0x1c) = 0;
    GB_FIELD(std::uint8_t, base, 0xa0) = 0;
    *str80 = 0;
    GB_FIELD(std::int32_t, base, 0x20) = 0;
    GB_FIELD(std::int32_t, base, 0x58) = 0;
    void* p30 = GB_FIELD(void*, base, 0x30);
    GB_FIELD(std::uint64_t, base, 0x88) = 0;
    GB_FIELD(std::uint64_t, base, 0x28) = 0;
    GB_FIELD(std::uint64_t, base, 0x30) = 0;
    if (p30 != nullptr) sub_1400057b0(p30);
    void* p40 = GB_FIELD(void*, base, 0x40);
    GB_FIELD(std::uint64_t, base, 0x38) = 0;
    GB_FIELD(std::uint64_t, base, 0x40) = 0;
    if (p40 != nullptr) sub_1400057b0(p40);
    void* p50 = GB_FIELD(void*, base, 0x50);
    GB_FIELD(std::uint64_t, base, 0x48) = 0;
    GB_FIELD(std::uint64_t, base, 0x50) = 0;
    if (p50 != nullptr) sub_1400057b0(p50);
    *GB_FIELD(char*, base, 0x60) = 0;
    GB_FIELD(std::uint64_t, base, 0x68) = 0;
    sub_140793a00(self, kind);
    GB_FIELD(std::uint16_t, base, 0xc4) = 0;
    void* obj = sub_140793310(src, kind);
    bool set_e000;
    if (obj == nullptr) {
        set_e000 = (kind == 6);
    } else {
        std::int32_t v = sub_14073eba0(obj, 0x1c);
        float f = 0.0f;
        if ((v & ~8) == 0x21) f = GB_G(float, 0x140caf6d0);
        GB_FIELD(float, base, 0xd0) = f;
        sub_1407e21b0(self, obj);
        set_e000 = (kind == 6) || static_cast<std::uint8_t>(sub_14073eba0(obj, 4)) == 3;
    }
    if (set_e000) sub_140791fe0(self, 0xe000);
    if (kind == 0) sub_140791fe0(self, 0x2c4);
    return sub_140791fe0(self, 1);
}
GB_HOOK(0x140b95260, gt::avatar::ResetForKind_140b95260)

// 0x140b953c0: clears the 4-byte flag block at +0xa4 of the shared state
// (+0x160, or self when null) after notifying the object at +0x168.
void ClearSharedFlags_140b953c0(void* self) {
    char* base = static_cast<char*>(self);
    void* obj = GB_FIELD(void*, base, 0x168);
    if (obj == nullptr) return;
    char* state = GB_FIELD(char*, base, 0x160);
    if (state == nullptr) state = base;
    std::int32_t v = GB_FIELD(std::int32_t, state, 0xa4);
    if (v == 0) return;
    sub_1407ab180(obj, v);
    for (std::uint64_t i = 0xa4; i != 0xa8; ++i) {
        char* s = GB_FIELD(char*, base, 0x160);
        if (s == nullptr) s = base;
        s[i] = 0;
    }
}
GB_HOOK(0x140b953c0, gt::avatar::ClearSharedFlags_140b953c0)

// 0x140b95420: clears the std::map rooted at +0x180 (values are owned
// polymorphic pointers; the known type with deleting dtor 0x1401d02e0 is
// destroyed inline) and resets +0x148 / +0x170.
void* ClearMap_140b95420(void* self) {
    char* base = static_cast<char*>(self);
    TreeNode* n = GB_FIELD(TreeNode*, base, 0x188);
    GB_FIELD(std::uint64_t, base, 0x148) = 0;
    GB_FIELD(std::uint64_t, base, 0x170) = 0;
    while (n != nullptr) {
        TreeNode* node = n;
        sub_1407c30d0(base + 0x178, n->right);
        char* val = GB_FIELD(char*, node, 0x28);
        n = n->left;
        if (val != nullptr) {
            using DelFn = void (*)(void*);
            DelFn del = GB_VCALL(void(void*), val, 0x8);
            if (del == &sub_1401d02e0) {
                void* vec = GB_FIELD(void*, val, 0x70);
                if (vec != nullptr)
                    sub_140af1ff0(vec, GB_FIELD(std::uint64_t, val, 0x80) - reinterpret_cast<std::uint64_t>(vec));
                FreeString(reinterpret_cast<RawString*>(val + 0x50));
                FreeString(reinterpret_cast<RawString*>(val + 0x30));
                FreeString(reinterpret_cast<RawString*>(val + 0x10));
                sub_140af1ff0(val, 0xd0);
            } else {
                del(val);
            }
        }
        sub_140af1ff0(node, 0x30);
    }
    GB_FIELD(std::uint64_t, base, 0x188) = 0;
    GB_FIELD(void*, base, 0x190) = base + 0x180;
    GB_FIELD(void*, base, 0x198) = base + 0x180;
    GB_FIELD(std::uint64_t, base, 0x1a0) = 0;
    return base + 0x180;
}
GB_HOOK(0x140b95420, gt::avatar::ClearMap_140b95420)

// 0x140b95bb0: emits `count` entries through the std::function members at
// +0xa8 and +0x68 (both called with int&&), then a terminating 0.
void EmitEntries_140b95bb0(void* self, std::int32_t count) {
    char* base = static_cast<char*>(self);
    using Invoker = void (*)(void*, std::int32_t*);
    std::int32_t n = count;
    while (n != 0) {
        --n;
        std::int32_t v = (-n) & 0x260;
        std::int32_t second = v + 0xc;
        std::int32_t first = v + 0x24;
        if (GB_FIELD(void*, base, 0xb8) == nullptr) sub_140b99cb0();
        GB_FIELD(Invoker, base, 0xc0)(base + 0xa8, &first);
        if (GB_FIELD(void*, base, 0x78) == nullptr) sub_140b99cb0();
        GB_FIELD(Invoker, base, 0x80)(base + 0x68, &second);
    }
    std::int32_t zero = 0;
    if (GB_FIELD(void*, base, 0x78) == nullptr) sub_140b99cb0();
    GB_FIELD(Invoker, base, 0x80)(base + 0x68, &zero);
}
GB_HOOK(0x140b95bb0, gt::avatar::EmitEntries_140b95bb0)

// 0x140b95c44 / 0x140b95d30 / 0x140b95e1c: std::function invokers stored by
// 0x140807e40 that always throw std::logic_error("pet battle player <name>
// is not reachable (...)"); the functor holds the name pointer.
[[noreturn]] void PetBattleUnreachable_140b95c44(const char* const* functor) {
    ThrowLogicError3(GB_GP(const char, 0x140cba98d), *functor, GB_GP(const char, 0x140cba9a0));
}
GB_HOOK(0x140b95c44, gt::avatar::PetBattleUnreachable_140b95c44)
[[noreturn]] void PetBattleUnreachable_140b95d30(const char* const* functor) {
    ThrowLogicError3(GB_GP(const char, 0x140cba98d), *functor, GB_GP(const char, 0x140cba9a0));
}
GB_HOOK(0x140b95d30, gt::avatar::PetBattleUnreachable_140b95d30)
[[noreturn]] void PetBattleUnreachable_140b95e1c(const char* const* functor) {
    ThrowLogicError3(GB_GP(const char, 0x140cba98d), *functor, GB_GP(const char, 0x140cba9a0));
}
GB_HOOK(0x140b95e1c, gt::avatar::PetBattleUnreachable_140b95e1c)

// 0x140b95f10: throw std::logic_error(std::string(a) + <sep> + b).
[[noreturn]] void ThrowLogicError_140b95f10(const char* a, const char* b) {
    ThrowLogicError3(a, GB_GP(const char, 0x140cbc17e), b);
}
GB_HOOK(0x140b95f10, gt::avatar::ThrowLogicError_140b95f10)

// 0x140b95ff9: constructs *result as std::string formatted "0x%x".
RawString* HexString_140b95ff9(RawString* result, std::int32_t value) {
    char buf[24];
    char* dst = result->buf;
    sub_1409d5840(buf, 16, GB_GP(const char, 0x140cbc59a), value);
    result->ptr = dst;
    std::uint64_t len = std::strlen(buf);
    if (len == 1) {
        result->buf[0] = buf[0];
    } else if (len != 0) {
        std::memcpy(dst, buf, static_cast<std::uint32_t>(len));
    }
    result->buf[len] = 0;
    result->len = len;
    return result;
}
GB_HOOK(0x140b95ff9, gt::avatar::HexString_140b95ff9)

namespace {
// Element owned by the pointer vectors below: {object*, arg (+8), flag u8 (+0x10)}, 0x18 bytes.
struct SlotRef {
    void* obj;
    void* arg;
    std::uint8_t flag;
};
static_assert(offsetof(SlotRef, flag) == 0x10);

inline void ReleaseSlotRef(SlotRef* r) {
    GB_VCALL(void(void*, void*, std::uint32_t), r->obj, 0x38)(r->obj, r->arg, r->flag);
}

// unique_ptr-like holder: *holder = obj {vtbl, owner (+8), id u32 (+0x10)};
// deletes obj (vtable slot 1) and notifies owner (slot 3) with id.
inline void ReleaseOwned(void** holder) {
    void* obj = *holder;
    if (obj == nullptr) return;
    void* owner = GB_FIELD(void*, obj, 0x8);
    std::uint32_t id = GB_FIELD(std::uint32_t, obj, 0x10);
    GB_VCALL(void(void*), obj, 0x8)(obj);
    GB_VCALL(void(void*, std::uint32_t), owner, 0x18)(owner, id);
}
}  // namespace

// 0x140b96060: ~vector<SlotRef*>.
void DestroySlotVector_140b96060(void** vec) {
    SlotRef** end = static_cast<SlotRef**>(vec[1]);
    for (SlotRef** it = static_cast<SlotRef**>(vec[0]); end != it; ++it) {
        SlotRef* r = *it;
        if (r != nullptr) {
            ReleaseSlotRef(r);
            sub_140af1ff0(r, 0x18);
        }
    }
    void* begin = vec[0];
    if (begin != nullptr)
        sub_140af1ff0(begin, reinterpret_cast<std::uint64_t>(vec[2]) - reinterpret_cast<std::uint64_t>(begin));
}
GB_HOOK(0x140b96060, gt::avatar::DestroySlotVector_140b96060)

void ReleaseOwned_140b960cc(void** holder) { ReleaseOwned(holder); }
GB_HOOK(0x140b960cc, gt::avatar::ReleaseOwned_140b960cc)

// 0x140b96100: destroys {std::string (+0), std::function (+0x20)}.
void DestroyNamedFunction_140b96100(void* self) {
    DestroyFunction(self, 0x20);
    FreeString(static_cast<RawString*>(self));
}
GB_HOOK(0x140b96100, gt::avatar::DestroyNamedFunction_140b96100)

// 0x140b96350: ReleaseOwned with the known type (deleting dtor 0x14080fb40)
// destroyed inline: pops and releases its SlotRef* stack (+0x18..+0x28).
void ReleaseOwned_140b96350(void** holder) {
    char* obj = static_cast<char*>(*holder);
    if (obj == nullptr) return;
    void* owner = GB_FIELD(void*, obj, 0x8);
    std::uint32_t id = GB_FIELD(std::uint32_t, obj, 0x10);
    using DelFn = void (*)(void*);
    DelFn del = GB_VCALL(void(void*), obj, 0x8);
    if (del == &sub_14080fb40) {
        GB_FIELD(char*, obj, 0) = GB_G(char*, 0x140d08250) + 0x10;
        char* cur;
        for (;;) {
            cur = GB_FIELD(char*, obj, 0x20);
            if (cur == GB_FIELD(char*, obj, 0x18)) break;
            SlotRef* r = GB_FIELD(SlotRef*, cur, -8);
            GB_FIELD(char*, obj, 0x20) = cur - 8;
            if (r != nullptr) {
                ReleaseSlotRef(r);
                sub_140af1ff0(r, 0x18);
            }
        }
        if (cur != nullptr)
            sub_140af1ff0(cur, GB_FIELD(std::uint64_t, obj, 0x28) - reinterpret_cast<std::uint64_t>(cur));
        sub_140af1ff0(obj, 0x30);
    } else {
        del(obj);
    }
    GB_VCALL(void(void*, std::uint32_t), owner, 0x18)(owner, id);
}
GB_HOOK(0x140b96350, gt::avatar::ReleaseOwned_140b96350)

// 0x140b96410 / 0x140b96610: throw std::logic_error("<Background> " + name +
// ": the original loop does not terminate for this input").
[[noreturn]] void NightSnowNoTerminate_140b96410(const char* name) {
    ThrowLogicError3(GB_GP(const char, 0x140cc969e), name, GB_GP(const char, 0x140cc96b8));
}
GB_HOOK(0x140b96410, gt::avatar::NightSnowNoTerminate_140b96410)

// 0x140b964fa: ReleaseOwned with the known type (deleting dtor 0x1408cac70)
// destroyed inline.
void ReleaseOwned_140b964fa(void** holder) {
    char* obj = static_cast<char*>(*holder);
    if (obj == nullptr) return;
    void* owner = GB_FIELD(void*, obj, 0x8);
    std::uint32_t id = GB_FIELD(std::uint32_t, obj, 0x10);
    using DelFn = void (*)(void*);
    DelFn del = GB_VCALL(void(void*), obj, 0x8);
    if (del == &sub_1408cac70) {
        char* vtbl = GB_G(char*, 0x140d08110);
        void* vec = GB_FIELD(void*, obj, 0x40);
        GB_FIELD(char*, obj, 0) = vtbl + 0x10;
        if (vec != nullptr)
            sub_140af1ff0(vec, GB_FIELD(std::uint64_t, obj, 0x50) - reinterpret_cast<std::uint64_t>(vec));
        ReleaseSlotRef(reinterpret_cast<SlotRef*>(obj + 0x20));
        sub_140af1ff0(obj, 0x60);
    } else {
        del(obj);
    }
    GB_VCALL(void(void*, std::uint32_t), owner, 0x18)(owner, id);
}
GB_HOOK(0x140b964fa, gt::avatar::ReleaseOwned_140b964fa)

void ReleaseOwned_140b96582(void** holder) { ReleaseOwned(holder); }
GB_HOOK(0x140b96582, gt::avatar::ReleaseOwned_140b96582)
void ReleaseOwned_140b965b0(void** holder) { ReleaseOwned(holder); }
GB_HOOK(0x140b965b0, gt::avatar::ReleaseOwned_140b965b0)
void ReleaseOwned_140b965de(void** holder) { ReleaseOwned(holder); }
GB_HOOK(0x140b965de, gt::avatar::ReleaseOwned_140b965de)

[[noreturn]] void SnowNoTerminate_140b96610(const char* name) {
    ThrowLogicError3(GB_GP(const char, 0x140cca4a2), name, GB_GP(const char, 0x140cca4b8));
}
GB_HOOK(0x140b96610, gt::avatar::SnowNoTerminate_140b96610)

// 0x140b974f0: throw std::runtime_error("Server asset delivery is not configured. ...").
[[noreturn]] void ThrowAssetDeliveryDisabled_140b974f0() {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard guard{exc, true};
        sub_140ac6080(exc, GB_GP(const char, 0x140ccdd10));
        guard.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}
GB_HOOK(0x140b974f0, gt::avatar::ThrowAssetDeliveryDisabled_140b974f0)

// 0x140b97540: ~vector<T> with T = {std::string, 8 more bytes} (stride 0x28).
void DestroyStringRecordVector_140b97540(char** vec) {
    char* end = vec[1];
    for (char* it = vec[0]; end != it; it += 0x28) FreeString(reinterpret_cast<RawString*>(it));
    char* begin = vec[0];
    if (begin != nullptr)
        sub_140af1ff0(begin, reinterpret_cast<std::uint64_t>(vec[2]) - reinterpret_cast<std::uint64_t>(begin));
}
GB_HOOK(0x140b97540, gt::avatar::DestroyStringRecordVector_140b97540)

// 0x140b9759b: sets (*value != 0) or clears the bit range [first:first_bit,
// last:last_bit) of a 32-bit-word bitset (std::fill on vector<bool>).
void FillBits_140b9759b(std::uint32_t* first, std::int32_t first_bit, std::uint32_t* last,
                        std::int32_t last_bit, const std::uint8_t* value) {
    std::uint32_t* p = first;
    if (first == last) {
        if (first_bit == last_bit) return;
        std::uint32_t mask = (0xffffffffu >> ((-last_bit) & 31)) & (0xffffffffu << (first_bit & 31));
        std::uint32_t w = *p;
        std::uint32_t r = w & ~mask;
        if (*value != 0) r = w | mask;
        *p = r;
        return;
    }
    std::uint8_t v = *value;
    if (first_bit != 0) {
        std::uint32_t mask = 0xffffffffu << (first_bit & 31);
        std::uint32_t w = *p;
        std::uint32_t r = w & ~mask;
        if (v != 0) r = w | mask;
        *p++ = r;
    }
    std::memset(p, static_cast<std::uint8_t>(-v),
                static_cast<std::size_t>(reinterpret_cast<char*>(last) - reinterpret_cast<char*>(p)));
    if (last_bit != 0) {
        std::uint32_t mask = 0xffffffffu >> ((-last_bit) & 31);
        std::uint32_t w = *last;
        std::uint32_t r = w & ~mask;
        if (*value != 0) r = w | mask;
        *last = r;
    }
}
GB_HOOK(0x140b9759b, gt::avatar::FillBits_140b9759b)

// 0x140b97700: destroys the string at +0x70 and, when engaged (+0x68), the
// optional string at +0x48.
void DestroyOptionalStrings_140b97700(void* self) {
    char* base = static_cast<char*>(self);
    FreeString(reinterpret_cast<RawString*>(base + 0x70));
    if (GB_FIELD(std::uint8_t, base, 0x68) != 0) FreeString(reinterpret_cast<RawString*>(base + 0x48));
}
GB_HOOK(0x140b97700, gt::avatar::DestroyOptionalStrings_140b97700)

// 0x140b97760: throw std::runtime_error("Lua release: " + std::string(sv)),
// sv = {size (+0), data (+8)}.
[[noreturn]] void ThrowLuaRelease_140b97760(const std::uint64_t* sv) {
    const char* data = reinterpret_cast<const char*>(sv[1]);
    std::uint64_t n = sv[0];
    void* exc = sub_140af2120(0x10);
    ExcGuard guard{exc, true};
    {
        RawString s1;
        sub_140158c50(&s1, data, n);
        StrDtor d1{&s1};
        RawString s2;
        sub_140ad27c0(&s2, sub_140ad1580(&s1, 0, GB_GP(const char, 0x140cd6f36)));
        StrDtor d2{&s2};
        sub_140ac60b0(exc, &s2);
    }
    guard.armed = false;
    sub_140af2760(exc, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}
GB_HOOK(0x140b97760, gt::avatar::ThrowLuaRelease_140b97760)

// 0x140b97820: ThrowLuaRelease("invalid or increased format limits").
[[noreturn]] void ThrowLuaFormatLimits_140b97820() {
    std::uint64_t sv[2];
    sv[1] = reinterpret_cast<std::uint64_t>(GB_GP(const char, 0x140cd76e8));
    sv[0] = 0x22;
    ThrowLuaRelease_140b97760(sv);
}
GB_HOOK(0x140b97820, gt::avatar::ThrowLuaFormatLimits_140b97820)

}  // namespace gt::avatar
