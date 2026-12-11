# Test exact API and feature macros independently of compiler version.
include(CheckCXXSourceCompiles)
include(CMakePushCheckState)
option(AIMCPP_REQUIRE_HIVE "Require the exercised standard hive API" OFF)
option(AIMCPP_REQUIRE_EMBED "Require the exercised standard embed directive" OFF)
option(AIMCPP_ENABLE_EMBED_PREVIEW "Allow tested embed extension without the standard macro" OFF)

set(_hive_source "${CMAKE_CURRENT_SOURCE_DIR}/tests/fixtures/hive/hive_tests.cpp")
file(READ "${_hive_source}" _hive_probe)
cmake_push_check_state(RESET)
set(CMAKE_REQUIRED_DEFINITIONS -DAIMCPP_USE_HIVE=1)
check_cxx_source_compiles("${_hive_probe}" AIMCPP_HIVE_API_AVAILABLE)
check_cxx_source_compiles([=[
    #include <hive>
    #if !defined(__cpp_lib_hive) || __cpp_lib_hive < 202502L
    #error "Standard hive feature macro unavailable"
    #endif
    int main() {}
]=] AIMCPP_HIVE_MACRO_AVAILABLE)
cmake_pop_check_state()

foreach(backend IN ITEMS selected fallback)
    add_executable(aimcpp_hive_${backend}_tests "${_hive_source}")
    set_property(TARGET aimcpp_hive_${backend}_tests PROPERTY CXX_SCAN_FOR_MODULES OFF)
    add_test(NAME hive_${backend}_tests COMMAND aimcpp_hive_${backend}_tests)
endforeach()
if(AIMCPP_HIVE_API_AVAILABLE AND AIMCPP_HIVE_MACRO_AVAILABLE)
    target_compile_definitions(aimcpp_hive_selected_tests PRIVATE AIMCPP_USE_HIVE=1)
    message(STATUS "AIMCPP_HIVE=STANDARD API compile/link and macro verified; run CTest")
elseif(AIMCPP_REQUIRE_HIVE)
    message(FATAL_ERROR "Required hive API unavailable")
else()
    message(STATUS "AIMCPP_HIVE=FALLBACK (native hive NOT VERIFIED)")
endif()

set(_embed_dir "${CMAKE_CURRENT_SOURCE_DIR}/tests/fixtures/embed")
set(_embed_generated "${CMAKE_CURRENT_BINARY_DIR}/embed-reference")
file(MAKE_DIRECTORY "${_embed_generated}")
file(CONFIGURE OUTPUT "${_embed_generated}/empty.bin" CONTENT "")
if(EXISTS "${_embed_generated}/missing.bin")
    message(FATAL_ERROR "The missing-resource probe path must not exist")
endif()
set(_embed_resource "${_embed_dir}/resource.bin")
file(SIZE "${_embed_resource}" _embed_size)
if(_embed_size GREATER 65536)
    message(FATAL_ERROR "Embedded resource exceeds the fixture size budget")
endif()
set(_embed_include "${_embed_generated}/resource.inc")
set(_embed_definitions
    AIMCPP_EMBED_RESOURCE="${_embed_resource}"
    AIMCPP_EMBED_EMPTY="${_embed_generated}/empty.bin"
    AIMCPP_EMBED_MISSING="${_embed_generated}/missing.bin")

file(READ "${_embed_dir}/embed_tests.cpp" _embed_probe)
cmake_push_check_state(RESET)
set(CMAKE_REQUIRED_DEFINITIONS -DAIMCPP_USE_EMBED=1)
foreach(definition IN LISTS _embed_definitions)
    list(APPEND CMAKE_REQUIRED_DEFINITIONS "-D${definition}")
endforeach()
check_cxx_source_compiles("${_embed_probe}" AIMCPP_EMBED_API_AVAILABLE)
check_cxx_source_compiles([=[
    #if !defined(__cpp_pp_embed) || __cpp_pp_embed < 202502L
    #error "Standard embed feature macro unavailable"
    #endif
    int main() {}
]=] AIMCPP_EMBED_MACRO_AVAILABLE)
cmake_pop_check_state()

add_custom_command(OUTPUT "${_embed_include}"
    COMMAND "${CMAKE_COMMAND}" "-DINPUT=${_embed_resource}" "-DOUTPUT=${_embed_include}"
        -P "${_embed_dir}/generate_bytes.cmake"
    DEPENDS "${_embed_resource}" "${_embed_dir}/generate_bytes.cmake"
    VERBATIM)
add_custom_target(aimcpp_embed_generated DEPENDS "${_embed_include}")
# Explicit dependencies cover compilers which do not emit embed depfile entries.
set_source_files_properties("${_embed_dir}/embed_tests.cpp" PROPERTIES
    OBJECT_DEPENDS "${_embed_resource};${_embed_generated}/empty.bin;${_embed_include}")
foreach(backend IN ITEMS selected fallback)
    add_executable(aimcpp_embed_${backend}_tests "${_embed_dir}/embed_tests.cpp")
    add_dependencies(aimcpp_embed_${backend}_tests aimcpp_embed_generated)
    target_include_directories(aimcpp_embed_${backend}_tests PRIVATE "${_embed_generated}")
    set_property(TARGET aimcpp_embed_${backend}_tests PROPERTY CXX_SCAN_FOR_MODULES OFF)
    add_test(NAME embed_${backend}_tests COMMAND aimcpp_embed_${backend}_tests)
endforeach()
set(_aimcpp_embed_native OFF)
if(AIMCPP_EMBED_API_AVAILABLE AND AIMCPP_EMBED_MACRO_AVAILABLE)
    set(_aimcpp_embed_native ON)
    target_compile_definitions(aimcpp_embed_selected_tests PRIVATE AIMCPP_USE_EMBED=1 ${_embed_definitions})
    message(STATUS "AIMCPP_EMBED=STANDARD API compile/link and macro verified; run CTest")
elseif(AIMCPP_REQUIRE_EMBED)
    message(FATAL_ERROR "Required standard embed API unavailable")
elseif(AIMCPP_EMBED_API_AVAILABLE AND AIMCPP_ENABLE_EMBED_PREVIEW)
    set(_aimcpp_embed_native ON)
    target_compile_definitions(aimcpp_embed_selected_tests PRIVATE
        AIMCPP_USE_EMBED=1 AIMCPP_EMBED_PREVIEW=1 ${_embed_definitions})
    message(STATUS "AIMCPP_EMBED=PREVIEW compile/link verified; macro unavailable")
else()
    message(STATUS "AIMCPP_EMBED=FALLBACK (native embed NOT VERIFIED or preview disabled)")
endif()
add_test(NAME embed_generator_tests COMMAND "${CMAKE_COMMAND}"
    -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/embed_generator_tests.cmake")
