cmake_minimum_required(VERSION 3.20)

if(NOT DEFINED AIMCPP_SOURCE_DIR)
    get_filename_component(AIMCPP_SOURCE_DIR "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)
endif()

if(NOT DEFINED DESTINATION OR DESTINATION STREQUAL "")
    message(FATAL_ERROR "Set -DDESTINATION=/absolute/path/to/consumer-project")
endif()

if(NOT DEFINED AIMCPP_AUTHORITY_COMMIT)
    message(FATAL_ERROR "Set AIMCPP_AUTHORITY_COMMIT to the exact 40-character authority revision.")
endif()
string(LENGTH "${AIMCPP_AUTHORITY_COMMIT}" authorityCommitLength)
if(NOT authorityCommitLength EQUAL 40 OR
   NOT AIMCPP_AUTHORITY_COMMIT MATCHES "^[0-9a-fA-F]+$")
    message(FATAL_ERROR "AIMCPP_AUTHORITY_COMMIT must contain exactly 40 hexadecimal characters.")
endif()

get_filename_component(AIMCPP_SOURCE_DIR "${AIMCPP_SOURCE_DIR}" ABSOLUTE)
get_filename_component(DESTINATION "${DESTINATION}" ABSOLUTE)

set(files
    ".clang-format"
    "cmake/AimcppConformance.cmake"
    "scripts/check-format.cmake"
    "tools/source_audit/CMakeLists.txt"
    "tools/source_audit/main.cpp"
    "tests/formatter_layout_tests.cmake"
    "tests/fixtures/layout_input.txt"
    "tests/fixtures/layout_expected.txt"
    "tests/fixtures/constructor_layout_input.txt"
    "tests/fixtures/constructor_layout_expected.txt"
    ".github/workflows/project-conformance.yml"
)

set(generated_files
    "AUTHORITY.lock.json"
    "AGENTS.cpp.fragment.md"
    "docs/engineering/PROJECT-CONFORMANCE.md"
)

foreach(path IN LISTS files generated_files)
    if(EXISTS "${DESTINATION}/${path}" AND NOT AIMCPP_OVERWRITE)
        message(FATAL_ERROR
            "Refusing to overwrite '${DESTINATION}/${path}'. "
            "Review it or pass -DAIMCPP_OVERWRITE=ON.")
    endif()
endforeach()

foreach(path IN LISTS files)
    if(NOT EXISTS "${AIMCPP_SOURCE_DIR}/${path}")
        message(FATAL_ERROR "Required conformance-kit source is missing: ${path}")
    endif()
    get_filename_component(parent "${DESTINATION}/${path}" DIRECTORY)
    file(MAKE_DIRECTORY "${parent}")
    configure_file(
        "${AIMCPP_SOURCE_DIR}/${path}"
        "${DESTINATION}/${path}"
        COPYONLY
    )
endforeach()

get_filename_component(parent "${DESTINATION}/AUTHORITY.lock.json" DIRECTORY)
file(MAKE_DIRECTORY "${parent}")
file(WRITE "${DESTINATION}/AUTHORITY.lock.json"
"{\n  \"schemaVersion\": \"ai-for-modern-cpp.authority-lock/v1\",\n  \"repository\": \"https://github.com/thecompez/ai-for-modern-cpp\",\n  \"commit\": \"${AIMCPP_AUTHORITY_COMMIT}\",\n  \"purpose\": \"C++ engineering policy, source conformance and verification authority\"\n}\n")

configure_file(
    "${AIMCPP_SOURCE_DIR}/templates/project-conformance-kit/AGENTS.fragment.md"
    "${DESTINATION}/AGENTS.cpp.fragment.md"
    COPYONLY
)
get_filename_component(parent "${DESTINATION}/docs/engineering/PROJECT-CONFORMANCE.md" DIRECTORY)
file(MAKE_DIRECTORY "${parent}")
configure_file(
    "${AIMCPP_SOURCE_DIR}/templates/project-conformance-kit/README.md"
    "${DESTINATION}/docs/engineering/PROJECT-CONFORMANCE.md"
    COPYONLY
)

message(STATUS "Exported AI for Modern C++ project conformance kit to: ${DESTINATION}")
message(STATUS "Authority revision: ${AIMCPP_AUTHORITY_COMMIT}")
message(STATUS "Merge AGENTS.cpp.fragment.md into the existing AGENTS.md; do not overwrite project-specific instructions.")
