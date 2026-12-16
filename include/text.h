#ifndef CHROMIUM_TEXT_H
#define CHROMIUM_TEXT_H

#include <stddef.h>
#include <stdint.h>

typedef enum {
    CHROMIUM_TEXT_INVALID = 0,
    CHROMIUM_TEXT_LATIN,
    CHROMIUM_TEXT_CJK
} chromium_text_class_t;

/* Decodes one UTF-8 scalar. Returns consumed bytes, 0 at end, -1 on invalid. */
int chromium_utf8_next(const char *text, size_t length, size_t offset,
                       uint32_t *codepoint);
chromium_text_class_t chromium_text_class(uint32_t codepoint);
const char *chromium_text_font_role(uint32_t codepoint);

#endif
