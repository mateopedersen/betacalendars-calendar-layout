// Emit results for an independent Python stdlib oracle, not a self-test.
#include <betacalendars/iso_week.hpp>
#include <betacalendars/julian.hpp>
#include <iostream>
using namespace betacalendars::calendar_layout;

bool emit(civil_date date) {
  const auto index=civil_day_index(date);
  const auto iso=iso_week_of(date);
  const auto jdn=gregorian_to_jdn(date);
  if(!index||!iso||!jdn)return false;
  const auto inverse=civil_from_iso_week(*iso);
  const auto julian_inverse=gregorian_from_jdn(*jdn);
  if(!inverse||!julian_inverse)return false;
  std::cout<<date.year<<','<<date.month<<','<<date.day<<','<<*index<<','
    <<weekday_index(weekday_of(date))<<','<<iso->week_year<<','<<iso->week<<','<<iso->iso_weekday<<','<<*jdn<<','
    <<inverse->year<<','<<inverse->month<<','<<inverse->day<<','
    <<julian_inverse->year<<','<<julian_inverse->month<<','<<julian_inverse->day<<'\n';
  return true;
}
int main() {
  std::ios::sync_with_stdio(false);
  for(const int year:{1,100,400,1582,1900,9999})
    for(int m=1;m<=12;++m)
      for(int d=1;d<=days_in_month(year,m);++d)
        if(!emit({year,m,d}))return 1;
  for(int y=2000;y<2400;++y)
    for(int m=1;m<=12;++m)
      for(int d=1;d<=days_in_month(y,m);++d)
        if(!emit({y,m,d}))return 1;
  return std::cout ? 0 : 1;
}
