cmake_minimum_required(VERSION 4.5)

if(NOT DEFINED CXX OR NOT IS_ABSOLUTE "${CXX}" OR NOT EXISTS "${CXX}")
    message(FATAL_ERROR "Pass -DCXX=<absolute path to the selected compiler>")
endif()
if(NOT DEFINED RUN_ROOT OR NOT IS_ABSOLUTE "${RUN_ROOT}" OR EXISTS "${RUN_ROOT}")
    message(FATAL_ERROR "Pass -DRUN_ROOT=<new absolute directory>; existing builds are not reused")
endif()
if(NOT DEFINED JOBS)
    set(JOBS 3)
endif()
if(JOBS LESS 2)
    message(FATAL_ERROR "Use at least two jobs for the parallel qualification")
endif()
set(configureOptions)
if(DEFINED NINJA)
    list(APPEND configureOptions "-DCMAKE_MAKE_PROGRAM=${NINJA}")
endif()
if(DEFINED TOOLCHAIN)
    list(APPEND configureOptions "-DCMAKE_TOOLCHAIN_FILE=${TOOLCHAIN}")
endif()
if(DEFINED EMULATOR)
    list(APPEND configureOptions "-DCMAKE_CROSSCOMPILING_EMULATOR=${EMULATOR}")
endif()
if(DEFINED STDLIB_MODULES_JSON)
    if(NOT IS_ABSOLUTE "${STDLIB_MODULES_JSON}" OR NOT EXISTS "${STDLIB_MODULES_JSON}")
        message(FATAL_ERROR "Use an absolute path to an existing verified vendor manifest")
    endif()
    list(APPEND configureOptions "-DCMAKE_CXX_STDLIB_MODULES_JSON=${STDLIB_MODULES_JSON}")
endif()
get_filename_component(bin "${CMAKE_COMMAND}" DIRECTORY)
find_program(ctest NAMES ctest HINTS "${bin}" NO_DEFAULT_PATH REQUIRED)
execute_process(COMMAND "${CXX}" --version OUTPUT_VARIABLE version RESULT_VARIABLE versionStatus)
if(versionStatus EQUAL 0)
    message(STATUS "Selected compiler: ${version}")
else()
    message(STATUS "Selected compiler path: ${CXX}; see CMake's identified version below")
endif()

foreach(standard IN ITEMS 23 26)
    set(source "${RUN_ROOT}/source-${standard}")
    set(build "${RUN_ROOT}/build-${standard}")
    file(MAKE_DIRECTORY "${source}")
    foreach(name IN ITEMS
        CMakeLists.txt std_vector.cpp std_compat.cpp std_macro_boundary.cpp
        std_macro_absence.cpp std_named.cppm std_values.cppm std_named_impl.cpp
        std_named_consumer.cpp std_cxx26.cpp)
        file(COPY_FILE "${CMAKE_CURRENT_LIST_DIR}/${name}" "${source}/${name}")
    endforeach()
    execute_process(
        COMMAND "${CMAKE_COMMAND}" -S "${source}" -B "${build}" -G Ninja
            "-DCMAKE_CXX_COMPILER=${CXX}" "-DAIMCPP_PROBE_STANDARD=${standard}"
            -DCMAKE_BUILD_TYPE=Debug ${configureOptions}
        COMMAND_ERROR_IS_FATAL ANY)
    execute_process(COMMAND "${CMAKE_COMMAND}" --build "${build}" --parallel "${JOBS}" --verbose
        COMMAND_ERROR_IS_FATAL ANY)
    execute_process(COMMAND "${ctest}" --test-dir "${build}" --output-on-failure --no-tests=error
        COMMAND_ERROR_IS_FATAL ANY)

    # Edit a private implementation unit, not the stdlib or a module interface.
    file(APPEND "${source}/std_named_impl.cpp" "\n// Incremental qualification edit.\n")
    execute_process(COMMAND "${CMAKE_COMMAND}" --build "${build}" --parallel "${JOBS}" --verbose
        COMMAND_ERROR_IS_FATAL ANY)
    execute_process(COMMAND "${ctest}" --test-dir "${build}" --output-on-failure --no-tests=error
        COMMAND_ERROR_IS_FATAL ANY)
    execute_process(COMMAND "${CMAKE_COMMAND}" --build "${build}" --parallel "${JOBS}"
        COMMAND_ERROR_IS_FATAL ANY)
endforeach()
