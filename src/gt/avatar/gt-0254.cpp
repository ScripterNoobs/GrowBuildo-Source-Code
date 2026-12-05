// Batch gt-0254 (work/batches.json index 253): gt-app functions at
// 0x14038da10..0x14038f894.  The avatar SDK callback registration
// (string table "OnSetPos" ... "OnFactionDataChanged" at 0x140c35aa0, the
// std::function invokers it installs), the "physics" owner registry kept in
// the object pointed to by 0x140d093d0 (two std::map<uint32,...> + a vector of
// (kind,id) pairs) and the boost::function managers of the
// gt::VerifySDKAvatarSetup lambdas.
// Translated from the disassembly (text/chunks/1403838b0.asm); Hex-Rays was a
// hint only (it mis-read the exception paths as JUMPOUTs and the void returns
// of the map destructors as doubles).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                             // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                     // operator delete(void*, size_t)
[[noreturn]] void sub_140b99cb0();                                   // std::__throw_bad_function_call
[[noreturn]] void sub_140b99940(const char* what);                   // std::__throw_logic_error
[[noreturn]] void sub_140b99a30(const char* what);                   // std::__throw_length_error
char* sub_140ad2550(void* self, std::uint64_t* cap, std::uint64_t old);  // basic_string::_M_create
void sub_140ad25d0(void* self, std::uint64_t pos, std::uint64_t len1, const char* s,
                   std::uint64_t len2);                              // basic_string::_M_mutate
void* sub_140af2120(std::uint64_t size);                             // __cxa_allocate_exception
void sub_140af2410(void* obj);                                       // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* obj, void* tinfo, void* dtor); // __cxa_throw
void sub_140aa5ba0(void* self, const char* what);                    // std::logic_error(const char*)
void sub_140aa5e20(void* self);                                      // std::logic_error::~logic_error
void sub_140ac6080(void* self, const char* what);                    // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                                      // std::invalid_argument::~invalid_argument
std::uint8_t sub_140a847f0(const void* self, const void* other);     // std::type_info::operator==
void* sub_140aec1b0(void* node);                                     // _Rb_tree_decrement
void* sub_140aec260(void* node);                                     // _Rb_tree_increment
void* sub_140aec890(void* node, void* header);                       // _Rb_tree_rebalance_for_erase
void sub_140aecde0(bool insert_left, void* node, void* parent, void* header);  // _Rb_tree_insert_and_rebalance
void sub_140ae6ca0(void* self);                                      // (1-byte owner) constructor
void sub_140ae72f0(void* self);                                      // (1-byte owner) destructor

// imports (thunks / IAT of the original)
void* memcpy(void* d, const void* s, std::uint64_t n);
std::uint64_t strlen(const char* s);

// original code
bool sub_14038bf90(void* dest, const void* src, int op);             // std::function manager (lambda of 0x14038dbf0)
void* sub_1405cff00(void* varfuncs, void* name);                     // GetFunction
void sub_1400ab140(void* src_fn, void* dst_fn);                      // boost::function assign
std::uint64_t sub_1400972d0(void* out_conn, void* sig, const std::int32_t* group, void* slot);  // signal connect
std::uint64_t sub_1400040b0(void* slot);                             // slot destructor
void sub_140078310(void* slot);                                      // slot tracked-vector dtor
void sub_14038c5f0(void* node);                                      // map<uint32, unique_ptr<string>>::_M_erase
void sub_14038ef20(void* node);                                      // map<uint32, unique_ptr<Owner>>::_M_erase
}

namespace gt::avatar {

namespace {

using gt::enet::RawStdFunction;
using gt::enet::RawString;

template <typename T>
inline T& F(void* base, std::uint64_t off) {
    return *reinterpret_cast<T*>(static_cast<std::uint8_t*>(base) + off);
}

struct ExcGuard {
    void* obj;
    ~ExcGuard() {
        if (obj != nullptr) sub_140af2410(obj);
    }
};

[[noreturn]] void ThrowLogicError(const char* msg) {
    void* ex = sub_140af2120(16);
    ExcGuard g{ex};
    sub_140aa5ba0(ex, msg);
    g.obj = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

[[noreturn]] void ThrowInvalidArgument(const char* msg) {
    void* ex = sub_140af2120(16);
    ExcGuard g{ex};
    sub_140ac6080(ex, msg);
    g.obj = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// Inlined std::string::push_back as emitted by the original.
inline void StrPushBack(RawString* s, char c) {
    std::uint64_t n = s->n;
    std::uint64_t cap = (s->p == s->buf) ? 15 : s->cap;
    if (cap < n + 1) sub_140ad25d0(s, n, 0, nullptr, 1);
    s->p[n] = c;
    s->p[n + 1] = 0;
    s->n = n + 1;
}

inline void StrDispose(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// std::map<uint32_t, T> node (libstdc++ _Rb_tree_node, 0x30 bytes).
struct RbNode {
    std::int32_t color;      // +0x00
    std::uint32_t pad_4;
    RbNode* parent;          // +0x08
    RbNode* left;            // +0x10
    RbNode* right;           // +0x18
    std::uint32_t key;       // +0x20
    std::uint32_t pad_24;
    void* value;             // +0x28
};
static_assert(offsetof(RbNode, left) == 0x10);
static_assert(offsetof(RbNode, right) == 0x18);
static_assert(offsetof(RbNode, key) == 0x20);
static_assert(offsetof(RbNode, value) == 0x28);

// Map object: compare at +0, header at +0x8 (root +0x10, leftmost +0x18,
// rightmost +0x20), node count at +0x28.
inline RbNode* Header(void* map) { return reinterpret_cast<RbNode*>(static_cast<std::uint8_t*>(map) + 8); }

inline RbNode* LowerBound(RbNode* header, std::uint32_t k) {
    RbNode* y = header;
    RbNode* x = header->parent;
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

// map::find semantics: end (header) when absent.
inline RbNode* Find(RbNode* header, std::uint32_t k) {
    RbNode* y = LowerBound(header, k);
    if (y == header || k < y->key) return header;
    return y;
}

// boost::function: vtable pointer (bit 0 = trivially copyable) + buffer.
inline void BoostFnDestroy(std::uint64_t* fn) {
    std::uint64_t vt = fn[0];
    if (vt != 0 && (vt & 1) == 0) {
        using Mgr = void (*)(void*, void*, int);
        Mgr m = *reinterpret_cast<Mgr*>(vt & ~1ull);
        if (m != nullptr) m(fn + 1, fn + 1, 2);
    }
}

// std::function copy as inlined by the original: zero the destination,
// clone through the source manager, then copy manager/invoker.
inline void FnCopy(RawStdFunction* d, const RawStdFunction* s) {
    d->storage[0] = 0;
    d->storage[1] = 0;
    d->manager = nullptr;
    d->invoker = nullptr;
    if (s->manager != nullptr) {
        s->manager(d, s, 2);
        d->manager = s->manager;
        d->invoker = s->invoker;
    }
}

struct FnHolder {
    RawStdFunction f;
    void Kill() {
        if (f.manager != nullptr) f.manager(&f, &f, 3);
        f.manager = nullptr;
    }
    ~FnHolder() { Kill(); }
};

}  // namespace

// 0x14038da10: std::function invoker (lambda capturing std::string*):
// require the (0x20000230, 0x20000000) token pair, then append 'U'.
RawString* AppendUpdateOwnerMarker(RawString** functor, const std::uint32_t* a,
                                   const std::uint32_t* b) {
    RawString* s = *functor;
    if (*a != 0x20000230u || *b != 0x20000000u)
        ThrowLogicError(GB_GP(const char, 0x140c33a7a));  // "avatar update owners"
    StrPushBack(s, 'U');
    return s;
}

// 0x14038db00: same for 'C' ("avatar clothing owners").
RawString* AppendClothingOwnerMarker(RawString** functor, const std::uint32_t* a,
                                     const std::uint32_t* b) {
    RawString* s = *functor;
    if (*a != 0x20000230u || *b != 0x20000000u)
        ThrowLogicError(GB_GP(const char, 0x140c33a8f));  // "avatar clothing owners"
    StrPushBack(s, 'C');
    return s;
}

// 0x14038dbf0: invoker of the lambda capturing a pointer to three
// std::function objects (+0x0, +0x20, +0x40): calls them with id+0x230 / id.
std::uint64_t InvokeInitChildOwners(void** functor, const std::int32_t* pid) {
    std::int32_t id = *pid;
    std::uint8_t* obj = static_cast<std::uint8_t*>(*functor);
    std::int32_t id2 = static_cast<std::int32_t>(static_cast<std::uint32_t>(id) + 0x230u);
    RawStdFunction* f0 = reinterpret_cast<RawStdFunction*>(obj);
    RawStdFunction* f1 = reinterpret_cast<RawStdFunction*>(obj + 0x20);
    RawStdFunction* f2 = reinterpret_cast<RawStdFunction*>(obj + 0x40);
    if (f0->manager == nullptr || f1->manager == nullptr || f2->manager == nullptr)
        ThrowInvalidArgument(GB_GP(const char, 0x140c33aa8));  // "avatar initialization child owners unavailable"
    {
        std::int32_t t = id2;
        reinterpret_cast<void (*)(void*, const std::int32_t*)>(f0->invoker)(f0, &t);
    }
    std::int32_t a1 = id2, b1 = id;
    if (f1->manager == nullptr) sub_140b99cb0();
    reinterpret_cast<void (*)(void*, const std::int32_t*, const std::int32_t*)>(f1->invoker)(f1, &a1, &b1);
    std::int32_t a2 = id2, b2 = id;
    if (f2->manager == nullptr) sub_140b99cb0();
    return reinterpret_cast<std::uint64_t (*)(void*, const std::int32_t*, const std::int32_t*)>(
        f2->invoker)(f2, &a2, &b2);
}

// 0x14038dcc0: registers the avatar SDK callbacks (table at 0x140c35aa0,
// 19 x {name, id}) through three local std::function objects.
void RegisterAvatarSdkCallbacks(std::uint8_t* self, void* owner, const void* init_fn) {
    void* sdk = F<void*>(self, 0x28b0);
    if (sdk == nullptr)
        ThrowInvalidArgument(GB_GP(const char, 0x140c33ad8));  // "avatar SDK component owner unavailable"

    RawStdFunction f_init;  // rsp+0xb8: lambda of 0x14038dbf0
    RawStdFunction f_get;   // rsp+0x78: invoker 0x14038e090
    RawStdFunction f_reg;   // rsp+0x98: invoker 0x14038e370
    {
        std::uint64_t tmp[2] = {0, 0};
        sub_14038bf90(tmp, init_fn, 2);
        f_init.storage[0] = tmp[0];
        f_init.storage[1] = tmp[1];
    }
    f_init.manager = GB_G(gt::enet::StdFunctionManager, 0x140c35e38);
    f_init.invoker = GB_GP(char, 0x14038dbf0);
    f_get.storage[0] = reinterpret_cast<std::uint64_t>(sdk);
    f_get.storage[1] = 0x20000000;
    f_get.manager = GB_G(gt::enet::StdFunctionManager, 0x140c35e40);
    f_get.invoker = GB_GP(char, 0x14038e090);
    f_reg.storage[0] = reinterpret_cast<std::uint64_t>(owner);
    f_reg.storage[1] = 0x20000000;
    f_reg.manager = GB_G(gt::enet::StdFunctionManager, 0x140c35e48);
    f_reg.invoker = GB_GP(char, 0x14038e370);

    struct FnsGuard {
        RawStdFunction* a;
        RawStdFunction* b;
        RawStdFunction* c;
        ~FnsGuard() {
            if (a->manager != nullptr) a->manager(a, a, 3);
            if (b->manager != nullptr) b->manager(b, b, 3);
            if (c->manager != nullptr) c->manager(c, c, 3);
        }
    } g_fns{&f_init, &f_reg, &f_get};

    struct Entry {
        const char* name;
        std::int32_t id;
        std::int32_t pad;
    };
    const Entry* e = GB_GP(const Entry, 0x140c35aa0);
    const Entry* end = GB_GP(const Entry, 0x140c35bd0);
    do {
        const char* name = e->name;
        RawString str;
        str.p = str.buf;
        if (name == nullptr)
            sub_140b99940(GB_GP(const char, 0x140c33b00));  // "basic_string: construction from null is not valid"
        std::uint64_t len = strlen(name);
        std::uint64_t n = len;
        if (len > 15) {
            str.p = sub_140ad2550(&str, &n, 0);
            str.cap = n;
            memcpy(str.p, name, len);
        } else if (len == 1) {
            str.buf[0] = *name;
        } else if (len != 0) {
            memcpy(str.p, name, len);
        }
        str.p[n] = 0;
        str.n = n;
        void* fo;
        {
            struct StrGuard {
                RawString* s;
                ~StrGuard() { StrDispose(s); }
            } g_str{&str};
            std::int32_t key = 0x20000048;
            if (f_get.manager == nullptr) sub_140b99cb0();
            fo = reinterpret_cast<void* (*)(void*, const std::int32_t*, RawString*)>(f_get.invoker)(
                &f_get, &key, &str);
        }
        void* fo_slot = fo;
        std::int32_t one = 1;
        std::int32_t id = e->id;
        std::int32_t tag = 0x20000000;
        std::int32_t zero = 0;
        if (f_reg.manager == nullptr) sub_140b99cb0();
        reinterpret_cast<void (*)(void*, void**, const std::int32_t*, const std::int32_t*,
                                  const std::int32_t*, const std::int32_t*)>(f_reg.invoker)(
            &f_reg, &fo_slot, &one, &id, &tag, &zero);
        ++e;
    } while (end != e);

    std::int32_t tag = 0x20000000;
    if (f_init.manager == nullptr) sub_140b99cb0();
    reinterpret_cast<void (*)(void*, const std::int32_t*)>(f_init.invoker)(&f_init, &tag);
}

// 0x14038e090: invoker {owner, token}: GetFunction(owner+0x40, name) when the
// key equals token+0x48.
void* InvokeGetFunction(void** functor, const std::int32_t* key, void* name) {
    std::uint8_t* obj = static_cast<std::uint8_t*>(functor[0]);
    std::int32_t want = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(*reinterpret_cast<const std::int32_t*>(functor + 1)) + 0x48u);
    if (*key != want) ThrowInvalidArgument(GB_GP(const char, 0x140c33b32));  // "avatar VariantDB token"
    return sub_1405cff00(obj + 0x40, name);
}

// 0x14038e100: records a (kind, id) destructor token in the physics owner
// registry after checking that the id is registered in the kind's map.
std::uint64_t* RecordPhysicsDestructorToken(void** functor, const std::uint32_t* pkind,
                                            const std::uint32_t* pid, const std::uint32_t* ptoken) {
    std::uint8_t* obj = static_cast<std::uint8_t*>(*functor);
    std::uint32_t id = *pid;
    std::uint32_t kind = *pkind;
    bool ok = false;
    if (*ptoken == 0x524000u) {
        RbNode* header = nullptr;
        if (kind == 0x462ea9u) header = Header(obj);
        else if (kind == 0x48bee5u) header = Header(obj + 0x30);
        if (header != nullptr && header->parent != nullptr) {
            RbNode* y = LowerBound(header, id);
            if (y != header && id >= y->key) ok = true;
        }
    }
    if (!ok) ThrowLogicError(GB_GP(const char, 0x140c33b50));  // "physics destructor token unavailable"

    std::uint64_t elem = static_cast<std::uint64_t>(kind) | (static_cast<std::uint64_t>(id) << 32);
    std::uint64_t*& begin = F<std::uint64_t*>(obj, 0x60);
    std::uint64_t*& end = F<std::uint64_t*>(obj, 0x68);
    std::uint64_t*& cap = F<std::uint64_t*>(obj, 0x70);
    std::uint64_t* e = end;
    std::uint64_t* c = cap;
    if (e != c) {
        *e = elem;
        end = e + 1;
        return e + 1;
    }
    std::uint64_t* b = begin;
    std::int64_t len_bytes = reinterpret_cast<std::uint8_t*>(e) - reinterpret_cast<std::uint8_t*>(b);
    std::int64_t n = len_bytes >> 3;
    if (n == 0x0fffffffffffffffLL) sub_140b99a30(GB_GP(const char, 0x140c33b75));  // "vector::_M_realloc_append"
    std::uint64_t grow = (n != 0) ? static_cast<std::uint64_t>(n) : 1;
    std::uint64_t newn = grow + static_cast<std::uint64_t>(n);
    if (newn > 0x0fffffffffffffffULL) newn = 0x0fffffffffffffffULL;
    std::uint64_t bytes = newn * 8;
    std::uint64_t* p = static_cast<std::uint64_t*>(sub_140af2030(bytes));
    *reinterpret_cast<std::uint64_t*>(reinterpret_cast<std::uint8_t*>(p) + len_bytes) = elem;
    std::uint64_t* d = p;
    if (c != b) {
        std::uint64_t* stop = reinterpret_cast<std::uint64_t*>(reinterpret_cast<std::uint8_t*>(p) + len_bytes);
        std::uint64_t* s = b;
        do {
            *d++ = *s++;
        } while (d != stop);
    }
    std::uint64_t* new_end = d + 1;
    if (b != nullptr)
        sub_140af1ff0(b, static_cast<std::uint64_t>(reinterpret_cast<std::uint8_t*>(c) -
                                                    reinterpret_cast<std::uint8_t*>(b)));
    end = new_end;
    begin = p;
    std::uint64_t* new_cap = reinterpret_cast<std::uint64_t*>(reinterpret_cast<std::uint8_t*>(p) + bytes);
    cap = new_cap;
    return new_cap;
}

// 0x14038e370: invoker {callback map owner, position}: connects a copy of the
// registered std::function for *pid to the signal of *pfo (boost signals2,
// heap-stored std::function<void(VariantList*)> wrapped in boost::function).
std::uint64_t ConnectAvatarCallback(void** functor, void** pfo, const std::int32_t* pgroup,
                                    const std::uint32_t* pid, const std::int32_t* ppos,
                                    const std::int32_t* pzero) {
    std::uint8_t* fo = static_cast<std::uint8_t*>(*pfo);
    std::uint8_t* obj = static_cast<std::uint8_t*>(functor[0]);
    std::uint32_t id = *pid;
    std::int32_t pos = *ppos;
    std::int32_t want = *reinterpret_cast<const std::int32_t*>(functor + 1);
    std::int32_t group = *pgroup;
    if (*pzero != 0 || pos != want)
        ThrowInvalidArgument(GB_GP(const char, 0x140c33b90));  // "avatar callback owner/position"
    RbNode* header = Header(obj);
    RbNode* node = nullptr;
    if (header->parent != nullptr) {
        RbNode* y = LowerBound(header, id);
        if (y != header && id >= y->key &&
            reinterpret_cast<RawStdFunction*>(&y->value)->manager != nullptr)
            node = y;
    }
    if (node == nullptr)
        ThrowInvalidArgument(GB_GP(const char, 0x140c33bb0));  // "original avatar callback body unavailable"
    const RawStdFunction* src = reinterpret_cast<const RawStdFunction*>(&node->value);

    // signals2::slot: tracked vector (+0x0..+0x18), boost::function (+0x18).
    alignas(16) std::uint8_t slot[0x40];
    std::memset(slot, 0, 0x20);
    struct SlotGuard {
        std::uint8_t* s;
        int state;  // 0 = partial, 1 = full, 2 = released
        ~SlotGuard() {
            if (state == 0) {
                BoostFnDestroy(reinterpret_cast<std::uint64_t*>(s + 0x18));
                sub_140078310(s);
            } else if (state == 1) {
                sub_1400040b0(s);
            }
        }
    } g_slot{slot, 0};
    {
        FnHolder f30, f70, f90, fb0, fd0, ff0, f110;
        f30.f.storage[0] = f30.f.storage[1] = 0;
        f30.f.manager = nullptr;
        f30.f.invoker = nullptr;
        FnCopy(&f30.f, src);
        FnCopy(&f70.f, &f30.f);
        FnCopy(&f90.f, &f70.f);
        FnCopy(&fb0.f, &f90.f);
        FnCopy(&fd0.f, &fb0.f);
        FnCopy(&ff0.f, &fd0.f);
        FnCopy(&f110.f, &ff0.f);
        RawStdFunction* heap = static_cast<RawStdFunction*>(sub_140af2030(0x20));
        heap->storage[0] = 0;
        heap->storage[1] = 0;
        heap->manager = nullptr;
        heap->invoker = nullptr;
        {
            struct HeapGuard {
                RawStdFunction* h;
                ~HeapGuard() {
                    if (h == nullptr) return;
                    if (h->manager != nullptr) h->manager(h, h, 3);
                    sub_140af1ff0(h, 0x20);
                }
            } g_heap{heap};
            if (ff0.f.manager != nullptr) {
                ff0.f.manager(heap, &f110.f, 2);
                heap->manager = f110.f.manager;
                heap->invoker = f110.f.invoker;
            }
            g_heap.h = nullptr;
        }
        std::uint64_t bf[2];
        bf[1] = reinterpret_cast<std::uint64_t>(heap);
        f110.Kill();
        ff0.Kill();
        fd0.Kill();
        bf[0] = reinterpret_cast<std::uint64_t>(GB_GP(char, 0x140c35960));
        fb0.Kill();
        f90.Kill();
        {
            struct BfGuard {
                std::uint64_t* b;
                ~BfGuard() { BoostFnDestroy(b); }
            } g_bf{bf};
            sub_1400ab140(bf, slot + 0x18);
            g_slot.state = 1;
        }
        f70.Kill();
        f30.Kill();
    }
    alignas(16) std::uint8_t conn[0x10];
    sub_1400972d0(conn, F<void*>(fo, 0x18), &group, slot);
    std::uint8_t* cnt = F<std::uint8_t*>(conn, 0x8);
    if (cnt != nullptr && __atomic_sub_fetch(&F<std::int32_t>(cnt, 0xc), 1, __ATOMIC_SEQ_CST) == 0) {
        void** vt = F<void**>(cnt, 0);
        void* destroy = vt[3];
        if (destroy == GB_GP(char, 0x1400014a0)) {
            reinterpret_cast<void (*)(void*)>(vt[1])(cnt);
        } else {
            reinterpret_cast<void (*)(void*)>(destroy)(cnt);
        }
    }
    g_slot.state = 2;
    return sub_1400040b0(slot);
}

// 0x14038ec90: boost::function manager for a heap-stored
// std::function<void(VariantList*)> (32 bytes).
void Mgr_HeapStdFunctionVariantList(void** in, void** out, std::int32_t op) {
    const void* ti = GB_GP(char, 0x140c358e8);
    if (op == 4) {
        out[0] = const_cast<void*>(ti);
        F<std::uint16_t>(out, 8) = 0;
        return;
    }
    if (op == 0) {
        RawStdFunction* src = static_cast<RawStdFunction*>(in[0]);
        RawStdFunction* p = static_cast<RawStdFunction*>(sub_140af2030(0x20));
        p->storage[0] = 0;
        p->storage[1] = 0;
        p->manager = nullptr;
        p->invoker = nullptr;
        if (src->manager != nullptr) {
            struct Guard {
                RawStdFunction* h;
                ~Guard() {
                    if (h == nullptr) return;
                    if (h->manager != nullptr) h->manager(h, h, 3);
                    sub_140af1ff0(h, 0x20);
                }
            } g{p};
            src->manager(p, src, 2);
            g.h = nullptr;
            p->manager = src->manager;
            p->invoker = src->invoker;
        }
        out[0] = p;
        return;
    }
    if (op == 1) {
        out[0] = in[0];
        in[0] = nullptr;
        return;
    }
    if (op == 2) {
        RawStdFunction* f = static_cast<RawStdFunction*>(out[0]);
        if (f != nullptr) {
            if (f->manager != nullptr) f->manager(f, f, 3);
            sub_140af1ff0(f, 0x20);
        }
        out[0] = nullptr;
        return;
    }
    if (op == 3) {
        if (sub_140a847f0(out[0], ti) != 0) {
            out[0] = in[0];
        } else {
            out[0] = nullptr;
        }
        return;
    }
    out[0] = const_cast<void*>(ti);
    F<std::uint16_t>(out, 8) = 0;
}

namespace {
inline void MgrLocalPtr(void** in, void** out, std::uint32_t op, const void* ti) {
    if (op == 4) {
        out[0] = const_cast<void*>(ti);
        F<std::uint16_t>(out, 8) = 0;
        return;
    }
    if (op <= 1) {
        out[0] = in[0];
        return;
    }
    if (op == 2) return;
    if (op == 3) {
        out[0] = (sub_140a847f0(out[0], ti) != 0) ? static_cast<void*>(in) : nullptr;
        return;
    }
    out[0] = const_cast<void*>(ti);
    F<std::uint16_t>(out, 8) = 0;
}
}  // namespace

// 0x14038ee20: boost::function manager for
// gt::VerifySDKAvatarSetup()::{lambda(VariantList*)#2} (stored locally).
void Mgr_VerifySdkAvatarLambda2(void** in, void** out, std::uint32_t op) {
    MgrLocalPtr(in, out, op, GB_GP(char, 0x140c358d8));
}

// 0x14038eea0: same for {lambda(VariantList*)#3}.
void Mgr_VerifySdkAvatarLambda3(void** in, void** out, std::uint32_t op) {
    MgrLocalPtr(in, out, op, GB_GP(char, 0x140c358c8));
}

// 0x14038ef20: std::map<uint32, unique_ptr<Owner>>::_M_erase (Owner is a
// 1-byte object with ctor 0x140ae6ca0 / dtor 0x140ae72f0).
void EraseOwnerMapNodes(RbNode* x) {
    while (x != nullptr) {
        sub_14038ef20(x->right);
        void* v = x->value;
        RbNode* y = x->left;
        if (v != nullptr) {
            sub_140ae72f0(v);
            sub_140af1ff0(v, 1);
        }
        sub_140af1ff0(x, 0x30);
        x = y;
    }
}

// 0x14038f260: tears down the physics owner registry (object pointed to by
// 0x140d093d0): erases the recorded (kind, id) tokens in reverse order, frees
// the token vector, then destroys both maps.
void DestroyPhysicsOwnerRegistry() {
    std::uint8_t* obj = GB_G(std::uint8_t*, 0x140d093d0);
    RbNode* hdr_a = Header(obj);
    RbNode* hdr_b = Header(obj + 0x30);
    std::uint8_t* it = F<std::uint8_t*>(obj, 0x68);
    std::uint8_t* begin = F<std::uint8_t*>(obj, 0x60);
    if (it != begin) {
        do {
            std::uint32_t id = F<std::uint32_t>(it, -4);
            if (F<std::uint32_t>(it, -8) == 0x48bee5u) {
                if (hdr_b->parent != nullptr) {
                    RbNode* y = LowerBound(hdr_b, id);
                    if (y != hdr_b && id >= y->key) {
                        RbNode* n = static_cast<RbNode*>(sub_140aec890(y, hdr_b));
                        RawString* s = static_cast<RawString*>(n->value);
                        if (s != nullptr) {
                            StrDispose(s);
                            sub_140af1ff0(s, 0x20);
                        }
                        it -= 8;
                        sub_140af1ff0(n, 0x30);
                        begin = F<std::uint8_t*>(obj, 0x60);
                        F<std::uint64_t>(obj, 0x58) -= 1;
                        continue;
                    }
                }
            } else {
                if (hdr_a->parent != nullptr) {
                    RbNode* y = LowerBound(hdr_a, id);
                    if (y != hdr_a && id >= y->key) {
                        RbNode* n = static_cast<RbNode*>(sub_140aec890(y, hdr_a));
                        void* v = n->value;
                        if (v != nullptr) {
                            sub_140ae72f0(v);
                            sub_140af1ff0(v, 1);
                        }
                        sub_140af1ff0(n, 0x30);
                        F<std::uint64_t>(obj, 0x28) -= 1;
                        begin = F<std::uint8_t*>(obj, 0x60);
                    }
                }
            }
            it -= 8;
        } while (it != begin);
        sub_140af1ff0(begin, static_cast<std::uint64_t>(F<std::uint8_t*>(obj, 0x70) - begin));
    } else if (begin != nullptr) {
        sub_140af1ff0(begin, static_cast<std::uint64_t>(F<std::uint8_t*>(obj, 0x70) - begin));
    }

    for (RbNode* x = hdr_b->parent; x != nullptr;) {
        sub_14038c5f0(x->right);
        RawString* s = static_cast<RawString*>(x->value);
        RbNode* y = x->left;
        if (s != nullptr) {
            StrDispose(s);
            sub_140af1ff0(s, 0x20);
        }
        sub_140af1ff0(x, 0x30);
        x = y;
    }
    for (RbNode* x = hdr_a->parent; x != nullptr;) {
        sub_14038ef20(x->right);
        void* v = x->value;
        RbNode* y = x->left;
        if (v != nullptr) {
            sub_140ae72f0(v);
            sub_140af1ff0(v, 1);
        }
        sub_140af1ff0(x, 0x30);
        x = y;
    }
}

namespace {

struct PosPair {
    RbNode* first;
    RbNode* second;
};

// std::_Rb_tree::_M_get_insert_unique_pos on map with header h.
inline PosPair GetInsertUniquePos(RbNode* h, std::uint32_t k) {
    RbNode* x = h->parent;
    RbNode* y = h;
    bool comp = true;
    while (x != nullptr) {
        y = x;
        comp = k < x->key;
        x = comp ? x->left : x->right;
    }
    RbNode* j = y;
    if (comp) {
        if (j == h->left) return {nullptr, y};
        j = static_cast<RbNode*>(sub_140aec1b0(j));
    }
    if (j->key < k) return {nullptr, y};
    return {j, nullptr};
}

// std::_Rb_tree::_M_get_insert_hint_unique_pos.
inline PosPair GetInsertHintUniquePos(RbNode* h, std::uint64_t count, RbNode* pos, std::uint32_t k) {
    if (pos == h) {
        if (count > 0 && h->right->key < k) return {nullptr, h->right};
        return GetInsertUniquePos(h, k);
    }
    if (k < pos->key) {
        if (pos == h->left) return {h->left, h->left};
        RbNode* before = static_cast<RbNode*>(sub_140aec1b0(pos));
        if (before->key < k) {
            if (before->right == nullptr) return {nullptr, before};
            return {pos, pos};
        }
        return GetInsertUniquePos(h, k);
    }
    if (pos->key < k) {
        if (pos == h->right) return {nullptr, h->right};
        RbNode* after = static_cast<RbNode*>(sub_140aec260(pos));
        if (k < after->key) {
            if (pos->right == nullptr) return {nullptr, pos};
            return {after, after};
        }
        return GetInsertUniquePos(h, k);
    }
    return {pos, nullptr};
}

}  // namespace

// 0x14038f4e0: invoker {registry}: map_a[id] = new Owner, refusing an id that
// is already registered ("physics IO owner reused").
void RegisterPhysicsIoOwner(void** functor, const std::uint32_t* pid) {
    std::uint32_t id = *pid;
    {
        RbNode* h = Header(*functor);
        if (h->parent != nullptr) {
            RbNode* y = LowerBound(h, id);
            if (y != h && id >= y->key)
                ThrowLogicError(GB_GP(const char, 0x140c33bda));  // "physics IO owner reused"
        }
    }
    void* owner = sub_140af2030(1);
    sub_140ae6ca0(owner);
    struct OwnerGuard {
        void* p;
        ~OwnerGuard() {
            if (p == nullptr) return;
            sub_140ae72f0(p);
            sub_140af1ff0(p, 1);
        }
    } g{owner};
    std::uint8_t* map = static_cast<std::uint8_t*>(*functor);
    RbNode* h = Header(map);
    RbNode* it = LowerBound(h, id);
    RbNode* node = it;
    if (it == h || id < it->key) {
        RbNode* z = static_cast<RbNode*>(sub_140af2030(0x30));
        z->key = id;
        z->value = nullptr;
        PosPair r = GetInsertHintUniquePos(h, F<std::uint64_t>(map, 0x28), it, id);
        if (r.second != nullptr) {
            bool left = r.first != nullptr || r.second == h || id < r.second->key;
            sub_140aecde0(left, z, r.second, h);
            F<std::uint64_t>(map, 0x28) += 1;
            node = z;
        } else {
            sub_140af1ff0(z, 0x30);
            node = r.first;
        }
    }
    g.p = nullptr;
    void* old = node->value;
    node->value = owner;
    if (old != nullptr) {
        sub_140ae72f0(old);
        sub_140af1ff0(old, 1);
    }
}

}  // namespace gt::avatar

GB_HOOK(0x14038da10, gt::avatar::AppendUpdateOwnerMarker)
GB_HOOK(0x14038db00, gt::avatar::AppendClothingOwnerMarker)
GB_HOOK(0x14038dbf0, gt::avatar::InvokeInitChildOwners)
GB_HOOK(0x14038dcc0, gt::avatar::RegisterAvatarSdkCallbacks)
GB_HOOK(0x14038e090, gt::avatar::InvokeGetFunction)
GB_HOOK(0x14038e100, gt::avatar::RecordPhysicsDestructorToken)
GB_HOOK(0x14038e370, gt::avatar::ConnectAvatarCallback)
GB_HOOK(0x14038ec90, gt::avatar::Mgr_HeapStdFunctionVariantList)
GB_HOOK(0x14038ee20, gt::avatar::Mgr_VerifySdkAvatarLambda2)
GB_HOOK(0x14038eea0, gt::avatar::Mgr_VerifySdkAvatarLambda3)
GB_HOOK(0x14038ef20, gt::avatar::EraseOwnerMapNodes)
GB_HOOK(0x14038f260, gt::avatar::DestroyPhysicsOwnerRegistry)
GB_HOOK(0x14038f4e0, gt::avatar::RegisterPhysicsIoOwner)
