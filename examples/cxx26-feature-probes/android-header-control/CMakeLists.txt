cmake_minimum_required(VERSION 4.4)
project(AndroidHeaderControl LANGUAGES CXX)

option(AIMCPP_PROBE_IMPORT_STD "Use the standard module instead of textual headers" OFF)
if(AIMCPP_PROBE_IMPORT_STD AND CMAKE_VERSION VERSION_LESS 4.5)
    message(FATAL_ERROR "The import std control requires native CMake 4.5 or later")
endif()

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_SCAN_FOR_MODULES ON)

add_library(header_control_core STATIC)
target_sources(header_control_core
    PUBLIC FILE_SET CXX_MODULES FILES core.cppm
    PRIVATE core.cpp
)
target_compile_definitions(header_control_core PRIVATE
    "AIMCPP_PROBE_IMPORT_STD=$<BOOL:${AIMCPP_PROBE_IMPORT_STD}>")

add_executable(header_control main.cpp)
target_link_libraries(header_control PRIVATE header_control_core)

include(CTest)
if(BUILD_TESTING AND NOT CMAKE_CROSSCOMPILING)
    add_test(NAME portable_std_boundary COMMAND header_control)
endif()
