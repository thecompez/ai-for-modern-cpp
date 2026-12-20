cmake_minimum_required(VERSION 4.5)

if(NOT IS_DIRECTORY "${PROBE_BUILD_DIR}")
    message(FATAL_ERROR "Point PROBE_BUILD_DIR at a configured feature-probe build")
endif()
get_filename_component(cmakeBin "${CMAKE_COMMAND}" DIRECTORY)
find_program(ctest NAMES ctest HINTS "${cmakeBin}" NO_DEFAULT_PATH REQUIRED)

foreach(target IN ITEMS
    cxx26_inplace_vector
    cxx26_reflection_headers
    cxx26_reflection_import
)
    execute_process(
        COMMAND "${CMAKE_COMMAND}" --build "${PROBE_BUILD_DIR}" --target "${target}" --parallel 2
        RESULT_VARIABLE status OUTPUT_VARIABLE buildOutput ERROR_VARIABLE buildErrors
    )
    if(NOT status EQUAL 0)
        message(STATUS "FEATURE ${target}=BUILD_BLOCKED")
        message("${buildOutput}${buildErrors}")
        continue()
    endif()

    string(REGEX REPLACE "^cxx26_" "" testName "${target}")
    execute_process(
        COMMAND "${ctest}" --test-dir "${PROBE_BUILD_DIR}" -R "^cxx26[.]${testName}$" --output-on-failure --no-tests=error
        RESULT_VARIABLE status OUTPUT_VARIABLE testOutput ERROR_VARIABLE testErrors
    )
    if(status EQUAL 0)
        message(STATUS "FEATURE ${target}=PASS")
    else()
        message(STATUS "FEATURE ${target}=RUNTIME_BLOCKED")
        message("${testOutput}${testErrors}")
    endif()
endforeach()
