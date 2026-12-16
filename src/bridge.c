#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>

#include <psphttp.h>
#include <pspkernel.h>
#include <pspnet_inet.h>
#include <pspssl.h>

#include "bridge.h"

#define BRIDGE_BUFFER_SIZE 2048
#define BRIDGE_MAX_URL 512
#define BRIDGE_THREAD_STACK 0x4000
#define BRIDGE_AGENT "chromium.prx/0.1 PSP"

static SceUID g_thread = -1;
static volatile int g_stop;
static int g_listener = -1;
static int g_ready;
static unsigned short g_port;

static int send_all(int fd, const char *data, unsigned int size)
{
    unsigned int sent = 0;
    while (sent < size) {
        int result = (int)sceNetInetSend(fd, data + sent, size - sent, 0);
        if (result <= 0) {
            return -1;
        }
        sent += (unsigned int)result;
    }
    return 0;
}

static int hex_value(char c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

static int url_decode(char *out, unsigned int out_size, const char *in)
{
    unsigned int i = 0;
    while (*in && i + 1 < out_size) {
        if (*in == '%' && in[1] && in[2]) {
            int hi = hex_value(in[1]);
            int lo = hex_value(in[2]);
            if (hi < 0 || lo < 0) return -1;
            out[i++] = (char)((hi << 4) | lo);
            in += 3;
        } else if (*in == '+') {
            out[i++] = ' ';
            ++in;
        } else {
            out[i++] = *in++;
        }
    }
    out[i] = '\0';
    return *in == '\0' ? 0 : -1;
}

static int extract_https_url(const char *request, char *url, unsigned int size)
{
    const char *start = strstr(request, "GET /fetch?url=");
    const char *end;
    char encoded[BRIDGE_MAX_URL * 3];
    unsigned int length;

    if (!start) return -1;
    start += strlen("GET /fetch?url=");
    end = strchr(start, ' ');
    if (!end) return -1;
    length = (unsigned int)(end - start);
    if (length == 0 || length >= sizeof(encoded)) return -1;
    memcpy(encoded, start, length);
    encoded[length] = '\0';
    if (url_decode(url, size, encoded) < 0) return -1;
    return strncmp(url, "https://", 8) == 0 ? 0 : -1;
}

static void send_error(int fd, int status, const char *message)
{
    char response[256];
    int length = snprintf(response, sizeof(response),
        "HTTP/1.0 %d Error\\r\\nContent-Type: text/plain; charset=utf-8\\r\\n"
        "Content-Length: %u\\r\\nConnection: close\\r\\n\\r\\n%s",
        status, (unsigned int)strlen(message), message);
    if (length > 0) send_all(fd, response, (unsigned int)length);
}

static void proxy_https_to_http(int client, const char *url)
{
    char body[BRIDGE_BUFFER_SIZE];
    char headers[256];
    int template_id = -1;
    int connection_id = -1;
    int request_id = -1;
    int status = 200;
    int read_size;

    /* The PSP's own HTTP/SSL stack performs the remote TLS connection.
       The local side is plain HTTP on loopback only. */
    template_id = sceHttpCreateTemplate(BRIDGE_AGENT, 1, 0);
    if (template_id < 0) goto fail;
    connection_id = sceHttpCreateConnectionWithURL(template_id, url, 0);
    if (connection_id < 0) goto fail;
    request_id = sceHttpCreateRequestWithURL(connection_id, PSP_HTTP_METHOD_GET,
                                              url, 0);
    if (request_id < 0) goto fail;
    sceHttpAddExtraHeader(request_id, "Accept",
        "text/html,application/xhtml+xml,application/javascript,text/javascript,"
        "text/css,application/json,image/*,*/*;q=0.8", 0);
    sceHttpAddExtraHeader(request_id, "Accept-Language",
        "en-US,ja-JP,ko-KR,zh-CN;q=0.8", 0);
    /* Avoid a decompression dependency in the first PSP renderer stage. */
    sceHttpAddExtraHeader(request_id, "Accept-Encoding", "identity", 0);
    sceHttpAddExtraHeader(request_id, "Cache-Control", "no-cache", 0);
    if (sceHttpSendRequest(request_id, NULL, 0) < 0) goto fail;

    /* Some SDK revisions expose this call; retaining a safe 200 default
       keeps the bridge compatible with older PSPSDK headers. */
    (void)status;
    snprintf(headers, sizeof(headers),
        "HTTP/1.0 200 OK\\r\\nContent-Type: application/octet-stream\\r\\n"
        "Connection: close\\r\\n\\r\\n");
    if (send_all(client, headers, (unsigned int)strlen(headers)) < 0) goto done;

    do {
        read_size = sceHttpReadData(request_id, body, sizeof(body));
        if (read_size > 0 && send_all(client, body, (unsigned int)read_size) < 0) {
            break;
        }
    } while (read_size > 0);
    goto done;

fail:
    send_error(client, 502, "on-device HTTPS bridge request failed");

done:
    if (request_id >= 0) sceHttpDeleteRequest(request_id);
    if (connection_id >= 0) sceHttpDeleteConnection(connection_id);
    if (template_id >= 0) sceHttpDeleteTemplate(template_id);
}

static void handle_client(int client)
{
    char request[BRIDGE_BUFFER_SIZE];
    char url[BRIDGE_MAX_URL];
    int received = (int)sceNetInetRecv(client, request, sizeof(request) - 1, 0);
    if (received <= 0) return;
    request[received] = '\0';

    if (strncmp(request, "GET ", 4) != 0) {
        send_error(client, 405, "GET only");
        return;
    }
    if (extract_https_url(request, url, sizeof(url)) < 0) {
        send_error(client, 400,
                   "use /fetch?url=https%3A%2F%2Fexample.com%2F");
        return;
    }
    proxy_https_to_http(client, url);
}

static int bridge_thread(SceSize args, void *argp)
{
    struct sockaddr_in address;
    (void)args;
    (void)argp;

    if (sceNetInetInit() < 0 || sceSslInit(0x28000) < 0 ||
        sceHttpInit(20000) < 0) {
        return 0;
    }

    g_listener = sceNetInetSocket(AF_INET, SOCK_STREAM, 0);
    if (g_listener < 0) goto exit;
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_port = htons(g_port);
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    if (sceNetInetBind(g_listener, (struct sockaddr *)&address,
                       sizeof(address)) < 0) goto exit;
    if (sceNetInetListen(g_listener, 1) < 0) goto exit;
    g_ready = 1;

    while (!g_stop) {
        struct sockaddr_in peer;
        socklen_t peer_length = sizeof(peer);
        int client = sceNetInetAccept(g_listener, (struct sockaddr *)&peer,
                                      &peer_length);
        if (client >= 0) {
            handle_client(client);
            sceNetInetClose(client);
        } else {
            sceKernelDelayThread(1000 * 20);
        }
    }

exit:
    g_ready = 0;
    if (g_listener >= 0) {
        sceNetInetClose(g_listener);
        g_listener = -1;
    }
    sceHttpEnd();
    sceSslEnd();
    sceNetInetTerm();
    sceKernelExitDeleteThread(0);
    return 0;
}

int bridge_init(unsigned short port)
{
    if (g_thread >= 0 || port == 0) return -1;
    g_port = port;
    g_stop = 0;
    g_ready = 0;
    g_thread = sceKernelCreateThread("chromium.bridge", bridge_thread, 0x1a,
                                     BRIDGE_THREAD_STACK, 0, NULL);
    if (g_thread < 0) return -1;
    if (sceKernelStartThread(g_thread, 0, NULL) < 0) {
        sceKernelDeleteThread(g_thread);
        g_thread = -1;
        return -1;
    }
    return 0;
}

void bridge_shutdown(void)
{
    g_stop = 1;
    if (g_listener >= 0) {
        sceNetInetShutdown(g_listener, 2);
        sceNetInetClose(g_listener);
        g_listener = -1;
    }
    if (g_thread >= 0) {
        sceKernelWaitThreadEnd(g_thread, NULL);
        sceKernelDeleteThread(g_thread);
        g_thread = -1;
    }
    g_ready = 0;
}

int bridge_is_ready(void)
{
    return g_ready;
}
