cmake_minimum_required(VERSION 3.20)
# Verify the actual CPack archive.
if(NOT DEFINED PACKAGE_DIR OR NOT DEFINED EXPECTED_VERSION)
  message(FATAL_ERROR "PACKAGE_DIR and EXPECTED_VERSION are required")
endif()
if(NOT EXPECTED_VERSION MATCHES "^[0-9]+[.][0-9]+[.][0-9]+$")
  message(FATAL_ERROR "EXPECTED_VERSION must be a full major.minor.patch string; received [${EXPECTED_VERSION}]")
endif()
message(STATUS "Verifying portable package version: ${EXPECTED_VERSION}")
file(GLOB archives "${PACKAGE_DIR}/*.zip")
list(LENGTH archives archive_count)
if(NOT archive_count EQUAL 1)
  message(FATAL_ERROR "Expected exactly one portable ZIP; found ${archive_count}")
endif()
list(GET archives 0 archive)
set(verify_dir "${PACKAGE_DIR}/verify")
file(REMOVE_RECURSE "${verify_dir}")
file(MAKE_DIRECTORY "${verify_dir}")
file(ARCHIVE_EXTRACT INPUT "${archive}" DESTINATION "${verify_dir}")
file(GLOB_RECURSE entries LIST_DIRECTORIES FALSE "${verify_dir}/*")
set(cli "")
set(legacy "")
set(has_header FALSE)
set(has_cmake FALSE)
set(has_license FALSE)
foreach(entry IN LISTS entries)
  if(entry MATCHES "/bin/betacal([.]exe)?$")
    set(cli "${entry}")
  elseif(entry MATCHES "/bin/betacal-layout([.]exe)?$")
    set(legacy "${entry}")
  elseif(entry MATCHES "/include/betacalendars/iso_week[.]hpp$")
    set(has_header TRUE)
  elseif(entry MATCHES "/BetaCalendarsCalendarLayoutConfig[.]cmake$")
    set(has_cmake TRUE)
  elseif(entry MATCHES "/share/betacalendars-calendar-layout/LICENSE$")
    set(has_license TRUE)
  endif()
endforeach()
if(NOT cli OR NOT legacy OR NOT has_header OR NOT has_cmake OR NOT has_license)
  message(FATAL_ERROR "Portable archive is missing required executable, header, config or license")
endif()
# Windows console programs may emit CRLF or retain a trailing CR.
# Normalize line endings and surrounding whitespace, not the actual value.
function(check_packaged_command executable expected)
  execute_process(
    COMMAND "${executable}" ${ARGN}
    RESULT_VARIABLE result
    OUTPUT_VARIABLE output
    ERROR_VARIABLE error
    ENCODING UTF-8
    TIMEOUT 30
  )
  string(REPLACE "\r\n" "\n" normalized "${output}")
  string(STRIP "${normalized}" normalized)
  if(NOT "${result}" STREQUAL "0" OR NOT "${normalized}" STREQUAL "${expected}")
    string(HEX "${output}" output_hex)
    message(FATAL_ERROR
      "Packaged command failed: ${executable} ${ARGN}\n"
      "Exit: [${result}]\nExpected: [${expected}]\n"
      "Actual: [${normalized}]\nRaw stdout hex: ${output_hex}\nStderr: [${error}]")
  endif()
endfunction()

foreach(executable IN ITEMS "${cli}" "${legacy}")
  check_packaged_command("${executable}" "betacal ${EXPECTED_VERSION}" --version)
endforeach()
check_packaged_command("${cli}" "2027-01-01 = 2026-W53-5" iso-week --year 2027 --month 1 --day 1)
get_filename_component(name "${archive}" NAME)
file(SHA256 "${archive}" checksum)
file(WRITE "${archive}.sha256" "${checksum}  ${name}\n")
message(STATUS "Verified portable package: ${name}; SHA-256: ${checksum}")
file(REMOVE_RECURSE "${verify_dir}")
