// gt-0423 (batches.json index 422): GenericDialog / Lua dialog value accessors,
// std::map<std::string, ...> tree helpers used by the dialog request parser,
// the ClientLuaDialogExtension lambda manager, and the tile-update spec validator.
// Translated 1:1 from the original machine code (Hex-Rays output cross-checked
// against the disassembly in rebuild-asm/text/chunks/1406c3110.asm).
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_422_types.hpp"

using gt::inventory::CxxString;
using namespace gt::b422;

extern "C" {
// runtime / libstdc++ (bound to the original instances)
void* sub_140af2030(std::uint64_t n);                                   // operator new
void sub_140af1ff0(void* p, std::uint64_t n);                           // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t n);                                   // __cxa_allocate_exception
void sub_140af2410(void* exc);                                          // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);    // __cxa_throw
void sub_140ac6080(void* exc, const char* what);                        // std::runtime_error(const char*)
void sub_140ac60b0(void* exc, const void* what_str);                    // std::runtime_error(const std::string&)
void sub_140ac61e0(void* exc);                                          // ~runtime_error()
void sub_140acf650(void* str);                                          // ~basic_string()
void* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);  // string::_M_create
RbNode* sub_140aec1b0(RbNode* node);                                    // _Rb_tree_decrement
RbNode* sub_140aec260(RbNode* node);                                    // _Rb_tree_increment
RbNode* sub_140aec890(RbNode* node, RbNode* header);                    // _Rb_tree_rebalance_for_erase
void sub_140aecde0(bool insert_left, RbNode* node, RbNode* parent, RbNode* header);  // _Rb_tree_insert_and_rebalance
std::uint64_t sub_140abd840(void* self);                                // COW runtime_error dtor body
void* memcpy(void* d, const void* s, std::size_t n);
int memcmp(const void* a, const void* b, std::size_t n);

// original code
void sub_1400057b0(void* ctrl);                                         // _Sp_counted_base::_M_release
void sub_140085a30(void* out, const char* lhs, const void* rhs);         // operator+(const char*, const std::string&)
bool sub_140076850(const void* str, const char* s);                     // std::string == const char*
RbNode* sub_140666100(RbTree* tree, const char* key, std::uint64_t len);  // map<string,...>::find (by ptr,len)
std::uint64_t sub_1406c3110(std::uint64_t a, void* b, std::uint64_t c);
std::uint64_t sub_1406c3e00(std::uint64_t a, void* b);
}

namespace gt::dialogs {

namespace {

struct ExcGuard {
    void* exc;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(exc);
    }
};

struct StrGuard {
    CxxString* s;
    ~StrGuard() { sub_140acf650(s); }
};

[[noreturn]] void ThrowRuntimeError(const char* msg) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard g{exc, true};
        sub_140ac6080(exc, msg);
        g.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// throw std::runtime_error(prefix + key)
[[noreturn]] void ThrowRuntimeErrorConcat(const char* prefix, const void* key) {
    void* exc = sub_140af2120(0x10);
    {
        ExcGuard g{exc, true};
        CxxString tmp;
        sub_140085a30(&tmp, prefix, key);
        {
            StrGuard sg{&tmp};
            sub_140ac60b0(exc, &tmp);
        }
        g.armed = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// std::string::compare semantics on (ptr, len) pairs.
inline int StrCompare(const char* p1, std::uint64_t n1, const char* p2, std::uint64_t n2) {
    std::uint64_t n = n1;
    if (n2 <= n1) n = n2;
    if (n != 0) {
        int r = memcmp(p1, p2, n);
        if (r != 0) return r;
    }
    std::int64_t d = static_cast<std::int64_t>(n1 - n2);
    if (d > 0x7fffffff) return 0x7fffffff;
    if (d < -0x7fffffffll - 1) return static_cast<int>(-0x7fffffffll - 1);
    return static_cast<int>(d);
}

inline RbStrNode* SN(RbNode* n) { return reinterpret_cast<RbStrNode*>(n); }
inline RbU64Node* UN(RbNode* n) { return reinterpret_cast<RbU64Node*>(n); }

inline void StrDispose(CxxString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->capacity + 1);
}

inline void DestroyQueueEntry(DialogQueueEntry* e) {
    if (e->fn_manager != nullptr) e->fn_manager(e->fn_storage, e->fn_storage, 3);
    StrDispose(&e->str_30);
    StrDispose(&e->str_10);
}

}  // namespace

// 0x1406c3560: map<std::string, std::deque<DialogQueueEntry>>::_M_erase_aux(pos).
RbTree* DialogQueueMap_EraseAux(RbTree* self, RbNode* pos) {
    DialogQueueNode* n = reinterpret_cast<DialogQueueNode*>(sub_140aec890(pos, &self->header));
    DialogQueueEntry* finish_cur = n->finish_cur;
    DialogQueueEntry* finish_first = n->finish_first;
    DialogQueueEntry** finish_node = n->finish_node;
    DialogQueueEntry* start_cur = n->start_cur;
    DialogQueueEntry* start_last = n->start_last;
    DialogQueueEntry** start_node = n->start_node;
    for (DialogQueueEntry** blk = start_node + 1; blk < finish_node; ++blk) {
        DialogQueueEntry* e = *blk;
        DialogQueueEntry* end = e + 4;
        do {
            DestroyQueueEntry(e);
            ++e;
        } while (e != end);
    }
    if (finish_node != start_node) {
        for (DialogQueueEntry* e = start_cur; e != start_last; ++e) DestroyQueueEntry(e);
        for (DialogQueueEntry* e = finish_first; e != finish_cur; ++e) DestroyQueueEntry(e);
    } else {
        for (DialogQueueEntry* e = start_cur; e != finish_cur; ++e) DestroyQueueEntry(e);
    }
    if (n->map != nullptr) {
        DialogQueueEntry** end = n->finish_node + 1;
        for (DialogQueueEntry** blk = n->start_node; blk < end; ++blk) sub_140af1ff0(*blk, 0x1e0);
        sub_140af1ff0(n->map, n->map_size * 8);
    }
    StrDispose(&n->key);
    sub_140af1ff0(n, 0x90);
    self->count -= 1;
    return self;
}

// 0x1406c43e0: map<uint64, ...>::_M_get_insert_unique_pos(key).
RbPosPair* U64Map_GetInsertUniquePos(RbPosPair* out, RbTree* tree, std::uint64_t key) {
    RbNode* x = tree->header.parent;
    RbNode* y;
    std::uint64_t ykey;
    if (x != nullptr) {
        bool comp;
        for (;;) {
            ykey = UN(x)->key;
            comp = key < ykey;
            RbNode* next = comp ? x->left : x->right;
            if (next == nullptr) break;
            x = next;
        }
        y = x;
        if (!comp) goto check;
    } else {
        x = &tree->header;
    }
    if (x == tree->header.left) {
        out->second = x;
        out->first = nullptr;
        return out;
    }
    y = x;
    x = sub_140aec1b0(x);
    ykey = UN(x)->key;
check:
    if (ykey < key) {
        x = nullptr;
    } else {
        y = nullptr;
    }
    out->second = y;
    out->first = x;
    return out;
}

// 0x1406c44a0: map<std::string, ...>::_M_get_insert_unique_pos(key) (key as ptr,len).
RbPosPair* StrMap_GetInsertUniquePos(RbPosPair* out, RbTree* tree, const char* key, std::uint64_t len) {
    RbNode* x = tree->header.parent;
    RbNode* y = &tree->header;
    bool comp = true;
    while (x != nullptr) {
        y = x;
        comp = StrCompare(key, len, SN(x)->key.ptr, SN(x)->key.length) < 0;
        x = comp ? x->left : x->right;
    }
    RbNode* j = y;
    if (comp) {
        if (j == tree->header.left) {
            out->first = nullptr;
            out->second = y;
            return out;
        }
        j = sub_140aec1b0(j);
    }
    if (StrCompare(SN(j)->key.ptr, SN(j)->key.length, key, len) < 0) {
        out->first = nullptr;
        out->second = y;
    } else {
        out->first = j;
        out->second = nullptr;
    }
    return out;
}

// 0x1406c45f0: map<std::string, ...>::_M_get_insert_hint_unique_pos(hint, key).
RbPosPair* StrMap_GetInsertHintUniquePos(RbPosPair* out, RbTree* tree, RbNode* pos, const char* key,
                                         std::uint64_t len) {
    if (pos == &tree->header) {
        if (tree->count != 0) {
            RbNode* r = tree->header.right;
            if (StrCompare(SN(r)->key.ptr, SN(r)->key.length, key, len) < 0) {
                out->first = nullptr;
                out->second = r;
                return out;
            }
        }
        StrMap_GetInsertUniquePos(out, tree, key, len);
        return out;
    }
    if (StrCompare(key, len, SN(pos)->key.ptr, SN(pos)->key.length) < 0) {
        if (tree->header.left == pos) {
            out->first = pos;
            out->second = pos;
            return out;
        }
        RbNode* before = sub_140aec1b0(pos);
        if (StrCompare(SN(before)->key.ptr, SN(before)->key.length, key, len) < 0) {
            if (before->right != nullptr) {
                out->first = pos;
                out->second = pos;
            } else {
                out->first = nullptr;
                out->second = before;
            }
            return out;
        }
        StrMap_GetInsertUniquePos(out, tree, key, len);
        return out;
    }
    if (StrCompare(SN(pos)->key.ptr, SN(pos)->key.length, key, len) < 0) {
        if (tree->header.right == pos) {
            out->first = nullptr;
            out->second = pos;
            return out;
        }
        RbNode* after = sub_140aec260(pos);
        if (StrCompare(key, len, SN(after)->key.ptr, SN(after)->key.length) < 0) {
            if (pos->right != nullptr) {
                out->first = after;
                out->second = after;
            } else {
                out->first = nullptr;
                out->second = pos;
            }
            return out;
        }
        StrMap_GetInsertUniquePos(out, tree, key, len);
        return out;
    }
    out->first = pos;
    out->second = nullptr;
    return out;
}

// 0x1406c48c0: require the dialog request to be an object.
DialogValue* DialogValue_RequireObject(DialogValue* v) {
    if (v->type != 6) ThrowRuntimeError("dialog request must be an object");
    return v;
}

// 0x1406c4920: copy of a dialog string value.
CxxString* DialogValue_GetString(CxxString* out, const DialogValue* v) {
    if (v->type != 4) ThrowRuntimeError("dialog string has the wrong type");
    std::uint64_t len = v->s.length;
    char* dst = out->buf;
    out->ptr = dst;
    const char* src = v->s.ptr;
    std::uint64_t n = len;
    if (len <= 0xf) {
        if (len == 0) {
            *dst = *src;
            out->length = n;
            return out;
        }
        memcpy(dst, src, len + 1);
        out->length = n;
        return out;
    }
    dst = static_cast<char*>(sub_140ad2550(out, &n, 0));
    out->ptr = dst;
    out->capacity = n;
    if (n == 0) {
        *dst = *src;
        out->length = n;
        return out;
    }
    if (n + 1 != 0) {
        memcpy(dst, src, n + 1);
        out->length = n;
        return out;
    }
    out->length = 0xffffffffffffffffull;
    return out;
}

// 0x1406c4a20: nonnegative dialog integer.
std::int64_t DialogValue_GetNonNegative(const DialogValue* v) {
    if (v->type != 2 || v->i < 0) ThrowRuntimeError("dialog integer must be nonnegative");
    return v->i;
}

// 0x1406c4a90: dialog color (nonnegative integer fitting uint32 RGBA).
std::uint64_t DialogValue_GetColor(const DialogValue* v) {
    if (v->type != 2 || v->i < 0) ThrowRuntimeError("dialog integer must be nonnegative");
    std::uint64_t r = static_cast<std::uint64_t>(v->i);
    if ((r >> 32) != 0) ThrowRuntimeError("dialog color must fit uint32 RGBA");
    return r;
}

// 0x1406c4b20: dialog boolean.
std::uint32_t DialogValue_GetBool(const DialogValue* v) {
    if (v->type != 1) ThrowRuntimeError("dialog boolean has the wrong type");
    return v->b;
}

// 0x1406c4b80: dialog number (double, or int64 converted).
double DialogValue_GetNumber(const DialogValue* v) {
    std::uint8_t t = v->type;
    if (t == 3) return v->d;
    if (t != 2) ThrowRuntimeError("dialog number has the wrong type");
    return static_cast<double>(v->i);
}

// 0x1406c5160: every key of the object must be in the allowed field list.
void DialogObject_CheckFields(RbTree* obj, const FieldNameList* allowed) {
    RbNode* node = obj->header.left;
    const FieldName* first = allowed->data;
    RbNode* header = &obj->header;
    if (header == node) return;
    const FieldName* last = first + allowed->count;
    do {
        const FieldName* e = first;
        for (;;) {
            if (last == e) ThrowRuntimeErrorConcat("unknown dialog field: ", &SN(node)->key);
            std::uint64_t klen = SN(node)->key.length;
            if (klen == e->len) {
                if (klen == 0 || memcmp(e->ptr, SN(node)->key.ptr, klen) == 0) break;
            }
            ++e;
        }
        node = sub_140aec260(node);
    } while (header != node);
}

// 0x1406c5260: object.at(name) - throws "missing dialog field: " + name.
DialogValue* DialogObject_At(RbTree* obj, const CxxString* name) {
    RbNode* n = sub_140666100(obj, name->ptr, name->length);
    if (n == &obj->header) ThrowRuntimeErrorConcat("missing dialog field: ", name);
    return reinterpret_cast<DialogValue*>(reinterpret_cast<char*>(n) + 0x40);
}

// 0x1406c7680: std::function invoker -> sub_1406c3e00(captured[0], &captured[2]).
std::uint64_t Lambda_Invoke_3e00(void** functor) {
    std::uint64_t* c = static_cast<std::uint64_t*>(*functor);
    return sub_1406c3e00(c[0], c + 2);
}

// 0x1406c7690: std::function invoker -> sub_1406c3110(captured[0], &captured[2], *arg).
std::uint64_t Lambda_Invoke_3110(void** functor, std::uint64_t* arg) {
    std::uint64_t* c = static_cast<std::uint64_t*>(*functor);
    return sub_1406c3110(c[0], c + 2, *arg);
}

// 0x1406c76b0: destructor of the exception class with vtable 0x140c9c4e0.
std::uint64_t DialogError_Dtor(void** self) {
    *self = GB_GP(char, 0x140c9c4e0);
    return sub_140abd840(self);
}

// 0x1406c76c0: deleting destructor of the same class.
void DialogError_DeletingDtor(void** self) {
    *self = GB_GP(char, 0x140c9c4e0);
    sub_140abd840(self);
    sub_140af1ff0(self, 0x10);
}


// 0x1406c8810: std::function manager of the ClientLuaDialogExtension lambda
// (gt::DialogCommand const&, gt::DialogCall&).
bool LuaDialogExtLambda_Manager(void** dst, void* const* src, int op) {
    if (op == 0) {
        *dst = GB_GP(char, 0x140c9c4f8);  // typeinfo of the lambda
        return false;
    }
    if (op == 1) {
        *dst = *src;
        return false;
    }
    if (op == 2) {
        const LuaDialogExtLambda* from = static_cast<const LuaDialogExtLambda*>(*src);
        LuaDialogExtLambda* to = static_cast<LuaDialogExtLambda*>(sub_140af2030(0x38));
        to->sp_ptr = from->sp_ptr;
        to->sp_ctrl = from->sp_ctrl;
        if (from->sp_ctrl != nullptr) {
            int old = __atomic_fetch_add(reinterpret_cast<int*>(static_cast<char*>(from->sp_ctrl) + 8), 1,
                                         __ATOMIC_ACQ_REL);
            if (old == 0x7fffffff) __builtin_trap();
        }
        to->value_10 = from->value_10;
        to->value_18[0] = from->value_18[0];
        to->value_18[1] = from->value_18[1];
        to->value_28 = from->value_28;
        to->value_30 = from->value_30;
        *dst = to;
        return false;
    }
    if (op == 3) {
        LuaDialogExtLambda* p = static_cast<LuaDialogExtLambda*>(*dst);
        if (p != nullptr) {
            if (p->sp_ctrl != nullptr) sub_1400057b0(p->sp_ctrl);
            sub_140af1ff0(p, 0x38);
        }
    }
    return false;
}

// 0x1406c8e00: map<std::string, ...>::_M_insert_node(x, p, z).
RbNode* StrMap_InsertNode(RbTree* tree, RbNode* x, RbNode* p, RbNode* z) {
    RbNode* header = &tree->header;
    bool insert_left;
    if (x != nullptr || p == header) {
        insert_left = true;
    } else {
        insert_left = StrCompare(SN(z)->key.ptr, SN(z)->key.length, SN(p)->key.ptr, SN(p)->key.length) < 0;
    }
    sub_140aecde0(insert_left, z, p, header);
    tree->count += 1;
    return z;
}

// 0x1406c8ec0: DialogRecord move assignment.
std::uint64_t DialogRecord_MoveAssign(DialogRecord* dst, DialogRecord* src) {
    std::uint64_t len = src->name.length;
    char* sptr = src->name.ptr;
    char* dptr = dst->name.ptr;
    char* sbuf = src->name.buf;
    char* cur;
    if (dptr == dst->name.buf) {
        if (sptr == sbuf) goto copy;
        dst->name.ptr = sptr;
        dst->name.length = len;
        dst->name.capacity = src->name.capacity;
        src->name.ptr = sbuf;
        cur = sbuf;
    } else {
        if (sptr == sbuf) goto copy;
        dst->name.ptr = sptr;
        std::uint64_t oldcap = dst->name.capacity;
        dst->name.length = len;
        dst->name.capacity = src->name.capacity;
        if (dptr == nullptr) {
            src->name.ptr = sbuf;
            cur = sbuf;
        } else {
            src->name.ptr = dptr;
            src->name.capacity = oldcap;
            cur = dptr;
        }
    }
    goto tail;
copy:
    if (src == dst) {
        cur = sptr;
    } else {
        if (len != 0) {
            if (len == 1) {
                *dptr = src->name.buf[0];
            } else {
                memcpy(dptr, sbuf, len);
            }
            len = src->name.length;
            dptr = dst->name.ptr;
        }
        dptr[len] = 0;
        cur = src->name.ptr;
        dst->name.length = len;
    }
tail:
    *cur = 0;
    {
        char* old_begin = dst->strings.begin;
        char* old_end = dst->strings.end;
        src->name.length = 0;
        dst->strings.begin = src->strings.begin;
        dst->strings.end = src->strings.end;
        char* old_cap = dst->strings.cap;
        dst->strings.cap = src->strings.cap;
        src->strings.cap = nullptr;
        src->strings.begin = nullptr;
        src->strings.end = nullptr;
        for (char* p = old_begin; p != old_end; p += 0x20) {
            StrDispose(reinterpret_cast<CxxString*>(p));
        }
        if (old_begin != nullptr) sub_140af1ff0(old_begin, static_cast<std::uint64_t>(old_cap - old_begin));
    }
    {
        char* old_begin = dst->vec_38.begin;
        char* old_cap = dst->vec_38.cap;
        dst->vec_38.begin = src->vec_38.begin;
        dst->vec_38.end = src->vec_38.end;
        dst->vec_38.cap = src->vec_38.cap;
        src->vec_38.cap = nullptr;
        src->vec_38.begin = nullptr;
        src->vec_38.end = nullptr;
        if (old_begin != nullptr) sub_140af1ff0(old_begin, static_cast<std::uint64_t>(old_cap - old_begin));
    }
    std::uint64_t v = src->value_50;
    dst->value_50 = v;
    return v;
}

namespace {
// !(a < b || unordered)  ==  comisd a,b ; jnc
inline bool Ge(double a, double b) { return a >= b; }
inline bool InRange(double v, double lo, double hi) {
    return Ge(1.7976931348623157e308, __builtin_fabs(v)) && Ge(v, lo) && Ge(hi, v);
}
}  // namespace

// 0x1406c9050: validate a tile-update / beam / platform spec (kind 0, 1, 2, ...).
void TileSpec_Validate(int kind, const char* s) {
    if (kind == 1) {
        if (GB_FIELD(std::uint8_t, s, 0xa) != 0)
            ThrowRuntimeError("tile update fencing and beam source handles have distinct resource kinds");
    } else {
        if (GB_FIELD(std::uint8_t, s, 0xb) != 0) ThrowRuntimeError("interactive source picking requires a platform");
        if (GB_FIELD(std::uint8_t, s, 0xc) == 0) ThrowRuntimeError("isolated source framing requires a platform");
        if (kind != 0) {
            if (GB_FIELD(std::uint8_t, s, 0xa) != 0)
                ThrowRuntimeError("tile update fencing and beam source handles have distinct resource kinds");
            if (kind == 2) goto position;
        }
    }
    if (GB_FIELD(std::uint64_t, s, 0x10) != 0)
        ThrowRuntimeError("tile update fencing and beam source handles have distinct resource kinds");
position:
    if (!InRange(GB_FIELD(double, s, 0x50), 0.0, 8192.0) || !InRange(GB_FIELD(double, s, 0x58), 0.0, 8192.0))
        ThrowRuntimeError("tile world position must be finite within 0..8192 pixels");
    if (kind == 2) {
        if (InRange(GB_FIELD(double, s, 0x70), 0.0, 8192.0) && InRange(GB_FIELD(double, s, 0x78), 0.0, 8192.0) &&
            InRange(GB_FIELD(double, s, 0x60), 0.125, 64.0))
            return;
        ThrowRuntimeError("beam endpoints/width are out of bounds");
    }
    {
        std::int32_t src_id = GB_FIELD(std::int32_t, s, 0x0);
        if (src_id < 0 || GB_FIELD(std::uint32_t, s, 0x4) > 0xff || src_id > 0xff ||
            static_cast<std::uint32_t>(GB_FIELD(std::uint32_t, s, 0x18) - 1u) > 0xfffe ||
            GB_FIELD(std::uint32_t, s, 0x1c) > 0xffff || GB_FIELD(std::uint32_t, s, 0x20) > 0xff ||
            GB_FIELD(std::uint32_t, s, 0x24) > 0xff)
            ThrowRuntimeError("tile source/item/frame is out of bounds");
    }
    if (kind != 0) {
        if (GB_FIELD(std::uint8_t, s, 0x8) == 0 && InRange(GB_FIELD(double, s, 0x60), 1.0, 128.0) &&
            InRange(GB_FIELD(double, s, 0x68), 1.0, 128.0) && GB_FIELD(std::uint32_t, s, 0x80) <= 0x3e8) {
            if (GB_FIELD(std::uint64_t, s, 0x90) == 5) {
                const char* p = GB_FIELD(const char*, s, 0x88);
                if (GB_FIELD(std::uint32_t, p, 0) == 0x696c6f73u && GB_FIELD(std::uint8_t, p, 4) == 0x64) return;
            }
            if (sub_140076850(s + 0x88, "one_way")) return;
        }
        ThrowRuntimeError("platform requires foreground, bounded dimensions/time and solid/one_way collision");
    }
    if (InRange(GB_FIELD(double, s, 0x30), -8192.0, 8192.0) && InRange(GB_FIELD(double, s, 0x38), -8192.0, 8192.0) &&
        InRange(GB_FIELD(double, s, 0x40), 0.125, 4.0) && InRange(GB_FIELD(double, s, 0x48), -360.0, 360.0))
        return;
    ThrowRuntimeError("tile appearance is out of bounds");
}

}  // namespace gt::dialogs

GB_HOOK(0x1406c3560, gt::dialogs::DialogQueueMap_EraseAux)
GB_HOOK(0x1406c43e0, gt::dialogs::U64Map_GetInsertUniquePos)
GB_HOOK(0x1406c44a0, gt::dialogs::StrMap_GetInsertUniquePos)
GB_HOOK(0x1406c45f0, gt::dialogs::StrMap_GetInsertHintUniquePos)
GB_HOOK(0x1406c48c0, gt::dialogs::DialogValue_RequireObject)
GB_HOOK(0x1406c4920, gt::dialogs::DialogValue_GetString)
GB_HOOK(0x1406c4a20, gt::dialogs::DialogValue_GetNonNegative)
GB_HOOK(0x1406c4a90, gt::dialogs::DialogValue_GetColor)
GB_HOOK(0x1406c4b20, gt::dialogs::DialogValue_GetBool)
GB_HOOK(0x1406c4b80, gt::dialogs::DialogValue_GetNumber)
GB_HOOK(0x1406c5160, gt::dialogs::DialogObject_CheckFields)
GB_HOOK(0x1406c5260, gt::dialogs::DialogObject_At)
GB_HOOK(0x1406c7680, gt::dialogs::Lambda_Invoke_3e00)
GB_HOOK(0x1406c7690, gt::dialogs::Lambda_Invoke_3110)
GB_HOOK(0x1406c76b0, gt::dialogs::DialogError_Dtor)
GB_HOOK(0x1406c76c0, gt::dialogs::DialogError_DeletingDtor)
GB_HOOK(0x1406c8810, gt::dialogs::LuaDialogExtLambda_Manager)
GB_HOOK(0x1406c8e00, gt::dialogs::StrMap_InsertNode)
GB_HOOK(0x1406c8ec0, gt::dialogs::DialogRecord_MoveAssign)
GB_HOOK(0x1406c9050, gt::dialogs::TileSpec_Validate)
