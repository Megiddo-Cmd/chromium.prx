#include "chromium.h"

static int g_initialized;

int chromium_init(void)
{
    g_initialized = 1;
    return 0;
}

void chromium_shutdown(void)
{
    g_initialized = 0;
}
