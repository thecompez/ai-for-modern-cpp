cmake_minimum_required(VERSION 4.5)
project(QtImportStd LANGUAGES CXX)

if(NOT CMAKE_GENERATOR MATCHES "^Ninja( Multi-Config)?$")
    message(FATAL_ERROR "Use Ninja or Ninja Multi-Config for this qualification")
endif()

set(QT_IMPORT_STD_STANDARD 26 CACHE STRING "C++ language mode; use 23 for a control comparison")
if(NOT QT_IMPORT_STD_STANDARD MATCHES "^(23|26)$")
    message(FATAL_ERROR "Select QT_IMPORT_STD_STANDARD=23 or 26")
endif()
set(CMAKE_CXX_STANDARD "${QT_IMPORT_STD_STANDARD}")
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_SCAN_FOR_MODULES ON)

find_package(Qt6 6.12 REQUIRED COMPONENTS Quick Qml)
qt_standard_project_setup(REQUIRES 6.12)

add_library(qualification_core STATIC)
target_sources(qualification_core
    PUBLIC FILE_SET CXX_MODULES FILES src/core.cppm
    PRIVATE src/core.cpp
)

qt_add_executable(qt_import_std src/main.cpp)
qt_add_qml_module(qt_import_std
    URI ImportStdProbe
    QML_FILES Main.qml
    SOURCES src/result_bridge.cpp src/result_bridge.hpp
)
target_include_directories(qt_import_std PRIVATE src)
target_link_libraries(qt_import_std PRIVATE qualification_core Qt6::Quick Qt6::Qml)

include(CTest)
if(BUILD_TESTING AND NOT CMAKE_CROSSCOMPILING)
    add_executable(qt_import_std_core_test tests/core_test.cpp)
    target_link_libraries(qt_import_std_core_test PRIVATE qualification_core)
    add_test(NAME qt_import_std.core COMMAND qt_import_std_core_test)

    add_test(NAME qt_import_std.qml COMMAND qt_import_std --smoke)
    set_tests_properties(qt_import_std.qml PROPERTIES
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen;QT_QUICK_BACKEND=software"
        TIMEOUT 20
    )
endif()
