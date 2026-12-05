// Batch gt-0267 (index 266): 21 gt-app functions 0x1403d1500..0x1403db570.
//
// Native "live" self-test harness code (geiger and fishing scenarios):
//   * "LIVE rx" collectors that build a pipe-separated record string, push a
//     copy into the live log vector<std::string> at 0x140deecf0 (begin/end/cap
//     +0/+8/+0x10) and print it ("LIVE rx %s"), then flush stdout;
//     0x1403d4040 is the keyed variant ("LIVE rx %s: %s", vector 0x140def098).
//   * 0x1403d4860: the geiger live scenario state machine (phase/stage at
//     0x140def06c/0x140def070, globals 0x140def060..0x140def170).
//   * 0x1403d7ea0: the fishing live scenario state machine (globals at
//     0x140deeca0..0x140deed90).
//   * small helpers: a std::map<unsigned,unsigned> emplace_hint clone, the
//     destructors / copy-assignment of two record types (strings + a
//     shared_ptr control block) and std::function manager stubs.
//
// Translated from out/cache/text.dis (authoritative) with the ida-full
// Hex-Rays output as a hint (it loses most variadic printf arguments, the
// xmm values across calls and the std::function invoker arguments).
// The global record base used through the .refptr at 0x140d04ab0 is
// 0x140deeca0; it is addressed directly here (same object).
//
// String temporaries of the failure paths are reproduced with guard objects
// whose destructors call the original basic_string::_M_dispose in reverse
// construction order (identical to the original normal and unwinding paths).
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

using gt::enet::RawString;

extern "C" {
// runtime / imports
void* sub_140af2030(std::uint64_t size);                                    // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                            // operator delete(void*, size_t)
void sub_140acf650(RawString* s);                                           // basic_string::_M_dispose
void sub_140ad2260(RawString* s, std::uint64_t n);                          // basic_string::reserve
RawString* sub_140ad2390(RawString* s, const char* p, std::uint64_t n);     // basic_string::_M_append
RawString* sub_140acf670(RawString* s, std::uint64_t pos, std::uint64_t n1, const char* p,
                         std::uint64_t n2);                                 // basic_string::_M_replace
void sub_140ad2440(void* dst, const void* src);                             // basic_string::_M_assign
RawString* sub_140ad1580(RawString* s, std::uint64_t pos, const char* p);   // basic_string::insert(pos, const char*)
RawString* sub_140ad0ee0(RawString* s, const char* p);                      // basic_string::append(const char*)
void sub_140ad27c0(RawString* d, RawString* s);                             // basic_string(basic_string&&)
std::uint64_t sub_140a3ac60(const RawString* s, const char* p, std::uint64_t pos,
                            std::uint64_t n);                               // basic_string::find(const char*, pos, n)
RawString* sub_140a3af40(RawString* out, const RawString* s, std::uint64_t pos,
                         std::uint64_t n);                                  // basic_string::substr
void sub_1400883a0(RawString* s, const char* p, std::uint64_t n);           // basic_string::_M_construct<true>
[[noreturn]] void sub_140b99a30(const char* what);                          // std::__throw_length_error
void sub_140aecde0(bool left, void* node, void* parent, void* header);      // _Rb_tree_insert_and_rebalance
void* sub_140aec1b0(void* node);                                            // _Rb_tree_decrement
void* sub_140aec260(void* node);                                            // _Rb_tree_increment
void sub_140077ce0(void* ctrl);                                             // _Sp_counted_base::_M_release_last_use_cold
std::uint64_t strlen(const char* s);
char* getenv(const char* name);
int fflush(void* f);
__declspec(dllimport) void* __acrt_iob_func(unsigned i);

// std::string helpers living in the original image (not runtime-named)
void sub_140001520(RawString* out, std::int32_t v);                         // std::to_string(int)
void sub_140001770(RawString* out, std::uint32_t v);                        // std::to_string(unsigned)
void sub_1400019a0(RawString* out, std::uint64_t v);                        // std::to_string(unsigned long long)
RawString* sub_140077ea0(RawString* out, RawString* lhs, RawString* rhs);   // operator+(string&&, string&&)
void sub_140075c40(RawString* s, const char* p, const void* alloc);         // string(const char*, const alloc&)
bool sub_140076850(const RawString* s, const char* p);                      // operator==(const string&, const char*)
RawString* sub_140085a30(RawString* out, const char* lhs, const RawString* rhs);  // operator+(const char*, const string&)
RawString* sub_1402e47e0(RawString* out, void* vsnp, std::uint64_t n, const char* fmt, ...);  // __to_xstring
void sub_14008a470(void* vec, RawString* s);                                // vector<string>::_M_realloc_append(const string&)
void sub_14015d8b0(void* vec, RawString* s);                                // vector<string>::emplace_back(string&&)

// logging
void sub_140305160(const char* fmt, ...);                                   // self-test printf
void sub_1405c0d60(const char* fmt, ...);                                   // failure logger

// original code
char* sub_140008d50();                                                      // app singleton
void sub_1403d1500(std::int32_t a, std::uint8_t start, std::int32_t b, std::int32_t c);
void sub_1403d2110(std::uint32_t id, float a, float b);
void sub_1403d2c50(float x, float y, RawString* name);
std::int32_t sub_1403d4040(RawString* key, RawString* msg);
void sub_1403d0390(const char* msg);                                        // geiger FAIL report
bool sub_1403d1250(const RawString* text);                                  // geiger live log contains text
std::int32_t sub_1403d09a0(void* ctx, std::int32_t item);                   // geiger item selection step
char* sub_1403cff70(void* world, std::int32_t x, std::int32_t y);           // tile at (x, y)
char* sub_1400786b0(void* players, std::int32_t net_id);                    // player by net id
std::int32_t sub_140744440(void* inventory, std::int32_t item);             // inventory count of item
void sub_1402ce470(void* inv_ui);
void sub_1402ce540(void* inv_ui);
void sub_1402cdf80(float* out_xy, void* inv_ui, std::uint64_t index);       // slot screen position
void sub_140061ac0(void* app, float x, float y);                            // pointer down
void sub_1400ed0b0(void* app, float x, float y);                            // pointer up
void sub_140073d70(void* app, std::int32_t key);                            // key down
void sub_14006c980(void* app);
void sub_14006c810(void* app);
float sub_14075f480(std::uint64_t from_xy, std::uint64_t to_xy);            // angle between two points
void sub_140186a10(float* out_xy, void* selector);
void sub_140186aa0(void* selector);
void sub_140189be0(void* obj, RawString* name);
std::uint32_t sub_1405bf190();                                              // tick count (ms)
void sub_1405d2c10(void* input, float x, float y, std::uint32_t t);         // touch down
void sub_1405d2f40(void* input, float x, float y, std::uint32_t t);         // touch up
void sub_140190400(RawString* out, void* selector);

// boost::signals2 connect pieces (slot construction, connect, scoped assign)
void sub_1400ae960(void* src_fn, void* dst_fn);
void sub_1400ae450(void* src_fn, void* dst_fn);
void sub_1400ae600(void* src_fn, void* dst_fn);
void sub_1400afbf0(void* src_fn, void* dst_fn);
void sub_14008edc0(void* out_conn, void* signal, void* slot);
void sub_14008c840(void* out_conn, void* signal, void* slot);
void sub_14008e170(void* out_conn, void* signal, void* slot);
void sub_140095810(void* out_conn, void* signal, void* slot);
void sub_1400923b0(void* out_conn, void* signal, void* slot);
void sub_140006e40(void* conn);                                             // connection::disconnect
void sub_140001cf0(void* conn, void* src);                                  // connection assign
void sub_140001ae0(void* pn);                                               // sp_counted_base::weak_release
void sub_14000f860(void* slot);
void sub_14000eef0(void* slot);
void sub_14000f010(void* slot);
void sub_140017250(void* slot);
void sub_140010640(void* slot);

// std::function managers / invokers installed by the live scenarios
void sub_1403cfef0();
void sub_1403cfec0();
void sub_1403cffd0();
void sub_1403d42a0();
void sub_1402d8f40();                                                       // vsnprintf
}

namespace gt::testharness {

namespace {

template <class T>
inline T& F(const void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

inline const char* Lit(std::uint64_t va) { return GB_GP(const char, va); }

constexpr std::uint64_t kAppendMsg = 0x140c3dd8a;  // "basic_string::append"

inline void CheckAppend(std::uint64_t cur, std::uint64_t add) {
    if (0x7ffffffffffffffeull - cur < add) sub_140b99a30(Lit(kAppendMsg));
}

inline void InlineStrFree(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// Owned local std::string: _M_dispose when unwinding, inline free on the
// normal path (Release), as in the "LIVE rx" collectors.
struct OwnedStr {
    RawString s;
    bool armed = true;
    OwnedStr() {
        s.p = s.buf;
        s.buf[0] = 0;
        s.n = 0;
    }
    ~OwnedStr() {
        if (armed) sub_140acf650(&s);
    }
    OwnedStr(const OwnedStr&) = delete;
    OwnedStr& operator=(const OwnedStr&) = delete;
    void Release() {
        armed = false;
        InlineStrFree(&s);
    }
};

// Local std::string destroyed with the original _M_dispose on every path.
struct DStr {
    RawString s;
    DStr() {
        s.p = s.buf;
        s.buf[0] = 0;
        s.n = 0;
    }
    ~DStr() { sub_140acf650(&s); }
    DStr(const DStr&) = delete;
    DStr& operator=(const DStr&) = delete;
    const char* c() const { return s.p; }
};

// Move-constructs *d from the string returned by reference (inlined
// basic_string(basic_string&&): local buffer copied with (len+1) & 0x3f bytes).
inline void MoveFromRef(RawString* d, RawString* r) {
    d->p = d->buf;
    if (r->p == r->buf) {
        std::uint32_t k = static_cast<std::uint32_t>(r->n + 1) & 0x3f;
        for (std::uint32_t i = 0; i < k; ++i) d->buf[i] = r->buf[i];
    } else {
        d->p = r->p;
        d->cap = r->cap;
    }
    std::uint64_t n = r->n;
    r->p = r->buf;
    r->buf[0] = 0;
    r->n = 0;
    d->n = n;
}

// operator+(std::string&&, std::string&&) (libstdc++ inline): insert lhs at
// the front of rhs when only rhs has the capacity, else append rhs to lhs.
inline void ConcatMove(RawString* out, RawString* lhs, RawString* rhs) {
    std::uint64_t size = lhs->n + rhs->n;
    std::uint64_t lcap = lhs->p == lhs->buf ? 15 : lhs->cap;
    RawString* r;
    if (size > lcap && rhs->p != rhs->buf && rhs->cap >= size) {
        r = sub_140acf670(rhs, 0, 0, lhs->p, lhs->n);
    } else {
        CheckAppend(lhs->n, rhs->n);
        r = sub_140ad2390(lhs, rhs->p, rhs->n);
    }
    MoveFromRef(out, r);
}

// lhs + literal (operator+(string&&, const char*) inlined to _M_append).
inline void AppendMove(RawString* out, RawString* lhs, const char* p, std::uint64_t n) {
    CheckAppend(lhs->n, n);
    MoveFromRef(out, sub_140ad2390(lhs, p, n));
}

// Live log vector<std::string> at 0x140deecf0: push_back(const string&).
inline void PushLiveLog(RawString* s) {
    RawString*& end = GB_G(RawString*, 0x140deecf8);
    if (end == GB_G(RawString*, 0x140deed00)) {
        sub_14008a470(GB_GP(void, 0x140deecf0), s);
    } else {
        RawString* e = end;
        std::uint64_t n = s->n;
        e->p = e->buf;
        sub_1400883a0(e, s->p, n);
        end = end + 1;
    }
}

// Logs the record with "LIVE rx %s" and flushes stdout.
inline void PrintLiveRx(RawString* s) {
    sub_140305160(Lit(0x140c3dda8), s->p);
    fflush(__acrt_iob_func(1));
}

// Time stamp used by the records: App+0x1cc when App+0x1e4 is set, else +0x1d4.
inline std::uint32_t RecordTime() {
    if (F<std::uint8_t>(sub_140008d50(), 0x1e4) != 0) return F<std::uint32_t>(sub_140008d50(), 0x1cc);
    return F<std::uint32_t>(sub_140008d50(), 0x1d4);
}

// std::to_string(int) inlined (reserve + __to_chars_10_impl).
void InlineToString(RawString* s, std::int32_t v) {
    std::uint32_t neg = static_cast<std::uint32_t>(v) >> 31;
    std::uint32_t u = v < 0 ? 0u - static_cast<std::uint32_t>(v) : static_cast<std::uint32_t>(v);
    std::uint32_t len = 1;
    if (u > 9) {
        std::uint32_t w = u;
        std::uint32_t n = 1;
        for (;;) {
            if (w < 100) { len = n + 1; break; }
            if (w < 1000) { len = n + 2; break; }
            if (w < 10000) { len = n + 3; break; }
            if (w < 100000) { len = n + 4; break; }
            w /= 10000u;
            n += 4;
        }
    }
    std::uint32_t total = neg + len;
    s->buf[0] = 0;
    s->n = 0;
    s->p = s->buf;
    sub_140ad2260(s, total);
    s->p[0] = '-';
    char* first = s->p + neg;
    static constexpr char kDigits[201] =
        "0001020304050607080910111213141516171819"
        "2021222324252627282930313233343536373839"
        "4041424344454647484950515253545556575859"
        "6061626364656667686970717273747576777879"
        "8081828384858687888990919293949596979899";
    std::uint32_t pos = len - 1;
    while (u >= 100) {
        std::uint32_t num = (u % 100) * 2;
        u /= 100;
        first[pos] = kDigits[num + 1];
        first[pos - 1] = kDigits[num];
        pos -= 2;
    }
    if (u >= 10) {
        std::uint32_t num = u * 2;
        first[1] = kDigits[num + 1];
        first[0] = kDigits[num];
    } else {
        first[0] = static_cast<char>('0' + u);
    }
    s->p[total] = 0;
    s->n = total;
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x1403d1500 (3055 bytes): fishing start/stop record
// "fishing|start|<a>|<b>|<c>|t=<time>" ("stop|" when start == 0).  Counts the
// event (+0x40 start / +0x44 stop of 0x140deeca0) when `a` matches the
// filter at +0x4c or the filter is negative.
void sub_1403d1500(std::int32_t a, std::uint8_t start, std::int32_t b, std::int32_t c) {
    std::int32_t filt = GB_G(std::int32_t, 0x140deecec);
    std::uint32_t hit = static_cast<std::uint32_t>(a == filt) | (static_cast<std::uint32_t>(filt) >> 31);
    if (start != 0) {
        GB_G(std::uint32_t, 0x140deece0) += hit;
    } else {
        GB_G(std::uint32_t, 0x140deece4) += hit;
    }
    std::uint32_t t = RecordTime();
    OwnedStr s_t;
    sub_140001770(&s_t.s, t);
    OwnedStr s_c;
    sub_140001520(&s_c.s, c);
    OwnedStr s_b;
    sub_140001520(&s_b.s, b);
    OwnedStr s_a;
    sub_140001520(&s_a.s, a);
    const char* what = start != 0 ? Lit(0x140c3df30) : Lit(0x140c3df37);  // "start|" / "stop|"
    OwnedStr s0;
    std::memcpy(s0.s.buf, "fishing|", 8);
    s0.s.buf[8] = 0;
    s0.s.n = 8;
    std::uint64_t wl = strlen(what);
    OwnedStr t1;
    MoveFromRef(&t1.s, sub_140ad2390(&s0.s, what, wl));
    OwnedStr t2;
    sub_140077ea0(&t2.s, &t1.s, &s_a.s);
    OwnedStr t3;
    AppendMove(&t3.s, &t2.s, Lit(0x140c3df3d), 1);  // "|"
    OwnedStr t4;
    ConcatMove(&t4.s, &t3.s, &s_b.s);
    OwnedStr t5;
    AppendMove(&t5.s, &t4.s, Lit(0x140c3df3d), 1);  // "|"
    OwnedStr t6;
    ConcatMove(&t6.s, &t5.s, &s_c.s);
    OwnedStr t7;
    AppendMove(&t7.s, &t6.s, Lit(0x140c3df3f), 3);  // "|t="
    OwnedStr t8;
    ConcatMove(&t8.s, &t7.s, &s_t.s);
    PushLiveLog(&t8.s);
    PrintLiveRx(&t8.s);
    t8.Release();
    t7.Release();
    t6.Release();
    t5.Release();
    t4.Release();
    t3.Release();
    t2.Release();
    t1.Release();
    s0.Release();
    s_a.Release();
    s_b.Release();
    s_c.Release();
    s_t.Release();
}

// 0x1403d20f0 (19 bytes): callback adapter, drops its context argument.
void sub_1403d20f0(void* /*ctx*/, std::int32_t a, std::uint8_t start, std::int32_t b, std::int32_t c) {
    ::sub_1403d1500(a, start, b, c);
}

// 0x1403d2110 (2852 bytes): effect record "effect|<id>|<a>|<b>|t=<time>";
// counts id 34 at +0x48 of 0x140deeca0.
void sub_1403d2110(std::uint32_t id, float a, float b) {
    if (id == 0x22) GB_G(std::uint32_t, 0x140deece8) += 1;
    std::uint32_t t = RecordTime();
    OwnedStr s_t;
    sub_140001770(&s_t.s, t);
    OwnedStr s_b;
    sub_140001520(&s_b.s, static_cast<std::int32_t>(b));
    OwnedStr s_a;
    sub_140001520(&s_a.s, static_cast<std::int32_t>(a));
    OwnedStr s_id;
    sub_140001770(&s_id.s, id);
    OwnedStr t1;
    MoveFromRef(&t1.s, sub_140acf670(&s_id.s, 0, 0, Lit(0x140c3df43), 7));  // "effect|"
    OwnedStr t2;
    AppendMove(&t2.s, &t1.s, Lit(0x140c3df3d), 1);
    OwnedStr t3;
    ConcatMove(&t3.s, &t2.s, &s_a.s);
    OwnedStr t4;
    AppendMove(&t4.s, &t3.s, Lit(0x140c3df3d), 1);
    OwnedStr t5;
    ConcatMove(&t5.s, &t4.s, &s_b.s);
    OwnedStr t6;
    AppendMove(&t6.s, &t5.s, Lit(0x140c3df3f), 3);
    OwnedStr t7;
    ConcatMove(&t7.s, &t6.s, &s_t.s);
    PushLiveLog(&t7.s);
    PrintLiveRx(&t7.s);
    t7.Release();
    t6.Release();
    t5.Release();
    t4.Release();
    t3.Release();
    t2.Release();
    t1.Release();
    s_id.Release();
    s_a.Release();
    s_b.Release();
    s_t.Release();
}

// 0x1403d2c40 (13 bytes): callback adapter.
void sub_1403d2c40(void* /*ctx*/, std::uint32_t id, float a, float b) { ::sub_1403d2110(id, a, b); }

// 0x1403d2c50 (2751 bytes): sound record "sound|<name>|<x/32>|<y/32>|t=<time>".
void sub_1403d2c50(float x, float y, RawString* name) {
    std::uint32_t t = RecordTime();
    OwnedStr s_t;
    sub_140001770(&s_t.s, t);
    OwnedStr s_y;
    sub_140001520(&s_y.s, static_cast<std::int32_t>(y * 0.03125f));
    OwnedStr s_x;
    sub_140001520(&s_x.s, static_cast<std::int32_t>(x * 0.03125f));
    std::uint64_t nl = name->n;
    const char* np = name->p;
    OwnedStr s0;
    sub_140ad2260(&s0.s, nl + 6);
    CheckAppend(s0.s.n, 6);
    sub_140ad2390(&s0.s, Lit(0x140c3df4b), 6);  // "sound|"
    CheckAppend(s0.s.n, nl);
    sub_140ad2390(&s0.s, np, nl);
    OwnedStr t1;
    AppendMove(&t1.s, &s0.s, Lit(0x140c3df3d), 1);
    OwnedStr t2;
    ConcatMove(&t2.s, &t1.s, &s_x.s);
    OwnedStr t3;
    AppendMove(&t3.s, &t2.s, Lit(0x140c3df3d), 1);
    OwnedStr t4;
    ConcatMove(&t4.s, &t3.s, &s_y.s);
    OwnedStr t5;
    AppendMove(&t5.s, &t4.s, Lit(0x140c3df3f), 3);
    OwnedStr t6;
    ConcatMove(&t6.s, &t5.s, &s_t.s);
    PushLiveLog(&t6.s);
    PrintLiveRx(&t6.s);
    t6.Release();
    t5.Release();
    t4.Release();
    t3.Release();
    t2.Release();
    t1.Release();
    s0.Release();
    s_x.Release();
    s_y.Release();
    s_t.Release();
}

// 0x1403d3710 (14 bytes): callback adapter.
void sub_1403d3710(void* /*ctx*/, float x, float y, RawString* name) { ::sub_1403d2c50(x, y, name); }

// 0x1403d3720 (1514 bytes): bubble record "bubble|<net id>|<text>".
void sub_1403d3720(void* /*ctx*/, std::int32_t net_id, RawString* text) {
    OwnedStr s0;
    InlineToString(&s0.s, net_id);
    OwnedStr t1;
    MoveFromRef(&t1.s, sub_140acf670(&s0.s, 0, 0, Lit(0x140c3df52), 7));  // "bubble|"
    OwnedStr t2;
    AppendMove(&t2.s, &t1.s, Lit(0x140c3df3d), 1);
    OwnedStr t3;
    AppendMove(&t3.s, &t2.s, text->p, text->n);
    PushLiveLog(&t3.s);
    PrintLiveRx(&t3.s);
    t3.Release();
    t2.Release();
    t1.Release();
    s0.Release();
}

namespace {

// std::map<unsigned, unsigned> node: _Rb_tree_node_base (color, parent,
// left, right) + key +0x20 + value +0x24.
struct MapNode {
    std::uint32_t color;
    std::uint32_t pad;
    MapNode* parent;
    MapNode* left;
    MapNode* right;
    std::uint32_t key;
    std::uint32_t value;
};
static_assert(offsetof(MapNode, left) == 0x10);
static_assert(offsetof(MapNode, right) == 0x18);
static_assert(offsetof(MapNode, key) == 0x20);
static_assert(offsetof(MapNode, value) == 0x24);
static_assert(sizeof(MapNode) == 0x28);

// _Rb_tree: compare (empty) +0, header +0x8 (root +0x10, leftmost +0x18,
// rightmost +0x20), node count +0x28.
struct MapTree {
    std::uint64_t cmp;
    std::uint32_t hdr_color;
    std::uint32_t hdr_pad;
    MapNode* root;
    MapNode* leftmost;
    MapNode* rightmost;
    std::uint64_t count;
    MapNode* header() { return reinterpret_cast<MapNode*>(&hdr_color); }
};
static_assert(offsetof(MapTree, root) == 0x10);
static_assert(offsetof(MapTree, leftmost) == 0x18);
static_assert(offsetof(MapTree, rightmost) == 0x20);
static_assert(offsetof(MapTree, count) == 0x28);

struct InsPos {
    MapNode* x;
    MapNode* p;
};

InsPos GetInsertUniquePos(MapTree* t, std::uint32_t k) {
    MapNode* x = t->root;
    MapNode* y = t->header();
    bool comp = true;
    while (x != nullptr) {
        y = x;
        comp = k < x->key;
        x = comp ? x->left : x->right;
    }
    MapNode* j = y;
    if (comp) {
        if (j == t->leftmost) return {nullptr, y};
        j = static_cast<MapNode*>(sub_140aec1b0(j));
    }
    if (j->key < k) return {nullptr, y};
    return {j, nullptr};
}

InsPos GetInsertHintUniquePos(MapTree* t, MapNode* pos, std::uint32_t k) {
    if (pos == t->header()) {
        if (t->count != 0 && t->rightmost->key < k) return {nullptr, t->rightmost};
        return GetInsertUniquePos(t, k);
    }
    if (k < pos->key) {
        if (pos == t->leftmost) return {t->leftmost, t->leftmost};
        MapNode* before = static_cast<MapNode*>(sub_140aec1b0(pos));
        if (before->key < k) {
            if (before->right == nullptr) return {nullptr, before};
            return {pos, pos};
        }
        return GetInsertUniquePos(t, k);
    }
    if (pos->key < k) {
        if (pos == t->rightmost) return {nullptr, t->rightmost};
        MapNode* after = static_cast<MapNode*>(sub_140aec260(pos));
        if (k < after->key) {
            if (pos->right == nullptr) return {nullptr, pos};
            return {after, after};
        }
        return GetInsertUniquePos(t, k);
    }
    return {pos, nullptr};
}

// Inlined libstdc++ _Sp_counted_base::_M_release.
inline void SpRelease(void* ctrl) {
    if (F<std::uint64_t>(ctrl, 8) == 0x100000001ull) {
        F<std::uint64_t>(ctrl, 8) = 0;
        GB_VCALL(void(void*), ctrl, 0x10)(ctrl);
        GB_VCALL(void(void*), ctrl, 0x18)(ctrl);
    } else if (__atomic_sub_fetch(&F<std::int32_t>(ctrl, 8), 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(ctrl);
    }
}

inline void StrFreeAt(char* base, std::uintptr_t off) { InlineStrFree(reinterpret_cast<RawString*>(base + off)); }

}  // namespace

// 0x1403d3d10 (806 bytes): std::map<unsigned, unsigned>::_M_emplace_hint_unique
// (hint, piecewise_construct, tuple<const unsigned&>, tuple<>) clone; the
// key tuple is passed by pointer.  Returns the node holding the key.
void* sub_1403d3d10(void* tree, void* hint, const std::uint32_t** key_tuple) {
    MapTree* t = static_cast<MapTree*>(tree);
    MapNode* z = static_cast<MapNode*>(sub_140af2030(sizeof(MapNode)));
    z->value = 0;
    std::uint32_t k = **key_tuple;
    z->key = k;
    InsPos r = GetInsertHintUniquePos(t, static_cast<MapNode*>(hint), k);
    if (r.p != nullptr) {
        bool left = r.x != nullptr || r.p == t->header() || k < r.p->key;
        sub_140aecde0(left, z, r.p, t->header());
        t->count += 1;
        return z;
    }
    sub_140af1ff0(z, sizeof(MapNode));
    return r.x;
}

// 0x1403d4040 (608 bytes): keyed live log record "<key>|<msg>" pushed into
// the vector<std::string> at 0x140def098 and printed as "LIVE rx %s: %s".
// A console message announcing "Today is ... Geiger Day!" sets 0x140def170.
std::int32_t sub_1403d4040(RawString* key, RawString* msg) {
    std::uint64_t n = key->n;
    const char* p = key->p;
    if (n == 7) {
        std::uint32_t w0;
        std::uint32_t w3;
        std::memcpy(&w0, p, 4);
        std::memcpy(&w3, p + 3, 4);
        if (w0 == 0x736e6f63u && w3 == 0x656c6f73u) {  // "console"
            if (sub_140a3ac60(msg, Lit(0x140c3df62), 0, 9) != ~0ull &&      // "Today is "
                sub_140a3ac60(msg, Lit(0x140c3df6c), 0, 11) != ~0ull) {     // "Geiger Day!"
                GB_G(std::uint8_t, 0x140def170) = 1;
            }
            p = key->p;
            n = key->n;
        }
    }
    {
        OwnedStr s;
        sub_140ad2260(&s.s, n + 1);
        CheckAppend(s.s.n, n);
        sub_140ad2390(&s.s, p, n);
        CheckAppend(s.s.n, 1);
        sub_140ad2390(&s.s, Lit(0x140c3df3d), 1);
        std::uint64_t mn = msg->n;
        const char* mp = msg->p;
        CheckAppend(s.s.n, mn);
        RawString* r = sub_140ad2390(&s.s, mp, mn);
        {
            OwnedStr t;
            MoveFromRef(&t.s, r);
            sub_14015d8b0(GB_GP(void, 0x140def098), &t.s);
            t.Release();
        }
        s.Release();
    }
    sub_140305160(Lit(0x140c3df78), key->p, msg->p);  // "LIVE rx %s: %s"
    return fflush(__acrt_iob_func(1));
}

// 0x1403d42a0 (108 bytes): std::function<void(const std::string&)> invoker
// of the console hook: records the message under the key "console".
void sub_1403d42a0(void* /*functor*/, RawString* msg) {
    OwnedStr key;
    std::memcpy(key.s.buf, "console", 8);
    key.s.n = 7;
    ::sub_1403d4040(&key.s, msg);
    key.Release();
}

// 0x1403d4310 (1234 bytes): bubble callback of the geiger scenario: records
// "<net id>|<text>" under the key "bubble".
void sub_1403d4310(void* /*ctx*/, std::int32_t net_id, RawString* text) {
    OwnedStr s0;
    InlineToString(&s0.s, net_id);
    OwnedStr t1;
    MoveFromRef(&t1.s, sub_140ad2390(&s0.s, Lit(0x140c3df3d), 1));
    OwnedStr t2;
    AppendMove(&t2.s, &t1.s, text->p, text->n);
    OwnedStr key;
    std::memcpy(key.s.buf, "bubble", 7);
    key.s.n = 6;
    ::sub_1403d4040(&key.s, &t2.s);
    key.Release();
    t2.Release();
    t1.Release();
    s0.Release();
}

// 0x1403d47f0 (108 bytes): std::function invoker of the overlay hook: records
// the message under the key "overlay".
void sub_1403d47f0(void* /*functor*/, RawString* msg) {
    OwnedStr key;
    std::memcpy(key.s.buf, "overlay", 8);
    key.s.n = 7;
    ::sub_1403d4040(&key.s, msg);
    key.Release();
}

// 0x1403d7940 (330 bytes): destructor of a record with std::string members at
// +0x0/+0x20/+0x40/+0x60/+0x80/+0xa0/+0x128 and a shared_ptr control block
// at +0x158.
void sub_1403d7940(char* self) {
    void* c = F<void*>(self, 0x158);
    if (c != nullptr) SpRelease(c);
    StrFreeAt(self, 0x128);
    StrFreeAt(self, 0xa0);
    StrFreeAt(self, 0x80);
    StrFreeAt(self, 0x60);
    StrFreeAt(self, 0x40);
    StrFreeAt(self, 0x20);
    StrFreeAt(self, 0x0);
}

// 0x1403d7a90 (566 bytes): copy assignment of a 0x198-byte record:
// u64 +0x0/+0x8/+0x10, strings +0x18..+0xd8 (stride 0x20), POD +0xf8..+0x15f,
// string +0x160, u64 +0x180/+0x188, shared_ptr control block +0x190.
// Returns the source control block pointer (rax of the original).
void* sub_1403d7a90(char* dst, const char* src) {
    F<std::uint64_t>(dst, 0x0) = F<std::uint64_t>(src, 0x0);
    F<std::uint64_t>(dst, 0x8) = F<std::uint64_t>(src, 0x8);
    F<std::uint64_t>(dst, 0x10) = F<std::uint64_t>(src, 0x10);
    sub_140ad2440(dst + 0x18, src + 0x18);
    sub_140ad2440(dst + 0x38, src + 0x38);
    sub_140ad2440(dst + 0x58, src + 0x58);
    sub_140ad2440(dst + 0x78, src + 0x78);
    sub_140ad2440(dst + 0x98, src + 0x98);
    sub_140ad2440(dst + 0xb8, src + 0xb8);
    sub_140ad2440(dst + 0xd8, src + 0xd8);
    std::uint32_t v150 = F<std::uint32_t>(src, 0x150);
    std::memcpy(dst + 0xf8, src + 0xf8, 0x30);
    F<std::uint64_t>(dst, 0x128) = F<std::uint64_t>(src, 0x128);
    F<std::uint64_t>(dst, 0x130) = F<std::uint64_t>(src, 0x130);
    F<std::uint64_t>(dst, 0x138) = F<std::uint64_t>(src, 0x138);
    F<std::uint64_t>(dst, 0x140) = F<std::uint64_t>(src, 0x140);
    std::uint64_t v148 = F<std::uint64_t>(src, 0x148);
    F<std::uint32_t>(dst, 0x150) = v150;
    std::uint32_t v154 = F<std::uint32_t>(src, 0x154);
    F<std::uint64_t>(dst, 0x148) = v148;
    F<std::uint32_t>(dst, 0x154) = v154;
    F<std::uint32_t>(dst, 0x158) = F<std::uint32_t>(src, 0x158);
    F<std::uint8_t>(dst, 0x15c) = F<std::uint8_t>(src, 0x15c);
    F<std::uint8_t>(dst, 0x15d) = F<std::uint8_t>(src, 0x15d);
    F<std::uint8_t>(dst, 0x15e) = F<std::uint8_t>(src, 0x15e);
    F<std::uint8_t>(dst, 0x15f) = F<std::uint8_t>(src, 0x15f);
    sub_140ad2440(dst + 0x160, src + 0x160);
    F<std::uint64_t>(dst, 0x180) = F<std::uint64_t>(src, 0x180);
    F<std::uint64_t>(dst, 0x188) = F<std::uint64_t>(src, 0x188);
    void* nc = F<void*>(src, 0x190);
    void* oc = F<void*>(dst, 0x190);
    if (nc != oc) {
        if (nc != nullptr) {
            if (__atomic_fetch_add(&F<std::int32_t>(nc, 8), 1, __ATOMIC_ACQ_REL) == 0x7fffffff) __builtin_trap();
            oc = F<void*>(dst, 0x190);
        }
        if (oc != nullptr) SpRelease(oc);
        F<void*>(dst, 0x190) = nc;
    }
    return nc;
}

// 0x1403d7cd0 (453 bytes): std::vector<record 0x198>::~vector.
void sub_1403d7cd0(char** vec) {
    char* e = vec[1];
    char* b = vec[0];
    if (e != b) {
        for (char* it = b; it != e; it += 0x198) {
            void* c = F<void*>(it, 0x190);
            if (c != nullptr) SpRelease(c);
            StrFreeAt(it, 0x160);
            StrFreeAt(it, 0xd8);
            StrFreeAt(it, 0xb8);
            StrFreeAt(it, 0x98);
            StrFreeAt(it, 0x78);
            StrFreeAt(it, 0x58);
            StrFreeAt(it, 0x38);
            StrFreeAt(it, 0x18);
        }
        b = vec[0];
    }
    if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(vec[2] - b));
}

// 0x1403db4e0 (40 bytes): atexit destructor of the static std::function at
// 0x140def1a0 (manager at +0x10, op 3 = destroy).
void sub_1403db4e0() {
    using Mgr = void (*)(void*, void*, int);
    Mgr m = GB_G(Mgr, 0x140def1b0);
    if (m != nullptr) m(GB_GP(void, 0x140def1a0), GB_GP(void, 0x140def1a0), 3);
}

namespace {
// std::function manager of an empty (stateless) lambda: op 0 stores the
// typeinfo, op 1 the functor address, clone/destroy are no-ops.
inline bool EmptyLambdaManager(void** dest, void* src, int op, const void* ti) {
    if (op == 0) {
        *dest = const_cast<void*>(ti);
    } else if (op == 1) {
        *dest = src;
    }
    return false;
}
}  // namespace

// 0x1403db510 / 0x1403db540 / 0x1403db570 (45 bytes each): managers of three
// empty lambdas (typeinfo 0x140c41010 / 0x140c41170 / 0x140c41020).
bool sub_1403db510(void** dest, void* src, int op) { return EmptyLambdaManager(dest, src, op, GB_GP(void, 0x140c41010)); }
bool sub_1403db540(void** dest, void* src, int op) { return EmptyLambdaManager(dest, src, op, GB_GP(void, 0x140c41170)); }
bool sub_1403db570(void** dest, void* src, int op) { return EmptyLambdaManager(dest, src, op, GB_GP(void, 0x140c41020)); }

}  // namespace gt::testharness

GB_HOOK(0x1403d1500, gt::testharness::sub_1403d1500)
GB_HOOK(0x1403d20f0, gt::testharness::sub_1403d20f0)
GB_HOOK(0x1403d2110, gt::testharness::sub_1403d2110)
GB_HOOK(0x1403d2c40, gt::testharness::sub_1403d2c40)
GB_HOOK(0x1403d2c50, gt::testharness::sub_1403d2c50)
GB_HOOK(0x1403d3710, gt::testharness::sub_1403d3710)
GB_HOOK(0x1403d3720, gt::testharness::sub_1403d3720)
GB_HOOK(0x1403d3d10, gt::testharness::sub_1403d3d10)
GB_HOOK(0x1403d4040, gt::testharness::sub_1403d4040)
GB_HOOK(0x1403d42a0, gt::testharness::sub_1403d42a0)
GB_HOOK(0x1403d4310, gt::testharness::sub_1403d4310)
GB_HOOK(0x1403d47f0, gt::testharness::sub_1403d47f0)
GB_HOOK(0x1403d7940, gt::testharness::sub_1403d7940)
GB_HOOK(0x1403d7a90, gt::testharness::sub_1403d7a90)
GB_HOOK(0x1403d7cd0, gt::testharness::sub_1403d7cd0)
GB_HOOK(0x1403db4e0, gt::testharness::sub_1403db4e0)
GB_HOOK(0x1403db510, gt::testharness::sub_1403db510)
GB_HOOK(0x1403db540, gt::testharness::sub_1403db540)
GB_HOOK(0x1403db570, gt::testharness::sub_1403db570)
