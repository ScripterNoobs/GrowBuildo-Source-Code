// gt-0442 (batch 441) — client Lua scripting / item data helpers.
//
//   0x140740a40  AppendNamedValue   (*owner)->vector<NamedValue>.push_back(v)
//                                   (copy; _M_realloc_append inlined), returns
//                                   the new size
//   0x140741100  GetUIntMapString100  copy of map<uint32, string>[100] at
//                                   obj+0xe8, or "" when absent
//
// Callees:
//   0x1400883a0 basic_string::_M_construct(const char*, size_t)
//   0x140634010 Value copy constructor       0x140633600 Value destroy
//   0x140af2030 operator new                 0x140af1ff0 operator delete(p, n)
//   0x140acf650 basic_string::_M_dispose     0x140ad2550 basic_string::_M_create
//   0x140b99a30 __throw_length_error         0x1409e1470 memcpy (import thunk)
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_441_types.hpp"

using gt::lua_bridge::b441::NamedValue;
using gt::lua_bridge::b441::NamedValueOwner;
using gt::lua_bridge::b441::RawStr;
using gt::lua_bridge::b441::RbNode;
using gt::lua_bridge::b441::UIntStrMapOwner;
using gt::lua_bridge::b441::UIntStrNode;
using gt::lua_bridge::b441::Value;

extern "C" {
void sub_1400883a0(RawStr* s, const char* p, std::uint64_t n);    // string _M_construct
void sub_140634010(Value* dst, const Value* src);                 // Value copy ctor
void sub_140633600(Value* v);                                     // Value destroy
void* sub_140af2030(std::uint64_t size);                          // operator new
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void sub_140acf650(RawStr* s);                                    // basic_string::_M_dispose
char* sub_140ad2550(RawStr* s, std::uint64_t* cap, std::uint64_t old_cap);  // _M_create
[[noreturn]] void sub_140b99a30(const char* what);                // __throw_length_error
void* sub_1409e1470(void* d, const void* s, std::uint64_t n) __asm__("memcpy");
}

namespace gt::lua_bridge {

namespace {

// Landing pad: basic_string::_M_dispose of a partially built element.
struct B441StrGuard {
    RawStr* s;
    bool armed;
    ~B441StrGuard() {
        if (armed) sub_140acf650(s);
    }
};

// Landing pad: operator delete of the new vector storage.
struct B441StorageGuard {
    void* p;
    std::uint64_t n;
    bool armed;
    ~B441StorageGuard() {
        if (armed) sub_140af1ff0(p, n);
    }
};

// Inlined SSO-buffer copy: copies (uint32)(len + 1) bytes, the size
// register is 32-bit in the original.
inline void B441CopyLocal(char* dst, const char* src, std::uint64_t len) {
    std::uint32_t n = static_cast<std::uint32_t>(len + 1);
    if (n != 0) std::memcpy(dst, src, n);
}

constexpr std::uint64_t kMaxElems = 0x13b13b13b13b13bULL;

inline std::int64_t B441Size(NamedValueOwner* o) {
    return (reinterpret_cast<char*>(o->end) - reinterpret_cast<char*>(o->begin)) /
           static_cast<std::int64_t>(sizeof(NamedValue));
}

}  // namespace

std::int64_t AppendNamedValue(NamedValueOwner** owner, const NamedValue* v) {
    NamedValueOwner* o = *owner;
    NamedValue* end = o->end;
    if (end != o->cap) {
        std::memcpy(end->head_00, v->head_00, 0x10);
        end->name.p = end->name.buf;
        sub_1400883a0(&end->name, v->name.p, v->name.len);
        {
            B441StrGuard g{&end->name, true};
            sub_140634010(&end->value, &v->value);
            g.armed = false;
        }
        o->end = reinterpret_cast<NamedValue*>(reinterpret_cast<char*>(o->end) + 0x68);
        return B441Size(*owner);
    }

    NamedValue* old_begin = o->begin;
    std::int64_t off = reinterpret_cast<char*>(end) - reinterpret_cast<char*>(old_begin);
    std::uint64_t n = static_cast<std::uint64_t>(off / 0x68);
    if (n == kMaxElems) sub_140b99a30(GB_GP(const char, 0x140ca2e12));  // "vector::_M_realloc_append"
    std::uint64_t grow = (n != 0) ? n : 1;
    std::uint64_t len = n + grow;
    if (len > kMaxElems) len = kMaxElems;
    std::uint64_t bytes = len * 0x68;
    char* storage = static_cast<char*>(sub_140af2030(bytes));

    NamedValue* slot = reinterpret_cast<NamedValue*>(storage + off);
    {
        B441StorageGuard sg{storage, bytes, true};
        std::memcpy(slot->head_00, v->head_00, 0x10);
        slot->name.p = slot->name.buf;
        sub_1400883a0(&slot->name, v->name.p, v->name.len);
        {
            B441StrGuard g{&slot->name, true};
            sub_140634010(&slot->value, &v->value);
            g.armed = false;
        }
        sg.armed = false;
    }

    NamedValue* dst = reinterpret_cast<NamedValue*>(storage);
    NamedValue* src = old_begin;
    while (end != src) {
        // move the 16-byte head and the name string
        std::memcpy(dst->head_00, src->head_00, 0x10);
        dst->name.p = dst->name.buf;
        if (src->name.p != src->name.buf) {
            dst->name.p = src->name.p;
            dst->name.cap = src->name.cap;
            dst->name.len = src->name.len;
        } else {
            B441CopyLocal(dst->name.buf, src->name.buf, src->name.len);
            dst->name.len = src->name.len;
        }
        src->name.p = src->name.buf;
        src->name.buf[0] = 0;
        src->name.len = 0;

        // move the value variant
        Value& dv = dst->value;
        Value& sv = src->value;
        dv.index = -1;
        std::int8_t idx;
        switch (sv.index) {
            case 0:
                dv.index = 0;
                sub_140633600(&sv);
                goto next;
            case 1:
                dv.b = sv.b;
                idx = sv.index;
                break;
            case 2:
                dv.i64 = sv.i64;
                idx = sv.index;
                break;
            case 3:
                dv.f64 = sv.f64;
                idx = sv.index;
                break;
            case 4:
                dv.str.p = dv.str.buf;
                if (sv.str.p != sv.str.buf) {
                    dv.str.p = sv.str.p;
                    dv.str.cap = sv.str.cap;
                } else {
                    B441CopyLocal(dv.str.buf, sv.str.buf, sv.str.len);
                }
                dv.str.len = sv.str.len;
                sv.str.p = sv.str.buf;
                idx = sv.index;
                sv.str.buf[0] = 0;
                sv.str.len = 0;
                break;
            case 5: {
                Value* cap = sv.arr.cap;
                Value* b = sv.arr.begin;
                Value* e = sv.arr.end;
                sv.arr.cap = nullptr;
                sv.arr.begin = nullptr;
                sv.arr.end = nullptr;
                dv.arr.cap = cap;
                dv.arr.begin = b;
                dv.arr.end = e;
                idx = sv.index;
                break;
            }
            case 6: {
                RbNode* root = sv.map.header.parent;
                RbNode* dh = &dv.map.header;
                if (root != nullptr) {
                    dv.map.header.parent = root;
                    dv.map.header.left = sv.map.header.left;
                    dv.map.header.color = sv.map.header.color;
                    dv.map.header.right = sv.map.header.right;
                    root->parent = dh;
                    std::uint64_t cnt = sv.map.count;
                    sv.map.header.parent = nullptr;
                    dv.map.count = cnt;
                    sv.map.header.left = &sv.map.header;
                    sv.map.header.right = &sv.map.header;
                    idx = sv.index;
                    sv.map.count = 0;
                } else {
                    dv.map.header.color = 0;
                    dv.map.header.parent = nullptr;
                    dv.map.header.left = dh;
                    dv.map.header.right = dh;
                    dv.map.count = 0;
                    idx = sv.index;
                }
                break;
            }
            default:
                goto next;
        }
        dv.index = idx;
        if (static_cast<std::uint8_t>(idx) != 0xff) sub_140633600(&sv);
    next:
        if (src->name.p != src->name.buf) sub_140af1ff0(src->name.p, src->name.cap + 1);
        src = reinterpret_cast<NamedValue*>(reinterpret_cast<char*>(src) + 0x68);
        dst = reinterpret_cast<NamedValue*>(reinterpret_cast<char*>(dst) + 0x68);
    }
    NamedValue* new_end = reinterpret_cast<NamedValue*>(reinterpret_cast<char*>(dst) + 0x68);
    if (old_begin != nullptr)
        sub_140af1ff0(old_begin, static_cast<std::uint64_t>(reinterpret_cast<char*>(o->cap) -
                                                             reinterpret_cast<char*>(old_begin)));
    o->end = new_end;
    o->begin = reinterpret_cast<NamedValue*>(storage);
    o->cap = reinterpret_cast<NamedValue*>(storage + bytes);
    return B441Size(*owner);
}

RawStr* GetUIntMapString100(RawStr* out, UIntStrMapOwner* obj) {
    RbNode* x = obj->map.header.parent;
    if (x != nullptr) {
        RbNode* hdr = &obj->map.header;
        RbNode* y = hdr;
        do {
            RbNode* l = x->left;
            RbNode* r = x->right;
            if (reinterpret_cast<UIntStrNode*>(x)->key <= 99u) {
                x = r;
                continue;
            }
            y = x;
            x = l;
        } while (x != nullptr);
        if (hdr != y && reinterpret_cast<UIntStrNode*>(y)->key <= 100u) {
            const RawStr& s = reinterpret_cast<UIntStrNode*>(y)->value;
            std::uint64_t cap = s.len;
            char* p = out->buf;
            out->p = p;
            const char* src = s.p;
            std::uint64_t len;
            if (cap > 0xf) {
                p = sub_140ad2550(out, &cap, 0);
                out->p = p;
                out->cap = cap;
                if (cap == 0) {
                    *p = *src;
                    len = cap;
                } else {
                    std::uint64_t m = cap + 1;
                    if (m == 0) {
                        len = static_cast<std::uint64_t>(-1);
                    } else {
                        sub_1409e1470(p, src, m);
                        len = cap;
                    }
                }
            } else if (cap == 0) {
                *p = *src;
                len = cap;
            } else {
                sub_1409e1470(p, src, cap + 1);
                len = cap;
            }
            out->len = len;
            return out;
        }
    }
    out->buf[0] = 0;
    out->p = out->buf;
    out->len = 0;
    return out;
}

}  // namespace gt::lua_bridge

GB_HOOK(0x140740a40, gt::lua_bridge::AppendNamedValue)
GB_HOOK(0x140741100, gt::lua_bridge::GetUIntMapString100)
