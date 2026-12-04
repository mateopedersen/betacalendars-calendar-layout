# API reference

All public calendar APIs are in namespace betacalendars::calendar_layout.
The CMake target is BetaCalendars::CalendarLayout. The library is header-only
C++17 and uses the proleptic Gregorian calendar unless a Julian date is
explicitly supplied. It has no timezone database or external dependencies.

| Header | Main operations | Error contract |
|---|---|---|
| calendar_layout.hpp | valid_date, days_in_month, weekday_of, topology, month_grid, measure, measure_month, measure_blank | validate before unchecked arithmetic; checked grid/geometry return result |
| iso_week.hpp | civil_day_index, civil_from_day_index, add_days, days_between, iso_week_of, civil_from_iso_week | empty optional for invalid or out-of-range input |
| julian.hpp | gregorian_to_jdn, gregorian_from_jdn, julian_to_jdn, julian_from_jdn, gregorian_to_julian, julian_to_gregorian | empty optional; Julian and Gregorian types are distinct |
| planning.hpp | expand_recurrence, business_days_between, add_business_days | empty optional for invalid input; no inferred national holidays |
| icalendar.hpp | export_icalendar | empty optional for invalid event, text, UID or timestamp |
| render.hpp | find_calendar_language, render_month_html, render_month_svg | nullptr for unknown language; empty optional for invalid render input |
| version.hpp | version macros | compile-time metadata |

## Date conventions

- Civil dates: years 1–9999; months 1–12; days start at 1.
- Week starts: Monday=0 through Sunday=6.
- ISO weekday: Monday=1 through Sunday=7. ISO week-year may differ from civil year.
- Civil-day index: zero-based from 0001-01-01.
- JDN: integer day number at noon; not ordinal day-of-year.
- Day difference: signed, excluding the starting day.
- Business-day count: inclusive range. Business-day shifting excludes the origin unless shift is zero.

~~~cpp
#include <betacalendars/iso_week.hpp>
#include <betacalendars/planning.hpp>
using namespace betacalendars::calendar_layout;

auto date = civil_from_iso_week({2026,53,5});
if (!date) return 1;
auto next = add_days(*date,1);
if (!next) return 1;
~~~

Do not access value() on a failed result or dereference an empty optional.
Low-level weekday_of and topology require validated dates and valid enum
values; use checked month_grid for untrusted input. No function guarantees
allocation success.

## Grids and layouts

month_grid returns row-major cells with optional date and relation to the
current month. Natural grids contain 4–6 rows; fixed grids have 42 cells.
Physical dimensions are millimeters, not pixels. Layout geometry is
independent of the date calculation. Use render_options for localized HTML
and SVG with explicit week start, grid mode, adjacent-date policy and page
dimensions.

## Planning and exports

See [calendar planning](calendar-planning.md) for recurrence rules, Julian
conversion and all-day iCalendar export. Recurrences are bounded candidate
periods, not a full RRULE parser. The ICS writer accepts stable caller-supplied
UIDs and explicit UTC creation timestamps. Event end dates are inclusive in
the API and exclusive in the output.

See [integrations](integrations.md), [planning CLI](planning-cli.md) and
[browser demo](browser-demo.md) for examples outside C++.
