// Batch gt-0013 (work/batches.json index 12): native self-test / verification
// harness lambdas and helpers around 0x14003a270..0x140043eb0.
//
// All objects touched here are large opaque gt-app objects (the client/game
// root, offsets up to 0x11578) reached through lambda closures, so fields are
// accessed with GB_FIELD at the observed offsets.  std::map<int, ...> lookups
// are the inlined _Rb_tree::find of libstdc++ (node: left +0x10, right +0x18,
// key +0x20, mapped value from +0x24/+0x28).
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <new>
#include <string>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// variadic log (printf-like), returns int
int sub_1405c0d60(const char* fmt, ...);
// std::__throw_out_of_range(const char*)
[[noreturn]] void sub_140b99a80(const char* what);
// std::__throw_out_of_range_fmt(const char*, ...)
[[noreturn]] void sub_140b99ad0(const char* fmt, ...);
// input/touch event injection: (phase, x, y, finger)
std::uint64_t sub_1405d3270(int phase, float x, float y, int finger);
void sub_14006ca50(void* game);
int sub_14073eba0(void* item, int prop);
int sub_1407c8100(void* p, int prop);
void* sub_140793310(void* items, int id);
int sub_14077cc00(void* p, unsigned int id);
// self-test PASS/FAIL logger (printf-like)
void sub_140305160(const char* fmt, ...);
void sub_14006c980(void* game);
void sub_14006c810(void* game);
void sub_14006c750(void* game, int id);
void* sub_1401a7970(void* out24, void* p, int id);
// std::__cxx11::string::_M_construct<true>(const char*, size_t)
void sub_1400883a0(void* str, const char* p, std::uint64_t n);
// std::__cxx11::string::_M_create(size_t&, size_t)
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);
void sub_140157260(void* p, unsigned int id, void* key, void* zero12, void* strings3);
// std::vector<int>::_M_realloc_append(const int&)
void sub_14009cc70(void* vec, const int* value);
void* sub_1402078e0(void* out12, void* p, int id);
void sub_140072850(void* game, int id);
float* sub_1400786b0(void* p, int id);
// returns the float stat bits in eax
std::uint32_t sub_1407ca770(void* p, int id);
void sub_1402ce540(void* p);
void sub_1402ce470(void* p);
void sub_14006c8d0(void* game);
void* sub_140207a20(void* out16, void* p, int id);
void* sub_140207bb0(void* out16, void* p, int id);
// returns a std::string by hidden pointer
void* sub_140741100(void* out_str, void* item);
// std::string::compare(pos, n1, s, n2) (isra: this as data/size)
int sub_140087f20(const char* data, std::uint64_t size, std::uint64_t pos, std::uint64_t n1, const char* s, std::uint64_t n2);
void* sub_140008d50();
unsigned int sub_1405ccfa0(unsigned int flag);
// render object destructor / default constructor (0x350-byte object)
void sub_1400370c0(void* obj);
void sub_140038760(void* obj);
// std::__cxx11::string::_M_dispose()
void sub_140acf650(void* str);
// std::__cxx11::string(const char*, const allocator&)
void sub_140075c40(void* str, const char* s, void* alloc);
void sub_14073e880(void* p, unsigned int v);
std::uint8_t sub_14073eb40(void* item, std::uint64_t idx);
// std::__cxx11::string::find(const char*, size_t, size_t) const
std::uint64_t sub_140a3ac60(const void* str, const char* s, std::uint64_t pos, std::uint64_t n);
}

namespace gt::testharness {
namespace {

// libstdc++ __cxx11::basic_string<char> layout (GCC 16), used to build a
// string exactly like the original's inlined constructor code.
struct RawStr {
    char* p;
    std::uint64_t len;
    union {
        char buf[16];
        std::uint64_t cap;
    };
};
static_assert(sizeof(RawStr) == sizeof(std::string), "std::string layout");

// Inlined std::string(const char*) of the original: strlen, _M_create when
// longer than 15, single-byte store or memcpy, terminator.
inline void ConstructFromCStr(std::string* s, const char* src) {
    RawStr* r = reinterpret_cast<RawStr*>(s);
    std::uint64_t n = std::strlen(src);
    std::uint64_t len = n;
    char* dst;
    if (n > 15) {
        r->p = sub_140ad2550(r, &len, 0);
        r->cap = len;
        std::memcpy(r->p, src, n);
        dst = r->p;
    } else {
        dst = r->buf;
        if (n == 1) {
            r->buf[0] = *src;
        } else if (n != 0) {
            std::memcpy(r->buf, src, n);
        }
    }
    dst[len] = 0;
    r->len = len;
}

// _Rb_tree<int,...>::find on the tree whose header is at `hdr`; nullptr == end().
inline char* MapFindInt(void* hdr, int key) {
    char* end = static_cast<char*>(hdr);
    char* n = GB_FIELD(char*, end, 0x8);
    char* y = end;
    while (n) {
        if (GB_FIELD(int, n, 0x20) < key) {
            n = GB_FIELD(char*, n, 0x18);
        } else {
            y = n;
            n = GB_FIELD(char*, n, 0x10);
        }
    }
    if (y == end || key < GB_FIELD(int, y, 0x20)) return nullptr;
    return y;
}

struct Six32 {
    std::uint32_t v[6];
};

}  // namespace

// 0x14003b900: logs the native avatar settings probe line.
// closure: [0] game*, [1] probe state* (+0x20 id, +0x334 events target)
void LogAvatarSettings(void** closure, const char* name) {
    sub_14006c980(closure[0]);
    sub_14006c810(closure[0]);
    Six32 ctl;
    sub_1401a7970(&ctl, static_cast<char*>(closure[0]) + 0x2220,
                  GB_FIELD(int, closure[1], 0x20));
    char* game = static_cast<char*>(closure[0]);
    // map<int,...> at +0xcb00: does it contain 0x400000e2 (checked before the erase/update call)
    bool held = false;
    {
        char* end = game + 0xcb00;
        char* n = GB_FIELD(char*, game, 0xcb08);
        if (n) {
            char* y = end;
            while (n) {
                if (GB_FIELD(int, n, 0x20) > 0x400000e1) {
                    y = n;
                    n = GB_FIELD(char*, n, 0x10);
                } else {
                    n = GB_FIELD(char*, n, 0x18);
                }
            }
            if (y != end) held = GB_FIELD(int, y, 0x20) <= 0x400000e2;
        }
    }
    sub_14006c750(game, 0x400000e2);
    game = static_cast<char*>(closure[0]);
    std::string path;
    unsigned int voice;
    char* voiceObj = GB_FIELD(char*, game, 0x3b60);
    if (voiceObj) {
        sub_1400883a0(&path, GB_FIELD(const char*, voiceObj, 0xce0),
                      GB_FIELD(std::uint64_t, voiceObj, 0xce8));
        game = static_cast<char*>(closure[0]);
        voiceObj = GB_FIELD(char*, game, 0x3b60);
        voice = voiceObj ? GB_FIELD(unsigned int, voiceObj, 0xcd4) : 0u;
    } else {
        voice = 0;
    }
    sub_1405c0d60(GB_GP(const char, 0x140bae940), GB_FIELD(unsigned int, game, 0x11564), name,
                  GB_FIELD(unsigned int, game, 0x11570),
                  GB_FIELD(unsigned int, closure[1], 0x334), voice, path.c_str(),
                  static_cast<unsigned int>(held), ctl.v[0], ctl.v[1], ctl.v[2], ctl.v[3],
                  ctl.v[4], ctl.v[5]);
}

// 0x14003bbb0: submits a native avatar settings request.
// closure: [0] game*, [1] int* phase source.
void SubmitAvatarSettings(void** closure, const char* key, const char* valueData,
                          std::uint64_t valueLen, int phase) {
    char* game = static_cast<char*>(closure[0]);
    GB_FIELD(int, game, 0x11560) = GB_FIELD(int, game, 0x32e0);
    {
        struct {
            std::string a, b, c;
        } strings;
        sub_1400883a0(&strings.a, valueData, valueLen);
        struct {
            std::uint8_t z[12];
        } zero12 = {};
        std::string keyStr;
        ConstructFromCStr(&keyStr, key);
        sub_140157260(game + 0xdc00, GB_FIELD(unsigned int, closure[0], 0x11578), &keyStr,
                      zero12.z, &strings);
        // keyStr, then strings.c, b, a are destroyed here (as in the original)
    }
    char* g = static_cast<char*>(closure[0]);
    GB_FIELD(int, g, 0x11564) = phase;
    GB_FIELD(int, g, 0x11568) = *static_cast<int*>(closure[1]);
}

// 0x1400419e0: logs one native action record.
int LogNativeAction(char* game, const int* index, const char* text) {
    unsigned int d[6] = {0, 0, 0, 0, 0, 0};
    char* n = MapFindInt(game + 0x2a10, *index);
    if (n) std::memcpy(d, n + 0x24, sizeof d);
    return sub_1405c0d60(GB_GP(const char, 0x140bb0b58), GB_FIELD(unsigned int, game, 0x11470),
                  GB_FIELD(unsigned int, game, 0x11474), text, d[0], d[1], d[2], d[3], d[4], d[5]);
}

// 0x140041ad0: predicate lambda.
// closure: [0] int*, [1] u8** , [2] u8**, [3] game*, [4] int* column
bool PredicateSlotEquals(void** closure) {
    int want = *static_cast<int*>(closure[0]);
    if (want == 0) return false;
    if (GB_FIELD(std::uint8_t, *static_cast<char**>(closure[1]), 3) & 1) return false;
    if (!(GB_FIELD(std::uint8_t, *static_cast<char**>(closure[2]), 3) & 1)) return false;
    char* game = static_cast<char*>(closure[3]);
    char* n = MapFindInt(game + 0xed78, GB_FIELD(int, game, 0xedb8));
    if (!n) sub_140b99a80(GB_GP(const char, 0x140bb0bab));  // map::at
    unsigned int col = *static_cast<unsigned int*>(closure[4]);
    return GB_FIELD(std::uint16_t, n + 2 * static_cast<std::uint64_t>(col), 0x34) ==
           static_cast<unsigned int>(want);
}

// 0x140041b90: injects a tap at `pos` (phase 0 then phase 1) and, when no
// overlay is open and the screen state allows it, triggers 0x14006ca50 if the
// tap lies inside the 1024x768 reference rectangle (340..684, 580..633).
std::uint64_t InjectTap(void** closure, const float* pos) {
    char* game = static_cast<char*>(closure[0]);
    float x = pos[0];
    float y = pos[1];
    GB_FIELD(std::uint8_t, game, 0x11448) = 1;
    sub_1405d3270(0, x, y, 0);
    if (GB_FIELD(void*, game, 0xc298) == nullptr) {
        int state = GB_FIELD(int, game, 0xe08);
        if (state != 0 && !(state > 0 && state <= 6) && state != 9) {
            float sx = x * 1024.0f / static_cast<float>(*GB_G(int*, 0x140d099a0));
            if (sx >= 340.0f && sx <= 684.0f) {
                float sy = y * 768.0f / static_cast<float>(*GB_G(int*, 0x140d099b0));
                if (sy >= 580.0f && sy <= 633.0f) sub_14006ca50(game);
            }
        }
    }
    GB_FIELD(std::uint8_t, static_cast<char*>(closure[0]), 0x11448) = 0;
    return sub_1405d3270(1, pos[0], pos[1], 0);
}

namespace {
// shared tail of 0x140041cb0 / 0x140041e90: compares `id` with the item of
// the current player (map +0x3d38 keyed by +0xedb8) and the "held" flag of
// map +0x2980 with `special`.  Returns -1 on id mismatch, else 0/1.
inline unsigned int CurrentPlayerItemPart(char* game, int id) {
    char* n = MapFindInt(game + 0x3d38, GB_FIELD(int, game, 0xedb8));
    if (!n) return 0;
    char* p = GB_FIELD(char*, n, 0x28);
    p = GB_FIELD(char*, p, 0x1478);
    return static_cast<unsigned int>(sub_1407c8100(GB_FIELD(void*, p, 0x88), 0x3c));
}
inline bool CurrentPlayerHeld(char* game) {
    char* n = MapFindInt(game + 0x2980, GB_FIELD(int, game, 0xedb8));
    if (!n) return false;
    return GB_FIELD(int, n, 0x24) != 0;
}
inline bool SpecialPetItem(void* holder) {
    unsigned int w = GB_FIELD(std::uint16_t, holder, 0x28);
    return w == 0xe7e || w == 0x11c8;
}
}  // namespace

// 0x140041cb0: closure [0] int*, [1] game*, [2] holder*
bool PredicatePetItem(void** closure, int id) {
    int item = id;
    if (id == 0) item = *static_cast<int*>(closure[0]);
    if (item < 0) return false;
    char* game = static_cast<char*>(closure[1]);
    char* begin = GB_FIELD(char*, game, 0xeb88);
    char* end = GB_FIELD(char*, game, 0xeb90);
    std::uint64_t count = static_cast<std::uint64_t>((end - begin) >> 3) * 0xaf8af8af8af8af8bull;
    if (static_cast<std::uint64_t>(static_cast<unsigned int>(item)) >= count) return false;
    char* it = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(begin) +
                                       static_cast<std::uint64_t>(static_cast<unsigned int>(item)) * 0x118);
    if (it == nullptr) return false;
    bool special = true;
    if (sub_14073eba0(it, 0x6c) == 0x17) special = SpecialPetItem(closure[2]);
    unsigned int cur = CurrentPlayerItemPart(static_cast<char*>(closure[1]), item);
    if (static_cast<unsigned int>(item) != cur) return false;
    return special == CurrentPlayerHeld(static_cast<char*>(closure[1]));
}

// 0x140041e90: closure [0] game*, [1] -> {int*, game*, holder*}
bool CheckSummonedPet(void** closure, int id, const char* name) {
    if (id < 0) return false;
    char* game = static_cast<char*>(closure[0]);
    char* begin = GB_FIELD(char*, game, 0xeb88);
    char* end = GB_FIELD(char*, game, 0xeb90);
    std::uint64_t count = static_cast<std::uint64_t>((end - begin) >> 3) * 0xaf8af8af8af8af8bull;
    if (static_cast<std::uint64_t>(static_cast<unsigned int>(id)) >= count) return false;
    char* it = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(begin) +
                                       static_cast<std::uint64_t>(static_cast<unsigned int>(id)) * 0x118);
    if (it == nullptr) return false;
    int kind = sub_14073eba0(it, 0x1c);
    bool notPet = ((kind & ~1) != 6) & (kind != 0x26);
    if (notPet) return notPet;
    void** inner = static_cast<void**>(closure[1]);
    int item = id;
    int lookup = id;
    if (id == 0) {
        item = *static_cast<int*>(inner[0]);
        lookup = item;
    }
    void* p = sub_140793310(static_cast<char*>(inner[1]) + 0xeb80, lookup);
    if (!p) return false;
    bool special = true;
    if (sub_14073eba0(p, 0x6c) == 0x17) special = SpecialPetItem(inner[2]);
    unsigned int cur = CurrentPlayerItemPart(static_cast<char*>(inner[1]), item);
    if (static_cast<unsigned int>(item) != cur) return false;
    if (special != CurrentPlayerHeld(static_cast<char*>(inner[1]))) return false;
    sub_140305160(GB_GP(const char, 0x140bb0bb8), name, static_cast<unsigned int>(id));
    return true;
}

// 0x1400420c0: closure [0] game*
bool PredicateWorldLock(void** closure) {
    char* game = static_cast<char*>(closure[0]);
    int mode = GB_FIELD(int, game, 0xd2c4);
    if (mode < 0) return true;
    int idx = GB_FIELD(int, game, 0xed18);
    if (idx < 0) return false;
    char* begin = GB_FIELD(char*, game, 0xec98);
    std::uint64_t count = static_cast<std::uint64_t>((GB_FIELD(char*, game, 0xeca0) - begin) >> 3) *
                          0xef7bdef7bdef7bdfull;
    std::uint64_t n = static_cast<std::uint64_t>(static_cast<unsigned int>(idx));
    if (n >= count) sub_140b99ad0(GB_GP(const char, 0x140bb0c20), n, count);
    char* tile = begin + n * 0xf8;
    if (GB_FIELD(std::uint16_t, tile, 0x14) != 0x12c2) return false;
    if (GB_FIELD(std::int64_t, tile, 0xb0) - GB_FIELD(std::int64_t, tile, 0xa8) <= 5) return false;
    int r = sub_14077cc00(game + 0x4058, 0xea);
    int v = GB_FIELD(int, game, 0x35d8);
    if (mode != 0) return (r != 0) & (v != 0);
    return (v | r) == 0;
}


// 0x140041440: item id -> value table (pure function, compiled from a
// binary-search tree of compares in the original; every value checked).
std::uint64_t ItemTableValue(unsigned int id) {
    switch (id) {
    case 288: return 8;    case 470: return 17;   case 574: return 8;    case 576: return 20;
    case 602: return 22;   case 710: return 24;   case 760: return 25;   case 792: return 17;
    case 814: return 28;   case 820: return 32;   case 1176: return 43;  case 1438: return 18;
    case 1442: return 58;  case 1444: return 59;  case 1496: return 25;  case 1518: return 8;
    case 1550: return 8;   case 1672: return 70;  case 1674: return 43;  case 1738: return 78;
    case 1740: return 80;  case 1758: return 43;  case 1762: return 82;  case 1780: return 87;
    case 1804: return 53;  case 1822: return 18;  case 1824: return 91;  case 1836: return 93;
    case 1876: return 95;  case 1934: return 98;  case 1936: return 100; case 1938: return 93;
    case 1944: return 102; case 1954: return 80;  case 1958: return 102; case 1970: return 107;
    case 1978: return 18;  case 2048: return 112; case 2064: return 113; case 2214: return 93;
    case 2216: return 43;  case 2220: return 20;  case 2406: return 17;  case 2450: return 78;
    case 2486: return 87;  case 2574: return 130; case 2868: return 93;  case 3074: return 152;
    case 3076: return 20;  case 3104: return 43;  case 3118: return 93;  case 3144: return 102;
    case 3214: return 59;  case 3462: return 65;  case 3512: return 53;  case 3578: return 43;
    case 3696: return 87;  case 4152: return 43;  case 4262: return 20;  case 4518: return 6;
    case 4536: return 102; case 4626: return 223; case 4662: return 24;  case 4820: return 231;
    case 4880: return 238; case 4946: return 238; case 4956: return 18;  case 4988: return 236;
    case 4990: return 20;  case 4996: return 231; case 5012: return 231; case 5212: return 20;
    default: return 0;
    }
}

namespace {
// std::vector<int> (begin, end, end_of_storage) with the inlined destructor.
struct IntVec {
    int* b = nullptr;
    int* e = nullptr;
    int* c = nullptr;
    ~IntVec() {
        if (b) ::operator delete(b, static_cast<std::size_t>(reinterpret_cast<char*>(c) -
                                                           reinterpret_cast<char*>(b)));
    }
};
struct CheckpointState {  // returned by 0x1402078e0 for the current net id
    int requested;
    int confirmed;
    int callbacks;
};
}  // namespace

// 0x140040d20: GT_VERIFY_CLOTHING_CHECKPOINT native self-test state machine.
// Returns 1 = done/disabled, 0 = in progress, -1 = failed.
int ClothingCheckpointStep(char* game) {
    const char* failFmt = GB_GP(const char, 0x140bb070b);  // "Native checkpoint FAILED: %s"
    if (std::getenv(GB_GP(const char, 0x140bb06b8)) == nullptr) return 1;
    char* n = MapFindInt(game + 0xed78, GB_FIELD(int, game, 0xedb8));
    if (!n) return 0;
    int netId = GB_FIELD(int, game, 0xedb8);
    unsigned int now = GB_FIELD(unsigned int, game, 0x1cc);
    CheckpointState cs;
    unsigned int state;
    if (netId != GB_FIELD(int, game, 0xd7c)) {
        GB_FIELD(int, game, 0xd7c) = netId;
        GB_FIELD(unsigned int, game, 0xd80) = 0;
        GB_FIELD(unsigned int, game, 0xd84) = now;
        sub_1402078e0(&cs, game + 0x2220, netId);
        state = 0;
    } else {
        state = GB_FIELD(unsigned int, game, 0xd80);
        sub_1402078e0(&cs, game + 0x2220, netId);
    }
    if (state == 0) {
        char* tEnd = GB_FIELD(char*, game, 0xeca0);
        char* tBegin = GB_FIELD(char*, game, 0xec98);
        GB_FIELD(std::uint8_t, game, 0x2a68) = 1;
        IntVec v;
        if (tBegin == tEnd) {
            sub_1405c0d60(failFmt, GB_GP(const char, 0x140bb06d8));
            return -1;
        }
        int iv = 0;
        std::uint64_t i = 0;
        for (;;) {
            if (GB_FIELD(std::uint16_t, tBegin + i * 0xf8, 0x14) == 0x19a) {
                if (v.e == v.c) {
                    sub_14009cc70(&v, &iv);
                    tEnd = GB_FIELD(char*, game, 0xeca0);
                    tBegin = GB_FIELD(char*, game, 0xec98);
                } else {
                    *v.e = static_cast<int>(i);
                    ++v.e;
                }
            }
            i = static_cast<std::uint32_t>(static_cast<std::uint32_t>(i) + 1u);
            iv = static_cast<int>(i);
            std::uint64_t count =
                static_cast<std::uint64_t>((tEnd - tBegin) >> 3) * 0xef7bdef7bdef7bdfull;
            if (i >= count) break;
        }
        if (reinterpret_cast<char*>(v.e) - reinterpret_cast<char*>(v.b) == 8) {
            GB_FIELD(int, game, 0xd88) = v.b[0];
            GB_FIELD(int, game, 0xd8c) = v.b[1];
            GB_FIELD(int, game, 0xd90) = cs.callbacks;
            if (cs.confirmed == -1) {
                sub_140072850(game, 0x4000004f);
                GB_FIELD(unsigned int, game, 0xd84) = now;
                GB_FIELD(unsigned int, game, 0xd80) = 1;
                return 0;
            }
            sub_1405c0d60(failFmt, GB_GP(const char, 0x140bb0728));
            return -1;
        }
        sub_1405c0d60(failFmt, GB_GP(const char, 0x140bb06d8));
        return -1;
    }
    if (state == 7) return 1;
    unsigned int elapsed = now - GB_FIELD(unsigned int, game, 0xd84);
    if (elapsed > 0x1388) {
        sub_1405c0d60(failFmt, GB_GP(const char, 0x140bb0750));
        return -1;
    }
    unsigned int first = GB_FIELD(unsigned int, game, 0xd88);
    unsigned int second = GB_FIELD(unsigned int, game, 0xd8c);
    unsigned int target = first;
    if (state > 5 || !((0x2aull >> state) & 1)) {
        // stationary phases (2, 4, 6 and up)
        if (elapsed <= 0x1c1) return 0;
        float* ent = sub_1400786b0(game + 0xed70, netId);
        float h = ent[13];
        float w = ent[12];
        float px = ent[10];
        float py = ent[11];
        int row = static_cast<int>((h * 0.5f + py) * 0.03125f);
        int col = static_cast<int>((0.5f * w + px) * 0.03125f);
        int index = row * GB_FIELD(int, game, 0xec68) + col;
        float vx = ent[52];
        unsigned int expected = (state != 4) ? first : second;
        bool moving = __builtin_isunordered(vx, 0.0f) || vx != 0.0f;
        if (moving || expected != static_cast<unsigned int>(index)) {
            sub_1405c0d60(GB_GP(const char, 0x140bb07e8), static_cast<double>(px),
                          static_cast<double>(py), static_cast<double>(w),
                          static_cast<double>(h), static_cast<double>(vx), index, expected,
                          cs.requested, cs.confirmed);
            sub_1405c0d60(failFmt, GB_GP(const char, 0x140bb0858));
            return -1;
        }
        if (cs.callbacks != GB_FIELD(int, game, 0xd90)) {
            sub_1405c0d60(failFmt, GB_GP(const char, 0x140bb0898));
            return -1;
        }
        if (state == 2) {
            sub_140072850(game, 0x4000004f);
            GB_FIELD(unsigned int, game, 0xd84) = now;
            GB_FIELD(unsigned int, game, 0xd80) = 3;
            return 0;
        }
        if (state == 4) {
            sub_140072850(game, 0x40000050);
            GB_FIELD(unsigned int, game, 0xd84) = now;
            GB_FIELD(unsigned int, game, 0xd80) = 5;
            return 0;
        }
        sub_140305160(GB_GP(const char, 0x140bb08d0), netId, first, second, first);
        GB_FIELD(unsigned int, game, 0xd80) = 7;
        return 1;
    }
    // movement phases 1, 3, 5
    int req;
    if (state == 3) {
        target = second;
        req = 0x4000004f;
    } else {
        req = 0x4000004f + (state == 5 ? 1 : 0);
    }
    if (static_cast<unsigned int>(cs.requested) == target) {
        sub_14006c810(game);
        sub_14006c980(game);
    } else if (elapsed % 200u <= 0x3b) {
        sub_140072850(game, req);
    } else {
        sub_14006c750(game, req);
    }
    if (static_cast<unsigned int>(cs.confirmed) != target) return 0;
    sub_14006c810(game);
    sub_14006c980(game);
    char* tiles = GB_FIELD(char*, game, 0xec98);
    if (!(GB_FIELD(std::uint8_t, tiles + static_cast<std::uint64_t>(target) * 0xf8, 0x1a) & 0x40)) {
        sub_1405c0d60(failFmt, GB_GP(const char, 0x140bb077b));
        return -1;
    }
    unsigned int old = (first != target) ? first : second;
    if (GB_FIELD(std::uint8_t, tiles + static_cast<std::uint64_t>(old) * 0xf8, 0x1a) & 0x40) {
        sub_1405c0d60(failFmt, GB_GP(const char, 0x140bb07a0));
        return -1;
    }
    int cb = cs.callbacks;
    if (cb == GB_FIELD(int, game, 0xd90) + 1) {
        GB_FIELD(unsigned int, game, 0xd80) += 1;
        GB_FIELD(int, game, 0xd90) = cb;
        GB_FIELD(unsigned int, game, 0xd84) = now;
        return 0;
    }
    sub_1405c0d60(failFmt, GB_GP(const char, 0x140bb07c0));
    return -1;
}


namespace {
// _Rb_tree<unsigned,...>::find; nullptr == end().
inline char* MapFindU32(void* hdr, unsigned int key) {
    char* end = static_cast<char*>(hdr);
    char* n = GB_FIELD(char*, end, 0x8);
    char* y = end;
    while (n) {
        if (GB_FIELD(unsigned int, n, 0x20) < key) {
            n = GB_FIELD(char*, n, 0x18);
        } else {
            y = n;
            n = GB_FIELD(char*, n, 0x10);
        }
    }
    if (y == end || key < GB_FIELD(unsigned int, y, 0x20)) return nullptr;
    return y;
}
inline void TimedClothingAdvance(char* game, int newState, const int* timeSrc) {
    GB_FIELD(int, game, 0xdb4) = newState;
    int t = *timeSrc;
    GB_FIELD(int, game, 0xdb8) = t;
    GB_FIELD(int, game, 0xdcc) = t;
}
}  // namespace

// 0x140043eb0: timed clothing (EAC) native self-test step.
// closure: [0] game*, [2] const int* item id, [3] const int* current time.
bool TimedClothingStep(void** closure) {
    char* game = static_cast<char*>(closure[0]);
    char* self = MapFindInt(game + 0xed78, GB_FIELD(int, game, 0xedb8));
    if (!self) sub_140b99a80(GB_GP(const char, 0x140bb0bab));  // map::at
    unsigned int key = static_cast<unsigned int>(
        ItemTableValue(static_cast<unsigned int>(*static_cast<int*>(closure[2]))));
    const int* timeSrc = static_cast<int*>(closure[3]);
    unsigned int elapsed = static_cast<unsigned int>(*timeSrc) - GB_FIELD(unsigned int, game, 0xdb8);
    float eac;
    const int* itemSrc = static_cast<int*>(closure[2]);
    char* pl = MapFindInt(game + 0x3d38, GB_FIELD(int, self, 0x48));
    if (pl) {
        std::uint32_t bits = sub_1407ca770(GB_FIELD(void*, GB_FIELD(char*, pl, 0x28), 0x1470), 0xeac);
        std::memcpy(&eac, &bits, sizeof eac);
        game = static_cast<char*>(closure[0]);
        itemSrc = static_cast<int*>(closure[2]);
        timeSrc = static_cast<int*>(closure[3]);
    } else {
        eac = 0.0f;
    }
    unsigned int value = 0;
    if (char* vn = MapFindU32(game + 0x34b8, key)) value = GB_FIELD(unsigned int, vn, 0x24);
    int item = *itemSrc;
    bool special = item == 0x6e2 || item == 0x1310 || item == 0x1352 || item == 0x8a8;
    int state = GB_FIELD(int, game, 0xdb4);
    switch (state) {
    case 0: {
        std::uint8_t landed = GB_FIELD(std::uint8_t, self, 0x2f1);
        GB_FIELD(int, game, 0xdbc) = -1;
        if (landed == 0) return false;
        if (eac > 0.0f) return false;
        if (sub_14077cc00(game + 0x4058, key) != 0) return false;
        GB_FIELD(int, game, 0xda8) = 0;
        GB_FIELD(unsigned int, game, 0xda4) = value;
        if (special) {
            sub_1402ce540(game + 0xc038);
            TimedClothingAdvance(game, 10, timeSrc);
            return false;
        }
        sub_140072850(game, 0x20);
        TimedClothingAdvance(game, 1, timeSrc);
        return false;
    }
    case 1: {
        std::uint8_t landed = GB_FIELD(std::uint8_t, self, 0x2f1);
        if (landed != 0) return false;
        if (!(eac > 0.0f)) return false;
        if (!(GB_FIELD(unsigned int, game, 0xda4) < value)) return false;
        if (sub_14077cc00(game + 0x4058, key) == 0) return false;
        char* sn = MapFindU32(game + 0x3488, key);
        if (!sn || GB_FIELD(int, sn, 0x24) == 0) return false;
        GB_FIELD(float, game, 0xdac) = eac;
        sub_14006c8d0(game);
        char* g2 = static_cast<char*>(closure[0]);
        unsigned int draws = 0;
        if (char* dn = MapFindU32(g2 + 0x3488, key)) draws = GB_FIELD(unsigned int, dn, 0x24);
        sub_140305160(GB_GP(const char, 0x140bb1418), *static_cast<int*>(closure[2]),
                      static_cast<double>(eac), key, draws);
        TimedClothingAdvance(game, 2, timeSrc);
        return false;
    }
    case 2:
        if (!(GB_FIELD(float, game, 0xdac) > eac)) return false;
        if (eac > 0.0f) return false;
        GB_FIELD(unsigned int, game, 0xda4) = value;
        sub_140305160(GB_GP(const char, 0x140bb1470), *itemSrc, static_cast<double>(eac));
        TimedClothingAdvance(game, 3, timeSrc);
        return false;
    case 3: {
        if (elapsed <= 0xdab) return false;
        std::uint8_t landed = GB_FIELD(std::uint8_t, self, 0x2f1);
        if (landed == 0) return false;
        if (GB_FIELD(unsigned int, game, 0xda4) != value) return false;
        if (sub_14077cc00(game + 0x4058, key) != 0) return false;
        sub_140305160(GB_GP(const char, 0x140bb14b8), item, value);
        char* g2 = static_cast<char*>(closure[0]);
        int passes = GB_FIELD(int, g2, 0xda8);
        GB_FIELD(int, g2, 0xda8) = passes + 1;
        if (passes == 0) {
            GB_FIELD(unsigned int, g2, 0xda4) = value;
            sub_140072850(game, 0x20);
            TimedClothingAdvance(game, 1, timeSrc);
            return false;
        }
        if (special) {
            sub_1402ce470(g2 + 0xc038);
            TimedClothingAdvance(game, 11, timeSrc);
            return false;
        }
        TimedClothingAdvance(game, 4, timeSrc);
        return GB_FIELD(int, g2, 0xdb4) == 4;
    }
    case 10:
        if (elapsed <= 0x257) return false;
        sub_140072850(game, 0x20);
        TimedClothingAdvance(game, 1, timeSrc);
        return false;
    case 11:
        if (elapsed <= 0x257) return false;
        TimedClothingAdvance(game, 4, timeSrc);
        return true;
    default:
        return state == 4;
    }
}


namespace {
struct GridResult {  // 0x140207a20 result for the current net id
    unsigned int id;
    unsigned int surfaceTile;
    unsigned int tile;
    unsigned int inWater;
};
struct GridSoundSnapshot {  // copy of game +0x2b24 .. +0x2b3b
    unsigned int v0;
    unsigned int frame;      // +0x2b28
    std::uint8_t b8;
    std::uint8_t flags;      // +0x2b2d
    std::uint8_t b10, b11;
    unsigned int v12;
    unsigned int sounds;     // +0x2b34
    unsigned int voice;      // +0x2b38
};
static_assert(sizeof(GridSoundSnapshot) == 24, "snapshot");
struct ForegroundState {  // 0x140207bb0 result
    std::uint64_t q0;
    std::uint64_t q1;
};
// lower_bound(0x23) on the map at +0x3488 (key <= 0x22 goes right), value or 0
inline unsigned int Splash35Draws(char* game) {
    char* end = game + 0x3488;
    char* n = GB_FIELD(char*, game, 0x3490);
    if (!n) return 0;
    char* y = end;
    while (n) {
        if (GB_FIELD(unsigned int, n, 0x20) <= 0x22) {
            n = GB_FIELD(char*, n, 0x18);
        } else {
            y = n;
            n = GB_FIELD(char*, n, 0x10);
        }
    }
    if (y == end || GB_FIELD(unsigned int, y, 0x20) > 0x23) return 0;
    return GB_FIELD(unsigned int, y, 0x24);
}
}  // namespace

// 0x14003afc0: GT_VERIFY_CLOTHING_GRID native self-test (grid item 5198).
// Returns 1 = done/disabled, 0 = in progress, -1 = failed.
int ClothingGridStep(char* game) {
    const char* failFmt = GB_GP(const char, 0x140bae59a);  // "Native grid5198 FAILED: %s"
    if (std::getenv(GB_GP(const char, 0x140bae55a)) == nullptr) return 1;
    if (GB_FIELD(int, game, 0xe08) != 6) return 0;
    std::uint8_t ready = GB_FIELD(std::uint8_t, game, 0xedbc);
    if (ready == 0) return 0;
    if (!MapFindInt(game + 0xed78, GB_FIELD(int, game, 0xedb8))) return 0;
    int netId = GB_FIELD(int, game, 0xedb8);
    float* ent = sub_1400786b0(game + 0xed70, netId);
    GridResult r;
    sub_140207a20(&r, game + 0x2220, netId);
    if (r.id == 0) return 0;
    GridSoundSnapshot s;
    std::memcpy(&s, game + 0x2b24, sizeof s);
    unsigned int now = GB_FIELD(unsigned int, game, 0x1cc);
    unsigned int state;
    if (r.id != GB_FIELD(unsigned int, game, 0xd54)) {
        GB_FIELD(std::uint64_t, game, 0xd54) = r.id;  // id, state = 0
        state = 0;
    } else {
        state = GB_FIELD(unsigned int, game, 0xd58);
        if (state == 7) return 1;
    }
    if (state == 0) {
        char* tBegin = GB_FIELD(char*, game, 0xec98);
        std::int64_t bytes = GB_FIELD(char*, game, 0xeca0) - tBegin;
        if (bytes != 0) {
            std::uint64_t count = static_cast<std::uint64_t>(bytes >> 3) * 0xef7bdef7bdef7bdfull;
            bool matched = false;
            int found = 0;
            unsigned int last = 0;
            std::uint64_t i = 0;
            do {
                if (GB_FIELD(std::uint16_t, tBegin + i * 0xf8, 0x16) == 0x144e) {
                    ++found;
                    matched = true;  // original copies the nonzero ready flag
                    last = static_cast<unsigned int>(i);
                }
                i = static_cast<std::uint32_t>(static_cast<std::uint32_t>(i) + 1u);
            } while (i < count);
            if (matched) GB_FIELD(unsigned int, game, 0xd60) = last;
            if (found == 1 && r.tile != GB_FIELD(unsigned int, game, 0xd60) + 1) {
                GB_FIELD(std::uint8_t, game, 0x2a68) = 1;
                GB_FIELD(unsigned int, game, 0xd64) = s.sounds;
                sub_140072850(game, 0x4000004f);
                GB_FIELD(unsigned int, game, 0xd58) = static_cast<unsigned int>(found);
                GB_FIELD(unsigned int, game, 0xd5c) = now;
                return 0;
            }
        }
        sub_1405c0d60(failFmt, GB_GP(const char, 0x140bae578));
        return -1;
    }
    unsigned int elapsed = now - GB_FIELD(unsigned int, game, 0xd5c);
    if (elapsed > 0x1b58) {
        sub_1405c0d60(failFmt, GB_GP(const char, 0x140bae5b8));
        return -1;
    }
    unsigned int next = GB_FIELD(unsigned int, game, 0xd60) + 1;
    unsigned int tile = r.tile;
    switch (state) {
    case 1:
    case 5: {
        unsigned int inc = (state != 1 ? 1u : 0u) + 1u;
        if (tile != next) return 0;
        unsigned int target = inc + GB_FIELD(unsigned int, game, 0xd64);
        sub_14006c810(game);
        sub_14006c980(game);
        if (s.sounds < target) return 0;
        if (s.sounds != target || s.frame != 0x18 || !(s.flags & 1) || s.voice == 0) {
            sub_1405c0d60(failFmt, GB_GP(const char, 0x140bae5e8));
            return -1;
        }
        std::string path;
        sub_1400883a0(&path, GB_FIELD(const char*, game, 0x2b40), GB_FIELD(std::uint64_t, game, 0x2b48));
        char* iBegin = GB_FIELD(char*, game, 0xeb88);
        std::int64_t iBytes = GB_FIELD(char*, game, 0xeb90) - iBegin;
        if (iBytes <= 0x163550)
            sub_140b99ad0(GB_GP(const char, 0x140bae620), static_cast<std::uint64_t>(0x144e),
                          static_cast<std::uint64_t>(iBytes >> 3) * 0xaf8af8af8af8af8bull);
        std::string expect;
        sub_140741100(&expect, iBegin + 0x163550);
        int ret;
        const RawStr* pa = reinterpret_cast<const RawStr*>(&path);
        const RawStr* pb = reinterpret_cast<const RawStr*>(&expect);
        if (pa->len < pb->len ||
            sub_140087f20(pa->p, pa->len, pa->len - pb->len, pb->len, pb->p, pb->len) != 0) {
            sub_1405c0d60(failFmt, GB_GP(const char, 0x140bae66a));
            ret = -1;
        } else {
            unsigned int nextState = GB_FIELD(unsigned int, game, 0xd58) == 1 ? 2u : 6u;
            GB_FIELD(unsigned int, game, 0xd5c) = now;
            GB_FIELD(unsigned int, game, 0xd58) = nextState;
            ret = 0;
        }
        return ret;
    }
    case 2: {
        if (tile != next || s.sounds != GB_FIELD(unsigned int, game, 0xd64) + 1) {
            sub_1405c0d60(failFmt, GB_GP(const char, 0x140bae688));
            return -1;
        }
        if (elapsed <= 0x2bb) return 0;
        if (!(ent[52] == 0.0f)) return 0;
        if (r.surfaceTile != tile) {
            sub_1405c0d60(failFmt, GB_GP(const char, 0x140bae6b0));
            return -1;
        }
        GB_FIELD(unsigned int, game, 0xd68) = Splash35Draws(game);
        sub_140072850(game, 0x4000004f);
        GB_FIELD(unsigned int, game, 0xd5c) = now;
        GB_FIELD(unsigned int, game, 0xd58) = 3;
        return 0;
    }
    case 3:
        if (tile == next) return 0;
        if (r.inWater == 0) return 0;
        sub_14006c810(game);
        GB_FIELD(unsigned int, game, 0xd5c) = now;
        GB_FIELD(unsigned int, game, 0xd58) = 4;
        return 0;
    case 4: {
        if (elapsed <= 0x2bb) return 0;
        float vx = ent[52];
        if (!(vx == 0.0f)) return 0;
        unsigned int water = r.inWater;
        if (water != 0 && GB_FIELD(char*, game, 0x3490) != nullptr) {
            char* end = game + 0x3488;
            char* n = GB_FIELD(char*, game, 0x3490);
            char* y = end;
            while (n) {
                if (GB_FIELD(unsigned int, n, 0x20) <= 0x22) {
                    n = GB_FIELD(char*, n, 0x18);
                } else {
                    y = n;
                    n = GB_FIELD(char*, n, 0x10);
                }
            }
            if (y != end && GB_FIELD(unsigned int, y, 0x20) <= 0x23 &&
                GB_FIELD(unsigned int, game, 0xd68) < GB_FIELD(unsigned int, y, 0x24)) {
                if (std::getenv(GB_GP(const char, 0x140bae6e0)) != nullptr) {
                    ForegroundState fg;
                    sub_140207bb0(&fg, game + 0x2220, GB_FIELD(int, game, 0xedb8));
                    std::uint64_t q0 = fg.q0;
                    std::uint64_t q1 = fg.q1;
                    char* app = static_cast<char*>(sub_140008d50());
                    unsigned int t = sub_1405ccfa0(
                        static_cast<std::uint8_t>(GB_FIELD(std::uint8_t, app, 0x1e4) ^ 1));
                    unsigned int deadline = static_cast<unsigned int>(q1);
                    if (static_cast<unsigned int>(q0 >> 32) != 0x1478 || t >= deadline ||
                        deadline - t > 0xbb8 || static_cast<unsigned int>(q0) != 0) {
                        sub_1405c0d60(failFmt, GB_GP(const char, 0x140bae800));
                        return -1;
                    }
                    sub_140305160(GB_GP(const char, 0x140bae798), deadline, deadline - t, q0,
                                  static_cast<unsigned int>(GB_FIELD(std::uint8_t, game, 0xd95)));
                }
                if (s.sounds != GB_FIELD(unsigned int, game, 0xd64) + 1) {
                    sub_1405c0d60(failFmt, GB_GP(const char, 0x140bae823));
                    return -1;
                }
                sub_140072850(game, 0x40000050);
                GB_FIELD(unsigned int, game, 0xd5c) = now;
                GB_FIELD(unsigned int, game, 0xd58) = 5;
                return 0;
            }
        }
        unsigned int baseline = GB_FIELD(unsigned int, game, 0xd68);
        sub_140305160(GB_GP(const char, 0x140bae708), tile, water, Splash35Draws(game), baseline,
                      static_cast<double>(ent[10]), static_cast<double>(vx));
        sub_1405c0d60(failFmt, GB_GP(const char, 0x140bae760));
        return -1;
    }
    case 6: {
        if (elapsed <= 0x2bb) return 0;
        if (!(ent[52] == 0.0f)) return 0;
        if (tile != next || r.inWater != 0 || r.surfaceTile != tile ||
            s.sounds != GB_FIELD(unsigned int, game, 0xd64) + 2) {
            sub_1405c0d60(failFmt, GB_GP(const char, 0x140bae840));
            return -1;
        }
        unsigned int base = GB_FIELD(unsigned int, game, 0xd64);
        unsigned int cold = GB_FIELD(std::uint8_t, game, 0xd95);
        unsigned int draws = Splash35Draws(game);
        sub_140305160(GB_GP(const char, 0x140bae868), r.surfaceTile, tile, s.sounds - base, s.voice,
                      s.frame, static_cast<unsigned int>(s.flags & 1), 0u,
                      draws - GB_FIELD(unsigned int, game, 0xd68), cold);
        GB_FIELD(unsigned int, game, 0xd5c) = now;
        GB_FIELD(unsigned int, game, 0xd58) = 7;
        return 1;
    }
    default:
        return 0;
    }
}


namespace {
// Destroys the on-stack provider/tile render object (0x1400370c0) on scope
// exit while armed; mirrors the original landing pads.
struct ProviderObjGuard {
    char* obj;
    bool armed;
    ~ProviderObjGuard() {
        if (armed) sub_1400370c0(obj);
    }
};
// Disposes the std::string member at +0x38 if the "us" member constructor throws.
struct ProviderStrGuard {
    char* str;
    bool armed;
    ~ProviderStrGuard() {
        if (armed) sub_140acf650(str);
    }
};

template <class T>
inline void Put(char* base, std::uint64_t off, T v) {
    std::memcpy(base + off, &v, sizeof v);
}
inline void Zero(char* base, std::uint64_t off, std::uint64_t n) {
    std::memset(base + off, 0, n);
}

// Inlined constructor of the 0x350-byte render object (vtable *0x140d08290+0x10)
// exactly as laid out by 0x14003a270, including the two 0x14073e880 calls.
inline void ConstructProviderObj(char* obj, ProviderObjGuard* og) {
    Put<std::uint32_t>(obj, 0x08, 0xffffffffu);
    Put<std::uint16_t>(obj, 0x1e, 0);
    Put<std::uint64_t>(obj, 0x20, ~0ull);
    Put<std::uint16_t>(obj, 0x1c, 0);
    Put<char*>(obj, 0x00, GB_G(char*, 0x140d08290) + 0x10);
    Put<char*>(obj, 0x38, obj + 0x48);
    Put<std::uint8_t>(obj, 0x48, 0);
    Put<std::uint64_t>(obj, 0x40, 0);
    Zero(obj, 0x0c, 16);
    Zero(obj, 0x28, 16);
    {
        ProviderStrGuard sg{obj + 0x38, true};
        char alloc_dummy[16];
        sub_140075c40(obj + 0x58, GB_GP(const char, 0x140bae2c4), alloc_dummy);  // "us"
        sg.armed = false;
    }
    og->armed = true;
    Put<std::uint64_t>(obj, 0x8c, 0);
    Put<std::uint16_t>(obj, 0x88, 0);
    Put<std::uint64_t>(obj, 0xc4, 0);
    Put<std::uint16_t>(obj, 0xcc, 0);
    Put<std::uint64_t>(obj, 0x78, 0xffffffff00000000ull);
    Put<std::uint64_t>(obj, 0x80, 0x00000000ffffffffull);
    Zero(obj, 0x94, 48);
    Zero(obj, 0xd0, 16);
    Zero(obj, 0xe0, 0x80);
    Zero(obj, 0x180, 16);
    Zero(obj, 0x160, 16);
    Zero(obj, 0x170, 16);
    Zero(obj, 0x18c, 16);
    Put<std::uint16_t>(obj, 0x2b8, 0);
    Put<std::uint64_t>(obj, 0x1a0, 0);
    Put<std::uint64_t>(obj, 0x1d8, 0);
    Put<std::uint64_t>(obj, 0x230, 0);
    Put<std::uint64_t>(obj, 0x288, 0);
    Put<std::uint64_t>(obj, 0x2b0, 0);
    Zero(obj, 0x1a8, 48);
    Put<char*>(obj, 0x1e0, obj + 0x1a8);
    Put<std::uint64_t>(obj, 0x1e8, 0);
    Zero(obj, 0x1f0, 16);
    Zero(obj, 0x200, 48);
    Put<char*>(obj, 0x238, obj + 0x200);
    Put<std::uint64_t>(obj, 0x240, 0);
    Zero(obj, 0x248, 16);
    Zero(obj, 0x258, 48);
    Put<char*>(obj, 0x290, obj + 0x258);
    Put<std::uint64_t>(obj, 0x298, 0);
    Zero(obj, 0x2a0, 16);
    sub_14073e880(obj + 0xe0, 0x51bb64);
    sub_14073e880(obj + 0x198, 0);
    Zero(obj, 0x155, 64);
    Zero(obj, 0xe4, 0x80);
    Put<std::uint16_t>(obj, 0x2c8, 0x100);
    Put<std::uint16_t>(obj, 0x2d8, 0);
    Put<std::uint64_t>(obj, 0x308, ~0ull);
    Put<std::uint64_t>(obj, 0x33c, ~0ull);
    std::memset(obj + 0x2f8, 0xff, 16);
    Put<std::uint64_t>(obj, 0x2c0, 0);
    Put<std::uint8_t>(obj, 0x2ca, 0);
    Put<std::uint32_t>(obj, 0x2cc, 0);
    Put<std::uint8_t>(obj, 0x2d0, 0);
    Put<std::uint32_t>(obj, 0x2d4, 0);
    Put<std::uint8_t>(obj, 0x2da, 0);
    Put<std::uint64_t>(obj, 0x2dc, 0);
    Put<std::uint8_t>(obj, 0x2f4, 0);
    Put<std::uint32_t>(obj, 0x310, 0);
    Put<std::uint64_t>(obj, 0x314, 0);
    Put<std::uint64_t>(obj, 0x31c, 0);
    Put<std::uint64_t>(obj, 0x324, 0);
    Put<std::uint64_t>(obj, 0x344, 0);
    Put<std::uint32_t>(obj, 0x34c, 0);
    Zero(obj, 0x2e4, 16);
    Zero(obj, 0x32c, 16);
}

inline char* ProviderMapLowerBound362(char* hdr) {  // first key > 0x361, found if key <= 0x362
    char* n = GB_FIELD(char*, hdr, 0x8);
    char* y = hdr;
    while (n) {
        if (GB_FIELD(unsigned int, n, 0x20) <= 0x361) {
            n = GB_FIELD(char*, n, 0x18);
        } else {
            y = n;
            n = GB_FIELD(char*, n, 0x10);
        }
    }
    if (y == hdr || GB_FIELD(unsigned int, y, 0x20) > 0x362) return nullptr;
    return y;
}
}  // namespace

// 0x14003a270: GT_VERIFY_CLOTHING_PROVIDER native self-test (provider item kind 38).
// Returns 1 = done/disabled, 0 = in progress, -1 = failed.
int ClothingProviderStep(char* game) {
    const char* failFmt = GB_GP(const char, 0x140bae306);  // "Native provider38 FAILED: %s"
    if (std::getenv(GB_GP(const char, 0x140bae2a8)) == nullptr) return 1;
    if (GB_FIELD(int, game, 0xe08) != 6) return 0;
    if (GB_FIELD(std::uint8_t, game, 0xedbc) == 0) return 0;
    if (!MapFindInt(game + 0xed78, GB_FIELD(int, game, 0xedb8))) return 0;
    char* app = static_cast<char*>(sub_140008d50());
    unsigned int now =
        sub_1405ccfa0(static_cast<std::uint8_t>(GB_FIELD(std::uint8_t, app, 0x1e4) ^ 1));
    std::uint32_t res[4];
    sub_140207a20(res, game + 0x2220, GB_FIELD(int, game, 0xedb8));
    unsigned int curId = res[0];
    if (curId == 0) return 0;
    if (GB_G(unsigned int, 0x140dec3c0) == curId) return 1;

    char* tEnd = GB_FIELD(char*, game, 0xeca0);
    char* tBegin = GB_FIELD(char*, game, 0xec98);
    if (tEnd == tBegin) {
        sub_1405c0d60(failFmt, GB_GP(const char, 0x140bae420));
        return -1;
    }
    alignas(16) char obj[0x350];
    unsigned int providers = 0;
    unsigned int mature = 0;
    unsigned int unripe = 0;
    std::uint64_t i = 0;
    do {
        char* tile = tBegin + i * 0xf8;
        char* items = GB_FIELD(char*, game, 0xeb88);
        std::uint64_t itemCount =
            static_cast<std::uint64_t>((GB_FIELD(char*, game, 0xeb90) - items) >> 3) *
            0xaf8af8af8af8af8bull;
        std::uint64_t fg = GB_FIELD(std::uint16_t, tile, 0x14);
        if (fg < itemCount) {
            if (sub_14073eba0(items + fg * 0x118, 4) == 0x26) {
                if (GB_FIELD(void*, tile, 0x28) == nullptr || GB_FIELD(std::uint8_t, tile, 0x1c) != 9) {
                    sub_1405c0d60(failFmt, GB_GP(const char, 0x140bae2c8));
                    return -1;
                }
                ++providers;
                char* item = GB_FIELD(char*, game, 0xeb88) +
                             static_cast<std::uint64_t>(GB_FIELD(std::uint16_t, tile, 0x14)) * 0x118;
                unsigned int growTime = static_cast<unsigned int>(sub_14073eba0(item, 0x54));
                ProviderObjGuard og{obj, false};
                ConstructProviderObj(obj, &og);
                unsigned int width = GB_FIELD(unsigned int, game, 0xec68);
                unsigned int idx32 = static_cast<unsigned int>(i);
                unsigned int col = idx32 % width;
                unsigned int row = idx32 / width;
                float px = static_cast<float>(col) * 32.0f;
                float py = static_cast<float>(row) * 32.0f;
                Put<std::uint64_t>(obj, 0x30, 0x4200000042000000ull);
                Put<float>(obj, 0x28, px);
                Put<float>(obj, 0x2c, py);

                bool checkDraw = true;
                if (GB_G(std::uint8_t, 0x140dec3bc) != 0) {
                    checkDraw = false;
                    float camX = GB_FIELD(float, game, 0x3cc0);
                    if (32.0f + px > camX) {
                        float zoom = GB_FIELD(float, game, 0x3ca0);
                        if (static_cast<float>(*GB_G(int*, 0x140d099a0)) / zoom + camX > px) {
                            float camY = GB_FIELD(float, game, 0x3cc4);
                            if (32.0f + py > camY &&
                                static_cast<float>(*GB_G(int*, 0x140d099b0)) / zoom + camY > py)
                                checkDraw = true;
                        }
                    }
                    if (!checkDraw) {
                        if (GB_FIELD(unsigned int, GB_FIELD(char*, tile, 0x28), 0x8c) >= growTime)
                            ++mature;
                        else
                            ++unripe;
                    }
                }
                if (checkDraw) {
                    std::uint32_t d[8] = {0, 0, 0, 0, 0, 0, 0, 0};
                    bool fresh = false;
                    if (char* dn = MapFindU32(game + 0x3ef8, idx32)) {
                        std::memcpy(d, dn + 0x24, 32);
                        if (d[0] != 0 && d[7] != 0 && now - d[4] <= 0x3e7) fresh = true;
                    }
                    if (fresh) {
                        unsigned int ripeAt = d[3];
                        unsigned int a = sub_14073eb40(item, 0x24);
                        unsigned int b = sub_14073eb40(item, 0x25);
                        unsigned int expected =
                            b * d[2] + (a + 2u * (ripeAt >= growTime ? 1u : 0u));
                        if (d[1] != expected || (static_cast<std::uint8_t>(d[6]) & 0x40)) {
                            sub_1405c0d60(failFmt, GB_GP(const char, 0x140bae3e0));
                            og.armed = false;
                            sub_1400370c0(obj);
                            return -1;
                        }
                        if (ripeAt < growTime)
                            ++unripe;
                        else
                            ++mature;
                    } else {
                        // draw not seen (fresh) yet: rate-limited diagnostic and 5 s timeout
                        unsigned int last = GB_G(unsigned int, 0x140dec3b8);
                        unsigned int sinceDiag = now - GB_G(unsigned int, 0x140dec3b4);
                        bool diag;
                        if (last != 0) {
                            diag = sinceDiag > 1000;
                        } else {
                            GB_G(unsigned int, 0x140dec3b8) = now;
                            diag = sinceDiag > 1000;
                            if (!diag) {
                                og.armed = false;
                                sub_1400370c0(obj);
                                return 0;
                            }
                        }
                        if (diag) {
                            alignas(16) char dobj[0x350];
                            sub_140038760(dobj);
                            ProviderObjGuard dg{dobj, true};
                            Put<float>(dobj, 0x28, px);
                            Put<float>(dobj, 0x2c, py);
                            Put<float>(dobj, 0x30, 32.0f);
                            Put<float>(dobj, 0x34, 32.0f);
                            char* app2 = static_cast<char*>(sub_140008d50());
                            char* owner = GB_FIELD(char*, tile, 0x28);
                            float zoom = GB_FIELD(float, game, 0x3ca0);
                            float camY = GB_FIELD(float, game, 0x3cc4);
                            unsigned int ownerTick = GB_FIELD(unsigned int, owner, 0x88);
                            unsigned int activeTick;
                            unsigned int activeSystem;
                            if (GB_FIELD(std::uint8_t, app2, 0x1e4) != 0) {
                                activeTick = GB_FIELD(unsigned int, app2, 0x1cc);
                                activeSystem = 0;
                            } else {
                                activeTick = GB_FIELD(unsigned int, app2, 0x1d4);
                                activeSystem = 1;
                            }
                            float camX = GB_FIELD(float, game, 0x3cc0);
                            float dx = GB_FIELD(float, dobj, 0x28);
                            float dy = GB_FIELD(float, dobj, 0x2c);
                            unsigned int visible = 0;
                            if (dx + GB_FIELD(float, dobj, 0x30) > camX &&
                                static_cast<float>(*GB_G(int*, 0x140d099a0)) / zoom + camX > dx &&
                                dy + GB_FIELD(float, dobj, 0x34) > camY) {
                                visible = static_cast<float>(*GB_G(int*, 0x140d099b0)) / zoom + camY > dy
                                              ? 1u
                                              : 0u;
                            }
                            sub_140305160(GB_GP(const char, 0x140bae328), idx32,
                                          static_cast<unsigned int>(GB_FIELD(std::uint16_t, tile, 0x14)),
                                          d[0], d[4], now, GB_FIELD(unsigned int, game, 0xdc8), visible,
                                          activeSystem, activeTick, ownerTick,
                                          static_cast<double>(camY), static_cast<double>(zoom));
                            GB_G(unsigned int, 0x140dec3b4) = now;
                            dg.armed = false;
                            sub_1400370c0(dobj);
                            last = GB_G(unsigned int, 0x140dec3b8);
                        }
                        int ret = 0;
                        if (now - last > 0x1388) {
                            sub_1405c0d60(failFmt, GB_GP(const char, 0x140bae3b8));
                            ret = -1;
                        }
                        og.armed = false;
                        sub_1400370c0(obj);
                        return ret;
                    }
                }
                og.armed = false;
                sub_1400370c0(obj);
            }
            tEnd = GB_FIELD(char*, game, 0xeca0);
            tBegin = GB_FIELD(char*, game, 0xec98);
        }
        i = static_cast<std::uint32_t>(static_cast<std::uint32_t>(i) + 1u);
    } while (i < static_cast<std::uint64_t>((tEnd - tBegin) >> 3) * 0xef7bdef7bdef7bdfull);

    if (providers != 14 || mature != 13 || unripe != 1) {
        sub_1405c0d60(failFmt, GB_GP(const char, 0x140bae420));
        return -1;
    }
    char* root = GB_FIELD(char*, game, 0x3f90);
    GB_G(unsigned int, 0x140dec3b8) = 0;
    if (!root) return 0;
    char* cow = ProviderMapLowerBound362(game + 0x3f88);
    if (!cow) return 0;
    unsigned int requests = GB_FIELD(unsigned int, cow, 0x24);
    unsigned int voice = GB_FIELD(unsigned int, cow, 0x28);
    if (requests == 0 || voice == 0) return 0;
    std::string path;
    if (GB_FIELD(char*, game, 0x3fc0) != nullptr) {
        if (char* pn = ProviderMapLowerBound362(game + 0x3fb8))
            sub_1400883a0(&path, GB_FIELD(const char*, pn, 0x28), GB_FIELD(std::uint64_t, pn, 0x30));
    }
    int ret;
    if (sub_140a3ac60(&path, GB_GP(const char, 0x140bae458), 0, 13) == ~0ull) {  // "audio/moo.wav"
        sub_1405c0d60(failFmt, GB_GP(const char, 0x140bae468));
        ret = -1;
    } else {
        if (MapFindInt(game + 0xed78, GB_FIELD(int, game, 0xedb8))) {
            std::uint32_t r2[4];
            sub_140207a20(r2, game + 0x2220, GB_FIELD(int, game, 0xedb8));
            int id2 = static_cast<int>(r2[0]);
            int phase = GB_FIELD(int, game, 0xdc8);
            if (GB_G(int, 0x140dec3b0) != id2 || GB_G(int, 0x140b9b040) != phase) {
                sub_140305160(GB_GP(const char, 0x140bae488), voice, requests, phase,
                              static_cast<unsigned int>(GB_FIELD(std::uint8_t, game, 0xd95)));
                int p2 = GB_FIELD(int, game, 0xdc8);
                GB_G(int, 0x140dec3b0) = id2;
                GB_G(int, 0x140b9b040) = p2;
            }
        }
        GB_G(std::uint8_t, 0x140dec3bc) = 1;
        GB_G(unsigned int, 0x140dec3c0) = curId;
        ret = 1;
    }
    return ret;
}

}  // namespace gt::testharness

GB_HOOK(0x14003b900, gt::testharness::LogAvatarSettings)
GB_HOOK(0x14003bbb0, gt::testharness::SubmitAvatarSettings)
GB_HOOK(0x1400419e0, gt::testharness::LogNativeAction)
GB_HOOK(0x140041ad0, gt::testharness::PredicateSlotEquals)
GB_HOOK(0x140041b90, gt::testharness::InjectTap)
GB_HOOK(0x140041cb0, gt::testharness::PredicatePetItem)
GB_HOOK(0x140041e90, gt::testharness::CheckSummonedPet)
GB_HOOK(0x1400420c0, gt::testharness::PredicateWorldLock)
GB_HOOK(0x140040d20, gt::testharness::ClothingCheckpointStep)
GB_HOOK(0x140041440, gt::testharness::ItemTableValue)
GB_HOOK(0x140043eb0, gt::testharness::TimedClothingStep)
GB_HOOK(0x14003afc0, gt::testharness::ClothingGridStep)
GB_HOOK(0x14003a270, gt::testharness::ClothingProviderStep)
