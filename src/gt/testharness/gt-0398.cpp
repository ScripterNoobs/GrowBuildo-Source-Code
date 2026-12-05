// gt-0398 (batch index 397): 0x14062f610 .. 0x1406373b0.
//
// libstdc++ instantiations used by the native test fixtures
// (gt::PrepareNativeCraftingFixture(std::shared_ptr<gt::lua::ClientLuaAssets>),
// RTTI of the std::function lambdas below) and by the dailycase native
// harness:
//   * gt::lua::Value (std::variant, index byte at +0x30) copy / move /
//     destroy, std::vector<Value> and std::map<std::string, Value,
//     std::less<>> helpers (_M_copy, _M_erase, insert position lookups,
//     initializer_list construction);
//   * std::filesystem::path(const char*) and its _S_convert to wstring
//     (codecvt_utf8_utf16<wchar_t> local facet), path destructor;
//   * std::function managers of the fixture lambdas (heap functor holding
//     three triples of std::function);
//   * std::vector<0x158-byte record> destructor, make_unique-style factory,
//     dailycase native call-budget check.
// Translated from the original machine code (out/cache/text.dis) with the
// Hex-Rays output as a guide; landing pads are reproduced with catch(...)
// + rethrow in the original order.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_397_types.hpp"

using namespace gt::testharness::b397;

extern "C" {
void* sub_140af2030(std::uint64_t size);              // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);      // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);              // __cxa_allocate_exception
void sub_140af2410(void* exc);                        // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);  // __cxa_throw
RbNode* sub_140aec1b0(RbNode* n);                     // _Rb_tree_decrement
RbNode* sub_140aec260(RbNode* n);                     // _Rb_tree_increment
void sub_140aecde0(bool insert_left, RbNode* node, RbNode* parent, RbNode* header);  // _Rb_tree_insert_and_rebalance
// std::string helpers
void sub_1400883a0(RawStr* s, const char* p, std::uint64_t n);  // _M_construct(p, p+n) (.isra)
char* sub_140ad2550(RawStr* s, std::uint64_t* cap, std::uint64_t old_cap);  // _M_create
void sub_140acf650(RawStr* s);                        // ~basic_string
void sub_140087fa0(RawStr* out, const char* p, std::uint64_t n, const char* rhs);  // operator+(string, const char*) (.isra)
RawStr* sub_140ad0f30(RawStr* s, const char* p, std::uint64_t n);  // _M_append
void sub_140ad27c0(RawStr* dst, RawStr* src);         // basic_string(basic_string&&)
void sub_140075c40(RawStr* s, const char* p, void* alloc);  // basic_string(const char*, const allocator&)
// std::wstring helpers
std::uint16_t* sub_140ad68f0(RawWStr* s, std::uint64_t* cap, std::uint64_t old_cap);  // _M_create
void sub_140ad6970(RawWStr* s, std::uint64_t pos, std::uint64_t len1, const std::uint16_t* p,
                   std::uint64_t len2);               // _M_mutate
void sub_140ad3860(RawWStr* s);                       // _M_dispose
[[noreturn]] void sub_140b99a30(const char* what);    // std::__throw_length_error
// codecvt
void sub_140ae5f50(void* cvt, std::uint64_t refs);    // codecvt<wchar_t, char, mbstate_t>::codecvt(size_t)
void sub_140ac9a80(void* cvt);                        // base facet destructor
int sub_140a362a0(void* cvt);                         // __codecvt_utf8_utf16_base<wchar_t>::do_max_length
int sub_140a362c0(void* cvt, std::uint64_t* state, const char* from, const char* from_end,
                  const char** from_next, std::uint16_t* to, std::uint16_t* to_end,
                  std::uint16_t** to_next);           // __codecvt_utf8_utf16_base<wchar_t>::do_in
[[noreturn]] void sub_140b810b5();                    // throws filesystem_error (cannot convert)
// std::filesystem::path
void sub_140a9d820(void* list);                       // path::_List::_List()
void sub_140a9c5d0(RawPath* p);                       // path::_M_split_cmpts()
void sub_140a2f180(void* deleter, void* impl);        // path::_List::_Impl_deleter::operator()
// runtime_error
void sub_140abd6b0(void* exc, const RawStr* msg);     // runtime_error(const string&)
void sub_140abd5c0(void* exc, const char* msg);       // runtime_error(const char*)
void sub_140abd840(void* exc);                        // ~runtime_error
// this batch (called through the original entries)
void sub_140632440(FunctionTriple* f);
void sub_1406324a0(FunctionTriple* dst, const FunctionTriple* src);
RawWStr* sub_140632950(RawWStr* out, const char* first, const char* last);
void sub_140633530(ValueVec* v);
void sub_140633600(Value* v);
void sub_1406336a0(RbNode* n);
RbPosPair* sub_1406337b0(RbPosPair* out, RbTree* t, const char* kp, std::uint64_t klen);
RbPosPair* sub_140633900(RbPosPair* out, RbTree* t, RbNode* pos, const char* kp, std::uint64_t klen);
RbNode* sub_140633bd0(const RbNode* x, RbNode* p);
void sub_140634010(Value* dst, const Value* src);
void sub_1406348f0(RbTree* t, const StrValuePairList* il);
// other
void sub_140b8119e(ValueUninitGuard* g);              // _UninitDestroyGuard<Value*>::~_UninitDestroyGuard
void sub_140933d40(void* obj, RawStr* s2, RawStr* s1, Block64* blk, int one, RawFunction* fn,
                   std::uint32_t v);
}

namespace gt::testharness {

namespace {

inline void DisposeStr(RawStr* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// Inlined basic_string::_M_construct(p, p + n) as it appears in the
// original (the terminator is copied with the data: len + 1 bytes).
// s->p must already point at s->buf.
inline void ConstructStrInline(RawStr* s, const char* src, std::uint64_t n) {
    std::uint64_t len = n;
    char* d = s->buf;
    if (len > 0xf) {
        d = sub_140ad2550(s, &len, 0);
        s->p = d;
        s->cap = len;
    }
    if (len == 0) {
        d[0] = src[0];
    } else {
        std::memcpy(d, src, len + 1);
    }
    s->len = len;
}

// basic_string::compare semantics (memcmp of the common prefix, then the
// length difference clamped to int).
inline int KeyCompare(const char* a, std::uint64_t alen, const char* b, std::uint64_t blen) {
    std::uint64_t n = alen <= blen ? alen : blen;
    if (n != 0) {
        int r = std::memcmp(a, b, n);
        if (r != 0) return r;
    }
    std::int64_t d = static_cast<std::int64_t>(alen - blen);
    if (d > 0x7fffffffLL) return 0x7fffffff;
    if (d < -0x80000000LL) return static_cast<int>(0x80000000u);
    return static_cast<int>(d);
}

inline const StrValueNode* AsNode(const RbNode* n) {
    return reinterpret_cast<const StrValueNode*>(n);
}

inline void DestroyFunction(RawFunction* f) {
    if (f->manager != nullptr) f->manager(f, f, 3);
}

// Body of the Value copy constructor (0x140634010); also inlined by the
// original into the map node clones.
inline void ValueCopyBody(Value* dst, const Value* src) {
    dst->index = -1;
    std::int64_t idx = src->index;
    std::int8_t result;
    try {
        if (static_cast<std::uint64_t>(idx) > 6) {
            result = -1;
        } else {
            switch (static_cast<std::uint8_t>(idx)) {
            case 0:
                result = src->index;
                break;
            case 1:
                dst->b = src->b;
                result = src->index;
                break;
            case 2:
                dst->i64 = src->i64;
                result = src->index;
                break;
            case 3:
                dst->f64 = src->f64;
                result = src->index;
                break;
            case 4:
                dst->str.p = dst->str.buf;
                sub_1400883a0(&dst->str, src->str.p, src->str.len);
                result = src->index;
                break;
            case 5: {
                std::uint64_t bytes = static_cast<std::uint64_t>(
                    reinterpret_cast<const char*>(src->arr.end) -
                    reinterpret_cast<const char*>(src->arr.begin));
                dst->arr.begin = nullptr;
                dst->arr.end = nullptr;
                Value* p = nullptr;
                if (bytes != 0) p = static_cast<Value*>(sub_140af2030(bytes));
                dst->arr.begin = p;
                dst->arr.end = p;
                dst->arr.cap = reinterpret_cast<Value*>(reinterpret_cast<char*>(p) + bytes);
                const Value* se = src->arr.end;
                const Value* sb = src->arr.begin;
                Value* cur = p;
                ValueUninitGuard guard{p, &cur};
                try {
                    for (; sb != se; ++sb) {
                        sub_140634010(cur, sb);
                        cur = cur + 1;
                    }
                } catch (...) {
                    sub_140b8119e(&guard);
                    if (dst->arr.begin != nullptr) {
                        sub_140af1ff0(dst->arr.begin,
                                      static_cast<std::uint64_t>(
                                          reinterpret_cast<char*>(dst->arr.cap) -
                                          reinterpret_cast<char*>(dst->arr.begin)));
                    }
                    throw;
                }
                dst->arr.end = cur;
                result = src->index;
                break;
            }
            case 6: {
                RbNode* hdr = &dst->map.header;
                dst->map.header.parent = nullptr;
                const RbNode* sroot = src->map.header.parent;
                dst->map.header.color = 0;
                dst->map.header.left = hdr;
                dst->map.header.right = hdr;
                dst->map.count = 0;
                if (sroot != nullptr) {
                    RbNode* root = sub_140633bd0(sroot, hdr);
                    RbNode* x = root;
                    RbNode* l;
                    do {
                        l = x;
                        x = x->left;
                    } while (x != nullptr);
                    dst->map.header.left = l;
                    x = root;
                    RbNode* r;
                    do {
                        r = x;
                        x = x->right;
                    } while (x != nullptr);
                    std::uint64_t count = src->map.count;
                    dst->map.header.right = r;
                    dst->map.header.parent = root;
                    dst->map.count = count;
                }
                result = src->index;
                break;
            }
            default:
                __builtin_unreachable();
            }
        }
    } catch (...) {
        if (static_cast<std::uint8_t>(dst->index) != 0xff) sub_140633600(dst);
        throw;
    }
    dst->index = result;
}

// Clone one map node (inlined _M_clone_node of the original loops).
inline StrValueNode* CloneNodeInline(const StrValueNode* x) {
    StrValueNode* y = static_cast<StrValueNode*>(sub_140af2030(0x78));
    y->key.p = y->key.buf;
    try {
        ConstructStrInline(&y->key, x->key.p, x->key.len);
        try {
            ValueCopyBody(&y->value, &x->value);
        } catch (...) {
            sub_140acf650(&y->key);
            throw;
        }
    } catch (...) {
        sub_140af1ff0(y, 0x78);
        throw;
    }
    return y;
}

}  // namespace

// 0x1406303a0: std::vector<Rec158>::~vector().
void Rec158Vec_Destroy(Rec158Vec* v) {
    Rec158* end = v->end;
    Rec158* e = v->begin;
    if (end != e) {
        do {
            {
                Rec58* last = e->v140_end;
                Rec58* r = e->v140_begin;
                if (last != r) {
                    do {
                        if (r->vbegin != nullptr)
                            sub_140af1ff0(r->vbegin, static_cast<std::uint64_t>(r->vcap - r->vbegin));
                        DisposeStr(&r->b);
                        DisposeStr(&r->a);
                        ++r;
                    } while (last != r);
                    r = e->v140_begin;
                }
                if (r != nullptr)
                    sub_140af1ff0(r, static_cast<std::uint64_t>(reinterpret_cast<char*>(e->v140_cap) -
                                                                 reinterpret_cast<char*>(r)));
            }
            {
                Rec60* last = e->v128_end;
                Rec60* r = e->v128_begin;
                if (last != r) {
                    do {
                        DisposeStr(&r->c);
                        DisposeStr(&r->b);
                        DisposeStr(&r->a);
                        ++r;
                    } while (last != r);
                    r = e->v128_begin;
                }
                if (r != nullptr)
                    sub_140af1ff0(r, static_cast<std::uint64_t>(reinterpret_cast<char*>(e->v128_cap) -
                                                                 reinterpret_cast<char*>(r)));
            }
            DisposeStr(&e->s_108);
            DisposeStr(&e->s_e8);
            {
                Rec40* last = e->vd0_end;
                Rec40* r = e->vd0_begin;
                if (last != r) {
                    do {
                        DisposeStr(&r->b);
                        DisposeStr(&r->a);
                        ++r;
                    } while (last != r);
                    r = e->vd0_begin;
                }
                if (r != nullptr)
                    sub_140af1ff0(r, static_cast<std::uint64_t>(reinterpret_cast<char*>(e->vd0_cap) -
                                                                 reinterpret_cast<char*>(r)));
            }
            {
                Rec40* last = e->vb8_end;
                Rec40* r = e->vb8_begin;
                if (last != r) {
                    do {
                        DisposeStr(&r->b);
                        DisposeStr(&r->a);
                        ++r;
                    } while (last != r);
                    r = e->vb8_begin;
                }
                if (r != nullptr)
                    sub_140af1ff0(r, static_cast<std::uint64_t>(reinterpret_cast<char*>(e->vb8_cap) -
                                                                 reinterpret_cast<char*>(r)));
            }
            DisposeStr(&e->s_98);
            {
                Rec40* last = e->v80_end;
                Rec40* r = e->v80_begin;
                if (last != r) {
                    do {
                        DisposeStr(&r->b);
                        DisposeStr(&r->a);
                        ++r;
                    } while (last != r);
                    r = e->v80_begin;
                }
                if (r != nullptr)
                    sub_140af1ff0(r, static_cast<std::uint64_t>(reinterpret_cast<char*>(e->v80_cap) -
                                                                 reinterpret_cast<char*>(r)));
            }
            {
                RawStr* last = e->v68_end;
                RawStr* r = e->v68_begin;
                if (last != r) {
                    do {
                        DisposeStr(r);
                        ++r;
                    } while (last != r);
                    r = e->v68_begin;
                }
                if (r != nullptr)
                    sub_140af1ff0(r, static_cast<std::uint64_t>(reinterpret_cast<char*>(e->v68_cap) -
                                                                 reinterpret_cast<char*>(r)));
            }
            DisposeStr(&e->s_48);
            DisposeStr(&e->s_20);
            DisposeStr(&e->s_00);
            ++e;
        } while (end != e);
        e = v->begin;
    }
    if (e != nullptr)
        sub_140af1ff0(e, static_cast<std::uint64_t>(reinterpret_cast<char*>(v->cap) -
                                                     reinterpret_cast<char*>(e)));
}

// 0x1406323f0: std::filesystem::path::~path().
void Path_Destroy(RawPath* p) {
    if (p->cmpts_impl != nullptr) sub_140a2f180(&p->cmpts_impl, p->cmpts_impl);
    if (p->pathname.p != p->pathname.buf) sub_140af1ff0(p->pathname.p, 2 * p->pathname.cap + 2);
}

// 0x140632440: destructor of three std::function objects (reverse order).
void FunctionTriple_Destroy(FunctionTriple* f) {
    DestroyFunction(&f->fn[2]);
    DestroyFunction(&f->fn[1]);
    DestroyFunction(&f->fn[0]);
}

// 0x1406324a0: copy constructor of three std::function objects.
void FunctionTriple_Copy(FunctionTriple* dst, const FunctionTriple* src) {
    for (int i = 0; i < 3; ++i) {
        auto mgr = src->fn[i].manager;
        dst->fn[i].manager = nullptr;
        dst->fn[i].invoker = nullptr;
        std::memset(dst->fn[i].functor, 0, sizeof dst->fn[i].functor);
        if (mgr != nullptr) {
            try {
                mgr(&dst->fn[i], &src->fn[i], 2);
            } catch (...) {
                for (int j = i - 1; j >= 0; --j) DestroyFunction(&dst->fn[j]);
                throw;
            }
            dst->fn[i].manager = src->fn[i].manager;
            dst->fn[i].invoker = src->fn[i].invoker;
        }
    }
}

namespace {

// Common body of the three PrepareNativeCraftingFixture lambda managers.
inline std::int64_t FixtureLambdaManager(void** dest, void* const* src, int op, void* tinfo) {
    switch (op) {
    case 0:
        *dest = tinfo;
        break;
    case 1:
        *dest = *src;
        break;
    case 2: {
        const FixtureLambdaCapture* s = static_cast<const FixtureLambdaCapture*>(*src);
        FixtureLambdaCapture* n = static_cast<FixtureLambdaCapture*>(sub_140af2030(0x120));
        try {
            sub_1406324a0(&n->part[0], &s->part[0]);
        } catch (...) {
            sub_140af1ff0(n, 0x120);
            throw;
        }
        try {
            sub_1406324a0(&n->part[1], &s->part[1]);
        } catch (...) {
            sub_140632440(&n->part[0]);
            sub_140af1ff0(n, 0x120);
            throw;
        }
        try {
            sub_1406324a0(&n->part[2], &s->part[2]);
        } catch (...) {
            sub_140632440(&n->part[1]);
            sub_140632440(&n->part[0]);
            sub_140af1ff0(n, 0x120);
            throw;
        }
        *dest = n;
        break;
    }
    case 3: {
        FixtureLambdaCapture* p = static_cast<FixtureLambdaCapture*>(*dest);
        if (p != nullptr) {
            sub_140632440(&p->part[2]);
            sub_140632440(&p->part[1]);
            sub_140632440(&p->part[0]);
            sub_140af1ff0(p, 0x120);
        }
        break;
    }
    default:
        break;
    }
    return 0;
}

}  // namespace

// 0x1406325f0: _Function_handler manager of
// PrepareNativeCraftingFixture(...)::{lambda(std::string_view, unsigned long long, gt::lua::Value const&)#1}.
std::int64_t FixtureLambdaManager_SvU64Value(void** dest, void* const* src, int op) {
    return FixtureLambdaManager(dest, src, op, GB_GP(void, 0x140c933f8));
}

// 0x140632710: manager of PrepareNativeCraftingFixture(...)::{lambda(unsigned long long)#1}.
std::int64_t FixtureLambdaManager_U64(void** dest, void* const* src, int op) {
    return FixtureLambdaManager(dest, src, op, GB_GP(void, 0x140c933e8));
}

// 0x140632830: manager of PrepareNativeCraftingFixture(...)::{lambda()#1}.
std::int64_t FixtureLambdaManager_Void(void** dest, void* const* src, int op) {
    return FixtureLambdaManager(dest, src, op, GB_GP(void, 0x140c933d8));
}

// 0x140632950: std::filesystem::path::_S_convert(const char*, const char*)
// -> std::wstring through a local codecvt_utf8_utf16<wchar_t>
// (std::__str_codecvt_in_all inlined).
RawWStr* Path_ConvertToWide(RawWStr* out, const char* first, const char* last) {
    out->buf[0] = 0;
    out->p = out->buf;
    out->len = 0;
    alignas(16) std::uint8_t cvt[0x28];
    sub_140ae5f50(cvt, 0);
    std::uint64_t state = 0;
    *reinterpret_cast<std::uint64_t*>(cvt + 0x18) = 0x10ffff;  // _M_maxcode, _M_mode = 0
    *reinterpret_cast<void**>(cvt) = GB_GP(void, 0x140c93428);
    bool conv_error = false;
    try {
        if (first == last) {
            out->p[0] = 0;
            out->len = 0;
        } else {
            const char* next = first;
            std::uint64_t outchars = 0;
            std::int64_t maxlen = static_cast<std::int64_t>(static_cast<int>(sub_140a362a0(cvt) + 1));
            std::uint64_t size = out->len;
            int r;
            std::uint64_t cur;
            std::int64_t bytes;
            std::uint16_t* base;
            std::uint16_t* to_next;
            for (;;) {
                std::uint64_t n = static_cast<std::uint64_t>(last - next) * static_cast<std::uint64_t>(maxlen);
                std::uint64_t newsize = size + n;
                std::uint64_t avail;  // size used for the output end
                std::uint16_t* data;
                if (size < newsize) {
                    if (0x3ffffffffffffffeULL - size < n) sub_140b99a30(GB_GP(const char, 0x140c9258a));
                    data = out->p;
                    std::uint64_t cap = (data == out->buf) ? 7 : out->cap;
                    if (cap < newsize) {
                        std::uint64_t nc = newsize;
                        std::uint16_t* np = sub_140ad68f0(out, &nc, cap);
                        std::uint16_t* old = out->p;
                        if (size != 0) {
                            if (size == 1) {
                                np[0] = old[0];
                            } else {
                                std::memcpy(np, old, 2 * size);
                                old = out->p;
                            }
                        }
                        if (old != out->buf) sub_140af1ff0(old, 2 * out->cap + 2);
                        out->p = np;
                        out->cap = nc;
                        data = np;
                    }
                    if (n != 0) {
                        if (n == 1) {
                            data[size] = 0;
                        } else {
                            std::memset(data + size, 0, 2 * n);
                        }
                    }
                    data[newsize] = 0;
                    out->len = newsize;
                    avail = newsize;
                } else {
                    data = out->p;
                    if (newsize < size) {  // wrapped (carry): shrink to the wrapped size
                        data[newsize] = 0;
                        out->len = newsize;
                        avail = newsize;
                    } else {
                        avail = size;
                    }
                }
                to_next = data + outchars;
                r = sub_140a362c0(cvt, &state, next, last, &next, data + outchars, data + avail, &to_next);
                base = out->p;
                bytes = reinterpret_cast<char*>(to_next) - reinterpret_cast<char*>(base);
                outchars = static_cast<std::uint64_t>(bytes >> 1);
                if (r == 1) {
                    cur = out->len;
                    if (last != next) {
                        size = cur;
                        if (maxlen > static_cast<std::int64_t>(cur - outchars)) continue;
                    }
                } else {
                    if (r == 2) {
                        conv_error = true;
                        break;
                    }
                    cur = out->len;
                }
                break;
            }
            if (!conv_error) {
                if (cur < outchars) {
                    std::uint64_t add = outchars - cur;
                    if (0x3ffffffffffffffeULL - cur < add) sub_140b99a30(GB_GP(const char, 0x140c9258a));
                    std::uint64_t cap = (base == out->buf) ? 7 : out->cap;
                    if (cap < outchars) {
                        sub_140ad6970(out, cur, 0, nullptr, add);
                        base = out->p;
                    }
                    std::uint16_t* p = base + cur;
                    if (add == 1) {
                        *p = 0;
                    } else {
                        std::memset(p, 0, 2 * add);
                    }
                    *reinterpret_cast<std::uint16_t*>(reinterpret_cast<char*>(base) + bytes) = 0;
                    out->len = outchars;
                } else if (outchars < cur) {
                    *to_next = 0;
                    out->len = outchars;
                }
                if (last != next) conv_error = true;
            }
        }
    } catch (...) {
        *reinterpret_cast<void**>(cvt) = GB_GP(void, 0x140c93480);
        sub_140ac9a80(cvt);
        sub_140ad3860(out);
        throw;
    }
    *reinterpret_cast<void**>(cvt) = GB_GP(void, 0x140c93480);
    sub_140ac9a80(cvt);
    if (conv_error) {
        sub_140ad3860(out);
        sub_140b810b5();
    }
    return out;
}

namespace {

// path(const char*) body shared by 0x140632db0 and 0x140634fb0.
inline void PathFromCStr(RawPath* p, const char* s) {
    std::uint64_t n = std::strlen(s);
    sub_140632950(&p->pathname, s, s + n);
    sub_140a9d820(&p->cmpts_impl);
    try {
        sub_140a9c5d0(p);
    } catch (...) {
        if (p->cmpts_impl != nullptr) sub_140a2f180(&p->cmpts_impl, p->cmpts_impl);
        sub_140ad3860(&p->pathname);
        throw;
    }
}

}  // namespace

// 0x140632db0: std::filesystem::path::path(const char*).
void Path_FromCStr(RawPath* p, const char* s) {
    PathFromCStr(p, s);
}

// 0x140634fb0: identical second instantiation of path(const char*).
void Path_FromCStr2(RawPath* p, const char* s) {
    PathFromCStr(p, s);
}

// 0x140632e20: std::pair<const std::string, gt::lua::Value>(const char*, Value&&).
void StrValuePair_ConstructMove(StrValuePair* pr, const char* key, Value* v) {
    char* d = pr->key.buf;
    pr->key.p = d;
    std::uint64_t n = std::strlen(key);
    std::uint64_t len = n;
    if (n > 0xf) {
        d = sub_140ad2550(&pr->key, &len, 0);
        pr->key.p = d;
        pr->key.cap = len;
        std::memcpy(d, key, n);
        d = pr->key.p;
    } else if (n == 1) {
        pr->key.buf[0] = key[0];
    } else if (n != 0) {
        std::memcpy(d, key, n);
        d = pr->key.p;
    }
    d[len] = 0;
    pr->value.index = -1;
    std::int64_t idx = v->index;
    pr->key.len = len;
    std::int8_t result;
    if (static_cast<std::uint64_t>(idx) > 6) {
        result = -1;
    } else {
        Value* dst = &pr->value;
        switch (static_cast<std::uint8_t>(idx)) {
        case 0:
            result = v->index;
            break;
        case 1:
            dst->b = v->b;
            result = v->index;
            break;
        case 2:
            dst->i64 = v->i64;
            result = v->index;
            break;
        case 3:
            dst->f64 = v->f64;
            result = v->index;
            break;
        case 4:
            dst->str.p = dst->str.buf;
            if (v->str.p == v->str.buf) {
                std::memcpy(dst->str.buf, v->str.buf, static_cast<std::uint32_t>(v->str.len + 1));
            } else {
                dst->str.p = v->str.p;
                dst->str.cap = v->str.cap;
            }
            dst->str.len = v->str.len;
            v->str.len = 0;
            v->str.buf[0] = 0;
            v->str.p = v->str.buf;
            result = v->index;
            break;
        case 5: {
            Value* b = v->arr.begin;
            Value* e = v->arr.end;
            Value* c = v->arr.cap;
            v->arr.cap = nullptr;
            dst->arr.begin = b;
            dst->arr.end = e;
            dst->arr.cap = c;
            result = v->index;
            v->arr.begin = nullptr;
            v->arr.end = nullptr;
            break;
        }
        case 6: {
            RbNode* root = v->map.header.parent;
            RbNode* hdr = &dst->map.header;
            if (root != nullptr) {
                std::int32_t color = v->map.header.color;
                dst->map.header.parent = root;
                dst->map.header.left = v->map.header.left;
                dst->map.header.color = color;
                dst->map.header.right = v->map.header.right;
                root->parent = hdr;
                std::uint64_t count = v->map.count;
                v->map.header.parent = nullptr;
                dst->map.count = count;
                v->map.header.left = &v->map.header;
                v->map.header.right = &v->map.header;
                result = v->index;
                v->map.count = 0;
            } else {
                dst->map.header.color = 0;
                dst->map.header.parent = nullptr;
                dst->map.header.left = hdr;
                dst->map.header.right = hdr;
                dst->map.count = 0;
                result = v->index;
            }
            break;
        }
        default:
            __builtin_unreachable();
        }
    }
    pr->value.index = result;
}

// 0x140633200: variant move-construction visitor: moves the active
// alternative of src into dst storage (index not written).
void Value_MoveStorage(Value* dst, Value* src) {
    switch (static_cast<std::uint8_t>(src->index)) {
    case 1:
        dst->b = src->b;
        return;
    case 2:
        dst->i64 = src->i64;
        return;
    case 3:
        dst->i64 = src->i64;
        return;
    case 4:
        dst->str.p = dst->str.buf;
        if (src->str.p == src->str.buf) {
            std::memcpy(dst->str.buf, src->str.buf, static_cast<std::uint32_t>(src->str.len + 1));
        } else {
            dst->str.p = src->str.p;
            dst->str.cap = src->str.cap;
        }
        dst->str.len = src->str.len;
        src->str.p = src->str.buf;
        src->str.buf[0] = 0;
        src->str.len = 0;
        return;
    case 5: {
        Value* b = src->arr.begin;
        Value* e = src->arr.end;
        Value* c = src->arr.cap;
        src->arr.cap = nullptr;
        dst->arr.begin = b;
        dst->arr.end = e;
        dst->arr.cap = c;
        src->arr.begin = nullptr;
        src->arr.end = nullptr;
        return;
    }
    case 6: {
        RbNode* root = src->map.header.parent;
        RbNode* hdr = &dst->map.header;
        if (root != nullptr) {
            std::int32_t color = src->map.header.color;
            dst->map.header.parent = root;
            dst->map.header.left = src->map.header.left;
            dst->map.header.color = color;
            dst->map.header.right = src->map.header.right;
            root->parent = hdr;
            std::uint64_t count = src->map.count;
            src->map.header.parent = nullptr;
            dst->map.count = count;
            src->map.header.left = &src->map.header;
            src->map.header.right = &src->map.header;
            src->map.count = 0;
        } else {
            dst->map.header.color = 0;
            dst->map.header.parent = nullptr;
            dst->map.header.left = hdr;
            dst->map.header.right = hdr;
            dst->map.count = 0;
        }
        return;
    }
    default:
        return;
    }
}

// 0x1406334d0: std::string_view::compare(std::string_view) ({len, ptr} layout).
int StringView_Compare(const std::uint64_t* a, const std::uint64_t* b) {
    std::uint64_t blen = b[0];
    std::uint64_t alen = a[0];
    return KeyCompare(reinterpret_cast<const char*>(a[1]), alen, reinterpret_cast<const char*>(b[1]), blen);
}

// 0x140633530: std::vector<gt::lua::Value>::~vector().
void ValueVec_Destroy(ValueVec* v) {
    Value* end = v->end;
    Value* e = v->begin;
    if (end != e) {
        do {
            std::int64_t idx = e->index;
            if (static_cast<std::uint8_t>(idx) != 0xff && static_cast<std::uint64_t>(idx) > 3) {
                if (idx == 5) {
                    sub_140633530(&e->arr);
                } else if (idx == 6) {
                    sub_1406336a0(e->map.header.parent);
                } else {
                    DisposeStr(&e->str);
                }
            }
            ++e;
        } while (end != e);
        e = v->begin;
    }
    if (e != nullptr)
        sub_140af1ff0(e, static_cast<std::uint64_t>(reinterpret_cast<char*>(v->cap) -
                                                     reinterpret_cast<char*>(e)));
}

// 0x140633600: destroy the active alternative of a Value (index != 0xff).
void Value_Reset(Value* v) {
    switch (static_cast<std::uint8_t>(v->index)) {
    case 0:
    case 1:
    case 2:
    case 3:
        return;
    case 4:
        DisposeStr(&v->str);
        return;
    case 5:
        sub_140633530(&v->arr);
        return;
    case 6:
        sub_1406336a0(v->map.header.parent);
        return;
    default:
        __builtin_unreachable();
    }
}

// 0x140633660: std::pair<const std::string, Value>::~pair().
void StrValuePair_Destroy(StrValuePair* pr) {
    if (static_cast<std::uint8_t>(pr->value.index) != 0xff) sub_140633600(&pr->value);
    DisposeStr(&pr->key);
}

// 0x1406336a0: std::_Rb_tree<std::string, pair<const string, Value>>::_M_erase.
void ValueMap_Erase(RbNode* x) {
    while (x != nullptr) {
        StrValueNode* n = reinterpret_cast<StrValueNode*>(x);
        sub_1406336a0(x->right);
        x = x->left;
        if (static_cast<std::uint8_t>(n->value.index) != 0xff) sub_140633600(&n->value);
        DisposeStr(&n->key);
        sub_140af1ff0(n, 0x78);
    }
}

// 0x140633700: std::pair<const std::string, Value>::~pair() with the
// variant reset inlined.
void StrValuePair_Destroy2(StrValuePair* pr) {
    std::int64_t idx = pr->value.index;
    if (static_cast<std::uint8_t>(idx) != 0xff && static_cast<std::uint64_t>(idx) > 3) {
        if (idx == 5) {
            sub_140633530(&pr->value.arr);
        } else if (idx == 6) {
            sub_1406336a0(pr->value.map.header.parent);
        } else {
            DisposeStr(&pr->value.str);
        }
    }
    DisposeStr(&pr->key);
}

// 0x1406337b0: _Rb_tree::_M_get_insert_unique_pos(key) (key as ptr/len).
RbPosPair* ValueMap_GetInsertUniquePos(RbPosPair* out, RbTree* t, const char* kp, std::uint64_t klen) {
    RbNode* x = t->header.parent;
    RbNode* y = &t->header;
    bool comp = true;
    while (x != nullptr) {
        y = x;
        comp = KeyCompare(kp, klen, AsNode(x)->key.p, AsNode(x)->key.len) < 0;
        x = comp ? x->left : x->right;
    }
    RbNode* j = y;
    if (comp) {
        if (j == t->header.left) {
            out->first = nullptr;
            out->second = y;
            return out;
        }
        j = sub_140aec1b0(j);
    }
    if (KeyCompare(AsNode(j)->key.p, AsNode(j)->key.len, kp, klen) < 0) {
        out->first = nullptr;
        out->second = y;
    } else {
        out->first = j;
        out->second = nullptr;
    }
    return out;
}

// 0x140633900: _Rb_tree::_M_get_insert_hint_unique_pos(pos, key).
RbPosPair* ValueMap_GetInsertHintUniquePos(RbPosPair* out, RbTree* t, RbNode* pos, const char* kp,
                                           std::uint64_t klen) {
    RbNode* hdr = &t->header;
    if (pos == hdr) {
        if (t->count != 0) {
            RbNode* rm = t->header.right;
            if (KeyCompare(AsNode(rm)->key.p, AsNode(rm)->key.len, kp, klen) < 0) {
                out->first = nullptr;
                out->second = rm;
                return out;
            }
        }
        return sub_1406337b0(out, t, kp, klen);
    }
    if (KeyCompare(kp, klen, AsNode(pos)->key.p, AsNode(pos)->key.len) < 0) {
        if (t->header.left == pos) {
            out->first = pos;
            out->second = pos;
            return out;
        }
        RbNode* before = sub_140aec1b0(pos);
        if (KeyCompare(AsNode(before)->key.p, AsNode(before)->key.len, kp, klen) < 0) {
            if (before->right == nullptr) {
                out->first = nullptr;
                out->second = before;
            } else {
                out->first = pos;
                out->second = pos;
            }
            return out;
        }
        return sub_1406337b0(out, t, kp, klen);
    }
    if (KeyCompare(AsNode(pos)->key.p, AsNode(pos)->key.len, kp, klen) < 0) {
        if (t->header.right == pos) {
            out->first = nullptr;
            out->second = pos;
            return out;
        }
        RbNode* after = sub_140aec260(pos);
        if (KeyCompare(kp, klen, AsNode(after)->key.p, AsNode(after)->key.len) < 0) {
            if (pos->right == nullptr) {
                out->first = nullptr;
                out->second = pos;
            } else {
                out->first = after;
                out->second = after;
            }
            return out;
        }
        return sub_1406337b0(out, t, kp, klen);
    }
    out->first = pos;
    out->second = nullptr;
    return out;
}

// 0x140633bd0: _Rb_tree::_M_copy<_Alloc_node>(x, p).
RbNode* ValueMap_Copy(const RbNode* xn, RbNode* p) {
    const StrValueNode* x = AsNode(xn);
    StrValueNode* top = static_cast<StrValueNode*>(sub_140af2030(0x78));
    top->key.p = top->key.buf;
    try {
        sub_1400883a0(&top->key, x->key.p, x->key.len);
        try {
            sub_140634010(&top->value, &x->value);
        } catch (...) {
            sub_140acf650(&top->key);
            throw;
        }
    } catch (...) {
        sub_140af1ff0(top, 0x78);
        throw;
    }
    std::int32_t color = x->base.color;
    const RbNode* xr = x->base.right;
    top->base.parent = p;
    top->base.right = nullptr;
    top->base.color = color;
    top->base.left = nullptr;
    try {
        if (xr != nullptr) top->base.right = sub_140633bd0(xr, &top->base);
        RbNode* pp = &top->base;
        const RbNode* xx = x->base.left;
        while (xx != nullptr) {
            StrValueNode* y = CloneNodeInline(AsNode(xx));
            std::int32_t c = xx->color;
            y->base.right = nullptr;
            y->base.left = nullptr;
            y->base.color = c;
            pp->left = &y->base;
            y->base.parent = pp;
            if (xx->right != nullptr) y->base.right = sub_140633bd0(xx->right, &y->base);
            xx = xx->left;
            pp = &y->base;
        }
    } catch (...) {
        sub_1406336a0(&top->base);
        throw;
    }
    return &top->base;
}

// 0x140634010: gt::lua::Value copy constructor.
void Value_Copy(Value* dst, const Value* src) {
    ValueCopyBody(dst, src);
}

// 0x1406348f0: std::map<std::string, Value, std::less<>>(initializer_list).
void ValueMap_FromInitList(RbTree* t, const StrValuePairList* il) {
    StrValuePair* it = il->data;
    StrValuePair* end = it + il->count;
    RbNode* hdr = &t->header;
    t->header.color = 0;
    t->header.parent = nullptr;
    t->header.left = hdr;
    t->header.right = hdr;
    t->count = 0;
    try {
        for (; it != end; ++it) {
            std::uint64_t klen = it->key.len;
            const char* kp = it->key.p;
            RbPosPair res;
            sub_140633900(&res, t, hdr, kp, klen);
            RbNode* parent = res.second;
            if (parent == nullptr) continue;
            bool insert_left = res.first != nullptr || parent == hdr;
            if (!insert_left)
                insert_left = KeyCompare(kp, klen, AsNode(parent)->key.p, AsNode(parent)->key.len) < 0;
            StrValueNode* n = static_cast<StrValueNode*>(sub_140af2030(0x78));
            n->key.p = n->key.buf;
            try {
                ConstructStrInline(&n->key, kp, klen);
                try {
                    ValueCopyBody(&n->value, &it->value);
                } catch (...) {
                    sub_140acf650(&n->key);
                    throw;
                }
            } catch (...) {
                sub_140af1ff0(n, 0x78);
                throw;
            }
            sub_140aecde0(insert_left, &n->base, parent, hdr);
            t->count += 1;
        }
    } catch (...) {
        sub_1406336a0(t->header.parent);
        throw;
    }
}

// 0x140634d40: gt::lua::Value(std::initializer_list<pair<const string, Value>>)
// (constructs the map alternative, index 6).
Value* Value_FromMapInitList(Value* v, const StrValuePairList* il) {
    StrValuePairList copy = *il;
    RbTree tmp;
    sub_1406348f0(&tmp, &copy);
    RbNode* hdr = &v->map.header;
    RbNode* root = tmp.header.parent;
    if (root != nullptr) {
        std::int32_t color = tmp.header.color;
        v->map.header.parent = root;
        v->map.header.left = tmp.header.left;
        v->map.header.color = color;
        v->map.header.right = tmp.header.right;
        root->parent = hdr;
        v->map.count = tmp.count;
        tmp.count = 0;
        tmp.header.right = &tmp.header;
        tmp.header.parent = nullptr;
        tmp.header.left = &tmp.header;
    } else {
        v->map.header.left = hdr;
        v->map.header.color = 0;
        v->map.header.parent = nullptr;
        v->map.header.right = hdr;
        v->map.count = 0;
    }
    v->index = 6;
    sub_1406336a0(nullptr);  // ~map() of the moved-from temporary (root known null)
    return v;
}

// 0x140634df0: dailycase native callback guard: throws std::runtime_error
// when native Lua is unavailable (state != 1, message from the last call
// frame) or the default call budget (0x40 calls) is exceeded.
void Dailycase_CheckNativeCall(DailycaseCtx** self) {
    DailycaseCtx* c = *self;
    void* exc;
    if (c->state_5f8 == 1) {
        if (c->calls_7d0 <= 0x40) return;
        exc = sub_140af2120(0x10);
        try {
            sub_140abd5c0(exc, GB_GP(const char, 0x140c92698));
        } catch (...) {
            sub_140af2410(exc);
            throw;
        }
    } else {
        exc = sub_140af2120(0x10);
        Rec40* end = (*self)->frames_end;
        RawStr msg;
        try {
            if ((*self)->frames_begin != end) {
                RawStr tmp;
                sub_140087fa0(&tmp, end[-1].a.p, end[-1].a.len, GB_GP(const char, 0x140c92691));
                try {
                    RawStr* r = sub_140ad0f30(&tmp, end[-1].b.p, end[-1].b.len);
                    sub_140ad27c0(&msg, r);
                } catch (...) {
                    sub_140acf650(&tmp);
                    throw;
                }
                try {
                    sub_140abd6b0(exc, &msg);
                } catch (...) {
                    sub_140acf650(&msg);
                    sub_140acf650(&tmp);
                    throw;
                }
                sub_140acf650(&msg);
                sub_140acf650(&tmp);
            } else {
                char alloc;
                sub_140075c40(&msg, GB_GP(const char, 0x140c92670), &alloc);
                try {
                    sub_140abd6b0(exc, &msg);
                } catch (...) {
                    sub_140acf650(&msg);
                    throw;
                }
                sub_140acf650(&msg);
            }
        } catch (...) {
            sub_140af2410(exc);
            throw;
        }
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

// 0x140634f70: std::string_view::starts_with(const char*) ({len, ptr} layout).
bool StringView_StartsWith(const std::uint64_t* sv, const char* s) {
    std::uint64_t n = std::strlen(s);
    if (sv[0] < n) return false;
    if (n == 0) return true;
    return std::memcmp(reinterpret_cast<const char*>(sv[1]), s, n) == 0;
}

// 0x140635020: std::make_unique<T>(const std::string&, std::string_view,
// const Block64&, std::function&&, const uint32_t&) where T (8 bytes) is
// constructed by 0x140933d40(obj, string, string, Block64, 1, function, u32).
void** MakeUniqueNative(void** out, const RawStr* name, const char* sp, std::uint64_t sn,
                        const Block64* blk, RawFunction* fn, const std::uint32_t* val) {
    void* obj = sub_140af2030(8);
    RawFunction f;
    f.manager = nullptr;
    f.invoker = nullptr;
    std::memset(f.functor, 0, sizeof f.functor);
    std::uint32_t v = *val;
    if (fn->manager != nullptr) {
        auto mgr = fn->manager;
        std::memcpy(f.functor, fn->functor, sizeof f.functor);
        f.manager = mgr;
        fn->manager = nullptr;
    }
    RawStr s1;
    RawStr s2;
    try {
        s1.p = s1.buf;
        ConstructStrInline(&s1, sp, sn);
        try {
            s2.p = s2.buf;
            ConstructStrInline(&s2, name->p, name->len);
            try {
                Block64 copy = *blk;
                sub_140933d40(obj, &s2, &s1, &copy, 1, &f, v);
            } catch (...) {
                sub_140acf650(&s2);
                throw;
            }
        } catch (...) {
            sub_140acf650(&s1);
            throw;
        }
    } catch (...) {
        DestroyFunction(&f);
        sub_140af1ff0(obj, 8);
        throw;
    }
    *out = obj;
    DisposeStr(&s2);
    DisposeStr(&s1);
    DestroyFunction(&f);
    return out;
}

}  // namespace gt::testharness

GB_HOOK(0x1406303a0, gt::testharness::Rec158Vec_Destroy)
GB_HOOK(0x1406323f0, gt::testharness::Path_Destroy)
GB_HOOK(0x140632440, gt::testharness::FunctionTriple_Destroy)
GB_HOOK(0x1406324a0, gt::testharness::FunctionTriple_Copy)
GB_HOOK(0x1406325f0, gt::testharness::FixtureLambdaManager_SvU64Value)
GB_HOOK(0x140632710, gt::testharness::FixtureLambdaManager_U64)
GB_HOOK(0x140632830, gt::testharness::FixtureLambdaManager_Void)
GB_HOOK(0x140632950, gt::testharness::Path_ConvertToWide)
GB_HOOK(0x140632db0, gt::testharness::Path_FromCStr)
GB_HOOK(0x140632e20, gt::testharness::StrValuePair_ConstructMove)
GB_HOOK(0x140633200, gt::testharness::Value_MoveStorage)
GB_HOOK(0x1406334d0, gt::testharness::StringView_Compare)
GB_HOOK(0x140633530, gt::testharness::ValueVec_Destroy)
GB_HOOK(0x140633600, gt::testharness::Value_Reset)
GB_HOOK(0x140633660, gt::testharness::StrValuePair_Destroy)
GB_HOOK(0x1406336a0, gt::testharness::ValueMap_Erase)
GB_HOOK(0x140633700, gt::testharness::StrValuePair_Destroy2)
GB_HOOK(0x1406337b0, gt::testharness::ValueMap_GetInsertUniquePos)
GB_HOOK(0x140633900, gt::testharness::ValueMap_GetInsertHintUniquePos)
GB_HOOK(0x140633bd0, gt::testharness::ValueMap_Copy)
GB_HOOK(0x140634010, gt::testharness::Value_Copy)
GB_HOOK(0x1406348f0, gt::testharness::ValueMap_FromInitList)
GB_HOOK(0x140634d40, gt::testharness::Value_FromMapInitList)
GB_HOOK(0x140634df0, gt::testharness::Dailycase_CheckNativeCall)
GB_HOOK(0x140634f70, gt::testharness::StringView_StartsWith)
GB_HOOK(0x140634fb0, gt::testharness::Path_FromCStr2)
GB_HOOK(0x140635020, gt::testharness::MakeUniqueNative)
