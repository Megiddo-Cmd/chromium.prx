#include "chromium.h"
#include "react_compat.h"

static int g_initialized;

int chromium_init(void)
{
    react_compat_profile_t profile;
    if (react_compat_init(&profile) < 0) {
        return -1;
    }
    g_initialized = 1;
    return 0;
}

void chromium_shutdown(void)
{
    react_compat_shutdown();
    g_initialized = 0;
}
