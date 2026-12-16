#ifndef CHROMIUM_H
#define CHROMIUM_H

#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint16_t *pixels;
    unsigned int width;
    unsigned int height;
    unsigned int stride;
} chromium_surface_t;

int chromium_init(void);
void chromium_shutdown(void);
void *chromium_memory_alloc(size_t size);
void chromium_memory_free(void *ptr);
int chromium_surface_init(chromium_surface_t *surface, unsigned int width, unsigned int height);
void chromium_surface_reset(chromium_surface_t *surface);

#endif
