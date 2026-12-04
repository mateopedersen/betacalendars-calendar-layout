#pragma once
#include <betacalendars/calendar_layout.hpp>
#include <algorithm>
#include <iomanip>
#include <locale>
#include <sstream>
#include <string_view>

namespace betacalendars::calendar_layout {

struct calendar_language {
  std::string_view code;
  std::array<std::string_view,12> months;
  std::array<std::string_view,7> short_weekdays;
  std::array<std::string_view,7> weekdays;
};

inline constexpr calendar_language supported_languages[]={
  {"en",{"January","February","March","April","May","June","July","August","September","October","November","December"},{"Mon","Tue","Wed","Thu","Fri","Sat","Sun"},{"Monday","Tuesday","Wednesday","Thursday","Friday","Saturday","Sunday"}},
  {"de",{"Januar","Februar","M\303\244rz","April","Mai","Juni","Juli","August","September","Oktober","November","Dezember"},{"Mo","Di","Mi","Do","Fr","Sa","So"},{"Montag","Dienstag","Mittwoch","Donnerstag","Freitag","Samstag","Sonntag"}},
  {"fr",{"janvier","f\303\251vrier","mars","avril","mai","juin","juillet","ao\303\273t","septembre","octobre","novembre","d\303\251cembre"},{"lun.","mar.","mer.","jeu.","ven.","sam.","dim."},{"lundi","mardi","mercredi","jeudi","vendredi","samedi","dimanche"}},
  {"es",{"enero","febrero","marzo","abril","mayo","junio","julio","agosto","septiembre","octubre","noviembre","diciembre"},{"lun.","mar.","mi\303\251.","jue.","vie.","s\303\241b.","dom."},{"lunes","martes","mi\303\251rcoles","jueves","viernes","s\303\241bado","domingo"}},
  {"tr",{"Ocak","\305\236ubat","Mart","Nisan","May\304\261s","Haziran","Temmuz","A\304\237ustos","Eyl\303\274l","Ekim","Kas\304\261m","Aral\304\261k"},{"Pzt","Sal","\303\207ar","Per","Cum","Cmt","Paz"},{"Pazartesi","Sal\304\261","\303\207ar\305\237amba","Per\305\237embe","Cuma","Cumartesi","Pazar"}},
  {"fi",{"tammikuu","helmikuu","maaliskuu","huhtikuu","toukokuu","kes\303\244kuu","hein\303\244kuu","elokuu","syyskuu","lokakuu","marraskuu","joulukuu"},{"ma","ti","ke","to","pe","la","su"},{"maanantai","tiistai","keskiviikko","torstai","perjantai","lauantai","sunnuntai"}},
  {"lt",{"sausis","vasaris","kovas","balandis","gegu\305\276\304\227","bir\305\276elis","liepa","rugpj\305\253tis","rugs\304\227jis","spalis","lapkritis","gruodis"},{"Pr","An","Tr","Kt","Pn","\305\240t","Sk"},{"pirmadienis","antradienis","tre\304\215iadienis","ketvirtadienis","penktadienis","\305\241e\305\241tadienis","sekmadienis"}},
  {"lv",{"janv\304\201ris","febru\304\201ris","marts","apr\304\253lis","maijs","j\305\253nijs","j\305\253lijs","augusts","septembris","oktobris","novembris","decembris"},{"Pr","Ot","Tr","Ce","Pk","Se","Sv"},{"pirmdiena","otrdiena","tre\305\241diena","ceturtdiena","piektdiena","sestdiena","sv\304\223tdiena"}},
  {"sl",{"januar","februar","marec","april","maj","junij","julij","avgust","september","oktober","november","december"},{"pon","tor","sre","\304\215et","pet","sob","ned"},{"ponedeljek","torek","sreda","\304\215etrtek","petek","sobota","nedelja"}},
  {"it",{"gennaio","febbraio","marzo","aprile","maggio","giugno","luglio","agosto","settembre","ottobre","novembre","dicembre"},{"lun","mar","mer","gio","ven","sab","dom"},{"luned\303\254","marted\303\254","mercoled\303\254","gioved\303\254","venerd\303\254","sabato","domenica"}},
  {"pt",{"janeiro","fevereiro","mar\303\247o","abril","maio","junho","julho","agosto","setembro","outubro","novembro","dezembro"},{"seg","ter","qua","qui","sex","s\303\241b","dom"},{"segunda-feira","ter\303\247a-feira","quarta-feira","quinta-feira","sexta-feira","s\303\241bado","domingo"}},
  {"nl",{"januari","februari","maart","april","mei","juni","juli","augustus","september","oktober","november","december"},{"ma","di","wo","do","vr","za","zo"},{"maandag","dinsdag","woensdag","donderdag","vrijdag","zaterdag","zondag"}}
};

inline const calendar_language* find_calendar_language(std::string_view code) noexcept {
  for(const auto& language:supported_languages) if(language.code==code) return &language;
  return nullptr;
}
struct render_options {
  std::string_view language="en";
  week_start start=week_start::monday;
  grid_mode mode=grid_mode::natural;
  adjacent_policy adjacent=adjacent_policy::empty_adjacent;
  layout_spec page{};
};

namespace detail {
inline std::string render_number(double n) {
  std::ostringstream o;
  o.imbue(std::locale::classic());
  o<<std::fixed<<std::setprecision(4)<<n;
  return o.str();
}
inline std::string render_date(civil_date d) {
  std::ostringstream o;
  o.imbue(std::locale::classic());
  o<<std::setfill('0')<<std::setw(4)<<d.year<<'-'<<std::setw(2)<<d.month<<'-'<<std::setw(2)<<d.day;
  return o.str();
}
struct render_model {
  const calendar_language* language;
  std::vector<grid_cell> cells;
  layout_metrics metrics;
  std::string title;
};
inline std::optional<render_model> make_render_model(int y,int m,const render_options& opt) {
  const auto lang=find_calendar_language(opt.language);
  auto cells=month_grid(y,m,opt.start,opt.mode,opt.adjacent);
  if(!lang||!cells) return std::nullopt;
  auto page=opt.page;
  page.rows=static_cast<int>(cells.value().size()/7);
  page.columns=7;
  const auto metrics=measure(page,0);
  if(!metrics || page.title_height<=0 || page.weekday_header_height<=0) return std::nullopt;
  const auto& g=metrics.value();
  if(!std::isfinite(g.cell_area_mm2)||!std::isfinite(g.usable_writing_area_mm2)||
     g.cell_width_mm<4||g.cell_height_mm<4) return std::nullopt;
  return render_model{lang,std::move(cells.value()),g,std::string(lang->months[static_cast<std::size_t>(m-1)])+" "+std::to_string(y)};
}
}

// Standalone accessible HTML, no JavaScript or remote resources.
// Language labels are built in; arbitrary user markup is never interpolated.
inline std::optional<std::string> render_month_html(int y,int m,const render_options& opt={}) {
  const auto model=detail::make_render_model(y,m,opt);
  if(!model) return std::nullopt;
  const auto& g=model->metrics;
  const auto n=detail::render_number;
  std::ostringstream o;
  o.imbue(std::locale::classic());
  o<<"<!doctype html>\n<html lang=\""<<model->language->code<<"\"><head><meta charset=\"utf-8\">"
    <<"<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\"><title>"<<model->title<<"</title>"
    <<"<style>@page{size:"<<n(g.page_width_mm)<<"mm "<<n(g.page_height_mm)<<"mm;margin:"
    <<n(opt.page.margins.top)<<"mm "<<n(opt.page.margins.right)<<"mm "<<n(opt.page.margins.bottom)<<"mm "<<n(opt.page.margins.left)<<"mm}"
    <<"*{box-sizing:border-box}body{margin:0;color:#111;font-family:system-ui,sans-serif}"
    <<"main{width:"<<n(g.printable_width_mm)<<"mm;max-width:100%;margin:auto}"
    <<"table{width:100%;table-layout:fixed;border-collapse:collapse}"
    <<"caption{height:"<<n(opt.page.title_height)<<"mm;font-size:1.4rem;font-weight:700;text-align:left}"
    <<"th{height:"<<n(opt.page.weekday_header_height)<<"mm;font-size:.8rem}th,td{border:1px solid #9ca3af;overflow-wrap:anywhere}"
    <<"td{height:"<<n(g.cell_height_mm)<<"mm;vertical-align:top;padding:1mm}.outside{color:#555}"
    <<"@media screen{body{padding:1rem;overflow-x:auto}main{min-width:280px}}"
    <<"@media print{main{max-width:none}tr{break-inside:avoid}}</style></head><body><main><table>"
    <<"<caption>"<<model->title<<"</caption><thead><tr>";
  for(int col=0;col<7;++col) {
    const auto index=static_cast<std::size_t>((static_cast<int>(opt.start)+col)%7);
    o<<"<th scope=\"col\" abbr=\""<<model->language->short_weekdays[index]<<"\">"
      <<model->language->short_weekdays[index]<<"<span style=\"position:absolute;width:1px;height:1px;overflow:hidden;clip-path:inset(50%)\"> "
      <<model->language->weekdays[index]<<"</span></th>";
  }
  o<<"</tr></thead><tbody>";
  for(const auto& cell:model->cells) {
    if(cell.column==0) o<<"<tr>";
    o<<"<td";
    if(cell.relation!=cell_relation::current_month) o<<" class=\"outside\"";
    o<<">";
    if(cell.date) o<<"<time datetime=\""<<detail::render_date(*cell.date)<<"\">"<<cell.date->day<<"</time>";
    o<<"</td>";
    if(cell.column==6) o<<"</tr>";
  }
  o<<"</tbody></table></main></body></html>\n";
  return o.str();
}

// Physical page coordinates respect each margin independently.
inline std::optional<std::string> render_month_svg(int y,int m,const render_options& opt={}) {
  const auto model=detail::make_render_model(y,m,opt);
  if(!model) return std::nullopt;
  const auto& g=model->metrics;
  const auto n=detail::render_number;
  const double x=opt.page.margins.left, top=opt.page.margins.top;
  const double grid_top=top+opt.page.title_height+opt.page.weekday_header_height;
  const double title_font=std::min({6.0,opt.page.title_height*.65,g.printable_width_mm/18.0});
  const double weekday_font=std::min({3.5,opt.page.weekday_header_height*.65,g.cell_width_mm/3.5});
  const double day_font=std::min({4.0,g.cell_height_mm*.5,g.cell_width_mm*.35});
  std::ostringstream o;
  o.imbue(std::locale::classic());
  o<<"<svg xmlns=\"http://www.w3.org/2000/svg\" role=\"img\" aria-labelledby=\"calendar-title\" xml:lang=\""
    <<model->language->code<<"\" width=\""<<n(g.page_width_mm)<<"mm\" height=\""<<n(g.page_height_mm)
    <<"mm\" viewBox=\"0 0 "<<n(g.page_width_mm)<<' '<<n(g.page_height_mm)<<"\"><title id=\"calendar-title\">"
    <<model->title<<"</title><rect width=\"100%\" height=\"100%\" fill=\"white\"/>"
    <<"<g font-family=\"sans-serif\" fill=\"#111\"><text x=\""<<n(x)<<"\" y=\""<<n(top+title_font)
    <<"\" font-weight=\"bold\" font-size=\""<<n(title_font)<<"\">"<<model->title<<"</text>";
  for(int col=0;col<7;++col) {
    const auto index=static_cast<std::size_t>((static_cast<int>(opt.start)+col)%7);
    o<<"<text x=\""<<n(x+(col+.5)*g.cell_width_mm)<<"\" y=\""<<n(grid_top-opt.page.weekday_header_height*.25)
      <<"\" text-anchor=\"middle\" font-size=\""<<n(weekday_font)<<"\">"<<model->language->short_weekdays[index]<<"</text>";
  }
  for(const auto& cell:model->cells) {
    const double cx=x+cell.column*g.cell_width_mm, cy=grid_top+cell.row*g.cell_height_mm;
    o<<"<rect x=\""<<n(cx)<<"\" y=\""<<n(cy)<<"\" width=\""<<n(g.cell_width_mm)<<"\" height=\""<<n(g.cell_height_mm)
      <<"\" fill=\"none\" stroke=\"#64748b\" stroke-width=\"0.2\"/>";
    if(cell.date) o<<"<text x=\""<<n(cx+g.cell_width_mm*.08)<<"\" y=\""<<n(cy+day_font+g.cell_height_mm*.08)
      <<"\" font-size=\""<<n(day_font)<<"\" fill=\""<<(cell.relation==cell_relation::current_month?"#111":"#555")
      <<"\">"<<cell.date->day<<"</text>";
  }
  o<<"</g></svg>\n";
  return o.str();
}
}
