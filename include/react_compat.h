#ifndef REACT_COMPAT_H
#define REACT_COMPAT_H

/* React compatibility is intentionally explicit: the PSP renderer must
   provide DOM, timers, fetch, events, and an ES-compatible JS runtime. */
typedef struct {
    int enabled;
    int dom_level;
    int es_level;
    int fetch_enabled;
    int jsx_runtime;
} react_compat_profile_t;

int react_compat_init(react_compat_profile_t *profile);
void react_compat_shutdown(void);
const react_compat_profile_t *react_compat_profile(void);

#endif
