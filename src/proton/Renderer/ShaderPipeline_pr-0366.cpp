// Batch pr-0366 (index 365), Proton SDK: shared/Renderer/ShaderPipeline.cpp
// (checked against rebuild-asm/text/chunks/1405d0ce0.asm).
//
//  * 0x1405d8e40  CompileShader (static). The sp* GL entry points are the
//                 function pointers stored at 0x140df0bc0..0x140df0be8.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

extern "C" {
void sub_1405c0d60(const char* fmt, ...);                // LogError
}

namespace proton {

namespace {
using CreateShaderFn = std::uint32_t (*)(std::uint32_t type);
using ShaderSourceFn = void (*)(std::uint32_t shader, int count, const char** src, const int* len);
using CompileShaderFn = void (*)(std::uint32_t shader);
using GetShaderivFn = void (*)(std::uint32_t shader, std::uint32_t pname, int* params);
using GetShaderInfoLogFn = void (*)(std::uint32_t shader, int bufSize, int* length, char* log);
using DeleteShaderFn = void (*)(std::uint32_t shader);
}  // namespace

std::uint32_t ShaderPipeline_CompileShader(std::uint32_t type, const char* pSource)
{
    std::uint32_t shader = GB_G(CreateShaderFn, 0x140df0be8)(type);
    GB_G(ShaderSourceFn, 0x140df0be0)(shader, 1, &pSource, nullptr);
    GB_G(CompileShaderFn, 0x140df0bd8)(shader);
    int status = 0;
    GB_G(GetShaderivFn, 0x140df0bd0)(shader, 0x8b81, &status);  // GL_COMPILE_STATUS
    if (status == 0) {
        char log[2048];
        GB_G(GetShaderInfoLogFn, 0x140df0bc8)(shader, 0x800, nullptr, log);
        // "ShaderPipeline: shader compile failed: %s\nSource:\n%s"
        sub_1405c0d60(GB_GP(const char, 0x140c8d6a0), log, pSource);
        GB_G(DeleteShaderFn, 0x140df0bc0)(shader);
        return 0;
    }
    return shader;
}
GB_HOOK(0x1405d8e40, proton::ShaderPipeline_CompileShader)

}  // namespace proton
