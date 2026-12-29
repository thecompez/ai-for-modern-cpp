cmake_minimum_required(VERSION 3.20)

if(DEFINED PROJECT_ROOT)
    get_filename_component(root "${PROJECT_ROOT}" ABSOLUTE)
else()
    get_filename_component(root "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)
endif()

find_program(formatter NAMES clang-format-18 REQUIRED)
execute_process(
    COMMAND "${formatter}" --version
    OUTPUT_VARIABLE version
    COMMAND_ERROR_IS_FATAL ANY
)
if(NOT version MATCHES "version 18\\.")
    message(FATAL_ERROR "Expected clang-format 18.x: ${version}")
endif()

include("${root}/tests/formatter_layout_tests.cmake")

if(NOT DEFINED AUDIT OR NOT EXISTS "${AUDIT}")
    message(FATAL_ERROR "Build tools/source_audit and pass -DAUDIT=<executable>")
endif()

if(DEFINED SOURCES)
    set(sources ${SOURCES})
else()
    execute_process(
        COMMAND git ls-files
        WORKING_DIRECTORY "${root}"
        OUTPUT_VARIABLE tracked
        OUTPUT_STRIP_TRAILING_WHITESPACE
        COMMAND_ERROR_IS_FATAL ANY
    )
    string(REPLACE "\\n" ";" tracked "${tracked}")
    foreach(path IN LISTS tracked)
        if(path MATCHES "\\.(cppm|cpp|hpp|h)$" AND
           NOT path MATCHES "(^|/)(vendor|third_party|external|generated|build)(/|$)")
            list(APPEND sources "${root}/${path}")
        endif()
    endforeach()
endif()

if(NOT sources)
    message(FATAL_ERROR "No project-owned C++ sources selected")
endif()

if(APPLY)
    set(flags -i)
else()
    set(flags --dry-run --Werror)
endif()

execute_process(
    COMMAND "${formatter}" --style=file ${flags} ${sources}
    WORKING_DIRECTORY "${root}"
    COMMAND_ERROR_IS_FATAL ANY
)
execute_process(
    COMMAND "${AUDIT}" layout ${sources}
    WORKING_DIRECTORY "${root}"
    COMMAND_ERROR_IS_FATAL ANY
)

list(LENGTH sources count)
message(STATUS "Source layout verified for ${count} C++ files")
