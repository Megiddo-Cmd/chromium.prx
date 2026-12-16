#include <assert.h>
#include <string.h>

#include "text.h"

int main(void)
{
    const char *sample = "A日本語한국어中文";
    size_t offset = 0;
    uint32_t codepoint = 0;
    int consumed;

    consumed = chromium_utf8_next(sample, strlen(sample), offset, &codepoint);
    assert(consumed == 1 && codepoint == 'A');
    offset += (size_t)consumed;
    consumed = chromium_utf8_next(sample, strlen(sample), offset, &codepoint);
    assert(consumed == 3 && chromium_text_class(codepoint) == CHROMIUM_TEXT_CJK);
    offset += (size_t)consumed;
    consumed = chromium_utf8_next(sample, strlen(sample), offset, &codepoint);
    assert(consumed == 3 && chromium_text_class(codepoint) == CHROMIUM_TEXT_CJK);
    offset += (size_t)consumed;
    consumed = chromium_utf8_next(sample, strlen(sample), offset, &codepoint);
    assert(consumed == 3 && chromium_text_class(codepoint) == CHROMIUM_TEXT_CJK);
    offset += (size_t)consumed;
    consumed = chromium_utf8_next(sample, strlen(sample), offset, &codepoint);
    assert(consumed == 3 && chromium_text_class(codepoint) == CHROMIUM_TEXT_CJK);
    assert(chromium_utf8_next("\xc0\xaf", 2, 0, &codepoint) < 0);
    return 0;
}
