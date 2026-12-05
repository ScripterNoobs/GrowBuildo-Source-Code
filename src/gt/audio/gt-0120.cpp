// Batch gt-0120 (index 119, 0x1401f3c90 .. 0x1401fc510), "audio (weak)" /
// native tree-callback code.
//
// Converted here (checked against out/cache/text.dis):
//  * 0x1401f8c00  exit-time destructor of the global std::map rooted at
//                 0x140dee210 (_Rb_tree::_M_erase inlined, node 0x28).
//  * 0x1401f8c40  destructor of a class with vtable 0x140bf09a8 owning a
//                 std::deque (+0x28, 512-byte nodes) and a std::vector (+0x10).
//  * 0x1401f8cd0  deleting destructor of the same class (object 0x78 bytes).
//  * 0x1401f9770  destructor of an aggregate of nine std::function members
//                 (+0x18 .. +0x118), destroyed in reverse order.
//  * 0x1401f9880  per-entry dispatch over the 64-byte record vector at
//                 +0x19e8/+0x19f0, computing a screen position and an alpha
//                 byte, calling 0x1402c8710 for each and counting in +0x1a00.
//  * 0x1401fa840  "tree callback" harvest step: native map / retained avatar
//                 lookups, "audio/tree_harvest.wav" playback, 0x1401f9a00 and
//                 statistics into +0x2d0..+0x2dc.
//  * 0x1401fc160  builds a std::function around a heap closure and runs
//                 0x1401fb680 with it.
//  * 0x1401fc2c0  six 0x38-byte script arguments (second one a string copied
//                 from the caller), "OnAction" dispatch through 0x140209770.
//
// Not converted in this pass (see work/manifest/batch_119.json): the large
// lambda / std::function heavy functions 0x1401f3c90, 0x1401f8d60,
// 0x1401f9a00, 0x1401fad30, 0x1401fb680, 0x1401fc510.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>

#include <emmintrin.h>
#include <xmmintrin.h>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

// ---------------------------------------------------------------------------
// Original functions / runtime entries used here.
extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);                           // operator new(size_t)
void* sub_140af2120(std::uint64_t size);                           // __cxa_allocate_exception
void sub_140af2410(void* e);                                       // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* tinfo, void (*dtor)(void*));  // __cxa_throw
char* sub_140ad2550(void* str, std::uint64_t* capacity, std::uint64_t old_capacity);  // basic_string::_M_create
void sub_140ad2440(void* str, const void* src);                    // basic_string::_M_assign

void sub_140aa9330(void* e, const char* what);   // exception ctor (typeinfo via 0x140d06a60)
void sub_140aa9490(void* e);                     // its destructor
void sub_140aa5ba0(void* e, const char* what);   // exception ctor (typeinfo via 0x140d06a10)
void sub_140aa5e20(void* e);                     // its destructor

void sub_140242f60(void* node);                  // _Rb_tree::_M_erase(right subtree)
void sub_1402c8710(void* sink, std::uint32_t id, void* pos, std::int32_t alpha, std::uint32_t value_4);
void sub_1401c5b70(void* self, void* map_owner, void* ctx);
void sub_140790f70(void* avatar);
void sub_1407e2340(void* audio, void* name, void* pos);
void sub_1401f9a00(void* self, void* map_owner, void* ctx, std::int32_t key, std::uint32_t x,
                   std::uint32_t y);
void sub_1401fb680(void* self, void* map_owner, void* fn);
bool sub_14024d9c0(void* dest, const void* src, int op);   // closure manager of 0x1401fc160
void sub_14024f8f0(void* any_data);                         // closure invoker of 0x1401fc160
void sub_140209770(void* self, void* target, std::uint32_t id, void* name, void* args,
                   std::uint64_t extra);
}

namespace gt::audio {

namespace {

using gt::enet::RawStdFunction;
using gt::enet::RawString;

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

// std::map::find(key) as inlined in the original: lower_bound from the root
// (header at `header`, root at header+8), then the !(key < node.key) test.
// Returns nullptr when not found.
inline IntMapNode* MapFind(char* header, std::int32_t key) {
    IntMapNode* x = *reinterpret_cast<IntMapNode**>(header + 8);
    if (x == nullptr) return nullptr;
    IntMapNode* y = reinterpret_cast<IntMapNode*>(header);
    do {
        if (key > x->key) {
            x = x->right;
        } else {
            y = x;
            x = x->left;
        }
    } while (x != nullptr);
    if (reinterpret_cast<char*>(y) == header || key < y->key) return nullptr;
    return y;
}

// std::deque<T> (512-byte nodes) + std::vector, class with vtable 0x140bf09a8.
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

// Record of the vector at +0x19e8 (stride 0x40).
struct DispatchRecord {
    std::uint32_t id;           // +0x00
    std::uint32_t value_4;      // +0x04
    std::int32_t flag_8;        // +0x08
    std::uint8_t unknown_0c[0x10];
    float pos[2];               // +0x1c
    std::uint8_t unknown_24[0x0c];
    float scale_30;             // +0x30
    float alpha_34;             // +0x34
    std::uint8_t unknown_38[8];
};
static_assert(offsetof(DispatchRecord, flag_8) == 0x08);
static_assert(offsetof(DispatchRecord, pos) == 0x1c);
static_assert(offsetof(DispatchRecord, scale_30) == 0x30);
static_assert(offsetof(DispatchRecord, alpha_34) == 0x34);
static_assert(sizeof(DispatchRecord) == 0x40);

// 0x38-byte script argument passed to 0x140209770 (type 2 == string).
struct ScriptArg {
    std::uint64_t type;         // +0x00
    std::string text;           // +0x08
    std::uint8_t tail_28[16];   // +0x28 (zeroed)
};
static_assert(offsetof(ScriptArg, text) == 0x08);
static_assert(offsetof(ScriptArg, tail_28) == 0x28);
static_assert(sizeof(ScriptArg) == 0x38);

struct ScriptArgs {
    ScriptArg arg[6];
};
static_assert(sizeof(ScriptArgs) == 0x150);

// Destroys a std::function when the scope ends (normal or unwinding).
struct FnGuard {
    RawStdFunction* fn;
    ~FnGuard() {
        if (fn->manager != nullptr) fn->manager(fn, fn, 3);
    }
};

// Inline basic_string disposal on scope exit (normal or unwinding).
struct RawStrGuard {
    RawString* s;
    ~RawStrGuard() {
        if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
    }
};

// Frees an allocated exception object if its constructor throws.
struct ExcGuard {
    void* e;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(e);
    }
};

[[noreturn]] void ThrowTileOutsideMap(const char* what) {
    void* e = sub_140af2120(16);
    ExcGuard g{e, true};
    sub_140aa9330(e, what);
    g.armed = false;
    sub_140af2760(e, GB_G(void*, 0x140d06a60), &sub_140aa9490);
}

[[noreturn]] void ThrowAvatarUnavailable(const char* what) {
    void* e = sub_140af2120(16);
    sub_140aa5ba0(e, what);
    sub_140af2760(e, GB_G(void*, 0x140d06a10), &sub_140aa5e20);
}

// Number of the 512 records (stride 0x38) at self+0x1f10 whose first u32 is
// 1; the original sums in 64 bits and uses the low 32 bits.
inline std::uint32_t CountActiveSlots(const char* self) {
    std::uint64_t n = 0;
    for (const char* p = self + 0x1f10; p != self + 0x8f10; p += 0x38) {
        if (*reinterpret_cast<const std::uint32_t*>(p) == 1) ++n;
    }
    return static_cast<std::uint32_t>(n);
}

}  // namespace

// 0x1401f8c00: atexit destructor of the global std::map at 0x140dee210.
void GlobalMap_Destroy() {
    char* node = GB_G(char*, 0x140dee210);
    while (node != nullptr) {
        sub_140242f60(*reinterpret_cast<void**>(node + 0x18));
        char* left = *reinterpret_cast<char**>(node + 0x10);
        sub_140af1ff0(node, 0x28);
        node = left;
    }
}

namespace {
inline void DequeOwner_Release(DequeOwner* self) {
    self->vtable = GB_GP(void, 0x140bf09a8);
    if (self->map != nullptr) {
        void** last = self->finish_node + 1;
        for (void** n = self->start_node; n < last; ++n) sub_140af1ff0(*n, 0x200);
        sub_140af1ff0(self->map, self->map_size * 8);
    }
    if (self->vec_begin != nullptr)
        sub_140af1ff0(self->vec_begin, static_cast<std::uint64_t>(self->vec_cap - self->vec_begin));
}
}  // namespace

// 0x1401f8c40: complete-object destructor.
void DequeOwner_Dtor(DequeOwner* self) {
    DequeOwner_Release(self);
}

// 0x1401f8cd0: deleting destructor.
void DequeOwner_DeletingDtor(DequeOwner* self) {
    DequeOwner_Release(self);
    sub_140af1ff0(self, 0x78);
}

// 0x1401f9770: destroy nine std::function members, last first.
void FunctionSet9_Dtor(char* self) {
    for (int off = 0x118; off >= 0x18; off -= 0x20) {
        RawStdFunction* fn = reinterpret_cast<RawStdFunction*>(self + off);
        if (fn->manager != nullptr) fn->manager(fn, fn, 3);
    }
}

// 0x1401f9880
void DispatchRecords(char* self, void* sink) {
    DispatchRecord* it = *reinterpret_cast<DispatchRecord**>(self + 0x19e8);
    DispatchRecord* const end = *reinterpret_cast<DispatchRecord**>(self + 0x19f0);
    const __m128 offset = _mm_castsi128_ps(_mm_loadl_epi64(GB_GP(const __m128i, 0x140bf0a30)));  // (-16, -16)
    const float k255 = GB_G(const float, 0x140bf0a3c);
    const float k1 = GB_G(const float, 0x140bf0ae8);
    const float kHalf = GB_G(const float, 0x140bf0a38);
    const float k32 = GB_G(const float, 0x140bf0b90);
    while (it != end) {
        __m128 p = _mm_castsi128_ps(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(it->pos)));
        p = _mm_add_ps(p, offset);
        __m128 out = p;
        if (it->flag_8 != 0) {
            float t = ((k1 - it->scale_30) * kHalf) * k32;
            __m128 tt = _mm_set_ps(0.0f, 0.0f, t, t);
            __m128 v = _mm_add_ps(tt, p);
            __m128 org = _mm_castsi128_ps(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(self + 0x1aa0)));
            v = _mm_sub_ps(v, org);
            float s = *reinterpret_cast<const float*>(self + 0x1a80);
            v = _mm_mul_ps(v, _mm_set_ps(0.0f, 0.0f, s, s));
            out = _mm_cvtepi32_ps(_mm_cvttps_epi32(v));
        }
        std::uint64_t pos;
        _mm_storel_epi64(reinterpret_cast<__m128i*>(&pos), _mm_castps_si128(out));
        std::uint32_t value_4 = it->value_4;
        std::int32_t alpha =
            static_cast<std::int32_t>(_mm_cvttss_si64(_mm_set_ss(it->alpha_34 * k255))) - 0x100;
        std::uint32_t id = it->id;
        ++it;
        sub_1402c8710(sink, id, &pos, alpha, value_4);
        *reinterpret_cast<std::int32_t*>(self + 0x1a00) += 1;
    }
}

// 0x1401fa840
void TreeHarvest(char* self, char* map_owner, void* ctx, std::int32_t key, std::uint32_t x,
                 std::uint32_t y) {
    if (MapFind(map_owner + 0x148, key) == nullptr) return;
    if (x >= *reinterpret_cast<std::uint32_t*>(map_owner + 0x38) ||
        y >= *reinterpret_cast<std::uint32_t*>(map_owner + 0x3c))
        ThrowTileOutsideMap(GB_GP(const char, 0x140befd70));
    sub_1401c5b70(self, map_owner, ctx);
    IntMapNode* node = MapFind(self + 0x1b18, key);
    if (node == nullptr || *reinterpret_cast<void**>(self + 0x1940) == nullptr)
        ThrowAvatarUnavailable(GB_GP(const char, 0x140befd98));
    char* avatar = static_cast<char*>(node->value);
    sub_140790f70(avatar);
    char* world = *reinterpret_cast<char**>(self + 0x1940);
    const std::int32_t ticks0 = *reinterpret_cast<std::int32_t*>(world + 0xcd0);
    const std::uint32_t active0 = CountActiveSlots(self);
    // (The original also builds and destroys an unused 0xe8-byte local with
    // two empty std::strings here; it has no observable effect.)
    {
        RawString name;
        name.p = name.buf;
        RawStrGuard guard{&name};
        std::uint64_t cap = 22;
        char* p = sub_140ad2550(&name, &cap, 0);
        name.p = p;
        name.cap = cap;
        std::memcpy(p, "audio/tree_harvest.wav", 22);
        name.p[cap] = 0;
        name.n = cap;
        sub_1407e2340(*reinterpret_cast<void**>(avatar + 0x12b8), &name, world + 0x648);
    }
    sub_1401f9a00(self, map_owner, ctx, key, x, y);
    *reinterpret_cast<std::int32_t*>(self + 0x2d0) += 1;
    *reinterpret_cast<std::int32_t*>(self + 0x2d4) = *reinterpret_cast<std::int32_t*>(world + 0xcd0) - ticks0;
    *reinterpret_cast<std::uint32_t*>(self + 0x2d8) = CountActiveSlots(self) - active0;
    *reinterpret_cast<std::int32_t*>(self + 0x2dc) = *reinterpret_cast<std::int32_t*>(world + 0xcd4);
}

// 0x1401fc160
void RunTreeCallback(void* self, char* map_owner, std::int32_t key, char* target, std::uint64_t arg5,
                     std::uint64_t arg6) {
    if (MapFind(map_owner + 0x148, key) == nullptr) return;
    if (*reinterpret_cast<std::uint8_t*>(map_owner + 0x18c) == 0) return;
    if (*reinterpret_cast<void**>(target + 8) == nullptr) return;
    void** closure = static_cast<void**>(sub_140af2030(0x28));
    closure[1] = &key;
    closure[3] = &arg5;
    closure[4] = &arg6;
    closure[0] = self;
    closure[2] = target;
    RawStdFunction fn;
    fn.storage[0] = reinterpret_cast<std::uint64_t>(closure);
    fn.storage[1] = 0;
    fn.manager = &sub_14024d9c0;
    fn.invoker = reinterpret_cast<void*>(&sub_14024f8f0);
    FnGuard guard{&fn};
    sub_1401fb680(self, map_owner, &fn);
}

// 0x1401fc2c0
void DispatchOnAction(void* self, void* target, std::uint32_t id, const std::string* text,
                      std::uint64_t extra) {
    ScriptArgs args;
    for (ScriptArg& a : args.arg) {
        a.type = 0;
        std::memset(a.tail_28, 0, sizeof a.tail_28);
    }
    args.arg[1].type = 2;
    // The original calls the out-of-line basic_string::_M_assign here.
    sub_140ad2440(&args.arg[1].text, text);
    std::string name("OnAction", 8);
    sub_140209770(self, target, id, &name, &args, extra);
}

}  // namespace gt::audio

GB_HOOK(0x1401f8c00, gt::audio::GlobalMap_Destroy)
GB_HOOK(0x1401f8c40, gt::audio::DequeOwner_Dtor)
GB_HOOK(0x1401f8cd0, gt::audio::DequeOwner_DeletingDtor)
GB_HOOK(0x1401f9770, gt::audio::FunctionSet9_Dtor)
GB_HOOK(0x1401f9880, gt::audio::DispatchRecords)
GB_HOOK(0x1401fa840, gt::audio::TreeHarvest)
GB_HOOK(0x1401fc160, gt::audio::RunTreeCallback)
GB_HOOK(0x1401fc2c0, gt::audio::DispatchOnAction)
