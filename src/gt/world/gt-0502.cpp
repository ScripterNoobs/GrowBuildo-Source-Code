// Batch gt-0502 (index 501): 0x140861560 .. 0x1408687e0.
// Tile-id predicates, a tile overlay sprite draw routine driven by a
// std::function context, seven std::_Rb_tree::_M_copy<_Alloc_node>
// instances (48-byte nodes, 16-byte values) and the member-wise copy
// constructors of three aggregates made of std::function members, maps and
// sub-objects.  Translated from the assembly (out/cache/text.dis),
// cross-checked with Hex-Rays.  Exception cleanup follows the landing pads:
// members constructed so far are destroyed in reverse order and the
// exception is rethrown.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// runtime
void* sub_140af2030(std::uint64_t size);  // operator new(size_t)
[[noreturn]] void sub_140b99cb0();        // std::__throw_bad_function_call

// _Rb_tree::_M_erase instances (one per map type)
void sub_140244370(void* node);
void sub_140244520(void* node);
void sub_1402446d0(void* node);
void sub_1402420a0(void* node);
void sub_1402441c0(void* node);
void sub_140244880(void* node);
void sub_140244010(void* node);

// _Rb_tree::_M_copy<_Alloc_node> instances (this file)
void* sub_1408680e0(void* x, void* p);
void* sub_1408681e0(void* x, void* p);
void* sub_1408682e0(void* x, void* p);
void* sub_1408683e0(void* x, void* p);
void* sub_1408684e0(void* x, void* p);
void* sub_1408685e0(void* x, void* p);
void* sub_1408686e0(void* x, void* p);

// sub-object copy constructors / destructors
void sub_1408675c0(void* dst, const void* src);   // 9 x std::function + qword (this file)
void sub_140867a60(void* dst, const void* src);   // 0x2f8 aggregate (this file)
void sub_1401be910(void* dst, const void* src);   // 0x160 sub-object copy
void sub_14035c6e0(void* dst, const void* src);   // 0x108 sub-object copy
void sub_14015e3e0(void* dst, const void* src);   // std::function copy (out of line)
void sub_1401bee80(void* dst, const void* src);   // 0x210 sub-object copy
void sub_1401b4e20(void* obj);                    // ~(9 x std::function + qword)
void sub_14002e8e0(void* obj);                    // ~0x160 sub-object
void sub_1401b4f30(void* obj);                    // ~0x2f8 aggregate
void sub_140191460(void* obj);                    // ~0x108 sub-object
void sub_1401b5420(void* obj);                    // ~0x210 sub-object

// game code
void* sub_14035c660(void* ctx, std::int32_t id);
std::uint32_t sub_1407ca770(void* ent, std::uint32_t prop);
}

namespace gt::world {

namespace {

using u8 = std::uint8_t;
using i32 = std::int32_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;

template <class T>
inline T& F(const void* base, std::size_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(base) + off);
}
inline char* At(const void* base, std::size_t off) {
    return reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(base) + off);
}

inline float AsFloat(u32 v) {
    float f;
    std::memcpy(&f, &v, sizeof f);
    return f;
}

struct V2 {
    float x;
    float y;
};

using Manager = void (*)(void* dst, const void* src, i32 op);

// std::function copy constructor (manager op 2 = __clone_functor).
inline void FnCopy(char* dst, const char* src) {
    Manager m = F<Manager>(src, 0x10);
    F<u64>(dst, 0x10) = 0;
    F<u64>(dst, 0x18) = 0;
    F<u64>(dst, 0x00) = 0;
    F<u64>(dst, 0x08) = 0;
    if (m != nullptr) {
        m(dst, src, 2);
        F<u64>(dst, 0x10) = F<u64>(src, 0x10);
        F<u64>(dst, 0x18) = F<u64>(src, 0x18);
    }
}

// ~_Function_base (manager op 3 = __destroy_functor).
inline void FnDestroy(char* dst) {
    Manager m = F<Manager>(dst, 0x10);
    if (m != nullptr) m(dst, dst, 3);
}

using RbCopyFn = void* (*)(void* x, void* p);
using RbEraseFn = void (*)(void* node);

// std::map copy constructor with the header at hdr (color, root, leftmost,
// rightmost, count at +0/+8/+0x10/+0x18/+0x20).
inline void MapCopy(char* hdr, const char* shdr, RbCopyFn copy) {
    F<u64>(hdr, 0x08) = 0;
    char* sroot = F<char*>(shdr, 0x08);
    F<i32>(hdr, 0x00) = 0;
    F<char*>(hdr, 0x10) = hdr;
    F<char*>(hdr, 0x18) = hdr;
    F<u64>(hdr, 0x20) = 0;
    if (sroot != nullptr) {
        char* root = static_cast<char*>(copy(sroot, hdr));
        char* x = root;
        char* l;
        do {
            l = x;
            x = F<char*>(x, 0x10);
        } while (x != nullptr);
        F<char*>(hdr, 0x10) = l;
        x = root;
        char* r;
        do {
            r = x;
            x = F<char*>(x, 0x18);
        } while (x != nullptr);
        u64 n = F<u64>(shdr, 0x20);
        F<char*>(hdr, 0x18) = r;
        F<char*>(hdr, 0x08) = root;
        F<u64>(hdr, 0x20) = n;
    }
}

// Member construction steps of the copy constructors below.
enum : u8 { kFn, kFnCall, kMap, kObj, kQword };

using ObjCopyFn = void (*)(void* dst, const void* src);
using ObjDtorFn = void (*)(void* obj);

struct Step {
    u8 kind;
    u32 off;          // member offset (header offset for kMap)
    RbCopyFn copy;    // kMap
    RbEraseFn erase;  // kMap
    ObjCopyFn ocopy;  // kObj, kFnCall
    ObjDtorFn odtor;  // kObj
};

constexpr Step Fn(u32 off) { return {kFn, off, nullptr, nullptr, nullptr, nullptr}; }
constexpr Step FnCall(u32 off, ObjCopyFn c) { return {kFnCall, off, nullptr, nullptr, c, nullptr}; }
constexpr Step Map(u32 hdr, RbCopyFn c, RbEraseFn e) { return {kMap, hdr, c, e, nullptr, nullptr}; }
constexpr Step Obj(u32 off, ObjCopyFn c, ObjDtorFn d) { return {kObj, off, nullptr, nullptr, c, d}; }
constexpr Step Qword(u32 off) { return {kQword, off, nullptr, nullptr, nullptr, nullptr}; }

inline void DoStep(char* dst, const char* src, const Step& s) {
    switch (s.kind) {
    case kFn: FnCopy(dst + s.off, src + s.off); break;
    case kFnCall: s.ocopy(dst + s.off, src + s.off); break;
    case kMap: MapCopy(dst + s.off, src + s.off, s.copy); break;
    case kObj: s.ocopy(dst + s.off, src + s.off); break;
    case kQword: F<u64>(dst, s.off) = F<u64>(src, s.off); break;
    }
}

inline void UndoStep(char* dst, const Step& s) {
    switch (s.kind) {
    case kFn:
    case kFnCall: FnDestroy(dst + s.off); break;
    case kMap: s.erase(F<void*>(dst, s.off + 8)); break;
    case kObj: s.odtor(dst + s.off); break;
    case kQword: break;
    }
}

template <std::size_t N>
inline void RunSteps(char* dst, const char* src, const Step (&steps)[N]) {
    std::size_t done = 0;
    try {
        for (; done < N; ++done) DoStep(dst, src, steps[done]);
    } catch (...) {
        while (done != 0) UndoStep(dst, steps[--done]);
        throw;
    }
}

// _Rb_tree::_M_copy<false, _Alloc_node>: node = {color, parent, left, right,
// 16-byte value}.  Right subtrees recurse, the left spine is a loop; on an
// exception the partial copy is erased and the exception rethrown.
inline char* RbCloneNode(const char* x) {
    char* n = static_cast<char*>(sub_140af2030(0x30));
    std::memcpy(n + 0x20, x + 0x20, 16);
    F<i32>(n, 0x00) = F<i32>(x, 0x00);
    F<u64>(n, 0x18) = 0;
    F<u64>(n, 0x10) = 0;
    return n;
}

inline void* RbCopy(const char* x, char* p, RbCopyFn self, RbEraseFn erase) {
    char* top = RbCloneNode(x);
    F<char*>(top, 0x08) = p;
    try {
        if (F<char*>(x, 0x18) != nullptr) F<void*>(top, 0x18) = self(F<char*>(x, 0x18), top);
        p = top;
        x = F<char*>(x, 0x10);
        while (x != nullptr) {
            char* y = RbCloneNode(x);
            F<char*>(p, 0x10) = y;
            F<char*>(y, 0x08) = p;
            if (F<char*>(x, 0x18) != nullptr) F<void*>(y, 0x18) = self(F<char*>(x, 0x18), y);
            p = y;
            x = F<char*>(x, 0x10);
        }
    } catch (...) {
        erase(top);
        throw;
    }
    return top;
}

// Context object passed to the draw routine: std::function members.
//   +0x00  entity lookup  void*(int)
//   +0x20  counter        u32(int)
//   +0xe0  prepare        void()
inline char* CtxEntity(char* ctx, i32 key) {
    if (F<void*>(ctx, 0x10) == nullptr) sub_140b99cb0();
    return F<char* (*)(void*, i32*)>(ctx, 0x18)(ctx, &key);
}
inline void CtxPrepare(char* ctx) {
    if (F<void*>(ctx, 0xf0) == nullptr) sub_140b99cb0();
    F<void (*)(void*)>(ctx, 0xf8)(ctx + 0xe0);
}
inline char* Resolve(char* ent) {
    char* p = F<char*>(ent, 0x1200);
    return p != nullptr ? p : ent;
}

constexpr Step kStepsFn9[] = {
    Fn(0x000), Fn(0x020), Fn(0x040), Fn(0x060), Fn(0x080),
    Fn(0x0a0), Fn(0x0c0), Fn(0x0e0), Fn(0x100), Qword(0x120),
};

}  // namespace

extern "C" void sub_1407a6a30(u64 a, i32 b, i32 c, V2 pos, V2 scale, i32 d, u32 color, i32 e,
                              u64 f, u32 g, void* fn);
extern "C" void sub_1407a6de0(void* a, i32 b, i32 c, V2 pos, V2 scale, u32 color, i32 d, u64 e,
                              u32 g, i32 h, void* fn);

// 0x1408658a0: tile id predicate (ranges, or-masked ids, table @0x140d04410).
bool IsTileIdA_1408658a0(i32 id) {
    bool r = static_cast<u32>(id - 0xe42) <= 0x10 || static_cast<u32>(id - 0x1010) <= 6;
    if (r) return r;
    i32 v = id | 4;
    r = v == 0x145c || v == 0x8ac || v == 0x139e;
    if (r) return r;
    v = id | 0x10;
    r = v == 0x1058 || v == 0x810;
    if (r) return r;
    v = id | 2;
    r = v == 0x49a || v == 0x4fa || v == 0x113e;
    if (r) return r;
    const i32* p = GB_G(const i32*, 0x140d04410);
    const i32* e = p + 0x2b;
    do {
        if (id == *p) return true;
        ++p;
    } while (p != e);
    return r;
}

// 0x140865970: tile id predicate (table @0x140cc6740, 18 entries).
u32 IsTileIdB_140865970(i32 id) {
    if (static_cast<u32>(id - 0xe42) <= 0x10) return 1;
    if ((id | 4) == 0x8ac) return 1;
    if ((id | 2) == 0x4fa) return 1;
    const i32* p = GB_GP(const i32, 0x140cc6740);
    const i32* e = p + 0x12;
    do {
        if (id == *p) return 1;
        ++p;
    } while (p != e);
    return 0;
}

// 0x1408659c0: tile id predicate.
bool IsTileIdC_1408659c0(i32 id) {
    if ((id | 2) == 0x49a) return true;
    if (static_cast<u32>(id - 0x1010) <= 6) return true;
    switch (id) {
    case 0x250: case 0x3f4: case 0x3fa: case 0x528: case 0x7ba: case 0x8a6:
    case 0x962: case 0xb34: case 0xba8: case 0xc2e: case 0xcb2: case 0x1236:
        return true;
    default: break;
    }
    u32 d = static_cast<u32>(id - 0x1386);
    if (d > 0x14) return id == 0x145a;
    return ((0xffffffffffefbffeull >> d) & 1) == 0;
}

// 0x140865a70: tile id predicate.
bool IsTileIdD_140865a70(i32 id) {
    if ((id | 2) == 0x113e) return true;
    if ((static_cast<u32>(id) & 0xfffffbffu) == 0x1058) return true;
    if (id == 0x1352 || id == 0x1360 || id == 0x11b8) return true;
    return (id == 0xd72) | (id == 0xe70);
}

// 0x1408651d0: overlay sprites of a tile (flags in property 0xdd4, kind in
// property 0xee8, rotation in property 0xe54).
void DrawTileOverlays_1408651d0(char* self, float x, float y, u32 color, u32 a5, char* ctx) {
    char* ent = CtxEntity(ctx, F<i32>(self, 0x3c));
    if (F<u8>(Resolve(ent), 0xe0a) != 0) return;
    char* tex = static_cast<char*>(sub_14035c660(ctx, 0x2c4));
    char* e = CtxEntity(ctx, F<i32>(self, 0x3c));
    u32 tint;
    if (static_cast<i32>(color & 0xff) > 0xe0 && sub_1407ca770(e, 0x112c) != 0)
        tint = sub_1407ca770(e, 0x1134);
    else
        tint = color;
    u32 flags = sub_1407ca770(e, 0xdd4);
    char* fn = ctx + 0xe0;
    if (flags & 0x40) {
        CtxPrepare(ctx);
        char* q = CtxEntity(ctx, F<i32>(self, 0x3c));
        float sy = F<float>(self, 0x58);
        float px = AsFloat(sub_1407ca770(q, 0xe3c)) + x;
        float py0 = y + -16.0f * sy;
        float py = AsFloat(sub_1407ca770(q, 0xe40)) + py0;
        V2 sc{F<float>(self, 0x54), sy};
        sub_1407a6a30(reinterpret_cast<u64>(tex), 4, 1, V2{px, py}, sc, 2, tint, 0, 0, a5, fn);
        e = CtxEntity(ctx, F<i32>(self, 0x3c));
        flags = sub_1407ca770(e, 0xdd4);
    }
    if (flags & 0x80) {
        CtxPrepare(ctx);
        char* q = CtxEntity(ctx, F<i32>(self, 0x3c));
        float sy = F<float>(self, 0x58);
        float px = AsFloat(sub_1407ca770(q, 0xe3c)) + x;
        float py0 = y + -16.0f * sy;
        float py = AsFloat(sub_1407ca770(q, 0xe40)) + py0;
        V2 sc{F<float>(self, 0x54), sy};
        sub_1407a6a30(reinterpret_cast<u64>(tex), 5, 1, V2{px, py}, sc, 2, tint, 0, 0, a5, fn);
        e = CtxEntity(ctx, F<i32>(self, 0x3c));
        flags = sub_1407ca770(e, 0xdd4);
    }
    if (flags & 0x2000) {
        u32 kind = sub_1407ca770(e, 0xee8);
        float off;
        if (kind == 6) {
            i32 z = 0;
            if (F<void*>(ctx, 0x30) == nullptr) sub_140b99cb0();
            u32 t = F<u32 (*)(void*, i32*)>(ctx, 0x38)(ctx + 0x20, &z);
            off = (t % 300u > 0x63) ? 0.0f : 1.0f;
        } else if (kind == 7) {
            off = 1.0f;
        } else {
            off = 0.0f;
        }
        CtxPrepare(ctx);
        char* q = CtxEntity(ctx, F<i32>(self, 0x3c));
        float px = AsFloat(sub_1407ca770(q, 0xe3c)) + x;
        float py0 = y - off;
        float py = py0 + AsFloat(sub_1407ca770(q, 0xe40));
        V2 sc;
        std::memcpy(&sc, At(self, 0x54), sizeof sc);
        u32 handle = F<u32>(self, 0x6c);
        sub_1407a6a30(handle, 6, 0, V2{px, py}, sc, 2, tint, 0, 0, a5, fn);
        e = CtxEntity(ctx, F<i32>(self, 0x3c));
    }
    char* p = Resolve(e);
    if (F<u8>(p, 0xe24) != 0x17) return;
    float s;
    if ((F<u8>(p, 0xe61) & 0xfd) != 0) {
        s = 1.0f;
    } else {
        s = (AsFloat(sub_1407ca770(e, 0xe54)) - 270.0f) / -90.0f + 1.0f;
        if (!(s > 0.0f)) return;
        if (!(1.0f >= s)) return;
    }
    float sx = F<float>(self, 0x54);
    char* tex2 = static_cast<char*>(sub_14035c660(ctx, 0x10a0));
    float k = s * sx;
    V2 sc{k, k};
    float t = (1.0f - k) * 10.0f;
    CtxPrepare(ctx);
    float w = F<float>(self, 0x54);
    float m16 = -16.0f * w;
    float py = (t - 10.0f) * F<float>(self, 0x58) + y;
    float fa = static_cast<float>(a5);
    float px = fa * m16 + (w * 8.0f + x);
    sub_1407a6de0(tex2, 4, 3, V2{px, py}, sc, tint, 0, 0, a5, 0, fn);
}

// 0x1408675c0: copy constructor of {std::function x9; u64}.
void CopyFn9_1408675c0(char* dst, const char* src) { RunSteps(dst, src, kStepsFn9); }

// 0x140867a60: copy constructor of the 0x2f8 aggregate
// {fn9 @0; u64 @0x120; obj160 @0x128; fn @0x288; fn @0x2a8; map @0x2c8}.
void CopyAggregate760_140867a60(char* dst, const char* src) {
    static constexpr Step steps[] = {
        Obj(0x000, &sub_1408675c0, &sub_1401b4e20),
        Obj(0x128, &sub_1401be910, &sub_14002e8e0),
        Fn(0x288),
        Fn(0x2a8),
        Map(0x2d0, &sub_1408684e0, &sub_1402441c0),
    };
    RunSteps(dst, src, steps);
}

// 0x1408687e0: copy constructor of the 0x2370 aggregate.
void CopyAggregate_1408687e0(char* dst, const char* src) {
    static constexpr Step steps[] = {
        Obj(0x0000, &sub_140867a60, &sub_1401b4f30),
        Obj(0x02f8, &sub_140867a60, &sub_1401b4f30),
        Obj(0x05f0, &sub_1401be910, &sub_14002e8e0),
        Obj(0x0750, &sub_14035c6e0, &sub_140191460),
        Map(0x0858, &sub_1408680e0, &sub_140244370),
        Map(0x0888, &sub_1408681e0, &sub_140244520),
        Fn(0x08b0),
        Map(0x08d8, &sub_1408682e0, &sub_1402446d0),
        Fn(0x0900),
        Map(0x0928, &sub_1408683e0, &sub_1402420a0),
        Fn(0x0950),
        FnCall(0x0970, &sub_14015e3e0),
        Qword(0x0990),
        Map(0x09a0, &sub_1408685e0, &sub_140244880),
        Fn(0x09c8),
        Fn(0x09e8),
        Obj(0x0a08, &sub_140867a60, &sub_1401b4f30),
        Obj(0x0d00, &sub_1401bee80, &sub_1401b5420),
        Fn(0x0f10),
        Obj(0x0f30, &sub_140867a60, &sub_1401b4f30),
        Map(0x1230, &sub_1408685e0, &sub_140244880),
        Fn(0x1258),
        Fn(0x1278),
        Obj(0x1298, &sub_140867a60, &sub_1401b4f30),
        Obj(0x1590, &sub_1408675c0, &sub_1401b4e20),
        Obj(0x16b8, &sub_1401bee80, &sub_1401b5420),
        Fn(0x18c8),
        Map(0x18f0, &sub_1408684e0, &sub_1402441c0),
        Fn(0x1918),
        Obj(0x1938, &sub_140867a60, &sub_1401b4f30),
        Map(0x1c38, &sub_1408685e0, &sub_140244880),
        Fn(0x1c60),
        Fn(0x1c80),
        Fn(0x1ca0),
        Fn(0x1cc0),
        Obj(0x1ce0, &sub_1408675c0, &sub_1401b4e20),
        Obj(0x1e08, &sub_1401be910, &sub_14002e8e0),
        Fn(0x1f68),
        Map(0x1f90, &sub_1408683e0, &sub_1402420a0),
        Fn(0x1fb8),
        Fn(0x1fd8),
        Fn(0x1ff8),
        Fn(0x2018),
        Fn(0x2038),
        Fn(0x2058),
        Obj(0x2078, &sub_1408675c0, &sub_1401b4e20),
        Fn(0x21a0),
        Fn(0x21c0),
        Fn(0x21e0),
        Map(0x2208, &sub_1408686e0, &sub_140244010),
        Fn(0x2230),
        Fn(0x2250),
        Fn(0x2270),
        Fn(0x2290),
        Fn(0x22b0),
        Fn(0x22d0),
        Fn(0x22f0),
        Fn(0x2310),
        Fn(0x2330),
        Fn(0x2350),
    };
    RunSteps(dst, src, steps);
}

// 0x1408680e0 .. 0x1408686e0: _Rb_tree::_M_copy<_Alloc_node> instances.
void* RbCopy_1408680e0(char* x, char* p) { return RbCopy(x, p, &sub_1408680e0, &sub_140244370); }
void* RbCopy_1408681e0(char* x, char* p) { return RbCopy(x, p, &sub_1408681e0, &sub_140244520); }
void* RbCopy_1408682e0(char* x, char* p) { return RbCopy(x, p, &sub_1408682e0, &sub_1402446d0); }
void* RbCopy_1408683e0(char* x, char* p) { return RbCopy(x, p, &sub_1408683e0, &sub_1402420a0); }
void* RbCopy_1408684e0(char* x, char* p) { return RbCopy(x, p, &sub_1408684e0, &sub_1402441c0); }
void* RbCopy_1408685e0(char* x, char* p) { return RbCopy(x, p, &sub_1408685e0, &sub_140244880); }
void* RbCopy_1408686e0(char* x, char* p) { return RbCopy(x, p, &sub_1408686e0, &sub_140244010); }

}  // namespace gt::world

GB_HOOK(0x1408658a0, gt::world::IsTileIdA_1408658a0)
GB_HOOK(0x140865970, gt::world::IsTileIdB_140865970)
GB_HOOK(0x1408659c0, gt::world::IsTileIdC_1408659c0)
GB_HOOK(0x140865a70, gt::world::IsTileIdD_140865a70)
GB_HOOK(0x1408651d0, gt::world::DrawTileOverlays_1408651d0)
GB_HOOK(0x1408675c0, gt::world::CopyFn9_1408675c0)
GB_HOOK(0x140867a60, gt::world::CopyAggregate760_140867a60)
GB_HOOK(0x1408687e0, gt::world::CopyAggregate_1408687e0)
GB_HOOK(0x1408680e0, gt::world::RbCopy_1408680e0)
GB_HOOK(0x1408681e0, gt::world::RbCopy_1408681e0)
GB_HOOK(0x1408682e0, gt::world::RbCopy_1408682e0)
GB_HOOK(0x1408683e0, gt::world::RbCopy_1408683e0)
GB_HOOK(0x1408684e0, gt::world::RbCopy_1408684e0)
GB_HOOK(0x1408685e0, gt::world::RbCopy_1408685e0)
GB_HOOK(0x1408686e0, gt::world::RbCopy_1408686e0)
