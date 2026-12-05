// Batch gt-0127 (index 126, 0x140220540 .. 0x140229f00), "world / tiles /
// rendering" plus native self-test helpers.
//
// Converted here (checked against out/cache/text.dis):
//  * 0x140220540  GL state reset (glDisable(GL_DEPTH_TEST=0xb71), glDepthFunc(
//                 GL_LEQUAL), glDepthMask(0)) + inlined SetActiveShader of the
//                 shader at +0x18f0 (global shader slot via refptr 0x140d04970,
//                 field +0x1368).
//  * 0x1402205b0  forwards to 0x14020ef60 with an empty std::function and a
//                 std::function built from a 16-byte closure (manager
//                 0x14024c9d0, invoker 0x14024fba0).
//  * 0x1402206b0  std::map<int, T*>::at on the map at +0x1b18, then compares
//                 an id pair through a copied std::shared_ptr (+0x12b8/+0x12c0).
//  * 0x140224290  (re)creates the 0x4f0-byte native clothing resource object
//                 at +0x1900 and runs the clothing self-test chain
//                 ("Native clothing resources: ... PASS").
//  * 0x140227140 / 0x140227280  destructors (vtable via refptr 0x140d07e40,
//                 std::deque<T*> at +0x28, std::vector at +0x10).
//  * 0x1402271e0 / 0x140227320  deleting destructors of the same layout
//                 (object 0x78 bytes).
//  * 0x1402273c0  builds a std::function capturing `self` (manager 0x14024ca80,
//                 invoker 0x14024f890) and runs 0x1401fb680 with it.
//  * 0x140227e30  stores float(32*n + 6) at +0x28 and forwards to 0x14020ef60
//                 with two empty std::function objects.
//
// Not converted in this pass (see work/manifest/batch_126.json): the large
// renderer / self-test functions 0x140220850, 0x140221bd0, 0x140222810,
// 0x1402243e0, 0x140227450, 0x140227f30, 0x140228620, 0x1402295c0,
// 0x140229f00.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

// ---------------------------------------------------------------------------
// Original functions / runtime entries used here.
extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);   // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);            // operator new(size_t)
[[noreturn]] void sub_140b99a80(const char* what);  // std::__throw_out_of_range
std::uint64_t sub_1405c0d60(const char* fmt, ...);  // failure log
void sub_140305160(const char* fmt, ...);           // info log

void sub_1405e3160();
std::int32_t sub_14073e870(const void* p);
void sub_140077ce0(void* ctrl);                     // _Sp_counted_base::_M_release_last_use_cold

void sub_14020ef60(void* a1, void* a2, void* a3, void* a4, void* a5, void* fn_a,
                   std::int32_t flag, void* fn_b);
bool sub_14024c9d0(void* dest, const void* src, int op);
void sub_14024fba0(void* any_data);
bool sub_14024ca80(void* dest, const void* src, int op);
void sub_14024f890(void* any_data);
void sub_1401fb680(void* self, void* a2, void* fn);

void sub_14038a790(void* obj);
void sub_14024b2a0(void* obj);
void sub_140365cc0(void* obj, void* a2, void* a3);
bool sub_140361480(void* obj);
bool sub_1403905e0();
bool sub_140390d90();
bool sub_140392390();
bool sub_1403956c0();
}

extern "C" {
__declspec(dllimport) void __stdcall glDisable(unsigned int cap);
__declspec(dllimport) void __stdcall glDepthFunc(unsigned int func);
__declspec(dllimport) void __stdcall glDepthMask(unsigned char flag);
}

namespace gt::world {

namespace {

using gt::enet::RawStdFunction;

template <typename T>
inline T& F(void* base, std::uint64_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
}

// Destroys a std::function (manager op 3 == __destroy_functor) at scope exit,
// also on the unwind path, exactly like the original landing pads.
struct FunctionGuard {
    RawStdFunction* f;
    ~FunctionGuard() {
        if (f->manager != nullptr) f->manager(f, f, 3);
    }
};

// std::_Rb_tree node of a std::map<int32_t, T*> (key +0x20, mapped +0x28).
struct IntMapNode {
    std::int32_t color;         // +0x00
    std::uint8_t unknown_04[4];
    IntMapNode* parent;         // +0x08
    IntMapNode* left;           // +0x10
    IntMapNode* right;          // +0x18
    std::int32_t key;           // +0x20
    std::uint8_t unknown_24[4];
    void* value;                // +0x28
};
static_assert(offsetof(IntMapNode, left) == 0x10);
static_assert(offsetof(IntMapNode, right) == 0x18);
static_assert(offsetof(IntMapNode, key) == 0x20);
static_assert(offsetof(IntMapNode, value) == 0x28);

// std::_Sp_counted_base<_S_atomic>: vtable, use_count, weak_count.
struct SpCounted {
    void** vtable;              // +0x00 (slot 2 = _M_dispose, slot 3 = _M_destroy)
    std::int32_t use_count;     // +0x08
    std::int32_t weak_count;    // +0x0c
};
static_assert(offsetof(SpCounted, use_count) == 0x8);

// Object with a std::vector (+0x10) and a std::deque<T*> (+0x28, 512-byte nodes).
struct DequeOwner {
    void* vtable;               // +0x00
    std::uint8_t unknown_08[8];
    char* vec_begin;            // +0x10
    char* vec_end;              // +0x18
    char* vec_cap;              // +0x20
    void** map;                 // +0x28 deque _M_map
    std::uint64_t map_size;     // +0x30
    std::uint8_t unknown_38[0x18];
    void** start_node;          // +0x50 _M_start._M_node
    std::uint8_t unknown_58[0x18];
    void** finish_node;         // +0x70 _M_finish._M_node
};
static_assert(offsetof(DequeOwner, vec_begin) == 0x10);
static_assert(offsetof(DequeOwner, vec_cap) == 0x20);
static_assert(offsetof(DequeOwner, map) == 0x28);
static_assert(offsetof(DequeOwner, map_size) == 0x30);
static_assert(offsetof(DequeOwner, start_node) == 0x50);
static_assert(offsetof(DequeOwner, finish_node) == 0x70);

inline void DequeOwnerDestroyBody(DequeOwner* self) {
    self->vtable = GB_G(char*, 0x140d07e40) + 0x10;
    if (self->map != nullptr) {
        void** end = self->finish_node + 1;
        for (void** n = self->start_node; n < end; ++n) sub_140af1ff0(*n, 0x200);
        sub_140af1ff0(self->map, self->map_size * 8);
    }
}

}  // namespace

// 0x140220540
void* ResetDepthStateAndShader(void* self) {
    sub_1405e3160();
    glDisable(0xb71);
    glDepthFunc(0x203);
    glDepthMask(0);
    std::int32_t* shader = F<std::int32_t*>(self, 0x18f0);
    if (shader != nullptr && *shader == 0)
        return reinterpret_cast<void*>(
            sub_1405c0d60(GB_GP(const char, 0x140bf4388)));  // "SetActiveShader: shader isn't loaded, ignoring"
    F<void*>(GB_G(char*, 0x140d04970), 0x1368) = shader;
    return shader;
}

// 0x1402205b0
void ForwardWithClosure2205b0(void* a1, void* a2, void* a3, void* a4, void* a5,
                              const std::uint64_t* closure) {
    RawStdFunction fn_b;
    fn_b.storage[0] = closure[0];
    fn_b.storage[1] = closure[1];
    fn_b.manager = &sub_14024c9d0;
    fn_b.invoker = reinterpret_cast<void*>(&sub_14024fba0);
    FunctionGuard guard_b{&fn_b};
    RawStdFunction fn_a;
    fn_a.manager = nullptr;
    fn_a.invoker = nullptr;
    fn_a.storage[0] = 0;
    fn_a.storage[1] = 0;
    FunctionGuard guard_a{&fn_a};
    sub_14020ef60(a1, a2, a3, a4, a5, &fn_a, 0, &fn_b);
}

// 0x1402206b0
bool MatchMappedIdPair(void* self, std::int32_t key) {
    IntMapNode* header = reinterpret_cast<IntMapNode*>(static_cast<char*>(self) + 0x1b18);
    IntMapNode* n = header->parent;  // root at +0x1b20
    if (n != nullptr) {
        IntMapNode* best = header;
        do {
            IntMapNode* l = n->left;
            IntMapNode* r = n->right;
            if (n->key >= key) {
                best = n;
                n = l;
            } else {
                n = r;
            }
        } while (n != nullptr);
        if (best != header && best->key <= key) {
            void* obj = best->value;
            SpCounted* ctrl = F<SpCounted*>(obj, 0x12c0);
            const char* p = F<const char*>(obj, 0x12b8);
            if (ctrl == nullptr) {
                const char* rec = F<const char*>(obj, 0x14e8);
                if (*reinterpret_cast<const std::int32_t*>(p + 4) !=
                    *reinterpret_cast<const std::int32_t*>(rec + 0x28))
                    return false;
                std::int32_t want = *reinterpret_cast<const std::int32_t*>(rec + 0x2c);
                return sub_14073e870(p + 8) == want;
            }
            if (__atomic_fetch_add(&ctrl->use_count, 1, __ATOMIC_ACQ_REL) == 0x7fffffff)
                __builtin_trap();
            const char* rec = F<const char*>(obj, 0x14e8);
            bool result = false;
            if (*reinterpret_cast<const std::int32_t*>(rec + 0x28) ==
                *reinterpret_cast<const std::int32_t*>(p + 4)) {
                std::int32_t want = *reinterpret_cast<const std::int32_t*>(rec + 0x2c);
                result = want == sub_14073e870(p + 8);
            }
            std::uint64_t* both = reinterpret_cast<std::uint64_t*>(&ctrl->use_count);
            if (__atomic_load_n(both, __ATOMIC_RELAXED) == 0x100000001ull) {
                __atomic_store_n(both, 0, __ATOMIC_RELAXED);
                reinterpret_cast<void (*)(void*)>(ctrl->vtable[2])(ctrl);
                reinterpret_cast<void (*)(void*)>(ctrl->vtable[3])(ctrl);
                return result;
            }
            if (__atomic_sub_fetch(&ctrl->use_count, 1, __ATOMIC_ACQ_REL) == 0)
                sub_140077ce0(ctrl);
            return result;
        }
    }
    sub_140b99a80(GB_GP(const char, 0x140bf3de0));  // "map::at"
}

// 0x140224290
std::uint32_t RunNativeClothingResourceCheck(void* self, void* source) {
    char* obj = F<char*>(self, 0x1900);
    if (obj != nullptr && F<void*>(obj, 0x120) == source &&
        F<void*>(source, 8) == F<void*>(obj, 0x128)) {
        std::uint8_t cached = F<std::uint8_t>(self, 0x1998);
        if (cached != 0) return cached;
    } else {
        void* old_extra = F<void*>(self, 0x1940);
        F<void*>(self, 0x1940) = nullptr;
        if (old_extra != nullptr) {
            sub_14038a790(old_extra);
            sub_140af1ff0(old_extra, 0xe28);
        }
        obj = static_cast<char*>(sub_140af2030(0x4f0));
        try {
            sub_140365cc0(obj, source, static_cast<char*>(self) + 0x1a18);
        } catch (...) {
            sub_140af1ff0(obj, 0x4f0);
            throw;
        }
        char* old = F<char*>(self, 0x1900);
        F<char*>(self, 0x1900) = obj;
        if (old != nullptr) {
            sub_14024b2a0(old);
            sub_140af1ff0(old, 0x4f0);
            obj = F<char*>(self, 0x1900);
        }
        F<std::uint8_t>(self, 0x1998) = 0;
    }
    if (sub_140361480(obj) && sub_1403905e0() && sub_140390d90() && sub_140392390()) {
        bool last = sub_1403956c0();
        if (last) {
            F<std::uint8_t>(self, 0x1998) = 1;
            sub_140305160(GB_GP(const char, 0x140bf4780));
            return static_cast<std::uint8_t>(last);
        }
    }
    F<std::uint8_t>(self, 0x1998) = 0;
    return 0;
}

// 0x140227140
void DequeOwnerDtor227140(DequeOwner* self) {
    DequeOwnerDestroyBody(self);
    if (self->vec_begin != nullptr)
        sub_140af1ff0(self->vec_begin, static_cast<std::uint64_t>(self->vec_cap - self->vec_begin));
}

// 0x1402271e0
void DequeOwnerDeletingDtor2271e0(DequeOwner* self) {
    DequeOwnerDestroyBody(self);
    if (self->vec_begin != nullptr)
        sub_140af1ff0(self->vec_begin, static_cast<std::uint64_t>(self->vec_cap - self->vec_begin));
    sub_140af1ff0(self, 0x78);
}

// 0x140227280 (identical body to 0x140227140)
void DequeOwnerDtor227280(DequeOwner* self) {
    DequeOwnerDestroyBody(self);
    if (self->vec_begin != nullptr)
        sub_140af1ff0(self->vec_begin, static_cast<std::uint64_t>(self->vec_cap - self->vec_begin));
}

// 0x140227320 (identical body to 0x1402271e0)
void DequeOwnerDeletingDtor227320(DequeOwner* self) {
    DequeOwnerDestroyBody(self);
    if (self->vec_begin != nullptr)
        sub_140af1ff0(self->vec_begin, static_cast<std::uint64_t>(self->vec_cap - self->vec_begin));
    sub_140af1ff0(self, 0x78);
}

// 0x1402273c0
void RunWithSelfCallback2273c0(void* self, void* a2) {
    RawStdFunction fn;
    fn.storage[0] = reinterpret_cast<std::uint64_t>(self);
    fn.storage[1] = 0;
    fn.manager = &sub_14024ca80;
    fn.invoker = reinterpret_cast<void*>(&sub_14024f890);
    FunctionGuard guard{&fn};
    sub_1401fb680(self, a2, &fn);
}

// 0x140227e30
void ForwardWithRowOffset227e30(void* self, void* a2, void* a3, void* a4, void* a5,
                                std::int32_t row) {
    F<float>(self, 0x28) = static_cast<float>(row * 32 + 6);
    RawStdFunction fn_b;
    fn_b.manager = nullptr;
    fn_b.invoker = nullptr;
    FunctionGuard guard_b{&fn_b};
    RawStdFunction fn_a;
    fn_a.manager = nullptr;
    fn_a.invoker = nullptr;
    fn_b.storage[0] = 0;
    fn_b.storage[1] = 0;
    fn_a.storage[0] = 0;
    fn_a.storage[1] = 0;
    FunctionGuard guard_a{&fn_a};
    sub_14020ef60(a2, self, a3, a4, a5, &fn_a, 0, &fn_b);
}

}  // namespace gt::world

GB_HOOK(0x140220540, gt::world::ResetDepthStateAndShader)
GB_HOOK(0x1402205b0, gt::world::ForwardWithClosure2205b0)
GB_HOOK(0x1402206b0, gt::world::MatchMappedIdPair)
GB_HOOK(0x140224290, gt::world::RunNativeClothingResourceCheck)
GB_HOOK(0x140227140, gt::world::DequeOwnerDtor227140)
GB_HOOK(0x1402271e0, gt::world::DequeOwnerDeletingDtor2271e0)
GB_HOOK(0x140227280, gt::world::DequeOwnerDtor227280)
GB_HOOK(0x140227320, gt::world::DequeOwnerDeletingDtor227320)
GB_HOOK(0x1402273c0, gt::world::RunWithSelfCallback2273c0)
GB_HOOK(0x140227e30, gt::world::ForwardWithRowOffset227e30)
