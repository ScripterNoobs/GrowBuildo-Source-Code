// Batch gt-0476 (index 475): 0x1407ea8c0 .. 0x1407ebdfc.
// Steam-event tile effects and the client pet-battle message dispatch of the
// rewritten client.  Everything goes through std::function "services"
// (GCC layout: storage +0x00, _M_manager +0x10, _M_invoker +0x18) fetched by
// name with the original accessors 0x1407ea3e0 ("Steam event service
// unavailable: <name>") and 0x1407eb300 ("Original pet battle <name> service
// unavailable"), both throwing std::invalid_argument.
// Translated from text/chunks/1407e42e0.asm (Hex-Rays dropped the float /
// int extra arguments of 0x1407ea4c0, which are restored here); jump tables
// 0x140cb6b04 (event types 14..25) and 0x140cb6c20 (pet battle types 4..13)
// were decoded from the image.
//
// Tile layout used (opaque, GB_FIELD): +0x00 u16 position (x low byte, y high
// byte), +0x14 u16 foreground id, +0x1a u16 flags, +0xe8 i32 effect timer,
// +0xf2 u16 flags + id + *(u16*)[0x140d055c0].
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime (original instances)
void* sub_140af2120(std::uint64_t size);                                    // __cxa_allocate_exception
void sub_140af2410(void* e);                                                // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* tinfo, void (*dtor)(void*));  // __cxa_throw
[[noreturn]] void sub_140b99cb0();                                          // std::__throw_bad_function_call
void sub_140aa9330(void* e, const char* what);   // exception ctor (typeinfo via 0x140d06a60)
void sub_140aa9490(void* e);                     // its destructor
void sub_140ac6080(void* e, const char* what);   // std::invalid_argument(const char*)
void sub_140ac60b0(void* e, const void* what);   // std::invalid_argument(const string&)
void sub_140ac61e0(void* e);                     // ~invalid_argument (typeinfo via 0x140d06aa0)
void sub_140075c40(void* str, const char* s, void* alloc);  // string(const char*, const allocator&)
void* sub_140ad0ee0(void* str, const char* s);              // string::append(const char*)
void sub_140ad27c0(void* dst, void* src);                   // string(string&&)
void sub_140acf650(void* str);                              // string::_M_dispose

// original code
void* sub_1407ea3e0(void* fn, const char* name);            // steam event service accessor
void* sub_1407eb300(void* fn, const char* name);            // pet battle service accessor (this batch)
void sub_1407ea8c0(void* svc, void* tile);                  // (this batch)
void sub_1407ea4c0(void* svc, void* tile, std::int32_t id, float f, std::uint32_t bits);
void sub_1407ea5d0(void* svc, void* tile, const char* sound);
void sub_1407ea750(void* svc, void* tile);
std::uint32_t sub_14073e870(void* p);                       // raw 32-bit value at p
std::int32_t sub_14073eba0(void* item, std::uint64_t field);
void sub_140791fe0(void* tile, std::uint32_t mask);
void sub_140791f90(void* tile, std::uint32_t mask);
void sub_140791fb0(void* tile);
void sub_1407946b0(void* tile, std::uint32_t ms, void* clock);
std::uint64_t sub_14079bf70(void* tile, std::uint32_t pos);
std::uint64_t sub_1407d56e0(void* tile, std::uint32_t pos);
std::uint32_t sub_140809a20(void* battle, std::uint32_t offset);
void sub_14080a880(void* battle, std::uint32_t offset, std::uint32_t value);
}

namespace gt::world {
namespace {

#define F(T, p, off) GB_FIELD(T, p, off)

inline void* Mgr(void* fn) { return F(void*, fn, 0x10); }

template <class R, class... A>
inline R Invoke(void* fn, A... a) {
    return reinterpret_cast<R (*)(void*, A...)>(F(void*, fn, 0x18))(fn, a...);
}

inline const char* S(std::uint64_t va) { return GB_GP(const char, va); }

struct ExcGuard {
    void* e;
    bool armed;
    ~ExcGuard() {
        if (armed) sub_140af2410(e);
    }
};

// std::string temporary built / destroyed through the original out-of-line members.
struct alignas(8) StrTmp {
    unsigned char raw[32];
    StrTmp(const char* s, void* alloc) { sub_140075c40(this, s, alloc); }
    explicit StrTmp(void* src) { sub_140ad27c0(this, src); }
    ~StrTmp() { sub_140acf650(this); }
    StrTmp(const StrTmp&) = delete;
    StrTmp& operator=(const StrTmp&) = delete;
};

[[noreturn]] void ThrowRecord(const char* what) {  // typeinfo [0x140d06a60]
    void* e = sub_140af2120(16);
    {
        ExcGuard g{e, true};
        sub_140aa9330(e, what);
        g.armed = false;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a60), &sub_140aa9490);
}

[[noreturn]] void ThrowInvalid(const char* what) {  // std::invalid_argument
    void* e = sub_140af2120(16);
    {
        ExcGuard g{e, true};
        sub_140ac6080(e, what);
        g.armed = false;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06aa0), &sub_140ac61e0);
}

inline std::uint16_t GlobalWord() { return *GB_G(std::uint16_t*, 0x140d055c0); }

// flags |= 0x40; +0xf2 = global + id + flags (16-bit), as inlined in 0x1407ea9c0.
inline void SetFlag40Inline(void* tile, std::uint16_t id) {
    std::uint32_t fl = static_cast<std::uint32_t>(F(std::uint16_t, tile, 0x1a)) | 0x40u;
    std::uint16_t v = static_cast<std::uint16_t>(GlobalWord() + id);
    F(std::uint16_t, tile, 0x1a) = static_cast<std::uint16_t>(fl);
    F(std::uint16_t, tile, 0xf2) = static_cast<std::uint16_t>(v + fl);
}

inline float Bits(std::uint32_t b) {
    float f;
    __builtin_memcpy(&f, &b, 4);
    return f;
}

// ucomiss/comiss/cvttss2si sequence with constants 0x140cb7ac4 / 0x140cb7ac8.
inline std::int32_t ClampToInt(float x) {
    if (x != x) return 0;
    if (x >= GB_G(const float, 0x140cb7ac4)) return 0x7fffffff;
    if (GB_G(const float, 0x140cb7ac8) >= x) return static_cast<std::int32_t>(0x80000000u);
    return static_cast<std::int32_t>(x);
}

}  // namespace

// 0x1407ea8c0: arm the effect timer of a tile from its item record field 0x6c.
void StartTileEffectTimer(char* svc, void* tile) {
    void* get_item = sub_1407ea3e0(svc + 0x40, S(0x140cb6a25));  // "getItem"
    std::uint16_t id = F(std::uint16_t, tile, 0x14);
    if (Mgr(get_item) == nullptr) sub_140b99cb0();
    void* item = Invoke<void*>(get_item, &id);
    if (item == nullptr) ThrowRecord(S(0x140cb6a30));  // "Steam event item record unavailable"
    void* clock = sub_1407ea3e0(svc + 0x60, S(0x140cb6a54));  // "clock"
    std::int32_t dur = sub_14073eba0(item, 0x6c);
    if (Mgr(clock) == nullptr) ThrowInvalid(S(0x140cb6a60));  // "Effect timer requires active game clock"
    std::int32_t now = Invoke<std::int32_t>(clock);
    F(std::int32_t, tile, 0xe8) = static_cast<std::int32_t>(static_cast<std::uint32_t>(dur) +
                                                            static_cast<std::uint32_t>(now));
}

// 0x1407ea9c0: apply one steam event (type byte at msg+3) to the tile at
// (msg+0x2c, msg+0x30).
void ApplySteamEvent(char* self, char* svc) {
    char* msg = F(char*, self, 0x38);
    std::uint8_t type = F(std::uint8_t, msg, 3);
    void* get_tile = sub_1407ea3e0(svc + 0x20, S(0x140cb6a88));  // "getTileSafe"
    msg = F(char*, self, 0x38);
    std::uint32_t y = sub_14073e870(msg + 0x30);
    std::uint32_t x = sub_14073e870(msg + 0x2c);
    if (Mgr(get_tile) == nullptr) sub_140b99cb0();
    char* tile = Invoke<char*>(get_tile, &x, &y);
    if (tile == nullptr) return;

    if (type <= 0x13 && ((0xd0001u >> type) & 1u)) {  // 0, 16, 18, 19
        std::uint8_t puff = 2;
        sub_1407ea8c0(svc, tile);
        sub_1407ea750(svc, tile);
        if (type != 0x13) puff = GB_GP(const std::uint8_t, 0x140cb7a90)[type];
        void* add_puff = sub_1407ea3e0(svc + 0xe0, S(0x140cb6a94));  // "addPuff"
        std::uint16_t pos = F(std::uint16_t, tile, 0);
        std::uint8_t puff_arg = puff;
        std::uint32_t px = pos & 0xffu;
        std::uint32_t py = pos >> 8;
        if (Mgr(add_puff) == nullptr) sub_140b99cb0();
        Invoke<void>(add_puff, &px, &py, &puff_arg);
        if (F(std::uint16_t, tile, 0x14) != 0xde6) return;
        std::uint32_t p = F(std::uint16_t, tile, 0);
        std::uint64_t a = sub_14079bf70(tile, p);
        std::uint64_t b = sub_1407d56e0(tile, p);
        void* add_particle = sub_1407ea3e0(svc + 0xa0, S(0x140cb6a0a));  // "addParticle"
        std::uint32_t id = 0xa2;
        std::uint32_t ax = static_cast<std::uint32_t>(a);
        std::uint32_t by = static_cast<std::uint32_t>(b >> 32);
        std::uint32_t c270 = 0x43870000u;
        std::uint32_t z0 = 0, z1 = 0, z2 = 0;
        if (Mgr(add_particle) == nullptr) sub_140b99cb0();
        Invoke<void>(add_particle, &id, &ax, &by, &c270, &z0, &z1, &z2);
        return;
    }
    if (type <= 0x13) {
        std::uint32_t t = type;
        if (t - 1 <= 1) {  // 1, 2
            if (F(std::uint16_t, tile, 0x14) != 0xcd0) return;
            sub_1407ea750(svc, tile);
            if (t == 1)
                sub_140791fe0(tile, 0x20);
            else
                sub_140791f90(tile, 0x20);
            SetFlag40Inline(tile, F(std::uint16_t, tile, 0x14));
            void* clock = sub_1407ea3e0(svc + 0x60, S(0x140cb6a54));
            sub_1407946b0(tile, 0xbb8, clock);
            return;
        }
        if (t == 3) {
            if (F(std::uint16_t, tile, 0x14) != 0xcd4) return;
            sub_1407ea8c0(svc, tile);
            SetFlag40Inline(tile, F(std::uint16_t, tile, 0x14));
            sub_1407ea750(svc, tile);
            float f = 0.0f;
            if (F(std::uint8_t, tile, 0x1a) & 0x20) f = GB_G(const float, 0x140cb7abc);
            sub_1407ea4c0(svc, tile, 0xa2, f, 0);
            return;
        }
        if (t - 4 <= 1) {  // 4, 5
            if (F(std::uint16_t, tile, 0x14) != 0xcd6) return;
            if (t == 4) {
                std::uint16_t g = GlobalWord();
                std::uint32_t fl = static_cast<std::uint32_t>(F(std::uint16_t, tile, 0x1a)) | 0x40u;
                F(std::uint16_t, tile, 0x1a) = static_cast<std::uint16_t>(fl);
                F(std::uint16_t, tile, 0xf2) = static_cast<std::uint16_t>(fl + g + 0xcd6u);
            } else {
                sub_140791fe0(tile, 0x40);
            }
            sub_1407ea4c0(svc, tile, 0xa2, 0.0f, 0x3f800000u);
            sub_1407ea750(svc, tile);
            return;
        }
        if (t == 0x11) {
            void* kill = sub_1407ea3e0(svc + 0x100, S(0x140cb6a9c));  // "killPuff"
            char* tp = tile;
            if (Mgr(kill) == nullptr) sub_140b99cb0();
            Invoke<void>(kill, &tp);
            return;
        }
        if (static_cast<std::uint8_t>(type - 6) <= 3) {
            std::uint32_t k = t - 6;
            sub_140791fe0(tile, 0x220);
            std::uint32_t m = static_cast<std::uint16_t>(((((k << 9) & 0x200u) | 0x40u) + ((k << 4) & 0xffffffe0u)));
            sub_140791f90(tile, m);
            return;
        }
        if (static_cast<std::uint8_t>(type - 10) <= 3) {
            std::uint32_t k = t - 10;
            sub_140791fe0(tile, 0x220);
            std::uint32_t m = static_cast<std::uint16_t>(((((k << 9) & 0x200u) | 0x40u) + ((k << 4) & 0xffffffe0u)));
            sub_140791f90(tile, m);
            sub_1407ea750(svc, tile);
            return;
        }
    }
    switch (type) {
        case 14: {
            if (F(std::uint16_t, tile, 0x14) != 0xdaa) return;
            sub_140791fb0(tile);
            void* clock = sub_1407ea3e0(svc + 0x60, S(0x140cb6a54));
            sub_1407946b0(tile, 1000, clock);
            return;
        }
        case 15:
            if (F(std::uint16_t, tile, 0x14) != 0xdaa) return;
            sub_140791fe0(tile, 0x40);
            sub_1407ea750(svc, tile);
            sub_1407ea4c0(svc, tile, 0xa2, GB_G(const float, 0x140cb7ac0), 0);
            return;
        case 20:
        case 21: {
            if (F(std::uint16_t, tile, 0x14) != 0xe8c) return;
            std::int32_t n = 10;
            void* clock = sub_1407ea3e0(svc + 0x60, S(0x140cb6a54));
            sub_1407946b0(tile, 1000, clock);
            sub_1407ea5d0(svc, tile, S(0x140cb6aa5));  // "audio/spell1.wav"
            do {
                std::uint32_t p = F(std::uint16_t, tile, 0);
                std::uint64_t a = sub_14079bf70(tile, p);
                std::uint64_t b = sub_14079bf70(tile, p);
                void* rnd = sub_1407ea3e0(svc + 0xc0, S(0x140cb6ab6));  // "randomRangeFloat"
                std::uint32_t lo0 = 0;
                std::uint32_t hi0 = 0x43b40000u;  // 360.0f
                if (Mgr(rnd) == nullptr) sub_140b99cb0();
                float r0 = Invoke<float>(rnd, &lo0, &hi0);
                std::uint32_t lo1 = 0x41800000u;  // 16.0f
                std::uint32_t hi1 = 0x42400000u;  // 48.0f
                if (F(void*, svc, 0xd0) == nullptr) sub_140b99cb0();
                float r1 = reinterpret_cast<float (*)(void*, void*, void*)>(F(void*, svc, 0xd8))(svc + 0xc0, &lo1,
                                                                                                 &hi1);
                void* add_particle = sub_1407ea3e0(svc + 0xa0, S(0x140cb6a0a));  // "addParticle"
                std::uint32_t id = 0x9a;
                std::uint32_t ax = static_cast<std::uint32_t>(a);
                std::uint32_t by = static_cast<std::uint32_t>(b >> 32);
                std::uint32_t z0 = 0, z1 = 0;
                float f0 = r0;
                float f1 = r1;
                if (Mgr(add_particle) == nullptr) sub_140b99cb0();
                Invoke<void>(add_particle, &id, &ax, &by, &f0, &f1, &z0, &z1);
            } while (--n != 0);
            return;
        }
        case 22: {
            if (F(std::uint16_t, tile, 0x14) != 0xe8c) return;
            void* set_tile = sub_1407ea3e0(svc + 0x120, S(0x140cb6ac7));  // "setTile"
            std::uint8_t b0 = 0;
            std::uint16_t fg = 0xe8e;
            std::uint16_t bg = 0;
            if (Mgr(set_tile) == nullptr) sub_140b99cb0();
            Invoke<void>(set_tile, tile, &fg, &bg, &b0);
            sub_1407ea5d0(svc, tile, S(0x140cb6acf));  // "audio/bigboom.wav"
            sub_1407ea4c0(svc, tile, 0x61, 0.0f, 0x4568c000u);
            return;
        }
        case 23: {
            if (F(std::uint16_t, tile, 0x14) != 0xeba) return;
            sub_140791fb0(tile);
            void* clock = sub_1407ea3e0(svc + 0x60, S(0x140cb6a54));
            sub_1407946b0(tile, 10000, clock);
            return;
        }
        case 24: {
            if (F(std::uint16_t, tile, 0x14) != 0xebc) return;
            sub_140791fb0(tile);
            void* clock = sub_1407ea3e0(svc + 0x60, S(0x140cb6a54));
            sub_1407946b0(tile, 500, clock);
            sub_1407ea5d0(svc, tile, S(0x140cb6ae1));  // "audio/hiss3.wav"
            return;
        }
        case 25: {
            if (F(std::uint16_t, tile, 0x14) != 0xebc) return;
            sub_140791fe0(tile, 0x40);
            void* clock = sub_1407ea3e0(svc + 0x60, S(0x140cb6a54));
            sub_1407946b0(tile, 500, clock);
            sub_1407ea5d0(svc, tile, S(0x140cb6af1));  // "audio/hiss4.wav"
            return;
        }
        default:
            return;
    }
}

// 0x1407eb230: battle-word base offset of a pet battle player (0 or 0x16c4).
std::uint64_t PetBattlePlayerBase(std::uint32_t player) {
    if (player > 1) ThrowRecord(S(0x140cb69cf));  // "pet battle player index"
    return static_cast<std::uint32_t>(0u - player) & 0x16c4u;
}

// 0x1407eb2a0: find the 0x8058-byte record with id == key in a std::deque
// (start cur/last/node at +0x10/+0x20/+0x28, finish cur at +0x30).
char* PetBattleDequeFind(char* dq, std::int32_t key) {
    char* cur = F(char*, dq, 0x10);
    char* fin = F(char*, dq, 0x30);
    if (fin == cur) return nullptr;
    char* last = F(char*, dq, 0x20);
    char** node = F(char**, dq, 0x28);
    for (;;) {
        if (F(std::int32_t, cur, 8) == key) return cur;
        cur += 0x8058;
        if (cur == last) {
            cur = node[1];
            if (fin == cur) return nullptr;
            ++node;
            last = cur + 0x8058;
        } else if (fin == cur) {
            return nullptr;
        }
    }
}

// 0x1407eb300: pet battle service accessor.
void* PetBattleService(void* fn, const char* name) {
    if (Mgr(fn) != nullptr) return fn;
    void* e = sub_140af2120(16);
    {
        ExcGuard g{e, true};
        {
            unsigned char alloc;
            StrTmp s1(S(0x140cb6b34), &alloc);  // "Original pet battle "
            StrTmp s2(sub_140ad0ee0(&s1, name));
            StrTmp s3(sub_140ad0ee0(&s2, S(0x140cb6b49)));  // " service unavailable"
            sub_140ac60b0(e, &s3);
        }
        g.armed = false;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06aa0), &sub_140ac61e0);
}

// 0x1407eb430: dispatch one client pet battle message.
void HandlePetBattleMessage(char* svc, char* msg, std::uint64_t ctx) {
    std::int32_t net_id = static_cast<std::int32_t>(sub_14073e870(msg + 0x2c));
    std::uint8_t type = F(std::uint8_t, msg, 3);
    void* get_battle = sub_1407eb300(svc + 0x20, S(0x140cb6b5e));  // "GetClientPetBattleByID"
    std::int32_t a_net = net_id;
    if (Mgr(get_battle) == nullptr) sub_140b99cb0();
    std::uint8_t* battle = Invoke<std::uint8_t*>(get_battle, &a_net);
    void* world = sub_1407eb300(svc, S(0x140cb6b75));  // "GameLogic world"
    if (Mgr(world) == nullptr) sub_140b99cb0();
    std::uint8_t ok = Invoke<std::uint8_t>(world);
    if (ok != 1 || type > 0xd) return;
    std::uint32_t v4 = sub_14073e870(msg + 4);

    bool obj_path = false;
    bool init_path = false;
    if (battle == nullptr) {
        if (type == 1)
            init_path = true;
        else if (type == 0)
            obj_path = true;
        else
            return;
    } else if (type == 2) {
        void* cancel = sub_1407eb300(svc + 0xc0, S(0x140cb6bcd));  // "Cancel"
        if (Mgr(cancel) == nullptr) sub_140b99cb0();
        Invoke<void>(cancel, battle);
        return;
    } else if (type < 2) {
        if (type == 0)
            obj_path = true;
        else
            init_path = true;
    }

    if (init_path) {
        if (sub_14073e870(msg + 0x34) == 0) return;
        void* init = sub_1407eb300(svc + 0xa0, S(0x140cb6bb8));  // "ClientPetBattle_Init"
        std::uint64_t v34 = sub_14073e870(msg + 0x34);
        std::int32_t a_id = net_id;
        std::uint64_t a_ctx = ctx;
        if (Mgr(init) == nullptr) sub_140b99cb0();
        Invoke<void>(init, &a_id, &a_ctx, &v34);
        return;
    }
    if (obj_path) {
        void* get_obj = sub_1407eb300(svc + 0x40, S(0x140cb6b85));  // "GetObjectByNetID"
        std::uint32_t a4 = v4;
        if (Mgr(get_obj) == nullptr) sub_140b99cb0();
        std::int32_t obj = Invoke<std::int32_t>(get_obj, &a4);
        if (obj == 0) return;
        void* word = sub_1407eb300(svc + 0x60, S(0x140cb6b96));  // "NetAvatar word"
        std::uint32_t v30 = sub_14073e870(msg + 0x30);
        std::int32_t o1 = obj;
        std::uint32_t k = 0x13a8;
        std::uint32_t v = v30;
        if (Mgr(word) == nullptr) sub_140b99cb0();
        Invoke<void>(word, &o1, &k, &v);
        void* cloth = sub_1407eb300(svc + 0x80, S(0x140cb6ba5));  // "OnClothingModified"
        std::int32_t o2 = obj;
        if (Mgr(cloth) == nullptr) sub_140b99cb0();
        Invoke<void>(cloth, &o2);
        return;
    }

    // type 3..13 with a battle
    if (type == 10 || battle[0] == 0) return;
    std::uint32_t v8 = sub_14073e870(msg + 8);
    std::uint32_t v14 = sub_14073e870(msg + 0x14);
    std::uint32_t v30 = sub_14073e870(msg + 0x30);
    switch (type) {
        case 4:
        case 13: {
            void* fn = sub_1407eb300(svc + 0x100, S(0x140cb6bdb));  // "UsePower"
            std::uint32_t flag = (type == 13);
            std::int32_t amt = ClampToInt(Bits(sub_14073e870(msg + 0x28)));
            std::uint32_t p4 = v4, p8 = v8, p30 = v30, p14 = v14;
            std::int32_t pa = amt;
            std::uint32_t pf = flag;
            if (Mgr(fn) == nullptr) sub_140b99cb0();
            Invoke<void>(fn, battle, &p4, &p8, &p30, &p14, &pa, &pf);
            return;
        }
        case 5:
            if (v30 == 1) {
                void* fn = sub_1407eb300(svc + 0x120, S(0x140cb6bf1));  // "AddStatus"
                std::int32_t amt = ClampToInt(F(float, msg, 0x28));
                std::uint32_t p4 = v4, p8 = v8, p14 = v14;
                std::int32_t pa = amt;
                if (Mgr(fn) == nullptr) sub_140b99cb0();
                Invoke<void>(fn, battle, &p4, &p8, &p14, &pa);
            } else {
                void* fn = sub_1407eb300(svc + 0x140, S(0x140cb6be4));  // "RemoveStatus"
                std::uint32_t p4 = v4, p8 = v8;
                if (Mgr(fn) == nullptr) sub_140b99cb0();
                Invoke<void>(fn, battle, &p4, &p8);
            }
            return;
        case 6:
        case 8: {
            void* fn = sub_1407eb300(svc + 0x160, S(0x140cb6bfb));  // "DoDamage"
            std::int32_t amt = ClampToInt(Bits(sub_14073e870(msg + 0x28)));
            std::uint32_t p4 = v4, p30 = v30, p14 = v14;
            std::uint32_t pf = (type == 8);
            std::int32_t pa = amt;
            if (Mgr(fn) == nullptr) sub_140b99cb0();
            Invoke<void>(fn, battle, &p4, &p30, &p14, &pf, &pa);
            return;
        }
        case 7:
        case 9: {
            void* fn = sub_1407eb300(svc + 0x180, S(0x140cb6c04));  // "DoHeal"
            std::uint32_t pf = (type == 9);
            std::uint32_t p4 = v4, p30 = v30, p14 = v14;
            if (Mgr(fn) == nullptr) sub_140b99cb0();
            Invoke<void>(fn, battle, &p4, &p30, &p14, &pf);
            return;
        }
        case 11: {
            void* fn = sub_1407eb300(svc + 0x1a0, S(0x140cb6c0b));  // "SetWeather"
            std::uint32_t p30 = v30, p14 = v14;
            if (Mgr(fn) == nullptr) sub_140b99cb0();
            Invoke<void>(fn, battle, &p30, &p14);
            return;
        }
        case 12: {
            void* fn = sub_1407eb300(svc + 0x1c0, S(0x140cb6c16));  // "SpecialFX"
            std::uint32_t raw = sub_14073e870(msg + 0x28);
            std::uint32_t p30 = v30, p4 = v4, p8 = v8, p14 = v14, pr = raw;
            if (Mgr(fn) == nullptr) sub_140b99cb0();
            Invoke<void>(fn, battle, &p30, &p4, &p8, &p14, &pr);
            return;
        }
        default: {  // 3 (and 10, unreachable)
            void* fn = sub_1407eb300(svc + 0xe0, S(0x140cb6bd4));  // "DoSwap"
            std::int32_t amt = ClampToInt(Bits(sub_14073e870(msg + 0x28)));
            std::uint32_t p4 = v4, p30 = v30, p14 = v14;
            std::int32_t pa = amt;
            if (Mgr(fn) == nullptr) sub_140b99cb0();
            Invoke<void>(fn, battle, &p4, &p30, &p14, &pa);
            return;
        }
    }
}

// 0x1407ebc10: std::function invoker (lambda capturing the service bundle):
// sets a pet battle word and spawns a particle at the pet.
std::uint64_t PetBattleSetPetWordFx(char** any_data, std::uint8_t* battle, std::uint32_t* player,
                                    std::int32_t* amount, std::uint32_t* value, std::uint32_t* pet) {
    std::uint32_t pl = *player;
    if (pl > 1 || battle[0] == 0) return pl;
    std::int32_t amt = *amount;
    char* svc = *any_data;
    std::uint32_t val = *value;
    std::uint32_t pi = *pet;
    if (pi > 1) ThrowRecord(S(0x140cb6c48));  // "pet battle pet index"
    std::uint32_t base = ((0u - pl) & 0x16c4u) + ((0u - pi) & 0x260u);
    if (static_cast<std::int32_t>(sub_140809a20(battle, base + 0x30)) <= 0) sub_14080a880(battle, base + 0x9c, 2);
    sub_14080a880(battle, base + 0x30, val);
    void* get_wr = sub_1407eb300(svc, S(0x140cb6c5d));  // "GetWorldRenderer"
    if (Mgr(get_wr) == nullptr) sub_140b99cb0();
    std::uint32_t wr = Invoke<std::uint32_t>(get_wr);
    std::uint32_t y = sub_140809a20(battle, base + 0x48);
    void* add = sub_1407eb300(svc + 0x20, S(0x140cb6c6e));  // "ParticleSystem::Add"
    std::uint32_t x = sub_140809a20(battle, base + 0x44);
    std::uint32_t a_wr = wr;
    std::uint32_t a_id = 0xac;
    float a_y = Bits(y) - GB_G(const float, 0x140cb7ab8);
    std::uint32_t a_x = x;
    std::uint32_t a_c = 0x4e4bfcc8u;
    std::uint32_t z0 = 0, z1 = 0;
    float a_amt = static_cast<float>(amt);
    if (Mgr(add) == nullptr) sub_140b99cb0();
    return Invoke<std::uint64_t>(add, &a_wr, &a_id, &a_x, &a_y, &a_c, &a_amt, &z0, &z1);
}

}  // namespace gt::world

GB_HOOK(0x1407ea8c0, gt::world::StartTileEffectTimer)
GB_HOOK(0x1407ea9c0, gt::world::ApplySteamEvent)
GB_HOOK(0x1407eb230, gt::world::PetBattlePlayerBase)
GB_HOOK(0x1407eb2a0, gt::world::PetBattleDequeFind)
GB_HOOK(0x1407eb300, gt::world::PetBattleService)
GB_HOOK(0x1407eb430, gt::world::HandlePetBattleMessage)
GB_HOOK(0x1407ebc10, gt::world::PetBattleSetPetWordFx)
