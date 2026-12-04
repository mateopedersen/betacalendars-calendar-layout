# Calendar conversion and planning

All APIs are header-only C++17 and accept validated Gregorian dates in
years 1–9999 unless explicitly using the distinct Julian date type.
An empty optional indicates an invalid input or an out-of-range result.

## Julian Day Number

The integer JDN convention identifies noon on the supplied date. For example,
Gregorian 2000-01-01 has JDN 2451545. Both calendars are proleptic; no dates
are skipped during historical calendar reforms. The Julian calendar uses a
leap year every four years, including 1900. A date can be valid in one
calendar but have no counterpart in the other calendar's supported range.

~~~cpp
#include <betacalendars/julian.hpp>
using namespace betacalendars::calendar_layout;
auto j = gregorian_to_julian({2027,1,1}); // 2026-12-19
auto g = julian_to_gregorian({1900,2,29}); // 1900-03-13
auto n = gregorian_to_jdn({2000,1,1}); // 2451545
~~~

~~~sh
betacal julian --year 2027 --month 1 --day 1 --format json
betacal julian --from julian --year 1900 --month 2 --day 29
~~~

## Recurrence and business days

~~~cpp
#include <betacalendars/planning.hpp>
using namespace betacalendars::calendar_layout;
recurrence_spec spec{{2027,1,31}, recurrence_frequency::monthly,
                     1, 4, missing_day_policy::clamp};
auto dates=expand_recurrence(spec);
// Jan 31, Feb 28, Mar 31, Apr 30. The anchor remains day 31.
business_calendar calendar;
calendar.holidays={{2027,1,1}};
auto next=add_business_days({2026,12,31},1,calendar); // Jan 4
auto count=business_days_between({2027,1,1},{2027,1,7},calendar); // 4
~~~

Recurrences consider 1–100000 candidate periods (not necessarily that many
occurrences), including the starting date. Intervals must be positive.
The skip policy omits missing days; clamp uses the last day of that month.
An out-of-domain candidate rejects the entire expansion. There is no
unbounded recurrence or RFC RRULE parser.

Business-day counts include both endpoints, while shifts exclude the start
unless the shift is zero. Weekday masks use Monday through Sunday. Duplicate
holidays are deduplicated and holidays on nonworking days are not subtracted
twice. Holidays are explicit data; no jurisdictional holidays are inferred.

## iCalendar export

~~~cpp
#include <betacalendars/icalendar.hpp>
#include <fstream>
using namespace betacalendars::calendar_layout;
all_day_event event{"review-2027@example.org",{2027,1,1},{2027,1,3},
                    "Project review","Three-day review"};
auto calendar=export_icalendar({event},{{2026,12,4},12,0,0});
if(calendar) {
  std::ofstream file("review.ics",std::ios::binary);
  file << *calendar;
}
~~~

The inclusive final date becomes exclusive DTEND (20270104 here). UIDs
must be stable and unique; DTSTAMP must be explicitly supplied in UTC.
The writer escapes text, validates UTF-8, uses CRLF and folds lines to at
most 75 octets without splitting a UTF-8 code point. An event ending on
9999-12-31 is rejected because its exclusive end cannot be represented.
Timed events, alarms, VTIMEZONE and importing calendars are not supported.
