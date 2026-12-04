cmake_minimum_required(VERSION 3.20)
project(CalendarLayoutConsumer LANGUAGES CXX)
find_package(BetaCalendarsCalendarLayout CONFIG REQUIRED)
add_executable(calendar-layout-consumer main.cpp)
target_link_libraries(calendar-layout-consumer PRIVATE BetaCalendars::CalendarLayout)

enable_testing()
add_test(NAME installed-consumer COMMAND calendar-layout-consumer)
