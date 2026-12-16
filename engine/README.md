# Lightweight engine boundary

This directory is the boundary for a real embeddable renderer; it is intentionally not a fake claim that full desktop Chromium can run on PSP-3000.

## Feasible path

A practical PSP target is a small HTML/CSS renderer plus an embeddable JavaScript runtime. NetSurf documents a Duktape-based JavaScript binding and is a realistic reference for constrained devices. litehtml is another HTML/CSS2/CSS3 renderer candidate, but it does not provide a browser JavaScript runtime by itself. Either candidate needs an Allegrex/MIPS port, PSP font/image/network adapters, and a measured memory budget before being vendored.

The first compatibility target is UTF-8 and Japanese text, HTML5 structural elements, CSS2.1 plus a measured CSS3 subset, and ES5/selected ES2015 JavaScript. TypeScript must be transpiled before deployment. React cannot run unchanged until the runtime supports the required JavaScript and DOM APIs; the realistic first target is static/server-rendered React output or a small precompiled bundle with a compatibility shim.

## Chromium provenance rule

Any imported Chromium, Blink, Skia, V8, Duktape, NetSurf, or litehtml code must retain its upstream license and be recorded in `third_party/NOTICE`. The PSP port must not be called Chromium until a reproducible PSP build and hardware test exist.
