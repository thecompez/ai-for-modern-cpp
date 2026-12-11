execute_process(COMMAND "${PROGRAM}" RESULT_VARIABLE result
    OUTPUT_VARIABLE output ERROR_VARIABLE error TIMEOUT 10)
if(result EQUAL 0 OR "${result}" MATCHES "timeout|No such file")
    message(FATAL_ERROR "Expected library hardening termination; got ${result}")
endif()
if(NOT "${output}\n${error}" MATCHES "[Aa]ssertion|[Oo]ut of bounds|[Oo]ut of range")
    message(FATAL_ERROR "Missing hardening diagnostic: ${result}\n${output}\n${error}")
endif()
message(STATUS "Observed library hardening diagnostic")
