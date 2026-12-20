cmake_minimum_required(VERSION 3.20)

get_filename_component(root "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)
if(NOT DEFINED formatter)
    find_program(formatter NAMES clang-format-18 REQUIRED)
endif()
execute_process(COMMAND "${formatter}" --version
    OUTPUT_VARIABLE version COMMAND_ERROR_IS_FATAL ANY)
if(NOT version MATCHES "version 18\\.")
    message(FATAL_ERROR "Expected clang-format 18.x: ${version}")
endif()

# Text fixtures are formatting examples, not translation units.
file(READ "${root}/tests/fixtures/layout_expected.txt" expected)
foreach(fixture IN ITEMS layout_input layout_expected)
    execute_process(
        COMMAND "${formatter}" "--style=file:${root}/.clang-format"
            "--assume-filename=${root}/layout.cpp"
        INPUT_FILE "${root}/tests/fixtures/${fixture}.txt"
        OUTPUT_VARIABLE actual
        COMMAND_ERROR_IS_FATAL ANY)
    if(NOT "${actual}" STREQUAL "${expected}")
        message(FATAL_ERROR
            "Compact layout or idempotence regression in ${fixture}:\n"
            "Expected:\n${expected}\nActual:\n${actual}")
    endif()
endforeach()
message(STATUS "Formatter layout regression passed: compact, long and idempotent forms.")

# ClangFormat has one column limit. Use the constructor-only style override
# without changing canonical formatting for any unrelated expression.
file(READ "${root}/tests/fixtures/constructor_layout_expected.txt" constructorExpected)
foreach(fixture IN ITEMS constructor_layout_input constructor_layout_expected)
    execute_process(
        COMMAND "${formatter}" "--style={BasedOnStyle: InheritParentConfig, ColumnLimit: 110}"
            "--assume-filename=${root}/constructor_layout.cpp"
        INPUT_FILE "${root}/tests/fixtures/${fixture}.txt"
        OUTPUT_VARIABLE actual
        COMMAND_ERROR_IS_FATAL ANY)
    if(NOT "${actual}" STREQUAL "${constructorExpected}")
        message(FATAL_ERROR "Constructor continuation or idempotence regression in ${fixture}:\n${actual}")
    endif()
endforeach()
message(STATUS "Constructor layout regression passed: compact, expanded, and idempotent forms.")
