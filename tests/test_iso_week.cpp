#include <betacalendars/iso_week.hpp>
#include <iostream>
#include <limits>

using namespace betacalendars::calendar_layout;
static long long checks=0;
#define CHECK(x) do { ++checks; if(!(x)) { std::cerr<<"Check failed: "<<#x<<" at "<<__LINE__<<'\n'; return 1; } } while(false)

bool same(civil_date a,civil_date b) {
  return a.year==b.year && a.month==b.month && a.day==b.day;
}

int main() {
  struct fixture { civil_date date; iso_week_date week; };
  const fixture cases[]={
    {{1,1,1},{1,1,1}}, {{1900,1,1},{1900,1,1}},
    {{2000,1,1},{1999,52,6}}, {{2004,12,31},{2004,53,5}},
    {{2015,12,31},{2015,53,4}}, {{2016,1,3},{2015,53,7}},
    {{2018,12,31},{2019,1,1}}, {{2020,12,31},{2020,53,4}},
    {{2021,1,1},{2020,53,5}}, {{2024,2,29},{2024,9,4}},
    {{2026,12,31},{2026,53,4}}, {{2027,1,1},{2026,53,5}},
    {{2027,1,4},{2027,1,1}}, {{9999,12,31},{9999,52,5}}
  };
  for(const auto& f:cases) {
    const auto w=iso_week_of(f.date);
    CHECK(w&&w->week_year==f.week.week_year&&w->week==f.week.week&&w->iso_weekday==f.week.iso_weekday);
    const auto d=civil_from_iso_week(f.week);
    CHECK(d&&same(*d,f.date));
  }
  CHECK(!civil_day_index({2027,2,29}));
  CHECK(!civil_day_index({0,1,1}));
  CHECK(!civil_from_day_index(-1));
  CHECK(!civil_from_day_index(3652059));
  CHECK(!iso_week_of({2027,13,1}));
  CHECK(!civil_from_iso_week({2027,53,1}));
  CHECK(!civil_from_iso_week({2027,1,0}));
  CHECK(!civil_from_iso_week({9999,52,7}));
  CHECK(!civil_from_iso_week({0,1,1}));
  CHECK(!add_days({1,1,1},-1));
  CHECK(!add_days({9999,12,31},1));
  CHECK(!add_days({2027,1,1},std::numeric_limits<long long>::max()));
  CHECK(!add_days({2027,1,1},std::numeric_limits<long long>::min()));
  CHECK(days_between({2024,2,28},{2024,3,1})==2);
  CHECK(days_between({2024,3,1},{2024,2,28})==-2);
  CHECK(!days_between({2027,2,29},{2027,3,1}));
  CHECK(civil_day_index({9999,12,31})==3652058);

  // Every day of a complete Gregorian 400-year cycle, with week continuity
  // and inverse conversions checked across each December/January boundary.
  const int first=*civil_day_index({2000,1,1});
  const int last=*civil_day_index({2400,1,1});
  int long_years=0;
  for(int y=2000;y<2400;++y) if(iso_weeks_in_year(y)==53) ++long_years;
  CHECK(long_years==71);
  CHECK(last-first==146097);
  for(int i=first;i<last;++i) {
    const auto date=civil_from_day_index(i);
    CHECK(date&&valid_date(*date));
    CHECK(civil_day_index(*date)==i);
    const auto week=iso_week_of(*date);
    CHECK(week&&week->week>=1&&week->week<=iso_weeks_in_year(week->week_year));
    CHECK(week->iso_weekday==i%7+1);
    const auto back=civil_from_iso_week(*week);
    CHECK(back&&same(*back,*date));
    const auto next=add_days(*date,1);
    CHECK(next&&civil_day_index(*next)==i+1);
    const auto next_week=iso_week_of(*next);
    CHECK(next_week);
    if(week->iso_weekday<7) {
      CHECK(next_week->week_year==week->week_year&&next_week->week==week->week&&next_week->iso_weekday==week->iso_weekday+1);
    } else if(week->week<iso_weeks_in_year(week->week_year)) {
      CHECK(next_week->week_year==week->week_year&&next_week->week==week->week+1&&next_week->iso_weekday==1);
    } else {
      CHECK(next_week->week_year==week->week_year+1&&next_week->week==1&&next_week->iso_weekday==1);
    }
  }
  std::cout<<"ISO week and civil-date checks passed: "<<checks<<'\n';
}
