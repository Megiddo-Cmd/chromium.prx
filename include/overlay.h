#ifndef OVERLAY_H
#define OVERLAY_H

#include "chromium.h"

int overlay_init(void);
void overlay_shutdown(void);
void overlay_set_visible(int visible);
int overlay_is_visible(void);
int overlay_clear(uint16_t color);
chromium_surface_t *overlay_surface(void);

int compositor_init(void);
void compositor_shutdown(void);
int compositor_present(const chromium_surface_t *surface);

#endif
