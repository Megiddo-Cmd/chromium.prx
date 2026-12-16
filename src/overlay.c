#include <stdlib.h>
#include <string.h>

#include "chromium.h"
#include "overlay.h"
#include "plugin.h"

static chromium_surface_t g_surface;
static int g_visible;

int overlay_init(void)
{
    memset(&g_surface, 0, sizeof(g_surface));
    g_visible = 0;
    return chromium_surface_init(&g_surface, CHROMIUM_SCREEN_WIDTH,
                                 CHROMIUM_SCREEN_HEIGHT);
}

void overlay_shutdown(void)
{
    chromium_surface_reset(&g_surface);
    g_visible = 0;
}

void overlay_set_visible(int visible)
{
    g_visible = visible ? 1 : 0;
}

int overlay_is_visible(void)
{
    return g_visible;
}

int overlay_clear(uint16_t color)
{
    unsigned int y;
    if (!g_surface.pixels) {
        return -1;
    }
    for (y = 0; y < g_surface.height; ++y) {
        unsigned int x;
        for (x = 0; x < g_surface.width; ++x) {
            g_surface.pixels[y * g_surface.stride + x] = color;
        }
    }
    return 0;
}

chromium_surface_t *overlay_surface(void)
{
    return &g_surface;
}
