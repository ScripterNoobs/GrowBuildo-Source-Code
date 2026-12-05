// Batch gt-0008 (work/batches.json index 7): one function, 0x140022290.
//
// "Native pickup capacity notices" self-test step (strings at 0x140ba8c38..):
// a per-frame state machine on the large gt-app game/client root object that
// places a "Dummy sign" fixture tile, injects a pickup object into the world
// object list, checks the backpack-full / item-maxed tile notice text and
// its two-second lifetime, then restores the tile and reports PASS.
//
// The root object is opaque (offsets up to 0xedb8), so fields are accessed
// with GB_FIELD at the observed offsets.  Inlined libstdc++ containers:
//   +0x4040  std::list sentinel (notice nodes: key +0x14, flag +0x10,
//            text object at +0x10, std::deque<12-byte> finish at +0x48/+0x50/+0x60)
//   +0xed20  std::list sentinel (world objects, 0x30-byte nodes), size at +0xed30
//   +0xed78  std::map<int, ...> header (root +0xed80), lookup key +0xedb8
//   +0xebb0  std::vector<{u16,u16}> begin/end/cap at +0xebb0/+0xebb8/+0xebc0
//   +0xec98  tile array (stride 0xf8), width +0xec68, height +0xec6c
// The original has no EH handler for this function (no landing pads), so the
// temporary std::string is disposed explicitly on the normal paths only.
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
// variadic log (printf-like)
int sub_1405c0d60(const char* fmt, ...);
// std::__throw_out_of_range(const char*)
[[noreturn]] void sub_140b99a80(const char* what);
void sub_140072850(void* game, int id);
void* sub_1401a7970(void* out, void* p, int id);
void* sub_140008d50();
unsigned int sub_1405ccfa0(unsigned int flag);
void sub_14006c980(void* game);
// std::vector<...>::operator=(const vector&)
void sub_140087b90(void* dst, const void* src);
// std::vector<{u16,u16}>::_M_realloc_append(const T&)
void sub_14009cd40(void* vec, const void* value);
// tile copy (dst, src)
void sub_140021fe0(void* dst, const void* src);
void sub_140791f90(void* tile, int v);
// std::string::assign(const char*)
void* sub_140ad1160(void* str, const char* s);
// std::string assign from range [b, e)
void sub_14009c050(void* str, const char* b, const char* e);
int sub_14073eba0(void* item, int prop);
// operator new(size_t)
void* sub_140af2030(std::uint64_t size);
// std::__detail::_List_node_base::_M_hook(node, pos)
void sub_140ae6730(void* node, void* pos);
// std::__detail::_List_node_base::_M_unhook(node)
void sub_140ae6750(void* node);
// operator delete(void*, size_t)
void sub_140af1ff0(void* p, std::uint64_t size);
// self-test PASS/FAIL logger
void sub_140305160(const char* fmt, ...);
// returns a std::string (hidden result pointer) built from a text object
void* sub_14077da30(void* out_str, void* src);
// string contains/equals test
bool sub_140076850(void* str, const char* s);
// std::__cxx11::string::_M_dispose / destructor
void sub_140acf650(void* str);
}

namespace gt::world {

namespace {

inline const char* Str(std::uint64_t va) { return GB_GP(const char, va); }

// std::deque<12-byte element>::back() of a notice node (finish iterator at
// +0x48 cur / +0x50 first / +0x60 node, 480-byte buffers).  Returns the
// one-past-the-element pointer as the original does (fields at -0xc / -0x8).
inline char* NoticeDequeEnd(char* node) {
    char* cur = GB_FIELD(char*, node, 0x48);
    if (cur == GB_FIELD(char*, node, 0x50))
        cur = *reinterpret_cast<char**>(GB_FIELD(char*, node, 0x60) - 8) + 0x1e0;
    return cur;
}

inline std::uint32_t Fail(std::uint64_t msg_va) {
    sub_1405c0d60(Str(0x140ba8c38), Str(msg_va));  // "Native pickup capacity notices: %s"
    return 0xffffffffu;
}

}  // namespace

// 0x140022290 (2375 bytes)
std::uint32_t PickupCapacityNoticesStep(void* self) {
    char* g = static_cast<char*>(self);
    const std::uint32_t now = GB_FIELD(std::uint32_t, g, 0x1cc);
    const int state = GB_FIELD(int, g, 0xd048);

    if (state == 0) {
        if (now - GB_FIELD(std::uint32_t, g, 0xd2f0) <= 0x2bb) return 0;

        // std::map<int, ...>::at(key)
        char* x = GB_FIELD(char*, g, 0xed80);
        if (x == nullptr) sub_140b99a80(Str(0x140ba8a44));  // "map::at"
        char* const header = g + 0xed78;
        const int key = GB_FIELD(int, g, 0xedb8);
        char* y = header;
        do {
            char* left = GB_FIELD(char*, x, 0x10);
            char* right = GB_FIELD(char*, x, 0x18);
            if (key > GB_FIELD(int, x, 0x20)) {
                x = right;
            } else {
                y = x;
                x = left;
            }
        } while (x != nullptr);
        if (header == y || key < GB_FIELD(int, y, 0x20)) sub_140b99a80(Str(0x140ba8a44));

        GB_FIELD(std::uint32_t, g, 0x1d4) = now + 500;
        sub_140072850(g, 0x40000050);
        alignas(16) std::int32_t out[12];
        sub_1401a7970(out, g + 0x2220, GB_FIELD(int, y, 0x48));
        const std::int32_t dir = out[1];
        char* app = static_cast<char*>(sub_140008d50());
        if (dir != static_cast<std::int32_t>(
                       sub_1405ccfa0(static_cast<std::uint8_t>(GB_FIELD(std::uint8_t, app, 0x1e4) ^ 1)))) {
            return Fail(0x140ba8c18);  // "direction key used system clock"
        }

        sub_14006c980(g);
        GB_FIELD(std::uint8_t, g, 0xd060) = GB_FIELD(std::uint8_t, g, 0xeba8);
        GB_FIELD(std::uint32_t, g, 0xd064) = GB_FIELD(std::uint32_t, g, 0xebac);
        sub_140087b90(g + 0xd068, g + 0xebb0);
        std::uint64_t count = GB_FIELD(std::uint32_t, g, 0xebac);
        const std::uint16_t w_ebd8 = GB_FIELD(std::uint16_t, g, 0xebd8);
        char* begin = GB_FIELD(char*, g, 0xebb0);
        std::uint64_t lo = GB_FIELD(std::uint64_t, g, 0xebc8);
        std::uint64_t hi = GB_FIELD(std::uint64_t, g, 0xebd0);
        GB_FIELD(std::uint16_t, g, 0xd090) = w_ebd8;
        const std::uint64_t q_ebda = GB_FIELD(std::uint64_t, g, 0xebda);
        GB_FIELD(std::uint64_t, g, 0xd080) = lo;
        GB_FIELD(std::uint64_t, g, 0xd088) = hi;
        GB_FIELD(std::uint64_t, g, 0xd092) = q_ebda;

        char* end = GB_FIELD(char*, g, 0xebb8);
        if (static_cast<std::uint64_t>((end - begin) >> 2) < count) {
            std::uint32_t n = 100;
            do {
                if (end == GB_FIELD(char*, g, 0xebc0)) {
                    alignas(4) std::uint16_t elem[2];
                    elem[0] = static_cast<std::uint16_t>(n);
                    elem[1] = 200;
                    sub_14009cd40(g + 0xebb0, elem);
                    end = GB_FIELD(char*, g, 0xebb8);
                    begin = GB_FIELD(char*, g, 0xebb0);
                } else {
                    *reinterpret_cast<std::uint16_t*>(end) = static_cast<std::uint16_t>(n);
                    end += 4;
                    *reinterpret_cast<std::uint16_t*>(end - 2) = 200;
                    GB_FIELD(char*, g, 0xebb8) = end;
                }
                count = GB_FIELD(std::uint32_t, g, 0xebac);
                ++n;
            } while (static_cast<std::uint64_t>((end - begin) >> 2) < count);
        }

        // node position (+0x50) + (1, 15.875) / + (-1, -15.875) lane-wise
        const float px = GB_FIELD(float, y, 0x50);
        const float py = GB_FIELD(float, y, 0x54);
        const float spawn_x = 1.0f + px;      // xmm7 lane 0
        const float spawn_y = -15.875f + py;  // xmm6 lane 1
        char* app2 = static_cast<char*>(sub_140008d50());
        const unsigned int clock =
            sub_1405ccfa0(static_cast<std::uint8_t>(GB_FIELD(std::uint8_t, app2, 0x1e4) ^ 1));
        const int width = GB_FIELD(int, g, 0xec68);
        const int tx = static_cast<int>((spawn_x + 8.0f) * 0.03125f);
        const int ty = static_cast<int>((spawn_y + 8.0f) * 0.03125f);
        const int idx = width * ty + tx;
        GB_FIELD(int, g, 0xd058) = idx;
        if ((tx | ty) < 0 || width <= tx || GB_FIELD(int, g, 0xec6c) <= ty ||
            GB_FIELD(std::uint16_t, GB_FIELD(char*, g, 0xec98) + static_cast<std::int64_t>(idx) * 0xf8, 0x14) != 0) {
            return Fail(0x140ba8c66);  // "fixture tile must be empty"
        }
        sub_140021fe0(g + 0xd0a0, GB_FIELD(char*, g, 0xec98) + static_cast<std::int64_t>(idx) * 0xf8);

        char* tile = GB_FIELD(char*, g, 0xec98) + static_cast<std::int64_t>(GB_FIELD(int, g, 0xd058)) * 0xf8;
        GB_FIELD(std::uint16_t, tile, 0x14) = 0x14;
        std::uint16_t* gw = GB_G(std::uint16_t*, 0x140d055c0);
        const std::uint16_t t1a = GB_FIELD(std::uint16_t, tile, 0x1a);
        GB_FIELD(std::uint8_t, tile, 0x1c) = 2;
        GB_FIELD(std::uint16_t, tile, 0xf2) = static_cast<std::uint16_t>(*gw + t1a + 0x14);
        sub_140791f90(tile, 1);
        sub_140ad1160(tile + 0x60, Str(0x140ba8c5b));  // "Dummy sign"
        sub_14009c050(tile + 0xa8, Str(0x140ba9c70), Str(0x140ba9c70) + 0x11);
        if (sub_14073eba0(GB_FIELD(char*, g, 0xeb88) + 0x15e0, 0x30) != 0) {
            return Fail(0x140ba8c88);  // "original sign metadata must permit collection"
        }

        char* obj = static_cast<char*>(sub_140af2030(0x30));
        GB_FIELD(std::uint16_t, obj, 0x10) = 2;
        GB_FIELD(std::uint16_t, obj, 0x1c) = 1;
        GB_FIELD(std::int32_t, obj, 0x20) = 0x7ffffff0;
        GB_FIELD(std::uint32_t, obj, 0x24) = clock - 1000;
        GB_FIELD(std::uint32_t, obj, 0x28) = 0;
        GB_FIELD(float, obj, 0x14) = spawn_x;
        GB_FIELD(float, obj, 0x18) = spawn_y;
        sub_140ae6730(obj, g + 0xed20);
        GB_FIELD(std::uint64_t, g, 0xed30) += 1;
        GB_FIELD(int, g, 0xd048) = 1;
        GB_FIELD(std::uint32_t, g, 0xd04c) = now;
        return 0;
    }

    // Find the injected object (+0x20 == 0x7ffffff0) in the world object list.
    char* const objs = g + 0xed20;
    char* obj = GB_FIELD(char*, g, 0xed20);
    while (obj != objs && GB_FIELD(std::int32_t, obj, 0x20) != 0x7ffffff0) obj = *reinterpret_cast<char**>(obj);
    if (obj == objs) return Fail(0x140ba8cb8);  // "rejected fixture object disappeared"

    // Find the notice for the fixture tile.
    char* const notices = g + 0x4040;
    char* notice = GB_FIELD(char*, g, 0x4040);
    bool found = false;
    if (notice != notices) {
        const int tile_idx = GB_FIELD(int, g, 0xd058);
        for (;;) {
            if (tile_idx == GB_FIELD(int, notice, 0x14)) {
                found = true;
                break;
            }
            notice = *reinterpret_cast<char**>(notice);
            if (notices == notice) break;
        }
    }

    if (!found) {
        if (state == 1) {
            if (now - GB_FIELD(std::uint32_t, g, 0xd04c) <= 0x5dc) return 0;
            return Fail(0x140ba8ce0);  // "backpack-full notice not rendered"
        }
        if (state == 2) {
            if (now - GB_FIELD(std::uint32_t, g, 0xd050) <= 0x7d0)
                return Fail(0x140ba8d68);  // "duplicate renewed notice lifetime"
            char* end = GB_FIELD(char*, g, 0xebb8);
            *reinterpret_cast<std::uint16_t*>(end - 4) = 2;
            *reinterpret_cast<std::uint8_t*>(end - 2) = 0xc8;
            GB_FIELD(std::uint32_t, obj, 0x28) = 0;
            GB_FIELD(std::uint32_t, g, 0xd04c) = now;
            GB_FIELD(int, g, 0xd048) = 3;
            return 0;
        }
        if (now - GB_FIELD(std::uint32_t, g, 0xd04c) <= 0x5dc) return 0;
        return Fail(0x140ba8da8);  // "item-maxed notice not rendered"
    }

    void* const text = notice + 0x10;
    alignas(16) std::uint8_t str[0x30];

    if (state == 1) {
        if (GB_FIELD(int, g, 0xb4fc) == 0) {
            if (now - GB_FIELD(std::uint32_t, g, 0xd04c) <= 0x5dc) return 0;
            return Fail(0x140ba8ce0);  // "backpack-full notice not rendered"
        }
        if (!(now + 0x12c < GB_FIELD(std::uint32_t, obj, 0x28)))
            return Fail(0x140ba8d08);  // "pickup activation used system clock"
        sub_14077da30(str, text);
        if (sub_140076850(str, Str(0x140ba8d2c)) &&  // "`w`4(Backpack full)````\n"
            GB_FIELD(int, notice, 0x14) == GB_FIELD(int, g, 0xd058) &&
            GB_FIELD(std::int32_t, notice, 0x10) == -1) {
            char* e = NoticeDequeEnd(notice);
            if (GB_FIELD(std::uint32_t, e, -0x8) - GB_FIELD(std::uint32_t, e, -0xc) == 0x7d0) {
                sub_140acf650(str);
                e = NoticeDequeEnd(notice);
                GB_FIELD(std::uint32_t, g, 0xd050) = GB_FIELD(std::uint32_t, e, -0xc);
                GB_FIELD(std::uint32_t, g, 0xd054) = GB_FIELD(std::uint32_t, e, -0x8);
                GB_FIELD(std::uint32_t, obj, 0x28) = 0;
                GB_FIELD(int, g, 0xd048) = 2;
                return 0;
            }
        }
        sub_140acf650(str);
        return Fail(0x140ba8d48);  // "backpack-full state/type/timing"
    }

    if (state == 2) {
        const std::uint32_t since = GB_FIELD(std::uint32_t, g, 0xd050);
        if (now - since > 0x7d0) return Fail(0x140ba8d8a);  // "notice survived strict expiry"
        char* e = NoticeDequeEnd(notice);
        if (GB_FIELD(std::uint32_t, e, -0xc) == since &&
            GB_FIELD(std::uint32_t, e, -0x8) == GB_FIELD(std::uint32_t, g, 0xd054))
            return 0;
        return Fail(0x140ba8d68);  // "duplicate renewed notice lifetime"
    }

    if (GB_FIELD(int, g, 0xb4fc) == 0) {
        if (now - GB_FIELD(std::uint32_t, g, 0xd04c) <= 0x5dc) return 0;
        return Fail(0x140ba8da8);  // "item-maxed notice not rendered"
    }
    if (GB_FIELD(std::uint32_t, obj, 0x28) == 0) return Fail(0x140ba8e99);  // "item-maxed state/timing"

    sub_14077da30(str, text);
    if (sub_140076850(str, Str(0x140ba8dc7))) {  // "`w`!(item maxed)````\n"
        char* e = NoticeDequeEnd(notice);
        if (GB_FIELD(std::uint32_t, e, -0x8) - GB_FIELD(std::uint32_t, e, -0xc) == 0x7d0) {
            sub_140acf650(str);
            GB_FIELD(std::uint8_t, g, 0xeba8) = GB_FIELD(std::uint8_t, g, 0xd060);
            GB_FIELD(std::uint32_t, g, 0xebac) = GB_FIELD(std::uint32_t, g, 0xd064);
            sub_140087b90(g + 0xebb0, g + 0xd068);
            const std::uint16_t w = GB_FIELD(std::uint16_t, g, 0xd090);
            const std::uint64_t lo = GB_FIELD(std::uint64_t, g, 0xd080);
            const std::uint64_t hi = GB_FIELD(std::uint64_t, g, 0xd088);
            const int idx = GB_FIELD(int, g, 0xd058);
            GB_FIELD(std::uint16_t, g, 0xebd8) = w;
            const std::uint64_t q = GB_FIELD(std::uint64_t, g, 0xd092);
            GB_FIELD(std::uint64_t, g, 0xebc8) = lo;
            GB_FIELD(std::uint64_t, g, 0xebd0) = hi;
            char* tile = GB_FIELD(char*, g, 0xec98) + static_cast<std::int64_t>(idx) * 0xf8;
            GB_FIELD(std::uint64_t, g, 0xebda) = q;
            sub_140021fe0(tile, g + 0xd0a0);
            GB_FIELD(std::uint64_t, g, 0xed30) -= 1;
            sub_140ae6750(obj);
            sub_140af1ff0(obj, 0x30);
            GB_FIELD(int, g, 0xd048) = 4;
            sub_140305160(Str(0x140ba8de0));
            return 1;
        }
    }
    sub_140acf650(str);
    return Fail(0x140ba8e99);  // "item-maxed state/timing"
}

}  // namespace gt::world

GB_HOOK(0x140022290, gt::world::PickupCapacityNoticesStep)
