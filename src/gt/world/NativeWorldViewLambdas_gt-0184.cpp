// Batch gt-0184 (index 183): gt-app functions at 0x14027c7c0..0x14027d9b5.
//
// Translated from text/chunks/1402719f0.asm (lines 11157..12420),
// out/cache/text.dis and the ida-full Hex-Rays output.  Most functions are
// std::function managers / invokers of NativeWorldView::ProcessCheckpointTile
// lambdas (names from the typeinfo objects the managers return).
//   * 0x14027c7c0            GetApp() clone (App singleton at 0x140dec030,
//                            reached through the pointer cell 0x140d04b70).
//   * 0x14027c830/c8c0/c950  App tick getters (App+0x1cc / +0x1d4).
//   * 0x14027c9e0, 0x14027d330  "tile not blocked for this id" predicates over
//                            the 0xd0-byte record built by 0x14075c3c0 ("L").
//   * 0x14027cbd0, 0x14027cf90  native tree extra-owner lookups.
//   * managers: op 0 __get_type_info, 1 __get_functor_ptr, 2 __clone_functor
//     (local storage, 8 or 16 bytes), everything else no-op; all return 0.
//
// Layout of L (0xd0 bytes, built by 0x14075c3c0, destroyed by 0x1401d0260):
//   +0x0c u32 id, std::string at +0x10/+0x30/+0x50 (SSO buffers +0x20/+0x40/
//   +0x60), std::vector<int32> at +0x70 (end +0x78, cap +0x80), u32 +0x88,
//   u32 +0x8c, u8 +0x94.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void* sub_140af2030(std::uint64_t size);          // operator new(size_t)
void sub_140af1ff0(void* p, std::uint64_t size);  // operator delete(void*, size_t)
void sub_1400111d0(void* app);                    // App::App()
void* sub_140008d50(void* a1, void* a2);          // GetApp() (arguments ignored)
void sub_14075c3c0(void* out, void* tile);        // builds L
void sub_1401d0260(void* l);                      // destroys L
void sub_140858eb0(void* out_sp, void* map, void* key);  // shared_ptr lookup (hidden result)
void sub_1400057b0(void* ctrl);                   // _Sp_counted_base::_M_release()
void sub_1407953a0(void* obj, void* arg);
[[noreturn]] void sub_140b99a30(const char* what);  // std::__throw_length_error
[[noreturn]] void sub_140b99ad0(const char* fmt, std::uint64_t n, std::uint64_t size);  // __throw_out_of_range_fmt
void* sub_140af2120(std::uint64_t size);          // __cxa_allocate_exception
void sub_140af2410(void* exc);                    // __cxa_free_exception
void sub_140aa5ba0(void* self, const char* what); // std::logic_error::logic_error(const char*)
[[noreturn]] void sub_140af2760(void* exc, void* tinfo, void* dtor);  // __cxa_throw
}

namespace gt::world {
namespace {

using Manager = void (*)(void*, void*, std::int32_t);

struct SpOut {
    void* ptr;
    void* ctrl;
};

struct AppNewGuard {
    void* p;
    bool active;
    ~AppNewGuard() {
        if (active) sub_140af1ff0(p, 0x115f0);
    }
};

inline char* LoadApp() {
    // mov rax,[0x140d04b70]; mov rbx,[rax]  (0x140d04b70 holds &App*)
    void** cell = GB_G(void**, 0x140d04b70);
    return static_cast<char*>(*cell);
}

inline char* CreateApp() {
    void* app = sub_140af2030(0x115f0);
    {
        AppNewGuard g{app, true};
        sub_1400111d0(app);
        g.active = false;
    }
    *GB_G(void**, 0x140d04b70) = app;
    return static_cast<char*>(app);
}

// Inline destruction of L (same order as 0x1401d0260).
inline void DestroyL(char* l) {
    char* vb = GB_FIELD(char*, l, 0x70);
    if (vb != nullptr) sub_140af1ff0(vb, GB_FIELD(char*, l, 0x80) - vb);
    char* p = GB_FIELD(char*, l, 0x50);
    if (p != l + 0x60) sub_140af1ff0(p, GB_FIELD(std::uint64_t, l, 0x60) + 1);
    p = GB_FIELD(char*, l, 0x30);
    if (p != l + 0x40) sub_140af1ff0(p, GB_FIELD(std::uint64_t, l, 0x40) + 1);
    p = GB_FIELD(char*, l, 0x10);
    if (p != l + 0x20) sub_140af1ff0(p, GB_FIELD(std::uint64_t, l, 0x20) + 1);
}

inline bool FindInt(const std::int32_t* it, const std::int32_t* end, std::int32_t v) {
    while (it != end) {
        if (v == *it) break;
        ++it;
    }
    return it != end;
}

}  // namespace

// 0x14027c7c0: GetApp() (inlined copy).
void* GetAppCopy_c7c0() {
    char* app = LoadApp();
    if (app != nullptr) return app;
    return CreateApp();
}

// 0x14027c830: tick of the App; *which != 0 -> App+0x1d4, else App+0x1cc.
std::uint32_t AppTickSelect_c830(void* /*functor*/, const std::int32_t* which) {
    char* app = LoadApp();
    std::int32_t w = *which;
    if (app == nullptr) app = CreateApp();
    if (w != 0) return GB_FIELD(std::uint32_t, app, 0x1d4);
    return GB_FIELD(std::uint32_t, app, 0x1cc);
}

// 0x14027c8c0 / 0x14027c950: App tick (+0x1cc when App+0x1e4 set, else +0x1d4).
std::uint32_t AppTick_c8c0(void* a1, void* a2) {
    char* app = LoadApp();
    if (app == nullptr) app = CreateApp();
    if (GB_FIELD(std::uint8_t, app, 0x1e4) != 0) {
        char* a = static_cast<char*>(sub_140008d50(a1, a2));
        return GB_FIELD(std::uint32_t, a, 0x1cc);
    }
    char* a = static_cast<char*>(sub_140008d50(a1, a2));
    return GB_FIELD(std::uint32_t, a, 0x1d4);
}
std::uint32_t AppTick_c950(void* a1, void* a2) {
    char* app = LoadApp();
    if (app == nullptr) app = CreateApp();
    if (GB_FIELD(std::uint8_t, app, 0x1e4) != 0) {
        char* a = static_cast<char*>(sub_140008d50(a1, a2));
        return GB_FIELD(std::uint32_t, a, 0x1cc);
    }
    char* a = static_cast<char*>(sub_140008d50(a1, a2));
    return GB_FIELD(std::uint32_t, a, 0x1d4);
}

// 0x14027c9e0: resolves the tile (type 3 = itself; else index +0x18 or the
// world default +0xe8 into the 248-byte tile vector at world+0x68), builds L
// and returns 1 when the tile flag 0x80 (+0x1a) is set, the id matches L+0xc,
// or the id is in L's vector.
std::uint32_t TileAllowsId_c9e0(void* /*functor*/, char* tile, const std::int32_t* id, char* world) {
    if (GB_FIELD(std::uint8_t, tile, 0x1c) != 3) {
        std::uint64_t idx = GB_FIELD(std::uint16_t, tile, 0x18);
        if (static_cast<std::uint16_t>(idx) == 0) {
            std::uint32_t d = GB_FIELD(std::uint32_t, world, 0xe8);
            if (static_cast<std::int32_t>(d) < 0) return 1;
            idx = d;
        }
        char* begin = GB_FIELD(char*, world, 0x68);
        std::int64_t diff = GB_FIELD(char*, world, 0x70) - begin;
        std::uint64_t count = static_cast<std::uint64_t>(diff >> 3) * 0xef7bdef7bdef7bdfull;
        if (idx >= count) return 0;
        char* t = begin + idx * 0xf8;
        if (t == nullptr) return 0;
        if (GB_FIELD(std::uint8_t, t, 0x1c) == 0) return 0;
        tile = t;
    }
    const std::int32_t v = *id;
    alignas(16) char l[0xd0];
    sub_14075c3c0(l, tile);
    bool r;
    if ((GB_FIELD(std::uint8_t, tile, 0x1a) & 0x80) != 0 || v == GB_FIELD(std::int32_t, l, 0xc)) {
        r = true;
    } else {
        r = FindInt(GB_FIELD(const std::int32_t*, l, 0x70), GB_FIELD(const std::int32_t*, l, 0x78), v);
    }
    DestroyL(l);
    return r ? 1u : 0u;
}

// 0x14027cbd0: returns the owner object for a tile.  Without a tree (+0x3b8 == 0)
// and for types other than 4/9 the shared_ptr lookup (root+0x390) is tried and
// its result appended to the shared_ptr vector at root+0x3c8; otherwise a new
// 0xd0-byte L is created and appended to the raw-pointer vector at root+0x3e0
// (counter root+0x3c4).
namespace {
struct ObjDeleteGuard {
    void* p;
    bool active;
    ~ObjDeleteGuard() {
        if (active) sub_140af1ff0(p, 0xd0);
    }
};
struct CtrlReleaseGuard {
    void** ctrl;
    bool active;
    ~CtrlReleaseGuard() {
        if (active && *ctrl != nullptr) sub_1400057b0(*ctrl);
    }
};
}  // namespace

void* ExtraOwnerFor_cbd0(char** self, char* tile) {
    if (GB_FIELD(std::uint8_t, tile, 0xa0) == 0 && GB_FIELD(std::uint8_t, tile, 0x1c) == 0) return nullptr;
    char* root = *self;
    if (GB_FIELD(std::uint8_t, root, 0x3b8) == 0) {
        std::uint8_t t = GB_FIELD(std::uint8_t, tile, 0x1c);
        if (t != 4 && t != 9) {
            SpOut sp;
            sub_140858eb0(&sp, root + 0x390, tile);
            void* obj = sp.ptr;
            if (obj != nullptr) {
                SpOut* end = GB_FIELD(SpOut*, root, 0x3d0);
                SpOut* cap = GB_FIELD(SpOut*, root, 0x3d8);
                if (end != cap) {
                    void* ctrl = sp.ctrl;
                    sp.ptr = nullptr;
                    sp.ctrl = nullptr;
                    end->ptr = obj;
                    end->ctrl = nullptr;
                    obj = end->ptr;
                    end->ctrl = ctrl;
                    GB_FIELD(SpOut*, root, 0x3d0) = end + 1;
                    return obj;
                }
                CtrlReleaseGuard rg{&sp.ctrl, true};
                SpOut* begin = GB_FIELD(SpOut*, root, 0x3c8);
                std::int64_t bytes = reinterpret_cast<char*>(end) - reinterpret_cast<char*>(begin);
                std::int64_t n = bytes >> 4;
                if (n == 0x7ffffffffffffffll) sub_140b99a30(GB_GP(const char, 0x140c0adca));
                std::uint64_t len = static_cast<std::uint64_t>(n) + (n != 0 ? static_cast<std::uint64_t>(n) : 1);
                if (len > 0x7ffffffffffffffull) len = 0x7ffffffffffffffull;
                std::uint64_t sz = len << 4;
                char* nb = static_cast<char*>(sub_140af2030(sz));
                GB_FIELD(void*, nb, bytes) = obj;
                void* ctrl = sp.ctrl;
                sp.ptr = nullptr;
                sp.ctrl = nullptr;
                GB_FIELD(void*, nb, bytes + 8) = ctrl;
                char* newend;
                if (end == begin) {
                    newend = nb + 0x10;
                    if (end == nullptr) {
                        rg.active = false;
                        GB_FIELD(char*, root, 0x3d0) = newend;
                        obj = GB_FIELD(void*, nb, 0);
                        GB_FIELD(char*, root, 0x3c8) = nb;
                        GB_FIELD(char*, root, 0x3d8) = nb + sz;
                        return obj;
                    }
                } else {
                    std::uint64_t cnt = (static_cast<std::uint64_t>(reinterpret_cast<char*>(end) - 0x10 -
                                                                    reinterpret_cast<char*>(begin)) >> 4) + 1;
                    std::uint64_t off = 0;
                    for (std::uint64_t i = 0; i < cnt; ++i) {
                        GB_FIELD(SpOut, nb, off) = GB_FIELD(SpOut, begin, off);
                        off += 0x10;
                    }
                    newend = nb + (reinterpret_cast<char*>(end) - reinterpret_cast<char*>(begin)) + 0x10;
                }
                sub_140af1ff0(begin, reinterpret_cast<char*>(cap) - reinterpret_cast<char*>(begin));
                rg.active = false;
                void* left = sp.ctrl;
                GB_FIELD(char*, root, 0x3d0) = newend;
                obj = GB_FIELD(void*, newend, -0x10);
                GB_FIELD(char*, root, 0x3c8) = nb;
                GB_FIELD(char*, root, 0x3d8) = nb + sz;
                if (left != nullptr) sub_1400057b0(left);
                return obj;
            }
            if (sp.ctrl != nullptr) sub_1400057b0(sp.ctrl);
        }
    }

    void* obj = sub_140af2030(0xd0);
    {
        ObjDeleteGuard g{obj, true};
        sub_14075c3c0(obj, tile);
        void** end = GB_FIELD(void**, root, 0x3e8);
        void** cap = GB_FIELD(void**, root, 0x3f0);
        if (end != cap) {
            *end = obj;
            GB_FIELD(void**, root, 0x3e8) = end + 1;
        } else {
            void** begin = GB_FIELD(void**, root, 0x3e0);
            std::int64_t bytes = reinterpret_cast<char*>(end) - reinterpret_cast<char*>(begin);
            std::int64_t n = bytes >> 3;
            if (n == 0xfffffffffffffffll) sub_140b99a30(GB_GP(const char, 0x140c0adca));
            std::uint64_t len = static_cast<std::uint64_t>(n) + (n != 0 ? static_cast<std::uint64_t>(n) : 1);
            if (len > 0xfffffffffffffffull) len = 0xfffffffffffffffull;
            std::uint64_t sz = len * 8;
            char* nb = static_cast<char*>(sub_140af2030(sz));
            GB_FIELD(void*, nb, bytes) = obj;
            void** pos;
            if (cap == begin) {
                pos = reinterpret_cast<void**>(nb);
            } else {
                void** stop = reinterpret_cast<void**>(nb + bytes);
                void** src = begin;
                void** dst = reinterpret_cast<void**>(nb);
                do {
                    void* v = *src;
                    ++dst;
                    ++src;
                    dst[-1] = v;
                } while (dst != stop);
                pos = dst;
            }
            if (begin != nullptr) sub_140af1ff0(begin, reinterpret_cast<char*>(cap) - reinterpret_cast<char*>(begin));
            GB_FIELD(char*, root, 0x3e0) = nb;
            GB_FIELD(void**, root, 0x3e8) = pos + 1;
            obj = *pos;
            GB_FIELD(char*, root, 0x3f0) = nb + sz;
        }
        g.active = false;
    }
    GB_FIELD(std::int32_t, root, 0x3c4) += 1;
    return obj;
}

// 0x14027cf90: id (+0x8c of the computed record) of the tile's extra owner;
// updates tile+0x58/+0x20 and, for type 4, bytes 1..5 of the tile's byte
// vector (+0xa8).  Throws std::logic_error("native tree extra owner
// unavailable") when the tile has no owner.
namespace {
struct LDestroyGuard {
    void* l;
    bool active;
    ~LDestroyGuard() {
        if (active) sub_1401d0260(l);
    }
};
struct FnDestroyGuard {
    void* fn;  // {storage[2], manager, invoker}
    bool active;
    ~FnDestroyGuard() {
        if (!active) return;
        Manager m = GB_FIELD(Manager, fn, 0x10);
        if (m != nullptr) m(fn, fn, 3);
    }
};
struct ExcFreeGuard {
    void* exc;
    bool active;
    ~ExcFreeGuard() {
        if (active) sub_140af2410(exc);
    }
};

[[noreturn]] void ThrowNoOwner() {
    void* exc = sub_140af2120(0x10);
    {
        ExcFreeGuard g{exc, true};
        sub_140aa5ba0(exc, GB_GP(const char, 0x140c0ade8));
        g.active = false;
    }
    sub_140af2760(exc, GB_G(void*, 0x140d06a10), GB_GP(void, 0x140aa5e20));
}

[[noreturn]] void ThrowRange(std::uint64_t n, std::uint64_t size) {
    sub_140b99ad0(GB_GP(const char, 0x140c0abb8), n, size);
}

std::uint32_t OwnerIdFromRecord(char* tile) {
    alignas(16) char l[0xd0];
    sub_14075c3c0(l, tile);
    LDestroyGuard lg{l, true};
    alignas(16) void* fn[4];
    fn[0] = nullptr;
    fn[1] = nullptr;
    fn[2] = GB_G(void*, 0x140c0f9e0);
    fn[3] = GB_GP(void, 0x1402542f0);
    {
        FnDestroyGuard fg{fn, true};
        sub_1407953a0(l, fn);
        fg.active = false;
    }
    std::uint32_t result = GB_FIELD(std::uint32_t, l, 0x8c);
    std::uint32_t v = result;
    Manager m = reinterpret_cast<Manager>(fn[2]);
    if (m != nullptr) {
        m(fn, fn, 3);
        v = GB_FIELD(std::uint32_t, l, 0x8c);
    }
    GB_FIELD(std::uint32_t, tile, 0x58) = v;
    GB_FIELD(std::uint32_t, tile, 0x20) = GB_FIELD(std::uint32_t, l, 0x88);
    if (GB_FIELD(std::uint8_t, tile, 0x1c) == 4) {
        char* b = GB_FIELD(char*, tile, 0xa8);
        std::int64_t size = GB_FIELD(char*, tile, 0xb0) - b;
        if (size <= 1) ThrowRange(1, size);
        b[1] = static_cast<char>(v);
        b = GB_FIELD(char*, tile, 0xa8);
        size = GB_FIELD(char*, tile, 0xb0) - b;
        if (size <= 2) ThrowRange(2, size);
        b[2] = GB_FIELD(char, l, 0x8d);
        b = GB_FIELD(char*, tile, 0xa8);
        size = GB_FIELD(char*, tile, 0xb0) - b;
        if (size <= 3) ThrowRange(3, size);
        b[3] = GB_FIELD(char, l, 0x8e);
        b = GB_FIELD(char*, tile, 0xa8);
        size = GB_FIELD(char*, tile, 0xb0) - b;
        if (size <= 4) ThrowRange(4, size);
        b[4] = GB_FIELD(char, l, 0x8f);
        b = GB_FIELD(char*, tile, 0xa8);
        size = GB_FIELD(char*, tile, 0xb0) - b;
        if (size <= 5) ThrowRange(5, size);
        b[5] = GB_FIELD(char, l, 0x94);
    }
    lg.active = false;
    DestroyL(l);
    return result;
}
}  // namespace

std::uint32_t ExtraOwnerId_cf90(char** self, char* tile) {
    char* root = *self;
    if (GB_FIELD(std::uint8_t, root, 0x3b8) == 0) {
        std::uint8_t t = GB_FIELD(std::uint8_t, tile, 0x1c);
        if (t == 4 || t == 9) return OwnerIdFromRecord(tile);
        if (GB_FIELD(std::uint8_t, tile, 0xa0) != 1 && t == 0) ThrowNoOwner();
        SpOut sp;
        sub_140858eb0(&sp, root + 0x390, tile);
        char* obj = static_cast<char*>(sp.ptr);
        if (obj != nullptr) {
            {
                CtrlReleaseGuard rg{&sp.ctrl, true};
                sub_1407953a0(obj, root + 0x398);
                rg.active = false;
            }
            std::uint32_t r = GB_FIELD(std::uint32_t, obj, 0x8c);
            if (sp.ctrl != nullptr) sub_1400057b0(sp.ctrl);
            return r;
        }
        if (sp.ctrl != nullptr) sub_1400057b0(sp.ctrl);
    }
    if (GB_FIELD(std::uint8_t, tile, 0xa0) == 0 && GB_FIELD(std::uint8_t, tile, 0x1c) == 0) ThrowNoOwner();
    return OwnerIdFromRecord(tile);
}

// 0x14027d330: invoker; same predicate as 0x14027c9e0 on an already built L.
std::uint32_t RecordAllowsId_d330(void* /*functor*/, char* l, const std::int32_t* id, char* tile) {
    if ((GB_FIELD(std::uint8_t, tile, 0x1a) & 0x80) != 0) return 1;
    const std::int32_t v = *id;
    if (v == GB_FIELD(std::int32_t, l, 0xc)) return 1;
    return FindInt(GB_FIELD(const std::int32_t*, l, 0x70), GB_FIELD(const std::int32_t*, l, 0x78), v) ? 1u : 0u;
}

// ---- std::function managers -------------------------------------------------
// Ops 0/1 only (empty local functor).
#define GB184_MGR01(NAME, TI_EXPR)                                \
    std::uint64_t NAME(void** dst, void* src, std::int32_t op) {  \
        if (op == 0) {                                            \
            *dst = (void*)(TI_EXPR);                              \
        } else if (op == 1) {                                     \
            *dst = src;                                           \
        }                                                         \
        return 0;                                                 \
    }
// Ops 0/1/2 with an 8-byte local functor.
#define GB184_MGR8(NAME, TI_EXPR)                                 \
    std::uint64_t NAME(void** dst, void** src, std::int32_t op) { \
        if (op == 0) {                                            \
            *dst = (void*)(TI_EXPR);                              \
        } else if (op == 1) {                                     \
            *dst = src;                                           \
        } else if (op == 2) {                                     \
            *dst = *src;                                          \
        }                                                         \
        return 0;                                                 \
    }
// Ops 0/1/2 with a 16-byte local functor.
#define GB184_MGR16(NAME, TI_EXPR)                                \
    std::uint64_t NAME(void** dst, void** src, std::int32_t op) { \
        if (op == 0) {                                            \
            *dst = (void*)(TI_EXPR);                              \
        } else if (op == 1) {                                     \
            *dst = src;                                           \
        } else if (op == 2) {                                     \
            void* a = src[0];                                     \
            void* b = src[1];                                     \
            dst[0] = a;                                           \
            dst[1] = b;                                           \
        }                                                         \
        return 0;                                                 \
    }

GB184_MGR01(Manager_d300, GB_G(void*, 0x140d07070))
GB184_MGR01(Manager_d3e0, GB_G(void*, 0x140d07050))
GB184_MGR01(Manager_d410, GB_G(void*, 0x140d070e0))
// ProcessCheckpointTile ::{lambda(gt::GameLogicComponent&)#1}
GB184_MGR8(Manager_d440, GB_GP(void, 0x140c14530))
GB184_MGR01(Manager_d490, GB_G(void*, 0x140d07010))
GB184_MGR01(Manager_d4c0, GB_GP(void, 0x140c14520))
GB184_MGR01(Manager_d4f0, GB_GP(void, 0x140c14510))
// ProcessCheckpointTile ::{lambda()#6}
GB184_MGR8(Manager_d520, GB_GP(void, 0x140c14500))
GB184_MGR8(Manager_d560, GB_GP(void, 0x140c144f0))
GB184_MGR01(Manager_d5e0, GB_G(void*, 0x140d070a0))
GB184_MGR16(Manager_d610, GB_GP(void, 0x140c144d0))
GB184_MGR01(Manager_d670, GB_GP(void, 0x140c144c0))
GB184_MGR01(Manager_d6c0, GB_GP(void, 0x140c144b0))
GB184_MGR01(Manager_d6f0, GB_G(void*, 0x140d070b0))
GB184_MGR8(Manager_d720, GB_G(void*, 0x140d070d0))
GB184_MGR16(Manager_d760, GB_G(void*, 0x140d070c0))
// ProcessCheckpointTile ::{lambda(unsigned long long,unsigned int,unsigned int)#1}
GB184_MGR01(Manager_d7c0, GB_GP(void, 0x140c14490))
// ProcessCheckpointTile ::{lambda()#7}
GB184_MGR8(Manager_d810, GB_GP(void, 0x140c14480))
GB184_MGR8(Manager_d850, GB_GP(void, 0x140c14460))
// ProcessCheckpointTile ::{lambda(unsigned int)#1}
GB184_MGR8(Manager_d890, GB_GP(void, 0x140c14450))
// ProcessCheckpointTile ::{lambda()#8}
GB184_MGR8(Manager_d8d0, GB_GP(void, 0x140c14440))
// ProcessCheckpointTile ::{lambda(unsigned char)#1}
GB184_MGR01(Manager_d910, GB_GP(void, 0x140c14430))
// ProcessCheckpointTile ::{lambda()#9}
GB184_MGR01(Manager_d970, GB_GP(void, 0x140c14420))

#undef GB184_MGR01
#undef GB184_MGR8
#undef GB184_MGR16

// 0x14027d480: invoker returning 0 (xor eax,eax).
std::uint32_t ReturnZero_d480() { return 0; }

// 0x14027d5a0: rectangle overlap test (comiss, unordered -> false).
std::uint32_t RectsOverlap_d5a0(void* /*functor*/, const float* a, const float* b) {
    if (!(a[3] > b[0])) return 0;
    if (!(b[2] > a[1])) return 0;
    if (!(a[4] > b[1])) return 0;
    return b[3] > a[2] ? 1u : 0u;
}

// 0x14027d650: ((type != 0) | flag_a0) & (type == 4).
std::uint32_t IsType4Owner_d650(void* /*functor*/, const char* tile) {
    std::uint8_t t = GB_FIELD(std::uint8_t, tile, 0x1c);
    std::uint8_t a = static_cast<std::uint8_t>((t != 0 ? 1 : 0) | GB_FIELD(std::uint8_t, tile, 0xa0));
    std::uint32_t e = (t == 4) ? 1u : 0u;
    return e & a;
}

// 0x14027d6a0: (type == 1) & flag_a0 (byte and).
std::uint32_t IsType1Flagged_d6a0(void* /*functor*/, const char* tile) {
    std::uint8_t e = (GB_FIELD(std::uint8_t, tile, 0x1c) == 1) ? 1 : 0;
    return static_cast<std::uint8_t>(e & GB_FIELD(std::uint8_t, tile, 0xa0));
}

// 0x14027d7a0: writes {*a3, *a4} to (*obj)+0xa8 and returns *obj.
void* StorePair_d7a0(void* /*functor*/, char** obj, const std::uint32_t* a3, const std::uint32_t* a4) {
    std::uint32_t hi = *a4;
    std::uint32_t lo = *a3;
    char* o = *obj;
    GB_FIELD(std::uint64_t, o, 0xa8) = (static_cast<std::uint64_t>(hi) << 32) | lo;
    return o;
}

// 0x14027d7f0: u32 at (*(*functor + 0x1900)) + 0x1b0.
std::uint32_t CapturedValue_d7f0(char** functor) {
    char* a = GB_FIELD(char*, *functor, 0x1900);
    return GB_FIELD(std::uint32_t, a, 0x1b0);
}

// 0x14027d940: 48-bit LCG (drand48 constants) on the seed reached through
// the pointer cell 0x140d04bc0; returns the top 31 bits.
std::uint64_t Lcg48Next_d940() {
    std::uint64_t* seed = GB_G(std::uint64_t*, 0x140d04bc0);
    std::uint64_t v = (0x5deece66dull * *seed + 0xb) & 0xffffffffffffull;
    *seed = v;
    return v >> 17;
}

// 0x14027d9a0: captured pointer when the tile has an owner (flag +0xa0 or type), else 0.
void* CapturedIfOwner_d9a0(void** functor, const char* tile) {
    if (GB_FIELD(std::uint8_t, tile, 0xa0) != 0) return *functor;
    if (GB_FIELD(std::uint8_t, tile, 0x1c) != 0) return *functor;
    return nullptr;
}

}  // namespace gt::world

GB_HOOK(0x14027c7c0, gt::world::GetAppCopy_c7c0)
GB_HOOK(0x14027c830, gt::world::AppTickSelect_c830)
GB_HOOK(0x14027c8c0, gt::world::AppTick_c8c0)
GB_HOOK(0x14027c950, gt::world::AppTick_c950)
GB_HOOK(0x14027c9e0, gt::world::TileAllowsId_c9e0)
GB_HOOK(0x14027cbd0, gt::world::ExtraOwnerFor_cbd0)
GB_HOOK(0x14027cf90, gt::world::ExtraOwnerId_cf90)
GB_HOOK(0x14027d300, gt::world::Manager_d300)
GB_HOOK(0x14027d330, gt::world::RecordAllowsId_d330)
GB_HOOK(0x14027d3e0, gt::world::Manager_d3e0)
GB_HOOK(0x14027d410, gt::world::Manager_d410)
GB_HOOK(0x14027d440, gt::world::Manager_d440)
// 0x14027d480 not hooked: 3-byte entry, --check cannot patch it.
GB_HOOK(0x14027d490, gt::world::Manager_d490)
GB_HOOK(0x14027d4c0, gt::world::Manager_d4c0)
GB_HOOK(0x14027d4f0, gt::world::Manager_d4f0)
GB_HOOK(0x14027d520, gt::world::Manager_d520)
GB_HOOK(0x14027d560, gt::world::Manager_d560)
GB_HOOK(0x14027d5a0, gt::world::RectsOverlap_d5a0)
GB_HOOK(0x14027d5e0, gt::world::Manager_d5e0)
GB_HOOK(0x14027d610, gt::world::Manager_d610)
GB_HOOK(0x14027d650, gt::world::IsType4Owner_d650)
GB_HOOK(0x14027d670, gt::world::Manager_d670)
GB_HOOK(0x14027d6a0, gt::world::IsType1Flagged_d6a0)
GB_HOOK(0x14027d6c0, gt::world::Manager_d6c0)
GB_HOOK(0x14027d6f0, gt::world::Manager_d6f0)
GB_HOOK(0x14027d720, gt::world::Manager_d720)
GB_HOOK(0x14027d760, gt::world::Manager_d760)
GB_HOOK(0x14027d7a0, gt::world::StorePair_d7a0)
GB_HOOK(0x14027d7c0, gt::world::Manager_d7c0)
GB_HOOK(0x14027d7f0, gt::world::CapturedValue_d7f0)
GB_HOOK(0x14027d810, gt::world::Manager_d810)
GB_HOOK(0x14027d850, gt::world::Manager_d850)
GB_HOOK(0x14027d890, gt::world::Manager_d890)
GB_HOOK(0x14027d8d0, gt::world::Manager_d8d0)
GB_HOOK(0x14027d910, gt::world::Manager_d910)
GB_HOOK(0x14027d940, gt::world::Lcg48Next_d940)
GB_HOOK(0x14027d970, gt::world::Manager_d970)
GB_HOOK(0x14027d9a0, gt::world::CapturedIfOwner_d9a0)
