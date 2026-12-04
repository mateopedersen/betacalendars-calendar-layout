#pragma once

#include <betacalendars/calendar_layout.hpp>
#include <optional>

namespace betacalendars::calendar_layout {

// ISO 8601 weeks start on Monday; week 1 contains January 4.
struct iso_week_date {
  int week_year;
  int week;
  int iso_weekday; // Monday = 1, Sunday = 7.
};

namespace detail {
constexpr int days_before_year(int year) noexcept {
  const int y=year-1;
  return y*365+y/4-y/100+y/400;
}
constexpr int unchecked_day_index(civil_date date) noexcept {
  int index=days_before_year(date.year)+date.day-1;
  for(int month=1;month<date.month;++month) index+=days_in_month(date.year,month);
  return index;
}
} // namespace detail

// Zero-based days since 0001-01-01, independent of timezone and locale.
constexpr std::optional<int> civil_day_index(civil_date date) noexcept {
  if(!valid_date(date)) return std::nullopt;
  return detail::unchecked_day_index(date);
}

constexpr std::optional<civil_date> civil_from_day_index(int index) noexcept {
  if(index<0 || index>=detail::days_before_year(10000)) return std::nullopt;
  int low=1, high=10000;
  while(low+1<high) {
    const int mid=low+(high-low)/2;
    if(detail::days_before_year(mid)<=index) low=mid;
    else high=mid;
  }
  int remaining=index-detail::days_before_year(low);
  int month=1;
  while(remaining>=days_in_month(low,month)) {
    remaining-=days_in_month(low,month);
    ++month;
  }
  return civil_date{low,month,remaining+1};
}

// Check the delta before adding, including LLONG_MIN and LLONG_MAX.
constexpr std::optional<civil_date> add_days(civil_date date,long long delta) noexcept {
  const auto index=civil_day_index(date);
  if(!index || delta < -static_cast<long long>(*index) ||
     delta > static_cast<long long>(detail::days_before_year(10000)-1-*index))
    return std::nullopt;
  return civil_from_day_index(static_cast<int>(*index+delta));
}

constexpr std::optional<int> days_between(civil_date from,civil_date to) noexcept {
  const auto a=civil_day_index(from), b=civil_day_index(to);
  if(!a || !b) return std::nullopt;
  return *b-*a;
}

// Return 0 for unsupported years, otherwise 52 or 53.
constexpr int iso_weeks_in_year(int year) noexcept {
  if(year<1 || year>9999) return 0;
  const auto first=weekday_of({year,1,1});
  return first==weekday::thursday ||
    (first==weekday::wednesday && is_leap_year(year)) ? 53 : 52;
}

constexpr std::optional<iso_week_date> iso_week_of(civil_date date) noexcept {
  const auto index=civil_day_index(date);
  if(!index) return std::nullopt;
  const int day=*index-detail::days_before_year(date.year)+1;
  const int wd=weekday_index(weekday_of(date))+1;
  int year=date.year;
  int week=(day-wd+10)/7;
  if(week<1) {
    --year;
    week=iso_weeks_in_year(year);
  } else if(week>iso_weeks_in_year(year)) {
    ++year;
    week=1;
  }
  if(year<1 || year>9999) return std::nullopt;
  return iso_week_date{year,week,wd};
}

constexpr std::optional<civil_date> civil_from_iso_week(iso_week_date date) noexcept {
  if(date.week_year<1 || date.week_year>9999 ||
     date.week<1 || date.week>iso_weeks_in_year(date.week_year) ||
     date.iso_weekday<1 || date.iso_weekday>7) return std::nullopt;
  const civil_date jan4{date.week_year,1,4};
  const int delta=(date.week-1)*7+date.iso_weekday-1-weekday_index(weekday_of(jan4));
  return add_days(jan4,delta);
}

static_assert(iso_weeks_in_year(2026)==53,"ISO week year 2026");
static_assert(iso_week_of({2027,1,1})->week_year==2026,"ISO year rollover");
static_assert(iso_week_of({2027,1,1})->week==53,"ISO week rollover");

} // namespace betacalendars::calendar_layout
