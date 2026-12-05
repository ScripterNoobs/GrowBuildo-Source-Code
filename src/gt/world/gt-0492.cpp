// gt-0492 (batch 491) — world / tiles / rendering: sky background factories,
// adventure / minigames / events: object list update and object change handler.
//
// 0x140830080  factory "Background_Default" (0x70-byte object, sun, Surface[3]
//              hills holder, cloud layer), result returned through *result.
// 0x140830880  factory "Background_Mars"    (0xa8-byte object).
// 0x140831270  factory "Background_Night"   (0xc0-byte object, extra int arg).
// 0x140831820  factory "Background_NightSnow" (0x88-byte object).
// 0x140831d20  object list update from a packet (std::list node insert /
//              update / erase), returns 1 or 0.
// 0x140832040  object change handler driven by a table of std::function
//              callbacks (third argument).
//
// The factories are LTO-inlined constructors. Texture handles are 24-byte
// records {manager*, u32 id, u32 slot, u8 owned} manipulated through the
// manager's vtable (+0x30 acquire, +0x38 release, +0x40/+0x48/+0x50/+0x58).
// The original speculatively devirtualises several slots (compares the slot
// with a known function and calls the specialised body directly); that check
// is reproduced exactly. The cleanup landing pads (decoded from the LSDA
// call-site tables) are reproduced with RAII guards: the object guard runs
// the per-stage member/base cleanup and operator delete, inner guards (holder,
// item, cloud, std::string, exception object) run first, as in the original.
// Cleanup reached only on throws from calls the original does not list in its
// call-site table (old unique_ptr reset paths on a freshly zeroed field) is
// dead code in practice.
#include <cstddef>
#include <cstdint>
#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void* sub_140af2030(std::uint64_t size);                          // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);                  // operator delete(void*, size_t)
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);            // std::__throw_out_of_range_fmt
[[noreturn]] void sub_140b99a30(const char* what);                // std::__throw_length_error
[[noreturn]] void sub_140b99cb0();                                // std::__throw_bad_function_call
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* e);                                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);  // __cxa_throw
void sub_140aa5ba0(void* e, const char* what);                    // std::logic_error::logic_error(const char*)
void sub_140aa5e20(void* e);                                      // std::logic_error::~logic_error
void sub_140075c40(void* str, const char* s, void* alloc);        // std::string(const char*, const allocator&)
void sub_140acf650(void* str);                                    // std::string::_M_dispose
std::int32_t sub_14073e870(const void* p);
void sub_140ae6730(void* node, void* pos);                        // _List_node_base::_M_hook
void sub_140ae6750(void* node);                                   // _List_node_base::_M_unhook

// speculative devirtualisation targets and their specialised bodies
void sub_1404035f0();
void sub_1404033d0(void* mgr, std::uint64_t key);
void sub_140403080(void* mgr, std::uint64_t key);
void sub_140401540();
void sub_140402360(void* mgr, std::uint64_t key);
void sub_1404022b0(void* mgr, std::uint64_t key);
void sub_1404015f0();
void* sub_140401430(void* mgr, std::uint64_t key);
void* sub_140400c90(void* p);
void sub_1405d4b90(void* p, int v);
void sub_140403f60();
void sub_140404380(void* mgr, std::uint64_t key, const char* path);
void sub_140401690();
void sub_1404025c0(void* mgr, std::uint64_t key);
void sub_140402420(void* mgr, std::uint64_t key);
void sub_14080fb40();
void sub_1408cac70();

void sub_1408cb610(void* p, void* mgr, void* owner, const char* path, int flag);
void sub_1408a79c0(void* p, void* mgr);
float sub_140897420(void* mgr, float a, float b);

void sub_140b96060(void* vec);    // vector<item*> destructor (holder +0x18)
void sub_140b964fa(void* uptr);   // unique_ptr<cloud> destructor
void sub_140b96350(void* uptr);   // unique_ptr<Surface[3] holder> destructor
void sub_140b965b0(void* uptr);
void sub_140b965de(void* uptr);
}

namespace gt::world {

namespace {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

template <class T>
inline T Ld(const void* b, std::size_t off) {
    T v;
    __builtin_memcpy(&v, static_cast<const char*>(b) + off, sizeof v);
    return v;
}
template <class T>
inline void St(void* b, std::size_t off, T v) {
    __builtin_memcpy(static_cast<char*>(b) + off, &v, sizeof v);
}
inline void* Vfn(const void* obj, std::size_t slot) { return Ld<void*>(Ld<void*>(obj, 0), slot); }
inline bool IsFn(void* fn, void (*target)()) { return fn == reinterpret_cast<void*>(target); }
inline const char* Str(u64 va) { return GB_GP(const char, 0x140000000) + (va - 0x140000000); }

// ---- manager / handle helpers ---------------------------------------------

u32 MgrRegister(void* mgr, const char* name, int n) {
    return reinterpret_cast<u32 (*)(void*, const char*, int)>(Vfn(mgr, 0x10))(mgr, name, n);
}

// Inlined base constructor (vtables 0x140cc00d0 -> 0x140cc01a0).
void BaseInit(u8* obj, void* mgr, const char* name, int n) {
    St<void*>(obj, 0, GB_GP(void, 0x140cc00d0));
    St<void*>(obj, 8, mgr);
    u32 id = MgrRegister(mgr, name, n);
    void* m2 = Ld<void*>(obj, 8);
    St<u32>(obj, 0x10, id);
    St<u8>(obj, 0x14, 0);
    St<u64>(obj, 0x18, Ld<u64>(GB_GP(void, 0x140cc03d0), 0));
    St<u64>(obj, 0x20, Ld<u64>(GB_GP(void, 0x140cc03d0), 8));
    St<void*>(obj, 0, GB_GP(void, 0x140cc01a0));
    St<u32>(obj, 0x38, 0);
    St<u32>(obj, 0x28, Ld<u32>(GB_GP(void, 0x140cc03e0), 0));
    St<u32>(obj, 0x2c, 0);
    St<u64>(obj, 0x30, 0);
    reinterpret_cast<void (*)(void*, u32)>(Vfn(m2, 0x20))(m2, id);
}

// Inlined base destructor.
void BaseDtor(u8* obj) {
    void* m = Ld<void*>(obj, 8);
    St<void*>(obj, 0, GB_GP(void, 0x140cc01a0));
    reinterpret_cast<void (*)(void*, u32)>(Vfn(m, 0x28))(m, Ld<u32>(obj, 0x10));
}

void HandleSet(u8* h, void* mgr, u32 id, u32 slot, u8 owned) {
    St<u32>(h, 0xc, slot);
    St<void*>(h, 0, mgr);
    St<u32>(h, 8, id);
    St<u8>(h, 0x10, owned);
}

// manager slot +0x30, devirtualised against 0x1404035f0
void Acquire(u8* h, int flag) {
    void* m = Ld<void*>(h, 0);
    u64 key = Ld<u64>(h, 8);
    void* fn = Vfn(m, 0x30);
    if (IsFn(fn, sub_1404035f0)) {
        if (flag)
            sub_1404033d0(m, key);
        else
            sub_140403080(m, key);
    } else {
        reinterpret_cast<void (*)(void*, u64, int)>(fn)(m, key, flag);
    }
}

// manager slot +0x38
void Release(u8* h) {
    void* m = Ld<void*>(h, 0);
    reinterpret_cast<void (*)(void*, u64, u32)>(Vfn(m, 0x38))(m, Ld<u64>(h, 8), Ld<u8>(h, 0x10));
}

// manager slot +0x40, devirtualised against 0x140401540
void Slot40(u8* h, int arg) {
    void* m = Ld<void*>(h, 0);
    void* fn = Vfn(m, 0x40);
    u64 key = Ld<u64>(h, 8);
    if (IsFn(fn, sub_140401540)) {
        if (arg == 2)
            sub_140402360(m, key);
        else
            sub_1404022b0(m, key);
    } else {
        reinterpret_cast<void (*)(void*, u64, int)>(fn)(m, key, arg);
    }
}

// manager slot +0x50 with argument 1, devirtualised against 0x1404015f0
void Slot50(u8* h) {
    void* m = Ld<void*>(h, 0);
    void* fn = Vfn(m, 0x50);
    u64 key = Ld<u64>(h, 8);
    if (IsFn(fn, sub_1404015f0)) {
        void* a = sub_140401430(m, key);
        void* b = sub_140400c90(a);
        sub_1405d4b90(b, 1);
    } else {
        reinterpret_cast<void (*)(void*, u64, int)>(fn)(m, key, 1);
    }
}

// manager slot +0x48 (load texture) with flag 0, devirtualised against 0x140403f60
void Load0(u8* h, const char* path) {
    void* m = Ld<void*>(h, 0);
    u64 key = Ld<u64>(h, 8);
    void* fn = Vfn(m, 0x48);
    if (IsFn(fn, sub_140403f60))
        sub_140404380(m, key, path);
    else
        reinterpret_cast<void (*)(void*, u64, const char*, int)>(fn)(m, key, path, 0);
}

// manager slot +0x48 (load texture) with flag 1, plain virtual call
void Load1(u8* h, const char* path) {
    void* m = Ld<void*>(h, 0);
    reinterpret_cast<void (*)(void*, u64, const char*, int)>(Vfn(m, 0x48))(m, Ld<u64>(h, 8), path, 1);
}

// manager slot +0x58 (a, a), devirtualised against 0x140401690
void Slot58(u8* h, int a) {
    void* m = Ld<void*>(h, 0);
    void* fn = Vfn(m, 0x58);
    u64 key = Ld<u64>(h, 8);
    if (IsFn(fn, sub_140401690)) {
        if (a == 1)
            sub_1404025c0(m, key);
        else
            sub_140402420(m, key);
    } else {
        reinterpret_cast<void (*)(void*, u64, int, int)>(fn)(m, key, a, a);
    }
}

// ---- RAII guards reproducing the landing pads ------------------------------

struct ObjGuard {
    u8* obj;
    int stage;
    void (*cleanup)(u8* obj, int stage);
    ~ObjGuard() {
        if (stage != 0) cleanup(obj, stage);
    }
};

struct DeleteGuard {
    void* p;
    u64 size;
    ~DeleteGuard() {
        if (p != nullptr) sub_140af1ff0(p, size);
    }
};

// Surface[3] vector holder (0x30 bytes): 1 = allocated, 2 = vector constructed
struct VecHolderGuard {
    u8* holder;
    int state;
    ~VecHolderGuard() {
        if (state == 2) sub_140b96060(holder + 0x18);
        if (state != 0) sub_140af1ff0(holder, 0x30);
    }
};

struct StringGuard {
    void* s;
    ~StringGuard() {
        if (s != nullptr) sub_140acf650(s);
    }
};

struct ExceptionGuard {
    void* e;
    ~ExceptionGuard() {
        if (e != nullptr) sub_140af2410(e);
    }
};

[[noreturn]] void ThrowLogicError(const char* what) {
    void* e = sub_140af2120(16);
    {
        ExceptionGuard g{e};
        sub_140aa5ba0(e, what);
        g.e = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a10), reinterpret_cast<void*>(&sub_140aa5e20));
}

// ---- Surface[3] vector holder (Default / Mars) -----------------------------

void VecPushBack(u8* vec, u8* item) {
    u8* end = Ld<u8*>(vec, 8);
    u8* cap = Ld<u8*>(vec, 0x10);
    if (end != cap) {
        St<u8*>(end, 0, item);
        St<u8*>(vec, 8, end + 8);
        return;
    }
    u8* begin = Ld<u8*>(vec, 0);
    i64 bytes = end - begin;
    i64 n = bytes >> 3;
    if (n == 0x0fffffffffffffffLL) sub_140b99a30(Str(0x140cbf16e));
    u64 add = (n != 0) ? static_cast<u64>(n) : 1u;
    u64 nn = static_cast<u64>(n) + add;
    if (nn > 0x0fffffffffffffffULL) nn = 0x0fffffffffffffffULL;
    u64 nbytes = nn << 3;
    u8* nbuf = static_cast<u8*>(sub_140af2030(nbytes));
    St<u8*>(nbuf + bytes, 0, item);
    u8* d = nbuf;
    for (u8* s = begin; s != end; s += 8, d += 8) St<u64>(d, 0, Ld<u64>(s, 0));
    u8* newEnd = nbuf + bytes + 8;
    if (begin != nullptr) sub_140af1ff0(begin, static_cast<u64>(cap - begin));
    St<u8*>(vec, 0, nbuf);
    St<u8*>(vec, 8, newEnd);
    St<u8*>(vec, 0x10, nbuf + nbytes);
}

// Builds the three hill handles (slots 8, 84, 160) of a "Surface[3]" holder.
void BuildSurfaceItems(u8* holder, void* mgr) {
    int slot = 8;
    do {
        u8* item = static_cast<u8*>(sub_140af2030(0x18));
        St<u32>(item, 0xc, static_cast<u32>(slot));
        St<u32>(item, 8, Ld<u32>(holder, 0x10));
        St<void*>(item, 0, mgr);
        St<u8>(item, 0x10, 0);
        {
            DeleteGuard ig{item, 0x18};
            Acquire(item, 0);
            ig.p = nullptr;
        }
        VecPushBack(holder + 0x18, item);
        slot += 0x4c;
    } while (slot != 0xec);
}

// Inlined unique_ptr<holder> reset (deleting destructor devirtualised
// against 0x14080fb40).
void DestroyVecHolder(u8* old) {
    void* m = Ld<void*>(old, 8);
    u32 id = Ld<u32>(old, 0x10);
    void* fn = Vfn(old, 8);
    if (IsFn(fn, sub_14080fb40)) {
        St<u8*>(old, 0, GB_G(u8*, 0x140d08250) + 0x10);
        for (;;) {
            u8* e = Ld<u8*>(old, 0x20);
            u8* b = Ld<u8*>(old, 0x18);
            if (e == b) {
                if (b != nullptr) sub_140af1ff0(b, static_cast<u64>(Ld<u8*>(old, 0x28) - b));
                break;
            }
            u8* it = Ld<u8*>(e - 8, 0);
            St<u8*>(old, 0x20, e - 8);
            if (it != nullptr) {
                Release(it);
                sub_140af1ff0(it, 0x18);
            }
        }
        sub_140af1ff0(old, 0x30);
    } else {
        reinterpret_cast<void (*)(void*)>(fn)(old);
    }
    reinterpret_cast<void (*)(void*, u32)>(Vfn(m, 0x18))(m, id);
}

// Inlined unique_ptr reset of an object whose deleting destructor is not
// devirtualised (Night / NightSnow hill holders).
void DestroyPlainHolder(u8* old) {
    void* m = Ld<void*>(old, 8);
    u32 id = Ld<u32>(old, 0x10);
    reinterpret_cast<void (*)(void*)>(Vfn(old, 8))(old);
    reinterpret_cast<void (*)(void*, u32)>(Vfn(m, 0x18))(m, id);
}

u8* VecHolderAt(u8* holder, u64 idx) {
    u8* b = Ld<u8*>(holder, 0x18);
    i64 bytes = Ld<u8*>(holder, 0x20) - b;
    if (idx == 0) {
        if (bytes == 0) sub_140b99ad0(Str(0x140cbf188), u64{0}, u64{0});
    } else if (bytes <= static_cast<i64>(idx * 8)) {
        sub_140b99ad0(Str(0x140cbf188), idx, static_cast<u64>(bytes >> 3));
    }
    return Ld<u8*>(b, idx * 8);
}

// ---- 0x140830080 Background_Default ----------------------------------------

void CleanupDefault(u8* obj, int stage) {
    if (stage >= 3) {
        sub_140b964fa(obj + 0x60);
        sub_140b96350(obj + 0x58);
        Release(obj + 0x40);
    }
    if (stage >= 2) BaseDtor(obj);
    sub_140af1ff0(obj, 0x70);
}

void DestroyCloud(u8* old) {
    void* m = Ld<void*>(old, 8);
    u32 id = Ld<u32>(old, 0x10);
    void* fn = Vfn(old, 8);
    if (IsFn(fn, sub_1408cac70)) {
        u8* buf = Ld<u8*>(old, 0x40);
        St<void*>(old, 0, GB_GP(void, 0x140cbff18));
        if (buf != nullptr) sub_140af1ff0(buf, static_cast<u64>(Ld<u8*>(old, 0x50) - buf));
        Release(old + 0x20);
        sub_140af1ff0(old, 0x60);
    } else {
        reinterpret_cast<void (*)(void*)>(fn)(old);
    }
    reinterpret_cast<void (*)(void*, u32)>(Vfn(m, 0x18))(m, id);
}

}  // namespace

void** sub_140830080(void** result, void* mgr) {
    u8* obj = static_cast<u8*>(sub_140af2030(0x70));
    ObjGuard g{obj, 1, CleanupDefault};
    BaseInit(obj, mgr, Str(0x140cbf30e), 0xd8);  // "Background_Default"
    g.stage = 2;
    St<void*>(obj, 0, GB_GP(void, 0x140cbff38));
    HandleSet(obj + 0x40, mgr, Ld<u32>(obj, 0x10), 0x78, 1);
    Acquire(obj + 0x40, 1);
    St<u8>(obj, 0x68, 0);
    St<u64>(obj, 0x58, 0);
    St<u64>(obj, 0x60, 0);
    St<u8>(obj, 0x14, 0);
    g.stage = 3;
    Slot40(obj + 0x40, 2);
    Load1(obj + 0x40, Str(0x140cbf2aa));  // "game/sun.rttex"
    Slot58(obj + 0x40, 1);

    u8* holder = static_cast<u8*>(sub_140af2030(0x30));
    {
        VecHolderGuard hg{holder, 1};
        St<void*>(holder, 0, GB_GP(void, 0x140cc00d0));
        St<void*>(holder, 8, mgr);
        St<u32>(holder, 0x10, MgrRegister(mgr, Str(0x140cbf163), 0xec));  // "Surface[3]"
        St<u64>(holder, 0x28, 0);
        St<u64>(holder, 0x18, 0);
        St<u64>(holder, 0x20, 0);
        St<u8*>(holder, 0, GB_G(u8*, 0x140d08250) + 0x10);
        hg.state = 2;
        BuildSurfaceItems(holder, mgr);
        hg.state = 0;
    }
    u8* old = Ld<u8*>(obj, 0x58);
    St<u8*>(obj, 0x58, holder);
    if (old != nullptr) DestroyVecHolder(old);

    Slot40(VecHolderAt(Ld<u8*>(obj, 0x58), 0), 2);
    Slot40(VecHolderAt(Ld<u8*>(obj, 0x58), 1), 2);
    Slot40(VecHolderAt(Ld<u8*>(obj, 0x58), 2), 2);
    Load1(VecHolderAt(Ld<u8*>(obj, 0x58), 0), Str(0x140cbf321));  // "game/hills3.rttex"
    Load1(VecHolderAt(Ld<u8*>(obj, 0x58), 1), Str(0x140cbf333));  // "game/hills2.rttex"
    Load1(VecHolderAt(Ld<u8*>(obj, 0x58), 2), Str(0x140cbf345));  // "game/hills1.rttex"

    St<u64>(obj, 0x24, 0x3f8000003f800000ULL);
    u8* cloud = static_cast<u8*>(sub_140af2030(0x60));
    {
        DeleteGuard cg{cloud, 0x60};
        sub_1408cb610(cloud, mgr, obj, Str(0x140cbf357), 0);  // "game/cloud.rttex"
        cg.p = nullptr;
    }
    old = Ld<u8*>(obj, 0x60);
    St<u8*>(obj, 0x60, cloud);
    if (old != nullptr) DestroyCloud(old);
    St<u32>(obj, 0x18, 0x3f800000u);
    *result = obj;
    g.stage = 0;
    return result;
}

// ---- 0x140830880 Background_Mars -------------------------------------------

namespace {
void CleanupMars(u8* obj, int stage) {
    if (stage >= 5) {
        u8* v = Ld<u8*>(obj, 0x90);
        if (v != nullptr) sub_140af1ff0(v, static_cast<u64>(Ld<u8*>(obj, 0xa0) - v));
        sub_140b96350(obj + 0x88);
        Release(obj + 0x70);
    }
    if (stage >= 4) Release(obj + 0x58);
    if (stage >= 3) Release(obj + 0x40);
    if (stage >= 2) BaseDtor(obj);
    sub_140af1ff0(obj, 0xa8);
}
}  // namespace

void** sub_140830880(void** result, void* mgr) {
    u8* obj = static_cast<u8*>(sub_140af2030(0xa8));
    ObjGuard g{obj, 1, CleanupMars};
    BaseInit(obj, mgr, Str(0x140cbf368), 0x184);  // "Background_Mars"
    g.stage = 2;
    St<void*>(obj, 0, GB_GP(void, 0x140cbfd30));
    HandleSet(obj + 0x40, mgr, Ld<u32>(obj, 0x10), 0x70, 1);
    Acquire(obj + 0x40, 1);
    g.stage = 3;
    HandleSet(obj + 0x58, mgr, Ld<u32>(obj, 0x10), 0xcc, 1);
    Acquire(obj + 0x58, 1);
    g.stage = 4;
    HandleSet(obj + 0x70, mgr, Ld<u32>(obj, 0x10), 0x12c, 0);
    Acquire(obj + 0x70, 0);
    St<u8>(obj, 0x14, 0);
    St<u64>(obj, 0x90, 0);
    St<u64>(obj, 0x98, 0);
    St<u64>(obj, 0x88, 0);
    St<u64>(obj, 0xa0, 0);
    g.stage = 5;
    Slot40(obj + 0x70, 0);
    Slot50(obj + 0x70);
    Load0(obj + 0x70, Str(0x140cbf378));  // "game/mars_back.rttex"
    Slot40(obj + 0x40, 2);
    Load0(obj + 0x40, Str(0x140cbf38d));  // "game/moon.rttex"
    Slot58(obj + 0x40, 1);
    Slot40(obj + 0x58, 2);
    Load0(obj + 0x58, Str(0x140cbf39d));  // "game/stars.rttex"
    Slot58(obj + 0x58, 4);

    u8* holder = static_cast<u8*>(sub_140af2030(0x30));
    {
        VecHolderGuard hg{holder, 1};
        St<void*>(holder, 0, GB_GP(void, 0x140cc00d0));
        St<void*>(holder, 8, mgr);
        St<u32>(holder, 0x10, MgrRegister(mgr, Str(0x140cbf163), 0xec));  // "Surface[3]"
        St<u64>(holder, 0x28, 0);
        St<u64>(holder, 0x18, 0);
        St<u64>(holder, 0x20, 0);
        St<u8*>(holder, 0, GB_G(u8*, 0x140d08250) + 0x10);
        hg.state = 2;
        BuildSurfaceItems(holder, mgr);
        hg.state = 0;
    }
    u8* old = Ld<u8*>(obj, 0x88);
    St<u8*>(obj, 0x88, holder);
    if (old != nullptr) DestroyVecHolder(old);

    Slot40(VecHolderAt(Ld<u8*>(obj, 0x88), 0), 2);
    Slot40(VecHolderAt(Ld<u8*>(obj, 0x88), 1), 2);
    Slot40(VecHolderAt(Ld<u8*>(obj, 0x88), 2), 2);
    Load0(VecHolderAt(Ld<u8*>(obj, 0x88), 0), Str(0x140cbf321));  // "game/hills3.rttex"
    Load0(VecHolderAt(Ld<u8*>(obj, 0x88), 1), Str(0x140cbf333));  // "game/hills2.rttex"
    Load0(VecHolderAt(Ld<u8*>(obj, 0x88), 2), Str(0x140cbf345));  // "game/hills1.rttex"
    St<u32>(obj, 0x18, 0x3f800000u);
    St<u64>(obj, 0x24, 0x3f8000003f800000ULL);
    *result = obj;
    g.stage = 0;
    return result;
}

// ---- 0x140831270 Background_Night ------------------------------------------

namespace {
void CleanupNight(u8* obj, int stage) {
    if (stage >= 5) {
        sub_140b965b0(obj + 0xb8);
        u8* v = Ld<u8*>(obj, 0xa0);
        if (v != nullptr) sub_140af1ff0(v, static_cast<u64>(Ld<u8*>(obj, 0xb0) - v));
        Release(obj + 0x88);
    }
    if (stage >= 4) Release(obj + 0x70);
    if (stage >= 3) Release(obj + 0x58);
    if (stage >= 2) BaseDtor(obj);
    sub_140af1ff0(obj, 0xc0);
}
}  // namespace

void** sub_140831270(void** result, void* mgr, i32 value_3c) {
    u8* obj = static_cast<u8*>(sub_140af2030(0xc0));
    ObjGuard g{obj, 1, CleanupNight};
    BaseInit(obj, mgr, Str(0x140cbf3ae), 0x198);  // "Background_Night"
    g.stage = 2;
    St<i32>(obj, 0x3c, value_3c);
    St<void*>(obj, 0, GB_GP(void, 0x140cbfce0));
    St<u8>(obj, 0x50, 0);
    HandleSet(obj + 0x58, mgr, Ld<u32>(obj, 0x10), 0x84, 1);
    St<u64>(obj, 0x40, 0);
    St<u64>(obj, 0x48, 0);
    Acquire(obj + 0x58, 1);
    g.stage = 3;
    HandleSet(obj + 0x70, mgr, Ld<u32>(obj, 0x10), 0xe0, 1);
    Acquire(obj + 0x70, 1);
    g.stage = 4;
    HandleSet(obj + 0x88, mgr, Ld<u32>(obj, 0x10), 0x140, 0);
    Acquire(obj + 0x88, 0);
    St<u8>(obj, 0x14, 0);
    St<u64>(obj, 0xa0, 0);
    St<u64>(obj, 0xa8, 0);
    St<u64>(obj, 0xb8, 0);
    St<u64>(obj, 0xb0, 0);
    St<u64>(obj, 0x48, 0);
    g.stage = 5;
    Slot40(obj + 0x88, 0);
    Slot50(obj + 0x88);
    Load0(obj + 0x88, Str(0x140cbf3bf));  // "game/night_back.rttex"
    Slot40(obj + 0x58, 2);
    Load0(obj + 0x58, Str(0x140cbf38d));  // "game/moon.rttex"
    Slot58(obj + 0x58, 1);
    Slot40(obj + 0x70, 2);
    Load0(obj + 0x70, Str(0x140cbf39d));  // "game/stars.rttex"
    Slot58(obj + 0x70, 4);

    u8* holder = static_cast<u8*>(sub_140af2030(0x60));
    {
        DeleteGuard hg{holder, 0x60};
        sub_1408a79c0(holder, mgr);
        hg.p = nullptr;
    }
    u8* old = Ld<u8*>(obj, 0xb8);
    St<u8*>(obj, 0xb8, holder);
    if (old != nullptr) DestroyPlainHolder(old);
    Load0(Ld<u8*>(obj, 0xb8) + 0x18, Str(0x140cbf321));  // "game/hills3.rttex"
    Load0(Ld<u8*>(obj, 0xb8) + 0x30, Str(0x140cbf333));  // "game/hills2.rttex"
    Load0(Ld<u8*>(obj, 0xb8) + 0x48, Str(0x140cbf345));  // "game/hills1.rttex"
    St<u32>(obj, 0x18, 0x3f800000u);
    St<u64>(obj, 0x24, 0x3f8000003f800000ULL);
    *result = obj;
    g.stage = 0;
    return result;
}

// ---- 0x140831820 Background_NightSnow --------------------------------------

namespace {
void CleanupNightSnow(u8* obj, int stage) {
    if (stage >= 3) {
        u8* v = Ld<u8*>(obj, 0x70);
        if (v != nullptr) sub_140af1ff0(v, static_cast<u64>(Ld<u8*>(obj, 0x80) - v));
        sub_140b965de(obj + 0x58);
        Release(obj + 0x40);
    }
    if (stage >= 2) BaseDtor(obj);
    sub_140af1ff0(obj, 0x88);
}

// hill holder (vtable 0x140cbfc70, 0x60 bytes, handles at +0x18/+0x30/+0x48)
struct SnowHolderGuard {
    u8* holder;
    int state;
    ~SnowHolderGuard() {
        if (state == 0) return;
        if (state >= 3) Release(holder + 0x30);
        if (state >= 2) Release(holder + 0x18);
        sub_140af1ff0(holder, 0x60);
    }
};
}  // namespace

void** sub_140831820(void** result, void* mgr) {
    u8* obj = static_cast<u8*>(sub_140af2030(0x88));
    ObjGuard g{obj, 1, CleanupNightSnow};
    BaseInit(obj, mgr, Str(0x140cbf3d5), 0xe0);  // "Background_NightSnow"
    g.stage = 2;
    St<void*>(obj, 0, GB_GP(void, 0x140cbfc90));
    HandleSet(obj + 0x40, mgr, Ld<u32>(obj, 0x10), 0x80, 0);
    Acquire(obj + 0x40, 0);
    St<u8>(obj, 0x14, 1);
    St<u64>(obj, 0x58, 0);
    St<u64>(obj, 0x80, 0);
    St<u64>(obj, 0x60, 0);
    St<u64>(obj, 0x68, 0);
    St<u64>(obj, 0x70, 0);
    St<u64>(obj, 0x78, 0);
    g.stage = 3;

    u8* holder = static_cast<u8*>(sub_140af2030(0x60));
    {
        SnowHolderGuard hg{holder, 1};
        St<void*>(holder, 0, GB_GP(void, 0x140cc00d0));
        St<void*>(holder, 8, mgr);
        u32 hid = MgrRegister(mgr, Str(0x140cbf163), 0xec);  // "Surface[3]"
        St<u32>(holder, 0x20, hid);
        St<u32>(holder, 0x10, hid);
        St<void*>(holder, 0, GB_GP(void, 0x140cbfc70));
        St<u32>(holder, 0x24, 8);
        St<void*>(holder, 0x18, mgr);
        St<u8>(holder, 0x28, 0);
        Acquire(holder + 0x18, 0);
        hg.state = 2;
        HandleSet(holder + 0x30, mgr, Ld<u32>(holder, 0x10), 0x54, 0);
        Acquire(holder + 0x30, 0);
        hg.state = 3;
        HandleSet(holder + 0x48, mgr, Ld<u32>(holder, 0x10), 0xa0, 0);
        Acquire(holder + 0x48, 0);
        hg.state = 0;
    }
    u8* old = Ld<u8*>(obj, 0x58);
    St<u8*>(obj, 0x58, holder);
    if (old != nullptr) DestroyPlainHolder(old);
    Slot40(Ld<u8*>(obj, 0x58) + 0x18, 2);
    Slot40(Ld<u8*>(obj, 0x58) + 0x30, 2);
    Slot40(Ld<u8*>(obj, 0x58) + 0x48, 2);
    Load0(Ld<u8*>(obj, 0x58) + 0x18, Str(0x140cbf3ea));  // "game/snowy_hill.rttex"
    Load0(Ld<u8*>(obj, 0x58) + 0x30, Str(0x140cbf333));  // "game/hills2.rttex"
    Load0(Ld<u8*>(obj, 0x58) + 0x48, Str(0x140cbf345));  // "game/hills1.rttex"
    Slot40(obj + 0x40, 2);
    Load0(obj + 0x40, Str(0x140cbf1ea));  // "game/city_clouds2.rttex"
    St<u32>(obj, 0x18, 0x3f800000u);
    float c = Ld<float>(GB_GP(void, 0x140cc0404), 0);  // 1024.0f
    St<u64>(obj, 0x24, 0x3f8000003f800000ULL);
    float v = sub_140897420(mgr, 0.0f, c);
    *result = obj;
    St<float>(obj, 0x6c, v);
    g.stage = 0;
    return result;
}

// ---- 0x140831d20 object list update ----------------------------------------

namespace {
// NaN -> 0, >= 2^31 -> 0xff, <= -2^31 -> 0, else low byte of the truncation
u8 FloatBitsToByte(i32 bits) {
    float f;
    __builtin_memcpy(&f, &bits, 4);
    i32 r;
    if (__builtin_isnan(f)) {
        r = 0;
    } else if (f >= Ld<float>(GB_GP(void, 0x140cc03c4), 0)) {
        r = -1;
    } else if (Ld<float>(GB_GP(void, 0x140cc03c8), 0) >= f) {
        r = 0;
    } else {
        r = static_cast<i32>(f);
    }
    return static_cast<u8>(r);
}

// NaN -> 0, >= 2^31 -> INT_MAX, <= -2^31 -> INT_MIN, else truncation
i32 FloatBitsToInt(i32 bits) {
    float f;
    __builtin_memcpy(&f, &bits, 4);
    if (__builtin_isnan(f)) return 0;
    if (f >= Ld<float>(GB_GP(void, 0x140cc03c4), 0)) return 0x7fffffff;
    if (Ld<float>(GB_GP(void, 0x140cc03c8), 0) >= f) return static_cast<i32>(0x80000000u);
    return static_cast<i32>(f);
}
}  // namespace

// ctx[0] = std::list header, ctx[1] = int* counter; fn = std::function<int()>
std::int64_t sub_140831d20(void** ctx, u8* msg, u8* fn) {
    u8* pkt = Ld<u8*>(msg, 0x38);
    i32 kind = Ld<i32>(pkt, 4);
    u32 v14 = Ld<u32>(pkt, 0x14);
    if (kind == -1) {
        i32 a = sub_14073e870(pkt + 0x18);
        i32 b = sub_14073e870(pkt + 0x1c);
        i32 fb = sub_14073e870(pkt + 0x10);
        u8 c = FloatBitsToByte(fb);
        u8 d = Ld<u8>(pkt, 1);
        u8* hdr = static_cast<u8*>(ctx[0]);
        u8* node = static_cast<u8*>(sub_140af2030(0x30));
        St<u64>(node, 0x10, 0);
        St<u64>(node, 0x18, 0);
        St<u64>(node, 0x1c, 0);
        St<u64>(node, 0x24, 0);
        sub_140ae6730(node, hdr);
        St<u64>(hdr, 0x10, Ld<u64>(hdr, 0x10) + 1);
        u8* n = Ld<u8*>(ctx[0], 8);
        St<u8>(n, 0x1c, c);
        i32* counter = static_cast<i32*>(ctx[1]);
        St<u16>(n, 0x10, static_cast<u16>(v14));
        i32 cnt = *counter + 1;
        St<i32>(n, 0x14, a);
        St<i32>(n, 0x18, b);
        *counter = cnt;
        St<i32>(n, 0x20, cnt);
        St<u8>(n, 0x1d, d);
        if (Ld<void*>(fn, 0x10) == nullptr) ThrowLogicError(Str(0x140cbf400));
        i32 r = reinterpret_cast<i32 (*)(void*)>(Ld<void*>(fn, 0x18))(fn);
        St<i32>(n, 0x24, r);
        return 1;
    }
    if (kind == -3) {
        u8* hdr = static_cast<u8*>(ctx[0]);
        u8* n = Ld<u8*>(hdr, 0);
        if (n == hdr) ThrowLogicError(Str(0x140cbf428));
        i32 key = sub_14073e870(pkt + 8);
        while (Ld<i32>(n, 0x20) != key) {
            n = Ld<u8*>(n, 0);
            if (n == hdr) ThrowLogicError(Str(0x140cbf428));
        }
        St<u16>(n, 0x10, static_cast<u16>(v14));
        i32 fb = sub_14073e870(pkt + 0x10);
        St<u8>(n, 0x1c, FloatBitsToByte(fb));
        u8* p2 = Ld<u8*>(msg, 0x38);
        St<i32>(n, 0x14, sub_14073e870(p2 + 0x18));
        St<i32>(n, 0x18, sub_14073e870(p2 + 0x1c));
        St<u8>(n, 0x1d, Ld<u8>(p2, 1));
        return 1;
    }
    u8* hdr = static_cast<u8*>(ctx[0]);
    for (u8* n = Ld<u8*>(hdr, 0); n != hdr; n = Ld<u8*>(n, 0)) {
        if (Ld<u32>(n, 0x20) == v14) {
            St<u64>(hdr, 0x10, Ld<u64>(hdr, 0x10) - 1);
            sub_140ae6750(n);
            sub_140af1ff0(n, 0x30);
            return 1;
        }
    }
    return 0;
}

// ---- 0x140832040 object change handler -------------------------------------

namespace {
// Call the std::function stored at fx+off (manager at +0x10, invoker at +0x18).
template <class R, class... A>
R Fn(u8* fx, std::size_t off, A... a) {
    u8* f = fx + off;
    if (Ld<void*>(f, 0x10) == nullptr) sub_140b99cb0();
    return reinterpret_cast<R (*)(void*, A...)>(Ld<void*>(f, 0x18))(f, a...);
}
}  // namespace

void sub_140832040(u8* self, u8* msg, u8* fx) {
    void* recv = Ld<void*>(self, 8);
    if (recv == nullptr) return;
    u8* pkt = Ld<u8*>(msg, 0x38);
    i32 kind = sub_14073e870(pkt + 4);
    u8* obj = nullptr;
    bool flag = false;
    if (kind >= 0 || kind == -2) {
        i32 k14 = sub_14073e870(pkt + 0x14);
        obj = Fn<u8*>(fx, 0x28, recv, &k14);
        pkt = Ld<u8*>(msg, 0x38);
        if (obj == nullptr) {
            i32 v = sub_14073e870(pkt + 0x14);
            alignas(8) u8 str[32];
            u8 alloc[8];
            sub_140075c40(str, Str(0x140cbf45d), alloc);  // "Bad object change request: %d"
            i32 iv = v;
            {
                StringGuard sg{str};
                Fn<void>(fx, 0x48, static_cast<void*>(str), &iv);
                sg.s = nullptr;
            }
            sub_140acf650(str);
            return;
        }
        kind = sub_14073e870(pkt + 4);
    }
    u8* cur = Ld<u8*>(self, 0x10);
    if (cur != nullptr) {
        i32 curId = Ld<i32>(cur, 0x20);
        void* r10 = Fn<void*>(fx, 8);
        if (curId == kind) {
            if (obj == nullptr) ThrowLogicError(Str(0x140cbf480));
            u64 q = Ld<u64>(obj, 4);
            i32 a = Ld<u16>(obj, 0);
            i32 b = Ld<u8>(obj, 0xc);
            Fn<void>(fx, 0x68, r10, &a, &b, &q);
            if (Ld<u16>(obj, 0) == 0x70) {
                u8* t = Fn<u8*>(fx, 8);
                u32 add = Ld<u8>(obj, 0xc);
                u32 lo = Ld<u32>(t, 0x20) + add;
                u32 hi = Ld<u32>(t, 0x24) + add;
                St<u32>(t, 0x20, lo);
                St<u32>(t, 0x24, hi);
                flag = false;
            } else {
                void* w = Fn<void*>(fx, 0xc8, static_cast<void*>(self));
                i32 c = Ld<u16>(obj, 0);
                i32 r = Fn<i32>(fx, 0xe8, w, &c);
                i32 d = Ld<u16>(obj, 0);
                i32 e = Ld<u8>(obj, 0xc);
                Fn<void>(fx, 0x108, w, &d, &e);
                if (r != 0) {
                    flag = false;
                } else {
                    flag = true;
                    Fn<void>(fx, 0x128, w);
                }
            }
            i32 id16 = Ld<u16>(obj, 0);
            void* w2 = Fn<void*>(fx, 0xc8, static_cast<void*>(self));
            i32 g = id16;
            Fn<void>(fx, 0x148, w2, &g);
            pkt = Ld<u8*>(msg, 0x38);
            kind = sub_14073e870(pkt + 4);
        } else {
            i32 k = sub_14073e870(Ld<u8*>(msg, 0x38) + 4);
            void* r = Fn<void*>(fx, 0x88, r10, &k);
            if (r == nullptr) {
                flag = false;
                pkt = Ld<u8*>(msg, 0x38);
                kind = sub_14073e870(pkt + 4);
            } else {
                void* t = Fn<void*>(fx, 8);
                if (obj == nullptr) ThrowLogicError(Str(0x140cbf480));
                u64 q = Ld<u64>(obj, 4);
                i32 a = Ld<u16>(obj, 0);
                i32 b = Ld<u8>(obj, 0xc);
                Fn<void>(fx, 0xa8, t, &a, &b, &q, r);
                flag = false;
                pkt = Ld<u8*>(msg, 0x38);
                kind = sub_14073e870(pkt + 4);
            }
        }
    } else {
        flag = false;
    }

    if ((static_cast<u32>(kind) | 2u) == 0xffffffffu) {
        u32 next = *Ld<u32*>(fx, 0);
        u32 now = Fn<u32>(fx, 0x168);
        if (next < now) {
            alignas(8) u8 str[32];
            u8 alloc[8];
            sub_140075c40(str, Str(0x140cbf4b8), alloc);  // "audio/object_spawn2.wav"
            u8* p = Ld<u8*>(msg, 0x38);
            i32 pos[2];
            pos[0] = sub_14073e870(p + 0x18);
            pos[1] = sub_14073e870(p + 0x1c);
            {
                StringGuard sg{str};
                Fn<void>(fx, 0x188, static_cast<void*>(self), static_cast<void*>(pos), static_cast<void*>(str));
                sg.s = nullptr;
            }
            sub_140acf650(str);
            u32 t = Fn<u32>(fx, 0x168);
            *Ld<u32*>(fx, 0) = t + 0x96;
        }
        pkt = Ld<u8*>(msg, 0x38);
    }

    if (sub_14073e870(pkt + 8) != -1 && sub_14073e870(pkt + 4) != -3) {
        void* r15 = Fn<void*>(fx, 8);
        u8* p = Ld<u8*>(msg, 0x38);
        i32 cv = FloatBitsToInt(sub_14073e870(p + 0x10));
        i32 pos[2];
        pos[0] = sub_14073e870(p + 0x18);
        pos[1] = sub_14073e870(p + 0x1c);
        i32 c8 = sub_14073e870(p + 8);
        i32 c14 = sub_14073e870(p + 0x14);
        i32 a78 = cv;
        i32 a7c = c14;
        i32 a74 = c8;
        Fn<void>(fx, 0x1a8, r15, &a7c, &a78, &a74, static_cast<void*>(pos));
    }

    void* recv2 = Ld<void*>(self, 8);
    if (recv2 == nullptr) ThrowLogicError(Str(0x140cbf4d0));
    Fn<void>(fx, 0x1c8, recv2, static_cast<void*>(msg));
    if (!flag) return;
    Fn<void>(fx, 0x1e8);
}

}  // namespace gt::world

GB_HOOK(0x140830080, gt::world::sub_140830080)
GB_HOOK(0x140830880, gt::world::sub_140830880)
GB_HOOK(0x140831270, gt::world::sub_140831270)
GB_HOOK(0x140831820, gt::world::sub_140831820)
GB_HOOK(0x140831d20, gt::world::sub_140831d20)
GB_HOOK(0x140832040, gt::world::sub_140832040)
