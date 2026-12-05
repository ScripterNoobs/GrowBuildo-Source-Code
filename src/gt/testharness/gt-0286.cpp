// Batch gt-0286 (index 285): functions at 0x140417e70..0x14041b170.
//
// 0x140417e70 is the "Native client battle entry" self-test (10.5 KB, 40 KB
// frame); it is deferred (see work/manifest/batch_285.json).  The rest are the
// helpers that self-test uses: a 6-slot std::function move routine, std::function
// managers of its lambdas, two event-counting lambda invokers, one view-state
// lambda and empty lambda bodies.  Translated from text/chunks/140417e70.asm.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// Original lambda managers that the move routine treats as "destroy is a no-op".
void sub_140805ad0();
void sub_140805b10();
void sub_140805b90();
void sub_140805bd0();
void sub_140805c10();
}

namespace gt::testharness {

namespace {

// libstdc++ std::function layout: _Any_data storage[16], _M_manager, _M_invoker.
struct FnSlot {
    std::uint64_t storage[2];
    void* manager;
    void* invoker;
};
static_assert(sizeof(FnSlot) == 0x20);

using ManagerFn = bool (*)(void* dest, void* src, int op);

// One slot of 0x14041a800: tmp = move(src); swap(tmp, dst); destroy(tmp).
// The manager is not called when it is `skip` (an inlined no-op destroy).
inline void MoveSlot(FnSlot* dst, FnSlot* src, void* skip) {
    void* invoker = src->invoker;
    void* manager = src->manager;
    FnSlot tmp;
    tmp.storage[0] = 0;
    tmp.storage[1] = 0;
    if (manager != nullptr) {
        tmp.storage[0] = src->storage[0];
        tmp.storage[1] = src->storage[1];
        src->manager = nullptr;
        src->invoker = nullptr;
    }
    std::uint64_t old0 = dst->storage[0];
    std::uint64_t old1 = dst->storage[1];
    dst->storage[0] = tmp.storage[0];
    dst->storage[1] = tmp.storage[1];
    void* old_manager = dst->manager;
    void* old_invoker = dst->invoker;
    tmp.storage[0] = old0;
    tmp.storage[1] = old1;
    dst->manager = manager;
    dst->invoker = invoker;
    tmp.manager = old_manager;
    tmp.invoker = old_invoker;
    if (old_manager != nullptr && old_manager != skip) {
        reinterpret_cast<ManagerFn>(old_manager)(&tmp, &tmp, 3);
    }
}

// std::function manager of an empty (stateless) lambda.
inline bool EmptyLambdaManager(void** dest, void* src, int op, const void* ti) {
    if (op == 0) {
        *dest = const_cast<void*>(ti);
    } else if (op == 1) {
        *dest = src;
    }
    return false;
}

// std::function manager of a locally stored, trivially copyable lambda of N
// 8-byte words: op 0 typeinfo, op 1 functor address, op 2 copy, op 3 no-op.
template <int N>
inline bool LocalLambdaManager(void** dest, void* src, int op, const void* ti) {
    if (op == 0) {
        *dest = const_cast<void*>(ti);
    } else if (op == 1) {
        *dest = src;
    } else if (op == 2) {
        std::memcpy(dest, src, N * 8);
    }
    return false;
}

}  // namespace

// 0x14041a800: move-assigns six consecutive std::function members (0x20 bytes
// each) from `src` into `dst`, destroying the previous targets of `dst`.
void MoveSixCallbacks(FnSlot* dst, FnSlot* src) {
    MoveSlot(&dst[0], &src[0], reinterpret_cast<void*>(&sub_140805ad0));
    MoveSlot(&dst[1], &src[1], reinterpret_cast<void*>(&sub_140805b10));
    MoveSlot(&dst[2], &src[2], nullptr);
    MoveSlot(&dst[3], &src[3], reinterpret_cast<void*>(&sub_140805b90));
    MoveSlot(&dst[4], &src[4], reinterpret_cast<void*>(&sub_140805bd0));
    MoveSlot(&dst[5], &src[5], reinterpret_cast<void*>(&sub_140805c10));
}

// 0x14041ab30 .. 0x14041ae90 (45 bytes each): managers of empty lambdas.
bool sub_14041ab30(void** d, void* s, int op) { return EmptyLambdaManager(d, s, op, GB_GP(void, 0x140c4e410)); }
bool sub_14041ab60(void** d, void* s, int op) { return EmptyLambdaManager(d, s, op, GB_GP(void, 0x140c4e400)); }
bool sub_14041ab90(void** d, void* s, int op) { return EmptyLambdaManager(d, s, op, GB_GP(void, 0x140c4e3f0)); }
bool sub_14041abc0(void** d, void* s, int op) { return EmptyLambdaManager(d, s, op, GB_GP(void, 0x140c4e3e0)); }
bool sub_14041abf0(void** d, void* s, int op) { return EmptyLambdaManager(d, s, op, GB_GP(void, 0x140c4e3d0)); }
bool sub_14041ac20(void** d, void* s, int op) { return EmptyLambdaManager(d, s, op, GB_GP(void, 0x140c4e390)); }
bool sub_14041ac50(void** d, void* s, int op) { return EmptyLambdaManager(d, s, op, GB_GP(void, 0x140c4e380)); }
bool sub_14041ac80(void** d, void* s, int op) { return EmptyLambdaManager(d, s, op, GB_GP(void, 0x140c4e370)); }
bool sub_14041acb0(void** d, void* s, int op) { return EmptyLambdaManager(d, s, op, GB_GP(void, 0x140c4e360)); }
bool sub_14041ace0(void** d, void* s, int op) { return EmptyLambdaManager(d, s, op, GB_GP(void, 0x140c4e350)); }
bool sub_14041ad10(void** d, void* s, int op) { return EmptyLambdaManager(d, s, op, GB_GP(void, 0x140c4e340)); }
bool sub_14041ad40(void** d, void* s, int op) { return EmptyLambdaManager(d, s, op, GB_GP(void, 0x140c4e330)); }
bool sub_14041ad70(void** d, void* s, int op) { return EmptyLambdaManager(d, s, op, GB_GP(void, 0x140c4e320)); }
bool sub_14041ada0(void** d, void* s, int op) { return EmptyLambdaManager(d, s, op, GB_GP(void, 0x140c4e310)); }
bool sub_14041add0(void** d, void* s, int op) { return EmptyLambdaManager(d, s, op, GB_GP(void, 0x140c4e300)); }
bool sub_14041ae00(void** d, void* s, int op) { return EmptyLambdaManager(d, s, op, GB_GP(void, 0x140c4e2f0)); }
bool sub_14041ae30(void** d, void* s, int op) { return EmptyLambdaManager(d, s, op, GB_GP(void, 0x140c4e2e0)); }
bool sub_14041ae60(void** d, void* s, int op) { return EmptyLambdaManager(d, s, op, GB_GP(void, 0x140c4e2d0)); }
bool sub_14041ae90(void** d, void* s, int op) { return EmptyLambdaManager(d, s, op, GB_GP(void, 0x140c4e2c0)); }

// 0x14041aec0: lambda body capturing a pointer to an owner object.  Sets
// +0x9c8 = 0, stores {f[+0x1aa0], f[+0x1aa4], a, a} at +0x9b8 (a = f[+0x1a80])
// and {(float)*p9a0 / a, (float)*p9b0 / a} at +0x9d0, where p9a0/p9b0 are the
// int pointers stored at 0x140d099a0 / 0x140d099b0.  Returns owner + 0x9b8.
void* sub_14041aec0(void** functor) {
    std::uint8_t* o = static_cast<std::uint8_t*>(functor[0]);
    int* p_b0 = GB_G(int*, 0x140d099b0);
    float a = GB_FIELD(float, o, 0x1a80);
    float f1aa4 = GB_FIELD(float, o, 0x1aa4);
    GB_FIELD(std::uint64_t, o, 0x9c8) = 0;
    std::uint8_t* r = o + 0x9b8;
    float f1aa0 = GB_FIELD(float, r, 0x10e8);
    int ib0 = *p_b0;
    int* p_a0 = GB_G(int*, 0x140d099a0);
    float out4[4] = {f1aa0, f1aa4, a, a};
    std::memcpy(r, out4, 16);
    int ia0 = *p_a0;
    float x = static_cast<float>(ia0) / a;
    float y = static_cast<float>(ib0) / a;
    GB_FIELD(float, r, 0x18) = x;
    GB_FIELD(float, r, 0x1c) = y;
    return r;
}

// 0x14041af40: manager of a lambda holding one pointer (typeinfo 0x140c4e430).
bool sub_14041af40(void** d, void* s, int op) { return LocalLambdaManager<1>(d, s, op, GB_GP(void, 0x140c4e430)); }

// 0x14041af80 .. 0x14041afc0 and 0x14041b110 .. 0x14041b170 are 1-byte `ret`
// lambda bodies; too small to patch (skipped, see the manifest).

// 0x14041afd0: lambda invoker counting events by id.  functor[0] = int[3]
// counters, functor[1] = owner (+0x1f08 is compared with *arg for id 0x45).
void sub_14041afd0(void** functor, const int* id, void* const* arg) {
    switch (*id) {
        case 0x1b:
            ++static_cast<int*>(functor[0])[0];
            break;
        case 0x32:
            ++static_cast<int*>(functor[0])[1];
            break;
        case 0x45: {
            void* v = *arg;
            if (v != nullptr && v != GB_FIELD(void*, functor[1], 0x1f08)) {
                ++static_cast<int*>(functor[0])[2];
            }
            break;
        }
        default:
            break;
    }
}

// 0x14041b020 / 0x14041b060 / 0x14041b0d0: managers of locally stored lambdas.
bool sub_14041b020(void** d, void* s, int op) { return LocalLambdaManager<2>(d, s, op, GB_GP(void, 0x140c4e3c0)); }
bool sub_14041b060(void** d, void* s, int op) { return LocalLambdaManager<1>(d, s, op, GB_GP(void, 0x140c4e3b0)); }
bool sub_14041b0d0(void** d, void* s, int op) { return LocalLambdaManager<2>(d, s, op, GB_GP(void, 0x140c4e3a0)); }

// 0x14041b0a0: lambda invoker: for id 0xe4 with *arg == owner[+0x1f08],
// increments the captured counter.  functor[0] = owner, functor[1] = int*.
void sub_14041b0a0(void** functor, const int* id, void* const* arg) {
    if (*id == 0xe4) {
        if (*arg == GB_FIELD(void*, functor[0], 0x1f08)) {
            ++*static_cast<int*>(functor[1]);
        }
    }
}


}  // namespace gt::testharness

GB_HOOK(0x14041a800, gt::testharness::MoveSixCallbacks)
GB_HOOK(0x14041ab30, gt::testharness::sub_14041ab30)
GB_HOOK(0x14041ab60, gt::testharness::sub_14041ab60)
GB_HOOK(0x14041ab90, gt::testharness::sub_14041ab90)
GB_HOOK(0x14041abc0, gt::testharness::sub_14041abc0)
GB_HOOK(0x14041abf0, gt::testharness::sub_14041abf0)
GB_HOOK(0x14041ac20, gt::testharness::sub_14041ac20)
GB_HOOK(0x14041ac50, gt::testharness::sub_14041ac50)
GB_HOOK(0x14041ac80, gt::testharness::sub_14041ac80)
GB_HOOK(0x14041acb0, gt::testharness::sub_14041acb0)
GB_HOOK(0x14041ace0, gt::testharness::sub_14041ace0)
GB_HOOK(0x14041ad10, gt::testharness::sub_14041ad10)
GB_HOOK(0x14041ad40, gt::testharness::sub_14041ad40)
GB_HOOK(0x14041ad70, gt::testharness::sub_14041ad70)
GB_HOOK(0x14041ada0, gt::testharness::sub_14041ada0)
GB_HOOK(0x14041add0, gt::testharness::sub_14041add0)
GB_HOOK(0x14041ae00, gt::testharness::sub_14041ae00)
GB_HOOK(0x14041ae30, gt::testharness::sub_14041ae30)
GB_HOOK(0x14041ae60, gt::testharness::sub_14041ae60)
GB_HOOK(0x14041ae90, gt::testharness::sub_14041ae90)
GB_HOOK(0x14041aec0, gt::testharness::sub_14041aec0)
GB_HOOK(0x14041af40, gt::testharness::sub_14041af40)
GB_HOOK(0x14041afd0, gt::testharness::sub_14041afd0)
GB_HOOK(0x14041b020, gt::testharness::sub_14041b020)
GB_HOOK(0x14041b060, gt::testharness::sub_14041b060)
GB_HOOK(0x14041b0a0, gt::testharness::sub_14041b0a0)
GB_HOOK(0x14041b0d0, gt::testharness::sub_14041b0d0)
