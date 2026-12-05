// gt-0378 (batch 377) - world / tiles / rendering: global triangle batcher
// flush, a file-backed recorder object (reset + constructor) and the
// destructors of a small GUI object with two strings and a shared_ptr.
//
// 0x1405e3160  gt::world::TriBatcher_Flush          draws the queued triangle runs
// 0x1405e3610  gt::world::sub_1405e3610              reset (fclose + re-process file)
// 0x1405e37c0  gt::world::sub_1405e37c0              constructor (vtables 0x140c8e6b0/0x140c8e690)
// 0x1405e8410  gt::world::sub_1405e8410              destructor   (vtable 0x140c8e630)
// 0x1405e84c0  gt::world::sub_1405e84c0              deleting destructor (size 0x58)
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_377_types.hpp"

extern "C" {
__declspec(dllimport) void __stdcall glEnable(std::uint32_t cap);
__declspec(dllimport) void __stdcall glDisable(std::uint32_t cap);
__declspec(dllimport) void __stdcall glVertexPointer(std::int32_t size, std::uint32_t type, std::int32_t stride,
                                                     const void* ptr);
__declspec(dllimport) void __stdcall glTexCoordPointer(std::int32_t size, std::uint32_t type, std::int32_t stride,
                                                       const void* ptr);
__declspec(dllimport) void __stdcall glColorPointer(std::int32_t size, std::uint32_t type, std::int32_t stride,
                                                    const void* ptr);
__declspec(dllimport) void __stdcall glEnableClientState(std::uint32_t array);
__declspec(dllimport) void __stdcall glDisableClientState(std::uint32_t array);
__declspec(dllimport) void __stdcall glColor4f(float r, float g, float b, float a);
__declspec(dllimport) void __stdcall glDrawArrays(std::uint32_t mode, std::int32_t first, std::int32_t count);
__declspec(dllimport) void __stdcall glBlendFunc(std::uint32_t sfactor, std::uint32_t dfactor);

void sub_1405d5eb0(void* surface);
void sub_1405d43e0(void* surface, std::uint32_t color);
bool sub_1405e0f60();
bool sub_1405e1e60();
void sub_140af1ff0(void* p, std::size_t size);  // operator delete(void*, size_t)
void sub_1400883a0(gt::world::b377::RawString* s, const char* p, std::uint64_t n);
void sub_14030ba30(gt::world::b377::RawString* path, int flag);
void sub_140acf650(void* s);  // basic_string::_M_dispose
void* sub_140acf670(void* s, std::uint64_t pos, std::uint64_t len1, const char* p, std::uint64_t len2);  // _M_replace
void sub_1405da940(void* sub);
void sub_140ace5f0(void* self);
void sub_140077ce0(void* cb);
}
int gb_fclose(void* f) __asm__("fclose");

namespace gt::world {
namespace {

template <class T>
inline T& F(void* base, std::uintptr_t off) {
    return *reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(base) + off);
}

// GL state of the fixed-function emulation (refptr 0x140d04970).
inline std::uint8_t* GlState() { return GB_G(std::uint8_t*, 0x140d04970); }
// "use shader emulation" flag (refptr 0x140d098c0).
inline std::uint8_t* EmuFlag() { return GB_G(std::uint8_t*, 0x140d098c0); }

inline void StoreOnes(std::uint8_t* st) {
    const float ones[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    std::memcpy(st + 0x1010, ones, sizeof ones);  // current color (movaps xmm8)
}

}  // namespace

// 0x1405e3160
void TriBatcher_Flush() {
    using b377::DrawCmd;
    b377::TriBatcher* b = GB_G(b377::TriBatcher*, 0x140d09930);
    if (b->finish_cur == b->start_cur) return;

    if (b->verts_end == b->verts_begin) {
        // deque::clear(): free every node after the first one.
        DrawCmd* cur = b->start_cur;
        DrawCmd* first = b->start_first;
        DrawCmd* last = b->start_last;
        DrawCmd** node = b->start_node;
        DrawCmd** stop = b->finish_node + 1;
        for (DrawCmd** p = b->start_node + 1; p < stop; ++p) sub_140af1ff0(*p, 0x200);
        b->finish_cur = cur;
        b->finish_first = first;
        b->finish_last = last;
        b->finish_node = node;
        return;
    }

    glEnable(0xBE2);
    std::uint8_t* emu = EmuFlag();
    std::uint8_t* v = b->verts_begin;
    std::uint8_t* st;
    if (*emu != 0) {
        st = GlState();
        F<std::int32_t>(st, 0x1024) = 3;
        F<std::uint64_t>(st, 0x1028) = 0x2400001406ull;
        F<std::uint8_t*>(st, 0x1030) = v;
        goto set_tex;
    }
    glVertexPointer(3, 0x1406, 0x24, b->verts_begin);
    v = b->verts_begin;
    if (*emu != 0) {
        st = GlState();
        goto set_tex;
    }
    glTexCoordPointer(2, 0x1406, 0x24, b->verts_begin + 0xc);
    v = b->verts_begin + 0x20;
    if (*emu != 0) {
        st = GlState();
        goto set_col;
    }
    glColorPointer(4, 0x1401, 0x24, v);
    if (*emu != 0) {
        st = GlState();
        goto set_flag;
    }
    glEnableClientState(0x8076);
    if (*emu != 0) {
        st = GlState();
        goto set_ones;
    }
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    goto after_setup;

set_tex:
    F<std::uint8_t*>(st, 0x1048) = v + 0xc;
    F<std::int32_t>(st, 0x103c) = 2;
    F<std::uint64_t>(st, 0x1040) = 0x2400001406ull;
    v = v + 0x20;
set_col:
    F<std::uint8_t*>(st, 0x1060) = v;
    F<std::int32_t>(st, 0x1054) = 4;
    F<std::uint64_t>(st, 0x1058) = 0x2400001401ull;
set_flag:
    F<std::uint8_t>(st, 0x1050) = 1;
set_ones:
    StoreOnes(st);

after_setup:
    if (b->start_cur != b->finish_cur) {
        std::int32_t first_vert = 0;
        DrawCmd* it = b->start_cur;
        do {
            void* surf = it->surface;
            std::int32_t count = it->vertex_count;
            // pop_front
            if (it == b->start_last - 1) {
                sub_140af1ff0(b->start_first, 0x200);
                DrawCmd** node = b->start_node + 1;
                b->start_node = node;
                DrawCmd* nf = *node;
                b->start_first = nf;
                b->start_last = nf + 32;
                it = nf;
            } else {
                it = it + 1;
            }
            b->start_cur = it;

            if (surf != nullptr) {
                sub_1405d5eb0(surf);
                const std::uint8_t* vx = b->verts_begin + static_cast<std::int64_t>(first_vert) * 36;
                std::uint32_t color = (static_cast<std::uint32_t>(vx[0x20]) << 8);
                color += static_cast<std::uint32_t>(vx[0x21]) << 16;
                color += static_cast<std::uint32_t>(vx[0x23]);
                color += static_cast<std::uint32_t>(vx[0x22]) << 24;
                sub_1405d43e0(surf, color);
                if (*emu == 0 || (sub_1405e0f60() && sub_1405e1e60())) glDrawArrays(4, first_vert, count);
                if (F<std::uint8_t>(surf, 0x2c) != 0 || color != 0xffffffffu || F<std::int32_t>(surf, 0x34) != 0) {
                    if (*emu != 0) {
                        StoreOnes(GlState());
                        glDisable(0xBE2);
                    } else {
                        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
                        glDisable(0xBE2);
                    }
                    if (F<std::int32_t>(surf, 0x34) != 0) glBlendFunc(0x302, 0x303);
                }
                first_vert += count;
            } else {
                if (*emu == 0 || (sub_1405e0f60() && sub_1405e1e60())) {
                    std::int32_t f = first_vert;
                    first_vert += count;
                    glDrawArrays(4, f, count);
                } else {
                    first_vert += count;
                }
            }
            it = b->start_cur;
        } while (it != b->finish_cur);
    }

    glDisable(0xBE2);
    if (*emu != 0) {
        st = GlState();
        F<std::uint8_t>(st, 0x1050) = 0;
        StoreOnes(st);
    } else {
        glDisableClientState(0x8076);
        if (*emu != 0) {
            StoreOnes(GlState());
        } else {
            glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
        }
    }
    if (b->verts_begin != b->verts_end) b->verts_end = b->verts_begin;
}

// 0x1405e3610
void* sub_1405e3610(void* self) {
    if (F<void*>(self, 0x130) != nullptr) {
        gb_fclose(F<void*>(self, 0x130));
        b377::RawString tmp;
        tmp.ptr = tmp.buf;
        sub_1400883a0(&tmp, F<const char*>(self, 0x140), F<std::uint64_t>(self, 0x148));
        struct Guard {
            b377::RawString* s;
            ~Guard() {
                if (s != nullptr) sub_140acf650(s);
            }
        } g{&tmp};
        sub_14030ba30(&tmp, 1);
        g.s = nullptr;
        if (tmp.ptr != tmp.buf) sub_140af1ff0(tmp.ptr, tmp.cap + 1);
        F<void*>(self, 0x130) = nullptr;
    }
    F<std::int32_t>(self, 0x6c) = 0;
    F<std::uint64_t>(self, 0x128) = 0x61a800000000ull;
    void* vb = F<void*>(self, 0xc8);
    F<std::uint64_t>(self, 0xc0) = 0;
    F<std::uint64_t>(self, 0x100) = 0;
    if (vb != F<void*>(self, 0xd0)) F<void*>(self, 0xd0) = vb;
    *F<char*>(self, 0x48) = 0;
    F<std::uint64_t>(self, 0x50) = 0;
    *F<char*>(self, 0x28) = 0;
    F<std::uint16_t>(self, 0x1a8) = 0;
    F<std::uint64_t>(self, 0x30) = 0;
    *F<char*>(self, 0x1b0) = 0;
    F<std::uint64_t>(self, 0x1b8) = 0;
    F<std::int32_t>(self, 0x1d0) = 0;
    F<std::uint64_t>(self, 0x1d8) = 0;
    *F<char*>(self, 0x1e0) = 0;
    F<std::uint64_t>(self, 0x1e8) = 0;
    sub_140acf670(static_cast<char*>(self) + 0x160, 0, F<std::uint64_t>(self, 0x168), GB_GP(const char, 0x140c8d724), 0);
    *F<char*>(self, 0x108) = 0;
    F<std::uint64_t>(self, 0x110) = 0;
    F<std::uint8_t>(self, 0x181) = 0;
    void* r = sub_140acf670(static_cast<char*>(self) + 0x188, 0, F<std::uint64_t>(self, 0x190),
                            GB_GP(const char, 0x140c8d724), 0);
    F<std::int32_t>(self, 0x138) = 0;
    return r;
}

// 0x1405e37c0
void* sub_1405e37c0(void* self) {
    char* s = static_cast<char*>(self);
    F<void*>(self, 0x0) = GB_GP(void, 0x140c8e6b0);
    F<char*>(self, 0x8) = s + 0x18;
    F<char*>(self, 0x28) = s + 0x38;
    F<char*>(self, 0x48) = s + 0x58;
    F<void*>(self, 0x70) = GB_GP(void, 0x140c8e690);
    F<std::uint16_t>(self, 0xb8) = 0x100;
    F<char*>(self, 0xe0) = s + 0xf0;
    F<char*>(self, 0x108) = s + 0x118;
    F<char*>(self, 0x140) = s + 0x150;
    F<char*>(self, 0x160) = s + 0x170;
    F<char*>(self, 0x188) = s + 0x198;
    F<std::uint8_t>(self, 0x18) = 0;
    F<std::uint64_t>(self, 0x10) = 0;
    F<std::uint8_t>(self, 0x38) = 0;
    F<std::uint64_t>(self, 0x30) = 0;
    F<std::uint8_t>(self, 0x58) = 0;
    F<std::uint64_t>(self, 0x50) = 0;
    F<std::int32_t>(self, 0x78) = -1;
    F<std::uint64_t>(self, 0xd8) = 0;
    F<std::uint8_t>(self, 0xf0) = 0;
    F<std::uint64_t>(self, 0xe8) = 0;
    F<std::uint8_t>(self, 0x118) = 0;
    F<std::uint64_t>(self, 0x110) = 0;
    F<std::uint8_t>(self, 0x150) = 0;
    F<std::uint64_t>(self, 0x148) = 0;
    F<std::uint8_t>(self, 0x170) = 0;
    F<std::uint64_t>(self, 0x168) = 0;
    F<std::uint16_t>(self, 0x180) = 0;
    std::memset(s + 0x80, 0, 0x30);
    std::memset(s + 0xc8, 0, 0x10);
    F<std::uint8_t>(self, 0x198) = 0;
    F<std::uint64_t>(self, 0x190) = 0;
    F<char*>(self, 0x1b0) = s + 0x1c0;
    F<std::uint16_t>(self, 0x1a8) = 0;
    F<std::uint8_t>(self, 0x1c0) = 0;
    F<std::uint64_t>(self, 0x1b8) = 0;
    F<std::int32_t>(self, 0x1d0) = 0;
    F<std::uint64_t>(self, 0x1d8) = 0;
    F<char*>(self, 0x1e0) = s + 0x1f0;
    F<std::uint8_t>(self, 0x1f0) = 0;
    F<std::uint64_t>(self, 0x1e8) = 0;
    F<std::uint64_t>(self, 0x130) = 0;

    struct Guard {
        char* s;
        ~Guard() {
            if (s == nullptr) return;
            sub_140acf650(s + 0x1e0);
            sub_140acf650(s + 0x1b0);
            sub_140acf650(s + 0x188);
            sub_140acf650(s + 0x160);
            sub_140acf650(s + 0x140);
            sub_140acf650(s + 0x108);
            sub_140acf650(s + 0xe0);
            char* vb = F<char*>(s, 0xc8);
            if (vb != nullptr) sub_140af1ff0(vb, static_cast<std::size_t>(F<char*>(s, 0xd8) - vb));
            sub_1405da940(s + 0x70);
            sub_140acf650(s + 0x48);
            sub_140acf650(s + 0x28);
            sub_140acf650(s + 0x8);
        }
    } g{s};
    void* r = sub_1405e3610(self);
    g.s = nullptr;
    return r;
}

namespace {
// shared_ptr control block release (libstdc++ _M_release, atomic policy).
inline void ReleaseControlBlock(void* cb) {
    if (F<std::uint64_t>(cb, 0x8) == 0x100000001ull) {
        F<std::uint64_t>(cb, 0x8) = 0;
        GB_VCALL(void(void*), cb, 0x10)(cb);
        GB_VCALL(void(void*), cb, 0x18)(cb);
    } else if (__atomic_sub_fetch(&F<std::int32_t>(cb, 0x8), 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(cb);
    }
}

inline void DestroyBody(void* self) {
    F<void*>(self, 0x0) = GB_GP(void, 0x140c8e630);
    void* cb = F<void*>(self, 0x50);
    if (cb != nullptr) ReleaseControlBlock(cb);
    char* s = static_cast<char*>(self);
    if (F<char*>(self, 0x28) != s + 0x38) sub_140af1ff0(F<char*>(self, 0x28), F<std::uint64_t>(self, 0x38) + 1);
    if (F<char*>(self, 0x8) != s + 0x18) sub_140af1ff0(F<char*>(self, 0x8), F<std::uint64_t>(self, 0x18) + 1);
}
}  // namespace

// 0x1405e8410
void sub_1405e8410(void* self) {
    DestroyBody(self);
    sub_140ace5f0(self);
}

// 0x1405e84c0
void sub_1405e84c0(void* self) {
    DestroyBody(self);
    sub_140ace5f0(self);
    sub_140af1ff0(self, 0x58);
}

}  // namespace gt::world

GB_HOOK(0x1405e3160, gt::world::TriBatcher_Flush)
GB_HOOK(0x1405e3610, gt::world::sub_1405e3610)
GB_HOOK(0x1405e37c0, gt::world::sub_1405e37c0)
GB_HOOK(0x1405e8410, gt::world::sub_1405e8410)
GB_HOOK(0x1405e84c0, gt::world::sub_1405e84c0)
