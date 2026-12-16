#include "text.h"

static int continuation(unsigned char value)
{
    return (value & 0xc0) == 0x80;
}

int chromium_utf8_next(const char *text, size_t length, size_t offset,
                       uint32_t *codepoint)
{
    const unsigned char *bytes = (const unsigned char *)text;
    unsigned char first;
    uint32_t value;

    if (!text || !codepoint || offset >= length) return 0;
    first = bytes[offset];
    if (first < 0x80) {
        *codepoint = first;
        return 1;
    }
    if (first >= 0xc2 && first <= 0xdf && offset + 1 < length &&
        continuation(bytes[offset + 1])) {
        *codepoint = ((uint32_t)(first & 0x1f) << 6) |
                     (bytes[offset + 1] & 0x3f);
        return 2;
    }
    if (first >= 0xe0 && first <= 0xef && offset + 2 < length &&
        continuation(bytes[offset + 1]) && continuation(bytes[offset + 2])) {
        value = ((uint32_t)(first & 0x0f) << 12) |
                ((uint32_t)(bytes[offset + 1] & 0x3f) << 6) |
                (bytes[offset + 2] & 0x3f);
        if (value >= 0x800 && !(value >= 0xd800 && value <= 0xdfff)) {
            *codepoint = value;
            return 3;
        }
    }
    if (first >= 0xf0 && first <= 0xf4 && offset + 3 < length &&
        continuation(bytes[offset + 1]) && continuation(bytes[offset + 2]) &&
        continuation(bytes[offset + 3])) {
        value = ((uint32_t)(first & 0x07) << 18) |
                ((uint32_t)(bytes[offset + 1] & 0x3f) << 12) |
                ((uint32_t)(bytes[offset + 2] & 0x3f) << 6) |
                (bytes[offset + 3] & 0x3f);
        if (value >= 0x10000 && value <= 0x10ffff) {
            *codepoint = value;
            return 4;
        }
    }
    return -1;
}

chromium_text_class_t chromium_text_class(uint32_t codepoint)
{
    /* Latin, punctuation, symbols, and ASCII controls use the Latin role. */
    if (codepoint <= 0x024f || (codepoint >= 0x1e00 && codepoint <= 0x1eff)) {
        return CHROMIUM_TEXT_LATIN;
    }
    /* Hiragana, Katakana, Hangul, and common/unified CJK ideographs. */
    if ((codepoint >= 0x3000 && codepoint <= 0x30ff) ||
        (codepoint >= 0x3400 && codepoint <= 0x4dbf) ||
        (codepoint >= 0x4e00 && codepoint <= 0x9fff) ||
        (codepoint >= 0xac00 && codepoint <= 0xd7af) ||
        (codepoint >= 0xf900 && codepoint <= 0xfaff)) {
        return CHROMIUM_TEXT_CJK;
    }
    return CHROMIUM_TEXT_LATIN;
}

const char *chromium_text_font_role(uint32_t codepoint)
{
    return chromium_text_class(codepoint) == CHROMIUM_TEXT_CJK
        ? "cjk-fallback" : "latin-primary";
}
