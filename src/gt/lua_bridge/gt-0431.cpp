// Batch gt-0431 (index 430): gt-app functions in 0x1406f40c0..0x1406fe2b2
// (ClientLuaSession::Implementation, gt::lua::Value helpers, client Lua font
// bindings).  Translated from text/chunks/1406f40c0.asm / out/cache/text.dis
// and the ida-full Hex-Rays output.
//
//   0x1406f40c0  session "can dispatch native events" predicate
//   0x1406f4130  std::_Destroy over a range of std::vector<T> (24-byte elements)
//   0x1406f4190  gt::lua::Value (std::variant) move-assignment visitor
//   0x1406f4c30  _Sp_counted_ptr<FontModel*>::_M_dispose (inlined Clear + dtor)
//   0x1406f4f40  _Sp_counted_ptr<T*>::_M_dispose (0x340-byte object)
//   0x1406f51f0  validate + register a client native event name
//   0x1406fbf30  std::function manager, NetworkSendRequest lambda (0x28 functor)
//   0x1406fd280  std::function manager, font binding lambda (string_view, u64, Value)
//   0x1406fd3c0  std::function manager, font binding lambda (u64)
//   0x1406fd500  std::function manager, font binding lambda (void)
//   0x1406fd640  reject unknown fields of a font request object
//   0x1406fd740  font binding lambda body (asset.font / asset.close /
//                font.set_global / font.reset_global)
//   0x1406fdd90  std::function invoker of the 0x1406fd740 lambda
//   0x1406fddd0  std::function invoker of the font lambda(unsigned long long)
//   0x1406f53c0  dispatch "client.console" native event to subscribers
//   0x1406f45a0  replace the client asset owner of the session
//   0x1406fc010  _Rb_tree<string, pair<const string, Value>>::_M_copy<_Reuse_or_alloc_node>
//   0x1406fc850  gt::lua::MakeClientLuaFontBindings
//
// Not converted here: 0x1406f5900 (26 KB LTO-merged session update /
// local Lua catalog activation, see the manifest).
//
// The exception type thrown with typeinfo pointer at 0x140d06aa0 / dtor
// 0x140ac61e0 is std::invalid_argument (ctor 0x140ac6080 const char*,
// 0x140ac60b0 const std::string&); std::logic_error is 0x140d06a10 /
// 0x140aa5e20 (ctor 0x140aa5ba0).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_430_types.hpp"

using gt::b430::CxxString430;
using gt::b430::FontBindingCapture430;
using gt::b430::LuaValue430;
using gt::b430::NetSendCapture430;
using gt::b430::RbNode430;
using gt::b430::SpCounted430;
using gt::b430::StrView430;
using gt::b430::StrViewSpan430;

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                              // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                      // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                              // __cxa_allocate_exception
void sub_140af2410(void* e);                                          // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);       // __cxa_throw
void sub_140ac61e0(void* e);                                          // std::invalid_argument::~invalid_argument
void sub_140ac6080(void* e, const char* msg);                         // std::invalid_argument(const char*)
void sub_140ac60b0(void* e, const CxxString430* msg);                 // std::invalid_argument(const std::string&)
void sub_140acf650(CxxString430* s);                                  // std::string::~string
void sub_140085a30(CxxString430* out, const char* lhs, const CxxString430* rhs);  // operator+(const char*, const string&)
void sub_140075c40(CxxString430* s, const char* lit, void* alloc);    // std::string(const char*, const alloc&)
void sub_1400883a0(CxxString430* s, const char* p, std::uint64_t n);   // string::_M_construct(p, n)
void sub_140ad27c0(CxxString430* dst, CxxString430* src);             // std::string(std::string&&)
void sub_140ad3540(CxxString430* dst, CxxString430* src);             // std::string::operator=(std::string&&)
std::uint64_t sub_140a3ad40(const CxxString430* s, char c, std::uint64_t pos);  // string::find(char, pos)
RbNode430* sub_140aec260(RbNode430* node);                            // _Rb_tree_increment
int sub_1409e1468(const void* a, const void* b, std::uint64_t n) __asm__("memcmp");  // memcmp import thunk 0x1409e1468
void sub_1400057b0(SpCounted430* ctrl);                               // _Sp_counted_base::_M_release
// original code
void sub_140633600(LuaValue430* v);                                   // Value: destroy active alternative
void sub_140633530(void* vec);                                        // std::vector<Value>::~vector
void sub_1406336a0(RbNode430* root);                                  // map<string, Value>::_M_erase
void sub_14063d840(RbNode430* root);                                  // _M_erase (tree at +0xa8)
void sub_14063d490(RbNode430* root);                                  // _M_erase (tree at +0x78)
void sub_1406975a0(void* obj);
void sub_1403a68f0(void* obj);
void sub_140974d80(void* set, const void* key32);
LuaValue430* sub_140666010(LuaValue430* map, const CxxString430* key);  // map::at
RbNode430* sub_140666100(LuaValue430* map, const char* p, std::uint64_t n);  // map::find(string_view)
std::uint8_t sub_14063c860(void* fonts, CxxString430* prefix, std::int64_t handle);
std::uint8_t sub_14063cb90(void* fonts, CxxString430* prefix, std::int64_t handle);
std::int64_t sub_140641c00(void* fonts, CxxString430* prefix, std::uint64_t scope, LuaValue430* path);
std::int64_t sub_140642e70(void* fonts, CxxString430* prefix, std::uint64_t scope, std::int64_t handle);
void sub_1406fd640(LuaValue430* map, const StrViewSpan430* allowed);
void sub_140aa5ba0(void* e, const char* msg);                         // std::logic_error(const char*)
void sub_140aa5e20(void* e);                                          // std::logic_error::~logic_error
RbNode430* sub_140aec890(RbNode430* node, RbNode430* header);          // _Rb_tree_rebalance_for_erase
void sub_140077ce0(SpCounted430* ctrl);                               // _Sp_counted_base::_M_release_last_use_cold
void sub_140633660(void* pair);                                       // pair<const string, Value>::~pair
void sub_1406348f0(void* map, const void* ilist);                     // map<string, Value>(initializer_list)
void sub_14070d6d0(void* runtime, void* key, CxxString430* name, LuaValue430* payload, const void* key32);
void sub_1404dc7a0(SpCounted430** ctrl, void** ptr, void* assets);    // __shared_count(make_shared ...)
void sub_140b806b8(SpCounted430** ctrl, void** ptr, void* assets, void* arg);  // __shared_count(make_shared ...)
void sub_140648050(void* scratch, void* assets);
void sub_14067a020(void* hud, void* assets_sp);
void sub_1406b7d30(void* dialog, void* assets_sp);
void sub_14063df80(void* obj);
void sub_14069b080(void* root);
void sub_14065f690(void* obj);
void sub_14064ff70(void* obj);
void sub_1406e4110(void* session, int arg);
void sub_140b81c70(void* session);
void sub_14071df70(void* model);
void sub_140632440(void* bindings);                                   // font bindings result destructor (3 std::function)
void sub_1406fdd90();                                                 // invokers of the font binding lambdas
void sub_1406fddd0();
void sub_1406fe2c0();
void sub_140634010(LuaValue430* dst, const LuaValue430* src);        // Value: copy-construct
RbNode430* sub_140633bd0(RbNode430* src_root, RbNode430* parent);     // _Rb_tree::_M_copy<_Alloc_node>
void sub_140b8119e(void* guard);                                      // _UninitDestroyGuard<Value*>::~_UninitDestroyGuard
RbNode430* sub_1406fc010(const RbNode430* x, RbNode430* p, void* gen);
LuaValue430* sub_1406fd740(LuaValue430* result, FontBindingCapture430* cap, CxxString430* prefix,
                           const StrView430* op, std::uint64_t scope, LuaValue430* req);
}

namespace gt::lua_bridge {

namespace {

inline std::uint8_t& B(void* base, std::uint64_t off) {
    return *reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uint8_t*>(base) + off);
}
template <class T>
inline T& F(void* base, std::uint64_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<std::uint8_t*>(base) + off);
}

// Inline ~basic_string of a string member at base+off (local buffer at +0x10).
inline void StrFreeAt(void* base, std::uint64_t off) {
    char* p = F<char*>(base, off);
    if (p != reinterpret_cast<char*>(base) + off + 0x10)
        sub_140af1ff0(p, F<std::uint64_t>(base, off + 0x10) + 1);
}

// shared_ptr copy: lock xadd on the use count, ud2 when it was INT_MAX.
inline void SpAddRefChecked(SpCounted430* c) {
    if (__atomic_fetch_add(&c->use, 1, __ATOMIC_ACQ_REL) == 0x7fffffff) __builtin_trap();
}

// weak_ptr release: lock sub on the weak count, _M_destroy (slot 0x18) at zero.
inline void WeakRelease(SpCounted430* c) {
    if (__atomic_sub_fetch(&c->weak, 1, __ATOMIC_ACQ_REL) == 0)
        GB_VCALL(void(SpCounted430*), c, 0x18)(c);
}

struct ExcGuard {
    void* e;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(e);
    }
};

struct StrGuard {
    CxxString430 s;
    bool live = true;
    void Destroy() {
        sub_140acf650(&s);
        live = false;
    }
    ~StrGuard() {
        if (live) sub_140acf650(&s);
    }
};

[[noreturn]] void ThrowInvalidArgument(const char* msg) {
    ExcGuard g{sub_140af2120(16), true};
    sub_140ac6080(g.e, msg);
    g.armed = false;
    sub_140af2760(g.e, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

}  // namespace

// ---------------------------------------------------------------- 0x1406f40c0
// self: lambda capture, +0x00 = ClientLuaSession::Implementation*.
// Returns the byte at runtime+0x280 (zero-extended) or the setz result.
std::uint64_t SessionCanDispatch(void** self) {
    void* s = *self;
    void** rt = F<void**>(s, 0xc8);
    if (rt == nullptr) return 0;
    std::uint8_t r = B(*rt, 0x280);
    if (r == 0) return r;
    if (B(s, 0x22a) != 0) return 0;
    if (B(s, 0x22d) != 0) return 0;
    if (B(s, 0x22b) == 0) return r;
    void** w = F<void**>(s, 0xd0);
    if (w == nullptr) return 0;
    return F<std::int32_t>(*w, 0x68) == 7;
}

// ---------------------------------------------------------------- 0x1406f4130
// std::_Destroy(first, last) for std::vector<T> elements (begin, end, cap).
void DestroyVectorRange(void** first, void** last) {
    for (void** it = first; it != last; it += 3) {
        void* b = it[0];
        if (b != nullptr)
            sub_140af1ff0(b, reinterpret_cast<std::uint8_t*>(it[2]) - reinterpret_cast<std::uint8_t*>(b));
    }
}

// ---------------------------------------------------------------- 0x1406f4190
// self: lambda capture, +0x00 = Value* target; *target = std::move(*src)
// per source alternative.
void ValueMoveAssignVisit(LuaValue430** self, LuaValue430* src) {
    std::int64_t sidx = static_cast<std::int8_t>(src->index);
    switch (static_cast<std::uint64_t>(sidx)) {
    case 0: {
        LuaValue430* t = *self;
        std::uint8_t idx = t->index;
        if (idx == 0) return;
        if (idx != 0xff) sub_140633600(t);
        t->index = 0;
        return;
    }
    case 1: {
        LuaValue430* t = *self;
        std::uint8_t idx = t->index;
        if (idx == 1) {
            t->storage[0] = src->storage[0];
            return;
        }
        if (idx != 0xff) {
            sub_140633600(t);
            t->index = 0xff;
        }
        std::uint8_t v = src->storage[0];
        t->index = 1;
        t->storage[0] = v;
        return;
    }
    case 2: {
        LuaValue430* t = *self;
        std::uint8_t idx = t->index;
        if (idx == 2) {
            F<std::uint64_t>(t, 0) = F<std::uint64_t>(src, 0);
            return;
        }
        if (idx != 0xff) {
            sub_140633600(t);
            t->index = 0xff;
        }
        std::uint64_t v = F<std::uint64_t>(src, 0);
        t->index = 2;
        F<std::uint64_t>(t, 0) = v;
        return;
    }
    case 3: {
        LuaValue430* t = *self;
        std::uint8_t idx = t->index;
        if (idx == 3) {
            F<double>(t, 0) = F<double>(src, 0);
            return;
        }
        if (idx != 0xff) {
            sub_140633600(t);
            t->index = 0xff;
        }
        double v = F<double>(src, 0);
        t->index = 3;
        F<double>(t, 0) = v;
        return;
    }
    case 4: {
        LuaValue430* t = *self;
        std::uint8_t idx = t->index;
        if (idx == 4) {
            sub_140ad3540(reinterpret_cast<CxxString430*>(t), reinterpret_cast<CxxString430*>(src));
            return;
        }
        if (idx != 0xff) {
            sub_140633600(t);
            t->index = 0xff;
        }
        sub_140ad27c0(reinterpret_cast<CxxString430*>(t), reinterpret_cast<CxxString430*>(src));
        t->index = 4;
        return;
    }
    case 5: {  // std::vector<Value>
        LuaValue430* t = *self;
        std::uint8_t idx = t->index;
        if (idx == 5) {
            std::uint64_t old[3];
            old[0] = F<std::uint64_t>(t, 0);
            old[1] = F<std::uint64_t>(t, 8);
            std::uint64_t n0 = F<std::uint64_t>(src, 0);
            std::uint64_t n1 = F<std::uint64_t>(src, 8);
            old[2] = F<std::uint64_t>(t, 0x10);
            F<std::uint64_t>(t, 0) = n0;
            F<std::uint64_t>(t, 8) = n1;
            F<std::uint64_t>(t, 0x10) = F<std::uint64_t>(src, 0x10);
            F<std::uint64_t>(src, 0x10) = 0;
            F<std::uint64_t>(src, 0) = 0;
            F<std::uint64_t>(src, 8) = 0;
            sub_140633530(old);
            return;
        }
        if (idx != 0xff) {
            sub_140633600(t);
            t->index = 0xff;
        }
        std::uint64_t c = F<std::uint64_t>(src, 0x10);
        std::uint64_t b = F<std::uint64_t>(src, 0);
        std::uint64_t e = F<std::uint64_t>(src, 8);
        F<std::uint64_t>(src, 0x10) = 0;
        F<std::uint64_t>(src, 0) = 0;
        F<std::uint64_t>(src, 8) = 0;
        F<std::uint64_t>(t, 0x10) = c;
        t->index = 5;
        F<std::uint64_t>(t, 0) = b;
        F<std::uint64_t>(t, 8) = e;
        return;
    }
    case 6: {  // std::map<std::string, Value>: header at +0x08 (color +0x08,
               // root +0x10, leftmost +0x18, rightmost +0x20), count +0x28
        LuaValue430* t = *self;
        std::uint8_t idx = t->index;
        void* thdr = reinterpret_cast<std::uint8_t*>(t) + 8;
        void* shdr = reinterpret_cast<std::uint8_t*>(src) + 8;
        if (idx == 6) {
            sub_1406336a0(F<RbNode430*>(t, 0x10));
            F<RbNode430*>(t, 0x10) = nullptr;
            F<void*>(t, 0x18) = thdr;
            F<void*>(t, 0x20) = thdr;
            RbNode430* root = F<RbNode430*>(src, 0x10);
            F<std::uint64_t>(t, 0x28) = 0;
            if (root == nullptr) return;
            std::int32_t color = F<std::int32_t>(src, 8);
            F<RbNode430*>(t, 0x10) = root;
            F<void*>(t, 0x18) = F<void*>(src, 0x18);
            F<std::int32_t>(t, 8) = color;
            F<void*>(t, 0x20) = F<void*>(src, 0x20);
            root->parent = static_cast<RbNode430*>(thdr);
            F<std::uint64_t>(t, 0x28) = F<std::uint64_t>(src, 0x28);
            F<RbNode430*>(src, 0x10) = nullptr;
            F<void*>(src, 0x18) = shdr;
            F<void*>(src, 0x20) = shdr;
            F<std::uint64_t>(src, 0x28) = 0;
            return;
        }
        if (idx != 0xff) {
            sub_140633600(t);
            t->index = 0xff;
        }
        RbNode430* root = F<RbNode430*>(src, 0x10);
        if (root == nullptr) {
            F<std::int32_t>(t, 8) = 0;
            F<RbNode430*>(t, 0x10) = nullptr;
            F<void*>(t, 0x18) = thdr;
            F<void*>(t, 0x20) = thdr;
            F<std::uint64_t>(t, 0x28) = 0;
        } else {
            std::int32_t color = F<std::int32_t>(src, 8);
            F<RbNode430*>(t, 0x10) = root;
            F<void*>(t, 0x18) = F<void*>(src, 0x18);
            F<std::int32_t>(t, 8) = color;
            F<void*>(t, 0x20) = F<void*>(src, 0x20);
            root->parent = static_cast<RbNode430*>(thdr);
            std::uint64_t cnt = F<std::uint64_t>(src, 0x28);
            F<RbNode430*>(src, 0x10) = nullptr;
            F<std::uint64_t>(t, 0x28) = cnt;
            F<void*>(src, 0x18) = shdr;
            F<void*>(src, 0x20) = shdr;
            F<std::uint64_t>(src, 0x28) = 0;
        }
        t->index = 6;
        return;
    }
    default: {
        LuaValue430* t = *self;
        if (t->index == 0xff) return;
        sub_140633600(t);
        t->index = 0xff;
        return;
    }
    }
}

namespace {

// Inline _Rb_tree::_M_erase of a tree whose nodes are 0x60 bytes:
// string at +0x28, shared_ptr control block at +0x58.
template <void (*EraseRight)(RbNode430*)>
inline void EraseFontTree(RbNode430* n) {
    while (n != nullptr) {
        EraseRight(n->right);
        RbNode430* cur = n;
        SpCounted430* ctrl = F<SpCounted430*>(cur, 0x58);
        n = n->left;
        if (ctrl != nullptr) sub_1400057b0(ctrl);
        StrFreeAt(cur, 0x28);
        sub_140af1ff0(cur, 0x60);
    }
}

inline void WeakVecReleaseAll(void* obj) {
    std::uint8_t* first = F<std::uint8_t*>(obj, 0xd0);
    std::uint8_t* last = F<std::uint8_t*>(obj, 0xd8);
    for (std::uint8_t* it = first; it != last; it += 16) {
        SpCounted430* c = F<SpCounted430*>(it, 8);
        if (c != nullptr) WeakRelease(c);
    }
}

inline void DestroyStdFunctionAt(void* obj, std::uint64_t off) {
    using Mgr = bool (*)(void*, void*, int);
    Mgr m = F<Mgr>(obj, off + 0x10);
    if (m != nullptr) {
        void* f = reinterpret_cast<std::uint8_t*>(obj) + off;
        m(f, f, 3);
    }
}

}  // namespace

// ---------------------------------------------------------------- 0x1406f4c30
// _Sp_counted_ptr<Model*>::_M_dispose: the owned object (+0x10) is cleared
// (generation bump, both maps and the weak observer list emptied) and then
// destroyed and freed (0x100 bytes).
void FontModelSpDispose(void* self) {
    void* m = F<void*>(self, 0x10);
    std::uint64_t* ctr = F<std::uint64_t*>(m, 0);
    B(m, 0xf8) = 1;
    ctr[0] += 1;
    reinterpret_cast<std::uint8_t*>(ctr)[8] = 0;
    std::int64_t gen = F<std::int64_t>(m, 0xf0);
    if (gen != -1) F<std::int64_t>(m, 0xf0) = gen + 1;

    EraseFontTree<sub_14063d840>(F<RbNode430*>(m, 0xb0));
    F<RbNode430*>(m, 0xb0) = nullptr;
    F<void*>(m, 0xb8) = reinterpret_cast<std::uint8_t*>(m) + 0xa8;
    F<void*>(m, 0xc0) = reinterpret_cast<std::uint8_t*>(m) + 0xa8;
    F<std::uint64_t>(m, 0xc8) = 0;

    EraseFontTree<sub_14063d490>(F<RbNode430*>(m, 0x80));
    std::uint8_t* wfirst = F<std::uint8_t*>(m, 0xd0);
    std::uint8_t* wlast = F<std::uint8_t*>(m, 0xd8);
    F<RbNode430*>(m, 0x80) = nullptr;
    F<void*>(m, 0x88) = reinterpret_cast<std::uint8_t*>(m) + 0x78;
    F<void*>(m, 0x90) = reinterpret_cast<std::uint8_t*>(m) + 0x78;
    F<std::uint64_t>(m, 0x98) = 0;
    if (wfirst != wlast) {
        for (std::uint8_t* it = wfirst; it != wlast; it += 16) {
            SpCounted430* c = F<SpCounted430*>(it, 8);
            if (c != nullptr) WeakRelease(c);
        }
        F<std::uint8_t*>(m, 0xd8) = wfirst;
    }

    void* o = F<void*>(self, 0x10);
    if (o == nullptr) return;
    WeakVecReleaseAll(o);
    std::uint8_t* vb = F<std::uint8_t*>(o, 0xd0);
    if (vb != nullptr) sub_140af1ff0(vb, F<std::uint8_t*>(o, 0xe0) - vb);
    EraseFontTree<sub_14063d840>(F<RbNode430*>(o, 0xb0));
    EraseFontTree<sub_14063d490>(F<RbNode430*>(o, 0x80));
    DestroyStdFunctionAt(o, 0x50);
    DestroyStdFunctionAt(o, 0x30);
    DestroyStdFunctionAt(o, 0x10);
    SpCounted430* ctrl = F<SpCounted430*>(o, 8);
    if (ctrl != nullptr) sub_1400057b0(ctrl);
    sub_140af1ff0(o, 0x100);
}

// ---------------------------------------------------------------- 0x1406f4f40
// _Sp_counted_ptr<T*>::_M_dispose for a 0x340-byte object.
void SpDispose340(void* self) {
    void* o = F<void*>(self, 0x10);
    if (o == nullptr) return;
    sub_1406975a0(o);
    SpCounted430* ctrl = F<SpCounted430*>(o, 0x338);
    if (ctrl != nullptr) sub_1400057b0(ctrl);
    StrFreeAt(o, 0x300);
    StrFreeAt(o, 0x2e0);
    StrFreeAt(o, 0x2a8);
    sub_1403a68f0(reinterpret_cast<std::uint8_t*>(o) + 0x130);
    StrFreeAt(o, 0x110);
    StrFreeAt(o, 0xb8);
    StrFreeAt(o, 0x98);
    {
        std::uint8_t* last = F<std::uint8_t*>(o, 0x88);
        std::uint8_t* it = F<std::uint8_t*>(o, 0x80);
        if (last != it) {
            for (; it != last; it += 0x48) {
                StrFreeAt(it, 0x20);
                StrFreeAt(it, 0);
            }
            it = F<std::uint8_t*>(o, 0x80);
        }
        if (it != nullptr) sub_140af1ff0(it, F<std::uint8_t*>(o, 0x90) - it);
    }
    StrFreeAt(o, 0x58);
    StrFreeAt(o, 0x38);
    StrFreeAt(o, 0x18);
    {
        std::uint8_t* last = F<std::uint8_t*>(o, 8);
        std::uint8_t* it = F<std::uint8_t*>(o, 0);
        if (last != it) {
            for (; it != last; it += 0xc0) {
                StrFreeAt(it, 0x98);
                StrFreeAt(it, 0x60);
                StrFreeAt(it, 0x40);
                StrFreeAt(it, 0x20);
                StrFreeAt(it, 0);
            }
            it = F<std::uint8_t*>(o, 0);
        }
        if (it != nullptr) sub_140af1ff0(it, F<std::uint8_t*>(o, 0x10) - it);
    }
    sub_140af1ff0(o, 0x340);
}

// ---------------------------------------------------------------- 0x1406f51f0
// obj: +0x00 std::string name, +0x20 set of 32-byte keys, +0x58 32-byte key.
// Rejects empty, too long (> min(max_len, 128)), NUL-containing and reserved
// names, then inserts the key at +0x58 and the constant key at 0x140c9e600.
void RegisterNativeEventName(CxxString430* name, std::uint64_t max_len) {
    std::uint64_t len = name->len;
    bool bad = true;
    if (len != 0) {
        if (max_len > 0x80) max_len = 0x80;
        if (max_len >= len && sub_140a3ad40(name, 0, 0) == static_cast<std::uint64_t>(-1)) {
            const char* p = name->p;
            std::uint64_t q0, q1;
            std::uint32_t d;
            switch (name->len) {
            case 14:
                std::memcpy(&q0, p, 8);
                std::memcpy(&q1, p + 6, 8);
                bad = q0 == 0x732e746e65696c63ull && q1 == 0x646574726174732eull;  // "client.started"
                break;
            case 11:
                std::memcpy(&q0, p, 8);
                std::memcpy(&d, p + 7, 4);
                bad = q0 == 0x742e746e65696c63ull && d == 0x6b636974u;  // "client.tick"
                break;
            case 20:
                std::memcpy(&q0, p, 8);
                std::memcpy(&q1, p + 8, 8);
                std::memcpy(&d, p + 16, 4);
                bad = ((q0 ^ 0x772e746e65696c63ull) | (q1 ^ 0x746e655f646c726full)) == 0 &&
                      d == 0x64657265u;  // "client.world_entered"
                break;
            case 17:
                std::memcpy(&q0, p, 8);
                std::memcpy(&q1, p + 8, 8);
                bad = ((q0 ^ 0x772e746e65696c63ull) | (q1 ^ 0x66656c5f646c726full)) == 0 &&
                      p[16] == 0x74;  // "client.world_left"
                break;
            default:
                bad = false;
                break;
            }
        }
    }
    if (bad) ThrowInvalidArgument(GB_GP(const char, 0x140c9db98));
    alignas(16) std::uint8_t key[32];
    std::memcpy(key, reinterpret_cast<std::uint8_t*>(name) + 0x58, 32);
    sub_140974d80(reinterpret_cast<std::uint8_t*>(name) + 0x20, key);
    std::memcpy(key, GB_GP(const std::uint8_t, 0x140c9e600), 32);
    sub_140974d80(reinterpret_cast<std::uint8_t*>(name) + 0x20, key);
}

// ---------------------------------------------------------------- 0x1406fbf30
// std::_Function_handler<..., NetworkSendRequest lambda>::_M_manager
bool NetSendLambdaManager(void** dest, void* const* src, int op) {
    switch (op) {
    case 0:
        *dest = GB_GP(void, 0x140c9e5c8);
        return false;
    case 1:
        *dest = *src;
        return false;
    case 2: {
        auto* s = static_cast<NetSendCapture430*>(*src);
        auto* d = static_cast<NetSendCapture430*>(sub_140af2030(0x28));
        d->owner = s->owner;
        d->text.p = d->text.buf;
        struct NodeGuard {
            void* n;
            bool armed;
            ~NodeGuard() {
                if (armed) sub_140af1ff0(n, 0x28);
            }
        } g{d, true};
        sub_1400883a0(&d->text, s->text.p, s->text.len);
        g.armed = false;
        *dest = d;
        return false;
    }
    case 3: {
        auto* d = static_cast<NetSendCapture430*>(*dest);
        if (d != nullptr) {
            sub_140acf650(&d->text);
            sub_140af1ff0(d, 0x28);
        }
        return false;
    }
    default:
        return false;
    }
}

namespace {

// Shared body of the three MakeClientLuaFontBindings lambda managers.
inline bool FontLambdaManager(void** dest, void* const* src, int op, void* typeinfo) {
    switch (op) {
    case 0:
        *dest = typeinfo;
        return false;
    case 1:
        *dest = *src;
        return false;
    case 2: {
        auto* s = static_cast<FontBindingCapture430*>(*src);
        auto* d = static_cast<FontBindingCapture430*>(sub_140af2030(0x30));
        d->fonts = s->fonts;
        d->fonts_ctrl = s->fonts_ctrl;
        if (d->fonts_ctrl != nullptr) SpAddRefChecked(d->fonts_ctrl);
        struct NodeGuard {
            FontBindingCapture430* n;
            bool armed;
            ~NodeGuard() {
                if (armed) {
                    if (n->fonts_ctrl != nullptr) sub_1400057b0(n->fonts_ctrl);
                    sub_140af1ff0(n, 0x30);
                }
            }
        } g{d, true};
        d->prefix.p = d->prefix.buf;
        sub_1400883a0(&d->prefix, s->prefix.p, s->prefix.len);
        g.armed = false;
        *dest = d;
        return false;
    }
    case 3: {
        auto* d = static_cast<FontBindingCapture430*>(*dest);
        if (d != nullptr) {
            sub_140acf650(&d->prefix);
            if (d->fonts_ctrl != nullptr) sub_1400057b0(d->fonts_ctrl);
            sub_140af1ff0(d, 0x30);
        }
        return false;
    }
    default:
        return false;
    }
}

}  // namespace

// ---------------------------------------------------------------- 0x1406fd280
bool FontRequestLambdaManager(void** dest, void* const* src, int op) {
    return FontLambdaManager(dest, src, op, GB_GP(void, 0x140c9e588));
}

// ---------------------------------------------------------------- 0x1406fd3c0
bool FontU64LambdaManager(void** dest, void* const* src, int op) {
    return FontLambdaManager(dest, src, op, GB_GP(void, 0x140c9e578));
}

// ---------------------------------------------------------------- 0x1406fd500
bool FontVoidLambdaManager(void** dest, void* const* src, int op) {
    return FontLambdaManager(dest, src, op, GB_GP(void, 0x140c9e568));
}

// ---------------------------------------------------------------- 0x1406fd640
// Throws std::invalid_argument("unknown font field: " + key) for the first key
// of the request object that is not in the allowed list.
void RejectUnknownFontFields(LuaValue430* map, const StrViewSpan430* allowed) {
    RbNode430* hdr = reinterpret_cast<RbNode430*>(reinterpret_cast<std::uint8_t*>(map) + 8);
    RbNode430* n = F<RbNode430*>(map, 0x20);
    if (hdr == n) return;
    const StrView430* first = allowed->ptr;
    const StrView430* last = first + allowed->count;
    do {
        bool found = false;
        if (last != first) {
            std::uint64_t klen = F<std::uint64_t>(n, 0x28);
            const char* kptr = F<const char*>(n, 0x20);
            for (const StrView430* it = first; it != last; ++it) {
                if (klen == it->len && (klen == 0 || sub_1409e1468(it->ptr, kptr, klen) == 0)) {
                    found = true;
                    break;
                }
            }
        }
        if (!found) {
            ExcGuard g{sub_140af2120(16), true};
            {
                StrGuard msg;
                sub_140085a30(&msg.s, GB_GP(const char, 0x140c9dd6a),
                              reinterpret_cast<const CxxString430*>(reinterpret_cast<std::uint8_t*>(n) + 0x20));
                sub_140ac60b0(g.e, &msg.s);
            }
            g.armed = false;
            sub_140af2760(g.e, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
        }
        n = sub_140aec260(n);
    } while (hdr != n);
}

// ---------------------------------------------------------------- 0x1406fd740
// gt::lua::MakeClientLuaFontBindings(...)::{lambda(std::string_view, unsigned
// long long, gt::lua::Value const&)#1}::operator()
LuaValue430* FontRequest(LuaValue430* result, FontBindingCapture430* cap, CxxString430* prefix,
                         const StrView430* op, std::uint64_t scope, LuaValue430* req) {
    const char* const kHandle = GB_GP(const char, 0x140c9ddd6);  // "handle"
    const char* const kScope = GB_GP(const char, 0x140c9de27);   // "scope"
    const char* const kPath = GB_GP(const char, 0x140c9ddaa);    // "path"
    const char* const kNonneg = GB_GP(const char, 0x140c9dde0);  // "font handle/scope requires ..."
    std::uint64_t oplen = op->len;
    const char* p = op->ptr;
    if (req->index != 6) ThrowInvalidArgument(GB_GP(const char, 0x140c9dd80));  // "font request must be an object"

    std::uint64_t q0, q1;
    if (oplen == 10) {  // "asset.font"
        std::uint16_t w;
        std::memcpy(&q0, p, 8);
        std::memcpy(&w, p + 8, 2);
        if (q0 != 0x6f662e7465737361ull || w != 0x746e) ThrowInvalidArgument(GB_GP(const char, 0x140c9de78));
        StrView430 fields[1] = {{4, kPath}};
        StrViewSpan430 span{fields, 1};
        sub_1406fd640(req, &span);
        LuaValue430* path;
        {
            std::uint8_t alloc;
            StrGuard key;
            sub_140075c40(&key.s, kPath, &alloc);
            path = sub_140666010(req, &key.s);
            if (path->index != 4) {
                // the key string is destroyed before the exception is allocated
                key.Destroy();
                ThrowInvalidArgument(GB_GP(const char, 0x140c9ddaf));  // "font path must be a string"
            }
        }
        std::int64_t h = sub_140641c00(cap->fonts, prefix, scope, path);
        if (h != 0) {
            F<std::int64_t>(result, 0) = h;
            result->index = 2;
        } else {
            std::memset(result, 0, sizeof(LuaValue430));
        }
        return result;
    }
    if (oplen == 11) {  // "asset.close"
        std::uint32_t d;
        std::memcpy(&q0, p, 8);
        std::memcpy(&d, p + 7, 4);
        if (q0 != 0x6c632e7465737361ull || d != 0x65736f6cu) ThrowInvalidArgument(GB_GP(const char, 0x140c9de78));
        StrView430 fields[1] = {{6, kHandle}};
        StrViewSpan430 span{fields, 1};
        sub_1406fd640(req, &span);
        void* fonts = cap->fonts;
        StrGuard key;
        std::uint8_t alloc;
        sub_140075c40(&key.s, kHandle, &alloc);
        LuaValue430* v = sub_140666010(req, &key.s);
        if (v->index != 2 || F<std::int64_t>(v, 0) < 0) ThrowInvalidArgument(kNonneg);
        std::uint8_t r = sub_14063c860(fonts, prefix, F<std::int64_t>(v, 0));
        result->storage[0] = r;
        result->index = 1;
        return result;
    }
    if (oplen == 15) {  // "font.set_global"
        std::memcpy(&q0, p, 8);
        std::memcpy(&q1, p + 7, 8);
        if (q0 != 0x7465732e746e6f66ull || q1 != 0x6c61626f6c675f74ull)
            ThrowInvalidArgument(GB_GP(const char, 0x140c9de78));
        StrView430 fields[2] = {{6, kHandle}, {5, kScope}};
        StrViewSpan430 span{fields, 2};
        sub_1406fd640(req, &span);
        {
            std::uint8_t alloc1;
            StrGuard skey;
            sub_140075c40(&skey.s, kScope, &alloc1);
            RbNode430* it = sub_140666100(req, skey.s.p, skey.s.len);
            if (it != reinterpret_cast<RbNode430*>(reinterpret_cast<std::uint8_t*>(req) + 8)) {
                std::uint8_t alloc2;
                bool differs;
                {
                    StrGuard skey2;
                    sub_140075c40(&skey2.s, kScope, &alloc2);
                    LuaValue430* v = sub_140666010(req, &skey2.s);
                    if (v->index != 2 || F<std::int64_t>(v, 0) < 0) ThrowInvalidArgument(kNonneg);
                    differs = static_cast<std::uint64_t>(F<std::int64_t>(v, 0)) != scope;
                }
                if (differs) {
                    skey.Destroy();
                    ThrowInvalidArgument(GB_GP(const char, 0x140c9de30));  // "font scope differs ..."
                }
            }
        }
        void* fonts = cap->fonts;
        StrGuard key;
        std::uint8_t alloc;
        sub_140075c40(&key.s, kHandle, &alloc);
        LuaValue430* v = sub_140666010(req, &key.s);
        if (v->index != 2 || F<std::int64_t>(v, 0) < 0) ThrowInvalidArgument(kNonneg);
        F<std::int64_t>(result, 0) = sub_140642e70(fonts, prefix, scope, F<std::int64_t>(v, 0));
        result->index = 2;
        return result;
    }
    if (oplen == 17) {  // "font.reset_global"
        std::memcpy(&q0, p, 8);
        std::memcpy(&q1, p + 8, 8);
        if (((q0 ^ 0x7365722e746e6f66ull) | (q1 ^ 0x61626f6c675f7465ull)) != 0 || p[16] != 0x6c)
            ThrowInvalidArgument(GB_GP(const char, 0x140c9de78));
        StrView430 fields[1] = {{6, kHandle}};
        StrViewSpan430 span{fields, 1};
        sub_1406fd640(req, &span);
        void* fonts = cap->fonts;
        StrGuard key;
        std::uint8_t alloc;
        sub_140075c40(&key.s, kHandle, &alloc);
        LuaValue430* v = sub_140666010(req, &key.s);
        if (v->index != 2 || F<std::int64_t>(v, 0) < 0) ThrowInvalidArgument(kNonneg);
        std::uint8_t r = sub_14063cb90(fonts, prefix, F<std::int64_t>(v, 0));
        result->storage[0] = r;
        result->index = 1;
        return result;
    }
    ThrowInvalidArgument(GB_GP(const char, 0x140c9de78));  // "unsupported client font operation"
}

// ---------------------------------------------------------------- 0x1406fdd90
// std::_Function_handler<Value(string_view, unsigned long long, Value const&), lambda>::_M_invoke
LuaValue430* FontRequestInvoke(LuaValue430* result, FontBindingCapture430* const* functor,
                               const StrView430* op, const std::uint64_t* scope, LuaValue430* req) {
    FontBindingCapture430* cap = *functor;
    StrView430 opcopy = *op;
    sub_1406fd740(result, cap, &cap->prefix, &opcopy, *scope, req);
    return result;
}


namespace {

[[noreturn]] void ThrowLogicError(const char* msg) {
    ExcGuard g{sub_140af2120(16), true};
    sub_140aa5ba0(g.e, msg);
    g.armed = false;
    sub_140af2760(g.e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// std::shared_ptr<T> held in a local; released (if still owned) on scope exit.
struct SpHold {
    void* p;
    SpCounted430* c;
    ~SpHold() {
        if (c != nullptr) sub_1400057b0(c);
    }
};

// Inlined _Sp_counted_base::_M_release with the 0x100000001 fast path.
inline void StrongReleaseInline(SpCounted430* c) {
    std::uint64_t* both = reinterpret_cast<std::uint64_t*>(&c->use);
    if (*both == 0x100000001ull) {
        *both = 0;
        GB_VCALL(void(SpCounted430*), c, 0x10)(c);
        GB_VCALL(void(SpCounted430*), c, 0x18)(c);
    } else if (__atomic_sub_fetch(&c->use, 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(c);
    }
}

// Erase every node (0x60 bytes; key string +0x28, id +0x48, shared_ptr ctrl
// +0x58) of the tree whose header is at model+hdr_off (count at
// model+cnt_off) that matches (name, id).  Returns true when one was erased.
inline bool EraseMatchingFontNodes(void* model, std::uint64_t hdr_off, std::uint64_t cnt_off,
                                   const CxxString430* name, std::uint64_t id) {
    bool erased = false;
    RbNode430* hdr = reinterpret_cast<RbNode430*>(reinterpret_cast<std::uint8_t*>(model) + hdr_off);
    RbNode430* n = hdr->left;  // leftmost
    while (n != hdr) {
        std::uint64_t len = F<std::uint64_t>(n, 0x30);
        if (len == name->len && (len == 0 || sub_1409e1468(F<const char*>(n, 0x28), name->p, len) == 0) &&
            id == F<std::uint64_t>(n, 0x48)) {
            RbNode430* next = sub_140aec260(n);
            RbNode430* x = sub_140aec890(n, hdr);
            SpCounted430* c = F<SpCounted430*>(x, 0x58);
            if (c != nullptr) StrongReleaseInline(c);
            StrFreeAt(x, 0x28);
            sub_140af1ff0(x, 0x60);
            erased = true;
            F<std::uint64_t>(model, cnt_off) -= 1;
            n = next;
        } else {
            n = sub_140aec260(n);
        }
    }
    return erased;
}

}  // namespace

// ---------------------------------------------------------------- 0x1406fddd0
// std::function invoker of MakeClientLuaFontBindings(...)::{lambda(unsigned
// long long)#1}: releases everything registered for (prefix, id) in the font
// model (live observers are flagged at +0xb0, expired ones are erased, both
// handle maps drop matching entries) and bumps the model generation.
void FontReleaseScope(FontBindingCapture430* const* functor, const std::uint64_t* idp) {
    FontBindingCapture430* cap = *functor;
    std::uint64_t id = *idp;
    void* m = *static_cast<void**>(cap->fonts);
    bool changed = B(m, 0xf8) != 0;
    if (changed) ThrowLogicError(GB_GP(const char, 0x140c9de9a));  // "font model is not reentrant"
    B(m, 0xf8) = 1;

    std::uint8_t* it = F<std::uint8_t*>(m, 0xd0);
    while (it != F<std::uint8_t*>(m, 0xd8)) {
        SpCounted430* c = F<SpCounted430*>(it, 8);
        void* obj = nullptr;
        if (c != nullptr) {
            // weak_ptr::lock()
            std::int32_t v = c->use;
            for (;;) {
                if (v == 0) {
                    c = nullptr;
                    break;
                }
                if (__atomic_compare_exchange_n(&c->use, &v, v + 1, false, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE))
                    break;
            }
            if (c != nullptr) {
                if (v == 0x7fffffff) __builtin_trap();
                if (c->use != 0) obj = F<void*>(it, 0);
            }
        }
        if (obj != nullptr) {
            std::uint64_t len = F<std::uint64_t>(obj, 0x28);
            if (len == cap->prefix.len &&
                (len == 0 || sub_1409e1468(F<const char*>(obj, 0x20), cap->prefix.p, len) == 0) &&
                id == F<std::uint64_t>(obj, 0x18) && B(obj, 0xb0) == 0) {
                B(obj, 0xb0) = 1;
                changed = true;
            }
            it += 16;
            StrongReleaseInline(c);
            continue;
        }
        // expired (or empty) observer: erase it from the vector
        std::uint8_t* end = F<std::uint8_t*>(m, 0xd8);
        std::uint8_t* q = it + 16;
        if (end != q) {
            for (; q != end; q += 16) {
                std::uint64_t a = F<std::uint64_t>(q, 0);
                std::uint64_t b = F<std::uint64_t>(q, 8);
                SpCounted430* old = *reinterpret_cast<SpCounted430**>(q - 8);
                F<std::uint64_t>(q, 0) = 0;
                F<std::uint64_t>(q, 8) = 0;
                *reinterpret_cast<std::uint64_t*>(q - 16) = a;
                *reinterpret_cast<std::uint64_t*>(q - 8) = b;
                if (old != nullptr) WeakRelease(old);
            }
            q = F<std::uint8_t*>(m, 0xd8);
        }
        SpCounted430* lc = *reinterpret_cast<SpCounted430**>(q - 8);
        F<std::uint8_t*>(m, 0xd8) = q - 16;
        if (lc != nullptr) WeakRelease(lc);
        if (c != nullptr) sub_1400057b0(c);
    }

    if (EraseMatchingFontNodes(m, 0xa8, 0xc8, &cap->prefix, id)) changed = true;
    if (EraseMatchingFontNodes(m, 0x78, 0x98, &cap->prefix, id)) changed = true;
    if (changed) {
        std::int64_t gen = F<std::int64_t>(m, 0xf0);
        if (gen != -1) F<std::int64_t>(m, 0xf0) = gen + 1;
    }
    B(m, 0xf8) = 0;
}

namespace {

// Locals of 0x1406f53c0 with the original landing-pad cleanup per stage.
struct ConsoleFrame {
    LuaValue430 text;                       // Value(std::string) built from the line
    alignas(8) std::uint8_t pair[0x58];     // pair<const string, Value>: key +0x00, value +0x20
    alignas(8) std::uint8_t map[0x30];      // map<string, Value>: header +0x08, count +0x28
    LuaValue430 payload;                    // Value(map)
    CxxString430 name;                      // "client.console"
    int stage = 0;
    ~ConsoleFrame() {
        if (stage >= 3) {
            sub_140acf650(&name);
            if (payload.index != 0xff) sub_140633600(&payload);
            sub_1406336a0(F<RbNode430*>(map, 0x10));
        }
        if (stage >= 2) sub_140633660(pair);
        if (stage >= 1 && text.index != 0xff) sub_140633600(&text);
    }
};

}  // namespace

// ---------------------------------------------------------------- 0x1406f53c0
// Forwards a console line to every subscriber as native event
// "client.console" with payload {text = line}.
void SessionDispatchConsole(void** self, CxxString430* line) {
    void* s = *self;
    if (B(s, 0x22c) != 0) ThrowLogicError(GB_GP(const char, 0x140c9da40));  // "client Lua session entry is not reentrant"
    void** rt = F<void**>(s, 0xc8);
    if (rt == nullptr) return;
    if (B(*rt, 0x280) == 0) return;
    if (B(s, 0x22a) != 0) return;
    if (B(s, 0x22d) != 0) return;
    if (B(s, 0x22b) != 0) {
        void** w = F<void**>(s, 0xd0);
        if (w == nullptr) return;
        if (F<std::int32_t>(*w, 0x68) != 7) return;
    }
    if (line->len > 0x800) return;
    if (sub_140a3ad40(line, 0, 0) != static_cast<std::uint64_t>(-1)) return;

    RbNode430* hdr = reinterpret_cast<RbNode430*>(reinterpret_cast<std::uint8_t*>(s) + 0x1d0);
    for (RbNode430* n = F<RbNode430*>(s, 0x1e0); n != hdr; n = sub_140aec260(n)) {
        ConsoleFrame f;
        void* runtime = F<void*>(s, 0xc8);
        alignas(16) std::uint8_t key32[32];

        // Value text{std::string(line)}
        CxxString430* ts = reinterpret_cast<CxxString430*>(f.text.storage);
        ts->p = ts->buf;
        sub_1400883a0(ts, line->p, line->len);
        f.text.index = 4;
        f.stage = 1;

        // pair<const string, Value>{"text", std::move(text)}
        CxxString430* pk = reinterpret_cast<CxxString430*>(f.pair);
        CxxString430* pv = reinterpret_cast<CxxString430*>(f.pair + 0x20);
        pk->p = pk->buf;
        std::memcpy(pk->buf, "text", 4);
        pk->buf[4] = 0;
        pk->len = 4;
        pv->p = pv->buf;
        std::uint64_t tl = ts->len;
        if (ts->p == ts->buf) {
            std::uint32_t cnt = static_cast<std::uint32_t>(tl + 1) & 0x3f;
            for (std::uint32_t i = 0; i < cnt; ++i) pv->buf[i] = ts->buf[i];
        } else {
            pv->p = ts->p;
            pv->cap = ts->cap;
        }
        pv->len = tl;
        ts->p = ts->buf;
        ts->buf[0] = 0;
        ts->len = 0;
        f.pair[0x50] = 4;
        f.stage = 2;

        // map<string, Value>{pair}
        struct {
            void* ptr;
            std::uint64_t n;
        } il{f.pair, 1};
        sub_1406348f0(f.map, &il);

        // Value payload{std::move(map)}
        void* mh = f.map + 8;
        void* ph = f.payload.storage + 8;
        RbNode430* root = F<RbNode430*>(f.map, 0x10);
        if (root != nullptr) {
            F<std::int32_t>(f.payload.storage, 8) = F<std::int32_t>(f.map, 8);
            F<RbNode430*>(f.payload.storage, 0x10) = root;
            F<void*>(f.payload.storage, 0x18) = F<void*>(f.map, 0x18);
            F<void*>(f.payload.storage, 0x20) = F<void*>(f.map, 0x20);
            root->parent = static_cast<RbNode430*>(ph);
            F<std::uint64_t>(f.payload.storage, 0x28) = F<std::uint64_t>(f.map, 0x28);
            F<std::uint64_t>(f.map, 0x28) = 0;
            F<void*>(f.map, 0x20) = mh;
            F<RbNode430*>(f.map, 0x10) = nullptr;
            F<void*>(f.map, 0x18) = mh;
        } else {
            F<RbNode430*>(f.payload.storage, 0x10) = nullptr;
            F<void*>(f.payload.storage, 0x18) = ph;
            F<std::int32_t>(f.payload.storage, 8) = 0;
            F<void*>(f.payload.storage, 0x20) = ph;
            F<std::uint64_t>(f.payload.storage, 0x28) = 0;
        }
        f.payload.index = 6;

        f.name.p = f.name.buf;
        std::memcpy(f.name.buf, "client.console", 14);
        f.name.buf[14] = 0;
        f.name.len = 14;
        f.stage = 3;
        std::memcpy(key32, GB_GP(const std::uint8_t, 0x140c9e620), 32);
        sub_14070d6d0(runtime, reinterpret_cast<std::uint8_t*>(n) + 0x20, &f.name, &f.payload, key32);

        // normal-path destruction (same order as the original)
        f.stage = 0;
        if (f.name.p != f.name.buf) sub_140af1ff0(f.name.p, f.name.cap + 1);
        if (f.payload.index != 0xff) sub_140633600(&f.payload);
        sub_1406336a0(F<RbNode430*>(f.map, 0x10));
        if (f.pair[0x50] != 0xff) sub_140633600(reinterpret_cast<LuaValue430*>(f.pair + 0x20));
        if (pk->p != pk->buf) sub_140af1ff0(pk->p, pk->cap + 1);
        if (f.text.index != 0xff) sub_140633600(&f.text);
    }
}

// ---------------------------------------------------------------- 0x1406f45a0
// ClientLuaSession::Implementation: replace the client asset owner
// (std::shared_ptr at *assets) and rebind every model that depends on it.
void SessionSetAssets(void** self, SpHold* assets) {
    std::uint8_t* s = static_cast<std::uint8_t*>(*self);
    if (s[0x22c] != 0) ThrowLogicError(GB_GP(const char, 0x140c9da40));  // "client Lua session entry is not reentrant"
    if (assets->p == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140c9da70));  // "client asset owner is required"
    if (F<void*>(s, 0xc8) != nullptr || s[0x270] != 0)
        ThrowLogicError(GB_GP(const char, 0x140c9da90));  // "stop client Lua and asset preparation ..."
    if (F<void*>(s, 0x178) == assets->p) return;

    s[0x22c] = 1;
    try {
        SpHold a{nullptr, nullptr};
        sub_1404dc7a0(&a.c, &a.p, assets);
        SpHold b{nullptr, nullptr};
        sub_140b806b8(&b.c, &b.p, assets, s + 0x158);
        alignas(16) std::uint8_t scratch[192];
        sub_140648050(scratch, F<void*>(s, 0x178));
        sub_140648050(scratch, assets->p);

        // dialog model
        void* dlg = *F<void**>(s, 0xe8);
        if (B(dlg, 0x140) != 0) ThrowLogicError(GB_GP(const char, 0x140c9dad6));  // "dialog model is not reentrant"
        if (SpCounted430* c = F<SpCounted430*>(dlg, 0x100)) {
            SpAddRefChecked(c);
            sub_1400057b0(c);
        }

        // HUD model
        void* hud = F<void*>(s, 0xd8);
        if (hud != nullptr) {
            void* hm = *static_cast<void**>(hud);
            if (B(hm, 0x58) != 0) ThrowLogicError(GB_GP(const char, 0x140c9daf4));  // "HUD model is not reentrant"
            SpCounted430* c = F<SpCounted430*>(hm, 0x18);
            if (c != nullptr) {
                SpAddRefChecked(c);
                sub_1400057b0(c);
                hud = F<void*>(s, 0xd8);
            }
            if (hud != nullptr) {
                SpHold t{assets->p, assets->c};
                if (t.c != nullptr) SpAddRefChecked(t.c);
                sub_14067a020(hud, &t);
            }
        }

        {
            void* dialog = F<void*>(s, 0xe8);
            SpHold t{assets->p, assets->c};
            if (t.c != nullptr) SpAddRefChecked(t.c);
            sub_1406b7d30(dialog, &t);
        }

        // store owner
        {
            void** store = F<void**>(s, 0xf8);
            SpHold x{assets->p, assets->c};
            if (x.c != nullptr) SpAddRefChecked(x.c);
            if (x.p == nullptr) ThrowInvalidArgument(GB_GP(const char, 0x140c9db0f));  // "store requires asset owner"
            void* st = *store;
            if (F<void*>(st, 0x330) != x.p) {
                sub_1406975a0(st);
                SpCounted430* old = F<SpCounted430*>(st, 0x338);
                F<void*>(st, 0x330) = x.p;
                F<SpCounted430*>(st, 0x338) = x.c;
                x.c = nullptr;
                if (old != nullptr) sub_1400057b0(old);
            }
        }

        sub_14063df80(F<void*>(s, 0x168));

        // costume model
        void* cm = *F<void**>(s, 0x198);
        if (B(cm, 0x60) != 0) ThrowLogicError(GB_GP(const char, 0x140c9db30));  // "costume model is not reentrant"
        B(cm, 0x60) = 1;
        sub_14069b080(F<void*>(cm, 0x30));
        B(cm, 0x60) = 0;
        F<void*>(cm, 0x30) = nullptr;
        F<void*>(cm, 0x38) = static_cast<std::uint8_t*>(cm) + 0x28;
        F<void*>(cm, 0x40) = static_cast<std::uint8_t*>(cm) + 0x28;
        F<std::uint64_t>(cm, 0x58) = 0;
        F<std::uint64_t>(cm, 0x48) = 0;
        F<std::uint64_t>(cm, 0x50) = 0;

        sub_14065f690(F<void*>(s, 0x188));
        sub_14064ff70(F<void*>(s, 0x178));

        // assets_ = std::move(*assets); +0x188 = std::move(a); +0x198 = std::move(b)
        void* np = assets->p;
        SpCounted430* nc = assets->c;
        assets->p = nullptr;
        assets->c = nullptr;
        SpCounted430* old = F<SpCounted430*>(s, 0x180);
        F<void*>(s, 0x178) = np;
        F<SpCounted430*>(s, 0x180) = nc;
        if (old != nullptr) sub_1400057b0(old);
        old = F<SpCounted430*>(s, 0x190);
        F<void*>(s, 0x188) = a.p;
        F<SpCounted430*>(s, 0x190) = a.c;
        a.c = nullptr;
        if (old != nullptr) sub_1400057b0(old);
        old = F<SpCounted430*>(s, 0x1a0);
        F<void*>(s, 0x198) = b.p;
        F<SpCounted430*>(s, 0x1a0) = b.c;
        b.c = nullptr;
        if (old != nullptr) sub_1400057b0(old);
    } catch (...) {
        s[0x22c] = 0;
        if (s[0x22d] != 0) {
            s[0x22a] = 1;
            sub_140b81c70(s);
        }
        throw;
    }

    s[0x22c] = 0;
    if (s[0x22d] == 0) return;
    s[0x22a] = 1;
    sub_1406e4110(s, 0);
    void** hp = F<void**>(s, 0xd0);
    if (hp == nullptr) return;
    void* hm = *hp;
    if (B(hm, 0x92) == 0) {
        sub_14071df70(hm);
        return;
    }
    B(hm, 0x93) = 1;
}


namespace {

// std::_Rb_tree<string, pair<const string, Value>>::_Reuse_or_alloc_node
struct ReuseOrAlloc430 {
    RbNode430* root;              // +0x00
    RbNode430* nodes;             // +0x08
    void* tree;                   // +0x10
};

// _Reuse_or_alloc_node::_M_extract
inline RbNode430* ReuseExtract(ReuseOrAlloc430* g) {
    RbNode430* node = g->nodes;
    if (node == nullptr) return nullptr;
    RbNode430* par = node->parent;
    g->nodes = par;
    if (par == nullptr) {
        g->root = nullptr;
    } else if (par->right == node) {
        RbNode430* l = par->left;
        par->right = nullptr;
        if (l != nullptr) {
            while (l->right != nullptr) l = l->right;
            RbNode430* ll = l->left;
            g->nodes = l;
            if (ll != nullptr) g->nodes = ll;
        }
    } else {
        par->left = nullptr;
    }
    return node;
}

// std::_UninitDestroyGuard<Value*>
struct UninitGuard430 {
    LuaValue430* first;
    LuaValue430** cur;
};

// Inlined copy-construction of gt::lua::Value at node+0x40 from src+0x40
// (map node: key string +0x20, value +0x40, value index +0x70).
inline void NodeValueCopyInline(std::uint8_t* dn, const std::uint8_t* sn) {
    LuaValue430* dv = reinterpret_cast<LuaValue430*>(dn + 0x40);
    const LuaValue430* sv = reinterpret_cast<const LuaValue430*>(sn + 0x40);
    dv->index = 0xff;
    std::int64_t idx = static_cast<std::int8_t>(sv->index);
    switch (static_cast<std::uint64_t>(idx)) {
    case 0:
        break;
    case 1:
        dv->storage[0] = sv->storage[0];
        break;
    case 2:
    case 3:
        std::memcpy(dv->storage, sv->storage, 8);
        break;
    case 4: {
        CxxString430* ds = reinterpret_cast<CxxString430*>(dv->storage);
        const CxxString430* ss = reinterpret_cast<const CxxString430*>(sv->storage);
        ds->p = ds->buf;
        sub_1400883a0(ds, ss->p, ss->len);
        break;
    }
    case 5: {
        LuaValue430* const* sb = reinterpret_cast<LuaValue430* const*>(sv->storage);
        std::uint64_t bytes = reinterpret_cast<const std::uint8_t*>(sb[1]) -
                              reinterpret_cast<const std::uint8_t*>(sb[0]);
        LuaValue430** db = reinterpret_cast<LuaValue430**>(dv->storage);
        db[2] = nullptr;
        db[0] = nullptr;
        db[1] = nullptr;
        LuaValue430* mem = bytes != 0 ? static_cast<LuaValue430*>(sub_140af2030(bytes)) : nullptr;
        db[0] = mem;
        db[1] = mem;
        db[2] = reinterpret_cast<LuaValue430*>(reinterpret_cast<std::uint8_t*>(mem) + bytes);
        const LuaValue430* last = sb[1];
        const LuaValue430* it = sb[0];
        LuaValue430* cur = mem;
        UninitGuard430 guard{mem, &cur};
        try {
            for (; it != last; ++it) {
                sub_140634010(cur, it);
                ++cur;
            }
        } catch (...) {
            sub_140b8119e(&guard);
            if (db[0] != nullptr)
                sub_140af1ff0(db[0], reinterpret_cast<std::uint8_t*>(db[2]) - reinterpret_cast<std::uint8_t*>(db[0]));
            throw;
        }
        db[1] = cur;
        break;
    }
    case 6: {
        RbNode430* dh = reinterpret_cast<RbNode430*>(dn + 0x48);
        F<RbNode430*>(dn, 0x50) = nullptr;
        RbNode430* sroot = F<RbNode430*>(const_cast<std::uint8_t*>(sn), 0x50);
        F<std::int32_t>(dn, 0x48) = 0;
        F<RbNode430*>(dn, 0x58) = dh;
        F<RbNode430*>(dn, 0x60) = dh;
        F<std::uint64_t>(dn, 0x68) = 0;
        if (sroot != nullptr) {
            RbNode430* root = sub_140633bd0(sroot, dh);
            RbNode430* l = root;
            RbNode430* q;
            do {
                q = l;
                l = l->left;
            } while (l != nullptr);
            F<RbNode430*>(dn, 0x58) = q;
            RbNode430* r = root;
            do {
                q = r;
                r = r->right;
            } while (r != nullptr);
            std::uint64_t cnt = F<std::uint64_t>(const_cast<std::uint8_t*>(sn), 0x68);
            F<RbNode430*>(dn, 0x60) = q;
            F<RbNode430*>(dn, 0x50) = root;
            F<std::uint64_t>(dn, 0x68) = cnt;
        }
        break;
    }
    default:
        dv->index = 0xff;
        return;
    }
    dv->index = sv->index;
}

// _Reuse_or_alloc_node::operator()(const pair&) for the loop nodes (inline copy).
inline RbNode430* CloneNodeInline(const RbNode430* x, ReuseOrAlloc430* g) {
    const std::uint8_t* sn = reinterpret_cast<const std::uint8_t*>(x);
    const CxxString430* skey = reinterpret_cast<const CxxString430*>(sn + 0x20);
    RbNode430* node = ReuseExtract(g);
    std::uint8_t* dn;
    if (node != nullptr) {
        dn = reinterpret_cast<std::uint8_t*>(node);
        if (dn[0x70] != 0xff) sub_140633600(reinterpret_cast<LuaValue430*>(dn + 0x40));
        StrFreeAt(dn, 0x20);
    } else {
        node = static_cast<RbNode430*>(sub_140af2030(0x78));
        dn = reinterpret_cast<std::uint8_t*>(node);
    }
    CxxString430* dkey = reinterpret_cast<CxxString430*>(dn + 0x20);
    try {
        dkey->p = dkey->buf;
        sub_1400883a0(dkey, skey->p, skey->len);
        try {
            NodeValueCopyInline(dn, sn);
        } catch (...) {
            if (dn[0x70] != 0xff) sub_140633600(reinterpret_cast<LuaValue430*>(dn + 0x40));
            sub_140acf650(dkey);
            throw;
        }
    } catch (...) {
        sub_140af1ff0(node, 0x78);
        throw;
    }
    return node;
}

}  // namespace

// ---------------------------------------------------------------- 0x1406fc010
// std::_Rb_tree<std::string, std::pair<const std::string, gt::lua::Value>, ...>
//   ::_M_copy<false, _Reuse_or_alloc_node>(x, p, gen)
RbNode430* MapCopyReuse(const RbNode430* x, RbNode430* p, ReuseOrAlloc430* gen) {
    const std::uint8_t* sn = reinterpret_cast<const std::uint8_t*>(x);
    const CxxString430* skey = reinterpret_cast<const CxxString430*>(sn + 0x20);
    RbNode430* top = ReuseExtract(gen);
    std::uint8_t* dn;
    if (top != nullptr) {
        dn = reinterpret_cast<std::uint8_t*>(top);
        sub_140633660(dn + 0x20);
    } else {
        top = static_cast<RbNode430*>(sub_140af2030(0x78));
        dn = reinterpret_cast<std::uint8_t*>(top);
    }
    CxxString430* dkey = reinterpret_cast<CxxString430*>(dn + 0x20);
    try {
        dkey->p = dkey->buf;
        sub_1400883a0(dkey, skey->p, skey->len);
        try {
            sub_140634010(reinterpret_cast<LuaValue430*>(dn + 0x40),
                          reinterpret_cast<const LuaValue430*>(sn + 0x40));
        } catch (...) {
            sub_140acf650(dkey);
            throw;
        }
    } catch (...) {
        sub_140af1ff0(top, 0x78);
        throw;
    }
    std::int32_t color = x->color;
    top->right = nullptr;
    top->left = nullptr;
    top->parent = p;
    top->color = color;
    try {
        if (x->right != nullptr) top->right = sub_1406fc010(x->right, top, static_cast<void*>(gen));
        RbNode430* pp = top;
        for (const RbNode430* xs = x->left; xs != nullptr; xs = xs->left) {
            RbNode430* y = CloneNodeInline(xs, gen);
            std::int32_t c = xs->color;
            y->right = nullptr;
            y->left = nullptr;
            y->color = c;
            pp->left = y;
            y->parent = pp;
            if (xs->right != nullptr) y->right = sub_1406fc010(xs->right, y, gen);
            pp = y;
        }
    } catch (...) {
        sub_1406336a0(top);
        throw;
    }
    return top;
}


namespace {

// std::function<...> (GCC): functor storage (16 bytes), manager, invoker.
struct StdFunction430 {
    void* storage[2];
    bool (*manager)(void*, void*, int);
    void* invoker;
};

// The three std::function members returned by MakeClientLuaFontBindings.
struct FontBindings430 {
    StdFunction430 fn[3];
};
static_assert(sizeof(FontBindings430) == 0x60);

// One `result.fn[i] = lambda{fonts, package}` step of 0x1406fc850.
inline void AssignFontLambda(FontBindings430* result, int i, const SpHold* fonts, const CxxString430* pkg,
                             void* manager, void* invoker, bool skip_trivial) {
    void* sp_p = fonts->p;
    SpCounted430* sp_c = fonts->c;
    if (sp_c != nullptr) SpAddRefChecked(sp_c);
    CxxString430 tmp;
    tmp.p = tmp.buf;
    FontBindingCapture430* d;
    try {
        sub_1400883a0(&tmp, pkg->p, pkg->len);
        d = static_cast<FontBindingCapture430*>(sub_140af2030(0x30));
    } catch (...) {
        if (tmp.p != tmp.buf) sub_140af1ff0(tmp.p, tmp.cap + 1);
        if (sp_c != nullptr) sub_1400057b0(sp_c);
        sub_140632440(result);
        throw;
    }
    d->fonts = sp_p;
    d->fonts_ctrl = sp_c;
    sp_p = nullptr;
    sp_c = nullptr;
    d->prefix.p = d->prefix.buf;
    std::uint64_t len = tmp.len;
    if (tmp.p == tmp.buf) {
        std::memcpy(d->prefix.buf, tmp.buf, static_cast<std::uint32_t>(len + 1));
    } else {
        d->prefix.p = tmp.p;
        d->prefix.cap = tmp.cap;
    }
    d->prefix.len = len;
    tmp.p = tmp.buf;
    tmp.buf[0] = 0;
    tmp.len = 0;

    StdFunction430 old = result->fn[i];
    result->fn[i].storage[0] = d;
    result->fn[i].storage[1] = nullptr;
    result->fn[i].manager = reinterpret_cast<bool (*)(void*, void*, int)>(manager);
    result->fn[i].invoker = invoker;
    bool destroy = old.manager != nullptr;
    if (skip_trivial && GB_RUNTIME_TO_VA(reinterpret_cast<void*>(old.manager)) == 0x14071ac40) destroy = false;
    if (destroy) {
        old.manager(&old, &old, 3);
        if (tmp.p != tmp.buf) sub_140af1ff0(tmp.p, tmp.cap + 1);
    }
    if (sp_c != nullptr) sub_1400057b0(sp_c);
}

}  // namespace

// ---------------------------------------------------------------- 0x1406fc850
// gt::lua::MakeClientLuaFontBindings(std::shared_ptr<gt::ClientLuaFonts>, std::string)
FontBindings430* MakeClientLuaFontBindings(FontBindings430* result, SpHold* fonts, CxxString430* package) {
    if (fonts->p == nullptr || package->len == 0 || package->len > 0x80 ||
        sub_140a3ad40(package, '.', 0) == static_cast<std::uint64_t>(-1) ||
        sub_140a3ad40(package, 0, 0) != static_cast<std::uint64_t>(-1))
        ThrowInvalidArgument(GB_GP(const char, 0x140c9dd38));  // "font bindings require model and qualified package"
    std::memset(result, 0, sizeof(FontBindings430));
    AssignFontLambda(result, 0, fonts, package, GB_G(void*, 0x140c9e640), reinterpret_cast<void*>(&sub_1406fdd90),
                     true);
    AssignFontLambda(result, 1, fonts, package, GB_G(void*, 0x140c9e648), reinterpret_cast<void*>(&sub_1406fddd0),
                     false);
    AssignFontLambda(result, 2, fonts, package, GB_G(void*, 0x140c9e650), reinterpret_cast<void*>(&sub_1406fe2c0),
                     false);
    return result;
}

}  // namespace gt::lua_bridge

GB_HOOK(0x1406f40c0, gt::lua_bridge::SessionCanDispatch)
GB_HOOK(0x1406f4130, gt::lua_bridge::DestroyVectorRange)
GB_HOOK(0x1406f4190, gt::lua_bridge::ValueMoveAssignVisit)
GB_HOOK(0x1406f4c30, gt::lua_bridge::FontModelSpDispose)
GB_HOOK(0x1406f4f40, gt::lua_bridge::SpDispose340)
GB_HOOK(0x1406f51f0, gt::lua_bridge::RegisterNativeEventName)
GB_HOOK(0x1406fbf30, gt::lua_bridge::NetSendLambdaManager)
GB_HOOK(0x1406fd280, gt::lua_bridge::FontRequestLambdaManager)
GB_HOOK(0x1406fd3c0, gt::lua_bridge::FontU64LambdaManager)
GB_HOOK(0x1406fd500, gt::lua_bridge::FontVoidLambdaManager)
GB_HOOK(0x1406fd640, gt::lua_bridge::RejectUnknownFontFields)
GB_HOOK(0x1406fd740, gt::lua_bridge::FontRequest)
GB_HOOK(0x1406fdd90, gt::lua_bridge::FontRequestInvoke)
GB_HOOK(0x1406fddd0, gt::lua_bridge::FontReleaseScope)
GB_HOOK(0x1406f53c0, gt::lua_bridge::SessionDispatchConsole)
GB_HOOK(0x1406f45a0, gt::lua_bridge::SessionSetAssets)
GB_HOOK(0x1406fc010, gt::lua_bridge::MapCopyReuse)
GB_HOOK(0x1406fc850, gt::lua_bridge::MakeClientLuaFontBindings)
