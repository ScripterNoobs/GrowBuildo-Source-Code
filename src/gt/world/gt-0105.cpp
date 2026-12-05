// Batch gt-0105 (work/batches.json index 104): gt-app functions at
// 0x14018f830..0x14018ff37 (world / tiles / rendering, weak attribution).
// Translated from rebuild-asm/text/chunks/14018d670.asm (lines 1953-2400);
// Hex-Rays used only as a hint (it dropped the 6th argument of 0x1405ee820 in
// 0x14018fd30 and the exception paths of 0x14018f860).
//
//   0x14018f830/840/850  sized operator delete (0x28, 0x28, 0x20) of an object
//   0x14018f860          look up an entry by C-string name, allocate a 0x310
//                        byte record (9 inline strings, control block at +8),
//                        fill it and hand it to 0x1405d2820(*refptr 0x140d04a50)
//   0x14018fcf0..fd20    lambda invokers: 0x14009ef10((*cap)->+0x18, arg)
//   0x14018fd30          lambda invoker: 0x1405ee820((*cap)->+0x108, ...)
//   0x14018fd90          lambda invoker: 0x140186fb0(*cap)
//   0x14018fda0/fe60     lambda invokers: set variant "lastworld" (string) in
//                        the variant map at (*cap)->+0x80, then 0x140089660
//   0x14018ff20/ff30     lambda invokers: 0x14018c3c0(*cap)
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime / libstdc++ out-of-line helpers
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
void sub_140ad2440(void* dst, const void* src);                   // string::_M_assign
void sub_140acf650(void* str);                                    // string::~string
void sub_140001a90(void* cb);                                     // _Sp_counted_base::_M_release

// original code
std::uint64_t sub_14009ef10(void* a, void* b);
std::uint64_t sub_1405ee820(void* a, std::uint8_t b, std::uint32_t c, std::uint32_t d, float e, int f);
std::uint64_t sub_140186fb0(void* a);
std::uint64_t sub_14018c3c0(void* a);
void* sub_140008d50();
void* sub_1405e9310(void* a, void* key);
void* sub_1401871a0(float* out, void* a);
std::int32_t sub_1405bf190();
std::uint64_t sub_1405d2820(void* a, void* rec);
void* sub_1405cfad0(void* map, void* key);
void sub_140088ca0(void* sig, void* var);
std::uint64_t sub_140089660(void* a);
}

namespace gt::world {

namespace {
template <class T>
inline T& F(void* base, std::uintptr_t off) {
    return GB_FIELD(T, base, off);
}

// libstdc++ std::__cxx11::string layout.
struct RawString {
    char* ptr;
    std::uint64_t len;
    union {
        char buf[16];
        std::uint64_t cap;
    };
};
static_assert(sizeof(RawString) == 0x20);

struct StrGuard {
    RawString* s;
    ~StrGuard() {
        if (s != nullptr) sub_140acf650(s);
    }
};

inline void InitEmptyString(std::uint8_t* base, std::uintptr_t off) {
    F<void*>(base, off) = base + off + 0x10;
    F<std::uint8_t>(base, off + 0x10) = 0;
    F<std::uint64_t>(base, off + 8) = 0;
}
}  // namespace

// operator delete thunks (sized)
void Delete28_14018f830(void* p) { sub_140af1ff0(p, 0x28); }
void Delete28_14018f840(void* p) { sub_140af1ff0(p, 0x28); }
void Delete20_14018f850(void* p) { sub_140af1ff0(p, 0x20); }

int sub_14018f860(void** self, const char* name, std::int32_t value_10) {
    void* table = F<void*>(*self, 0x88);
    if (table == nullptr) return 0;

    RawString key;
    key.ptr = key.buf;
    std::uint64_t len = std::strlen(name);
    std::uint64_t n = len;
    void* found;
    if (len > 0xf) {
        char* p = sub_140ad2550(&key, &len, 0);
        key.ptr = p;
        key.cap = len;
        std::memcpy(p, name, n);
        key.ptr[len] = 0;
        key.len = len;
        found = sub_1405e9310(table, &key);
        if (key.ptr != key.buf) sub_140af1ff0(key.ptr, key.cap + 1);
    } else if (len == 1) {
        std::uint8_t c = static_cast<std::uint8_t>(name[0]);
        key.buf[1] = 0;
        key.len = 1;
        key.buf[0] = static_cast<char>(c);
        found = sub_1405e9310(table, &key);
    } else if (len == 0) {
        key.buf[0] = 0;
        key.len = 0;
        found = sub_1405e9310(table, &key);
    } else {
        std::memcpy(key.buf, name, n);
        key.ptr[len] = 0;
        key.len = len;
        found = sub_1405e9310(table, &key);
        if (key.ptr != key.buf) sub_140af1ff0(key.ptr, key.cap + 1);
    }
    if (found == nullptr) return 0;

    float pos[2];
    sub_1401871a0(pos, found);
    std::int32_t kind = sub_1405bf190();

    std::uint8_t* rec = static_cast<std::uint8_t*>(sub_140af2030(0x310));
    F<std::uint64_t>(rec, 0) = 0;
    F<std::uint64_t>(rec, 8) = 0;
    std::uint8_t* cb;
    try {
        cb = static_cast<std::uint8_t*>(sub_140af2030(0x18));
    } catch (...) {
        void* old = F<void*>(rec, 8);
        if (old != nullptr) sub_140001a90(old);
        sub_140af1ff0(rec, 0x310);
        throw;
    }
    F<std::uint64_t>(cb, 0x10) = 0;
    F<std::uint64_t>(cb, 8) = 0x100000001ull;
    F<void*>(rec, 8) = cb;
    F<std::int32_t>(rec, 0x10) = value_10;
    F<char*>(cb, 0) = GB_G(char*, 0x140d08500) + 0x10;

    F<std::int32_t>(rec, 0x14) = kind;
    F<std::int32_t>(rec, 0x18) = 1;
    // eight {string, u64, u32} groups with stride 0x48 starting at +0x50
    for (std::uintptr_t off = 0x50; off <= 0x248; off += 0x48) {
        InitEmptyString(rec, off);
        F<std::uint64_t>(rec, off + 0x20) = 0;
        F<std::uint32_t>(rec, off + 0x28) = 0;
    }
    InitEmptyString(rec, 0x290);
    F<std::uint64_t>(rec, 0x2b0) = 0;
    InitEmptyString(rec, 0x2c8);
    InitEmptyString(rec, 0x2e8);
    F<std::uint64_t>(rec, 0x2c) = 0;
    F<std::uint64_t>(rec, 0x308) = 0;
    F<std::uint32_t>(rec, 0x24) = 0;
    F<std::uint64_t>(rec, 0x2b8) = 0;
    F<std::uint64_t>(rec, 0x2c0) = 0;
    F<float>(rec, 0x1c) = pos[0];
    F<float>(rec, 0x20) = pos[1];

    std::int32_t v;
    if (kind == 1)
        v = F<std::int32_t>(sub_140008d50(), 0x1d4);
    else
        v = F<std::int32_t>(sub_140008d50(), 0x1cc);
    F<std::int32_t>(rec, 0x2c) = v;
    sub_1405d2820(GB_G(void*, 0x140d04a50), rec);
    return 1;
}

std::uint64_t Invoke_14018fcf0(void** cap, void*, void* arg) {
    return sub_14009ef10(F<void*>(*cap, 0x18), arg);
}
std::uint64_t Invoke_14018fd00(void** cap, void*, void* arg) {
    return sub_14009ef10(F<void*>(*cap, 0x18), arg);
}
std::uint64_t Invoke_14018fd10(void** cap, void*, void* arg) {
    return sub_14009ef10(F<void*>(*cap, 0x18), arg);
}
std::uint64_t Invoke_14018fd20(void** cap, void*, void* arg) {
    return sub_14009ef10(F<void*>(*cap, 0x18), arg);
}

std::uint64_t Invoke_14018fd30(void** cap, const std::uint8_t* a, const std::uint32_t* b,
                               const std::uint32_t* c) {
    std::uint32_t cv = *c;
    std::uint32_t bv = *b;
    std::uint8_t av = *a;
    void* app = sub_140008d50();
    int flag = static_cast<std::uint8_t>(F<std::uint8_t>(app, 0x1e4) ^ 1);
    return sub_1405ee820(F<void*>(*cap, 0x108), av, bv, cv, 1.0f, flag);
}

std::uint64_t Invoke_14018fd90(void** cap) { return sub_140186fb0(*cap); }

namespace {
inline std::uint64_t SetLastWorld(void** cap, const void* world) {
    RawString key;
    key.ptr = key.buf;
    std::memcpy(key.buf, "lastworld", 10);
    key.len = 9;
    {
        StrGuard g{&key};
        void* map = F<void*>(*cap, 0x80);
        std::uint8_t* var = static_cast<std::uint8_t*>(sub_1405cfad0(map, &key));
        F<std::int32_t>(var, 0) = 2;
        sub_140ad2440(var + 0x20, world);
        void* sig = F<void*>(var, 0x40);
        if (sig != nullptr) sub_140088ca0(F<void*>(sig, 8), var);
        g.s = nullptr;
    }
    if (key.ptr != key.buf) sub_140af1ff0(key.ptr, key.cap + 1);
    return sub_140089660(F<void*>(*cap, 0x70));
}
}  // namespace

std::uint64_t Invoke_14018fda0(void** cap, const void* world) { return SetLastWorld(cap, world); }
std::uint64_t Invoke_14018fe60(void** cap, const void* world) { return SetLastWorld(cap, world); }

std::uint64_t Invoke_14018ff20(void** cap) { return sub_14018c3c0(*cap); }
std::uint64_t Invoke_14018ff30(void** cap) { return sub_14018c3c0(*cap); }

}  // namespace gt::world

GB_HOOK(0x14018f830, gt::world::Delete28_14018f830)
GB_HOOK(0x14018f840, gt::world::Delete28_14018f840)
GB_HOOK(0x14018f850, gt::world::Delete20_14018f850)
GB_HOOK(0x14018f860, gt::world::sub_14018f860)
GB_HOOK(0x14018fcf0, gt::world::Invoke_14018fcf0)
GB_HOOK(0x14018fd00, gt::world::Invoke_14018fd00)
GB_HOOK(0x14018fd10, gt::world::Invoke_14018fd10)
GB_HOOK(0x14018fd20, gt::world::Invoke_14018fd20)
GB_HOOK(0x14018fd30, gt::world::Invoke_14018fd30)
GB_HOOK(0x14018fd90, gt::world::Invoke_14018fd90)
GB_HOOK(0x14018fda0, gt::world::Invoke_14018fda0)
GB_HOOK(0x14018fe60, gt::world::Invoke_14018fe60)
GB_HOOK(0x14018ff20, gt::world::Invoke_14018ff20)
GB_HOOK(0x14018ff30, gt::world::Invoke_14018ff30)
