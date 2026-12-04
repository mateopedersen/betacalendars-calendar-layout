#pragma once

#include <betacalendars/iso_week.hpp>
#include <string>
#include <string_view>
#include <set>
#include <vector>

namespace betacalendars::calendar_layout {

struct all_day_event {
  std::string uid; // stable, globally unique identifier supplied by caller
  civil_date first;
  civil_date last; // inclusive; DTEND in the file is exclusive
  std::string summary;
  std::string description;
};
struct utc_stamp { civil_date date; int hour=0; int minute=0; int second=0; };

namespace detail {
// Check well-formed UTF-8 and prohibit ASCII controls except CR/LF and TAB.
// Return the code point's byte length, or zero for malformed input.
inline std::size_t utf8_width(std::string_view s,std::size_t i) {
  const auto c=static_cast<unsigned char>(s[i]);
  if(c<0x80) return 1;
  const std::size_t n=c>=0xC2 && c<=0xDF?2:c>=0xE0 && c<=0xEF?3:c>=0xF0 && c<=0xF4?4:0;
  if(!n || n>s.size()-i) return 0;
  const auto b=static_cast<unsigned char>(s[i+1]);
  if((c==0xE0&&b<0xA0)||(c==0xED&&b>=0xA0)||(c==0xF0&&b<0x90)||(c==0xF4&&b>=0x90)) return 0;
  for(std::size_t j=1;j<n;++j)
    if((static_cast<unsigned char>(s[i+j])&0xC0)!=0x80) return 0;
  return n;
}
inline std::optional<std::string> ics_text(std::string_view input) {
  std::string out;
  for(std::size_t i=0;i<input.size();) {
    const auto n=utf8_width(input,i);
    if(!n) return std::nullopt;
    const char c=input[i];
    if(n==1) {
      if(c=='\r'||c=='\n') {
        out+="\\n";
        if(c=='\r'&&i+1<input.size()&&input[i+1]=='\n') ++i;
      } else if(c=='\\'||c==';'||c==',') { out+='\\';out+=c; }
      else {
        const auto b=static_cast<unsigned char>(c);
        if((b<32 && c!='\t')||b==127) return std::nullopt;
        out+=c;
      }
    } else out.append(input.substr(i,n));
    i+=n;
  }
  return out;
}
inline std::string padded(int number,std::size_t width) {
  const auto s=std::to_string(number);
  return std::string(width>s.size()?width-s.size():0,'0')+s;
}
inline std::string basic_date(civil_date d) {
  return padded(d.year,4)+padded(d.month,2)+padded(d.day,2);
}
// Fold at 75 octets, preserving UTF-8 code points and counting continuation spaces.
inline void ics_line(std::string& output,std::string_view line) {
  std::size_t column=0;
  for(std::size_t i=0;i<line.size();) {
    const auto n=utf8_width(line,i);
    if(column+n>75) {output+="\r\n ";column=1;}
    output.append(line.substr(i,n));
    i+=n;
    column+=n;
  }
  output+="\r\n";
}
}

// RFC 5545 subset: all-day VEVENTs only; no timezone/recurrence parsing.
// The explicit UTC timestamp makes exports deterministic. Returns nullopt
// for invalid dates, duplicate UIDs, invalid text, or unrepresentable DTEND.
inline std::optional<std::string> export_icalendar(const std::vector<all_day_event>& events,
    utc_stamp stamp) {
  if(!valid_date(stamp.date)||stamp.hour<0||stamp.hour>23||
     stamp.minute<0||stamp.minute>59||stamp.second<0||stamp.second>59) return std::nullopt;
  const auto dtstamp=detail::basic_date(stamp.date)+"T"+detail::padded(stamp.hour,2)+
    detail::padded(stamp.minute,2)+detail::padded(stamp.second,2)+"Z";
  std::string out="BEGIN:VCALENDAR\r\nVERSION:2.0\r\nPRODID:-//BetaCalendars//Calendar Toolkit//EN\r\nCALSCALE:GREGORIAN\r\n";
  std::set<std::string> uids;
  for(const auto& event:events) {
    const auto span=days_between(event.first,event.last);
    const auto end=add_days(event.last,1);
    if(!span||*span<0||!end||event.uid.empty()||event.uid.find_first_of("\r\n\t")!=std::string::npos||
       !uids.insert(event.uid).second) return std::nullopt;
    const auto uid=detail::ics_text(event.uid), summary=detail::ics_text(event.summary),
      description=detail::ics_text(event.description);
    if(!uid||!summary||!description) return std::nullopt;
    out+="BEGIN:VEVENT\r\n";
    detail::ics_line(out,"UID:"+*uid);
    detail::ics_line(out,"DTSTAMP:"+dtstamp);
    detail::ics_line(out,"DTSTART;VALUE=DATE:"+detail::basic_date(event.first));
    detail::ics_line(out,"DTEND;VALUE=DATE:"+detail::basic_date(*end));
    detail::ics_line(out,"SUMMARY:"+*summary);
    if(!description->empty()) detail::ics_line(out,"DESCRIPTION:"+*description);
    out+="END:VEVENT\r\n";
  }
  out+="END:VCALENDAR\r\n";
  return out;
}
}
