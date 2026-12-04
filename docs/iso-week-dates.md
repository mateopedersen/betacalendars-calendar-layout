# ISO week dates and civil-day arithmetic

ISO 8601 weeks begin on Monday. Week 1 contains January 4 (equivalently the
first Thursday). A week-year can differ from the Gregorian year of a date.

| Civil date | ISO week date |
| --- | --- |
| 2018-12-31 | 2019-W01-1 |
| 2020-12-31 | 2020-W53-4 |
| 2021-01-01 | 2020-W53-5 |
| 2026-12-31 | 2026-W53-4 |
| 2027-01-01 | 2026-W53-5 |
| 2027-01-04 | 2027-W01-1 |

Use the standalone installed header betacalendars/iso_week.hpp.

- iso_week_of(civil_date): optional week-year, week number and ISO weekday.
- civil_from_iso_week(iso_week_date): optional Gregorian civil date.
- iso_weeks_in_year(year): 52 or 53, or zero for unsupported years.
- civil_day_index(date): optional zero-based day index since 0001-01-01.
- civil_from_day_index(index): inverse for indices 0 through 3652058.
- add_days(date, delta): signed day addition, checked before arithmetic.
- days_between(from, to): signed difference, not an inclusive count.

The civil date domain is 0001-01-01 through 9999-12-31. Invalid inputs or
out-of-range results return an empty optional. Even a valid ISO week can
contain dates outside the supported civil range (for example 9999-W52-7).
No timestamps, timezones, locale configuration or external data are used.

CLI examples:

~~~sh
betacal iso-week --year 2027 --month 1 --day 1
betacal iso-week --year 2027 --month 1 --day 1 --format json
betacal iso-week --year 2027 --month 1 --day 1 --format csv
~~~

The text result is 2027-01-01 = 2026-W53-5. Invalid dates exit with a nonzero
status. SVG is not a supported format for this command.

Tests include known week-year boundaries, impossible dates and weeks,
extreme signed shifts, both ends of the civil-date range, and every day of
one 400-year Gregorian cycle. The cycle contains 146097 days and 71 ISO
week-years of length 53 weeks.
