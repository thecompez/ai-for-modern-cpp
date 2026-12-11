cmake_minimum_required(VERSION 3.20)
file(READ "${MANIFEST}" policy)
string(JSON policy SET "${policy}" targets aimcpp_architecture_application "[\"@cmake_cxx_std@synth_0\"]")
string(JSON policy SET "${policy}" modules example.application "[]")
string(RANDOM LENGTH 12 ALPHABET abcdef0123456789 token)
set(path "${BUILD}/forbidden-${token}.json")
file(WRITE "${path}" "${policy}")
execute_process(COMMAND "${CMAKE_COMMAND}" "-DMANIFEST=${path}" "-DBUILD=${BUILD}"
    "-DCONFIG=${CONFIG}" -P "${CMAKE_CURRENT_LIST_DIR}/../scripts/check-build-architecture.cmake"
    RESULT_VARIABLE result OUTPUT_VARIABLE output ERROR_VARIABLE errors TIMEOUT 30)
file(REMOVE "${path}")
string(REGEX REPLACE "[ \t\r\n]+" " " normalized "${errors}")
if(result EQUAL 0 OR NOT normalized MATCHES "codemodel: forbidden edge aimcpp_architecture_application -> aimcpp_architecture_domain" OR
   NOT normalized MATCHES "compiler scan: forbidden edge example.application -> example.domain")
    message(FATAL_ERROR "Expected both actual-graph violations: ${output}\n${errors}")
endif()
message(STATUS "Actual target and compiler import violations correctly rejected")
