// Batch gt-0070 (index 69): gt-app functions 0x140125f30..0x14012f1c0
// (world / console / chat-log owner object), translated from the original
// disassembly (out/cache/text.dis, text/chunks/140125f30.asm) with the
// ida-full Hex-Rays output as a guide.
//
//   0x140129650, 0x14012a660, 0x14012aaa0  destructors of arrays of 10 / 9 / 22
//                     std::function objects (manager op 3, last slot first)
//   0x140129780       builds the 10-slot std::function array of 0x140129650:
//                     lambdas capturing one pointer; managers read from the
//                     .rdata table at 0x140bdb550, invokers by address
//   0x140129940       inline move-construction of six {u64, std::string, 16 B}
//                     records (stride 0x38); returns the SOURCE pointer in rax
//   0x14012a770       builds a local parser/visitor object (4 std::function,
//                     std::map, std::function capturing &{0, self+0xf80},
//                     std::map, 3 std::function), runs 0x140754f10 on it and
//                     destroys it inline (landing pad: 0x14002e8e0)
//   0x14012ad30       console AddLine: keeps the first 4095 characters in the
//                     line vector at +0xb28, wraps the last line with the
//                     colour codes "`o" / "``" and sends it as Variant to the
//                     "AddLine" function of the entity at +0xa98
//   0x14012d0d0       rebuilds the text entities from a copy of the
//                     vector<pair<string,string>> at +0x3278
//
// std::string objects are handled as raw libstdc++ storage (RawString) and
// the original out-of-line string members are called, exactly as the binary
// does.  Landing pads are reproduced with RAII guards in the same order.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                                  // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                          // operator delete(void*, size_t)
void* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
void sub_140ad2260(void* str, std::uint64_t n);                           // string::reserve
void* sub_140ad2390(void* str, const char* p, std::uint64_t n);           // string::_M_append
void sub_140ad2440(void* dst, const void* src);                           // string::_M_assign
void sub_140acf650(void* str);                                            // string::_M_dispose
[[noreturn]] void sub_140b99a30(const char* what);                        // std::__throw_length_error

// original code
std::uint32_t sub_140754f10(void* src, void* visitor);
void sub_14009cac0(void* node);   // _Rb_tree::_M_erase (map at visitor+0xd8)
void sub_14009c910(void* node);   // _Rb_tree::_M_erase (map at visitor+0x88)
void sub_14002e8e0(void* visitor);  // visitor destructor (landing pad of 0x14012a770)
void sub_14015d8b0(void* vec, void* str);
void sub_140627e00(void* variant, void* str);   // Variant::Set(std::string)
void sub_140622750(void* variant);              // Variant destructor
void sub_140088ca0(void* sig, void* variant);   // onChanged signal
void* sub_1405cff00(void* functions, void* name);  // GetFunction
void sub_14008d190(void* sig, void* list);      // FunctionObject signal call
void* sub_140128e40(void* self, void* a, void* b, float f);
void sub_1400883a0(void* str, const char* p, std::uint64_t n);
void sub_140160450(void* vec, void* a, void* b);
char* sub_140008d50();
void sub_1405faaa0(void* out, void* obj);
void sub_14012b3a0(void* self, std::uint8_t flag);
void sub_1405fab70(void* obj, void* vec2);
void sub_1405f1340(void* obj);
void sub_140153bf0(void* self, float y);
void sub_140085910(void* vec);       // vector<pair<string,string>> destructor
void sub_140b6f2ca(void* guard);     // _UninitDestroyGuard destructor

// lambda invokers (original)
void sub_140168140();
void sub_14016a8a0();
void sub_140169880();
void sub_140170f20();
void sub_14016a960();
void sub_14016a9a0();
void sub_14016a9f0();
void sub_1401682f0();
void sub_1401683d0();
void sub_14016aa40();
void sub_1401686c0();
}

namespace gt::world {
namespace {

using gt::enet::RawStdFunction;
using gt::enet::RawString;

inline void DestroyFunction(RawStdFunction* f) {
    if (f->manager != nullptr) f->manager(f, f, 3);
}

inline void DestroyFunctionArray(RawStdFunction* a, int n) {
    for (int i = n - 1; i >= 0; --i) DestroyFunction(&a[i]);
}

inline void DisposeString(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

inline void InitEmpty(RawString* s) {
    s->p = s->buf;
    s->buf[0] = 0;
    s->n = 0;
}

// Proton Variant (0x48 bytes): type, 24 data bytes, std::string, onChanged.
struct VariantRaw {
    std::int32_t type;
    std::uint8_t unknown_4[4];
    std::uint8_t data[24];
    RawString str;
    void* sig;
};
static_assert(offsetof(VariantRaw, data) == 0x8);
static_assert(offsetof(VariantRaw, str) == 0x20);
static_assert(offsetof(VariantRaw, sig) == 0x40);
static_assert(sizeof(VariantRaw) == 0x48);

inline void InitVariant(VariantRaw* v) {
    InitEmpty(&v->str);
    v->type = 0;
    v->sig = nullptr;
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x140129650 / 0x14012a660 / 0x14012aaa0: std::function array destructors.
void DestroyFunctions10(RawStdFunction* a) { DestroyFunctionArray(a, 10); }
void DestroyFunctions9(RawStdFunction* a) { DestroyFunctionArray(a, 9); }
void DestroyFunctions22(RawStdFunction* a) { DestroyFunctionArray(a, 22); }

// ---------------------------------------------------------------------------
// 0x140129780: fills the 10 std::function slots destroyed by 0x140129650.
// Slots 3, 6 and 8 hold capture-less lambdas (functor storage zeroed).
RawStdFunction* BuildFunctions10(RawStdFunction* out, void* capture) {
    using Inv = void (*)();
    static constexpr struct {
        std::uint64_t manager_va;  // .rdata slot holding the manager pointer
        bool captures;
    } kSlots[10] = {
        {0x140bdb550, true},  {0x140bdb558, true},  {0x140bdb560, true},
        {0x140bdb568, false}, {0x140bdb570, true},  {0x140bdb578, true},
        {0x140bdb580, false}, {0x140bdb588, true},  {0x140bdb590, false},
        {0x140bdb598, true},
    };
    Inv invokers[10] = {sub_140168140, sub_14016a8a0, sub_140169880, sub_140170f20,
                        sub_14016a960, sub_14016a9a0, sub_14016a9f0, sub_1401682f0,
                        sub_1401683d0, sub_14016aa40};
    for (int i = 0; i < 10; ++i) {
        out[i].storage[0] = kSlots[i].captures ? reinterpret_cast<std::uint64_t>(capture) : 0;
        out[i].storage[1] = 0;
        out[i].manager = GB_G(gt::enet::StdFunctionManager, kSlots[i].manager_va);
        out[i].invoker = reinterpret_cast<void*>(invokers[i]);
    }
    return out;
}

// ---------------------------------------------------------------------------
// 0x140129940: move-construct six records {u64, std::string, 16 bytes}.
namespace {
struct StringRecord {
    std::uint64_t key;      // +0x00
    RawString str;          // +0x08
    std::uint8_t tail[16];  // +0x28
};
static_assert(offsetof(StringRecord, str) == 0x8);
static_assert(offsetof(StringRecord, tail) == 0x28);
static_assert(sizeof(StringRecord) == 0x38);
}  // namespace

StringRecord* MoveStringRecords6(StringRecord* dst, StringRecord* src) {
    for (int i = 0; i < 6; ++i) {
        StringRecord* d = &dst[i];
        StringRecord* s = &src[i];
        d->key = s->key;
        d->str.p = d->str.buf;
        if (s->str.p != s->str.buf) {
            d->str.p = s->str.p;
            d->str.cap = s->str.cap;
        } else {
            std::memcpy(d->str.buf, s->str.buf, static_cast<std::uint32_t>(s->str.n + 1));
        }
        d->str.n = s->str.n;
        s->str.p = s->str.buf;
        s->str.n = 0;
        s->str.buf[0] = 0;
        std::memcpy(d->tail, s->tail, 16);
    }
    return src;
}

// ---------------------------------------------------------------------------
// 0x14012a770: run 0x140754f10 with a freshly built visitor object.
namespace {
struct RbHeader {
    std::int32_t color;  // +0x00
    std::uint8_t unknown_4[4];
    void* parent;        // +0x08 root
    void* left;          // +0x10
    void* right;         // +0x18
    std::uint64_t count; // +0x20
};
static_assert(sizeof(RbHeader) == 0x28);

struct alignas(16) Visitor {
    RawStdFunction f0, f1, f2, f3;  // +0x00
    std::uint8_t unknown_80[8];     // +0x80 (empty comparator, not written)
    RbHeader map0;                  // +0x88
    RawStdFunction f4;              // +0xb0
    std::uint8_t unknown_d0[8];     // +0xd0
    RbHeader map1;                  // +0xd8
    RawStdFunction f5, f6, f7;      // +0x100
};
static_assert(offsetof(Visitor, map0) == 0x88);
static_assert(offsetof(Visitor, f4) == 0xb0);
static_assert(offsetof(Visitor, map1) == 0xd8);
static_assert(offsetof(Visitor, f5) == 0x100);
static_assert(sizeof(Visitor) == 0x160);

struct VisitorGuard {
    Visitor* v;
    bool armed = true;
    ~VisitorGuard() {
        if (armed) sub_14002e8e0(v);
    }
};

void ZeroFunction(RawStdFunction* f) {
    f->storage[0] = 0;
    f->storage[1] = 0;
    f->manager = nullptr;
    f->invoker = nullptr;
}

void InitRb(RbHeader* h) {
    h->color = 0;
    h->parent = nullptr;
    h->left = h;
    h->right = h;
    h->count = 0;
}
}  // namespace

std::uint32_t RunVisitor(char* self, void* src) {
    alignas(16) std::uint64_t capture[2];
    capture[0] = 0;
    capture[1] = reinterpret_cast<std::uint64_t>(self + 0xf80);
    Visitor v;
    ZeroFunction(&v.f0);
    ZeroFunction(&v.f1);
    ZeroFunction(&v.f2);
    ZeroFunction(&v.f3);
    InitRb(&v.map0);
    v.f4.storage[0] = reinterpret_cast<std::uint64_t>(capture);
    v.f4.storage[1] = 0;
    v.f4.manager = GB_G(gt::enet::StdFunctionManager, 0x140bdb5a0);
    v.f4.invoker = reinterpret_cast<void*>(sub_1401686c0);
    InitRb(&v.map1);
    ZeroFunction(&v.f5);
    ZeroFunction(&v.f6);
    ZeroFunction(&v.f7);

    std::uint32_t r;
    {
        VisitorGuard g{&v};
        r = sub_140754f10(src, &v);
        g.armed = false;
    }
    DestroyFunction(&v.f7);
    DestroyFunction(&v.f6);
    DestroyFunction(&v.f5);
    for (char* n = static_cast<char*>(v.map1.parent); n != nullptr;) {
        sub_14009cac0(GB_FIELD(void*, n, 0x18));
        char* left = GB_FIELD(char*, n, 0x10);
        sub_140af1ff0(n, 0x30);
        n = left;
    }
    DestroyFunction(&v.f4);
    for (char* n = static_cast<char*>(v.map0.parent); n != nullptr;) {
        sub_14009c910(GB_FIELD(void*, n, 0x18));
        char* left = GB_FIELD(char*, n, 0x10);
        sub_140af1ff0(n, 0x30);
        n = left;
    }
    DestroyFunction(&v.f3);
    DestroyFunction(&v.f2);
    DestroyFunction(&v.f1);
    DestroyFunction(&v.f0);
    return r;
}

// ---------------------------------------------------------------------------
// 0x14012ad30: console AddLine.
namespace {
struct StrDispose {
    RawString* s;
    bool armed = true;
    ~StrDispose() {
        if (armed) sub_140acf650(s);
    }
};
struct VariantDtor {
    VariantRaw* v;
    bool armed = true;
    ~VariantDtor() {
        if (armed) sub_140622750(v);
    }
};
struct VariantListDtor {
    VariantRaw* list;
    bool armed = true;
    ~VariantListDtor() {
        if (armed)
            for (int i = 7; i >= 0; --i) sub_140622750(&list[i]);
    }
};
}  // namespace

void ConsoleAddLine(char* self, const RawString* text) {
    {
        RawStdFunction* cb = reinterpret_cast<RawStdFunction*>(self + 0x30);
        if (cb->manager != nullptr)
            reinterpret_cast<void (*)(void*)>(cb->invoker)(cb);
    }
    if (GB_FIELD(void*, self, 0xa98) == nullptr) return;

    // std::string line(text->data(), min(text->size(), 4095));
    {
        std::uint64_t len = text->n;
        const char* p = text->p;
        std::uint64_t n = len <= 0xfff ? len : 0xfff;
        RawString line;
        line.p = line.buf;
        std::uint64_t cap = n;
        char* d;
        if (len > 0xf) {
            d = static_cast<char*>(sub_140ad2550(&line, &cap, 0));
            line.p = d;
            line.cap = cap;
            std::memcpy(d, p, n);
            len = cap;
        } else if (len == 1) {
            line.buf[0] = p[0];
            d = line.buf;
        } else if (len == 0) {
            d = line.buf;
        } else {
            std::memcpy(line.buf, p, n);
            len = cap;
            d = line.p;
        }
        d[len] = 0;
        line.n = len;
        {
            StrDispose g{&line};
            sub_14015d8b0(self + 0xb28, &line);
            g.armed = false;
        }
        DisposeString(&line);
    }

    char* end = GB_FIELD(char*, self, 0xb30);
    std::uint64_t last_len = GB_FIELD(std::uint64_t, end, -0x18);
    const char* last_p = GB_FIELD(const char*, end, -0x20);
    const char* append_err = GB_GP(const char, 0x140bdaaa0);

    alignas(16) VariantRaw list[8];
    RawString wrapped;
    RawString colored;
    InitEmpty(&colored);
    {
        StrDispose g_colored{&colored};
        sub_140ad2260(&colored, last_len + 2);
        if (colored.n - 0x7ffffffffffffffdull <= 1) sub_140b99a30(append_err);
        sub_140ad2390(&colored, GB_GP(const char, 0x140bdaae4), 2);
        if (0x7ffffffffffffffeull - colored.n < last_len) sub_140b99a30(append_err);
        sub_140ad2390(&colored, last_p, last_len);
        if (colored.n - 0x7ffffffffffffffdull <= 1) sub_140b99a30(append_err);
        RawString* r = static_cast<RawString*>(sub_140ad2390(&colored, GB_GP(const char, 0x140bdaae7), 2));

        // std::string wrapped(std::move(*r));
        wrapped.p = wrapped.buf;
        std::uint64_t rn;
        if (r->p == r->buf) {
            rn = r->n;
            std::uint32_t cnt = static_cast<std::uint32_t>(rn + 1) & 0x3f;
            for (std::uint32_t i = 0; i < cnt; ++i) wrapped.buf[i] = r->buf[i];
            rn = r->n;
        } else {
            wrapped.p = r->p;
            wrapped.cap = r->cap;
            rn = r->n;
        }
        r->p = r->buf;
        r->buf[0] = 0;
        r->n = 0;
        wrapped.n = rn;

        StrDispose g_wrapped{&wrapped};
        VariantRaw tmp;
        InitEmpty(&tmp.str);
        tmp.type = 0;
        tmp.sig = nullptr;
        {
            StrDispose g_tmpstr{&tmp.str};
            sub_140627e00(&tmp, &wrapped);
            g_tmpstr.armed = false;
        }
        {
            VariantDtor g_tmp{&tmp};
            for (int i = 0; i < 8; ++i) InitVariant(&list[i]);
            VariantListDtor g_list{list};
            list[0].type = tmp.type;
            std::memcpy(list[0].data, tmp.data, 24);
            sub_140ad2440(&list[0].str, &tmp.str);
            if (list[0].sig != nullptr) sub_140088ca0(GB_FIELD(void*, list[0].sig, 8), &list[0]);
            g_list.armed = false;
            g_tmp.armed = false;
        }
        sub_140622750(&tmp);
        g_wrapped.armed = false;
        g_colored.armed = false;
    }
    DisposeString(&wrapped);
    DisposeString(&colored);

    {
        VariantListDtor g_list{list};
        char* ent = GB_FIELD(char*, self, 0xa98);
        RawString name;
        name.p = name.buf;
        std::memcpy(name.buf, "AddLine", 8);
        name.n = 7;
        {
            StrDispose g_name{&name};
            char* fn = static_cast<char*>(sub_1405cff00(ent + 0x40, &name));
            sub_14008d190(GB_FIELD(void*, fn, 0x18), list);
            g_name.armed = false;
        }
        DisposeString(&name);
        g_list.armed = false;
    }
    for (int i = 7; i >= 0; --i) sub_140622750(&list[i]);
}

// ---------------------------------------------------------------------------
// 0x14012d0d0: re-create the text entities from a copy of the line pairs.
namespace {
struct StrPair {
    RawString first;   // +0x00
    RawString second;  // +0x20
};
static_assert(sizeof(StrPair) == 0x40);

struct PairVec {
    StrPair* begin;
    StrPair* end;
    StrPair* cap;
};

struct UninitGuard {
    StrPair* first;
    StrPair** cur;
};

void CopyString(RawString* d, const RawString* s) {
    d->p = d->buf;
    const char* sp = s->p;
    std::uint64_t n = s->n;
    char* p = d->buf;
    if (n > 0xf) {
        p = static_cast<char*>(sub_140ad2550(d, &n, 0));
        d->p = p;
        d->cap = n;
    }
    if (n == 0)
        p[0] = sp[0];
    else
        std::memcpy(p, sp, n + 1);
    d->n = n;
}

void DestroyPair(StrPair* e) {
    DisposeString(&e->second);
    DisposeString(&e->first);
}

// Landing pads: during the copy (phase 0) the partially built element's first
// string, the constructed range and the buffer; afterwards (phase 1) the whole
// copied vector (0x140085910).
struct CopyGuard {
    PairVec vec;
    StrPair* cur;
    RawString* partial = nullptr;
    std::uint64_t bytes;
    int phase = 0;
    bool armed = true;
    ~CopyGuard() {
        if (!armed) return;
        if (phase == 0) {
            if (partial != nullptr) sub_140acf650(partial);
            UninitGuard ug{vec.begin, &cur};
            sub_140b6f2ca(&ug);
            if (vec.begin != nullptr) sub_140af1ff0(vec.begin, bytes);
        } else {
            sub_140085910(&vec);
        }
    }
};

struct PushGuard {
    RawString* s;
    bool armed = true;
    ~PushGuard() {
        if (armed) sub_140acf650(s);
    }
};
}  // namespace

void RebuildTextEntities(char* self) {
    if (GB_FIELD(void*, self, 0xa38) == nullptr && GB_FIELD(void*, self, 0xa40) == nullptr) return;
    if (GB_FIELD(std::uint8_t, self, 0x32a2) != 0) return;

    StrPair* src_end = GB_FIELD(StrPair*, self, 0x3280);
    StrPair* src = GB_FIELD(StrPair*, self, 0x3278);
    std::uint64_t bytes = reinterpret_cast<char*>(src_end) - reinterpret_cast<char*>(src);
    StrPair* buf = nullptr;
    if (bytes != 0) buf = static_cast<StrPair*>(sub_140af2030(bytes));

    CopyGuard g;
    g.vec.begin = buf;
    g.vec.cap = reinterpret_cast<StrPair*>(reinterpret_cast<char*>(buf) + bytes);
    g.cur = buf;
    g.bytes = bytes;
    for (; src != src_end; ++src) {
        StrPair* d = g.cur;
        CopyString(&d->first, &src->first);
        g.partial = &d->first;
        CopyString(&d->second, &src->second);
        g.partial = nullptr;
        g.cur = d + 1;
    }
    StrPair* cur = g.cur;
    g.vec.end = cur;
    g.phase = 1;

    std::uint32_t y_bits = 0;
    if (GB_FIELD(void*, self, 0xa40) != nullptr) {
        void* obj = GB_FIELD(void*, self, 0xa90);
        if (obj != nullptr) {
            alignas(16) std::uint32_t out[4];
            sub_1405faaa0(out, obj);
            y_bits = out[1];
        }
    }
    std::uint8_t saved_flag = GB_FIELD(std::uint8_t, self, 0xaa0);
    float saved_f = GB_FIELD(float, self, 0xaa4);
    sub_14012b3a0(self, 0);

    if (GB_FIELD(std::uint8_t, self, 0x3178) != 0) {
        alignas(8) float v[2];
        v[0] = static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0));
        reinterpret_cast<std::uint32_t*>(v)[1] = 0;
        sub_1405fab70(GB_FIELD(void*, self, 0xa38), v);
        sub_1405f1340(GB_FIELD(void*, self, 0xa38));
        float y;
        std::memcpy(&y, &y_bits, 4);
        sub_140153bf0(self, y);
    } else {
        for (StrPair* e = buf; e != cur; ++e) {
            if (GB_FIELD(void*, self, 0xa38) == nullptr) break;
            if (GB_FIELD(std::uint8_t, self, 0x3178) != 0) continue;
            if (GB_FIELD(std::uint8_t, self, 0x32a2) != 0) continue;
            sub_140128e40(self, e, &e->second, GB_G(float, 0x140bdb600));
            StrPair* dst = GB_FIELD(StrPair*, self, 0x3280);
            if (dst == GB_FIELD(StrPair*, self, 0x3288)) {
                sub_140160450(self + 0x3278, e, &e->second);
            } else {
                dst->first.p = dst->first.buf;
                sub_1400883a0(&dst->first, e->first.p, e->first.n);
                dst->second.p = dst->second.buf;
                {
                    PushGuard pg{&dst->first};
                    sub_1400883a0(&dst->second, e->second.p, e->second.n);
                    pg.armed = false;
                }
                GB_FIELD(char*, self, 0x3280) += 0x40;
            }
            std::int32_t value;
            if (GB_FIELD(std::uint8_t, sub_140008d50(), 0x1e4) != 0)
                value = GB_FIELD(std::int32_t, sub_140008d50(), 0x1cc);
            else
                value = GB_FIELD(std::int32_t, sub_140008d50(), 0x1d4);
            GB_FIELD(std::int32_t, self, 0x324c) = value;
        }
    }

    if (saved_flag != 0) {
        GB_FIELD(std::uint8_t, self, 0xaa0) = 1;
        GB_FIELD(float, self, 0xaa4) = saved_f;
        sub_140153bf0(self, 0.0f);
    }
    g.armed = false;
    for (StrPair* e = buf; e != cur; ++e) DestroyPair(e);
    if (buf != nullptr) sub_140af1ff0(buf, bytes);
}

}  // namespace gt::world

GB_HOOK(0x140129650, gt::world::DestroyFunctions10)
GB_HOOK(0x14012a660, gt::world::DestroyFunctions9)
GB_HOOK(0x14012aaa0, gt::world::DestroyFunctions22)
GB_HOOK(0x140129780, gt::world::BuildFunctions10)
GB_HOOK(0x140129940, gt::world::MoveStringRecords6)
GB_HOOK(0x14012a770, gt::world::RunVisitor)
GB_HOOK(0x14012ad30, gt::world::ConsoleAddLine)
GB_HOOK(0x14012d0d0, gt::world::RebuildTextEntities)
