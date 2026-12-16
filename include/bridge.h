#ifndef BRIDGE_H
#define BRIDGE_H

/* On-device loopback bridge: http://127.0.0.1:8080/fetch?url=https://... */
int bridge_init(unsigned short port);
void bridge_shutdown(void);
int bridge_is_ready(void);

#endif
