#pragma once

#include <betacalendars/iso_week.hpp>
#include <algorithm>
#include <array>
#include <vector>

namespace betacalendars::calendar_layout {

enum class missing_day_policy { skip, clamp };
enum class recurrence_frequency { daily, weekly, monthly, yearly };

struct recurrence_spec {
  civil_date first;
  recurrence_frequency frequency=recurrence_frequency::monthly;
  int interval=1;
  int periods=12; // number of candidate periods, including the initial date
  missing_day_policy missing=missing_day_policy::skip;
};

// Bounded expansion; nullopt means invalid input or an out-of-domain period.
// A missing monthly/yearly day can be skipped or clamped without changing
// the original anchor for future periods.
inline std::optional<std::vector<civil_date>> expand_recurrence(const recurrence_spec& spec) {
  if(!valid_date(spec.first) || spec.interval<1 || spec.periods<1 || spec.periods>100000 ||
     (spec.missing!=missing_day_policy::skip && spec.missing!=missing_day_policy::clamp))
    return std::nullopt;
  if(spec.frequency!=recurrence_frequency::daily && spec.frequency!=recurrence_frequency::weekly &&
     spec.frequency!=recurrence_frequency::monthly && spec.frequency!=recurrence_frequency::yearly)
    return std::nullopt;
  std::vector<civil_date> dates;
  dates.reserve(static_cast<std::size_t>(spec.periods));
  for(int i=0;i<spec.periods;++i) {
    const long long step=static_cast<long long>(i)*spec.interval;
    if(spec.frequency==recurrence_frequency::daily || spec.frequency==recurrence_frequency::weekly) {
      const auto date=add_days(spec.first,step*(spec.frequency==recurrence_frequency::weekly?7:1));
      if(!date) return std::nullopt;
      dates.push_back(*date);
    } else {
      const long long month_index=static_cast<long long>(spec.first.year-1)*12+spec.first.month-1+
        step*(spec.frequency==recurrence_frequency::yearly?12:1);
      if(month_index>=9999LL*12) return std::nullopt;
      const int year=static_cast<int>(month_index/12)+1;
      const int month=static_cast<int>(month_index%12)+1;
      const int max_day=days_in_month(year,month);
      if(spec.first.day>max_day && spec.missing==missing_day_policy::skip) continue;
      dates.push_back({year,month,std::min(spec.first.day,max_day)});
    }
  }
  return dates;
}

struct business_calendar {
  // Monday through Sunday. Holidays are caller-supplied Gregorian dates.
  std::array<bool,7> working_days{{true,true,true,true,true,false,false}};
  std::vector<civil_date> holidays;
};

namespace detail {
inline std::optional<std::vector<int>> holiday_indices(const business_calendar& cal) {
  std::vector<int> out;
  out.reserve(cal.holidays.size());
  for(const auto date:cal.holidays) {
    const auto index=civil_day_index(date);
    if(!index) return std::nullopt;
    out.push_back(*index);
  }
  std::sort(out.begin(),out.end());
  out.erase(std::unique(out.begin(),out.end()),out.end());
  return out;
}
inline bool business_index(int index,const business_calendar& cal,const std::vector<int>& holidays) {
  return cal.working_days[static_cast<std::size_t>(index%7)] &&
    !std::binary_search(holidays.begin(),holidays.end(),index);
}
}

// Inclusive date range, with duplicate holidays counted only once.
inline std::optional<int> business_days_between(civil_date first,civil_date last,
    const business_calendar& cal={}) {
  const auto a=civil_day_index(first), b=civil_day_index(last);
  const auto holidays=detail::holiday_indices(cal);
  if(!a || !b || *a>*b || !holidays) return std::nullopt;
  const int length=*b-*a+1;
  int count=(length/7)*static_cast<int>(std::count(cal.working_days.begin(),cal.working_days.end(),true));
  for(int i=0;i<length%7;++i)
    if(cal.working_days[static_cast<std::size_t>((*a+i)%7)]) ++count;
  for(int h:*holidays)
    if(h>=*a && h<=*b && cal.working_days[static_cast<std::size_t>(h%7)]) --count;
  return count;
}

// Excludes the starting day when shifting; zero returns the original date.
inline std::optional<civil_date> add_business_days(civil_date start,int count,
    const business_calendar& cal={}) {
  const auto origin=civil_day_index(start);
  const auto holidays=detail::holiday_indices(cal);
  if(!origin || !holidays) return std::nullopt;
  if(count==0) return start;
  if(std::none_of(cal.working_days.begin(),cal.working_days.end(),[](bool v){return v;}))
    return std::nullopt;
  const int direction=count>0?1:-1;
  long long remaining=count>0?static_cast<long long>(count):-static_cast<long long>(count);
  int index=*origin;
  if(remaining>(direction>0?detail::days_before_year(10000)-1-index:index)) return std::nullopt;
  while(remaining) {
    index+=direction;
    if(index<0 || index>=detail::days_before_year(10000)) return std::nullopt;
    if(detail::business_index(index,cal,*holidays)) --remaining;
  }
  return civil_from_day_index(index);
}
}
