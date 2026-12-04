#include <limits>
#include <iostream>
extern "C" {
int betacal_jdn(int,int,int) noexcept;
int betacal_iso_week_code(int,int,int) noexcept;
int betacal_add_days(int,int,int,int) noexcept;
int betacal_month_rows(int,int,int) noexcept;
}
#define CHECK(x) do { if(!(x)){std::cerr<<"Failed: "<<#x<<'\n';return 1;} } while(false)
int main(){
  CHECK(betacal_jdn(2000,1,1)==2451545);
  CHECK(betacal_jdn(1900,2,29)==-1);
  CHECK(betacal_iso_week_code(2027,1,1)==2026535);
  CHECK(betacal_iso_week_code(0,1,1)==-1);
  CHECK(betacal_add_days(2024,2,29,1)==20240301);
  CHECK(betacal_add_days(1,1,1,-1)==-1);
  CHECK(betacal_add_days(9999,12,31,1)==-1);
  CHECK(betacal_add_days(2027,1,1,std::numeric_limits<int>::min())==-1);
  CHECK(betacal_month_rows(2027,1,0)==5);
  CHECK(betacal_month_rows(2027,1,6)==6);
  CHECK(betacal_month_rows(2027,13,0)==-1);
  CHECK(betacal_month_rows(2027,1,7)==-1);
  std::cout<<"Scalar C ABI tests passed\n";
}
