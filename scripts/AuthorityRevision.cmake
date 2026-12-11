# Bind an independently approved commit to the local authority surfaces.
# A matching Git SHA is not a signature or proof of approval.
function(verify_authority root expected)
    require_hex("${expected}" 40 "authority revision")
    if(NOT IS_DIRECTORY "${root}")
        message(FATAL_ERROR "Missing authority checkout")
    endif()
    file(REAL_PATH "${root}" canonical)
    execute_process(COMMAND git -C "${canonical}" rev-parse --show-toplevel
        RESULT_VARIABLE rc OUTPUT_VARIABLE top ERROR_VARIABLE err OUTPUT_STRIP_TRAILING_WHITESPACE TIMEOUT 15)
    if(NOT rc EQUAL 0)
        message(FATAL_ERROR "Authority Git root unavailable: ${err}")
    endif()
    file(REAL_PATH "${top}" top)
    if(NOT canonical STREQUAL top)
        message(FATAL_ERROR "Authority must be the checkout root")
    endif()
    execute_process(COMMAND git -C "${canonical}" rev-parse HEAD
        RESULT_VARIABLE rc OUTPUT_VARIABLE head ERROR_VARIABLE err OUTPUT_STRIP_TRAILING_WHITESPACE TIMEOUT 15)
    if(NOT rc EQUAL 0 OR NOT head STREQUAL expected)
        message(FATAL_ERROR "Authority checkout revision mismatch: ${head}")
    endif()
    # Include ignored/untracked files in authority inputs, not in build outputs.
    execute_process(COMMAND git -C "${canonical}" status --porcelain --untracked-files=all --ignored -- AGENTS.md docs policy profiles evals
        RESULT_VARIABLE rc OUTPUT_VARIABLE changes ERROR_VARIABLE err OUTPUT_STRIP_TRAILING_WHITESPACE TIMEOUT 15)
    if(NOT rc EQUAL 0 OR NOT changes STREQUAL "")
        message(FATAL_ERROR "Authority inputs are dirty or unverifiable: ${changes}\n${err}")
    endif()
    message(STATUS "Authority revision and scoped worktree checked: ${head}")
endfunction()
