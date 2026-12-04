#!/usr/bin/env bash
set -euo pipefail
root="$(cd "$(dirname "$0")/../.." && pwd)"
out="$root/build-wasm"
mkdir -p "$out"
em++ -std=c++17 -O2 -I"$root/include" "$root/integrations/wasm/calendar_api.cpp" \
  --no-entry -sMODULARIZE=1 -sEXPORT_ES6=1 -sENVIRONMENT=web,node \
  -sEXPORTED_FUNCTIONS='["_betacal_jdn","_betacal_iso_week_code","_betacal_add_days","_betacal_month_rows","_betacal_event_ics"]' \
  -sEXPORTED_RUNTIME_METHODS='["ccall"]' -o "$out/calendar.mjs"
cp "$root/integrations/wasm/smoke.mjs" "$out/smoke.mjs"
cp "$root"/demo/{index.html,app.mjs,style.css,calendar-model.mjs} "$out/"
cp "$root/LICENSE" "$out/LICENSE"
node "$out/smoke.mjs"
node "$root/tests/test_demo.mjs" "$out/calendar.mjs"
