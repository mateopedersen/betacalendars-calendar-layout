#include <betacalendars/render.hpp>
#include <iostream>
#include <limits>
using namespace betacalendars::calendar_layout;
#define CHECK(x) do { if(!(x)){std::cerr<<"Failed: "<<#x<<" at "<<__LINE__<<'\n';return 1;} } while(false)
std::size_t count(std::string_view s,std::string_view needle) {
  std::size_t i=0,n=0;
  while((i=s.find(needle,i))!=std::string_view::npos){++n;i+=needle.size();}
  return n;
}
int main() {
  for(const auto& lang:supported_languages) {
    render_options opt;
    opt.language=lang.code;
    opt.mode=grid_mode::fixed_six_weeks;
    auto html=render_month_html(2027,1,opt);
    auto svg=render_month_svg(2027,1,opt);
    CHECK(html&&svg);
    CHECK(count(*html,"<th scope=")==7);
    CHECK(count(*html,"<td")==42);
    CHECK(count(*html,"<time datetime=")==31);
    CHECK(count(*svg,"<rect")==43);
    CHECK(html->find(lang.months[0])!=std::string::npos);
    CHECK(svg->find(lang.short_weekdays[0])!=std::string::npos);
    CHECK(html->find("<script")==std::string::npos);
  }
  render_options opt;
  opt.language="tr";
  opt.start=week_start::sunday;
  opt.adjacent=adjacent_policy::include_adjacent_dates;
  auto html=render_month_html(2027,1,opt);
  CHECK(html&&html->find("datetime=\"2026-12-27\"")!=std::string::npos);
  CHECK(html->find("Paz")<html->find("Pzt"));
  CHECK(count(*html,"<td")==42);
  opt.page.margins={11,12,13,14};
  auto svg=render_month_svg(2027,1,opt);
  CHECK(svg&&svg->find("<rect x=\"14.0000\" y=\"35.0000\"")!=std::string::npos);
  opt.language="not-supported";CHECK(!render_month_html(2027,1,opt));
  opt.language="en";CHECK(!render_month_svg(2027,13,opt));
  opt.page.title_height=0;CHECK(!render_month_svg(2027,1,opt));
  opt.page.title_height=16;opt.page.margins.left=205;CHECK(!render_month_html(2027,1,opt));
  std::cout<<"Localized HTML/SVG rendering tests passed\n";
}
