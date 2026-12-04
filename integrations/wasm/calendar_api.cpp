// Integer-only C ABI suitable for Emscripten and native callers.
// -1 indicates invalid input or unrepresentable output.
#include <betacalendars/julian.hpp>
using namespace betacalendars::calendar_layout;
extern "C" {
int betacal_jdn(int y,int m,int d) noexcept { return gregorian_to_jdn({y,m,d}).value_or(-1); }
int betacal_iso_week_code(int y,int m,int d) noexcept {
  const auto w=iso_week_of({y,m,d});
  return w?w->week_year*1000+w->week*10+w->iso_weekday:-1;
}
int betacal_add_days(int y,int m,int d,int delta) noexcept {
  const auto date=add_days({y,m,d},delta);
  return date?date->year*10000+date->month*100+date->day:-1;
}
int betacal_month_rows(int y,int m,int start) noexcept {
  if(days_in_month(y,m)==0||start<0||start>6)return -1;
  return topology(y,m,static_cast<week_start>(start)).natural_rows;
}
}
