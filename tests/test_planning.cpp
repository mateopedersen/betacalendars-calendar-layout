#include <betacalendars/julian.hpp>
#include <betacalendars/planning.hpp>
#include <betacalendars/icalendar.hpp>
#include <iostream>
#include <limits>
using namespace betacalendars::calendar_layout;
static int checks=0;
#define CHECK(x) do { ++checks; if(!(x)) { std::cerr<<"Check failed: "<<#x<<" at "<<__LINE__<<'\n';return 1;} } while(false)
bool same(civil_date a,civil_date b) {return a.year==b.year&&a.month==b.month&&a.day==b.day;}
int main() {
  CHECK(gregorian_to_jdn({1,1,1})==1721426);
  CHECK(gregorian_to_jdn({9999,12,31})==5373484);
  CHECK(gregorian_to_jdn({2000,1,1})==2451545);
  CHECK(gregorian_to_jdn({1970,1,1})==2440588);
  CHECK(!gregorian_to_jdn({1900,2,29}));
  CHECK(julian_to_jdn({1900,2,29}));
  CHECK(!julian_to_jdn({1901,2,29}));
  CHECK(!gregorian_from_jdn(std::numeric_limits<int>::min()));
  CHECK(!julian_from_jdn(std::numeric_limits<int>::max()));
  CHECK(!julian_to_gregorian({1,1,1}));
  CHECK(!julian_to_gregorian({9999,12,31}));
  auto old=gregorian_to_julian({2027,1,1});
  CHECK(old&&old->year==2026&&old->month==12&&old->day==19);
  auto reform=julian_to_gregorian({1582,10,4});
  CHECK(reform&&same(*reform,{1582,10,14}));
  auto new_style=julian_to_gregorian({1900,2,29});
  CHECK(new_style&&same(*new_style,{1900,3,13}));
  for(int jdn=gregorian_to_jdn({1800,1,1}).value();jdn<gregorian_to_jdn({2200,1,1}).value();++jdn) {
    const auto g=gregorian_from_jdn(jdn);
    const auto j=julian_from_jdn(jdn);
    CHECK(g&&j);
    CHECK(gregorian_to_jdn(*g)==jdn&&julian_to_jdn(*j)==jdn);
    const auto back=julian_to_gregorian(*j);
    CHECK(back&&same(*back,*g));
  }
  recurrence_spec r{{2027,1,31},recurrence_frequency::monthly,1,4,missing_day_policy::skip};
  auto v=expand_recurrence(r);
  CHECK(v&&v->size()==2&&same((*v)[1],{2027,3,31}));
  r.missing=missing_day_policy::clamp;
  v=expand_recurrence(r);
  CHECK(v&&v->size()==4&&same((*v)[1],{2027,2,28})&&same((*v)[2],{2027,3,31})&&same((*v)[3],{2027,4,30}));
  r={{2024,2,29},recurrence_frequency::yearly,1,5,missing_day_policy::skip};
  v=expand_recurrence(r);
  CHECK(v&&v->size()==2&&same(v->back(),{2028,2,29}));
  r={{2026,12,31},recurrence_frequency::weekly,1,2,missing_day_policy::skip};
  v=expand_recurrence(r);
  CHECK(v&&same(v->back(),{2027,1,7}));
  r.first={9999,12,31};
  CHECK(!expand_recurrence(r));
  r.first={2027,1,1};r.interval=std::numeric_limits<int>::max();
  CHECK(!expand_recurrence(r));
  r.interval=1;r.periods=100001;CHECK(!expand_recurrence(r));

  business_calendar cal;
  cal.holidays={{2027,1,1},{2027,1,1},{2027,1,2}};
  CHECK(business_days_between({2027,1,1},{2027,1,7},cal)==4);
  CHECK(business_days_between({2027,1,2},{2027,1,3},cal)==0);
  CHECK(!business_days_between({2027,1,7},{2027,1,1},cal));
  auto next=add_business_days({2026,12,31},1,cal);
  CHECK(next&&same(*next,{2027,1,4}));
  auto prev=add_business_days({2027,1,4},-1,cal);
  CHECK(prev&&same(*prev,{2026,12,31}));
  CHECK(!add_business_days({2027,1,1},std::numeric_limits<int>::min(),cal));
  cal.working_days={{false,false,false,false,false,false,false}};
  CHECK(business_days_between({2027,1,1},{2027,1,31},cal)==0);
  CHECK(!add_business_days({2027,1,1},1,cal));
  cal.working_days={{false,true,true,true,true,false,true}};
  CHECK(business_days_between({2027,1,3},{2027,1,9},cal)==5);
  cal.holidays.push_back({2027,2,29});
  CHECK(!business_days_between({2027,1,1},{2027,1,7},cal));

  const utc_stamp stamp{{2026,12,4},12,30,0};
  all_day_event event{"event-1@example.org",{2027,1,1},{2027,1,3},"Plan, review; final","line 1\r\nBEGIN:VEVENT\rline 3\\end"};
  auto ics=export_icalendar({event},stamp);
  CHECK(ics&&ics->find("DTSTART;VALUE=DATE:20270101\r\n")!=std::string::npos);
  CHECK(ics->find("DTEND;VALUE=DATE:20270104\r\n")!=std::string::npos);
  CHECK(ics->find("DTSTAMP:20261204T123000Z\r\n")!=std::string::npos);
  CHECK(ics->find("SUMMARY:Plan\\, review\\; final\r\n")!=std::string::npos);
  CHECK(ics->find("line 1\\nBEGIN:VEVENT\\nline 3\\\\end")!=std::string::npos);
  CHECK(!export_icalendar({event,event},stamp));
  event.summary=std::string(66,'a')+ "\xC3\xA9" +std::string(160,'b');
  ics=export_icalendar({event},stamp);
  CHECK(ics&&ics->find("\r\n \xC3\xA9")!=std::string::npos);
  std::size_t start=0;
  while(start<ics->size()) {
    const auto end=ics->find("\r\n",start);
    CHECK(end!=std::string::npos&&end-start<=75);
    start=end+2;
  }
  event.summary="\xC0\xAF";
  CHECK(!export_icalendar({event},stamp));
  event.summary="Valid";event.uid="x\r\nATTENDEE:bad";
  CHECK(!export_icalendar({event},stamp));
  event.uid="valid";event.last={9999,12,31};
  CHECK(!export_icalendar({event},stamp));
  std::cout<<"Julian, planning and iCalendar checks passed: "<<checks<<'\n';
}
