// Batch gt-0437 (index 436), inventory / store part: JSON request validation
// helpers of the store bridge (strings "store request must be an object",
// "unknown store field: ", "missing store field: ",
// "store rectangle field must be numeric").
//
// Translated from out/cache/text.dis with the ida-full Hex-Rays output as a
// hint.  The exception type is the one whose typeinfo pointer is stored at
// 0x140d06aa0 (std::invalid_argument per Hex-Rays), destructor 0x140ac61e0;
// it is thrown through the original __cxa_* runtime.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_436_types.hpp"

using gt::b436::FieldName;
using gt::b436::FieldNameSpan;
using gt::b436::JsonMapNode;
using gt::b436::JsonValue;
using gt::b436::RbNode;
using gt::b436::StoreRect;
using gt::b436::String;

extern "C" {
void* sub_140af2120(std::uint64_t size);                                // __cxa_allocate_exception
void sub_140af2410(void* e);                                            // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);         // __cxa_throw
void sub_140ac61e0(void* e);                                            // exception dtor
void sub_140ac6080(void* e, const char* msg);                           // exception ctor(const char*)
void sub_140ac60b0(void* e, const String* msg);                         // exception ctor(const std::string&)
void sub_140085a30(String* out, const char* lhs, const String* rhs);    // operator+(const char*, const string&)
void sub_140acf650(String* s);                                          // basic_string::_M_dispose
void sub_140af1ff0(void* p, std::uint64_t n);                           // operator delete(void*, size_t)
RbNode* sub_140aec260(RbNode* x);                                       // _Rb_tree_increment
JsonMapNode* sub_140666100(JsonValue* obj, const char* key, std::uint64_t len);  // map<string,...>::find
JsonValue* sub_140728060(JsonValue* obj, const String* key);
StoreRect* sub_140728100(StoreRect* out, JsonValue* obj);
void sub_140727f60(JsonValue* obj, const FieldNameSpan* allowed);
int memcmp(const void* a, const void* b, std::size_t n);
}

namespace gt::inventory {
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

// throw <type at 0x140d06aa0>(msg)
[[noreturn]] void ThrowMsg(const char* msg) {
    ExcGuard g{sub_140af2120(16), true};
    sub_140ac6080(g.e, msg);
    g.armed = false;
    sub_140af2760(g.e, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

// throw <type at 0x140d06aa0>(lhs + rhs)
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
    sub_140af2760(g.e, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
}

inline RbNode* Header(JsonValue* obj) { return &obj->map.header; }

// Shared body of 0x140727f60 / 0x1407284e0: every key of the object must be
// one of the allowed names (length compare, then memcmp when non-empty).
inline void CheckAllowedKeys(JsonValue* obj, const FieldNameSpan* allowed, const char* prefix) {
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
        if (!found) ThrowConcat(prefix, &n->key);
        it = sub_140aec260(it);
    }
}

// Inline std::string with a short literal in the local buffer.
struct LocalKey {
    String s;
    explicit LocalKey(const char* lit, std::uint64_t n) {
        s.data = s.buf;
        std::memcpy(s.buf, lit, n + 1);
        s.length = n;
    }
    ~LocalKey() {
        if (s.data != s.buf) sub_140af1ff0(s.data, s.capacity + 1);
    }
};

inline double RectNumber(const JsonValue* v) {
    if (v->index == 3) return v->d;
    if (v->index != 2) ThrowMsg(GB_GP(const char, 0x140ca0308));  // "store rectangle field must be numeric"
    return static_cast<double>(v->i);
}

}  // namespace

// 0x140726b80: request must be an object (index 6); returns the value.
JsonValue* StoreRequireObject(JsonValue* v) {
    if (v->index != 6) ThrowMsg(GB_GP(const char, 0x140ca0180));  // "store request must be an object"
    return v;
}

// 0x140726be0: integer (index 2) that is not negative.
std::int64_t StoreRequireNonNegative(const JsonValue* v) {
    if (v->index == 2) {
        std::int64_t i = v->i;
        if (i >= 0) return i;
    }
    ThrowMsg(GB_GP(const char, 0x140ca01a0));  // "store integer must be nonnegative"
}

// 0x140727f60: reject any key not in `allowed` ("unknown store field: ").
void StoreCheckAllowedFields(JsonValue* obj, const FieldNameSpan* allowed) {
    CheckAllowedKeys(obj, allowed, GB_GP(const char, 0x140ca02d7));
}

// 0x140728060: required field lookup; returns the node's value.
JsonValue* StoreRequireField(JsonValue* obj, const String* key) {
    JsonMapNode* n = sub_140666100(obj, key->data, key->length);
    if (reinterpret_cast<RbNode*>(n) == Header(obj))
        ThrowConcat(GB_GP(const char, 0x140ca02ed), key);  // "missing store field: "
    return &n->value;
}

// 0x140728100: read x, y, width, height (int or double) into a rectangle.
StoreRect* StoreReadRect(StoreRect* out, JsonValue* obj) {
    {
        LocalKey k("x", 1);
        const JsonValue* v = sub_140728060(obj, &k.s);
        out->x = RectNumber(v);
    }
    {
        LocalKey k("y", 1);
        const JsonValue* v = sub_140728060(obj, &k.s);
        out->y = RectNumber(v);
    }
    {
        LocalKey k("width", 5);
        const JsonValue* v = sub_140728060(obj, &k.s);
        out->width = RectNumber(v);
    }
    {
        LocalKey k("height", 6);
        const JsonValue* v = sub_140728060(obj, &k.s);
        out->height = RectNumber(v);
    }
    return out;
}

// 0x1407283f0: validate a store rectangle request object and read it.
StoreRect* StoreParseRectRequest(StoreRect* out, JsonValue* req) {
    if (req->index != 6) ThrowMsg(GB_GP(const char, 0x140ca0180));  // "store request must be an object"
    FieldName names[4];
    names[0].len = 1;
    names[0].ptr = GB_GP(const char, 0x140ca032e);  // "x"
    names[1].len = 1;
    names[1].ptr = GB_GP(const char, 0x140ca0330);  // "y"
    names[2].len = 5;
    names[2].ptr = GB_GP(const char, 0x140ca0332);  // "width"
    names[3].len = 6;
    names[3].ptr = GB_GP(const char, 0x140ca0338);  // "height"
    FieldNameSpan span{names, 4};
    sub_140727f60(req, &span);
    sub_140728100(out, req);
    return out;
}

}  // namespace gt::inventory

GB_HOOK(0x140726b80, gt::inventory::StoreRequireObject)
GB_HOOK(0x140726be0, gt::inventory::StoreRequireNonNegative)
GB_HOOK(0x140727f60, gt::inventory::StoreCheckAllowedFields)
GB_HOOK(0x140728060, gt::inventory::StoreRequireField)
GB_HOOK(0x140728100, gt::inventory::StoreReadRect)
GB_HOOK(0x1407283f0, gt::inventory::StoreParseRectRequest)
