// Batch pr-0364 (index 363), Proton SDK: shared/Renderer/Surface.cpp part.
//
// Surface layout (x64, from Surface.h + observed offsets):
//   +0x00 vptr            +0x08 trackable shared_ptr px  +0x10 pn (sp_counted_base*)
//   +0x18 m_glTextureID   +0x1c m_texWidth   +0x20 m_texHeight
//   +0x24 m_originalWidth +0x28 m_originalHeight          +0x2c m_bUsesAlpha
//   +0x30 m_texType       +0x34 m_blendingMode            +0x38 m_mipMapCount
//   +0x3c m_frameBuffer   +0x44 m_memUsed     +0x48 m_textureLoaded (string)
//   +0x6c m_textureCreationMethod            sizeof == 0x78 (SurfaceAnim 0x88)
// BaseApp (GetBaseApp() = sub_140008d50): +0x84c m_memUsed, +0x850 m_texMemUsed,
//   +0xb8 m_sig_enterforeground pimpl, +0x160 m_sig_unloadSurfaces pimpl,
//   +0x178 m_sig_loadSurfaces pimpl.
// SoftSurface (stack objects, size 0x460): +0x08 type, +0x0c width, +0x10 height,
//   +0x18 pixels, +0x20 bpp, +0x24 usedPitch, +0x28 pitchOffset, +0x2c usesAlpha,
//   +0x30 colorKeyType, +0x434 paletteColors, +0x43c bModified, +0x440 memUsed,
//   +0x444 autoPremultiply, +0x448..0x44a colour key bytes, +0x44c originalWidth,
//   +0x450 originalHeight.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../include_pending/batch_363_types.hpp"

extern "C" {
__declspec(dllimport) void __stdcall glDeleteTextures(int n, const unsigned* textures);
__declspec(dllimport) void __stdcall glGenTextures(int n, unsigned* textures);
__declspec(dllimport) void __stdcall glBindTexture(unsigned target, unsigned texture);
__declspec(dllimport) void __stdcall glTexParameteri(unsigned target, unsigned pname, int param);
__declspec(dllimport) void __stdcall glTexImage2D(unsigned target, int level, int internalformat,
                                                  int width, int height, int border,
                                                  unsigned format, unsigned type, const void* pixels);
__declspec(dllimport) void __stdcall glTexSubImage2D(unsigned target, int level, int xoffset,
                                                     int yoffset, int width, int height,
                                                     unsigned format, unsigned type,
                                                     const void* pixels);
__declspec(dllimport) void __stdcall glPixelStorei(unsigned pname, int param);
void* memset(void* dst, int c, std::size_t n);

bool sub_140a847f0(const void* a, const void* b);              // std::type_info::operator==
void sub_1405cd950(void* self);                                // Surface::~Surface
void sub_1405cd8e0(void* self);                                // Surface::Kill
void sub_1405cdb00(void* self);                                // Surface::SetTextureStates
void sub_1405cdc40(void* self);                                // Surface::SetupSignalsFor...
void sub_1405cda60(void* self);                                // Surface::OnUnloadSurfaces
void sub_1405d6fe0(void* self);                                // Surface::OnLoadSurfaces
void sub_1405d73e0(void* self, void* vlist);                   // Surface::OnEnterForeground
void sub_1400ae0f0(void* src_fn, void* dst_fn);                // boost::function0 move-assign
void sub_1400ab140(void* src_fn, void* dst_fn);                // boost::function1 move-assign
void sub_140001b10(void* slot, void* trackable);               // slot::track(trackable)
void sub_1404cd730(void* conn_out, void* sig_impl, int* group, void* slot);  // signal<void()>::connect
void sub_140097750(void* conn_out, void* sig_impl, int* group, void* slot);  // signal<void(VariantList*)>::connect
void sub_14000ecb0(void* slot);                                // slot<void()>::~slot
void sub_1400040b0(void* slot);                                // slot<void(VariantList*)>::~slot
void sub_140078310(void* tracked_vec);                         // slot tracked-objects vector dtor
void sub_1405dc8e0(void* self, int x, void* src);              // SoftSurface::Blit (clone)
void sub_1405dd160(void* self);                                // SoftSurface::FlipY
void sub_1405dc860(void* self);                                // SoftSurface::Kill
}

namespace proton {

using b363::At;

namespace {

constexpr std::uint32_t kNoTextureLoaded = 2000000000u;  // 0x77359400

inline std::uint8_t* GetBaseApp() { return sub_140008d50(); }

// GL extension pointer glDeleteFramebuffers (refptr 0x140d04940 -> function pointer)
using DeleteFbFn = void (*)(int, const unsigned*);
inline DeleteFbFn DeleteFramebuffers() { return *GB_G(DeleteFbFn*, 0x140d04940); }

// byte behind refptr 0x140d09940 (IsBaseAppInitted flag)
inline bool BaseAppInitted() { return *GB_G(std::uint8_t*, 0x140d09940) != 0; }

// boost::detail::sp_counted_base::release() inlined (use_count at +8, weak at +0xc)
inline void SpRelease(void* ctrl) {
    if (ctrl == nullptr) return;
    if (__atomic_sub_fetch(&At<std::int32_t>(ctrl, 8), 1, __ATOMIC_SEQ_CST) != 0) return;
    GB_VCALL(void(void*), ctrl, 0x10)(ctrl);  // dispose()
    if (__atomic_sub_fetch(&At<std::int32_t>(ctrl, 0xc), 1, __ATOMIC_SEQ_CST) != 0) return;
    using Destroy = void (*)(void*);
    Destroy d = GB_VCALL(void(void*), ctrl, 0x18);
    if (d == &sub_1400014a0)
        GB_VCALL(void(void*), ctrl, 0x8)(ctrl);
    else
        d(ctrl);
}

// boost::detail::sp_counted_base::weak_release() inlined
inline void SpWeakRelease(void* ctrl) {
    if (ctrl == nullptr) return;
    if (__atomic_sub_fetch(&At<std::int32_t>(ctrl, 0xc), 1, __ATOMIC_SEQ_CST) != 0) return;
    using Destroy = void (*)(void*);
    Destroy d = GB_VCALL(void(void*), ctrl, 0x18);
    if (d == &sub_1400014a0)
        GB_VCALL(void(void*), ctrl, 0x8)(ctrl);
    else
        d(ctrl);
}

// std::string destructor inlined
inline void StrDtor(b363::RawString* s) {
    if (s->ptr != s->buf) sub_140af1ff0(s->ptr, s->cap + 1);
}

// nextPowerOfTwo as compiled: shift counts 1,2,4,... (sar uses cl & 31)
inline std::int32_t NextPow2(std::int32_t v) {
    std::int32_t x = v - 1;
    std::uint64_t c = 1;
    std::int32_t r;
    do {
        std::int32_t s = x >> (c & 31);
        c += c;
        x |= s;
        r = x + 1;
    } while ((r & x) != 0);
    return r;
}

// boost::function (vtable word + 24-byte small buffer)
struct BoostFn {
    std::uintptr_t vt;
    std::uint64_t buf[3];
};
static_assert(sizeof(BoostFn) == 0x20, "boost::function size");

// boost::signals2::slot: tracked-objects vector + boost::function
struct SigSlot {
    std::uint64_t tracked[3];
    BoostFn fn;
};
static_assert(offsetof(SigSlot, fn) == 0x18 && sizeof(SigSlot) == 0x38, "slot layout");

// boost::function destructor with the "trivial manager" tag bit
inline void FnDestroy(BoostFn* f) {
    std::uintptr_t vt = f->vt;
    if (vt != 0 && (vt & 1) == 0) {
        using Mgr = void (*)(void*, void*, int);
        Mgr m = *reinterpret_cast<Mgr*>(vt & ~std::uintptr_t(1));
        if (m != nullptr) m(&f->buf, &f->buf, 2);
    }
}

}  // namespace

// 0x1405cd4a0  boost::detail::function::functor_manager<
//   bind_t<void, mf1<void,Surface,VariantList*>, list2<value<Surface*>,arg<1>>>>::manage
// (small-buffer, trivially copyable functor of 24 bytes)
void Surface_BindEnterForeground_Manage(void* in_buffer, void* out_buffer, std::uint32_t op)
{
    const void* ti = GB_GP(const void, 0x140c8d3f0);  // &typeid(bind_t<...>)
    if (op == 4) {
        At<const void*>(out_buffer, 0) = ti;
        At<std::uint16_t>(out_buffer, 8) = 0;
        return;
    }
    if (op <= 1) {  // clone / move
        At<std::uint64_t>(out_buffer, 0) = At<std::uint64_t>(in_buffer, 0);
        At<std::uint64_t>(out_buffer, 8) = At<std::uint64_t>(in_buffer, 8);
        At<std::uint64_t>(out_buffer, 0x10) = At<std::uint64_t>(in_buffer, 0x10);
        return;
    }
    if (op == 2) return;  // destroy: trivial
    if (op != 3) {
        At<const void*>(out_buffer, 0) = ti;
        At<std::uint16_t>(out_buffer, 8) = 0;
        return;
    }
    // check_functor_type
    bool same = sub_140a847f0(At<const void*>(out_buffer, 0), ti);
    At<void*>(out_buffer, 0) = same ? in_buffer : nullptr;
}

// 0x1405cd8e0  Surface::Kill
void Surface_Kill(void* self)
{
    std::uint32_t fb = At<std::uint32_t>(self, 0x3c);
    if (fb != 0) {
        std::uint32_t tmp = fb;
        DeleteFramebuffers()(1, &tmp);
        At<std::uint32_t>(self, 0x3c) = 0;
    }
    if (At<std::uint32_t>(self, 0x18) != kNoTextureLoaded) {
        glDeleteTextures(1, &At<std::uint32_t>(self, 0x18));
        At<std::uint32_t>(self, 0x18) = kNoTextureLoaded;
        std::uint8_t* app = GetBaseApp();
        At<std::int32_t>(app, 0x850) -= At<std::int32_t>(self, 0x44);
        At<std::int32_t>(self, 0x44) = 0;
    }
}

// 0x1405cd950  Surface::~Surface
void Surface_Dtor(void* self)
{
    At<const void*>(self, 0) = GB_GP(const void, 0x140c8d440);
    sub_1405cd8e0(self);
    StrDtor(&At<b363::RawString>(self, 0x48));
    SpRelease(At<void*>(self, 0x10));
}

// 0x1405cd9e0  Surface deleting destructor
void Surface_DeletingDtor(void* self)
{
    sub_1405cd950(self);
    sub_140af1ff0(self, 0x78);
}

// 0x1405cda10  SurfaceAnim deleting destructor
void SurfaceAnim_DeletingDtor(void* self)
{
    At<void*>(self, 0) = b363::VtblFromRefptr(0x140d07e20);
    sub_1405cd950(self);
    sub_140af1ff0(self, 0x88);
}

// 0x1405cda40  SurfaceAnim::~SurfaceAnim
void SurfaceAnim_Dtor(void* self)
{
    At<void*>(self, 0) = b363::VtblFromRefptr(0x140d07e20);
    sub_1405cd950(self);
}

// 0x1405cda60  Surface::OnUnloadSurfaces (virtual Kill devirtualised when possible)
void Surface_OnUnloadSurfaces(void* self)
{
    if (At<std::uint32_t>(self, 0x18) == kNoTextureLoaded) return;
    using KillFn = void (*)(void*);
    KillFn k = GB_VCALL(void(void*), self, 0x38);
    if (k != &sub_1405cd8e0) {
        k(self);
        return;
    }
    std::uint32_t fb = At<std::uint32_t>(self, 0x3c);
    if (fb != 0) {
        std::uint32_t tmp = fb;
        DeleteFramebuffers()(1, &tmp);
        At<std::uint32_t>(self, 0x3c) = 0;
        if (At<std::uint32_t>(self, 0x18) == kNoTextureLoaded) return;
    }
    glDeleteTextures(1, &At<std::uint32_t>(self, 0x18));
    At<std::uint32_t>(self, 0x18) = kNoTextureLoaded;
    std::uint8_t* app = GetBaseApp();
    At<std::int32_t>(app, 0x850) -= At<std::int32_t>(self, 0x44);
    At<std::int32_t>(self, 0x44) = 0;
}

// 0x1405cdb00  Surface::SetTextureStates
void Surface_SetTextureStates(void* self)
{
    std::int32_t type = At<std::int32_t>(self, 0x30);
    switch (type) {
    case 1:
        glTexParameteri(0xde1, 0x2800, 0x2601);
        glTexParameteri(0xde1, 0x2801, 0x2601);
        glTexParameteri(0xde1, 0x2802, 0x812f);
        glTexParameteri(0xde1, 0x2803, 0x812f);
        return;
    case 3:
        glTexParameteri(0xde1, 0x2800, 0x2600);
        glTexParameteri(0xde1, 0x2801, 0x2600);
        glTexParameteri(0xde1, 0x2802, 0x812f);
        glTexParameteri(0xde1, 0x2803, 0x812f);
        return;
    case 0:
        glTexParameteri(0xde1, 0x2800, 0x2601);
        glTexParameteri(0xde1, 0x2801, 0x2601);
        glTexParameteri(0xde1, 0x2802, 0x2901);
        glTexParameteri(0xde1, 0x2803, 0x2901);
        if (At<std::int32_t>(self, 0x38) > 1) {
            glTexParameteri(0xde1, 0x2801, 0x2701);
            glTexParameteri(0xde1, 0x2800, 0x2601);
        }
        break;
    default:
        break;
    }
}

namespace {

// Cleanup of the slot under construction exactly as the landing pads do it.
struct SlotGuard {
    SigSlot* slot;
    int stage;      // 1: function + tracked vector, 2: full slot dtor, 0: none
    bool unary;     // slot<void(VariantList*)> uses a different full destructor
    ~SlotGuard() {
        if (stage == 1) {
            FnDestroy(&slot->fn);
            sub_140078310(slot);
        } else if (stage == 2) {
            if (unary)
                sub_1400040b0(slot);
            else
                sub_14000ecb0(slot);
        }
    }
};

struct FnGuard {
    BoostFn* fn;
    bool active;
    ~FnGuard() {
        if (active) FnDestroy(fn);
    }
};

union FnOrConn {
    BoostFn fn;
    struct {
        void* px;
        void* pn;
    } conn;
};

using ConnectFn = void (*)(void*, void*, int*, void*);
using AssignFn = void (*)(void*, void*);

inline void ConnectOne(void* self, std::uintptr_t fn_vt, void* member, std::size_t sig_off,
                       AssignFn assign, ConnectFn connect, bool unary)
{
    std::uint8_t* app = GetBaseApp();
    FnOrConn tmp;
    tmp.fn.buf[1] = 0;
    tmp.fn.buf[2] = reinterpret_cast<std::uint64_t>(self);
    tmp.fn.buf[0] = reinterpret_cast<std::uint64_t>(member);
    tmp.fn.vt = fn_vt;
    SigSlot slot;
    slot.tracked[0] = 0;
    slot.tracked[1] = 0;
    slot.tracked[2] = 0;
    slot.fn.vt = 0;
    {
        SlotGuard sg{&slot, 1, unary};
        {
            FnGuard fg{&tmp.fn, true};
            assign(&tmp.fn, &slot.fn);
            fg.active = false;
        }
        FnDestroy(&tmp.fn);
        sg.stage = 2;
        sub_140001b10(&slot, static_cast<std::uint8_t*>(self) + 8);
        int group = 1;
        connect(&tmp, At<void*>(app, sig_off), &group, &slot);
        SpWeakRelease(tmp.conn.pn);
        sg.stage = 0;
    }
    if (unary)
        sub_1400040b0(&slot);
    else
        sub_14000ecb0(&slot);
}

}  // namespace

// 0x1405cdc40  Surface::SetupSignalsForUnloadingAndLoadingTextures
void Surface_SetupSignalsForUnloadingAndLoadingTextures(void* self)
{
    std::uintptr_t vt0 = reinterpret_cast<std::uintptr_t>(GB_GP(const void, 0x140c8d410)) | 1;
    // m_sig_loadSurfaces.connect(1, bind(&Surface::OnLoadSurfaces, this))
    ConnectOne(self, vt0, reinterpret_cast<void*>(&sub_1405d6fe0), 0x178, &sub_1400ae0f0,
               &sub_1404cd730, false);
    // m_sig_unloadSurfaces.connect(1, bind(&Surface::OnUnloadSurfaces, this))
    ConnectOne(self, vt0, reinterpret_cast<void*>(&sub_1405cda60), 0x160, &sub_1400ae0f0,
               &sub_1404cd730, false);
    // m_sig_enterforeground.connect(1, bind(&Surface::OnEnterForeground, this, _1))
    std::uintptr_t vt1 = reinterpret_cast<std::uintptr_t>(GB_GP(const void, 0x140c8d420)) | 1;
    ConnectOne(self, vt1, reinterpret_cast<void*>(&sub_1405d73e0), 0xb8, &sub_1400ab140,
               &sub_140097750, true);
}

// 0x1405ce0d0  Surface::InitBlankSurface
bool Surface_InitBlankSurface(void* self, std::int32_t x, std::int32_t y)
{
    GB_VCALL(void(void*), self, 0x38)(self);  // Kill()
    std::int32_t texW = At<std::int32_t>(self, 0x1c);
    At<std::uint64_t>(self, 0x24) = 0;
    At<std::int32_t>(self, 0x6c) = 3;
    if (texW == 0) sub_1405cdc40(self);
    At<std::int32_t>(self, 0x24) = x;
    At<std::int32_t>(self, 0x28) = y;
    std::int32_t w = NextPow2(x);
    At<std::int32_t>(self, 0x1c) = w;
    std::int32_t h = NextPow2(y);
    At<std::int32_t>(self, 0x20) = h;
    if (At<std::int32_t>(self, 0x30) != 2) {
        glGenTextures(1, &At<std::uint32_t>(self, 0x18));
        glBindTexture(0xde1, At<std::uint32_t>(self, 0x18));
        w = At<std::int32_t>(self, 0x1c);
        h = At<std::int32_t>(self, 0x20);
    }
    At<std::uint8_t>(self, 0x2c) = 1;
    std::int32_t size = w * h * 4;
    void* pixels = sub_140af2000(static_cast<std::uint64_t>(static_cast<std::int64_t>(size)));
    memset(pixels, 0, static_cast<std::size_t>(static_cast<std::int64_t>(size)));
    glTexImage2D(0xde1, 0, 0x1908, w, h, 0, 0x1908, 0x1401, pixels);
    sub_140af1fd0(pixels);
    if (At<std::int32_t>(self, 0x30) != 2) {
        At<std::int32_t>(self, 0x44) = size;
        std::uint8_t* app = GetBaseApp();
        At<std::int32_t>(app, 0x850) += At<std::int32_t>(self, 0x44);
    }
    sub_1405cdb00(self);
    return true;
}

namespace {

constexpr std::size_t kSoftSurfaceSize = 0x460;

struct alignas(16) SoftSurfaceBuf {
    std::uint8_t b[kSoftSurfaceSize];
};

// Exception cleanup of a stack SoftSurface (landing pad: reset vptr, SoftSurface::Kill)
struct SoftSurfaceGuard {
    void* s;
    bool active;
    ~SoftSurfaceGuard() {
        if (active) {
            At<void*>(s, 0) = b363::VtblFromRefptr(0x140d07e10);
            sub_1405dc860(s);
        }
    }
};

// Inlined ~SoftSurface on the normal path
inline void SoftSurfaceDestroyInline(void* s) {
    At<void*>(s, 0) = b363::VtblFromRefptr(0x140d07e10);
    void* px = At<void*>(s, 0x18);
    if (px == nullptr) return;
    if (BaseAppInitted()) {
        std::uint8_t* app = GetBaseApp();
        px = At<void*>(s, 0x18);
        At<std::int32_t>(app, 0x84c) -= At<std::int32_t>(s, 0x440);
        if (px == nullptr) return;
    }
    sub_140af1fd0(px);
}

}  // namespace

// 0x1405ce230  Surface::InitFromSoftSurface(SoftSurface*, bool bCreateSurface, int mipLevel)
bool Surface_InitFromSoftSurface(void* self, void* pSurf, bool bCreateSurface, std::int32_t mipLevel)
{
    SoftSurfaceBuf convBuf;
    void* conv = convBuf.b;
    // SoftSurface converter; (inlined constructor)
    At<void*>(conv, 0) = b363::VtblFromRefptr(0x140d07e10);
    At<void*>(conv, 0x18) = nullptr;
    At<std::uint64_t>(conv, 0x440) = 0x100000000ull;
    std::int32_t srcType = At<std::int32_t>(pSurf, 8);
    At<std::int32_t>(conv, 8) = 0;
    At<std::int32_t>(conv, 0x434) = 0;
    At<std::uint64_t>(conv, 0x44c) = 0;
    At<std::uint64_t>(conv, 0xc) = 0;
    At<std::uint16_t>(conv, 0x448) = 0;
    At<std::uint8_t>(conv, 0x44a) = 0;

    SoftSurfaceGuard convGuard{conv, true};

    bool usesAlpha;
    std::int32_t internalFormat;
    std::int32_t bpp;
    std::uint32_t colorFormat;
    if (srcType == 3) {
        usesAlpha = false;
        internalFormat = 0x1907;
        bpp = 3;
        colorFormat = 0x1907;
    } else if (srcType == 2) {
        internalFormat = 0x1908;
        usesAlpha = true;
        bpp = 4;
        colorFormat = 0x1908;
    } else {
        // converter.Init(w, h, SURFACE_RGBA) inlined, Blit, FlipY
        std::int32_t w = At<std::int32_t>(pSurf, 0xc);
        std::int32_t h = At<std::int32_t>(pSurf, 0x10);
        At<std::uint8_t>(conv, 0x43c) = 1;
        At<std::int32_t>(conv, 0x30) = 0;
        At<std::int32_t>(conv, 8) = 2;
        At<std::uint8_t>(conv, 0x2c) = 1;
        At<std::int32_t>(conv, 0x20) = 4;
        At<std::int32_t>(conv, 0xc) = w;
        At<std::int32_t>(conv, 0x10) = h;
        At<std::int32_t>(conv, 0x44c) = w;
        At<std::int32_t>(conv, 0x450) = h;
        std::int32_t mem = (h * w) << 2;
        void* px = sub_140af2000(static_cast<std::uint64_t>(static_cast<std::int64_t>(mem)));
        At<void*>(conv, 0x18) = px;
        At<std::int32_t>(conv, 0x24) = w << 2;
        At<std::int32_t>(conv, 0x28) = 0;
        At<std::int32_t>(conv, 0x440) = mem;
        std::uint8_t* app = GetBaseApp();
        At<std::int32_t>(app, 0x84c) += At<std::int32_t>(conv, 0x440);
        sub_1405dc8e0(conv, 0, pSurf);
        if (At<std::int32_t>(conv, 8) != 0) sub_1405dd160(conv);
        pSurf = conv;
        internalFormat = 0x1908;
        usesAlpha = true;
        bpp = 4;
        colorFormat = 0x1908;
    }

    std::int32_t dataSize;
    if (mipLevel != 0) {
        dataSize = bpp * (At<std::int32_t>(pSurf, 0xc) * At<std::int32_t>(pSurf, 0x10));
    } else {
        std::int32_t tw = NextPow2(At<std::int32_t>(pSurf, 0xc));
        At<std::int32_t>(self, 0x1c) = tw;
        std::int32_t th = NextPow2(At<std::int32_t>(pSurf, 0x10));
        At<std::int32_t>(self, 0x20) = th;
        if (At<std::int32_t>(self, 0x28) == 0) At<std::int32_t>(self, 0x28) = At<std::int32_t>(pSurf, 0x450);
        if (At<std::int32_t>(self, 0x24) == 0) At<std::int32_t>(self, 0x24) = At<std::int32_t>(pSurf, 0x44c);
        dataSize = bpp * (tw * th);
    }

    if (bCreateSurface) {
        GB_VCALL(void(void*), self, 0x38)(self);  // Kill()
        if (At<std::int32_t>(self, 0x30) != 2) {
            glGenTextures(1, &At<std::uint32_t>(self, 0x18));
            glBindTexture(0xde1, At<std::uint32_t>(self, 0x18));
        }
        if (At<std::uint64_t>(self, 0x50) == 0)  // m_textureLoaded.empty()
            At<std::int32_t>(self, 0x6c) = 3;
    }

    std::int32_t texH = At<std::int32_t>(self, 0x20);
    std::int32_t srcH = At<std::int32_t>(pSurf, 0x10);
    At<std::uint8_t>(self, 0x2c) = usesAlpha ? 1 : 0;

    bool direct = false;
    if (texH == srcH && At<std::int32_t>(self, 0x1c) == At<std::int32_t>(pSurf, 0xc))
        direct = true;
    else if (mipLevel > 0)
        direct = true;

    bool result;
    if (direct) {
        glTexImage2D(0xde1, mipLevel, internalFormat, At<std::int32_t>(pSurf, 0xc), srcH, 0,
                     colorFormat, 0x1401, At<void*>(pSurf, 0x18));
    } else {
        std::int32_t texW = At<std::int32_t>(self, 0x1c);
        SoftSurfaceBuf tmpBuf;
        void* tmp = tmpBuf.b;
        At<void*>(tmp, 0x18) = nullptr;
        At<std::int32_t>(tmp, 0x434) = 0;
        At<void*>(tmp, 0) = b363::VtblFromRefptr(0x140d07e10);
        At<std::uint8_t>(tmp, 0x44a) = 0;
        At<std::uint16_t>(tmp, 0x448) = 0;
        At<std::uint64_t>(tmp, 0x440) = 0x100000000ull;
        At<std::uint8_t>(tmp, 0x2c) = 0;
        At<std::int32_t>(tmp, 0x30) = 0;
        At<std::uint8_t>(tmp, 0x43c) = 1;
        At<std::int32_t>(tmp, 8) = static_cast<std::int32_t>(0x190a - colorFormat);
        At<std::int32_t>(tmp, 0xc) = texW;
        At<std::int32_t>(tmp, 0x10) = texH;
        At<std::int32_t>(tmp, 0x44c) = texW;
        At<std::int32_t>(tmp, 0x450) = texH;
        SoftSurfaceGuard tmpGuard{tmp, true};
        std::int32_t tbpp;
        if (colorFormat == 0x1908) {
            At<std::int32_t>(tmp, 0x20) = 4;
            tbpp = 4;
            At<std::uint8_t>(tmp, 0x2c) = 1;
        } else {
            At<std::int32_t>(tmp, 0x20) = 3;
            tbpp = 3;
        }
        std::int32_t mem = texH * texW * tbpp;
        void* px = sub_140af2000(static_cast<std::uint64_t>(static_cast<std::int64_t>(mem)));
        At<void*>(tmp, 0x18) = px;
        At<std::int32_t>(tmp, 0x28) = 0;
        At<std::int32_t>(tmp, 0x440) = mem;
        At<std::int32_t>(tmp, 0x24) = texW * tbpp;
        std::uint8_t* app = GetBaseApp();
        px = At<void*>(tmp, 0x18);
        At<std::int32_t>(app, 0x84c) += At<std::int32_t>(tmp, 0x440);
        if (px == nullptr) {
            sub_140305160(GB_GP(const char, 0x140c8cce0));  // "Low mem?"
            tmpGuard.active = false;
            At<void*>(tmp, 0) = b363::VtblFromRefptr(0x140d07e10);
            sub_1405dc860(tmp);
            convGuard.active = false;
            SoftSurfaceDestroyInline(conv);
            return false;
        }
        void* zeroed = memset(px, 0, static_cast<std::size_t>(static_cast<std::int64_t>(dataSize)));
        glTexImage2D(0xde1, mipLevel, internalFormat, At<std::int32_t>(self, 0x1c),
                     At<std::int32_t>(self, 0x20), 0, colorFormat, 0x1401, zeroed);
        std::int32_t sw = At<std::int32_t>(pSurf, 0xc);
        std::int32_t th2 = At<std::int32_t>(self, 0x20);
        std::int32_t oh = At<std::int32_t>(self, 0x28);
        if ((sw & 3) != 0) {
            glPixelStorei(0xcf5, 1);
            sw = At<std::int32_t>(pSurf, 0xc);
        }
        glTexSubImage2D(0xde1, mipLevel, 0, th2 - oh, sw, At<std::int32_t>(pSurf, 0x10),
                        colorFormat, 0x1401, At<void*>(pSurf, 0x18));
        if ((At<std::uint8_t>(pSurf, 0xc) & 3) != 0) glPixelStorei(0xcf5, 4);
        tmpGuard.active = false;
        SoftSurfaceDestroyInline(tmp);
    }

    if (mipLevel == 0 && bCreateSurface) {
        if (At<std::int32_t>(self, 0x30) != 2) {
            At<std::int32_t>(self, 0x44) = dataSize;
            std::uint8_t* app = GetBaseApp();
            At<std::int32_t>(app, 0x850) += At<std::int32_t>(self, 0x44);
        }
        sub_1405cdb00(self);
        result = true;
    } else {
        result = true;
    }
    convGuard.active = false;
    SoftSurfaceDestroyInline(conv);
    return result;
}

}  // namespace proton

GB_HOOK(0x1405cd4a0, proton::Surface_BindEnterForeground_Manage)
GB_HOOK(0x1405cd8e0, proton::Surface_Kill)
GB_HOOK(0x1405cd950, proton::Surface_Dtor)
GB_HOOK(0x1405cd9e0, proton::Surface_DeletingDtor)
GB_HOOK(0x1405cda10, proton::SurfaceAnim_DeletingDtor)
GB_HOOK(0x1405cda40, proton::SurfaceAnim_Dtor)
GB_HOOK(0x1405cda60, proton::Surface_OnUnloadSurfaces)
GB_HOOK(0x1405cdb00, proton::Surface_SetTextureStates)
GB_HOOK(0x1405cdc40, proton::Surface_SetupSignalsForUnloadingAndLoadingTextures)
GB_HOOK(0x1405ce0d0, proton::Surface_InitBlankSurface)
GB_HOOK(0x1405ce230, proton::Surface_InitFromSoftSurface)
