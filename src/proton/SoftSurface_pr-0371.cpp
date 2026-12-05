// Batch pr-0371 (index 370), Proton SDK: shared/Renderer/SoftSurface.cpp part.
//
//   0x1405dc8e0  SoftSurface::Blit, LTO clone with dstX = 0, srcX = srcY = 0,
//                srcWidth = srcHeight = 0 (args: this, dstY, pSrc); the private
//                Blit* helpers are inlined (GetPointerToPixel is called).
//   0x1405dd160  SoftSurface::FlipY (clone without the SURFACE_NONE early-out)
//   0x1405dd240  SoftSurface::LoadFileFromMemory, clone with colorKey =
//                COLOR_KEY_NONE, bApplyCheckerboardFix = false (args: this, pMem);
//                Kill, LoadBMPTexture, RLE8BitDecompress, LoadRTTexture and Init
//                are inlined.  No RT_JPG_SUPPORT / RT_PNG_SUPPORT in this build.
//
// Layout: include_pending/batch_370_types.hpp.
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../include_pending/batch_370_types.hpp"

extern "C" {
void* memcpy(void* dst, const void* src, std::size_t n);
int strncmp(const char* a, const char* b, std::size_t n);

std::uint8_t* sub_140008d50();                                   // GetBaseApp()
void* sub_140af2000(std::uint64_t size);                         // operator new[]
void sub_140af1fd0(void* p);                                     // operator delete[]
void sub_1405c0d60(const char* fmt, ...);                        // LogError
void sub_140305160(const char* fmt, ...);                        // LogMsg
std::uint8_t* sub_1405d8700(void* self, int x, int y);           // SoftSurface::GetPointerToPixel
void sub_1405dc860(void* self);                                  // SoftSurface::Kill
void sub_1405d8750(void* self);                                  // SoftSurface::PreMultiplyAlpha
void sub_1405d8810(void* self, std::uint8_t* pPaletteData, int colors);  // LoadPaletteDataFromBMPMemory
void sub_1405dd160(void* self);                                  // SoftSurface::FlipY
bool sub_1405dd240(void* self, std::uint8_t* pMem);              // LoadFileFromMemory (clone)
}

namespace proton {

using b370::BMPImageHeader;
using b370::ColorBytes;
using b370::SoftSurface;

namespace {

enum : std::int32_t {
    SURFACE_NONE = 0,
    SURFACE_PALETTE_8BIT = 1,
    SURFACE_RGBA = 2,
    SURFACE_RGB = 3,
};
enum : std::int32_t {
    COLOR_KEY_NONE = 0,
    COLOR_KEY_BLACK = 1,
    COLOR_KEY_WHITE = 2,
    COLOR_KEY_MAGENTA = 3,
    COLOR_KEY_CUSTOM = 4,
};

constexpr int RT_FORMAT_EMBEDDED_FILE = 20000000;
constexpr int GL_COMPRESSED_RGB_PVRTC_4BPPV1_IMG = 0x8C00;
constexpr int GL_COMPRESSED_RGBA_PVRTC_2BPPV1_IMG = 0x8C03;
constexpr int GL_RGBA = 0x1908;
constexpr int GL_RGB = 0x1907;

inline std::uint32_t U32(const ColorBytes& c) {
    std::uint32_t v;
    memcpy(&v, &c, 4);
    return v;
}
inline ColorBytes MakeColor(std::uint8_t r, std::uint8_t g, std::uint8_t b, std::uint8_t a) {
    ColorBytes c;
    c.r = r;
    c.g = g;
    c.b = b;
    c.a = a;
    return c;
}
// glColorBytes::Compare: 32-bit compare
inline bool Compare(const ColorBytes& a, const ColorBytes& b) { return U32(a) == U32(b); }

inline int GetPitch(const SoftSurface* s) { return s->usedPitch + s->pitchOffset; }

// IsBaseAppInitted(): byte behind refptr 0x140d09940
inline bool BaseAppInitted() { return *GB_G(std::uint8_t*, 0x140d09940) != 0; }

inline std::int32_t& BaseAppMemUsed() {
    return GB_FIELD(std::int32_t, sub_140008d50(), b370::kBaseAppMemUsed);
}

// SoftSurface::GetColorKeyColor
inline ColorBytes GetColorKeyColor(const SoftSurface* s) {
    switch (s->colorKeyType) {
    case COLOR_KEY_WHITE:
        return MakeColor(255, 255, 255, 255);
    case COLOR_KEY_BLACK:
        return MakeColor(0, 0, 0, 255);
    case COLOR_KEY_MAGENTA:
        return MakeColor(255, 0, 255, 0);
    case COLOR_KEY_CUSTOM:
        return s->customColorKey;
    default:;
    }
    return MakeColor(0, 0, 0, 255);
}

// SoftSurface::GetFinalRGBAColorWithColorKey
inline ColorBytes GetFinalRGBAColorWithColorKey(const SoftSurface* s, ColorBytes color) {
    if (s->colorKeyType == COLOR_KEY_NONE) return color;
    if (Compare(color, GetColorKeyColor(s))) return MakeColor(0, 0, 0, 0);
    return color;
}

// SoftSurface::GetPointerToPixel (inlined form)
inline std::uint8_t* GetPointerToPixelInl(SoftSurface* s, int x, int y) {
    switch (s->surfaceType) {
    case SURFACE_PALETTE_8BIT:
        return s->pixels + (((s->height - 1) - y) * (s->usedPitch + s->pitchOffset) + x);
    case SURFACE_RGBA:
    case SURFACE_RGB:
        return s->pixels + s->usedPitch * y + (x * s->bytesPerPixel);
    default:;
    }
    return nullptr;
}

// SoftSurface::SetPixel(int, int, glColorBytes)
inline void SetPixelRGBA(SoftSurface* s, int x, int y, ColorBytes color) {
    if (s->surfaceType == SURFACE_RGBA) {
        memcpy(s->pixels + (y * s->usedPitch + x * 4), &color.r, 4);
    }
}
// SoftSurface::SetPixel(int, int, uint8)
inline void SetPixel8(SoftSurface* s, int x, int y, std::uint8_t color) {
    s->pixels[(y) * (s->usedPitch + s->pitchOffset) + x] = color;
}

// SoftSurface::GetPixel
inline ColorBytes GetPixel(SoftSurface* s, int x, int y) {
    switch (s->surfaceType) {
    case SURFACE_PALETTE_8BIT:
        return s->palette[s->pixels[(((s->height - 1) - y) * (s->usedPitch + s->pitchOffset) + x)]];
    case SURFACE_RGBA: {
        ColorBytes c;
        memcpy(&c, s->pixels + (y * s->usedPitch + x * 4), 4);
        return c;
    }
    case SURFACE_RGB: {
        ColorBytes temp;
        memcpy(&temp, s->pixels + (y * s->usedPitch + x * 3), 3);
        temp.a = 255;
        return temp;
    }
    default:;
    }
    return MakeColor(0, 0, 0, 255);
}

// ---------------------------------------------------------------- Blit helpers

void BlitRGBAFrom8Bit(SoftSurface* self, int dstX, int dstY, SoftSurface* pSrc, int srcX, int srcY,
                      int srcWidth, int srcHeight) {
    std::uint8_t* pDestImage = sub_1405d8700(self, dstX, dstY);
    std::uint8_t* pSrcImage = sub_1405d8700(pSrc, srcX, srcY);

    int colorKey = pSrc->colorKeyPaletteIndex;

    if (pSrc->autoPremultiplyAlpha || pSrc->hasPremultipliedAlpha) {
        self->hasPremultipliedAlpha = 1;
    }

    for (int y = 0; y < srcHeight; y++) {
        for (int x = 0; x < srcWidth; x++) {
            if (colorKey != pSrcImage[x]) {
                memcpy(pDestImage + x * self->bytesPerPixel, &pSrc->palette[pSrcImage[x]], 4);
            }
        }
        pDestImage += GetPitch(self);
        pSrcImage -= GetPitch(pSrc);
    }
}

void BlitRGBAFromRGBA(SoftSurface* self, int dstX, int dstY, SoftSurface* pSrc, int srcX, int srcY,
                      int srcWidth, int srcHeight) {
    std::uint8_t* pDestImage = sub_1405d8700(self, dstX, dstY);
    std::uint8_t* pSrcImage = sub_1405d8700(pSrc, srcX, srcY);

    if (pSrc->autoPremultiplyAlpha || pSrc->hasPremultipliedAlpha) {
        self->hasPremultipliedAlpha = 1;
    }

    if (!pSrc->usesAlpha) {
        for (int y = 0; y < srcHeight; y++) {
            memcpy(pDestImage, pSrcImage, srcWidth * self->bytesPerPixel);
            pDestImage += GetPitch(self);
            pSrcImage += GetPitch(pSrc);
        }
    } else {
        // slower way that supports transparency
        for (int y = 0; y < srcHeight; y++) {
            for (int x = 0; x < srcWidth; x++) {
                if (pSrcImage[3] == 0) {
                    // blank!
                } else {
                    if (pSrcImage[3] == 255) {
                        // simple overwrite
                        memcpy(pDestImage, pSrcImage, self->bytesPerPixel);
                    } else {
                        // complex mix.  Of the function statics only `c` survives in
                        // the binary (0x140df0c40); its last value is stored.
                        float srcAlpha = (float)pSrcImage[3] / 255.0f;
                        float destAlpha = (float)pDestImage[3] / 255.0f;
                        float c = 0.0f;
                        destAlpha -= srcAlpha;
                        for (int i = 0; i < 4; i++) {
                            c = ((float)pDestImage[i] / 255.0f) * destAlpha +
                                ((float)pSrcImage[i] / 255.0f) * srcAlpha;
                            if (c > 1.0f) c = 1.0f;
                            pDestImage[i] = (std::uint8_t)(int)(c * 255.0f);  // cvttss2si r32
                        }
                        GB_G(float, 0x140df0c40) = c;
                    }
                }
                pDestImage += self->bytesPerPixel;
                pSrcImage += self->bytesPerPixel;
            }
            pDestImage += GetPitch(self) - (srcWidth * self->bytesPerPixel);
            pSrcImage += GetPitch(pSrc) - (srcWidth * self->bytesPerPixel);
        }
    }
}

void BlitRGBFromRGBA(SoftSurface* self, int dstX, int dstY, SoftSurface* pSrc, int srcX, int srcY,
                     int srcWidth, int srcHeight) {
    std::uint8_t* pDestImage = sub_1405d8700(self, dstX, dstY);
    std::uint8_t* pSrcImage = sub_1405d8700(pSrc, srcX, srcY);

    int bytesPerPixelSource = pSrc->bytesPerPixel;

    for (int y = 0; y < srcHeight; y++) {
        for (int x = 0; x < srcWidth; x++) {
            memcpy(pDestImage, pSrcImage, self->bytesPerPixel);
            pDestImage += self->bytesPerPixel;
            pSrcImage += bytesPerPixelSource;
        }
        pDestImage += GetPitch(self) - (srcWidth * self->bytesPerPixel);
        pSrcImage += GetPitch(pSrc) - (srcWidth * bytesPerPixelSource);
    }
}

void BlitRGBAFromRGB(SoftSurface* self, int /*dstX*/, int /*dstY*/, SoftSurface* pSrc, int /*srcX*/,
                     int /*srcY*/, int srcWidth, int srcHeight) {
    for (int y = 0; y < srcHeight; y++) {
        for (int x = 0; x < srcWidth; x++) {
            SetPixelRGBA(self, x, y, GetPixel(pSrc, x, y));
        }
    }
}

void BlitRGBFromRGB(SoftSurface* self, int dstX, int dstY, SoftSurface* pSrc, int srcX, int srcY,
                    int srcWidth, int srcHeight) {
    std::uint8_t* pDestImage = sub_1405d8700(self, dstX, dstY);
    std::uint8_t* pSrcImage = sub_1405d8700(pSrc, srcX, srcY);

    for (int y = 0; y < srcHeight; y++) {
        memcpy(pDestImage, pSrcImage, srcWidth * self->bytesPerPixel);
        pDestImage += GetPitch(self);
        pSrcImage += GetPitch(pSrc);
    }
}

// SoftSurface::RGBAToPalette
inline int RGBAToPalette(const SoftSurface* self, const ColorBytes& color) {
    for (int i = 0; i < self->paletteColors; i++) {
        if (Compare(self->palette[i], color)) {
            return i;
        }
    }
    return 0;
}

void Blit8BitFromRGBA(SoftSurface* self, int dstX, int dstY, SoftSurface* pSrc, int srcX, int srcY,
                      int srcWidth, int srcHeight) {
    std::uint8_t* pDestImage = sub_1405d8700(self, dstX, dstY);
    ColorBytes* pSrcImage = reinterpret_cast<ColorBytes*>(sub_1405d8700(pSrc, srcX, srcY));

    for (int y = 0; y < srcHeight; y++) {
        for (int x = 0; x < srcWidth; x++) {
            pDestImage[x] = (std::uint8_t)RGBAToPalette(self, pSrcImage[x]);
        }
        pDestImage -= GetPitch(self);
        pSrcImage += srcWidth;
    }
}

void Blit8BitFrom8Bit(SoftSurface* self, int dstX, int dstY, SoftSurface* pSrc, int srcX, int srcY,
                      int srcWidth, int srcHeight) {
    std::uint8_t* pDestImage = sub_1405d8700(self, dstX, dstY);
    std::uint8_t* pSrcImage = sub_1405d8700(pSrc, srcX, srcY);

    if (pSrc->autoPremultiplyAlpha) {
        self->autoPremultiplyAlpha = 1;
    }

    if (pSrc->usesAlpha) {
        int colorKeyPaletteIndex = pSrc->colorKeyPaletteIndex;
        for (int y = 0; y < srcHeight; y++) {
            for (int x = 0; x < srcWidth; x++) {
                if (pSrcImage[x] != colorKeyPaletteIndex) {
                    pDestImage[x] = pSrcImage[x];
                }
            }
            pDestImage -= GetPitch(self);
            pSrcImage -= GetPitch(pSrc);
        }
    } else {
        for (int y = 0; y < srcHeight; y++) {
            memcpy(pDestImage, pSrcImage, srcWidth);
            pDestImage -= GetPitch(self);
            pSrcImage -= GetPitch(pSrc);
        }
    }
}

// --------------------------------------------------------------- inlined Kill/Init

inline void IncreaseMemCounter(SoftSurface* s, int mem) {
    s->memUsed = mem;
    BaseAppMemUsed() += s->memUsed;  // GetBaseApp()->ModMemUsed(m_memUsed)
}

inline void KillInl(SoftSurface* s) {
    if (s->pixels && BaseAppInitted()) {
        BaseAppMemUsed() -= s->memUsed;
        s->memUsed = 0;
    }
    if (s->pixels) {  // SAFE_DELETE_ARRAY
        sub_140af1fd0(s->pixels);
        s->pixels = nullptr;
    }
    s->surfaceType = SURFACE_NONE;
    s->usesAlpha = 0;
    s->colorKeyType = COLOR_KEY_NONE;
    s->modified = 1;
}

// SoftSurface::Init(sizex, sizey, type, bRememberOriginalData = true)
inline void InitRemember(SoftSurface* s, int sizex, int sizey, std::int32_t type) {
    sub_1405dc860(s);  // Kill()

    s->width = sizex;
    s->height = sizey;
    s->surfaceType = type;

    if (s->originalWidth == 0) s->originalWidth = s->width;
    if (s->originalHeight == 0) s->originalHeight = s->height;

    switch (type) {
    case SURFACE_PALETTE_8BIT:
        s->bytesPerPixel = 1;
        break;
    case SURFACE_RGBA:
        s->bytesPerPixel = 4;
        s->usesAlpha = 1;
        break;
    case SURFACE_RGB:
        s->bytesPerPixel = 3;
        break;
    default:;
    }

    int dataSize = sizex * sizey * s->bytesPerPixel;
    s->pixels = static_cast<std::uint8_t*>(sub_140af2000((std::uint64_t)(std::int64_t)dataSize));
    s->usedPitch = sizex * s->bytesPerPixel;
    s->pitchOffset = 0;
    IncreaseMemCounter(s, dataSize);
}

// ------------------------------------------------------------- RLE8BitDecompress

bool RLE8BitDecompress(SoftSurface* s, std::uint8_t* pSrc) {
    unsigned char bOpCode, bVal;
    int iCount, iPos;

    iPos = 0;

    int x = 0;
    int y = 0;

    while (1) {
        // Stay on even bytes
        while (iPos % 2) {
            iPos++;
        }

        bOpCode = pSrc[iPos];
        bVal = pSrc[iPos + 1];
        iPos += 2;

        if (bOpCode > 0) {
            // Run mode, Repeat 'bVal' 'OpCode' times
            for (iCount = 0; iCount != bOpCode; iCount++) {
                if (x >= s->width) {
                    x = 0;
                }

                if (s->surfaceType == SURFACE_RGBA) {
                    if (bVal == s->colorKeyPaletteIndex) {
                        SetPixelRGBA(s, x, y, MakeColor(0, 0, 0, 0));
                    } else {
                        SetPixelRGBA(s, x, y, s->palette[bVal]);
                    }
                } else {
                    SetPixel8(s, x, y, bVal);
                }
                x++;
            }
        } else {
            // Absolute Mode (Opcode=0), various options
            switch (bVal) {
            case 0:  // EOL
                x = 0;
                y++;
                break;

            case 1:  // EOF
                if (s->surfaceType == SURFACE_RGBA) {
                    sub_1405dd160(s);  // FlipY()
                }
                return true;

            case 2:  // Reposition
                x += pSrc[iPos++];
                y += pSrc[iPos++];
                break;

            default:  // Copy the next 'bVal' bytes directly to the image
                for (iCount = bVal; iCount != 0; iCount--) {
                    if (s->surfaceType == SURFACE_RGBA) {
                        if (iPos == s->colorKeyPaletteIndex) {
                            SetPixelRGBA(s, x, y, MakeColor(0, 0, 0, 0));
                        } else {
                            SetPixelRGBA(s, x, y, s->palette[pSrc[iPos]]);
                        }
                    } else {
                        SetPixel8(s, x, y, pSrc[iPos]);
                    }
                    ++iPos;
                    x++;
                }
                break;
            }
        }
    }
}

// ----------------------------------------------------------------- LoadBMPTexture

inline void PreMultiplyIfNeeded(SoftSurface* s) {
    if (s->autoPremultiplyAlpha && !s->hasPremultipliedAlpha) {
        sub_1405d8750(s);  // PreMultiplyAlpha()
    }
}

bool LoadBMPTexture(SoftSurface* s, std::uint8_t* pMem) {
    std::uint8_t* pBmpImageInfo = &pMem[14];

    BMPImageHeader bmpImageInfoCopy;
    memcpy(&bmpImageInfoCopy, &pMem[14], sizeof(BMPImageHeader));

    unsigned short offsetToImageData;
    memcpy(&offsetToImageData, &pMem[10], 2);
    std::uint8_t* pPixelData = &pMem[offsetToImageData];

    s->originalWidth = s->width = (int)bmpImageInfoCopy.Width;
    s->originalHeight = s->height = (int)bmpImageInfoCopy.Height;

    std::uint16_t bitCount = bmpImageInfoCopy.BitCount;

    s->bytesPerPixel = bitCount / 8;
    int srcBytesPerPixel = s->bytesPerPixel;

    if (s->width == 0 || s->height == 0) return false;

    switch (srcBytesPerPixel) {
    case 0:  // 1 bit
        s->surfaceType = SURFACE_RGBA;
        s->bytesPerPixel = 4;
        break;
    case 1:
        s->surfaceType = SURFACE_PALETTE_8BIT;
        break;
    case 2:
        s->surfaceType = SURFACE_RGBA;
        s->bytesPerPixel = 4;
        break;
    case 3:
        s->surfaceType = SURFACE_RGBA;
        s->bytesPerPixel = 4;
        break;
    case 4:
        s->surfaceType = SURFACE_RGBA;
        s->bytesPerPixel = 4;
        break;
    default:
        sub_1405c0d60("Don't handle %d bit bmps yet", (int)bmpImageInfoCopy.BitCount);
        return false;
    }

    switch (bmpImageInfoCopy.Compression) {
    case 0:  // BMP_COMPRESSION_NONE
        break;
    case 1:  // BMP_COMPRESSION_RLE8
        break;
    case 3: {  // BMP_COMPRESSION_BITFIELDS
        std::uint32_t red, green, blue, alpha;
        memcpy(&red, pBmpImageInfo + 40, 4);
        memcpy(&green, pBmpImageInfo + 44, 4);
        memcpy(&blue, pBmpImageInfo + 48, 4);
        memcpy(&alpha, pBmpImageInfo + 52, 4);
        sub_140305160("Bitmap mask: %u (%04x), %u (%04x), %u (%04x), %u (%04x)", red, red, green, green,
                      blue, blue, alpha, alpha);
    } break;
    default:
        sub_1405c0d60("Don't handle this kind of compressed bitmap yet");
        return false;
    }

    s->usedPitch = s->width * s->bytesPerPixel;
    s->pitchOffset = 0;

    while ((s->usedPitch + s->pitchOffset) % 4) {
        s->pitchOffset++;
    }

    int dataSize = (s->usedPitch + s->pitchOffset) * s->height;
    s->pixels = static_cast<std::uint8_t*>(
        sub_140af2000((std::uint64_t)(std::int64_t)(dataSize * s->bytesPerPixel)));
    if (s->height < 0) {
        sub_1405c0d60("BMP loader does not support top-down bitmaps yet");
        if (s->pixels) {
            sub_140af1fd0(s->pixels);
            s->pixels = nullptr;
        }
        return false;
    }

    if (srcBytesPerPixel == 0) {
        // convert 1 bit to 32
        int colors = 2;
        if (bmpImageInfoCopy.ColorsUsed != 0) {
            colors = (int)bmpImageInfoCopy.ColorsUsed;
        }

        std::uint8_t* pPaletteData = pBmpImageInfo + bmpImageInfoCopy.Size;
        sub_1405d8810(s, pPaletteData, colors);

        ColorBytes* pImg = reinterpret_cast<ColorBytes*>(s->pixels);

        int srcUsedPitch = s->width / 8;
        int srcPitchOffset = 0;
        while ((srcUsedPitch + srcPitchOffset) % 4) {
            srcPitchOffset++;
        }
        int totalPitch = srcUsedPitch + srcPitchOffset;

        for (int y = 0; y < s->height; y++) {
            for (int x = 0; x < s->width; x++) {
                std::uint8_t* pByte = &pPixelData[(s->height - y - 1) * totalPitch + (x / 8)];
                std::uint8_t colorIndex = 0;
                if (*pByte & 1 << (x % 8)) {
                    colorIndex = 1;
                }
                pImg[y * s->width + x] = GetFinalRGBAColorWithColorKey(s, s->palette[colorIndex]);
            }
        }

        if (s->surfaceType == SURFACE_RGBA) {
            PreMultiplyIfNeeded(s);
        }
    } else if (srcBytesPerPixel == 1) {
        if (bmpImageInfoCopy.Compression == 1) {
            RLE8BitDecompress(s, pPixelData);  // never returns false
        } else {
            memcpy(s->pixels, pPixelData, dataSize);
        }

        int colors = 256;
        if (bmpImageInfoCopy.ColorsUsed != 0) {
            colors = (int)bmpImageInfoCopy.ColorsUsed;
        }

        std::uint8_t* pPaletteData = pBmpImageInfo + bmpImageInfoCopy.Size;
        sub_1405d8810(s, pPaletteData, colors);
    } else if (srcBytesPerPixel == 2) {
        // convert 16 bit to 32
        ColorBytes* pImg = reinterpret_cast<ColorBytes*>(s->pixels);

        int srcUsedPitch = s->width * srcBytesPerPixel;
        int srcPitchOffset = 0;
        while ((srcUsedPitch + srcPitchOffset) % 4) {
            srcPitchOffset++;
        }
        int totalPitch = srcUsedPitch + srcPitchOffset;

        for (int y = 0; y < s->height; y++) {
            for (int x = 0; x < s->width; x++) {
                std::uint8_t* pByte = &pPixelData[(s->height - y - 1) * totalPitch + x * 2];

                std::uint16_t color;
                memcpy(&color, pByte, 2);
                std::uint8_t red = (color >> 10) & 31;
                std::uint8_t green = (color >> 5) & 31;
                std::uint8_t blue = (color) & 31;

                red <<= 3;
                green <<= 3;
                blue <<= 3;

                pImg[y * s->width + x] = GetFinalRGBAColorWithColorKey(s, MakeColor(red, green, blue, 255));
            }
        }

        PreMultiplyIfNeeded(s);
    } else if (srcBytesPerPixel == 3) {
        // convert 24 bit bmp to 32 bit rgba
        ColorBytes* pImg = reinterpret_cast<ColorBytes*>(s->pixels);

        int srcUsedPitch = s->width * srcBytesPerPixel;
        int srcPitchOffset = 0;
        while ((srcUsedPitch + srcPitchOffset) % 4) {
            srcPitchOffset++;
        }
        int totalPitch = srcUsedPitch + srcPitchOffset;

        for (int y = 0; y < s->height; y++) {
            for (int x = 0; x < s->width; x++) {
                std::uint8_t* pSrc = &pPixelData[((s->height - y - 1) * totalPitch) + x * 3];
                pImg[y * s->width + x] =
                    GetFinalRGBAColorWithColorKey(s, MakeColor(pSrc[2], pSrc[1], pSrc[0], 255));
            }
        }

        PreMultiplyIfNeeded(s);
    } else if (srcBytesPerPixel == 4) {
        // convert 32 bit bmp to 32 bit rgba
        ColorBytes* pImg = reinterpret_cast<ColorBytes*>(s->pixels);

        int srcUsedPitch = s->width * srcBytesPerPixel;
        int srcPitchOffset = 0;
        while ((srcUsedPitch + srcPitchOffset) % 4) {
            srcPitchOffset++;
        }
        int totalPitch = srcUsedPitch + srcPitchOffset;

        if (bmpImageInfoCopy.Compression == 3 &&
            GB_FIELD(std::uint32_t, pBmpImageInfo, 40) == 4278190080u) {  // RedMask
            for (int y = 0; y < s->height; y++) {
                for (int x = 0; x < s->width; x++) {
                    std::uint8_t* pSrc = &pPixelData[(s->height - y - 1) * totalPitch + x * 4];
                    pImg[y * s->width + x] =
                        GetFinalRGBAColorWithColorKey(s, MakeColor(pSrc[3], pSrc[2], pSrc[1], pSrc[0]));
                }
            }
        } else {
            for (int y = 0; y < s->height; y++) {
                for (int x = 0; x < s->width; x++) {
                    std::uint8_t* pSrc = &pPixelData[(s->height - y - 1) * totalPitch + x * 4];
                    pImg[y * s->width + x] =
                        GetFinalRGBAColorWithColorKey(s, MakeColor(pSrc[2], pSrc[1], pSrc[0], pSrc[3]));
                }
            }
        }

        PreMultiplyIfNeeded(s);
    }

    if (s->bytesPerPixel == 4 && s->autoPremultiplyAlpha && !s->hasPremultipliedAlpha) {
        s->hasPremultipliedAlpha = 1;
    }

    if (s->colorKeyType != COLOR_KEY_NONE) {
        s->usesAlpha = 1;
    }

    IncreaseMemCounter(s, dataSize);
    return true;
}

// ------------------------------------------------------------------ LoadRTTexture

bool LoadRTTexture(SoftSurface* s, std::uint8_t* pMem) {
    // rttex_header: +8 height, +12 width, +16 format, +20 originalHeight,
    // +24 originalWidth, +28 bUsesAlpha; sizeof == 100.  rttex_mip_header follows
    // (+8 dataSize), texture data at +124.
    s->width = GB_FIELD(std::int32_t, pMem, 12);
    s->height = GB_FIELD(std::int32_t, pMem, 8);

    int bUsesAlpha = GB_FIELD(std::uint8_t, pMem, 28) != 0;
    int texType = GB_FIELD(std::int32_t, pMem, 16);
    s->originalWidth = GB_FIELD(std::int32_t, pMem, 24);
    s->originalHeight = GB_FIELD(std::int32_t, pMem, 20);
    std::uint8_t* pMipSection = pMem + 100;
    std::uint8_t* pTextureData = pMem + 124;

    int format = GB_FIELD(std::int32_t, pMem, 16);
    if (format < GL_COMPRESSED_RGB_PVRTC_4BPPV1_IMG || format > GL_COMPRESSED_RGBA_PVRTC_2BPPV1_IMG) {
        int colorType = GL_RGBA;
        if (!bUsesAlpha) {
            colorType = GL_RGB;
        }

        s->usesAlpha = bUsesAlpha != 0;

        if (texType == RT_FORMAT_EMBEDDED_FILE) {
            if (!sub_1405dd240(s, pTextureData)) {
                sub_140305160("(Failed to load jpg in SoftSurface)");
                return false;
            }
        } else {
            std::int32_t surfType = SURFACE_RGBA;
            if (colorType == GL_RGB) {
                surfType = SURFACE_RGB;
            }
            InitRemember(s, s->width, s->height, surfType);
            memcpy(s->pixels, pTextureData, (std::size_t)(std::int64_t)GB_FIELD(std::int32_t, pMipSection, 8));
        }
    }

    if (s->surfaceType == SURFACE_RGBA) {
        if (s->autoPremultiplyAlpha && !s->hasPremultipliedAlpha) {
            sub_1405d8750(s);  // PreMultiplyAlpha()
            s->hasPremultipliedAlpha = 1;
        }
    }
    return true;
}

}  // namespace

// 0x1405dc8e0: SoftSurface::Blit(0, dstY, pSrc, 0, 0, 0, 0)
void SoftSurface_Blit_dstX0(SoftSurface* self, int dstY, SoftSurface* pSrc) {
    int dstX = 0;
    int srcX = 0;
    int srcY = 0;
    int srcWidth = pSrc->width;
    int srcHeight = pSrc->height;

    if (dstY < 0) {
        srcHeight += dstY;
        srcY -= dstY;
        dstY = 0;
    }

    // truncate to our size
    {
        int a = self->width - dstX;
        srcWidth = (a < srcWidth) ? a : srcWidth;
        int b = self->height - dstY;
        srcHeight = (b < srcHeight) ? b : srcHeight;
    }

    if (srcY + srcHeight > pSrc->height) {
        srcHeight = pSrc->height - srcY;
        if (srcHeight <= 0) {
            return;
        }
    }

    if (srcX + srcWidth > pSrc->width) {
        srcWidth = pSrc->width - srcX;
        if (srcWidth <= 0) {
            return;
        }
    }

    self->modified = 1;

    if (self->surfaceType == SURFACE_RGBA) {
        if (pSrc->surfaceType == SURFACE_PALETTE_8BIT) {
            BlitRGBAFrom8Bit(self, dstX, dstY, pSrc, srcX, srcY, srcWidth, srcHeight);
            return;
        }
        if (pSrc->surfaceType == SURFACE_RGBA) {
            BlitRGBAFromRGBA(self, dstX, dstY, pSrc, srcX, srcY, srcWidth, srcHeight);
            return;
        }
        if (pSrc->surfaceType == SURFACE_RGB) {
            BlitRGBAFromRGB(self, dstX, dstY, pSrc, srcX, srcY, srcWidth, srcHeight);
            return;
        }
    } else if (self->surfaceType == SURFACE_PALETTE_8BIT) {
        if (pSrc->surfaceType == SURFACE_PALETTE_8BIT) {
            Blit8BitFrom8Bit(self, dstX, dstY, pSrc, srcX, srcY, srcWidth, srcHeight);
            return;
        }
        if (pSrc->surfaceType == SURFACE_RGBA) {
            Blit8BitFromRGBA(self, dstX, dstY, pSrc, srcX, srcY, srcWidth, srcHeight);
            return;
        }
    } else if (self->surfaceType == SURFACE_RGB) {
        if (pSrc->surfaceType == SURFACE_RGBA) {
            BlitRGBFromRGBA(self, dstX, dstY, pSrc, srcX, srcY, srcWidth, srcHeight);
            return;
        } else if (pSrc->surfaceType == SURFACE_RGB) {
            BlitRGBFromRGB(self, dstX, dstY, pSrc, srcX, srcY, srcWidth, srcHeight);
            return;
        }
    }
}

// 0x1405dd160: SoftSurface::FlipY (this clone has no SURFACE_NONE early-out)
void SoftSurface_FlipY(SoftSurface* self) {
    std::uint8_t* pData = self->pixels;
    std::uint8_t* pDataReverse;
    const int pitch = GetPitch(self);
    std::uint8_t* pTmp = static_cast<std::uint8_t*>(sub_140af2000((std::uint64_t)(std::int64_t)pitch));

    for (int y = 0; y < self->height / 2; y++) {
        pDataReverse = GetPointerToPixelInl(self, 0, (self->height - 1) - y);
        memcpy(pTmp, pData, (std::size_t)(std::int64_t)pitch);
        memcpy(pData, pDataReverse, (std::size_t)(std::int64_t)pitch);
        memcpy(pDataReverse, pTmp, (std::size_t)(std::int64_t)pitch);
        pData += pitch;
    }
    sub_140af1fd0(pTmp);
}

// 0x1405dd240: SoftSurface::LoadFileFromMemory(pMem, COLOR_KEY_NONE, ..., false)
bool SoftSurface_LoadFileFromMemory(SoftSurface* self, std::uint8_t* pMem) {
    KillInl(self);
    self->colorKeyType = COLOR_KEY_NONE;  // SetColorKeyType(colorKey)

    std::uint16_t marker;
    memcpy(&marker, pMem, 2);
    if (marker == 0xD8FF) {  // C_JPG_HEADER_MARKER
        sub_1405c0d60("Can't open .jpg files unless RT_JPG_SUPPORT is defined and");
        sub_1405c0d60(
            "we're compiled with the LibJPeg files included. Check RTSimpleApp for an example of how to do "
            "this.");
        return false;
    } else if (pMem[0] == 'B' && pMem[1] == 'M') {  // strncmp((char*)pMem, "BM", 2) == 0
        return LoadBMPTexture(self, pMem);
    } else if (strncmp(reinterpret_cast<const char*>(pMem), "RTTXTR", 6) == 0) {
        return LoadRTTexture(self, pMem);
    } else {
        sub_1405c0d60("Surface: Unknown file type");
        return false;
    }
}

}  // namespace proton

GB_HOOK(0x1405dc8e0, proton::SoftSurface_Blit_dstX0)
GB_HOOK(0x1405dd160, proton::SoftSurface_FlipY)
GB_HOOK(0x1405dd240, proton::SoftSurface_LoadFileFromMemory)
