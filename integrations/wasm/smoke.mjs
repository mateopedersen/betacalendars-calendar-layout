import createCalendar from "./calendar.mjs";
const calendar = await createCalendar();
if (calendar._betacal_iso_week_code(2027, 1, 1) !== 2026535) throw new Error("ISO week mismatch");
if (calendar._betacal_jdn(2000, 1, 1) !== 2451545) throw new Error("JDN mismatch");
if (calendar._betacal_add_days(2024, 2, 29, 1) !== 20240301) throw new Error("Date mismatch");
if (calendar._betacal_month_rows(2027, 1, 6) !== 6) throw new Error("Grid mismatch");
if (calendar._betacal_jdn(1900, 2, 29) !== -1) throw new Error("Invalid input accepted");
console.log("WebAssembly smoke checks passed");
