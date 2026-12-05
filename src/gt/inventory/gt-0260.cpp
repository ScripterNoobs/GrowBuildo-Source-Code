// Batch gt-0260 (work/batches.json index 259): gt-app functions at
// 0x1403ad1b0..0x1403ae3c1 around App::OnGemButtonPressed (std::function
// managers / invokers of its lambdas), dialog element lookups on the object
// at App+0xb738 (vector of 0xe0-byte elements returned by 0x1408f3a30),
// "custom_small_lock" / "custom_backpack_upgrade" checks and the two
// SDL_GetKeyboardFocus based input predicates.
// Translated from the disassembly (chunks/1403a6a90.asm, out/cache/text.dis);
// Hex-Rays used as a hint only.  The App object is not modelled yet, every
// field is reached through GB_FIELD with the observed offset.
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_inventory.hpp>

extern "C" {
// runtime / CRT
void sub_140af1ff0(void* p, std::uint64_t size);  // operator delete(void*, size_t)
void* sub_140af2030(std::uint64_t size);          // operator new(size_t)
void sub_140acf650(void* str);                    // std::string::_M_dispose
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // _M_create
void* sub_140ad0ee0(void* str, const char* s);    // std::string::append(const char*)
void sub_140ad27c0(void* dst, void* src);         // std::string(std::string&&)
std::uint64_t sub_140a3ac60(const void* str, const char* s, std::uint64_t pos,
                            std::uint64_t n);     // std::string::find(const char*, pos, n)
void sub_140ad2440(void* dst, const void* src);   // std::string::_M_assign
std::uint64_t strlen(const char* s);
void* memcpy(void* d, const void* s, std::uint64_t n);
int memcmp(const void* a, const void* b, std::uint64_t n);
void* SDL_GetKeyboardFocus();

// original code
std::uint64_t sub_140305160(const char* fmt, ...);  // logger
void sub_140001770(void* out_str, std::uint32_t v);  // std::to_string(unsigned)
std::uint64_t sub_140061ac0(void* game, float x, float y);
void sub_1405d3270(int phase, float x, float y, int finger);
void* sub_1405e9310(void* obj, void* name);
void* sub_1405e98f0(void* obj, void* name);
void* sub_1405fa930(void* out_xy, void* obj);
void* sub_1405faf30(void* out_xy, void* obj, void* arg);
void sub_1408f3a30(void* out_vec, void* obj);
void sub_1408ed6c0(void* out32, void* obj);
void sub_1403a0ff0(void* vec);  // ~vector<element> (out-of-line)
std::uint64_t sub_140582460(void* obj, void* out_rect, void* a3);
std::uint64_t sub_1402ad230(void* p);
}

namespace gt::inventory {

namespace {

#define F(T, base, off) GB_FIELD(T, base, off)

constexpr std::uint64_t kNpos = ~0ull;

// Inlined ~std::string (normal path).
inline void DisposeInline(CxxString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->capacity + 1);
}

// Landing pad of a local std::string: _M_dispose on unwind.
struct StrGuard {
    CxxString* s;
    bool armed = true;
    ~StrGuard() {
        if (armed) sub_140acf650(s);
    }
};

// Inlined std::string(const char*) as the original builds it.
inline void BuildStr(CxxString* s, const char* p) {
    s->ptr = s->buf;
    std::uint64_t len = strlen(p);
    const std::uint64_t n = len;
    if (len > 0xf) {
        char* m = sub_140ad2550(s, &len, 0);
        s->ptr = m;
        s->capacity = len;
        memcpy(m, p, n);
    } else if (len == 1) {
        s->buf[0] = *p;
    } else if (len != 0) {
        memcpy(s->buf, p, n);
    }
    s->ptr[len] = 0;
    s->length = len;
}

// std::vector of 0xe0-byte dialog elements (strings at +0xa0 and +0xc0).
struct ElemVec {
    char* begin;
    char* end;
    char* cap;
};

inline void DisposeAt(char* str) {
    if (F(char*, str, 0) != str + 0x10) sub_140af1ff0(F(char*, str, 0), F(std::uint64_t, str, 0x10) + 1);
}

// Inlined ~vector<element>.
inline void DestroyElems(ElemVec* v) {
    char* b = v->begin;
    for (char* p = b; p != v->end; p += 0xe0) {
        DisposeAt(p + 0xc0);
        DisposeAt(p + 0xa0);
    }
    if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(v->cap - b));
}

struct VecGuard {
    ElemVec* v;
    bool armed = true;
    ~VecGuard() {
        if (armed) sub_1403a0ff0(v);
    }
};

// Shared tail of the "press at position" lambdas.
inline void PressAt(void* game_ref, float x, float y) {
    sub_140061ac0(F(void*, game_ref, 0), x, y);
    F(std::uint8_t, F(char*, game_ref, 0), 0x11448) = 0;
    sub_1405d3270(1, x, y, 0);
}

// App+0xba28 / +0xba30: the dialog object to search for a named element.
inline void* DialogFor(char* app) {
    char* d = F(char*, app, 0xba28);
    if (d != nullptr && F(std::uint8_t, d, 0x1b9) != 0) return F(void*, d, 0x3a0);
    return F(void*, app, 0xba30);
}

}  // namespace

// 0x1403ad1b0: std::function manager of
// App::OnGemButtonPressed(bool)::{lambda(int, std::string const&)#1} (local storage, 16 bytes).
std::uint64_t GemLambda1_Manager(void** dest, void* src, int op) {
    if (op == 0) {
        dest[0] = GB_GP(void, 0x140c3a200);  // typeinfo
    } else if (op == 1) {
        dest[0] = src;
    } else if (op == 2) {
        std::memcpy(dest, src, 16);
    }
    return 0;
}

// 0x1403ad1f0: lambda invoker: log("%s", str.c_str()).
std::uint64_t sub_1403ad1f0(const void* /*functor*/, char** str) {
    return sub_140305160(GB_GP(const char, 0x140c37420), *str);
}

// 0x1403ad200: lambda invoker: press at the given position.
void sub_1403ad200(void** functor, const Vec2f* pos) {
    float x = pos->x;
    float y = pos->y;
    sub_140061ac0(functor[0], x, y);
    x = pos->x;
    y = pos->y;
    F(std::uint8_t, functor[0], 0x11448) = 0;
    sub_1405d3270(1, x, y, 0);
}

// 0x1403ad250: centre of the named element of the active dialog, (-1,-1) if none.
Vec2f* sub_1403ad250(Vec2f* result, char* app, const char* name) {
    void* dlg = DialogFor(app);
    if (dlg != nullptr) {
        CxxString s;
        BuildStr(&s, name);
        void* e = sub_1405e9310(dlg, &s);
        DisposeInline(&s);
        if (e != nullptr) {
            Vec2f size;
            sub_1405fa930(&size, e);
            const float hx = size.x * 0.5f;
            const float hy = size.y * 0.5f;
            std::uint64_t zero = 0;
            Vec2f off;
            sub_1405faf30(&off, e, &zero);
            result->x = hx + off.x;
            result->y = hy + off.y;
            return result;
        }
    }
    result->x = -1.0f;
    result->y = -1.0f;
    return result;
}

// 0x1403ad3f0: lambda: press the centre of the named element if it is on screen.
std::uint64_t sub_1403ad3f0(void*** closure, const char* name) {
    char* app = static_cast<char*>(*closure[0]);
    void* dlg = DialogFor(app);
    if (dlg == nullptr) return 0;
    CxxString s;
    BuildStr(&s, name);
    void* e = sub_1405e9310(dlg, &s);
    DisposeInline(&s);
    if (e == nullptr) return 0;
    Vec2f size;
    sub_1405fa930(&size, e);
    const float hx = 0.5f * size.x;
    const float sy = size.y;
    std::uint64_t zero = 0;
    Vec2f off;
    sub_1405faf30(&off, e, &zero);
    const float x = hx + off.x;
    if (0.0f > x) return 0;
    const float y = 0.5f * sy + off.y;
    if (0.0f > y) return 0;
    PressAt(closure[1], x, y);
    return 1;
}

// 0x1403ad600: atexit destructor of the std::string at 0x140deebb8.
void sub_1403ad600() {
    char* p = GB_G(char*, 0x140deebb8);
    if (p != GB_GP(char, 0x140deebc8)) sub_140af1ff0(p, GB_G(std::uint64_t, 0x140deebc8) + 1);
}

// 0x1403ad630: atexit destructor of the std::string at 0x140deeb28.
void sub_1403ad630() {
    char* p = GB_G(char*, 0x140deeb28);
    if (p != GB_GP(char, 0x140deeb38)) sub_140af1ff0(p, GB_G(std::uint64_t, 0x140deeb38) + 1);
}

// 0x1403ad660: is the active dialog the "custom_small_lock" purchase dialog
// for `count` locks ("<100*count> Gems" / "<count> Small Lock")?
bool sub_1403ad660(char* app, std::int32_t count) {
    char* d = F(char*, app, 0xba28);
    if (d == nullptr) return false;
    if (F(std::uint8_t, d, 0x1b9) == 0) return false;
    if (F(std::uint8_t, d, 0x1c9) == 0) return false;
    if (F(std::uint64_t, d, 0x280) != 17) return false;
    char* n = F(char*, d, 0x278);
    if (((F(std::uint64_t, n, 0) ^ 0x735f6d6f74737563ull) | (F(std::uint64_t, n, 8) ^ 0x636f6c5f6c6c616dull)) != 0)
        return false;
    if (F(std::uint8_t, n, 0x10) != 0x6b) return false;
    if (F(std::int32_t, d, 0x300) != 100) return false;
    if (F(std::int32_t, d, 0x30c) != 1) return false;
    if (F(std::int32_t, d, 0x338) != count) return false;
    if (count != F(std::int32_t, d, 0x33c)) return false;
    const std::uint32_t gems = static_cast<std::uint32_t>(count) * 100u;
    if (F(std::uint64_t, d, 0x340) != static_cast<std::uint64_t>(gems)) return false;

    CxxString a;  // to_string(gems)
    sub_140001770(&a, gems);
    StrGuard ga{&a};
    CxxString b;  // a + " Gems"
    sub_140ad27c0(&b, sub_140ad0ee0(&a, GB_GP(const char, 0x140c37435)));
    StrGuard gb{&b};
    bool result = false;
    if (sub_140a3ac60(d + 0x348, b.ptr, 0, b.length) != kNpos) {
        CxxString c;  // to_string(count)
        sub_140001770(&c, static_cast<std::uint32_t>(count));
        StrGuard gc{&c};
        CxxString e;  // c + " Small Lock"
        sub_140ad27c0(&e, sub_140ad0ee0(&c, GB_GP(const char, 0x140c3743b)));
        const std::uint64_t pos = sub_140a3ac60(d + 0x368, e.ptr, 0, e.length);
        sub_140acf650(&e);
        gc.armed = false;
        DisposeInline(&c);
        result = pos != kNpos;
    }
    gb.armed = false;
    DisposeInline(&b);
    ga.armed = false;
    DisposeInline(&a);
    return result;
}

// 0x1403ad8a0: value (+0x88) of the "custom_backpack_upgrade" entry of the
// vector at App+0xb888 (stride 0xc0), -1 when absent.
std::int32_t sub_1403ad8a0(char* app) {
    char* end = F(char*, app, 0xb890);
    char* p = F(char*, app, 0xb888);
    if (p == end) return -1;
    for (;;) {
        if (F(std::uint64_t, p, 8) == 0x17) {
            char* s = F(char*, p, 0);
            if (((F(std::uint64_t, s, 0) ^ 0x625f6d6f74737563ull) | (F(std::uint64_t, s, 8) ^ 0x5f6b6361706b6361ull)) == 0 &&
                F(std::uint64_t, s, 0xf) == 0x656461726770755full)
                return F(std::int32_t, p, 0x88);
        }
        p += 0xc0;
        if (end == p) return -1;
    }
}

// 0x1403ad930: std::function manager of
// App::OnGemButtonPressed(bool)::{lambda(bool)#1} (heap storage, 24 bytes).
std::uint64_t GemLambdaBool_Manager(void** dest, void** src, int op) {
    if (op == 0) {
        dest[0] = GB_GP(void, 0x140c3a1f0);  // typeinfo
    } else if (op == 1) {
        dest[0] = src[0];
    } else if (op == 2) {
        char* s = static_cast<char*>(src[0]);
        char* m = static_cast<char*>(sub_140af2030(0x18));
        std::memcpy(m, s, 16);
        F(std::uint64_t, m, 0x10) = F(std::uint64_t, s, 0x10);
        dest[0] = m;
    } else if (op == 3) {
        if (dest[0] != nullptr) sub_140af1ff0(dest[0], 0x18);
    }
    return 0;
}

// 0x1403ad9c0: centre (float) of the type-5 element with id (+0x88) == id, (-1,-1) if none.
Vec2f* sub_1403ad9c0(Vec2f* result, char* app, std::int32_t id) {
    void* obj = F(void*, app, 0xb738);
    if (obj != nullptr) {
        ElemVec v;
        sub_1408f3a30(&v, obj);
        for (char* p = v.begin; p != v.end; p += 0xe0) {
            if (F(std::int32_t, p, 0) == 5 && F(std::int32_t, p, 0x88) == id) {
                const double h = 0.5;
                result->x = static_cast<float>(h * F(double, p, 0x18) + F(double, p, 0x8));
                result->y = static_cast<float>(h * F(double, p, 0x20) + F(double, p, 0x10));
                DestroyElems(&v);
                return result;
            }
        }
        DestroyElems(&v);
    }
    result->x = -1.0f;
    result->y = -1.0f;
    return result;
}

// 0x1403adb60: rect of the type-3 element (+0x8c == 3) into `a`, rect of the
// "SPIN NOW!" / "20 World Locks" element into `b`; true when b.x lies right
// of the centre of a.
bool sub_1403adb60(char* app, double* a, double* b) {
    void* obj = F(void*, app, 0xb738);
    if (obj == nullptr) return false;
    ElemVec v;
    sub_1408f3a30(&v, obj);
    for (char* p = v.begin; p != v.end; p += 0xe0) {
        const std::int32_t type = F(std::int32_t, p, 0);
        if (type == 3) {
            if (F(std::int32_t, p, 0x8c) == 3) std::memcpy(a, p + 8, 32);
        } else if (type == 6 && F(std::int32_t, p, 0x98) == 8 && F(std::uint64_t, p, 0xa8) == 9) {
            char* s1 = F(char*, p, 0xa0);
            if (F(std::uint64_t, s1, 0) == 0x574f4e204e495053ull && F(std::uint8_t, s1, 8) == 0x21 &&
                F(std::uint64_t, p, 0xc8) == 0xe) {
                char* s2 = F(char*, p, 0xc0);
                if (F(std::uint64_t, s2, 0) == 0x646c726f57203032ull && F(std::uint64_t, s2, 6) == 0x736b636f4c20646cull)
                    std::memcpy(b, p + 8, 32);
            }
        }
    }
    DestroyElems(&v);
    const double w = a[2];
    if (w > 0.0 && a[3] > 0.0 && b[2] > 0.0) return b[0] > w * 0.5 + a[0];
    return false;
}

// 0x1403add40: lambda: press the centre of the type-6/kind-4 element labelled `label`.
std::uint64_t sub_1403add40(void** closure, const char* label) {
    void* obj = F(void*, closure[0], 0xb738);
    if (obj == nullptr) return 0;
    ElemVec v;
    sub_1408f3a30(&v, obj);
    VecGuard g{&v};
    for (char* p = v.begin; p != v.end; p += 0xe0) {
        if (F(std::int32_t, p, 0) != 6 || F(std::int32_t, p, 0x98) != 4) continue;
        const std::uint64_t len = F(std::uint64_t, p, 0xa8);
        if (len != strlen(label)) continue;
        if (len != 0 && memcmp(F(char*, p, 0xa0), label, len) != 0) continue;
        const double h = 0.5;
        const double yd = F(double, p, 0x20) * h + F(double, p, 0x10);
        const double xd = h * F(double, p, 0x18) + F(double, p, 0x8);
        const float y = static_cast<float>(yd);
        const float x = static_cast<float>(xd);
        PressAt(closure[1], x, y);
        g.armed = false;
        sub_1403a0ff0(&v);
        return 1;
    }
    g.armed = false;
    DestroyElems(&v);
    return 0;
}

// 0x1403adf00: screen rect of the first "LuaDialogRender" component that
// reports one; writes an anchor point and a size factor.  Returns the
// component call's result (rax) or 0.
std::uint64_t sub_1403adf00(char* app, void* a2, Vec2f* anchor, float* scale) {
    void** p30 = F(void**, app, 0xbd30);
    if (p30 == nullptr || p30[0] == nullptr) return 0;
    if (F(std::uint8_t, app, 0xbd70) != 0) return 0;
    char* owner = F(char*, app, 0xbd80);
    if (owner == nullptr) return 0;
    if (F(std::uint64_t, app, 0xbd00) != 0) return 0;
    char* head = owner + 0x48;
    char* node = F(char*, head, 0);
    if (node == head) return 0;
    float rect[4];
    std::uint64_t result;
    for (;;) {
        void* item = F(void*, node, 0x10);
        CxxString s;
        s.ptr = s.buf;
        std::memcpy(s.buf, "LuaDialogRender", 16);
        s.length = 0xf;
        void* comp;
        {
            StrGuard gs{&s};
            comp = sub_1405e98f0(item, &s);
            gs.armed = false;
        }
        DisposeInline(&s);
        if (comp != nullptr) {
            rect[0] = rect[1] = rect[2] = rect[3] = 0.0f;
            result = sub_140582460(comp, rect, a2);
            if (static_cast<std::uint8_t>(result) != 0) break;
        }
        node = F(char*, node, 0);
        if (head == node) return 0;
    }
    const float w = rect[2] - rect[0];
    if (0.0f >= w) return 0;
    const float h = rect[3] - rect[1];
    if (0.0f >= h) return 0;
    if (anchor != nullptr) {
        anchor->x = w * 0.7f + rect[0];
        anchor->y = h * 0.45f + rect[1];
    }
    if (scale != nullptr) *scale = h * 0.24f;
    return result;
}

// 0x1403ae0b0: snapshot of the dialog object at App+0xb738 into the globals
// at 0x140deeb60..0x140deebd9; true when the type-6/kind-3 element's byte
// (+0x80) is 0xff.
bool sub_1403ae0b0(void** closure) {
    char* app = static_cast<char*>(closure[0]);
    char* obj = F(char*, app, 0xb738);
    if (obj == nullptr) return false;
    GB_G(char*, 0x140deeb60) = obj;
    std::uint8_t tmp[32];
    sub_1408ed6c0(tmp, obj);
    std::memcpy(GB_GP(char, 0x140deeb68), tmp, 16);
    GB_G(std::uint64_t, 0x140deeba8) = F(std::uint64_t, app, 0xb708);
    std::memcpy(GB_GP(char, 0x140deeb78), tmp + 16, 16);
    GB_G(double, 0x140deebb0) = F(double, obj, 0x140);
    sub_140ad2440(GB_GP(char, 0x140deebb8), obj + 0xe8);
    GB_G(std::uint16_t, 0x140deebd8) = 1;
    ElemVec v;
    sub_1408f3a30(&v, obj);
    for (char* p = v.begin; p != v.end; p += 0xe0) {
        if (F(std::int32_t, p, 0) == 6 && F(std::int32_t, p, 0x98) == 3) {
            const std::uint32_t val = F(std::uint32_t, p, 0x80);
            std::memcpy(GB_GP(char, 0x140deeb88), p + 0x8, 16);
            std::memcpy(GB_GP(char, 0x140deeb98), p + 0x18, 16);
            DestroyElems(&v);
            return static_cast<std::uint8_t>(val) == 0xff;
        }
    }
    DestroyElems(&v);
    return false;
}

// 0x1403ae2a0: keyboard-focus predicate A.
std::uint64_t sub_1403ae2a0(char** closure) {
    if (SDL_GetKeyboardFocus() == nullptr) return 0;
    char* app = closure[0];
    void** p = F(void**, app, 0xbd30);
    if (p != nullptr && p[0] != nullptr) return 0;
    if (F(std::uint64_t, app, 0xbd48) != F(std::uint64_t, app, 0xbd40)) return 0;
    if (F(std::uint64_t, app, 0xbd60) != F(std::uint64_t, app, 0xbd58)) return 0;
    void** q = F(void**, app, 0xbab8);
    if (q != nullptr && q[0] != nullptr) return 0;
    if (F(std::uint64_t, app, 0xd648) != 0) return 0;
    if (F(std::uint64_t, app, 0xc590) != 0) return 0;
    return static_cast<std::uint32_t>(F(std::uint8_t, app, 0x1e4)) ^ 1u;
}

// 0x1403ae330: keyboard-focus predicate B.
std::uint64_t sub_1403ae330(char** closure) {
    if (SDL_GetKeyboardFocus() == nullptr) return 0;
    char* app = closure[0];
    if (F(std::uint64_t, app, 0xb980) != 0) return 0;
    char* d = F(char*, app, 0xba28);
    if (d != nullptr && F(std::uint8_t, d, 0x1b9) != 0) return 0;
    if (F(std::uint64_t, app, 0xba30) != 0) return 0;
    const std::uint64_t r = sub_1402ad230(app + 0xbb38);
    if (static_cast<std::uint8_t>(r) != 0) return 0;
    void** q = F(void**, app, 0xbab8);
    if (q != nullptr && q[0] != nullptr) return r;
    if (F(std::uint64_t, app, 0xd648) != 0) return r;
    if (F(std::uint64_t, app, 0xc590) != 0) return r;
    return static_cast<std::uint32_t>(F(std::uint8_t, app, 0x1e4)) ^ 1u;
}

}  // namespace gt::inventory

GB_HOOK(0x1403ad1b0, gt::inventory::GemLambda1_Manager)
GB_HOOK(0x1403ad1f0, gt::inventory::sub_1403ad1f0)
GB_HOOK(0x1403ad200, gt::inventory::sub_1403ad200)
GB_HOOK(0x1403ad250, gt::inventory::sub_1403ad250)
GB_HOOK(0x1403ad3f0, gt::inventory::sub_1403ad3f0)
GB_HOOK(0x1403ad600, gt::inventory::sub_1403ad600)
GB_HOOK(0x1403ad630, gt::inventory::sub_1403ad630)
GB_HOOK(0x1403ad660, gt::inventory::sub_1403ad660)
GB_HOOK(0x1403ad8a0, gt::inventory::sub_1403ad8a0)
GB_HOOK(0x1403ad930, gt::inventory::GemLambdaBool_Manager)
GB_HOOK(0x1403ad9c0, gt::inventory::sub_1403ad9c0)
GB_HOOK(0x1403adb60, gt::inventory::sub_1403adb60)
GB_HOOK(0x1403add40, gt::inventory::sub_1403add40)
GB_HOOK(0x1403adf00, gt::inventory::sub_1403adf00)
GB_HOOK(0x1403ae0b0, gt::inventory::sub_1403ae0b0)
GB_HOOK(0x1403ae2a0, gt::inventory::sub_1403ae2a0)
GB_HOOK(0x1403ae330, gt::inventory::sub_1403ae330)
