#include <pspkernel.h>
#include <pspdebug.h>
#include <string.h>

#include "plugin.h"

PSP_MODULE_INFO("chromium.prx", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(PSP_THREAD_ATTR_VSH);

static SceUID g_thread = -1;

static int chromium_thread(SceSize args, void *argp)
{
    (void)args;
    (void)argp;

    if (plugin_init() < 0) {
        sceKernelExitDeleteThread(0);
        return 0;
    }

    while (!plugin_should_stop()) {
        sceKernelDelayThread(1000 * 20);
    }

    plugin_shutdown();
    sceKernelExitDeleteThread(0);
    return 0;
}

int module_start(SceSize args, void *argp)
{
    (void)args;
    (void)argp;

    pspDebugScreenInit();
    g_thread = sceKernelCreateThread("chromium.prx.worker", chromium_thread,
                                     0x18, 0x4000, 0, NULL);
    if (g_thread < 0) {
        return g_thread;
    }
    return sceKernelStartThread(g_thread, 0, NULL);
}

int module_stop(SceSize args, void *argp)
{
    (void)args;
    (void)argp;

    plugin_request_stop();
    if (g_thread >= 0) {
        sceKernelWaitThreadEnd(g_thread, NULL);
        sceKernelDeleteThread(g_thread);
        g_thread = -1;
    }
    return 0;
}
