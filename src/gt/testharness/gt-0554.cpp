// Batch gt-0554 (work/batches.json index 553): destructors of the
// verification-harness fixture objects (inlined std::function, std::string,
// std::vector, std::map and std::shared_ptr destruction) and the
// "unexpected native tile fixture integrity report" throw stub.
//
// Layout notes (GCC __cxx11 ABI, offsets relative to the object):
//   std::function   32 bytes: _Any_data +0x00, _M_manager +0x10, _M_invoker +0x18
//                   destroyed with _M_manager(&data, &data, __destroy_functor = 3)
//   std::string     32 bytes: _M_p +0x00, length +0x08, local buf / capacity +0x10
//   std::vector     24 bytes: begin +0x00, end +0x08, end_of_storage +0x10
//   std::map        root (_M_parent) at +0x10 of the tree; nodes: left +0x10, right +0x18
//
// 0x140b73100 (47 KB fixture driver) is not converted in this batch.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);              // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                      // __cxa_allocate_exception
void sub_140af2410(void* ex);                                 // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* ex, void* tinfo, void* dtor);  // __cxa_throw
void sub_140abd5c0(void* self, const char* what);             // std::runtime_error(const char*)
void sub_140abd840(void* self);                               // std::runtime_error::~runtime_error
void sub_140acf650(void* str);                                // std::string::_M_dispose
void* sub_140219e30(void* self);
void sub_1402420a0(void* node);
void sub_140241ef0(void* node);
void sub_140241d40(void* node);
void sub_14009cac0(void* node);
void sub_14009c910(void* node);
void sub_1400b61f0(void* node);
void sub_140284ee0(void* p);
void sub_1400057b0(void* p);
void sub_140077ce0(void* ctrl);                               // _Sp_counted_base::_M_release (slow path)
void sub_1407c7e80(void* self, std::uint64_t a2, std::uint64_t a3);
void sub_1407ab180(void* p, std::uint64_t value);
void sub_1407a7ee0(void* self, std::uint64_t a2, std::uint64_t a3);
void sub_1400776c0(void* p);
}

namespace gt::testharness {
namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using FnMgr = void (*)(void* dest, void* src, int op);

inline u8* at(void* base, std::size_t off) { return static_cast<u8*>(base) + off; }

// ~std::function at base+off.
inline void FnDestroy(void* base, std::size_t off) {
    FnMgr mgr = GB_FIELD(FnMgr, base, off + 0x10);
    if (mgr) mgr(at(base, off), at(base, off), 3);
}

// std::string::_M_dispose inlined.
inline void StrDispose(void* s) {
    char* p = GB_FIELD(char*, s, 0);
    if (p != reinterpret_cast<char*>(at(s, 0x10))) sub_140af1ff0(p, GB_FIELD(u64, s, 0x10) + 1);
}

// _Vector_base::~_Vector_base inlined (begin at v, end_of_storage at v+0x10).
inline void VecDealloc(void* v) {
    u8* b = GB_FIELD(u8*, v, 0);
    if (b) sub_140af1ff0(b, static_cast<u64>(GB_FIELD(u8*, v, 0x10) - b));
}

// Top level of _Rb_tree::_M_erase inlined: root pointer stored at base+off.
inline void MapErase(void* base, std::size_t off, void (*erase_right)(void*), u64 node_size) {
    void* node = GB_FIELD(void*, base, off);
    while (node) {
        erase_right(GB_FIELD(void*, node, 0x18));
        void* next = GB_FIELD(void*, node, 0x10);
        sub_140af1ff0(node, node_size);
        node = next;
    }
}

// std::shared_ptr control block release (inlined _M_release with the
// use==weak==1 fast path).
inline void SpRelease(void* ctrl) {
    if (GB_FIELD(u64, ctrl, 8) == 0x100000001ull) {
        GB_FIELD(u64, ctrl, 8) = 0;
        GB_VCALL(void(void*), ctrl, 0x10)(ctrl);
        GB_VCALL(void(void*), ctrl, 0x18)(ctrl);
    } else if (__atomic_sub_fetch(&GB_FIELD(int, ctrl, 8), 1, __ATOMIC_ACQ_REL) == 0) {
        sub_140077ce0(ctrl);
    }
}

// Owned polymorphic object (0x268 bytes) deleted through its virtual
// deleting destructor; the original devirtualizes slot 1 == 0x1407c73b0.
inline void DeleteOwned268(void* obj) {
    void* slot = GB_FIELD(void*, GB_FIELD(void*, obj, 0), 0x8);
    if (slot == reinterpret_cast<void*>(GB_FNP(void(void*), 0x1407c73b0))) {
        GB_FIELD(u64, obj, 0) = GB_G(u64, 0x140d08070) + 0x10;
        sub_1407c7e80(obj, 0, 0x51c130);
        StrDispose(at(obj, 0x248));
        sub_140af1ff0(obj, 0x268);
    } else {
        reinterpret_cast<void (*)(void*)>(slot)(obj);
    }
}

void EraseR_1402420a0(void* n) { sub_1402420a0(n); }
void EraseR_140241ef0(void* n) { sub_140241ef0(n); }
void EraseR_140241d40(void* n) { sub_140241d40(n); }
void EraseR_14009cac0(void* n) { sub_14009cac0(n); }
void EraseR_14009c910(void* n) { sub_14009c910(n); }

}  // namespace

// 0x140b71ed0: two std::function members (+0x20, +0x00).
void DestroyFnPair_71ed0(void* self) {
    FnDestroy(self, 0x20);
    FnDestroy(self, 0x00);
}
// 0x140b71f0e: same layout, separate instance.
void DestroyFnPair_71f0e(void* self) {
    FnDestroy(self, 0x20);
    FnDestroy(self, 0x00);
}
// 0x140b724d0: same layout, separate instance.
void DestroyFnPair_724d0(void* self) {
    FnDestroy(self, 0x20);
    FnDestroy(self, 0x00);
}

// 0x140b71f50 / 0x140b72018: seven std::function members, +0xc0 down to +0x00.
void DestroyFn7_71f50(void* self) {
    for (std::size_t off = 0xc0;; off -= 0x20) {
        FnDestroy(self, off);
        if (off == 0) break;
    }
}
void DestroyFn7_72018(void* self) {
    for (std::size_t off = 0xc0;; off -= 0x20) {
        FnDestroy(self, off);
        if (off == 0) break;
    }
}

// 0x140b720e0: fourteen std::function members, +0x1a0 down to +0x00.
void DestroyFn14_720e0(void* self) {
    for (std::size_t off = 0x1a0;; off -= 0x20) {
        FnDestroy(self, off);
        if (off == 0) break;
    }
}

// 0x140b72870: twelve std::function members, +0x160 down to +0x00.
void DestroyFn12_72870(void* self) {
    for (std::size_t off = 0x160;; off -= 0x20) {
        FnDestroy(self, off);
        if (off == 0) break;
    }
}

// 0x140b7227a: functions and maps.
void Destroy_7227a(void* self) {
    FnDestroy(self, 0x278);
    FnDestroy(self, 0x258);
    MapErase(self, 0x230, EraseR_1402420a0, 0x30);
    MapErase(self, 0x200, EraseR_140241ef0, 0x30);
    MapErase(self, 0x1d0, EraseR_140241d40, 0x38);
    FnDestroy(self, 0x1a0);
    FnDestroy(self, 0x180);
    FnDestroy(self, 0x160);
    FnDestroy(self, 0x140);
    MapErase(self, 0x120, EraseR_14009cac0, 0x30);
    FnDestroy(self, 0xf0);
    MapErase(self, 0xd0, EraseR_14009c910, 0x30);
    FnDestroy(self, 0xa0);
    FnDestroy(self, 0x80);
    FnDestroy(self, 0x60);
    FnDestroy(self, 0x40);
    FnDestroy(self, 0x20);
    FnDestroy(self, 0x00);
}

// 0x140b7250e: five std::function members then the base destructor (tail call,
// its rax is passed through).
void* Destroy_7250e(void* self) {
    FnDestroy(self, 0x5a8);
    FnDestroy(self, 0x588);
    FnDestroy(self, 0x568);
    FnDestroy(self, 0x548);
    FnDestroy(self, 0x528);
    return sub_140219e30(self);
}

// 0x140b725c0: std::unique_ptr<X>::~unique_ptr, X (0x28 bytes) holds a vector
// at +0x08 of 0x118-byte records, each with a map (root +0xf8, 0x48-byte nodes
// holding a std::string at +0x28).
void UniquePtrDestroy_725c0(void** holder) {
    u8* obj = static_cast<u8*>(*holder);
    if (!obj) return;
    u8* end = GB_FIELD(u8*, obj, 0x10);
    for (u8* rec = GB_FIELD(u8*, obj, 0x8); end != rec; rec += 0x118) {
        void* node = GB_FIELD(void*, rec, 0xf8);
        while (node) {
            sub_1400b61f0(GB_FIELD(void*, node, 0x18));
            void* next = GB_FIELD(void*, node, 0x10);
            StrDispose(at(node, 0x28));
            sub_140af1ff0(node, 0x48);
            node = next;
        }
    }
    VecDealloc(obj + 0x8);
    sub_140af1ff0(obj, 0x28);
}

// 0x140b7266e: std::unique_ptr<Y>::~unique_ptr, Y is 0x15e0 bytes.
void UniquePtrDestroy_7266e(void** holder) {
    u8* z = static_cast<u8*>(*holder);
    if (!z) return;
    sub_140284ee0(GB_FIELD(void*, z, 0x15a8));
    VecDealloc(z + 0x14f0);
    if (void* p = GB_FIELD(void*, z, 0x1480)) sub_140af1ff0(p, 0xc0);
    VecDealloc(z + 0x1458);
    FnDestroy(z, 0x13e8);
    FnDestroy(z, 0x13c8);
    if (void* p = GB_FIELD(void*, z, 0x12e0)) sub_140af1ff0(p, 0x28);
    if (void* p = GB_FIELD(void*, z, 0x12d8)) sub_1400057b0(p);
    if (void* p = GB_FIELD(void*, z, 0x12c0)) sub_1400057b0(p);
    FnDestroy(z, 0x1298);
    if (void* p = GB_FIELD(void*, z, 0x1290)) DeleteOwned268(p);
    FnDestroy(z, 0x1268);
    FnDestroy(z, 0x1248);
    FnDestroy(z, 0x1228);
    FnDestroy(z, 0x1208);
    sub_140af1ff0(z, 0x15e0);
}

// 0x140b729d0: vector at +0x170, std::function at +0x100 and +0xe0.
void Destroy_729d0(void* self) {
    VecDealloc(at(self, 0x170));
    FnDestroy(self, 0x100);
    FnDestroy(self, 0xe0);
}

// 0x140b72a40: callable that throws std::runtime_error("unexpected native tile
// fixture integrity report"). The exception object is freed if the
// constructor throws.
[[noreturn]] void ThrowTileIntegrityReport(void*, void*) {
    void* ex = sub_140af2120(0x10);
    {
        struct FreeGuard {
            void* ex;
            ~FreeGuard() {
                if (ex) sub_140af2410(ex);
            }
        } guard{ex};
        sub_140abd5c0(ex, GB_GP(const char, 0x140bfc5f0));
        guard.ex = nullptr;
    }
    sub_140af2760(ex, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

// 0x140b72a90: std::vector<std::shared_ptr<T>>::~vector (16-byte elements).
void SharedPtrVectorDestroy_72a90(void* vec) {
    u8* end = GB_FIELD(u8*, vec, 0x8);
    for (u8* it = GB_FIELD(u8*, vec, 0x0); end != it; it += 0x10) {
        void* ctrl = GB_FIELD(void*, it, 0x8);
        if (ctrl) SpRelease(ctrl);
    }
    VecDealloc(vec);
}

// 0x140b72b20: deleting destructor of a 0x170-byte object. If +0x168 is set
// and the active owner (+0x160, or self) has a non-zero id at +0xa4, the id is
// released first. The storage is freed even if that throws.
void DeletingDestroy_72b20(void* self) {
    void* p168 = GB_FIELD(void*, self, 0x168);
    if (p168) {
        void* owner = GB_FIELD(void*, self, 0x160);
        if (!owner) owner = self;
        u32 id = GB_FIELD(u32, owner, 0xa4);
        if (id) {
            struct DeleteGuard {
                void* p;
                ~DeleteGuard() {
                    if (p) sub_140af1ff0(p, 0x170);
                }
            } guard{self};
            sub_1407ab180(p168, id);
            sub_1407a7ee0(self, 0xa4, 0);
            guard.p = nullptr;
        }
    }
    sub_140af1ff0(self, 0x170);
}

// 0x140b72b90: large fixture-object destructor.
void Destroy_72b90(void* self) {
    if (void* ctrl = GB_FIELD(void*, self, 0x28b8)) SpRelease(ctrl);
    StrDispose(at(self, 0x2890));
    for (u8* s = at(self, 0x2870); s != at(self, 0x27f0); s -= 0x20) StrDispose(s);
    if (void* p = GB_FIELD(void*, self, 0x15b0)) sub_140af1ff0(p, 0xc0);
    FnDestroy(self, 0x1590);
    if (void* p = GB_FIELD(void*, self, 0x1588)) DeleteOwned268(p);
    FnDestroy(self, 0x1560);
    FnDestroy(self, 0x1540);
    FnDestroy(self, 0x1520);
    FnDestroy(self, 0x1500);
}

// 0x140b72fec: destructor of a 0x88-byte record with four strings.
void Record88Destroy_72fec(void* self) {
    StrDispose(at(self, 0x60));
    StrDispose(at(self, 0x40));
    StrDispose(at(self, 0x20));
    StrDispose(self);
}

// 0x140b72d60: std::vector of 0xd8-byte records (vector<Record88> at +0xc0,
// strings at +0x98, +0x78, +0x58, +0x30, +0x10).
void VectorD8Destroy_72d60(void* vec) {
    u8* end = GB_FIELD(u8*, vec, 0x8);
    for (u8* rec = GB_FIELD(u8*, vec, 0x0); end != rec; rec += 0xd8) {
        u8* iend = GB_FIELD(u8*, rec, 0xc8);
        for (u8* r = GB_FIELD(u8*, rec, 0xc0); iend != r; r += 0x88) {
            StrDispose(r + 0x60);
            StrDispose(r + 0x40);
            StrDispose(r + 0x20);
            StrDispose(r);
        }
        VecDealloc(rec + 0xc0);
        StrDispose(rec + 0x98);
        StrDispose(rec + 0x78);
        StrDispose(rec + 0x58);
        StrDispose(rec + 0x30);
        StrDispose(rec + 0x10);
    }
    VecDealloc(vec);
}

// 0x140b72ee8: std::vector of 0x58-byte records (vector at +0x38,
// vector<std::string> at +0x20, string at +0x00).
void Vector58Destroy_72ee8(void* vec) {
    u8* end = GB_FIELD(u8*, vec, 0x8);
    for (u8* rec = GB_FIELD(u8*, vec, 0x0); end != rec; rec += 0x58) {
        VecDealloc(rec + 0x38);
        u8* send = GB_FIELD(u8*, rec, 0x28);
        for (u8* s = GB_FIELD(u8*, rec, 0x20); send != s; s += 0x20) StrDispose(s);
        VecDealloc(rec + 0x20);
        StrDispose(rec);
    }
    VecDealloc(vec);
}

// 0x140b72fb0: destroys the 0x40-byte elements of [*(self+0), **(self+8))
// (member at +0x20, then the std::string at +0x00); no deallocation.
void Range40Destroy_72fb0(void** self) {
    void** endp = static_cast<void**>(self[1]);
    if (!endp) return;
    u8* end = static_cast<u8*>(*endp);
    for (u8* it = static_cast<u8*>(self[0]); end != it;) {
        sub_1400776c0(it + 0x20);
        u8* cur = it;
        it += 0x40;
        sub_140acf650(cur);
    }
}

// 0x140b73070: std::vector of 0x30-byte records with a string at +0x08.
void Vector30Destroy_73070(void* vec) {
    u8* end = GB_FIELD(u8*, vec, 0x8);
    for (u8* rec = GB_FIELD(u8*, vec, 0x0); end != rec; rec += 0x30) StrDispose(rec + 0x8);
    VecDealloc(vec);
}

}  // namespace gt::testharness

GB_HOOK(0x140b71ed0, gt::testharness::DestroyFnPair_71ed0)
GB_HOOK(0x140b71f0e, gt::testharness::DestroyFnPair_71f0e)
GB_HOOK(0x140b71f50, gt::testharness::DestroyFn7_71f50)
GB_HOOK(0x140b72018, gt::testharness::DestroyFn7_72018)
GB_HOOK(0x140b720e0, gt::testharness::DestroyFn14_720e0)
GB_HOOK(0x140b7227a, gt::testharness::Destroy_7227a)
GB_HOOK(0x140b724d0, gt::testharness::DestroyFnPair_724d0)
GB_HOOK(0x140b7250e, gt::testharness::Destroy_7250e)
GB_HOOK(0x140b725c0, gt::testharness::UniquePtrDestroy_725c0)
GB_HOOK(0x140b7266e, gt::testharness::UniquePtrDestroy_7266e)
GB_HOOK(0x140b72870, gt::testharness::DestroyFn12_72870)
GB_HOOK(0x140b729d0, gt::testharness::Destroy_729d0)
GB_HOOK(0x140b72a40, gt::testharness::ThrowTileIntegrityReport)
GB_HOOK(0x140b72a90, gt::testharness::SharedPtrVectorDestroy_72a90)
GB_HOOK(0x140b72b20, gt::testharness::DeletingDestroy_72b20)
GB_HOOK(0x140b72b90, gt::testharness::Destroy_72b90)
GB_HOOK(0x140b72d60, gt::testharness::VectorD8Destroy_72d60)
GB_HOOK(0x140b72ee8, gt::testharness::Vector58Destroy_72ee8)
GB_HOOK(0x140b72fb0, gt::testharness::Range40Destroy_72fb0)
GB_HOOK(0x140b72fec, gt::testharness::Record88Destroy_72fec)
GB_HOOK(0x140b73070, gt::testharness::Vector30Destroy_73070)
