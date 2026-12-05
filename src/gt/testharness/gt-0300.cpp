// Batch gt-0300 (work/batches.json index 299): 40 gt-app functions
// 0x14044fc90..0x140453b1d (rebuild-asm/text/chunks/14044fc90.asm).
//
// Test/verification harness code of App::VerifyW6VariantNetwork(),
// App::OnEnterForeground(), App::VerifyTileOverlayNetwork() and
// NativeWorldView::VerifyTileOverlays() (names from the RTTI typeinfo names of
// the lambdas whose std::function / boost::function managers live here):
//   * event-log lambdas that build "action|..", "dialog|..", "storeReq|..",
//     "storeRes|..", "zoom|..", "gems|.." strings and push_back them into the
//     harness std::vector<std::string> (globals+0x20);
//   * emplace_back(std::move(step)) into std::vector<HarnessStep> (globals+0x40);
//   * std::function / boost::function managers for captureless lambdas;
//   * the static destructor of the harness globals (24 scoped_connections,
//     a std::string, both vectors).
// The harness globals are reached exactly like the original does: through the
// .refptr qword at 0x140d04af0.
//
// std::string is manipulated through the ORIGINAL out-of-line members
// (_M_replace, _M_append, _M_create, _M_construct<true>, reserve) and
// std::__throw_length_error (0x140b99a30, not a mapped runtime name), exactly
// where the original inline code calls them; libstdc++ inline templates are
// avoided because they would reference unmapped runtime helpers.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_299_types.hpp"

extern "C" {
// runtime (bound to the original instances)
void* sub_140af2030(std::uint64_t size);                                  // operator new
void sub_140af1ff0(void* p, std::uint64_t size);                          // operator delete(void*, size_t)
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t len1,
                    const char* s, std::uint64_t len2);                   // basic_string::_M_replace
void* sub_140ad2390(void* str, const char* s, std::uint64_t n);          // basic_string::_M_append
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old);   // basic_string::_M_create
void sub_1400883a0(void* str, const char* s, std::uint64_t n);           // basic_string::_M_construct<true>
void sub_140ad2260(void* str, std::uint64_t n);                          // basic_string::reserve(size_t)
void sub_140acf650(void* str);                                           // basic_string::_M_dispose
[[noreturn]] void sub_140b99a30(const char* what);                       // std::__throw_length_error
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);                   // std::__throw_out_of_range_fmt
bool sub_140a847f0(const void* self, const void* other);                 // std::type_info::operator==
void sub_1400057b0(void* ctrl);                                          // std::_Sp_counted_base::_M_release
// original code
void sub_14008a470(void* vec, const void* str);   // vector<string>::_M_realloc_append
void* sub_1402e47e0(void* out, void* fn, std::uint64_t n, const char* fmt, ...);  // __to_xstring (to_string(float))
int sub_1402d8f40(char* buf, std::uint64_t n, const char* fmt, void* ap);          // vsnprintf wrapper
void sub_1400014a0(void* ctrl);                   // boost sp_counted_base::destroy (default: delete this)
}

namespace gt::testharness {

namespace {

using namespace b299;
using u8 = std::uint8_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;

constexpr u64 kMaxStr = 0x7ffffffffffffffeull;  // basic_string::max_size()

inline char* Harness() { return GB_G(char*, kHarnessRefptr); }

inline char* LocalBuf(CxxString* s) { return s->buf; }

inline void StrInitEmpty(CxxString* s) {
    s->ptr = LocalBuf(s);
    s->length = 0;
    s->buf[0] = 0;
}

inline void StrFree(CxxString* s) {
    if (s->ptr != LocalBuf(s)) sub_140af1ff0(s->ptr, s->capacity + 1);
}

// std::string local with the original destructor semantics (also on unwind).
struct LocalStr {
    CxxString s;
    LocalStr() { StrInitEmpty(&s); }
    ~LocalStr() { StrFree(&s); }
    LocalStr(const LocalStr&) = delete;
    LocalStr& operator=(const LocalStr&) = delete;
};

// basic_string(basic_string&& src): steal or copy the local buffer, reset src.
inline void StrMoveConstruct(CxxString* dst, CxxString* src) {
    dst->ptr = LocalBuf(dst);
    u64 len = src->length;
    if (src->ptr != LocalBuf(src)) {
        dst->ptr = src->ptr;
        dst->capacity = src->capacity;
    } else {
        std::memcpy(dst->buf, src->buf, static_cast<std::size_t>(len + 1));
    }
    dst->length = len;
    src->ptr = LocalBuf(src);
    src->buf[0] = 0;
    src->length = 0;
}

// str.append(s, n) with the inline _M_check_length("basic_string::append").
inline CxxString* StrAppend(CxxString* str, const char* s, u64 n) {
    if (kMaxStr - str->length < n) sub_140b99a30(GB_GP(const char, 0x140c539b3));
    return static_cast<CxxString*>(sub_140ad2390(str, s, n));
}

// operator+(string&& lhs, string&& rhs) (libstdc++): result moved into out.
inline void StrConcatMove(CxxString* out, CxxString* lhs, CxxString* rhs) {
    u64 size = lhs->length + rhs->length;
    u64 lcap = (lhs->ptr == LocalBuf(lhs)) ? 15 : lhs->capacity;
    u64 rcap = (rhs->ptr == LocalBuf(rhs)) ? 15 : rhs->capacity;
    CxxString* r;
    if (size > lcap && size <= rcap)
        r = static_cast<CxxString*>(sub_140acf670(rhs, 0, 0, lhs->ptr, lhs->length));
    else
        r = StrAppend(lhs, rhs->ptr, rhs->length);
    StrMoveConstruct(out, r);
}

// std::to_string(int) / std::to_string(unsigned) as inlined by the original:
// reserve(len), '-' at [0], digits from the "00".."99" table at [neg..len).
constexpr char kDigits[201] =
    "0001020304050607080910111213141516171819"
    "2021222324252627282930313233343536373839"
    "4041424344454647484950515253545556575859"
    "6061626364656667686970717273747576777879"
    "8081828384858687888990919293949596979899";

inline u32 DecimalLen(u32 v) {
    u32 n = 1;
    for (;;) {
        if (v < 10) return n;
        if (v < 100) return n + 1;
        if (v < 1000) return n + 2;
        if (v < 10000) return n + 3;
        v /= 10000u;
        n += 4;
    }
}

inline void ToCharsDec(char* first, u32 len, u32 val) {
    u32 pos = len - 1;
    while (val >= 100) {
        u32 num = (val % 100) * 2;
        val /= 100;
        first[pos] = kDigits[num + 1];
        first[pos - 1] = kDigits[num];
        pos -= 2;
    }
    if (val >= 10) {
        u32 num = val * 2;
        first[1] = kDigits[num + 1];
        first[0] = kDigits[num];
    } else {
        first[0] = static_cast<char>('0' + val);
    }
}

inline void ToStringInt(CxxString* s, std::int32_t value) {
    u32 neg = static_cast<u32>(value) >> 31;
    u32 uval = neg ? (0u - static_cast<u32>(value)) : static_cast<u32>(value);
    u64 len = static_cast<u64>(neg) + DecimalLen(uval);
    sub_140ad2260(s, len);
    char* p = s->ptr;
    p[0] = '-';
    ToCharsDec(p + neg, DecimalLen(uval), uval);
    s->ptr[len] = 0;
    s->length = len;
}

inline void ToStringUnsigned(CxxString* s, u32 value) {
    u64 len = DecimalLen(value);
    sub_140ad2260(s, len);
    ToCharsDec(s->ptr, static_cast<u32>(len), value);
    s->ptr[len] = 0;
    s->length = len;
}

// harness std::vector<std::string> (globals+0x20).push_back(const string&)
inline void EventLogPush(const CxxString* str) {
    char* g = Harness();
    CxxString* fin = GB_FIELD(CxxString*, g, 0x28);
    if (fin == GB_FIELD(CxxString*, g, 0x30)) {
        sub_14008a470(g + 0x20, str);
        return;
    }
    fin->ptr = LocalBuf(fin);
    sub_1400883a0(fin, str->ptr, str->length);
    GB_FIELD(char*, g, 0x28) += 0x20;
}

// harness event log emplace_back(std::string(literal)) for a literal <= 15 chars.
inline void EventLogPushLiteral(const char* text, u64 len) {
    LocalStr tmp;
    std::memcpy(tmp.s.buf, text, static_cast<std::size_t>(len));
    tmp.s.buf[len] = 0;
    tmp.s.length = len;
    char* g = Harness();
    CxxString* fin = GB_FIELD(CxxString*, g, 0x28);
    if (fin == GB_FIELD(CxxString*, g, 0x30)) {
        sub_14008a470(g + 0x20, &tmp.s);
        return;
    }
    fin->ptr = LocalBuf(fin);
    std::memcpy(fin->buf, tmp.s.ptr, static_cast<std::size_t>(len + 1));
    fin->length = len;
    GB_FIELD(char*, g, 0x28) += 0x20;
}

// "<prefix>" + str.substr(0, 40) pushed to the event log.
inline void PushPrefixedTruncated(const CxxString* src, const char* prefix, u64 prefix_len) {
    LocalStr sub;
    u64 n = src->length <= 0x28 ? src->length : 0x28;
    sub_1400883a0(&sub.s, src->ptr, n);
    CxxString* r = static_cast<CxxString*>(sub_140acf670(&sub.s, 0, 0, prefix, prefix_len));
    LocalStr out;
    StrMoveConstruct(&out.s, r);
    EventLogPush(&out.s);
}

inline void FunctionMoveConstruct(StdFunction* dst, StdFunction* src) {
    std::memset(dst->functor, 0, sizeof dst->functor);
    dst->manager = nullptr;
    dst->invoker = src->invoker;
    if (src->manager != nullptr) {
        std::memcpy(dst->functor, src->functor, sizeof dst->functor);
        dst->manager = src->manager;
        src->manager = nullptr;
        src->invoker = nullptr;
    }
}

inline void FunctionDestroy(StdFunction* f) {
    if (f->manager != nullptr)
        reinterpret_cast<bool (*)(void*, void*, int)>(f->manager)(f->functor, f->functor, 3);
}

inline void StepMoveConstruct(HarnessStep* dst, HarnessStep* src) {
    StrMoveConstruct(&dst->name, &src->name);
    StrMoveConstruct(&dst->detail, &src->detail);
    FunctionMoveConstruct(&dst->action, &src->action);
    dst->value = src->value;
    FunctionMoveConstruct(&dst->check, &src->check);
}

inline void StepDestroy(HarnessStep* e) {
    FunctionDestroy(&e->check);
    FunctionDestroy(&e->action);
    StrFree(&e->detail);
    StrFree(&e->name);
}

// std::function _M_manager for a locally stored captureless lambda.
inline std::int64_t ManagerEmpty(void** dest, void* src, std::int32_t op, const void* tinfo) {
    if (op != 0) {
        if (op == 1) *dest = src;
        return 0;
    }
    *dest = const_cast<void*>(tinfo);
    return 0;
}

// boost::function functor_manager for an empty (captureless) small functor.
inline void BoostManagerEmpty(void* in, BoostTypeBuffer* out, u32 op, const void* tinfo) {
    if (op != 4) {
        if (op <= 1 || op == 2) return;
        if (op == 3) {
            bool eq = sub_140a847f0(out->type, tinfo);
            out->type = eq ? in : nullptr;
            return;
        }
    }
    out->type = tinfo;
    out->const_q = 0;
    out->volatile_q = 0;
}

// std::function _M_manager for a heap-stored 24-byte functor holding a
// std::shared_ptr control block at +0x10.
inline std::int64_t ManagerShared24(void** dest, void** src, std::int32_t op, const void* tinfo) {
    if (op == 0) {
        *dest = const_cast<void*>(tinfo);
        return 0;
    }
    if (op == 1) {
        *dest = *src;
    } else if (op == 2) {
        const SharedCapture24* from = static_cast<const SharedCapture24*>(*src);
        SharedCapture24* p = static_cast<SharedCapture24*>(sub_140af2030(0x18));
        std::memcpy(p->head, from->head, sizeof p->head);
        void* ctrl = from->ctrl;
        p->ctrl = ctrl;
        if (ctrl != nullptr) {
            if (__atomic_fetch_add(&GB_FIELD(std::int32_t, ctrl, 0x8), 1, __ATOMIC_ACQ_REL) == 0x7fffffff)
                __builtin_trap();  // ud2 (use-count overflow check)
        }
        *dest = p;
    } else if (op == 3) {
        SharedCapture24* p = static_cast<SharedCapture24*>(*dest);
        if (p != nullptr) {
            if (p->ctrl != nullptr) sub_1400057b0(p->ctrl);
            sub_140af1ff0(p, 0x18);
        }
    }
    return 0;
}

// boost::detail::sp_counted_base helpers (use_count +8, weak_count +0xc).
inline void BoostWeakDestroy(void* pi) {
    using Fn = void (*)(void*);
    void** vt = *static_cast<void***>(pi);
    Fn destroy = reinterpret_cast<Fn>(vt[3]);
    if (reinterpret_cast<void*>(destroy) == reinterpret_cast<void*>(&sub_1400014a0))
        reinterpret_cast<Fn>(vt[1])(pi);  // default destroy(): delete this
    else
        destroy(pi);
}

inline void BoostWeakRelease(void* pi) {
    if (__atomic_sub_fetch(&GB_FIELD(std::int32_t, pi, 0xc), 1, __ATOMIC_ACQ_REL) == 0)
        BoostWeakDestroy(pi);
}

inline void BoostRelease(void* pi) {
    if (__atomic_sub_fetch(&GB_FIELD(std::int32_t, pi, 0x8), 1, __ATOMIC_ACQ_REL) == 0) {
        GB_VCALL(void(void*), pi, 0x10)(pi);  // dispose()
        BoostWeakRelease(pi);
    }
}

// sp_counted_base::add_ref_lock(): false when use_count is already 0.
inline bool BoostAddRefLock(void* pi) {
    std::int32_t* uc = &GB_FIELD(std::int32_t, pi, 0x8);
    std::int32_t r = *uc;
    for (;;) {
        if (r == 0) return false;
        if (__atomic_compare_exchange_n(uc, &r, r + 1, false, __ATOMIC_ACQ_REL, __ATOMIC_RELAXED))
            return true;
    }
}

// boost::shared_ptr<void> as returned by connection_body::release_slot().
struct BoostSharedVoid {
    void* px;
    void* pn;
};

// ~scoped_connection(): disconnect(), then ~weak_ptr.
// disconnect() = lock the weak_ptr; garbage_collecting_lock (auto_buffer of 10
// shared_ptr<void> trash slots + body->lock()); nolock_disconnect: if connected,
// connected = false and --slot_refcount == 0 -> trash.push_back(release_slot());
// body->unlock(); trash destroyed (reverse); locked shared_ptr released.
inline void ScopedConnectionDestroy(ScopedConnection* c) {
    void* pi = c->ctrl;
    if (pi != nullptr) {
        if (BoostAddRefLock(pi)) {
            void* body = c->body;
            if (body != nullptr) {
                // auto_buffer<shared_ptr<void>, store_n_objects<10>>; only one
                // push_back can happen here, so it never leaves the inline storage.
                BoostSharedVoid trash[10];
                u64 trash_size = 0;
                void* locked = body;
                GB_VCALL(void(void*), body, 0x18)(body);  // lock()
                if (GB_FIELD(u8, body, 0x18) != 0) {
                    std::int32_t& slot_refcount = GB_FIELD(std::int32_t, body, 0x1c);
                    slot_refcount -= 1;
                    GB_FIELD(u8, body, 0x18) = 0;
                    if (slot_refcount == 0) {
                        BoostSharedVoid released;
                        GB_VCALL(void(BoostSharedVoid*, void*), body, 0x28)(&released, body);
                        trash[trash_size].px = released.px;
                        trash[trash_size].pn = released.pn;
                        if (released.pn != nullptr)
                            __atomic_add_fetch(&GB_FIELD(std::int32_t, released.pn, 0x8), 1, __ATOMIC_ACQ_REL);
                        trash_size += 1;
                        if (released.pn != nullptr) BoostRelease(released.pn);
                    }
                }
                GB_VCALL(void(void*), locked, 0x20)(locked);  // unlock()
                for (u64 i = trash_size; i != 0; --i) {
                    void* tpn = trash[i - 1].pn;
                    if (tpn != nullptr) BoostRelease(tpn);
                }
            }
            BoostRelease(pi);
        }
        pi = c->ctrl;
    }
    if (pi != nullptr) BoostWeakRelease(pi);
}

}  // namespace

// 0x14044fc90: VerifyW6VariantNetwork lambda (int id, const std::string& s):
// log "action|" + std::to_string(id) + "|" + s.
void sub_14044fc90(void* /*closure*/, std::int32_t id, const CxxString* text) {
    LocalStr num;
    ToStringInt(&num.s, id);
    CxxString* r = static_cast<CxxString*>(sub_140acf670(&num.s, 0, 0, "action|", 7));
    LocalStr t1;
    StrMoveConstruct(&t1.s, r);
    r = StrAppend(&t1.s, GB_GP(const char, 0x140c539de), 1);
    LocalStr t2;
    StrMoveConstruct(&t2.s, r);
    r = StrAppend(&t2.s, text->ptr, text->length);
    LocalStr t3;
    StrMoveConstruct(&t3.s, r);
    EventLogPush(&t3.s);
}

// 0x140450260: lambda (const std::string& s): log "dialog|" + s.substr(0, 40).
void sub_140450260(void* /*closure*/, const CxxString* text) {
    PushPrefixedTruncated(text, "dialog|", 7);
}

// 0x1404505b0: lambda (const std::string& s): log "storeReq|" + s.substr(0, 40).
void sub_1404505b0(void* /*closure*/, const CxxString* text) {
    PushPrefixedTruncated(text, "storeReq|", 9);
}

// 0x140450900: lambda (const std::string& s): log "storeRes|" + s.substr(0, 40).
void sub_140450900(void* /*closure*/, const CxxString* text) {
    PushPrefixedTruncated(text, "storeRes|", 9);
}

// 0x140450c50: lambda (float zoom, unsigned n):
// log "zoom|" + std::to_string(zoom) + "|" + std::to_string(n).
void sub_140450c50(void* /*closure*/, float zoom, u32 n) {
    LocalStr num;
    ToStringUnsigned(&num.s, n);
    LocalStr fl;
    sub_1402e47e0(&fl.s, reinterpret_cast<void*>(&sub_1402d8f40), 0x3a,
                  GB_GP(const char, 0x140c53a29), static_cast<double>(zoom));
    CxxString* r = static_cast<CxxString*>(sub_140acf670(&fl.s, 0, 0, "zoom|", 5));
    LocalStr t1;
    StrMoveConstruct(&t1.s, r);
    r = StrAppend(&t1.s, GB_GP(const char, 0x140c539de), 1);
    LocalStr t2;
    StrMoveConstruct(&t2.s, r);
    LocalStr t3;
    StrConcatMove(&t3.s, &t2.s, &num.s);
    EventLogPush(&t3.s);
}

// 0x140451310: lambda (int gems, bool flag):
// log "gems|" + std::to_string(gems) + "|" + std::to_string(flag).
void sub_140451310(void* /*closure*/, std::int32_t gems, bool flag) {
    LocalStr fs;
    sub_140ad2260(&fs.s, 1);
    fs.s.ptr[0] = static_cast<char>(static_cast<u8>(flag) + '0');
    fs.s.ptr[1] = 0;
    fs.s.length = 1;
    LocalStr num;
    ToStringInt(&num.s, gems);
    CxxString* r = static_cast<CxxString*>(
        sub_140acf670(&num.s, 0, 0, GB_GP(const char, 0x140c53aca), 5));
    LocalStr t1;
    StrMoveConstruct(&t1.s, r);
    r = StrAppend(&t1.s, GB_GP(const char, 0x140c539de), 1);
    LocalStr t2;
    StrMoveConstruct(&t2.s, r);
    LocalStr t3;
    StrConcatMove(&t3.s, &t2.s, &fs.s);
    EventLogPush(&t3.s);
}

// 0x140451a20: std::function<...>(lambda{std::string, int}) - heap-stored
// capture (0x28 bytes), manager 0x14044d580 (read from 0x140c55fc0),
// invoker 0x14044bb60.
void sub_140451a20(StdFunction* out, const StringIntCapture* cap) {
    out->manager = nullptr;
    out->invoker = nullptr;
    std::memset(out->functor, 0, sizeof out->functor);
    StringIntCapture* p = static_cast<StringIntCapture*>(sub_140af2030(0x28));
    struct Guard {  // landing pad: free the capture, destroy *out, rethrow
        StringIntCapture* p;
        StdFunction* out;
        bool armed;
        ~Guard() {
            if (!armed) return;
            sub_140af1ff0(p, 0x28);
            FunctionDestroy(out);
        }
    } guard{p, out, true};
    p->text.ptr = LocalBuf(&p->text);
    sub_1400883a0(&p->text, cap->text.ptr, cap->text.length);
    guard.armed = false;
    *reinterpret_cast<StringIntCapture**>(out->functor) = p;
    p->value = cap->value;
    out->manager = GB_G(void*, 0x140c55fc0);
    out->invoker = GB_GP(void, 0x14044bb60);
}

// 0x140451b60: harness std::vector<HarnessStep> (globals+0x40)
// .emplace_back(std::move(*step)) including _M_realloc_append.
void sub_140451b60(HarnessStep* step) {
    char* g = Harness();
    HarnessStep* fin = GB_FIELD(HarnessStep*, g, 0x48);
    if (fin != GB_FIELD(HarnessStep*, g, 0x50)) {
        StepMoveConstruct(fin, step);
        GB_FIELD(char*, g, 0x48) += 0x88;
        return;
    }
    HarnessStep* begin = GB_FIELD(HarnessStep*, g, 0x40);
    u64 bytes = reinterpret_cast<char*>(fin) - reinterpret_cast<char*>(begin);
    u64 n = static_cast<u64>(static_cast<std::int64_t>(bytes) >> 3) * 0xf0f0f0f0f0f0f0f1ull;
    if (n == 0xf0f0f0f0f0f0f0ull) sub_140b99a30(GB_GP(const char, 0x140c53ad0));
    u64 grow = n != 0 ? n : 1;
    u64 len = n + grow;
    if (len > 0xf0f0f0f0f0f0f0ull) len = 0xf0f0f0f0f0f0f0ull;
    u64 alloc = len * 0x88;
    HarnessStep* nb = static_cast<HarnessStep*>(sub_140af2030(alloc));
    StepMoveConstruct(reinterpret_cast<HarnessStep*>(reinterpret_cast<char*>(nb) + bytes), step);
    HarnessStep* d = nb;
    for (HarnessStep* s = begin; s != fin; ++s, ++d) {
        StepMoveConstruct(d, s);
        StepDestroy(s);
    }
    HarnessStep* new_end = d + 1;
    if (begin != nullptr)
        sub_140af1ff0(begin, static_cast<u64>(GB_FIELD(char*, g, 0x50) - reinterpret_cast<char*>(begin)));
    GB_FIELD(HarnessStep*, g, 0x40) = nb;
    GB_FIELD(HarnessStep*, g, 0x48) = new_end;
    GB_FIELD(char*, g, 0x50) = reinterpret_cast<char*>(nb) + alloc;
}

// 0x140452860: std::function _M_manager, VerifyW6VariantNetwork lambda #74.
std::int64_t sub_140452860(void** dest, void** src, std::int32_t op) {
    return ManagerShared24(dest, src, op, GB_GP(const void, 0x140c557f0));
}

// 0x140452930: std::function _M_manager, VerifyW6VariantNetwork lambda #75.
std::int64_t sub_140452930(void** dest, void** src, std::int32_t op) {
    return ManagerShared24(dest, src, op, GB_GP(const void, 0x140c557e0));
}

// 0x140452a00 / 0x140452a10: empty functions (not hooked: entry too small).
void sub_140452a00() {}
void sub_140452a10() {}

// 0x140452a20: returns 0 (not hooked: entry too small).
std::uint64_t sub_140452a20() { return 0; }

// 0x140452a30: std::function _M_manager, App::OnEnterForeground lambda(int).
std::int64_t sub_140452a30(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(const void, 0x140c57e30));
}

// 0x140452a60: std::function _M_manager, App::OnEnterForeground lambda().
std::int64_t sub_140452a60(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(const void, 0x140c57e40));
}

// 0x140452a90: std::function _M_manager, App::OnEnterForeground
// lambda(int, const std::array<u8,56>&, int, unsigned) (one 8-byte capture).
std::int64_t sub_140452a90(void** dest, void** src, std::int32_t op) {
    if (op != 0) {
        if (op == 1) {
            *dest = src;
        } else if (op == 2) {
            *dest = *src;
        }
        return 0;
    }
    *dest = GB_GP(void, 0x140c57e50);
    return 0;
}

// 0x140452ad0: build a 48-byte record from the objects at self+0x1178 and
// self+0x1168 (returned through the hidden result pointer).
Dwords48* sub_140452ad0(Dwords48* out, const u8* self) {
    for (int i = 0; i < 12; ++i) out->d[i] = 0;
    const u8* a = GB_FIELD(const u8*, self, 0x1178);
    if (a != nullptr) {
        out->d[0] = GB_FIELD(u32, a, 0xa8);
        out->d[1] = GB_FIELD(u32, a, 0xb0);
        out->d[2] = GB_FIELD(u32, a, 0xac);
        out->d[6] = GB_FIELD(u32, a, 0xb4);
        out->d[7] = GB_FIELD(u32, a, 0xb8);
        out->d[8] = GB_FIELD(u32, a, 0xcc);
        out->d[9] = GB_FIELD(u32, a, 0xd0);
        out->d[10] = GB_FIELD(u32, a, 0xd4);
        out->d[11] = GB_FIELD(u32, a, 0xbc);
    }
    const u8* b = GB_FIELD(const u8*, self, 0x1168);
    if (b != nullptr) {
        out->d[3] = GB_FIELD(u32, b, 0x2c);
        out->d[4] = GB_FIELD(u32, b, 0x30);
        out->d[5] = GB_FIELD(u32, b, 0x34);
    }
    return out;
}

// 0x140452b80: std::function _M_manager, NativeWorldView::VerifyTileOverlays
// inner lambda()#2.
std::int64_t sub_140452b80(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(const void, 0x140c57e10));
}

// 0x140452bb0: std::function _M_manager, NativeWorldView::VerifyTileOverlays
// inner lambda()#1.
std::int64_t sub_140452bb0(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(const void, 0x140c57e20));
}

// 0x140452be0: std::function _M_manager, NativeWorldView::VerifyTileOverlays
// lambda(float, float).
std::int64_t sub_140452be0(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(const void, 0x140c57e00));
}

// 0x140452c10: 48-bit LCG step (lrand48 constants) on the state reached
// through the .refptr at 0x140d04bc0; returns bits 47..17.
std::uint64_t sub_140452c10() {
    u64* state = GB_G(u64*, 0x140d04bc0);
    u64 v = (*state * 0x5deece66dull + 0xb) & 0xffffffffffffull;
    *state = v;
    return v >> 17;
}

// 0x140452c40: std::function _M_manager, App::VerifyTileOverlayNetwork lambda().
std::int64_t sub_140452c40(void** dest, void* src, std::int32_t op) {
    return ManagerEmpty(dest, src, op, GB_GP(const void, 0x140c57d90));
}

// 0x140452c70: &vec.at(col + row * width) for a vector of 0xf8-byte elements
// (width u32 at +0x38, vector begin/end at +0x68/+0x70).
void* sub_140452c70(u8* self, std::int32_t col, std::int32_t row) {
    u64 idx = static_cast<u64>(GB_FIELD(u32, self, 0x38)) *
                  static_cast<u64>(static_cast<std::int64_t>(row)) +
              static_cast<u64>(static_cast<std::int64_t>(col));
    u8* begin = GB_FIELD(u8*, self, 0x68);
    u8* end = GB_FIELD(u8*, self, 0x70);
    u64 size = static_cast<u64>(static_cast<std::int64_t>(end - begin) >> 3) * 0xef7bdef7bdef7bdfull;
    if (idx >= size) sub_140b99ad0(GB_GP(const char, 0x140c55fe0), idx, size);
    return begin + idx * 0xf8;
}

// 0x140452cd0 / 0x140452ce0: operator delete(p, 0x18) (tail call).
void sub_140452cd0(void* p) { sub_140af1ff0(p, 0x18); }
void sub_140452ce0(void* p) { sub_140af1ff0(p, 0x18); }

// 0x140452cf0 .. 0x1404530e0: boost::function functor_manager for the
// captureless VerifyW6VariantNetwork lambdas (typeinfo in the comment).
void sub_140452cf0(void* in, BoostTypeBuffer* out, u32 op) {  // lambda(unsigned, float x4)#2
    BoostManagerEmpty(in, out, op, GB_GP(const void, 0x140c57ef0));
}
void sub_140452d60(void* in, BoostTypeBuffer* out, u32 op) {  // lambda(const gt::ItemEffectAction&)
    BoostManagerEmpty(in, out, op, GB_GP(const void, 0x140c57ee0));
}
void sub_140452dd0(void* in, BoostTypeBuffer* out, u32 op) {  // lambda(const gt::TradeItemEffect&)
    BoostManagerEmpty(in, out, op, GB_GP(const void, 0x140c57ed0));
}
void sub_140452e40(void* in, BoostTypeBuffer* out, u32 op) {  // lambda(const string&, const string&, const string&, bool)
    BoostManagerEmpty(in, out, op, GB_GP(const void, 0x140c57ec0));
}
void sub_140452eb0(void* in, BoostTypeBuffer* out, u32 op) {  // lambda(const string&, int)
    BoostManagerEmpty(in, out, op, GB_GP(const void, 0x140c57eb0));
}
void sub_140452f20(void* in, BoostTypeBuffer* out, u32 op) {  // lambda()#2
    BoostManagerEmpty(in, out, op, GB_GP(const void, 0x140c57ea0));
}
void sub_140452f90(void* in, BoostTypeBuffer* out, u32 op) {  // lambda(int, const string&, const string&, const string&)
    BoostManagerEmpty(in, out, op, GB_GP(const void, 0x140c57e90));
}
void sub_140453000(void* in, BoostTypeBuffer* out, u32 op) {  // lambda()#3
    BoostManagerEmpty(in, out, op, GB_GP(const void, 0x140c57e80));
}
void sub_140453070(void* in, BoostTypeBuffer* out, u32 op) {  // lambda(float, float, const string&)
    BoostManagerEmpty(in, out, op, GB_GP(const void, 0x140c57e70));
}
void sub_1404530e0(void* in, BoostTypeBuffer* out, u32 op) {  // lambda()#4
    BoostManagerEmpty(in, out, op, GB_GP(const void, 0x140c57e60));
}

// 0x140453150 / 0x140453210 / 0x1404532d0 / 0x1404533a0: lambdas logging a
// fixed event name.
void sub_140453150() { EventLogPushLiteral("tradeItemEffect", 15); }
void sub_140453210() { EventLogPushLiteral("tradeEnd", 8); }
void sub_1404532d0() { EventLogPushLiteral("weatherChanged", 14); }
void sub_1404533a0() { EventLogPushLiteral("worldCleared", 12); }

// 0x140453460: static destructor of the harness globals: the 24
// scoped_connections (+0x1f8 down to +0x88), the std::string at +0x68, the
// std::vector<HarnessStep> at +0x40 and the std::vector<std::string> at +0x20.
void sub_140453460() {
    char* g = Harness();
    for (char* e = g + 0x1f8; e != g + 0x78; e -= 0x10)
        ScopedConnectionDestroy(reinterpret_cast<ScopedConnection*>(e));
    StrFree(reinterpret_cast<CxxString*>(g + 0x68));
    HarnessStep* send = GB_FIELD(HarnessStep*, g, 0x48);
    HarnessStep* s = GB_FIELD(HarnessStep*, g, 0x40);
    for (; send != s; ++s) StepDestroy(s);
    HarnessStep* sbeg = GB_FIELD(HarnessStep*, g, 0x40);
    if (sbeg != nullptr)
        sub_140af1ff0(sbeg, static_cast<u64>(GB_FIELD(char*, g, 0x50) - reinterpret_cast<char*>(sbeg)));
    CxxString* vend = GB_FIELD(CxxString*, g, 0x28);
    CxxString* v = GB_FIELD(CxxString*, g, 0x20);
    for (; vend != v; ++v) StrFree(v);
    CxxString* vbeg = GB_FIELD(CxxString*, g, 0x20);
    if (vbeg != nullptr)
        sub_140af1ff0(vbeg, static_cast<u64>(GB_FIELD(char*, g, 0x30) - reinterpret_cast<char*>(vbeg)));
}

}  // namespace gt::testharness

GB_HOOK(0x14044fc90, gt::testharness::sub_14044fc90)
GB_HOOK(0x140450260, gt::testharness::sub_140450260)
GB_HOOK(0x1404505b0, gt::testharness::sub_1404505b0)
GB_HOOK(0x140450900, gt::testharness::sub_140450900)
GB_HOOK(0x140450c50, gt::testharness::sub_140450c50)
GB_HOOK(0x140451310, gt::testharness::sub_140451310)
GB_HOOK(0x140451a20, gt::testharness::sub_140451a20)
GB_HOOK(0x140451b60, gt::testharness::sub_140451b60)
GB_HOOK(0x140452860, gt::testharness::sub_140452860)
GB_HOOK(0x140452930, gt::testharness::sub_140452930)
GB_HOOK(0x140452a30, gt::testharness::sub_140452a30)
GB_HOOK(0x140452a60, gt::testharness::sub_140452a60)
GB_HOOK(0x140452a90, gt::testharness::sub_140452a90)
GB_HOOK(0x140452ad0, gt::testharness::sub_140452ad0)
GB_HOOK(0x140452b80, gt::testharness::sub_140452b80)
GB_HOOK(0x140452bb0, gt::testharness::sub_140452bb0)
GB_HOOK(0x140452be0, gt::testharness::sub_140452be0)
GB_HOOK(0x140452c10, gt::testharness::sub_140452c10)
GB_HOOK(0x140452c40, gt::testharness::sub_140452c40)
GB_HOOK(0x140452c70, gt::testharness::sub_140452c70)
GB_HOOK(0x140452cd0, gt::testharness::sub_140452cd0)
GB_HOOK(0x140452ce0, gt::testharness::sub_140452ce0)
GB_HOOK(0x140452cf0, gt::testharness::sub_140452cf0)
GB_HOOK(0x140452d60, gt::testharness::sub_140452d60)
GB_HOOK(0x140452dd0, gt::testharness::sub_140452dd0)
GB_HOOK(0x140452e40, gt::testharness::sub_140452e40)
GB_HOOK(0x140452eb0, gt::testharness::sub_140452eb0)
GB_HOOK(0x140452f20, gt::testharness::sub_140452f20)
GB_HOOK(0x140452f90, gt::testharness::sub_140452f90)
GB_HOOK(0x140453000, gt::testharness::sub_140453000)
GB_HOOK(0x140453070, gt::testharness::sub_140453070)
GB_HOOK(0x1404530e0, gt::testharness::sub_1404530e0)
GB_HOOK(0x140453150, gt::testharness::sub_140453150)
GB_HOOK(0x140453210, gt::testharness::sub_140453210)
GB_HOOK(0x1404532d0, gt::testharness::sub_1404532d0)
GB_HOOK(0x1404533a0, gt::testharness::sub_1404533a0)
GB_HOOK(0x140453460, gt::testharness::sub_140453460)
