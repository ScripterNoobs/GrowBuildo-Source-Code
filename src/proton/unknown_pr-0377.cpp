// Batch pr-0377 (work/batches.json index 376), gt-app GL shader glue that
// lives next to the Proton renderer (not part of upstream Proton cb6a6d9ea5).
// Checked against rebuild-asm/text/chunks/1405dc8e0.asm.
//   0x1405e1b50  RTShader_Link(RTShader*)  - compile both stages, bind a_pos/
//                a_uv/a_color, link, fetch uProj/uMV/uColor, set uTex = 0.
//   0x1405e1d40  RTShader_RelinkAll()      - after a GL context rebuild, relink
//                every registered RTShader and refresh its uniform locations.
//   0x1405e1e60  RTShader_ApplyState()     - "rtDrawArrays" pre-draw step of the
//                GLES emulation: select the active custom RTShader or the
//                fixed-function variant program (texture/color/clip/light
//                bits), upload matrices/uniforms and set the vertex attribs.
//                The normal matrix is the transposed inverse of the current
//                modelview, computed with the original 3x3 determinant helper
//                sub_14062df50 (returns double) exactly in the binary's
//                float/double order.
// Hex-Rays mis-rendered the GL pointer call arguments (glUniform1f takes the
// value in xmm1, glVertexAttrib4f(3, 0, 0, 1, 0)); translated from the asm.
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../include_pending/batch_376_types.hpp"

extern "C" {
std::uint32_t sub_1405e0f60();                                   // ShaderPipeline_Init
std::uint32_t sub_1405d9e00(std::uint32_t variant);              // ShaderPipeline_BuildVariant
std::uint32_t sub_1405d8e40(std::uint32_t type, const char* src); // compile shader
void sub_1400883a0(void* str, const char* s, std::uint64_t n);   // std::string construct (ptr,len)
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
int sub_140af2500(void* guard);                                  // __cxa_guard_acquire
void sub_140af2630(void* guard);                                 // __cxa_guard_release
int sub_140001460(void (*fn)());                                 // atexit
void sub_1405d9190();                                            // registry vector dtor
void sub_1405c0d60(const char* fmt, ...);                        // LogMsg
double sub_14062df50(float a1, float a2, float a3, float a4, float a5, float a6, float a7,
                     float a8, float a9);                        // 3x3 determinant
}

namespace proton {

using b376::RTShader;
using b376::RTShaderVec;
using b376::ShaderVariant;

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
using PfnUniformMatrix4fv = void (*)(std::int32_t, std::int32_t, std::uint8_t, const float*);
using PfnUniform4fv = void (*)(std::int32_t, std::int32_t, const float*);
using PfnUniform1f = void (*)(std::int32_t, float);
using PfnEnableVAA = void (*)(std::uint32_t);
using PfnDisableVAA = void (*)(std::uint32_t);
using PfnVertexAttribPointer = void (*)(std::uint32_t, std::int32_t, std::uint32_t, std::uint8_t,
                                        std::int32_t, const void*);
using PfnVertexAttrib4f = void (*)(std::uint32_t, float, float, float, float);

#define GLF(T, VA) GB_G(T, VA)
#define glCreateProgram_ GLF(PfnCreateProgram, 0x140df0bb8)
#define glAttachShader_ GLF(PfnAttachShader, 0x140df0bb0)
#define glBindAttribLocation_ GLF(PfnBindAttribLocation, 0x140df0ba8)
#define glLinkProgram_ GLF(PfnLinkProgram, 0x140df0ba0)
#define glDeleteShader_ GLF(PfnDeleteShader, 0x140df0bc0)
#define glGetProgramiv_ GLF(PfnGetProgramiv, 0x140df0b98)
#define glGetProgramInfoLog_ GLF(PfnGetProgramInfoLog, 0x140df0b90)
#define glGetUniformLocation_ GLF(PfnGetUniformLocation, 0x140df0b88)
#define glUseProgram_ GLF(PfnUseProgram, 0x140df0b80)
#define glUniform1i_ GLF(PfnUniform1i, 0x140df0b78)
#define glUniformMatrix4fv_ GLF(PfnUniformMatrix4fv, 0x140df0b58)
#define glUniform4fv_ GLF(PfnUniform4fv, 0x140df0b50)
#define glUniform1f_ GLF(PfnUniform1f, 0x140df0b48)
#define glEnableVertexAttribArray_ GLF(PfnEnableVAA, 0x140df0b40)
#define glDisableVertexAttribArray_ GLF(PfnDisableVAA, 0x140df0b38)
#define glVertexAttribPointer_ GLF(PfnVertexAttribPointer, 0x140df0b30)
#define glVertexAttrib4f_ GLF(PfnVertexAttrib4f, 0x140df0b28)

// cached GL state block behind refptr 0x140d04970 (-> 0x140dec480)
inline std::uint8_t* GlState() { return GB_G(std::uint8_t*, 0x140d04970); }

template <typename T>
inline T& At(std::uint8_t* base, std::size_t off) {
    return *reinterpret_cast<T*>(base + off);
}

// Local std::string (SSO) used for the fragment source copy.
struct LocalString {
    char* p;
    std::uint64_t len;
    union {
        char buf[16];
        std::uint64_t cap;
    };
    LocalString() : p(buf) {}
    ~LocalString() {
        if (p != buf) sub_140af1ff0(p, cap + 1);
    }
    LocalString(const LocalString&) = delete;
    LocalString& operator=(const LocalString&) = delete;
};

}  // namespace

// 0x1405e1b50
std::uint32_t RTShader_Link(RTShader* self) {
    std::uint32_t ok = sub_1405e0f60();
    if (static_cast<std::uint8_t>(ok) == 0) return ok;

    LocalString fs;
    sub_1400883a0(&fs, self->fragmentSrc, self->fragmentSrcLen);
    const std::uint32_t vsh = sub_1405d8e40(0x8b31, self->vertexSrc);  // GL_VERTEX_SHADER
    const std::uint32_t fsh = sub_1405d8e40(0x8b30, fs.p);             // GL_FRAGMENT_SHADER
    if (vsh == 0 || fsh == 0) return 0;

    const std::uint32_t prog = glCreateProgram_();
    glAttachShader_(prog, vsh);
    glAttachShader_(prog, fsh);
    glBindAttribLocation_(prog, 0, GB_GP(const char, 0x140c8dc64));  // "a_pos"
    glBindAttribLocation_(prog, 1, GB_GP(const char, 0x140c8dc6a));  // "a_uv"
    glBindAttribLocation_(prog, 2, GB_GP(const char, 0x140c8dc6f));  // "a_color"
    glLinkProgram_(prog);
    glDeleteShader_(vsh);
    glDeleteShader_(fsh);
    std::int32_t linked = 0;
    glGetProgramiv_(prog, 0x8b82, &linked);  // GL_LINK_STATUS
    if (linked == 0) {
        char log[2104];
        glGetProgramInfoLog_(prog, 0x800, nullptr, log);
        sub_1405c0d60(GB_GP(const char, 0x140c8e251), log);  // "RTShader: link failed: %s"
        return 0;
    }
    self->program = prog;
    self->loc_uProj = glGetUniformLocation_(prog, GB_GP(const char, 0x140c8dcb5));   // "uProj"
    self->loc_uMV = glGetUniformLocation_(prog, GB_GP(const char, 0x140c8dcbb));     // "uMV"
    self->loc_uColor = glGetUniformLocation_(prog, GB_GP(const char, 0x140c8dcbf));  // "uColor"
    const std::int32_t tex = glGetUniformLocation_(prog, GB_GP(const char, 0x140c8dd14));  // "uTex"
    if (tex >= 0) {
        glUseProgram_(prog);
        glUniform1i_(tex, 0);
        glUseProgram_(At<std::uint32_t>(GlState(), 0x1348));
    }
    return ok;
}

// 0x1405e1d40
void RTShader_RelinkAll() {
    std::uint8_t* guard = GB_G(std::uint8_t*, 0x140d04860);   // -> 0x140dedd98
    if (*guard == 0) {
        if (sub_140af2500(guard) != 0) {
            RTShaderVec* v = GB_G(RTShaderVec*, 0x140d093b0);  // -> 0x140dedd80
            v->cap = nullptr;
            v->begin = nullptr;
            v->end = nullptr;
            sub_140001460(&sub_1405d9190);
            sub_140af2630(guard);
        }
    }
    RTShaderVec* vec = GB_G(RTShaderVec*, 0x140d093b0);
    if (vec->begin == vec->end) return;
    std::uint64_t i = 0;
    do {
        RTShader* sh = vec->begin[i];
        if (sh->program == 0 && sh->vertexSrcLen != 0) {
            if (static_cast<std::uint8_t>(RTShader_Link(sh)) != 0) {
                if (sh->uniformCount > 0) {
                    std::int32_t k = 0;
                    do {
                        b376::RTShaderUniform& u = sh->uniforms[k];
                        ++k;
                        u.location = glGetUniformLocation_(sh->program, u.name);
                    } while (k < sh->uniformCount);
                }
            } else {
                // "RTShader: relink after the GL context rebuild failed, the shader stays unloaded"
                sub_1405c0d60(GB_GP(const char, 0x140c8e270));
            }
        }
        ++i;
    } while (i < static_cast<std::uint64_t>(vec->end - vec->begin));
}

// 0x1405e1e60
std::uint32_t RTShader_ApplyState() {
    std::uint8_t* st = GlState();

    std::uint32_t bits = 0;
    if (st[0x1080] != 0) bits = st[0x1038];
    bits = (static_cast<std::uint32_t>(st[0x1081]) << 2) | (static_cast<std::uint32_t>(st[0x1050]) * 2u) | bits;
    if (st[0x1094] != 0) bits |= static_cast<std::uint32_t>(st[0x1095]) << 3;

    std::uint32_t lighting;
    const ShaderVariant* var;
    std::uint8_t* sh = At<std::uint8_t*>(st, 0x1368);
    if (sh != nullptr) {
        const std::uint32_t prog = At<std::uint32_t>(sh, 0);
        bits &= 0xfffffff3u;
        if (prog != At<std::uint32_t>(st, 0x1348)) {
            glUseProgram_(prog);
            At<std::uint32_t>(st, 0x1348) = prog;
            sh = At<std::uint8_t*>(st, 0x1368);
        }
        std::int32_t loc = At<std::int32_t>(sh, 4);
        if (loc >= 0) {
            glUniformMatrix4fv_(loc, 1, 0,
                                reinterpret_cast<const float*>(
                                    st + static_cast<std::int64_t>(At<std::int32_t>(st, 0x1008)) * 64 + 0x808));
            sh = At<std::uint8_t*>(st, 0x1368);
        }
        loc = At<std::int32_t>(sh, 8);
        if (loc >= 0) {
            glUniformMatrix4fv_(loc, 1, 0,
                                reinterpret_cast<const float*>(
                                    st + static_cast<std::int64_t>(At<std::int32_t>(st, 0x804)) * 64 + 4));
            sh = At<std::uint8_t*>(st, 0x1368);
        }
        loc = At<std::int32_t>(sh, 0xc);
        if (loc >= 0) {
            glUniform4fv_(loc, 1, reinterpret_cast<const float*>(st + 0x1010));
            sh = At<std::uint8_t*>(st, 0x1368);
        }
        RTShader* rs = reinterpret_cast<RTShader*>(sh);
        if (rs->uniformCount > 0) {
            b376::RTShaderUniform* u = rs->uniforms;
            std::int32_t i = 0;
            for (;;) {
                const std::int32_t l = u->location;
                if (u->type == 1) {
                    ++i;
                    glUniform1f_(l, u->value[0]);
                    if (!(rs->uniformCount > i)) break;
                } else {
                    ++i;
                    glUniform4fv_(l, 1, u->value);
                    if (i >= rs->uniformCount) break;
                }
                ++u;
            }
        }
        lighting = 0;
        var = nullptr;
    } else {
        std::uint8_t* row = st + static_cast<std::uint64_t>(bits) * 40;
        std::uint32_t prog = At<std::uint32_t>(row, 0x10c8);
        if (prog == 0) {
            const std::uint32_t r = sub_1405d9e00(bits);
            if (static_cast<std::uint8_t>(r) == 0) {
                st[1] = 1;
                return r;
            }
            prog = At<std::uint32_t>(row, 0x10c8);
        }
        if (At<std::uint32_t>(st, 0x1348) != prog) {
            glUseProgram_(prog);
            At<std::uint32_t>(st, 0x1348) = At<std::uint32_t>(st, static_cast<std::uint64_t>(bits) * 40 + 0x10c8);
        }
        var = reinterpret_cast<const ShaderVariant*>(row + 0x10c8);
        lighting = bits & 8;
        glUniformMatrix4fv_(var->loc_uProj, 1, 0,
                            reinterpret_cast<const float*>(
                                st + static_cast<std::int64_t>(At<std::int32_t>(st, 0x1008)) * 64 + 0x808));
        glUniformMatrix4fv_(var->loc_uMV, 1, 0,
                            reinterpret_cast<const float*>(
                                st + static_cast<std::int64_t>(At<std::int32_t>(st, 0x804)) * 64 + 4));
        glUniform4fv_(var->loc_uColor, 1, reinterpret_cast<const float*>(st + 0x1010));
        if ((bits & 4) != 0)
            glUniform4fv_(var->loc_uClipPlane, 1, reinterpret_cast<const float*>(st + 0x1084));
    }

    // a_pos
    glEnableVertexAttribArray_(0);
    glVertexAttribPointer_(0, At<std::int32_t>(st, 0x1024), At<std::uint32_t>(st, 0x1028), 0,
                           At<std::int32_t>(st, 0x102c), At<const void*>(st, 0x1030));
    // a_uv
    if ((bits & 1) != 0) {
        glEnableVertexAttribArray_(1);
        glVertexAttribPointer_(1, At<std::int32_t>(st, 0x103c), At<std::uint32_t>(st, 0x1040), 0,
                               At<std::int32_t>(st, 0x1044), At<const void*>(st, 0x1048));
    } else {
        glDisableVertexAttribArray_(1);
    }
    // a_color
    if ((bits & 2) != 0) {
        const std::uint32_t ctype = At<std::uint32_t>(st, 0x1058);
        glEnableVertexAttribArray_(2);
        glVertexAttribPointer_(2, At<std::int32_t>(st, 0x1054), At<std::uint32_t>(st, 0x1058),
                               static_cast<std::uint8_t>(ctype != 0x1406),  // normalized unless GL_FLOAT
                               At<std::int32_t>(st, 0x105c), At<const void*>(st, 0x1060));
    } else {
        glDisableVertexAttribArray_(2);
    }
    if (lighting == 0) {
        glDisableVertexAttribArray_(3);
        return 1;
    }

    // Normal matrix = transpose(inverse(modelview)).
    float m[16];
    std::memcpy(m, st + static_cast<std::int64_t>(At<std::int32_t>(st, 0x804)) * 64 + 4, sizeof m);
    const float m0 = m[0], m1 = m[1], m2 = m[2], m3 = m[3];
    const float m4 = m[4], m5 = m[5], m6 = m[6], m7 = m[7];
    const float m8 = m[8], m9 = m[9], m10 = m[10], m11 = m[11];
    const float m12 = m[12], m13 = m[13], m14 = m[14], m15 = m[15];

    const float c0 = static_cast<float>(sub_14062df50(m5, m9, m13, m6, m10, m14, m7, m11, m15));
    const float c1 = static_cast<float>(sub_14062df50(m4, m8, m12, m6, m10, m14, m7, m11, m15));
    const float c2 = static_cast<float>(sub_14062df50(m4, m8, m12, m5, m9, m13, m7, m11, m15));
    const float c3 = static_cast<float>(sub_14062df50(m4, m8, m12, m5, m9, m13, m6, m10, m14));
    const float det4 = ((c0 * m0 - c1 * m1) + c2 * m2) - c3 * m3;
    const double det = static_cast<double>(det4);

    float r[16];
    if (1.0e-15 > std::fabs(det)) {
        for (float& x : r) x = 0.0f;
    } else {
        float t[16];
        t[0] = static_cast<float>(sub_14062df50(m5, m9, m13, m6, m10, m14, m7, m11, m15));
        t[4] = -static_cast<float>(sub_14062df50(m4, m8, m12, m6, m10, m14, m7, m11, m15));
        t[8] = static_cast<float>(sub_14062df50(m4, m8, m12, m5, m9, m13, m7, m11, m15));
        t[12] = -static_cast<float>(sub_14062df50(m4, m8, m12, m5, m9, m13, m6, m10, m14));
        t[1] = -static_cast<float>(sub_14062df50(m1, m9, m13, m2, m10, m14, m3, m11, m15));
        t[5] = static_cast<float>(sub_14062df50(m0, m8, m12, m2, m10, m14, m3, m11, m15));
        t[9] = -static_cast<float>(sub_14062df50(m0, m8, m12, m1, m9, m13, m3, m11, m15));
        t[13] = static_cast<float>(sub_14062df50(m0, m8, m12, m1, m9, m13, m2, m10, m14));
        t[2] = static_cast<float>(sub_14062df50(m1, m5, m13, m2, m6, m14, m3, m7, m15));
        t[6] = -static_cast<float>(sub_14062df50(m0, m4, m12, m2, m6, m14, m3, m7, m15));
        const double d10 = sub_14062df50(m0, m4, m12, m1, m5, m13, m3, m7, m15);

        // remaining cofactors, inlined by the compiler (float products,
        // double sums, exactly as in the binary)
        const float A = (m14 * m5 - m6 * m13) * m0;
        const float B = (m14 * m1 - m13 * m2) * m4;
        const double AB = static_cast<double>(A) - static_cast<double>(B);
        const float P = m1 * m6 - m2 * m5;
        const float Q = m11 * m6 - m7 * m10;
        const float R = m2 * m11 - m10 * m3;
        const float S = m2 * m7 - m6 * m3;
        t[3] = -static_cast<float>((static_cast<double>(m1 * Q) - static_cast<double>(m5 * R)) +
                                   static_cast<double>(m9 * S));
        t[7] = static_cast<float>((static_cast<double>(Q * m0) - static_cast<double>(R * m4)) +
                                  static_cast<double>(S * m8));
        const float U = m11 * m5 - m7 * m9;
        const float V = m11 * m1 - m9 * m3;
        const float W = m5 * m10 - m6 * m9;
        const float X = m10 * m1 - m9 * m2;
        const float Y = m7 * m1 - m3 * m5;
        t[10] = static_cast<float>(d10);
        t[11] = -static_cast<float>((static_cast<double>(U * m0) - static_cast<double>(V * m4)) +
                                    static_cast<double>(Y * m8));
        t[14] = -static_cast<float>(AB + static_cast<double>(m12 * P));
        t[15] = static_cast<float>((static_cast<double>(W * m0) - static_cast<double>(X * m4)) +
                                   static_cast<double>(P * m8));

        const double inv = 1.0 / det;
        for (int k = 0; k < 16; ++k) r[k] = static_cast<float>(static_cast<double>(t[k]) * inv);
    }
    float out[16];
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j) out[i * 4 + j] = r[j * 4 + i];

    glUniformMatrix4fv_(var->loc_uNormalMat, 1, 0, out);
    glUniform4fv_(var->loc_uLightPosEye, 1, reinterpret_cast<const float*>(st + 0x1098));
    glUniform4fv_(var->loc_uLightAmbient, 1, reinterpret_cast<const float*>(st + 0x10a8));
    glUniform4fv_(var->loc_uLightDiffuse, 1, reinterpret_cast<const float*>(st + 0x10b8));
    glUniform1f_(var->loc_uColorMaterial, st[0x1096] != 0 ? 1.0f : 0.0f);
    // a_normal
    if (st[0x1068] != 0) {
        glEnableVertexAttribArray_(3);
        glVertexAttribPointer_(3, 3, At<std::uint32_t>(st, 0x1070), 0, At<std::int32_t>(st, 0x1074),
                               At<const void*>(st, 0x1078));
    } else {
        glDisableVertexAttribArray_(3);
        glVertexAttrib4f_(3, 0.0f, 0.0f, 1.0f, 0.0f);
    }
    return 1;
}

}  // namespace proton

GB_HOOK(0x1405e1b50, proton::RTShader_Link)
GB_HOOK(0x1405e1d40, proton::RTShader_RelinkAll)
GB_HOOK(0x1405e1e60, proton::RTShader_ApplyState)
