#pragma once

#include <betacalendars/iso_week.hpp>

namespace betacalendars::calendar_layout {

// Distinct type: Julian leap-year rules differ from Gregorian rules.
struct julian_date { int year; int month; int day; };

constexpr int julian_days_in_month(int year,int month) noexcept {
  if(year<1 || year>9999 || !valid_month(month)) return 0;
  if(month==2) return year%4==0 ? 29 : 28;
  return month==4 || month==6 || month==9 || month==11 ? 30 : 31;
}
constexpr bool valid_julian_date(julian_date date) noexcept {
  return date.day>=1 && date.day<=julian_days_in_month(date.year,date.month);
}

// Integer Julian Day Number at noon on the given proleptic civil date.
// This is not the day-of-year sometimes called a "Julian date".
constexpr std::optional<int> gregorian_to_jdn(civil_date date) noexcept {
  const auto index=civil_day_index(date);
  if(!index) return std::nullopt;
  return *index+1721426;
}
constexpr std::optional<civil_date> gregorian_from_jdn(int jdn) noexcept {
  if(jdn<1721426 || jdn>5373484) return std::nullopt;
  return civil_from_day_index(jdn-1721426);
}
namespace detail {
constexpr int julian_year_start(int year) noexcept {
  const int y=year-1;
  return 1721424+y*365+y/4;
}
}
constexpr std::optional<int> julian_to_jdn(julian_date date) noexcept {
  if(!valid_julian_date(date)) return std::nullopt;
  int jdn=detail::julian_year_start(date.year)+date.day-1;
  for(int m=1;m<date.month;++m) jdn+=julian_days_in_month(date.year,m);
  return jdn;
}
constexpr std::optional<julian_date> julian_from_jdn(int jdn) noexcept {
  if(jdn<detail::julian_year_start(1) || jdn>=detail::julian_year_start(10000))
    return std::nullopt;
  int low=1, high=10000;
  while(low+1<high) {
    const int mid=low+(high-low)/2;
    if(detail::julian_year_start(mid)<=jdn) low=mid;
    else high=mid;
  }
  int remaining=jdn-detail::julian_year_start(low);
  int month=1;
  while(remaining>=julian_days_in_month(low,month)) {
    remaining-=julian_days_in_month(low,month);
    ++month;
  }
  return julian_date{low,month,remaining+1};
}
constexpr std::optional<julian_date> gregorian_to_julian(civil_date date) noexcept {
  const auto jdn=gregorian_to_jdn(date);
  return jdn ? julian_from_jdn(*jdn) : std::nullopt;
}
constexpr std::optional<civil_date> julian_to_gregorian(julian_date date) noexcept {
  const auto jdn=julian_to_jdn(date);
  return jdn ? gregorian_from_jdn(*jdn) : std::nullopt;
}
static_assert(gregorian_to_jdn({2000,1,1})==2451545,"JDN epoch fixture");
static_assert(julian_to_jdn({1582,10,4})==2299160,"Julian reform fixture");
static_assert(gregorian_to_jdn({1582,10,15})==2299161,"Gregorian reform fixture");
}
