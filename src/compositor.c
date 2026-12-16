#include "overlay.h"

static int g_ready;

int compositor_init(void)
{
    g_ready = 1;
    return 0;
}

void compositor_shutdown(void)
{
    g_ready = 0;
}

int compositor_present(const chromium_surface_t *surface)
{
    if (!g_ready || !surface || !surface->pixels) {
        return -1;
    }

    /* Phase 1: surface validation only. Actual GU framebuffer composition
       will be added after hardware timing and ownership are measured. */
    return 0;
}
