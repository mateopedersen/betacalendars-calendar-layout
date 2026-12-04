# Integration and localized rendering

## CLI consumers

Build with BETACALENDARS_BUILD_TOOLS=ON or install betacal. Python and Node
examples call it without a shell and validate JSON responses.

~~~sh
python3 integrations/python/calendar_example.py ./build/betacal
node integrations/node/calendar_example.mjs ./build/betacal
~~~

On Windows pass betacal.exe. These are CLI consumers, not native Python
bindings or an npm package. CTest runs them when interpreters are installed.

## WebAssembly

To compile the scalar C ABI with an installed Emscripten SDK:

~~~sh
bash integrations/wasm/build-demo.sh
~~~

All arguments are signed 32-bit integers. Return -1 means invalid or
out-of-range input. ISO week codes encode year * 1000 + week * 10 + weekday;
date codes encode year * 10000 + month * 100 + day. Month rows accept
Monday=0 through Sunday=6. The event export accepts UTF-8 strings and returns a borrowed pointer; ccall copies the result.
The generated module and WASM file are build artifacts; serve them together
over HTTP(S) for browser applications. No published npm or WASM package
is implied. See [browser demo](browser-demo.md) for build, preview and validation scope.

## Localized output

~~~cpp
#include <betacalendars/render.hpp>
using namespace betacalendars::calendar_layout;
render_options opt;
opt.language="lt";
opt.start=week_start::monday;
auto html=render_month_html(2027,2,opt);
auto svg=render_month_svg(2027,2,opt);
~~~

Exact language codes: en, de, fr, es, tr, fi, lt, lv, sl, it, pt, nl.
UTF-8 labels use Latin digits and left-to-right tables, not full CLDR
or RTL support. Week origin and spillover behavior are explicit.
Invalid languages, dates and too-small page geometry return no value.
HTML uses semantic table headings and date markup; browser-specific print
pagination and fonts may differ. SVG uses millimeter dimensions and
independent margins. Neither format requires scripts or external resources.
