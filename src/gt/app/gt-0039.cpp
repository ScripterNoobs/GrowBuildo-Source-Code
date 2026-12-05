// Batch gt-0039 (index 38): gt-app functions at 0x1400a5590..0x1400a8266.
// Mostly std::function managers / invokers of App lambdas (typeinfo names
// "App::Update(void)::{lambda(gt::SpawnData &)#N}",
// "App::PunchWorld(CL_Vec2<float>,bool)::{lambda(...)#N}").  The first
// argument of an invoker is the functor storage; its first qword is the
// captured App* (`app`) or a pointer to a capture block.  The App layout is
// not owned by any header yet, so fields are reached with GB_FIELD at the
// observed offsets.
//
// Translated from out/cache/text.dis and the ida-full Hex-Rays output; the
// exception tables (.xdata LSDA) were decoded to place the cleanup pads,
// which are reproduced with RAII in the original order.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                     // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);             // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                     // __cxa_allocate_exception
void sub_140af2410(void* ex);                                // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);  // __cxa_throw
void sub_140aa5ba0(void* self, const char* msg);             // std::logic_error(const char*)
void sub_140aa5e20(void* self);                              // ~logic_error
[[noreturn]] void sub_140b99940(const char* what);           // std::__throw_logic_error
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
void sub_140ad25d0(void* str, std::uint64_t pos, std::uint64_t len1, const char* s,
                   std::uint64_t len2);                      // string::_M_mutate
void sub_140acf650(void* str);                               // string::_M_dispose
void sub_140075c40(void* str, const char* s, void* alloc);   // string(const char*, const alloc&)
// CRT imports (thunks 0x1409e1260 / 0x1409e1470 / 0x1409e1250), bound by
// asm label so that GCC does not expand them as builtins.
std::uint64_t gb_strlen(const char* s) __asm__("strlen");
void* gb_memcpy(void* d, const void* s, std::uint64_t n) __asm__("memcpy");
int gb_strcmp(const char* a, const char* b) __asm__("strcmp");

// original code
void sub_140305160(const char* fmt, ...);                    // log printf
std::uint64_t sub_1405c0d60(const char* fmt, ...);
void sub_140088ca0(void* sig, void* variant);                // onChanged signal
void* sub_1405cfad0(void* db, void* name);                   // VariantDB::GetVar(const string&)
std::uint32_t sub_14073e870(const void* p);
void* sub_14073e8b0(void* out_vec, std::uint32_t a, std::uint64_t b);
void* sub_14073e980(void* out_vec, void* pkt);
std::uint8_t sub_1405bd990(void* self, void* peer, void* vec, std::uint32_t chan);
std::uint32_t sub_140754c20(void* a, void* pkt, std::uint32_t c);
std::uint64_t sub_140392700(void* owner, void* pkt, void* fn);
void* sub_1405faaa0(void* out, void* obj);
void* sub_1405fa930(void* out, void* obj);
std::uint64_t sub_14001d140(void* a, std::uint32_t b, std::uint64_t c);
std::uint64_t sub_1401352f0(void* a, std::uint64_t b, std::uint32_t c);
std::uint32_t sub_1404158e0(void* a, void* b, std::uint64_t c, void* fn);
std::uint64_t sub_140222810(void* a, void* b, std::uint32_t c, std::uint64_t d, void* e, void* f,
                            void* g);
void* sub_140016140(void* out, std::uint64_t a, std::uint32_t b);
std::uint64_t sub_14019af20(void* a);
void sub_1407ca3f0(void* a, void* b);
void sub_1402369c0(void* a, void* b, void* c, std::uint64_t d, void* fn);
std::uint64_t sub_14019efd0(void* a, std::uint64_t b, void* c, float d, float e, std::uint64_t f,
                            std::uint64_t g, void* h, std::int32_t i);
std::uint64_t sub_1401f2fb0(void* a, std::uint64_t b, std::uint64_t c, std::uint64_t d);
std::uint64_t sub_1401f8d60(void* a, std::uint64_t b, void* c, void* d, std::int32_t e,
                            std::uint32_t f, std::uint32_t g, std::uint32_t h, std::uint64_t i,
                            std::uint64_t j);
std::uint64_t sub_1401f2710(void* a, std::uint64_t b, std::uint64_t c, std::uint64_t d);
std::uint64_t sub_140383850(void* gamelogic);
void sub_140821d50(std::uint64_t id, void* fns);
void sub_140017490(void* fn_pair);                           // destroys a pair of std::function
std::uint64_t sub_14020ef60(void* a, std::uint64_t b, void* c, void* d, void* fns, void* f,
                            std::int32_t g, void* fn);
std::uint64_t sub_140213aa0(void* a, std::uint64_t b, void* c, void* d, void* e);
std::uint64_t sub_14012ad30(void* a, std::uint64_t b);
std::uint64_t sub_1402e5470(void* a, const char* name);
std::uint64_t sub_1405e9310(void* a, void* str);
[[noreturn]] void sub_140b99a80(const char* what);           // std::__throw_out_of_range
[[noreturn]] void sub_140b99cb0();                           // std::__throw_bad_function_call
void sub_140ac6080(void* self, const char* msg);             // std::invalid_argument(const char*)
void sub_140ac61e0(void* self);                              // ~invalid_argument
void sub_14073e880(void* p, std::uint32_t v);
std::uint32_t sub_14078f240(void* obj, std::uint32_t idx);
void sub_14078f310(void* obj, std::uint32_t idx, std::uint32_t bits);
void sub_1401a7660(void* fns, void* gl);                     // builds the controller std::function table
void sub_1401a7440(void* fns);                               // destroys it
char* sub_14081ee40(void* fns, void* ctrl);
std::uint32_t sub_14081edd0(void* fns);
float sub_1401911b0(float a, float b);
bool sub_1400a1ef0(void* dst, const void* src, int op);
void sub_1400a9cd0();
bool sub_1400a1f20(void* dst, const void* src, int op);
void sub_1400a3500();
bool sub_140097ad0(void* dst, const void* src, int op);
void sub_140099de0();
bool sub_1402594a0(void* dst, const void* src, int op);
void sub_14025cc10();
bool sub_140259530(void* dst, const void* src, int op);
void sub_14025cc30();
bool sub_140256ba0(void* dst, const void* src, int op);
void sub_140259ed0();
bool sub_140256be0(void* dst, const void* src, int op);
void sub_14025a330();
bool sub_140259780(void* dst, const void* src, int op);
void sub_14025d760();

// std::function managers / invokers referenced by the lambdas built here
bool sub_14024c6a0(void* dst, const void* src, int op);
void sub_14024c690();
bool sub_140091380(void* dst, const void* src, int op);
void sub_1400914d0();
bool sub_1400913c0(void* dst, const void* src, int op);
void sub_1400914e0();
bool sub_1400a1dd0(void* dst, const void* src, int op);
void sub_1400a9bf0();
bool sub_1400a1e00(void* dst, const void* src, int op);
void sub_1400a33a0();
bool sub_1400a2cd0(void* dst, const void* src, int op);
void sub_1400a2cc0();
bool sub_1400a2d10(void* dst, const void* src, int op);
void sub_1400a3660();
bool sub_1400a1e80(void* dst, const void* src, int op);
void sub_1400a9c60();
bool sub_1400a1eb0(void* dst, const void* src, int op);
void sub_1400a3450();
bool sub_140097a90(void* dst, const void* src, int op);
void sub_140099dd0();
}

namespace gt::app {
namespace {

using Manager = bool (*)(void* dst, const void* src, int op);

// libstdc++ std::function: _Any_data (16 bytes), _M_manager, _M_invoker.
struct RawFn {
    void* storage[2];
    Manager mgr;
    void* inv;
};
static_assert(sizeof(RawFn) == 0x20);

inline void RawFnDestroy(RawFn* f) {
    if (f->mgr != nullptr) f->mgr(f, f, 3);
}

struct FnHolder : RawFn {
    ~FnHolder() { RawFnDestroy(this); }
};
static_assert(sizeof(FnHolder) == 0x20);

// Two adjacent std::function objects; the unwind path destroys them with the
// original out-of-line destructor 0x140017490, the normal path inline.
struct RawFnPair {
    RawFn a;  // +0x00
    RawFn b;  // +0x20
};
static_assert(sizeof(RawFnPair) == 0x40);

struct FnPairUnwindGuard {
    RawFnPair* p;
    bool armed;
    ~FnPairUnwindGuard() {
        if (armed) sub_140017490(p);
    }
};

template <class Mgr, class Inv>
inline void FnSet(RawFn* f, void* s0, void* s1, Mgr mgr, Inv inv) {
    f->storage[0] = s0;
    f->storage[1] = s1;
    f->mgr = reinterpret_cast<Manager>(mgr);
    f->inv = reinterpret_cast<void*>(inv);
}

// std::vector<unsigned char> as laid out by libstdc++.
struct ByteVec {
    std::uint8_t* b;
    std::uint8_t* e;
    std::uint8_t* c;
};

// Deletes with the begin/capacity values captured before the call (the
// original keeps them in callee-saved registers).
struct ByteVecGuard {
    std::uint8_t* b;
    std::uint8_t* c;
    ~ByteVecGuard() {
        if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(c - b));
    }
};

// std::__cxx11::basic_string<char> layout.
struct Str {
    char* p;
    std::uint64_t len;
    union {
        char buf[16];
        std::uint64_t cap;
    };
};
static_assert(sizeof(Str) == 0x20);

inline void StrDestroyInline(Str* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

// Out-of-line _M_dispose on unwind only.
struct StrUnwindGuard {
    Str* s;
    bool armed;
    ~StrUnwindGuard() {
        if (armed) sub_140acf650(s);
    }
};

struct ExFreeGuard {
    void* p;
    ~ExFreeGuard() {
        if (p != nullptr) sub_140af2410(p);
    }
};

[[noreturn]] __attribute__((noinline)) void ThrowLogicError(const char* msg) {
    void* ex = sub_140af2120(16);
    ExFreeGuard g{ex};
    sub_140aa5ba0(ex, msg);
    g.p = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

inline char* AppOf(void* functor) { return *static_cast<char**>(functor); }

// std::map<int, T>::find on an _Rb_tree (header, root at header+8; node
// left +0x10, right +0x18, key int32 +0x20).  nullptr when absent.
inline char* MapFindInt(char* header, char* node, std::int32_t key) {
    if (node == nullptr) return nullptr;
    char* y = header;
    do {
        if (key > GB_FIELD(std::int32_t, node, 0x20)) {
            node = GB_FIELD(char*, node, 0x18);
        } else {
            y = node;
            node = GB_FIELD(char*, node, 0x10);
        }
    } while (node != nullptr);
    if (y == header) return nullptr;
    if (GB_FIELD(std::int32_t, y, 0x20) > key) return nullptr;
    return y;
}

// Proton Variant accessors as inlined: type at +0x00, value at +0x10,
// onChanged signal pointer at +0x40 (signal object at sig+8).
inline void VariantNotify(char* v) {
    char* sig = GB_FIELD(char*, v, 0x40);
    if (sig != nullptr) sub_140088ca0(GB_FIELD(void*, sig, 0x8), v);
}

}  // namespace

// ---------------------------------------------------------------------------
// std::function _M_manager for heap-stored functors (24 or 32 bytes).
//   op 0: dest = &typeid(lambda);  op 1: dest = src pointer
//   op 2: clone (operator new + copy);  op 3: operator delete(p, size)
// Always returns false.
// ---------------------------------------------------------------------------
#define GB_HEAP_MANAGER(NAME, SIZE, TI_VA)                                    \
    bool NAME(void** dest, void* const* src, std::int32_t op) {               \
        if (op == 0) {                                                        \
            *dest = GB_GP(char, TI_VA);                                       \
            return false;                                                     \
        }                                                                     \
        if (op == 1) {                                                        \
            *dest = *src;                                                     \
            return false;                                                     \
        }                                                                     \
        if (op == 2) {                                                        \
            void* s = *src;                                                   \
            void* p = sub_140af2030(SIZE);                                    \
            __builtin_memcpy(p, s, SIZE);                                     \
            *dest = p;                                                        \
            return false;                                                     \
        }                                                                     \
        if (op == 3) {                                                        \
            if (*dest != nullptr) sub_140af1ff0(*dest, SIZE);                 \
        }                                                                     \
        return false;                                                         \
    }

// App::Update(void)::{lambda(gt::SpawnData &)#3}
GB_HEAP_MANAGER(Manager_1400a5590, 0x18, 0x140bcc9a8)
// App::Update(void)::{lambda(gt::SpawnData &)#4}
GB_HEAP_MANAGER(Manager_1400a5620, 0x18, 0x140bcc978)
// App::PunchWorld(CL_Vec2<float>,bool)::{lambda(void)#5}
GB_HEAP_MANAGER(Manager_1400a56b0, 0x18, 0x140bcc758)
// App::PunchWorld(CL_Vec2<float>,bool)::{lambda(void)#7}
GB_HEAP_MANAGER(Manager_1400a5740, 0x20, 0x140bcc718)
// App::PunchWorld(CL_Vec2<float>,bool)::{lambda(void)#11}
GB_HEAP_MANAGER(Manager_1400a57d0, 0x20, 0x140bcc698)
// App::PunchWorld(CL_Vec2<float>,bool)::{lambda(unsigned int)#2}
GB_HEAP_MANAGER(Manager_1400a5860, 0x18, 0x140bcc678)
// App::PunchWorld(CL_Vec2<float>,bool)::{lambda(void)#13}
GB_HEAP_MANAGER(Manager_1400a58f0, 0x20, 0x140bcc648)

// 0x1400a5980: forwards (functor, *a2, a3) to 0x14001d140 (tail call).
std::uint64_t Invoke_1400a5980(void* functor, const std::uint32_t* a2, std::uint64_t a3) {
    return sub_14001d140(functor, *a2, a3);
}

// 0x1400a5990: native clothing character packet.  Accepts the packet through
// 0x140754c20; when accepted, hands it to the spawned actor owner found in
// the net-id map at app+0x3d38 (throws std::logic_error when missing), then
// optionally logs.
std::uint32_t Invoke_1400a5990(void* functor, char* pkt) {
    char* app = AppOf(functor);
    char* body = GB_FIELD(char*, pkt, 0x38);
    std::int32_t net_id = GB_FIELD(std::int32_t, body, 0x4);
    std::uint32_t incoming = GB_FIELD(std::uint8_t, body, 0x1);
    std::uint32_t ok = sub_140754c20(app + 0xec30, pkt, 0);
    std::uint32_t accepted = 0;
    if (static_cast<std::uint8_t>(ok) != 0) {
        char* header = app + 0x3d38;
        char* root = GB_FIELD(char*, app, 0x3d40);
        if (root == nullptr)
            ThrowLogicError(GB_GP(const char, 0x140bca4c8));  // "character packet lacks spawned actor owner"
        std::int32_t key = static_cast<std::int32_t>(sub_14073e870(GB_FIELD(char*, pkt, 0x38) + 4));
        char* node = MapFindInt(header, root, key);
        if (node == nullptr)
            ThrowLogicError(GB_GP(const char, 0x140bca4c8));
        void* owner = GB_FIELD(void*, GB_FIELD(char*, node, 0x28), 0x12b8);
        if (owner == nullptr)
            ThrowLogicError(GB_GP(const char, 0x140bca4c8));
        void* capture[3] = {nullptr, app + 0xedc8, app + 0xedc4};
        {
            FnHolder f;
            FnSet(&f, capture, nullptr, &sub_14024c6a0, &sub_14024c690);
            sub_140392700(owner, pkt, &f);
        }
        accepted = 1;
    }
    app = AppOf(functor);
    if (GB_FIELD(std::uint8_t, app, 0xd94) != 0) {
        std::int32_t stored = -1;
        char* node = MapFindInt(app + 0xed78, GB_FIELD(char*, app, 0xed80), net_id);
        float range_f = static_cast<float>(GB_FIELD(std::int32_t, app, 0xedc8) + 2);
        range_f = range_f * GB_G(const float, 0x140bccdd0);
        if (node != nullptr) stored = GB_FIELD(std::uint8_t, node, 0xbd);
        double range = static_cast<double>(range_f);
        // "Native clothing character: net%d local%d incoming%u accepted%u stored%u range%f"
        sub_140305160(GB_GP(const char, 0x140bca4f8), net_id, GB_FIELD(std::int32_t, app, 0xedb8),
                      incoming, accepted, stored, range);
    }
    return ok;
}

// 0x1400a5c60: returns {x = +0xc31c, y = +0xc358, z} where z is recomputed
// from the entity tree at +0xc2c8 (sum of the children's "pos2d".y) and
// cached at +0xc290.
float* Invoke_1400a5c60(float* out, void* functor) {
    char* app = AppOf(functor);
    out[0] = GB_FIELD(float, app, 0xc31c);
    out[1] = GB_FIELD(float, app, 0xc358);
    void* ent = GB_FIELD(void*, app, 0xc2c8);
    float sum;
    if (ent != nullptr) {
        float tmp[4];
        sub_1405faaa0(tmp, ent);
        sum = tmp[1];
        char* child = GB_FIELD(char*, GB_FIELD(char*, app, 0xc2c8), 0xd0);
        while (child != nullptr) {
            Str name;
            name.p = name.buf;
            name.buf[0] = 'p';
            name.buf[1] = 'o';
            name.buf[2] = 's';
            name.buf[3] = '2';
            name.buf[4] = 'd';
            name.buf[5] = 0;
            name.len = 5;
            StrUnwindGuard g{&name, true};
            char* v = static_cast<char*>(sub_1405cfad0(child + 0x78, &name));
            float y;
            if (GB_FIELD(std::int32_t, v, 0x0) == 0) {
                char* sig = GB_FIELD(char*, v, 0x40);
                GB_FIELD(std::int32_t, v, 0x0) = 3;
                GB_FIELD(std::uint64_t, v, 0x10) = 0;
                if (sig == nullptr) {
                    y = 0.0f;
                } else {
                    sub_140088ca0(GB_FIELD(void*, sig, 0x8), v);
                    y = GB_FIELD(float, v, 0x14);
                }
            } else {
                y = GB_FIELD(float, v, 0x14);
            }
            g.armed = false;
            StrDestroyInline(&name);
            child = GB_FIELD(char*, child, 0xd0);
            sum = sum + y;
        }
        GB_FIELD(float, app, 0xc290) = sum;
    } else {
        sum = GB_FIELD(float, app, 0xc290);
    }
    out[2] = sum;
    return out;
}

// 0x1400a5db0: Variant::GetUINT32 of db->GetVar(name).
std::uint32_t Invoke_1400a5db0(void** functor, std::uint64_t, void* name) {
    char* v = static_cast<char*>(sub_1405cfad0(*functor, name));
    std::uint32_t t = GB_FIELD(std::uint32_t, v, 0x0);
    if (t != 0) return GB_FIELD(std::uint32_t, v, 0x10);
    char* sig = GB_FIELD(char*, v, 0x40);
    GB_FIELD(std::int32_t, v, 0x0) = 5;
    GB_FIELD(std::uint32_t, v, 0x10) = 0;
    if (sig != nullptr) {
        sub_140088ca0(GB_FIELD(void*, sig, 0x8), v);
        return GB_FIELD(std::uint32_t, v, 0x10);
    }
    return t;
}

// 0x1400a5e00: Variant::GetUINT32 of the Variant at (**functor)+0x90.
std::uint32_t Invoke_1400a5e00(char*** functor) {
    char* obj = **functor;
    std::uint32_t t = GB_FIELD(std::uint32_t, obj, 0x90);
    if (t != 0) return GB_FIELD(std::uint32_t, obj, 0xa0);
    char* sig = GB_FIELD(char*, obj, 0xd0);
    GB_FIELD(std::int32_t, obj, 0x90) = 5;
    GB_FIELD(std::uint32_t, obj, 0xa0) = 0;
    if (sig != nullptr) {
        sub_140088ca0(GB_FIELD(void*, sig, 0x8), obj + 0x90);
        return GB_FIELD(std::uint32_t, obj, 0xa0);
    }
    return t;
}

// 0x1400a5e60
std::uint64_t Invoke_1400a5e60(void* functor, std::uint64_t a2, const std::uint32_t* a3) {
    return sub_1401352f0(AppOf(functor) + 0xdc00, a2, *a3);
}

// 0x1400a5e80
std::uint32_t Invoke_1400a5e80(void* functor, std::uint64_t a2) {
    char* app = AppOf(functor);
    FnHolder f;
    FnSet(&f, app, nullptr, &sub_140091380, &sub_1400914d0);
    std::uint32_t r = sub_1404158e0(app + 0x2220, app + 0xec30, a2, &f);
    return r;
}

// 0x1400a5f20
std::uint64_t Invoke_1400a5f20(void* functor, const std::uint32_t* a2, std::uint64_t a3) {
    char* app = AppOf(functor);
    return sub_140222810(app + 0x2220, app + 0xec30, *a2, a3, app + 0xeb80, app + 0xeba8,
                         app + 0xebec);
}

// 0x1400a5f70: struct-returning invoker (result pointer in rcx).
void* Invoke_1400a5f70(void* out, std::uint64_t a2, const std::uint32_t* a3) {
    sub_140016140(out, a2, *a3);
    return out;
}

// 0x1400a5f90
std::uint64_t Invoke_1400a5f90(void* functor) { return sub_14019af20(AppOf(functor) + 0x2220); }

// 0x1400a5fa0: retained avatar renderer LoadResources.
void Invoke_1400a5fa0(void* functor, void* const* a2) {
    void* want = *a2;
    char* r = GB_FIELD(char*, AppOf(functor), 0x3b20);
    if (r == nullptr || GB_FIELD(void*, r, 0xe0) != want)
        ThrowLogicError(GB_GP(const char, 0x140bca590));  // "Item avatar renderer owner unavailable"
    sub_1407ca3f0(GB_FIELD(void*, r, 0xe0), r + 0x20);
    // "Native item resources: retained avatar renderer LoadResources complete"
    sub_140305160(GB_GP(const char, 0x140bca548));
}

namespace {
// Shared body of 0x1400a6030 / 0x1400a60e0: send a type-2 message built by
// 0x14073e8b0 to the peer when connected (state 6).
inline void SendType2(char* app, void* peer, std::uint64_t a2) {
    ByteVec vec;
    sub_14073e8b0(&vec, 2, a2);
    ByteVecGuard g{vec.b, vec.c};
    sub_1405bd990(app + 0xeb40, peer, &vec, 1);
}
}  // namespace

// 0x1400a6030
void Invoke_1400a6030(void* functor, std::uint64_t a2, void* const* a3) {
    char* app = AppOf(functor);
    if (GB_FIELD(std::uint8_t, app, 0x10ea6) == 0) return;
    if (GB_FIELD(std::int32_t, app, 0xe628) != 6) return;
    SendType2(app, *a3, a2);
}

// 0x1400a60e0 (identical body, different lambda)
void Invoke_1400a60e0(void* functor, std::uint64_t a2, void* const* a3) {
    char* app = AppOf(functor);
    if (GB_FIELD(std::uint8_t, app, 0x10ea6) == 0) return;
    if (GB_FIELD(std::int32_t, app, 0xe628) != 6) return;
    SendType2(app, *a3, a2);
}

// 0x1400a6190: filter status (message type 2) sent to the current peer.
void Invoke_1400a6190(void* functor, const std::int32_t* type, std::uint64_t a3) {
    char* app = AppOf(functor);
    if (*type != 2)
        ThrowLogicError(GB_GP(const char, 0x140bca5b8));  // "filter status uses message type 2"
    if (GB_FIELD(std::uint8_t, app, 0x10ea6) == 0) return;
    if (GB_FIELD(std::int32_t, app, 0xe628) != 6) return;
    ByteVec vec;
    sub_14073e8b0(&vec, 2, a3);
    ByteVecGuard g{vec.b, vec.c};
    sub_1405bd990(app + 0xeb40, GB_FIELD(void*, app, 0xeb48), &vec, 1);
}

// 0x1400a6290
void Invoke_1400a6290(void** functor, std::uint64_t a2) {
    char* app = static_cast<char*>(functor[0]);
    GB_FIELD(char*, app, 0x2b78) = app + 0xeba8;
    FnHolder f;
    FnSet(&f, functor[1], nullptr, &sub_1400913c0, &sub_1400914e0);
    sub_1402369c0(app + 0x2220, app + 0xec30, app + 0xeb80, a2, &f);
}

// 0x1400a6590
std::uint64_t Invoke_1400a6590(void* functor, std::uint64_t a2, const float* a3, const float* a4,
                               std::uint64_t a5, std::uint64_t a6) {
    void** cap = *static_cast<void***>(functor);
    char* app = static_cast<char*>(cap[0]);
    return sub_14019efd0(app + 0x2220, a2, cap[1], *a3, *a4, a5, a6, cap[2], 0);
}

// 0x1400a65f0
std::uint64_t Invoke_1400a65f0(void* functor, std::uint64_t a2, const std::uint8_t* a3) {
    return sub_1401f2fb0(AppOf(functor) + 0x2220, a2, *a3, 0);
}

// 0x1400a6610: tile index -> (x, y) with the world width at world+0x38.
std::uint64_t Invoke_1400a6610(void** functor, std::uint64_t a2, std::uint64_t,
                               const std::uint32_t* idx, std::uint64_t a5, std::uint64_t a6) {
    std::uint32_t v = *idx;
    char* world = static_cast<char*>(functor[1]);
    char* app = static_cast<char*>(functor[0]);
    std::uint32_t w = GB_FIELD(std::uint32_t, world, 0x38);
    std::uint32_t q = v / w;
    std::uint32_t r = v % w;
    return sub_1401f8d60(app + 0x2220, a2, world, app + 0xeb80, 0, r, q, v, a5, a6);
}

// 0x1400a6680
std::uint64_t Invoke_1400a6680(void** functor, std::uint64_t a2, const std::int32_t* a3,
                               const std::int32_t* a4, const std::int32_t* a5) {
    char* app = static_cast<char*>(functor[0]);
    return sub_1401f8d60(app + 0x2220, a2, functor[1], app + 0xeb80, *a3,
                         static_cast<std::uint32_t>(*a4), static_cast<std::uint32_t>(*a5),
                         0xffffffffu, 0, 0);
}

// 0x1400a66e0
std::uint64_t Invoke_1400a66e0(void* functor, std::uint64_t a2) {
    return sub_1401f2710(AppOf(functor) + 0x2220, a2, 1, 0);
}

// 0x1400a6700: tile activation through the GameLogic at app+0x3b60.
void Invoke_1400a6700(void* functor, const std::uint16_t* tile) {
    char* app = AppOf(functor);
    RawFnPair pair;
    FnSet(&pair.a, nullptr, nullptr, &sub_1400a1dd0, &sub_1400a9bf0);
    FnSet(&pair.b, app, nullptr, &sub_1400a1e00, &sub_1400a33a0);
    FnPairUnwindGuard g{&pair, true};
    void* gl = GB_FIELD(void*, app, 0x3b60);
    if (gl == nullptr)
        ThrowLogicError(GB_GP(const char, 0x140bca620));  // "tile activation GameLogic owner unavailable"
    sub_140383850(gl);
    sub_140821d50(*tile, &pair);
    g.armed = false;
    RawFnDestroy(&pair.b);
    RawFnDestroy(&pair.a);
}

// 0x1400a6830: same as 0x1400a6700 with other lambdas; capture {app, u16*}.
void Invoke_1400a6830(void** functor) {
    char* app = static_cast<char*>(functor[0]);
    const std::uint16_t* tile = static_cast<const std::uint16_t*>(functor[1]);
    RawFnPair pair;
    FnSet(&pair.a, app, nullptr, &sub_1400a2cd0, &sub_1400a2cc0);
    FnSet(&pair.b, app, nullptr, &sub_1400a2d10, &sub_1400a3660);
    FnPairUnwindGuard g{&pair, true};
    void* gl = GB_FIELD(void*, app, 0x3b60);
    if (gl == nullptr)
        ThrowLogicError(GB_GP(const char, 0x140bca620));
    sub_140383850(gl);
    sub_140821d50(*tile, &pair);
    g.armed = false;
    RawFnDestroy(&pair.b);
    RawFnDestroy(&pair.a);
}

// 0x1400a6960: capture block {app, world, obj}.
void Invoke_1400a6960(void*** functor, std::uint64_t a2) {
    void** cap = *functor;
    RawFnPair pair;
    FnSet(&pair.a, nullptr, nullptr, &sub_1400a1e80, &sub_1400a9c60);
    FnSet(&pair.b, cap[0], nullptr, &sub_1400a1eb0, &sub_1400a3450);
    FnPairUnwindGuard g{&pair, true};
    {
        FnHolder f;
        FnSet(&f, cap[0], nullptr, &sub_140097a90, &sub_140099dd0);
        char* app = static_cast<char*>(cap[0]);
        sub_14020ef60(app + 0x2220, a2, cap[1], app + 0xeb80, &pair,
                      static_cast<char*>(cap[2]) + 0x88, 1, &f);
    }
    g.armed = false;
    RawFnDestroy(&pair.b);
    RawFnDestroy(&pair.a);
}

// 0x1400a6af0
std::uint64_t Invoke_1400a6af0(void*** functor, std::uint64_t a2) {
    void** cap = *functor;
    char* app = static_cast<char*>(cap[0]);
    return sub_140213aa0(app + 0x2220, a2, cap[1], app + 0xeb80, static_cast<char*>(cap[2]) + 0x88);
}


namespace {
// Table of std::function objects built by 0x1401a7660 on the stack and
// destroyed by 0x1401a7440 (0x220 bytes observed; buffer padded).
struct ControllerFns {
    RawFn f[17];
    std::uint8_t pad[0x20];
};

struct ControllerFnsUnwindGuard {
    ControllerFns* p;
    bool armed;
    ~ControllerFnsUnwindGuard() {
        if (armed) sub_1401a7440(p);
    }
};

template <class R, class... A>
inline R FnCall(RawFn* f, A... a) {
    if (f->mgr == nullptr) sub_140b99cb0();
    return reinterpret_cast<R (*)(RawFn*, A...)>(f->inv)(f, a...);
}

// std::function::operator=(Functor&&): build, swap, destroy the old target.
template <class Mgr, class Inv>
inline void FnAssign(RawFn* dst, void* s0, void* s1, Mgr mgr, Inv inv) {
    RawFn old = *dst;
    dst->storage[0] = s0;
    dst->storage[1] = s1;
    dst->mgr = reinterpret_cast<Manager>(mgr);
    dst->inv = reinterpret_cast<void*>(inv);
    RawFnDestroy(&old);
}

inline float Bits2F(std::uint32_t u) { return __builtin_bit_cast(float, u); }
inline std::uint32_t F2Bits(float f) { return __builtin_bit_cast(std::uint32_t, f); }
inline void SlotSet32(std::uint64_t* slot, std::uint32_t v) { __builtin_memcpy(slot, &v, 4); }

// Entity kind check: the record (or the object it forwards to at +0x1200)
// carries 0x10a4 at +0x8.
inline bool IsKind10a4(char* x) {
    char* y = GB_FIELD(char*, x, 0x1200);
    if (y == nullptr) y = x;
    return GB_FIELD(std::uint16_t, y, 0x8) == 0x10a4;
}

// Controller-table slots (index = (stack offset - 0xf0) / 0x20).
enum : int {
    kActorByNet = 0,   // void*(const u32*)
    kFn110 = 1,        // u64()
    kFn130 = 2,        // u64()
    kFn150 = 3,        // u64()
    kFn170 = 4,        // void*(u64*)
    kFn190 = 5,        // void(u64*, u8*, u8*, u8*, u8*)
    kFn1b0 = 6,        // void(u64*, i32*, i32*, i32*)
    kFn1d0 = 7,        // char*(void*)
    kFn1f0 = 8,        // u32(u64*)
    kFn210 = 9,        // u32(u32*)
    kFn270 = 12,       // void(void*)
    kFn290 = 13,       // void(void*)
    kFn2b0 = 14,       // void(void*, float*)
    kFn2d0 = 15,       // i32(void*)
    kFn2f0 = 16,       // void(u64*, float*, float*, i32*, i32*, i32*, i32*)
};
}  // namespace

// 0x1400a6b30: local controller update for the player record of net id
// P+0x20 in the map at app+0x3d38.  Capture block {app, world, obj}.
void Invoke_1400a6b30(void*** functor, char* P) {
    void** cap = *functor;
    char* app0 = static_cast<char*>(cap[0]);
    RawFnPair pair;
    FnSet(&pair.a, nullptr, nullptr, &sub_1400a1ef0, &sub_1400a9cd0);
    FnSet(&pair.b, app0, nullptr, &sub_1400a1f20, &sub_1400a3500);
    FnPairUnwindGuard pg{&pair, true};
    {
        char* app = static_cast<char*>(cap[0]);
        FnHolder fC;
        FnSet(&fC, app, nullptr, &sub_140097ad0, &sub_140099de0);
        char* root = GB_FIELD(char*, app, 0x3d40);
        if (root == nullptr) sub_140b99a80(GB_GP(const char, 0x140bca394));  // "map::at"
        void* world = cap[1];
        char* obj2 = static_cast<char*>(cap[2]);
        std::int32_t key = GB_FIELD(std::int32_t, P, 0x20);
        char* node = MapFindInt(app + 0x3d38, root, key);
        if (node == nullptr) sub_140b99a80(GB_GP(const char, 0x140bca394));
        char* N = GB_FIELD(char*, node, 0x28);
        char* Obj = GB_FIELD(char*, N, 0x12b8);
        if (GB_FIELD(void*, N, 0x12e0) == nullptr)
            ThrowLogicError(GB_GP(const char, 0x140bca650));  // "local controller owner unavailable"
        sub_14073e880(Obj + 4, GB_FIELD(std::uint32_t, P, 0x28));
        sub_14073e880(Obj + 8, GB_FIELD(std::uint32_t, P, 0x2c));
        {
            std::uint32_t idx[2] = {0xbc, 0xcc};
            float val[2] = {GB_FIELD(float, P, 0xd0), GB_FIELD(float, P, 0xd4)};
            for (int k = 0; k < 2; ++k) {
                std::uint32_t i = idx[k];
                float v = val[k];
                float x = Bits2F(sub_14078f240(Obj, i + 12));
                float a = GB_G(const float, 0x140bccdd4) * x;  // 0.5f
                a = a + v;
                sub_14078f310(Obj, i, F2Bits(a));
                v = v + x;
                sub_14078f310(Obj, i + 8, F2Bits(v));
            }
        }
        char* gl = app + 0x2220;
        char* app_eb80 = app + 0xeb80;
        char* obj20 = obj2 + 0x20;
        GB_FIELD(std::uint8_t, Obj, 0xb8) = GB_FIELD(std::uint8_t, P, 0x2c9);
        GB_FIELD(std::uint8_t, Obj, 0xb9) = GB_FIELD(std::uint8_t, P, 0x2d8);
        GB_FIELD(std::uint8_t, Obj, 0xf9) = GB_FIELD(std::uint8_t, P, 0x2d0);
        sub_14073e880(Obj + 0x100, GB_FIELD(std::uint32_t, P, 0x2e8));
        sub_14073e880(Obj + 0xfc, GB_FIELD(std::uint32_t, P, 0x2cc));
        GB_FIELD(std::uint8_t, P, 0x2d9) = GB_FIELD(std::uint8_t, Obj, 0xf8) != 0;
        ControllerFns S;
        sub_1401a7660(&S, gl);
        ControllerFnsUnwindGuard sg{&S, true};
        {
            void** h = static_cast<void**>(sub_140af2030(0x18));
            h[0] = P;
            h[2] = gl;
            h[1] = world;
            FnAssign(&S.f[kFn270], h, nullptr, &sub_1402594a0, &sub_14025cc10);
        }
        {
            void** h = static_cast<void**>(sub_140af2030(0x28));
            h[0] = P;
            h[2] = app_eb80;
            h[3] = obj20;
            h[4] = gl;
            h[1] = world;
            FnAssign(&S.f[kFn2b0], h, nullptr, &sub_140259530, &sub_14025cc30);
        }
        FnAssign(&S.f[kFn2d0], P, obj20, &sub_140256ba0, &sub_140259ed0);
        FnAssign(&S.f[kFn2f0], obj20, nullptr, &sub_140256be0, &sub_14025a330);
        sub_14073e880(Obj + 0xa0, GB_FIELD(std::uint32_t, P, 0x34c));
        {
            void** h = static_cast<void**>(sub_140af2030(0x30));
            h[0] = gl;
            h[1] = world;
            h[2] = &S;
            h[3] = app_eb80;
            h[4] = &pair;
            h[5] = static_cast<RawFn*>(&fC);
            FnAssign(&S.f[kFn290], h, nullptr, &sub_140259780, &sub_14025d760);
        }

        char* ctrl = GB_FIELD(char*, N, 0x12e0);
        std::uint64_t slot = 0;  // the shared 8-byte argument slot at rsp+0x90
        std::uint8_t fl[4];      // rsp+0x54..0x57, written by table slot 5
        std::int32_t i60, i64, i68, i6c;
        float f58, f5c;
        float delta;
        char* A;
        char* q;
        std::uint32_t now;
        std::uint64_t t40;

        slot = FnCall<std::uint64_t>(&S.f[kFn110]);
        FnCall<void>(&S.f[kFn190], &slot, &fl[0], &fl[1], &fl[2], &fl[3]);
        slot = FnCall<std::uint64_t>(&S.f[kFn130]);
        if (FnCall<void*>(&S.f[kFn170], &slot) == nullptr) goto L7488;
        slot = FnCall<std::uint64_t>(&S.f[kFn130]);
        {
            char* fresh = FnCall<char*>(&S.f[kFn170], &slot);
            if (fresh == nullptr) {
                void* ex = sub_140af2120(16);
                ExFreeGuard g{ex};
                sub_140ac6080(ex, GB_GP(const char, 0x140bca678));  // "controller fresh local owner unavailable"
                g.p = nullptr;
                sub_140af2760(ex, GB_G(void*, 0x140d06aa0), reinterpret_cast<void*>(&sub_140ac61e0));
            }
            if (static_cast<std::int32_t>(sub_14073e870(fresh + 0x13ac)) < 0) goto L7488;
        }
        fl[3] = 0;
        fl[2] = 0;
        fl[1] = 0;
        fl[0] = 0;
        goto L7269;

    L7488:
        SlotSet32(&slot, GB_FIELD(std::uint32_t, ctrl, 0x4));
        {
            void* a = FnCall<void*>(&S.f[kActorByNet], reinterpret_cast<const std::uint32_t*>(&slot));
            char* x = FnCall<char*>(&S.f[kFn1d0], a);
            if (IsKind10a4(x)) {
                if (fl[0] != 0) {
                    q = sub_14081ee40(&S, ctrl);
                    GB_FIELD(std::uint8_t, q, 0x85) = 1;
                    fl[0] = 1;
                } else {
                    q = sub_14081ee40(&S, ctrl);
                    if (fl[1] != 0) {
                        GB_FIELD(std::uint8_t, q, 0x85) = 0;
                        fl[1] = 1;
                    } else if (GB_FIELD(std::uint8_t, q, 0x85) != 0) {
                        fl[0] = 1;
                    } else {
                        fl[1] = 1;
                    }
                }
            }
        }

    L7269:
        SlotSet32(&slot, sub_14073e870(ctrl + 4));
        A = FnCall<char*>(&S.f[kActorByNet], reinterpret_cast<const std::uint32_t*>(&slot));
        if (sub_14073e870(A + 0x100) != 0 || (GB_FIELD(std::uint8_t, A, 0x12d) & 8) != 0) {
            delta = 0.0f;
            goto L72c2;
        }
        if (fl[0] != 0) {
            // 0x1400a7910
            now = sub_14081edd0(&S);
            now = now - sub_14073e870(ctrl + 0x10);
            if (now > 0x3e7f) {
                q = sub_14081ee40(&S, ctrl);
                if (!IsKind10a4(FnCall<char*>(&S.f[kFn1d0], static_cast<void*>(q)))) {
                    slot = FnCall<std::uint64_t>(&S.f[kFn110]);
                    i64 = 0;
                    i68 = 0;
                    i6c = 0;
                    FnCall<void>(&S.f[kFn1b0], &slot, &i64, &i68, &i6c);
                    delta = 0.0f;
                    goto L752f;
                }
            }
            // 0x1400a79f6
            q = sub_14081ee40(&S, ctrl);
            GB_FIELD(std::uint8_t, q, 0x85) = 1;
            delta = 0.0f;
            {
                float f1 = Bits2F(sub_14073e870(q + 0x15c)) * GB_G(const float, 0x140bcceb8);  // -0.5f
                float f0 = Bits2F(sub_14073e870(q + 0x150));
                delta = delta - sub_1401911b0(f0, f1);
            }
            goto L752f;
        }
        delta = 0.0f;
    L752f:
        if (fl[1] != 0) {
            now = sub_14081edd0(&S);
            now = now - sub_14073e870(ctrl + 0x14);
            if (now > 0x3e7f) {
                q = sub_14081ee40(&S, ctrl);
                if (!IsKind10a4(FnCall<char*>(&S.f[kFn1d0], static_cast<void*>(q)))) {
                    slot = FnCall<std::uint64_t>(&S.f[kFn110]);
                    i64 = 1;
                    i68 = 0;
                    i6c = 0;
                    FnCall<void>(&S.f[kFn1b0], &slot, &i64, &i68, &i6c);
                    goto L72c2;
                }
            }
            // 0x1400a78a5
            q = sub_14081ee40(&S, ctrl);
            GB_FIELD(std::uint8_t, q, 0x85) = 0;
            {
                float f1 = Bits2F(sub_14073e870(q + 0x15c)) * GB_G(const float, 0x140bcceb8);
                float f0 = Bits2F(sub_14073e870(q + 0x150));
                float r = sub_1401911b0(f0, f1);
                delta = sub_1401911b0(delta, r);
            }
        }

    L72c2:
        SlotSet32(&slot, sub_14073e870(ctrl + 4));
        A = FnCall<char*>(&S.f[kActorByNet], reinterpret_cast<const std::uint32_t*>(&slot));
        if (sub_14073e870(A + 0x100) == 1) goto L73c8;
        GB_FIELD(std::uint8_t, A, 0xdc) = 0;
        FnCall<void>(&S.f[kFn270], static_cast<void*>(A));
        SlotSet32(&slot, GB_FIELD(std::uint32_t, ctrl, 0x4));
        A = FnCall<char*>(&S.f[kActorByNet], reinterpret_cast<const std::uint32_t*>(&slot));
        __builtin_memcpy(&slot, &delta, 4);
        FnCall<void>(&S.f[kFn2b0], static_cast<void*>(A), reinterpret_cast<float*>(&slot));
        SlotSet32(&slot, GB_FIELD(std::uint32_t, ctrl, 0x4));
        A = FnCall<char*>(&S.f[kActorByNet], reinterpret_cast<const std::uint32_t*>(&slot));
        if (GB_FIELD(std::uint8_t, A, 0xdc) != 0) goto L73c8;
        if (FnCall<std::int32_t>(&S.f[kFn2d0], static_cast<void*>(A)) != 1) goto L73c8;
        t40 = FnCall<std::uint64_t>(&S.f[kFn130]);
        q = sub_14081ee40(&S, ctrl);
        {
            float a = Bits2F(sub_14073e870(q + 0xbc));
            float b = Bits2F(sub_14073e870(q + 0xc8));
            float x7 = a - b * GB_G(const float, 0x140bccdd4);
            float a2 = Bits2F(sub_14073e870(q + 0xcc));
            float b2 = Bits2F(sub_14073e870(q + 0xd8));
            float x6 = a2 - b2 * GB_G(const float, 0x140bccdd4);
            std::int32_t v8 = static_cast<std::int32_t>(sub_14073e870(q + 8));
            std::int32_t v4 = static_cast<std::int32_t>(sub_14073e870(q + 4));
            i68 = 12;
            i60 = v4;
            slot = t40;
            i64 = v8;
            i6c = 0;
            f58 = x7;
            f5c = x6;
        }
        FnCall<void>(&S.f[kFn2f0], &slot, &f58, &f5c, &i60, &i64, &i68, &i6c);
        if (GB_FIELD(std::uint8_t, ctrl, 0xc) == 0) goto L73d2;
        goto L77a0;

    L73c8:
        if (GB_FIELD(std::uint8_t, ctrl, 0xc) == 0) goto L73d2;
    L77a0:
        slot = FnCall<std::uint64_t>(&S.f[kFn150]);
        SlotSet32(&slot, FnCall<std::uint32_t>(&S.f[kFn1f0], &slot));
        now = FnCall<std::uint32_t>(&S.f[kFn210], reinterpret_cast<std::uint32_t*>(&slot));
        now = now - sub_14073e870(ctrl + 0x20);
        if (now > 0x2af7) {
            GB_FIELD(std::uint8_t, ctrl, 0xc) = 0;
            sub_14073e880(ctrl + 0x20, 0);
            goto L73d2;
        }
        SlotSet32(&slot, sub_14073e870(ctrl + 4));
        A = FnCall<char*>(&S.f[kActorByNet], reinterpret_cast<const std::uint32_t*>(&slot));
        FnCall<void>(&S.f[kFn290], static_cast<void*>(A));

    L73d2:
        GB_FIELD(std::uint8_t, P, 0x2c8) = GB_FIELD(std::uint8_t, Obj, 0x85) != 0;
        GB_FIELD(std::uint8_t, P, 0x2d9) = GB_FIELD(std::uint8_t, Obj, 0xf8) != 0;
        sg.armed = false;
        sub_1401a7440(&S);
    }
    pg.armed = false;
    RawFnDestroy(&pair.b);
    RawFnDestroy(&pair.a);
}

namespace {
// Movement packet: 56 inline bytes, a data pointer to them and a spill
// vector (never filled here but released like the original).
struct MovementPacket {
    std::uint8_t inline_data[0x38];  // +0x00
    std::uint8_t* data;              // +0x38
    std::uint8_t* heap_b;            // +0x40
    std::uint8_t* heap_e;            // +0x48
    std::uint8_t* heap_c;            // +0x50
};
static_assert(sizeof(MovementPacket) == 0x58);

struct MovementPacketGuard {
    MovementPacket* p;
    ~MovementPacketGuard() {
        if (p->heap_b != nullptr)
            sub_140af1ff0(p->heap_b, static_cast<std::uint64_t>(p->heap_c - p->heap_b));
    }
};

// Inlined basic_string::push_back.
inline void StrPushBack(Str* s, char ch) {
    std::uint64_t n = s->len;
    std::uint64_t cap = (s->p == s->buf) ? 15 : s->cap;
    if (cap < n + 1) sub_140ad25d0(s, n, 0, nullptr, 1);
    s->p[n] = ch;
    s->p[n + 1] = 0;
    s->len = n + 1;
}
}  // namespace

// 0x1400a7c00: original movement sender.  Copies the 56-byte movement packet,
// sends it when connected, and optionally logs a hex dump.
void Invoke_1400a7c00(void* functor, std::uint8_t* const* a2, const std::int32_t* size,
                      void* const* a4, const std::uint32_t* a5) {
    void* peer = *a4;
    const std::uint8_t* src = *a2;
    std::uint32_t chan = *a5;
    if (*size != 0x38)
        ThrowLogicError(GB_GP(const char, 0x140bca6a8));  // "native movement packet size mismatch"
    MovementPacket pkt;
    pkt.data = pkt.inline_data;
    pkt.heap_b = nullptr;
    pkt.heap_e = nullptr;
    pkt.heap_c = nullptr;
    __builtin_memcpy(pkt.inline_data, src, 0x38);
    MovementPacketGuard pg{&pkt};
    char* app = AppOf(functor);
    std::uint8_t sent = GB_FIELD(std::uint8_t, app, 0x10ea6);
    if (sent != 0) {
        sent = 0;
        if (GB_FIELD(std::int32_t, app, 0xe628) == 6) {
            ByteVec vec;
            sub_14073e980(&vec, &pkt);
            ByteVecGuard g{vec.b, vec.c};
            sent = sub_1405bd990(app + 0xeb40, peer, &vec, chan);
        }
        app = AppOf(functor);
    }
    if (GB_FIELD(std::uint8_t, app, 0xd94) == 0) return;
    Str s;
    s.p = s.buf;
    s.buf[0] = 0;
    s.len = 0;
    StrUnwindGuard sg{&s, true};
    const char* hex = GB_GP(const char, 0x140bca6cd);  // "0123456789abcdef"
    const std::uint8_t* p = pkt.data;
    for (int i = 0; i < 0x38; ++i) {
        std::uint8_t b = p[i];
        StrPushBack(&s, hex[b >> 4]);
        StrPushBack(&s, hex[b & 0xf]);
    }
    char* app2 = AppOf(functor);
    std::uint32_t deadline = sub_14073e870(app2 + 0xcab0);
    std::uint32_t last = sub_14073e870(app2 + 0xca38);
    // "Original movement sender: sent=%u reliable=%u last=%u deadline=%u raw=%s"
    sub_140305160(GB_GP(const char, 0x140bca6e0), static_cast<std::uint32_t>(sent), chan, last,
                  deadline, s.p);
    sg.armed = false;
    StrDestroyInline(&s);
}

// 0x1400a7fe0: forwards to the printf-style helper 0x1405c0d60 (r8/r9 are
// passed through unchanged by the original tail call).
std::uint64_t Invoke_1400a7fe0(void*, const char* const* a2, const std::uint64_t* a3,
                               std::uint64_t a4) {
    return sub_1405c0d60(*a2, *a3, a3, a4);
}

// 0x1400a7ff0
std::uint64_t Invoke_1400a7ff0(void* functor, std::uint64_t a2) {
    return sub_14012ad30(AppOf(functor) + 0xdc00, a2);
}

// 0x1400a8000: db(app+0xd5a8)->GetVar(name).Set(float).
void Invoke_1400a8000(void* functor, const char* const* a2, const float* a3) {
    char* db = AppOf(functor) + 0xd5a8;
    const char* name = *a2;
    float value = *a3;
    Str s;
    s.p = s.buf;
    if (name == nullptr)
        sub_140b99940(GB_GP(const char, 0x140bca730));  // "basic_string: construction from null is not valid"
    std::uint64_t n = gb_strlen(name);
    std::uint64_t len = n;
    char* d;
    if (n > 15) {
        d = sub_140ad2550(&s, &len, 0);
        s.p = d;
        s.cap = len;
        gb_memcpy(d, name, n);
        n = len;
        d = s.p;
    } else if (n == 1) {
        s.buf[0] = name[0];
        d = s.buf;
    } else if (n == 0) {
        d = s.buf;
    } else {
        gb_memcpy(s.buf, name, n);
        n = len;
        d = s.p;
    }
    d[n] = 0;
    s.len = n;
    StrUnwindGuard g{&s, true};
    char* v = static_cast<char*>(sub_1405cfad0(db, &s));
    char* sig = GB_FIELD(char*, v, 0x40);
    GB_FIELD(std::int32_t, v, 0x0) = 1;
    GB_FIELD(float, v, 0x10) = value;
    if (sig != nullptr) sub_140088ca0(GB_FIELD(void*, sig, 0x8), v);
    g.armed = false;
    StrDestroyInline(&s);
}

// 0x1400a8140: dialog-open predicate.  "GenericDialog" checks the generic
// dialog stack; other names go through the Lua dialog registry and finally
// the GUI entity lookup.
std::uint64_t Invoke_1400a8140(void* functor, const char* const* a2) {
    const char* name = *a2;
    int c = gb_strcmp(name, GB_GP(const char, 0x140bca762));  // "GenericDialog"
    char* app = AppOf(functor);
    if (c == 0) {
        void** p = GB_FIELD(void**, app, 0xbd30);
        if (p != nullptr && *p != nullptr)
            return static_cast<std::uint8_t>(GB_FIELD(std::uint8_t, app, 0xbd70) ^ 1);
        return 0;
    }
    std::uint64_t r = sub_1402e5470(app + 0xc698, name);
    if (r != 0) return r;
    char* app2 = AppOf(functor);
    Str s;
    char alloc;
    sub_140075c40(&s, name, &alloc);
    std::uint64_t res = sub_1405e9310(app2 + 0x8b8, &s);
    StrDestroyInline(&s);
    return res;
}

// 0x1400a8200: returns the 8-byte value produced by 0x1405fa930.
std::uint64_t Invoke_1400a8200(void*, void* const* a2) {
    std::uint64_t tmp;
    sub_1405fa930(&tmp, *a2);
    return tmp;
}

// 0x1400a8220: record (stride 0x118) of the vector at app+0xeb88 indexed by a
// u16; returns its int at +4, or -1 when out of range.
std::uint32_t Invoke_1400a8220(void* functor, const std::uint16_t* idx) {
    char* app = AppOf(functor);
    std::uint64_t i = *idx;
    std::uintptr_t b = GB_FIELD(std::uintptr_t, app, 0xeb88);
    std::uintptr_t e = GB_FIELD(std::uintptr_t, app, 0xeb90);
    std::uint64_t count = static_cast<std::uint64_t>(static_cast<std::int64_t>(e - b) >> 3) *
                          0xaf8af8af8af8af8bull;
    if (i < count) {
        std::uintptr_t rec = i * 0x118 + b;
        if (rec != 0) return GB_FIELD(std::uint32_t, rec, 0x4);
    }
    return 0xffffffffu;
}

}  // namespace gt::app

GB_HOOK(0x1400a5590, gt::app::Manager_1400a5590)
GB_HOOK(0x1400a5620, gt::app::Manager_1400a5620)
GB_HOOK(0x1400a56b0, gt::app::Manager_1400a56b0)
GB_HOOK(0x1400a5740, gt::app::Manager_1400a5740)
GB_HOOK(0x1400a57d0, gt::app::Manager_1400a57d0)
GB_HOOK(0x1400a5860, gt::app::Manager_1400a5860)
GB_HOOK(0x1400a58f0, gt::app::Manager_1400a58f0)
GB_HOOK(0x1400a5980, gt::app::Invoke_1400a5980)
GB_HOOK(0x1400a5990, gt::app::Invoke_1400a5990)
GB_HOOK(0x1400a5c60, gt::app::Invoke_1400a5c60)
GB_HOOK(0x1400a5db0, gt::app::Invoke_1400a5db0)
GB_HOOK(0x1400a5e00, gt::app::Invoke_1400a5e00)
GB_HOOK(0x1400a5e60, gt::app::Invoke_1400a5e60)
GB_HOOK(0x1400a5e80, gt::app::Invoke_1400a5e80)
GB_HOOK(0x1400a5f20, gt::app::Invoke_1400a5f20)
GB_HOOK(0x1400a5f70, gt::app::Invoke_1400a5f70)
GB_HOOK(0x1400a5f90, gt::app::Invoke_1400a5f90)
GB_HOOK(0x1400a5fa0, gt::app::Invoke_1400a5fa0)
GB_HOOK(0x1400a6030, gt::app::Invoke_1400a6030)
GB_HOOK(0x1400a60e0, gt::app::Invoke_1400a60e0)
GB_HOOK(0x1400a6190, gt::app::Invoke_1400a6190)
GB_HOOK(0x1400a6290, gt::app::Invoke_1400a6290)
GB_HOOK(0x1400a6590, gt::app::Invoke_1400a6590)
GB_HOOK(0x1400a65f0, gt::app::Invoke_1400a65f0)
GB_HOOK(0x1400a6610, gt::app::Invoke_1400a6610)
GB_HOOK(0x1400a6680, gt::app::Invoke_1400a6680)
GB_HOOK(0x1400a66e0, gt::app::Invoke_1400a66e0)
GB_HOOK(0x1400a6700, gt::app::Invoke_1400a6700)
GB_HOOK(0x1400a6830, gt::app::Invoke_1400a6830)
GB_HOOK(0x1400a6960, gt::app::Invoke_1400a6960)
GB_HOOK(0x1400a6af0, gt::app::Invoke_1400a6af0)
GB_HOOK(0x1400a6b30, gt::app::Invoke_1400a6b30)
GB_HOOK(0x1400a7c00, gt::app::Invoke_1400a7c00)
GB_HOOK(0x1400a7fe0, gt::app::Invoke_1400a7fe0)
GB_HOOK(0x1400a7ff0, gt::app::Invoke_1400a7ff0)
GB_HOOK(0x1400a8000, gt::app::Invoke_1400a8000)
GB_HOOK(0x1400a8140, gt::app::Invoke_1400a8140)
GB_HOOK(0x1400a8200, gt::app::Invoke_1400a8200)
GB_HOOK(0x1400a8220, gt::app::Invoke_1400a8220)
