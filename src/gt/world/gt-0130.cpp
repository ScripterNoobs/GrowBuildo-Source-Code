// Batch gt-0130 (index 129): world part, 0x1402369c0.
// Translated from text/chunks/1402369c0.asm (re-read in full from
// out/cache/text.dis, Hex-Rays only as a hint).
//
// 0x1402369c0 handles game packet type 0x22 (NPC / net-object events): it
// builds eleven std::function objects (lambdas of the original, managers read
// from the .rdata constants at 0x140bf74c8.., invokers 0x14027e7d0..), then
// dispatches on the packet's sub type (byte 3) and action (byte 1).
// std::function (GCC layout): +0x00 storage, +0x10 manager, +0x18 invoker.
// Exception paths (bad_function_call, callee throws) destroy every function
// with a non-null manager in reverse address order, like the original landing
// pads; the 0x140790f70 / 0x1407907d0 pair is only closed on the normal path.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                // operator new(size_t)
[[noreturn]] void sub_140b99cb0();                      // std::__throw_bad_function_call
void sub_140075c40(void* str, const char* s, void* alloc);  // std::string(const char*, const allocator&)
void sub_140acf650(void* str);                          // std::string::_M_dispose / ~basic_string

// original code
std::uint32_t sub_14073e870(const void* p);             // packet field reader
void sub_140846770(std::uint32_t ok, const char* what); // owner-available requirement
void sub_140790f70(void* obj, std::uint32_t v);
void sub_1407907d0(void* obj);
void sub_1407ca810(void* avatar, std::uint32_t off, std::uint32_t value_bits);
std::uint32_t sub_1407ca770(void* avatar, std::uint32_t off);

// lambda invokers (stored into the std::function objects)
void sub_14027e7d0();
void sub_14027e820();
void sub_1402815d0();
void sub_140281b40();
void sub_14027e9c0();
void sub_14027f5e0();
void sub_14027eb00();
void sub_14027ea80();
void sub_140281ba0();
void sub_14027f4f0();
void sub_140280cc0();
}

namespace gt::world {

namespace {

template <class T>
inline T& F(const void* base, std::uintptr_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(base) + off);
}

using Manager = std::uint64_t (*)(void* dst, void* src, int op);
struct Fn {
    void* store[2];
    Manager mgr;
    void* inv;
};
static_assert(sizeof(Fn) == 0x20);

// Slot order = original stack order (0xd0 + 0x20*i); destroyed in reverse.
enum : int {
    kWorldReady = 0,   // 0xd0  bool()            capture {a2}
    kNpcList = 1,      // 0xf0  void*()           empty
    kNpcSpawn = 2,     // 0x110 void(...)         heap {a2, a3, a1}
    kNpcUpdate = 3,    // 0x130 void(...)         capture {a2}
    kNetObject = 4,    // 0x150 void*(const int&) capture {a1}
    kObjRect = 5,      // 0x170 rect(void*&)      capture {&ctx}
    kParticle = 6,     // 0x190 void(...)         heap {a2, a3, a1}
    kIsLocal = 7,      // 0x1b0 bool(void*&)      capture {a2, &key}
    kAvatarOf = 8,     // 0x1d0 void*(void*&)     empty
    kLocalExtra = 9,   // 0x1f0 void(void*&)      capture {a5, &ctx}
    kPlaySound = 10,   // 0x210 void(const int&, string&&) capture {&ctx, a1}
    kFnCount = 11
};

struct FnsGuard {
    Fn* f;
    bool armed = true;
    void DestroyAll() {
        for (int i = kFnCount - 1; i >= 0; --i)
            if (f[i].mgr != nullptr) f[i].mgr(&f[i], &f[i], 3);
    }
    ~FnsGuard() {
        if (armed) DestroyAll();
    }
};

inline char* AvatarState(char* av) {
    char* p = F<char*>(av, 0x1200);
    return p != nullptr ? p : av;
}

template <class Sig>
inline Sig* Inv(const Fn& f) {
    return reinterpret_cast<Sig*>(f.inv);
}

}  // namespace

void sub_1402369c0(char* self, char* a2, void* a3, char* a4, void* a5) {
    std::uint8_t ready = F<std::uint8_t>(a2, 0x18c);
    if (ready == 0) return;
    const std::uint8_t* pkt = F<const std::uint8_t*>(a4, 0x38);
    if (pkt[0] != 0x22) return;
    std::uint8_t type = pkt[3];
    if (type > 9) return;
    ++F<std::int32_t>(self, 0x288);
    if (type == 3 || type == 6) ++F<std::int32_t>(self, 0x28c);

    std::int32_t key = static_cast<std::int32_t>(sub_14073e870(pkt + 0x2c));
    struct Ctx {
        char* a2;
        std::int32_t* key;
    } ctx;

    Fn fn[kFnCount];
    for (int i = 0; i < kFnCount; ++i) {
        fn[i].store[0] = nullptr;
        fn[i].store[1] = nullptr;
        fn[i].mgr = nullptr;
        fn[i].inv = nullptr;
    }
    FnsGuard guard{fn};

    fn[kWorldReady].store[0] = a2;
    fn[kWorldReady].mgr = GB_G(Manager, 0x140bf74c8);
    fn[kWorldReady].inv = reinterpret_cast<void*>(&sub_14027e7d0);
    fn[kNpcList].mgr = GB_G(Manager, 0x140bf74d0);
    fn[kNpcList].inv = reinterpret_cast<void*>(&sub_14027e820);
    fn[kNpcUpdate].store[0] = a2;
    fn[kNpcUpdate].mgr = GB_G(Manager, 0x140bf74d8);
    fn[kNpcUpdate].inv = reinterpret_cast<void*>(&sub_1402815d0);

    void** h1 = static_cast<void**>(sub_140af2030(24));
    h1[0] = a2;
    h1[2] = self;
    h1[1] = a3;
    fn[kNpcSpawn].store[0] = h1;
    fn[kNpcSpawn].mgr = GB_G(Manager, 0x140bf74e0);
    fn[kNpcSpawn].inv = reinterpret_cast<void*>(&sub_140281b40);
    fn[kNetObject].store[0] = self;
    fn[kNetObject].mgr = GB_G(Manager, 0x140bf74e8);
    fn[kNetObject].inv = reinterpret_cast<void*>(&sub_14027e9c0);
    ctx.a2 = a2;
    ctx.key = &key;
    fn[kObjRect].store[0] = &ctx;
    fn[kObjRect].mgr = GB_G(Manager, 0x140bf74f8);
    fn[kObjRect].inv = reinterpret_cast<void*>(&sub_14027f5e0);
    fn[kIsLocal].store[0] = a2;
    fn[kIsLocal].store[1] = &key;
    fn[kIsLocal].mgr = GB_G(Manager, 0x140bf7500);
    fn[kIsLocal].inv = reinterpret_cast<void*>(&sub_14027eb00);
    fn[kAvatarOf].mgr = GB_G(Manager, 0x140bf74f0);
    fn[kAvatarOf].inv = reinterpret_cast<void*>(&sub_14027ea80);

    void** h2 = static_cast<void**>(sub_140af2030(24));
    h2[0] = a2;
    h2[2] = self;
    h2[1] = a3;
    fn[kParticle].store[0] = h2;
    fn[kParticle].mgr = GB_G(Manager, 0x140bf7508);
    fn[kParticle].inv = reinterpret_cast<void*>(&sub_140281ba0);
    fn[kLocalExtra].store[0] = a5;
    fn[kLocalExtra].store[1] = &ctx;
    fn[kLocalExtra].mgr = GB_G(Manager, 0x140bf7510);
    fn[kLocalExtra].inv = reinterpret_cast<void*>(&sub_14027f4f0);
    fn[kPlaySound].store[0] = &ctx;
    fn[kPlaySound].store[1] = self;
    fn[kPlaySound].mgr = GB_G(Manager, 0x140bf7518);
    fn[kPlaySound].inv = reinterpret_cast<void*>(&sub_140280cc0);

    // std::map<int, Obj*> at self+0x1b10 (header +0x1b18).
    char* header = self + 0x1b18;
    char* found = header;
    std::uint32_t ok = ready;
    if (type == 5) {
        char* x = F<char*>(self, 0x1b20);
        if (x != nullptr) {
            char* y = header;
            do {
                if (key > F<std::int32_t>(x, 0x20)) {
                    x = F<char*>(x, 0x18);
                } else {
                    y = x;
                    x = F<char*>(x, 0x10);
                }
            } while (x != nullptr);
            if (y != header && !(key < F<std::int32_t>(y, 0x20))) {
                found = y;
                sub_140790f70(F<void*>(y, 0x28), ready);
                ok = fn[kWorldReady].mgr != nullptr;
            }
        }
    }
    sub_140846770(ok & 0xff, GB_GP(const char, 0x140bf65b9));  // "world"
    if (fn[kWorldReady].mgr == nullptr) sub_140b99cb0();
    if (Inv<bool(Fn*)>(fn[kWorldReady])(&fn[kWorldReady])) {
        pkt = F<const std::uint8_t*>(a4, 0x38);
        std::uint8_t t = pkt[3];
        if (t <= 9) {
            std::uint8_t b2 = pkt[2];
            std::uint8_t act = pkt[1];
            if ((0x2deu >> t) & 1u) {
                sub_140846770(fn[kNpcList].mgr != nullptr && fn[kNpcSpawn].mgr != nullptr,
                              GB_GP(const char, 0x140bf65bf));  // "ClientNPCList"
                if (fn[kNpcList].mgr == nullptr) sub_140b99cb0();
                void* list = Inv<void*(Fn*)>(fn[kNpcList])(&fn[kNpcList]);
                const std::uint8_t* p = F<const std::uint8_t*>(a4, 0x38);
                std::uint32_t v28 = sub_14073e870(p + 0x28);
                std::uint32_t v30 = sub_14073e870(p + 0x30);
                std::uint32_t v2c = sub_14073e870(p + 0x2c);
                std::uint32_t pair98[2];
                pair98[0] = sub_14073e870(p + 0x20);
                pair98[1] = sub_14073e870(p + 0x24);
                std::uint32_t pairb0[2];
                pairb0[0] = sub_14073e870(p + 0x18);
                pairb0[1] = sub_14073e870(p + 0x1c);
                void* list_arg = list;
                std::uint8_t type_arg = t;
                std::uint8_t b2_arg = b2;
                std::uint32_t act_arg = 0;
                *reinterpret_cast<std::uint8_t*>(&act_arg) = act;
                std::uint32_t v84 = v2c;
                std::uint32_t v88 = v30;
                std::uint32_t v8c = v28;
                if (fn[kNpcSpawn].mgr == nullptr) sub_140b99cb0();
                Inv<void(Fn*, void**, std::uint8_t*, std::uint8_t*, std::uint32_t*, std::uint32_t*,
                         std::uint32_t*, std::uint32_t*, std::uint32_t*, std::uint32_t*)>(fn[kNpcSpawn])(
                    &fn[kNpcSpawn], &list_arg, &type_arg, &b2_arg, &act_arg, pairb0, pair98, &v84, &v88, &v8c);
            } else if (t == 0) {
                if (sub_14073e870(pkt + 0x34) != 0) {
                    sub_140846770(fn[kNpcList].mgr != nullptr && fn[kNpcUpdate].mgr != nullptr,
                                  GB_GP(const char, 0x140bf65bf));  // "ClientNPCList"
                    std::uint32_t zero = 0;
                    if (fn[kNpcList].mgr == nullptr) sub_140b99cb0();
                    void* list = Inv<void*(Fn*)>(fn[kNpcList])(&fn[kNpcList]);
                    if (fn[kNpcUpdate].mgr == nullptr) sub_140b99cb0();
                    Inv<void(Fn*, void**, void*, std::uint32_t*)>(fn[kNpcUpdate])(&fn[kNpcUpdate], &list,
                                                                                  a4 + 0x40, &zero);
                }
            } else if (t == 5) {
                sub_140846770(fn[kNetObject].mgr != nullptr && fn[kAvatarOf].mgr != nullptr,
                              GB_GP(const char, 0x140bf65cd));  // "NetObjectManager"
                std::int32_t id = static_cast<std::int32_t>(sub_14073e870(F<const std::uint8_t*>(a4, 0x38) + 0x2c));
                if (fn[kNetObject].mgr == nullptr) sub_140b99cb0();
                void* obj = Inv<void*(Fn*, std::int32_t*)>(fn[kNetObject])(&fn[kNetObject], &id);
                if (obj != nullptr) {
                    using AvatarOf = char*(Fn*, void**);
                    if (act == 2) {
                        void* o = obj;
                        if (fn[kAvatarOf].mgr == nullptr) sub_140b99cb0();
                        char* av = Inv<AvatarOf>(fn[kAvatarOf])(&fn[kAvatarOf], &o);
                        F<std::uint8_t>(AvatarState(av), 0xe24) = 0x17;
                        F<std::uint8_t>(AvatarState(av), 0xe61) = 0;
                        F<std::uint8_t>(AvatarState(av), 0xe62) = 0;
                        sub_1407ca810(av, 0xe48, 0);
                        sub_1407ca810(av, 0xe50, 0);
                        sub_1407ca810(av, 0xe54, 0);
                        sub_1407ca810(av, 0xe58, 0);
                        sub_1407ca810(av, 0xe2c, 0x3e800000u);
                    } else if (act == 3) {
                        void* o = obj;
                        if (fn[kAvatarOf].mgr == nullptr) sub_140b99cb0();
                        char* av = Inv<AvatarOf>(fn[kAvatarOf])(&fn[kAvatarOf], &o);
                        float f = static_cast<float>(static_cast<std::int32_t>(b2)) * GB_G(float, 0x140bf74c4);
                        std::uint32_t bits;
                        __builtin_memcpy(&bits, &f, 4);
                        sub_1407ca810(av, 0xed8, bits);
                    } else if (act == 1) {
                        sub_140846770(fn[kObjRect].mgr != nullptr && fn[kParticle].mgr != nullptr &&
                                          fn[kIsLocal].mgr != nullptr && fn[kLocalExtra].mgr != nullptr,
                                      GB_GP(const char, 0x140bf65de));  // "particle/local player"
                        void* o = obj;
                        if (fn[kObjRect].mgr == nullptr) sub_140b99cb0();
                        float rect[4];
                        Inv<void(float*, Fn*, void**)>(fn[kObjRect])(rect, &fn[kObjRect], &o);
                        float half = GB_G(float, 0x140bf74c0);
                        std::uint32_t id80 = 0xcc;
                        std::uint32_t v8c = 0;
                        std::uint32_t v90 = 0;
                        float y = rect[3] * half;
                        float x = half * rect[2];
                        std::uint32_t v98 = 0;
                        y = y + rect[1];
                        x = x + rect[0];
                        std::uint32_t vb0 = 0;
                        float v88 = y;
                        float v84 = x;
                        if (fn[kParticle].mgr == nullptr) sub_140b99cb0();
                        Inv<void(Fn*, std::uint32_t*, float*, float*, std::uint32_t*, std::uint32_t*,
                                 std::uint32_t*, std::uint32_t*)>(fn[kParticle])(&fn[kParticle], &id80, &v84, &v88,
                                                                                  &v8c, &v90, &v98, &vb0);
                        o = obj;
                        if (fn[kIsLocal].mgr == nullptr) sub_140b99cb0();
                        if (Inv<bool(Fn*, void**)>(fn[kIsLocal])(&fn[kIsLocal], &o)) {
                            o = obj;
                            if (fn[kAvatarOf].mgr == nullptr) sub_140b99cb0();
                            char* av = Inv<AvatarOf>(fn[kAvatarOf])(&fn[kAvatarOf], &o);
                            if (F<std::uint8_t>(AvatarState(av), 0xe24) == 0x14) {
                                o = obj;
                                if (fn[kLocalExtra].mgr == nullptr) sub_140b99cb0();
                                Inv<void(Fn*, void**)>(fn[kLocalExtra])(&fn[kLocalExtra], &o);
                            }
                        }
                    } else {
                        void* o = obj;
                        if (fn[kAvatarOf].mgr == nullptr) sub_140b99cb0();
                        char* av = Inv<AvatarOf>(fn[kAvatarOf])(&fn[kAvatarOf], &o);
                        sub_140846770(fn[kPlaySound].mgr != nullptr,
                                      GB_GP(const char, 0x140bf65f4));  // "NetAvatar::PlayPositioned"
                        F<std::uint8_t>(AvatarState(av), 0xe24) = 0x14;
                        F<std::uint8_t>(AvatarState(av), 0xe61) = b2;
                        F<std::uint8_t>(AvatarState(av), 0xe62) = 0;
                        sub_1407ca810(av, 0xe48, 0x3f800000u);
                        sub_1407ca810(av, 0xe50, 0x3f800000u);
                        sub_1407ca810(av, 0xe54, 0);
                        sub_1407ca810(av, 0xe58, 0);
                        sub_1407ca810(av, 0xe2c, 0x3e800000u);
                        std::uint32_t v = sub_1407ca770(av, 0x111c);
                        alignas(16) char str[32];
                        char alloc_dummy[8];
                        sub_140075c40(str, GB_GP(const char, 0x140bf660e), alloc_dummy);  // "audio/belch1.wav"
                        struct StrGuard {
                            char* s;
                            ~StrGuard() { sub_140acf650(s); }
                        } sg{str};
                        std::uint32_t varg = v;
                        if (fn[kPlaySound].mgr == nullptr) sub_140b99cb0();
                        Inv<void(Fn*, std::uint32_t*, void*)>(fn[kPlaySound])(&fn[kPlaySound], &varg, str);
                    }
                }
            }
        }
    }
    if (header != found) sub_1407907d0(F<void*>(found, 0x28));
    guard.armed = false;
    guard.DestroyAll();
}

}  // namespace gt::world

GB_HOOK(0x1402369c0, gt::world::sub_1402369c0)
