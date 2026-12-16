#include <stdlib.h>

#include "chromium.h"

void *chromium_memory_alloc(size_t size)
{
    return malloc(size);
}

void chromium_memory_free(void *ptr)
{
    free(ptr);
}
