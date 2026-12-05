// Batch gt-0032 (index 31): gt-app functions at 0x140098e20..0x14009a671.
// Almost all of them are std::function _M_manager / _M_invoke instances for
// lambdas created inside App::Init, App::Update, App::PunchWorld,
// App::OnMessage and App::TearDownWorldRenderer (RTTI typeinfo names in the
// manager "get type info" branch).  Translated from text/chunks/1400906f0.asm,
// objdump of out/base.exe and the ida-full Hex-Rays output.
//
// The big application object ("base" below, the captured App*) is not owned
// by a struct header yet, so its fields are reached with GB_FIELD at the
// observed offsets.  std::map<int, T*> trees (node: left +0x10, right +0x18,
// key +0x20, value +0x28) are walked inline exactly like the original.
//
// std::function layout (GCC): _Any_data storage[16] +0x00, _M_manager +0x10,
// _M_invoker +0x18.  Manager ops: 0 get_type_info, 1 get_functor_ptr,
// 2 clone_functor, 3 destroy_functor.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                  // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);          // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                  // __cxa_allocate_exception
void sub_140af2410(void* e);                              // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);            // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* e);                              // std::logic_error::~logic_error
[[noreturn]] void sub_140b99cb0();                        // std::__throw_bad_function_call
[[noreturn]] void sub_140b99a80(const char* what);        // std::__throw_out_of_range

// original code
void* sub_14073e980(void* out_vec, void* arg);
std::uint8_t sub_1405bd990(void* self, void* p, void* vec, int flag);
void* sub_1405cfad0(void* vars, void* key);
void sub_140088ca0(void* p, void* var);
void sub_140218d80(void* a, void* b, void* c, void* d, void* e, void* fns);
void sub_140b6d3d0(void* fns6);                           // destroys 6 std::function (reverse order)
void sub_14020d990(void* a, void* b, void* c, void* d, void* e, void* f);
std::uint64_t sub_14018c3c0(void* a, void* b);
void sub_140017490(void* fns2);                           // destroys 2 std::function (reverse order)
void* sub_140279320(void* out_rect, void* any_data, void* obj);
void** sub_140277ba0(void* any_data);
void sub_14082b240(void* tree, void* rect, void* out_vec);
std::uint64_t sub_140098b20(void* any_data);
std::uint64_t sub_140098b90(void* any_data);

// std::function managers / invokers of the original (only their addresses
// are stored here, exactly as the original does)
std::uint64_t sub_1400a1b00(void*, void*, int);
void sub_1400a9b00();
std::uint64_t sub_1400a1b40(void*, void*, int);
void sub_1400a1b30();
std::uint64_t sub_1400a1b80(void*, void*, int);
void sub_1400a6030();
std::uint64_t sub_1400a1bd0(void*, void*, int);
void sub_1400a1bc0();
std::uint64_t sub_1400a1c10(void*, void*, int);
void sub_1400a9b70();
std::uint64_t sub_1400a1c50(void*, void*, int);
void sub_1400a1c40();
std::uint64_t sub_1400a1c90(void*, void*, int);
void sub_1400a32f0();
std::uint64_t sub_140099a10(void*, void*, int);
void sub_140099d80();
std::uint64_t sub_140275a50(void*, void*, int);
std::uint64_t sub_140275a80(void*, void*, int);
std::uint64_t sub_140275ac0(void*, void*, int);
std::uint64_t sub_140275af0(void*, void*, int);
void sub_140277c00();
void sub_140277e90();
std::uint64_t sub_140098b50(void*, void*, int);
std::uint64_t sub_140098ba0(void*, void*, int);
}

namespace gt::app {
namespace {

#define F(T, p, off) GB_FIELD(T, p, off)

using Manager = std::uint64_t (*)(void*, void*, int);
using AnyInvoker = void (*)();

// One std::function object without a destructor (used inside aggregates
// whose destructor is an original function).
struct FnSlot {
    std::uint64_t storage[2];
    Manager manager;
    void* invoker;
};
static_assert(sizeof(FnSlot) == 0x20);

// Stand-alone std::function temporary: ~_Function_base inline.
struct RawFunction : FnSlot {
    ~RawFunction() {
        if (manager != nullptr) manager(this, this, 3);
    }
};

// The 6 std::function block passed to sub_140218d80 (destroyed by
// sub_140b6d3d0).
struct FnBundle6 {
    FnSlot f[6];
    ~FnBundle6() { sub_140b6d3d0(this); }
};
static_assert(sizeof(FnBundle6) == 0xc0);

// Closure holding two std::function (destroyed by sub_140017490).
struct FnPair {
    FnSlot a;
    FnSlot b;
    ~FnPair() { sub_140017490(this); }
};
static_assert(sizeof(FnPair) == 0x40);

// std::vector<T*> raw layout.
struct RawVec {
    char* begin;
    char* end;
    char* cap;
};

// Vector temporary freed with sized delete.
struct VecGuard : RawVec {
    ~VecGuard() {
        if (begin != nullptr) sub_140af1ff0(begin, static_cast<std::uint64_t>(cap - begin));
    }
};

// std::map<int, ...> lower_bound as walked by the original.
inline char* TreeLowerBound(char* header, char* root, std::int32_t k) {
    char* n = root;
    char* cand = header;
    while (n != nullptr) {
        char* l = F(char*, n, 0x10);
        char* r = F(char*, n, 0x18);
        if (k > F(std::int32_t, n, 0x20)) {
            n = r;
        } else {
            cand = n;
            n = l;
        }
    }
    return cand;
}

inline void* TypeInfo(std::uint64_t va) { return GB_GP(char, va); }

// Manager of a locally stored, trivially copyable 8-byte functor.
inline std::uint64_t LocalManager8(void** dest, void** src, int op, void* ti) {
    if (op == 0) {
        *dest = ti;
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *src;
    }
    return 0;
}

// Manager of a locally stored empty functor (clone is a no-op).
inline std::uint64_t LocalManagerEmpty(void** dest, void* src, int op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return 0;
    }
    if (op == 1) *dest = src;
    return 0;
}

// Manager of a heap-stored functor of `size` bytes.
template <std::uint64_t Size>
inline std::uint64_t HeapManager(void** dest, void** src, int op, void* ti) {
    if (op == 0) {
        *dest = ti;
        return 0;
    }
    if (op == 1) {
        *dest = *src;
    } else if (op == 2) {
        char* s = static_cast<char*>(*src);
        char* p = static_cast<char*>(sub_140af2030(Size));
        std::memcpy(p, s, Size);
        *dest = p;
    } else if (op == 3) {
        void* p = *dest;
        if (p != nullptr) sub_140af1ff0(p, Size);
    }
    return 0;
}

// Same quieting as the original's inlined `f + 16.0f`: NaN inputs are
// returned quiet without performing the addition.
inline float AddPadded(float f) {
    std::uint32_t b;
    std::memcpy(&b, &f, 4);
    if ((~b & 0x7f800000u) == 0 && (b & 0x7fffffu) != 0) {
        if ((b & 0x400000u) != 0) return f;
        b |= 0x400000u;
        float q;
        std::memcpy(&q, &b, 4);
        return q;
    }
    return f + 16.0f;
}

}  // namespace

// ---------------------------------------------------------------------------
// Managers of locally stored 8-byte lambdas.

// 0x140098e20: App::Init()::{lambda()#19}
std::uint64_t InitLambda19_Manager(void** d, void** s, int op) { return LocalManager8(d, s, op, TypeInfo(0x140bc9b90)); }
// 0x140098e60: App::Init()::{lambda()#20}
std::uint64_t InitLambda20_Manager(void** d, void** s, int op) { return LocalManager8(d, s, op, TypeInfo(0x140bc9b80)); }
// 0x140098eb0: App::Init()::{lambda()#21}
std::uint64_t InitLambda21_Manager(void** d, void** s, int op) { return LocalManager8(d, s, op, TypeInfo(0x140bc9b70)); }
// 0x140098ff0: App::Init()::{lambda()#22}
std::uint64_t InitLambda22_Manager(void** d, void** s, int op) { return LocalManager8(d, s, op, TypeInfo(0x140bc9b60)); }
// 0x140099030: App::Init() lambda (typeinfo 0x140bc9b50)
std::uint64_t InitLambda_bc9b50_Manager(void** d, void** s, int op) { return LocalManager8(d, s, op, TypeInfo(0x140bc9b50)); }
// 0x140099070: App::Init()::{lambda(int)#2}
std::uint64_t InitLambdaInt2_Manager(void** d, void** s, int op) { return LocalManager8(d, s, op, TypeInfo(0x140bc9b40)); }

// 0x140099110: empty functor; type info pointer read from the .refptr slot
// at 0x140d07b70.
std::uint64_t EmptyLambda_d07b70_Manager(void** d, void* s, int op) {
    return LocalManagerEmpty(d, s, op, GB_G(void*, 0x140d07b70));
}
// 0x140099150: App::Init()::{lambda(unsigned int)#4}
std::uint64_t InitLambdaUInt4_Manager(void** d, void* s, int op) { return LocalManagerEmpty(d, s, op, TypeInfo(0x140bc9b30)); }
// 0x140099190: App::Init()::{lambda(uint,int,int,int,int,int,float)#1}::...::{lambda()#1}
std::uint64_t InitLambdaSpawnVoid_Manager(void** d, void* s, int op) { return LocalManagerEmpty(d, s, op, TypeInfo(0x140bc9b20)); }
// 0x1400991d0: App::Init()::{lambda(uint,int,int,int,int,int,float)#1}::...::{lambda(unsigned long long)#1}
std::uint64_t InitLambdaSpawnU64_Manager(void** d, void* s, int op) { return LocalManagerEmpty(d, s, op, TypeInfo(0x140bc9b10)); }

// Managers of heap-stored lambdas.
// 0x140099a10: App::Update()::{lambda()#3}::operator()::{lambda(gt::WorldObjectData&)#1} (24 bytes)
std::uint64_t UpdateLambda3WorldObject_Manager(void** d, void** s, int op) { return HeapManager<0x18>(d, s, op, TypeInfo(0x140bca178)); }
// 0x140099aa0: App::Update()::{lambda()#3} (24 bytes)
std::uint64_t UpdateLambda3_Manager(void** d, void** s, int op) { return HeapManager<0x18>(d, s, op, TypeInfo(0x140bca0f8)); }
// 0x140099b30: App::Update()::{lambda(gt::SpawnData&, unsigned int)#1} (24 bytes)
std::uint64_t UpdateLambdaSpawn_Manager(void** d, void** s, int op) { return HeapManager<0x18>(d, s, op, TypeInfo(0x140bca0e8)); }
// 0x140099bc0: App::PunchWorld(CL_Vec2<float>, bool)::{lambda()#23} (56 bytes)
std::uint64_t PunchWorldLambda23_Manager(void** d, void** s, int op) { return HeapManager<0x38>(d, s, op, TypeInfo(0x140bca058)); }
// 0x140099c60: App::OnMessage(Message&)::{lambda()#3} (32 bytes)
std::uint64_t OnMessageLambda3_Manager(void** d, void** s, int op) { return HeapManager<0x20>(d, s, op, TypeInfo(0x140bc9e80)); }
// 0x140099cf0: App::TearDownWorldRenderer()::{lambda(unsigned long long, std::string const&)#1} (32 bytes)
std::uint64_t TearDownLambda1_Manager(void** d, void** s, int op) { return HeapManager<0x20>(d, s, op, TypeInfo(0x140bc9df0)); }

// ---------------------------------------------------------------------------
// Invokers.

// 0x140098ea0: returns u32 at captured App +0xc688.
std::uint32_t Invoke_098ea0(char** fn) { return F(std::uint32_t, *fn, 0xc688); }

// 0x140098ef0: when the feature flag at +0xedbc is set and the id at +0xedb8
// is present in both maps (+0xed78 and +0x3d38) with a non-null +0x12b8
// object, returns id + 1, else 0.
std::uint32_t Invoke_098ef0(char** fn) {
    char* base = *fn;
    if (F(std::uint8_t, base, 0xedbc) == 0) return 0;
    char* root = F(char*, base, 0xed80);
    if (root == nullptr) return 0;
    std::int32_t k = F(std::int32_t, base, 0xedb8);
    char* hdr = base + 0xed78;
    char* c = TreeLowerBound(hdr, root, k);
    if (hdr == c) return 0;
    if (k < F(std::int32_t, c, 0x20)) return 0;
    char* root2 = F(char*, base, 0x3d40);
    if (root2 == nullptr) return 0;
    char* hdr2 = base + 0x3d38;
    char* c2 = TreeLowerBound(hdr2, root2, k);
    if (hdr2 == c2) return 0;
    if (k < F(std::int32_t, c2, 0x20)) return 0;
    if (F(void*, F(char*, c2, 0x28), 0x12b8) == nullptr) return 0;
    return static_cast<std::uint32_t>(k + 1);
}

// 0x1400990b0: find the 0x128-byte record with id *key in the global vector
// [0x140dedbc0, 0x140dedbc8).
std::int32_t* Invoke_0990b0(void* /*fn*/, const std::int32_t* key) {
    char* p = GB_G(char*, 0x140dedbc0);
    char* e = GB_G(char*, 0x140dedbc8);
    if (p == e) return nullptr;
    std::int32_t k = *key;
    for (;;) {
        if (k == *reinterpret_cast<std::int32_t*>(p)) return reinterpret_cast<std::int32_t*>(p);
        p += 0x128;
        if (e == p) return nullptr;
    }
}

// 0x140099140: *arg - 1.
std::uint32_t Invoke_099140(void* /*fn*/, const std::uint32_t* v) { return *v - 1; }

// 0x140099180: returns 1.
std::uint32_t Invoke_099180() { return 1; }

// 0x1400991c0: returns 0.
std::uint32_t Invoke_0991c0() { return 0; }

// 0x140099200: counter/position bookkeeping for a received object.
void Invoke_099200(char** fn, char* obj) {
    char* base = fn[0];
    char* cap = fn[1];
    if (F(std::uint8_t, base, 0xd1ec) != 0 && cap != nullptr &&
        *F(std::uint8_t*, obj, 0x38) == 0x17) {
        std::uint32_t x = F(std::uint32_t, cap, 0xd0);
        F(std::int32_t, base, 0xd218) += 1;
        F(std::uint32_t, base, 0xd224) = x;
        F(std::uint32_t, base, 0xd228) = F(std::uint32_t, cap, 0xd4);
    }
    if (F(std::uint8_t, base, 0x10ea6) == 0) return;
    if (F(std::int32_t, base, 0xe628) != 6) return;
    std::uint8_t r;
    {
        VecGuard v{};
        sub_14073e980(&v, obj);
        r = sub_1405bd990(base + 0xeb40, F(void*, base, 0xeb48), &v, 1);
    }
    if (r == 0) return;
    if (*F(std::uint8_t*, obj, 0x38) != 3) return;
    F(std::int32_t, base, 0xe030) += 1;
}

// 0x140099340: second half of 0x140099200 alone.
void Invoke_099340(char** fn, char* obj) {
    char* base = *fn;
    if (F(std::uint8_t, base, 0x10ea6) == 0) return;
    if (F(std::int32_t, base, 0xe628) != 6) return;
    std::uint8_t r;
    {
        VecGuard v{};
        sub_14073e980(&v, obj);
        r = sub_1405bd990(base + 0xeb40, F(void*, base, 0xeb48), &v, 1);
    }
    if (r == 0) return;
    if (*F(std::uint8_t*, obj, 0x38) != 3) return;
    F(std::int32_t, base, 0xe030) += 1;
}

// 0x140099430: look up a variant by name in the variant map at App +0xd5a8,
// store it, and publish (type, value) and "has signal" to the captured
// outputs.
void* Invoke_099430(char*** fn, void* /*unused*/, void* key) {
    char** c = *fn;
    char** out = reinterpret_cast<char**>(c[0]);
    *out = static_cast<char*>(sub_1405cfad0(c[1] + 0xd5a8, key));
    char** pr = reinterpret_cast<char**>(c[2]);
    char* var = *reinterpret_cast<char**>(pr[0]);
    char* dst = pr[1];
    std::uint32_t v10 = F(std::uint32_t, var, 0x10);
    F(std::uint32_t, dst, 0) = F(std::uint32_t, var, 0);
    char* var2 = *reinterpret_cast<char**>(c[0]);
    F(std::uint32_t, dst, 4) = v10;
    char* res = c[3];
    F(std::uint8_t, res, 8) = F(void*, var2, 0x40) != nullptr;
    return res;
}

namespace {
// Shared head of 0x140099490 / 0x140099500: set the variant to type 1 with
// value 0 and fire its change signal.
inline void ResetVariant(char* var) {
    char* sig = F(char*, var, 0x40);
    F(std::uint32_t, var, 0) = 1;
    F(std::uint32_t, var, 0x10) = 0;
    if (sig != nullptr) sub_140088ca0(F(void*, sig, 8), var);
}
}  // namespace

// 0x140099490
char* Invoke_099490(char*** fn) {
    ResetVariant(*fn[0]);
    char** pr = fn[1];
    char* var = *reinterpret_cast<char**>(pr[0]);
    char* dst = pr[1];
    std::uint64_t lo = F(std::uint32_t, var, 0);
    std::uint64_t hi = F(std::uint32_t, var, 0x10);
    F(std::uint8_t, dst, 8) = F(void*, var, 0x40) != nullptr;
    F(std::uint64_t, dst, 0) = lo | (hi << 32);
    return var;
}

// 0x140099500
char* Invoke_099500(char*** fn) {
    ResetVariant(*fn[0]);
    char** pr = fn[1];
    char* var = *reinterpret_cast<char**>(pr[0]);
    char* dst = pr[1];
    std::uint32_t hi = F(std::uint32_t, var, 0x10);
    std::uint32_t lo = F(std::uint32_t, var, 0);
    F(std::uint32_t, dst, 4) = hi;
    F(std::uint32_t, dst, 0) = lo;
    return dst;
}

// 0x140099560: sign bit of +0x13ac of the local player's +0x12b8 object
// (id at +0xedb8, map at +0x3d38); 1 when absent.
std::uint32_t Invoke_099560(char** fn) {
    char* base = *fn;
    char* root = F(char*, base, 0x3d40);
    if (root == nullptr) return 1;
    char* hdr = base + 0x3d38;
    std::int32_t k = F(std::int32_t, base, 0xedb8);
    char* c = TreeLowerBound(hdr, root, k);
    if (hdr == c) return 1;
    if (k < F(std::int32_t, c, 0x20)) return 1;
    char* p = F(char*, F(char*, c, 0x28), 0x12b8);
    if (p == nullptr) return 1;
    return F(std::uint32_t, p, 0x13ac) >> 31;
}

// 0x140099600: find the 0x8058-byte element with id *key (at +8) in the
// std::deque at App +0xf478 (one element per node).
char* Invoke_099600(char** fn, const std::int32_t* key) {
    char* base = *fn;
    char* cur = F(char*, base, 0xf478);
    char* fin = F(char*, base, 0xf498);
    if (cur == fin) return nullptr;
    std::int32_t k = *key;
    char* last = F(char*, base, 0xf488);
    char** node = F(char**, base, 0xf490);
    for (;;) {
        if (k == F(std::int32_t, cur, 8)) return cur;
        cur += 0x8058;
        if (cur == last) {
            cur = node[1];
            if (fin == cur) return nullptr;
            node += 1;
            last = cur + 0x8058;
        } else if (fin == cur) {
            return nullptr;
        }
    }
}

namespace {
// std::__cxx11::string with SSO buffer (GCC 16 ABI), freed like the original.
struct LocalString {
    char* ptr;
    std::uint64_t len;
    union {
        std::uint64_t cap;
        char buf[16];
    };
    ~LocalString() {
        if (ptr != buf) sub_140af1ff0(ptr, cap + 1);
    }
};
}  // namespace

// 0x140099670: float value of the "graphic_detail" variant (initialised to
// type 1 / 0 when unset).
float Invoke_099670(char** fn) {
    char* vars = *fn + 0xd5a8;
    LocalString s;
    s.ptr = s.buf;
    std::memcpy(s.buf, "graphic_detail", 15);
    s.len = 14;
    char* v = static_cast<char*>(sub_1405cfad0(vars, &s));
    float r;
    if (F(std::int32_t, v, 0) != 0) {
        r = F(float, v, 0x10);
    } else {
        char* sig = F(char*, v, 0x40);
        F(std::uint32_t, v, 0) = 1;
        F(std::uint32_t, v, 0x10) = 0;
        if (sig != nullptr) {
            sub_140088ca0(F(void*, sig, 8), v);
            r = F(float, v, 0x10);
        } else {
            r = 0.0f;
        }
    }
    return r;
}

// 0x140099740: look up "music_vol" and publish (type, value), "has signal".
char* Invoke_099740(char*** fn) {
    char** c = *fn;
    char* app = c[1];
    char** out;
    {
        LocalString s;
        s.ptr = s.buf;
        std::memcpy(s.buf, "music_vol", 10);
        s.len = 9;
        out = reinterpret_cast<char**>(c[0]);
        *out = static_cast<char*>(sub_1405cfad0(app + 0xd5a8, &s));
    }
    char** pr = reinterpret_cast<char**>(c[2]);
    char* var = *reinterpret_cast<char**>(pr[0]);
    char* dst = pr[1];
    std::uint64_t lo = F(std::uint32_t, var, 0);
    std::uint64_t hi = F(std::uint32_t, var, 0x10);
    char* res = c[3];
    F(std::uint8_t, dst, 8) = F(void*, var, 0x40) != nullptr;
    F(std::uint64_t, dst, 0) = lo | (hi << 32);
    return res;
}

// 0x140099800: builds the six callbacks and calls sub_140218d80 on App +0x2220.
void Invoke_099800(char** fn, void* arg, void** arg2) {
    char* base = fn[0];
    void* p1 = fn[1];
    FnBundle6 b;
    b.f[0] = FnSlot{{0, 0}, nullptr, nullptr};
    b.f[1] = FnSlot{{0, 0}, &sub_1400a1b00, reinterpret_cast<void*>(&sub_1400a9b00)};
    b.f[2] = FnSlot{{reinterpret_cast<std::uint64_t>(base), 0}, &sub_1400a1b40, reinterpret_cast<void*>(&sub_1400a1b30)};
    b.f[3] = FnSlot{{reinterpret_cast<std::uint64_t>(base), 0}, &sub_1400a1b80, reinterpret_cast<void*>(&sub_1400a6030)};
    b.f[4] = FnSlot{{reinterpret_cast<std::uint64_t>(p1), 0}, &sub_1400a1bd0, reinterpret_cast<void*>(&sub_1400a1bc0)};
    b.f[5] = FnSlot{{0, 0}, &sub_1400a1c10, reinterpret_cast<void*>(&sub_1400a9b70)};
    sub_140218d80(base + 0x2220, arg, p1, base + 0xeb80, *arg2, &b);
}

// 0x140099d80: invoker of the App::Update lambda (heap functor {App*, p, q}).
void Invoke_099d80(char*** fn, void* arg) {
    char** c = *fn;
    char* base = c[0];
    sub_14020d990(base + 0x2220, c[1], base + 0xeb80, base + 0xeba8, arg, c[2]);
}

// 0x140099dd0 / 0x140099de0 / 0x140099df0: forward to sub_14018c3c0 on App +0x11020.
std::uint64_t Invoke_099dd0(char** fn, void* arg) { return sub_14018c3c0(*fn + 0x11020, arg); }
std::uint64_t Invoke_099de0(char** fn, void* arg) { return sub_14018c3c0(*fn + 0x11020, arg); }
std::uint64_t Invoke_099df0(char** fn, void* arg) { return sub_14018c3c0(*fn + 0x11020, arg); }

// 0x140099e00: in state 6, call the std::function<void(bool&)> at App +0xb5a8.
void Invoke_099e00(char** fn) {
    char* base = *fn;
    if (F(std::int32_t, base, 0xe08) != 6) return;
    std::uint8_t flag = 0;
    if (F(void*, base, 0xb5b8) == nullptr) sub_140b99cb0();
    reinterpret_cast<void (*)(void*, std::uint8_t*)>(F(void*, base, 0xb5c0))(base + 0xb5a8, &flag);
}

// 0x140099e50: App::Update()::{lambda()#3} body: collects the world objects in
// the local player's view rectangle and applies the per-object callback.
void Invoke_099e50(char*** fn) {
    char** c = *fn;
    FnPair pair;
    pair.a = FnSlot{{reinterpret_cast<std::uint64_t>(c[0]), 0}, &sub_1400a1c50, reinterpret_cast<void*>(&sub_1400a1c40)};
    pair.b = FnSlot{{reinterpret_cast<std::uint64_t>(c[0]), 0}, &sub_1400a1c90, reinterpret_cast<void*>(&sub_1400a32f0)};
    char* base = c[0];
    char* other = c[1];
    RawFunction fc;
    fc.storage[0] = 0;
    fc.storage[1] = 0;
    fc.manager = nullptr;
    {
        char** heap = static_cast<char**>(sub_140af2030(0x18));
        fc.storage[0] = reinterpret_cast<std::uint64_t>(heap);
        heap[2] = reinterpret_cast<char*>(&pair);
        heap[0] = base;
        heap[1] = other;
    }
    fc.manager = &sub_140099a10;
    fc.invoker = reinterpret_cast<void*>(&sub_140099d80);

    char* root = F(char*, base, 0x3d40);
    char* hdr = base + 0x3d38;
    char* cand = nullptr;
    std::int32_t k = 0;
    if (root != nullptr) {
        k = F(std::int32_t, c[2], 0x20);
        cand = TreeLowerBound(hdr, root, k);
    }
    if (root == nullptr || hdr == cand || k < F(std::int32_t, cand, 0x20))
        sub_140b99a80(GB_GP(const char, 0x140bc7fc0));  // "map::at"

    char* world = base + 0x2220;
    char* player = F(char*, F(char*, cand, 0x28), 0x12b8);
    char* range[2] = {other + 0xf0, other + 0x40};

    RawFunction g0;
    g0.storage[0] = 0;
    g0.storage[1] = 0;
    g0.manager = &sub_140275a50;
    g0.invoker = reinterpret_cast<void*>(&sub_140279320);
    RawFunction g1;
    g1.storage[0] = reinterpret_cast<std::uint64_t>(world);
    g1.storage[1] = reinterpret_cast<std::uint64_t>(range);
    g1.manager = &sub_140275a80;
    g1.invoker = reinterpret_cast<void*>(&sub_140277ba0);
    RawFunction g2;
    g2.storage[0] = 0;
    g2.storage[1] = 0;
    g2.manager = &sub_140275ac0;
    g2.invoker = reinterpret_cast<void*>(&sub_140277c00);
    RawFunction g3;
    g3.storage[0] = reinterpret_cast<std::uint64_t>(world);
    g3.storage[1] = reinterpret_cast<std::uint64_t>(&fc);
    g3.manager = &sub_140275af0;
    g3.invoker = reinterpret_cast<void*>(&sub_140277e90);

    if ((F(std::uint8_t, player, 0x12c) & 1) == 0) {
        struct Rect {
            float x0, y0, x1, y1;
        };
        Rect r;
        sub_140279320(&r, &g0, player);
        const float x0 = r.x0;
        const float y0 = r.y0;
        const float x1 = r.x1;
        const float y1 = r.y1;
        VecGuard v{};
        Rect q = r;
        void** tree = sub_140277ba0(&g1);
        sub_14082b240(*tree, &q, &v);
        if (v.begin != v.end) {
            std::uint32_t i = 0;
            do {
                char** slot = reinterpret_cast<char**>(v.begin) + i;
                char* obj = *slot;
                const float ox = F(float, obj, 4);
                const float oy = F(float, obj, 8);
                const float ox2 = AddPadded(ox);
                const float oy2 = AddPadded(oy);
                if (ox2 > x0 && x1 > ox && oy2 > y0 && y1 > oy) {
                    if (g2.manager == nullptr) sub_140b99cb0();
                    const float f = reinterpret_cast<float (*)(void*, void*)>(g2.invoker)(&g2, obj);
                    if (f == 1.0f) {
                        char* o2 = *slot;
                        bool call;
                        if (F(std::uint16_t, o2, 0) == 0x65a) {
                            call = F(std::uint8_t, player, 0x1b9) != 0xff &&
                                   F(std::uint8_t, player, 0x1ba) == 0xff;
                        } else {
                            call = true;
                        }
                        if (call) {
                            if (g3.manager == nullptr) sub_140b99cb0();
                            reinterpret_cast<void (*)(void*, void*)>(g3.invoker)(&g3, o2);
                        }
                    }
                }
                ++i;
            } while (static_cast<std::uint64_t>(i) <
                     static_cast<std::uint64_t>(static_cast<std::int64_t>(v.end - v.begin) >> 3));
        }
    }
}

// 0x14009a520: tries the two App::Init bool callbacks in order.
std::uint64_t Invoke_09a520(char** fn) {
    char* base = *fn;
    FnSlot a{{reinterpret_cast<std::uint64_t>(base), 0}, &sub_140098b50, reinterpret_cast<void*>(&sub_140098b20)};
    FnSlot b{{reinterpret_cast<std::uint64_t>(base), 0}, &sub_140098ba0, reinterpret_cast<void*>(&sub_140098b90)};
    std::uint64_t r = sub_140098b20(&a);
    if (static_cast<std::uint8_t>(r) != 0) return r;
    return sub_140098b90(&b);
}

namespace {
// Releases an allocated exception if its constructor throws (cleanup pad).
struct ExcGuard {
    void* e;
    ~ExcGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};
}  // namespace

// 0x14009a5b0: +0x13ac of the +0x12b8 object of the avatar with id *key - 1;
// throws std::logic_error when it vanished.
std::uint32_t Invoke_09a5b0(char** fn, const std::int32_t* key) {
    char* base = *fn;
    char* root = F(char*, base, 0x3d40);
    if (root != nullptr) {
        std::int32_t k = *key - 1;
        char* hdr = base + 0x3d38;
        char* c = TreeLowerBound(hdr, root, k);
        if (hdr != c && k >= F(std::int32_t, c, 0x20)) {
            char* p = F(char*, F(char*, c, 0x28), 0x12b8);
            if (p != nullptr) return F(std::uint32_t, p, 0x13ac);
        }
    }
    void* e = sub_140af2120(0x10);
    {
        ExcGuard g{e};
        // "pet battle quick slots: local NetAvatar owner vanished"
        sub_140aa5ba0(e, GB_GP(const char, 0x140bc7fc8));
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

}  // namespace gt::app

GB_HOOK(0x140098e20, gt::app::InitLambda19_Manager)
GB_HOOK(0x140098e60, gt::app::InitLambda20_Manager)
GB_HOOK(0x140098ea0, gt::app::Invoke_098ea0)
GB_HOOK(0x140098eb0, gt::app::InitLambda21_Manager)
GB_HOOK(0x140098ef0, gt::app::Invoke_098ef0)
GB_HOOK(0x140098ff0, gt::app::InitLambda22_Manager)
GB_HOOK(0x140099030, gt::app::InitLambda_bc9b50_Manager)
GB_HOOK(0x140099070, gt::app::InitLambdaInt2_Manager)
GB_HOOK(0x1400990b0, gt::app::Invoke_0990b0)
GB_HOOK(0x140099110, gt::app::EmptyLambda_d07b70_Manager)
GB_HOOK(0x140099140, gt::app::Invoke_099140)
GB_HOOK(0x140099150, gt::app::InitLambdaUInt4_Manager)
GB_HOOK(0x140099180, gt::app::Invoke_099180)
GB_HOOK(0x140099190, gt::app::InitLambdaSpawnVoid_Manager)
// 0x1400991c0 not hooked: 3-byte entry, next function follows within 5 bytes
GB_HOOK(0x1400991d0, gt::app::InitLambdaSpawnU64_Manager)
GB_HOOK(0x140099200, gt::app::Invoke_099200)
GB_HOOK(0x140099340, gt::app::Invoke_099340)
GB_HOOK(0x140099430, gt::app::Invoke_099430)
GB_HOOK(0x140099490, gt::app::Invoke_099490)
GB_HOOK(0x140099500, gt::app::Invoke_099500)
GB_HOOK(0x140099560, gt::app::Invoke_099560)
GB_HOOK(0x140099600, gt::app::Invoke_099600)
GB_HOOK(0x140099670, gt::app::Invoke_099670)
GB_HOOK(0x140099740, gt::app::Invoke_099740)
GB_HOOK(0x140099800, gt::app::Invoke_099800)
GB_HOOK(0x140099a10, gt::app::UpdateLambda3WorldObject_Manager)
GB_HOOK(0x140099aa0, gt::app::UpdateLambda3_Manager)
GB_HOOK(0x140099b30, gt::app::UpdateLambdaSpawn_Manager)
GB_HOOK(0x140099bc0, gt::app::PunchWorldLambda23_Manager)
GB_HOOK(0x140099c60, gt::app::OnMessageLambda3_Manager)
GB_HOOK(0x140099cf0, gt::app::TearDownLambda1_Manager)
GB_HOOK(0x140099d80, gt::app::Invoke_099d80)
GB_HOOK(0x140099dd0, gt::app::Invoke_099dd0)
GB_HOOK(0x140099de0, gt::app::Invoke_099de0)
GB_HOOK(0x140099df0, gt::app::Invoke_099df0)
GB_HOOK(0x140099e00, gt::app::Invoke_099e00)
GB_HOOK(0x140099e50, gt::app::Invoke_099e50)
GB_HOOK(0x14009a520, gt::app::Invoke_09a520)
GB_HOOK(0x14009a5b0, gt::app::Invoke_09a5b0)
