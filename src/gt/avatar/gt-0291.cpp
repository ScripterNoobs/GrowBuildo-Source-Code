// Batch gt-0291 (index 290): gt-app functions at 0x140429120..0x14042a540
// (avatar / players / pets).  Mostly std::function _M_manager / _M_invoker
// bodies of lambdas created in NativeWorldView::VerifyPetBattleRender,
// NativeWorldView::DrawPetBattlesUnguarded, App::VerifyPetBattleNetwork,
// App::VerifyCommandsLive and App::OnBetaSwitch (lambda types identified from
// the typeinfo objects the managers return), plus the live-test log helpers.
// Translated from the assembly (rebuild-asm/text/chunks/1404231c0.asm, lines
// 5102..6460, out/cache/text.dis), cross-checked with Hex-Rays; exception
// regions from the original LSDAs.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <exception>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_290_types.hpp"

// catch (const std::exception&) in 0x140429cc0: same linkonce replica of
// __cxxabiv1::__class_type_info's vtable as src/gt/testharness/gt-0239.cpp
// (slots point at the ORIGINAL members); libsupc++ compares type_info by name,
// so the handler matches the original std::exception typeinfo 0x140ba6cc0
// used by the original LSDA.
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

using gt::avatar::b290::RbNodeU32Pair;
using gt::avatar::b290::RbTreeU32Pair;
using gt::avatar::b290::SharedPtrRaw;
using gt::avatar::b290::StdStringRaw;
using gt::avatar::b290::Vec3fRaw;

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                         // operator new
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                         // __cxa_allocate_exception
void sub_140af2410(void* e);                                     // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* tinfo, void* dtor);  // __cxa_throw
[[noreturn]] void sub_140b99cb0();                               // std::__throw_bad_function_call
void sub_140aa5ba0(void* e, const char* what);                   // std::logic_error(const char*)
void sub_140aa5e20(void* e);                                     // ~logic_error
void sub_140aa9330(void* e, const char* what);                   // std::out_of_range(const char*)
void sub_140aa9490(void* e);                                     // ~out_of_range
RbNodeU32Pair* sub_140aec1b0(RbNodeU32Pair* node);               // _Rb_tree_decrement
void* sub_140aec260(void* node);                                 // _Rb_tree_increment
void sub_140aecde0(bool left, void* z, void* p, void* header);   // _Rb_tree_insert_and_rebalance
void sub_140acf650(void* str);                                   // basic_string::_M_dispose
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t len1, const char* s,
                    std::uint64_t len2);                         // basic_string::_M_replace
int fflush(void* f);                                             // import thunk 0x1409e1348
__declspec(dllimport) void* __acrt_iob_func(unsigned idx);       // IAT 0x140df4a38

// app
void sub_140305160(const char* fmt, ...);                        // console log (printf-like)
void sub_1405c0d60(const char* fmt, ...);                        // failure log
void* sub_14035d420(void* self, std::uint32_t id);
void* sub_140360740(void* self);
void sub_1405e01a0(void* obj, float a, float b, std::int32_t rem, std::int32_t quot,
                   const float* pos, std::int32_t one, std::int32_t minus_one,
                   std::int32_t zero9, std::uint64_t* zero10, std::int32_t zero11,
                   std::int32_t zero12, std::uint64_t zero13, void* zero14);
void sub_1405c51a0(std::uint32_t color, float x, float y, float w, float h);
void sub_1405c4ed0(std::uint32_t a, float b, float c, float d, float e, float f);
void sub_1407d9150(void* a, void* b, void* c);
void* sub_140809a80(void* self, const char* what);
std::uint64_t sub_14080bc50(void* self, std::uint64_t value, void* ctx);
void sub_140b711fe(void* app, void* sink, const char* where, const void* exc);
std::uint64_t sub_14021a180(void* a, std::uint32_t id, void* b);
std::uint64_t sub_14021ab20(void* a, void* b, void* c, void* d, std::int32_t e);
void sub_1401c5b70(void* self, void* a, void* b);
void* sub_14035e190(void* result, void* src);
void sub_1402393d0(void* dst, const void* src);                  // std::function copy ctor
std::uint64_t sub_1401ed840(void* self, float a, float b, void* c);
void* sub_14030d300();                                           // audio manager singleton
void sub_1405c0820(void* self);                                  // base virtual (slot 0x50)
void sub_1404b42f0(void* self, void* p);                         // base virtual (slot 0x30)
void sub_1405faaa0(float* out, void* entity);                    // Vec2f by hidden pointer
void* sub_1405cfad0(void* vardb, StdStringRaw* name);            // VariantDB::GetVar
void sub_140088ca0(void* sig, void* variant);                    // Variant onChanged signal
std::uint64_t sub_140159c30(void* self);
void sub_14012ad30(void* self, const void* text);
}

namespace gt::avatar {

namespace {

template <typename T>
inline T& F(void* base, std::size_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
}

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

[[noreturn]] void ThrowOutOfRange(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140aa9330(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a60), reinterpret_cast<void*>(&sub_140aa9490));
}

// op 0 __get_type_info, op 1 __get_functor_ptr; captureless/local functor
// with no clone/destroy work.  Always returns false.
inline std::uint32_t ManagerEmpty(void** dest, void** src, std::int32_t op, void* tinfo) {
    if (op == 0) {
        *dest = tinfo;
    } else if (op == 1) {
        *dest = src;
    }
    return 0;
}

// Heap-stored 24-byte trivially copyable functor.
inline std::uint32_t ManagerHeap24(void** dest, void** src, std::int32_t op, void* tinfo) {
    if (op == 0) {
        *dest = tinfo;
    } else if (op == 1) {
        *dest = *src;
    } else if (op == 2) {
        void* s = *src;
        void* n = sub_140af2030(0x18);
        std::memcpy(n, s, 0x18);
        *dest = n;
    } else if (op == 3) {
        void* p = *dest;
        if (p != nullptr) sub_140af1ff0(p, 0x18);
    }
    return 0;
}

inline RbNodeU32Pair* Header(RbTreeU32Pair* t) { return &t->header; }
inline RbNodeU32Pair*& Root(RbTreeU32Pair* t) { return t->header.parent; }
inline RbNodeU32Pair*& Leftmost(RbTreeU32Pair* t) { return t->header.left; }
inline RbNodeU32Pair*& Rightmost(RbTreeU32Pair* t) { return t->header.right; }
inline std::uint64_t& NodeCount(RbTreeU32Pair* t) { return F<std::uint64_t>(t, 0x28); }

struct InsPos {
    RbNodeU32Pair* x;
    RbNodeU32Pair* p;
};

// _Rb_tree::_M_get_insert_unique_pos
InsPos GetInsertUniquePos(RbTreeU32Pair* t, std::uint32_t k) {
    RbNodeU32Pair* x = Root(t);
    RbNodeU32Pair* y = Header(t);
    bool comp = true;
    while (x != nullptr) {
        y = x;
        comp = k < x->key;
        x = comp ? x->left : x->right;
    }
    RbNodeU32Pair* j = y;
    if (comp) {
        if (j == Leftmost(t)) return {x, y};
        j = sub_140aec1b0(j);
    }
    if (j->key < k) return {x, y};
    return {j, nullptr};
}

// _Rb_tree::_M_get_insert_hint_unique_pos
InsPos GetInsertHintUniquePos(RbTreeU32Pair* t, RbNodeU32Pair* pos, std::uint32_t k) {
    if (pos == Header(t)) {
        if (NodeCount(t) != 0 && Rightmost(t)->key < k) return {nullptr, Rightmost(t)};
        return GetInsertUniquePos(t, k);
    }
    if (k < pos->key) {
        if (pos == Leftmost(t)) return {Leftmost(t), Leftmost(t)};
        RbNodeU32Pair* before = sub_140aec1b0(pos);
        if (before->key < k) {
            if (before->right == nullptr) return {nullptr, before};
            return {pos, pos};
        }
        return GetInsertUniquePos(t, k);
    }
    if (pos->key < k) {
        if (pos == Rightmost(t)) return {nullptr, Rightmost(t)};
        RbNodeU32Pair* after = static_cast<RbNodeU32Pair*>(sub_140aec260(pos));
        if (k < after->key) {
            if (pos->right == nullptr) return {nullptr, pos};
            return {after, after};
        }
        return GetInsertUniquePos(t, k);
    }
    return {pos, nullptr};
}

}  // namespace

// ---- _M_manager: App::VerifyPetBattleNetwork()::{lambda(std::string const&)#1}
std::uint32_t Manager_140429120(void** dest, void** src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140c52170));
}

// ---- _M_manager: App::VerifyCommandsLive()::{lambda(std::string const&)#4}
std::uint32_t Manager_140429150(void** dest, void** src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(void, 0x140c52118));
}

// ---- _M_manager: NativeWorldView::VerifyPetBattleRender(...)::{lambda(gt::NativePetBattleRenderer&,int)#1}
std::uint32_t Manager_140429180(void** dest, void** src, std::int32_t op) {
    return ManagerHeap24(dest, src, op, GB_GP(void, 0x140c52320));
}

// ---- _M_manager: NativeWorldView::VerifyPetBattleRender(...)::{lambda()#3}
std::uint32_t Manager_140429210(void** dest, void** src, std::int32_t op) {
    return ManagerHeap24(dest, src, op, GB_GP(void, 0x140c52310));
}

// ---- _M_manager: NativeWorldView::VerifyPetBattleRender(...)::{lambda()#4}
std::uint32_t Manager_1404292a0(void** dest, void** src, std::int32_t op) {
    return ManagerHeap24(dest, src, op, GB_GP(void, 0x140c52300));
}

// ---- _M_manager: NativeWorldView::VerifyPetBattleRender(...)::{lambda()#5}
std::uint32_t Manager_140429330(void** dest, void** src, std::int32_t op) {
    return ManagerHeap24(dest, src, op, GB_GP(void, 0x140c522f0));
}

// ---- _M_invoker(functor{app*, std::map<unsigned, std::pair<float,float>>*}, unsigned const&)
// Inlined map::operator[](key) followed by storing obj->+0x7c/+0x80; returns
// a pointer to the mapped pair.
float* Invoker_1404293c0(void** functor, const std::uint32_t* key_p) {
    std::uint32_t k = *key_p;
    void* obj = sub_14035d420(F<void*>(functor[0], 0x1900), k);
    RbTreeU32Pair* t = static_cast<RbTreeU32Pair*>(functor[1]);

    // lower_bound
    RbNodeU32Pair* y = Header(t);
    RbNodeU32Pair* x = Root(t);
    while (x != nullptr) {
        if (x->key < k) {
            x = x->right;
        } else {
            y = x;
            x = x->left;
        }
    }
    RbNodeU32Pair* it = y;
    if (it == Header(t) || k < it->key) {
        // _M_emplace_hint_unique(it, piecewise_construct, {k}, {})
        auto* z = static_cast<RbNodeU32Pair*>(sub_140af2030(0x30));
        z->key = k;
        std::uint64_t zero = 0;
        std::memcpy(reinterpret_cast<char*>(z) + 0x24, &zero, 8);
        InsPos r = GetInsertHintUniquePos(t, it, k);
        if (r.p != nullptr) {
            bool left = r.x != nullptr || r.p == Header(t) || k < r.p->key;
            sub_140aecde0(left, z, r.p, Header(t));
            NodeCount(t) += 1;
            it = z;
        } else {
            sub_140af1ff0(z, 0x30);
            it = r.x;
        }
    }
    it->first = F<float>(obj, 0x7c);
    it->second = F<float>(obj, 0x80);
    return &it->first;
}

// ---- _M_invoker(functor{app*}, unsigned const& id, float const& a, float const& b,
//                 int const& cell, float const& px, float const& py)
void* Invoker_1404296e0(void** functor, const std::uint32_t* id_p, const float* a_p,
                        const float* b_p, const std::int32_t* cell_p, const float* px_p,
                        const float* py_p) {
    float b = *b_p;
    std::uint32_t id = *id_p;
    void* holder = F<void*>(functor[0], 0x1900);
    float pos[2];
    pos[1] = *py_p;
    pos[0] = *px_p;
    std::int32_t cell = *cell_p;
    float a = *a_p;
    char* hdr = static_cast<char*>(holder) + 0x388;
    char* node = F<char*>(holder, 0x390);
    if (node != nullptr) {
        char* lb = hdr;
        while (node != nullptr) {
            if (F<std::uint32_t>(node, 0x20) < id) {
                node = F<char*>(node, 0x18);
            } else {
                lb = node;
                node = F<char*>(node, 0x10);
            }
        }
        if (hdr != lb && !(id < F<std::uint32_t>(lb, 0x20))) {
            void* obj = F<void*>(lb, 0x28);
            std::uint64_t z78 = 0;
            alignas(16) std::uint8_t z80[16] = {};
            std::int32_t div = F<std::int32_t>(obj, 0x74);
            std::int32_t quot = cell / div;
            std::int32_t rem = cell % div;
            sub_1405e01a0(obj, a, b, rem, quot, pos, 1, -1, 0, &z78, 0, 0, 0, z80);
            void* app = functor[0];
            F<std::int32_t>(app, 0xab8) += 1;
            return app;
        }
    }
    // Not found: the original dereferences a null object (mov eax,[0x74]).
    (void)*reinterpret_cast<volatile std::int32_t*>(static_cast<std::uintptr_t>(0x74));
    __builtin_trap();
}

// ---- _M_invoker(functor, std::string const& s): log "%s"
void Invoker_140429840(void** functor, const StdStringRaw* s) {
    (void)functor;
    sub_140305160(GB_GP(const char, 0x140c4e740), s->p);
}

// ---- _M_invoker(functor{owner**}): cached App tick
std::uint32_t Invoker_140429850(void** functor) {
    void* p = *static_cast<void**>(functor[0]);
    if (p == nullptr) ThrowLogicError(GB_GP(const char, 0x140c4e748));
    return F<std::uint32_t>(p, 0x1cc);
}

// ---- _M_invoker(functor{x}, a): forwards to sub_1407d9150(a, x) (r8 passed through)
void Invoker_1404298c0(void** functor, void* a, void* r8) {
    sub_1407d9150(a, functor[0], r8);
}

// ---- _M_invoker(functor, x, y, w, h, color): filled rectangle
void Invoker_1404298d0(void** functor, const float* x, const float* y, const float* w,
                       const float* h, const std::uint32_t* color) {
    (void)functor;
    sub_1405c51a0(*color, *x, *y, *w, *h);
}

// ---- _M_invoker(functor, x, y, w, h, color, t): rectangle outline of thickness t
void Invoker_140429900(void** functor, const float* x_p, const float* y_p, const float* w_p,
                       const float* h_p, const std::uint32_t* color_p, const float* t_p) {
    (void)functor;
    float x = *x_p;
    float w = *w_p;
    float y = *y_p;
    float t = *t_p;
    std::uint32_t color = *color_p;
    float h = *h_p;
    sub_1405c51a0(color, x, y, w, t);
    sub_1405c51a0(color, x, (h + y) - t, w, t);
    float yt = y + t;
    float h2 = h - (t + t);
    sub_1405c51a0(color, x, yt, t, h2);
    sub_1405c51a0(color, (w + x) - t, yt, t, h2);
}

// ---- _M_invoker of DrawPetBattlesUnguarded(...)::{lambda(...)#1}::operator()::{lambda}
// functor -> {app*, std::function<...> (0x20 bytes), bool flag_28, int mode_2c}
std::uint64_t Invoker_140429a10(void** functor, void* arg) {
    char* s = static_cast<char*>(functor[0]);
    char* app = F<char*>(s, 0);
    std::uint64_t idx = 0;
    if (F<std::uint8_t>(s, 0x28) == 0) {
        idx = static_cast<std::uint64_t>(F<std::int32_t>(s, 0x2c) != 2) + 1;
    }
    F<std::int32_t>(app, 0x9e0 + idx * 4) += 1;
    if (F<void*>(s, 0x18) == nullptr) sub_140b99cb0();
    auto inv = F<std::uint64_t (*)(void*, void*)>(s, 0x20);
    return inv(s + 0x8, arg);
}

// ---- _M_invoker(functor{app*}): std::function at app+0x1d8 -> result->+0x8
std::uint64_t Invoker_140429a60(void** functor) {
    char* app = static_cast<char*>(functor[0]);
    if (F<void*>(app, 0x1e8) == nullptr) sub_140b99cb0();
    auto inv = F<char* (*)(void*)>(app, 0x1f0);
    char* r = inv(app + 0x1d8);
    return F<std::uint64_t>(r, 0x8);
}

// ---- _M_invoker(functor{app*}): std::function at app+0x148 -> *result
std::uint32_t Invoker_140429a90(void** functor) {
    char* app = static_cast<char*>(functor[0]);
    if (F<void*>(app, 0x158) == nullptr) sub_140b99cb0();
    auto inv = F<std::uint32_t* (*)(void*)>(app, 0x160);
    std::uint32_t* r = inv(app + 0x148);
    return *r;
}

// ---- _M_invoker(functor{app*}, unsigned const& id): client pet battle by id
void* Invoker_140429ac0(void** functor, const std::uint32_t* id_p) {
    char* app = static_cast<char*>(functor[0]);
    std::uint32_t id = *id_p;
    if (F<std::uint8_t>(app, 0xab0) == 0) {
        if (F<void*>(app, 0x1a0) == nullptr) ThrowLogicError(GB_GP(const char, 0x140c4e7d8));
        std::uint32_t local = id;
        auto inv = F<void* (*)(void*, std::uint32_t*)>(app, 0x1a8);
        return inv(app + 0x190, &local);
    }
    char* f = static_cast<char*>(sub_140809a80(app + 0x9f0, GB_GP(const char, 0x140c4e778)));
    if (F<void*>(f, 0x10) == nullptr) sub_140b99cb0();
    auto inv = F<char* (*)(void*)>(f, 0x18);
    char* dq = inv(f);
    if (dq == nullptr) ThrowLogicError(GB_GP(const char, 0x140c4e7a0));
    // std::deque<Battle> scan (element size 0x8058, id at +0x8)
    char* cur = F<char*>(dq, 0x10);
    char* fin = F<char*>(dq, 0x30);
    if (cur == fin) return nullptr;
    char* last = F<char*>(dq, 0x20);
    char** node = F<char**>(dq, 0x28);
    for (;;) {
        if (id == F<std::uint32_t>(cur, 0x8)) return cur;
        cur += 0x8058;
        if (cur == last) {
            cur = node[1];
            if (fin == cur) return nullptr;
            node += 1;
            last = cur + 0x8058;
            continue;
        }
        if (fin == cur) return nullptr;
    }
}

// ---- _M_invoker(functor{app*}, int const& key, int const& value)
std::int32_t Invoker_140429bf0(void** functor, const std::int32_t* key_p,
                               const std::int32_t* value_p) {
    char* app = static_cast<char*>(functor[0]);
    char* x = F<char*>(app, 0x1b20);
    if (x != nullptr) {
        char* hdr = app + 0x1b18;
        std::int32_t key = *key_p;
        char* lb = hdr;
        while (x != nullptr) {
            if (key > F<std::int32_t>(x, 0x20)) {
                x = F<char*>(x, 0x18);
            } else {
                lb = x;
                x = F<char*>(x, 0x10);
            }
        }
        if (hdr != lb && !(key < F<std::int32_t>(lb, 0x20))) {
            std::int32_t v = *value_p;
            char* sub = F<char*>(F<char*>(lb, 0x28), 0x12b8);
            if (sub != nullptr) {
                F<std::int32_t>(sub, 0x13a8) = v;
                F<std::int32_t>(F<char*>(lb, 0x28), 0x1518) = v;
                return v;
            }
        }
    }
    ThrowLogicError(GB_GP(const char, 0x140c4e800));
}

// ---- _M_invoker(functor{app*, ctx}, value const&): pet battle HUD render
std::uint64_t Invoker_140429cc0(void** functor, const std::uint64_t* value_p) {
    char* app = static_cast<char*>(functor[0]);
    std::uint64_t value = *value_p;
    if (F<std::uint8_t>(app, 0xab0) != 0) {
        try {
            return sub_14080bc50(app + 0x9f0, value, functor[1]);
        } catch (const std::exception& e) {
            char* a = static_cast<char*>(functor[0]);
            F<std::uint8_t>(a, 0x1d0) = 1;
            sub_140b711fe(a, a + 0x10e8, GB_GP(const char, 0x140c4e84d), &e);
            return 0;
        }
    }
    if (F<void*>(app, 0x1c0) == nullptr) ThrowLogicError(GB_GP(const char, 0x140c4e828));
    std::uint64_t local = value;
    auto inv = F<std::uint64_t (*)(void*, std::uint64_t*)>(app, 0x1c8);
    return inv(app + 0x1b0, &local);
}

// ---- _M_invoker(functor{app*}): app->+0x1900 lookup
void* Invoker_140429db0(void** functor) {
    return sub_140360740(F<void*>(functor[0], 0x1900));
}

void* Invoker_140429dc0(void** functor) {
    return sub_140360740(F<void*>(functor[0], 0x1900));
}

// ---- _M_invoker(functor{app*}, int const& token) -> std::shared_ptr copy
// (returned through the hidden result pointer).
SharedPtrRaw* Invoker_140429dd0(SharedPtrRaw* result, void** functor,
                                const std::int32_t* token_p) {
    char* hdr = static_cast<char*>(functor[0]) + 0x1b18;
    std::int32_t token = *token_p;
    char* n = F<char*>(hdr, 0x10);
    if (n != hdr) {
        for (;;) {
            char* obj = F<char*>(n, 0x28);
            char* r = F<char*>(obj, 0x1470);
            char* q = F<char*>(r, 0x1200);
            if (q == nullptr) q = r;
            std::uint32_t t = static_cast<std::uint32_t>(F<std::uint16_t>(q, 0x111c)) |
                              (static_cast<std::uint32_t>(F<std::uint8_t>(q, 0x111e)) << 16) |
                              (static_cast<std::uint32_t>(F<std::uint8_t>(q, 0x111f)) << 24);
            if (static_cast<std::uint32_t>(token) == t) {
                SharedPtrRaw sp;
                std::memcpy(&sp, obj + 0x12b8, sizeof sp);
                *result = sp;
                if (sp.ctrl != nullptr) {
                    std::int32_t old =
                        __atomic_fetch_add(&F<std::int32_t>(sp.ctrl, 0x8), 1, __ATOMIC_ACQ_REL);
                    if (old == 0x7fffffff) __builtin_trap();
                }
                return result;
            }
            n = static_cast<char*>(sub_140aec260(n));
            if (hdr == n) break;
        }
    }
    ThrowOutOfRange(GB_GP(const char, 0x140c4e860));
}

// ---- _M_invoker(functor, id, a, b, c, d, e)
void Invoker_140429ed0(void** functor, const std::uint32_t* id, const float* a,
                       const float* b, const float* c, const float* d, const float* e) {
    (void)functor;
    sub_1405c4ed0(*id, *a, *b, *c, *d, *e);
}

// ---- _M_invoker(functor, record const&) with record {u32, f32 x5}
void Invoker_140429f10(void** functor, const char* rec) {
    (void)functor;
    sub_1405c4ed0(F<std::uint32_t>(const_cast<char*>(rec), 0x0),
                  F<float>(const_cast<char*>(rec), 0x4), F<float>(const_cast<char*>(rec), 0x8),
                  F<float>(const_cast<char*>(rec), 0xc), F<float>(const_cast<char*>(rec), 0x10),
                  F<float>(const_cast<char*>(rec), 0x14));
}

// ---- _M_manager: NativeWorldView::DrawPetBattlesUnguarded(...)::{lambda(gt::PetRenderer&,
//      gt::PetRenderData&, gt::AvatarHandSpotStorage const*, unsigned, float)#1}::operator()
//      inner lambda.  Heap functor (0x30): {u64, std::function, u8 +0x28, u32 +0x2c}.
std::uint32_t Manager_140429f50(void** dest, void** src, std::int32_t op) {
    if (op == 0) {
        *dest = GB_GP(void, 0x140c523e0);
    } else if (op == 1) {
        *dest = *src;
    } else if (op == 2) {
        char* s = static_cast<char*>(*src);
        char* n = static_cast<char*>(sub_140af2030(0x30));
        F<std::uint64_t>(n, 0) = F<std::uint64_t>(s, 0);
        struct NodeGuard {
            void* p;
            ~NodeGuard() {
                if (p != nullptr) sub_140af1ff0(p, 0x30);
            }
        } g{n};
        sub_1402393d0(n + 0x8, s + 0x8);
        g.p = nullptr;
        F<std::uint8_t>(n, 0x28) = F<std::uint8_t>(s, 0x28);
        std::uint32_t v = F<std::uint32_t>(s, 0x2c);
        *dest = n;
        F<std::uint32_t>(n, 0x2c) = v;
    } else if (op == 3) {
        char* p = static_cast<char*>(*dest);
        if (p != nullptr) {
            auto mgr = F<void (*)(void*, void*, std::int32_t)>(p, 0x18);
            if (mgr != nullptr) mgr(p + 0x8, p + 0x8, 3);
            sub_140af1ff0(p, 0x30);
        }
    }
    return 0;
}

// ---- _M_invoker(functor{a, b}, unsigned const& id)
std::uint64_t Invoker_14042a050(void** functor, const std::uint32_t* id) {
    return sub_14021a180(functor[1], *id, functor[0]);
}

// ---- _M_invoker(functor{cap*}, x, int const& n); cap = {a, b, c}
std::uint64_t Invoker_14042a070(void** functor, void* x, const std::int32_t* n) {
    void** cap = static_cast<void**>(functor[0]);
    return sub_14021ab20(cap[2], cap[0], cap[1], x, *n);
}

// ---- _M_invoker(functor{cap*}): refresh then return &self->+0x1e38
void* Invoker_14042a0a0(void** functor) {
    void** cap = static_cast<void**>(functor[0]);
    char* self = static_cast<char*>(cap[2]);
    sub_1401c5b70(self, cap[0], cap[1]);
    return self + 0x1e38;
}

// ---- _M_invoker(functor{cap*}): refresh then return self->+0x1940
void* Invoker_14042a0d0(void** functor) {
    void** cap = static_cast<void**>(functor[0]);
    char* self = static_cast<char*>(cap[2]);
    sub_1401c5b70(self, cap[0], cap[1]);
    return F<void*>(self, 0x1940);
}

// ---- _M_invoker(result, functor{cap*}): refresh then build from self->+0x1900
void* Invoker_14042a100(void* result, void** functor) {
    void** cap = static_cast<void**>(functor[0]);
    char* self = static_cast<char*>(cap[2]);
    sub_1401c5b70(self, cap[0], cap[1]);
    sub_14035e190(result, F<void*>(self, 0x1900));
    return result;
}

// ---- _M_invoker(functor{x}, float const& a, float const& b, c)
std::uint64_t Invoker_14042a140(void** functor, const float* a, const float* b, void* c) {
    return sub_1401ed840(functor[0], *a, *b, c);
}

// ---- std::vector<T>::~vector(), sizeof(T) == 0x38 with a std::string at +0x8
void VectorDtor_14042a160(char** vec) {
    char* end = vec[1];
    char* it = vec[0];
    if (end != it) {
        do {
            char* p = F<char*>(it, 0x8);
            if (p != it + 0x18) sub_140af1ff0(p, F<std::uint64_t>(it, 0x18) + 1);
            it += 0x38;
        } while (end != it);
        it = vec[0];
    }
    if (it != nullptr) sub_140af1ff0(it, static_cast<std::uint64_t>(vec[2] - it));
}

// ---- audio manager: devirtualized slot 0x50 call (base implementation inlined)
void* Invoker_14042a1d0() {
    char* am = static_cast<char*>(sub_14030d300());
    void** vt = F<void**>(am, 0);
    auto slot50 = reinterpret_cast<void* (*)(void*)>(vt[0x50 / 8]);
    if (reinterpret_cast<void*>(slot50) != reinterpret_cast<void*>(&sub_1405c0820)) {
        return slot50(am);
    }
    void* cur = F<void*>(am, 0x30);
    if (cur == nullptr) return am;
    auto slot30 = reinterpret_cast<void (*)(void*, void*)>(vt[0x30 / 8]);
    if (reinterpret_cast<void*>(slot30) != reinterpret_cast<void*>(&sub_1404b42f0)) {
        slot30(am, cur);
    }
    F<void*>(am, 0x30) = nullptr;
    return sub_140acf670(am + 0x8, 0, F<std::uint64_t>(am, 0x10), GB_GP(const char, 0x140c4e888),
                         0);
}

// ---- _M_invoker(result, functor{entity*}) -> {f(+0x2e4), f(+0x320), sum of parents' pos2d.y}
Vec3fRaw* Invoker_14042a260(Vec3fRaw* result, void** functor) {
    char* e = static_cast<char*>(functor[0]);
    float y320 = F<float>(e, 0x320);
    float x2e4 = F<float>(e, 0x2e4);
    void* ent = F<void*>(e, 0x290);
    result->x = x2e4;
    result->y = y320;
    float sum;
    if (ent != nullptr) {
        float tmp[2];
        sub_1405faaa0(tmp, ent);
        sum = tmp[1];
        char* parent = F<char*>(F<char*>(e, 0x290), 0xd0);
        while (parent != nullptr) {
            StdStringRaw name;
            name.p = name.local_buf;
            std::memcpy(name.local_buf, "pos2", 4);
            name.local_buf[4] = 'd';
            name.local_buf[5] = '\0';
            name.length = 5;
            struct DisposeGuard {
                StdStringRaw* s;
                bool armed;
                ~DisposeGuard() {
                    if (armed) sub_140acf650(s);
                }
            } g{&name, true};
            char* v = static_cast<char*>(sub_1405cfad0(parent + 0x78, &name));
            float val;
            if (F<std::int32_t>(v, 0) == 0) {
                void* sig = F<void*>(v, 0x40);
                F<std::int32_t>(v, 0) = 3;
                F<std::uint64_t>(v, 0x10) = 0;
                if (sig == nullptr) {
                    val = 0.0f;
                } else {
                    sub_140088ca0(F<void*>(sig, 0x8), v);
                    val = F<float>(v, 0x14);
                }
            } else {
                val = F<float>(v, 0x14);
            }
            g.armed = false;
            if (name.p != name.local_buf) {
                sub_140af1ff0(name.p, F<std::uint64_t>(&name, 0x10) + 1);
            }
            parent = F<char*>(parent, 0xd0);
            sum = sum + val;
        }
        F<float>(e, 0x258) = sum;
    } else {
        sum = F<float>(e, 0x258);
    }
    result->z = sum;
    return result;
}

// ---- live pet battle test: phase progress log
int LivePhase_14042a3b0(const std::int32_t* value) {
    std::int32_t n = GB_G(std::int32_t, 0x140def320) + 1;
    GB_G(std::int32_t, 0x140def320) = n;
    std::int32_t v = *value;
    GB_G(std::int32_t, 0x140def324) = v;
    sub_140305160(GB_GP(const char, 0x140c4e889), n, v);
    return fflush(__acrt_iob_func(1));
}

// ---- live pet battle test: failure report
int LivePetBattleFail_14042a3f0(const char* what) {
    sub_1405c0d60(GB_GP(const char, 0x140c4e8a0), GB_G(std::uint32_t, 0x140def400), what);
    char* it = GB_G(char*, 0x140def430);
    char* end = GB_G(char*, 0x140def438);
    while (it != end) {
        const char* s = F<const char*>(it, 0);
        it += 0x20;
        sub_140305160(GB_GP(const char, 0x140c4e8c8), s);
    }
    fflush(__acrt_iob_func(1));
    return fflush(__acrt_iob_func(1));
}

// ---- live commands test: failure report
int LiveCommandsFail_14042a470(const std::uint8_t* staff, const char* what) {
    std::int32_t phase = GB_G(std::int32_t, 0x140def320);
    const char* kind = GB_GP(const char, 0x140c4e8dc);  // "ordinary"
    if (*staff != 0) kind = GB_GP(const char, 0x140c4e8d6);  // "staff"
    sub_1405c0d60(GB_GP(const char, 0x140c4e8e8), kind, phase, what);
    char* it = GB_G(char*, 0x140def340);
    char* end = GB_G(char*, 0x140def348);
    while (it != end) {
        const char* s = F<const char*>(it, 0);
        it += 0x20;
        sub_140305160(GB_GP(const char, 0x140c4e8c8), s);
    }
    return fflush(__acrt_iob_func(1));
}

// ---- _M_invoker(functor{app*}): app+0xdc00
std::uint64_t Invoker_14042a500(void** functor) {
    return sub_140159c30(static_cast<char*>(functor[0]) + 0xdc00);
}

// ---- _M_invoker(functor{app*}, std::string const& text)
void Invoker_14042a510(void** functor, const StdStringRaw* text) {
    sub_14012ad30(static_cast<char*>(functor[0]) + 0xdc00, text);
    sub_140305160(GB_GP(const char, 0x140c4e740), text->p);
}

// ---- App::OnBetaSwitch(...) entity lookup lambda: "GUI" -> 1, "PauseMenu" -> app->+0xbab8
std::uint64_t Invoker_14042a540(void** functor, const StdStringRaw* name) {
    std::uint64_t len = name->length;
    if (len == 9) {
        std::uint64_t w;
        std::memcpy(&w, name->p, 8);
        if (w == 0x6e654d6573756150ull && name->p[8] == 'u') {
            void** q = F<void**>(functor[0], 0xbab8);
            if (q == nullptr) return 0;
            return reinterpret_cast<std::uint64_t>(*q);
        }
    } else if (len == 3) {
        std::uint16_t w;
        std::memcpy(&w, name->p, 2);
        if (w == 0x5547 && name->p[2] == 'I') return 1;
    }
    ThrowLogicError(GB_GP(const char, 0x140c4e928));
}

}  // namespace gt::avatar

GB_HOOK(0x140429120, gt::avatar::Manager_140429120)
GB_HOOK(0x140429150, gt::avatar::Manager_140429150)
GB_HOOK(0x140429180, gt::avatar::Manager_140429180)
GB_HOOK(0x140429210, gt::avatar::Manager_140429210)
GB_HOOK(0x1404292a0, gt::avatar::Manager_1404292a0)
GB_HOOK(0x140429330, gt::avatar::Manager_140429330)
GB_HOOK(0x1404293c0, gt::avatar::Invoker_1404293c0)
GB_HOOK(0x1404296e0, gt::avatar::Invoker_1404296e0)
GB_HOOK(0x140429840, gt::avatar::Invoker_140429840)
GB_HOOK(0x140429850, gt::avatar::Invoker_140429850)
GB_HOOK(0x1404298c0, gt::avatar::Invoker_1404298c0)
GB_HOOK(0x1404298d0, gt::avatar::Invoker_1404298d0)
GB_HOOK(0x140429900, gt::avatar::Invoker_140429900)
GB_HOOK(0x140429a10, gt::avatar::Invoker_140429a10)
GB_HOOK(0x140429a60, gt::avatar::Invoker_140429a60)
GB_HOOK(0x140429a90, gt::avatar::Invoker_140429a90)
GB_HOOK(0x140429ac0, gt::avatar::Invoker_140429ac0)
GB_HOOK(0x140429bf0, gt::avatar::Invoker_140429bf0)
GB_HOOK(0x140429cc0, gt::avatar::Invoker_140429cc0)
GB_HOOK(0x140429db0, gt::avatar::Invoker_140429db0)
GB_HOOK(0x140429dc0, gt::avatar::Invoker_140429dc0)
GB_HOOK(0x140429dd0, gt::avatar::Invoker_140429dd0)
GB_HOOK(0x140429ed0, gt::avatar::Invoker_140429ed0)
GB_HOOK(0x140429f10, gt::avatar::Invoker_140429f10)
GB_HOOK(0x140429f50, gt::avatar::Manager_140429f50)
GB_HOOK(0x14042a050, gt::avatar::Invoker_14042a050)
GB_HOOK(0x14042a070, gt::avatar::Invoker_14042a070)
GB_HOOK(0x14042a0a0, gt::avatar::Invoker_14042a0a0)
GB_HOOK(0x14042a0d0, gt::avatar::Invoker_14042a0d0)
GB_HOOK(0x14042a100, gt::avatar::Invoker_14042a100)
GB_HOOK(0x14042a140, gt::avatar::Invoker_14042a140)
GB_HOOK(0x14042a160, gt::avatar::VectorDtor_14042a160)
GB_HOOK(0x14042a1d0, gt::avatar::Invoker_14042a1d0)
GB_HOOK(0x14042a260, gt::avatar::Invoker_14042a260)
GB_HOOK(0x14042a3b0, gt::avatar::LivePhase_14042a3b0)
GB_HOOK(0x14042a3f0, gt::avatar::LivePetBattleFail_14042a3f0)
GB_HOOK(0x14042a470, gt::avatar::LiveCommandsFail_14042a470)
GB_HOOK(0x14042a500, gt::avatar::Invoker_14042a500)
GB_HOOK(0x14042a510, gt::avatar::Invoker_14042a510)
GB_HOOK(0x14042a540, gt::avatar::Invoker_14042a540)
