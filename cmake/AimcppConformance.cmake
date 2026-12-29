include_guard(GLOBAL)

get_filename_component(
    AIMCPP_PROJECT_CONFORMANCE_ROOT
    "${CMAKE_CURRENT_LIST_DIR}/.."
    ABSOLUTE
)

function(aimcpp_enable_project_conformance)
    if(CMAKE_VERSION VERSION_LESS 4.5)
        message(FATAL_ERROR
            "AI for Modern C++ import-first projects require CMake 4.5 or newer. "
            "Observed: ${CMAKE_VERSION}.")
    endif()

    if(NOT CMAKE_GENERATOR MATCHES "^Ninja")
        message(FATAL_ERROR
            "AI for Modern C++ import-first projects require Ninja or Ninja Multi-Config. "
            "Observed: ${CMAKE_GENERATOR}.")
    endif()

    if(NOT "${CMAKE_CXX_STANDARD}" STREQUAL "26")
        message(FATAL_ERROR
            "AI for Modern C++ requires CMAKE_CXX_STANDARD=26 before targets are created. "
            "Observed: '${CMAKE_CXX_STANDARD}'.")
    endif()

    if(NOT CMAKE_CXX_STANDARD_REQUIRED)
        message(FATAL_ERROR
            "AI for Modern C++ requires CMAKE_CXX_STANDARD_REQUIRED=ON.")
    endif()

    if(NOT DEFINED CMAKE_CXX_EXTENSIONS OR CMAKE_CXX_EXTENSIONS)
        message(FATAL_ERROR
            "AI for Modern C++ requires CMAKE_CXX_EXTENSIONS=OFF.")
    endif()

    set(CMAKE_CXX_SCAN_FOR_MODULES ON PARENT_SCOPE)

    if(NOT TARGET aimcpp_source_audit)
        add_subdirectory(
            "${AIMCPP_PROJECT_CONFORMANCE_ROOT}/tools/source_audit"
            "${CMAKE_BINARY_DIR}/aimcpp-source-audit"
        )
    endif()

    add_custom_target(aimcpp_check_source_conformance
        COMMAND
            "${CMAKE_COMMAND}"
            "-DAUDIT=$<TARGET_FILE:aimcpp_source_audit>"
            "-DPROJECT_ROOT=${CMAKE_SOURCE_DIR}"
            -P "${AIMCPP_PROJECT_CONFORMANCE_ROOT}/scripts/check-format.cmake"
        DEPENDS aimcpp_source_audit
        VERBATIM
        COMMENT "Checking C++ formatting and source-layout policy"
    )

    if(BUILD_TESTING)
        add_test(
            NAME project.cpp.source_conformance
            COMMAND
                "${CMAKE_COMMAND}"
                "-DAUDIT=$<TARGET_FILE:aimcpp_source_audit>"
                "-DPROJECT_ROOT=${CMAKE_SOURCE_DIR}"
                -P "${AIMCPP_PROJECT_CONFORMANCE_ROOT}/scripts/check-format.cmake"
        )
    endif()
endfunction()
