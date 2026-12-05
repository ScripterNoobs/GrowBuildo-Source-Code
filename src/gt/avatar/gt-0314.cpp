// gt-0314 (batch 313): 0x1404aa7d0 .. 0x1404b4500
//
//   0x1404aa7d0  cJSON parse_string               (LTO clone, parse_buffer hooks)
//   0x1404aad30  cJSON buffer_skip_whitespace
//   0x1404aad90/a0/b0, 0x1404b44f0/b4500  operator delete(p, 0x18) thunks
//   0x1404aadc0  cJSON ensure
//   0x1404aaf40  cJSON print_string_ptr           (NULL check removed by LTO)
//   0x1404ab180  cJSON add_item_to_object(global_hooks, constant_key = false)
//   0x1404ab240  cJSON get_object_item
//   0x1404ab320  cJSON print_value (print_number/array/object inlined)
//   0x1404aba50  test CHECK(cond, msg) on the global counter 0x140defcd0
//   0x1404abac0  capture the GL viewport into RGBA pixels (glReadPixels)
//   0x1404abc60  sum RGB of a captured region
//   0x1404abf40  text measurement record constructor
//   0x1404af100  glDisable(GL_SCISSOR_TEST); clear to black
//   0x1404af140  test CHECK(counter, cond, msg)
//   0x1404af1a0  VerifyLuaNameplateNative lambda: world draw leaves no GL error
//   0x1404af320  find string == a && ends_with(b) in a vector<string>
//   0x1404af7c0  avatar-settings update dispatch + CHECK
//   0x1404afae0  "OnInvis" lambda
//   0x1404b4240.. std::function managers / trivial invokers of the
//                VerifyLuaNameplateNative / BindClientLuaSceneNative lambdas
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <gb/hook.hpp>
#include <gb/libswap.h>
#include <gb/orig.hpp>
#include <gt/types_enet.hpp>

#include "../../include_pending/batch_313_types.hpp"

extern "C" {
// runtime
void sub_140af1ff0(void* p, std::uint64_t size);                 // operator delete(void*, size_t)
void* sub_140af2120(std::uint64_t size);                          // __cxa_allocate_exception
void sub_140af2410(void* e);                                      // __cxa_free_exception
[[noreturn]] void sub_140af2760(void* e, void* ti, void* dtor);   // __cxa_throw
void sub_140abd5c0(void* e, const char* what);                    // std::runtime_error::runtime_error(const char*)
void sub_140abd840(void* e);                                      // std::runtime_error::~runtime_error()
void sub_140acf650(void* str);                                    // basic_string::_M_dispose
char* sub_140ad2550(void* str, std::uint64_t* cap, std::uint64_t old_cap);  // basic_string::_M_create
void sub_140ad2440(void* dst, const void* src);                   // basic_string::_M_assign
[[noreturn]] void sub_140b99a80(const char* what);                // std::__throw_out_of_range
int sub_1409e1010(char* buf, const char* fmt, ...);               // sprintf (mingw inline wrapper)
int sub_1409e1710(const char* buf, const char* fmt, ...);         // sscanf (mingw inline wrapper)
std::uint64_t gb313_strlen(const char* s) __asm__("strlen");
void* gb313_memcpy(void* d, const void* s, std::uint64_t n) __asm__("memcpy");
int gb313_memcmp(const void* a, const void* b, std::uint64_t n) __asm__("memcmp");
int gb313_strcmp(const char* a, const char* b) __asm__("strcmp");
int gb313_tolower(int c) __asm__("tolower");

// game
void sub_1405e3160();
void sub_14016d2e0(void* vec, std::uint64_t n);                   // vector<uint8_t>::_M_default_append
void* sub_140008d50();
void sub_1405c79c0(void* font, float* rect_out, const char* p, std::uint64_t len, float scale);
void sub_140b71c04(void* self);                                   // text record cleanup (landing pad)
void sub_1401dce60(void* a, void* b, void* c, void* fn);
bool sub_140209770(void* a, void* b, std::uint32_t id, void* name, void* records, void* c);
void sub_1401b7700(void* a, void* b, void* c);
void* sub_140790f70(void* p);
std::int32_t sub_1404b4290(void* dst, const void* src, std::int32_t op);
void sub_1404b4280();
void sub_140645fe0(void* a, void* b, void* c);
void sub_1406474b0(void* a, void* b, void* c);
void* sub_140aec260(void* node);                                  // _Rb_tree_increment
void sub_1406c2580(void* node);
void sub_1402bbac0(void* p);
void sub_1406c01b0(void* node);
void sub_1406bfc80(void* node);
void sub_1406bedb0(void* node);
void sub_1406c2670(void* node);
void sub_1400057b0(void* p);
void sub_1403a2300(void* node);
void sub_14067f4d0(void* first, void* last);                       // deque _M_destroy_data_aux
void sub_14067e6e0(void* node);
void sub_14067e3a0(void* node);
void sub_1403d7940(void* p);
void sub_14067e270(void* node);
}

namespace gt::avatar {
namespace {

using namespace b313;

using GlGetIntegervFn = void(__stdcall*)(std::uint32_t, std::int32_t*);
using GlReadPixelsFn = void(__stdcall*)(std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::uint32_t,
                                         std::uint32_t, void*);
using GlGetErrorFn = std::uint32_t(__stdcall*)();
using GlDisableFn = void(__stdcall*)(std::uint32_t);
using GlClearColorFn = void(__stdcall*)(float, float, float, float);
using GlClearFn = void(__stdcall*)(std::uint32_t);
using GlDepthMaskFn = void(__stdcall*)(std::uint8_t);
using AllocHookFn = void* (*)(std::uint64_t);
using FreeHookFn = void (*)(void*);

struct ExcGuard313 {
    void* obj;
    ~ExcGuard313() {
        if (obj != nullptr) sub_140af2410(obj);
    }
};

[[noreturn]] void ThrowRuntimeError313(const char* what) {
    void* e = sub_140af2120(16);
    {
        ExcGuard313 g{e};
        sub_140abd5c0(e, what);
        g.obj = nullptr;
    }
    sub_140af2760(e, GB_G(void*, 0x140d06a80), reinterpret_cast<void*>(&sub_140abd840));
}

inline void DisposeInline313(RawString* s) {
    if (s->p != s->buf) sub_140af1ff0(s->p, s->cap + 1);
}

inline std::uint32_t FloatBits(float f) {
    std::uint32_t u;
    std::memcpy(&u, &f, 4);
    return u;
}
inline float BitsFloat(std::uint32_t u) {
    float f;
    std::memcpy(&f, &u, 4);
    return f;
}

// GCC's inline SSE2 floorf/ceilf expansion (|v| < 2^23 test, cvttss2si,
// +/-1 correction, sign of the input or'ed back in).
inline float FloorSse(float v) {
    float a = BitsFloat(FloatBits(v) & 0x7fffffffu);
    if (!(8388608.0f > a)) return v;
    float t = static_cast<float>(static_cast<std::int32_t>(v));
    t = t - (!(t <= v) ? 1.0f : 0.0f);
    return BitsFloat(FloatBits(t) | (FloatBits(v) & 0x80000000u));
}
inline float CeilSse(float v) {
    float a = BitsFloat(FloatBits(v) & 0x7fffffffu);
    if (!(8388608.0f > a)) return v;
    float t = static_cast<float>(static_cast<std::int32_t>(v));
    t = t + (!(v <= t) ? 1.0f : 0.0f);
    return BitsFloat(FloatBits(t) | (FloatBits(v) & 0x80000000u));
}

}  // namespace

// ---------------------------------------------------------------------------
// cJSON
// ---------------------------------------------------------------------------

// 0x1404aad30 buffer_skip_whitespace
CJsonParseBuffer* CJson_BufferSkipWhitespace(CJsonParseBuffer* buffer) {
    if (buffer == nullptr) return nullptr;
    if (buffer->content == nullptr) return nullptr;
    while (buffer->offset < buffer->length && buffer->content[buffer->offset] <= 32) {
        buffer->offset++;
    }
    if (buffer->offset == buffer->length) {
        buffer->offset--;
    }
    return buffer;
}

namespace {

// parse_hex4
inline std::uint32_t ParseHex4(const std::uint8_t* input) {
    std::uint32_t h = 0;
    for (std::uint64_t i = 0; i < 4; i++) {
        if (input[i] >= '0' && input[i] <= '9') {
            h += static_cast<std::uint32_t>(input[i]) - '0';
        } else if (input[i] >= 'A' && input[i] <= 'F') {
            h += 10u + input[i] - 'A';
        } else if (input[i] >= 'a' && input[i] <= 'f') {
            h += 10u + input[i] - 'a';
        } else {
            return 0;
        }
        if (i < 3) h = h << 4;
    }
    return h;
}

// utf16_literal_to_utf8
inline std::uint8_t Utf16LiteralToUtf8(const std::uint8_t* input_pointer, const std::uint8_t* input_end,
                                       std::uint8_t** output_pointer) {
    std::uint64_t codepoint = 0;
    std::uint32_t first_code = 0;
    const std::uint8_t* first_sequence = input_pointer;
    std::uint8_t utf8_length = 0;
    std::uint8_t sequence_length = 0;
    std::uint8_t first_byte_mark = 0;

    if ((input_end - first_sequence) < 6) return 0;
    first_code = ParseHex4(first_sequence + 2);
    if (first_code >= 0xDC00 && first_code <= 0xDFFF) return 0;
    if (first_code >= 0xD800 && first_code <= 0xDBFF) {
        const std::uint8_t* second_sequence = first_sequence + 6;
        std::uint32_t second_code = 0;
        sequence_length = 12;
        if ((input_end - second_sequence) < 6) return 0;
        if (second_sequence[0] != '\\' || second_sequence[1] != 'u') return 0;
        second_code = ParseHex4(second_sequence + 2);
        if (second_code < 0xDC00 || second_code > 0xDFFF) return 0;
        codepoint = 0x10000 + (((first_code & 0x3FF) << 10) | (second_code & 0x3FF));
    } else {
        sequence_length = 6;
        codepoint = first_code;
    }

    if (codepoint < 0x80) {
        utf8_length = 1;
    } else if (codepoint < 0x800) {
        utf8_length = 2;
        first_byte_mark = 0xC0;
    } else if (codepoint < 0x10000) {
        utf8_length = 3;
        first_byte_mark = 0xE0;
    } else if (codepoint <= 0x10FFFF) {
        utf8_length = 4;
        first_byte_mark = 0xF0;
    } else {
        return 0;
    }

    for (std::uint8_t pos = static_cast<std::uint8_t>(utf8_length - 1); pos > 0; pos--) {
        (*output_pointer)[pos] = static_cast<std::uint8_t>((codepoint | 0x80) & 0xBF);
        codepoint >>= 6;
    }
    if (utf8_length > 1) {
        (*output_pointer)[0] = static_cast<std::uint8_t>((codepoint | first_byte_mark) & 0xFF);
    } else {
        (*output_pointer)[0] = static_cast<std::uint8_t>(codepoint & 0x7F);
    }
    *output_pointer += utf8_length;
    return sequence_length;
}

}  // namespace

// 0x1404aa7d0 parse_string
std::int32_t CJson_ParseString(CJson* item, CJsonParseBuffer* input_buffer) {
    const std::uint8_t* input_pointer = input_buffer->content + input_buffer->offset + 1;
    const std::uint8_t* input_end = input_buffer->content + input_buffer->offset + 1;
    std::uint8_t* output_pointer = nullptr;
    std::uint8_t* output = nullptr;

    if (input_buffer->content[input_buffer->offset] != '\"') goto fail;

    {
        std::uint64_t allocation_length = 0;
        std::uint64_t skipped_bytes = 0;
        while (static_cast<std::uint64_t>(input_end - input_buffer->content) < input_buffer->length &&
               *input_end != '\"') {
            if (input_end[0] == '\\') {
                if (static_cast<std::uint64_t>(input_end + 1 - input_buffer->content) >= input_buffer->length) {
                    goto fail;
                }
                skipped_bytes++;
                input_end++;
            }
            input_end++;
        }
        if (static_cast<std::uint64_t>(input_end - input_buffer->content) >= input_buffer->length ||
            *input_end != '\"') {
            goto fail;
        }
        allocation_length =
            static_cast<std::uint64_t>(input_end - (input_buffer->content + input_buffer->offset)) - skipped_bytes;
        output = static_cast<std::uint8_t*>(input_buffer->hooks.allocate(allocation_length + 1));
        if (output == nullptr) goto fail;
    }

    output_pointer = output;
    while (input_pointer < input_end) {
        if (*input_pointer != '\\') {
            *output_pointer++ = *input_pointer++;
        } else {
            std::uint8_t sequence_length = 2;
            switch (input_pointer[1]) {
                case 'b':
                    *output_pointer++ = '\b';
                    break;
                case 'f':
                    *output_pointer++ = '\f';
                    break;
                case 'n':
                    *output_pointer++ = '\n';
                    break;
                case 'r':
                    *output_pointer++ = '\r';
                    break;
                case 't':
                    *output_pointer++ = '\t';
                    break;
                case '\"':
                case '\\':
                case '/':
                    *output_pointer++ = input_pointer[1];
                    break;
                case 'u':
                    sequence_length = Utf16LiteralToUtf8(input_pointer, input_end, &output_pointer);
                    if (sequence_length == 0) goto fail;
                    break;
                default:
                    goto fail;
            }
            input_pointer += sequence_length;
        }
    }

    *output_pointer = '\0';
    item->type = 16;  // cJSON_String
    item->valuestring = reinterpret_cast<char*>(output);
    input_buffer->offset = static_cast<std::uint64_t>(input_end - input_buffer->content);
    input_buffer->offset++;
    return 1;

fail:
    if (output != nullptr) input_buffer->hooks.deallocate(output);
    if (input_pointer != nullptr) {
        input_buffer->offset = static_cast<std::uint64_t>(input_pointer - input_buffer->content);
    }
    return 0;
}

// 0x1404aadc0 ensure
std::uint8_t* CJson_Ensure(CJsonPrintBuffer* p, std::uint64_t needed) {
    std::uint8_t* newbuffer = nullptr;
    std::uint64_t newsize = 0;

    if (p->buffer == nullptr) return nullptr;
    if (p->length > 0 && p->offset >= p->length) return nullptr;
    if (needed > 0x7fffffffu) return nullptr;

    needed += p->offset + 1;
    if (needed <= p->length) return p->buffer + p->offset;
    if (p->noalloc) return nullptr;

    if (needed > 0x7fffffffu / 2) {
        if (needed <= 0x7fffffffu) {
            newsize = 0x7fffffffu;
        } else {
            return nullptr;
        }
    } else {
        newsize = needed * 2;
    }

    if (p->hooks.reallocate != nullptr) {
        newbuffer = static_cast<std::uint8_t*>(p->hooks.reallocate(p->buffer, newsize));
        if (newbuffer == nullptr) {
            p->hooks.deallocate(p->buffer);
            p->length = 0;
            p->buffer = nullptr;
            return nullptr;
        }
    } else {
        newbuffer = static_cast<std::uint8_t*>(p->hooks.allocate(newsize));
        if (newbuffer == nullptr) {
            p->hooks.deallocate(p->buffer);
            p->length = 0;
            p->buffer = nullptr;
            return nullptr;
        }
        gb313_memcpy(newbuffer, p->buffer, p->offset + 1);
        p->hooks.deallocate(p->buffer);
    }
    p->length = newsize;
    p->buffer = newbuffer;
    return newbuffer + p->offset;
}

// 0x1404aaf40 print_string_ptr (input is never NULL here)
std::int32_t CJson_PrintStringPtr(const std::uint8_t* input, CJsonPrintBuffer* output_buffer) {
    const std::uint8_t* input_pointer = nullptr;
    std::uint8_t* output = nullptr;
    std::uint8_t* output_pointer = nullptr;
    std::uint64_t output_length = 0;
    std::uint64_t escape_characters = 0;

    for (input_pointer = input; *input_pointer; input_pointer++) {
        switch (*input_pointer) {
            case '\"':
            case '\\':
            case '\b':
            case '\f':
            case '\n':
            case '\r':
            case '\t':
                escape_characters++;
                break;
            default:
                if (*input_pointer < 32) escape_characters += 5;
                break;
        }
    }
    output_length = static_cast<std::uint64_t>(input_pointer - input) + escape_characters;

    output = CJson_Ensure(output_buffer, output_length + 3);
    if (output == nullptr) return 0;

    if (escape_characters == 0) {
        output[0] = '\"';
        gb313_memcpy(output + 1, input, output_length);
        output[output_length + 1] = '\"';
        output[output_length + 2] = '\0';
        return 1;
    }

    output[0] = '\"';
    output_pointer = output + 1;
    for (input_pointer = input; *input_pointer != '\0'; (void)input_pointer++, output_pointer++) {
        if (*input_pointer > 31 && *input_pointer != '\"' && *input_pointer != '\\') {
            *output_pointer = *input_pointer;
        } else {
            *output_pointer++ = '\\';
            switch (*input_pointer) {
                case '\\':
                    *output_pointer = '\\';
                    break;
                case '\"':
                    *output_pointer = '\"';
                    break;
                case '\b':
                    *output_pointer = 'b';
                    break;
                case '\f':
                    *output_pointer = 'f';
                    break;
                case '\n':
                    *output_pointer = 'n';
                    break;
                case '\r':
                    *output_pointer = 'r';
                    break;
                case '\t':
                    *output_pointer = 't';
                    break;
                default:
                    sub_1409e1010(reinterpret_cast<char*>(output_pointer), "u%04x",
                                  static_cast<std::int32_t>(*input_pointer));
                    output_pointer += 4;
                    break;
            }
        }
    }
    output[output_length + 1] = '\"';
    output[output_length + 2] = '\0';
    return 1;
}

// 0x1404ab180 add_item_to_object(object, string, item, &global_hooks, false)
std::int32_t CJson_AddItemToObject(CJson* object, const char* string, CJson* item) {
    if (string == nullptr) return 0;
    // cJSON_strdup with global_hooks
    std::uint64_t length = gb313_strlen(string) + 1;
    char* new_key = static_cast<char*>(GB_G(AllocHookFn, 0x140b9beb0)(length));
    if (new_key == nullptr) return 0;
    gb313_memcpy(new_key, string, length);
    std::int32_t new_type = item->type & ~0x200;  // ~cJSON_StringIsConst
    if (!(item->type & 0x200) && item->string != nullptr) {
        GB_G(FreeHookFn, 0x140b9beb8)(item->string);
    }
    item->string = new_key;
    item->type = new_type;
    // add_item_to_array
    CJson* child = object->child;
    if (child == nullptr) {
        object->child = item;
    } else {
        while (child->next) child = child->next;
        child->next = item;
        item->prev = child;
    }
    return 1;
}

// 0x1404ab240 get_object_item
CJson* CJson_GetObjectItem(const CJson* object, const char* name, std::int32_t case_sensitive) {
    if (object == nullptr || name == nullptr) return nullptr;
    CJson* current_element = object->child;
    if (case_sensitive) {
        while (current_element != nullptr && current_element->string != nullptr &&
               gb313_strcmp(name, current_element->string) != 0) {
            current_element = current_element->next;
        }
    } else {
        for (; current_element != nullptr; current_element = current_element->next) {
            // case_insensitive_strcmp(name, current_element->string) == 0 ?
            const std::uint8_t* s1 = reinterpret_cast<const std::uint8_t*>(name);
            const std::uint8_t* s2 = reinterpret_cast<const std::uint8_t*>(current_element->string);
            if (s2 == nullptr) continue;
            if (s1 == s2) break;
            bool equal = false;
            for (; gb313_tolower(*s1) == gb313_tolower(*s2); (void)s1++, s2++) {
                if (*s1 == '\0') {
                    equal = true;
                    break;
                }
            }
            if (equal) break;
        }
    }
    if (current_element == nullptr || current_element->string == nullptr) return nullptr;
    return current_element;
}

namespace {

// update_offset
inline void UpdateOffset(CJsonPrintBuffer* buffer) {
    if (buffer->buffer == nullptr) return;
    buffer->offset += gb313_strlen(reinterpret_cast<const char*>(buffer->buffer + buffer->offset));
}

}  // namespace

// 0x1404ab320 print_value
std::int32_t CJson_PrintValue(const CJson* item, CJsonPrintBuffer* output_buffer) {
    std::uint8_t* output = nullptr;

    switch (item->type & 0xFF) {
        case 4: {  // cJSON_NULL
            output = CJson_Ensure(output_buffer, 5);
            if (output == nullptr) return 0;
            std::memcpy(output, "null", 5);
            return 1;
        }
        case 1: {  // cJSON_False
            output = CJson_Ensure(output_buffer, 6);
            if (output == nullptr) return 0;
            std::memcpy(output, "false", 6);
            return 1;
        }
        case 2: {  // cJSON_True
            output = CJson_Ensure(output_buffer, 5);
            if (output == nullptr) return 0;
            std::memcpy(output, "true", 5);
            return 1;
        }
        case 8: {  // cJSON_Number (print_number)
            double d = item->valuedouble;
            std::uint32_t length = 0;
            char number_buffer[26];
            double test;
            if ((d * 0) != 0) {
                std::memcpy(number_buffer, "null", 5);
                length = 4;
            } else {
                std::int32_t l15 = sub_1409e1010(number_buffer, "%1.15g", d);
                if (sub_1409e1710(number_buffer, "%lg", &test) != 1 || test != d) {
                    length = static_cast<std::uint32_t>(sub_1409e1010(number_buffer, "%1.17g", d));
                } else {
                    length = static_cast<std::uint32_t>(l15);
                }
            }
            if (length > 25) return 0;
            output = CJson_Ensure(output_buffer, static_cast<std::uint64_t>(length) + 1);
            if (output == nullptr) return 0;
            std::uint64_t i = 0;
            for (i = 0; i < length; i++) output[i] = static_cast<std::uint8_t>(number_buffer[i]);
            output[i] = '\0';
            output_buffer->offset += length;
            return 1;
        }
        case 128: {  // cJSON_Raw
            if (item->valuestring == nullptr) return 0;
            std::uint64_t raw_length = gb313_strlen(item->valuestring) + 1;
            output = CJson_Ensure(output_buffer, raw_length);
            if (output == nullptr) return 0;
            gb313_memcpy(output, item->valuestring, raw_length);
            return 1;
        }
        case 16: {  // cJSON_String
            if (item->valuestring != nullptr) {
                return CJson_PrintStringPtr(reinterpret_cast<const std::uint8_t*>(item->valuestring), output_buffer);
            }
            output = CJson_Ensure(output_buffer, 3);
            if (output == nullptr) return 0;
            std::memcpy(output, "\"\"", 3);
            return 1;
        }
        case 32: {  // cJSON_Array (print_array)
            std::uint8_t* output_pointer = nullptr;
            std::uint64_t length = 0;
            CJson* current_element = item->child;
            output_pointer = CJson_Ensure(output_buffer, 1);
            if (output_pointer == nullptr) return 0;
            *output_pointer = '[';
            output_buffer->offset++;
            output_buffer->depth++;
            while (current_element != nullptr) {
                if (!CJson_PrintValue(current_element, output_buffer)) return 0;
                UpdateOffset(output_buffer);
                if (current_element->next) {
                    length = static_cast<std::uint64_t>(output_buffer->format ? 2 : 1);
                    output_pointer = CJson_Ensure(output_buffer, length + 1);
                    if (output_pointer == nullptr) return 0;
                    *output_pointer++ = ',';
                    if (output_buffer->format) *output_pointer++ = ' ';
                    *output_pointer = '\0';
                    output_buffer->offset += length;
                }
                current_element = current_element->next;
            }
            output_pointer = CJson_Ensure(output_buffer, 2);
            if (output_pointer == nullptr) return 0;
            *output_pointer++ = ']';
            *output_pointer = '\0';
            output_buffer->depth--;
            return 1;
        }
        case 64: {  // cJSON_Object (print_object)
            std::uint8_t* output_pointer = nullptr;
            std::uint64_t length = 0;
            CJson* current_item = item->child;
            length = static_cast<std::uint64_t>(output_buffer->format ? 2 : 1);
            output_pointer = CJson_Ensure(output_buffer, length + 1);
            if (output_pointer == nullptr) return 0;
            *output_pointer++ = '{';
            output_buffer->depth++;
            if (output_buffer->format) *output_pointer++ = '\n';
            output_buffer->offset += length;

            while (current_item) {
                if (output_buffer->format) {
                    output_pointer = CJson_Ensure(output_buffer, output_buffer->depth);
                    if (output_pointer == nullptr) return 0;
                    for (std::uint64_t i = 0; i < output_buffer->depth; i++) *output_pointer++ = '\t';
                    output_buffer->offset += output_buffer->depth;
                }
                // print key (print_string_ptr, NULL key inlined)
                if (current_item->string != nullptr) {
                    if (!CJson_PrintStringPtr(reinterpret_cast<const std::uint8_t*>(current_item->string),
                                              output_buffer)) {
                        return 0;
                    }
                } else {
                    std::uint8_t* o = CJson_Ensure(output_buffer, 3);
                    if (o == nullptr) return 0;
                    std::memcpy(o, "\"\"", 3);
                }
                UpdateOffset(output_buffer);

                length = static_cast<std::uint64_t>(output_buffer->format ? 2 : 1);
                output_pointer = CJson_Ensure(output_buffer, length);
                if (output_pointer == nullptr) return 0;
                *output_pointer++ = ':';
                if (output_buffer->format) *output_pointer++ = '\t';
                output_buffer->offset += length;

                if (!CJson_PrintValue(current_item, output_buffer)) return 0;
                UpdateOffset(output_buffer);

                length = static_cast<std::uint64_t>(output_buffer->format ? 1 : 0) +
                         static_cast<std::uint64_t>(current_item->next ? 1 : 0);
                output_pointer = CJson_Ensure(output_buffer, length + 1);
                if (output_pointer == nullptr) return 0;
                if (current_item->next) *output_pointer++ = ',';
                if (output_buffer->format) *output_pointer++ = '\n';
                *output_pointer = '\0';
                output_buffer->offset += length;

                current_item = current_item->next;
            }

            output_pointer =
                CJson_Ensure(output_buffer, output_buffer->format ? (output_buffer->depth + 1) : 2);
            if (output_pointer == nullptr) return 0;
            if (output_buffer->format) {
                for (std::uint64_t i = 0; i < (output_buffer->depth - 1); i++) *output_pointer++ = '\t';
            }
            *output_pointer++ = '}';
            *output_pointer = '\0';
            output_buffer->depth--;
            return 1;
        }
        default:
            return 0;
    }
}

// ---------------------------------------------------------------------------
// operator delete(p, 0x18) thunks (std::function heap functor deleters)
// ---------------------------------------------------------------------------

void DeleteFunctor18_aad90(void* p) { sub_140af1ff0(p, 0x18); }
void DeleteFunctor18_aada0(void* p) { sub_140af1ff0(p, 0x18); }
void DeleteFunctor18_aadb0(void* p) { sub_140af1ff0(p, 0x18); }
void DeleteFunctor18_b44f0(void* p) { sub_140af1ff0(p, 0x18); }
void DeleteFunctor18_b4500(void* p) { sub_140af1ff0(p, 0x18); }

// ---------------------------------------------------------------------------
// NativeWorldView::VerifyLuaNameplateNative helpers
// ---------------------------------------------------------------------------

// 0x1404aba50: CHECK(cond, message) counted in the global check counter.
void NameplateCheck(bool cond, const char* message) {
    GB_G(std::int32_t, 0x140defcd0) += 1;
    if (cond) return;
    ThrowRuntimeError313(message);
}

namespace {
struct CaptureVecGuard {
    NameplateCapture* cap;
    bool armed;
    ~CaptureVecGuard() {
        if (armed && cap->px_begin != nullptr) {
            sub_140af1ff0(cap->px_begin, static_cast<std::uint64_t>(cap->px_cap - cap->px_begin));
        }
    }
};
}  // namespace

// 0x1404abac0: read back the current viewport (RGBA, unsigned byte).
void NameplateCaptureFramebuffer(NameplateCapture* out) {
    out->px_cap = nullptr;
    out->x = 0;
    out->y = 0;
    out->w = 0;
    out->h = 0;
    out->px_begin = nullptr;
    out->px_end = nullptr;
    CaptureVecGuard guard{out, true};

    sub_1405e3160();
    GB_G(GlGetIntegervFn, 0x140df4e38)(0xba2, &out->x);  // glGetIntegerv(GL_VIEWPORT)

    std::int32_t w = out->w;
    std::int32_t& counter = GB_G(std::int32_t, 0x140defcd0);
    std::int32_t next = counter + 1;
    std::uint32_t h = 0;
    if (w <= 0 || (h = static_cast<std::uint32_t>(out->h), (h - 1u) > 0x1fffu) || w > 0x2000) {
        counter = next;
        ThrowRuntimeError313(GB_GP(const char, 0x140c65700));  // "nameplate framebuffer has bounded initialized dimensions"
    }
    counter = next;

    std::uint8_t* pixels = out->px_begin;
    std::uint64_t cur = static_cast<std::uint64_t>(out->px_end - pixels);
    std::uint64_t want = static_cast<std::uint64_t>(static_cast<std::uint32_t>(w)) *
                         static_cast<std::uint64_t>(h) * 4u;
    if (cur < want) {
        sub_14016d2e0(&out->px_begin, want - cur);
        w = out->w;
        h = static_cast<std::uint32_t>(out->h);
        pixels = out->px_begin;
    } else if (want < cur) {
        std::uint8_t* e = pixels + want;
        if (out->px_end != e) out->px_end = e;
    }
    GB_G(GlReadPixelsFn, 0x140df4eb0)(out->x, out->y, w, static_cast<std::int32_t>(h), 0x1908, 0x1401, pixels);
    std::uint32_t err = GB_G(GlGetErrorFn, 0x140df4e28)();
    counter += 1;
    if (err != 0) {
        ThrowRuntimeError313(GB_GP(const char, 0x140c65740));  // "nameplate native framebuffer capture succeeds"
    }
    guard.armed = false;
}

// 0x1404abc60: sum the R, G, B bytes of the captured pixels covering the
// screen-space rectangle (x, y, w, h).
ColorSum3* NameplateSumRegion(ColorSum3* result, const NameplateCapture* cap, float x, float y, float w, float h) {
    result->r = 0;
    result->g = 0;
    result->b = 0;

    std::int32_t row = static_cast<std::int32_t>(FloorSse(y));
    std::int32_t row_end = static_cast<std::int32_t>(CeilSse(y + h));
    if (!(row_end > row)) return result;

    std::int32_t col_div = *GB_G(std::int32_t*, 0x140d099a0);
    std::int32_t cap_w = cap->w;
    std::int32_t max_col = cap_w - 1;
    std::int32_t cap_h = cap->h;
    std::int32_t max_row = cap_h - 1;
    std::int32_t row_div = *GB_G(std::int32_t*, 0x140d099b0);
    const std::uint8_t* px = cap->px_begin;
    std::int64_t stride = static_cast<std::int64_t>(cap_w);

    std::int32_t col0 = static_cast<std::int32_t>(FloorSse(x));
    std::int32_t col_end = static_cast<std::int32_t>(CeilSse(x + w));

    bool any = false;
    std::uint64_t sum_r = 0;
    std::uint64_t sum_g = 0;
    std::uint64_t sum_b = 0;
    do {
        if (col_end > col0) {
            float fr = static_cast<float>(row) * static_cast<float>(cap_h);
            fr = fr / static_cast<float>(row_div);
            std::int32_t src_row = max_row - static_cast<std::int32_t>(fr);
            if (src_row > max_row) src_row = max_row;
            std::int64_t row_off = static_cast<std::int64_t>(src_row) * stride;
            std::int32_t col = col0;
            do {
                float fc = static_cast<float>(col) * static_cast<float>(cap_w);
                fc = fc / static_cast<float>(col_div);
                std::int32_t src_col = static_cast<std::int32_t>(fc);
                if (src_col > max_col) src_col = max_col;
                if (src_col < 0) src_col = 0;
                std::int64_t off = (src_row > 0) ? row_off : 0;
                ++col;
                std::uint64_t idx = static_cast<std::uint64_t>(off) + static_cast<std::uint32_t>(src_col);
                sum_r += px[idx * 4];
                sum_g += px[idx * 4 + 1];
                sum_b += px[idx * 4 + 2];
            } while (col_end != col);
            any = true;
        }
        ++row;
    } while (row_end != row);

    if (any) {
        result->b = sum_b;
        result->g = sum_g;
        result->r = sum_r;
    }
    return result;
}

namespace {
struct TextRecordGuard {
    std::uint8_t* self;
    bool armed;
    ~TextRecordGuard() {
        if (armed) sub_140b71c04(self);
    }
};
}  // namespace

// 0x1404abf40: text record (text, position, scale) with its measured size.
std::uint8_t* NameplateTextRecordInit(std::uint8_t* self, const RawString* text, float x, float y, float scale) {
    GB_FIELD(std::uint16_t, self, 0x00) = 0xff;
    GB_FIELD(float, self, 0x28) = 1.0f;
    GB_FIELD(float, self, 0x48) = 1.0f;
    GB_FIELD(std::uint64_t, self, 0x04) = 0;
    GB_FIELD(std::uint64_t, self, 0x0c) = 0;
    GB_FIELD(std::uint64_t, self, 0x18) = 0;
    GB_FIELD(std::uint8_t, self, 0x20) = 0;
    GB_FIELD(std::uint8_t, self, 0x2c) = 0;
    std::memcpy(self + 0x30, GB_GP(const std::uint8_t, 0x140c66010), 16);
    GB_FIELD(std::uint64_t, self, 0x40) = 0;
    GB_FIELD(std::uint8_t*, self, 0x50) = self + 0x60;
    GB_FIELD(std::uint8_t, self, 0x60) = 0;
    GB_FIELD(std::uint64_t, self, 0x58) = 0;
    GB_FIELD(std::uint8_t, self, 0x70) = 0;
    GB_FIELD(std::uint64_t, self, 0x74) = 0;
    GB_FIELD(std::uint64_t, self, 0x90) = 0;
    GB_FIELD(std::uint64_t, self, 0x98) = 0;
    GB_FIELD(std::uint64_t, self, 0x80) = 0;
    GB_FIELD(std::uint64_t, self, 0x88) = 0;

    TextRecordGuard guard{self, true};
    sub_140ad2440(self + 0x50, text);
    GB_FIELD(float, self, 0x48) = scale;
    GB_FIELD(float, self, 0x38) = x;
    GB_FIELD(float, self, 0x3c) = y;

    std::uint8_t* font = static_cast<std::uint8_t*>(sub_140008d50()) + 0x2c0;
    *GB_G(void**, 0x140d04f40) = font;
    *GB_G(std::int32_t*, 0x140d04df0) = 3;
    using RedirectFn = void* (*)(std::int32_t, void*, std::int32_t, void*);
    RedirectFn fn = *GB_G(RedirectFn*, 0x140d04f50);
    if (fn != nullptr) {
        void* r = fn(0, font, 3, *GB_G(void**, 0x140d04ea0));
        if (r != nullptr) font = static_cast<std::uint8_t*>(r);
    }
    float rect[4];
    sub_1405c79c0(font, rect, text->p, text->n, scale);
    GB_FIELD(float, self, 0x40) = rect[2] - rect[0];
    GB_FIELD(float, self, 0x44) = rect[3] - rect[1];
    guard.armed = false;
    return self;
}

// 0x1404af100: glDisable(GL_SCISSOR_TEST); glClearColor(0,0,0,1); glClear(GL_COLOR_BUFFER_BIT)
void NameplateClearBlack() {
    sub_1405e3160();
    GB_G(GlDisableFn, 0x140df4de8)(0xc11);
    GB_G(GlClearColorFn, 0x140df4da8)(0.0f, 0.0f, 0.0f, 1.0f);
    GB_G(GlClearFn, 0x140df4da0)(0x4000);
}

// 0x1404af140: CHECK(cond, message) counted in *counter.
void NameplateCheckCounted(std::int32_t* counter, bool cond, const char* message) {
    *counter += 1;
    if (cond) return;
    ThrowRuntimeError313(message);
}

namespace {
struct FunctionGuard313 {
    RawFunction* f;
    ~FunctionGuard313() {
        if (f->manager != nullptr) f->manager(f, f, 3);
    }
};
}  // namespace

// 0x1404af1a0: VerifyLuaNameplateNative lambda - draw the world through the
// production path and require no GL error.
void NameplateWorldDrawLambda(void** closure) {
    RawStrVec* names = static_cast<RawStrVec*>(closure[0]);
    RawString* begin = names->begin;
    RawString* end = names->end;
    if (begin != end) {
        for (RawString* s = begin; s != end; ++s) DisposeInline313(s);
        names->end = begin;
    }
    std::uint8_t* lst = static_cast<std::uint8_t*>(closure[1]);
    std::uint64_t first = GB_FIELD(std::uint64_t, lst, 0x00);
    GB_FIELD(std::int32_t, lst, 0x18) = 0;
    GB_FIELD(std::uint64_t, lst, 0x10) = first;

    sub_1405e3160();
    GB_G(GlClearColorFn, 0x140df4da8)(0.0f, 0.0f, 0.0f, 1.0f);
    GlDepthMaskFn depth_mask = GB_G(GlDepthMaskFn, 0x140df4de0);
    depth_mask(1);
    GB_G(GlClearFn, 0x140df4da0)(0x4100);
    depth_mask(0);

    RawFunction fn;
    std::memset(fn.functor, 0, sizeof(fn.functor));
    fn.manager = &sub_1404b4290;
    fn.invoker = reinterpret_cast<void*>(&sub_1404b4280);
    {
        FunctionGuard313 g{&fn};
        sub_1401dce60(closure[2], closure[3], closure[4], &fn);
    }

    sub_1405e3160();
    std::int32_t** counter_slot = static_cast<std::int32_t**>(closure[5]);
    std::uint32_t err = GB_G(GlGetErrorFn, 0x140df4e28)();
    *counter_slot[0] += 1;
    if (err != 0) {
        ThrowRuntimeError313(GB_GP(const char, 0x140c65788));  // "production native nameplate world draw leaves no GL error"
    }
}

namespace {

// std::string::compare(other) == 0
inline bool StrEquals313(const RawString* s, const char* p2, std::uint64_t n2) {
    std::uint64_t n1 = s->n;
    std::uint64_t n = (n2 <= n1) ? n2 : n1;
    if (n != 0) {
        if (gb313_memcmp(s->p, p2, n) != 0) return false;
    }
    std::int64_t d = static_cast<std::int64_t>(n1 - n2);
    if (d > 0x7fffffff) return false;
    if (d < -0x80000000ll) return false;
    return static_cast<std::int32_t>(d) == 0;
}

}  // namespace

// 0x1404af320: any element equal to *a and ending with *suffix.
bool NameplateFindNameWithSuffix(const RawStrVec* vec, const RawString* a, const RawString* suffix) {
    RawString* end = vec->end;
    RawString* it = vec->begin;
    const char* ap = a->p;
    std::uint64_t an = a->n;
    for (; it != end; ++it) {
        if (StrEquals313(it, ap, an)) {
            std::uint64_t sn = suffix->n;
            std::uint64_t len = it->n;
            if (len >= sn && (sn == 0 || gb313_memcmp(it->p + len - sn, suffix->p, sn) == 0)) {
                break;
            }
        }
    }
    return end != it;
}

namespace {
struct StrDisposeGuard313 {
    RawString* s;
    bool armed;
    ~StrDisposeGuard313() {
        if (armed) sub_140acf650(s);
    }
};
struct RecordsGuard313 {
    SettingRecord* recs;
    bool armed;
    ~RecordsGuard313() {
        if (!armed) return;
        for (SettingRecord* r = recs + 6; r != recs;) {
            --r;
            sub_140acf650(&r->s);
        }
    }
};
}  // namespace

// 0x1404af7c0: dispatch an avatar settings update (name, two values) and CHECK
// that the native actor handled it.
void NameplateAvatarSettingsUpdate(void** ctx, std::uint32_t id, const char* name, std::int32_t v1,
                                   std::int32_t v2) {
    SettingRecord recs[6];
    for (SettingRecord& r : recs) {
        r.f00 = 0;
        r.s.p = r.s.buf;
        r.s.n = 0;
        std::memset(r.s.buf, 0, sizeof(r.s.buf));
        r.v28 = 0;
        r.pad2c = 0;
        r.f30 = 0;
    }
    recs[1].v28 = v1;
    recs[2].v28 = v2;
    RecordsGuard313 recs_guard{recs, true};

    std::int32_t** counter_slot = static_cast<std::int32_t**>(ctx[0]);
    void* target = ctx[1];
    void* extra = ctx[3];

    RawString str;
    str.p = str.buf;
    std::uint64_t len = gb313_strlen(name);
    std::uint64_t n = len;
    if (len > 0xf) {
        str.p = sub_140ad2550(&str, &len, 0);
        str.cap = len;
        gb313_memcpy(str.p, name, n);
    } else if (len == 1) {
        str.buf[0] = *name;
    } else if (len != 0) {
        gb313_memcpy(str.buf, name, n);
    }
    str.p[len] = '\0';
    str.n = len;
    StrDisposeGuard313 str_guard{&str, true};

    bool ok = sub_140209770(target, ctx[2], id, &str, recs, extra);
    *counter_slot[0] += 1;
    if (!ok) {
        ThrowRuntimeError313(GB_GP(const char, 0x140c657c8));  // "native actor handles the avatar settings update"
    }

    str_guard.armed = false;
    DisposeInline313(&str);
    recs_guard.armed = false;
    for (SettingRecord* r = recs + 6; r != recs;) {
        --r;
        DisposeInline313(&r->s);
    }
}

// 0x1404afae0: "OnInvis" lambda.
void* NameplateOnInvisLambda(void** closure, std::uint8_t invisible) {
    std::uint8_t* actor = static_cast<std::uint8_t*>(closure[1]);
    NameplateAvatarSettingsUpdate(static_cast<void**>(closure[0]), GB_FIELD(std::uint32_t, actor, 0x20),
                                  GB_GP(const char, 0x140c657f8), static_cast<std::int32_t>(invisible), 0);
    sub_1401b7700(closure[2], closure[3], closure[1]);

    std::uint8_t* world = static_cast<std::uint8_t*>(closure[2]);
    std::uint8_t* node = GB_FIELD(std::uint8_t*, world, 0x1b20);
    if (node != nullptr) {
        std::uint8_t* header = world + 0x1b18;
        std::uint8_t* best = header;
        std::int32_t key = GB_FIELD(std::int32_t, static_cast<std::uint8_t*>(closure[1]), 0x20);
        do {
            std::uint8_t* left = GB_FIELD(std::uint8_t*, node, 0x10);
            std::uint8_t* right = GB_FIELD(std::uint8_t*, node, 0x18);
            if (GB_FIELD(std::int32_t, node, 0x20) >= key) {
                best = node;
                node = left;
            } else {
                node = right;
            }
        } while (node != nullptr);
        if (best != header && !(key < GB_FIELD(std::int32_t, best, 0x20))) {
            return sub_140790f70(GB_FIELD(void*, best, 0x28));
        }
    }
    sub_140b99a80(GB_GP(const char, 0x140c65800));  // "map::at"
}

// ---------------------------------------------------------------------------
// std::function managers / invokers of the lambdas
// ---------------------------------------------------------------------------

// 0x1404b4240: locally stored 16-byte functor
std::int32_t LambdaManager16_b4240(void** dst, const void* src, std::int32_t op) {
    if (op == 0) {
        *dst = GB_GP(void, 0x140c67e48);
    } else if (op == 1) {
        *dst = const_cast<void*>(src);
    } else if (op == 2) {
        std::memcpy(dst, src, 16);
    }
    return 0;
}

// 0x1404b4280 / 0x1404b42c0 / 0x1404b42d0 / 0x1404b42e0 / 0x1404b42f0: empty invokers
void LambdaInvokeNop_b4280() {}
void LambdaInvokeNop_b42c0() {}
void LambdaInvokeNop_b42d0() {}
void LambdaInvokeNop_b42e0() {}
void LambdaInvokeNop_b42f0() {}

namespace {
inline std::int32_t EmptyLambdaManager(void** dst, const void* src, std::int32_t op, void* typeinfo) {
    if (op == 0) {
        *dst = typeinfo;
        return 0;
    }
    if (op == 1) *dst = const_cast<void*>(src);
    return 0;
}
}  // namespace

// 0x1404b4290: VerifyLuaNameplateNative()::{lambda()#1}::operator()::{lambda(float,float)#1}
std::int32_t LambdaManagerEmpty_b4290(void** dst, const void* src, std::int32_t op) {
    return EmptyLambdaManager(dst, src, op, GB_GP(void, 0x140c67e38));
}

// 0x1404b4300: locally stored 8-byte functor
std::int32_t LambdaManager8_b4300(void** dst, const void* src, std::int32_t op) {
    if (op == 0) {
        *dst = GB_GP(void, 0x140c67e28);
    } else if (op == 1) {
        *dst = const_cast<void*>(src);
    } else if (op == 2) {
        *dst = *static_cast<void* const*>(src);
    }
    return 0;
}

// 0x1404b4340: BindClientLuaSceneNative(...)::{lambda(ClientLuaAudioSpec const&)#1}::{lambda(std::string const&)#1}
std::int32_t LambdaManagerEmpty_b4340(void** dst, const void* src, std::int32_t op) {
    return EmptyLambdaManager(dst, src, op, GB_GP(void, 0x140c67dd8));
}
// 0x1404b4370
std::int32_t LambdaManagerEmpty_b4370(void** dst, const void* src, std::int32_t op) {
    return EmptyLambdaManager(dst, src, op, GB_GP(void, 0x140c67e08));
}
// 0x1404b43a0
std::int32_t LambdaManagerEmpty_b43a0(void** dst, const void* src, std::int32_t op) {
    return EmptyLambdaManager(dst, src, op, GB_GP(void, 0x140c67df8));
}

// 0x1404b43d0: sample predicate - result {state, 1, ..., hit}
std::int32_t LambdaSample_b43d0(void*, void*, const std::int32_t* value, std::uint8_t* out) {
    bool hit = *value == 4;
    GB_FIELD(std::int32_t, out, 0x0) = static_cast<std::int32_t>(hit) * 2;
    GB_FIELD(std::int32_t, out, 0x4) = 1;
    GB_FIELD(std::uint8_t, out, 0xc) = hit;
    return 1;
}

// 0x1404b4400
std::int32_t LambdaManagerEmpty_b4400(void** dst, const void* src, std::int32_t op) {
    return EmptyLambdaManager(dst, src, op, GB_GP(void, 0x140c67dc8));
}

// 0x1404b4430: sample predicate over captured {threshold, index, width}
std::int32_t LambdaSample_b4430(const std::int32_t* cap, const std::int32_t* pos, const std::int32_t* value,
                                std::uint8_t* out) {
    bool hit;
    std::int32_t state;
    std::int32_t v = *value;
    if (v >= cap[0]) {
        hit = true;
        state = 2;
    } else if (v != cap[1]) {
        hit = false;
        state = 0;
    } else {
        std::uint32_t w = static_cast<std::uint32_t>(cap[2]);
        std::int32_t p = *pos;
        if (!(p < static_cast<std::int32_t>(w >> 3)) && p < static_cast<std::int32_t>((w * 3u) >> 3)) {
            hit = true;
            state = 2;
        } else if (p < static_cast<std::int32_t>((w * 11u) >> 4)) {
            hit = false;
            state = 0;
        } else {
            hit = p < static_cast<std::int32_t>((w * 15u) >> 4);
            state = static_cast<std::int32_t>(hit) * 2;
        }
    }
    GB_FIELD(std::int32_t, out, 0x0) = state;
    GB_FIELD(std::int32_t, out, 0x4) = 1;
    GB_FIELD(std::uint8_t, out, 0xc) = hit;
    return 1;
}

// 0x1404b44b0: locally stored 12-byte functor
std::int32_t LambdaManager12_b44b0(void** dst, const void* src, std::int32_t op) {
    if (op == 0) {
        *dst = GB_GP(void, 0x140c67db8);
    } else if (op == 1) {
        *dst = const_cast<void*>(src);
    } else if (op == 2) {
        *dst = *static_cast<void* const*>(src);
        GB_FIELD(std::uint32_t, dst, 8) = GB_FIELD(std::uint32_t, src, 8);
    }
    return 0;
}


// ---------------------------------------------------------------------------
// Owned world-state teardown (two layouts)
// ---------------------------------------------------------------------------

namespace {

inline void DStr(std::uint8_t* base, std::uint64_t off) {
    DisposeInline313(reinterpret_cast<RawString*>(base + off));
}
inline std::uint8_t*& P(std::uint8_t* base, std::uint64_t off) { return GB_FIELD(std::uint8_t*, base, off); }

// std::map header reset: root = 0, leftmost = rightmost = header, count = 0
inline void ResetHeader(std::uint8_t* base, std::uint64_t header_off) {
    P(base, header_off + 0x08) = nullptr;
    P(base, header_off + 0x10) = base + header_off;
    P(base, header_off + 0x18) = base + header_off;
    GB_FIELD(std::uint64_t, base, header_off + 0x20) = 0;
}

// _M_erase, node size 0x190
void EraseTree190(std::uint8_t* x) {
    while (x != nullptr) {
        std::uint8_t* n = x;
        sub_1406c2580(P(x, 0x18));
        std::uint8_t* v = P(n, 0x170);
        x = P(x, 0x10);
        if (v != nullptr) sub_140af1ff0(v, static_cast<std::uint64_t>(P(n, 0x180) - v));
        sub_1402bbac0(n + 0x158);
        DStr(n, 0xf8);
        DStr(n, 0xd8);
        sub_1402bbac0(n + 0x80);
        DStr(n, 0x58);
        DStr(n, 0x38);
        sub_140af1ff0(n, 0x190);
    }
}

// _M_erase, node size 0x48
void EraseTree48(std::uint8_t* x) {
    while (x != nullptr) {
        std::uint8_t* n = x;
        sub_1406c01b0(P(x, 0x18));
        x = P(x, 0x10);
        DStr(n, 0x20);
        sub_140af1ff0(n, 0x48);
    }
}

// _M_erase, node size 0xe0
void EraseTreeE0(std::uint8_t* x) {
    while (x != nullptr) {
        std::uint8_t* n = x;
        sub_1406bfc80(P(x, 0x18));
        x = P(x, 0x10);
        DStr(n, 0x78);
        DStr(n, 0x58);
        DStr(n, 0x28);
        sub_140af1ff0(n, 0xe0);
    }
}

// _M_erase, node size 0x100 (holds a vector of 0x88-byte records with four strings)
void EraseTree100(std::uint8_t* x) {
    while (x != nullptr) {
        std::uint8_t* n = x;
        sub_1406bedb0(P(x, 0x18));
        std::uint8_t* e = P(n, 0xf0);
        std::uint8_t* b = P(n, 0xe8);
        x = P(x, 0x10);
        if (e != b) {
            do {
                DStr(b, 0x60);
                DStr(b, 0x40);
                DStr(b, 0x20);
                DStr(b, 0x00);
                b += 0x88;
            } while (e != b);
            b = P(n, 0xe8);
        }
        if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(P(n, 0xf8) - b));
        DStr(n, 0xc0);
        DStr(n, 0xa0);
        DStr(n, 0x80);
        DStr(n, 0x58);
        DStr(n, 0x38);
        sub_140af1ff0(n, 0x100);
    }
}

// 0x60-byte object: string at 0, vector of 0x68-byte records at 0x28, std::function at 0x40
void DestroyFnHolder60(std::uint8_t* p, bool inline_string) {
    using Mgr = void (*)(void*, void*, std::int32_t);
    Mgr mgr = GB_FIELD(Mgr, p, 0x50);
    if (mgr != nullptr) mgr(p + 0x40, p + 0x40, 3);
    std::uint8_t* e = P(p, 0x30);
    std::uint8_t* b = P(p, 0x28);
    if (e != b) {
        do {
            DStr(b, 0x40);
            DStr(b, 0x20);
            DStr(b, 0x00);
            b += 0x68;
        } while (e != b);
        b = P(p, 0x28);
    }
    if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(P(p, 0x38) - b));
    if (inline_string) {
        DStr(p, 0x00);
    } else {
        sub_140acf650(p);
    }
    sub_140af1ff0(p, 0x60);
}

}  // namespace

// 0x1404afb90: detach every tracked list from the renderer, clear all state
// maps, then destroy the owned state object (0x148 bytes) at owner+0x10.
void WorldStateTeardown148(std::uint8_t* owner) {
    std::uint8_t* st = P(owner, 0x10);
    std::uint8_t* it = P(st, 0x18);
    std::uint8_t* header = st + 0x08;
    GB_FIELD(std::uint8_t, st, 0x140) = 1;
    if (it != header) {
        std::uint8_t* mgr = P(st, 0xf8);
        for (;;) {
            if (mgr == nullptr) {
                do {
                    std::uint8_t* b = P(it, 0x170);
                    if (P(it, 0x178) != b) P(it, 0x178) = b;
                    it = static_cast<std::uint8_t*>(sub_140aec260(it));
                } while (it != header);
                break;
            }
            std::uint8_t* b = P(it, 0x170);
            std::uint8_t* e = P(it, 0x178);
            if (b == e) {
                it = static_cast<std::uint8_t*>(sub_140aec260(it));
                if (it == header) break;
                continue;
            }
            std::uint8_t* target = mgr;
            for (;;) {
                void* arg = P(b, 0x08);
                if (GB_FIELD(std::uint8_t, b, 0x10) != 0) {
                    try {
                        sub_140645fe0(target, it + 0x38, arg);
                    } catch (...) {
                    }
                } else {
                    sub_1406474b0(target, it + 0x38, arg);
                }
                b += 0x18;
                if (e == b) break;
                target = P(st, 0xf8);
            }
            std::uint8_t* nb = P(it, 0x170);
            if (P(it, 0x178) != nb) P(it, 0x178) = nb;
            it = static_cast<std::uint8_t*>(sub_140aec260(it));
            if (it == header) break;
            mgr = P(st, 0xf8);
        }
    }

    EraseTree190(P(st, 0x10));
    ResetHeader(st, 0x08);
    EraseTree48(P(st, 0x40));
    ResetHeader(st, 0x38);
    EraseTreeE0(P(st, 0x70));
    ResetHeader(st, 0x68);
    EraseTree100(P(st, 0xa0));
    ResetHeader(st, 0x98);
    sub_1406c2670(P(st, 0xd0));
    std::uint8_t* holder = P(st, 0xf0);
    ResetHeader(st, 0xc8);
    P(st, 0xf0) = nullptr;
    if (holder != nullptr) DestroyFnHolder60(holder, true);

    std::uint8_t* obj = P(owner, 0x10);
    GB_FIELD(std::uint64_t, st, 0x130) = 0;
    GB_FIELD(std::uint64_t, st, 0x138) = 0;
    if (obj == nullptr) return;
    if (P(obj, 0x120) != nullptr) sub_1400057b0(P(obj, 0x120));
    if (P(obj, 0x110) != nullptr) sub_1400057b0(P(obj, 0x110));
    if (P(obj, 0x100) != nullptr) sub_1400057b0(P(obj, 0x100));
    if (P(obj, 0xf0) != nullptr) DestroyFnHolder60(P(obj, 0xf0), false);
    sub_1406c2670(P(obj, 0xd0));
    EraseTree100(P(obj, 0xa0));
    EraseTreeE0(P(obj, 0x70));
    sub_1406c01b0(P(obj, 0x40));
    sub_1406c2580(P(obj, 0x10));
    sub_140af1ff0(obj, 0x148);
}

// 0x1404b0510: detach every tracked entry, then destroy the owned state
// object (0x2e0 bytes) at owner+0x10.
void WorldStateTeardown2E0(std::uint8_t* owner) {
    std::uint8_t* st = P(owner, 0x10);
    if (st == nullptr) return;
    std::uint8_t* it = P(st, 0x38);
    std::uint8_t* header = st + 0x28;
    GB_FIELD(std::uint8_t, st, 0x58) = 1;
    for (; it != header; it = static_cast<std::uint8_t*>(sub_140aec260(it))) {
        void* arg = P(it, 0x130);
        if (arg == nullptr) continue;
        void* target = P(st, 0x10);
        if (target == nullptr) continue;
        if (GB_FIELD(std::int32_t, it, 0x70) != 0) {
            sub_1406474b0(target, it + 0x50, arg);
        } else {
            try {
                sub_140645fe0(target, it + 0x50, arg);
            } catch (...) {
                continue;  // landing pad resumes at the iterator increment
            }
        }
        P(it, 0x130) = nullptr;
    }

    {
        std::uint8_t* e = P(st, 0x2a0);
        std::uint8_t* b = P(st, 0x298);
        if (e != b) {
            do {
                DStr(b, 0x20);
                DStr(b, 0x00);
                b += 0x40;
            } while (e != b);
            b = P(st, 0x298);
        }
        if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(P(st, 0x2a8) - b));
    }
    DStr(st, 0x278);
    {
        std::uint8_t* e = P(st, 0x268);
        std::uint8_t* b = P(st, 0x260);
        if (e != b) {
            do {
                DStr(b, 0x40);
                DStr(b, 0x20);
                DStr(b, 0x00);
                b += 0x70;
            } while (e != b);
            b = P(st, 0x260);
        }
        if (b != nullptr) sub_140af1ff0(b, static_cast<std::uint64_t>(P(st, 0x270) - b));
    }
    DStr(st, 0x230);
    DStr(st, 0x210);
    DStr(st, 0x1f0);
    for (std::uint8_t* x = P(st, 0x138); x != nullptr;) {
        sub_1403a2300(P(x, 0x18));
        std::uint8_t* n = x;
        x = P(x, 0x10);
        sub_140af1ff0(n, 0x28);
    }
    {
        // std::deque destructor: destroy [start, finish), free node blocks and the map
        std::uint8_t first[32];
        std::uint8_t last[32];
        std::memcpy(first, st + 0xe8, 32);
        std::memcpy(last, st + 0x108, 32);
        sub_14067f4d0(first, last);
        std::uint8_t* map = P(st, 0xd8);
        if (map != nullptr) {
            std::uint8_t** node = GB_FIELD(std::uint8_t**, st, 0x100);
            std::uint8_t** stop = GB_FIELD(std::uint8_t**, st, 0x120) + 1;
            while (node < stop) {
                std::uint8_t* blk = *node;
                ++node;
                sub_140af1ff0(blk, 0x1e0);
            }
            sub_140af1ff0(P(st, 0xd8), GB_FIELD(std::uint64_t, st, 0xe0) * 8u);
        }
    }
    for (std::uint8_t* x = P(st, 0xb8); x != nullptr;) {
        std::uint8_t* n = x;
        sub_14067e6e0(P(x, 0x18));
        x = P(x, 0x10);
        DStr(n, 0x20);
        sub_140af1ff0(n, 0x50);
    }
    for (std::uint8_t* x = P(st, 0x88); x != nullptr;) {
        std::uint8_t* n = x;
        sub_14067e3a0(P(x, 0x18));
        x = P(x, 0x10);
        sub_1403d7940(n + 0x60);
        DStr(n, 0x40);
        sub_140af1ff0(n, 0x1c0);
    }
    for (std::uint8_t* x = P(st, 0x30); x != nullptr;) {
        std::uint8_t* n = x;
        sub_14067e270(P(x, 0x18));
        x = P(x, 0x10);
        DStr(n, 0x160);
        DStr(n, 0x140);
        DStr(n, 0xf0);
        DStr(n, 0xd0);
        DStr(n, 0xb0);
        DStr(n, 0x88);
        DStr(n, 0x50);
        sub_140af1ff0(n, 0x1a8);
    }
    if (P(st, 0x18) != nullptr) sub_1400057b0(P(st, 0x18));
    if (P(st, 0x08) != nullptr) sub_1400057b0(P(st, 0x08));
    sub_140af1ff0(st, 0x2e0);
}
}  // namespace gt::avatar

// With GB_CJSON_SWAP (include/gb/libswap.h) the cJSON statics below are hooked
// to the pristine upstream cJSON 1.7.10 build (src/thirdparty_glue/
// cjson_hooks.cpp, third_party/cjson-SWAP.md); the hand translations here are
// then compiled without hooks.
#if !GB_CJSON_SWAP
GB_HOOK(0x1404aa7d0, gt::avatar::CJson_ParseString)
GB_HOOK(0x1404aad30, gt::avatar::CJson_BufferSkipWhitespace)
#endif
GB_HOOK(0x1404aad90, gt::avatar::DeleteFunctor18_aad90)
GB_HOOK(0x1404aada0, gt::avatar::DeleteFunctor18_aada0)
GB_HOOK(0x1404aadb0, gt::avatar::DeleteFunctor18_aadb0)
#if !GB_CJSON_SWAP
GB_HOOK(0x1404aadc0, gt::avatar::CJson_Ensure)
GB_HOOK(0x1404aaf40, gt::avatar::CJson_PrintStringPtr)
GB_HOOK(0x1404ab180, gt::avatar::CJson_AddItemToObject)
GB_HOOK(0x1404ab240, gt::avatar::CJson_GetObjectItem)
GB_HOOK(0x1404ab320, gt::avatar::CJson_PrintValue)
#endif
GB_HOOK(0x1404aba50, gt::avatar::NameplateCheck)
GB_HOOK(0x1404abac0, gt::avatar::NameplateCaptureFramebuffer)
GB_HOOK(0x1404abc60, gt::avatar::NameplateSumRegion)
GB_HOOK(0x1404abf40, gt::avatar::NameplateTextRecordInit)
GB_HOOK(0x1404af100, gt::avatar::NameplateClearBlack)
GB_HOOK(0x1404af140, gt::avatar::NameplateCheckCounted)
GB_HOOK(0x1404af1a0, gt::avatar::NameplateWorldDrawLambda)
GB_HOOK(0x1404af320, gt::avatar::NameplateFindNameWithSuffix)
GB_HOOK(0x1404af7c0, gt::avatar::NameplateAvatarSettingsUpdate)
GB_HOOK(0x1404afae0, gt::avatar::NameplateOnInvisLambda)
GB_HOOK(0x1404b4240, gt::avatar::LambdaManager16_b4240)
GB_HOOK(0x1404b4290, gt::avatar::LambdaManagerEmpty_b4290)
GB_HOOK(0x1404b4300, gt::avatar::LambdaManager8_b4300)
GB_HOOK(0x1404b4340, gt::avatar::LambdaManagerEmpty_b4340)
GB_HOOK(0x1404b4370, gt::avatar::LambdaManagerEmpty_b4370)
GB_HOOK(0x1404b43a0, gt::avatar::LambdaManagerEmpty_b43a0)
GB_HOOK(0x1404b43d0, gt::avatar::LambdaSample_b43d0)
GB_HOOK(0x1404b4400, gt::avatar::LambdaManagerEmpty_b4400)
GB_HOOK(0x1404b4430, gt::avatar::LambdaSample_b4430)
GB_HOOK(0x1404b44b0, gt::avatar::LambdaManager12_b44b0)
GB_HOOK(0x1404b44f0, gt::avatar::DeleteFunctor18_b44f0)
GB_HOOK(0x1404b4500, gt::avatar::DeleteFunctor18_b4500)
GB_HOOK(0x1404afb90, gt::avatar::WorldStateTeardown148)
GB_HOOK(0x1404b0510, gt::avatar::WorldStateTeardown2E0)
