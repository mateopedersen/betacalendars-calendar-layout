import assert from "node:assert/strict";
import { readFile } from "node:fs/promises";
import createCalendar from "./calendar.mjs";
const calendar = await createCalendar({ wasmBinary: await readFile(new URL("./calendar.wasm", import.meta.url)) });
assert.equal(calendar._betacal_iso_week_code(2027, 1, 1), 2026535);
assert.equal(calendar._betacal_jdn(2000, 1, 1), 2451545);
assert.equal(calendar._betacal_add_days(2024, 2, 29, 1), 20240301);
assert.equal(calendar._betacal_month_rows(2027, 1, 6), 6);
assert.equal(calendar._betacal_jdn(1900, 2, 29), -1);
const types = ["number","number","number","number","string","string","number","number","number","number","number","number"];
const ics = calendar.ccall("betacal_event_ics", "string", types,
  [2027,1,31,2,"test@example.org","Review, plan",2026,12,4,12,0,0]);
assert.ok(ics.includes("DTEND;VALUE=DATE:20270202\r\n"));
assert.ok(ics.includes("SUMMARY:Review\\, plan\r\n"));
assert.ok(!calendar.ccall("betacal_event_ics", "string", types,
  [2027,2,29,1,"test@example.org","Review",2026,12,4,12,0,0]));
console.log("WebAssembly date and ICS smoke checks passed");
