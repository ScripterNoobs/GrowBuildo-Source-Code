// Batch gt-0152 (index 151): 0x140261160 .. 0x140262320 (40 functions).
// std::function plumbing generated for lambdas (NativeWorldView::AvatarLabel
// and neighbours, per the typeinfo names): _Function_handler::_M_manager for
// locally stored functors (op 0 get_type_info, op 1 get_functor_ptr, op 2
// clone, op 3 destroy) and heap-stored functors (operator new/delete of the
// closure size), plus the lambda invokers (_M_invoke) of this range.
//
// Shared observations
//   * std::function layout: +0x00 _Any_data (16 bytes), +0x10 _M_manager,
//     +0x18 _M_invoker; an empty function (manager == nullptr) calls
//     std::__throw_bad_function_call (0x140b99cb0).
//   * 0x140008d50 returns the app singleton (GetApp); app+0xe59c is an int.
//   * object+0x720 is a std::function returning a pointer to 8 floats; words
//     0,1,6,7 are copied to object+0xa50 (movups/movups/shufps 0xe4).
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" void* sub_140008d50();                                  // GetApp()
extern "C" [[noreturn]] void sub_140b99cb0();                      // std::__throw_bad_function_call
extern "C" void* sub_140af2030(std::uint64_t size);                // operator new(size_t)
extern "C" void sub_140af1ff0(void* p, std::uint64_t size);        // operator delete(void*, size_t)
extern "C" void* sub_140af2120(std::uint64_t size);                // __cxa_allocate_exception
extern "C" void sub_140af2410(void* exc);                          // __cxa_free_exception
extern "C" [[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);  // __cxa_throw
extern "C" void sub_140ac6080(void* self, const char* what);       // std::invalid_argument::invalid_argument(const char*)
extern "C" void* sub_140793ae0(void* self, float a, float b, float c, float d, int e, int f);

namespace gt::world {
namespace {

template <class T>
inline T& F(void* base, std::uint64_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(base) + off);
}

using Invoker1 = void* (*)(void* functor);

// _M_manager for a locally stored functor that only answers ops 0 and 1.
inline bool LocalManager2(void** dest, void* src, int op, void* tinfo) {
    if (op == 0) {
        *dest = tinfo;
        return false;
    }
    if (op == 1) *dest = src;
    return false;
}

// _M_manager for a locally stored, trivially copyable 8-byte functor.
inline bool LocalManager4(void** dest, void* src, int op, void* tinfo) {
    if (op == 0) {
        *dest = tinfo;
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        *dest = *static_cast<void**>(src);
    }
    return false;
}

// _M_manager for a heap-stored, trivially copyable functor of `size` bytes.
inline bool HeapManager(void** dest, void** src, int op, void* tinfo, std::uint64_t size) {
    if (op == 0) {
        *dest = tinfo;
    } else if (op == 1) {
        *dest = *src;
    } else if (op == 2) {
        void* s = *src;
        void* d = sub_140af2030(size);
        std::memcpy(d, s, size);
        *dest = d;
    } else if (op == 3) {
        void* p = *dest;
        if (p != nullptr) sub_140af1ff0(p, size);
    }
    return false;
}

// Common body: store app->+0xe59c at obj+0xa28, call the std::function at
// obj+0x720 and copy words 0,1,6,7 of its result to obj+0xa50.
inline void* RefreshA50(void* obj) {
    void* app = sub_140008d50();
    F<std::int32_t>(obj, 0xa28) = F<std::int32_t>(app, 0xe59c);
    if (F<void*>(obj, 0x730) == nullptr) sub_140b99cb0();
    void* r = F<Invoker1>(obj, 0x738)(static_cast<char*>(obj) + 0x720);
    std::uint32_t w0 = F<std::uint32_t>(r, 0x00);
    std::uint32_t w1 = F<std::uint32_t>(r, 0x04);
    std::uint32_t w6 = F<std::uint32_t>(r, 0x18);
    std::uint32_t w7 = F<std::uint32_t>(r, 0x1c);
    F<std::uint32_t>(obj, 0xa50) = w0;
    F<std::uint32_t>(obj, 0xa54) = w1;
    F<std::uint32_t>(obj, 0xa58) = w6;
    F<std::uint32_t>(obj, 0xa5c) = w7;
    return r;
}

// Temporary built by 0x140793ae0 (0x58 bytes); std::vector storage at +0x40
// (begin) .. +0x50 (end_of_storage) is released on scope exit.
struct Tmp793ae0 {
    alignas(16) unsigned char bytes[0x60];
    ~Tmp793ae0() {
        char* p = F<char*>(bytes, 0x40);
        if (p != nullptr) sub_140af1ff0(p, static_cast<std::uint64_t>(F<char*>(bytes, 0x50) - p));
    }
};

inline void InvokeWith793ae0(void** functor, const float* a, const float* b, const float* c,
                             const float* d, const int* e, const int* f) {
    void* fn = *functor;
    Tmp793ae0 tmp;
    sub_140793ae0(tmp.bytes, *a, *b, *c, *d, *e, *f);
    if (F<void*>(fn, 0x30) == nullptr) sub_140b99cb0();
    F<void (*)(void*, void*)>(fn, 0x38)(static_cast<char*>(fn) + 0x20, tmp.bytes);
}

}  // namespace

bool Manager_140261160(void** dest, void* src, int op) {
    return LocalManager2(dest, src, op, GB_GP(char, 0x140c05ae8));
}
bool Manager_140261190(void** dest, void* src, int op) {
    return LocalManager4(dest, src, op, GB_GP(char, 0x140c05ac8));
}
void Nop_1402611d0() {}
bool Manager_1402611e0(void** dest, void* src, int op) {
    return LocalManager2(dest, src, op, GB_G(void*, 0x140d06b50));
}
bool Manager_140261210(void** dest, void* src, int op) {
    return LocalManager4(dest, src, op, GB_G(void*, 0x140d06d80));
}

// Invoker: std::map<int, ...> lookup on the captured object (+0x148 header,
// +0x150 root, key at +0x188); node key at +0x20; returns node+0x4c or null.
void* Invoke_140261250(void** functor) {
    char* obj = static_cast<char*>(*functor);
    char* x = F<char*>(obj, 0x150);
    if (x == nullptr) return nullptr;
    char* header = obj + 0x148;
    std::int32_t key = F<std::int32_t>(obj, 0x188);
    char* y = header;
    while (x != nullptr) {
        char* left = F<char*>(x, 0x10);
        char* right = F<char*>(x, 0x18);
        if (F<std::int32_t>(x, 0x20) < key) {
            x = right;
        } else {
            y = x;
            x = left;
        }
    }
    if (header == y) return nullptr;
    if (key >= F<std::int32_t>(y, 0x20)) return y + 0x4c;
    return nullptr;
}

bool Manager_1402612c0(void** dest, void* src, int op) {
    return LocalManager4(dest, src, op, GB_G(void*, 0x140d06d70));
}

void* Invoke_140261300(void** functor) {
    char* obj = static_cast<char*>(*functor);
    RefreshA50(obj);
    return obj + 0xa28;
}
void* Invoke_140261360(void** functor) {
    void* obj = *functor;
    return RefreshA50(obj);
}
void* Invoke_1402613b0(void** functor) {
    char* obj = F<char*>(*functor, 0x1940);
    RefreshA50(obj);
    return obj + 0xa28;
}
void* Invoke_140261410(void** functor) {
    void* obj = F<void*>(*functor, 0x1940);
    RefreshA50(obj);
    return functor[1];
}
std::uint64_t Invoke_140261470(void** functor) {
    void* fn = *functor;
    if (F<void*>(fn, 0x10) == nullptr) sub_140b99cb0();
    void* r = F<Invoker1>(fn, 0x18)(fn);
    return *static_cast<std::uint64_t*>(r);
}
void* Invoke_1402614a0(void** functor) {
    char* obj = F<char*>(*functor, 0x1940);
    RefreshA50(obj);
    return obj + 0xa28;
}
void* Invoke_140261500(void** functor) {
    char* obj = static_cast<char*>(*functor);
    RefreshA50(obj);
    return obj + 0xa28;
}
std::uint64_t Invoke_140261560(void** functor, const std::int32_t* a, const float* b) {
    char* fn = *static_cast<char**>(*functor);
    std::int32_t va = *a;
    float vb = *b;
    if (F<void*>(fn, 0x30) == nullptr) sub_140b99cb0();
    return F<std::uint64_t (*)(void*, std::int32_t*, float*)>(fn, 0x38)(fn + 0x20, &va, &vb);
}
void* Invoke_1402615a0(void** functor) {
    void** cap = static_cast<void**>(*functor);
    void* fn = cap[1];
    void** out = static_cast<void**>(cap[0]);
    if (F<void*>(fn, 0x10) == nullptr) sub_140b99cb0();
    *out = F<Invoker1>(fn, 0x18)(fn);
    return cap[2];
}
void* Invoke_1402615e0(void** functor) {
    char* obj = static_cast<char*>(*functor);
    RefreshA50(obj);
    return obj + 0xa28;
}

// Invoker: bumps counters for ids 0x7f / 0xea when arg+0x24 is set, then
// forwards to the captured std::function at capture+0x08.
std::uint64_t Invoke_140261640(void** functor, char* arg) {
    char* cap = static_cast<char*>(*functor);
    std::uint32_t* idp = F<std::uint32_t*>(cap, 0x28);
    std::uint32_t id = *idp;
    if (id == 0x7f) {
        if (arg[0x24] == 0) goto call;
        F<std::int32_t>(F<void*>(cap, 0), 0x84c) += 1;
        id = *idp;
    }
    if (id == 0xea && arg[0x24] != 0) F<std::int32_t>(F<void*>(cap, 0), 0x13b8) += 1;
call:
    if (F<void*>(cap, 0x18) == nullptr) sub_140b99cb0();
    return F<std::uint64_t (*)(void*, char*)>(cap, 0x20)(cap + 8, arg);
}

// Invoker returning a 16-byte {bool found; T* item} by hidden pointer:
// item = &vec[idx] (stride 0xf8) of the captured object's vector at +0x68.
void* Invoke_1402616c0(void* result, void** functor) {
    char* obj = static_cast<char*>(*functor);
    std::int32_t idx = F<std::int32_t>(obj, 0xe8);
    std::memset(result, 0, 16);
    F<std::uint8_t>(result, 0) = 1;
    if (idx >= 0) {
        char* begin = F<char*>(obj, 0x68);
        std::int64_t diff = F<char*>(obj, 0x70) - begin;
        std::uint64_t count = static_cast<std::uint64_t>(diff >> 3) * 0xef7bdef7bdef7bdfull;
        std::uint64_t u = static_cast<std::uint32_t>(idx);
        if (u < count) F<char*>(result, 8) = begin + u * 0xf8;
    }
    return result;
}

void Invoke_140261710(void** functor, const float* a, const float* b, const float* c,
                      const float* d, const int* e, const int* f) {
    InvokeWith793ae0(functor, a, b, c, d, e, f);
}
void Invoke_1402617d0(void** functor, const float* a, const float* b, const float* c,
                      const float* d, const int* e, const int* f) {
    InvokeWith793ae0(functor, a, b, c, d, e, f);
}

// Invoker: clamp the target float toward `limit` by `step`.
float Invoke_140261890(void** /*functor*/, float** target, const float* limit, const float* step) {
    float* t = *target;
    float b = *step;
    float a = *limit;
    if (t == nullptr) {
        void* exc = sub_140af2120(16);
        {
            // landing pad covers only the constructor call: free the
            // exception object if std::invalid_argument's ctor throws.
            struct FreeGuard {
                void* e;
                ~FreeGuard() { if (e != nullptr) sub_140af2410(e); }
            } guard{exc};
            sub_140ac6080(exc, GB_GP(const char, 0x140c015c0));  // "Original target float storage unavailable"
            guard.e = nullptr;
        }
        sub_140af2760(exc, GB_G(void*, 0x140d06aa0), GB_GP(void, 0x140ac61e0));
    }
    float v = *t;
    float r;
    if (v > a) {
        float d = v - b;
        r = (a > d) ? a : d;  // maxss a, d
    } else {
        float s = b + v;
        r = (a < s) ? a : s;  // minss a, s
    }
    *t = r;
    return r;
}

bool Manager_140261930(void** d, void** s, int op) { return HeapManager(d, s, op, GB_GP(char, 0x140c060f8), 0x18); }
bool Manager_1402619c0(void** d, void** s, int op) { return HeapManager(d, s, op, GB_GP(char, 0x140c06068), 0x18); }
bool Manager_140261a50(void** d, void** s, int op) { return HeapManager(d, s, op, GB_GP(char, 0x140c05f28), 0x18); }
bool Manager_140261ae0(void** d, void** s, int op) { return HeapManager(d, s, op, GB_GP(char, 0x140c05f08), 0x28); }
bool Manager_140261b80(void** d, void** s, int op) { return HeapManager(d, s, op, GB_GP(char, 0x140c05ef8), 0x20); }
bool Manager_140261c10(void** d, void** s, int op) { return HeapManager(d, s, op, GB_GP(char, 0x140c05ee8), 0x18); }
bool Manager_140261ca0(void** d, void** s, int op) { return HeapManager(d, s, op, GB_GP(char, 0x140c05ed8), 0x28); }
bool Manager_140261d40(void** d, void** s, int op) { return HeapManager(d, s, op, GB_GP(char, 0x140c05ec8), 0x20); }
bool Manager_140261dd0(void** d, void** s, int op) { return HeapManager(d, s, op, GB_GP(char, 0x140c05cf8), 0x20); }
bool Manager_140261e60(void** d, void** s, int op) { return HeapManager(d, s, op, GB_GP(char, 0x140c05cb8), 0x18); }
bool Manager_140261ef0(void** d, void** s, int op) { return HeapManager(d, s, op, GB_GP(char, 0x140c05c18), 0x18); }
bool Manager_140261f80(void** d, void** s, int op) { return HeapManager(d, s, op, GB_GP(char, 0x140c05bf8), 0x18); }
bool Manager_140262010(void** d, void** s, int op) { return HeapManager(d, s, op, GB_GP(char, 0x140c05be8), 0x18); }
bool Manager_1402620a0(void** d, void** s, int op) { return HeapManager(d, s, op, GB_G(void*, 0x140d06e00), 0x48); }
bool Manager_140262150(void** d, void** s, int op) { return HeapManager(d, s, op, GB_GP(char, 0x140c05b58), 0x20); }
bool Manager_1402621e0(void** d, void** s, int op) { return HeapManager(d, s, op, GB_G(void*, 0x140d06f90), 0x38); }
bool Manager_140262280(void** d, void** s, int op) { return HeapManager(d, s, op, GB_GP(char, 0x140c05ab8), 0x38); }
// typeinfo: NativeWorldView::AvatarLabel(...)::{lambda()#2}
bool Manager_140262320(void** d, void** s, int op) { return HeapManager(d, s, op, GB_GP(char, 0x140c05aa8), 0x20); }

}  // namespace gt::world

GB_HOOK(0x140261160, gt::world::Manager_140261160)
GB_HOOK(0x140261190, gt::world::Manager_140261190)
// 0x1402611d0 (bare ret, 1 byte before next function) is not patchable: converted, not hooked
GB_HOOK(0x1402611e0, gt::world::Manager_1402611e0)
GB_HOOK(0x140261210, gt::world::Manager_140261210)
GB_HOOK(0x140261250, gt::world::Invoke_140261250)
GB_HOOK(0x1402612c0, gt::world::Manager_1402612c0)
GB_HOOK(0x140261300, gt::world::Invoke_140261300)
GB_HOOK(0x140261360, gt::world::Invoke_140261360)
GB_HOOK(0x1402613b0, gt::world::Invoke_1402613b0)
GB_HOOK(0x140261410, gt::world::Invoke_140261410)
GB_HOOK(0x140261470, gt::world::Invoke_140261470)
GB_HOOK(0x1402614a0, gt::world::Invoke_1402614a0)
GB_HOOK(0x140261500, gt::world::Invoke_140261500)
GB_HOOK(0x140261560, gt::world::Invoke_140261560)
GB_HOOK(0x1402615a0, gt::world::Invoke_1402615a0)
GB_HOOK(0x1402615e0, gt::world::Invoke_1402615e0)
GB_HOOK(0x140261640, gt::world::Invoke_140261640)
GB_HOOK(0x1402616c0, gt::world::Invoke_1402616c0)
GB_HOOK(0x140261710, gt::world::Invoke_140261710)
GB_HOOK(0x1402617d0, gt::world::Invoke_1402617d0)
GB_HOOK(0x140261890, gt::world::Invoke_140261890)
GB_HOOK(0x140261930, gt::world::Manager_140261930)
GB_HOOK(0x1402619c0, gt::world::Manager_1402619c0)
GB_HOOK(0x140261a50, gt::world::Manager_140261a50)
GB_HOOK(0x140261ae0, gt::world::Manager_140261ae0)
GB_HOOK(0x140261b80, gt::world::Manager_140261b80)
GB_HOOK(0x140261c10, gt::world::Manager_140261c10)
GB_HOOK(0x140261ca0, gt::world::Manager_140261ca0)
GB_HOOK(0x140261d40, gt::world::Manager_140261d40)
GB_HOOK(0x140261dd0, gt::world::Manager_140261dd0)
GB_HOOK(0x140261e60, gt::world::Manager_140261e60)
GB_HOOK(0x140261ef0, gt::world::Manager_140261ef0)
GB_HOOK(0x140261f80, gt::world::Manager_140261f80)
GB_HOOK(0x140262010, gt::world::Manager_140262010)
GB_HOOK(0x1402620a0, gt::world::Manager_1402620a0)
GB_HOOK(0x140262150, gt::world::Manager_140262150)
GB_HOOK(0x1402621e0, gt::world::Manager_1402621e0)
GB_HOOK(0x140262280, gt::world::Manager_140262280)
GB_HOOK(0x140262320, gt::world::Manager_140262320)
