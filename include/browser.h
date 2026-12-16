#ifndef BROWSER_H
#define BROWSER_H

typedef enum {
    BROWSER_UNKNOWN = 0,
    BROWSER_INACTIVE,
    BROWSER_ACTIVE
} browser_state_t;

int browser_detect_init(void);
void browser_detect_shutdown(void);
browser_state_t browser_detect_poll(void);
const char *browser_state_name(browser_state_t state);

#endif
