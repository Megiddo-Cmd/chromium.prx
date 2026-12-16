#ifndef PLUGIN_H
#define PLUGIN_H

#define CHROMIUM_PLUGIN_NAME "chromium.prx"
#define CHROMIUM_SCREEN_WIDTH 480
#define CHROMIUM_SCREEN_HEIGHT 272

int plugin_init(void);
void plugin_shutdown(void);
int plugin_should_stop(void);
void plugin_request_stop(void);

#endif
