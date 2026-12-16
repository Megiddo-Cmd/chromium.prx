#include "browser.h"

static browser_state_t g_state = BROWSER_UNKNOWN;

int browser_detect_init(void)
{
    /* Deliberately conservative until a reversible PSP-side signal is found. */
    g_state = BROWSER_UNKNOWN;
    return 0;
}

void browser_detect_shutdown(void)
{
    g_state = BROWSER_UNKNOWN;
}

browser_state_t browser_detect_poll(void)
{
    /* TODO(phase-2): replace with an evidence-based browser process signal. */
    return g_state;
}

const char *browser_state_name(browser_state_t state)
{
    switch (state) {
    case BROWSER_INACTIVE: return "inactive";
    case BROWSER_ACTIVE: return "active";
    default: return "unknown";
    }
}
