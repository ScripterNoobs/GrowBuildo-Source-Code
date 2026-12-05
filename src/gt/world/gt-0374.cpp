// Batch gt-0374 (index 373, 0x1405e0f60 .. 0x1405e17d1).
//
//   0x1405e0f60  ShaderPipeline initialisation (one-shot). State bytes at
//                0x140dec480 (+0 = "init attempted", +1 = "GL2 unavailable").
//                Resolves the GL2/FBO entry points with wglGetProcAddress in a
//                fixed order; on the first missing one logs
//                "ShaderPipeline: missing GL function %s", sets the unavailable
//                flag, logs the fixed-function fallback, clears the byte at
//                0x140b9b0a0 and returns 0. Otherwise enables 0x8642
//                (GL_VERTEX_PROGRAM_POINT_SIZE), clears glGetError, and once
//                (guard 0x140df0b60) connects two boost::signals2 slots on the
//                app singleton (sub_140008d50): +0x160 -> sub_1405da6f0 (teardown,
//                batch gt-0369) and +0x178 -> sub_1405e1d40. Finally logs
//                "ShaderPipeline: initialized (%s)" with GL_VERSION, returns 1.
//                Later calls return (unavailable ^ 1).
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_373_types.hpp"

extern "C" {
// imports (IAT of the original, OPENGL32.dll)
__declspec(dllimport) void* __stdcall wglGetProcAddress(const char* name);
__declspec(dllimport) void __stdcall glEnable(std::uint32_t cap);
__declspec(dllimport) std::uint32_t __stdcall glGetError();
__declspec(dllimport) const unsigned char* __stdcall glGetString(std::uint32_t name);

// original code
void sub_1405c0d60(const char* fmt, ...);                         // ShaderPipeline log (vsnprintf -> logger)
void sub_140305160(const char* fmt, ...);                         // formatted line to stderr
void* sub_140008d50();                                            // app singleton (allocated on first use)
void sub_1400ae0f0(b373::BoostFunction* src, b373::BoostFunction* dst);  // boost::function assign/copy
void sub_1404cd730(b373::Signals2Connection* result, void* signal, std::int32_t* group,
                   b373::Signals2Slot* slot);                     // signal<void()>::connect
void sub_140001ae0(void* counted);                                // sp_counted_base::weak_release
void sub_14000ecb0(b373::Signals2Slot* slot);                     // slot destructor
void sub_140078310(b373::Signals2Slot* slot);                     // tracked-object vector destructor
void sub_1405da6f0();                                             // ShaderPipeline teardown slot
void sub_1405e1d40();                                             // second slot
}

namespace gt::world {

namespace {

using b373::BoostFunction;
using b373::Signals2Connection;
using b373::Signals2Slot;

using ManageFn = void (*)(void* in, void* out, std::int32_t op);

// boost::function destructor (op 2 = destroy) for a non-trivial manager.
inline void BoostFunction_Destroy(BoostFunction* f) {
    const std::uintptr_t m = f->manager;
    if (m != 0 && (m & 1) == 0) {
        ManageFn fn = *reinterpret_cast<ManageFn*>(m & ~static_cast<std::uintptr_t>(1));
        if (fn != nullptr) fn(f->buffer, f->buffer, 2);
    }
}

// One entry point: name string VA and destination. indirect = the destination
// pointer is read from the .refptr slot at dst (as the original does),
// otherwise dst is the function-pointer variable itself.
struct GlEntry {
    std::uint64_t name_va;
    std::uint64_t dst;
    bool indirect;
};

constexpr GlEntry kEntries[] = {
    {0x140c8dfc0, 0x140df0be8, false},  // glCreateShader
    {0x140c8dff7, 0x140df0be0, false},  // glShaderSource
    {0x140c8e006, 0x140df0bd8, false},  // glCompileShader
    {0x140c8e016, 0x140df0bd0, false},  // glGetShaderiv
    {0x140c8e024, 0x140df0bc8, false},  // glGetShaderInfoLog
    {0x140c8e037, 0x140df0bb8, false},  // glCreateProgram
    {0x140c8e047, 0x140df0bb0, false},  // glAttachShader
    {0x140c8e056, 0x140df0ba8, false},  // glBindAttribLocation
    {0x140c8e06b, 0x140df0ba0, false},  // glLinkProgram
    {0x140c8e079, 0x140df0b98, false},  // glGetProgramiv
    {0x140c8e088, 0x140df0b90, false},  // glGetProgramInfoLog
    {0x140c8e09c, 0x140df0b80, false},  // glUseProgram
    {0x140c8e0a9, 0x140df0bc0, false},  // glDeleteShader
    {0x140c8e0b8, 0x140d04910, true},   // glDeleteProgram (-> 0x140dee248)
    {0x140c8e0c8, 0x140df0b88, false},  // glGetUniformLocation
    {0x140c8e0dd, 0x140df0b58, false},  // glUniformMatrix4fv
    {0x140c8e0f0, 0x140df0b50, false},  // glUniform4fv
    {0x140c8e0fd, 0x140df0b78, false},  // glUniform1i
    {0x140c8e109, 0x140df0b48, false},  // glUniform1f
    {0x140c8e115, 0x140df0b40, false},  // glEnableVertexAttribArray
    {0x140c8e12f, 0x140df0b38, false},  // glDisableVertexAttribArray
    {0x140c8e14a, 0x140df0b30, false},  // glVertexAttribPointer
    {0x140c8e160, 0x140df0b28, false},  // glVertexAttrib4f
    {0x140c8e171, 0x140d04930, true},   // glGenFramebuffers
    {0x140c8e183, 0x140d04940, true},   // glDeleteFramebuffers
    {0x140c8e198, 0x140d04920, true},   // glBindFramebuffer
    {0x140c8e1aa, 0x140d04950, true},   // glFramebufferTexture2D
    {0x140c8e1c1, 0x140d04960, true},   // glCheckFramebufferStatus
};

// Inlined body of both slot connections (the original repeats it twice).
// Landing pads: a throw while copying the function destroys the temporary
// function, the slot's function and the tracked vector; a throw later
// (destroying the temporary / connect) runs the full slot destructor.
void ConnectSlot(void* app, std::uint32_t signal_off, void (*target)()) {
    BoostFunction fn;
    fn.manager = reinterpret_cast<std::uintptr_t>(GB_GP(char, 0x140c8e6e0)) | 1;
    fn.buffer[0] = reinterpret_cast<void*>(target);
    Signals2Slot slot;
    slot.tracked_begin = nullptr;
    slot.tracked_end = nullptr;
    slot.tracked_cap = nullptr;
    slot.fn.manager = 0;
    try {
        sub_1400ae0f0(&fn, &slot.fn);
    } catch (...) {
        BoostFunction_Destroy(&fn);
        BoostFunction_Destroy(&slot.fn);
        sub_140078310(&slot);
        throw;
    }
    Signals2Connection conn;
    try {
        BoostFunction_Destroy(&fn);
        void* signal = GB_FIELD(void*, app, signal_off);
        std::int32_t group = 0;
        sub_1404cd730(&conn, signal, &group, &slot);
        if (conn.pn != nullptr) sub_140001ae0(conn.pn);
    } catch (...) {
        sub_14000ecb0(&slot);
        throw;
    }
    sub_14000ecb0(&slot);
}

}  // namespace

// 0x1405e0f60
std::uint32_t ShaderPipeline_Init() {
    std::uint8_t* state = GB_G(std::uint8_t*, 0x140d04970);  // -> 0x140dec480
    const std::uint32_t attempted = state[0];
    if (attempted != 0) return static_cast<std::uint32_t>(state[1]) ^ 1u;
    state[0] = 1;

    for (const GlEntry& e : kEntries) {
        const char* name = GB_GP(const char, e.name_va);
        void* proc = wglGetProcAddress(name);
        void** dst = e.indirect ? GB_G(void**, e.dst) : GB_GP(void*, e.dst);
        *dst = proc;
        if (proc == nullptr) {
            sub_1405c0d60(GB_GP(const char, 0x140c8dfd0), name);  // "ShaderPipeline: missing GL function %s"
            GB_G(std::uint8_t*, 0x140d04970)[1] = 1;
            sub_1405c0d60(GB_GP(const char, 0x140c8e1e0));        // "... staying on the fixed-function path"
            *GB_G(std::uint8_t*, 0x140d098c0) = 0;                // -> 0x140b9b0a0
            return attempted;
        }
    }

    glEnable(0x8642);
    glGetError();
    if (GB_G(std::uint8_t, 0x140df0b60) == 0) {
        GB_G(std::uint8_t, 0x140df0b60) = 1;
        ConnectSlot(sub_140008d50(), 0x160, &sub_1405da6f0);
        ConnectSlot(sub_140008d50(), 0x178, &sub_1405e1d40);
    }
    const unsigned char* ver = glGetString(0x1f02);
    sub_140305160(GB_GP(const char, 0x140c8e230), ver);          // "ShaderPipeline: initialized (%s)"
    return 1;
}

}  // namespace gt::world

GB_HOOK(0x1405e0f60, gt::world::ShaderPipeline_Init)
