// Batch gt-0437 (index 436), avatar / costume part: JSON request helpers of
// the avatar presentation / costume bridge (strings "avatar integer outside
// its exact range", "avatar offset must be numeric", "missing avatar field: ",
// "costume array must be dense and within its size limit",
// "missing costume field: ", "costume field must be a number",
// "costume number outside supported range",
// "unknown avatar presentation field: "), four slot-clearing lambda bodies,
// the destructor of a function-local static empty vector<JsonValue>, a
// vector destructor and a basic_string<char16_t> construct helper.
//
// Translated from out/cache/text.dis (objdump of the original .text) with the
// ida-full Hex-Rays output as a hint.  The exception type is the one whose
// typeinfo pointer is stored at 0x140d06aa0 (std::invalid_argument per
// Hex-Rays), destructor 0x140ac61e0; it is thrown through the original
// __cxa_* runtime.  Landing pads (string dispose, __cxa_free_exception) are
// reproduced with guards.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_436_types.hpp"

using gt::b436::FieldName;
using gt::b436::FieldNameSpan;
using gt::b436::Inner40;
using gt::b436::Inner90;
using gt::b436::JsonMapNode;
using gt::b436::JsonValue;
using gt::b436::JsonVector;
using gt::b436::Node148;
using gt::b436::Outer98;
using gt::b436::Outer98Vector;
using gt::b436::RbNode;
using gt::b436::SlotCapture;
using gt::b436::String;
using gt::b436::U16String;

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2120(std::uint64_t size);                                // __cxa_allocate_exception
void sub_140af2410(void* e);                                            // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);         // __cxa_throw
int sub_140af2500(void* guard);                                         // __cxa_guard_acquire
void sub_140af2630(void* guard);                                        // __cxa_guard_release
int sub_140001460(void (*fn)());                                        // atexit
void sub_140ac61e0(void* e);                                            // exception dtor
void sub_140ac6080(void* e, const char* msg);                           // exception ctor(const char*)
void sub_140ac60b0(void* e, const String* msg);                         // exception ctor(const std::string&)
void sub_140085a30(String* out, const char* lhs, const String* rhs);    // operator+(const char*, const string&)
void sub_140075c40(String* out, const char* s, const void* alloc);      // string(const char*, const allocator&)
String* sub_140ad0ee0(String* s, const char* tail);                     // string::append(const char*)
void sub_140ad27c0(String* out, String* src);                           // string(string&&)
void sub_140acf650(String* s);                                          // basic_string::_M_dispose
char* sub_140ad2550(String* s, std::uint64_t* cap, std::uint64_t old);  // basic_string::_M_create
char16_t* sub_140ad68f0(U16String* s, std::uint64_t* cap, std::uint64_t old);  // u16string::_M_create
void sub_140af1ff0(void* p, std::uint64_t n);                           // operator delete(void*, size_t)
RbNode* sub_140aec260(RbNode* x);                                       // _Rb_tree_increment
int memcmp(const void* a, const void* b, std::size_t n);                // import thunk 0x1409e1468
void* memcpy(void* d, const void* s, std::size_t n);                    // import thunk 0x1409e1470
std::size_t strlen(const char* s);                                      // import thunk 0x1409e1260

// game code
JsonMapNode* sub_140666100(JsonValue* obj, const char* key, std::uint64_t len);  // map<string,...>::find
void sub_140633530(JsonValue* v);                                       // array alternative destructor
void sub_1406336a0(std::uint64_t root);                                 // object alternative _M_erase
void sub_1406975a0(char* obj);
void sub_1407270c0();                                                   // static empty vector destructor
double sub_140727d40(const JsonValue* v, double lo, double hi);
}

namespace gt::avatar {
namespace {

struct ExcGuard {
    void* e;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(e);
    }
};

struct StrGuard {  // disposes the string once it has been constructed
    String s;
    bool live;
    ~StrGuard() {
        if (live) sub_140acf650(&s);
    }
};

inline void* ExcType() { return GB_G(void*, 0x140d06aa0); }
inline void* ExcDtor() { return reinterpret_cast<void*>(&sub_140ac61e0); }

// throw <type at 0x140d06aa0>(msg)
[[noreturn]] void ThrowMsg(const char* msg) {
    ExcGuard g{sub_140af2120(16), true};
    sub_140ac6080(g.e, msg);
    g.armed = false;
    sub_140af2760(g.e, ExcType(), ExcDtor());
}

// throw <type>(std::string(lit) + name)  (0x140726ee0 / 0x140727b60)
[[noreturn]] void ThrowMissing(const char* lit, const char* name) {
    ExcGuard g{sub_140af2120(16), true};
    {
        char alloc;
        StrGuard t1;
        t1.live = false;
        sub_140075c40(&t1.s, lit, &alloc);
        t1.live = true;
        String* r = sub_140ad0ee0(&t1.s, name);
        StrGuard t2;
        t2.live = false;
        sub_140ad27c0(&t2.s, r);
        t2.live = true;
        sub_140ac60b0(g.e, &t2.s);
    }
    g.armed = false;
    sub_140af2760(g.e, ExcType(), ExcDtor());
}

// throw <type>(lit + key)
[[noreturn]] void ThrowConcat(const char* lhs, const String* rhs) {
    ExcGuard g{sub_140af2120(16), true};
    {
        StrGuard msg;
        msg.live = false;
        sub_140085a30(&msg.s, lhs, rhs);
        msg.live = true;
        sub_140ac60b0(g.e, &msg.s);
    }
    g.armed = false;
    sub_140af2760(g.e, ExcType(), ExcDtor());
}

inline RbNode* Header(JsonValue* obj) { return &obj->map.header; }

// Inlined std::string(const char*) temporary + map find + temporary dispose.
JsonMapNode* FindByCStr(JsonValue* obj, const char* name) {
    String s;
    s.data = s.buf;
    std::uint64_t n = strlen(name);
    std::uint64_t cap = n;
    char* dst;
    if (n > 0xf) {
        dst = sub_140ad2550(&s, &cap, 0);
        s.data = dst;
        s.capacity = cap;
    } else if (n == 1) {
        s.buf[1] = 0;
        s.buf[0] = name[0];
        s.length = 1;
        return sub_140666100(obj, s.buf, 1);
    } else if (n == 0) {
        s.buf[0] = 0;
        s.length = 0;
        return sub_140666100(obj, s.buf, 0);
    } else {
        dst = s.buf;
    }
    memcpy(dst, name, n);
    std::uint64_t len = cap;
    s.data[len] = 0;
    s.length = len;
    char* p = s.data;
    JsonMapNode* node = sub_140666100(obj, p, len);
    if (p != s.buf) sub_140af1ff0(p, s.capacity + 1);
    return node;
}

inline void DisposeInline(String* s) {
    if (s->data != s->buf) sub_140af1ff0(s->data, s->capacity + 1);
}

}  // namespace

// 0x140726c50: integer (index 2) within [lo, hi] (signed compares).
std::int64_t AvatarRequireIntInRange(const JsonValue* v, std::int64_t lo, std::int64_t hi) {
    if (v->index == 2) {
        std::int64_t i = v->i;
        if (!(i > hi) && !(i < lo)) return i;
    }
    ThrowMsg(GB_GP(const char, 0x140ca01c8));  // "avatar integer outside its exact range"
}

// 0x140726cc0: double (index 3) or int64 (index 2) converted to double.
double AvatarRequireNumber(const JsonValue* v) {
    std::uint8_t k = v->index;
    if (k == 3) return v->d;
    if (k != 2) ThrowMsg(GB_GP(const char, 0x140ca01ef));  // "avatar offset must be numeric"
    return static_cast<double>(v->i);
}

// 0x140726d40: lambda body - when the slot holds a node whose key equals the
// captured key and whose id equals *id, clear the slot and free the node.
void sub_140726d40(SlotCapture* const* functor, const std::uint64_t* id) {
    SlotCapture* c = *functor;
    Node148** slot = static_cast<Node148**>(*c->slot_ref);
    Node148* node = *slot;
    if (node == nullptr) return;
    std::uint64_t len = node->s20.length;
    if (len != c->key_len) return;
    if (len != 0 && memcmp(node->s20.data, c->key, len) != 0) return;
    if (*id != node->id) return;
    *slot = nullptr;
    sub_140acf650(&node->sb8);
    sub_140acf650(&node->s40);
    sub_140acf650(&node->s20);
    sub_140af1ff0(node, 0x148);
}

// 0x140726e00: as 0x140726d40 without the id check (inlined disposes).
void sub_140726e00(SlotCapture* const* functor) {
    SlotCapture* c = *functor;
    Node148** slot = static_cast<Node148**>(*c->slot_ref);
    Node148* node = *slot;
    if (node == nullptr) return;
    std::uint64_t len = node->s20.length;
    if (len != c->key_len) return;
    if (len != 0 && memcmp(node->s20.data, c->key, len) != 0) return;
    *slot = nullptr;
    DisposeInline(&node->sb8);
    DisposeInline(&node->s40);
    DisposeInline(&node->s20);
    sub_140af1ff0(node, 0x148);
}

// 0x140726ee0: required avatar field lookup by C string; returns the value.
JsonValue* AvatarRequireField(JsonValue* obj, const char* name) {
    JsonMapNode* n = FindByCStr(obj, name);
    if (reinterpret_cast<RbNode*>(n) == Header(obj))
        ThrowMissing(GB_GP(const char, 0x140ca020d), name);  // "missing avatar field: "
    return &n->value;
}

// 0x1407270c0: atexit destructor of the static empty vector<JsonValue> at
// 0x140df0ea0 (guard 0x140df0e90).
void StaticEmptyValues_Destroy() {
    JsonVector& vec = GB_G(JsonVector, 0x140df0ea0);
    JsonValue* end = vec.end;
    JsonValue* v = vec.begin;
    if (end != v) {
        for (; v != end; ++v) {
            std::uint8_t raw = v->index;
            std::uint64_t k = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int8_t>(raw)));
            if (raw == 0xff) continue;
            if (k <= 3) continue;
            if (k == 5) {
                sub_140633530(v);
            } else if (k == 6) {
                sub_1406336a0(v->words[2]);
            } else if (v->str.data != v->str.buf) {
                sub_140af1ff0(v->str.data, v->str.capacity + 1);
            }
        }
        v = vec.begin;
    }
    if (v != nullptr)
        sub_140af1ff0(v, static_cast<std::uint64_t>(reinterpret_cast<char*>(vec.cap) - reinterpret_cast<char*>(v)));
}

namespace {
// Shared tail of 0x140727190 / 0x140727240.
inline void ResetSlotObject(char* obj) {
    sub_1406975a0(obj);
    char* s = GB_FIELD(char*, obj, 0x110);
    GB_FIELD(std::uint64_t, obj, 0xf0) = 0;
    GB_FIELD(std::uint64_t, obj, 0xf8) = 0;
    s[0] = 0;
    GB_FIELD(std::uint64_t, obj, 0x118) = 0;
    GB_FIELD(std::uint8_t, obj, 0xdb) = 0;
}

inline bool KeyMatches(char* obj, const SlotCapture* c) {
    std::uint64_t len = GB_FIELD(std::uint64_t, obj, 0x118);
    if (len != c->key_len) return false;
    if (len != 0 && memcmp(GB_FIELD(const char*, obj, 0x110), c->key, len) != 0) return false;
    return true;
}
}  // namespace

// 0x140727190: when the object's name (+0x110/+0x118) equals the captured key
// and its id (+0xf8) equals *id, reset it.
void sub_140727190(SlotCapture* const* functor, const std::uint64_t* id) {
    SlotCapture* c = *functor;
    char* obj = static_cast<char*>(*c->slot_ref);
    if (!KeyMatches(obj, c)) return;
    if (*id != GB_FIELD(std::uint64_t, obj, 0xf8)) return;
    ResetSlotObject(obj);
}

// 0x140727240: as 0x140727190 without the id check.
void sub_140727240(SlotCapture* const* functor) {
    SlotCapture* c = *functor;
    char* obj = static_cast<char*>(*c->slot_ref);
    if (!KeyMatches(obj, c)) return;
    ResetSlotObject(obj);
}

// 0x1407272d0: destructor of a vector of 0x98-byte records (each holding two
// strings and vectors of 0x40- and 0x90-byte records with strings).
void sub_1407272d0(Outer98Vector* vec) {
    Outer98* last = vec->end;
    Outer98* e = vec->begin;
    if (last != e) {
        for (; e != last; ++e) {
            Inner90* i90 = e->v60_begin;
            Inner90* i90_end = e->v60_end;
            if (i90_end != i90) {
                for (; i90 != i90_end; ++i90) {
                    DisposeInline(&i90->s48);
                    DisposeInline(&i90->s28);
                    DisposeInline(&i90->s08);
                }
                i90 = e->v60_begin;
            }
            if (i90 != nullptr)
                sub_140af1ff0(i90, static_cast<std::uint64_t>(reinterpret_cast<char*>(e->v60_cap) -
                                                              reinterpret_cast<char*>(i90)));
            Inner40* i40 = e->v48_begin;
            Inner40* i40_end = e->v48_end;
            if (i40_end != i40) {
                for (; i40 != i40_end; ++i40) {
                    DisposeInline(&i40->s20);
                    DisposeInline(&i40->s00);
                }
                i40 = e->v48_begin;
            }
            if (i40 != nullptr)
                sub_140af1ff0(i40, static_cast<std::uint64_t>(reinterpret_cast<char*>(e->v48_cap) -
                                                              reinterpret_cast<char*>(i40)));
            DisposeInline(&e->s20);
            DisposeInline(&e->s00);
        }
        e = vec->begin;
    }
    if (e != nullptr)
        sub_140af1ff0(e, static_cast<std::uint64_t>(reinterpret_cast<char*>(vec->cap) - reinterpret_cast<char*>(e)));
}

// 0x140727450: basic_string<char16_t>::_M_construct(src, n) (local capacity 7);
// copies n + 1 code units (terminator included).
void sub_140727450(U16String* s, const char16_t* src, std::uint64_t n) {
    char16_t* dst;
    if (n <= 7) {
        dst = s->data;
    } else {
        dst = sub_140ad68f0(s, &n, 0);
        s->data = dst;
        s->capacity = n;
        if (n == 0) {
            *dst = *src;
            s->length = 0;
            return;
        }
        if (n + 1 == 0) {
            s->length = ~std::uint64_t{0};
            return;
        }
    }
    if (n == 0) {
        *dst = *src;
        s->length = 0;
        return;
    }
    memcpy(dst, src, (n + 1) * 2);
    s->length = n;
}

// 0x140727a80: costume array (index 5) with at most `limit` elements, or an
// empty object (index 6, size 0) which yields the static empty vector.
JsonVector* CostumeRequireArray(JsonValue* v, std::uint64_t limit) {
    std::uint8_t k = v->index;
    if (k == 5) {
        std::int64_t bytes = reinterpret_cast<char*>(v->vec.end) - reinterpret_cast<char*>(v->vec.begin);
        std::uint64_t count = static_cast<std::uint64_t>(bytes >> 3) * 0x6db6db6db6db6db7ull;
        if (!(limit < count)) return &v->vec;
    } else if (k == 6 && v->map.count == 0) {
        if (GB_G(std::uint8_t, 0x140df0e90) == 0 && sub_140af2500(GB_GP(void, 0x140df0e90)) != 0) {
            sub_140001460(&sub_1407270c0);
            sub_140af2630(GB_GP(void, 0x140df0e90));
        }
        return GB_GP(JsonVector, 0x140df0ea0);
    }
    ThrowMsg(GB_GP(const char, 0x140ca0240));  // "costume array must be dense and within its size limit"
}

// 0x140727b60: required costume field lookup by C string; returns the value.
JsonValue* CostumeRequireField(JsonValue* obj, const char* name) {
    JsonMapNode* n = FindByCStr(obj, name);
    if (reinterpret_cast<RbNode*>(n) == Header(obj))
        ThrowMissing(GB_GP(const char, 0x140ca0276), name);  // "missing costume field: "
    return &n->value;
}

// 0x140727d40: costume number (double must be finite) within [lo, hi].
double CostumeNumberInRange(const JsonValue* v, double lo, double hi) {
    std::uint8_t k = v->index;
    double x;
    if (k == 3) {
        x = v->d;
        // ucomisd |x|, DBL_MAX; jb -> NaN or infinite throws
        if (!(1.7976931348623157e308 >= __builtin_fabs(x)))
            ThrowMsg(GB_GP(const char, 0x140ca02b0));  // "costume number outside supported range"
    } else {
        if (k != 2) ThrowMsg(GB_GP(const char, 0x140ca0290));  // "costume field must be a number"
        x = static_cast<double>(v->i);
    }
    if (lo > x || x > hi) ThrowMsg(GB_GP(const char, 0x140ca02b0));
    return x;
}

// 0x140727e00: optional costume number in [-128, 128] as float (0 when absent).
float CostumeOptionalOffset(JsonValue* obj, const char* name) {
    JsonMapNode* n = FindByCStr(obj, name);
    if (reinterpret_cast<RbNode*>(n) == Header(obj)) return 0.0f;
    return static_cast<float>(sub_140727d40(&n->value, -128.0, 128.0));
}

// 0x1407284e0: reject any key not in `allowed` ("unknown avatar presentation field: ").
void AvatarCheckAllowedFields(JsonValue* obj, const FieldNameSpan* allowed) {
    RbNode* it = obj->map.header.left;
    const FieldName* first = allowed->data;
    const FieldName* last = first + allowed->count;
    RbNode* hdr = Header(obj);
    while (hdr != it) {
        JsonMapNode* n = reinterpret_cast<JsonMapNode*>(it);
        bool found = false;
        if (last != first) {
            std::uint64_t len = n->key.length;
            const char* key = n->key.data;
            for (const FieldName* f = first; f != last; ++f) {
                if (f->len == len && (len == 0 || memcmp(f->ptr, key, len) == 0)) {
                    found = true;
                    break;
                }
            }
        }
        if (!found) ThrowConcat(GB_GP(const char, 0x140ca0340), &n->key);
        it = sub_140aec260(it);
    }
}

}  // namespace gt::avatar

GB_HOOK(0x140726c50, gt::avatar::AvatarRequireIntInRange)
GB_HOOK(0x140726cc0, gt::avatar::AvatarRequireNumber)
GB_HOOK(0x140726d40, gt::avatar::sub_140726d40)
GB_HOOK(0x140726e00, gt::avatar::sub_140726e00)
GB_HOOK(0x140726ee0, gt::avatar::AvatarRequireField)
GB_HOOK(0x1407270c0, gt::avatar::StaticEmptyValues_Destroy)
GB_HOOK(0x140727190, gt::avatar::sub_140727190)
GB_HOOK(0x140727240, gt::avatar::sub_140727240)
GB_HOOK(0x1407272d0, gt::avatar::sub_1407272d0)
GB_HOOK(0x140727450, gt::avatar::sub_140727450)
GB_HOOK(0x140727a80, gt::avatar::CostumeRequireArray)
GB_HOOK(0x140727b60, gt::avatar::CostumeRequireField)
GB_HOOK(0x140727d40, gt::avatar::CostumeNumberInRange)
GB_HOOK(0x140727e00, gt::avatar::CostumeOptionalOffset)
GB_HOOK(0x1407284e0, gt::avatar::AvatarCheckAllowedFields)
