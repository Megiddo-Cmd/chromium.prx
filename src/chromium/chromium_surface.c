#include <string.h>

#include "chromium.h"

int chromium_surface_init(chromium_surface_t *surface, unsigned int width,
                          unsigned int height)
{
    size_t bytes;
    if (!surface || width == 0 || height == 0) {
        return -1;
    }

    memset(surface, 0, sizeof(*surface));
    bytes = (size_t)width * (size_t)height * sizeof(uint16_t);
    surface->pixels = (uint16_t *)chromium_memory_alloc(bytes);
    if (!surface->pixels) {
        return -1;
    }
    memset(surface->pixels, 0, bytes);
    surface->width = width;
    surface->height = height;
    surface->stride = width;
    return 0;
}

void chromium_surface_reset(chromium_surface_t *surface)
{
    if (!surface) {
        return;
    }
    chromium_memory_free(surface->pixels);
    memset(surface, 0, sizeof(*surface));
}
