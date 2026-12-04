# Browser demo

Install Emscripten, Node.js and Python 3. Run from the repository root:

~~~sh
bash integrations/wasm/build-demo.sh
python3 -m http.server 8000 --directory build-wasm
~~~

The script compiles calendar.mjs and calendar.wasm, copies the static page and
runs Node smoke and model tests. Open http://localhost:8000, not a file URL.
Choose year, month and week start, then select a date to inspect ISO week and
JDN. Export an all-day ICS event using a title, date, duration and stable
unique UID. No event data leaves the browser.

The CI wasm-demo job uploads betacal-wasm-demo. Native ZIP packages are
separate per-platform artifacts, retained for 30 days. Extract the demo and
serve the static files with application/wasm for the WASM module. GitHub Pages
can host these files, but is not enabled or deployed by this change.

Node tests exercise the actual WASM module and the shared calendar model.
Browser DOM rendering, print layout and third-party calendar import behavior
require additional testing. These are CI artifacts, not a published release.
