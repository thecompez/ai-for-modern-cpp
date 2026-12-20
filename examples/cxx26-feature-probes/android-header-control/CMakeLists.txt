cmake_minimum_required(VERSION 4.4)
project(AndroidHeaderControl LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_SCAN_FOR_MODULES ON)

add_library(header_control_core STATIC)
target_sources(header_control_core
    PUBLIC FILE_SET CXX_MODULES FILES core.cppm
    PRIVATE core.cpp
)

add_executable(header_control main.cpp)
target_link_libraries(header_control PRIVATE header_control_core)
