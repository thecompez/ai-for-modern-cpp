cmake_minimum_required(VERSION 3.30)

project(ai_for_modern_cpp VERSION 0.1.0 LANGUAGES CXX)

cmake_file_api(QUERY API_VERSION 1 CODEMODEL 2)

option(AIMCPP_BUILD_TESTS "Build tests" ON)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(cmake/AimcppPreSafety.cmake)

add_library(ai_modern_cpp_core)

target_compile_features(ai_modern_cpp_core PUBLIC cxx_std_26)

target_sources(ai_modern_cpp_core
    PUBLIC
        FILE_SET CXX_MODULES
        FILES
            src/modern_cpp_agent/modern_cpp_agent.cppm
    PRIVATE
        src/modern_cpp_agent/modern_cpp_agent.cpp
)

set_property(TARGET ai_modern_cpp_core PROPERTY CXX_SCAN_FOR_MODULES ON)

add_executable(ai-modern-cpp src/main.cpp)

target_link_libraries(ai-modern-cpp PRIVATE ai_modern_cpp_core)
target_compile_features(ai-modern-cpp PRIVATE cxx_std_26)
set_property(TARGET ai-modern-cpp PROPERTY CXX_SCAN_FOR_MODULES ON)
aimcpp_enable_pre_safety(ai_modern_cpp_core)
aimcpp_enable_pre_safety(ai-modern-cpp)

add_library(aimcpp_policy)
target_sources(aimcpp_policy PUBLIC FILE_SET CXX_MODULES FILES src/policy/policy.cppm
    PRIVATE src/policy/policy.cpp)
set_property(TARGET aimcpp_policy PROPERTY CXX_SCAN_FOR_MODULES ON)
add_executable(aimcpp src/cli/main.cpp)
target_link_libraries(aimcpp PRIVATE aimcpp_policy)
set_property(TARGET aimcpp PROPERTY CXX_SCAN_FOR_MODULES ON)
aimcpp_enable_pre_safety(aimcpp_policy)
aimcpp_enable_pre_safety(aimcpp)

if(AIMCPP_BUILD_TESTS)
    enable_testing()
    find_package(SQLite3 3.24 REQUIRED)
    if(TARGET SQLite3::SQLite3)
        set(AIMCPP_SQLITE_TARGET SQLite3::SQLite3)
    else()
        set(AIMCPP_SQLITE_TARGET SQLite::SQLite3)
    endif()

    add_executable(ai-modern-cpp-tests tests/core_tests.cpp)

    target_link_libraries(ai-modern-cpp-tests PRIVATE ai_modern_cpp_core)
    target_compile_features(ai-modern-cpp-tests PRIVATE cxx_std_26)
    set_property(TARGET ai-modern-cpp-tests PROPERTY CXX_SCAN_FOR_MODULES ON)

    aimcpp_enable_pre_safety(ai-modern-cpp-tests)
    add_test(NAME core_tests COMMAND ai-modern-cpp-tests)
    add_test(NAME policy_cli_tests COMMAND "${CMAKE_COMMAND}"
        "-DCLI=$<TARGET_FILE:aimcpp>" "-DROOT=${CMAKE_CURRENT_SOURCE_DIR}"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/policy_cli_tests.cmake")
    add_test(NAME policy_record_tests COMMAND "${CMAKE_COMMAND}"
        "-DCLI=$<TARGET_FILE:aimcpp>" "-DROOT=${CMAKE_CURRENT_SOURCE_DIR}"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/record_tests.cmake")
    add_test(NAME policy_migration_tests COMMAND "${CMAKE_COMMAND}"
        "-DCLI=$<TARGET_FILE:aimcpp>" "-DROOT=${CMAKE_CURRENT_SOURCE_DIR}"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/policy_migration_tests.cmake")
    add_test(NAME agent_eval_harness_tests COMMAND "${CMAKE_COMMAND}"
        "-DROOT=${CMAKE_CURRENT_SOURCE_DIR}" -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/agent_eval_tests.cmake")
    add_test(NAME agent_adapter_tests COMMAND "${CMAKE_COMMAND}"
        "-DROOT=${CMAKE_CURRENT_SOURCE_DIR}" -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/agent_adapter_tests.cmake")

    include(cmake/SimdReference.cmake)
    include(cmake/HiveEmbedReference.cmake)
    include(cmake/AdvancedReference.cmake)
    include(cmake/ContainerReference.cmake)
    if(CMAKE_GENERATOR STREQUAL "Ninja" AND NOT CMAKE_CROSSCOMPILING)
        add_test(NAME embed_rebuild_integration COMMAND "${CMAKE_COMMAND}"
            "-DCTEST=${CMAKE_CTEST_COMMAND}" "-DNINJA=${CMAKE_MAKE_PROGRAM}"
            "-DCOMPILER=${CMAKE_CXX_COMPILER}" "-DFLAGS=${CMAKE_CXX_FLAGS}" "-DCONFIG=$<CONFIG>"
            "-DPREVIEW=${AIMCPP_ENABLE_EMBED_PREVIEW}" "-DNATIVE=${_aimcpp_embed_native}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/embed_rebuild_test.cmake")
        set_tests_properties(embed_rebuild_integration PROPERTIES TIMEOUT 360 LABELS integration)
    else()
        message(STATUS "AIMCPP_EMBED_REBUILD=NOT VERIFIED (requires native Ninja)")
    endif()

    foreach(edition IN ITEMS 23 26)
        set(target aimcpp_systems_policy_${edition})
        add_executable(${target} tests/systems_policy_tests.cpp)
        set_target_properties(${target} PROPERTIES
            CXX_STANDARD ${edition} CXX_EXTENSIONS OFF CXX_SCAN_FOR_MODULES OFF)
        add_test(NAME systems_policy_${edition} COMMAND ${target})
    endforeach()

    add_executable(ai-modern-cpp-data-modeling-tests tests/data_modeling_tests.cpp)
    target_compile_features(ai-modern-cpp-data-modeling-tests PRIVATE cxx_std_26)
    set_property(TARGET ai-modern-cpp-data-modeling-tests PROPERTY CXX_SCAN_FOR_MODULES OFF)
    add_test(NAME data_modeling_tests COMMAND ai-modern-cpp-data-modeling-tests)

    find_package(Threads REQUIRED)
    add_executable(ai-modern-cpp-class-design-tests
        tests/class_design_tests.cpp tests/fixtures/class_design/counter.cpp)
    target_compile_features(ai-modern-cpp-class-design-tests PRIVATE cxx_std_23)
    target_link_libraries(ai-modern-cpp-class-design-tests PRIVATE Threads::Threads)
    set_target_properties(ai-modern-cpp-class-design-tests PROPERTIES
        CXX_STANDARD 23 CXX_EXTENSIONS OFF CXX_SCAN_FOR_MODULES OFF)
    add_test(NAME class_design_tests COMMAND ai-modern-cpp-class-design-tests)
    set_tests_properties(class_design_tests PROPERTIES TIMEOUT 20)

    add_library(aimcpp_namespace_reference)
    target_sources(aimcpp_namespace_reference
        PUBLIC FILE_SET CXX_MODULES FILES tests/fixtures/namespace_usage/core.cppm
        PRIVATE tests/fixtures/namespace_usage/core.cpp)
    set_property(TARGET aimcpp_namespace_reference PROPERTY CXX_SCAN_FOR_MODULES ON)
    foreach(scope IN ITEMS consumer file_scope)
        add_executable(aimcpp_namespace_${scope}_tests
            tests/fixtures/namespace_usage/${scope}.cpp)
        target_link_libraries(aimcpp_namespace_${scope}_tests PRIVATE aimcpp_namespace_reference)
        set_property(TARGET aimcpp_namespace_${scope}_tests PROPERTY CXX_SCAN_FOR_MODULES ON)
        add_test(NAME namespace_${scope}_tests COMMAND aimcpp_namespace_${scope}_tests)
    endforeach()

    include(CheckCXXSourceCompiles)
    # Paired lookup probes: qualified calls work; competing directives are ambiguous.
    check_cxx_source_compiles([=[
        namespace one { int read() { return 1; } }
        namespace two { int read() { return 2; } }
        int main() {
            using namespace one;
            using namespace two;
            return one::read() + two::read() != 3;
        }
    ]=] AIMCPP_NAMESPACE_QUALIFIED_CONTROL)
    if(NOT AIMCPP_NAMESPACE_QUALIFIED_CONTROL)
        message(FATAL_ERROR "Namespace lookup positive control failed")
    endif()
    check_cxx_source_compiles([=[
        namespace one { int read() { return 1; } }
        namespace two { int read() { return 2; } }
        int main() {
            using namespace one;
            using namespace two;
            return read();
        }
    ]=] AIMCPP_NAMESPACE_AMBIGUOUS_COMPILES)
    if(AIMCPP_NAMESPACE_AMBIGUOUS_COMPILES)
        message(FATAL_ERROR "Ambiguous namespace lookup unexpectedly compiled")
    endif()

    check_cxx_source_compiles([=[
        #include <atomic>
        #include <memory>
        #if !defined(__cpp_lib_atomic_shared_ptr) || __cpp_lib_atomic_shared_ptr < 201711L
        #error "Atomic shared_ptr library feature unavailable"
        #endif
        int main() {
            std::atomic<std::shared_ptr<int>> value{std::make_shared<int>(1)};
            return *value.load() != 1;
        }
    ]=] AIMCPP_HAS_ATOMIC_SHARED_PTR)

    add_executable(ai-modern-cpp-modern-language-tests tests/modern_language_tests.cpp)
    if(AIMCPP_HAS_ATOMIC_SHARED_PTR)
        target_compile_definitions(ai-modern-cpp-modern-language-tests PRIVATE AIMCPP_HAS_ATOMIC_SHARED_PTR=1)
    endif()
    target_compile_features(ai-modern-cpp-modern-language-tests PRIVATE cxx_std_26)
    set_property(TARGET ai-modern-cpp-modern-language-tests PROPERTY CXX_SCAN_FOR_MODULES OFF)
    add_test(NAME modern_language_tests COMMAND ai-modern-cpp-modern-language-tests)

    add_executable(ai-modern-cpp-modern-language-fallback-tests tests/modern_language_tests.cpp)
    target_compile_features(ai-modern-cpp-modern-language-fallback-tests PRIVATE cxx_std_26)
    target_compile_definitions(ai-modern-cpp-modern-language-fallback-tests PRIVATE AIMCPP_FORCE_MUTEX_FALLBACK=1)
    set_property(TARGET ai-modern-cpp-modern-language-fallback-tests PROPERTY CXX_SCAN_FOR_MODULES OFF)
    add_test(NAME modern_language_fallback_tests COMMAND ai-modern-cpp-modern-language-fallback-tests)

    foreach(layer IN ITEMS domain application adapter)
        add_library(aimcpp_architecture_${layer})
        target_compile_features(aimcpp_architecture_${layer} PUBLIC cxx_std_26)
        target_sources(aimcpp_architecture_${layer} PUBLIC FILE_SET CXX_MODULES FILES
            tests/fixtures/architecture/${layer}.cppm)
        set_property(TARGET aimcpp_architecture_${layer} PROPERTY CXX_SCAN_FOR_MODULES ON)
    endforeach()
    target_link_libraries(aimcpp_architecture_application PUBLIC aimcpp_architecture_domain)
    target_link_libraries(aimcpp_architecture_adapter PUBLIC
        aimcpp_architecture_application aimcpp_architecture_domain)
    add_executable(ai-modern-cpp-architecture-tests tests/architecture_reference_tests.cpp)
    target_link_libraries(ai-modern-cpp-architecture-tests PRIVATE
        aimcpp_architecture_adapter aimcpp_architecture_application aimcpp_architecture_domain)
    set_property(TARGET ai-modern-cpp-architecture-tests PROPERTY CXX_SCAN_FOR_MODULES ON)
    add_test(NAME architecture_reference_tests COMMAND ai-modern-cpp-architecture-tests)

    foreach(reference IN ITEMS distributed local_first)
        add_executable(aimcpp_reference_${reference} tests/fixtures/system_reference/${reference}.cpp)
        target_compile_features(aimcpp_reference_${reference} PRIVATE cxx_std_26)
        target_link_libraries(aimcpp_reference_${reference} PRIVATE ${AIMCPP_SQLITE_TARGET})
        set_property(TARGET aimcpp_reference_${reference} PROPERTY CXX_SCAN_FOR_MODULES OFF)
    endforeach()
    add_executable(aimcpp_reference_query_oracle tests/fixtures/system_reference/query_oracle.cpp)
    target_link_libraries(aimcpp_reference_query_oracle PRIVATE ${AIMCPP_SQLITE_TARGET})
    set_property(TARGET aimcpp_reference_query_oracle PROPERTY CXX_SCAN_FOR_MODULES OFF)
    add_test(NAME system_reference_tests COMMAND "${CMAKE_COMMAND}"
        "-DDISTRIBUTED=$<TARGET_FILE:aimcpp_reference_distributed>"
        "-DLOCAL_FIRST=$<TARGET_FILE:aimcpp_reference_local_first>"
        "-DORACLE=$<TARGET_FILE:aimcpp_reference_query_oracle>"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/system_reference_tests.cmake")
    set_tests_properties(system_reference_tests PROPERTIES TIMEOUT 120)

    add_library(aimcpp_reference_plugin SHARED tests/fixtures/system_reference/plugin.cpp)
    target_compile_definitions(aimcpp_reference_plugin PRIVATE REFERENCE_PLUGIN_BUILD)
    set_target_properties(aimcpp_reference_plugin PROPERTIES
        CXX_VISIBILITY_PRESET hidden VISIBILITY_INLINES_HIDDEN ON CXX_SCAN_FOR_MODULES OFF)
    add_executable(aimcpp_reference_plugin_host tests/fixtures/system_reference/plugin_host.cpp)
    target_link_libraries(aimcpp_reference_plugin_host PRIVATE ${CMAKE_DL_LIBS})
    set_property(TARGET aimcpp_reference_plugin_host PROPERTY CXX_SCAN_FOR_MODULES OFF)
    add_test(NAME plugin_reference_tests COMMAND aimcpp_reference_plugin_host
        "$<TARGET_FILE:aimcpp_reference_plugin>")

    add_subdirectory(tools/source_audit)
    add_test(NAME architecture_fitness_tests COMMAND "${CMAKE_COMMAND}"
        "-DAUDIT=$<TARGET_FILE:aimcpp_source_audit>" -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/architecture_fitness_tests.cmake")
    add_test(NAME architecture_source_graph COMMAND "${CMAKE_COMMAND}"
        "-DAUDIT=$<TARGET_FILE:aimcpp_source_audit>"
        "-DMANIFEST=${CMAKE_CURRENT_SOURCE_DIR}/tests/fixtures/architecture/architecture.json"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/scripts/check-architecture.cmake")
    add_test(NAME architecture_build_graph COMMAND "${CMAKE_COMMAND}"
        "-DMANIFEST=${CMAKE_CURRENT_SOURCE_DIR}/tests/fixtures/architecture/architecture.json"
        "-DBUILD=${CMAKE_BINARY_DIR}" "-DCONFIG=$<CONFIG>"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/scripts/check-build-architecture.cmake")
    set_tests_properties(architecture_build_graph PROPERTIES LABELS architecture)
    add_test(NAME build_architecture_parser_tests COMMAND "${CMAKE_COMMAND}"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/build_architecture_tests.cmake")
    add_test(NAME architecture_build_graph_negative COMMAND "${CMAKE_COMMAND}"
        "-DMANIFEST=${CMAKE_CURRENT_SOURCE_DIR}/tests/fixtures/architecture/architecture.json"
        "-DBUILD=${CMAKE_BINARY_DIR}" "-DCONFIG=$<CONFIG>"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/build_architecture_negative.cmake")

    add_executable(ai-modern-cpp-system-boundaries-tests tests/system_boundaries_tests.cpp)
    target_compile_features(ai-modern-cpp-system-boundaries-tests PRIVATE cxx_std_26)
    set_property(TARGET ai-modern-cpp-system-boundaries-tests PROPERTY CXX_SCAN_FOR_MODULES OFF)
    add_test(NAME system_boundaries_tests COMMAND ai-modern-cpp-system-boundaries-tests)
    add_test(NAME data_modeling_valid_runtime
        COMMAND ai-modern-cpp-data-modeling-tests a b c d e f g h i)

    add_test(
        NAME knowledge_contract
        COMMAND
            ${CMAKE_COMMAND}
            "-DAIMCPP_SOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}"
            -P
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/knowledge_contract.cmake"
    )

    set_tests_properties(knowledge_contract PROPERTIES LABELS knowledge)

    add_test(
        NAME project_checks
        COMMAND
            ${CMAKE_COMMAND}
            "-DAIMCPP_SOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}"
            "-DAIMCPP_BINARY_DIR=${CMAKE_CURRENT_BINARY_DIR}"
            -P
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/project_checks.cmake"
    )

    set_tests_properties(project_checks PROPERTIES LABELS knowledge)

    set(AIMCPP_QT_BUILD_JOBS 2 CACHE STRING "Bounded parallel jobs for Qt integration")
    set(AIMCPP_QT_STEP_TIMEOUT 600 CACHE STRING "Timeout in seconds per Qt integration step")
    math(EXPR AIMCPP_QT_TOTAL_TIMEOUT "4 * ${AIMCPP_QT_STEP_TIMEOUT} + 30")

    option(
        AIMCPP_VERIFY_QT_BASELINE
        "Run the generated Qt Quick baseline integration fixture when Qt is available"
        ON
    )

    option(AIMCPP_REQUIRE_QT_BASELINE "Fail if the requested Qt integration fixture is unavailable" OFF)
    if(AIMCPP_REQUIRE_QT_BASELINE AND NOT AIMCPP_VERIFY_QT_BASELINE)
        message(FATAL_ERROR "Required Qt baseline cannot be disabled")
    endif()
    if(AIMCPP_VERIFY_QT_BASELINE)
        find_package(Qt6 6.6 QUIET COMPONENTS Quick Qml QuickControls2)

        if(Qt6_FOUND)
            add_test(
                NAME qt_quick_baseline_integration
                COMMAND
                    ${CMAKE_COMMAND}
                    "-DAIMCPP_SOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}"
                    "-DAIMCPP_BINARY_DIR=${CMAKE_CURRENT_BINARY_DIR}"
                    "-DAIMCPP_CXX_COMPILER=${CMAKE_CXX_COMPILER}"
                    "-DAIMCPP_GENERATOR=${CMAKE_GENERATOR}"
                    "-DAIMCPP_QT6_DIR=${Qt6_DIR}"
                    "-DAIMCPP_CTEST_COMMAND=${CMAKE_CTEST_COMMAND}"
                    "-DAIMCPP_QT_BUILD_JOBS=${AIMCPP_QT_BUILD_JOBS}"
                    "-DAIMCPP_QT_STEP_TIMEOUT=${AIMCPP_QT_STEP_TIMEOUT}"
                    -P
                    "${CMAKE_CURRENT_SOURCE_DIR}/tests/qt_quick_baseline_integration.cmake"
            )
            set_tests_properties(
                qt_quick_baseline_integration
                PROPERTIES
                    LABELS "integration;qt"
                    TIMEOUT ${AIMCPP_QT_TOTAL_TIMEOUT}
            )
            message(STATUS
                "AIMCPP_QT_BASELINE=ENABLED (Qt ${Qt6_VERSION})"
            )
        else()
            if(AIMCPP_REQUIRE_QT_BASELINE)
                message(FATAL_ERROR "Required Qt 6.6+ Quick/Qml/QuickControls2 unavailable")
            endif()
            message(STATUS
                "AIMCPP_QT_BASELINE=NOT VERIFIED (Qt 6.6+ Quick/Qml/QuickControls2 unavailable)"
            )
        endif()
    else()
        message(STATUS "AIMCPP_QT_BASELINE=DISABLED")
    endif()
endif()

message(STATUS "CMAKE_VERSION=${CMAKE_VERSION}")
message(STATUS "CMAKE_GENERATOR=${CMAKE_GENERATOR}")
message(STATUS "CMAKE_CXX_COMPILER_ID=${CMAKE_CXX_COMPILER_ID}")
message(STATUS "CMAKE_CXX_COMPILER_VERSION=${CMAKE_CXX_COMPILER_VERSION}")
message(STATUS "AIMCPP_PROJECT_MODULES=ON")
message(STATUS "AIMCPP_STANDARD_LIBRARY=HEADERS")
