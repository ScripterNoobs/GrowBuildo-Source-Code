// batch pr-0368 (index 367) - Proton GL ES "ShaderPipeline": build and link one
// shader program variant. Strings: "ShaderPipeline: program link failed (variant %d): %s".
// Not part of upstream Proton cb6a6d9ea5; name kept generic.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../include_pending/batch_367_types.hpp"

extern "C" {
int sub_140af2500(void* guard);                    // __cxa_guard_acquire
void sub_140af2630(void* guard);                   // __cxa_guard_release
int sub_140001460(void (*fn)());                   // atexit
void sub_1405d9130();                              // dtor of static vertex-source string
void sub_1405d9160();                              // dtor of static fragment-source string
void* sub_140acf670(void* str, std::uint64_t pos, std::uint64_t n1, const char* s,
                    std::uint64_t n2);             // string::_M_replace
void* sub_140ad2390(void* str, const char* s, std::uint64_t n);  // string::_M_append
void* sub_140ad0ee0(void* str, const char* s);     // string::append(const char*)
[[noreturn]] void sub_140b99a30(const char* what); // std::__throw_length_error
std::uint32_t sub_1405d8e40(std::uint32_t type, const char* src);  // compile shader
void sub_1405c0d60(const char* fmt, ...);          // LogMsg
}

namespace proton {
namespace {

// GL entry points loaded at runtime (pointers in .bss).
using PfnCreateProgram = std::uint32_t (*)();
using PfnAttachShader = void (*)(std::uint32_t, std::uint32_t);
using PfnBindAttribLocation = void (*)(std::uint32_t, std::uint32_t, const char*);
using PfnLinkProgram = void (*)(std::uint32_t);
using PfnDeleteShader = void (*)(std::uint32_t);
using PfnGetProgramiv = void (*)(std::uint32_t, std::uint32_t, std::int32_t*);
using PfnGetProgramInfoLog = void (*)(std::uint32_t, std::int32_t, std::int32_t*, char*);
using PfnGetUniformLocation = std::int32_t (*)(std::uint32_t, const char*);
using PfnUseProgram = void (*)(std::uint32_t);
using PfnUniform1i = void (*)(std::int32_t, std::int32_t);

// String pool of this function (0x140c8d724 + off).
inline const char* S(std::uint64_t off) { return GB_GP(const char, 0x140c8d724) + off; }

// static std::string objects: ptr at +0, length at +8, SSO buffer at +0x10
#define VS_STR GB_GP(void, 0x140df0c20)
#define VS_LEN GB_G(std::uint64_t, 0x140df0c28)
#define FS_STR GB_GP(void, 0x140df0c00)
#define FS_LEN GB_G(std::uint64_t, 0x140df0c08)

[[noreturn]] inline void LenErr() { sub_140b99a30(S(1)); }  // "basic_string::append"

}  // namespace

std::uint32_t ShaderPipeline_BuildVariant(std::uint32_t variant)
{
    // static std::string vs;
    if (GB_G(std::uint8_t, 0x140df0b68) == 0 && sub_140af2500(GB_GP(void, 0x140df0b68)) != 0) {
        GB_G(std::uint8_t, 0x140df0c30) = 0;
        GB_G(void*, 0x140df0c20) = GB_GP(void, 0x140df0c30);
        GB_G(std::uint64_t, 0x140df0c28) = 0;
        sub_140001460(sub_1405d9130);
        sub_140af2630(GB_GP(void, 0x140df0b68));
    }
    sub_140acf670(VS_STR, 0, VS_LEN, S(0), 0);  // vs = ""
    if (VS_LEN + 0x8000000000000068ull <= 0x66) LenErr();
    sub_140ad2390(VS_STR, S(0x1c), 0x67);
    const std::uint32_t hasTex = variant & 1;
    std::uint32_t hasColor = variant & 2;
    if (hasTex != 0) {
        if (VS_LEN + 0x8000000000000029ull <= 0x27) LenErr();
        sub_140ad2390(VS_STR, S(0x84), 0x28);
    }
    if (hasColor != 0) {
        if (VS_LEN + 0x8000000000000019ull <= 0x17) LenErr();
        hasColor = 2;
        sub_140ad2390(VS_STR, S(0xad), 0x18);
    }
    const std::uint32_t hasClip = variant & 4;
    if (hasClip != 0) sub_140ad0ee0(VS_STR, S(0xcc));
    const std::uint32_t hasLight = variant & 8;
    if (hasLight != 0) sub_140ad0ee0(VS_STR, S(0x104));
    if (VS_LEN + 0x8000000000000059ull <= 0x57) LenErr();
    sub_140ad2390(VS_STR, S(0x1ac), 0x58);
    if (hasTex != 0) sub_140ad0ee0(VS_STR, S(0x205));
    {
        std::uint64_t n;
        const char* src;
        if (hasColor != 0) {
            n = 0x1b;
            src = GB_GP(const char, 0x140c8d708);  // "\tvec4 baseColor = a_color;\n"
        } else {
            n = 0x1a;
            src = GB_GP(const char, 0x140c8d6ed);  // "\tvec4 baseColor = uColor;\n"
        }
        if (0x7ffffffffffffffeull - VS_LEN < n) LenErr();
        sub_140ad2390(VS_STR, src, n);
    }
    if (hasLight != 0) {
        if (VS_LEN + 0x8000000000000200ull <= 0x1fe) LenErr();
        sub_140ad2390(VS_STR, S(0x214), 0x1ff);
    } else {
        if (VS_LEN + 0x8000000000000017ull <= 0x15) LenErr();
        sub_140ad2390(VS_STR, S(0x414), 0x16);
    }
    if (hasClip != 0) sub_140ad0ee0(VS_STR, S(0x42c));
    if (VS_LEN + 0x8000000000000003ull <= 1) LenErr();
    sub_140ad2390(VS_STR, S(0x454), 2);
    const std::uint32_t vs = sub_1405d8e40(0x8b31, GB_G(const char*, 0x140df0c20));  // GL_VERTEX_SHADER

    // static std::string fs;
    if (GB_G(std::uint8_t, 0x140df0b70) == 0 && sub_140af2500(GB_GP(void, 0x140df0b70)) != 0) {
        GB_G(std::uint8_t, 0x140df0c10) = 0;
        GB_G(void*, 0x140df0c00) = GB_GP(void, 0x140df0c10);
        GB_G(std::uint64_t, 0x140df0c08) = 0;
        sub_140001460(sub_1405d9160);
        sub_140af2630(GB_GP(void, 0x140df0b70));
    }
    sub_140acf670(FS_STR, 0, FS_LEN, S(0), 0);
    if (FS_LEN + 0x8000000000000017ull <= 0x15) LenErr();
    sub_140ad2390(FS_STR, S(0x457), 0x16);
    if (hasTex != 0) sub_140ad0ee0(FS_STR, S(0x474));
    if (hasClip != 0) sub_140ad0ee0(FS_STR, S(0x4a0));
    if (FS_LEN + 0x800000000000000full <= 0xd) LenErr();
    sub_140ad2390(FS_STR, S(0x4bb), 0xe);
    if (hasClip != 0) sub_140ad0ee0(FS_STR, S(0x4cc));
    if (hasTex != 0) {
        if (FS_LEN + 0x8000000000000032ull <= 0x30) LenErr();
        sub_140ad2390(FS_STR, S(0x4f4), 0x31);
    } else {
        if (FS_LEN + 0x800000000000001aull <= 0x18) LenErr();
        sub_140ad2390(FS_STR, S(0x526), 0x19);
    }
    if (FS_LEN + 0x8000000000000003ull <= 1) LenErr();
    sub_140ad2390(FS_STR, S(0x454), 2);
    const std::uint32_t fs = sub_1405d8e40(0x8b30, GB_G(const char*, 0x140df0c00));  // GL_FRAGMENT_SHADER

    if (vs == 0 || fs == 0) return 0;

    const std::uint32_t prog = GB_G(PfnCreateProgram, 0x140df0bb8)();
    GB_G(PfnAttachShader, 0x140df0bb0)(prog, vs);
    GB_G(PfnAttachShader, 0x140df0bb0)(prog, fs);
    GB_G(PfnBindAttribLocation, 0x140df0ba8)(prog, 0, S(0x540));  // "a_pos"
    if (hasTex != 0) GB_G(PfnBindAttribLocation, 0x140df0ba8)(prog, 1, S(0x546));    // "a_uv"
    if (hasColor != 0) GB_G(PfnBindAttribLocation, 0x140df0ba8)(prog, 2, S(0x54b));  // "a_color"
    if (hasLight != 0) GB_G(PfnBindAttribLocation, 0x140df0ba8)(prog, 3, S(0x553));  // "a_normal"
    GB_G(PfnLinkProgram, 0x140df0ba0)(prog);
    GB_G(PfnDeleteShader, 0x140df0bc0)(vs);
    GB_G(PfnDeleteShader, 0x140df0bc0)(fs);
    std::int32_t linked = 0;
    GB_G(PfnGetProgramiv, 0x140df0b98)(prog, 0x8b82, &linked);  // GL_LINK_STATUS
    if (linked == 0) {
        char log[2120];
        GB_G(PfnGetProgramInfoLog, 0x140df0b90)(prog, 0x800, nullptr, log);
        sub_1405c0d60(S(0x55c), variant, log);  // "ShaderPipeline: program link failed (variant %d): %s"
        // r15d = eax after "mov r12d,eax; setz al; or al,dl": fs with low byte = 0
        // (both setz were 0 on this path). Returned as-is.
        return fs & 0xffffff00u;
    }
    std::uint8_t* const pipe = GB_G(std::uint8_t*, 0x140d04970);
    ShaderPipelineVariant* const v = reinterpret_cast<ShaderPipelineVariant*>(
        pipe + 0x10c8 + static_cast<std::uint64_t>(variant) * 0x28);
    v->program = prog;
    v->loc_uProj = GB_G(PfnGetUniformLocation, 0x140df0b88)(prog, S(0x591));
    v->loc_uMV = GB_G(PfnGetUniformLocation, 0x140df0b88)(prog, S(0x597));
    v->loc_uColor = GB_G(PfnGetUniformLocation, 0x140df0b88)(prog, S(0x59b));
    v->loc_uClipPlane = GB_G(PfnGetUniformLocation, 0x140df0b88)(prog, S(0x5a2));
    v->loc_uNormalMat = GB_G(PfnGetUniformLocation, 0x140df0b88)(prog, S(0x5ad));
    v->loc_uLightPosEye = GB_G(PfnGetUniformLocation, 0x140df0b88)(prog, S(0x5b8));
    v->loc_uLightAmbient = GB_G(PfnGetUniformLocation, 0x140df0b88)(prog, S(0x5c5));
    v->loc_uLightDiffuse = GB_G(PfnGetUniformLocation, 0x140df0b88)(prog, S(0x5d3));
    v->loc_uColorMaterial = GB_G(PfnGetUniformLocation, 0x140df0b88)(prog, S(0x5e1));
    if (hasTex != 0) {
        GB_G(PfnUseProgram, 0x140df0b80)(prog);
        const PfnUniform1i uniform1i = GB_G(PfnUniform1i, 0x140df0b78);  // loaded before the lookup
        const std::int32_t loc = GB_G(PfnGetUniformLocation, 0x140df0b88)(prog, S(0x5f0));  // "uTex"
        uniform1i(loc, 0);
        GB_G(PfnUseProgram, 0x140df0b80)(*reinterpret_cast<std::uint32_t*>(pipe + 0x1348));
    }
    return 1;
}

}  // namespace proton

GB_HOOK(0x1405d9e00, proton::ShaderPipeline_BuildVariant)
