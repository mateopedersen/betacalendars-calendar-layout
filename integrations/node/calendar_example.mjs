import { execFileSync } from "node:child_process";
import assert from "node:assert/strict";

const binary = process.argv[2] ?? "betacal";
const data = JSON.parse(execFileSync(binary, [
  "julian", "--year", "2027", "--month", "1", "--day", "1", "--format", "json"
], { encoding: "utf8", timeout: 10000, maxBuffer: 1024 * 1024 }));
assert.deepEqual(data, { gregorian: "2027-01-01", julian: "2026-12-19", jdn: 2461407 });
console.log(JSON.stringify(data));
