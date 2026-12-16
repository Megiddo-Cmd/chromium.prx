#include <pspdebug.h>
#include <pspkernel.h>

#include "bridge.h"
#include "browser.h"
#include "chromium.h"
#include "input.h"
#include "overlay.h"
#include "plugin.h"

static volatile int g_stop_requested;
static int g_initialized;
static int g_modules_started;

int plugin_init(void)
{
    g_stop_requested = 0;
    g_modules_started = 1;
    pspDebugScreenPrintf("[%s] init\\n", CHROMIUM_PLUGIN_NAME);

    if (browser_detect_init() < 0 || overlay_init() < 0 ||
        compositor_init() < 0 || input_init() < 0 || chromium_init() < 0) {
        pspDebugScreenPrintf("[%s] init failed\\n", CHROMIUM_PLUGIN_NAME);
        plugin_shutdown();
        return -1;
    }

    if (bridge_init(8080) < 0) {
        /* Networking may be unavailable in VSH; keep the overlay usable. */
        pspDebugScreenPrintf("[%s] local bridge unavailable\\n",
                             CHROMIUM_PLUGIN_NAME);
    }

    g_initialized = 1;
    pspDebugScreenPrintf("[%s] ready (Phase 1)\\n", CHROMIUM_PLUGIN_NAME);
    return 0;
}

void plugin_shutdown(void)
{
    if (!g_modules_started) {
        return;
    }
    input_shutdown();
    bridge_shutdown();
    compositor_shutdown();
    overlay_shutdown();
    browser_detect_shutdown();
    chromium_shutdown();
    g_initialized = 0;
    g_modules_started = 0;
    pspDebugScreenPrintf("[%s] stopped\\n", CHROMIUM_PLUGIN_NAME);
}

int plugin_should_stop(void)
{
    if (g_stop_requested) {
        return 1;
    }

    input_poll();
    (void)browser_detect_poll();
    return 0;
}

void plugin_request_stop(void)
{
    g_stop_requested = 1;
}
