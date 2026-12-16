#include <pspctrl.h>

#include "input.h"

static SceCtrlData g_pad;
static int g_ready;

int input_init(void)
{
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);
    g_ready = 1;
    return 0;
}

void input_shutdown(void)
{
    g_ready = 0;
}

void input_poll(void)
{
    if (g_ready) {
        sceCtrlReadBufferPositive(&g_pad, 1);
        /* TODO(phase-5): map browser navigation events. */
    }
}
