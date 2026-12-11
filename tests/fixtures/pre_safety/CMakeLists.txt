cmake_minimum_required(VERSION 3.30)
project(aimcpp_pre_safety_fixture LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
set(CMAKE_CXX_MODULE_STD OFF)
include("${CMAKE_CURRENT_LIST_DIR}/../../../cmake/AimcppPreSafety.cmake")
enable_testing()
add_executable(safe good.cpp)
aimcpp_enable_pre_safety(safe)
add_test(NAME pre_safety_good COMMAND safe)
set_tests_properties(pre_safety_good PROPERTIES TIMEOUT 20)
if(ENABLE_PRE_SAFETY AND AIMCPP_PRE_SAFETY_SANITIZER MATCHES "^(ADDRESS|ADDRESS_UNDEFINED)$")
    # This fixture qualifies address/undefined diagnostics, not LeakSanitizer.
    set_tests_properties(pre_safety_good PROPERTIES
        ENVIRONMENT "ASAN_OPTIONS=detect_leaks=0:halt_on_error=1;UBSAN_OPTIONS=halt_on_error=1")
endif()
add_executable(unsafe EXCLUDE_FROM_ALL bad.cpp)
aimcpp_enable_pre_safety(unsafe)
if(ENABLE_PRE_SAFETY)
    add_test(NAME pre_safety_rejects_dangling
        COMMAND "${CMAKE_COMMAND}" "-DBUILD_DIR=${CMAKE_BINARY_DIR}"
            "-DCONFIG=$<CONFIG>" "-DCOMPILER_ID=${CMAKE_CXX_COMPILER_ID}"
            -P "${CMAKE_CURRENT_LIST_DIR}/reject.cmake")
    if(CMAKE_CXX_COMPILER_ID MATCHES "^(Clang|AppleClang)$"
       AND NOT AIMCPP_PRE_SAFETY_PROFILE STREQUAL "BASIC"
       AND AIMCPP_PRE_SAFETY_REQUIRE_SUPPORT)
        add_executable(unsafe_lifetime EXCLUDE_FROM_ALL bad_lifetime.cpp)
        aimcpp_enable_pre_safety(unsafe_lifetime)
        add_test(NAME pre_safety_rejects_scope_escape
            COMMAND "${CMAKE_COMMAND}" "-DBUILD_DIR=${CMAKE_BINARY_DIR}"
                "-DCONFIG=$<CONFIG>" "-DTARGET_NAME=unsafe_lifetime"
                "-DEXPECTED=lifetime-safety"
                -P "${CMAKE_CURRENT_LIST_DIR}/reject.cmake")
    endif()
    if(NOT WIN32 AND NOT CMAKE_CROSSCOMPILING AND AIMCPP_PRE_SAFETY_REQUIRE_SUPPORT
       AND AIMCPP_PRE_SAFETY_SANITIZER MATCHES "^(ADDRESS|ADDRESS_UNDEFINED)$")
        add_executable(unsafe_address bad_address.cpp)
        aimcpp_enable_pre_safety(unsafe_address)
        add_test(NAME pre_safety_address_rejects_use_after_free
            COMMAND "${CMAKE_COMMAND}" "-DPROGRAM=$<TARGET_FILE:unsafe_address>"
                "-DEXPECTED=AddressSanitizer: heap-use-after-free"
                -P "${CMAKE_CURRENT_LIST_DIR}/reject_sanitizer.cmake")
        if(AIMCPP_PRE_SAFETY_SANITIZER STREQUAL "ADDRESS_UNDEFINED")
            add_executable(unsafe_undefined bad_undefined.cpp)
            aimcpp_enable_pre_safety(unsafe_undefined)
            add_test(NAME pre_safety_undefined_rejects_overflow
                COMMAND "${CMAKE_COMMAND}" "-DPROGRAM=$<TARGET_FILE:unsafe_undefined>"
                    "-DEXPECTED=signed integer overflow"
                    -P "${CMAKE_CURRENT_LIST_DIR}/reject_sanitizer.cmake")
        endif()
    endif()
    if(AIMCPP_PRE_SAFETY_HARDENING AND AIMCPP_PRE_SAFETY_REQUIRE_SUPPORT
       AND NOT WIN32 AND NOT CMAKE_CROSSCOMPILING)
        add_executable(unsafe_bounds bad_bounds.cpp)
        aimcpp_enable_pre_safety(unsafe_bounds)
        add_test(NAME pre_safety_hardening_rejects_bounds
            COMMAND "${CMAKE_COMMAND}" "-DPROGRAM=$<TARGET_FILE:unsafe_bounds>"
                -P "${CMAKE_CURRENT_LIST_DIR}/reject_runtime.cmake")
    endif()
endif()
