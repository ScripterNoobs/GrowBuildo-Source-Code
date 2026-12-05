// Batch gt-0379 (batch index 378): 0x1405e87e0 .. 0x1405ece20.
// Proton shared/Entity/Entity.cpp (+ Component.cpp) as built into Growbuildo:
//
//   0x1405e87e0  Entity::OneTimeInit()
//   0x1405e9280  Entity::AddEntity(Entity*)
//   0x1405e92c0  Entity::AddComponent(EntityComponent*)
//   0x1405e9310  Entity::GetEntityByName(const string&)
//   0x1405e9390  Entity::CallFunctionRecursively(string, VariantList*)
//   0x1405e9590  Entity::CallFunctionRecursively(string, NULL)      (constprop)
//   0x1405e98f0  Entity::GetComponentByName(name, false)             (constprop)
//   0x1405e9a20  Entity::MoveEntityToBottomByAddress(Entity*)
//   0x1405e9ac0  Entity::MoveEntityToTopByAddress(Entity*)
//   0x1405e9b50  Entity::RemoveComponentByAddress(comp, true)        (constprop, result unused)
//   0x1405e9bd0  Entity::RemoveComponentByName(const string&)
//   0x1405e9d40  Entity::AddEntitiesToVectorRescursively(vector<Entity*>*)
//   0x1405ea100  Entity::GetEntitiesByName(vector<Entity*>*, string)
//   0x1405ea280  game helper: "ic_anim" duration_ms = 0, "OverlayRender" frameX/frameY
//   0x1405ea4b0  game helper: "OverlayRender" dontAddBasePath = 1, fileName = s
//   0x1405ea620  Entity::Entity(string name)            (not converted: deferred)
//   0x1405eacb0  Entity::Entity()                       (not converted: deferred)
//   0x1405eb320  EntityComponent::EntityComponent()
//   0x1405eb3e0  Entity::CallFunctionRecursivelyWithUpdatedVar(...)
//   0x1405ebdf0  Entity::CallFunctionRecursivelyWithUpdatedVarBackwards (varIndex 1, op 3)
//   0x1405ec030  same, second LTO clone (identical semantics)
//   0x1405ec2b0  Entity::CallFunctionRecursivelyWithUpdatedVar (varIndex 0, op 2, no list)
//   0x1405eca70  Entity::SetTaggedForDeletion()
//   0x1405ece20  EntityComponent::OnRemove()
//
// Translated from the disassembly (out/cache/text.dis), Hex-Rays and upstream
// Proton (third_party/proton/proton-cb6a6d9ea5/shared/Entity) used as hints.
// The binary differs from upstream in places (LTO): CallFunctionRecursively-
// WithUpdatedVar always runs the alignment block and only distinguishes op 2
// (negated offset) and op 3 (subtract), and indexes the updated variant as
// vlist + ((-varIndex) & 0x48) while the change signal is read from
// vlist + 0x48*varIndex + 0x40.  Both are reproduced literally.
//
// Strings are raw libstdc++ __cxx11 strings (gt::enet::RawString), lists are
// std::list<T*> manipulated through the original _M_hook/_M_unhook and
// operator new/delete, exactly like the inlined original code.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

#include "../../include_pending/batch_378_types.hpp"

using proton::b378::Entity;
using proton::b378::EntityCall;
using proton::b378::EntityComponent;
using proton::b378::ListHead;
using proton::b378::ListNode;
using proton::b378::RawString;
using proton::b378::RawVec;
using proton::b378::Variant;
using proton::b378::VariantList;

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2030(std::uint64_t size);                               // operator new
void sub_140af1ff0(void* p, std::uint64_t size);                       // operator delete(p, size)
void sub_140ae6730(void* node, void* pos);                             // _List_node_base::_M_hook
void sub_140ae6750(void* node);                                        // _List_node_base::_M_unhook
char* sub_140ad2550(RawString* s, std::uint64_t* cap, std::uint64_t old);  // string::_M_create
void sub_140acf650(RawString* s);                                      // string::_M_dispose
void sub_140ad2440(RawString* dst, const RawString* src);              // string::_M_assign
void sub_1400883a0(RawString* s, const char* p, std::uint64_t n);      // string::_M_construct<true>
[[noreturn]] void sub_140b99a30(const char* what);                     // __throw_length_error
__declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
__declspec(dllimport) void __stdcall InitializeCriticalSection(void* cs);

// game / boost instantiations
void sub_1400014a0(void* ctrl);                                        // sp_counted_base::destroy (default)
void sub_140001a90(void* ctrl);                                        // sp_counted_base::release
void sub_140075c40(RawString* s, const char* lit, void* alloc);        // string(const char*, alloc)
void sub_140085a30(RawString* out, const char* lhs, const RawString* rhs);  // operator+(const char*, string)
void sub_140088570(void* tracked_variant);                             // tracked variant dtor
void sub_140088600(void* slot, void* tracked_variant);                 // slot tracked push_back
void sub_140088b80(void* lock);                                        // garbage_collecting_lock dtor
void sub_140088ca0(void* sig_impl, void* variant);                     // signal<void(Variant*)>::operator()
void sub_14008d190(void* sig_impl, VariantList* vl);                   // signal<void(VariantList*)>::operator()
void sub_1400040b0(void* slot);                                        // slot dtor
void sub_140078310(void* slot);                                        // slot tracked vector dtor
void sub_1400a9470(void* conn, void* impl, void* lock, std::int32_t* group, void* slot);  // nolock_connect
void sub_1400ab140(void* src_fn, void* dst_fn);                        // boost::function assign
void sub_1400b4190(void* sp, void* p);                                 // shared_ptr<combiner>::reset
void* sub_1400dcaa0(void* src_root, void* header);                     // grouped map _M_copy
void sub_1400d4a00(void* node);                                        // grouped map _M_erase
void sub_14009e460(void* sp, void* p);                                 // shared_ptr<mutex>::reset
void sub_140120080(RawVec* vec, void* elem);                           // vector<Entity*>::_M_realloc_append
void* sub_140aec260(void* node);                                       // _Rb_tree_increment
void sub_140b6df20(void* lock);                                        // garbage_collecting_lock auto_buffer dtor
std::uint8_t* sub_140001db0(Variant* v);                               // Variant::GetVector2()
void sub_140622750(Variant* v);                                        // Variant::~Variant
void sub_140627e00(Variant* v, const RawString* s);                    // Variant::Set(string)
void sub_1405c0d60(const char* fmt, ...);                              // LogError
void sub_1405c0e40(std::uint64_t* out, const std::uint8_t* size, std::uint32_t align);  // GetAlignmentOffset
std::int32_t sub_1405bf190();                                          // GetTiming()
void* sub_1405cf450(void* db);                                         // VariantDB::VariantDB
Variant* sub_1405cf650(void* db, const RawString* name);               // VariantDB::GetVarIfExists
Variant* sub_1405cf700(void* db, const RawString* name, Variant* def); // VariantDB::GetVarWithDefault
Variant* sub_1405cfad0(void* db, const RawString* name);               // VariantDB::GetVar
void* sub_1405cfe50(void* db, const RawString* name);                  // VariantDB::GetFunctionIfExists
void* sub_1405cff00(void* db, const RawString* name);                  // VariantDB::GetFunction
void sub_1405d0300(void* db, const RawString* name, VariantList* vl);  // VariantDB::CallFunctionIfExists
void sub_1405d3900(void* mgr, void* ent, std::int32_t time_ms, RawString* fn, VariantList* vl,
                   std::int32_t timing);                               // MessageManager::CallEntityFunction
void sub_1405f08c0();                                                  // &Entity::OnDelete (address only)

// recursion / cross calls through the original entries
Entity* sub_1405e9310(Entity* e, const RawString* name);
void sub_1405e9390(Entity* e, RawString* fn, VariantList* vl);
void sub_1405e9590(Entity* e, RawString* fn);
void sub_1405e9d40(Entity* e, RawVec* vec);
void sub_1405ea100(Entity* e, RawVec* vec, RawString* name);
EntityComponent* sub_1405e98f0(Entity* e, const RawString* name);
void sub_1405e87e0(Entity* e);
void sub_1405eb3e0(Entity* e, RawString* fn, VariantList* vl, const RawString* var_name,
                   std::uint32_t var_index, std::int32_t op, RawVec* ent_list);
void sub_1405ec2b0(Entity* e, RawString* fn, VariantList* vl, const RawString* var_name);
}

namespace proton {

namespace {

template <class T>
inline T& F(void* base, std::uint64_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
}

using FnManager = void (*)(void* in, void* out, std::int32_t op);

// --- strings ---------------------------------------------------------------

inline void InlineStrFree(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

struct StrGuard {
    RawString* s;
    ~StrGuard() {
        if (s != nullptr) InlineStrFree(s);
    }
};

struct StrDisposeGuard {
    RawString* s;
    ~StrDisposeGuard() {
        if (s != nullptr) sub_140acf650(s);
    }
};

// Inlined copy constructor: copies length + 1 bytes (including the NUL).
inline void StrCopy(RawString* d, const RawString* s) {
    std::uint64_t len = s->n;
    const char* src = s->p;
    d->p = d->buf;
    if (len > 0xf) {
        d->p = sub_140ad2550(d, &len, 0);
        d->cap = len;
        if (len == 0) {
            d->p[0] = src[0];
        } else if (len + 1 != 0) {
            std::memcpy(d->p, src, len + 1);
        } else {
            len = ~0ull;
        }
    } else if (len == 0) {
        d->p[0] = src[0];
    } else {
        std::memcpy(d->p, src, len + 1);
    }
    d->n = len;
}

// SSO literal (inlined string(const char*) for short constants).
inline void StrLit(RawString* d, const char* lit, std::uint64_t n) {
    d->p = d->buf;
    std::memcpy(d->buf, lit, n);
    d->buf[n] = 0;
    d->n = n;
}

// string operator==(a, b): size compare, then memcmp(a, b, n).
inline bool StrEq(const RawString* a, const RawString* b) {
    std::uint64_t n = a->n;
    if (n != b->n) return false;
    return n == 0 || std::memcmp(a->p, b->p, n) == 0;
}

// --- lists -----------------------------------------------------------------

inline void ListPushBefore(ListHead* head, ListNode* pos, void* value) {
    ListNode* node = static_cast<ListNode*>(sub_140af2030(0x18));
    node->value = value;
    sub_140ae6730(node, pos);
    ++head->size;
}

inline ListNode* ListEnd(ListHead* head) {
    return reinterpret_cast<ListNode*>(head);
}

// local std::list<Entity*> copy (temporary of the recursive calls).
struct LocalList {
    ListHead h;
    LocalList() {
        h.next = reinterpret_cast<ListNode*>(&h);
        h.prev = reinterpret_cast<ListNode*>(&h);
        h.size = 0;
    }
    ~LocalList() {
        ListNode* n = h.next;
        while (n != reinterpret_cast<ListNode*>(&h)) {
            ListNode* next = n->next;
            sub_140af1ff0(n, 0x18);
            n = next;
        }
    }
    void CopyFrom(ListHead* src) {
        for (ListNode* n = src->next; n != ListEnd(src); n = n->next) {
            void* v = n->value;
            ListNode* node = static_cast<ListNode*>(sub_140af2030(0x18));
            node->value = v;
            sub_140ae6730(node, &h);
            ++h.size;
        }
    }
};

// --- Variant helpers -------------------------------------------------------

inline void Notify(void* sig, void* variant) {
    if (sig != nullptr) sub_140088ca0(F<void*>(sig, 0x8), variant);
}

// Variant::GetUINT32() / GetVector2() on an unset variant (inlined in the original).
inline void VarEnsureUint32(Variant* v) {
    if (v->type == 0) {
        v->type = 5;
        F<std::uint32_t>(v->var, 0) = 0;
        Notify(v->sig_on_changed, v);
    }
}

inline void VarDefaultCtor(Variant* v) {
    v->str.p = v->str.buf;
    v->str.buf[0] = 0;
    v->str.n = 0;
    v->sig_on_changed = nullptr;
    v->type = 0;
}

inline void WeakRelease(char* cnt, const void* def) {
    if (__atomic_sub_fetch(&F<std::int32_t>(cnt, 0xc), 1, __ATOMIC_SEQ_CST) == 0) {
        void** vt = F<void**>(cnt, 0);
        if (vt[3] == def)
            reinterpret_cast<void (*)(void*)>(vt[1])(cnt);
        else
            reinterpret_cast<void (*)(void*)>(vt[3])(cnt);
    }
}

inline void SharedRelease(char* cnt, const void* def) {
    if (cnt != nullptr && __atomic_sub_fetch(&F<std::int32_t>(cnt, 0x8), 1, __ATOMIC_SEQ_CST) == 0) {
        GB_VCALL(void(void*), cnt, 0x10)(cnt);
        WeakRelease(cnt, def);
    }
}

// Inline vector<Entity*>::push_back.
inline void VecPushPtr(RawVec* vec, void** elem) {
    char* end = vec->end;
    if (end == vec->cap) {
        sub_140120080(vec, elem);
    } else {
        *reinterpret_cast<void**>(end) = *elem;
        vec->end = end + 8;
    }
}

struct VariantGuard {
    Variant* v;
    ~VariantGuard() {
        if (v != nullptr) sub_140622750(v);
    }
};

struct VariantListGuard {
    VariantList* vl;
    ~VariantListGuard() {
        if (vl == nullptr) return;
        Variant* p = &vl->v[8];
        do {
            --p;
            sub_140622750(p);
        } while (p != &vl->v[0]);
    }
};

}  // namespace

// 0x1405e87e0 (962 bytes): Entity::OneTimeInit().
//   GetFunction("OnDelete")->sig_function.connect(1, boost::bind(&Entity::OnDelete, this, _1))
// with boost::signals2 slot construction / trackable tracking / connect inlined.
void Entity_OneTimeInit(Entity* e) {
    e->tagged = 0;
    e->alignment = nullptr;
    e->filter_refs = 0;
    e->parent = nullptr;
    e->pos_var_cache = nullptr;
    e->size_cache = nullptr;
    RawString name;
    StrLit(&name, "OnDelete", 8);
    StrDisposeGuard g_name{&name};
    char* fo = static_cast<char*>(sub_1405cff00(e->shared_db, &name));

    // signals2::slot: tracked vector (+0x0..+0x18), boost::function (+0x18).
    alignas(16) std::uint64_t slot[7];
    slot[0] = slot[1] = slot[2] = slot[3] = 0;
    struct SlotGuard {
        std::uint64_t* s;
        int phase;  // 1: function assigned / tracking, 2: complete slot
        ~SlotGuard() {
            if (phase == 2) {
                sub_1400040b0(s);
            } else if (phase == 1) {
                std::uint64_t vt = s[3];
                if (vt != 0 && (vt & 1) == 0) {
                    FnManager m = *reinterpret_cast<FnManager*>(vt & ~1ull);
                    if (m != nullptr) m(s + 4, s + 4, 2);
                }
                sub_140078310(s);
            }
        }
    } g_slot{slot, 1};
    {
        // boost::function<void(VariantList*)> temporary holding the bind_t:
        // member pointer {fn, adj}, bound this.
        alignas(16) std::uint64_t f[4];
        f[2] = 0;
        f[1] = reinterpret_cast<std::uint64_t>(&::sub_1405f08c0);
        f[3] = reinterpret_cast<std::uint64_t>(e);
        f[0] = reinterpret_cast<std::uint64_t>(GB_GP(char, 0x140c8ebd0)) | 1;
        struct FnGuard {
            std::uint64_t* f;
            ~FnGuard() {
                std::uint64_t vt = f[0];
                if (vt != 0 && (vt & 1) == 0) {
                    FnManager m = *reinterpret_cast<FnManager*>(vt & ~1ull);
                    if (m != nullptr) m(f + 1, f + 1, 2);
                }
            }
        } g_fn{f};
        sub_1400ab140(f, slot + 3);
    }
    {
        // slot.track(trackable): variant<weak_ptr<trackable_pointee>, ...> (which = 0)
        alignas(16) std::uint64_t tv[3];
        void* px = e->trackable_px;
        char* pn = static_cast<char*>(e->trackable_pn);
        if (pn != nullptr) __atomic_add_fetch(&F<std::int32_t>(pn, 0xc), 1, __ATOMIC_SEQ_CST);
        F<std::int32_t>(tv, 0) = 0;
        tv[1] = reinterpret_cast<std::uint64_t>(px);
        tv[2] = reinterpret_cast<std::uint64_t>(pn);
        struct TvGuard {
            std::uint64_t* t;
            ~TvGuard() {
                if (t != nullptr) sub_140088570(t);
            }
        } g_tv{tv};
        sub_140088600(slot, tv);
        g_tv.t = nullptr;
        sub_140088570(tv);
    }
    g_slot.phase = 2;
    char* impl = F<char*>(fo, 0x18);
    std::int32_t group = 1;
    // garbage_collecting_lock: auto_buffer<shared_ptr<void>, store_n_objects<10>>
    // (inline storage +0x0, capacity +0xa0, buffer +0xa8, size +0xb0), mutex +0xb8.
    alignas(16) std::uint8_t lock[0xc0];
    F<std::uint64_t>(lock, 0xa0) = 10;
    F<void*>(lock, 0xa8) = lock;
    F<std::uint64_t>(lock, 0xb0) = 0;
    F<void*>(lock, 0xb8) = F<void*>(impl, 0x18);
    alignas(16) std::uint64_t conn[2];
    {
        struct LockGuard {
            std::uint8_t* l;
            int phase;  // 1: locked, 2: unlocked (buffer only)
            ~LockGuard() {
                if (phase == 1)
                    sub_140088b80(l);
                else if (phase == 2 && F<void*>(l, 0xa8) != nullptr)
                    sub_140b6df20(l);
            }
        } g_lock{lock, 0};
        EnterCriticalSection(F<void*>(lock, 0xb8));
        g_lock.phase = 1;
        sub_1400a9470(conn, impl, lock, &group, slot);
        g_lock.phase = 2;
        LeaveCriticalSection(F<void*>(lock, 0xb8));
        char* buf = F<char*>(lock, 0xa8);
        if (buf != nullptr) {
            std::uint64_t size = F<std::uint64_t>(lock, 0xb0);
            if (size != 0) {
                char* lo = buf - 0x10;
                char* p = buf + ((size - 1) << 4);
                while (lo < p) {
                    char* cnt = F<char*>(p, 0x8);
                    SharedRelease(cnt, GB_G(void*, 0x140d05610));
                    p -= 0x10;
                }
                buf = F<char*>(lock, 0xa8);
            }
            g_lock.phase = 0;
            std::uint64_t cap = F<std::uint64_t>(lock, 0xa0);
            if (cap > 10) sub_140af1ff0(buf, cap << 4);
        }
        g_lock.phase = 0;
    }
    char* ccnt = reinterpret_cast<char*>(conn[1]);
    if (ccnt != nullptr) WeakRelease(ccnt, GB_GP(char, 0x1400014a0));
    g_slot.phase = 0;
    sub_1400040b0(slot);
    g_name.s = nullptr;
    InlineStrFree(&name);
}


// 0x1405e9280 (60 bytes): Entity::AddEntity(Entity*) -> pEnt.
Entity* Entity_AddEntity(Entity* e, Entity* child) {
    child->parent = e;
    ListNode* node = static_cast<ListNode*>(sub_140af2030(0x18));
    node->value = child;
    sub_140ae6730(node, &e->children);
    ++e->children.size;
    return child;
}

// 0x1405e92c0 (65 bytes): Entity::AddComponent(EntityComponent*) -> pComp.
EntityComponent* Entity_AddComponent(Entity* e, EntityComponent* comp) {
    ListNode* node = static_cast<ListNode*>(sub_140af2030(0x18));
    node->value = comp;
    sub_140ae6730(node, &e->components);
    ++e->components.size;
    GB_VCALL(void(void*, void*), comp, 0x10)(comp, e);  // OnAdd(this)
    return comp;
}

// 0x1405e9310 (128 bytes): Entity::GetEntityByName(const string&).
Entity* Entity_GetEntityByName(Entity* e, const RawString* name) {
    if (e->tagged != 0) return nullptr;
    std::uint64_t n = name->n;
    if (n == e->name.n && (n == 0 || std::memcmp(name->p, e->name.p, n) == 0)) return e;
    ListNode* end = ListEnd(&e->children);
    ListNode* it = e->children.next;
    if (it == end) return nullptr;
    Entity* r;
    do {
        r = sub_1405e9310(static_cast<Entity*>(it->value), name);
        if (r != nullptr) break;
        it = it->next;
    } while (it != end);
    return r;
}

// 0x1405e9390 (499 bytes): Entity::CallFunctionRecursively(string, VariantList*).
void Entity_CallFunctionRecursively(Entity* e, RawString* fn, VariantList* vl) {
    sub_1405d0300(e->shared_db, fn, vl);
    LocalList tmp;
    if (e->children.next == ListEnd(&e->children)) return;
    tmp.CopyFrom(&e->children);
    for (ListNode* n = tmp.h.next; n != ListEnd(&tmp.h); n = n->next) {
        Entity* child = static_cast<Entity*>(n->value);
        RawString s;
        StrCopy(&s, fn);
        StrDisposeGuard g{&s};
        sub_1405e9390(child, &s, vl);
        g.s = nullptr;
        InlineStrFree(&s);
    }
}

// 0x1405e9590 (507 bytes): Entity::CallFunctionRecursively(string, NULL) (constprop).
void Entity_CallFunctionRecursivelyNoArgs(Entity* e, RawString* fn) {
    sub_1405d0300(e->shared_db, fn, nullptr);
    LocalList tmp;
    if (e->children.next == ListEnd(&e->children)) return;
    tmp.CopyFrom(&e->children);
    for (ListNode* n = tmp.h.next; n != ListEnd(&tmp.h); n = n->next) {
        Entity* child = static_cast<Entity*>(n->value);
        RawString s;
        StrCopy(&s, fn);
        StrDisposeGuard g{&s};
        sub_1405e9590(child, &s);
        g.s = nullptr;
        InlineStrFree(&s);
    }
}

namespace {

// Inlined copy of a component's m_name for comparison.  Returns false on the
// (unreachable) heap length ~0 path, where the original leaves the loop
// returning 0 without freeing the copy.
inline bool CompNameCopy(RawString* d, const EntityComponent* c) {
    std::uint64_t len = c->name.n;
    const char* src = c->name.p;
    d->p = d->buf;
    if (len > 0xf) {
        d->p = sub_140ad2550(d, &len, 0);
        d->cap = len;
        if (len == 0) {
            d->p[0] = src[0];
        } else {
            if (len + 1 == 0) return false;
            std::memcpy(d->p, src, len + 1);
        }
    } else if (len == 0) {
        d->p[0] = src[0];
    } else {
        std::memcpy(d->p, src, len + 1);
    }
    d->n = len;
    return true;
}

}  // namespace

// 0x1405e98f0 (293 bytes): Entity::GetComponentByName(name, false) (constprop).
EntityComponent* Entity_GetComponentByName(Entity* e, const RawString* name) {
    ListNode* end = ListEnd(&e->components);
    for (ListNode* it = e->components.next; it != end; it = it->next) {
        RawString s;
        if (!CompNameCopy(&s, static_cast<EntityComponent*>(it->value))) return nullptr;
        std::uint64_t n = name->n;
        bool eq = (n == s.n) && (n == 0 || std::memcmp(name->p, s.p, n) == 0);
        InlineStrFree(&s);
        if (eq) return static_cast<EntityComponent*>(it->value);
    }
    return nullptr;
}

// 0x1405e9a20 (146 bytes): Entity::MoveEntityToBottomByAddress(Entity*).
void Entity_MoveEntityToBottomByAddress(Entity* e, Entity* child) {
    ListNode* end = ListEnd(&e->children);
    ListNode* it = e->children.next;
    for (;;) {
        if (it == end) {
            sub_1405c0d60(GB_GP(const char, 0x140c8e7d0));  // "Unable to find entity to remove"
            return;
        }
        if (it->value == child) break;
        it = it->next;
    }
    --e->children.size;
    sub_140ae6750(it);
    sub_140af1ff0(it, 0x18);
    ListNode* pos = e->children.next;
    ListNode* node = static_cast<ListNode*>(sub_140af2030(0x18));
    node->value = child;
    sub_140ae6730(node, pos);
    ++e->children.size;
}

// 0x1405e9ac0 (139 bytes): Entity::MoveEntityToTopByAddress(Entity*).
void Entity_MoveEntityToTopByAddress(Entity* e, Entity* child) {
    ListNode* end = ListEnd(&e->children);
    ListNode* it = e->children.next;
    for (;;) {
        if (it == end) {
            sub_1405c0d60(GB_GP(const char, 0x140c8e7d0));  // "Unable to find entity to remove"
            return;
        }
        if (it->value == child) break;
        it = it->next;
    }
    --e->children.size;
    sub_140ae6750(it);
    sub_140af1ff0(it, 0x18);
    ListNode* node = static_cast<ListNode*>(sub_140af2030(0x18));
    node->value = child;
    sub_140ae6730(node, end);
    ++e->children.size;
}

// 0x1405e9b50 (119 bytes): Entity::RemoveComponentByAddress(comp, true) (constprop).
void Entity_RemoveComponentByAddress(Entity* e, EntityComponent* comp) {
    ListNode* end = ListEnd(&e->components);
    ListNode* it = e->components.next;
    for (;;) {
        if (it == end) return;
        if (it->value == comp) break;
        it = it->next;
    }
    GB_VCALL(void(void*), comp, 0x18)(comp);  // OnRemove()
    void* v = it->value;
    if (v != nullptr) GB_VCALL(void(void*), v, 0x8)(v);  // deleting dtor
    --e->components.size;
    sub_140ae6750(it);
    sub_140af1ff0(it, 0x18);
}

// 0x1405e9bd0 (367 bytes): Entity::RemoveComponentByName(const string&).
bool Entity_RemoveComponentByName(Entity* e, const RawString* name) {
    ListNode* end = ListEnd(&e->components);
    for (ListNode* it = e->components.next; it != end; it = it->next) {
        RawString s;
        if (!CompNameCopy(&s, static_cast<EntityComponent*>(it->value))) return false;
        std::uint64_t n = s.n;
        bool eq = (name->n == n) && (n == 0 || std::memcmp(s.p, name->p, n) == 0);
        InlineStrFree(&s);
        if (eq) {
            void* c = it->value;
            GB_VCALL(void(void*), c, 0x18)(c);  // OnRemove()
            c = it->value;
            if (c != nullptr) GB_VCALL(void(void*), c, 0x8)(c);  // deleting dtor
            --e->components.size;
            sub_140ae6750(it);
            sub_140af1ff0(it, 0x18);
            return true;
        }
    }
    return false;
}

// 0x1405e9d40 (959 bytes): Entity::AddEntitiesToVectorRescursively(vector<Entity*>*).
// The original unrolls the recursion eight levels deep; the order of
// push_back / descent (pre-order) is identical.
void Entity_AddEntitiesToVectorRecursively(Entity* e, RawVec* vec) {
    ListNode* end = ListEnd(&e->children);
    for (ListNode* it = e->children.next; it != end; it = it->next) {
        VecPushPtr(vec, &it->value);
        Entity_AddEntitiesToVectorRecursively(static_cast<Entity*>(it->value), vec);
    }
}

// 0x1405ea100 (382 bytes): Entity::GetEntitiesByName(vector<Entity*>*, string).
void Entity_GetEntitiesByName(Entity* e, RawVec* vec, RawString* name) {
    if (e->tagged != 0) return;
    std::uint64_t n = name->n;
    if (n == e->name.n && (n == 0 || std::memcmp(name->p, e->name.p, n) == 0)) {
        void* self = e;
        VecPushPtr(vec, &self);
    }
    ListNode* end = ListEnd(&e->children);
    for (ListNode* it = e->children.next; it != end; it = it->next) {
        Entity* child = static_cast<Entity*>(it->value);
        RawString s;
        StrCopy(&s, name);
        StrDisposeGuard g{&s};
        sub_1405ea100(child, vec, &s);
        g.s = nullptr;
        InlineStrFree(&s);
    }
}

namespace {

// Inlined Variant::Set(uint32): type 5, value, OnChanged signal.
inline void VarSetUint32(Variant* v, std::uint32_t val) {
    void* sig = v->sig_on_changed;
    v->type = 5;
    F<std::uint32_t>(v->var, 0) = val;
    Notify(sig, v);
}

inline void DbSetUint32Lit(void* db, const char* lit, std::uint64_t n, std::uint32_t val) {
    RawString s;
    StrLit(&s, lit, n);
    StrDisposeGuard g{&s};
    VarSetUint32(sub_1405cfad0(db, &s), val);
    g.s = nullptr;
    InlineStrFree(&s);
}

inline EntityComponent* CompByLit(Entity* e, const char* lit, std::uint64_t n) {
    RawString s;
    StrLit(&s, lit, n);
    StrDisposeGuard g{&s};
    EntityComponent* c = sub_1405e98f0(e, &s);
    g.s = nullptr;
    InlineStrFree(&s);
    return c;
}

}  // namespace

// 0x1405ea280 (553 bytes): game helper: "ic_anim".duration_ms = 0,
// "OverlayRender".frameX / frameY = (x, y).
void Entity_SetOverlayFrame(Entity* e, std::uint32_t frame_x, std::uint32_t frame_y) {
    EntityComponent* anim = CompByLit(e, "ic_anim", 7);
    if (anim != nullptr) DbSetUint32Lit(anim->shared_db, "duration_ms", 11, 0);
    EntityComponent* ov = CompByLit(e, "OverlayRender", 13);
    if (ov == nullptr) return;
    void* db = ov->shared_db;
    {
        RawString s;
        char alloc;
        sub_140075c40(&s, GB_GP(const char, 0x140c8e7f0), &alloc);  // "frameX"
        StrDisposeGuard g{&s};
        VarSetUint32(sub_1405cfad0(db, &s), frame_x);
        g.s = nullptr;
        InlineStrFree(&s);
    }
    DbSetUint32Lit(db, "frameY", 6, frame_y);
}

// 0x1405ea4b0 (359 bytes): game helper: "OverlayRender".dontAddBasePath = 1,
// fileName = file.
void Entity_SetOverlayFileNoBasePath(Entity* e, const RawString* file) {
    if (e == nullptr) return;
    EntityComponent* ov = CompByLit(e, "OverlayRender", 13);
    if (ov == nullptr) return;
    void* db = ov->shared_db;
    DbSetUint32Lit(db, "dontAddBasePath", 15, 1);
    RawString s;
    StrLit(&s, "fileName", 8);
    StrDisposeGuard g{&s};
    sub_140627e00(sub_1405cfad0(db, &s), file);
    g.s = nullptr;
    InlineStrFree(&s);
}

// 0x1405eb320 (192 bytes): EntityComponent::EntityComponent().
void EntityComponent_Ctor(EntityComponent* c) {
    c->trackable_px = nullptr;
    c->trackable_pn = nullptr;
    // boost::signals2::trackable: shared_ptr<trackable_pointee>(0).  The
    // catch(...) { checked_delete(0); throw; } of shared_count only rethrows.
    char* cnt = static_cast<char*>(sub_140af2030(0x18));
    F<void*>(cnt, 0x10) = nullptr;
    F<std::uint64_t>(cnt, 0x8) = 0x100000001ull;
    c->trackable_pn = cnt;
    c->name.buf[0] = 0;
    F<char*>(cnt, 0) = GB_G(char*, 0x140d08500) + 0x10;
    c->vtbl = GB_GP(char, 0x140c8eba0);
    c->name.p = c->name.buf;
    c->name.n = 0;
    struct CtorGuard {
        EntityComponent* c;
        ~CtorGuard() {
            if (c == nullptr) return;
            sub_140acf650(&c->name);
            if (c->trackable_pn != nullptr) sub_140001a90(c->trackable_pn);
        }
    } g{c};
    sub_1405cf450(c->shared_db);
    g.c = nullptr;
    c->parent = nullptr;
}

namespace {

// Builds VariantList(Variant(p)) on the stack (inlined in the original): a
// temporary Variant of `type` (its 16-byte m_var left uninitialised, copied
// verbatim) is assigned into slot 0, the other seven slots default-construct.
inline void VariantListFromPtr(VariantList* vl, Variant* tmp, std::int32_t type, void* p) {
    tmp->str.p = tmp->str.buf;
    tmp->str.n = 0;
    tmp->str.buf[0] = 0;
    tmp->sig_on_changed = nullptr;
    tmp->type = type;
    tmp->pvoid = p;
    for (int i = 1; i < 8; ++i) VarDefaultCtor(&vl->v[i]);
    Variant* v0 = &vl->v[0];
    v0->str.p = v0->str.buf;
    v0->str.buf[0] = 0;
    v0->str.n = 0;
    v0->sig_on_changed = nullptr;
    v0->type = type;
    v0->pvoid = p;
    std::memcpy(v0->var, tmp->var, sizeof(v0->var));
}

}  // namespace

// 0x1405eca70 (934 bytes): Entity::SetTaggedForDeletion().
//   GetMessageManager()->CallEntityFunction(this, 0, "OnDelete", &VariantList(this), GetTiming())
void Entity_SetTaggedForDeletion(Entity* e) {
    if (e->tagged != 0) return;
    e->tagged = 1;
    alignas(16) Variant tmp;
    alignas(16) VariantList vl;
    VariantListFromPtr(&vl, &tmp, 6, e);
    VariantGuard g_tmp{&tmp};
    VariantListGuard g_vl{&vl};
    sub_140ad2440(&vl.v[0].str, &tmp.str);
    Notify(vl.v[0].sig_on_changed, &vl.v[0]);
    g_tmp.v = nullptr;
    sub_140622750(&tmp);
    std::int32_t timing = sub_1405bf190();
    RawString fn;
    StrLit(&fn, "OnDelete", 8);
    {
        StrDisposeGuard g_fn{&fn};
        sub_1405d3900(GB_G(void*, 0x140d04a50), e, 0, &fn, &vl, timing);
        g_fn.s = nullptr;
    }
    InlineStrFree(&fn);
}

// 0x1405ece20 (817 bytes): EntityComponent::OnRemove().
//   if (FunctionObject* p = GetShared()->GetFunctionIfExists("OnDelete"))
//       p->sig_function(&VariantList(this));
void EntityComponent_OnRemove(EntityComponent* c) {
    RawString fn;
    StrLit(&fn, "OnDelete", 8);
    char* fo = static_cast<char*>(sub_1405cfe50(c->shared_db, &fn));
    // the original never frees this SSO literal (it cannot be on the heap)
    if (fo == nullptr) return;
    alignas(16) Variant tmp;
    alignas(16) VariantList vl;
    VariantListFromPtr(&vl, &tmp, 7, c);
    VariantGuard g_tmp{&tmp};
    VariantListGuard g_vl{&vl};
    sub_140ad2440(&vl.v[0].str, &tmp.str);
    Notify(vl.v[0].sig_on_changed, &vl.v[0]);
    g_tmp.v = nullptr;
    sub_140622750(&tmp);
    sub_14008d190(F<void*>(fo, 0x18), &vl);
}

namespace {

constexpr std::uint64_t kVariantStride = 0x48;

inline Variant* VarAt(VariantList* vl, std::uint64_t off) {
    return reinterpret_cast<Variant*>(reinterpret_cast<char*>(vl) + off);
}

// Variant 3 (filter result, uint32): inlined GetUINT32() on an unset variant.
// Returns false when the original skips the following compare (unset, no signal).
inline bool FilterResultEnsure(VariantList* vl) {
    Variant* r = &vl->v[3];
    if (r->type != 0) return true;
    void* sig = r->sig_on_changed;
    r->type = 5;
    F<std::uint32_t>(r->var, 0) = 0;
    if (sig == nullptr) return false;
    sub_140088ca0(F<void*>(sig, 0x8), r);
    return true;
}

// GetShared()->GetFunctionIfExists(prefix + fn), prefix "Filter" / "Post".
inline void* FindFn(Entity* e, bool post, const RawString* fn) {
    RawString s;
    const char* lit = post ? GB_GP(const char, 0x140c8e7fe)    // "Post"
                           : GB_GP(const char, 0x140c8e7f7);   // "Filter"
    sub_140085a30(&s, lit, fn);
    StrDisposeGuard g{&s};
    void* r = sub_1405cfe50(e->shared_db, &s);
    g.s = nullptr;
    InlineStrFree(&s);
    return r;
}

// "Post" lookup after a Filter result of 1 (string released with _M_dispose).
inline void* FindPostDispose(Entity* e, const RawString* fn) {
    RawString s;
    sub_140085a30(&s, GB_GP(const char, 0x140c8e7fe), fn);  // "Post"
    StrDisposeGuard g{&s};
    return sub_1405cfe50(e->shared_db, &s);
}

// Inlined alignment/size2d/pos2d cache initialisation (m_pAlignment == NULL).
inline void InitVarCaches(Entity* e) {
    void* db = e->shared_db;
    {
        alignas(16) Variant def;
        VarDefaultCtor(&def);
        def.type = 5;
        F<std::uint32_t>(def.var, 0) = 0;
        VariantGuard g_def{&def};
        RawString s;
        char alloc;
        sub_140075c40(&s, GB_GP(const char, 0x140c8e803), &alloc);  // "alignment"
        StrDisposeGuard g_s{&s};
        Variant* r = sub_1405cf700(db, &s, &def);
        if (r->type == 0) {
            r->type = 5;
            F<std::uint32_t>(r->var, 0) = 0;
            Notify(r->sig_on_changed, r);
        }
        e->alignment = reinterpret_cast<std::uint32_t*>(r->var);
        g_s.s = nullptr;
        sub_140acf650(&s);
        g_def.v = nullptr;
        sub_140622750(&def);
    }
    {
        alignas(16) Variant def;
        VarDefaultCtor(&def);
        def.type = 3;
        F<std::uint64_t>(def.var, 0) = 0;
        VariantGuard g_def{&def};
        RawString s;
        char alloc;
        sub_140075c40(&s, GB_GP(const char, 0x140c8e80d), &alloc);  // "size2d"
        StrDisposeGuard g_s{&s};
        e->size_cache = sub_140001db0(sub_1405cf700(db, &s, &def));
        g_s.s = nullptr;
        sub_140acf650(&s);
        g_def.v = nullptr;
        sub_140622750(&def);
    }
    {
        alignas(16) Variant def;
        VarDefaultCtor(&def);
        def.type = 3;
        F<std::uint64_t>(def.var, 0) = 0;
        VariantGuard g_def{&def};
        RawString s;
        char alloc;
        sub_140075c40(&s, GB_GP(const char, 0x140c8e814), &alloc);  // "pos2d"
        StrDisposeGuard g_s{&s};
        e->pos_var_cache = sub_1405cf700(db, &s, &def);
        g_s.s = nullptr;
        sub_140acf650(&s);
        g_def.v = nullptr;
        sub_140622750(&def);
    }
}

// Packed CL_Vec2f lane ops on the raw 8 bytes (addps / subps a, b).
inline std::uint64_t Vec2Op(std::uint64_t a, std::uint64_t b, bool sub) {
    float ax, ay, bx, by;
    std::memcpy(&ax, reinterpret_cast<char*>(&a), 4);
    std::memcpy(&ay, reinterpret_cast<char*>(&a) + 4, 4);
    std::memcpy(&bx, reinterpret_cast<char*>(&b), 4);
    std::memcpy(&by, reinterpret_cast<char*>(&b) + 4, 4);
    float rx = sub ? ax - bx : ax + bx;
    float ry = sub ? ay - by : ay + by;
    std::uint64_t r;
    std::memcpy(reinterpret_cast<char*>(&r), &rx, 4);
    std::memcpy(reinterpret_cast<char*>(&r) + 4, &ry, 4);
    return r;
}

// Inline vector<EntityCall>::emplace_back() of a zero element; returns it.
inline EntityCall* CallVecEmplace(RawVec* vec) {
    char* end = vec->end;
    char* cap = vec->cap;
    if (end != cap) {
        EntityCall* el = reinterpret_cast<EntityCall*>(end);
        el->ent = nullptr;
        el->updated = 0;
        vec->end = end + 0x10;
        return el;
    }
    char* old = vec->begin;
    std::uint64_t bytes = static_cast<std::uint64_t>(end - old);
    std::uint64_t size = static_cast<std::uint64_t>(static_cast<std::int64_t>(bytes) >> 4);
    if (size == 0x7ffffffffffffffull) sub_140b99a30(GB_GP(const char, 0x140c8e7b0));
    std::uint64_t grow = size != 0 ? size : 1;
    std::uint64_t ncap = size + grow;
    if (ncap > 0x7ffffffffffffffull) ncap = 0x7ffffffffffffffull;
    std::uint64_t nbytes = ncap << 4;
    char* nb = static_cast<char*>(sub_140af2030(nbytes));
    EntityCall* el = reinterpret_cast<EntityCall*>(nb + bytes);
    el->ent = nullptr;
    el->updated = 0;
    char* d = nb;
    for (char* s = old; s != end; s += 0x10, d += 0x10) {
        F<std::uint64_t>(d, 0) = F<std::uint64_t>(s, 0);
        F<std::uint64_t>(d, 8) = F<std::uint64_t>(s, 8);
    }
    if (old != nullptr) sub_140af1ff0(old, static_cast<std::uint64_t>(cap - old));
    vec->begin = nb;
    vec->end = reinterpret_cast<char*>(el) + 0x10;
    vec->cap = nb + nbytes;
    return el;
}

// Shared Filter prologue.  Returns true when the original returns early
// (Filter result 1: call "Post" if it exists, then return).
inline bool RunFilter(Entity* e, RawString* fn, VariantList* vl, void** filter_out) {
    void* filter = nullptr;
    if (e->filter_refs > 0) {
        filter = FindFn(e, false, fn);
        if (filter != nullptr) {
            VarSetUint32(&vl->v[3], 0);
            sub_14008d190(F<void*>(filter, 0x18), vl);
            if (FilterResultEnsure(vl) && F<std::int32_t>(vl->v[3].var, 0) == 1) {
                void* post = FindPostDispose(e, fn);
                if (post != nullptr) sub_14008d190(F<void*>(post, 0x18), vl);
                return true;
            }
        }
    }
    *filter_out = filter;
    return false;
}

}  // namespace

// 0x1405eb3e0 (2567 bytes): Entity::CallFunctionRecursivelyWithUpdatedVar(
//     string fn, VariantList* vl, const string& varName, int varIndex, int op,
//     vector<EntityCall>* list).
void Entity_CallFunctionRecursivelyWithUpdatedVar(Entity* e, RawString* fn, VariantList* vl,
                                                  const RawString* var_name, std::uint32_t var_index,
                                                  std::int32_t op, RawVec* list) {
    void* filter;
    if (RunFilter(e, fn, vl, &filter)) return;

    std::uint64_t idx = var_index;
    Variant* vv = VarAt(vl, (0 - idx) & 0x48);
    void* const* sig_slot = &F<void*>(vl, idx * kVariantStride + 0x40);
    if (vv->type == 0) {
        vv->type = 3;
        F<std::uint64_t>(vv->var, 0) = 0;
        void* sig = *sig_slot;
        if (sig != nullptr) sub_140088ca0(F<void*>(sig, 0x8), vv);
    }
    std::uint64_t* vvalue = &F<std::uint64_t>(vv->var, 0);
    const std::uint64_t saved = *vvalue;

    if (e->alignment == nullptr) InitVarCaches(e);
    std::uint32_t align = *e->alignment;
    if (align != 0) {
        std::uint64_t off;
        sub_1405c0e40(&off, e->size_cache, align);
        if (op == 2) off ^= GB_G(std::uint64_t, 0x140c8ec58);  // negate both lanes
        std::uint64_t* p = reinterpret_cast<std::uint64_t*>(sub_140001db0(vv));
        *p = Vec2Op(off, *p, false);
    }

    Variant* var = sub_1405cf650(e->shared_db, var_name);
    if (list != nullptr) {
        EntityCall* el = CallVecEmplace(list);
        el->ent = e;
        if (vv->type == 0) {
            vv->type = 3;
            *vvalue = 0;
            void* sig = *sig_slot;
            if (sig != nullptr) sub_140088ca0(F<void*>(sig, 0x8), vv);
        }
        el->updated = *vvalue;
    } else {
        sub_1405d0300(e->shared_db, fn, vl);
    }

    if (var != nullptr) {
        if (var->type == 3) {
            std::uint64_t* a = reinterpret_cast<std::uint64_t*>(sub_140001db0(var));
            std::uint64_t* b = reinterpret_cast<std::uint64_t*>(sub_140001db0(vv));
            std::uint64_t r = Vec2Op(*b, *a, op == 3);
            vv->type = 3;
            *vvalue = r;
            void* sig = *sig_slot;
            if (sig != nullptr) sub_140088ca0(F<void*>(sig, 0x8), vv);
        } else {
            sub_1405c0d60(GB_GP(const char, 0x140c8e820));  // "Don't know how to add this type"
        }
    }

    bool descend = true;
    if (filter != nullptr) {
        if (FilterResultEnsure(vl) && F<std::int32_t>(vl->v[3].var, 0) == 2) descend = false;
    }
    if (descend && e->children.next != ListEnd(&e->children)) {
        LocalList tmp;
        tmp.CopyFrom(&e->children);
        for (ListNode* n = tmp.h.next; n != ListEnd(&tmp.h); n = n->next) {
            Entity* child = static_cast<Entity*>(n->value);
            RawString s;
            s.p = s.buf;
            sub_1400883a0(&s, fn->p, fn->n);
            StrDisposeGuard g{&s};
            sub_1405eb3e0(child, &s, vl, var_name, var_index, op, list);
            g.s = nullptr;
            InlineStrFree(&s);
        }
    }

    if (var != nullptr && var->type == 3) {
        vv->type = 3;
        *vvalue = saved;
        void* sig = *sig_slot;
        if (sig != nullptr) sub_140088ca0(F<void*>(sig, 0x8), vv);
    }
    if (e->filter_refs > 0) {
        void* post = FindFn(e, true, fn);
        if (post != nullptr) sub_14008d190(F<void*>(post, 0x18), vl);
    }
}

namespace {

// Shared body of the two LTO clones 0x1405ebdf0 / 0x1405ec030 (they differ only
// in how the saved Variant 1 value is reloaded after an unset/no-signal init).
inline void UpdatedVarBackwards(Entity* e, RawString* fn, VariantList* vl, const RawString* var_name,
                                bool reload_after_init) {
    RawVec vec;
    vec.begin = vec.end = vec.cap = nullptr;
    struct VecGuard {
        RawVec* v;
        ~VecGuard() {
            if (v->begin != nullptr)
                sub_140af1ff0(v->begin, static_cast<std::uint64_t>(v->cap - v->begin));
        }
    } g_vec{&vec};
    {
        RawString s;
        StrCopy(&s, fn);
        StrDisposeGuard g{&s};
        sub_1405eb3e0(e, &s, vl, var_name, 1, 3, &vec);
        g.s = nullptr;
        InlineStrFree(&s);
    }
    Variant* v1 = &vl->v[1];
    std::uint64_t* val = &F<std::uint64_t>(v1->var, 0);
    std::uint64_t saved;
    if (reload_after_init) {
        if (v1->type == 0) {
            v1->type = 3;
            *val = 0;
            Notify(v1->sig_on_changed, v1);
        }
        saved = *val;
    } else {
        saved = 0;
        if (v1->type != 0) {
            saved = *val;
        } else {
            void* sig = v1->sig_on_changed;
            v1->type = 3;
            *val = 0;
            if (sig != nullptr) {
                sub_140088ca0(F<void*>(sig, 0x8), v1);
                saved = *val;
            }
        }
    }
    std::int32_t n = static_cast<std::int32_t>(static_cast<std::int64_t>(vec.end - vec.begin) >> 4);
    if (n > 0) {
        for (std::int64_t i = static_cast<std::int64_t>(static_cast<std::uint32_t>(n)) - 1; i >= 0; --i) {
            EntityCall* el = reinterpret_cast<EntityCall*>(vec.begin) + i;
            v1->type = 3;
            *val = el->updated;
            Notify(v1->sig_on_changed, v1);
            el = reinterpret_cast<EntityCall*>(vec.begin) + i;
            sub_1405d0300(el->ent->shared_db, fn, vl);
        }
    }
    v1->type = 3;
    *val = saved;
    Notify(v1->sig_on_changed, v1);
}

}  // namespace

// 0x1405ebdf0 (573 bytes): Entity::CallFunctionRecursivelyWithUpdatedVarBackwards
//   (varIndex 1, op 3): collect, then call in reverse order with each saved value.
void Entity_CallFunctionRecursivelyWithUpdatedVarBackwards(Entity* e, RawString* fn, VariantList* vl,
                                                           const RawString* var_name) {
    UpdatedVarBackwards(e, fn, vl, var_name, true);
}

// 0x1405ec030 (630 bytes): second LTO clone of the above.
void Entity_CallFunctionRecursivelyWithUpdatedVarBackwards2(Entity* e, RawString* fn, VariantList* vl,
                                                            const RawString* var_name) {
    UpdatedVarBackwards(e, fn, vl, var_name, false);
}

// 0x1405ec2b0 (1979 bytes): Entity::CallFunctionRecursivelyWithUpdatedVar
//   (constprop: varIndex 0, op 2, list NULL).  In this clone the alignment
//   offset is subtracted from Variant 0 directly (no GetVector2 call).
void Entity_CallFunctionRecursivelyWithUpdatedVar0(Entity* e, RawString* fn, VariantList* vl,
                                                   const RawString* var_name) {
    void* filter;
    if (RunFilter(e, fn, vl, &filter)) return;

    Variant* v0 = &vl->v[0];
    std::uint64_t* val = &F<std::uint64_t>(v0->var, 0);
    std::uint64_t saved;
    if (v0->type != 0) {
        saved = *val;
    } else {
        void* sig = v0->sig_on_changed;
        v0->type = 3;
        *val = 0;
        saved = 0;
        if (sig != nullptr) {
            sub_140088ca0(F<void*>(sig, 0x8), v0);
            saved = *val;
        }
    }

    if (e->alignment == nullptr) InitVarCaches(e);
    std::uint32_t align = *e->alignment;
    if (align != 0) {
        std::uint64_t off;
        sub_1405c0e40(&off, e->size_cache, align);
        std::uint64_t cur;
        if (v0->type != 0) {
            cur = *val;
        } else {
            void* sig = v0->sig_on_changed;
            v0->type = 3;
            *val = 0;
            cur = 0;
            if (sig != nullptr) {
                sub_140088ca0(F<void*>(sig, 0x8), v0);
                cur = *val;
            }
        }
        *val = Vec2Op(cur, off, true);
    }

    Variant* var = sub_1405cf650(e->shared_db, var_name);
    sub_1405d0300(e->shared_db, fn, vl);
    if (var != nullptr) {
        if (var->type == 3) {
            std::uint64_t* a = reinterpret_cast<std::uint64_t*>(sub_140001db0(var));
            std::uint64_t* b = reinterpret_cast<std::uint64_t*>(sub_140001db0(v0));
            std::uint64_t r = Vec2Op(*b, *a, false);
            void* sig = v0->sig_on_changed;
            v0->type = 3;
            *val = r;
            Notify(sig, v0);
        } else {
            sub_1405c0d60(GB_GP(const char, 0x140c8e820));  // "Don't know how to add this type"
        }
    }

    bool descend = true;
    if (filter != nullptr) {
        if (FilterResultEnsure(vl) && F<std::int32_t>(vl->v[3].var, 0) == 2) descend = false;
    }
    if (descend && e->children.next != ListEnd(&e->children)) {
        LocalList tmp;
        tmp.CopyFrom(&e->children);
        for (ListNode* n = tmp.h.next; n != ListEnd(&tmp.h); n = n->next) {
            Entity* child = static_cast<Entity*>(n->value);
            RawString s;
            s.p = s.buf;
            sub_1400883a0(&s, fn->p, fn->n);
            StrDisposeGuard g{&s};
            sub_1405ec2b0(child, &s, vl, var_name);
            g.s = nullptr;
            InlineStrFree(&s);
        }
    }

    if (var != nullptr && var->type == 3) {
        void* sig = v0->sig_on_changed;
        v0->type = 3;
        *val = saved;
        Notify(sig, v0);
    }
    if (e->filter_refs > 0) {
        void* post = FindFn(e, true, fn);
        if (post != nullptr) sub_14008d190(F<void*>(post, 0x18), vl);
    }
}

}  // namespace proton

GB_HOOK(0x1405e87e0, proton::Entity_OneTimeInit)
GB_HOOK(0x1405e9280, proton::Entity_AddEntity)
GB_HOOK(0x1405e92c0, proton::Entity_AddComponent)
GB_HOOK(0x1405e9310, proton::Entity_GetEntityByName)
GB_HOOK(0x1405e9390, proton::Entity_CallFunctionRecursively)
GB_HOOK(0x1405e9590, proton::Entity_CallFunctionRecursivelyNoArgs)
GB_HOOK(0x1405e98f0, proton::Entity_GetComponentByName)
GB_HOOK(0x1405e9a20, proton::Entity_MoveEntityToBottomByAddress)
GB_HOOK(0x1405e9ac0, proton::Entity_MoveEntityToTopByAddress)
GB_HOOK(0x1405e9b50, proton::Entity_RemoveComponentByAddress)
GB_HOOK(0x1405e9bd0, proton::Entity_RemoveComponentByName)
GB_HOOK(0x1405e9d40, proton::Entity_AddEntitiesToVectorRecursively)
GB_HOOK(0x1405ea100, proton::Entity_GetEntitiesByName)
GB_HOOK(0x1405ea280, proton::Entity_SetOverlayFrame)
GB_HOOK(0x1405ea4b0, proton::Entity_SetOverlayFileNoBasePath)
GB_HOOK(0x1405eb320, proton::EntityComponent_Ctor)
GB_HOOK(0x1405eb3e0, proton::Entity_CallFunctionRecursivelyWithUpdatedVar)
GB_HOOK(0x1405ebdf0, proton::Entity_CallFunctionRecursivelyWithUpdatedVarBackwards)
GB_HOOK(0x1405ec030, proton::Entity_CallFunctionRecursivelyWithUpdatedVarBackwards2)
GB_HOOK(0x1405ec2b0, proton::Entity_CallFunctionRecursivelyWithUpdatedVar0)
GB_HOOK(0x1405eca70, proton::Entity_SetTaggedForDeletion)
GB_HOOK(0x1405ece20, proton::EntityComponent_OnRemove)
