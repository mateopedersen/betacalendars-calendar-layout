cmake_minimum_required(VERSION 3.20)
project(BetaCalendarsCalendarLayout VERSION 0.2.0 LANGUAGES CXX)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

add_library(betacalendars-calendar-layout INTERFACE)
add_library(BetaCalendars::CalendarLayout ALIAS betacalendars-calendar-layout)
set_target_properties(betacalendars-calendar-layout PROPERTIES EXPORT_NAME CalendarLayout)
target_compile_features(betacalendars-calendar-layout INTERFACE cxx_std_17)
target_include_directories(betacalendars-calendar-layout INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)

option(BETACALENDARS_BUILD_TESTS "Build the self-contained test suite" OFF)
option(BETACALENDARS_BUILD_TOOLS "Build the optional command-line tool" OFF)
if(BETACALENDARS_BUILD_TESTS)
  enable_testing()
  add_executable(calendar-layout-tests tests/test_calendar_layout.cpp)
  target_link_libraries(calendar-layout-tests PRIVATE BetaCalendars::CalendarLayout)
  add_test(NAME calendar-layout-tests COMMAND calendar-layout-tests)
  add_executable(iso-week-tests tests/test_iso_week.cpp)
  target_link_libraries(iso-week-tests PRIVATE BetaCalendars::CalendarLayout)
  add_test(NAME iso-week-tests COMMAND iso-week-tests)
  add_executable(planning-tests tests/test_planning.cpp)
  target_link_libraries(planning-tests PRIVATE BetaCalendars::CalendarLayout)
  add_test(NAME planning-tests COMMAND planning-tests)
endif()
if(BETACALENDARS_BUILD_TOOLS)
  add_executable(betacal tools/betacal-layout.cpp)
  target_link_libraries(betacal PRIVATE BetaCalendars::CalendarLayout)
  target_compile_definitions(betacal PRIVATE BETACAL_VERSION="${PROJECT_VERSION}")
  install(TARGETS betacal RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

  # Keep the original command name available for existing package users.
  add_executable(betacal-layout tools/betacal-layout.cpp)
  target_link_libraries(betacal-layout PRIVATE BetaCalendars::CalendarLayout)
  target_compile_definitions(betacal-layout PRIVATE BETACAL_VERSION="${PROJECT_VERSION}")
  install(TARGETS betacal-layout RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
  if(BETACALENDARS_BUILD_TESTS)
    add_test(NAME cli-version COMMAND betacal --version)
    set_tests_properties(cli-version PROPERTIES PASS_REGULAR_EXPRESSION "betacal ${PROJECT_VERSION}")
    add_test(NAME cli-legacy-name COMMAND betacal-layout --version)
    set_tests_properties(cli-legacy-name PROPERTIES PASS_REGULAR_EXPRESSION "betacal ${PROJECT_VERSION}")
    add_test(NAME cli-january-2027 COMMAND betacal month --year 2027 --month 1 --week-start monday --grid natural --format json)
    add_test(NAME cli-blank-a4 COMMAND betacal blank --rows 6 --paper a4 --orientation landscape --format svg)
    add_test(NAME cli-inspect-boundary COMMAND betacal inspect --year 2026 --format text)
    set_tests_properties(cli-inspect-boundary PROPERTIES PASS_REGULAR_EXPRESSION "2026-12-31.*2027-01-01")
    add_test(NAME cli-iso-week-boundary COMMAND betacal iso-week --year 2027 --month 1 --day 1)
    set_tests_properties(cli-iso-week-boundary PROPERTIES PASS_REGULAR_EXPRESSION "2027-01-01 = 2026-W53-5")
    add_test(NAME cli-iso-week-invalid COMMAND betacal iso-week --year 2027 --month 2 --day 29)
    set_tests_properties(cli-iso-week-invalid PROPERTIES WILL_FAIL TRUE)
    add_test(NAME cli-julian-conversion COMMAND betacal julian --year 2027 --month 1 --day 1)
    set_tests_properties(cli-julian-conversion PROPERTIES PASS_REGULAR_EXPRESSION "2026-12-19")
    add_test(NAME cli-julian-invalid COMMAND betacal julian --year 1900 --month 2 --day 29)
    set_tests_properties(cli-julian-invalid PROPERTIES WILL_FAIL TRUE)
    add_test(NAME cli-business-days COMMAND betacal business-days --year 2027 --month 1 --day 1 --end-year 2027 --end-month 1 --end-day 7)
    set_tests_properties(cli-business-days PROPERTIES PASS_REGULAR_EXPRESSION "5 business days")
    add_test(NAME cli-exhaustive-validation COMMAND betacal validate --from-year 1900 --to-year 2100)
  endif()
endif()

install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(TARGETS betacalendars-calendar-layout EXPORT BetaCalendarsCalendarLayoutTargets)
install(EXPORT BetaCalendarsCalendarLayoutTargets
  FILE BetaCalendarsCalendarLayoutTargets.cmake
  NAMESPACE BetaCalendars:: DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/BetaCalendarsCalendarLayout)
configure_package_config_file(cmake/BetaCalendarsCalendarLayoutConfig.cmake.in
  ${CMAKE_CURRENT_BINARY_DIR}/BetaCalendarsCalendarLayoutConfig.cmake
  INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/BetaCalendarsCalendarLayout)
write_basic_package_version_file(${CMAKE_CURRENT_BINARY_DIR}/BetaCalendarsCalendarLayoutConfigVersion.cmake
  VERSION ${PROJECT_VERSION} COMPATIBILITY SameMajorVersion)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/BetaCalendarsCalendarLayoutConfig.cmake
              ${CMAKE_CURRENT_BINARY_DIR}/BetaCalendarsCalendarLayoutConfigVersion.cmake
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/BetaCalendarsCalendarLayout)
