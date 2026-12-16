# React compatibility

React sites normally deliver an HTML shell and then create the visible page in JavaScript. The local HTTPS bridge is necessary for transport, but it is not sufficient for React: the PSP must also execute JavaScript and provide a DOM, timers, Promise/fetch, events, and resource loading.

The project now has an explicit React compatibility profile and request negotiation. The first target is a transpiled React 17/18-style bundle using `createElement`/`createRoot`, basic DOM mutation, events, text content, attributes, Promise/fetch, and ES2015 syntax. TypeScript and JSX must be transpiled to an ES2015 IIFE before deployment; raw TypeScript, JSX, ESM imports, and modern code-splitting are not first targets.

The profile is a contract for the next runtime port, not a claim that the complete React DOM is already running. Until the JavaScript engine and DOM adapter are linked, a React page can be downloaded but may remain an empty shell. The intended order is:

1. Fetch HTML, JavaScript, CSS, JSON, and image resources through the PSP loopback bridge.
2. Add a small JavaScript engine adapter (QuickJS or Duktape build selected after PSPDEV compilation).
3. Implement the DOM subset described in `config/react.ini`.
4. Add timers, Promise/fetch, event dispatch, and same-origin resource loading.
5. Run a local React fixture on PSP hardware and expand compatibility from measured failures.
