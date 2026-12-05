// Batch gt-0128 (work/batches.json index 127): two gt-app "chat / console"
// functions from rebuild-asm/text/chunks/14022053e.asm (line 7993 ff.).
//
// 0x14022b140  destructor of a block of seven std::function members
//              (+0x00 .. +0xc0), destroyed in reverse order.
// 0x14022b210  builds a request record on the stack, hands it to
//              0x140756110, then looks up std::map<int, X>::at(7) in
//              ctx[1]+0x140 and calls 0x1407562e0 with fifteen callbacks.
//              Hex-Rays (7 warnings, JUMPOUT) was checked against the asm:
//              the return type is void (xmm0 "double" is junk), and the throw
//              path (0x14022b989) shares the landing pad that destroys every
//              stack std::function, the seven-function block and the record.
//
// Stack layout of 0x14022b210 (rsp-relative in the original):
//   0x080..0x120  six std::function (empty)
//   0x140         std::function {functor = ctx[3], manager = *(0x140bf6280),
//                 invoker = 0x14024fc40}
//   0x160         std::function (empty)
//   0x180         record (0x58): +0x0c byte a2, +0x0e byte a2>>16,
//                 +0x18 / [+0x38]+0x1c filled by 0x14073e880,
//                 +0x38 = &record, +0x40..+0x58 vector (begin/end/cap)
//   0x1e0         block of seven std::function (dtor 0x14022b140)
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

using gt::enet::RawStdFunction;

extern "C" {
void sub_140af1ff0(void* p, std::uint64_t size);              // operator delete(void*, size_t)
[[noreturn]] void sub_140b99a80(const char* what);            // std::__throw_out_of_range
char* sub_140008d50();                                        // app singleton getter
void sub_14073e880(void* dst, std::uint32_t value);
void sub_140756110(void* self, void* owner, void* record, std::int32_t value);
void sub_1407562e0(void* self, void* owner, void* a3, void* a4, std::int32_t value, void* map_value,
                   RawStdFunction* f160, RawStdFunction* f140, RawStdFunction* f120,
                   RawStdFunction* f100, RawStdFunction* fe0, RawStdFunction* fc0,
                   RawStdFunction* fa0, RawStdFunction* f80, RawStdFunction* block1e0);
void sub_14024fc40();                                         // std::function invoker (address only)
}

namespace gt::chat {

namespace {

inline void DestroyStdFunction(RawStdFunction* f) {
    if (f->manager != nullptr) f->manager(f, f, 3);
}

// Owns a std::function on the stack (destroyed by its manager, op 3).
struct StackFunction {
    RawStdFunction f;
    StackFunction() { std::memset(&f, 0, sizeof(f)); }
    ~StackFunction() { DestroyStdFunction(&f); }
};

// Seven consecutive std::function (dtor == 0x14022b140).
struct StackFunctionBlock7 {
    RawStdFunction f[7];
    StackFunctionBlock7() { std::memset(f, 0, sizeof(f)); }
    ~StackFunctionBlock7() {
        for (int i = 6; i >= 0; --i) DestroyStdFunction(&f[i]);
    }
};

// 0x58-byte record at rsp+0x180; only its vector at +0x40 is released.
// layout: record +0x0c u8, +0x0e u8, +0x18, +0x38 self pointer, +0x40 begin, +0x50 cap
struct StackRecord {
    alignas(16) std::uint8_t raw[0x58];
    ~StackRecord() {
        char* begin = GB_FIELD(char*, raw, 0x40);
        if (begin != nullptr) {
            sub_140af1ff0(begin, static_cast<std::uint64_t>(GB_FIELD(char*, raw, 0x50) - begin));
        }
    }
};

// sub_140008d50()+0x1e4 selects between the ints at +0x1cc and +0x1d4.
inline std::int32_t SelectedValue() {
    if (sub_140008d50()[0x1e4] != 0) return GB_FIELD(std::int32_t, sub_140008d50(), 0x1cc);
    return GB_FIELD(std::int32_t, sub_140008d50(), 0x1d4);
}

}  // namespace

// 0x14022b140: seven std::function members, destroyed from +0xc0 down to +0x00.
void FunctionBlock7Dtor(RawStdFunction* f) {
    for (int i = 6; i >= 0; --i) DestroyStdFunction(&f[i]);
}

// 0x14022b210.  ctx: four pointers ([0] owner, [1] map holder, [2], [3]).
void sub_14022b210(void** ctx, std::uint32_t a2) {
    StackRecord rec;
    std::memset(rec.raw, 0, sizeof(rec.raw));
    GB_FIELD(void*, rec.raw, 0x38) = rec.raw;
    GB_FIELD(std::uint8_t, rec.raw, 0x0c) = static_cast<std::uint8_t>(a2);
    char* owner = static_cast<char*>(ctx[0]);
    std::uint32_t v2c = GB_FIELD(std::uint32_t, owner, 0x2c);
    GB_FIELD(std::uint8_t, rec.raw, 0x0e) = static_cast<std::uint8_t>(a2 >> 16);
    sub_14073e880(rec.raw + 0x18, GB_FIELD(std::uint32_t, owner, 0x28));
    sub_14073e880(GB_FIELD(char*, rec.raw, 0x38) + 0x1c, v2c);

    char* base = static_cast<char*>(ctx[0]);
    std::int32_t value = SelectedValue();
    sub_140756110(base + 0xe0, ctx[0], rec.raw, value);

    char* base2 = static_cast<char*>(ctx[0]);
    StackFunctionBlock7 block;
    StackFunction f80, fa0, fc0, fe0, f100, f120, f140, f160;
    f140.f.storage[0] = reinterpret_cast<std::uint64_t>(ctx[3]);
    f140.f.manager = GB_G(gt::enet::StdFunctionManager, 0x140bf6280);
    f140.f.invoker = reinterpret_cast<void*>(&sub_14024fc40);

    // std::map<int, X>::at(7) on ctx[1]+0x140 (header +0x148, root +0x150).
    char* holder = static_cast<char*>(ctx[1]);
    char* header = holder + 0x148;
    char* node = GB_FIELD(char*, holder, 0x150);
    char* found = header;
    if (node == nullptr) sub_140b99a80(GB_GP(const char, 0x140bf53d7));  // "map::at"
    do {
        if (GB_FIELD(std::int32_t, node, 0x20) > 6) {
            found = node;
            node = GB_FIELD(char*, node, 0x10);
        } else {
            node = GB_FIELD(char*, node, 0x18);
        }
    } while (node != nullptr);
    if (header == found || GB_FIELD(std::int32_t, found, 0x20) > 7) {
        sub_140b99a80(GB_GP(const char, 0x140bf53d7));  // "map::at"
    }

    std::int32_t value2 = SelectedValue();
    void* owner2 = ctx[0];
    void* a3 = ctx[1];
    void* a4 = ctx[2];
    sub_1407562e0(base2 + 0xe0, owner2, a3, a4, value2, found + 0x28, &f160.f, &f140.f, &f120.f,
                  &f100.f, &fe0.f, &fc0.f, &fa0.f, &f80.f, block.f);
}

}  // namespace gt::chat

GB_HOOK(0x14022b140, gt::chat::FunctionBlock7Dtor)
GB_HOOK(0x14022b210, gt::chat::sub_14022b210)
