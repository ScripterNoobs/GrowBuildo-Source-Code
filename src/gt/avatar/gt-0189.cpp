// Batch gt-0189 (index 188): gt-app functions at 0x140280c60..0x140283cd2.
//
// Contents (identified from the machine code, Hex-Rays output and strings):
//   * std::function _M_invoke instances of NPC / avatar / checkpoint lambdas
//     (captures are reached through the functor storage: storage[0] is either
//     the captured object or a pointer to a capture block),
//   * the NPC state record decoder (0x1402815d0),
//   * the sign-contact text lambda (0x140282590),
//   * libstdc++ red-black tree internals instantiated for several maps:
//     _M_get_insert_hint_unique_pos (int / unsigned keys),
//     _M_get_insert_unique_pos (unsigned / int / string keys),
//     _M_emplace_hint_unique of a 0x378-byte node (0x140282960),
//     _M_copy<_Alloc_node> for six maps with 16-byte values,
//   * std::istreambuf_iterator<char>::equal / _M_get.
//
// Translated from out/cache/text.dis (objdump of out/base.exe) and the ida-full
// Hex-Rays output.  Landing pads are reproduced with RAII / try-catch in the
// original order.  Tree layout (GCC): impl +0x00 compare, +0x08 header
// (color, parent=root +0x10, left=leftmost +0x18, right=rightmost +0x20),
// +0x28 node count; node: color +0x00, parent +0x08, left +0x10, right +0x18,
// value +0x20.  std::function: storage[16] +0x00, manager +0x10, invoker +0x18.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <stdexcept>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

// catch (const std::invalid_argument&) in 0x140281ba0 (LSDA type table entry
// -> typeinfo 0x140ba6c98 "St16invalid_argument").  g++ for mingw emits COMDAT
// typeinfo copies for the std exception classes whose vptrs refer to the
// __cxxabiv1 type_info vtables; these are not symbols of the original image,
// so COMDAT replicas pointing at the ORIGINAL members are provided (identical
// to src/gt/ui/gt-0075.cpp, .linkonce discard keeps one copy).
__asm__(".section .rdata$_ZTVN10__cxxabiv117__class_type_infoE,\"dr\"\n"
        ".linkonce discard\n"
        ".globl _ZTVN10__cxxabiv117__class_type_infoE\n"
        ".p2align 4\n"
        "_ZTVN10__cxxabiv117__class_type_infoE:\n"
        ".quad 0\n"
        ".quad gb_image_base + 0xd0c5d0\n"   // typeinfo for __cxxabiv1::__class_type_info
        ".quad gb_image_base + 0xa26bc0\n"   // ~__class_type_info (D1)
        ".quad gb_image_base + 0xa26b90\n"   // ~__class_type_info (D0)
        ".quad gb_image_base + 0xa847e0\n"   // type_info::__is_pointer_p
        ".quad gb_image_base + 0xa847e0\n"   // type_info::__is_function_p
        ".quad gb_image_base + 0xa293a0\n"   // __do_catch
        ".quad gb_image_base + 0xa29440\n"   // __do_upcast(const __class_type_info*, void**)
        ".quad gb_image_base + 0xa29410\n"   // __do_upcast(..., __upcast_result&)
        ".quad gb_image_base + 0xa294d0\n"   // __do_dyncast
        ".quad gb_image_base + 0xa29550\n"   // __do_find_public_src
        ".text\n");
__asm__(".section .rdata$_ZTVN10__cxxabiv120__si_class_type_infoE,\"dr\"\n"
        ".linkonce discard\n"
        ".globl _ZTVN10__cxxabiv120__si_class_type_infoE\n"
        ".p2align 4\n"
        "_ZTVN10__cxxabiv120__si_class_type_infoE:\n"
        ".quad 0\n"
        ".quad gb_image_base + 0xd0c660\n"   // typeinfo for __cxxabiv1::__si_class_type_info
        ".quad gb_image_base + 0xa26ce0\n"   // ~__si_class_type_info (D1)
        ".quad gb_image_base + 0xa26cb0\n"   // ~__si_class_type_info (D0)
        ".quad gb_image_base + 0xa847e0\n"   // type_info::__is_pointer_p
        ".quad gb_image_base + 0xa847e0\n"   // type_info::__is_function_p
        ".quad gb_image_base + 0xa293a0\n"   // __class_type_info::__do_catch
        ".quad gb_image_base + 0xa29440\n"   // __class_type_info::__do_upcast(..., void**)
        ".quad gb_image_base + 0xa29860\n"   // __do_upcast(..., __upcast_result&)
        ".quad gb_image_base + 0xa298b0\n"   // __do_dyncast
        ".quad gb_image_base + 0xa299c0\n"   // __do_find_public_src
        ".text\n");

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* e);                                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);   // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);                    // std::logic_error(const char*)
void sub_140aa5e20(void* e);                                      // ~logic_error
void sub_140ac6080(void* e, const char* what);                    // std::invalid_argument(const char*)
void sub_140ac61e0(void* e);                                      // ~invalid_argument
void sub_140aa9330(void* e, const char* what);                    // std::out_of_range(const char*)
void sub_140aa9490(void* e);                                      // ~out_of_range
void sub_140abd5c0(void* e, const char* what);                    // std::runtime_error(const char*)
void sub_140abd840(void* e);                                      // ~runtime_error
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call
[[noreturn]] void sub_140b99ad0(const char* fmt, std::uint64_t n, std::uint64_t size);  // __throw_out_of_range_fmt
[[noreturn]] void sub_140b99a30(const char* what);                // std::__throw_length_error
void* sub_140aec260(void* node);                                  // _Rb_tree_increment
void* sub_140aec1b0(void* node);                                  // _Rb_tree_decrement
void sub_140aecde0(bool left, void* node, void* parent, void* header);  // _Rb_tree_insert_and_rebalance
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
void sub_140acf650(void* str);                                    // string::_M_dispose
void sub_140ad2440(void* dst, const void* src);                   // string::_M_assign
void sub_140ad1160(void* str, const char* s);                     // string::assign(const char*)
void sub_1400883a0(void* str, const char* p, std::uint64_t n);    // string::_M_construct(p, p + n)

// original code
std::uint64_t sub_1401ed840(void* self, float x, float y, void* out);
std::uint64_t sub_140821d50(std::uint32_t id, void* obj, void* a3, void* a4);
std::uint64_t sub_14021c0f0(void* a, void* b, std::uint32_t c, void* d, std::uint32_t e);
char* sub_14030d300();                                            // function-local static singleton
std::uint64_t sub_1402197b0(void* a, void* a2, void* a3, void* a4);
std::uint64_t sub_140360740(void* a, void* a2, void* a3, void* a4);
void* sub_140243b20(void* tree, void* hint, void* key_tuple);     // map _M_emplace_hint_unique
void sub_14035caf0(void* a, void* b);
void* sub_1407cda80(void* p);
void* sub_1407ca250(void* p, std::int32_t id);
std::uint64_t sub_1402357f0(void* self, std::uint8_t a2, std::uint8_t a3, std::uint8_t a4, void* a5, void* a6,
                            std::uint32_t a7, std::uint32_t a8, float a9);
void sub_1401c5b70(void* a, void* b, void* c);
void sub_14077bdc0(void* self, std::int32_t id, float a3, float a4, float a5, float a6, float a7,
                   std::int32_t a8, void* fns3, void* fn, void* a11);
void sub_140001e00(void* fns3);                                   // destroys 3 std::function (reverse order)
void sub_140305160(const char* fmt, ...);                         // logger
std::uint64_t sub_1401f2fb0(void* a, void* b, std::uint32_t c, std::uint32_t d);
std::uint64_t sub_1402c4840(void* a, std::uint32_t b, std::uint32_t c, void* a4);
std::uint64_t sub_1405c20c0(void* a1, void* a2, void* a3, void* a4);
std::uint64_t sub_1405d4b90(void* a, std::uint8_t b, void* a3, void* a4);
void* sub_14035d420(void* obj, std::uint32_t id);
void sub_1405e01a0(void* surf, float x, float y, std::uint32_t a4, std::uint32_t a5, const std::uint64_t* a6,
                   std::uint32_t a7, std::uint32_t a8, float a9, const std::uint64_t* a10, std::uint32_t a11,
                   std::uint32_t a12, std::uint64_t a13, void* a14);
std::int32_t sub_14073eba0(void* item, std::int32_t what);
std::uint32_t sub_14073e870(const void* p);                       // returns *(u32*)p
void sub_140835130(void* ret, void* a2, std::uint32_t a3, void* fns);
void sub_14025dad0(void* out_pair, void* tree, void* hint, std::int32_t key);  // _M_get_insert_hint_unique_pos
void sub_1400370c0(void* value);                                  // node value destructor
// red-black subtree erasers (_M_erase) used by the _M_copy catch blocks
void sub_140245420(void* node);
void sub_14009c910(void* node);
void sub_14009cac0(void* node);
void sub_140244a30(void* node);
void sub_140245ac0(void* node);
void sub_140245c70(void* node);
// _M_copy instances (recursive self calls go through the original entries)
void* sub_1402836e0(void* src, void* parent);
void* sub_1402837e0(void* src, void* parent);
void* sub_1402838e0(void* src, void* parent);
void* sub_1402839e0(void* src, void* parent);
void* sub_140283ae0(void* src, void* parent);
void* sub_140283be0(void* src, void* parent);

// functions whose addresses are compared / stored
void sub_1405c0240();
void sub_14018f810();
std::uint64_t sub_14027eb60(void*);
std::uint64_t sub_14024f580(void*);
}

namespace gt::avatar {
namespace {

#define F(T, p, off) GB_FIELD(T, p, off)

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using i32 = std::int32_t;
using u64 = std::uint64_t;
using i64 = std::int64_t;

// layout: std::__cxx11::basic_string<char> (GCC ABI)
struct RawStr {
    char* p;           // +0x00
    u64 len;           // +0x08
    union {
        char buf[16];  // +0x10
        u64 cap;
    };
};
static_assert(offsetof(RawStr, len) == 0x08);
static_assert(offsetof(RawStr, buf) == 0x10);
static_assert(sizeof(RawStr) == 0x20);

using Manager = std::uint64_t (*)(void*, void*, int);

// layout: std::function<...> (libstdc++)
struct RawFn {
    u64 storage[2];  // +0x00
    void* manager;   // +0x10
    void* invoker;   // +0x18
};
static_assert(offsetof(RawFn, manager) == 0x10);
static_assert(sizeof(RawFn) == 0x20);

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

// __cxa_allocate_exception + ctor(const char*) + __cxa_throw; the exception
// object is freed when the constructor throws (original landing pads).
[[noreturn]] void ThrowStd(void (*ctor)(void*, const char*), const char* msg, u64 ti_slot_va, void (*dtor)(void*)) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    ctor(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, ti_slot_va), reinterpret_cast<void*>(dtor));
}
[[noreturn]] inline void ThrowLogicError(const char* msg) {
    ThrowStd(&sub_140aa5ba0, msg, 0x140d06a10, &sub_140aa5e20);
}
[[noreturn]] inline void ThrowInvalidArgument(const char* msg) {
    ThrowStd(&sub_140ac6080, msg, 0x140d06aa0, &sub_140ac61e0);
}
[[noreturn]] inline void ThrowOutOfRange(const char* msg) {
    ThrowStd(&sub_140aa9330, msg, 0x140d06a60, &sub_140aa9490);
}
[[noreturn]] inline void ThrowRuntimeError(const char* msg) {
    ThrowStd(&sub_140abd5c0, msg, 0x140d06a80, &sub_140abd840);
}

// std::string RAII holder: dispose through the original out-of-line member.
struct StrHolder {
    RawStr s;
    bool live = false;
    ~StrHolder() {
        if (live) sub_140acf650(&s);
    }
};

// ---- red-black tree helpers -------------------------------------------------
inline char* Header(char* tree) { return tree + 0x08; }
inline char*& Root(char* tree) { return F(char*, tree, 0x10); }
inline char*& Leftmost(char* tree) { return F(char*, tree, 0x18); }
inline char*& Rightmost(char* tree) { return F(char*, tree, 0x20); }
inline char*& Left(char* n) { return F(char*, n, 0x10); }
inline char*& Right(char* n) { return F(char*, n, 0x18); }
inline char* Dec(char* n) { return static_cast<char*>(sub_140aec1b0(n)); }
inline char* Inc(char* n) { return static_cast<char*>(sub_140aec260(n)); }

// _M_get_insert_unique_pos with a strict-weak "less" between key and node.
// Result: [0] = x (first), [1] = y (second).
template <class KLessN, class NLessK>
void** GetInsertUniquePos(void** result, char* tree, KLessN k_less_n, NLessK n_less_k) {
    char* x = Root(tree);
    char* y = Header(tree);
    bool comp = true;
    while (x != nullptr) {
        y = x;
        comp = k_less_n(x);
        x = comp ? Left(x) : Right(x);
    }
    char* j = y;
    if (comp) {
        if (j == Leftmost(tree)) {
            result[0] = nullptr;
            result[1] = y;
            return result;
        }
        j = Dec(j);
    }
    if (n_less_k(j)) {
        result[0] = nullptr;
        result[1] = y;
        return result;
    }
    result[0] = j;
    result[1] = nullptr;
    return result;
}

// _M_get_insert_hint_unique_pos.
template <class KLessN, class NLessK>
void** GetInsertHintUniquePos(void** result, char* tree, char* pos, KLessN k_less_n, NLessK n_less_k) {
    if (pos == Header(tree)) {
        if (F(u64, tree, 0x28) != 0 && n_less_k(Rightmost(tree))) {
            result[0] = nullptr;
            result[1] = Rightmost(tree);
            return result;
        }
        return GetInsertUniquePos(result, tree, k_less_n, n_less_k);
    }
    if (k_less_n(pos)) {
        if (pos == Leftmost(tree)) {
            result[0] = Leftmost(tree);
            result[1] = Leftmost(tree);
            return result;
        }
        char* before = Dec(pos);
        if (n_less_k(before)) {
            if (Right(before) == nullptr) {
                result[0] = nullptr;
                result[1] = before;
            } else {
                result[0] = pos;
                result[1] = pos;
            }
            return result;
        }
        return GetInsertUniquePos(result, tree, k_less_n, n_less_k);
    }
    if (n_less_k(pos)) {
        if (pos == Rightmost(tree)) {
            result[0] = nullptr;
            result[1] = Rightmost(tree);
            return result;
        }
        char* after = Inc(pos);
        if (k_less_n(after)) {
            if (Right(pos) == nullptr) {
                result[0] = nullptr;
                result[1] = pos;
            } else {
                result[0] = after;
                result[1] = after;
            }
            return result;
        }
        return GetInsertUniquePos(result, tree, k_less_n, n_less_k);
    }
    result[0] = pos;
    result[1] = nullptr;
    return result;
}

// basic_string::compare(data, len) result clamp (_S_compare).
inline int SCompare(i64 d) {
    if (d > 0x7fffffffLL) return 0x7fffffff;
    if (d < -0x80000000LL) return static_cast<int>(-0x7fffffff - 1);
    return static_cast<int>(d);
}
inline int StrCompare(const char* a, u64 alen, const char* b, u64 blen) {
    u64 n = blen <= alen ? blen : alen;
    if (n != 0) {
        int r = std::memcmp(a, b, n);
        if (r != 0) return r;
    }
    return SCompare(static_cast<i64>(alen - blen));
}

// _M_copy<_Alloc_node> for a map with 16-byte values (node size 0x30).
void* CopySubtree(char* x, char* p, void* (*self)(void*, void*), void (*erase)(void*)) {
    char* top = static_cast<char*>(sub_140af2030(0x30));
    std::memcpy(top + 0x20, x + 0x20, 16);
    F(u64, top, 0x18) = 0;
    F(u32, top, 0x00) = F(u32, x, 0x00);
    F(u64, top, 0x10) = 0;
    F(char*, top, 0x08) = p;
    try {
        if (Right(x) != nullptr) Right(top) = static_cast<char*>(self(Right(x), top));
        char* pp = top;
        char* xx = Left(x);
        while (xx != nullptr) {
            char* y = static_cast<char*>(sub_140af2030(0x30));
            std::memcpy(y + 0x20, xx + 0x20, 16);
            F(u64, y, 0x18) = 0;
            F(u64, y, 0x10) = 0;
            F(u32, y, 0x00) = F(u32, xx, 0x00);
            Left(pp) = y;
            F(char*, y, 0x08) = pp;
            if (Right(xx) != nullptr) Right(y) = static_cast<char*>(self(Right(xx), y));
            xx = Left(xx);
            pp = y;
        }
    } catch (...) {
        erase(top);
        throw;
    }
    return top;
}

// std::istreambuf_iterator<char>::_M_at_eof(): _M_sbuf +0x00, _M_c +0x08;
// streambuf gptr +0x10, egptr +0x18, underflow = vtable slot 0x48.
inline bool IstreambufAtEof(char* it) {
    char* sb = F(char*, it, 0x00);
    bool eof = F(i32, it, 0x08) == -1;
    if (eof && sb != nullptr) {
        if (F(u64, sb, 0x10) < F(u64, sb, 0x18)) return false;
        i32 c = GB_VCALL(i32(void*), sb, 0x48)(sb);
        if (c != -1) return false;
        F(char*, it, 0x00) = nullptr;
        return true;
    }
    return eof;
}

}  // namespace

// 0x140280c60: invoker; storage {const char* pos, self}.
u64 Invoke_280c60(char** any, void* /*a2*/, void* a3) {
    char* pos = any[0];
    return sub_1401ed840(any[1], F(float, pos, 0x28), F(float, pos, 0x2c), a3);
}

// 0x140280c80: invoker; storage {self, const char* pos}.
u64 Invoke_280c80(char** any, void* a2) {
    char* pos = any[1];
    return sub_1401ed840(any[0], F(float, pos, 0x28), F(float, pos, 0x2c), a2);
}

// 0x140280ca0: invoker; storage {self}: sub_1401ed840(self, *x, *y, out).
u64 Invoke_280ca0(void** any, const float* x, const float* y, void* out) {
    return sub_1401ed840(any[0], *x, *y, out);
}

// 0x140280cc0: invoker; storage {cap, self}, cap = {obj, const int* id}:
// look the id up in the map at obj+0x148 and pass the node's spawn position.
u64 Invoke_280cc0(char** any, void* /*a2*/, void* a3) {
    char** cap = reinterpret_cast<char**>(any[0]);
    char* obj = cap[0];
    char* x = F(char*, obj, 0x150);
    if (x == nullptr) ThrowLogicError(GB_GP(const char, 0x140c0fa70));  // "NPC action5 avatar lacks native spawn state"
    char* header = obj + 0x148;
    char* y = header;
    i32 key = *reinterpret_cast<const i32*>(cap[1]);
    while (x != nullptr) {
        char* l = Left(x);
        char* r = Right(x);
        if (key > F(i32, x, 0x20)) {
            x = r;
        } else {
            y = x;
            x = l;
        }
    }
    if (header == y || F(i32, y, 0x20) > key) ThrowLogicError(GB_GP(const char, 0x140c0fa70));
    return sub_1401ed840(any[1], F(float, y, 0x50), F(float, y, 0x54), a3);
}


// 0x140280da0 / 0x140280e70 (identical bodies): invoker; storage {owner}:
// foreground item of the tile (item index u16 +0x14) has kind (+0x04) 27.
u64 Invoke_CheckpointItemKind(char** any, const char* tile) {
    char* owner = any[0];
    if (F(void*, owner, 0x100) == nullptr) sub_140b99cb0();
    char* res = reinterpret_cast<char* (*)(void*)>(F(void*, owner, 0x108))(owner + 0xf0);
    char* holder = F(char*, res, 0x08);
    if (holder == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140c0fbf8));  // "Checkpoint item storage unavailable"
    char* begin = F(char*, holder, 0x08);
    u64 size = static_cast<u64>((F(i64, holder, 0x10) - reinterpret_cast<i64>(begin)) >> 3) * 0xaf8af8af8af8af8bULL;
    u64 idx = F(u16, tile, 0x14);
    if (idx >= size) sub_140b99ad0(GB_GP(const char, 0x140c0fa00), idx, size);
    return F(i32, begin + idx * 0x118, 0x04) == 0x1b ? 1 : 0;
}

// 0x140280f40: invoker; storage {obj}: sub_140821d50(*id, obj + 0x258).
u64 Invoke_280f40(char** any, void* /*a2*/, const u16* id, void* a4) {
    return sub_140821d50(*id, any[0] + 0x258, const_cast<u16*>(id), a4);
}

// 0x140280f60: invoker; storage {cap}, cap = {app, b, c, d}.
u64 Invoke_280f60(char*** any, const char* arg) {
    char** cap = *any;
    u32 v = F(u32, arg, 0x100);
    char* app = cap[0];
    F(u32, app, 0x2e8) = v;
    return sub_14021c0f0(cap[3], cap[1], F(u32, app, 0x20), cap[2], 0);
}

// 0x140280fa0: invoker; storage {cap}, cap = {app, const float* a, const float* b}.
// Copies the name, asks the singleton (vtable slot 0x20, skipped when it is the
// default sub_1405c0240) and records the request in the app.
u64 Invoke_280fa0(char*** any, const RawStr* name, const i32* a3, const i32* a4, const i32* a5, const i32* a6) {
    i32 v4 = *a4;
    char** cap = *any;
    i32 v3 = *a3;
    i32 v6 = *a6;
    i32 v5 = *a5;
    char* obj = sub_14030d300();
    const char* src = name->p;
    void* fn = GB_FIELD(void*, *reinterpret_cast<char**>(obj), 0x20);
    StrHolder sh;
    RawStr& s = sh.s;
    s.p = s.buf;
    u64 n = name->len;
    u64 len_out;
    if (n > 0xf) {
        char* d = sub_140ad2550(&s, &n, 0);
        s.p = d;
        s.cap = n;
        if (n == 0) {
            d[0] = src[0];
            len_out = n;
        } else if (n + 1 == 0) {
            len_out = ~0ULL;
        } else {
            std::memcpy(d, src, n + 1);
            len_out = n;
        }
    } else {
        if (n == 0) {
            s.buf[0] = src[0];
        } else {
            std::memcpy(s.buf, src, n + 1);
        }
        len_out = n;
    }
    s.len = len_out;
    sh.live = true;
    u32 r;
    if (fn == reinterpret_cast<void*>(&sub_1405c0240)) {
        r = 0;
    } else {
        r = reinterpret_cast<u32 (*)(void*, RawStr*, int, int, int, int)>(fn)(obj, &s, v3 != 0, v4 != 0, v5 != 0,
                                                                                v6 != 0);
    }
    sh.live = false;
    if (s.p != s.buf) sub_140af1ff0(s.p, s.cap + 1);
    char* app = cap[0];
    float fa = *reinterpret_cast<const float*>(cap[1]);
    F(i32, app, 0x1a4c) += 1;
    F(float, app, 0x1a50) = fa;
    float fb = *reinterpret_cast<const float*>(cap[2]);
    F(u32, app, 0x1a5c) = r;
    F(float, app, 0x1a54) = fb;
    sub_140ad2440(app + 0x1a60, name);
    return r;
}

// 0x140281170: invoker; storage {app}: store the float and forward to the
// singleton (vtable slot 0xa0, skipped when it is the default no-op).
u64 Invoke_281170(char** any, const u32* a2, const float* a3) {
    float f = *a3;
    char* app = any[0];
    u32 v = *a2;
    F(float, app, 0x1a58) = f;
    char* obj = sub_14030d300();
    void* fn = GB_FIELD(void*, *reinterpret_cast<char**>(obj), 0xa0);
    if (fn == reinterpret_cast<void*>(&sub_14018f810)) return reinterpret_cast<u64>(fn);
    return reinterpret_cast<u64 (*)(void*, u32, float)>(fn)(obj, v, f);
}

// 0x1402811e0: invoker; storage {obj}: tail call sub_1402197b0(obj).
u64 Invoke_2811e0(void** any, void* a2, void* a3, void* a4) {
    return sub_1402197b0(any[0], a2, a3, a4);
}

namespace {
// *(u32*)sub_1407ca250(sub_1407cda80(obj + 0x20), id) after sub_14035caf0.
inline u32 NativeTableValue(char** cap, i32 id) {
    char* obj = F(char*, cap[4], 0x1900);
    sub_14035caf0(F(void*, obj, 0x120), F(void*, obj, 0x128));
    void* t = sub_1407cda80(obj + 0x20);
    return *static_cast<const u32*>(sub_1407ca250(t, id));
}
}  // namespace

// 0x140281210: invoker; storage {cap}: per-record counters, then forwards the
// record to the std::function at cap[8].
u64 Invoke_281210(char*** any, char* rec) {
    char** cap = *any;
    char* map = cap[1];
    *reinterpret_cast<i32*>(cap[0]) += 1;
    char* header = map + 0x08;
    char* x = F(char*, map, 0x10);
    char* y = header;
    char* node = nullptr;
    bool need_emplace = true;
    if (x != nullptr) {
        u32 key = F(u32, rec, 0x24);
        while (x != nullptr) {
            char* l = Left(x);
            char* r = Right(x);
            if (F(u32, x, 0x20) < key) {
                x = r;
            } else {
                y = x;
                x = l;
            }
        }
        if (!(header == y || key < F(u32, y, 0x20))) {
            node = y;
            need_emplace = false;
        }
    }
    if (need_emplace) {
        void* keyp = rec + 0x24;
        node = static_cast<char*>(sub_140243b20(map, y, &keyp));
    }
    F(i32, node, 0x24) += 1;
    u64 v = F(u64, rec, 0x00);
    bool hit = false;
    if (v == static_cast<u64>(*reinterpret_cast<const u32*>(cap[2]))) {
        hit = true;
    } else {
        i32 kind = *reinterpret_cast<const i32*>(cap[3]);
        if (kind == 0x6f4) {
            if (static_cast<u64>(NativeTableValue(cap, 0x6c)) == v) {
                hit = true;
            } else {
                u64 v2 = F(u64, rec, 0x00);
                if (static_cast<u64>(NativeTableValue(cap, 0x70)) == v2) {
                    hit = true;
                } else {
                    kind = *reinterpret_cast<const i32*>(cap[3]);
                }
            }
        }
        if (!hit && (kind == 0x10a4 || kind == 0x10c0)) {
            u64 v3 = F(u64, rec, 0x00);
            if (static_cast<u64>(NativeTableValue(cap, 0x88)) == v3) hit = true;
        }
    }
    if (hit) {
        if (static_cast<u8>(F(u32, rec, 0x24)) != 0) *reinterpret_cast<i32*>(cap[5]) += 1;
    }
    if (F(u32, cap[6], 0x08) == F(u32, rec, 0x24)) *reinterpret_cast<i32*>(cap[7]) += 1;
    RawFn* fn = reinterpret_cast<RawFn*>(cap[8]);
    if (fn->manager == nullptr) sub_140b99cb0();
    return reinterpret_cast<u64 (*)(void*, void*)>(fn->invoker)(fn, rec);
}

// 0x140281420: invoker; storage {app}: sub_140360740(app->+0x1900).
u64 Invoke_281420(char** any, void* a2, void* a3, void* a4) {
    return sub_140360740(F(void*, any[0], 0x1900), a2, a3, a4);
}

// 0x140281430: invoker returning std::shared_ptr by value: find the avatar
// whose renderer actor token equals *token and copy its shared_ptr (+0x12b8).
void* Invoke_281430(void* result, char** any, const i32* token) {
    i32 tok = *token;
    char* header = any[0] + 0x1b18;
    char* n = F(char*, header, 0x10);
    if (n != header) {
        for (;;) {
            char* av = F(char*, n, 0x28);
            char* rd = F(char*, av, 0x1470);
            char* r = F(char*, rd, 0x1200);
            if (r == nullptr) r = rd;
            u32 t = static_cast<u32>(F(u16, r, 0x111c)) | (static_cast<u32>(F(u8, r, 0x111e)) << 16) |
                    (static_cast<u32>(F(u8, r, 0x111f)) << 24);
            if (static_cast<u32>(tok) == t) {
                std::memcpy(result, av + 0x12b8, 16);
                char* ctrl = F(char*, av, 0x12c0);
                if (ctrl != nullptr) {
                    i32 old = __atomic_fetch_add(reinterpret_cast<i32*>(ctrl + 8), 1, __ATOMIC_SEQ_CST);
                    if (old == 0x7fffffff) __builtin_trap();
                }
                return result;
            }
            n = Inc(n);
            if (header == n) break;
        }
    }
    ThrowOutOfRange(GB_GP(const char, 0x140c0fc20));  // "native renderer actor token unavailable"
}

// 0x140281530: invoker returning a 24-byte struct: {resource metadata, cap[1], cap[2]}.
void** Invoke_281530(void** result, char*** any) {
    char** cap = *any;
    char* obj = F(char*, cap[0], 0x1900);
    if (F(char*, obj, 0x128) != F(char*, F(char*, obj, 0x120), 0x08))
        ThrowRuntimeError(GB_GP(const char, 0x140c0fc48));  // "avatar resource metadata owner replaced"
    result[0] = sub_1407cda80(obj + 0x20);
    result[1] = cap[1];
    result[2] = cap[2];
    return result;
}

namespace {
// Local std::vector<NpcRecord> buffer of 0x1402815d0; released on unwind.
struct NpcVec {
    char* begin;
    char* end;
    char* cap;
    bool live;
    ~NpcVec() {
        if (live && begin != nullptr) sub_140af1ff0(begin, static_cast<u64>(cap - begin));
    }
};
inline void WriteNpcRecord(char* e, const u8* rec) {
    F(u8, e, 0x00) = rec[1];
    F(u32, e, 0x04) = rec[0];
    std::memcpy(e + 0x08, rec + 0x02, 16);
    std::memcpy(e + 0x18, rec + 0x12, 8);
    std::memcpy(e + 0x20, rec + 0x1a, 4);
    F(u32, e, 0x24) = 0;
    F(u8, e, 0x28) = 0;
}
}  // namespace

// 0x1402815d0: invoker; storage {app}: decode the NPC state list
// (u8 count, then count 30-byte records) into the vector at app+0x120.
void DecodeNpcStates(char** any, void* /*a2*/, const u8* const* bytes) {
    const u8* data = bytes[0];
    char* app = any[0];
    u64 total = reinterpret_cast<u64>(bytes[1]) - reinterpret_cast<u64>(data);
    if (total == 0) ThrowInvalidArgument(GB_GP(const char, 0x140c0fc70));  // "NPC state count is truncated"
    u64 count = data[0];
    if (total < count * 0x1e + 1) ThrowInvalidArgument(GB_GP(const char, 0x140c0fc90));  // "NPC state records are truncated"
    if (count == 0) {
        char* b = F(char*, app, 0x120);
        if (F(char*, app, 0x128) != b) F(char*, app, 0x128) = b;
        return;
    }
    const u8* rec = data + 1;
    u64 bytes0 = count * 0x2c;
    char* nb = static_cast<char*>(sub_140af2030(bytes0));
    NpcVec v{nb, nb, nb + bytes0, true};
    u64 off = 1;
    u64 stop = static_cast<u64>(static_cast<u32>(count - 1)) * 0x1e + 0x1f;
    for (;;) {
        if (total - off <= 0x1d) ThrowInvalidArgument(GB_GP(const char, 0x140c0fcb0));  // "NPC record is truncated"
        if (v.cap != v.end) {
            WriteNpcRecord(v.end, rec);
            v.end += 0x2c;
        } else {
            u64 used = static_cast<u64>(v.cap - v.begin);
            u64 n = static_cast<u64>(static_cast<i64>(used) >> 2) * 0x2e8ba2e8ba2e8ba3ULL;
            if (n == 0x2e8ba2e8ba2e8baULL) sub_140b99a30(GB_GP(const char, 0x140c0fcc8));  // "vector::_M_realloc_append"
            u64 grow = n != 0 ? n : 1;
            u64 newn = n + grow;
            if (newn > 0x2e8ba2e8ba2e8baULL) newn = 0x2e8ba2e8ba2e8baULL;
            u64 newbytes = newn * 0x2c;
            char* nw = static_cast<char*>(sub_140af2030(newbytes));
            WriteNpcRecord(nw + used, rec);
            if (v.end == v.begin) {
                v.end = nw + 0x2c;
                sub_140af1ff0(v.begin, static_cast<u64>(v.cap - v.begin));
            } else {
                char* d = nw;
                for (char* s = v.begin; s != v.end; s += 0x2c, d += 0x2c) std::memcpy(d, s, 0x2c);
                u64 k = (static_cast<u64>(v.end - 0x2c - v.begin) >> 2) * 0x2e8ba2e8ba2e8ba3ULL;
                k &= 0x3fffffffffffffffULL;
                v.end = nw + k * 0x2c + 0x58;
                if (v.begin != nullptr) sub_140af1ff0(v.begin, static_cast<u64>(v.cap - v.begin));
            }
            v.cap = nw + newbytes;
            v.begin = nw;
        }
        off += 0x1e;
        if (off == stop) break;
        rec += 0x1e;
        if (total < off) ThrowInvalidArgument(GB_GP(const char, 0x140c0fcb0));
    }
    // app vector = local records (clear + range insert at end)
    char* ab = F(char*, app, 0x120);
    if (F(char*, app, 0x128) != ab) F(char*, app, 0x128) = ab;
    if (v.begin != v.end) {
        i64 n = v.end - v.begin;
        if (static_cast<u64>(F(char*, app, 0x130) - ab) < static_cast<u64>(n)) {
            if (static_cast<u64>(n) > 0x7ffffffffffffff8ULL)
                sub_140b99a30(GB_GP(const char, 0x140c0fce2));  // "vector::_M_range_insert"
            char* nn = static_cast<char*>(sub_140af2030(static_cast<u64>(n)));
            std::memcpy(nn, v.begin, static_cast<u64>(n));
            char* ne = nn + n;
            if (ab != nullptr) sub_140af1ff0(ab, static_cast<u64>(F(char*, app, 0x130) - ab));
            F(char*, app, 0x120) = nn;
            F(char*, app, 0x128) = ne;
            F(char*, app, 0x130) = ne;
        } else if (n > 0) {
            std::memcpy(ab, v.begin, static_cast<u64>(n));
            F(char*, app, 0x128) += n;
        } else {
            F(char*, app, 0x128) = ab + n;
            if (v.begin == nullptr) {
                v.live = false;
                return;
            }
        }
    }
    v.live = false;
    sub_140af1ff0(v.begin, static_cast<u64>(v.cap - v.begin));
}

// 0x140281b40: invoker; storage {obj}: forwards dereferenced arguments.
u64 Invoke_281b40(void** any, void* /*a2*/, const u8* a3, const u8* a4, const u8* a5, void* a6, void* a7,
                  const u32* a8, const u32* a9, const float* a10) {
    return sub_1402357f0(any[0], *a3, *a4, *a5, a6, a7, *a8, *a9, *a10);
}

namespace {
inline void DestroyFn(RawFn* f) {
    if (f->manager != nullptr) reinterpret_cast<Manager>(f->manager)(f, f, 3);
}
struct FnGuard {
    RawFn fn;
    ~FnGuard() { DestroyFn(&fn); }
};
struct Fns3Guard {
    RawFn* fns;
    bool armed;
    ~Fns3Guard() {
        if (armed) sub_140001e00(fns);
    }
};
}  // namespace

// 0x140281ba0: invoker; storage {cap}, cap = {a, b, owner}.  Spawns a particle
// through owner+0x1e38; std::invalid_argument is logged with the particle id.
void Invoke_281ba0(char*** any, const i32* id, const float* a3, const float* a4, const float* a5,
                   const float* a6, const float* a7, const i32* a8) {
    char** cap = *any;
    float f3 = *a3;
    float f4 = *a4;
    i32 v8 = *a8;
    i32 vid = *id;
    float f7 = *a7;
    float f6 = *a6;
    float f5 = *a5;
    sub_1401c5b70(cap[2], cap[0], cap[1]);
    RawFn fns[3];
    std::memset(fns, 0, sizeof(fns));
    fns[2].manager = GB_G(void*, 0x140c14558);
    fns[2].invoker = reinterpret_cast<void*>(&sub_14027eb60);
    Fns3Guard g3{fns, true};
    try {
        FnGuard d;
        void* c1 = cap[1];
        char* owner = cap[2];
        d.fn.storage[0] = reinterpret_cast<u64>(owner);
        d.fn.storage[1] = 0;
        d.fn.manager = GB_G(void*, 0x140c14560);
        d.fn.invoker = reinterpret_cast<void*>(&sub_14024f580);
        sub_14077bdc0(owner + 0x1e38, vid, f3, f4, f5, f6, f7, v8, fns, &d.fn, c1);
    } catch (const std::invalid_argument& e) {
        const char* what = GB_VCALL(const char*(const void*), &e, 0x10)(&e);
        sub_140305160(GB_GP(const char, 0x140c0fd00), static_cast<u32>(vid), what);  // "NPC action5 particle %u unavailable: %s"
    }
    g3.armed = false;
    DestroyFn(&fns[2]);
    DestroyFn(&fns[1]);
    DestroyFn(&fns[0]);
}

// 0x140281e30: invoker; storage {a, b}: sub_1401f2fb0(b, a, 0, 1).
u64 Invoke_281e30(void** any) {
    return sub_1401f2fb0(any[1], any[0], 0, 1);
}

// 0x140281e50: invoker; storage {obj}: sub_1402c4840(obj, *id, 0).
u64 Invoke_281e50(void** any, const u32* id, void* /*a3*/, void* a4) {
    return sub_1402c4840(any[0], *id, 0, a4);
}

// 0x140281e60: invoker; forwards its argument to sub_1405c20c0.
u64 Invoke_281e60(void* /*functor*/, void* a2, void* a3, void* a4) {
    return sub_1405c20c0(a2, a2, a3, a4);
}

// 0x140281e70: invoker: sub_1405d4b90(*obj, *flag).
u64 Invoke_281e70(void* /*functor*/, void* const* obj, const u8* flag, void* a4) {
    return sub_1405d4b90(*obj, *flag, const_cast<u8*>(flag), a4);
}

// 0x140281e80: invoker; storage {app}: draw one NPC SDK surface record.
u64 Invoke_281e80(char** any, const char* r) {
    void* surf = F(void*, r, 0x00);
    char* app = any[0];
    if (surf == F(void*, app, 0x1f08)) {
        void* reg = F(void*, app, 0x1900);
        if (reg != nullptr) surf = sub_14035d420(reg, static_cast<u32>(reinterpret_cast<u64>(surf)));
    }
    if (surf == nullptr) ThrowLogicError(GB_GP(const char, 0x140c0fd28));  // "NPC SDK surface unavailable"
    u32 v38 = F(u32, r, 0x38);
    u32 v34 = F(u32, r, 0x34);
    u64 zero16[2] = {0, 0};
    u64 q18 = F(u64, r, 0x18);
    u32 v24 = F(u32, r, 0x24);
    float f28 = F(float, r, 0x28);
    u64 q2c;
    std::memcpy(&q2c, r + 0x2c, 8);
    sub_1405e01a0(surf, F(float, r, 0x10), F(float, r, 0x14), F(u32, r, 0x08), F(u32, r, 0x0c), &q18,
                  F(u32, r, 0x20), v24, f28, &q2c, v34 != 0, v38 != 0, 0, zero16);
    char* a = any[0];
    F(i32, a, 0x284) += 1;
    return reinterpret_cast<u64>(a);
}

// 0x140281fe0: std::map<int, ...>::_M_get_insert_hint_unique_pos.
void** MapIntHintPos(void** result, char* tree, char* pos, i32 k) {
    return GetInsertHintUniquePos(
        result, tree, pos, [k](char* n) { return k < F(i32, n, 0x20); },
        [k](char* n) { return F(i32, n, 0x20) < k; });
}

// 0x1402822b0: std::map<unsigned, ...>::_M_get_insert_hint_unique_pos.
void** MapU32HintPos(void** result, char* tree, char* pos, u32 k) {
    return GetInsertHintUniquePos(
        result, tree, pos, [k](char* n) { return k < F(u32, n, 0x20); },
        [k](char* n) { return F(u32, n, 0x20) < k; });
}

// 0x140282590: invoker; storage {owner}: sign-contact text for a tile.
u64 Invoke_SignContact(char** any, char* a2, char* tile) {
    u8 flag = F(u8, tile, 0xa0);
    u8 kind = F(u8, tile, 0x1c);
    if (flag == 0 && kind == 0) return 0;
    char* o = any[0];
    if (!(kind == 2 || kind == 14)) {
        if (F(void*, o, 0xb0) == nullptr) sub_140b99cb0();
        char* res = reinterpret_cast<char* (*)(void*)>(F(void*, o, 0xb8))(o + 0xa0);
        u64 idx = F(u16, tile, 0x14);
        char* begin = F(char*, res, 0x08);
        u64 size = static_cast<u64>((F(i64, res, 0x10) - reinterpret_cast<i64>(begin)) >> 3) * 0xaf8af8af8af8af8bULL;
        if (idx >= size) sub_140b99ad0(GB_GP(const char, 0x140c0fa00), idx, size);
        if (sub_14073eba0(begin + idx * 0x118, 4) != 0x56) return 0;
    }
    if (F(void*, o, 0x10) == nullptr) sub_140b99cb0();
    char* extra = reinterpret_cast<char* (*)(void*, void*)>(F(void*, o, 0x18))(o, tile);
    if (extra == nullptr) ThrowLogicError(GB_GP(const char, 0x140c0fd48));  // "sign contact extra invalidated"
    if (F(u64, extra, 0x38) == 0) return 1;
    if (F(void*, o, 0xd0) == nullptr)
        ThrowLogicError(GB_GP(const char, 0x140c0fd68));  // "sign contact client setting owner unavailable"
    i32 setting = 4;
    if (reinterpret_cast<u32 (*)(void*, i32*)>(F(void*, o, 0xd8))(o + 0xc0, &setting) != 0) return 1;
    if (F(void*, o, 0x10) == nullptr) sub_140b99cb0();
    extra = reinterpret_cast<char* (*)(void*, void*)>(F(void*, o, 0x18))(o, tile);
    if (extra == nullptr) ThrowLogicError(GB_GP(const char, 0x140c0fd48));
    StrHolder s1;
    s1.s.p = s1.s.buf;
    sub_1400883a0(&s1.s, F(const char*, extra, 0x30), F(u64, extra, 0x38));
    s1.live = true;
    StrHolder s2;
    sub_140835130(&s2.s, &s1.s, 0, o + 0xe0);
    s2.live = true;
    u16 item = F(u16, tile, 0x14);
    if (item == 0x1176) {
        u32 st = sub_14073e870(a2 + 0x12c);
        if ((st & 0x10000) == 0) {
            if ((F(u8, a2, 0x11d) == 0 && F(u8, a2, 0x11e) == 0) || (st & 1) == 0)
                sub_140ad1160(&s2.s, GB_GP(const char, 0x140c0fd98));  // "Only zombies can read this mess of slimy handprints!"
        }
    }
    if (F(void*, o, 0x30) == nullptr) sub_140b99cb0();
    void* ctx = reinterpret_cast<void* (*)(void*)>(F(void*, o, 0x38))(o + 0x20);
    i32 i44 = 1;
    i32 i48 = 0;
    i32 i4c = 1;
    if (F(void*, o, 0x70) == nullptr) sub_140b99cb0();
    void* label = reinterpret_cast<void* (*)(void*, void*, void*, void*, i32*, i32*, i32*)>(F(void*, o, 0x78))(
        o + 0x60, ctx, tile, &s2.s, &i44, &i48, &i4c);
    if (label != nullptr) {
        void* mgr = F(void*, o, 0x90);
        using Style = void (*)(void*, void**, u32*, u32*);
        if (item != 0x1176) {
            void* p68 = label;
            u32 c58 = 0x22364aff;
            u32 c5c = 0x598fc4ff;
            if (mgr == nullptr) sub_140b99cb0();
            reinterpret_cast<Style>(F(void*, o, 0x98))(o + 0x80, &p68, &c58, &c5c);
        } else {
            void* p60 = label;
            u32 c50 = 0x3b5b3aff;
            u32 c54 = 0x42e48bff;
            if (mgr == nullptr) sub_140b99cb0();
            reinterpret_cast<Style>(F(void*, o, 0x98))(o + 0x80, &p60, &c50, &c54);
        }
    }
    s2.live = false;
    sub_140acf650(&s2.s);
    s1.live = false;
    sub_140acf650(&s1.s);
    return 1;
}

namespace {
struct CopyRange {
    std::uint16_t dst;
    std::uint16_t len;
};
// Value fields of the 0x378-byte node copied from the source object (source
// offset = node offset - 0x28); gaps are padding the original does not write.
constexpr CopyRange kNodeCopy[] = {
    {0x30, 0x30},  {0xa0, 0x12},  {0xb4, 0x42},  {0xf8, 0xcc},  {0x1c8, 0x08}, {0x2d8, 0x0a},
    {0x2e8, 0x0b}, {0x2f4, 0x05}, {0x2fc, 0x07}, {0x304, 0x19}, {0x320, 0x58},
};
// Inline arena (0x30 bytes + u64) copied from the arena the source vector's
// allocator points at; the copy's allocator points at its own arena.
inline void CopyArena(char* n, u64 at, const char* arena_src) {
    std::memset(n + at, 0, 0x30);
    F(u64, n, at + 0x30) = 0;
    F(char*, n, at + 0x38) = n + at;
    std::memcpy(n + at, arena_src, 0x30);
    F(u64, n, at + 0x30) = F(u64, arena_src, 0x30);
}
// Vector {begin, end, cap} copy of the byte range [vb, ve).
inline void CopyVec(char* n, u64 vt, const char* vb, const char* ve) {
    F(u64, n, vt + 0x10) = 0;
    F(u64, n, vt + 0x00) = 0;
    F(u64, n, vt + 0x08) = 0;
    u64 size = static_cast<u64>(ve - vb);
    char* end;
    if (size != 0) {
        char* b = static_cast<char*>(sub_140af2030(size));
        end = b + size;
        F(char*, n, vt + 0x00) = b;
        F(char*, n, vt + 0x08) = b;
        F(char*, n, vt + 0x10) = end;
        std::memcpy(b, vb, size);
    } else {
        F(u64, n, vt + 0x00) = 0;
        end = nullptr;
        F(u64, n, vt + 0x10) = 0;
    }
    F(char*, n, vt + 0x08) = end;
}
}  // namespace

// 0x140282960: std::map<int, T>::_M_emplace_hint_unique(hint, key, const T&)
// with sizeof(node) 0x378 (T has a vtable, two strings and three arena-backed
// vectors).  Returns the iterator node.
void* MapEmplaceHint_282960(char* tree, void* hint, const i32* key, const char* src) {
    char* n = static_cast<char*>(sub_140af2030(0x378));
    try {
        F(i32, n, 0x20) = *key;
        for (const CopyRange& r : kNodeCopy) std::memcpy(n + r.dst, src + (r.dst - 0x28), r.len);
        F(char*, n, 0x28) = GB_G(char*, 0x140d08290) + 0x10;  // vptr
        RawStr* s1 = reinterpret_cast<RawStr*>(n + 0x60);
        s1->p = s1->buf;
        sub_1400883a0(s1, F(const char*, src, 0x38), F(u64, src, 0x40));
        try {
            RawStr* s2 = reinterpret_cast<RawStr*>(n + 0x80);
            s2->p = s2->buf;
            sub_1400883a0(s2, F(const char*, src, 0x58), F(u64, src, 0x60));
            try {
                CopyArena(n, 0x1d0, F(const char*, src, 0x1e0));
                CopyVec(n, 0x210, F(const char*, src, 0x1e8), F(const char*, src, 0x1f0));
                try {
                    CopyArena(n, 0x228, F(const char*, src, 0x238));
                    CopyVec(n, 0x268, F(const char*, src, 0x240), F(const char*, src, 0x248));
                    try {
                        CopyArena(n, 0x280, F(const char*, src, 0x290));
                        CopyVec(n, 0x2c0, F(const char*, src, 0x298), F(const char*, src, 0x2a0));
                    } catch (...) {
                        char* b = F(char*, n, 0x268);
                        if (b != nullptr) sub_140af1ff0(b, static_cast<u64>(F(char*, n, 0x278) - b));
                        throw;
                    }
                } catch (...) {
                    char* b = F(char*, n, 0x210);
                    if (b != nullptr) sub_140af1ff0(b, static_cast<u64>(F(char*, n, 0x220) - b));
                    throw;
                }
            } catch (...) {
                sub_140acf650(n + 0x80);
                throw;
            }
        } catch (...) {
            sub_140acf650(n + 0x60);
            throw;
        }
    } catch (...) {
        sub_140af1ff0(n, 0x378);
        throw;
    }
    i32 k = F(i32, n, 0x20);
    void* pr[2];
    sub_14025dad0(pr, tree, hint, k);
    char* parent = static_cast<char*>(pr[1]);
    if (parent != nullptr) {
        char* header = tree + 0x08;
        bool left = pr[0] != nullptr || parent == header || k < F(i32, parent, 0x20);
        sub_140aecde0(left, n, parent, header);
        F(u64, tree, 0x28) += 1;
        return n;
    }
    void* existing = pr[0];
    sub_1400370c0(n + 0x28);
    sub_140af1ff0(n, 0x378);
    return existing;
}

// 0x140283090: std::map<unsigned, ...>::_M_get_insert_unique_pos.
void** MapU32UniquePos(void** result, char* tree, u32 k) {
    return GetInsertUniquePos(
        result, tree, [k](char* n) { return k < F(u32, n, 0x20); }, [k](char* n) { return F(u32, n, 0x20) < k; });
}

// 0x140283550 / 0x140283620: std::map<int, ...>::_M_get_insert_unique_pos.
void** MapIntUniquePos(void** result, char* tree, i32 k) {
    return GetInsertUniquePos(
        result, tree, [k](char* n) { return k < F(i32, n, 0x20); }, [k](char* n) { return F(i32, n, 0x20) < k; });
}

// 0x140283160 / 0x140283400: std::map<std::string, ...>::_M_get_insert_unique_pos
// (key passed as data pointer + length).
void** MapStrUniquePos(void** result, char* tree, const char* kp, u64 kl) {
    return GetInsertUniquePos(
        result, tree,
        [kp, kl](char* n) { return StrCompare(kp, kl, F(const char*, n, 0x20), F(u64, n, 0x28)) < 0; },
        [kp, kl](char* n) { return StrCompare(F(const char*, n, 0x20), F(u64, n, 0x28), kp, kl) < 0; });
}

// 0x1402832b0: std::istreambuf_iterator<char>::equal.
bool IstreambufEqual(char* a, char* b) {
    bool ea = IstreambufAtEof(a);
    bool eb = IstreambufAtEof(b);
    return ea == eb;
}

// 0x1402833a0: std::istreambuf_iterator<char>::_M_get.
u32 IstreambufGet(char* it) {
    u32 c = F(u32, it, 0x08);
    char* sb = F(char*, it, 0x00);
    if (c != 0xffffffffu || sb == nullptr) return c;
    const u8* g = F(const u8*, sb, 0x10);
    if (reinterpret_cast<u64>(g) < F(u64, sb, 0x18)) return *g;
    u32 r = GB_VCALL(u32(void*), sb, 0x48)(sb);
    if (r == 0xffffffffu) F(char*, it, 0x00) = nullptr;
    return r;
}

// 0x1402836e0 .. 0x140283be0: _Rb_tree::_M_copy<_Alloc_node> instances.
void* MapCopy_2836e0(char* x, char* p) { return CopySubtree(x, p, &sub_1402836e0, &sub_140245420); }
void* MapCopy_2837e0(char* x, char* p) { return CopySubtree(x, p, &sub_1402837e0, &sub_14009c910); }
void* MapCopy_2838e0(char* x, char* p) { return CopySubtree(x, p, &sub_1402838e0, &sub_14009cac0); }
void* MapCopy_2839e0(char* x, char* p) { return CopySubtree(x, p, &sub_1402839e0, &sub_140244a30); }
void* MapCopy_283ae0(char* x, char* p) { return CopySubtree(x, p, &sub_140283ae0, &sub_140245ac0); }
void* MapCopy_283be0(char* x, char* p) { return CopySubtree(x, p, &sub_140283be0, &sub_140245c70); }

#undef F
}  // namespace gt::avatar

GB_HOOK(0x140280c60, gt::avatar::Invoke_280c60)
GB_HOOK(0x140280c80, gt::avatar::Invoke_280c80)
GB_HOOK(0x140280ca0, gt::avatar::Invoke_280ca0)
GB_HOOK(0x140280cc0, gt::avatar::Invoke_280cc0)
GB_HOOK(0x140280da0, gt::avatar::Invoke_CheckpointItemKind)
GB_HOOK(0x140280e70, gt::avatar::Invoke_CheckpointItemKind)
GB_HOOK(0x140280f40, gt::avatar::Invoke_280f40)
GB_HOOK(0x140280f60, gt::avatar::Invoke_280f60)
GB_HOOK(0x140280fa0, gt::avatar::Invoke_280fa0)
GB_HOOK(0x140281170, gt::avatar::Invoke_281170)
GB_HOOK(0x1402811e0, gt::avatar::Invoke_2811e0)
GB_HOOK(0x140281210, gt::avatar::Invoke_281210)
GB_HOOK(0x140281420, gt::avatar::Invoke_281420)
GB_HOOK(0x140281430, gt::avatar::Invoke_281430)
GB_HOOK(0x140281530, gt::avatar::Invoke_281530)
GB_HOOK(0x1402815d0, gt::avatar::DecodeNpcStates)
GB_HOOK(0x140281b40, gt::avatar::Invoke_281b40)
GB_HOOK(0x140281ba0, gt::avatar::Invoke_281ba0)
GB_HOOK(0x140281e30, gt::avatar::Invoke_281e30)
GB_HOOK(0x140281e50, gt::avatar::Invoke_281e50)
GB_HOOK(0x140281e60, gt::avatar::Invoke_281e60)
GB_HOOK(0x140281e70, gt::avatar::Invoke_281e70)
GB_HOOK(0x140281e80, gt::avatar::Invoke_281e80)
GB_HOOK(0x140281fe0, gt::avatar::MapIntHintPos)
GB_HOOK(0x1402822b0, gt::avatar::MapU32HintPos)
GB_HOOK(0x140282590, gt::avatar::Invoke_SignContact)
GB_HOOK(0x140282960, gt::avatar::MapEmplaceHint_282960)
GB_HOOK(0x140283090, gt::avatar::MapU32UniquePos)
GB_HOOK(0x140283160, gt::avatar::MapStrUniquePos)
GB_HOOK(0x1402832b0, gt::avatar::IstreambufEqual)
GB_HOOK(0x1402833a0, gt::avatar::IstreambufGet)
GB_HOOK(0x140283400, gt::avatar::MapStrUniquePos)
GB_HOOK(0x140283550, gt::avatar::MapIntUniquePos)
GB_HOOK(0x140283620, gt::avatar::MapIntUniquePos)
GB_HOOK(0x1402836e0, gt::avatar::MapCopy_2836e0)
GB_HOOK(0x1402837e0, gt::avatar::MapCopy_2837e0)
GB_HOOK(0x1402838e0, gt::avatar::MapCopy_2838e0)
GB_HOOK(0x1402839e0, gt::avatar::MapCopy_2839e0)
GB_HOOK(0x140283ae0, gt::avatar::MapCopy_283ae0)
GB_HOOK(0x140283be0, gt::avatar::MapCopy_283be0)
