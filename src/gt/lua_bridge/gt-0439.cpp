// Batch gt-0439 (index 438): 0x140729d00 .. 0x140734754.
//
// gt::lua::MakeClientLua{Store,Avatar,Costume}Bindings (three std::function
// objects each), the _M_manager / _M_invoke helpers of their lambdas, the
// package-erase lambdas, the nameplate / particle / tile field readers of
// std::map<std::string, gt::lua::Value> and the particle / tile field setters.
//
// Translated from the disassembly (rebuild-asm/text/chunks/140729d00.asm) with
// the ida-full Hex-Rays output as a hint.  Notable differences from Hex-Rays:
//   * 0x140666100 (map find) is an .isra clone taking (map, key data, key
//     length), not a std::string*;
//   * the erase lambdas / field readers return void / a pointer, Hex-Rays'
//     "double" results are xmm0 garbage;
//   * the costume-entry teardown swallows exceptions of 0x1406aa320 /
//     0x1406474b0 (__cxa_begin_catch / __cxa_end_catch pads).
// Exceptions are raised like the original: __cxa_allocate_exception,
// std::invalid_argument (0x140ac6080 / 0x140ac60b0, typeinfo pointer in
// 0x140d06aa0, dtor 0x140ac61e0) or std::logic_error (0x140aa5ba0, typeinfo
// pointer 0x140d06a10, dtor 0x140aa5e20), __cxa_throw; the exception object is
// freed when its constructor throws.  Landing pads are reproduced with RAII
// guards in the order of the original pads.
//
// Not converted here: 0x140729d00 and 0x14072e480 (see manifest).
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_438_types.hpp"

using gt::b438::BindingCapture;
using gt::b438::FieldNode;
using gt::b438::FnManager;
using gt::b438::LuaBindings;
using gt::b438::LuaValue;
using gt::b438::PackageCapture;
using gt::b438::StdFunction;
using gt::b438::Str;

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2030(std::uint64_t size);                           // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                   // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                           // __cxa_allocate_exception
void sub_140af2410(void* ex);                                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);   // __cxa_throw
void sub_140ac6080(void* self, const char* msg);                   // std::invalid_argument(const char*)
void sub_140ac60b0(void* self, const Str* msg);                    // std::invalid_argument(const std::string&)
void sub_140ac61e0(void* self);                                    // ~invalid_argument
void sub_140aa5ba0(void* self, const char* msg);                   // std::logic_error(const char*)
void sub_140aa5e20(void* self);                                    // ~logic_error
[[noreturn]] void sub_140b99940(const char* msg);                  // std::__throw_logic_error
std::int64_t sub_140a3ad40(const Str* s, char c, std::uint64_t pos);  // string::find(char, pos)
void sub_1400883a0(Str* s, const char* p, std::uint64_t n);        // string::_M_construct(p, n)
void sub_140075c40(Str* s, const char* lit, void* alloc);          // string(const char*, const allocator&)
Str* sub_140ad0ee0(Str* s, const char* lit);                       // string::append(const char*)
void sub_140ad27c0(Str* dst, Str* src);                            // string(string&&)
char* sub_140ad2550(Str* s, std::uint64_t* cap, std::uint64_t old); // string::_M_create
void sub_140acf650(Str* s);                                        // string::_M_dispose
bool sub_140076850(const Str* s, const char* lit);                 // string == const char*
void sub_1400057b0(void* ctrl);                                    // _Sp_counted_base::_M_release
void* sub_140aec260(void* node);                                   // _Rb_tree_increment
void* sub_140aec890(void* node, void* header);                     // _Rb_tree_rebalance_for_erase
void* sub_140af21a0(void* ex);                                     // __cxa_begin_catch
void sub_140af2340();                                              // __cxa_end_catch

// original code
void sub_140632440(LuaBindings* b);                                // ~bindings (three std::function)
bool sub_14071ac40(void* dest, const void* src, int op);
void sub_14072e480(void* result, BindingCapture* cap, Str* package, void* sv, std::uint64_t id,
                   const LuaValue* value);
void* sub_140666100(void* map, const char* key, std::uint64_t len); // map<string,Value>::find (isra)
void sub_1406aa320(void* owner, void* key, std::uint64_t handle);
void sub_1406474b0(void* owner, void* key, std::uint64_t handle);
std::uint64_t sub_1406aa4c0(void* owner, void* key, std::uint64_t arg);
std::uint64_t sub_1406aa640(void* owner, void* key);
std::uint64_t sub_140732170(const LuaValue* v);
double sub_140732200(const LuaValue* v);
std::uint64_t sub_140733840(const LuaValue* v, std::uint64_t max);
double sub_1407338d0(const LuaValue* v);
}

namespace gt::lua_bridge {

namespace {

template <typename T>
inline T& F(void* base, std::ptrdiff_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
}

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

[[noreturn]] void ThrowInvalidArgument(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140ac6080(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

[[noreturn]] void ThrowLogicError(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140aa5ba0(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

struct StrOutGuard {
    Str* s;
    ~StrOutGuard() {
        if (s != nullptr) sub_140acf650(s);
    }
};

// throw std::invalid_argument(std::string(prefix) + name)
[[noreturn]] void ThrowMissingField(const char* prefix, const char* name) {
    void* ex = sub_140af2120(16);
    ExFreeGuard ex_guard{ex};
    Str a;
    char alloc;
    sub_140075c40(&a, prefix, &alloc);
    StrOutGuard a_guard{&a};
    Str* r = sub_140ad0ee0(&a, name);
    Str b;
    sub_140ad27c0(&b, r);
    StrOutGuard b_guard{&b};
    sub_140ac60b0(ex, &b);
    b_guard.s = nullptr;
    sub_140acf650(&b);
    a_guard.s = nullptr;
    sub_140acf650(&a);
    ex_guard.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

inline void AddRefOrTrap(void* ctrl) {
    std::int32_t old = __atomic_fetch_add(
        reinterpret_cast<std::int32_t*>(static_cast<char*>(ctrl) + 8), 1, __ATOMIC_SEQ_CST);
    if (old == 0x7fffffff) __builtin_trap();  // ud2
}

inline void DisposeInline(Str* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// map<string, Value>::find with a temporary std::string key, then .at-style throw.
LuaValue* FindField(void* map, const char* name, const char* missing_prefix) {
    Str key;
    key.p = key.buf;
    std::uint64_t len = std::strlen(name);
    std::uint64_t cap = len;
    void* node;
    if (len > 0xf) {
        key.p = sub_140ad2550(&key, &cap, 0);
        key.cap = cap;
        std::memcpy(key.p, name, len);
        key.p[cap] = 0;
        key.n = cap;
        char* data = key.p;
        node = sub_140666100(map, data, cap);
        if (data != key.buf) sub_140af1ff0(data, key.cap + 1);
    } else if (len == 1) {
        key.buf[0] = name[0];
        key.buf[1] = 0;
        key.n = 1;
        node = sub_140666100(map, key.buf, 1);
    } else if (len == 0) {
        key.buf[0] = 0;
        key.n = 0;
        node = sub_140666100(map, key.buf, 0);
    } else {
        std::memcpy(key.buf, name, len);
        key.p[cap] = 0;
        key.n = cap;
        char* data = key.p;
        node = sub_140666100(map, data, cap);
        if (data != key.buf) sub_140af1ff0(data, key.cap + 1);
    }
    if (node == static_cast<char*>(map) + 8) ThrowMissingField(missing_prefix, name);
    return reinterpret_cast<LuaValue*>(static_cast<char*>(node) + 0x40);
}

// ---- lambda managers / binding makers --------------------------------------

struct CloneGuard {
    BindingCapture* block;
    ~CloneGuard() {
        if (block != nullptr) {
            if (block->ctrl != nullptr) sub_1400057b0(block->ctrl);
            sub_140af1ff0(block, 0x30);
        }
    }
};

inline std::uint64_t BindingLambdaManager(void** dest, void* const* source, int op, void* type_info) {
    if (op == 0) {
        *dest = type_info;
        return 0;
    }
    if (op == 1) {
        *dest = *source;
        return 0;
    }
    if (op == 2) {
        BindingCapture* src = static_cast<BindingCapture*>(*source);
        BindingCapture* dst = static_cast<BindingCapture*>(sub_140af2030(0x30));
        std::memcpy(dst, src, 16);  // movdqu: object + ctrl
        void* ctrl = dst->ctrl;
        if (ctrl != nullptr) AddRefOrTrap(ctrl);
        CloneGuard guard{dst};
        dst->package.p = dst->package.buf;
        sub_1400883a0(&dst->package, src->package.p, src->package.n);
        guard.block = nullptr;
        *dest = dst;
        return 0;
    }
    if (op == 3) {
        BindingCapture* p = static_cast<BindingCapture*>(*dest);
        if (p != nullptr) {
            sub_140acf650(&p->package);
            if (p->ctrl != nullptr) sub_1400057b0(p->ctrl);
            sub_140af1ff0(p, 0x30);
        }
    }
    return 0;
}

struct CtrlGuard {
    void* ctrl;
    ~CtrlGuard() {
        if (ctrl != nullptr) sub_1400057b0(ctrl);
    }
};

struct StrDisposeGuard {
    Str* s;
    ~StrDisposeGuard() {
        if (s != nullptr) DisposeInline(s);
    }
};

struct BindingsGuard {
    LuaBindings* b;
    ~BindingsGuard() {
        if (b != nullptr) sub_140632440(b);
    }
};

// One binding: shared_ptr copy + package copy moved into a 0x30-byte functor,
// then std::function move-assign into *slot.
void BuildBinding(StdFunction* slot, const void* const* model, const Str* package, FnManager manager,
                  void* invoker, bool check_empty_manager) {
    void* obj = const_cast<void*>(model[0]);
    void* ctrl = const_cast<void*>(model[1]);
    if (ctrl != nullptr) AddRefOrTrap(ctrl);
    CtrlGuard ctrl_guard{ctrl};
    Str tmp;
    tmp.p = tmp.buf;
    sub_1400883a0(&tmp, package->p, package->n);
    StrDisposeGuard tmp_guard{&tmp};
    BindingCapture* block = static_cast<BindingCapture*>(sub_140af2030(0x30));
    tmp_guard.s = nullptr;
    block->object = obj;
    block->ctrl = ctrl;
    ctrl_guard.ctrl = nullptr;  // moved into the functor
    block->package.p = block->package.buf;
    std::uint64_t n = tmp.n;
    if (tmp.p == tmp.buf) {
        std::memcpy(block->package.buf, tmp.buf, static_cast<std::uint32_t>(n + 1));
    } else {
        block->package.p = tmp.p;
        block->package.cap = tmp.cap;
    }
    block->package.n = n;
    StdFunction old;
    old.functor[0] = slot->functor[0];
    old.functor[1] = slot->functor[1];
    FnManager old_manager = slot->manager;
    old.manager = old_manager;
    old.invoker = slot->invoker;
    tmp.p = tmp.buf;
    slot->functor[0] = block;
    slot->functor[1] = nullptr;
    tmp.buf[0] = 0;
    tmp.n = 0;
    slot->manager = manager;
    slot->invoker = invoker;
    bool call_old = check_empty_manager
                        ? (old_manager != &sub_14071ac40 && old_manager != nullptr)
                        : (old_manager != nullptr);
    if (call_old) {
        old_manager(&old, &old, 3);
        DisposeInline(&tmp);
    }
    // the moved-from local shared_ptr holds no control block any more
}

// ---- costume entry teardown (inlined ~unique_ptr<CostumeEntry>) -------------

inline void DisposeStrAt(char* s) {
    char* p = F<char*>(s, 0);
    if (p != s + 0x10) sub_140af1ff0(p, F<std::uint64_t>(s, 0x10) + 1);
}

inline void ReleaseHandle(char* e, std::ptrdiff_t off) {
    std::uint64_t h = F<std::uint64_t>(e, off);
    if (h != 0) {
        try {
            sub_1406aa320(F<void*>(e, 0x8), e + 0x10, h);
        } catch (...) {
        }
    }
}

void DestroyCostumeEntry(char* e) {
    ReleaseHandle(e, 0x690);
    ReleaseHandle(e, 0x6e0);
    ReleaseHandle(e, 0x730);
    ReleaseHandle(e, 0x780);
    if (F<std::uint64_t>(e, 0x38) != 0) {
        try {
            sub_1406474b0(F<void*>(e, 0x0), e + 0x10, F<std::uint64_t>(e, 0x38));
        } catch (...) {
        }
    }
    char* slot = e + 0x780;
    char* const slot_end = e + 0x640;
    do {
        char* n = F<char*>(slot, 0x28);
        while (n != nullptr) {
            char* next = F<char*>(n, 0);
            sub_140af1ff0(n, 0x20);
            n = next;
        }
        char* buckets = F<char*>(slot, 0x18);
        if (buckets != slot + 0x48) {
            std::uint64_t count = F<std::uint64_t>(slot, 0x20);
            slot -= 0x50;
            sub_140af1ff0(buckets, count * 8);
        } else {
            slot -= 0x50;
        }
    } while (slot_end != slot);
    char* pr = e + 0x630;
    do {
        DisposeStrAt(pr + 0x20);
        DisposeStrAt(pr);
        pr -= 0x60;
    } while (e + 0x30 != pr);
    char* tb = F<char*>(e, 0x78);
    if (tb != nullptr) sub_140af1ff0(tb, static_cast<std::uint64_t>(F<char*>(e, 0x88) - tb));
    char* vend = F<char*>(e, 0x68);
    char* vb = F<char*>(e, 0x60);
    if (vend != vb) {
        do {
            DisposeStrAt(vb + 0x18);
            vb += 0x38;
        } while (vend != vb);
        vb = F<char*>(e, 0x60);
    }
    if (vb != nullptr) sub_140af1ff0(vb, static_cast<std::uint64_t>(F<char*>(e, 0x70) - vb));
    DisposeStrAt(e + 0x10);
    sub_140af1ff0(e, 0x7d0);
}

inline bool KeyEquals(const char* data, std::uint64_t len, const PackageCapture* c) {
    return len == c->pkg_len && (len == 0 || std::memcmp(data, c->pkg_data, len) == 0);
}

// Shared body of 0x140732560 / 0x140732920 (erase costume entries of one package).
void EraseCostumes(PackageCapture* c, bool match_id, std::uint64_t id) {
    char* model = static_cast<char*>(*c->holder);
    if (F<std::uint8_t>(model, 0x60) != 0)
        ThrowLogicError(GB_GP(const char, 0x140ca1458));  // "costume model is not reentrant"
    char* node = F<char*>(model, 0x38);
    char* const header = model + 0x28;
    F<std::uint8_t>(model, 0x60) = 1;
    while (node != header) {
        char* rec = F<char*>(node, 0x28);
        if (!KeyEquals(F<const char*>(rec, 0x10), F<std::uint64_t>(rec, 0x18), c) ||
            (match_id && id != F<std::uint64_t>(rec, 0x30))) {
            node = static_cast<char*>(sub_140aec260(node));
            continue;
        }
        char* next = static_cast<char*>(sub_140aec260(node));
        char* erased = static_cast<char*>(sub_140aec890(node, header));
        char* e = F<char*>(erased, 0x28);
        if (e != nullptr) DestroyCostumeEntry(e);
        sub_140af1ff0(erased, 0x30);
        node = next;
        F<std::uint64_t>(model, 0x48) -= 1;
    }
    F<std::uint8_t>(model, 0x60) = 0;
}

// Shared body of 0x1407323d0 / 0x1407324a0 (erase 0x98-byte map nodes of one package).
void ErasePackageNodes(PackageCapture* c, bool match_id, std::uint64_t id) {
    void** holder = c->holder;
    char* m = static_cast<char*>(*holder);
    char* node = F<char*>(m, 0x18);
    char* header = m + 8;
    while (node != header) {
        if (!KeyEquals(F<const char*>(node, 0x40), F<std::uint64_t>(node, 0x48), c) ||
            (match_id && id != F<std::uint64_t>(node, 0x30))) {
            node = static_cast<char*>(sub_140aec260(node));
            continue;
        }
        char* next = static_cast<char*>(sub_140aec260(node));
        char* erased = static_cast<char*>(sub_140aec890(node, header));
        DisposeStrAt(erased + 0x40);
        sub_140af1ff0(erased, 0x98);
        node = next;
        F<std::uint64_t>(m, 0x28) -= 1;
        m = static_cast<char*>(*holder);
        header = m + 8;
    }
}

}  // namespace

// ---- managers ----------------------------------------------------------------
// 0x14072d310: _M_manager of MakeClientLuaStoreBindings lambda(string_view, u64, Value const&)#1
std::uint64_t StoreBindings_Call_Manager(void** d, void* const* s, int op) {
    return BindingLambdaManager(d, s, op, GB_GP(void, 0x140ca1310));
}
// 0x14072d450: ... Store lambda(unsigned long long)#1
std::uint64_t StoreBindings_U64_Manager(void** d, void* const* s, int op) {
    return BindingLambdaManager(d, s, op, GB_GP(void, 0x140ca1300));
}
// 0x14072d590: ... Store lambda(void)#1
std::uint64_t StoreBindings_Void_Manager(void** d, void* const* s, int op) {
    return BindingLambdaManager(d, s, op, GB_GP(void, 0x140ca12f0));
}
// 0x14072e0c0: ... MakeClientLuaAvatarBindings lambda(string_view, u64, Value const&)#1
std::uint64_t AvatarBindings_Call_Manager(void** d, void* const* s, int op) {
    return BindingLambdaManager(d, s, op, GB_GP(void, 0x140ca12e0));
}
// 0x14072e200: ... Avatar lambda(unsigned long long)#1
std::uint64_t AvatarBindings_U64_Manager(void** d, void* const* s, int op) {
    return BindingLambdaManager(d, s, op, GB_GP(void, 0x140ca12d0));
}
// 0x14072e340: ... Avatar lambda(void)#1
std::uint64_t AvatarBindings_Void_Manager(void** d, void* const* s, int op) {
    return BindingLambdaManager(d, s, op, GB_GP(void, 0x140ca12c0));
}

// ---- binding makers ----------------------------------------------------------
// 0x14072c8e0: gt::lua::MakeClientLuaStoreBindings(shared_ptr<ClientLuaStore>, std::string)
LuaBindings* MakeClientLuaStoreBindings(LuaBindings* result, const void* const* model, const Str* package) {
    if (model[0] == nullptr || package->n == 0 || package->n > 0x80 ||
        sub_140a3ad40(package, '.', 0) == -1 || sub_140a3ad40(package, '\0', 0) != -1) {
        // "store binding requires model and qualified package"
        ThrowInvalidArgument(GB_GP(const char, 0x140ca0688));
    }
    std::memset(result, 0, sizeof(LuaBindings));
    BindingsGuard guard{result};
    BuildBinding(&result->call, model, package, GB_G(FnManager, 0x140ca1388),  // 0x14072d310
                 GB_GP(void, 0x1407320b0), true);
    BuildBinding(&result->on_id, model, package, GB_G(FnManager, 0x140ca1390),  // 0x14072d450
                 GB_GP(void, 0x140727190), false);
    BuildBinding(&result->on_void, model, package, GB_G(FnManager, 0x140ca1398),  // 0x14072d590
                 GB_GP(void, 0x140727240), false);
    guard.b = nullptr;
    return result;
}

// 0x14072d6d0: gt::lua::MakeClientLuaAvatarBindings(shared_ptr<ClientLuaAvatar>, std::string)
LuaBindings* MakeClientLuaAvatarBindings(LuaBindings* result, const void* const* model, const Str* package) {
    if (model[0] == nullptr || package->n == 0)
        ThrowInvalidArgument(GB_GP(const char, 0x140ca06c0));  // "avatar binding requires model and package"
    std::memset(result, 0, sizeof(LuaBindings));
    BindingsGuard guard{result};
    BuildBinding(&result->call, model, package, GB_G(FnManager, 0x140ca13a0),  // 0x14072e0c0
                 GB_GP(void, 0x140729540), true);
    BuildBinding(&result->on_id, model, package, GB_G(FnManager, 0x140ca13a8),  // 0x14072e200
                 GB_GP(void, 0x140726d40), false);
    BuildBinding(&result->on_void, model, package, GB_G(FnManager, 0x140ca13b0),  // 0x14072e340
                 GB_GP(void, 0x140726e00), false);
    guard.b = nullptr;
    return result;
}

// 0x140733d70: costume bindings (model + package)
LuaBindings* MakeClientLuaCostumeBindings(LuaBindings* result, const void* const* model, const Str* package) {
    if (model[0] == nullptr || package->n == 0)
        ThrowInvalidArgument(GB_GP(const char, 0x140ca16d0));  // "costume binding requires model and package"
    std::memset(result, 0, sizeof(LuaBindings));
    BindingsGuard guard{result};
    BuildBinding(&result->call, model, package, GB_G(FnManager, 0x140ca2998),  // 0x140734760
                 GB_GP(void, 0x140735660), true);
    BuildBinding(&result->on_id, model, package, GB_G(FnManager, 0x140ca29a0),  // 0x1407348a0
                 GB_GP(void, 0x140732560), false);
    BuildBinding(&result->on_void, model, package, GB_G(FnManager, 0x140ca29a8),  // 0x1407349e0
                 GB_GP(void, 0x140732920), false);
    guard.b = nullptr;
    return result;
}

// 0x1407320b0: _M_invoke of the Store lambda(string_view, u64, Value const&) (struct return).
void* StoreBindings_Call_Invoke(void* result, BindingCapture** functor, const void* sv, const std::uint64_t* id,
                                const LuaValue* value) {
    BindingCapture* cap = *functor;
    alignas(16) unsigned char sv_copy[16];
    std::memcpy(sv_copy, sv, 16);
    sub_14072e480(result, cap, &cap->package, sv_copy, *id, value);
    return result;
}

// ---- integer / number readers --------------------------------------------------
// 0x140732100: nameplate integer within [lo, hi]
std::int64_t NameplateInteger(const LuaValue* v, std::int64_t lo, std::int64_t hi) {
    if (v->tag != 2 || v->i > hi || v->i < lo)
        ThrowInvalidArgument(GB_GP(const char, 0x140ca13c0));  // "nameplate integer outside its exact range"
    return v->i;
}

// 0x140732170: particle uint32
std::uint64_t ParticleUInt32(const LuaValue* v) {
    if (v->tag != 2 || v->i < 0)
        ThrowInvalidArgument(GB_GP(const char, 0x140ca13f0));  // "particle integer must be nonnegative"
    std::uint64_t r = static_cast<std::uint64_t>(v->i);
    if ((r >> 32) != 0) ThrowInvalidArgument(GB_GP(const char, 0x140ca1418));  // "... exceeds uint32"
    return r;
}

// 0x140732200: particle number
double ParticleNumber(const LuaValue* v) {
    std::uint8_t t = v->tag;
    if (t == 3) return v->d;
    if (t == 2) return static_cast<double>(v->i);
    ThrowInvalidArgument(GB_GP(const char, 0x140ca1438));  // "particle field must be numeric"
}

// 0x1407337d0: tile nonnegative integer
std::int64_t TileInteger(const LuaValue* v) {
    if (v->tag != 2 || v->i < 0)
        ThrowInvalidArgument(GB_GP(const char, 0x140ca15d8));  // "tile integer must be nonnegative"
    return v->i;
}

// 0x140733840: tile integer in [0, max]
std::uint64_t TileIntegerMax(const LuaValue* v, std::uint64_t max) {
    if (v->tag != 2 || v->i < 0)
        ThrowInvalidArgument(GB_GP(const char, 0x140ca15d8));
    std::uint64_t r = static_cast<std::uint64_t>(v->i);
    if (max < r) ThrowInvalidArgument(GB_GP(const char, 0x140ca1600));  // "tile integer exceeds field range"
    return r;
}

// 0x1407338d0: tile number
double TileNumber(const LuaValue* v) {
    std::uint8_t t = v->tag;
    if (t == 3) return v->d;
    if (t == 2) return static_cast<double>(v->i);
    ThrowInvalidArgument(GB_GP(const char, 0x140ca1628));  // "tile numeric field has wrong type"
}

// ---- erase lambdas -------------------------------------------------------------
// 0x140732280: erase the single 0xe8-byte slot object when package and id match.
void ErasePackageSlotById(PackageCapture** functor, const std::uint64_t* id) {
    PackageCapture* c = *functor;
    void** slot = static_cast<void**>(*c->holder);
    char* obj = static_cast<char*>(*slot);
    if (obj == nullptr) return;
    if (!KeyEquals(F<const char*>(obj, 0x18), F<std::uint64_t>(obj, 0x20), c)) return;
    if (*id != F<std::uint64_t>(obj, 0x8)) return;
    *slot = nullptr;
    sub_140acf650(reinterpret_cast<Str*>(obj + 0x18));
    sub_140af1ff0(obj, 0xe8);
}

// 0x140732320: erase the single 0xe8-byte slot object when package matches.
void ErasePackageSlot(PackageCapture** functor) {
    PackageCapture* c = *functor;
    void** slot = static_cast<void**>(*c->holder);
    char* obj = static_cast<char*>(*slot);
    if (obj == nullptr) return;
    if (!KeyEquals(F<const char*>(obj, 0x18), F<std::uint64_t>(obj, 0x20), c)) return;
    *slot = nullptr;
    DisposeStrAt(obj + 0x18);
    sub_140af1ff0(obj, 0xe8);
}

// 0x1407323d0
void ErasePackageNodesById(PackageCapture** functor, const std::uint64_t* id) {
    ErasePackageNodes(*functor, true, *id);
}

// 0x1407324a0
void ErasePackageNodesAll(PackageCapture** functor) { ErasePackageNodes(*functor, false, 0); }

// 0x140732560: Costume lambda(unsigned long long)#1 invoker
void EraseCostumesById(PackageCapture** functor, const std::uint64_t* id) {
    std::uint64_t v = *id;
    EraseCostumes(*functor, true, v);
}

// 0x140732920: Costume lambda(void)#1 invoker
void EraseCostumesAll(PackageCapture** functor) { EraseCostumes(*functor, false, 0); }

// ---- field lookups -------------------------------------------------------------
// 0x140732cd0
LuaValue* NameplateField(void* map, const char* name) {
    return FindField(map, name, GB_GP(const char, 0x140ca1477));  // "missing nameplate field: "
}

// 0x140732eb0
LuaValue* ParticleField(void* map, const char* name) {
    return FindField(map, name, GB_GP(const char, 0x140ca1491));  // "missing particle field: "
}

// 0x1407335d0
LuaValue* TileField(void* map, const char* name) {
    if (name == nullptr) sub_140b99940(GB_GP(const char, 0x140ca1590));
    return FindField(map, name, GB_GP(const char, 0x140ca15c2));  // "missing tile field: "
}

// 0x140733090 / 0x1407330b0: forwarding lambdas.
std::uint64_t ForwardAA4C0(void** functor, const std::uint64_t* arg) {
    void** c = static_cast<void**>(*functor);
    return sub_1406aa4c0(c[0], c + 2, *arg);
}
std::uint64_t ForwardAA640(void** functor) {
    void** c = static_cast<void**>(*functor);
    return sub_1406aa640(c[0], c + 2);
}

// ---- setters -------------------------------------------------------------------
// 0x1407330c0: set one particle field by key; returns whether the key was recognised.
bool SetParticleField(const Str* key, const LuaValue* v, char* out) {
    std::uint64_t n = key->n;
    const char* k = key->p;
    std::uint32_t u32;
    std::uint64_t u64;
    if (n == 7) {
        std::memcpy(&u32, k, 4);
        if (u32 == 0x6566696c) {  // "life"
            std::memcpy(&u32, k + 3, 4);
            if (u32 == 0x736d5f65) {  // "e_ms"
                F<std::uint32_t>(out, 0) = static_cast<std::uint32_t>(sub_140732170(v));
                return true;
            }
        }
    } else if (n == 10) {
        std::memcpy(&u64, k, 8);
        std::uint16_t w;
        std::memcpy(&w, k + 8, 2);
        if (u64 == 0x5f6e695f65646166ull && w == 0x736d) {  // "fade_in_ms"
            F<std::uint32_t>(out, 4) = static_cast<std::uint32_t>(sub_140732170(v));
            return true;
        }
    } else if (n == 5) {
        std::memcpy(&u32, k, 4);
        if (u32 == 0x6f6c6f63 && k[4] == 'r') {  // "color"
            F<std::uint32_t>(out, 0x58) = static_cast<std::uint32_t>(sub_140732170(v));
            return true;
        }
    } else if (n == 9) {
        std::memcpy(&u64, k, 8);
        if (u64 == 0x6f6c6f635f646e65ull && k[8] == 'r') {  // "end_color"
            F<std::uint32_t>(out, 0x5c) = static_cast<std::uint32_t>(sub_140732170(v));
            return true;
        }
    }
    bool r = sub_140076850(key, GB_GP(const char, 0x140ca14cd));  // "additive"
    if (r) {
        if (v->tag != 1) ThrowInvalidArgument(GB_GP(const char, 0x140ca14d6));  // "particle flag must be Boolean"
        F<std::uint8_t>(out, 0x64) = v->b;
        return r;
    }
    r = sub_140076850(key, GB_GP(const char, 0x140ca14f4));  // "shape"
    if (r) {
        if (v->tag != 4) ThrowInvalidArgument(GB_GP(const char, 0x140ca14ff));  // "particle enum must be string"
        Str s;
        s.p = s.buf;
        sub_1400883a0(&s, v->data, v->len);
        StrOutGuard s_guard{&s};
        std::int32_t shape;
        if (sub_140076850(&s, GB_GP(const char, 0x140ca14fa))) {  // "line"
            shape = 0;
        } else if (sub_140076850(&s, GB_GP(const char, 0x140ca151c))) {  // "point"
            shape = 1;
        } else if (sub_140076850(&s, GB_GP(const char, 0x140ca1522))) {  // "soft"
            shape = 2;
        } else {
            ThrowInvalidArgument(GB_GP(const char, 0x140ca1528));  // "particle shape must be line/point/soft"
        }
        F<std::int32_t>(out, 0x60) = shape;
        s_guard.s = nullptr;
        sub_140acf650(&s);
        return r;
    }
    static constexpr std::uint64_t kNames[] = {0x140ca154f, 0x140ca1552, 0x140ca1555, 0x140ca155e, 0x140ca1567,
                                               0x140ca156f, 0x140ca1574, 0x140ca157d, 0x140ca1584, 0x140ca158b};
    // vx, vy, spread_x, spread_y, gravity, size, end_size, length, aspect, glow -> +0x08 .. +0x50
    for (int i = 0; i < 10; ++i) {
        r = sub_140076850(key, GB_GP(const char, kNames[i]));
        if (r) {
            F<double>(out, 8 + 8 * i) = sub_140732200(v);
            return r;
        }
    }
    return r;
}

// 0x140733950: apply every field of a Lua table (std::map<string, Value>) to a tile sprite.
void ApplyTileFields(char* map, char* out) {
    char* node = F<char*>(map, 0x18);
    char* const header = map + 8;
    while (header != node) {
        FieldNode* fn = reinterpret_cast<FieldNode*>(node);
        std::uint64_t n = fn->key.n;
        const char* k = fn->key.p;
        const LuaValue* v = &fn->value;
        int handled = 0;  // 0 general chain, 1 done
        std::ptrdiff_t num_off = -1;
        if (n == 1) {
            if (k[0] == 'x') num_off = 0x50;
            else if (k[0] == 'y') num_off = 0x58;
        } else if (n == 2) {
            std::uint16_t w;
            std::memcpy(&w, k, 2);
            if (w == 0x3178) {         // "x1"
                num_off = 0x50;
            } else if (w == 0x3179) {  // "y1"
                num_off = 0x58;
            } else if (w == 0x3278) {  // "x2"
                F<double>(out, 0x70) = sub_1407338d0(v);
                handled = 1;
            } else if (w == 0x3279) {  // "y2"
                F<double>(out, 0x78) = sub_1407338d0(v);
                handled = 1;
            }
        } else if (n == 5) {
            std::uint32_t d;
            std::memcpy(&d, k, 4);
            if (d == 0x74646977 && k[4] == 'h') {  // "width"
                F<double>(out, 0x60) = sub_1407338d0(v);
                handled = 1;
            }
        } else if (n == 6) {
            std::uint32_t d;
            std::uint16_t w;
            std::memcpy(&d, k, 4);
            std::memcpy(&w, k + 4, 2);
            if (d == 0x67696568 && w == 0x7468) {  // "height"
                F<double>(out, 0x68) = sub_1407338d0(v);
                handled = 1;
            }
        }
        if (num_off >= 0) {
            // inlined TileNumber
            double x;
            if (v->tag == 3) x = v->d;
            else if (v->tag == 2) x = static_cast<double>(v->i);
            else ThrowInvalidArgument(GB_GP(const char, 0x140ca1628));
            F<double>(out, num_off) = x;
            handled = 1;
        }
        if (!handled) {
            const Str* key = &fn->key;
            if (sub_140076850(key, GB_GP(const char, 0x140ca1657))) {          // offset_x
                F<double>(out, 0x30) = sub_1407338d0(v);
            } else if (sub_140076850(key, GB_GP(const char, 0x140ca1660))) {   // offset_y
                F<double>(out, 0x38) = sub_1407338d0(v);
            } else if (sub_140076850(key, GB_GP(const char, 0x140ca1669))) {   // scale
                F<double>(out, 0x40) = sub_1407338d0(v);
            } else if (sub_140076850(key, GB_GP(const char, 0x140ca166f))) {   // angle
                F<double>(out, 0x48) = sub_1407338d0(v);
            } else if (sub_140076850(key, GB_GP(const char, 0x140ca1675)) ||   // tint
                       sub_140076850(key, GB_GP(const char, 0x140ca14bd))) {   // color
                F<std::uint32_t>(out, 0x28) = static_cast<std::uint32_t>(sub_140733840(v, 0xffffffffu));
            } else if (sub_140076850(key, GB_GP(const char, 0x140ca167a))) {   // visible
                if (v->tag != 1) ThrowInvalidArgument(GB_GP(const char, 0x140ca1688));
                F<std::uint8_t>(out, 0x9) = v->b;
            } else if (sub_140076850(key, GB_GP(const char, 0x140ca16aa))) {   // frame_x
                F<std::uint32_t>(out, 0x20) = static_cast<std::uint32_t>(sub_140733840(v, 0xff));
            } else if (sub_140076850(key, GB_GP(const char, 0x140ca16b2))) {   // frame_y
                F<std::uint32_t>(out, 0x24) = static_cast<std::uint32_t>(sub_140733840(v, 0xff));
            } else if (sub_140076850(key, GB_GP(const char, 0x140ca16ba))) {   // item_id
                F<std::uint32_t>(out, 0x18) = static_cast<std::uint32_t>(sub_140733840(v, 0xffff));
            } else if (sub_140076850(key, GB_GP(const char, 0x140ca16c2))) {   // duration_ms
                F<std::uint32_t>(out, 0x80) = static_cast<std::uint32_t>(sub_140733840(v, 1000));
            }
        }
        node = static_cast<char*>(sub_140aec260(node));
    }
}

}  // namespace gt::lua_bridge

GB_HOOK(0x14072c8e0, gt::lua_bridge::MakeClientLuaStoreBindings)
GB_HOOK(0x14072d310, gt::lua_bridge::StoreBindings_Call_Manager)
GB_HOOK(0x14072d450, gt::lua_bridge::StoreBindings_U64_Manager)
GB_HOOK(0x14072d590, gt::lua_bridge::StoreBindings_Void_Manager)
GB_HOOK(0x14072d6d0, gt::lua_bridge::MakeClientLuaAvatarBindings)
GB_HOOK(0x14072e0c0, gt::lua_bridge::AvatarBindings_Call_Manager)
GB_HOOK(0x14072e200, gt::lua_bridge::AvatarBindings_U64_Manager)
GB_HOOK(0x14072e340, gt::lua_bridge::AvatarBindings_Void_Manager)
GB_HOOK(0x1407320b0, gt::lua_bridge::StoreBindings_Call_Invoke)
GB_HOOK(0x140732100, gt::lua_bridge::NameplateInteger)
GB_HOOK(0x140732170, gt::lua_bridge::ParticleUInt32)
GB_HOOK(0x140732200, gt::lua_bridge::ParticleNumber)
GB_HOOK(0x140732280, gt::lua_bridge::ErasePackageSlotById)
GB_HOOK(0x140732320, gt::lua_bridge::ErasePackageSlot)
GB_HOOK(0x1407323d0, gt::lua_bridge::ErasePackageNodesById)
GB_HOOK(0x1407324a0, gt::lua_bridge::ErasePackageNodesAll)
GB_HOOK(0x140732560, gt::lua_bridge::EraseCostumesById)
GB_HOOK(0x140732920, gt::lua_bridge::EraseCostumesAll)
GB_HOOK(0x140732cd0, gt::lua_bridge::NameplateField)
GB_HOOK(0x140732eb0, gt::lua_bridge::ParticleField)
GB_HOOK(0x140733090, gt::lua_bridge::ForwardAA4C0)
GB_HOOK(0x1407330b0, gt::lua_bridge::ForwardAA640)
GB_HOOK(0x1407330c0, gt::lua_bridge::SetParticleField)
GB_HOOK(0x1407335d0, gt::lua_bridge::TileField)
GB_HOOK(0x1407337d0, gt::lua_bridge::TileInteger)
GB_HOOK(0x140733840, gt::lua_bridge::TileIntegerMax)
GB_HOOK(0x1407338d0, gt::lua_bridge::TileNumber)
GB_HOOK(0x140733950, gt::lua_bridge::ApplyTileFields)
GB_HOOK(0x140733d70, gt::lua_bridge::MakeClientLuaCostumeBindings)
