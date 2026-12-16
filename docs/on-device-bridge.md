# On-device HTTPS → HTTP bridge

The bridge is part of `chromium.prx` and runs on the PSP itself. It does not use a PC, router, cloud proxy, or remote relay.

The bridge listens on `127.0.0.1:8080` only. The renderer can request an HTTPS page through:

```text
http://127.0.0.1:8080/fetch?url=https%3A%2F%2Fexample.com%2F
```

The PRX accepts that local HTTP request, uses the PSP's own `sceHttp`/SSL stack to fetch the remote HTTPS URL, and streams the response back over the loopback socket as HTTP. This is a transport adapter for the on-device renderer, not a way to make the PSP's old NetFront engine understand modern HTTPS.

## Important current limitations

The first implementation supports GET requests only, uses a conservative fixed buffer, returns a generic content type, and does not yet forward cookies, redirects, POST bodies, compression negotiation, or response status codes. Certificate validation behavior depends on the PSP SDK/runtime and must be verified on hardware before handling credentials. The loopback-only binding is intentional: changing it to a LAN listener would expose an open proxy and is not part of this request.

Because this is HTTPS-to-HTTP even on the same device, the clear-text side must remain loopback-only. The bridge must never be bound to `0.0.0.0` without a separate authentication and allowlist design.
