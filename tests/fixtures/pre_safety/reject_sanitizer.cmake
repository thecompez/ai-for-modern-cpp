execute_process(COMMAND "${CMAKE_COMMAND}" -E env "ASAN_OPTIONS=halt_on_error=1:detect_leaks=0"
    "UBSAN_OPTIONS=halt_on_error=1" "${PROGRAM}" RESULT_VARIABLE result
    OUTPUT_VARIABLE output ERROR_VARIABLE errors TIMEOUT 15)
if(result EQUAL 0 OR NOT "${output}\n${errors}" MATCHES "${EXPECTED}")
    message(FATAL_ERROR "Expected specific sanitizer diagnostic; got ${result}\n${output}\n${errors}")
endif()
message(STATUS "Observed expected sanitizer diagnostic")
