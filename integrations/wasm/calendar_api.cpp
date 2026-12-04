// Integer-only C ABI suitable for Emscripten and native callers.
// -1 indicates invalid input or unrepresentable output.
#include <betacalendars/julian.hpp>
#include <betacalendars/icalendar.hpp>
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
// Borrowed UTF-8 result, valid until next call on this thread.
const char* betacal_event_ics(int y,int m,int d,int duration,
    const char* uid,const char* summary,int sy,int sm,int sd,int hour,int minute,int second) {
  static thread_local std::string output;
  output.clear();
  if(!uid||!summary||!*summary||duration<1||duration>3660)return nullptr;
  const civil_date start{y,m,d};
  const auto last=add_days(start,duration-1);
  if(!last)return nullptr;
  auto result=export_icalendar({{uid,start,*last,summary,""}},{{sy,sm,sd},hour,minute,second});
  if(!result)return nullptr;
  output=std::move(*result);
  return output.c_str();
}
}
