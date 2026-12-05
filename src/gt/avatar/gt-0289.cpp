// Batch gt-0289 (index 288): std::function managers/invokers and small
// accessor lambdas following the large UI setup routine 0x1404231c0.
//
// Manager functions are libstdc++ std::function _M_manager instances:
//   bool manager(_Any_data& dest, const _Any_data& source, _Manager_operation op)
//   op 0 = __get_type_info (stores &typeid), 1 = __get_functor_ptr (stores
//   &source, functor stored locally), 2 = __clone_functor (8- or 16-byte copy),
//   3 = __destroy_functor (no-op, trivially destructible).
// Some lambdas are empty: their manager only handles ops 0 and 1.
// The typeinfo address is either a lea of an original typeinfo object or a
// load through an original pointer slot (.refptr-style); both are kept as in
// the original.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" void* sub_140af2030(std::uint64_t size);              // operator new
extern "C" void sub_140af1ff0(void* p, std::uint64_t size);      // sized operator delete
extern "C" void sub_1400111d0(void* self);                       // constructor of 0x115f0-byte object

namespace gt::avatar {

namespace {

// Manager with clone of an 8-byte locally stored functor.
inline bool ManagerClone8(void* dest, const void* source, int op, void* typeinfo) {
    if (op == 0) {
        *static_cast<void**>(dest) = typeinfo;
        return false;
    }
    if (op == 1) {
        *static_cast<const void**>(dest) = source;
        return false;
    }
    if (op == 2) {
        *static_cast<std::uint64_t*>(dest) = *static_cast<const std::uint64_t*>(source);
    }
    return false;
}

// Manager with clone of a 16-byte locally stored functor (movdqu/movups).
inline bool ManagerClone16(void* dest, const void* source, int op, void* typeinfo) {
    if (op == 0) {
        *static_cast<void**>(dest) = typeinfo;
        return false;
    }
    if (op == 1) {
        *static_cast<const void**>(dest) = source;
        return false;
    }
    if (op == 2) {
        std::memcpy(dest, source, 16);
    }
    return false;
}

// Manager of an empty functor: only ops 0 and 1 do anything.
inline bool ManagerEmpty(void* dest, const void* source, int op, void* typeinfo) {
    if (op == 0) {
        *static_cast<void**>(dest) = typeinfo;
        return false;
    }
    if (op == 1) {
        *static_cast<const void**>(dest) = source;
    }
    return false;
}

// Original "refptr" slots holding addresses of globals.
inline int* RefInt_d099a0() { return GB_G(int*, 0x140d099a0); }
inline int* RefInt_d099b0() { return GB_G(int*, 0x140d099b0); }

// Frees the freshly allocated object if its constructor throws
// (cleanup landing pad of 0x1404280f0).
struct AllocGuard {
    void* p;
    ~AllocGuard() {
        if (p != nullptr) sub_140af1ff0(p, 0x115f0);
    }
};

}  // namespace

// 0x1404280f0: lazily creates the 0x115f0-byte singleton whose pointer lives
// in the global referenced by slot 0x140d04b70 and stores it to **a1.
std::int32_t sub_1404280f0(void*** a1) {
    void** slot = GB_G(void**, 0x140d04b70);
    void* inst = *slot;
    void** out = *a1;
    if (inst != nullptr) {
        *out = inst;
        return 0x10000000;
    }
    void* obj = sub_140af2030(0x115f0);
    {
        AllocGuard guard{obj};
        sub_1400111d0(obj);
        guard.p = nullptr;
    }
    *GB_G(void**, 0x140d04b70) = obj;
    *out = obj;
    return 0x10000000;
}

bool sub_140428180(void* d, const void* s, int op) { return ManagerClone16(d, s, op, GB_G(void*, 0x140d06c80)); }
bool sub_1404281c0(void* d, const void* s, int op) { return ManagerClone8(d, s, op, GB_G(void*, 0x140d06cb0)); }
bool sub_140428200(void* d, const void* s, int op) { return ManagerEmpty(d, s, op, GB_GP(void, 0x140c524e0)); }
bool sub_140428230(void* d, const void* s, int op) { return ManagerClone8(d, s, op, GB_GP(void, 0x140c524d0)); }

// 0x140428270: returns the int behind slot 0x140d099a0.
std::int32_t sub_140428270() { return *RefInt_d099a0(); }

bool sub_140428280(void* d, const void* s, int op) { return ManagerEmpty(d, s, op, GB_GP(void, 0x140c524c0)); }

// 0x1404282b0: address of +0xad8 of the captured object.
void* sub_1404282b0(void* const* functor) {
    return static_cast<char*>(*functor) + 0xad8;
}

bool sub_1404282c0(void* d, const void* s, int op) { return ManagerClone8(d, s, op, GB_GP(void, 0x140c524b0)); }
bool sub_140428300(void* d, const void* s, int op) { return ManagerClone8(d, s, op, GB_G(void*, 0x140d06c30)); }
bool sub_140428340(void* d, const void* s, int op) { return ManagerEmpty(d, s, op, GB_GP(void, 0x140c524a0)); }
bool sub_140428370(void* d, const void* s, int op) { return ManagerEmpty(d, s, op, GB_GP(void, 0x140c52490)); }

// 0x1404283a0: (float)(int)((float)g * *v) * k   (cvttss2si truncation)
float sub_1404283a0(const void* functor, const float* v) {
    (void)functor;
    float f = static_cast<float>(*RefInt_d099a0()) * *v;
    std::int32_t i = static_cast<std::int32_t>(f);
    return static_cast<float>(i) * GB_G(float, 0x140c524f0);
}

bool sub_1404283d0(void* d, const void* s, int op) { return ManagerEmpty(d, s, op, GB_GP(void, 0x140c52480)); }

// 0x140428400: (float)(int)((float)g * *v) / k
float sub_140428400(const void* functor, const float* v) {
    (void)functor;
    float f = static_cast<float>(*RefInt_d099b0()) * *v;
    std::int32_t i = static_cast<std::int32_t>(f);
    return static_cast<float>(i) / GB_G(float, 0x140c524f4);
}

bool sub_140428430(void* d, const void* s, int op) { return ManagerEmpty(d, s, op, GB_GP(void, 0x140c52470)); }
bool sub_140428460(void* d, const void* s, int op) { return ManagerEmpty(d, s, op, GB_GP(void, 0x140c52460)); }
bool sub_140428490(void* d, const void* s, int op) { return ManagerEmpty(d, s, op, GB_G(void*, 0x140d06c50)); }

// 0x1404284c0: lambda capturing {out, src}; fills a rect-like record.
// layout (out): +0,+4 floats, +8,+0xc float, +0x10 qword, +0x20,+0x24 floats
void* sub_1404284c0(void* const* functor) {
    char* src = static_cast<char*>(functor[1]);
    char* out = static_cast<char*>(functor[0]);
    GB_FIELD(float, out, 0x0) = GB_FIELD(float, src, 0x1aa0);
    GB_FIELD(float, out, 0x4) = GB_FIELD(float, src, 0x1aa4);
    float v = GB_FIELD(float, src, 0x1a80);
    GB_FIELD(std::uint64_t, out, 0x10) = 0;
    GB_FIELD(float, out, 0xc) = v;
    GB_FIELD(float, out, 0x8) = v;
    float a = static_cast<float>(*RefInt_d099a0());
    float b = static_cast<float>(*RefInt_d099b0());
    float pair[2] = {a, b};
    std::memcpy(out + 0x20, pair, 8);
    return out;
}

bool sub_140428520(void* d, const void* s, int op) { return ManagerClone16(d, s, op, GB_GP(void, 0x140c52450)); }

// 0x140428560: returns the captured pointer.
void* sub_140428560(void* const* functor) { return *functor; }

bool sub_140428570(void* d, const void* s, int op) { return ManagerClone8(d, s, op, GB_G(void*, 0x140d06ce0)); }

// 0x1404285b0: std::map<int, T*> lookup (header +0x1b18, root +0x1b20,
// node key +0x20, value +0x28) on the captured object; returns
// value->+0x12b8 when found, otherwise nullptr.
void* sub_1404285b0(void* const* functor, const std::int32_t* key_ptr) {
    char* obj = static_cast<char*>(*functor);
    char* node = GB_FIELD(char*, obj, 0x1b20);
    if (node == nullptr) return nullptr;
    char* header = obj + 0x1b18;
    std::int32_t key = *key_ptr;
    char* best = header;
    do {
        char* left = GB_FIELD(char*, node, 0x10);
        char* right = GB_FIELD(char*, node, 0x18);
        if (key > GB_FIELD(std::int32_t, node, 0x20)) {
            node = right;
        } else {
            best = node;
            node = left;
        }
    } while (node != nullptr);
    if (header == best) return nullptr;
    if (key < GB_FIELD(std::int32_t, best, 0x20)) return nullptr;
    return GB_FIELD(void*, GB_FIELD(char*, best, 0x28), 0x12b8);
}

bool sub_140428620(void* d, const void* s, int op) { return ManagerClone8(d, s, op, GB_G(void*, 0x140d06c70)); }
bool sub_140428660(void* d, const void* s, int op) { return ManagerClone8(d, s, op, GB_G(void*, 0x140d06c60)); }
bool sub_1404286a0(void* d, const void* s, int op) { return ManagerClone16(d, s, op, GB_GP(void, 0x140c52440)); }

// 0x1404286e0: float at +0x10c8 of the captured object.
float sub_1404286e0(void* const* functor) { return GB_FIELD(float, *functor, 0x10c8); }

bool sub_1404286f0(void* d, const void* s, int op) { return ManagerClone8(d, s, op, GB_GP(void, 0x140c52430)); }
bool sub_140428730(void* d, const void* s, int op) { return ManagerClone8(d, s, op, GB_GP(void, 0x140c52420)); }
bool sub_140428770(void* d, const void* s, int op) { return ManagerClone8(d, s, op, GB_G(void*, 0x140d07ca0)); }

// 0x1404287b0: float at +0x13fc of the captured object.
float sub_1404287b0(void* const* functor) { return GB_FIELD(float, *functor, 0x13fc); }

bool sub_1404287c0(void* d, const void* s, int op) { return ManagerClone8(d, s, op, GB_GP(void, 0x140c52410)); }

// 0x140428800: pointer at +0x958 of the captured object.
void* sub_140428800(void* const* functor) { return GB_FIELD(void*, *functor, 0x958); }

bool sub_140428810(void* d, const void* s, int op) { return ManagerClone8(d, s, op, GB_GP(void, 0x140c52400)); }
bool sub_140428850(void* d, const void* s, int op) { return ManagerEmpty(d, s, op, GB_GP(void, 0x140c523f0)); }
bool sub_140428880(void* d, const void* s, int op) { return ManagerClone8(d, s, op, GB_GP(void, 0x140c523d0)); }

// 0x1404288c0: pointer at +0x958 of the captured object (separate instance).
void* sub_1404288c0(void* const* functor) { return GB_FIELD(void*, *functor, 0x958); }

bool sub_1404288d0(void* d, const void* s, int op) { return ManagerClone8(d, s, op, GB_GP(void, 0x140c523c0)); }
bool sub_140428910(void* d, const void* s, int op) { return ManagerClone8(d, s, op, GB_GP(void, 0x140c523b0)); }

}  // namespace gt::avatar

GB_HOOK(0x1404280f0, gt::avatar::sub_1404280f0)
GB_HOOK(0x140428180, gt::avatar::sub_140428180)
GB_HOOK(0x1404281c0, gt::avatar::sub_1404281c0)
GB_HOOK(0x140428200, gt::avatar::sub_140428200)
GB_HOOK(0x140428230, gt::avatar::sub_140428230)
GB_HOOK(0x140428270, gt::avatar::sub_140428270)
GB_HOOK(0x140428280, gt::avatar::sub_140428280)
GB_HOOK(0x1404282b0, gt::avatar::sub_1404282b0)
GB_HOOK(0x1404282c0, gt::avatar::sub_1404282c0)
GB_HOOK(0x140428300, gt::avatar::sub_140428300)
GB_HOOK(0x140428340, gt::avatar::sub_140428340)
GB_HOOK(0x140428370, gt::avatar::sub_140428370)
GB_HOOK(0x1404283a0, gt::avatar::sub_1404283a0)
GB_HOOK(0x1404283d0, gt::avatar::sub_1404283d0)
GB_HOOK(0x140428400, gt::avatar::sub_140428400)
GB_HOOK(0x140428430, gt::avatar::sub_140428430)
GB_HOOK(0x140428460, gt::avatar::sub_140428460)
GB_HOOK(0x140428490, gt::avatar::sub_140428490)
GB_HOOK(0x1404284c0, gt::avatar::sub_1404284c0)
GB_HOOK(0x140428520, gt::avatar::sub_140428520)
GB_HOOK(0x140428560, gt::avatar::sub_140428560)
GB_HOOK(0x140428570, gt::avatar::sub_140428570)
GB_HOOK(0x1404285b0, gt::avatar::sub_1404285b0)
GB_HOOK(0x140428620, gt::avatar::sub_140428620)
GB_HOOK(0x140428660, gt::avatar::sub_140428660)
GB_HOOK(0x1404286a0, gt::avatar::sub_1404286a0)
GB_HOOK(0x1404286e0, gt::avatar::sub_1404286e0)
GB_HOOK(0x1404286f0, gt::avatar::sub_1404286f0)
GB_HOOK(0x140428730, gt::avatar::sub_140428730)
GB_HOOK(0x140428770, gt::avatar::sub_140428770)
GB_HOOK(0x1404287b0, gt::avatar::sub_1404287b0)
GB_HOOK(0x1404287c0, gt::avatar::sub_1404287c0)
GB_HOOK(0x140428800, gt::avatar::sub_140428800)
GB_HOOK(0x140428810, gt::avatar::sub_140428810)
GB_HOOK(0x140428850, gt::avatar::sub_140428850)
GB_HOOK(0x140428880, gt::avatar::sub_140428880)
GB_HOOK(0x1404288c0, gt::avatar::sub_1404288c0)
GB_HOOK(0x1404288d0, gt::avatar::sub_1404288d0)
GB_HOOK(0x140428910, gt::avatar::sub_140428910)
