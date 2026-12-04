# Planning CLI

Use recurrence to list candidate dates in text, JSON or CSV. Specify a
strict YYYY-MM-DD start, daily/weekly/monthly/yearly frequency, positive
interval, and 1–100000 candidate periods. Defaults: monthly, interval 1,
12 periods, skip missing days. Clamp preserves the original day anchor.

~~~sh
betacal recurrence --start 2027-01-31 --frequency monthly --periods 4 --missing clamp --format json
~~~

Result: {"dates":["2027-01-31","2027-02-28","2027-03-31","2027-04-30"]}

## Export events

~~~sh
betacal export-ics --start 2027-01-31 --frequency monthly --periods 4 --missing clamp --duration 2 --uid-prefix review@example.org --summary "Project review" --stamp 2026-12-04T12:00:00Z --output review.ics
~~~

Export requires a start, nonempty UID prefix, nonempty summary, explicit UTC
stamp YYYY-MM-DDTHH:MM:SSZ, and output filename. Optional description and
duration (1–3660 days) are supported. Export defaults to a single candidate
period and accepts up to 10000 periods. Each occurrence becomes a separate
all-day VEVENT with a stable UID formed from the prefix and its start date.
Choose a globally unique prefix and reuse it for updates to the same series.
DTEND is exclusive. No RRULE, time zone, alarms or timed events are emitted.

All input is validated before writing; invalid inputs return a nonzero exit
status without changing an existing output file. A valid export overwrites
the requested path; disk-write failures can leave an incomplete file.
The file uses UTF-8, CRLF, escaped text and folded lines. Calendar clients
may handle event updates differently; this does not certify every client.

## Portable distribution

Configure with tools enabled, build, run CTest, then package from the build
directory using cpack -C Release -G ZIP or cpack -C Release -G TGZ.
The archive includes binaries when tools are enabled, installed headers,
CMake package metadata, README, changelog and MIT license. No remote
repository or package manager is modified by CPack.
