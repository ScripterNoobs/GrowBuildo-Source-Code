// Batch gt-0125 (index 124), part 2: the large functions of the batch.
// Translated from out/base.exe disassembly (objdump -M intel) cross-checked
// with the ida-full Hex-Rays output.  Objects are opaque; fields are reached
// with GB_FIELD at the observed offsets.
//  * std::function (GCC layout, 0x20 bytes): +0x00 functor storage,
//    +0x10 _M_manager(dst, src, op) (op 3 == destroy), +0x18 _M_invoker.
//  * std::__cxx11::string (0x20 bytes): +0 ptr, +8 len, +0x10 SSO / capacity.
//  * Owner object: std::map<int, Avatar*> at +0x1b18 (node value +0x28).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* e);                                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);   // __cxa_throw
void sub_140aa5ba0(void* self, const char* msg);                  // std::logic_error(const char*)
void sub_140aa5e20(void* self);                                   // ~logic_error
void sub_140ac6080(void* self, const char* msg);                  // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                                   // ~invalid_argument
[[noreturn]] void sub_140b99a80(const char* what);                // std::__throw_out_of_range
[[noreturn]] void sub_140b99a30(const char* what);                // std::__throw_length_error
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t n1, const char* s,
                    std::uint64_t n2);                            // string::_M_replace
void* sub_140ad2390(void* str, const char* s, std::uint64_t n);   // string::_M_append
void sub_140075c40(void* out, const char* s, void* alloc);        // string(const char*, const alloc&)
void sub_140001520(void* out, std::int32_t v);                    // std::to_string(int)
void sub_140001770(void* out, std::uint32_t v);                   // std::to_string(unsigned)
void sub_140077ea0(void* out, void* lhs, void* rhs);              // operator+(string&&, string&&)

// original code
std::int64_t sub_1401c5b70(void* a, void* b, void* c);
std::uint32_t sub_14073e870(const void* p);
void sub_14073e880(void* p, std::uint32_t v);
void sub_14035edf0(void* a, void* handlers);
void sub_14078e8c0(void* a, void* handlers);
void sub_14078edf0(void* a, void* b);
void sub_1407c9140(void* a, void* b, void* handlers);
void sub_140790f70(void* a);
std::uint64_t sub_140219e30(void* handlers);
std::int32_t sub_1407ca770(void* a, std::int32_t id);
void sub_1402822b0(void* out_pair, void* tree, void* hint, std::uint32_t key);  // _M_get_insert_hint_unique_pos
void sub_140aecde0(bool left, void* z, void* p, void* header);                   // _Rb_tree_insert_and_rebalance
void sub_140408940(void* out_fns5);
void sub_1401bc670(void* fns5);
void sub_1404089f0(void* state, void* entries, void* ctx);
void sub_1407907d0(void* av);
void* sub_1402520d0(void* map, void* hint, void* key_tuple);                    // _M_emplace_hint_unique
void sub_140305160(const char* fmt, ...);
void sub_140622750(void* entry);
void sub_1400949b0(void* root);
void sub_1400057b0(void* ctrl);                                                  // _Sp_counted_base::_M_release
// silkworm label (0x140217110)
void sub_14075c3c0(void* out_label_ctx, void* item);
void* sub_14027d9a0(void* fn, void* item);
void* sub_140832ed0(void* fn, void* item);
void sub_1407953a0(void* extra, void* fn);
void sub_1407cb5f0(void* item, void* label_ctx);
void sub_1401d0260(void* label_ctx);
void sub_140085a30(void* out, const char* lhs, const void* rhs);  // operator+(const char*, const string&)
void* sub_140ad0ee0(void* str, const char* s);                    // string::append(const char*)
void sub_140ad27c0(void* dst, void* src);                         // string(string&&)
void sub_140acf650(void* str);                                    // string::_M_dispose
}

namespace gt::avatar {
namespace {

using Manager = std::uint64_t (*)(void* dst, void* src, int op);
using InvI32 = std::int32_t (*)(void*);
using InvPtr = void* (*)(void*);
using InvPI32 = std::int32_t* (*)(void*);
using InvV2 = void (*)(void*, void*);
using InvV3 = void (*)(void*, void*, void*);

struct Fn {
    void* store[2];
    Manager mgr;
    void* inv;
};
static_assert(sizeof(Fn) == 0x20);

struct Str {
    char* p;
    std::uint64_t len;
    union {
        char buf[16];
        std::uint64_t cap;
    };
};
static_assert(sizeof(Str) == 0x20);

inline void StrDestroyInline(Str* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}
struct StrGuard {
    Str* s;
    ~StrGuard() { StrDestroyInline(s); }
};

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

[[noreturn]] void ThrowLogicError(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140aa5ba0(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

[[noreturn]] void ThrowInvalidArgument(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140ac6080(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// basic_string move construction as inlined by the original: the SSO case
// copies (len + 1) & 0x3f bytes, the source is reset to an empty SSO string.
inline void MoveStr(Str* dst, Str* src) {
    dst->p = dst->buf;
    if (src->p == src->buf) {
        std::uint32_t n = static_cast<std::uint32_t>(src->len + 1) & 0x3f;
        for (std::uint32_t i = 0; i < n; ++i) dst->buf[i] = src->buf[i];
    } else {
        dst->p = src->p;
        dst->cap = src->cap;
    }
    dst->len = src->len;
    src->p = src->buf;
    src->buf[0] = 0;
    src->len = 0;
}

inline void CheckAppend(const Str* s, std::uint64_t n) {
    if (0x7ffffffffffffffeULL - s->len < n) sub_140b99a30(GB_GP(const char, 0x140bf3e4b));
}

// std::map<int, T>::find on a red-black tree header (root +8, node: left
// +0x10, right +0x18, key +0x20); nullptr when absent.
inline char* FindInt(char* hdr, std::int32_t key) {
    char* y = hdr;
    char* x = GB_FIELD(char*, hdr, 0x8);
    while (x != nullptr) {
        if (key > GB_FIELD(std::int32_t, x, 0x20)) {
            x = GB_FIELD(char*, x, 0x18);
        } else {
            y = x;
            x = GB_FIELD(char*, x, 0x10);
        }
    }
    if (y == hdr || key < GB_FIELD(std::int32_t, y, 0x20)) return nullptr;
    return y;
}

}  // namespace

// 0x140218d80: contact-death tick of a world object (respawn spike).
// owner (rcx) has std::map<int, Avatar*> at +0x1b18; obj+0x20 is the key.
// hooks (stack arg 6) is a pack of std::functions at +0x00 .. +0xa0.
std::uint32_t ContactDeathTick(char* owner, char* obj, void* a3, void* a4,
                               std::uint8_t* tile, char* hooks) {
    sub_1401c5b70(owner, a3, a4);
    char* node = nullptr;
    if (GB_FIELD(char*, owner, 0x1b20) != nullptr)
        node = FindInt(owner + 0x1b18, GB_FIELD(std::int32_t, obj, 0x20));
    if (node == nullptr) sub_140b99a80(GB_GP(const char, 0x140bf3de0));  // "map::at"
    char* state = GB_FIELD(char*, GB_FIELD(char*, node, 0x28), 0x12b8);
    GB_FIELD(std::uint32_t, state, 0x100) = GB_FIELD(std::uint32_t, obj, 0x2e8);

    // hooks->fn0 = lambda{obj, a3, a4, owner} (heap functor)
    {
        Fn* f0 = reinterpret_cast<Fn*>(hooks);
        Fn tmp;
        tmp.store[1] = nullptr;
        tmp.mgr = nullptr;
        void** cap = static_cast<void**>(sub_140af2030(0x20));
        void* old_s0 = f0->store[0];
        void* old_s1 = f0->store[1];
        tmp.store[0] = cap;
        cap[0] = obj;
        f0->store[0] = cap;
        f0->store[1] = nullptr;
        Manager old_mgr = f0->mgr;
        void* old_inv = f0->inv;
        cap[1] = a3;
        cap[2] = a4;
        cap[3] = owner;
        tmp.mgr = old_mgr;
        tmp.inv = old_inv;
        tmp.store[0] = old_s0;
        tmp.store[1] = old_s1;
        f0->mgr = GB_G(Manager, 0x140bf4c30);
        f0->inv = reinterpret_cast<void*>(GB_GP(char, 0x140280f60));
        if (old_mgr != nullptr) old_mgr(&tmp, &tmp, 3);
    }

    if (sub_14073e870(state + 0x100) == 0) {
        sub_14073e880(state + 0x100, 2);
        if (GB_FIELD(Manager, hooks, 0x10) == nullptr)
            ThrowInvalidArgument(GB_GP(const char, 0x140bf3de8));  // "Contact killed owner unavailable"
        GB_FIELD(InvV2, hooks, 0x18)(hooks, state);

        char alloc;
        Str msg;
        if (tile != nullptr && *reinterpret_cast<std::uint16_t*>(tile + 0x14) == 0x149a) {
            if (GB_FIELD(Manager, hooks, 0x30) == nullptr)
                ThrowInvalidArgument(GB_GP(const char, 0x140bf3e20));  // "Tile death BaseApp tick unavailable"
            std::int32_t v = GB_FIELD(InvI32, hooks, 0x38)(hooks + 0x20);
            *reinterpret_cast<std::int32_t*>(tile + 0xe0) = v;
        }
        sub_140075c40(&msg, GB_GP(const char, 0x140bf3e09), &alloc);  // "action|respawn_spike\n"
        StrGuard g_msg{&msg};
        if (tile != nullptr) {
            Str ys;
            sub_140001520(&ys, static_cast<std::int32_t>(tile[1]));
            StrGuard g_ys{&ys};
            Str xs;
            sub_140001770(&xs, tile[0]);
            StrGuard g_xs{&xs};
            Str* r = static_cast<Str*>(sub_140acf670(&xs, 0, 0, GB_GP(const char, 0x140bf3e44), 6));  // "tileX|"
            Str s1;
            MoveStr(&s1, r);
            StrGuard g_s1{&s1};
            CheckAppend(&s1, 7);
            r = static_cast<Str*>(sub_140ad2390(&s1, GB_GP(const char, 0x140bf3e60), 7));  // "\ntileY|"
            Str s2;
            MoveStr(&s2, r);
            StrGuard g_s2{&s2};
            Str s3;
            sub_140077ea0(&s3, &s2, &ys);
            StrGuard g_s3{&s3};
            if (s3.len == 0x7ffffffffffffffeULL) sub_140b99a30(GB_GP(const char, 0x140bf3e4b));
            r = static_cast<Str*>(sub_140ad2390(&s3, GB_GP(const char, 0x140bf3e68), 1));  // "\n"
            Str s4;
            MoveStr(&s4, r);
            StrGuard g_s4{&s4};
            CheckAppend(&msg, s4.len);
            sub_140ad2390(&msg, s4.p, s4.len);
        }
        if (GB_FIELD(Manager, hooks, 0x50) == nullptr || GB_FIELD(Manager, hooks, 0x70) == nullptr)
            ThrowInvalidArgument(GB_GP(const char, 0x140bf3e70));  // "Contact death transport unavailable"
        void* conn = GB_FIELD(InvPtr, hooks, 0x58)(hooks + 0x40);
        if (GB_FIELD(Manager, hooks, 0x70) == nullptr) sub_140b99cb0();
        GB_FIELD(InvV3, hooks, 0x78)(hooks + 0x60, &msg, &conn);
        if (GB_FIELD(Manager, hooks, 0x90) == nullptr)
            ThrowInvalidArgument(GB_GP(const char, 0x140bf3e98));  // "Contact reply owner unavailable"
        std::int32_t* reply = GB_FIELD(InvPI32, hooks, 0x98)(hooks + 0x80);
        if (*reply == 0) {
            if (GB_FIELD(Manager, hooks, 0xb0) == nullptr)
                ThrowInvalidArgument(GB_GP(const char, 0x140bf3eb8));  // "reply timing owner unavailable"
            *reply = GB_FIELD(InvI32, hooks, 0xb8)(hooks + 0xa0);
        }
    }
    std::uint32_t v = GB_FIELD(std::uint32_t, state, 0x100);
    GB_FIELD(std::uint32_t, obj, 0x2e8) = v;
    return v;
}

// 0x14021a180: build the 0x530-byte handler pack (destroyed by 0x140219e30)
// for the avatar `key` and run the pet battle renderer update.
std::uint64_t PetBattleRendererUpdate(char* owner, std::int32_t key, void** pair) {
    char* node = nullptr;
    if (GB_FIELD(char*, owner, 0x1b20) != nullptr) node = FindInt(owner + 0x1b18, key);
    char* r = (node != nullptr) ? GB_FIELD(char*, owner, 0x1900) : nullptr;
    if (r == nullptr || pair[0] != GB_FIELD(void*, r, 0x120) || pair[1] != GB_FIELD(void*, r, 0x128))
        ThrowLogicError(GB_GP(const char, 0x140bf3f00));  // "pet battle renderer owner unavailable"
    char* av = GB_FIELD(char*, node, 0x28);

    alignas(16) char h[0x530];
    std::memset(h, 0, sizeof(h));
    // four empty std::map headers (color 0, root 0, leftmost = rightmost = header, count 0)
    static constexpr std::uintptr_t kMaps[4] = {0x210, 0x240, 0x2f0, 0x4e0};
    for (std::uintptr_t off : kMaps) {
        GB_FIELD(void*, h, off + 0x10) = h + off;
        GB_FIELD(void*, h, off + 0x18) = h + off;
    }
    struct Guard {
        char* h;
        bool armed;
        ~Guard() {
            if (armed) sub_140219e30(h);
        }
    } guard{h, true};

    sub_14035edf0(r, h);
    GB_FIELD(std::uint32_t, h, 0) = GB_FIELD(std::uint32_t, av, 0x15c8);
    sub_14078e8c0(av, h);
    sub_14078edf0(av, h + 0x208);
    {
        Fn* f = reinterpret_cast<Fn*>(h + 0x458);
        Fn tmp;
        void* s0 = f->store[0];
        void* s1 = f->store[1];
        f->store[0] = owner;
        f->store[1] = nullptr;
        Manager old_mgr = f->mgr;
        tmp.store[0] = s0;
        tmp.store[1] = s1;
        tmp.mgr = old_mgr;
        tmp.inv = f->inv;
        f->mgr = GB_G(Manager, 0x140bf4c50);
        f->inv = reinterpret_cast<void*>(GB_GP(char, 0x14027e250));
        if (old_mgr != nullptr) old_mgr(&tmp, &tmp, 3);
    }
    sub_1407c9140(av + 0x1520, av + 0x1550, h);
    sub_140790f70(av);
    guard.armed = false;
    return sub_140219e30(h);
}

// 0x140217110: silkworm label text for an item (hidden std::string result).
// L (0x88 bytes, built by 0x14075c3c0): +0x08 type byte, std::strings at
// +0x10/+0x30/+0x50, a byte vector at +0x70.
Str* SilkwormLabel(Str* result, char* item) {
    alignas(16) char lctx[0x88];
    sub_14075c3c0(lctx, item);
    struct LGuard {
        char* l;
        bool armed;
        ~LGuard() {
            if (armed) sub_1401d0260(l);
        }
    } g_l{lctx, true};

    Fn fn1;  // extra lookup, captures &lctx
    fn1.store[0] = lctx;
    fn1.store[1] = nullptr;
    fn1.mgr = GB_G(Manager, 0x140bf3da8);
    fn1.inv = reinterpret_cast<void*>(GB_GP(char, 0x14027d9a0));
    Fn fn2;  // timer dereference
    fn2.store[0] = nullptr;
    fn2.store[1] = nullptr;
    fn2.mgr = GB_G(Manager, 0x140bf3db0);
    fn2.inv = reinterpret_cast<void*>(GB_GP(char, 0x140285e00));
    struct FnGuard {
        Fn* a;
        Fn* b;
        ~FnGuard() {
            if (b->mgr != nullptr) b->mgr(b, b, 3);
            if (a->mgr != nullptr) a->mgr(a, a, 3);
        }
    } g_fn{&fn1, &fn2};

    using ExtraFn = char* (*)(void*, void*);
    auto call1 = [&]() -> char* {
        if (fn1.mgr == nullptr) sub_140b99cb0();
        char* e = reinterpret_cast<ExtraFn>(fn1.inv)(&fn1, item);
        if (e == nullptr) ThrowLogicError(GB_GP(const char, 0x140bf21f8));  // "silkworm label extra invalidated"
        return e;
    };
    auto get = [&]() -> char* { return static_cast<char*>(sub_140832ed0(&fn1, item)); };
    auto timer = [&](char* e) {
        sub_1407953a0(e, &fn2);
        if (GB_FIELD(std::uint8_t, e, 0x95) == 0)
            ThrowInvalidArgument(GB_GP(const char, 0x140bf2248));  // "Original Tamagotchi timer dereference unavailable"
    };

    char alloc;
    if (*reinterpret_cast<std::uint16_t*>(item + 0x14) == 0 || sub_14027d9a0(&fn1, item) == nullptr) {
        sub_140075c40(result, GB_GP(const char, 0x140bf21f0), &alloc);  // "Blank"
    } else {
        char* e0 = static_cast<char*>(sub_14027d9a0(&fn1, item));
        if (e0 == nullptr) ThrowLogicError(GB_GP(const char, 0x140bf21f8));
        Str s;
        {
            Str t;
            sub_140085a30(&t, GB_GP(const char, 0x140bf2219), e0 + 0x10);  // "`7" + name
            struct TGuard {
                Str* t;
                ~TGuard() { StrDestroyInline(t); }
            } g_t{&t};
            if (t.len + 0x8000000000000010ULL <= 0xe) sub_140b99a30(GB_GP(const char, 0x140bf221c));
            Str* r = static_cast<Str*>(sub_140ad2390(&t, GB_GP(const char, 0x140bf2231), 15));  // " the Silkworm``"
            s.p = s.buf;
            if (r->p == r->buf) {
                std::uint32_t n = static_cast<std::uint32_t>(r->len + 1) & 0x3f;
                for (std::uint32_t i = 0; i < n; ++i) s.buf[i] = r->buf[i];
            } else {
                s.p = r->p;
                s.cap = r->cap;
            }
            s.len = r->len;
            r->p = r->buf;
            r->buf[0] = 0;
            r->len = 0;
        }
        struct SGuard {
            Str* s;
            bool armed;
            ~SGuard() {
                if (armed) StrDestroyInline(s);
            }
        } g_s{&s, true};

        char* e = call1();
        if ((GB_FIELD(std::uint8_t, e, 0x9) & 1) == 0) {
            e = call1();
            if (GB_FIELD(std::uint8_t, e, 0x8) == 0x1f) {
                timer(e);
                if (GB_FIELD(std::uint32_t, e, 0xa4) != 0) {
                    sub_140ad0ee0(&s, GB_GP(const char, 0x140bf227a));  // "\n`2Feeling ill.``"
                    goto punch_check;
                }
            }
            e = get();
            if (GB_FIELD(std::uint8_t, e, 0x8) == 0x1f) {
                timer(e);
                if (GB_FIELD(std::uint32_t, e, 0x98) > 0xa8bf) {
                    e = get();
                    if (GB_FIELD(std::uint8_t, e, 0x8) == 0x1f) {
                        timer(e);
                        if (GB_FIELD(std::uint32_t, e, 0x9c) > 0xa8bf) {
                            e = get();
                            if (GB_FIELD(std::uint8_t, e, 0x8) == 0x1f) {
                                timer(e);
                                if (GB_FIELD(std::uint32_t, e, 0x98) > 0x3f47f) {
                                    sub_140ad0ee0(&s, GB_GP(const char, 0x140bf22a7));  // "\n`5Stuffed full!``"
                                    goto punch_check;
                                }
                            }
                            e = call1();
                            if (GB_FIELD(std::uint8_t, e, 0x8) == 0x1f) {
                                timer(e);
                                if (GB_FIELD(std::uint32_t, e, 0x9c) > 0x3f47f)
                                    sub_140ad0ee0(&s, GB_GP(const char, 0x140bf22ba));  // "\n`1Bloated!``"
                            }
                            goto punch_check;
                        }
                    }
                    sub_140ad0ee0(&s, GB_GP(const char, 0x140bf2299));  // "\n`1Thirsty!``"
                    goto punch_check;
                }
            }
            sub_140ad0ee0(&s, GB_GP(const char, 0x140bf228c));  // "\n`5Hungry!``"
        punch_check:
            e = get();
            if (GB_FIELD(std::int32_t, e, 0x90) > 0x1517f)
                sub_140ad0ee0(&s, GB_GP(const char, 0x140bf22c8));  // "\n`9(Punch to collect silk)``"
        } else {
            sub_140ad0ee0(&s, GB_GP(const char, 0x140bf22e5));  // "\n`7R.I.P.``"
            e = get();
            sub_1407953a0(e, &fn2);
            {
                Str s60, s80, sa0;
                sub_140001770(&s60, GB_FIELD(std::uint32_t, e, 0x8c) / 86400u);
                struct D {
                    Str* s;
                    ~D() { sub_140acf650(s); }
                };
                D d60{&s60};
                void* r = sub_140acf670(&s60, 0, 0, GB_GP(const char, 0x140bf22f1), 11);  // "\n`7Died at "
                sub_140ad27c0(&s80, r);
                D d80{&s80};
                r = sub_140ad0ee0(&s80, GB_GP(const char, 0x140bf22fd));  // " days of "
                sub_140ad27c0(&sa0, r);
                D da0{&sa0};
                if (0x7ffffffffffffffeULL - s.len < sa0.len) sub_140b99a30(GB_GP(const char, 0x140bf221c));
                sub_140ad2390(&s, sa0.p, sa0.len);
            }
            e = get();
            sub_1407953a0(e, &fn2);
            if (GB_FIELD(std::uint32_t, e, 0x8c) > 0x1a5dff) {
                sub_140ad0ee0(&s, GB_GP(const char, 0x140bf2307));  // "old age.``"
                goto done;
            }
            e = get();
            if (GB_FIELD(std::uint8_t, e, 0x8) == 0x1f) {
                timer(e);
                if (GB_FIELD(std::uint32_t, e, 0x98) != 0) {
                    e = get();
                    if (GB_FIELD(std::uint8_t, e, 0x8) == 0x1f) {
                        timer(e);
                        if (GB_FIELD(std::uint32_t, e, 0x9c) != 0) {
                            sub_140ad0ee0(&s, GB_GP(const char, 0x140bf2312));  // "illness.``"
                            goto done;
                        }
                    }
                }
            }
            e = get();
            bool starve_check;
            if (GB_FIELD(std::uint8_t, e, 0x8) == 0x1f) {
                timer(e);
                starve_check = GB_FIELD(std::uint32_t, e, 0x9c) != 0;
            } else {
                starve_check = false;
            }
            if (!starve_check) {
                e = get();
                if (GB_FIELD(std::uint8_t, e, 0x8) == 0x1f) {
                    timer(e);
                    starve_check = GB_FIELD(std::uint32_t, e, 0x98) != 0;
                }
                if (!starve_check) {
                    sub_140ad0ee0(&s, GB_GP(const char, 0x140bf231d));  // "neglect.``"
                    goto done;
                }
            }
            e = get();
            if (GB_FIELD(std::uint8_t, e, 0x8) == 0x1f) {
                timer(e);
                if (GB_FIELD(std::uint32_t, e, 0x9c) != 0) {
                    sub_140ad0ee0(&s, GB_GP(const char, 0x140bf2332));  // "starvation.``"
                    goto done;
                }
            }
            sub_140ad0ee0(&s, GB_GP(const char, 0x140bf2328));  // "thirst.``"
        }
    done:
        // move s into the result (s is not destroyed afterwards)
        result->p = result->buf;
        if (s.p == s.buf) {
            std::memcpy(result->buf, s.buf, static_cast<std::uint32_t>(s.len + 1));
        } else {
            result->p = s.p;
            result->cap = s.cap;
        }
        result->len = s.len;
        g_s.armed = false;
    }
    if (GB_FIELD(std::uint8_t, lctx, 0x8) == 0x1f) sub_1407cb5f0(item, lctx);

    // normal-path destruction: functions (guard), then the inline L dtor
    g_l.armed = false;
    {
        // run function destructors before L, as the original does
        FnGuard* fg = &g_fn;
        if (fg->b->mgr != nullptr) {
            Manager m = fg->b->mgr;
            fg->b->mgr = nullptr;
            m(fg->b, fg->b, 3);
        }
        if (fg->a->mgr != nullptr) {
            Manager m = fg->a->mgr;
            fg->a->mgr = nullptr;
            m(fg->a, fg->a, 3);
        }
    }
    char* vb = GB_FIELD(char*, lctx, 0x70);
    if (vb != nullptr) sub_140af1ff0(vb, static_cast<std::uint64_t>(GB_FIELD(char*, lctx, 0x80) - vb));
    StrDestroyInline(reinterpret_cast<Str*>(lctx + 0x50));
    StrDestroyInline(reinterpret_cast<Str*>(lctx + 0x30));
    StrDestroyInline(reinterpret_cast<Str*>(lctx + 0x10));
    return result;
}

// 0x140217fd0: apply a freeze packet to the spawned actor `net_id`.
// owner (rcx): std::map<int, Avatar*> at +0x1b18, std::map<int, u32> at
// +0x1df0, debug flag at +0x848.  world (rdx): std::map<int, Entry> at +0x148.
std::uint64_t ApplyFreezePacket(char* owner, char* world, std::int32_t net_id, char* pkt) {
    char* ent = nullptr;
    if (GB_FIELD(char*, world, 0x150) != nullptr) ent = FindInt(world + 0x148, net_id);
    if (ent == nullptr) return 0;
    char* node = nullptr;
    if (GB_FIELD(char*, owner, 0x1b20) != nullptr) node = FindInt(owner + 0x1b18, net_id);
    if (node == nullptr) ThrowLogicError(GB_GP(const char, 0x140bf2340));  // "freeze packet lacks spawned actor owner"

    char* av = GB_FIELD(char*, node, 0x28);
    char* ctrl = GB_FIELD(char*, av, 0x12c0);
    char* st = GB_FIELD(char*, av, 0x12b8);
    if (ctrl != nullptr) {
        // shared_ptr copy: _M_add_ref_copy with the overflow trap (ud2)
        if (__atomic_fetch_add(reinterpret_cast<std::int32_t*>(ctrl + 8), 1, __ATOMIC_SEQ_CST) == 0x7fffffff)
            __builtin_trap();
    }
    struct CtrlGuard {
        char* c;
        ~CtrlGuard() {
            if (c != nullptr) sub_1400057b0(c);
        }
    } g_ctrl{ctrl};

    char* state_p = st + 0x100;
    std::uint32_t old_state = sub_14073e870(state_p);
    std::int32_t v60 = GB_FIELD(std::int32_t, pkt, 0x38);
    bool ok = true;
    if (v60 != 0) {
        v60 = GB_FIELD(std::int32_t, pkt, 0x60);
        ok = v60 == 0;
    }
    bool release = (old_state == 2) & ok;
    if (release) GB_FIELD(std::uint64_t, GB_FIELD(char*, av, 0x1488), 0xb4) = 0x3f8000003f800000ULL;
    sub_140790f70(av);

    // ctx (0x1b8 bytes): +0x08 std::map<u32, void*>, +0x30 five std::function,
    // +0xd0 settings block with two std::strings.
    alignas(16) char ctx[0x1b8];
    char* hdr = ctx + 0x8;
    GB_FIELD(std::uint32_t, ctx, 0x8) = 0;
    GB_FIELD(void*, ctx, 0x10) = nullptr;
    GB_FIELD(void*, ctx, 0x18) = hdr;
    GB_FIELD(void*, ctx, 0x20) = hdr;
    GB_FIELD(std::uint64_t, ctx, 0x28) = 0;
    std::memset(ctx + 0x30, 0, 0xa0);
    struct CtxGuard {
        char* c;
        ~CtxGuard() {
            sub_1401bc670(c + 0x30);
            sub_1400949b0(GB_FIELD(void*, c, 0x10));
        }
    } g_ctx{ctx};

    std::int32_t base = sub_1407ca770(GB_FIELD(void*, av, 0x1470), 0x111c);
    void* v12c8 = GB_FIELD(void*, av, 0x12c8);
    if (v12c8 != nullptr) {
        std::uint32_t key = static_cast<std::uint32_t>(base + 0x1600);
        char* y = hdr;
        char* x = GB_FIELD(char*, ctx, 0x10);
        while (x != nullptr) {
            if (GB_FIELD(std::uint32_t, x, 0x20) < key) {
                x = GB_FIELD(char*, x, 0x18);
            } else {
                y = x;
                x = GB_FIELD(char*, x, 0x10);
            }
        }
        char* pos = y;
        if (y == hdr || key < GB_FIELD(std::uint32_t, y, 0x20)) {
            char* z = static_cast<char*>(sub_140af2030(0x30));
            GB_FIELD(void*, z, 0x28) = nullptr;
            GB_FIELD(std::uint32_t, z, 0x20) = key;
            void* res[2];
            sub_1402822b0(res, ctx, y, key);
            char* first = static_cast<char*>(res[0]);
            char* second = static_cast<char*>(res[1]);
            if (second != nullptr) {
                bool left = (second == hdr) || (first != nullptr);
                if (!left) left = key < GB_FIELD(std::uint32_t, second, 0x20);
                sub_140aecde0(left, z, second, hdr);
                GB_FIELD(std::uint64_t, ctx, 0x28) += 1;
                pos = z;
            } else {
                sub_140af1ff0(z, 0x30);
                pos = first;
            }
        }
        GB_FIELD(void*, pos, 0x28) = v12c8;
    }

    // entries buffer: first the 5 std::function result of 0x140408940, later
    // eight 0x48-byte entries (+0 kind, +0x10 value, +0x20 std::string, +0x40).
    alignas(16) char ent_buf[0x240];
    sub_140408940(ent_buf);
    for (int i = 0; i < 5; ++i) {
        Fn* src = reinterpret_cast<Fn*>(ent_buf + 0x20 * i);
        Fn* dst = reinterpret_cast<Fn*>(ctx + 0x30 + 0x20 * i);
        Manager smgr = src->mgr;
        void* sinv = src->inv;
        Fn tmp;
        tmp.store[0] = nullptr;
        tmp.store[1] = nullptr;
        if (smgr != nullptr) {
            tmp.store[0] = src->store[0];
            tmp.store[1] = src->store[1];
            src->mgr = nullptr;
            src->inv = nullptr;
        }
        void* d0 = dst->store[0];
        void* d1 = dst->store[1];
        dst->store[0] = tmp.store[0];
        dst->store[1] = tmp.store[1];
        Manager dmgr = dst->mgr;
        void* dinv = dst->inv;
        tmp.store[0] = d0;
        tmp.store[1] = d1;
        dst->mgr = smgr;
        dst->inv = sinv;
        tmp.mgr = dmgr;
        tmp.inv = dinv;
        if (dmgr != nullptr) dmgr(&tmp, &tmp, 3);
    }
    sub_1401bc670(ent_buf);

    for (int i = 0; i < 8; ++i) {
        char* e = ent_buf + 0x48 * i;
        GB_FIELD(std::uint32_t, e, 0x0) = 0;
        GB_FIELD(char*, e, 0x20) = e + 0x30;
        GB_FIELD(std::uint64_t, e, 0x28) = 0;
        GB_FIELD(char, e, 0x30) = 0;
        GB_FIELD(std::uint64_t, e, 0x40) = 0;
    }
    if (GB_FIELD(std::int32_t, pkt, 0x38) != 0) {
        GB_FIELD(std::uint32_t, ent_buf, 0x0) = 5;
        GB_FIELD(std::int32_t, ent_buf, 0x10) = v60;
    }

    char* s = ctx + 0xd0;  // settings block (0xe8 bytes)
    GB_FIELD(std::uint64_t, s, 0x00) = 0;
    GB_FIELD(char*, s, 0x08) = s + 0x18;
    GB_FIELD(std::uint64_t, s, 0x10) = 0;
    GB_FIELD(char, s, 0x18) = 0;
    GB_FIELD(std::uint64_t, s, 0x28) = 0;
    GB_FIELD(char*, s, 0x30) = s + 0x40;
    GB_FIELD(std::uint64_t, s, 0x38) = 0;
    GB_FIELD(char, s, 0x40) = 0;
    GB_FIELD(std::uint32_t, s, 0x50) = 0;
    GB_FIELD(std::uint16_t, s, 0x54) = 0;
    GB_FIELD(std::uint8_t, s, 0x56) = 0;
    GB_FIELD(std::uint32_t, s, 0x58) = 0;
    GB_FIELD(std::uint64_t, s, 0x5c) = 0;
    std::memset(s + 0x64, 0, 0x10);
    GB_FIELD(std::uint16_t, s, 0x74) = 0;
    std::memset(s + 0x78, 0, 0x20);
    GB_FIELD(std::uint32_t, s, 0x98) = 0;
    GB_FIELD(std::uint32_t, s, 0x9c) = 0;
    GB_FIELD(std::uint32_t, s, 0xa0) = 0;
    GB_FIELD(std::uint32_t, s, 0xa4) = 0;
    GB_FIELD(std::uint32_t, s, 0xa8) = 0xffffffffu;
    GB_FIELD(std::uint32_t, s, 0xac) = 0xffffffffu;
    GB_FIELD(std::uint32_t, s, 0xb0) = 0;
    std::memset(s + 0xb8, 0, 0x20);
    GB_FIELD(std::uint32_t, s, 0xd8) = 0;
    GB_FIELD(std::uint16_t, s, 0xdc) = 0;
    GB_FIELD(std::uint64_t, s, 0xe0) = 0;
    struct EntGuard {
        char* s;
        char* e;
        ~EntGuard() {
            StrDestroyInline(reinterpret_cast<Str*>(s + 0x30));
            StrDestroyInline(reinterpret_cast<Str*>(s + 0x08));
            for (int i = 7; i >= 0; --i) sub_140622750(e + 0x48 * i);
        }
    } g_ent{s, ent_buf};

    sub_1404089f0(st, ent_buf, ctx);
    sub_1407907d0(av);
    GB_FIELD(std::uint32_t, ent, 0x310) = sub_14073e870(state_p);

    if (release) {
        GB_FIELD(std::uint8_t, ent, 0x31c) = 0;
        std::uint32_t cnt = GB_FIELD(std::uint32_t, ent, 0x348) + 1;
        GB_FIELD(std::uint32_t, ent, 0x348) = cnt;
        char* mhdr = owner + 0x1df8;
        char* y = mhdr;
        char* x = GB_FIELD(char*, owner, 0x1e00);
        while (x != nullptr) {
            if (net_id > GB_FIELD(std::int32_t, x, 0x20)) {
                x = GB_FIELD(char*, x, 0x18);
            } else {
                y = x;
                x = GB_FIELD(char*, x, 0x10);
            }
        }
        if (y == mhdr || net_id < GB_FIELD(std::int32_t, y, 0x20)) {
            std::int32_t* key_ref = &net_id;
            y = static_cast<char*>(sub_1402520d0(owner + 0x1df0, y, &key_ref));
        }
        GB_FIELD(std::uint32_t, y, 0x28) = cnt;
        if (sub_14073e870(st + 0xf0) == 0) GB_FIELD(std::uint32_t, ent, 0x2f4) |= sub_14073e870(st + 0xfc);
    }

    if (GB_FIELD(std::uint8_t, owner, 0x848) != 0) {
        std::uint32_t disabled = GB_FIELD(std::uint8_t, st, 0x13a);
        char* r = GB_FIELD(char*, av, 0x1470);
        char* rr = GB_FIELD(char*, r, 0x1200);
        if (rr == nullptr) rr = r;
        std::uint32_t crown = GB_FIELD(std::uint8_t, rr, 0x115c);
        std::uint32_t rstate = GB_FIELD(std::uint8_t, rr, 0xe24);
        std::uint32_t sender = 0;
        char* p = GB_FIELD(char*, av, 0x12c8);
        if (p != nullptr) sender = GB_FIELD(std::uint8_t, p, 0x80);
        std::uint32_t raw_fc = sub_14073e870(st + 0xfc);
        std::uint32_t local = sub_14073e870(st + 0xf0);
        std::uint32_t cur = sub_14073e870(state_p);
        // "Native avatar freeze31e0a4: net%d old%u state%u local%u rawFC%08x ..."
        sub_140305160(GB_GP(const char, 0x140bf2368), net_id, old_state, cur,
                      static_cast<std::uint32_t>(local == 0), raw_fc, sender, rstate, crown, disabled);
    }
    return 1;
}

}  // namespace gt::avatar

GB_HOOK(0x140218d80, gt::avatar::ContactDeathTick)
GB_HOOK(0x140217110, gt::avatar::SilkwormLabel)
GB_HOOK(0x140217fd0, gt::avatar::ApplyFreezePacket)
GB_HOOK(0x14021a180, gt::avatar::PetBattleRendererUpdate)
