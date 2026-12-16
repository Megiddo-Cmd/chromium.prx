#include <string.h>

#include "react_compat.h"

static react_compat_profile_t g_profile;

int react_compat_init(react_compat_profile_t *profile)
{
    if (!profile) return -1;
    memset(profile, 0, sizeof(*profile));
    profile->enabled = 1;
    /* First target: transpiled React bundles with a small DOM surface. */
    profile->dom_level = 1;
    profile->es_level = 2015;
    profile->fetch_enabled = 1;
    profile->jsx_runtime = 1;
    g_profile = *profile;
    return 0;
}

void react_compat_shutdown(void)
{
    memset(&g_profile, 0, sizeof(g_profile));
}

const react_compat_profile_t *react_compat_profile(void)
{
    return &g_profile;
}
