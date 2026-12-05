// Batch pr-0365 (index 364), Proton SDK shared/Manager/ResourceManager.cpp.
//
//  * 0x1405d3ca0  std::map<string, Resource*>::_M_erase (the binary unrolls the
//                 recursion eight levels deep; the visit/free order is the same
//                 as the plain recursion written here)
//  * 0x1405d3fa0  ResourceManager::KillAllResources() (~Resource inlined:
//                 devirtualised ~Surface (0x1405cd9e0, 0x78 bytes) and
//                 ~SurfaceAnim (0x1405cda10, 0x88 bytes); "Wat is type %d")
//  * 0x1405d4100  ResourceManager::~ResourceManager()   (vtable 0x140ba7230 slot 0)
//  * 0x1405d4180  ResourceManager deleting destructor   (slot 1, 0x38 bytes)
//  * 0x1405d4200  std::map<string, Resource*>::find(const char*, size_t) (isra)
//  * 0x1405d58c0  ResourceManager::GetSurfaceResource<SurfaceAnim>(fileName,
//                 TYPE_GUI, bAddBasePath) with m_data[fileName] inlined
//                 (_M_emplace_hint_unique + _M_get_insert_hint_unique_pos)
//  * 0x1405d5db0  ResourceManager::GetSurfaceAnim(fileName) -> (..., true)
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_364_types.hpp"

extern "C" {
void sub_1405d3ca0(void* tree, void* node);
void sub_1405d3fa0(void* self);
char* sub_1405d4200(void* map, const char* p, std::uint64_t n);
void* sub_1405d58c0(void* self, const gt::enet::RawString* fileName, std::uint8_t flag);
void sub_1405cd950(void* surf);                                        // Surface::~Surface
void sub_1405d4300(void* surf);                                        // Surface::Surface
std::uint8_t sub_1405d57c0(void* surf, gt::enet::RawString* file, std::uint8_t flag);  // Surface::LoadFile
char* sub_140aec260(void* node);                                       // _Rb_tree_increment
char* sub_140aec1b0(void* node);                                       // _Rb_tree_decrement
void sub_140aecde0(bool left, void* node, void* parent, void* header); // _Rb_tree_insert_and_rebalance
std::int32_t sub_14017e280(const char* p1, std::uint64_t n1, const char* p2, std::uint64_t n2);  // string compare
void sub_1405cd790(void* out, void* map, const char* p, std::uint64_t n);  // _M_get_insert_unique_pos
void* sub_140af27e0(const void* p, const void* src, const void* dst, std::int64_t hint);  // __dynamic_cast
}

namespace proton {

using namespace proton::b364;

namespace {

inline void FreeNode48(char* n) {
    char* s = F<char*>(n, 0x20);
    if (s != n + 0x30) sub_140af1ff0(s, F<std::uint64_t>(n, 0x30) + 1);
    sub_140af1ff0(n, 0x48);
}

// std::string three-way compare as inlined (memcmp of the common prefix, then
// the clamped length difference).
inline std::int32_t StrCmp(const char* p1, std::uint64_t n1, const char* p2, std::uint64_t n2) {
    std::uint64_t len = n2 <= n1 ? n2 : n1;
    if (len != 0) {
        std::int32_t r = std::memcmp(p1, p2, len);
        if (r != 0) return r;
    }
    std::int64_t d = static_cast<std::int64_t>(n1 - n2);
    if (d > 0x7fffffff) return 0x7fffffff;
    if (d < static_cast<std::int64_t>(-0x80000000ll)) return -1;
    return static_cast<std::int32_t>(d);
}

void* SurfaceDynCast(void* surf) {
    return sub_140af27e0(surf, GB_G(void*, 0x140d06830), GB_G(void*, 0x140d06810), 0);
}

}  // namespace

void ResourceMap_Erase(void* tree, char* x)
{
    while (x != nullptr) {
        sub_1405d3ca0(tree, F<char*>(x, 0x18));
        char* y = F<char*>(x, 0x10);
        FreeNode48(x);
        x = y;
    }
}

void ResourceManager_KillAllResources(void* self)
{
    char* header = At(self, 0x10);
    for (char* it = F<char*>(self, 0x20); it != header; it = sub_140aec260(it)) {
        char* res = F<char*>(it, 0x40);
        if (res == nullptr) continue;
        std::int32_t type = F<std::int32_t>(res, 8);
        if (type == 1) {
            char* surf = F<char*>(res, 0);
            if (surf != nullptr) {
                void* dtor = F<void*>(F<char*>(surf, 0), 8);
                if (dtor == GB_GP(void, 0x1405cd9e0)) {
                    sub_1405cd950(surf);
                    sub_140af1ff0(surf, 0x78);
                } else if (dtor == GB_GP(void, 0x1405cda10)) {
                    F<std::uintptr_t>(surf, 0) = GB_G(std::uintptr_t, 0x140d07e20) + 0x10;
                    sub_1405cd950(surf);
                    sub_140af1ff0(surf, 0x88);
                } else {
                    reinterpret_cast<void (*)(void*)>(dtor)(surf);
                }
            }
        } else {
            sub_140305160(GB_GP(const char, 0x140c8cee8), type);  // "Wat is type %d"
        }
        sub_140af1ff0(res, 0x10);
    }
    for (char* x = F<char*>(self, 0x18); x != nullptr;) {
        sub_1405d3ca0(At(self, 0x8), F<char*>(x, 0x18));
        char* y = F<char*>(x, 0x10);
        FreeNode48(x);
        x = y;
    }
    F<std::uint64_t>(self, 0x18) = 0;
    F<char*>(self, 0x20) = header;
    F<char*>(self, 0x28) = header;
    F<std::uint64_t>(self, 0x30) = 0;
}

void ResourceManager_dtor(void* self)
{
    F<std::uintptr_t>(self, 0) = GB_G(std::uintptr_t, 0x140d07e90) + 0x10;
    sub_1405d3fa0(self);
    for (char* x = F<char*>(self, 0x18); x != nullptr;) {
        sub_1405d3ca0(At(self, 0x8), F<char*>(x, 0x18));
        char* y = F<char*>(x, 0x10);
        FreeNode48(x);
        x = y;
    }
}

void ResourceManager_deleting_dtor(void* self)
{
    F<std::uintptr_t>(self, 0) = GB_G(std::uintptr_t, 0x140d07e90) + 0x10;
    sub_1405d3fa0(self);
    for (char* x = F<char*>(self, 0x18); x != nullptr;) {
        sub_1405d3ca0(At(self, 0x8), F<char*>(x, 0x18));
        char* y = F<char*>(x, 0x10);
        FreeNode48(x);
        x = y;
    }
    sub_140af1ff0(self, 0x38);
}

char* ResourceMap_Find(void* map, const char* key, std::uint64_t keyLen)
{
    char* end = At(map, 0x8);
    char* x = F<char*>(map, 0x10);
    if (x == nullptr) return end;
    char* y = end;
    do {
        if (StrCmp(F<char*>(x, 0x20), F<std::uint64_t>(x, 0x28), key, keyLen) >= 0) {
            y = x;
            x = F<char*>(x, 0x10);
        } else {
            x = F<char*>(x, 0x18);
        }
    } while (x != nullptr);
    if (y == end) return y;
    return StrCmp(key, keyLen, F<char*>(y, 0x20), F<std::uint64_t>(y, 0x28)) >= 0 ? y : end;
}

void* ResourceManager_GetSurfaceResource(void* self, const RawString* fileName, std::uint8_t bAddBasePath)
{
    if (fileName->n == 0) return nullptr;
    char* header = At(self, 0x10);
    char* found = sub_1405d4200(At(self, 0x8), fileName->p, fileName->n);
    char* res;
    if (found != header && (res = F<char*>(found, 0x40)) != nullptr) {
        if (F<std::int32_t>(res, 8) != 1 || F<void*>(res, 0) == nullptr) return nullptr;
        return SurfaceDynCast(F<void*>(res, 0));
    }

    char* surf = static_cast<char*>(sub_140af2030(0x88));
    {
        OnUnwind g{[&] { sub_140af1ff0(surf, 0x88); }};
        sub_1405d4300(surf);
        g.disarm();
    }
    std::uintptr_t animVt = GB_G(std::uintptr_t, 0x140d07e20);
    F<std::uint64_t>(surf, 0x7c) = 0;
    F<std::int32_t>(surf, 0x30) = 1;
    F<std::uintptr_t>(surf, 0) = animVt + 0x10;
    F<std::uint64_t>(surf, 0x74) = 0x100000001ull;
    std::uint8_t ok;
    {
        RawString tmp;
        tmp.p = tmp.buf;
        sub_1400883a0(&tmp, fileName->p, fileName->n);
        OnUnwind tg{[&] { sub_140acf650(&tmp); }};
        ok = sub_1405d57c0(surf, &tmp, bAddBasePath);
        tg.disarm();
        StrFree(&tmp);
    }
    if (ok == 0) {
        void* dtor = F<void*>(F<char*>(surf, 0), 8);
        if (dtor == GB_GP(void, 0x1405cda10)) {
            F<std::uintptr_t>(surf, 0) = animVt + 0x10;
            sub_1405cd950(surf);
            sub_140af1ff0(surf, 0x88);
        } else {
            reinterpret_cast<void (*)(void*)>(dtor)(surf);
        }
        sub_140305160(GB_GP(const char, 0x140c8d078), fileName->p);  // "...Unable to load %s"
        return nullptr;
    }

    res = static_cast<char*>(sub_140af2030(0x10));
    F<char*>(res, 0) = surf;
    F<std::int32_t>(res, 8) = 1;

    // m_data[fileName] = res
    const char* kp = fileName->p;
    std::uint64_t kn = fileName->n;
    char* y = header;
    for (char* x = F<char*>(self, 0x18); x != nullptr;) {
        if (StrCmp(F<char*>(x, 0x20), F<std::uint64_t>(x, 0x28), kp, kn) >= 0) {
            y = x;
            x = F<char*>(x, 0x10);
        } else {
            x = F<char*>(x, 0x18);
        }
    }
    char* slot;
    if (y != header && StrCmp(kp, kn, F<char*>(y, 0x20), F<std::uint64_t>(y, 0x28)) >= 0) {
        slot = y;
    } else {
        char* node = static_cast<char*>(sub_140af2030(0x48));
        F<char*>(node, 0x20) = node + 0x30;
        try {
            sub_1400883a0(node + 0x20, kp, kn);
        } catch (...) {
            sub_140af1ff0(node, 0x48);
            throw;
        }
        F<void*>(node, 0x40) = nullptr;
        const char* np = F<char*>(node, 0x20);
        std::uint64_t nn = F<std::uint64_t>(node, 0x28);

        char* x = nullptr;
        char* p = nullptr;
        bool haveLeft = false;  // insert_left already known to be true
        bool unique = false;
        char* hint = y;
        if (hint == header) {
            if (F<std::uint64_t>(self, 0x30) != 0 &&
                sub_14017e280(F<char*>(F<char*>(self, 0x28), 0x20), F<std::uint64_t>(F<char*>(self, 0x28), 0x28), np,
                              nn) < 0) {
                x = nullptr;
                p = F<char*>(self, 0x28);
            } else {
                unique = true;
            }
        } else if (sub_14017e280(np, nn, F<char*>(hint, 0x20), F<std::uint64_t>(hint, 0x28)) < 0) {
            if (hint == F<char*>(self, 0x20)) {
                p = hint;
                haveLeft = true;
            } else {
                char* before = sub_140aec1b0(hint);
                if (sub_14017e280(F<char*>(before, 0x20), F<std::uint64_t>(before, 0x28), np, nn) < 0) {
                    if (F<void*>(before, 0x18) == nullptr) {
                        x = nullptr;
                        p = before;
                    } else {
                        p = hint;
                        haveLeft = true;
                    }
                } else {
                    unique = true;
                }
            }
        } else if (sub_14017e280(F<char*>(hint, 0x20), F<std::uint64_t>(hint, 0x28), np, nn) < 0) {
            if (hint == F<char*>(self, 0x28)) {
                x = nullptr;
                p = hint;
            } else {
                char* after = sub_140aec260(hint);
                if (sub_14017e280(np, nn, F<char*>(after, 0x20), F<std::uint64_t>(after, 0x28)) < 0) {
                    if (F<void*>(hint, 0x18) == nullptr) {
                        x = nullptr;
                        p = hint;
                    } else {
                        p = after;
                        haveLeft = true;
                    }
                } else {
                    unique = true;
                }
            }
        } else {
            p = nullptr;
            x = hint;  // equivalent key at the hint
        }
        if (unique) {
            alignas(16) char pr[16];
            sub_1405cd790(pr, At(self, 0x8), np, nn);
            x = F<char*>(pr, 0);
            p = F<char*>(pr, 8);
        }
        if (p == nullptr) {
            sub_140acf650(node + 0x20);
            sub_140af1ff0(node, 0x48);
            slot = x;
        } else {
            bool left;
            if (haveLeft) {
                left = true;
            } else {
                left = x != nullptr || p == header;
                if (!left)
                    left = static_cast<std::uint32_t>(sub_14017e280(np, nn, F<char*>(p, 0x20),
                                                                    F<std::uint64_t>(p, 0x28))) >> 31;
            }
            sub_140aecde0(left, node, p, header);
            F<std::uint64_t>(self, 0x30) += 1;
            slot = node;
        }
    }
    F<char*>(slot, 0x40) = res;
    if (F<std::int32_t>(res, 8) != 1 || F<void*>(res, 0) == nullptr) return nullptr;
    return SurfaceDynCast(F<void*>(res, 0));
}

void* ResourceManager_GetSurfaceAnim(void* self, const RawString* fileName)
{
    return sub_1405d58c0(self, fileName, 1);
}

}  // namespace proton

GB_HOOK(0x1405d3ca0, proton::ResourceMap_Erase)
GB_HOOK(0x1405d3fa0, proton::ResourceManager_KillAllResources)
GB_HOOK(0x1405d4100, proton::ResourceManager_dtor)
GB_HOOK(0x1405d4180, proton::ResourceManager_deleting_dtor)
GB_HOOK(0x1405d4200, proton::ResourceMap_Find)
GB_HOOK(0x1405d58c0, proton::ResourceManager_GetSurfaceResource)
GB_HOOK(0x1405d5db0, proton::ResourceManager_GetSurfaceAnim)
