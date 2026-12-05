// Batch gt-0117 (index 116): 0x1401e84a0, world / tiles / rendering.
//
// Takes a context { world*, a1, a2 } (three qwords). First pass: collects a
// vector<Obj*> via 0x1401e5cb0(&vec, ctx[0]) and, for every element whose
// floats at +0x30/+0x34 are finite (|x| <= FLT_MAX, NaN skipped like the
// ucomiss/jb in the original), calls 0x1401c0dc0(ctx[2], ctx[0], obj+8,
// ctx[1], 1) unless a selected 248-byte entry (index ctx[0]+0xe8 into the
// vector at ctx[0]+0x68) is a 0x12c2 item whose decoded record (0x14075c3c0)
// matches obj+0x2c with a negative flag byte and ctx[0]+0x18c is set.
// Second pass: three std::function locals (libstdc++ layout) drive a loop
//   for (i = 0; i < n; ++i) if ((f2(i) | 0x10) == 0x7f) { f3(i); n = f1(); }
// with n starting at 512; then 0x140415020(ctx[2], ctx[0], ctx[1], 1, 0).
// Checked against the assembly (Hex-Rays had 20 warnings).
#include <cmath>
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void* sub_140af2030(std::uint64_t size);                  // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);          // operator delete(void*, size_t)
[[noreturn]] void sub_140b99cb0();                        // std::__throw_bad_function_call

void sub_1401e5cb0(void* out_vec, void* world);           // returns vector<Obj*> (sret)
void sub_14075c3c0(void* out_rec, void* entry);           // decodes a 248-byte entry (sret)
void sub_1401c0dc0(void* a, void* world, void* obj8, void* b, int flag);
std::uint64_t sub_140415020(void* a, void* world, void* b, int c, int d);

// std::function managers / invokers of the three locals
bool sub_14026a000(void* dst, const void* src, int op);
int sub_140269ff0(const void* any_data);
bool sub_14026a040(void* dst, const void* src, int op);
int sub_14026d5c0(const void* any_data, const int* i);
bool sub_14026b510(void* dst, const void* src, int op);
void sub_14026e860(const void* any_data, const int* i);
}

namespace gt::world {

namespace {

using Manager = bool (*)(void*, const void*, int);

struct FnHolder {                   // libstdc++ std::function, 32 bytes
    void* data[2];                  // _Any_data
    Manager manager;                // +0x10
    void* invoker;                  // +0x18
};
static_assert(sizeof(FnHolder) == 0x20);

struct FnGuard {
    FnHolder* f;
    ~FnGuard() {
        Manager m = f->manager;
        if (m != nullptr) m(f, f, 3);  // __destroy_functor
    }
};

struct PtrVec {                     // std::vector<void*>
    void** begin;
    void** end;
    void** cap;
};

struct VecGuard {
    PtrVec* v;
    ~VecGuard() {
        void** b = v->begin;
        if (b != nullptr)
            sub_140af1ff0(b, static_cast<std::uint64_t>(reinterpret_cast<char*>(v->cap) -
                                                       reinterpret_cast<char*>(b)));
    }
};

struct RawString {                  // std::__cxx11::string
    char* ptr;
    std::uint64_t len;
    union {
        char buf[16];
        std::uint64_t cap;
    };
};

// layout: result of 0x14075c3c0, 0x88 bytes (rsp+0x70 .. rsp+0xf8)
struct DecodedRecord {
    std::uint8_t unknown_00[9];
    std::int8_t flag_09;            // +0x09 (tested with js)
    std::uint8_t unknown_0a[2];
    std::int32_t value_0c;          // +0x0c
    RawString str_10;               // +0x10
    RawString str_30;               // +0x30
    RawString str_50;               // +0x50
    char* vec_begin;                // +0x70
    char* vec_end;                  // +0x78
    char* vec_cap;                  // +0x80
};
static_assert(offsetof(DecodedRecord, flag_09) == 0x09);
static_assert(offsetof(DecodedRecord, value_0c) == 0x0c);
static_assert(offsetof(DecodedRecord, str_10) == 0x10);
static_assert(offsetof(DecodedRecord, str_30) == 0x30);
static_assert(offsetof(DecodedRecord, str_50) == 0x50);
static_assert(offsetof(DecodedRecord, vec_begin) == 0x70);
static_assert(sizeof(DecodedRecord) == 0x88);

inline void DisposeString(RawString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->cap + 1);
}

template <class T>
inline T& F(void* p, std::uint64_t off) {
    return *reinterpret_cast<T*>(static_cast<char*>(p) + off);
}

}  // namespace

// 0x1401e84a0
std::uint64_t sub_1401e84a0(void** ctx) {
    {
        PtrVec objs;
        sub_1401e5cb0(&objs, ctx[0]);
        VecGuard g_objs{&objs};
        void** const end = objs.end;
        for (void** it = objs.begin; it != end; ++it) {
            void* obj = *it;
            if (!(std::fabs(F<float>(obj, 0x30)) <= 3.4028234663852886e38f)) continue;
            if (!(std::fabs(F<float>(obj, 0x34)) <= 3.4028234663852886e38f)) continue;

            void* world = ctx[0];
            std::int32_t index = F<std::int32_t>(world, 0xe8);
            if (index >= 0) {
                char* base = F<char*>(world, 0x68);
                std::uint64_t count =
                    static_cast<std::uint64_t>((F<char*>(world, 0x70) - base) >> 3) *
                    0xef7bdef7bdef7bdfull;
                std::uint64_t idx = static_cast<std::uint32_t>(index);
                if (idx < count) {
                    char* entry = base + idx * 0xf8;
                    if (F<std::uint8_t>(entry, 0xa0) != 0 || F<std::uint8_t>(entry, 0x1c) != 0) {
                        std::int32_t obj_value = F<std::int32_t>(obj, 0x2c);
                        std::uint16_t item_id = F<std::uint16_t>(entry, 0x14);
                        std::uint8_t enabled = F<std::uint8_t>(world, 0x18c);
                        DecodedRecord rec;
                        sub_14075c3c0(&rec, entry);
                        std::int8_t rec_flag = rec.flag_09;
                        std::int32_t rec_value = rec.value_0c;
                        if (rec.vec_begin != nullptr)
                            sub_140af1ff0(rec.vec_begin,
                                          static_cast<std::uint64_t>(rec.vec_cap - rec.vec_begin));
                        DisposeString(&rec.str_50);
                        DisposeString(&rec.str_30);
                        DisposeString(&rec.str_10);
                        if (enabled != 0 && item_id == 0x12c2 && obj_value == rec_value &&
                            rec_flag < 0)
                            continue;
                        world = ctx[0];
                    }
                }
            }
            sub_1401c0dc0(ctx[2], world, static_cast<char*>(obj) + 8, ctx[1], 1);
        }
    }

    void* world = ctx[0];
    void* b = ctx[1];
    void* a = ctx[2];
    {
        FnHolder f_count;               // rsp+0x70: int()
        f_count.data[0] = a;
        f_count.data[1] = nullptr;
        f_count.manager = &sub_14026a000;
        f_count.invoker = reinterpret_cast<void*>(&sub_140269ff0);
        FnGuard g_count{&f_count};
        FnHolder f_test;                // rsp+0x90: int(int)
        f_test.data[0] = a;
        f_test.data[1] = nullptr;
        f_test.manager = &sub_14026a040;
        f_test.invoker = reinterpret_cast<void*>(&sub_14026d5c0);
        FnGuard g_test{&f_test};
        FnHolder f_apply;               // rsp+0xb0: void(int), heap functor {a, world, b}
        f_apply.data[0] = nullptr;
        f_apply.data[1] = nullptr;
        f_apply.manager = nullptr;
        f_apply.invoker = nullptr;
        FnGuard g_apply{&f_apply};
        void** cap = static_cast<void**>(sub_140af2030(0x18));
        cap[2] = b;
        cap[0] = a;
        cap[1] = world;
        f_apply.data[0] = cap;
        f_apply.data[1] = nullptr;
        f_apply.manager = &sub_14026b510;
        f_apply.invoker = reinterpret_cast<void*>(&sub_14026e860);

        using CountFn = int (*)(const void*);
        using TestFn = int (*)(const void*, const int*);
        using ApplyFn = void (*)(const void*, const int*);

        std::int32_t n = 0x200;
        std::int32_t i = 0;
        for (;;) {
            int arg = i;
            if (f_test.manager == nullptr) sub_140b99cb0();
            if ((reinterpret_cast<TestFn>(f_test.invoker)(&f_test, &arg) | 0x10) != 0x7f) {
                ++i;
                if (i >= n) break;
                continue;
            }
            arg = i;
            if (f_apply.manager == nullptr) sub_140b99cb0();
            reinterpret_cast<ApplyFn>(f_apply.invoker)(&f_apply, &arg);
            if (f_count.manager == nullptr) sub_140b99cb0();
            n = reinterpret_cast<CountFn>(f_count.invoker)(&f_count);
            ++i;
            if (i >= n) break;
        }
        // g_apply, g_test, g_count destroy the functions in this order.
    }
    return sub_140415020(ctx[2], ctx[0], ctx[1], 1, 0);
}

}  // namespace gt::world

GB_HOOK(0x1401e84a0, gt::world::sub_1401e84a0)
