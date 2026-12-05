// Batch gt-0075 (index 74): gt-app functions 0x140146930..0x14014d450
// ("menus / HUD / GUI components", "chat / console"), translated from the
// original disassembly (rebuild-asm/text/chunks/140146930.asm and objdump of
// the release image) with the ida-full Hex-Rays output as a guide.  The
// exception tables (LSDA in .xdata) were decoded to reproduce cleanups and
// the typed catch clauses.
//
// All functions operate on the large game/app object (same object as
// gt-0069/gt-0071: +0xa28 state, +0xd40.. download state, +0x13b0 worker,
// +0x13b8 "items.dat cache" record, +0x1440 queue, +0x32c0 cache base path,
// +0x3300 server host, +0x3320 path prefix, +0x3358.. pending item asset,
// +0x33a0 relative asset path).  Fields are reached through GB_FIELD.
//
//   0x14014b570  start an item-asset download: parse "host[:port]" (+0x3300,
//                default port 80), validate it, build the relative path, or -
//                when the cache record flag +0x13b8 is set - hand it to the
//                cache worker (catch (const std::exception&) reports what()).
//   0x14014bcb0  finish an item-asset download: djb-like hash
//                (h = rol(h,5) + byte, seed 0x55555555) compared with +0x339c;
//                on mismatch resets the worker/queue state; on match writes
//                "<base><path>.part", renames it into place and continues.
//   0x14014c5d0  apply a resolved item-cache location (type1/<a>/<b>/), create
//                directories, notify listeners.
//
//   0x14014a540  item-cache refresh: 13 std::function callbacks for 0x1407c78e0
//                (catch (const std::invalid_argument&) sends
//                "action|refresh_item_data") plus the GT_VERIFY_ITEM_CACHE_*
//                native verification checks.
//
// Not converted here (see manifest): 0x140146930, 0x14014d450.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <exception>
#include <new>
#include <stdexcept>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

// catch (const std::exception&): g++ for mingw always emits a COMDAT copy of
// typeinfo for std::exception (name "St9exception") whose vptr is
// __cxxabiv1::__class_type_info's vtable + 16.  That vtable is not exported
// as a symbol of the original image, so a COMDAT replica is provided here
// whose slots point at the ORIGINAL __class_type_info members (original
// vtable at 0x140d10e70).  libsupc++ compares type_info by name
// (type_info::__equal 0x140a847f0: strcmp unless the name starts with '*'),
// so the replica matches the original std::exception typeinfo (0x140ba6cc0)
// and its derived classes exactly as the original catch clause does.
__asm__(".section .rdata$_ZTVN10__cxxabiv117__class_type_infoE,\"dr\"\n"
        ".linkonce discard\n"
        ".globl _ZTVN10__cxxabiv117__class_type_infoE\n"
        ".p2align 4\n"
        "_ZTVN10__cxxabiv117__class_type_infoE:\n"
        ".quad 0\n"
        ".quad gb_image_base + 0xd0c5d0\n"   // typeinfo for __cxxabiv1::__class_type_info
        ".quad gb_image_base + 0xa26bc0\n"   // ~__class_type_info (D1)
        ".quad gb_image_base + 0xa26b90\n"   // ~__class_type_info (D0)
        ".quad gb_image_base + 0xa847e0\n"   // type_info::__is_pointer_p
        ".quad gb_image_base + 0xa847e0\n"   // type_info::__is_function_p
        ".quad gb_image_base + 0xa293a0\n"   // __do_catch
        ".quad gb_image_base + 0xa29440\n"   // __do_upcast(const __class_type_info*, void**)
        ".quad gb_image_base + 0xa29410\n"   // __do_upcast(..., __upcast_result&)
        ".quad gb_image_base + 0xa294d0\n"   // __do_dyncast
        ".quad gb_image_base + 0xa29550\n"   // __do_find_public_src
        ".text\n");
// Same for __cxxabiv1::__si_class_type_info (original vtable at 0x140d10fb0),
// needed by the COMDAT typeinfo of std::invalid_argument / std::logic_error.
__asm__(".section .rdata$_ZTVN10__cxxabiv120__si_class_type_infoE,\"dr\"\n"
        ".linkonce discard\n"
        ".globl _ZTVN10__cxxabiv120__si_class_type_infoE\n"
        ".p2align 4\n"
        "_ZTVN10__cxxabiv120__si_class_type_infoE:\n"
        ".quad 0\n"
        ".quad gb_image_base + 0xd0c660\n"   // typeinfo for __cxxabiv1::__si_class_type_info
        ".quad gb_image_base + 0xa26ce0\n"   // ~__si_class_type_info (D1)
        ".quad gb_image_base + 0xa26cb0\n"   // ~__si_class_type_info (D0)
        ".quad gb_image_base + 0xa847e0\n"   // type_info::__is_pointer_p
        ".quad gb_image_base + 0xa847e0\n"   // type_info::__is_function_p
        ".quad gb_image_base + 0xa293a0\n"   // __class_type_info::__do_catch
        ".quad gb_image_base + 0xa29440\n"   // __class_type_info::__do_upcast(..., void**)
        ".quad gb_image_base + 0xa29860\n"   // __do_upcast(..., __upcast_result&)
        ".quad gb_image_base + 0xa298b0\n"   // __do_dyncast
        ".quad gb_image_base + 0xa299c0\n"   // __do_find_public_src
        ".text\n");

namespace gt::ui {
// layout: std::__cxx11::basic_string<char> (GCC 16 ABI)
struct Str75 {
    char* p;                  // +0x00
    std::uint64_t len;        // +0x08
    union {
        char buf[16];         // +0x10
        std::uint64_t cap;
    };
};
static_assert(offsetof(Str75, len) == 0x08);
static_assert(offsetof(Str75, buf) == 0x10);
static_assert(sizeof(Str75) == 0x20);

// layout: std::function<...> as stored by libstdc++ (functor storage 16 bytes,
// manager, invoker)
struct Func75 {
    std::uint8_t storage[16];           // +0x00
    void (*manager)(void*, void*, int); // +0x10
    void* invoker;                      // +0x18
};
static_assert(offsetof(Func75, manager) == 0x10);
static_assert(sizeof(Func75) == 0x20);

// layout: options record passed to 0x1407920f0 (destroyed by 0x14000dda0):
// two ints (0x100000002), flag bytes +5/+6, two strings, a std::function.
struct PathOpts75 {
    std::uint32_t a0;          // +0x00 (= 2)
    std::uint8_t a4;           // +0x04 (= 1)
    std::uint8_t flag5;        // +0x05
    std::uint8_t flag6;        // +0x06
    std::uint8_t a7;           // +0x07
    Str75 s1;                  // +0x08
    Str75 s2;                  // +0x28
    Func75 fn;                 // +0x48
};
static_assert(offsetof(PathOpts75, flag5) == 0x05);
static_assert(offsetof(PathOpts75, s1) == 0x08);
static_assert(offsetof(PathOpts75, s2) == 0x28);
static_assert(offsetof(PathOpts75, fn) == 0x48);
static_assert(sizeof(PathOpts75) == 0x68);

// layout: result of 0x1408ed700 (destroyed by 0x1400052a0): flag + 4 strings.
struct CacheLoc75 {
    std::uint8_t flag;         // +0x00
    std::uint8_t unknown_1[7];
    Str75 s[4];                // +0x08, +0x28, +0x48, +0x68
};
static_assert(offsetof(CacheLoc75, s) == 0x08);
static_assert(sizeof(CacheLoc75) == 0x88);
}  // namespace gt::ui

extern "C" {
// runtime (bound to the original instances)
void sub_140af1ff0(void* p, std::uint64_t size);                          // operator delete(void*, size_t)
void sub_140acf650(gt::ui::Str75* s);                                     // string::_M_dispose
void sub_1400883a0(gt::ui::Str75* s, const char* b, std::uint64_t n);      // string::_M_construct<true>(p, n)
void sub_140088440(gt::ui::Str75* s, const char* b, const char* e, int);   // string::_M_construct(b, e)
void sub_140075c40(gt::ui::Str75* s, const char* cstr, void* alloc);       // string(const char*, const alloc&)
void sub_140ad2440(void* dst, const void* src);                           // string::_M_assign
void sub_140ad3540(void* dst, void* src);                                 // string::operator=(string&&)
gt::ui::Str75* sub_140ad2390(gt::ui::Str75* s, const char* p, std::uint64_t n);  // string::_M_append
gt::ui::Str75* sub_140ad0ee0(gt::ui::Str75* s, const char* cstr);        // string::append(const char*)
void sub_140ad1790(gt::ui::Str75* s, std::uint64_t n, char c);           // string::resize
void sub_140ad0e60(gt::ui::Str75* s, std::uint64_t pos, std::uint64_t n); // string::erase
std::uint64_t sub_140a3ad40(const void* s, char c, std::uint64_t pos);    // find(char, pos)
std::uint64_t sub_140a3aed0(const void* s, char c, std::uint64_t pos);    // rfind(char, pos)
std::uint64_t sub_140a3a820(const void* s, const char* set, std::uint64_t pos, std::uint64_t n);  // find_first_of
std::uint64_t sub_140a3aa60(const void* s, const char* set, std::uint64_t pos, std::uint64_t n);  // find_first_not_of
[[noreturn]] void sub_140b99a30(const char* what);                        // std::__throw_length_error
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);                    // std::__throw_out_of_range_fmt
[[noreturn]] void sub_140b99eb0(int err);                                 // std::__throw_system_error
void sub_140ace5a0(void* thread);                                         // std::thread::join
void sub_140ac04c0(void* ofs, const gt::ui::Str75* name, int mode);       // ofstream(const string&, openmode)
void sub_140ac0ba0(void* ofs);                                            // ~ofstream
void* sub_140a8bc70(void* os, const void* p, std::int64_t n);             // ostream::write
void* sub_140ab0eb0(void* filebuf);                                       // filebuf::close
void sub_140ae8be0(void* ios, int state);                                 // basic_ios::clear
int pthread_mutex_lock(void* m);
int pthread_mutex_unlock(void* m);
int rename(const char* from, const char* to);
int remove(const char* path);
int memcmp(const void* a, const void* b, std::size_t n);

// original code
void* sub_14030d300();
void sub_1407920f0(gt::ui::Str75* out, const void* in, gt::ui::PathOpts75* opts);
void sub_14000dda0(gt::ui::PathOpts75* opts);
void sub_14012ad30(void* self, gt::ui::Str75* msg);
void sub_1408ec2d0(gt::ui::Str75* out, void* rec, void* path);
void sub_1408e7320(void* worker_holder, gt::ui::Str75* s);
std::int32_t sub_14010dfa0(const char* s);
void sub_14008c300(gt::ui::Str75* out, const char* a, std::uint64_t an, const char* b, std::uint64_t bn);
void sub_140087fa0(gt::ui::Str75* out, const char* a, std::uint64_t an, const char* suffix);
void sub_140085a30(gt::ui::Str75* out, const char* a, const gt::ui::Str75* b);
std::uint8_t sub_1405e48e0(void* p);
std::uint64_t sub_1401305b0(void* self, std::int32_t code);
void sub_1405e3610(void* p);
void sub_140621fe0(gt::ui::Str75* base, gt::ui::Str75* rel);
void sub_140078500(void* dst, void* src);
void sub_1408e6b00(void* worker);
void sub_1408e7860(void* worker_holder);
void sub_140145b80(void* self);
void sub_1408ed700(gt::ui::CacheLoc75* out, gt::ui::Str75* a, gt::ui::Str75* b, void* ctx);
void sub_1400052a0(gt::ui::CacheLoc75* p);
void sub_1402c5220();
void sub_140089660(void* p);
void sub_14011fe60();
void sub_14009ef10(void* p, void* path);
void sub_140496270(void* p, void* rec, void* path);
void sub_14049f740(void* p, void* rec, void* path);
// 0x14014a540
char* getenv(const char* name);
void* sub_140af2030(std::uint64_t n);                                      // operator new
void* sub_140af2120(std::uint64_t n);                                      // __cxa_allocate_exception
void sub_140af2410(void* p);                                               // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* obj, void* tinfo, void (*dtor)(void*));  // __cxa_throw
void sub_140aa5ba0(void* obj, const char* what);                           // std::logic_error(const char*)
void sub_140aa5e20(void* obj);                                             // ~logic_error
[[noreturn]] void sub_140b99cb0();                                         // std::__throw_bad_function_call
void sub_140ad1160(void* str, const char* cstr);                           // string::assign(const char*)
void sub_140120240(void* out_vec, gt::ui::Str75* path);                    // read whole file
void sub_14009c180(void* vec, std::uint64_t n);
void sub_14073e880(void* p, std::int32_t v);
void* sub_14009c4a0(void* tree, void* hint, std::int32_t** key);
void* sub_1402c4840(void* p, std::int32_t a, std::int32_t b);
void sub_1402c4260();
void sub_140082e60(void* vec);
void sub_1405d5eb0(void* p);
void* sub_140008d50();
void sub_140305160(const char* msg, const char* result);
std::uint8_t sub_140319960(void* obj, void* fn, void* path);
void sub_140173430();
void sub_1401726f0();
void sub_140175300();
void sub_1401753c0();
void sub_1401740c0();
void sub_140175450();
void sub_140175650();
void sub_1401759f0();
void sub_140173af0();
void sub_140174880();
void sub_1401728b0();
void sub_140175820();
void sub_140173610();
void sub_14016ce30();
void sub_14016cbc0();
void sub_1407c78e0(std::int32_t id, gt::ui::Str75* host, gt::ui::Str75* prefix, gt::ui::Str75* host_copy,
                   void* callbacks);
}

namespace gt::ui {
namespace {

constexpr std::uint64_t kMaxLen75 = 0x7ffffffffffffffeull;

inline void Dispose(Str75* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// Owns a string constructed by original code; disposes it on scope exit
// (normal path and unwinding, like the original landing pads).
struct StrHolder {
    Str75 s;
    bool live = false;
    ~StrHolder() {
        if (live) Dispose(&s);
    }
    Str75* get() { return &s; }
    void release() {   // explicit destruction at the original point
        live = false;
        Dispose(&s);
    }
};

struct OptsHolder {
    PathOpts75 o;
    ~OptsHolder() { sub_14000dda0(&o); }
};

inline void InitOpts(PathOpts75* o) {
    o->a0 = 2;
    o->a4 = 1;
    o->flag5 = 0;
    o->flag6 = 0;
    o->a7 = 0;
    o->s1.p = o->s1.buf;
    o->s1.len = 0;
    o->s1.buf[0] = 0;
    o->s2.p = o->s2.buf;
    o->s2.len = 0;
    o->s2.buf[0] = 0;
    std::memset(&o->fn, 0, sizeof(o->fn));
}

inline void ConstructStr(StrHolder* h, const char* p, std::uint64_t n) {
    h->s.p = h->s.buf;
    sub_1400883a0(&h->s, p, n);
    h->live = true;
}

// Move-construct dst from *src (inlined basic_string(basic_string&&)).
inline void MoveConstruct(StrHolder* dst, Str75* src) {
    dst->s.p = dst->s.buf;
    if (src->p == src->buf) {
        std::memcpy(dst->s.buf, src->buf, src->len + 1);
    } else {
        dst->s.p = src->p;
        dst->s.cap = src->cap;
    }
    dst->s.len = src->len;
    src->p = src->buf;
    src->buf[0] = 0;
    src->len = 0;
    dst->live = true;
}

inline Str75* CheckedAppend(Str75* s, const char* p, std::uint64_t n) {
    if (kMaxLen75 - s->len < n) sub_140b99a30(GB_GP(const char, 0x140bdd37d));  // "basic_string::append"
    return sub_140ad2390(s, p, n);
}

// Report a message through 0x14012ad30 (string built from a C string).
inline void ReportMessage(void* self, const char* msg) {
    char alloc;
    StrHolder m;
    sub_140075c40(&m.s, msg, &alloc);
    m.live = true;
    sub_14012ad30(self, &m.s);
}

// Clears the queue object at *(self+0x1440): stop flag, join, then reset its
// vector under the mutex (inlined "state = {}" of the original).
inline void ResetQueue(std::uint8_t* self) {
    std::uint8_t* q = GB_FIELD(std::uint8_t*, self, 0x1440);
    __atomic_exchange_n(reinterpret_cast<std::uint8_t*>(q + 0x38), std::uint8_t{1}, __ATOMIC_SEQ_CST);
    if (GB_FIELD(std::uint64_t, q, 0x40) != 0) sub_140ace5a0(q + 0x40);
    int r = pthread_mutex_lock(q);
    if (r != 0) sub_140b99eb0(r);
    void* old = GB_FIELD(void*, q, 0x10);
    GB_FIELD(std::uint8_t, q, 0x8) = 0;
    if (old != nullptr)
        sub_140af1ff0(old, GB_FIELD(std::uint64_t, q, 0x30) - reinterpret_cast<std::uint64_t>(old));
    GB_FIELD(std::uint64_t, q, 0x10) = 0;
    GB_FIELD(std::uint64_t, q, 0x18) = 0;
    GB_FIELD(std::uint64_t, q, 0x20) = 0;
    GB_FIELD(std::uint64_t, q, 0x28) = 0;
    GB_FIELD(std::uint64_t, q, 0x30) = 0;
    pthread_mutex_unlock(q);
}

}  // namespace

// ---------------------------------------------------------------- 0x14014b570
void StartItemAssetDownload_14014b570(std::uint8_t* self, std::uint8_t* req) {
    if (GB_FIELD(std::uint8_t, self, 0x13b8) != 0) {
        OptsHolder opts;
        InitOpts(&opts.o);
        opts.o.flag5 = GB_FIELD(std::uint8_t, sub_14030d300(), 0x90);
        {
            StrHolder t;
            sub_1407920f0(&t.s, req, &opts.o);
            t.live = true;
            sub_140ad3540(self + 0x33a0, &t.s);
            t.live = false;
            sub_140acf650(&t.s);
        }
        sub_140ad2440(self + 0x3358, req);
        sub_140ad2440(self + 0x3378, req + 0x20);
        GB_FIELD(std::uint8_t, self, 0x3398) = GB_FIELD(std::uint8_t, req, 0x40);
        GB_FIELD(std::int32_t, self, 0x339c) = GB_FIELD(std::int32_t, req, 0x44);
        try {
            StrHolder t;
            sub_1408ec2d0(&t.s, self + 0x13b8, self + 0x33a0);
            t.live = true;
            sub_1408e7320(self + 0x13b0, &t.s);
            t.live = false;
            sub_140acf650(&t.s);
        } catch (const std::exception& e) {
            char alloc;
            StrHolder m;
            sub_140075c40(&m.s, e.what(), &alloc);
            m.live = true;
            sub_14012ad30(self, &m.s);
            m.live = false;
            sub_140acf650(&m.s);
            GB_FIELD(std::int32_t, self, 0xa28) = 9;
            return;
        }
        GB_FIELD(std::int32_t, self, 0xa28) = 10;
        return;
    }

    StrHolder host;   // rsp+0x50
    ConstructStr(&host, GB_FIELD(const char*, self, 0x3300), GB_FIELD(std::uint64_t, self, 0x3308));
    std::int32_t port = 80;
    std::uint64_t pos = sub_140a3ad40(&host.s, ':', 0);
    bool fail;
    if (pos != ~0ull) {
        std::uint64_t len = host.s.len;
        if (len < pos + 1)
            sub_140b99ad0(GB_GP(const char, 0x140bdd290), GB_GP(const char, 0x140bdd274), pos + 1, len);
        StrHolder num;   // rsp+0x90
        num.s.p = num.s.buf;
        sub_140088440(&num.s, host.s.p + pos + 1, host.s.p + len, 0);
        num.live = true;
        std::uint64_t nl = num.s.len;
        if (nl == 0 || nl > 5 ||
            sub_140a3aa60(&num.s, GB_GP(const char, 0x140bdd2c7), 0, 10) != ~0ull) {
            // "`4Unable to connect to the network.``"
            ReportMessage(self, GB_GP(const char, 0x140bdd2d8));
            GB_FIELD(std::int32_t, self, 0xa28) = 9;
            return;
        }
        port = sub_14010dfa0(num.s.p);
        sub_140ad1790(&host.s, pos, 0);
        num.live = false;
        sub_140acf650(&num.s);
        fail = static_cast<std::uint32_t>(port - 1) > 0xfffe;
    } else {
        fail = false;
    }
    if (!fail) {
        if (host.s.len == 0 ||
            sub_140a3a820(&host.s, GB_GP(const char, 0x140bdd2fe), 0, 5) != ~0ull ||
            sub_140a3a820(self + 0x3320, GB_GP(const char, 0x140bdd304), 0, 2) != ~0ull) {
            fail = true;
        }
    }
    if (fail) {
        ReportMessage(self, GB_GP(const char, 0x140bdd2d8));
        GB_FIELD(std::int32_t, self, 0xa28) = 9;
        return;
    }

    OptsHolder opts;
    InitOpts(&opts.o);
    opts.o.flag5 = GB_FIELD(std::uint8_t, sub_14030d300(), 0x90);
    StrHolder rel;   // rsp+0x30
    {
        StrHolder joined;   // rsp+0x90
        sub_14008c300(&joined.s, GB_FIELD(const char*, self, 0x3320), GB_FIELD(std::uint64_t, self, 0x3328),
                      GB_FIELD(const char*, req, 0x0), GB_FIELD(std::uint64_t, req, 0x8));
        joined.live = true;
        sub_1407920f0(&rel.s, &joined.s, &opts.o);
        rel.live = true;
        joined.live = false;
        sub_140acf650(&joined.s);
    }
    if (rel.s.len != 0 && rel.s.p[0] == '/') sub_140ad0e60(&rel.s, 0, 1);
    {
        StrHolder t;
        sub_1407920f0(&t.s, req, &opts.o);
        t.live = true;
        sub_140ad3540(self + 0x33a0, &t.s);
        t.live = false;
        sub_140acf650(&t.s);
    }
    {
        StrHolder relc;    // rsp+0x70
        ConstructStr(&relc, rel.s.p, rel.s.len);
        StrHolder hostc;   // rsp+0x90
        ConstructStr(&hostc, host.s.p, host.s.len);
        GB_FIELD(std::int32_t, self, 0xdac) = 1;
        sub_140ad2440(self + 0xd48, &hostc.s);
        GB_FIELD(std::int32_t, self, 0xda8) = port;
        sub_140ad2440(self + 0xd68, &relc.s);
        hostc.live = false;
        sub_140acf650(&hostc.s);
        relc.live = false;
        sub_140acf650(&relc.s);
    }
    sub_140ad2440(self + 0x3358, req);
    sub_140ad2440(self + 0x3378, req + 0x20);
    GB_FIELD(std::uint8_t, self, 0x3398) = GB_FIELD(std::uint8_t, req, 0x40);
    GB_FIELD(std::int32_t, self, 0xa28) = 10;
    GB_FIELD(std::int32_t, self, 0x339c) = GB_FIELD(std::int32_t, req, 0x44);
    if (sub_1405e48e0(self + 0xd40) == 0) sub_1401305b0(self, 1);
    rel.live = false;
    sub_140acf650(&rel.s);
    // opts destroyed (0x14000dda0), then host (_M_dispose) at scope exit.
}

// ---------------------------------------------------------------- 0x14014bcb0
void FinishItemAssetDownload_14014bcb0(std::uint8_t* self, const std::uint8_t* data, std::uint64_t size) {
    std::uint32_t h = 0x55555555u;
    for (const std::uint8_t* p = data; p != data + size; ++p) h = ((h << 5) | (h >> 27)) + *p;

    if (GB_FIELD(std::uint32_t, self, 0x339c) != h) {
        sub_1405e3610(self + 0xd40);
        std::uint8_t* w = GB_FIELD(std::uint8_t*, self, 0x13b0);
        __atomic_exchange_n(reinterpret_cast<std::uint8_t*>(w + 0x80), std::uint8_t{1}, __ATOMIC_SEQ_CST);
        if (GB_FIELD(std::uint64_t, w, 0x88) != 0) sub_140ace5a0(w + 0x88);
        int r = pthread_mutex_lock(w + 0x20);
        if (r != 0) sub_140b99eb0(r);
        std::uint64_t gen = GB_FIELD(std::uint64_t, w, 0x78);
        {
            // state = {} : int +0x28, string +0x30, string +0x50, int +0x70
            Str75 e1, e2;
            e1.p = e1.buf;
            e1.len = 0;
            e1.buf[0] = 0;
            e2.p = e2.buf;
            e2.len = 0;
            e2.buf[0] = 0;
            GB_FIELD(std::int32_t, w, 0x28) = 0;
            sub_140ad3540(w + 0x30, &e1);
            sub_140ad3540(w + 0x50, &e2);
            GB_FIELD(std::int32_t, w, 0x70) = 0;
            Dispose(&e2);
            Dispose(&e1);
        }
        GB_FIELD(std::uint64_t, w, 0x78) = gen + 1;
        pthread_mutex_unlock(w + 0x20);
        ResetQueue(self);
        if (GB_FIELD(std::uint8_t, self, 0x13b8) != 0) {
            // "Downloaded item asset failed integrity verification. Reconnect after ..."
            ReportMessage(self, GB_GP(const char, 0x140bdd308));
            GB_FIELD(std::int32_t, self, 0xa28) = 9;
            return;
        }
        sub_1401305b0(self, 0);
        return;
    }

    std::uint64_t slash = sub_140a3aed0(self + 0x33a0, '/', ~0ull);
    std::uint64_t rel_len = GB_FIELD(std::uint64_t, self, 0x33a8);
    if (slash != ~0ull) {
        std::uint64_t k = slash + 1;
        if (k > rel_len) k = rel_len;
        StrHolder dir;   // rsp+0x50
        dir.s.p = dir.s.buf;
        const char* rp = GB_FIELD(const char*, self, 0x33a0);
        sub_140088440(&dir.s, rp, rp + k, 0);
        dir.live = true;
        StrHolder base;  // rsp+0x80
        ConstructStr(&base, GB_FIELD(const char*, self, 0x32c0), GB_FIELD(std::uint64_t, self, 0x32c8));
        sub_140621fe0(&base.s, &dir.s);
        base.live = false;
        sub_140acf650(&base.s);
        dir.live = false;
        sub_140acf650(&dir.s);
        rel_len = GB_FIELD(std::uint64_t, self, 0x33a8);
    }
    StrHolder path;   // rsp+0x30
    sub_14008c300(&path.s, GB_FIELD(const char*, self, 0x32c0), GB_FIELD(std::uint64_t, self, 0x32c8),
                  GB_FIELD(const char*, self, 0x33a0), rel_len);
    path.live = true;

    struct OfsHolder {
        alignas(16) std::uint8_t f[0x1e0];   // std::ofstream (ios_base at +0xd8)
        bool live = false;
        ~OfsHolder() {
            if (live) sub_140ac0ba0(f);
        }
    } ofs;
    {
        StrHolder part;   // rsp+0x50
        sub_140087fa0(&part.s, path.s.p, path.s.len, GB_GP(const char, 0x140bdd370));   // ".part"
        part.live = true;
        sub_140ac04c0(ofs.f, &part.s, 0x24);
        ofs.live = true;
    }
    sub_140a8bc70(ofs.f, data, static_cast<std::int64_t>(size));
    if (sub_140ab0eb0(ofs.f + 8) == nullptr) {
        std::uint8_t* ios = ofs.f + *reinterpret_cast<const std::int64_t*>(*reinterpret_cast<std::uint8_t**>(ofs.f) - 0x18);
        sub_140ae8be0(ios, GB_FIELD(std::int32_t, ios, 0x20) | 4);
    }
    bool renamed = false;
    if ((GB_FIELD(std::uint8_t, ofs.f, 0xf8) & 5) == 0) {
        StrHolder part;
        sub_140087fa0(&part.s, path.s.p, path.s.len, GB_GP(const char, 0x140bdd370));
        part.live = true;
        int rr = rename(part.s.p, path.s.p);
        part.live = false;
        sub_140acf650(&part.s);
        renamed = rr == 0;
    }
    if (renamed) {
        sub_140078500(self + 0x33c0, self + 0x33a0);
        sub_1405e3610(self + 0xd40);
        sub_1408e6b00(GB_FIELD(void*, self, 0x13b0));
        ResetQueue(self);
        sub_140145b80(self);
        return;   // ~ofstream, then path disposed
    }
    {
        StrHolder part;
        sub_140087fa0(&part.s, path.s.p, path.s.len, GB_GP(const char, 0x140bdd370));
        part.live = true;
        remove(part.s.p);
        part.live = false;
        sub_140acf650(&part.s);
    }
    sub_1405e3610(self + 0xd40);
    sub_1408e7860(self + 0x13b0);
    ResetQueue(self);
    sub_1401305b0(self, 3);
}

// ---------------------------------------------------------------- 0x14014c5d0
void ApplyItemCacheLocation_14014c5d0(std::uint8_t* self, const Str75* name, const char* key_p,
                                      std::uint64_t key_n) {
    struct LocHolder {
        CacheLoc75 r;
        ~LocHolder() { sub_1400052a0(&r); }
    } loc;
    {
        StrHolder key;    // rsp+0xe0
        ConstructStr(&key, key_p, key_n);
        StrHolder nm;     // rsp+0xc0
        ConstructStr(&nm, name->p, name->len);
        sub_1408ed700(&loc.r, &nm.s, &key.s, self + 0x1488);
    }
    StrHolder cur;   // rsp+0x40
    if (loc.r.flag == 0) {
        ConstructStr(&cur, GB_FIELD(const char*, self, 0x32e0), GB_FIELD(std::uint64_t, self, 0x32e8));
    } else {
        // cur = <+0x32e0> + "type1/" + s[2] + "/" + s[3] + "/"
        StrHolder a;   // rsp+0x80
        sub_140087fa0(&a.s, GB_FIELD(const char*, self, 0x32e0), GB_FIELD(std::uint64_t, self, 0x32e8),
                      GB_GP(const char, 0x140bdd376));
        a.live = true;
        StrHolder b;   // rsp+0xa0
        MoveConstruct(&b, CheckedAppend(&a.s, loc.r.s[2].p, loc.r.s[2].len));
        StrHolder c;   // rsp+0xc0
        MoveConstruct(&c, CheckedAppend(&b.s, GB_GP(const char, 0x140bdd392), 1));
        StrHolder d;   // rsp+0xe0
        MoveConstruct(&d, CheckedAppend(&c.s, loc.r.s[3].p, loc.r.s[3].len));
        MoveConstruct(&cur, CheckedAppend(&d.s, GB_GP(const char, 0x140bdd392), 1));
        // d, c, b, a disposed here (inline in the original)
    }

    Str75* base = &GB_FIELD(Str75, self, 0x32c0);
    bool same = cur.s.len == base->len &&
                (cur.s.len == 0 || memcmp(cur.s.p, base->p, cur.s.len) == 0);
    if (!same) {
        sub_1402c5220();
        sub_140089660(GB_FIELD(void*, self, 0x1e0));
        void* obj = sub_14030d300();
        using Fn = void (*)(void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::int32_t);
        Fn fn = GB_VCALL(void(void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::int32_t), obj, 0x68);
        if (reinterpret_cast<void*>(fn) != reinterpret_cast<void*>(&sub_14011fe60)) fn(obj, 1, 1, 0, 0, 1);
        sub_140ad2440(base, &cur.s);
        if (loc.r.flag != 0) {
            // directories: <+0x32e0> / ("type1/" + s[2] + "/" + s[3] + "/")
            StrHolder a;   // rsp+0x80
            sub_140085a30(&a.s, GB_GP(const char, 0x140bdd376), &loc.r.s[2]);
            a.live = true;
            StrHolder b;   // rsp+0xa0
            MoveConstruct(&b, sub_140ad0ee0(&a.s, GB_GP(const char, 0x140bdd392)));
            StrHolder c;   // rsp+0xc0
            MoveConstruct(&c, CheckedAppend(&b.s, loc.r.s[3].p, loc.r.s[3].len));
            StrHolder d;   // rsp+0xe0
            MoveConstruct(&d, sub_140ad0ee0(&c.s, GB_GP(const char, 0x140bdd392)));
            StrHolder e;   // rsp+0x60
            ConstructStr(&e, GB_FIELD(const char*, self, 0x32e0), GB_FIELD(std::uint64_t, self, 0x32e8));
            sub_140621fe0(&e.s, &d.s);
            e.live = false;
            sub_140acf650(&e.s);
            d.live = false;
            sub_140acf650(&d.s);
            c.live = false;
            sub_140acf650(&c.s);
            b.live = false;
            sub_140acf650(&b.s);
            a.live = false;
            sub_140acf650(&a.s);
        }
        sub_14009ef10(GB_FIELD(void*, self, 0x210), base);
    }

    // copy the result record into +0x13b8 (flag) / +0x13c0.. (four strings, moved)
    GB_FIELD(std::uint8_t, self, 0x13b8) = loc.r.flag;
    for (int i = 0; i < 4; ++i) {
        sub_140ad3540(self + 0x13c0 + 0x20 * i, &loc.r.s[i]);   // inlined string move-assign
    }
    if (void* p = GB_FIELD(void*, self, 0x898)) sub_140496270(p, self + 0x13b8, base);
    if (void* p = GB_FIELD(void*, self, 0x8c8)) sub_14049f740(p, self + 0x13b8, base);
    // cur disposed, then the record's strings (s[3]..s[0]) at scope exit.
}

// ---------------------------------------------------------------- 0x14014a540
// Starts the item-cache refresh: copies host (+0x3300) / prefix (+0x3320),
// builds the 13 std::function callbacks that 0x1407c78e0 receives, and - in
// the native verification build (+0x32a0 set, +0x1308 <= 1) - runs the
// GT_VERIFY_ITEM_CACHE_OWNERS / GT_VERIFY_ITEM_CACHE_UNLOAD checks.
namespace {

struct Callbacks75 {
    Func75 f[13];   // +0x00 .. +0x1a0
};
static_assert(sizeof(Callbacks75) == 0x1a0);

struct CallbacksHolder {
    Callbacks75 c;
    ~CallbacksHolder() {
        for (int i = 12; i >= 0; --i)
            if (c.f[i].manager != nullptr) c.f[i].manager(&c.f[i], &c.f[i], 3);
    }
};

struct FuncHolder {
    Func75 f;
    ~FuncHolder() {
        if (f.manager != nullptr) f.manager(&f, &f, 3);
    }
};

// std::vector<...> {begin, end, cap}
struct Vec75 {
    std::uint8_t* begin;
    std::uint8_t* end;
    std::uint8_t* cap;
};
struct VecHolder {
    Vec75 v{nullptr, nullptr, nullptr};
    ~VecHolder() {
        if (v.begin != nullptr) sub_140af1ff0(v.begin, static_cast<std::uint64_t>(v.cap - v.begin));
    }
};

// {self, &host copy, &callbacks}: captured (by copy or by address) by the
// verification closures 0x14016cbc0 / 0x14016ce30.
struct Ctx75 {
    std::uint8_t* self;
    Str75* host;
    Callbacks75* callbacks;
};
static_assert(sizeof(Ctx75) == 0x18);

// layout of the sheet holder at rsp+0xb0 (vector at +8, destroyed by 0x140082e60)
struct SheetHolder {
    std::uint64_t q0 = 0;              // +0x00
    std::uint64_t vec[3] = {0, 0, 0};  // +0x08
    std::uint64_t q20 = 0;             // +0x20
    ~SheetHolder() { sub_140082e60(vec); }
};

inline void SetFunc(Func75* f, std::uint64_t q0, std::uint64_t q1, std::uint64_t mgr_slot_va, void* invoker) {
    std::memcpy(f->storage, &q0, 8);
    std::memcpy(f->storage + 8, &q1, 8);
    using Mgr = void (*)(void*, void*, int);
    f->manager = *GB_GP(Mgr, mgr_slot_va);
    f->invoker = invoker;
}

template <typename F>
inline F Invoker(Func75* f) {
    if (f->manager == nullptr) sub_140b99cb0();
    return reinterpret_cast<F>(f->invoker);
}

// throw std::logic_error(what) as the original does (__cxa_throw with the
// original typeinfo / destructor); frees the exception if the ctor throws.
[[noreturn]] void ThrowLogicError(const char* what) {
    void* e = sub_140af2120(16);
    struct FreeGuard {
        void* e;
        bool armed;
        ~FreeGuard() {
            if (armed) sub_140af2410(e);
        }
    } guard{e, true};
    sub_140aa5ba0(e, what);
    guard.armed = false;
    sub_140af2760(e, GB_G(void*, 0x140d06a10), &sub_140aa5e20);   // typeinfo for std::logic_error
}

inline std::uint32_t Hash75(const std::uint8_t* b, const std::uint8_t* e) {
    std::uint32_t h = 0x55555555u;
    for (; b != e; ++b) h = ((h << 5) | (h >> 27)) + *b;
    return h;
}

}  // namespace

void RefreshItemCache_14014a540(std::uint8_t* self) {
    VecHolder vec;   // rsp+0x70
    StrHolder host;  // rsp+0xe0
    ConstructStr(&host, GB_FIELD(const char*, self, 0x3300), GB_FIELD(std::uint64_t, self, 0x3308));
    StrHolder prefix;   // rsp+0x100
    ConstructStr(&prefix, GB_FIELD(const char*, self, 0x3320), GB_FIELD(std::uint64_t, self, 0x3328));

    const std::uint64_t s = reinterpret_cast<std::uint64_t>(self);
    const std::uint64_t v = reinterpret_cast<std::uint64_t>(&vec.v);
    CallbacksHolder cb;   // rsp+0x120
    Func75* f = cb.c.f;
    SetFunc(&f[0], 0, 0, 0x140bde360, reinterpret_cast<void*>(&sub_140173430));
    SetFunc(&f[1], s, 0, 0x140bde368, reinterpret_cast<void*>(&sub_1401726f0));
    SetFunc(&f[2], s, 0, 0x140bde370, reinterpret_cast<void*>(&sub_140175300));
    SetFunc(&f[3], v, 0, 0x140bde378, reinterpret_cast<void*>(&sub_1401753c0));
    SetFunc(&f[4], v, 0, 0x140bde380, reinterpret_cast<void*>(&sub_1401740c0));
    SetFunc(&f[5], v, s, 0x140bde388, reinterpret_cast<void*>(&sub_140175450));
    SetFunc(&f[6], s, 0, 0x140bde390, reinterpret_cast<void*>(&sub_140175650));
    SetFunc(&f[7], 0, 0, 0x140bde3a8, reinterpret_cast<void*>(&sub_1401759f0));
    SetFunc(&f[8], s, 0, 0x140bde3b0, reinterpret_cast<void*>(&sub_140173af0));
    SetFunc(&f[9], 0, 0, 0x140bde3b8, reinterpret_cast<void*>(&sub_140174880));
    SetFunc(&f[10], s, 0, 0x140bde398, reinterpret_cast<void*>(&sub_1401728b0));
    SetFunc(&f[11], s, 0, 0x140bde3a0, reinterpret_cast<void*>(&sub_140175820));
    SetFunc(&f[12], v, 0, 0x140bde3c0, reinterpret_cast<void*>(&sub_140173610));

    const std::uint8_t verify = GB_FIELD(std::uint8_t, self, 0x32a0);
    Ctx75 ctx{self, &host.s, &cb.c};   // rsp+0x50
    std::uint8_t owners_checked = 0;   // rsp+0x40

    if (verify != 0 && GB_FIELD(std::int32_t, self, 0x1308) <= 1) {
        const char* kOwners = GB_GP(const char, 0x140bdd0fb);   // "GT_VERIFY_ITEM_CACHE_OWNERS"
        const char* kUnload = GB_GP(const char, 0x140bdd117);   // "GT_VERIFY_ITEM_CACHE_UNLOAD"
        if (getenv(kOwners) != nullptr || getenv(kUnload) != nullptr) {
            Vec75 data{nullptr, nullptr, nullptr};   // rsp+0x90
            {
                StrHolder dat;
                sub_140087fa0(&dat.s, GB_FIELD(const char*, self, 0x32c0), GB_FIELD(std::uint64_t, self, 0x32c8),
                              GB_GP(const char, 0x140bdd133));   // "items.dat"
                dat.live = true;
                sub_140120240(&data, &dat.s);
                dat.live = false;
                sub_140acf650(&dat.s);
            }
            bool up_to_date = data.end != data.begin &&
                              GB_FIELD(std::uint32_t, self, 0x32b8) == Hash75(data.begin, data.end);
            if (data.begin != nullptr)
                sub_140af1ff0(data.begin, static_cast<std::uint64_t>(data.cap - data.begin));
            if (!up_to_date) {
                if (getenv(kOwners) != nullptr) {
                    owners_checked = 1;
                    if (GB_FIELD(void*, self, 0x230) == nullptr)
                        ThrowLogicError(GB_GP(const char, 0x140bdd140));   // "...owner unavailable"
                    using Inv = void (*)(void*);
                    GB_FIELD(Inv, self, 0x238)(self + 0x220);
                } else {
                    owners_checked = 0;
                }
                if (getenv(kUnload) != nullptr) {
                    std::uint8_t ok = verify;
                    {
                        FuncHolder fn;   // rsp+0x90
                        std::memset(&fn.f, 0, sizeof(fn.f));
                        void** closure = static_cast<void**>(sub_140af2030(24));
                        closure[0] = &owners_checked;
                        closure[1] = &ctx;
                        closure[2] = self;
                        SetFunc(&fn.f, reinterpret_cast<std::uint64_t>(closure), 0, 0x140bde3d0,
                                reinterpret_cast<void*>(&sub_14016ce30));
                        SheetHolder sheet;   // rsp+0xb0
                        sub_14009c180(sheet.vec, 4);
                        std::uint8_t* e0 = reinterpret_cast<std::uint8_t*>(sheet.vec[0]);
                        sub_14073e880(e0 + 0x230, 2);
                        sub_14073e880(e0 + 0x258, 1);
                        // std::map<int, std::string> at e0+0x318: m[24] = "tiles_page1.rttex"
                        std::int32_t key = 0x18;
                        std::uint8_t* header = e0 + 0x320;
                        std::uint8_t* pos = header;
                        for (std::uint8_t* n = GB_FIELD(std::uint8_t*, e0, 0x328); n != nullptr;) {
                            if (GB_FIELD(std::uint32_t, n, 0x20) <= 0x17) {
                                n = GB_FIELD(std::uint8_t*, n, 0x18);
                            } else {
                                pos = n;
                                n = GB_FIELD(std::uint8_t*, n, 0x10);
                            }
                        }
                        if (pos == header || GB_FIELD(std::uint32_t, pos, 0x20) > 0x18) {
                            std::int32_t* kp = &key;
                            pos = static_cast<std::uint8_t*>(sub_14009c4a0(e0 + 0x318, pos, &kp));
                        }
                        sub_140ad1160(pos + 0x28, GB_GP(const char, 0x140bdd1b9));   // "tiles_page1.rttex"

                        void* a = sub_1402c4840(&sheet, 2, 0);
                        bool reported = false;
                        if (a != nullptr &&
                            !(GB_FIELD(std::int32_t, a, 0x18) == 2000000000 && GB_FIELD(std::uint64_t, a, 0x50) == 0) &&
                            a == sub_1402c4840(&sheet, 3, 0)) {
                            sub_1405d5eb0(a);
                            std::int32_t before = GB_FIELD(std::int32_t, sub_140008d50(), 0x850);
                            Invoker<void (*)(Func75*)>(&fn.f)(&fn.f);
                            std::int32_t after = GB_FIELD(std::int32_t, sub_140008d50(), 0x850);
                            void* b = sub_1402c4840(&sheet, 2, 0);
                            const char* result;
                            bool same = false;
                            if (b != nullptr) {
                                sub_1405d5eb0(b);
                                same = a == b && before == GB_FIELD(std::int32_t, sub_140008d50(), 0x850);
                            }
                            sub_1402c5220();
                            sub_1402c5220();
                            sub_1402c4260();
                            if (same && !(before <= after)) {
                                result = GB_GP(const char, 0x140bdd0f1);   // "PASS"
                            } else {
                                ok = 0;
                                result = GB_GP(const char, 0x140bdd0f6);   // "FAIL"
                            }
                            sub_140305160(GB_GP(const char, 0x140bdd1d0), result);
                            reported = true;
                        }
                        if (!reported) {
                            sub_1402c4260();
                            ok = 0;
                        }
                        // sheet (0x140082e60), then fn (manager op 3) destroyed here
                    }
                    if (ok != 0) return;
                    ThrowLogicError(GB_GP(const char, 0x140bdd248));   // "...sheet invalidation failed"
                }
                if (owners_checked != 0) {
                    std::uint8_t done;
                    {
                        FuncHolder fn;   // rsp+0xb0
                        std::memset(&fn.f, 0, sizeof(fn.f));
                        Ctx75* closure = static_cast<Ctx75*>(sub_140af2030(24));
                        *closure = ctx;
                        SetFunc(&fn.f, reinterpret_cast<std::uint64_t>(closure), 0, 0x140bde3c8,
                                reinterpret_cast<void*>(&sub_14016cbc0));
                        done = sub_140319960(sub_14030d300(), &fn.f, self + 0x32c0);
                    }
                    if (done != 0) return;
                    ThrowLogicError(GB_GP(const char, 0x140bdd178));   // "...audio cache cleanup failed"
                }
            }
        }
    }

    try {
        StrHolder pfx;    // rsp+0xb0
        ConstructStr(&pfx, GB_FIELD(const char*, ctx.self, 0x3320), GB_FIELD(std::uint64_t, ctx.self, 0x3328));
        StrHolder hst;    // rsp+0x90
        ConstructStr(&hst, GB_FIELD(const char*, ctx.self, 0x3300), GB_FIELD(std::uint64_t, ctx.self, 0x3308));
        sub_1407c78e0(GB_FIELD(std::int32_t, ctx.self, 0x32b8), &hst.s, &pfx.s, ctx.host, ctx.callbacks);
    } catch (const std::invalid_argument&) {
        Callbacks75* c = ctx.callbacks;
        std::int32_t id = Invoker<std::int32_t (*)(Func75*)>(&c->f[10])(&c->f[10]);
        char alloc;
        StrHolder msg;
        sub_140075c40(&msg.s, GB_GP(const char, 0x140bdd19f), &alloc);   // "action|refresh_item_data\n"
        msg.live = true;
        std::int32_t kind = 2;
        std::int32_t arg = id;
        Invoker<void (*)(Func75*, std::int32_t*, Str75*, std::int32_t*)>(&c->f[11])(&c->f[11], &kind, &msg.s, &arg);
        msg.live = false;
        sub_140acf650(&msg.s);
        Invoker<void (*)(Func75*)>(&c->f[7])(&c->f[7]);
        Invoker<void (*)(Func75*)>(&c->f[8])(&c->f[8]);
        std::uint8_t b1 = 1, b2 = 1, b3 = 1;
        std::int32_t z1 = 0, z2 = 0;
        Invoker<void (*)(Func75*, std::uint8_t*, std::uint8_t*, std::int32_t*, std::int32_t*, std::uint8_t*)>(
            &c->f[9])(&c->f[9], &b1, &b2, &z1, &z2, &b3);
    }
}

}  // namespace gt::ui

GB_HOOK(0x14014b570, gt::ui::StartItemAssetDownload_14014b570)
GB_HOOK(0x14014bcb0, gt::ui::FinishItemAssetDownload_14014bcb0)
GB_HOOK(0x14014c5d0, gt::ui::ApplyItemCacheLocation_14014c5d0)
GB_HOOK(0x14014a540, gt::ui::RefreshItemCache_14014a540)
