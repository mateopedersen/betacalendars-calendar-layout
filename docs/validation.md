# Validation guide

## Quick start

Install a C++17 compiler, CMake 3.20 or later, Ninja, and optionally Python 3.

~~~sh
cmake --preset dev
cmake --build --preset dev
ctest --preset dev
~~~

The release preset is optimized and enables benchmarks. Existing manual
CMake configuration remains supported without Ninja.

## Independent date oracle

When Python 3 is detected and tools/tests are enabled, the
independent-calendar-oracle test compares native output to Python's
standard-library datetime and calendar implementations. The native probe
emits a complete 400-year Gregorian cycle (2000–2399), plus every date in
years 1, 100, 400, 1582, 1900 and 9999. It checks day index, weekday,
ISO week-year/date, inverse conversions and JDN using the ordinal-based
noon convention. The test also inspects all cells of 98 CLI month grids:
seven boundary/leap-year months, seven week origins, and two grid modes.

These tests complement the native exhaustive topology checks and WASM
smoke tests. They do not claim validation of all historical civil calendar
adoption rules, time zones or national holidays.

## Geometry and packages

Native regression tests check invalid page geometry, non-finite cell
areas, invalid orientations and year boundaries. The portable archive
check extracts the CPack ZIP and executes the shipped CLI, verifies
headers and license, then records SHA-256. Browser layout and third-party
calendar imports remain separate from these checks.
