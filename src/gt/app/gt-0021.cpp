// Batch gt-0021 (index 20): gt-app functions at 0x14006c660..0x14006e2b4 that
// operate on the large application/game-logic object (state at +0xe08, held
// key maps at +0xcb00/+0xcb30/+0xcb60, touch controls at +0xd4e0 ...), the
// same object as batch gt-0020.  Translated from text/chunks/1400625a0.asm,
// out/cache/text.dis and the ida-full Hex-Rays output.  The owner struct is
// not identified yet, so every field is reached through GB_FIELD with the
// observed offset.
//
// The std::map<int, int> trees (node 0x28 bytes: left +0x10, right +0x18,
// key +0x20, value +0x24) are walked inline exactly like the original
// (lower_bound, then _Rb_tree_rebalance_for_erase + sized delete).
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);                  // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);          // operator delete(void*, size_t)
void* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // string::_M_create
void sub_140acf650(void* str);                            // string::_M_dispose
void* sub_140aec890(void* node, void* header);            // _Rb_tree_rebalance_for_erase
void sub_140ae6730(void* node, void* pos);                // _List_node_base::_M_hook

// original code
void sub_140062020(void* self, int key, int b);
std::uint32_t sub_140857740(int key);
void sub_14032a580(void* p, std::uint32_t code, std::uint32_t down, std::uint32_t mods);
void sub_1400fb620(void* p);
void sub_140357130(void* p);
void sub_140105c90(void* p);
void sub_14011c0f0(void* p);
void sub_14011cde0(void* p);
int sub_1400eeb70();
void sub_1405f1340(void* p);
void sub_1405ed760(void* p, int v);
void sub_1400f3f70(void* p, int a, int b);
std::uint64_t sub_1405d3270(int phase, float x, float y, int flags);
void sub_14006ca50(void* self);
std::uint64_t sub_1403220d0(int key, std::uint32_t mods);
void sub_140329750(void* p, std::uint64_t key);
void sub_14006b750(void* self, int which, int key, std::uint32_t down);
std::uint8_t sub_14006c590(void* self);
void sub_14006beb0(void* self, int id);
void sub_1405ea620(void* obj, void* name);
void sub_1405fab70(void* obj, void* pos);
void sub_1405faa00(void* obj, void* size);
void sub_1405f4700(void* obj, void* v);
void sub_140616160(void* comp);
void sub_1405e92c0(void* obj, void* comp);
void sub_1402e5300(void* obj, std::uint32_t v);
void sub_14008b790(void* node);
void sub_14008b940(void* node);
void sub_140328170(void* p);
void sub_1401a7c70(void* p);
void sub_1405f0550(void* obj);
}

namespace gt::app {
namespace {

#define F(T, off) GB_FIELD(T, self, off)

// std::__cxx11::string layout (GCC 16 ABI).
struct RawString {
    char* ptr;
    std::uint64_t len;
    union {
        std::uint64_t cap;
        char buf[16];
    };
};
static_assert(sizeof(RawString) == 0x20);

// std::map<int, ...>::lower_bound-style search used by the original; returns
// `header` when no node with key >= k exists.
inline char* TreeLowerBound(char* header, int k) {
    char* n = GB_FIELD(char*, header, 8);
    char* cand = header;
    while (n != nullptr) {
        char* l = GB_FIELD(char*, n, 0x10);
        char* r = GB_FIELD(char*, n, 0x18);
        if (GB_FIELD(std::int32_t, n, 0x20) < k) {
            n = r;
        } else {
            cand = n;
            n = l;
        }
    }
    return cand;
}

// Common body of the "release held key" helpers: sub_140062020(self, key, 0),
// find `key` in the map at +0xcb00 and erase it.  Returns the input sink at
// +0x3d60 (nullptr when nothing was erased or no sink is set) via `erased`.
inline bool ReleaseHeld(char* self, int key, char** sink) {
    sub_140062020(self, key, 0);
    char* root = F(char*, 0xcb08);
    if (root == nullptr) return false;
    char* header = self + 0xcb00;
    char* cand = TreeLowerBound(header, key);
    if (cand == header || GB_FIELD(std::int32_t, cand, 0x20) > key) return false;
    sub_140af1ff0(sub_140aec890(cand, header), 0x28);
    F(std::uint64_t, 0xcb20) -= 1;
    *sink = F(char*, 0x3d60);
    return true;
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x14006c660: release a held key with modifiers; forwards
// (code, 0, mods&0xc0 ? 4*(mods&3)+1 : 0) to the input sink at +0x3d60.
void ReleaseHeldKeyMods(char* self, int key, std::uint32_t mods) {
    sub_140062020(self, key, 0);
    char* root = F(char*, 0xcb08);
    if (root == nullptr) return;
    char* header = self + 0xcb00;
    char* cand = TreeLowerBound(header, key);
    if (cand == header || GB_FIELD(std::int32_t, cand, 0x20) > key) return;
    sub_140af1ff0(sub_140aec890(cand, header), 0x28);
    F(std::uint64_t, 0xcb20) -= 1;
    std::uint32_t m = 0;
    char* sink = F(char*, 0x3d60);
    if ((mods & 0xc0) != 0) m = 4 * (mods & 3) + 1;
    if (sink == nullptr) return;
    const std::uint32_t code = sub_140857740(key);
    sub_14032a580(sink, code, 0, m);
}

// 0x14006c750: release a held key (no modifiers).
void ReleaseHeldKey(char* self, int key) {
    char* sink;
    if (!ReleaseHeld(self, key, &sink)) return;
    if (sink == nullptr) return;
    const std::uint32_t code = sub_140857740(key);
    sub_14032a580(sink, code, 0, 0);
}

// 0x14006c810: release key 0x4000004f -> sink code 500007.
void ReleaseHeldKey4000004f(char* self) {
    char* sink;
    if (!ReleaseHeld(self, 0x4000004f, &sink)) return;
    if (sink == nullptr) return;
    sub_14032a580(sink, 500007, 0, 0);
}

// 0x14006c8d0: release key 0x20 -> sink code 32.
void ReleaseHeldKey20(char* self) {
    char* sink;
    if (!ReleaseHeld(self, 0x20, &sink)) return;
    if (sink == nullptr) return;
    sub_14032a580(sink, 32, 0, 0);
}

// 0x14006c980: release key 0x40000050 -> sink code 500006.
void ReleaseHeldKey40000050(char* self) {
    char* sink;
    if (!ReleaseHeld(self, 0x40000050, &sink)) return;
    if (sink == nullptr) return;
    sub_14032a580(sink, 500006, 0, 0);
}

// ---------------------------------------------------------------------------
// 0x14006ca50: leave the current state (+0xe08): per-state teardown, then
// clears +0xe08/+0xe0c and calls sub_1400f3f70(self+0xe90, 1, 1).
void LeaveState(char* self) {
    std::int32_t s = F(std::int32_t, 0xe08);
    if (s == 0) {
        if (F(std::uint8_t, 0x220d) == 0) return;
    } else {
        if (s == 2) {
            sub_1400fb620(self + 0xd318);
            s = F(std::int32_t, 0xe08);
        }
        if (s == 9) {
            sub_140357130(self + 0xd3c0);
            s = F(std::int32_t, 0xe08);
        }
        if (s == 1) {
            sub_140105c90(self + 0xd4e0);
            s = F(std::int32_t, 0xe08);
        }
        if (s == 3 && F(void*, 0xdb30) != nullptr && F(std::uint8_t, 0xdb9c) == 0) {
            char* conn = self + 0xdaf8;
            sub_14011c0f0(conn);
            sub_14011cde0(conn);
            F(std::uint8_t, 0xdb9c) = 1;
            const int now = sub_1400eeb70();
            void* p = F(void*, 0xdb30);
            F(std::int32_t, 0xdb84) = now;
            sub_1405f1340(p);
            sub_1405ed760(F(void*, 0xdb30), 0);
        }
    }
    F(std::uint64_t, 0xe08) = 0;
    sub_1400f3f70(self + 0xe90, 1, 1);
}

// ---------------------------------------------------------------------------
// 0x14006cb90: touch/click lambda {App** app, int* value}: pointer event at
// (pos[0], pos[1]); a click in the 1024x768-normalised rectangle
// x 340..684, y 580..633 calls LeaveState when no GUI owns the input
// (+0xc298 == 0) and the state is < 0 or > 6 (but not 9).
void* ClickLambda(char** cl, const float* pos) {
    char* app = cl[0];
    const float y = pos[1];
    const float x = pos[0];
    GB_FIELD(std::uint8_t, app, 0x11448) = 1;
    sub_1405d3270(0, x, y, 0);
    if (GB_FIELD(void*, app, 0xc298) == nullptr) {
        const std::int32_t s = GB_FIELD(std::int32_t, app, 0xe08);
        if (s != 0) {
            bool test;
            if (s > 6)
                test = s != 9;
            else
                test = !(s > 0);
            if (test) {
                const float nx = x * GB_G(const float, 0x140bbc698) /
                                 static_cast<float>(*GB_G(std::int32_t*, 0x140d099a0));
                if (nx >= GB_G(const float, 0x140bbc69c) && GB_G(const float, 0x140bbc6a0) >= nx) {
                    const float ny = y * GB_G(const float, 0x140bbc6a4) /
                                     static_cast<float>(*GB_G(std::int32_t*, 0x140d099b0));
                    if (ny >= GB_G(const float, 0x140bbc6a8) && GB_G(const float, 0x140bbc6ac) >= ny)
                        sub_14006ca50(app);
                }
            }
        }
    }
    GB_FIELD(std::uint8_t, cl[0], 0x11448) = 0;
    sub_1405d3270(1, pos[0], pos[1], 0);
    const std::int32_t v = *reinterpret_cast<std::int32_t*>(cl[1]);
    char* a = cl[0];
    GB_FIELD(std::int32_t, a, 0xca1c) += 1;
    GB_FIELD(std::int32_t, a, 0xca20) = v;
    return a;
}

// ---------------------------------------------------------------------------
// 0x14006ccd0: key-up handler for `key` with modifier word `mods`.
void KeyUp(char* self, int key, std::uint32_t mods) {
    if (F(std::int32_t, 0xe08) == 1 && F(void*, 0xd9e0) != nullptr && F(std::uint8_t, 0xd9fd) == 0 &&
        F(std::int32_t, 0xd9d8) == 0 &&
        static_cast<std::uint32_t>(sub_1400eeb70() - F(std::int32_t, 0xd9f8)) > 0x1f3 &&
        F(std::uint8_t, 0xd980) != 0 && F(std::uint8_t, 0xd990) != 0 && F(std::int32_t, 0xd994) == key) {
        const std::uint64_t k = sub_1403220d0(key, 0);
        sub_140329750(self + 0xd4e0, k);
    }
    if (F(std::int32_t, 0xcc00) == key) {
        F(std::int32_t, 0xcc00) = 0;
        F(std::uint8_t, 0xcc04) = 0;
    }
    sub_140062020(self, key, 0);
    if (F(char*, 0xcb38) == nullptr) return;
    {
        char* header = self + 0xcb30;
        char* cand = TreeLowerBound(header, key);
        if (cand == header || GB_FIELD(std::int32_t, cand, 0x20) > key) return;
        sub_140af1ff0(sub_140aec890(cand, header), 0x28);
    }
    F(std::uint64_t, 0xcb50) -= 1;
    if (F(char*, 0xcb68) != nullptr) {
        char* header = self + 0xcb60;
        char* cand = TreeLowerBound(header, key);
        if (cand != header && GB_FIELD(std::int32_t, cand, 0x20) <= key) {
            const std::int32_t which = GB_FIELD(std::int32_t, cand, 0x24);
            sub_140af1ff0(sub_140aec890(cand, header), 0x28);
            F(std::uint64_t, 0xcb80) -= 1;
            char* slot = self + static_cast<std::int64_t>(which) * 4;
            if (--GB_FIELD(std::int32_t, slot, 0xcb88) == 0)
                sub_14006b750(self, which, GB_FIELD(std::int32_t, slot, 0xcbc4), 0);
        }
    }
    if (key != 0x66) return;
    if (sub_14006c590(self) == 0) return;
    char* end = F(char*, 0xd7e0);
    char* it = F(char*, 0xd7d8);
    if (end == it) return;
    for (;;) {
        if (GB_FIELD(std::int32_t, it, 0) == 0x66 && GB_FIELD(std::uint16_t, it, 4) == 0xc0) break;
        it += 8;
        if (it == end) return;
    }
    if (end == it) return;
    if (static_cast<std::uint16_t>(sub_1403220d0(0x66, static_cast<std::uint16_t>(mods)) >> 32) != 0xc0)
        return;
    sub_14006beb0(self, 510000);
}

// ---------------------------------------------------------------------------
// 0x14006d020: create a 0xf8-byte entity named `name` owned by `self`
// (+0xd0), append it to the std::list at self+0x48 (size +0x58), position
// (x, 20), size (80, 80), zero vec4, attach a new 0x108-byte component and
// call sub_1402e5300(entity, v).
void* CreateNamedEntity(char* self, const char* name, float x, std::uint32_t v) {
    char* obj = static_cast<char*>(sub_140af2030(0xf8));
    RawString s;
    s.ptr = s.buf;
    std::uint64_t len;
    try {
        len = strlen(name);
        const std::uint64_t n = len;
        if (len > 0xf) {
            char* p = static_cast<char*>(sub_140ad2550(&s, &len, 0));
            s.ptr = p;
            s.cap = len;
            std::memcpy(p, name, n);
        } else if (len == 1) {
            s.buf[0] = *name;
        } else if (len != 0) {
            std::memcpy(s.buf, name, n);
        }
    } catch (...) {
        sub_140af1ff0(obj, 0xf8);
        throw;
    }
    s.ptr[len] = 0;
    s.len = len;
    try {
        sub_1405ea620(obj, &s);
    } catch (...) {
        sub_140acf650(&s);
        sub_140af1ff0(obj, 0xf8);
        throw;
    }
    GB_FIELD(char*, obj, 0xd0) = self;
    char* node;
    try {
        node = static_cast<char*>(sub_140af2030(0x18));
    } catch (...) {
        sub_140acf650(&s);
        throw;
    }
    GB_FIELD(char*, node, 0x10) = obj;
    const float y = GB_G(const float, 0x140bbc6b0);
    sub_140ae6730(node, self + 0x48);
    F(std::uint64_t, 0x58) += 1;
    if (s.ptr != s.buf) sub_140af1ff0(s.ptr, s.cap + 1);

    float pos[2] = {x, y};
    sub_1405fab70(obj, pos);
    std::uint64_t sz = 0x42a0000042a00000ull;
    sub_1405faa00(obj, &sz);
    alignas(16) std::uint64_t zero[2] = {0, 0};
    sub_1405f4700(obj, zero);
    char* comp = static_cast<char*>(sub_140af2030(0x108));
    try {
        sub_140616160(comp);
    } catch (...) {
        sub_140af1ff0(comp, 0x108);
        throw;
    }
    sub_1405e92c0(obj, comp);
    sub_1402e5300(obj, v);
    return obj;
}

// ---------------------------------------------------------------------------
// 0x14006d8d0: clear all held-key / touch state: the three key maps, the
// counters at +0xcb88..+0xcbc3, the touch text field, the GUI at +0x2220,
// the 0xf8-byte object at +0xc738, the std::function at +0xc740, and the
// fields at +0xcc06..+0xcc13.
void ClearHeldInput(char* self) {
    char* n = F(char*, 0xcb08);
    while (n != nullptr) {
        sub_14008b790(GB_FIELD(void*, n, 0x18));
        char* next = GB_FIELD(char*, n, 0x10);
        sub_140af1ff0(n, 0x28);
        n = next;
    }
    n = F(char*, 0xcb38);
    F(char*, 0xcb08) = nullptr;
    F(char*, 0xcb10) = self + 0xcb00;
    F(char*, 0xcb18) = self + 0xcb00;
    F(std::uint64_t, 0xcb20) = 0;
    while (n != nullptr) {
        sub_14008b790(GB_FIELD(void*, n, 0x18));
        char* next = GB_FIELD(char*, n, 0x10);
        sub_140af1ff0(n, 0x28);
        n = next;
    }
    n = F(char*, 0xcb68);
    F(char*, 0xcb38) = nullptr;
    F(char*, 0xcb40) = self + 0xcb30;
    F(char*, 0xcb48) = self + 0xcb30;
    F(std::uint64_t, 0xcb50) = 0;
    while (n != nullptr) {
        sub_14008b940(GB_FIELD(void*, n, 0x18));
        char* next = GB_FIELD(char*, n, 0x10);
        sub_140af1ff0(n, 0x28);
        n = next;
    }
    F(char*, 0xcb68) = nullptr;
    std::memset(self + 0xcba8, 0, 16);
    F(char*, 0xcb70) = self + 0xcb60;
    F(char*, 0xcb78) = self + 0xcb60;
    F(std::uint64_t, 0xcb80) = 0;
    F(std::int32_t, 0xcc00) = 0;
    F(std::uint8_t, 0xcc04) = 0;
    std::memset(self + 0xcb88, 0, 16);
    std::memset(self + 0xcb98, 0, 16);
    std::memset(self + 0xcbb4, 0, 16);
    if (F(void*, 0xd9e0) != nullptr && F(std::uint8_t, 0xd9fd) == 0 && F(std::uint8_t, 0xd980) != 0) {
        char* text = F(char*, 0xd9b8);
        F(std::uint8_t, 0xd980) = 0;
        F(std::uint8_t, 0xd990) = 0;
        *text = 0;
        F(std::uint64_t, 0xd9c0) = 0;
        sub_140328170(self + 0xd4e0);
    }
    sub_1401a7c70(self + 0x2220);
    char* obj = F(char*, 0xc738);
    F(char*, 0xc738) = nullptr;
    if (obj != nullptr) {
        sub_1405f0550(obj);
        sub_140af1ff0(obj, 0xf8);
    }
    using Manager = void (*)(void* dst, void* src, int op);
    Manager mgr = F(Manager, 0xc750);
    F(std::uint8_t, 0xc760) = 0;
    if (mgr != nullptr) {
        mgr(self + 0xc740, self + 0xc740, 3);
        std::memset(self + 0xc750, 0, 16);
    }
    F(std::uint8_t, 0xcc06) = 0;
    F(std::int32_t, 0xcc08) = 0;
    F(std::int64_t, 0xcc0c) = -1;
}

#undef F

}  // namespace gt::app

GB_HOOK(0x14006c660, gt::app::ReleaseHeldKeyMods)
GB_HOOK(0x14006c750, gt::app::ReleaseHeldKey)
GB_HOOK(0x14006c810, gt::app::ReleaseHeldKey4000004f)
GB_HOOK(0x14006c8d0, gt::app::ReleaseHeldKey20)
GB_HOOK(0x14006c980, gt::app::ReleaseHeldKey40000050)
GB_HOOK(0x14006ca50, gt::app::LeaveState)
GB_HOOK(0x14006cb90, gt::app::ClickLambda)
GB_HOOK(0x14006ccd0, gt::app::KeyUp)
GB_HOOK(0x14006d020, gt::app::CreateNamedEntity)
GB_HOOK(0x14006d8d0, gt::app::ClearHeldInput)
