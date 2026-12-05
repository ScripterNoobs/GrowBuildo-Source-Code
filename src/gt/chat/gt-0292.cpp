// Batch gt-0292 (work/batches.json index 291): 0x14042a600 .. 0x14042c920.
// App verify/command harness code: lambdas of App::VerifyCommandCallbacks()
// and App::VerifyCommandsLive() (typeinfo names of the std::function
// managers at 0x14042b010..0x14042b1d0), the native beta-switch callbacks,
// the "LIVE rx/say" console mirror (vector<string> at 0x140def340), the
// variant-argument packet builder used to inject OnSetBeta* calls, and the
// "Native battle network" self-test step.
//
// Translated from out/cache/text.dis (objdump of base.exe), Hex-Rays used as a
// hint only (it drops the variadic logger arguments and mislabels the global
// read by 0x14042a780: the binary reads 0x140d04a50).
//
// Not converted: 0x14042c920 (see manifest).
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_291_types.hpp"

using gt::enet::RawStdFunction;
using gt::enet::RawString;
using gt::batch291::ByteVec;
using gt::batch291::CallArg;
using gt::batch291::CallArgVec;
using gt::batch291::PacketBuilder;
using gt::batch291::RbNodeInt;
using gt::batch291::TeamFlag;

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2030(std::uint64_t size);                         // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
void sub_140acf650(void* str);                                   // string::_M_dispose
void sub_140ad2260(void* str, std::uint64_t n);                  // string::reserve
RawString* sub_140ad2390(void* str, const char* s, std::uint64_t n);  // string::_M_append
void sub_140ad2440(void* dst, const void* src);                  // string::_M_assign
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
void sub_140ad25d0(void* str, std::uint64_t pos, std::uint64_t len1, const char* s,
                   std::uint64_t len2);                          // string::_M_mutate
RawString* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t len1, const char* s,
                         std::uint64_t len2);                    // string::_M_replace
void sub_1400883a0(void* str, const char* src, std::uint64_t len);  // string::_M_construct<true>
std::uint64_t sub_140a3ac60(const RawString* s, const char* n, std::uint64_t pos,
                            std::uint64_t len);                  // string::find
[[noreturn]] void sub_140b99a30(const char* what);               // std::__throw_length_error
std::uint8_t sub_140a847f0(const void* self, const void* other); // std::type_info::operator==
void* sub_140aec260(void* node);                                 // _Rb_tree_increment

// imports (thunks / IAT of the original)
int memcmp(const void* a, const void* b, std::uint64_t n);
void* memcpy(void* d, const void* s, std::uint64_t n);
char* getenv(const char* name);
int fflush(void* f);
__declspec(dllimport) void* __acrt_iob_func(unsigned i);

// original code
void* sub_140008d50();                                           // App singleton
std::uint64_t sub_140305160(const char* fmt, ...);               // log printf
std::uint64_t sub_1405c0d60(const char* fmt, ...);               // failure log
void sub_14018e420(void* self);
void sub_14011d390(void* p, int flag);
void sub_1405d28f0(void* a1, std::int32_t a2, void* str, std::int32_t a4, std::int32_t a5);
void sub_14073e880(void* p, std::uint32_t v);                    // store u32
void sub_14009c050(void* vec, const void* first, const void* last);  // vector<u8>(first, last)
void sub_14016d9a0(void* vec, std::uint32_t byte);               // vector<u8> push_back (realloc)
void sub_14016d2e0(void* vec, std::uint64_t n);                  // vector<u8> append n zeros
void sub_14016d420(void* vec, void* pos, const void* first, const void* last);  // insert range
void sub_14073e980(void* out_vec, void* builder);                // serialise packet
void sub_14013ac10(void* p, void* vec);                          // send packet
void sub_140072850(void* game, std::uint32_t code);
void sub_14006b830(void* game, void* str);
void sub_14015d8b0(void* vec, RawString* s);                     // vector<string>::emplace_back(&&)
void sub_14008a470(void* vec, const void* str);                  // vector<string>::_M_realloc_append
std::uint32_t sub_14042b2c0(RawString* channel, RawString* text);  // LIVE rx mirror (this file)
std::uint64_t sub_140061ac0(void* game, float x, float y);
std::uint64_t sub_1405d3270(int phase, float x, float y, int finger);
std::uint8_t sub_140076850(void* p, const char* s);              // string == const char*
void sub_140075c40(void* str, const char* s, void* alloc);       // std::string(const char*, alloc)
bool sub_1401466a0(void* app, void* str);                        // send GAME_MESSAGE text
std::uint32_t sub_1405ccfa0(std::uint32_t a);
void sub_1405faaa0(void* out_xy, void* src);
void sub_14018e7f0(void* self, int mode);
bool sub_140089620(const RawString* a, const RawString* b);      // string ==
void sub_140411e90(TeamFlag* out, void* p, std::uint32_t id);
void sub_140834a30(std::uint32_t on, RawStdFunction* fns);

// lambda invokers referenced by 0x14042c250 (address only)
void sub_14042a510();
void sub_14042a500();
void sub_140428f60();
void sub_14042a540();
void sub_140431900();
void sub_140431ec0();
void sub_140432160();
void sub_14042a6e0();
void sub_14042a780();
}

namespace gt::chat {

namespace {

#define F(T, B, OFF) GB_FIELD(T, B, OFF)

// Inline libstdc++ string destructor (same check/delete as _M_dispose).
inline void DisposeInline(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

struct StrGuard {
    RawString* s;
    ~StrGuard() { DisposeInline(s); }
};

inline void InitSso(RawString* s, const char* lit, std::uint64_t n) {
    s->p = s->buf;
    for (std::uint64_t i = 0; i < n; ++i) s->buf[i] = lit[i];
    s->buf[n] = 0;
    s->n = n;
}

// Inline move constructor (GCC 16 copies (len+1)&0x3f SSO bytes).
inline void MoveConstruct(RawString* dst, RawString* src) {
    dst->p = dst->buf;
    if (src->p == src->buf) {
        std::uint32_t cnt = static_cast<std::uint32_t>(src->n + 1) & 0x3f;
        for (std::uint32_t i = 0; i < cnt; ++i) dst->buf[i] = src->buf[i];
    } else {
        dst->p = src->p;
        dst->cap = src->cap;
    }
    dst->n = src->n;
    src->p = src->buf;
    src->buf[0] = 0;
    src->n = 0;
}

// Inline copy constructor as emitted in 0x14042a780 / 0x14042ae80.
inline void CopyConstruct(RawString* dst, const RawString* src) {
    const char* sp = src->p;
    std::uint64_t n = src->n;
    dst->p = dst->buf;
    char* d = dst->buf;
    if (n > 0xf) {
        d = sub_140ad2550(dst, &n, 0);
        dst->p = d;
        dst->cap = n;
    }
    if (n == 0) {
        *d = *sp;
    } else if (n + 1 != 0) {
        memcpy(d, sp, n + 1);
    }
    dst->n = n;
}

// lower_bound on a map<int, ...> (header at `header`, root at header+8).
inline RbNodeInt* LowerBoundInt(char* header, RbNodeInt* root, std::int32_t key) {
    RbNodeInt* y = reinterpret_cast<RbNodeInt*>(header);
    RbNodeInt* x = root;
    while (x != nullptr) {
        if (key > x->key) {
            x = x->right;
        } else {
            y = x;
            x = x->left;
        }
    }
    return y;
}

inline int FlushStdout() { return fflush(__acrt_iob_func(1)); }

// vector<u8> push_back realloc path inlined in 0x14042a8a0.
inline void PushByteRealloc(ByteVec* v, std::uint8_t b) {
    std::uint8_t* old = v->begin;
    std::uint64_t len = static_cast<std::uint64_t>(v->end - old);
    if (len == 0x7fffffffffffffffull) sub_140b99a30(GB_GP(const char, 0x140c4e994));  // "vector::_M_realloc_append"
    std::uint64_t grow = len != 0 ? len : 1;
    std::uint64_t ncap = grow + len;
    if (ncap > 0x7fffffffffffffffull) ncap = 0x7fffffffffffffffull;
    std::uint8_t* p = static_cast<std::uint8_t*>(sub_140af2030(ncap));
    p[len] = b;
    if (len != 0) p = static_cast<std::uint8_t*>(memcpy(p, old, len));
    std::uint8_t* e = p + len + 1;
    if (old != nullptr) sub_140af1ff0(old, static_cast<std::uint64_t>(v->cap - old));
    v->begin = p;
    v->end = e;
    v->cap = p + ncap;
}

struct ByteVecGuard {
    ByteVec* v;
    ~ByteVecGuard() {
        if (v->begin != nullptr) sub_140af1ff0(v->begin, static_cast<std::uint64_t>(v->cap - v->begin));
    }
};

inline std::uint64_t ArgCount(const CallArgVec* a) {
    return static_cast<std::uint64_t>(
               static_cast<std::int64_t>(reinterpret_cast<char*>(a->end) - reinterpret_cast<char*>(a->begin)) >> 3) *
           0x6db6db6db6db6db7ull;
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x14042a600: predicate lambda. cap[0] = App, cap[1] = world object.  True
// when the app state (+0xe08) is 6, the object is ready (+0x18c), its id
// (+0x188) is non-negative, `name` is empty or equals the string at +0x48 and
// the id is present in the map<int, ...> at +0x148.
std::uint8_t BetaWorldReady(void** cap, const RawString* name) {
    if (F(std::int32_t, cap[0], 0xe08) != 6) return 0;
    char* obj = static_cast<char*>(cap[1]);
    std::uint8_t ready = F(std::uint8_t, obj, 0x18c);
    if (ready == 0) return ready;
    std::int32_t id = F(std::int32_t, obj, 0x188);
    if (id < 0) return 0;
    std::uint64_t n = name->n;
    if (n != 0) {
        if (n != F(std::uint64_t, obj, 0x50)) return 0;
        if (memcmp(F(char*, obj, 0x48), name->p, n) != 0) return 0;
    }
    RbNodeInt* root = F(RbNodeInt*, obj, 0x150);
    if (root == nullptr) return 0;
    char* header = obj + 0x148;
    RbNodeInt* it = LowerBoundInt(header, root, id);
    if (header == reinterpret_cast<char*>(it)) return 0;
    return id >= it->key;
}

// ---------------------------------------------------------------------------
// 0x14042a6e0: beta-switch callback. cap[0] = App.
std::uint64_t BetaSwitchCallback(void** cap) {
    char* app = static_cast<char*>(cap[0]);
    if (F(void*, app, 0x110a8) != nullptr && F(std::uint8_t, app, 0x1125c) == 0) {
        sub_14018e420(app + 0x11020);
        app = static_cast<char*>(cap[0]);
    }
    F(std::int32_t, app, 0xe08) = 3;
    sub_14011d390(app + 0xdaf8, 1);
    char* env = getenv(GB_GP(const char, 0x140c4e94e));  // "GT_VERIFY_BETA_SWITCH"
    if (env == nullptr) return 0;
    char* a = static_cast<char*>(cap[0]);
    std::uint32_t online = F(std::int32_t, a, 0xe08) == 3;
    return sub_140305160(GB_GP(const char, 0x140c4e968),  // "Native beta switch: a30=%u 878=%u online=%u"
                         static_cast<std::uint32_t>(F(std::uint8_t, a, 0xe5a0)),
                         static_cast<std::uint32_t>(F(std::uint8_t, a, 0xe5a1)), online);
}

// ---------------------------------------------------------------------------
// 0x14042a780: lambda(int, std::string const&, int, int): copies the string
// and forwards to 0x1405d28f0 with the object stored at 0x140d04a50.
void ForwardStringEvent(void* /*cap*/, const std::int32_t* a2, const RawString* text, const std::int32_t* a4,
                        const std::int32_t* a5) {
    std::int32_t v4 = *a4;
    std::int32_t v2 = *a2;
    std::int32_t v5 = *a5;
    RawString copy;
    CopyConstruct(&copy, text);
    StrGuard g{&copy};
    sub_1405d28f0(GB_G(void*, 0x140d04a50), v2, &copy, v4, v5);
}

// ---------------------------------------------------------------------------
// 0x14042a8a0: builds a variant-call packet (function name + argument list)
// and sends it through 0x14013ac10(target, bytes).
void SendVariantCall(void* target, const RawString* func, const CallArgVec* args) {
    PacketBuilder b;
    for (int i = 0; i < 0x30; ++i) b.header[i] = 0;
    for (int i = 0x30; i < 0x38; ++i) b.header[i] = 0;
    b.header_ptr = b.header;
    b.data.begin = nullptr;
    b.data.end = nullptr;
    b.data.cap = nullptr;
    b.header[0] = 1;
    ByteVecGuard dg{&b.data};
    sub_14073e880(b.header + 4, 0xffffffffu);
    sub_14073e880(b.header_ptr + 0x14, 0xffffffffu);
    std::uint8_t first[2];
    first[0] = static_cast<std::uint8_t>(ArgCount(args) + 1);
    sub_14009c050(&b.data, &first[0], &first[1]);
    if (b.data.end == b.data.cap) {
        sub_14016d9a0(&b.data, 0);
    } else {
        *b.data.end = 0;
        ++b.data.end;
    }
    if (b.data.end == b.data.cap) {
        sub_14016d9a0(&b.data, 2);
    } else {
        *b.data.end = 2;
        ++b.data.end;
    }
    {
        std::uint64_t off = static_cast<std::uint64_t>(b.data.end - b.data.begin);
        std::uint32_t len = static_cast<std::uint32_t>(func->n);
        sub_14016d2e0(&b.data, 4);
        sub_14073e880(b.data.begin + off, len);
        sub_14016d420(&b.data, b.data.end, func->p, func->p + func->n);
    }
    if (args->begin != args->end) {
        std::uint64_t i = 0;
        std::uint64_t pos = 0;
        do {
            std::uint8_t idx = static_cast<std::uint8_t>(i + 1);
            if (b.data.end == b.data.cap) {
                PushByteRealloc(&b.data, idx);
            } else {
                *b.data.end = idx;
                ++b.data.end;
            }
            CallArg* e = reinterpret_cast<CallArg*>(reinterpret_cast<char*>(args->begin) + pos);
            std::uint8_t kind = static_cast<std::uint8_t>(F(std::int32_t, e, 0x0));
            if (b.data.end == b.data.cap) {
                PushByteRealloc(&b.data, kind);
            } else {
                *b.data.end = kind;
                ++b.data.end;
            }
            e = reinterpret_cast<CallArg*>(reinterpret_cast<char*>(args->begin) + pos);
            if (F(std::int32_t, e, 0x0) == 2) {
                std::uint64_t off = static_cast<std::uint64_t>(b.data.end - b.data.begin);
                std::uint32_t len = static_cast<std::uint32_t>(e->str.n);
                sub_14016d2e0(&b.data, 4);
                F(std::uint32_t, b.data.begin, off) = len;
                sub_14016d420(&b.data, b.data.end, e->str.p, e->str.p + e->str.n);
            } else {
                std::uint64_t off = static_cast<std::uint64_t>(b.data.end - b.data.begin);
                std::uint32_t v = F(std::uint32_t, e, 0x28);
                sub_14016d2e0(&b.data, 4);
                F(std::uint32_t, b.data.begin, off) = v;
            }
            ++i;
            pos += 0x38;
        } while (i < ArgCount(args));
    }
    F(std::uint32_t, b.header_ptr, 0xc) = 8;
    F(std::uint32_t, b.header_ptr, 0x34) = static_cast<std::uint32_t>(b.data.end - b.data.begin);
    ByteVec out;
    sub_14073e980(&out, &b);
    ByteVecGuard og{&out};
    sub_14013ac10(target, &out);
}

// ---------------------------------------------------------------------------
// 0x14042ae00: true when any LIVE console line (vector<string> 0x140def340)
// at index >= start contains `needle`.
std::uint32_t LiveLogContains(const RawString* needle, std::uint64_t start) {
    for (;;) {
        char* b = GB_G(char*, 0x140def340);
        std::uint64_t cnt = static_cast<std::uint64_t>(static_cast<std::int64_t>(GB_G(char*, 0x140def348) - b) >> 5);
        if (start >= cnt) return 0;
        if (sub_140a3ac60(reinterpret_cast<RawString*>(b + (start << 5)), needle->p, 0, needle->n) !=
            0xffffffffffffffffull)
            return 1;
        ++start;
    }
}

// ---------------------------------------------------------------------------
// 0x14042ae70: stores the SDB reply text (string at 0x140def588).
void StoreSdbReply(void* /*cap*/, const RawString* text) {
    sub_140ad2440(GB_GP(void, 0x140def588), text);
}

// ---------------------------------------------------------------------------
// 0x14042ae80: std::vector<CallArg>(std::initializer_list<CallArg>).
namespace {
struct CallArgCtorGuard {
    CallArgVec* v;
    CallArg* first;
    CallArg** cur;
    bool armed = true;
    ~CallArgCtorGuard() {
        if (!armed) return;
        for (CallArg* p = first; p != *cur; ++p) sub_140acf650(&p->str);
        if (v->begin != nullptr)
            sub_140af1ff0(v->begin, static_cast<std::uint64_t>(reinterpret_cast<char*>(v->cap) -
                                                               reinterpret_cast<char*>(v->begin)));
    }
};
}  // namespace

void CallArgVecFromList(CallArgVec* self, const CallArg* const* list) {
    const CallArg* src = list[0];
    std::uint64_t count = reinterpret_cast<const std::uint64_t*>(list)[1];
    self->cap = nullptr;
    self->begin = nullptr;
    self->end = nullptr;
    CallArg* cur = nullptr;
    CallArgCtorGuard g{self, nullptr, &cur};
    if (count > 0x249249249249249ull)
        sub_140b99a30(GB_GP(const char, 0x140c4e9b0));  // "cannot create std::vector larger than max_size()"
    if (count == 0) {
        self->begin = nullptr;
        self->cap = nullptr;
        self->end = nullptr;
        g.armed = false;
        return;
    }
    std::uint64_t bytes = count * 0x38;
    CallArg* p = static_cast<CallArg*>(sub_140af2030(bytes));
    self->end = p;
    const CallArg* last = reinterpret_cast<const CallArg*>(reinterpret_cast<const char*>(src) + bytes);
    self->begin = p;
    self->cap = reinterpret_cast<CallArg*>(reinterpret_cast<char*>(p) + bytes);
    g.first = p;
    cur = p;
    do {
        cur->kind = src->kind;
        CopyConstruct(&cur->str, &src->str);
        for (int i = 0; i < 16; ++i) cur->value[i] = src->value[i];
        ++src;
        ++cur;
    } while (last != src);
    g.armed = false;
    self->end = cur;
}

// ---------------------------------------------------------------------------
// 0x14042b010..0x14042b1d0: std::function managers of empty lambdas.
namespace {
inline void EmptyLambdaManager(void* src, void** dest, std::uint32_t op, const void* ti) {
    if (op != 4) {
        if (op <= 1) return;
        if (op == 2) return;
        if (op == 3) {
            std::uint8_t eq = sub_140a847f0(*dest, ti);
            *dest = eq != 0 ? src : nullptr;
            return;
        }
    }
    *dest = const_cast<void*>(ti);
    F(std::uint16_t, dest, 0x8) = 0;
}
}  // namespace

// typeinfo for App::VerifyCommandCallbacks()::{lambda(std::string const&)#1}
void VerifyCommandCallbacksLambda1Manager(void* src, void** dest, std::uint32_t op) {
    EmptyLambdaManager(src, dest, op, GB_GP(const void, 0x140c52190));
}
// typeinfo for App::VerifyCommandsLive()::{lambda(int,std::string const&,int,bool)#1}
void VerifyCommandsLiveLambda1Manager(void* src, void** dest, std::uint32_t op) {
    EmptyLambdaManager(src, dest, op, GB_GP(const void, 0x140c52108));
}
// typeinfo for App::VerifyCommandsLive()::{lambda(std::string const&)#5}
void VerifyCommandsLiveLambda5Manager(void* src, void** dest, std::uint32_t op) {
    EmptyLambdaManager(src, dest, op, GB_GP(const void, 0x140c520f8));
}
// typeinfo for App::VerifyCommandsLive()::{lambda(std::string const&)#6}
void VerifyCommandsLiveLambda6Manager(void* src, void** dest, std::uint32_t op) {
    EmptyLambdaManager(src, dest, op, GB_GP(const void, 0x140c520e8));
}
// typeinfo at 0x140c520d8 (next VerifyCommandsLive lambda)
void VerifyCommandsLiveLambdaD8Manager(void* src, void** dest, std::uint32_t op) {
    EmptyLambdaManager(src, dest, op, GB_GP(const void, 0x140c520d8));
}

// ---------------------------------------------------------------------------
// 0x14042b240: "LIVE say" lambda. cap+8 = game.
int LiveSay(char* cap, RawString* text) {
    GB_G(std::int64_t, 0x140def330) =
        static_cast<std::int64_t>(GB_G(char*, 0x140def348) - GB_G(char*, 0x140def340)) >> 5;
    sub_140072850(F(void*, cap, 0x8), 13);
    sub_14006b830(F(void*, cap, 0x8), text);
    sub_140072850(F(void*, cap, 0x8), 13);
    sub_140305160(GB_GP(const char, 0x140c4e9e1), text->p);  // "LIVE say %s"
    return FlushStdout();
}

// ---------------------------------------------------------------------------
// 0x14042b2c0: appends "<channel>|<text>" to the LIVE console vector and
// prints "LIVE rx %s: %s".
int LiveRx(const RawString* channel, const RawString* text) {
    std::uint64_t clen = channel->n;
    const char* cp = channel->p;
    RawString s;
    s.p = s.buf;
    s.buf[0] = 0;
    s.n = 0;
    {
        StrGuard sg{&s};
        sub_140ad2260(&s, clen + 1);
        if (0x7ffffffffffffffeull - s.n < clen) sub_140b99a30(GB_GP(const char, 0x140c4e9ed));
        sub_140ad2390(&s, cp, clen);
        if (s.n == 0x7ffffffffffffffeull) sub_140b99a30(GB_GP(const char, 0x140c4e9ed));
        sub_140ad2390(&s, GB_GP(const char, 0x140c4ea02), 1);  // "|"
        std::uint64_t tlen = text->n;
        if (0x7ffffffffffffffeull - s.n < tlen) sub_140b99a30(GB_GP(const char, 0x140c4e9ed));
        RawString* r = sub_140ad2390(&s, text->p, tlen);
        RawString tmp;
        MoveConstruct(&tmp, r);
        StrGuard tg{&tmp};
        sub_14015d8b0(GB_GP(void, 0x140def340), &tmp);
    }
    sub_140305160(GB_GP(const char, 0x140c4ea04), channel->p, text->p);  // "LIVE rx %s: %s"
    return FlushStdout();
}

// ---------------------------------------------------------------------------
// 0x14042b4b0 / 0x14042b520: LIVE rx on channel "console" / "overlay".
void LiveRxConsole(void* /*cap*/, RawString* text) {
    RawString ch;
    InitSso(&ch, "console", 7);
    StrGuard g{&ch};
    sub_14042b2c0(&ch, text);
}

void LiveRxOverlay(void* /*cap*/, RawString* text) {
    RawString ch;
    InitSso(&ch, "overlay", 7);
    StrGuard g{&ch};
    sub_14042b2c0(&ch, text);
}

// ---------------------------------------------------------------------------
// 0x14042b590: dialog lambda: stores the dialog text (0x140def358) and
// mirrors its first 600 characters on channel "dialog".
void LiveRxDialog(void* /*cap*/, const RawString* text) {
    sub_140ad2440(GB_GP(void, 0x140def358), text);
    std::uint64_t len = text->n;
    const char* src = text->p;
    std::uint64_t n = len <= 0x258 ? len : 0x258;
    RawString part;
    part.p = part.buf;
    std::uint64_t cap = n;
    char* d;
    std::uint64_t outlen;
    if (len > 0xf) {
        d = sub_140ad2550(&part, &cap, 0);
        part.p = d;
        part.cap = cap;
        memcpy(d, src, n);
        outlen = cap;
        d = part.p;
    } else if (len == 1) {
        part.buf[0] = src[0];
        d = part.buf;
        outlen = len;
    } else if (len == 0) {
        d = part.buf;
        outlen = len;
    } else {
        memcpy(part.buf, src, n);
        outlen = cap;
        d = part.p;
    }
    d[outlen] = 0;
    part.n = outlen;
    StrGuard pg{&part};
    RawString ch;
    InitSso(&ch, "dialog", 6);
    StrGuard cg{&ch};
    sub_14042b2c0(&ch, &part);
}

// ---------------------------------------------------------------------------
// 0x14042b700: reply lambda: stores the text (0x140def378) and mirrors it on
// channel "reply".
void LiveRxReply(void* /*cap*/, RawString* text) {
    sub_140ad2440(GB_GP(void, 0x140def378), text);
    RawString ch;
    InitSso(&ch, "reply", 5);
    StrGuard g{&ch};
    sub_14042b2c0(&ch, text);
}

// ---------------------------------------------------------------------------
// 0x14042b780: bubble lambda(int id, std::string const& text): mirrors
// std::to_string(id) + "|" + text on channel "bubble".
void LiveRxBubble(void* /*cap*/, std::int32_t id, const RawString* text) {
    std::uint32_t uval = id < 0 ? 0u - static_cast<std::uint32_t>(id) : static_cast<std::uint32_t>(id);
    std::uint32_t neg = static_cast<std::uint32_t>(id) >> 31;
    std::uint32_t digits;
    std::uint32_t pos;  // index of the last digit
    if (uval <= 9) {
        digits = 1;
        pos = 0;
    } else {
        std::uint32_t v = uval;
        std::uint32_t i = 1;
        for (;;) {
            if (v <= 0x63) {
                digits = i + 1;
                break;
            }
            if (v <= 0x3e7) {
                digits = i + 2;
                ++i;
                break;
            }
            if (v <= 0x270f) {
                digits = i + 3;
                i += 2;
                break;
            }
            if (v <= 0x1869f) {
                digits = i + 4;
                i += 3;
                break;
            }
            v /= 10000u;
            i += 4;
        }
        pos = i;
    }
    std::uint64_t total = static_cast<std::uint64_t>(digits + neg);
    RawString num;
    num.buf[0] = 0;
    num.n = 0;
    num.p = num.buf;
    StrGuard ng{&num};
    sub_140ad2260(&num, total);
    char* out = num.p;
    out[0] = '-';
    out += neg;
    if (uval <= 9) {
        out[0] = static_cast<char>(uval + 0x30);
    } else {
        const char* table = GB_GP(const char, 0x140c52500);  // "000102..99"
        char pairs[201];
        for (int k = 0; k < 201; ++k) pairs[k] = table[k];
        std::uint32_t v = uval;
        bool two_left = true;
        if (v > 0x63) {
            std::uint32_t prev;
            do {
                std::uint32_t q = v / 100u;
                std::uint32_t r = (v - q * 100u) * 2u;
                prev = v;
                v = q;
                out[pos] = pairs[r + 1];
                out[pos - 1] = pairs[r];
                pos -= 2;
            } while (prev > 0x270f);
            two_left = prev > 0x3e7;
        }
        if (two_left) {
            out[0] = pairs[v * 2];
            out[1] = pairs[v * 2 + 1];
        } else {
            out[0] = static_cast<char>(v + 0x30);
        }
    }
    num.p[total] = 0;
    num.n = total;
    RawString* r1 = sub_140ad2390(&num, GB_GP(const char, 0x140c4ea02), 1);  // "|"
    RawString s1;
    MoveConstruct(&s1, r1);
    StrGuard g1{&s1};
    const char* tp = text->p;
    std::uint64_t tl = text->n;
    if (0x7ffffffffffffffeull - s1.n < tl) sub_140b99a30(GB_GP(const char, 0x140c4e9ed));  // "basic_string::append"
    RawString* r2 = sub_140ad2390(&s1, tp, tl);
    RawString s2;
    MoveConstruct(&s2, r2);
    StrGuard g2{&s2};
    RawString ch;
    InitSso(&ch, "bubble", 6);
    StrGuard g3{&ch};
    sub_14042b2c0(&ch, &s2);
}

// ---------------------------------------------------------------------------
// 0x14042bc60: tap lambda: cap[0] = App, xy = touch position.  Ignores
// negative coordinates (NaN passes, comiss/ja).
std::uint32_t InjectTap(void** cap, const float* xy) {
    if (0.0f > xy[0]) return 0;
    if (0.0f > xy[1]) return 0;
    sub_140061ac0(cap[0], xy[0], xy[1]);
    F(std::uint8_t, cap[0], 0x11448) = 0;
    sub_1405d3270(1, xy[0], xy[1], 0);
    return 1;
}

// ---------------------------------------------------------------------------
// 0x14042bcd0: one step of the "Native battle network" self-test.
// Returns 0 (keep running), 1 (PASS) or -1 (FAIL).
std::int32_t BattleNetworkVerifyStep(char* app) {
    const char* fail_fmt = GB_GP(const char, 0x140c4ea70);  // "Native battle network: FAIL %s"
    bool timeout;
    if (F(std::uint8_t, sub_140008d50(), 0x1e4) == 0)
        timeout = F(std::uint32_t, sub_140008d50(), 0x1d4) > 0xe678u;
    else
        timeout = F(std::uint32_t, sub_140008d50(), 0x1cc) > 0xe678u;
    if (timeout) {
        sub_1405c0d60(fail_fmt, GB_GP(const char, 0x140c4ea38));
        return -1;
    }
    std::int32_t state = F(std::int32_t, app, 0xe08);
    if (state == 5) {
        std::uint32_t r = sub_1405ccfa0(static_cast<std::uint8_t>(F(std::uint8_t, sub_140008d50(), 0x1e4) ^ 1));
        if (r <= 0x898) return 0;
        void* src = F(void*, app, 0x110a8);
        if (src == nullptr) return 0;
        if (F(std::uint8_t, app, 0x1125c) != 0) return 0;
        if (F(std::uint64_t, app, 0x11100) != F(std::uint64_t, app, 0x11108)) return 0;
        float xy[2];
        sub_1405faaa0(xy, src);
        float ax = __builtin_fabsf(xy[0]);
        if (GB_G(float, 0x140c525e0) > ax) sub_14018e7f0(app + 0x11020, 13);
        return 0;
    }
    if (state != 6) return 0;
    if (F(std::uint8_t, app, 0xedbc) == 0) return 0;
    std::int32_t id = F(std::int32_t, app, 0xedb8);
    if (id < 0) return 0;
    RbNodeInt* root = F(RbNodeInt*, app, 0xed80);
    if (root == nullptr) return 0;
    char* header = app + 0xed78;
    RbNodeInt* it = LowerBoundInt(header, root, id);
    if (header == reinterpret_cast<char*>(it)) return 0;
    if (id < it->key) return 0;

    if (sub_140076850(app + 0xec78, GB_GP(const char, 0x140c4ea8f)) == 0) {  // "BATTLEVERIFY"
        if (F(std::uint8_t, app, 0xddc) != 0) return 0;
        RawString msg;
        std::uint8_t alloc;
        sub_140075c40(&msg, GB_GP(const char, 0x140c4eaa0), &alloc);  // "action|join_request\nname|BATTLEVERIFY\n"
        bool ok;
        {
            struct Dispose {
                RawString* s;
                ~Dispose() { sub_140acf650(s); }
            } d{&msg};
            ok = sub_1401466a0(app + 0xdc00, &msg);
        }
        if (ok) {
            F(std::uint8_t, app, 0xddc) = 1;
            return 0;
        }
        sub_1405c0d60(fail_fmt, GB_GP(const char, 0x140c4eac7));  // "fixture join request failed"
        return -1;
    }

    if (F(std::uint8_t, app, 0xddd) == 0) {
        if (F(void*, app, 0xc298) == nullptr) return 0;
        if (F(void*, app, 0xe638) != nullptr) return 0;
        if (static_cast<std::uint32_t>(F(std::int32_t, app, 0x1cc) - F(std::int32_t, app, 0xd2f4)) <= 0x4afu) return 0;
        F(std::uint8_t, app, 0xddd) = 1;
        sub_140305160(GB_GP(const char, 0x140c4eae8));
        FlushStdout();
    }

    char* vend = F(char*, app, 0x2ce8);
    char* vbegin = F(char*, app, 0x2ce0);
    std::int32_t kind = F(std::int32_t, app, 0x2cd8);
    std::int64_t cnt = static_cast<std::int64_t>(vend - vbegin) >> 6;

    if (F(std::uint8_t, app, 0x2cfc) != 0) {
        RawString* bname = reinterpret_cast<RawString*>(app + 0x3108);
        if (sub_140076850(bname, GB_GP(const char, 0x140c4eb3d)) == 0 ||  // "ENet Battle"
            F(std::uint8_t, app, 0x2d04) != 2) {
            sub_1405c0d60(fail_fmt, GB_GP(const char, 0x140c4eb50));
            return -1;
        }
        if (vbegin == vend || kind != 2 || static_cast<std::int32_t>(cnt) != 6 ||
            !sub_140089620(reinterpret_cast<RawString*>(vbegin + 0x20), bname)) {
            sub_1405c0d60(fail_fmt, GB_GP(const char, 0x140c4eb78));
            return -1;
        }
        TeamFlag tf;
        sub_140411e90(&tf, app + 0x2220, F(std::uint32_t, app, 0xedb8));
        if (tf.team > 1 || tf.flag != 0xff) {
            sub_1405c0d60(fail_fmt, GB_GP(const char, 0x140c4ebb8));
            return -1;
        }
        if (F(std::uint8_t, app, 0xdde) == 0) {
            std::uint32_t n = F(std::uint32_t, app, 0xde0) + 1;
            F(std::uint8_t, app, 0xdde) = 1;
            F(std::uint32_t, app, 0xde0) = n;
            sub_140305160(GB_GP(const char, 0x140c4ebe8), n, tf.team);
            FlushStdout();
        }
    } else if (F(std::uint8_t, app, 0xdde) != 0) {
        if ((static_cast<std::uint32_t>(cnt) | static_cast<std::uint32_t>(kind)) != 0) {
            sub_1405c0d60(fail_fmt, GB_GP(const char, 0x140c4ec60));
            return -1;
        }
        char* node = F(char*, app, 0xed88);
        while (header != node) {
            TeamFlag tf;
            sub_140411e90(&tf, app + 0x2220, F(std::uint32_t, node, 0x20));
            if (tf.team != 0xff || tf.flag != 0xff) {
                sub_1405c0d60(fail_fmt, GB_GP(const char, 0x140c4ec80));
                return -1;
            }
            node = static_cast<char*>(sub_140aec260(node));
        }
        std::uint32_t n = F(std::uint32_t, app, 0xde4) + 1;
        F(std::uint8_t, app, 0xdde) = 0;
        F(std::uint32_t, app, 0xde4) = n;
        sub_140305160(GB_GP(const char, 0x140c4eca0), n);
        FlushStdout();
    }

    char* one_round = getenv(GB_GP(const char, 0x140c4ecea));  // "GT_VERIFY_BATTLE_ONE_ROUND"
    std::uint32_t starts = F(std::uint32_t, app, 0xde0);
    const char* suffix;
    if (one_round != nullptr) {
        if (starts == 0) return 0;
        if (F(std::uint32_t, app, 0xde4) == 0) return 0;
        suffix = GB_GP(const char, 0x140c4ea2d);  // "/cancel"
    } else {
        if (starts <= 1) return 0;
        if (F(std::uint32_t, app, 0xde4) <= 1) return 0;
        suffix = GB_GP(const char, 0x140c4ea13);  // "/automatic restart/cancel"
    }
    sub_140305160(GB_GP(const char, 0x140c4ed08), suffix);
    FlushStdout();
    return 1;
}

// ---------------------------------------------------------------------------
// 0x14042c250: toggles the beta mode flag (App+0xe5a0) and hands nine
// std::function callbacks to 0x140834a30.  `force` selects the variant at
// `req` (+0 state, +4 flag, +0x28 std::function invoked with req).
namespace {
struct FnArrayGuard {
    RawStdFunction* f;
    ~FnArrayGuard() {
        for (int i = 8; i >= 0; --i) {
            if (f[i].manager != nullptr) f[i].manager(&f[i], &f[i], 3);
        }
    }
};
}  // namespace

void ToggleBetaMode(char* app, std::uint8_t force, char* req) {
    RawStdFunction fns[9];
    fns[0].storage[0] = reinterpret_cast<std::uint64_t>(app);
    fns[0].storage[1] = 0;
    fns[0].manager = GB_G(gt::enet::StdFunctionManager, 0x140c525f0);
    fns[0].invoker = reinterpret_cast<void*>(&sub_14042a510);
    fns[1].storage[0] = reinterpret_cast<std::uint64_t>(app);
    fns[1].storage[1] = 0;
    fns[1].manager = GB_G(gt::enet::StdFunctionManager, 0x140c525f8);
    fns[1].invoker = reinterpret_cast<void*>(&sub_14042a500);
    fns[2].storage[0] = 0;
    fns[2].storage[1] = 0;
    fns[2].manager = GB_G(gt::enet::StdFunctionManager, 0x140c52600);
    fns[2].invoker = reinterpret_cast<void*>(&sub_140428f60);
    fns[3].storage[0] = reinterpret_cast<std::uint64_t>(app);
    fns[3].storage[1] = 0;
    fns[3].manager = GB_G(gt::enet::StdFunctionManager, 0x140c52608);
    fns[3].invoker = reinterpret_cast<void*>(&sub_14042a540);
    fns[4].storage[0] = reinterpret_cast<std::uint64_t>(app);
    fns[4].storage[1] = 0;
    fns[4].manager = GB_G(gt::enet::StdFunctionManager, 0x140c52610);
    fns[4].invoker = reinterpret_cast<void*>(&sub_140431900);
    fns[5].storage[0] = reinterpret_cast<std::uint64_t>(app);
    fns[5].storage[1] = 0;
    fns[5].manager = GB_G(gt::enet::StdFunctionManager, 0x140c52618);
    fns[5].invoker = reinterpret_cast<void*>(&sub_140431ec0);
    fns[6].storage[0] = reinterpret_cast<std::uint64_t>(app);
    fns[6].storage[1] = 0;
    fns[6].manager = GB_G(gt::enet::StdFunctionManager, 0x140c52620);
    fns[6].invoker = reinterpret_cast<void*>(&sub_140432160);
    fns[7].storage[0] = reinterpret_cast<std::uint64_t>(app);
    fns[7].storage[1] = 0;
    fns[7].manager = GB_G(gt::enet::StdFunctionManager, 0x140c52628);
    fns[7].invoker = reinterpret_cast<void*>(&sub_14042a6e0);
    fns[8].storage[0] = 0;
    fns[8].storage[1] = 0;
    fns[8].manager = GB_G(gt::enet::StdFunctionManager, 0x140c52630);
    fns[8].invoker = reinterpret_cast<void*>(&sub_14042a780);
    FnArrayGuard guard{fns};

    std::uint8_t on;
    if (force != 0) {
        if (F(std::int32_t, req, 0x0) == 0) {
            F(std::uint64_t, req, 0x0) = 9;
            if (F(void*, req, 0x38) == nullptr) {
                on = 0;
                goto store;
            }
            using ReqInvoker = void (*)(void*, void*);
            F(ReqInvoker, req, 0x40)(req + 0x28, req);
        }
        on = F(std::int32_t, req, 0x4) != 0;
    } else {
        on = F(std::uint8_t, app, 0xe5a0) ^ 1;
    }
store:
    F(std::uint8_t, app, 0xe5a0) = on;
    sub_140834a30(on, fns);
}

// ---------------------------------------------------------------------------
// 0x14042c6c0: console lambda: strips "`x" colour codes, prefixes
// "console|", appends to the LIVE vector at 0x140def430, raises the
// BATTLE ALERT flag (0x140def425) and prints "LIVE rx %s".
void LiveRxConsoleStripped(void* /*cap*/, const RawString* text) {
    RawString s;
    s.buf[0] = 0;
    s.p = s.buf;
    s.n = 0;
    StrGuard sg{&s};
    std::uint64_t len = text->n;
    if (len != 0) {
        std::uint64_t i = 0;
        do {
            char c = text->p[i];
            if (c == 0x60) {
                i += 2;
                continue;
            }
            std::uint64_t n = s.n;
            std::uint64_t cap = s.p != s.buf ? s.cap : 0xf;
            if (cap < n + 1) sub_140ad25d0(&s, n, 0, nullptr, 1);
            s.p[n] = c;
            ++i;
            s.p[n + 1] = 0;
            len = text->n;
            s.n = n + 1;
        } while (i < len);
    }
    RawString* r = sub_140acf670(&s, 0, 0, GB_GP(const char, 0x140c4ed78), 8);  // "console|"
    RawString tmp;
    MoveConstruct(&tmp, r);
    StrGuard tg{&tmp};
    RawString* end = GB_G(RawString*, 0x140def438);
    if (end == GB_G(RawString*, 0x140def440)) {
        sub_14008a470(GB_GP(void, 0x140def430), &tmp);
    } else {
        end->p = end->buf;
        sub_1400883a0(end, tmp.p, tmp.n);
        GB_G(char*, 0x140def438) += 0x20;
    }
    if (sub_140a3ac60(&tmp, GB_GP(const char, 0x140c4ed81), 0, 12) != 0xffffffffffffffffull)  // "BATTLE ALERT"
        GB_G(std::uint8_t, 0x140def425) = 1;
    sub_140305160(GB_GP(const char, 0x140c4ed8e), tmp.p);  // "LIVE rx %s"
    FlushStdout();
}

}  // namespace gt::chat

GB_HOOK(0x14042a600, gt::chat::BetaWorldReady)
GB_HOOK(0x14042a6e0, gt::chat::BetaSwitchCallback)
GB_HOOK(0x14042a780, gt::chat::ForwardStringEvent)
GB_HOOK(0x14042a8a0, gt::chat::SendVariantCall)
GB_HOOK(0x14042ae00, gt::chat::LiveLogContains)
GB_HOOK(0x14042ae70, gt::chat::StoreSdbReply)
GB_HOOK(0x14042ae80, gt::chat::CallArgVecFromList)
GB_HOOK(0x14042b010, gt::chat::VerifyCommandCallbacksLambda1Manager)
GB_HOOK(0x14042b080, gt::chat::VerifyCommandsLiveLambda1Manager)
GB_HOOK(0x14042b0f0, gt::chat::VerifyCommandsLiveLambda5Manager)
GB_HOOK(0x14042b160, gt::chat::VerifyCommandsLiveLambda6Manager)
GB_HOOK(0x14042b1d0, gt::chat::VerifyCommandsLiveLambdaD8Manager)
GB_HOOK(0x14042b240, gt::chat::LiveSay)
GB_HOOK(0x14042b2c0, gt::chat::LiveRx)
GB_HOOK(0x14042b4b0, gt::chat::LiveRxConsole)
GB_HOOK(0x14042b520, gt::chat::LiveRxOverlay)
GB_HOOK(0x14042b590, gt::chat::LiveRxDialog)
GB_HOOK(0x14042b700, gt::chat::LiveRxReply)
GB_HOOK(0x14042b780, gt::chat::LiveRxBubble)
GB_HOOK(0x14042bc60, gt::chat::InjectTap)
GB_HOOK(0x14042bcd0, gt::chat::BattleNetworkVerifyStep)
GB_HOOK(0x14042c250, gt::chat::ToggleBetaMode)
GB_HOOK(0x14042c6c0, gt::chat::LiveRxConsoleStripped)
