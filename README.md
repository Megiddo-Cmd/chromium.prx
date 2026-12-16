
## On-device local bridge

The HTTPS bridge is implemented **inside the PSP PRX itself**, not on a PC, router, cloud service, or remote proxy. It binds to `127.0.0.1:8080` and exposes `/fetch?url=https%3A%2F%2F...`. The PRX uses the PSP HTTP/SSL stack for the upstream request and returns the result over local HTTP to the renderer. See [on-device bridge](docs/on-device-bridge.md).

## Web compatibility target

The compatibility plan is deliberately layered. Internal text is UTF-8 with Japanese fallback. The first renderer target is HTML5 structural markup, HTML4-era layout, CSS2.1 plus a measured CSS3 subset, and a small embeddable JavaScript runtime. TypeScript is transpiled before deployment. React is targeted first through static/server-rendered output or a precompiled bundle; full client-side React requires a working DOM, event loop, ES compatibility, and enough memory, so it is not claimed as complete yet. The engine boundary and licensing rules are in [engine/README.md](engine/README.md).

CJK/English text is now the first implementation target: the text layer decodes UTF-8 and classifies Latin, Japanese, Korean, and Chinese code-point ranges, with a configurable font-fallback order in `config/fonts.ini`. Run the host-side text check with `make -C tests test`.
