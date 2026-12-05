// Batch gt-0139 (index 138): std::function invokers of NativeWorldView /
// GameLogic / world-renderer lambdas (0x14024e4c0..0x140250240).
// Translated from text/chunks/14024e4c0.asm + out/cache/text.dis and the
// ida-full Hex-Rays output.
//
// libstdc++ std::function layout: _Any_data _M_functor (16 bytes),
// _M_manager at +0x10, _M_invoker at +0x18.  Managers are called as
// manager(dest, src, 3) to destroy.  Invokers receive every argument by
// reference (pointer).  The first parameter of every function here is the
// lambda's _Any_data (closure captures).
//
// std::map nodes (_Rb_tree_node<pair<const uint32_t, V>>): left +0x10,
// right +0x18, key +0x20, mapped value from +0x24.  A tree header is
// {color, root +0x8, leftmost +0x10, rightmost +0x18, node_count +0x20}.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

namespace gt::world::b139 {
using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using i32 = std::int32_t;
using i64 = std::int64_t;
using u64 = std::uint64_t;
struct RbNode;
struct StdFunc;
struct Callbacks3;
struct StrRaw;
struct InsPos { RbNode* first; RbNode* second; };
}  // namespace gt::world::b139

using gt::world::b139::InsPos;
using gt::world::b139::RbNode;

extern "C" {
void* sub_140af2030(std::uint64_t size);                         // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                         // __cxa_allocate_exception
[[noreturn]] void sub_140af2760(void* ex, void* tinfo, void (*dtor)(void*));  // __cxa_throw
void sub_140af2410(void* ex);                                    // __cxa_free_exception
[[noreturn]] void sub_140b99cb0();                               // std::__throw_bad_function_call
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);           // std::__throw_out_of_range_fmt
void sub_140aa5ba0(void* self, const char* what);                // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* self);                                  // std::logic_error::~logic_error
void sub_140aa9330(void* self, const char* what);                // std::out_of_range::out_of_range(const char*)
void sub_140aa9490(void* self);                                  // std::out_of_range::~out_of_range
void sub_140ac6080(void* self, const char* what);                // std::invalid_argument::invalid_argument(const char*)
void sub_140ac61e0(void* self);                                  // std::invalid_argument::~invalid_argument
RbNode* sub_140aec1b0(RbNode* n);                                // std::_Rb_tree_decrement
RbNode* sub_140aec260(RbNode* n);                                // std::_Rb_tree_increment
void sub_140aecde0(bool left, RbNode* z, RbNode* p, RbNode* header);  // _Rb_tree_insert_and_rebalance
InsPos* sub_140284e20(InsPos* out, void* tree, std::uint32_t key);    // _M_get_insert_unique_pos
RbNode* sub_140243b20(void* tree, RbNode* hint, const void* const* key_tuple);  // _M_emplace_hint_unique
RbNode* sub_1402450f0(void* tree, RbNode* hint, const void* const* key_tuple);  // _M_emplace_hint_unique
void* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);       // basic_string::_M_create
void sub_140ad2440(void* dst, const void* src);                  // basic_string::_M_assign
void* memcpy(void* d, const void* s, std::size_t n);             // CRT import
std::uint8_t* sub_140008d50();                                   // app singleton
std::uint8_t* sub_14030d300();                                   // second singleton (audio manager)
std::uint8_t* sub_1405cfad0(void* db, const void* name);         // VariantDB::GetVar
void sub_140088ca0(void* sig, void* var);                        // signal emit(Variant*)
std::uint64_t sub_1401ed840(void* self, float x, float y, void* arg);
std::uint64_t sub_1401f2dc0(void* self, void* a, std::uint64_t b, std::uint64_t c);
std::uint64_t sub_1407e3600(void* self, void* arg);
std::uint64_t sub_1407e6990(void* self, std::uint32_t a, void* b, std::uint32_t c, std::uint32_t d, void* e);
std::uint64_t sub_140305160(const char* fmt, ...);               // log
void sub_1405c51a0(std::uint32_t color, float a, float b, float w, float h);
std::uint64_t sub_14018c3c0(void* self, void* arg);
std::uint64_t sub_1407e2460(void* self, void* arg);
std::uint64_t sub_1401f2fb0(void* self, void* arg, std::uint32_t flag, std::uint32_t z);
std::uint64_t sub_1401f2710(void* self, void* arg, std::uint32_t flag, std::uint32_t z);
std::int32_t sub_14077abe0(void* self, std::int32_t type, float a, float b, float c, float d, float e,
                           std::int32_t f, void* callbacks, std::uint64_t g);
std::uint64_t sub_14077cc00(void* self, std::uint32_t type);
void sub_140001e00(void* callbacks);                             // ~{3 x std::function}
std::uint64_t sub_1402c4840(void* self, std::uint32_t a, std::uint32_t b);
std::uint64_t sub_14035cbb0(void* self, std::uint64_t a);
void sub_14083f370(void* self, void* arg);
std::int32_t sub_14083ef80(std::uint32_t which, void* arg);
}

namespace gt::world::b139 {

template <class T>
inline T& F(const void* base, u64 off) { return GB_FIELD(T, base, off); }

struct RbNode {
    u32 color;
    u32 pad_4;
    RbNode* parent;
    RbNode* left;
    RbNode* right;
    u32 key;
    i32 count;
    u32 value_28;
    u32 value_2c;
    u32 value_30;
};
static_assert(offsetof(RbNode, left) == 0x10);
static_assert(offsetof(RbNode, right) == 0x18);
static_assert(offsetof(RbNode, key) == 0x20);
static_assert(offsetof(RbNode, count) == 0x24);
static_assert(offsetof(RbNode, value_28) == 0x28);
static_assert(offsetof(RbNode, value_2c) == 0x2c);
static_assert(offsetof(RbNode, value_30) == 0x30);

// libstdc++ std::function (32 bytes).
using Manager = bool (*)(void* dest, const void* src, int op);
struct StdFunc {
    u64 data[2];
    Manager manager;
    void* invoker;
};
static_assert(sizeof(StdFunc) == 0x20);
static_assert(offsetof(StdFunc, manager) == 0x10);
static_assert(offsetof(StdFunc, invoker) == 0x18);

// Destroys an on-stack std::function exactly like ~function().
struct StdFuncHolder {
    StdFunc f;
    ~StdFuncHolder() {
        if (f.manager) f.manager(&f, &f, 3);
    }
};

// Three default-constructed std::function objects passed by value
// (pointer to caller temporary) to sub_14077abe0.
struct Callbacks3 {
    StdFunc f[3];
};
static_assert(sizeof(Callbacks3) == 0x60);

// libstdc++ __cxx11::basic_string<char> (SSO).
struct StrRaw {
    char* p;
    u64 size;
    union {
        char buf[16];
        u64 cap;
    };
};
static_assert(sizeof(StrRaw) == 0x20);

// Bit test as emitted by `bt reg, reg` with an index already range-checked.
inline bool Bit(u64 mask, u32 idx) { return ((mask >> idx) & 1u) != 0; }

// Throws std::logic_error(msg) through the original runtime; if the
// constructor throws, the exception object is freed (original landing pad).
struct ExFreeGuard {
    void* e;
    bool armed;
    ~ExFreeGuard() {
        if (armed) sub_140af2410(e);
    }
};

[[noreturn]] void ThrowLogicError(const char* msg) {
    void* e = sub_140af2120(0x10);
    ExFreeGuard g{e, true};
    sub_140aa5ba0(e, msg);
    g.armed = false;
    sub_140af2760(e, GB_G(void*, 0x140d06a10), &sub_140aa5e20);
}

[[noreturn]] void ThrowOutOfRange(const char* msg) {
    void* e = sub_140af2120(0x10);
    ExFreeGuard g{e, true};
    sub_140aa9330(e, msg);
    g.armed = false;
    sub_140af2760(e, GB_G(void*, 0x140d06a60), &sub_140aa9490);
}

[[noreturn]] void ThrowInvalidArgument(const char* msg) {
    void* e = sub_140af2120(0x10);
    ExFreeGuard g{e, true};
    sub_140ac6080(e, msg);
    g.armed = false;
    sub_140af2760(e, GB_G(void*, 0x140d06aa0), &sub_140ac61e0);
}

// Calls a std::function stored inside an original object.
inline const StdFunc& FnAt(const u8* obj, u64 off) { return *reinterpret_cast<const StdFunc*>(obj + off); }

template <class R, class... A>
inline R CallFn(const StdFunc& f, A... a) {
    if (f.manager == nullptr) sub_140b99cb0();
    return reinterpret_cast<R (*)(const StdFunc*, A...)>(f.invoker)(&f, a...);
}

// std::map<uint32_t, ...>::lower_bound on the tree whose header is `hdr`.
inline RbNode* LowerBound(RbNode* hdr, u32 k) {
    RbNode* y = hdr;
    RbNode* x = hdr->parent;
    while (x != nullptr) {
        if (x->key < k) {
            x = x->right;
        } else {
            y = x;
            x = x->left;
        }
    }
    return y;
}

// _M_get_insert_unique_pos (inlined form used for the end() hint).
inline InsPos GetInsertUniquePos(RbNode* hdr, u32 k) {
    RbNode* x = hdr->parent;
    RbNode* y = hdr;
    bool comp = true;
    while (x != nullptr) {
        y = x;
        comp = k < x->key;
        x = comp ? x->left : x->right;
    }
    RbNode* j = y;
    if (comp) {
        if (j == hdr->left) return {nullptr, y};
        j = sub_140aec1b0(j);
    }
    if (j->key < k) return {nullptr, y};
    return {j, nullptr};
}

// std::map<uint32_t, {int count; u32 v28; u32 v2c; u32 v30}> at obj+0x598
// (header +0x5a0, node_count +0x5c0): operator[](key) as inlined in
// the original (lower_bound + _M_emplace_hint_unique).
RbNode* Map598Index(u8* o, u32 k) {
    RbNode* hdr = reinterpret_cast<RbNode*>(o + 0x5a0);
    u64& node_count = F<u64>(o, 0x5c0);
    RbNode* pos = LowerBound(hdr, k);
    if (pos != hdr && !(k < pos->key)) return pos;

    RbNode* z = static_cast<RbNode*>(sub_140af2030(0x38));
    F<u64>(z, 0x24) = 0;
    z->key = k;
    F<u64>(z, 0x2c) = 0;

    InsPos r;
    if (pos == hdr) {
        if (node_count != 0 && hdr->right->key < k) r = {nullptr, hdr->right};
        else r = GetInsertUniquePos(hdr, k);
    } else if (k < pos->key) {
        if (pos == hdr->left) {
            r = {pos, pos};
        } else {
            RbNode* before = sub_140aec1b0(pos);
            if (before->key < k) {
                if (before->right == nullptr) r = {nullptr, before};
                else r = {pos, pos};
            } else {
                sub_140284e20(&r, o + 0x598, k);
            }
        }
    } else if (pos->key < k) {
        if (pos == hdr->right) {
            r = {nullptr, pos};
        } else {
            RbNode* after = sub_140aec260(pos);
            if (k < after->key) {
                if (pos->right == nullptr) r = {nullptr, pos};
                else r = {after, after};
            } else {
                sub_140284e20(&r, o + 0x598, k);
            }
        }
    } else {
        r = {pos, nullptr};
    }

    if (r.second != nullptr) {
        bool left = r.first != nullptr || r.second == hdr || k < r.second->key;
        sub_140aecde0(left, z, r.second, hdr);
        ++node_count;
        return z;
    }
    sub_140af1ff0(z, 0x38);
    return r.first;
}

}  // namespace gt::world::b139

namespace gt::world {
using namespace b139;

// ---------------------------------------------------------------------------
// 0x14024e4c0: world-renderer music/tile lambda.  Builds four local
// std::function objects (captures from the closure), and when the tile
// index at self+0x11a8 is valid converts it to a 32px position, queries
// the size callback and forwards everything to the draw callback.
void WorldRendererMusicInvoker(const u64* closure, u8* ctx, void* /*unused*/) {
    u8* self = reinterpret_cast<u8*>(closure[1]);
    StdFuncHolder f0{{{closure[0], 0}, GB_FNP(bool(void*, const void*, int), 0x14026a320),
                      GB_GP(void, 0x14026a310)}};
    StdFuncHolder f1{{{closure[1], 0}, GB_FNP(bool(void*, const void*, int), 0x14026a4c0),
                      GB_GP(void, 0x14026a360)}};
    StdFuncHolder f2{{{closure[1], 0}, GB_FNP(bool(void*, const void*, int), 0x14026a580),
                      GB_GP(void, 0x14026a500)}};
    StdFuncHolder f3{{{0, 0}, GB_FNP(bool(void*, const void*, int), 0x14026a5c0),
                      GB_GP(void, 0x14026f340)}};

    if (F<i32>(self, 0x11a8) == -1) return;
    if (CallFn<bool>(FnAt(ctx, 0xc0))) {
        u8 flags = static_cast<u8>(CallFn<u64>(FnAt(ctx, 0xe0)));
        if ((flags & 0x20) != 0 && F<i32>(self, 0x1238) == 0) return;
    }
    i32 cols = CallFn<i32>(f0.f);
    i32 idx = F<i32>(self, 0x11a8);
    if (cols == 0) ThrowLogicError(GB_GP(const char, 0x140bf84f0));
    i32 out_a = 0;
    i32 out_b = 0;
    float px = static_cast<float>(idx % cols) * 32.0f;
    float py = static_cast<float>(idx / cols) * 32.0f;
    CallFn<void, float*, float*, i32*, i32*>(f1.f, &px, &py, &out_a, &out_b);
    u64 size = CallFn<u64>(f2.f);
    u32 sx_bits = static_cast<u32>(size);
    u32 sy_bits = static_cast<u32>(size >> 32);
    float sx;
    float sy;
    std::memcpy(&sx, &sx_bits, 4);
    std::memcpy(&sy, &sy_bits, 4);
    i32 color = static_cast<i32>(0xffffff20u);
    i32 a = out_a;
    i32 b = out_b;
    float w = sx * 32.0f;
    float h = sy * 448.0f;
    CallFn<void, i32*, i32*, float*, float*, i32*>(f3.f, &a, &b, &w, &h, &color);
}

// ---------------------------------------------------------------------------
// 0x14024e8d0: world statistics counter lambda (event type at *event,
// position info in `info`).
void WorldStatsEventInvoker(u8* const* closure, const u32* event, const u8* info) {
    if (info[0x24] == 0) return;
    u32 t = *event;
    u8* o = *closure;
    if (t == 0x2f) {
        ++F<i32>(o, 0x9228);
        t = *event;
    }
    if (t == 0x31) {
        ++F<i32>(o, 0x922c);
        t = *event;
    }
    if (t - 0x4au <= 2u || t == 0xe0u) {
        RbNode* n = Map598Index(o, t);
        o = *closure;
        ++n->count;
        n->value_28 = F<const u32>(info, 0x24) & 0xffffff00u;
        n->value_2c = F<const u32>(info, 0x8);
        n->value_30 = F<const u32>(info, 0xc);
        t = *event;
    }
    if (t == 0x60) {
        ++F<i32>(o, 0x9234);
        t = *event;
    }
    if (t == 1) {
        if (reinterpret_cast<const u8*>(event)[0x35] != 0) ++F<i32>(o, 0x9124);
        else ++F<i32>(o, 0x9238);
        t = *event;
    }
    if (t == 3) {
        ++F<i32>(o, 0x92d8);
        t = *event;
    }
    if (t == 2) {
        ++F<i32>(o, 0x13cc);
        t = *event;
    }

    bool counted;
    if (t > 0x82u) {
        counted = t == 0x98u || (t - 0xdfu <= 0xfu && Bit(0xa501u, t - 0xdfu));
    } else if (t > 0x45u) {
        counted = Bit(0x10005c7172a21501ull, t - 0x46u);
    } else {
        counted = t - 2u <= 0x3fu && Bit(0x830a020264f580d3ull, t - 2u);
    }
    if (counted) {
        RbNode* hdr = reinterpret_cast<RbNode*>(o + 0x1268);
        RbNode* y = LowerBound(hdr, t);
        if (y == hdr || t < y->key) {
            const void* key_ref = event;
            y = sub_140243b20(o + 0x1260, y, &key_ref);
            o = *closure;
        }
        ++y->count;
    }

    RbNode* set_hdr = reinterpret_cast<RbNode*>(o + 0x860);
    if (set_hdr->parent == nullptr) {
        t = *event;
    } else {
        u32 k = *event;
        RbNode* y = LowerBound(set_hdr, k);
        if (y == set_hdr || k < y->key) {
            t = k;
        } else {
            RbNode* hdr2 = reinterpret_cast<RbNode*>(o + 0x890);
            RbNode* y2 = LowerBound(hdr2, k);
            if (y2 == hdr2 || k < y2->key) {
                const void* key_ref = event;
                y2 = sub_140243b20(o + 0x888, y2, &key_ref);
            }
            float fx = F<const float>(info, 0x10);
            ++y2->count;
            if (fx >= 0.0f) {
                float fy = F<const float>(info, 0x14);
                if (fy >= 0.0f) {
                    if (static_cast<float>(*GB_G(i32*, 0x140d099a0)) > fx &&
                        static_cast<float>(*GB_G(i32*, 0x140d099b0)) > fy)
                        ++F<i32>(*closure, 0x1258);
                }
            }
            t = *event;
        }
    }

    if (t == 9) {
        u8* p = *closure;
        i32 key9 = 9;
        ++F<i32>(p, 0x13c8);
        RbNode* hdr = reinterpret_cast<RbNode*>(p + 0x1268);
        RbNode* y = LowerBound(hdr, 9);
        if (y == hdr || 9u < y->key) {
            const void* key_ref = &key9;
            y = sub_1402450f0(p + 0x1260, y, &key_ref);
        }
        ++y->count;
        t = *event;
    }
    if (t == 0x23) {
        ++F<i32>(*closure, 0x13c4);
        t = *event;
    }
    if (t == 4) {
        ++F<i32>(*closure, 0x9104);
        t = *event;
    }
    if (t > 0x39u) return;
    if (Bit(0x200000000100900ull, t)) {
        u8* p = *closure;
        u32 v;
        if (t == 0x14) v = 2;
        else if (t == 0x39) v = 1;
        else v = (t != 8) ? 8u : 4u;
        F<u32>(p, 0x1254) = v | F<u32>(p, 0x1254);
        t = *event;
    }
    if (t > 0x14u) return;
    if (Bit(0x140800u, t)) {
        u8* p = *closure;
        u32 v = (t == 0xb) ? 1u : ((t != 0x12) ? 4u : 2u);
        F<u32>(p, 0x13f4) = F<u32>(p, 0x13f4) | v;
        t = *event;
    }
    if (t == 5) {
        ++F<i32>(*closure, 0x90f0);
        t = *event;
    }
    if (t - 6u <= 1u) {
        u8* p = *closure;
        ++F<i32>(p, 0x90fc);
        F<u32>(p, 0x9100) |= static_cast<u32>(*event != 6) + 1u;
    }
}

// ---------------------------------------------------------------------------
// 0x14024f200: returns the "sfx_vol" variant of the VariantDB at +0x1a10
// as float (Variant::GetFloat, initialising an unused variant to 0.0f).
float SfxVolumeInvoker(u8* const* closure) {
    void* db = F<void*>(*closure, 0x1a10);
    if (db == nullptr) return 0.0f;
    StrRaw key;
    key.p = key.buf;
    std::memcpy(key.buf, "sfx_vol", 8);
    key.size = 7;
    u8* var = sub_1405cfad0(db, &key);
    float r;
    if (F<i32>(var, 0) == 0) {
        void* sig = F<void*>(var, 0x40);
        F<i32>(var, 0) = 1;
        F<u32>(var, 0x10) = 0;
        if (sig == nullptr) {
            r = 0.0f;
            goto done;
        }
        sub_140088ca0(F<void*>(sig, 0x8), var);
    }
    r = F<float>(var, 0x10);
done:
    if (key.p != key.buf) sub_140af1ff0(key.p, key.cap + 1);
    return r;
}

// Owns a copied std::string; disposes it like basic_string::_M_dispose.
struct StrHolder {
    StrRaw s;
    ~StrHolder() {
        if (s.p != s.buf) sub_140af1ff0(s.p, s.cap + 1);
    }
};

// ---------------------------------------------------------------------------
// 0x14024f2e0: records a music/sound request (name, volume) on the owner
// and forwards it to the audio manager's virtual slots 0x20 / 0xa0.
void PlayAudioInvoker(const u8* closure, const StrRaw* name, const float* volume) {
    u8* o = *reinterpret_cast<u8* const*>(closure);
    float c8 = F<const float>(closure, 0x8);
    float vol = *volume;
    ++F<i32>(o, 0x1a4c);
    F<float>(o, 0x1a50) = c8;
    float cc = F<const float>(closure, 0xc);
    F<float>(o, 0x1a58) = vol;
    F<float>(o, 0x1a54) = cc;

    u8* am = sub_14030d300();
    const char* src = name->p;
    void* load = reinterpret_cast<void*>(GB_VCALL(void(), am, 0x20));
    u64 result;
    {
        StrHolder tmp;
        tmp.s.p = tmp.s.buf;
        u64 len = name->size;
        char* dst = tmp.s.buf;
        if (len > 15) {
            dst = static_cast<char*>(sub_140ad2550(&tmp.s, &len, 0));
            tmp.s.p = dst;
            tmp.s.cap = len;
        }
        if (len == 0) dst[0] = src[0];
        else if (len + 1 != 0) memcpy(dst, src, len + 1);
        tmp.s.size = len;

        if (GB_RUNTIME_TO_VA(load) == 0x1405c0240ull)
            result = 0;
        else
            result = reinterpret_cast<u64 (*)(void*, StrRaw*, u64, u64, i32, i32)>(load)(am, &tmp.s, 0, 0, 0, 0);
    }
    u8* o2 = *reinterpret_cast<u8* const*>(closure);
    F<u32>(o2, 0x1a5c) = static_cast<u32>(result);
    sub_140ad2440(o2 + 0x1a60, name);
    u8* am2 = sub_14030d300();
    auto fn = GB_VCALL(void(void*, u64, float), am2, 0xa0);
    if (GB_RUNTIME_TO_VA(fn) == 0x14018f810ull) return;
    fn(am2, result, vol);
}

// ---------------------------------------------------------------------------
// 0x14024f4a0 / 0x14024f520: forward the captured position (+0x28/+0x2c of
// the second capture) and the argument to sub_1401ed840.
u64 ForwardCapturedPos(void* const* closure, void* arg) {
    const u8* pos = static_cast<const u8*>(closure[1]);
    return sub_1401ed840(closure[0], F<const float>(pos, 0x28), F<const float>(pos, 0x2c), arg);
}

// 0x14024f4c0 / 4e0 / 500 / 540 / 560 / 580: forward (x, y, arg).
u64 ForwardXY(void* const* closure, const float* x, const float* y, void* arg) {
    return sub_1401ed840(closure[0], *x, *y, arg);
}

// 0x14024f5a0
u64 ForwardPair(void* const* closure, void* a, const u64* pair) {
    return sub_1401f2dc0(closure[0], a, pair[0], pair[1]);
}

// ---------------------------------------------------------------------------
// 0x14024f5b0: music track sequencer tick (fields +0x11a8..+0x1238).
void MusicSequencerTick(u8* const* closure, u8* ctx) {
    u8* o = *closure;
    i32 frame_ms = F<i32>(sub_140008d50(), 0x1e8);
    if (!CallFn<bool>(FnAt(ctx, 0xc0)) || (static_cast<u8>(CallFn<u64>(FnAt(ctx, 0xe0))) & 0x10) != 0) {
        F<i32>(o, 0x11b0) = -1;
        F<i32>(o, 0x11a8) = -1;
        return;
    }
    float beat = F<float>(o, 0x11c0);
    i32 cur = F<i32>(o, 0x11a8);
    float t = static_cast<float>(frame_ms) / 1000.0f + F<float>(o, 0x11b8);
    F<i32>(o, 0x11ac) = cur;
    float twice = beat + beat;
    float m = (twice < t) ? twice : t;  // minss
    F<float>(o, 0x11b8) = m;
    if (!(m >= beat)) return;

    sub_14083f370(o + 0x1188, ctx);
    float b2 = F<float>(o, 0x11c0);
    float a0 = F<float>(o, 0x11b8) - b2;
    float a1 = F<float>(o, 0x11bc) - b2;
    F<float>(o, 0x11b8) = a0;
    F<float>(o, 0x11bc) = a1;
    if (a1 > 0.0f) return;
    if (a1 != a1) return;
    F<float>(o, 0x11bc) = a1 + 3.0f;
    i32 next = sub_14083ef80(0, ctx);
    F<i32>(o, 0x11b0) = next;
    if (next == -1) {
        F<u64>(o, 0x11a8) = ~0ull;
        F<u64>(o, 0x11f8) = 0;
        F<u64>(o, 0x1230) = 0;
        F<u64>(o, 0x11c8) = 0;
        F<u64>(o, 0x11d0) = 0;
        F<u64>(o, 0x11d8) = 0;
        F<u64>(o, 0x11e0) = 0;
        F<u64>(o, 0x11e8) = 0;
        F<u64>(o, 0x11f0) = 0;
        F<u64>(o, 0x1200) = 0;
        F<u64>(o, 0x1208) = 0;
        F<u64>(o, 0x1210) = 0;
        F<u64>(o, 0x1218) = 0;
        F<u64>(o, 0x1220) = 0;
        F<u64>(o, 0x1228) = 0;
    } else {
        F<i32>(o, 0x11b4) = sub_14083ef80(1, ctx);
        if (F<i32>(o, 0x11a8) == -1) {
            u32 v = F<u32>(o, 0x11b0);
            F<u64>(o, 0x11a8) = (static_cast<u64>(v) << 32) | v;
        }
    }
    if (!CallFn<bool>(FnAt(ctx, 0xc0))) return;
    if (!CallFn<bool>(FnAt(ctx, 0x100))) return;
    i32 tempo = CallFn<i32>(FnAt(ctx, 0x120));
    if (tempo == -1) {
        F<u32>(o, 0x11c0) = 0x3e19999au;  // 0.15f
        return;
    }
    i32 arg = tempo;
    i32 r = CallFn<i32, i32*>(FnAt(ctx, 0x140), &arg);
    F<float>(o, 0x11c0) = -60.0f / (static_cast<float>(r) * 4.0f);
}

// 0x14024f850 / 870 / 890 / 8b0 / 8d0
u64 ForwardField80(u8* const* closure, const u8* arg) {
    return sub_1407e3600(*closure + 0x1e20, F<void* const>(arg, 0x80));
}

// 0x14024f8f0
u64 ForwardCaptureRefs(void* const* const* closure, void* arg) {
    void* const* c = *closure;
    void* b = c[2];
    u8* self = static_cast<u8*>(c[0]) + 0x1e20;
    u32 d = *static_cast<const u32*>(c[3]);
    u32 a = *static_cast<const u32*>(c[1]);
    u32 e = *static_cast<const u8*>(c[4]);
    return sub_1407e6990(self, a, b, d, e, arg);
}

// 0x14024f930: copies app/audio settings into the GameLogic object at
// +0x1900 and returns its field +0x130 (throws when it is null).
u64 SyncGameLogicSettings(u8* const* closure) {
    u8* gl = F<u8*>(*closure, 0x1900);
    F<i32>(gl, 0x1a8) = F<i32>(sub_140008d50(), 0x1cc);
    F<u8>(gl, 0x146) = F<u8>(sub_140008d50(), 0xe570);
    F<i32>(gl, 0x138) = F<i32>(sub_140008d50(), 0xe598);
    F<u8>(gl, 0x145) = F<u8>(sub_14030d300(), 0x90);
    u64 r = F<u64>(gl, 0x130);
    if (r != 0) return r;
    ThrowInvalidArgument(GB_GP(const char, 0x140bf8538));
}

// 0x14024f9e0
u64 LogStringInvoker(void* /*closure*/, const StrRaw* s) {
    return sub_140305160(GB_GP(const char, 0x140bf855e), s->p);
}

// 0x14024f9f0: previous surface tile (vector of 0xf8-byte records).
u8* PreviousSurfaceTile(void* const* closure) {
    u32 n = F<u32>(closure[0], 0x13a4);
    if (n == 0) return nullptr;
    const u8* v = static_cast<const u8*>(closure[1]);
    u8* begin = F<u8* const>(v, 0x68);
    u8* end = F<u8* const>(v, 0x70);
    u64 size = static_cast<u64>((end - begin) >> 3) * 0xef7bdef7bdef7bdfull;
    if (size < n) ThrowOutOfRange(GB_GP(const char, 0x140bf8568));
    return begin + static_cast<u64>(static_cast<u32>(n - 1)) * 0xf8;
}

// 0x14024faa0
void FillScreenBlack(void* /*closure*/) {
    sub_1405c51a0(0xffffffffu, 0.0f, 0.0f, static_cast<float>(*GB_G(i32*, 0x140d099a0)),
                  static_cast<float>(*GB_G(i32*, 0x140d099b0)));
}

// 0x14024fae0 / b20 / b60
void FillScreenBackground(void* /*closure*/) {
    sub_1405c51a0(0x29414fffu, 0.0f, 0.0f, static_cast<float>(*GB_G(i32*, 0x140d099a0)),
                  static_cast<float>(*GB_G(i32*, 0x140d099b0)));
}

// 0x14024fba0: "Entering world" message handler.
u64 EnteringWorldInvoker(void* const* closure, StrRaw* msg) {
    if (msg->size == 14) {
        u64 a;
        u64 b;
        std::memcpy(&a, msg->p, 8);
        std::memcpy(&b, msg->p + 6, 8);
        if (a == 0x676e697265746e45ull && b == 0x646c726f7720676eull) {
            ++*static_cast<i32*>(closure[0]);
            return sub_14018c3c0(closure[1], msg);
        }
    }
    ThrowLogicError(GB_GP(const char, 0x140bf859f));
}

// 0x14024fc30
u64 ForwardField80B(void* const* closure, const u8* arg) {
    return sub_1407e2460(closure[0], F<void* const>(arg, 0x80));
}

// 0x14024fc40 / 50 / 60
u64 ForwardFlagF2FB0(void* const* closure, void* arg, const u8* flag) {
    return sub_1401f2fb0(closure[0], arg, *flag, 0);
}

// 0x14024fd00
u64 ForwardFlagF2710(void* const* closure, void* arg, const u8* flag) {
    return sub_1401f2710(closure[0], arg, *flag, 0);
}

// 0x14024fc70 / ca0 / cd0: glClearColor(0,0,0,1); glClear(GL_COLOR_BUFFER_BIT)
void ClearScreen(void* /*closure*/) {
    using ClearColorFn = void (*)(float, float, float, float);
    using ClearFn = void (*)(u32);
    GB_G(ClearColorFn, 0x140df4da8)(0.0f, 0.0f, 0.0f, 1.0f);
    GB_G(ClearFn, 0x140df4da0)(0x4000);
}

// Calls sub_140001e00 on the callback temporary if sub_14077abe0 throws.
struct Callbacks3Guard {
    Callbacks3* c;
    bool armed;
    ~Callbacks3Guard() {
        if (armed) sub_140001e00(c);
    }
};

// ---------------------------------------------------------------------------
// 0x14024fd10: tile event spawn lambda.
void TileEventSpawnInvoker(void* const* closure, void* /*unused*/, const i32* type_p, const float* pa,
                           const float* pb, const float* pc, const float* pd, const float* pe,
                           const i32* pf) {
    i32 type = *type_p;
    float a = *pa;
    u8* o = static_cast<u8*>(closure[0]);
    i32 f = *pf;
    float e = *pe;
    float d = *pd;
    float c = *pc;
    float b = *pb;
    if (type == 0x2e) ++F<i32>(o, 0x9218);
    else if (type == 0x30) ++F<i32>(o, 0x921c);

    i64 count2f = 0;
    for (u64 off = 0x1f10; off != 0x8f10; off += 0x38)
        if (F<i32>(o, off) == 0x2f) ++count2f;
    i64 count31 = 0;
    for (u64 off = 0x1f10; off != 0x8f10; off += 0x38)
        if (F<i32>(o, off) == 0x31) ++count31;

    if (type == 0x61) ++F<i32>(o, 0x9230);

    Callbacks3 cb{};
    i32 idx;
    {
        Callbacks3Guard g{&cb, true};
        idx = sub_14077abe0(o + 0x1e38, type, a, b, c, d, e, f, &cb, reinterpret_cast<u64>(closure[1]));
        g.armed = false;
    }
    for (int i = 2; i >= 0; --i)
        if (cb.f[i].manager) cb.f[i].manager(&cb.f[i], &cb.f[i], 3);

    if (type == 0x2e) {
        u8* p = static_cast<u8*>(closure[0]);
        u64 n = sub_14077cc00(p + 0x1e38, 0x2f);
        F<i32>(p, 0x9220) += static_cast<i32>(n - static_cast<u64>(count2f));
        return;
    }
    if (type == 0x30) {
        u8* p = static_cast<u8*>(closure[0]);
        u64 n = sub_14077cc00(p + 0x1e38, 0x31);
        F<i32>(p, 0x9224) += static_cast<i32>(n - static_cast<u64>(count31));
        return;
    }
    if (type != 1 || idx < 0) return;
    u8* p = static_cast<u8*>(closure[0]);
    u64 i = static_cast<u32>(idx);
    u8* const* vec = F<u8* const*>(p, 0x1e70);
    u8* elem;
    if (vec != nullptr) {
        u8* begin = vec[0];
        u64 size = static_cast<u64>((vec[1] - begin) >> 3) * 0x6db6db6db6db6db7ull;
        if (i >= size) sub_140b99ad0(GB_GP(const char, 0x140bf85b8), i, size);
        elem = begin + i * 0x38;
    } else {
        if (i > 0x1ff) sub_140b99ad0(GB_GP(const char, 0x140bf8608), i, static_cast<u64>(0x200));
        elem = p + 0x1f10 + i * 0x38;
    }
    F<u8>(elem, 0x35) = 1;
    ++F<i32>(p, 0x9120);
}

// 0x140250150: tree fruit count (byte 5 of the extra data of a tree tile).
u32 TreeFruitCount(void* /*closure*/, const u8* tile) {
    if (tile[0x1c] != 4) ThrowLogicError(GB_GP(const char, 0x140bf8640));
    const u8* begin = F<const u8* const>(tile, 0xa8);
    i64 n = F<const u8* const>(tile, 0xb0) - begin;
    if (n <= 5) sub_140b99ad0(GB_GP(const char, 0x140bf85b8), static_cast<u64>(5), n);
    return begin[5];
}

// 0x1402501e0
u64 GameLogicLookupU16(void* const* closure, const u16* a, const u8* b) {
    u8* o = static_cast<u8*>(closure[0]);
    u32 av = *a;
    void* c1 = closure[1];
    u32 bv = *b;
    void* gl = F<void*>(o, 0x1900);
    return sub_14035cbb0(gl, sub_1402c4840(c1, av, bv));
}

// 0x140250210
u32 GameLogicLookupU32(void* const* closure, const u32* a, const u8* b) {
    u8* o = static_cast<u8*>(closure[0]);
    u32 bv = *b;
    u32 av = *a;
    void* c1 = closure[1];
    void* gl = F<void*>(o, 0x1900);
    return static_cast<u32>(sub_14035cbb0(gl, sub_1402c4840(c1, av, bv)));
}

}  // namespace gt::world

GB_HOOK(0x14024e4c0, gt::world::WorldRendererMusicInvoker)
GB_HOOK(0x14024e8d0, gt::world::WorldStatsEventInvoker)
GB_HOOK(0x14024f200, gt::world::SfxVolumeInvoker)
GB_HOOK(0x14024f2e0, gt::world::PlayAudioInvoker)
GB_HOOK(0x14024f4a0, gt::world::ForwardCapturedPos)
GB_HOOK(0x14024f4c0, gt::world::ForwardXY)
GB_HOOK(0x14024f4e0, gt::world::ForwardXY)
GB_HOOK(0x14024f500, gt::world::ForwardXY)
GB_HOOK(0x14024f520, gt::world::ForwardCapturedPos)
GB_HOOK(0x14024f540, gt::world::ForwardXY)
GB_HOOK(0x14024f560, gt::world::ForwardXY)
GB_HOOK(0x14024f580, gt::world::ForwardXY)
GB_HOOK(0x14024f5a0, gt::world::ForwardPair)
GB_HOOK(0x14024f5b0, gt::world::MusicSequencerTick)
GB_HOOK(0x14024f850, gt::world::ForwardField80)
GB_HOOK(0x14024f870, gt::world::ForwardField80)
GB_HOOK(0x14024f890, gt::world::ForwardField80)
GB_HOOK(0x14024f8b0, gt::world::ForwardField80)
GB_HOOK(0x14024f8d0, gt::world::ForwardField80)
GB_HOOK(0x14024f8f0, gt::world::ForwardCaptureRefs)
GB_HOOK(0x14024f930, gt::world::SyncGameLogicSettings)
GB_HOOK(0x14024f9e0, gt::world::LogStringInvoker)
GB_HOOK(0x14024f9f0, gt::world::PreviousSurfaceTile)
GB_HOOK(0x14024faa0, gt::world::FillScreenBlack)
GB_HOOK(0x14024fae0, gt::world::FillScreenBackground)
GB_HOOK(0x14024fb20, gt::world::FillScreenBackground)
GB_HOOK(0x14024fb60, gt::world::FillScreenBackground)
GB_HOOK(0x14024fba0, gt::world::EnteringWorldInvoker)
GB_HOOK(0x14024fc30, gt::world::ForwardField80B)
GB_HOOK(0x14024fc40, gt::world::ForwardFlagF2FB0)
GB_HOOK(0x14024fc50, gt::world::ForwardFlagF2FB0)
GB_HOOK(0x14024fc60, gt::world::ForwardFlagF2FB0)
GB_HOOK(0x14024fc70, gt::world::ClearScreen)
GB_HOOK(0x14024fca0, gt::world::ClearScreen)
GB_HOOK(0x14024fcd0, gt::world::ClearScreen)
GB_HOOK(0x14024fd00, gt::world::ForwardFlagF2710)
GB_HOOK(0x14024fd10, gt::world::TileEventSpawnInvoker)
GB_HOOK(0x140250150, gt::world::TreeFruitCount)
GB_HOOK(0x1402501e0, gt::world::GameLogicLookupU16)
GB_HOOK(0x140250210, gt::world::GameLogicLookupU32)
