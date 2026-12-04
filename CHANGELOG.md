# Changelog

## 0.3.0 — unreleased

- Preserve full version strings when passing CMake arguments through Windows PowerShell; reject malformed expected versions early.

- Normalize platform-specific command output in portable archive verification and report exit status and raw stdout on failure.

- Add independent Python date and grid oracle tests, including a complete 400-year Gregorian cycle and extreme civil-year boundaries.
- Reject invalid page orientation and unrepresentable cell areas; add geometry regression cases.
- Add developer CMake presets and a validation guide.

- Add API reference, opt-in native benchmark and CI benchmark smoke checks.
- Verify executable behavior from extracted portable archives and publish SHA-256 checksums with CI artifacts.

- Add WebAssembly browser demo and C++-backed ICS export, with Node model and WASM smoke tests.
- Upload platform ZIP packages and static demo as CI artifacts.

- Expose bounded recurrence and all-day ICS export through the CLI, with strict date and UTC timestamp parsing and integration tests.
- Add CPack portable archives and CI packaging checks.

- Add localized HTML/SVG month rendering with 12 language packs.
- Add optional Python and Node CLI integration checks and a scalar C ABI for WebAssembly builds.
- Add C++20 CI coverage and synchronize version metadata.

- Add Julian Day Number and proleptic Gregorian/Julian conversion APIs plus a CLI conversion command.
- Add bounded daily, weekly, monthly and yearly recurrence expansion and configurable business-day arithmetic.
- Add deterministic all-day iCalendar export with UTF-8 validation, text escaping, exclusive end dates and folded lines.
- Add planning regression tests and CLI smoke checks.

- Add dependency-free ISO 8601 week dates with inverse conversion, checked civil-day indices, date addition and signed day differences.
- Add the iso-week CLI command (text, JSON and CSV) and a complete 400-year regression cycle.

- Reject out-of-range month shifts without signed integer overflow; invalid source years or months return no date.
- Reject invalid week-start, grid-mode and adjacent-date policy values in checked grid and layout APIs.
- Add regression checks for extreme shifts and spillover at supported year boundaries.

## 0.2.0 — 2026-10-07

- Add the `betacal` executable while keeping `betacal-layout` available as a compatibility command.
- Add `inspect` output for year length and the December-to-January weekday transition.
- Derive the CLI version from the CMake project version and test the year-boundary command.

## 0.1.1 — 2026-10-07

- Add offline month, year, blank-grid, paper, compare, validation, and version CLI commands.
- Add Fedora RPM packaging for runtime, development, and documentation subpackages.
- Expand the 1900–2100 materialized-grid checks and CLI smoke tests.
- Add generated 2027 and 2026–2027 boundary fixtures.

## 0.1.0 — 2026-10-07

- Initial C++17 header-only release.
- Gregorian civil-date weekday and month topology for years 1–9999.
- Seven week starts, natural and fixed grids, adjacent-date policies.
- Undated grid and printable geometry metrics for common paper formats.
- CMake package export, optional CLI, and exhaustive calendar tests.
