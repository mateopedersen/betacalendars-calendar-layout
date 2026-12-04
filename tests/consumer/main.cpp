#include <betacalendars/calendar_layout.hpp>
#include <betacalendars/version.hpp>
#include <betacalendars/julian.hpp>
#include <betacalendars/render.hpp>
#include <betacalendars/planning.hpp>
#include <betacalendars/icalendar.hpp>
#include <string_view>
int main() {
  using namespace betacalendars::calendar_layout;
  const auto t=topology(2027,1,week_start::monday);
  const auto w=iso_week_of({2027,1,1});
  auto html=render_month_html(2027,1);
  return t.days==31 && t.natural_rows==5 && w && w->week==53 &&
    gregorian_to_jdn({2000,1,1})==2451545 && html &&
    business_days_between({2027,1,1},{2027,1,7})==5 &&
    std::string_view(BETACALENDARS_CALENDAR_LAYOUT_VERSION)=="0.3.0" ? 0 : 1;
}
