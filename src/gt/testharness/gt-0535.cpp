// Batch gt-0535 (work/batches.json index 534, 0x140938f90..0x14093a99a):
// client Lua runtime entry points (non-reentrant guard, monotonic clock,
// timer queue / cooperative task scheduler) and three small out-of-line
// helpers.  Translated from the objdump disassembly of out/base.exe; the
// exception tables (LSDA in .xdata) were decoded to reproduce the catch
// clauses and cleanups:
//   * call of 0x140901840 inside try { } catch (const std::exception&)
//     (type-table entry -> typeinfo 0x140ba6cc0), reported through
//     0x140934220(rt, "scope", std::string(e.what()));
//   * every std::function predicate call inside catch (...) -> false;
//   * 0x140937f10 inside catch (...) { rt+0x838 = 0; throw; };
//   * the scheduler resets its running state on unwinding (pad 0x14093a46c).
//
// Runtime object `rt` (= *self) layout as observed (GB_FIELD):
//   +0x050 u64 budget source              +0x060 u64 max slices per tick
//   +0x0c8 std::function<bool()> gate (manager +0xd8, invoker +0xe0)
//   +0x5f0 lua_State*   +0x5f8 i32 state  +0x618 u64 clock
//   +0x630 u64 budget   +0x639 u8 running +0x63a u8 (second busy flag)
//   +0x640 std::map<u64 id, timer>        (header +0x648, root +0x650, count +0x668)
//          node: key +0x20, i32 ref +0x28, std::string +0x30, u64 owner +0x58, size 0x68
//   +0x6a0 std::set<pair<u64 due,u64 id>> (header +0x6a8, leftmost +0x6b8)
//   +0x6d0 std::map<u64 id, task>         (header +0x6d8, root +0x6e0, leftmost +0x6e8, count +0x6f8)
//          node: key +0x20, i32 ref +0x30, u64 owner +0x38, u64 wake +0x40, size 0x48
//   +0x700 u64 current task  +0x708 u64 last task  +0x710 u8  +0x711 u8 toggle
//   +0x750 std::map<u64 id, scope>        (header +0x758, root +0x760)
//          node: key +0x20, u64 parent +0x28, std::function<bool()> +0x30 (manager +0x40, invoker +0x48)
//   +0x788 u64 current owner  +0x798..+0x7d8 zeroed per entry (+0x7a0 slice counter)
//   +0x838 u64 / +0x840 32 bytes (entry argument), +0x860 i32 ref
#include <cstdint>
#include <cstring>
#include <exception>
#include <algorithm>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

// catch (const std::exception&): replica of the __class_type_info vtable for
// the COMDAT std::exception typeinfo, slots pointing at the ORIGINAL members
// (identical to src/gt/ui/gt-0075.cpp; .linkonce discard keeps one copy).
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

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                         // operator new
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                         // __cxa_allocate_exception
void sub_140af2410(void* ex);                                    // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* ti, void* dtor);  // __cxa_throw
void sub_140aa5ba0(void* ex, const char* what);                  // std::logic_error(const char*)
void sub_140ac6080(void* ex, const char* what);                  // std::invalid_argument(const char*)
[[noreturn]] void sub_140b99a30(const char* what);               // std::__throw_length_error
[[noreturn]] void sub_140b99a80(const char* what);               // std::__throw_out_of_range
void* sub_140aec260(void* node);                                 // _Rb_tree_increment
void* sub_140aec890(void* node, void* header);                   // _Rb_tree_rebalance_for_erase
void sub_140075c40(void* str, const char* s, void* alloc);       // std::string(const char*, const allocator&)
void sub_140acf650(void* str);                                   // basic_string::_M_dispose
// lua
int sub_140980eb0(void* L, int idx, std::int64_t n);             // lua_rawgeti
void sub_140981650(void* L, int idx, std::int64_t n);            // lua_rawseti
// original code
void sub_140901840(void* rt);
std::uint32_t sub_1408fa370(void* rt, int a);
void sub_140974d80(std::uint64_t a, void* blob32);
std::uint32_t sub_140937f10(void** self, void* a2, void* a3);
void sub_140934220(void* rt, const void* scope, void* msg);
bool sub_140935bd0(void* rt, void* fn, const void* scope);
void sub_140932380(void* set, const void* key);
void sub_1404e9450(void* vec, const void* value);                // vector<u64>::_M_realloc_append
void sub_14016d9a0(void* vec, std::uint32_t value);              // vector<u8> append (realloc path)
void sub_140931090();
void sub_140910740();
}

namespace gt::testharness {

namespace {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;
using i64 = std::int64_t;
using PredFn = bool (*)(void*);  // std::function<bool()> invoker

#define F(T, base, off) GB_FIELD(T, base, off)

constexpr int kRegistry = -1001000;  // LUA_REGISTRYINDEX

struct StrView {      // { size, data }
    u64 len;
    const char* data;
};

struct Pair16 {
    u64 a;
    u64 b;
};

struct Blob32 {
    u64 q[4];
};

// Locally owned std::vector buffers (begin, end, end_of_storage).
struct VecRaw {
    char* b = nullptr;
    char* e = nullptr;
    char* cap = nullptr;
    ~VecRaw() {
        if (b != nullptr) sub_140af1ff0(b, static_cast<u64>(cap - b));
    }
};

struct ExGuard {  // __cxa_free_exception if the exception constructor throws
    void* ex;
    ~ExGuard() {
        if (ex != nullptr) sub_140af2410(ex);
    }
};

struct StrTmp {  // std::string temporary in a catch handler
    alignas(8) u8 raw[32];
    bool live = false;
    ~StrTmp() {
        if (live) sub_140acf650(raw);
    }
};

[[noreturn]] void ThrowNotReentrant() {
    void* ex = sub_140af2120(0x10);
    ExGuard g{ex};
    sub_140aa5ba0(ex, GB_GP(const char, 0x140cd62e0));  // "Lua runtime entry is not reentrant"
    g.ex = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06a10), GB_GP(char, 0x140aa5e20));  // std::logic_error
}

[[noreturn]] void ThrowClock() {
    void* ex = sub_140af2120(0x10);
    ExGuard g{ex};
    sub_140ac6080(ex, GB_GP(const char, 0x140cd67e8));  // "clock must be monotonic and fit a Lua integer"
    g.ex = nullptr;
    sub_140af2760(ex, GB_G(void*, 0x140d06aa0), GB_GP(char, 0x140ac61e0));  // std::invalid_argument
}

// catch (const std::exception& e): rt->report("scope", std::string(e.what()))
void ReportScope(char* rt, const std::exception& e) {
    const char* what = GB_VCALL(const char*(const void*), &e, 0x10)(&e);
    StrTmp s;
    u8 alloc;
    sub_140075c40(s.raw, what, &alloc);
    s.live = true;
    StrView sv{5, GB_GP(const char, 0x140cd64f5)};  // "scope"
    sub_140934220(rt, &sv, s.raw);
}

// inlined luaL_unref(L, LUA_REGISTRYINDEX, ref) for ref >= 0 (freelist = 3)
void Unref(void* L, i32 ref) {
    i64 r = static_cast<i64>(static_cast<u32>(ref));
    sub_140980eb0(L, kRegistry, 3);
    sub_140981650(L, kRegistry, r);
    char* top = F(char*, L, 0x10);
    F(i64, top, 0) = r;
    F(u8, top, 8) = 3;  // LUA_VNUMINT
    F(char*, L, 0x10) = top + 0x10;
    sub_140981650(L, kRegistry, 3);
}

// std::map<u64, ...>::lower_bound
char* LowerBound(char* header, char* x, u64 key) {
    char* y = header;
    while (x != nullptr) {
        if (F(u64, x, 0x20) < key) {
            x = F(char*, x, 0x18);
        } else {
            y = x;
            x = F(char*, x, 0x10);
        }
    }
    return y;
}

bool Alive(char* rt) {
    i32 s = F(i32, rt, 0x5f8);
    return s == 1 || (s == 0 && F(void*, rt, 0x5f0) != nullptr);
}

// rt+0xc8 std::function<bool()>: empty -> true, throw -> false
bool Gate(char* rt) {
    if (F(void*, rt, 0xd8) == nullptr) return true;
    try {
        return F(PredFn, rt, 0xe0)(rt + 0xc8);
    } catch (...) {
        return false;
    }
}

// owner chain through the scope map; every scope must exist and its
// predicate (if any) must hold
bool OwnerChainOk(char* rt, u64 owner) {
    char* hdr = rt + 0x758;
    while (owner != 0) {
        char* root = F(char*, rt, 0x760);
        if (root == nullptr) return false;
        char* s = LowerBound(hdr, root, owner);
        if (s == hdr || owner < F(u64, s, 0x20)) return false;
        if (F(void*, s, 0x40) != nullptr) {
            bool ok;
            try {
                ok = F(PredFn, s, 0x48)(s + 0x30);
            } catch (...) {
                ok = false;
            }
            if (!ok) return false;
        }
        owner = F(u64, s, 0x28);
    }
    return true;
}

// tasks.erase(id) after releasing its Lua reference
void RemoveTask(char* rt, u64 id) {
    char* hdr = rt + 0x6d8;
    char* root = F(char*, rt, 0x6e0);
    if (root == nullptr) return;
    char* n = LowerBound(hdr, root, id);
    if (n == hdr || id < F(u64, n, 0x20)) return;
    i32 ref = F(i32, n, 0x30);
    if (ref >= 0) Unref(F(void*, rt, 0x5f0), ref);
    void* e = sub_140aec890(n, hdr);
    sub_140af1ff0(e, 0x48);
    --F(u64, rt, 0x6f8);
}

bool TimerRunnable(char* rt, u64 id) {
    char* hdr = rt + 0x648;
    char* root = F(char*, rt, 0x650);
    if (root == nullptr) return false;
    char* n = LowerBound(hdr, root, id);
    if (n == hdr || id < F(u64, n, 0x20)) return false;
    if (!Alive(rt)) return false;
    u64 owner = F(u64, n, 0x58);
    if (!Gate(rt)) return false;
    return OwnerChainOk(rt, owner);
}

// vector<pair<u64,u64>>::push_back realloc path
void DuePushRealloc(VecRaw& v, const Pair16* val) {
    u64 bytes = static_cast<u64>(v.cap - v.b);
    u64 n = static_cast<u64>(static_cast<i64>(bytes) >> 4);
    if (n == 0x7ffffffffffffffull) sub_140b99a30(GB_GP(const char, 0x140cd640f));  // "vector::_M_realloc_append"
    u64 grow = n != 0 ? n : 1;
    u64 newn = n + grow;
    if (newn > 0x7ffffffffffffffull) newn = 0x7ffffffffffffffull;
    u64 newbytes = newn << 4;
    char* p = static_cast<char*>(sub_140af2030(newbytes));
    *reinterpret_cast<Pair16*>(p + bytes) = *val;
    char* d = p;
    for (char* s = v.b; s != v.e; s += 16, d += 16) *reinterpret_cast<Pair16*>(d) = *reinterpret_cast<Pair16*>(s);
    char* ne = p + (v.e - v.b) + 16;
    if (v.b != nullptr) sub_140af1ff0(v.b, static_cast<u64>(v.cap - v.b));
    v.b = p;
    v.e = ne;
    v.cap = p + newbytes;
}

struct RunGuard {  // landing pad 0x14093a46c
    char* rt;
    bool armed = false;
    ~RunGuard() {
        if (armed) {
            F(u8, rt, 0x710) = 0;
            F(u16, rt, 0x639) = 0;
            F(u64, rt, 0x788) = 0;
            F(u64, rt, 0x700) = 0;
        }
    }
};

}  // namespace

// 0x140938f90: guarded Lua runtime entry; returns the entry's result (eax)
u32 LuaRuntime_Enter(void** self, const Pair16* a2, u64 a3, const Blob32* a4) {
    char* rt = static_cast<char*>(*self);
    Pair16 arg = *a2;
    Blob32 blob = *a4;
    u32 r = static_cast<u8>(F(u8, rt, 0x639) | F(u8, rt, 0x63a));
    if (r != 0) ThrowNotReentrant();
    F(u64, rt, 0x798) = 0;
    F(u64, rt, 0x7a0) = 0;
    F(u64, rt, 0x7a8) = 0;
    F(u64, rt, 0x7b0) = 0;
    F(u64, rt, 0x7b8) = 0;
    F(u64, rt, 0x7c0) = 0;
    F(u64, rt, 0x7c8) = 0;
    F(u64, rt, 0x7d0) = 0;
    if (F(i32, rt, 0x5f8) != 1) return r;
    try {
        sub_140901840(rt);
    } catch (const std::exception& e) {
        ReportScope(rt, e);
        return r;
    }
    if (F(i32, rt, 0x5f8) != 1) return r;
    r = sub_1408fa370(rt, 0);
    if (static_cast<u8>(r) == 0) return r;
    Blob32 tmp = blob;
    sub_140974d80(a3, &tmp);
    F(u64, rt, 0x838) = a3;
    F(Blob32, rt, 0x840) = blob;
    Pair16 z{0, 0};
    Pair16 v = arg;
    try {
        r = sub_140937f10(self, &v, &z);
    } catch (...) {
        F(u64, rt, 0x838) = 0;
        throw;
    }
    F(u64, rt, 0x838) = 0;
    return r;
}

// 0x1409391d0: advance the runtime clock and run due timers and ready tasks,
// interleaved, up to rt+0x60 slices.
void LuaRuntime_Tick(void** self, u64 now) {
    char* rt = static_cast<char*>(*self);
    if (F(u8, rt, 0x639) != 0 || F(u8, rt, 0x63a) != 0) ThrowNotReentrant();
    F(u64, rt, 0x798) = 0;
    F(u64, rt, 0x7a0) = 0;
    F(u64, rt, 0x7a8) = 0;
    F(u64, rt, 0x7b0) = 0;
    F(u64, rt, 0x7b8) = 0;
    F(u64, rt, 0x7c0) = 0;
    F(u64, rt, 0x7c8) = 0;
    F(u64, rt, 0x7d0) = 0;
    if (F(i32, rt, 0x5f8) != 1) return;
    try {
        sub_140901840(rt);
    } catch (const std::exception& e) {
        ReportScope(rt, e);
        return;
    }
    if (now < F(u64, rt, 0x618) || static_cast<i64>(now) < 0) ThrowClock();

    VecRaw due;    // vector<pair<u64 due, u64 id>>
    VecRaw ready;  // vector<u64 task id>
    RunGuard guard{rt};
    u64 n_due = 0, n_ready = 0, i = 0, j = 0, iter = 0, saved_j = 0;
    u64* rb = nullptr;

    // 1. due timers, in queue order
    {
        char* hdr = rt + 0x6a8;
        char* n = F(char*, rt, 0x6b8);
        F(u64, rt, 0x618) = now;
        while (n != hdr) {
            if (now < F(u64, n, 0x20)) break;
            if (due.e == due.cap) {
                DuePushRealloc(due, reinterpret_cast<Pair16*>(n + 0x20));
            } else {
                due.e += 16;
                *reinterpret_cast<Pair16*>(due.e - 16) = *reinterpret_cast<Pair16*>(n + 0x20);
            }
            n = static_cast<char*>(sub_140aec260(n));
        }
    }

    // 2. ready tasks; dead tasks are removed
    {
        char* hdr = rt + 0x6d8;
        char* n = F(char*, rt, 0x6e8);
        if (n == hdr) {
            n_ready = 0;
            rb = nullptr;
            goto L770;
        }
        while (n != hdr) {
            bool live = false;
            if (Alive(rt)) {
                u64 owner = F(u64, n, 0x38);
                if (Gate(rt) && OwnerChainOk(rt, owner)) live = true;
            }
            if (live) {
                if (F(u64, rt, 0x618) >= F(u64, n, 0x40)) {
                    if (ready.e == ready.cap) {
                        sub_1404e9450(&ready, n + 0x20);
                    } else {
                        *reinterpret_cast<u64*>(ready.e) = F(u64, n, 0x20);
                        ready.e += 8;
                    }
                }
                n = static_cast<char*>(sub_140aec260(n));
            } else {
                u64 id = F(u64, n, 0x20);
                n = static_cast<char*>(sub_140aec260(n));
                if (id != F(u64, rt, 0x700)) RemoveTask(rt, id);
            }
        }
        rb = reinterpret_cast<u64*>(ready.b);
        n_ready = static_cast<u64>(static_cast<i64>(ready.e - ready.b) >> 3);
        if (ready.e - ready.b > 0) {
            u64* end = reinterpret_cast<u64*>(ready.e);
            u64* ub = std::upper_bound(rb, end, F(u64, rt, 0x708));
            std::rotate(rb, ub, end);
        }
    }

L770:
    F(u8, rt, 0x639) = 1;
    F(u64, rt, 0x630) = F(u64, rt, 0x50);
    guard.armed = true;
    if (F(u64, rt, 0x60) == 0) goto FINISH;
    n_due = static_cast<u64>(static_cast<i64>(due.e - due.b) >> 4);
    if (n_due == 0) {
        i = 0;
        j = 0;
        iter = 1;
        saved_j = n_ready;
        if (n_ready != 0) goto TASK_SCAN;
        goto FINISH;
    }
    iter = 1;
    i = 0;
    j = 0;

TIMER_SCAN:
    for (;;) {
        if (TimerRunnable(rt, reinterpret_cast<Pair16*>(due.b)[i].b)) break;
        if (++i == n_due) break;
    }
    saved_j = n_ready;
    if (j >= n_ready) goto LEA2;

TASK_SCAN:
    for (;;) {
        u64 id = rb[j];
        char* hdr = rt + 0x6d8;
        char* root = F(char*, rt, 0x6e0);
        if (root != nullptr) {
            char* n = LowerBound(hdr, root, id);
            if (n != hdr && id >= F(u64, n, 0x20)) {
                bool live = false;
                if (Alive(rt)) {
                    u64 owner = F(u64, n, 0x38);
                    if (Gate(rt) && OwnerChainOk(rt, owner)) live = true;
                }
                if (live) goto LD5A;
                u64 key = F(u64, n, 0x20);
                if (key != F(u64, rt, 0x700)) RemoveTask(rt, key);
            }
        }
        if (++j == n_ready) break;
    }
    // L9E6
    if (i >= n_due) goto FINISH;

L9F1:
    ++F(u64, rt, 0x7a0);
    F(u8, rt, 0x711) = 1;

LA00: {
    Pair16 ent = reinterpret_cast<Pair16*>(due.b)[i];
    char* hdr = rt + 0x648;
    char* root = F(char*, rt, 0x650);
    char* n = hdr;
    if (root != nullptr) {
        n = LowerBound(hdr, root, ent.b);
        if (n != hdr && ent.b < F(u64, n, 0x20)) n = hdr;
    }
    F(u64, rt, 0x788) = F(u64, n, 0x58);
    F(i32, rt, 0x860) = F(i32, n, 0x28);
    Pair16 key = ent;
    sub_140932380(rt + 0x6a0, &key);
    char* e = static_cast<char*>(sub_140aec890(n, hdr));
    if (F(char*, e, 0x30) != e + 0x40) sub_140af1ff0(F(char*, e, 0x30), F(u64, e, 0x40) + 1);
    sub_140af1ff0(e, 0x68);
    --F(u64, rt, 0x668);
    StrView sv{5, GB_GP(const char, 0x140cd6816)};  // "timer"
    bool ok = sub_140935bd0(rt, reinterpret_cast<void*>(&sub_140931090), &sv);
    F(u64, rt, 0x788) = 0;
    if (!ok) goto FINISH;
    i32 ref = F(i32, rt, 0x860);
    if (ref >= 0) Unref(F(void*, rt, 0x5f0), ref);
    j = saved_j;
    ++i;
    if (iter >= F(u64, rt, 0x60)) goto FINISH;
    goto LE7B;
}

LD5A:
    if (i < n_due) {
        if (j < n_ready) goto LD70;
        saved_j = j;
        goto L9F1;
    }
    if (j >= n_ready) goto FINISH;

LD70: {
    u64 cnt = F(u64, rt, 0x7a0) + 1;
    if (i < n_due) {
        u8 t = F(u8, rt, 0x711);
        F(u64, rt, 0x7a0) = cnt;
        F(u8, rt, 0x711) = static_cast<u8>(t ^ 1);
        if (t == 0) {
            saved_j = j;
            goto LA00;
        }
    } else {
        F(u8, rt, 0x711) = 0;
        F(u64, rt, 0x7a0) = cnt;
    }
}
    {  // LD94: run task rb[j] (tasks.at(id))
        char* hdr = rt + 0x6d8;
        char* root = F(char*, rt, 0x6e0);
        if (root == nullptr) sub_140b99a80(GB_GP(const char, 0x140cd65f9));  // "map::at"
        u64 id = rb[j];
        char* n = LowerBound(hdr, root, id);
        if (n == hdr || id < F(u64, n, 0x20)) sub_140b99a80(GB_GP(const char, 0x140cd65f9));
        u64 owner = F(u64, n, 0x38);
        F(u8, rt, 0x710) = 0;
        F(u64, rt, 0x700) = id;
        F(u64, rt, 0x708) = id;
        F(u64, rt, 0x788) = owner;
        StrView sv{4, GB_GP(const char, 0x140cd608e)};  // "task"
        bool ok = sub_140935bd0(rt, reinterpret_cast<void*>(&sub_140910740), &sv);
        F(u64, rt, 0x700) = 0;
        F(u64, rt, 0x788) = 0;
        if (!ok) goto FINISH;
        if (F(u8, rt, 0x710) == 0 && id != 0) RemoveTask(rt, id);
        F(u8, rt, 0x710) = 0;
        ++j;
        if (iter >= F(u64, rt, 0x60)) goto FINISH;
    }

LE7B:
    ++iter;
    if (i < n_due) goto TIMER_SCAN;
    saved_j = n_ready;
    if (j < n_ready) goto TASK_SCAN;

LEA2:
    if (i >= n_due) goto FINISH;
    saved_j = j;
    goto L9F1;

FINISH:
    F(u64, rt, 0x788) = 0;
    F(u16, rt, 0x639) = 0;
    F(u64, rt, 0x700) = 0;
    F(u8, rt, 0x710) = 0;
    guard.armed = false;
}

// 0x14093a500: empty function (not hooked, see bottom)
void Nop_14093a500() {}

// 0x14093a510: deleting destructor of a 0x60-byte object with trivial members
void Delete60_14093a510(void* p) { sub_140af1ff0(p, 0x60); }

// 0x14093a520: destructor: vector<0xb0 record{5 strings}> at +0x48,
// vector<0x48 record{2 strings}> at +0x30, std::string at +0x10
void Destroy_14093a520(char* self) {
    auto dispose = [](char* s) {
        if (F(char*, s, 0) != s + 0x10) sub_140af1ff0(F(char*, s, 0), F(u64, s, 0x10) + 1);
    };
    {
        char* end = F(char*, self, 0x50);
        char* p = F(char*, self, 0x48);
        if (end != p) {
            do {
                dispose(p + 0x90);
                dispose(p + 0x60);
                dispose(p + 0x40);
                dispose(p + 0x20);
                dispose(p);
                p += 0xb0;
            } while (end != p);
            p = F(char*, self, 0x48);
        }
        if (p != nullptr) sub_140af1ff0(p, static_cast<u64>(F(char*, self, 0x58) - p));
    }
    {
        char* end = F(char*, self, 0x38);
        char* p = F(char*, self, 0x30);
        if (end != p) {
            do {
                dispose(p + 0x20);
                dispose(p);
                p += 0x48;
            } while (end != p);
            p = F(char*, self, 0x30);
        }
        if (p != nullptr) sub_140af1ff0(p, static_cast<u64>(F(char*, self, 0x40) - p));
    }
    dispose(self + 0x10);
}

// 0x14093a680: deleting destructor of a 0x60-byte object with trivial members
void Delete60_14093a680(void* p) { sub_140af1ff0(p, 0x60); }

// 0x14093a690: append a u16 little-endian length prefix and the bytes of
// {len, data} to a std::vector<u8> (push_back x2 + _M_range_insert at end)
void AppendLenPrefixed_14093a690(char* v, const u64* span) {
    u64 n = span[0];
    const u8* src = reinterpret_cast<const u8*>(span[1]);
    u32 w = static_cast<u16>(n);
    {
        u8* e = F(u8*, v, 0x8);
        if (e == F(u8*, v, 0x10)) {
            sub_14016d9a0(v, static_cast<u8>(n));
        } else {
            *e = static_cast<u8>(n);
            F(u8*, v, 0x8) = e + 1;
        }
    }
    w = static_cast<u32>(static_cast<i32>(w) >> 8);
    {
        u8* e = F(u8*, v, 0x8);
        if (e == F(u8*, v, 0x10)) {
            sub_14016d9a0(v, static_cast<u8>(w));
        } else {
            *e = static_cast<u8>(w);
            F(u8*, v, 0x8) = e + 1;
        }
    }
    if (n == 0) return;
    u8* eos = F(u8*, v, 0x10);
    u8* fin = F(u8*, v, 0x8);
    if (static_cast<u64>(eos - fin) >= n) {
        if (static_cast<i64>(n) > 0) {
            std::memcpy(fin, src, n);
            fin = F(u8*, v, 0x8);
        }
        F(u8*, v, 0x8) = fin + n;
        return;
    }
    u8* old = F(u8*, v, 0x0);
    u64 sz = static_cast<u64>(fin - old);
    if (0x7fffffffffffffffull - sz < n) sub_140b99a30(GB_GP(const char, 0x140cd6a80));  // "vector::_M_range_insert"
    u64 len = sz + (sz >= n ? sz : n);
    if (len > 0x7fffffffffffffffull) len = 0x7fffffffffffffffull;
    u8* p = static_cast<u8*>(sub_140af2030(len));
    for (u64 k = 0; old + k != fin; ++k) p[k] = old[k];
    u8* r = static_cast<u8*>(std::memcpy(p + sz, src, n));
    u8* nf = r + n;
    if (old != nullptr) sub_140af1ff0(old, static_cast<u64>(eos - old));
    F(u8*, v, 0x0) = p;
    F(u8*, v, 0x8) = nf;
    F(u8*, v, 0x10) = p + len;
}

#undef F

}  // namespace gt::testharness

GB_HOOK(0x140938f90, gt::testharness::LuaRuntime_Enter)
GB_HOOK(0x1409391d0, gt::testharness::LuaRuntime_Tick)
// 0x14093a500 not hooked: 1-byte entry, --check: only 2 bytes before the next function
GB_HOOK(0x14093a510, gt::testharness::Delete60_14093a510)
GB_HOOK(0x14093a520, gt::testharness::Destroy_14093a520)
GB_HOOK(0x14093a680, gt::testharness::Delete60_14093a680)
GB_HOOK(0x14093a690, gt::testharness::AppendLenPrefixed_14093a690)
