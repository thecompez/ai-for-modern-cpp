cmake_minimum_required(VERSION 4.5)
project(Starter VERSION 0.1.0 LANGUAGES NONE)

include(cmake/StdlibManifest.cmake)
starter_configure_libcxx_manifest()
if(CMAKE_SYSTEM_NAME STREQUAL "Android")
    # Do not let native discovery silently select the build host's GNU STL.
    if(NOT CMAKE_CXX_STDLIB_MODULES_JSON)
        message(FATAL_ERROR
            "Android import std requires the original libc++ module manifest for the selected NDK target and ABI. "
            "No Android-target manifest was supplied. Do not use the build host's manifest.")
    endif()
endif()
enable_language(CXX)

if(NOT CMAKE_GENERATOR MATCHES "^(Ninja|Ninja Multi-Config)$")
    message(FATAL_ERROR "The import-std starter requires Ninja or Ninja Multi-Config")
endif()

set(STARTER_CXX_STANDARD 26 CACHE STRING "Use C++26; select C++23 only for an explicit comparison")
if(NOT STARTER_CXX_STANDARD MATCHES "^(23|26)$")
    message(FATAL_ERROR "Select STARTER_CXX_STANDARD=23 or 26")
endif()
set(CMAKE_CXX_STANDARD "${STARTER_CXX_STANDARD}")
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_SCAN_FOR_MODULES ON)

add_library(starter_core STATIC)
target_sources(starter_core
    PUBLIC FILE_SET CXX_MODULES FILES src/core.cppm
    PRIVATE src/core.cpp
)

add_executable(starter src/main.cpp)
target_link_libraries(starter PRIVATE starter_core)
if(CMAKE_SYSTEM_NAME STREQUAL "Emscripten")
    configure_file(browser-smoke.html browser-smoke.html COPYONLY)
endif()

include(CTest)
if(BUILD_TESTING)
    add_test(NAME starter.run COMMAND starter)
endif()
