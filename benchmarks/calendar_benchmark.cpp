#include <betacalendars/calendar_layout.hpp>
#include <betacalendars/iso_week.hpp>
#include <betacalendars/julian.hpp>
#include <betacalendars/planning.hpp>
#include <chrono>
#include <cstdlib>
#include <cstdint>
#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <string>
#include <locale>

using namespace betacalendars::calendar_layout;
using clock_type=std::chrono::steady_clock;

template<class Fn>
void measure(const char* name,int operations,Fn fn) {
  const auto start=clock_type::now();
  std::uint64_t checksum=0;
  for(int i=0;i<operations;++i)checksum+=fn(i);
  const auto elapsed=std::chrono::duration<double,std::milli>(clock_type::now()-start).count();
  if(checksum==0)throw std::runtime_error("unexpected zero checksum");
  std::cout<<name<<','<<operations<<','<<std::fixed<<std::setprecision(3)
           <<elapsed<<','<<checksum<<'\n';
}

int main(int argc,char**argv) {
  try {
    int iterations=200000;
    if(argc>2)throw std::invalid_argument("usage: calendar-benchmark [iterations]");
    if(argc==2) {
      std::size_t consumed=0;
      iterations=std::stoi(argv[1],&consumed);
      if(consumed!=std::string(argv[1]).size()||iterations<100||iterations>10000000)
        throw std::invalid_argument("iterations must be 100..10000000");
    }
    std::cout.imbue(std::locale::classic());
    std::cout<<"operation,iterations,elapsed_ms,checksum\n";
    measure("iso_week_round_trip",iterations,[](int i){
      const auto d=civil_from_day_index((i*137LL)%3652059);
      if(!d)throw std::runtime_error("invalid benchmark date");
      const auto w=iso_week_of(*d);
      if(!w)throw std::runtime_error("invalid ISO week");
      const auto back=civil_from_iso_week(*w);
      if(!back||back->year!=d->year||back->month!=d->month||back->day!=d->day)
        throw std::runtime_error("ISO round trip failed");
      return static_cast<std::uint64_t>(*civil_day_index(*back)+1);
    });
    measure("julian_day_round_trip",iterations,[](int i){
      const auto d=civil_from_day_index((i*149LL)%3652059);
      const auto jdn=gregorian_to_jdn(*d);
      const auto back=gregorian_from_jdn(*jdn);
      if(!back||civil_day_index(*back)!=civil_day_index(*d))
        throw std::runtime_error("JDN round trip failed");
      return static_cast<std::uint64_t>(*jdn);
    });
    measure("month_grid",iterations,[](int i){
      const int y=1+i%9999, m=1+i%12;
      const auto g=month_grid(y,m,static_cast<week_start>(i%7),grid_mode::fixed_six_weeks);
      if(!g||g.value().size()!=42)throw std::runtime_error("grid failed");
      std::uint64_t sum=0;
      for(const auto& c:g.value())if(c.date)sum+=static_cast<unsigned>(c.date->day);
      return sum;
    });
    measure("business_day_count",iterations,[](int i){
      const int y=1+i%9999,m=1+i%12;
      const auto count=business_days_between({y,m,1},{y,m,days_in_month(y,m)});
      if(!count||*count<20||*count>23)throw std::runtime_error("business count failed");
      return static_cast<std::uint64_t>(*count);
    });
    return 0;
  }catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
