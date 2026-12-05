// Batch gt-0073 (work/batches.json index 72): gt-app functions at
// 0x14013ac10..0x14013fd00 (ENet / packet handling, login, platform).
// Most converted functions are out-of-line destructors of aggregates of
// libstdc++ std::function<> objects (0x20 bytes each in the GCC ABI:
//   +0x00 _Any_data (16 bytes), +0x10 _M_manager, +0x18 _M_invoker;
// manager op 3 = __destroy_functor), members destroyed in reverse order.
// 0x14013cd50 is the incoming game-packet entry (tank packet size check,
// dispatch to 0x14013fd00 / 0x14013ac10).
// Translated from out/cache/text.dis with ida-full as a hint.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_platform.hpp>

extern "C" {
// runtime / CRT
void sub_140af1ff0(void* p, std::uint64_t size);  // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);           // operator new(size_t)
void sub_140acf650(void* str);                     // std::string::_M_dispose
void sub_140075c40(void* str, const char* s, void* alloc);  // std::string(const char*, const allocator&)
[[noreturn]] void sub_140b99cb0();                 // std::__throw_bad_function_call
void* gb_memcpy(void* d, const void* s, std::uint64_t n) __asm__("memcpy");
char* gb_getenv(const char* name) __asm__("getenv");
void* gb_fopen(const char* path, const char* mode) __asm__("fopen");
int gb_fclose(void* f) __asm__("fclose");
int sub_1409d2b30(void* f, const char* fmt, ...);  // fprintf

// original code
std::uint64_t sub_140305160(const char* fmt, ...);  // log printf
void sub_14008b790(void* node);                     // _Rb_tree::_M_erase(subtree)
void sub_14013ac10(void* self, gt::platform::ByteVector* data);
void sub_14013fd00(void* self, const void* data, std::uint32_t size);
std::int32_t sub_14073e870(void* p);
void sub_14073e880(void* p, std::uint32_t v);
void sub_140133260(void* out, void* owner);  // build the 22-std::function callback table
void sub_14012aaa0(void* cbs22);             // destroy the 22-std::function callback table
void sub_1405bdcf0(void* p, void* cbs22);
}

namespace gt::enet {

namespace {

#define F(T, base, off) GB_FIELD(T, base, off)

using Manager = bool (*)(void* dst, void* src, int op);

// Raw libstdc++ std::function<...> (0x20 bytes).
struct RawFunction {
    std::uint64_t d0;
    std::uint64_t d1;
    Manager mgr;
    void* inv;
};
static_assert(sizeof(RawFunction) == 0x20);

// std::__cxx11::string layout.
struct RawString {
    char* ptr;
    std::uint64_t len;
    union {
        std::uint64_t cap;
        char buf[16];
    };
};
static_assert(sizeof(RawString) == 0x20);

inline RawFunction* Fn(void* base, std::uint64_t off) {
    return reinterpret_cast<RawFunction*>(static_cast<char*>(base) + off);
}

// ~std::function
inline void DestroyFn(RawFunction* f) {
    if (f->mgr != nullptr) f->mgr(f, f, 3);
}

// Destroy `count` consecutive std::function members starting at `first`,
// last member first.
inline void DestroyFns(void* base, std::uint64_t first, int count) {
    for (int i = count - 1; i >= 0; --i) DestroyFn(Fn(base, first + static_cast<std::uint64_t>(i) * 0x20));
}

struct FnGuard {
    RawFunction* f;
    ~FnGuard() { DestroyFn(f); }
};

struct StrGuard {
    RawString* s;
    bool armed;
    ~StrGuard() {
        if (armed) sub_140acf650(s);
    }
};

struct DeleteGuard {
    void* p;
    std::uint64_t n;
    ~DeleteGuard() { sub_140af1ff0(p, n); }
};

struct Cbs22Guard {
    void* p;
    bool armed;
    ~Cbs22Guard() {
        if (armed) sub_14012aaa0(p);
    }
};

using Invoke1 = void (*)(RawFunction* self, RawString* msg);
using Invoke3 = void (*)(RawFunction* self, RawString* fmt, std::int32_t* a, std::int32_t* b);

}  // namespace

// ---------------------------------------------------------------------------
// 0x14013cd50: handle one incoming game packet (data, size).
//   size 0           -> 0x14013ac10(self, empty vector)
//   tag (u32) != 4 or size <= 3 -> copy into a std::vector<uint8_t>, 0x14013ac10
//   tag 4 (tank packet): checks the size against 60 (+ extra data length when
//   flag 8 is set at +0x10), then 0x14013fd00(self, data + 4, size - 4);
//   otherwise logs through two local std::function loggers and
//   "Got bad tank packet".
void HandleGamePacket(void* self, const std::uint8_t* data, std::uint32_t size) {
    if (size <= 3 && size == 0) {
        gt::platform::ByteVector v{nullptr, nullptr, nullptr};
        sub_14013ac10(self, &v);
        return;
    }
    if (size <= 3 || *reinterpret_cast<const std::uint32_t*>(data) != 4) {
        std::uint64_t n = size;
        std::uint8_t* buf = static_cast<std::uint8_t*>(sub_140af2030(n));
        gb_memcpy(buf, data, n);
        DeleteGuard dg{buf, n};
        gt::platform::ByteVector v{buf, buf + n, buf + n};
        sub_14013ac10(self, &v);
        return;  // dg: operator delete(buf, size)
    }

    RawFunction f1{0, 0, reinterpret_cast<Manager>(GB_G(void*, 0x140bdc308)),
                   reinterpret_cast<void*>(GB_FNP(void(), 0x140169c90))};
    FnGuard g1{&f1};
    RawFunction f2{0, 0, reinterpret_cast<Manager>(GB_G(void*, 0x140bdc310)),
                   reinterpret_cast<void*>(GB_FNP(void(), 0x140169ca0))};
    FnGuard g2{&f2};

    if (size > 0x3b) {
        void* extra = const_cast<std::uint8_t*>(data) + 0x38;
        bool ok;
        if ((data[0x10] & 8) == 0) {
            sub_14073e880(extra, 0);
            ok = true;
        } else {
            std::uint32_t need = static_cast<std::uint32_t>(sub_14073e870(extra) + 0x3c);
            ok = size >= need;
        }
        if (ok) {
            sub_14013fd00(self, data + 4, size - 4);
            return;  // g2, g1
        }

        RawString s;
        char alloc0;
        sub_140075c40(&s, GB_GP(const char, 0x140bdbd20), &alloc0);  // "Packet too small for extended packet to be valid"
        {
            StrGuard sg{&s, true};
            if (f1.mgr == nullptr) sub_140b99cb0();
            reinterpret_cast<Invoke1>(f1.inv)(&f1, &s);
            sg.armed = false;
            sub_140acf650(&s);
        }
        char alloc1;
        sub_140075c40(&s, GB_GP(const char, 0x140bdbd58), &alloc1);  // "Sizeof float is %d.  TankUpdatePacket size: %d"
        {
            StrGuard sg{&s, true};
            std::int32_t a = 4;
            std::int32_t b = 0x38;
            if (f2.mgr == nullptr) sub_140b99cb0();
            reinterpret_cast<Invoke3>(f2.inv)(&f2, &s, &a, &b);
            sg.armed = false;
            sub_140acf650(&s);
        }
    }
    sub_140305160(GB_GP(const char, 0x140bdbd87));  // "Got bad tank packet"
}

// ---------------------------------------------------------------------------
// std::function aggregate destructors.
void DestroyFns6(void* self) { DestroyFns(self, 0x00, 6); }      // 0x14013d0c0
void DestroyFns16At8(void* self) { DestroyFns(self, 0x08, 16); } // 0x14013d170
void DestroyFns4(void* self) { DestroyFns(self, 0x00, 4); }      // 0x14013d350, 0x14013f8c0
void DestroyFns12(void* self) { DestroyFns(self, 0x00, 12); }    // 0x14013d400
void DestroyFns2(void* self) { DestroyFns(self, 0x00, 2); }      // 0x14013f450, 0x14013f880
void DestroyFns5(void* self) { DestroyFns(self, 0x00, 5); }      // 0x14013f490, 0x14013f650, 0x14013f730
void DestroyFns3(void* self) { DestroyFns(self, 0x00, 3); }      // 0x14013f520, 0x14013f7c0, 0x14013f820
void DestroyFns7(void* self) { DestroyFns(self, 0x00, 7); }      // 0x14013f580, 0x14013f930

// Separate entry points for identical bodies (one hook per VA).
void DestroyFns4_f8c0(void* self) { DestroyFns(self, 0x00, 4); }
void DestroyFns2_f880(void* self) { DestroyFns(self, 0x00, 2); }
void DestroyFns5_f650(void* self) { DestroyFns(self, 0x00, 5); }
void DestroyFns5_f730(void* self) { DestroyFns(self, 0x00, 5); }
void DestroyFns3_f7c0(void* self) { DestroyFns(self, 0x00, 3); }
void DestroyFns3_f820(void* self) { DestroyFns(self, 0x00, 3); }
void DestroyFns7_f930(void* self) { DestroyFns(self, 0x00, 7); }

// ---------------------------------------------------------------------------
// 0x14013d3c0: atexit destructor of the global std::map/set whose root node
// pointer is at 0x140dedc70 (_Rb_tree::_M_erase inlined one level).
void DestroyGlobalTree_dedc60() {
    char* node = GB_G(char*, 0x140dedc70);
    while (node != nullptr) {
        sub_14008b790(F(void*, node, 0x18));
        char* left = F(char*, node, 0x10);
        sub_140af1ff0(node, 0x28);
        node = left;
    }
}

// ---------------------------------------------------------------------------
// 0x14013d560: debug trace of a std::string: LogMsg("%s", s) and, when
// GT_W6A_TRACE names an absolute path, append "s\n" to that file.
void W6ATrace(const RawString* s) {
    sub_140305160(GB_GP(const char, 0x140bdc320), s->ptr);  // "%s"
    char* path = gb_getenv(GB_GP(const char, 0x140bdc323));  // "GT_W6A_TRACE"
    if (path == nullptr || *path != '/') return;
    void* f = gb_fopen(path, GB_GP(const char, 0x140bdc330));  // "a"
    if (f == nullptr) return;
    sub_1409d2b30(f, GB_GP(const char, 0x140bdc332), s->ptr);  // "%s\n"
    gb_fclose(f);
}

// ---------------------------------------------------------------------------
// 0x14013f6e0: destructor of { ?, std::string +0x08, std::function +0x28 }.
void DestroyStringAndFn(char* self) {
    DestroyFn(Fn(self, 0x28));
    RawString* s = reinterpret_cast<RawString*>(self + 0x08);
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->cap + 1);
}

// ---------------------------------------------------------------------------
// 0x14013fa00: build the 22-callback table for `self` and install it into
// self+0xf40 (same body as 0x140134770).
void InstallCallbacks22(char* self) {
    alignas(16) char cbs[0x2c0];
    sub_140133260(cbs, self);
    Cbs22Guard g{cbs, true};
    sub_1405bdcf0(self + 0xf40, cbs);
    g.armed = false;
    DestroyFns(cbs, 0x00, 22);
}

}  // namespace gt::enet

GB_HOOK(0x14013cd50, gt::enet::HandleGamePacket)
GB_HOOK(0x14013d0c0, gt::enet::DestroyFns6)
GB_HOOK(0x14013d170, gt::enet::DestroyFns16At8)
GB_HOOK(0x14013d350, gt::enet::DestroyFns4)
GB_HOOK(0x14013d3c0, gt::enet::DestroyGlobalTree_dedc60)
GB_HOOK(0x14013d400, gt::enet::DestroyFns12)
GB_HOOK(0x14013d560, gt::enet::W6ATrace)
GB_HOOK(0x14013f450, gt::enet::DestroyFns2)
GB_HOOK(0x14013f490, gt::enet::DestroyFns5)
GB_HOOK(0x14013f520, gt::enet::DestroyFns3)
GB_HOOK(0x14013f580, gt::enet::DestroyFns7)
GB_HOOK(0x14013f650, gt::enet::DestroyFns5_f650)
GB_HOOK(0x14013f6e0, gt::enet::DestroyStringAndFn)
GB_HOOK(0x14013f730, gt::enet::DestroyFns5_f730)
GB_HOOK(0x14013f7c0, gt::enet::DestroyFns3_f7c0)
GB_HOOK(0x14013f820, gt::enet::DestroyFns3_f820)
GB_HOOK(0x14013f880, gt::enet::DestroyFns2_f880)
GB_HOOK(0x14013f8c0, gt::enet::DestroyFns4_f8c0)
GB_HOOK(0x14013f930, gt::enet::DestroyFns7_f930)
GB_HOOK(0x14013fa00, gt::enet::InstallCallbacks22)
