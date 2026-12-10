# Feature probes use the configured compiler, STL, flags and C++ standard.
option(AIMCPP_ENABLE_SIMD_PREVIEW "Allow verified pre-conformance SIMD only in reference fixtures" OFF)
option(AIMCPP_REQUIRE_STANDARD_SIMD "Fail if the standard SIMD reference cannot be enabled" OFF)
option(AIMCPP_BUILD_SIMD_BENCHMARK "Build the opt-in SIMD microbenchmark (use Release)" OFF)

include(CheckCXXSourceCompiles)
set(_aimcpp_simd_probe [=[
    #include <simd>
    #include <span>
    #include <cstdint>
    int main() {
        using V = std::simd::vec<std::uint32_t>;
        std::uint32_t data[V::size() + 1]{};
        auto buffer = std::span{data};
        const auto a = std::simd::unchecked_load<V>(buffer.first(V::size()));
        std::simd::unchecked_store(a + a, buffer.first(V::size()));
        return data[0] != 0;
    }
]=])
# Probe API even if a vendor has not advertised conformance. Never define
# a standard feature-test macro ourselves.
check_cxx_source_compiles("${_aimcpp_simd_probe}" AIMCPP_SIMD_BLOCK_API_AVAILABLE)
check_cxx_source_compiles([=[
    #include <simd>
    #if !defined(__cpp_lib_simd) || __cpp_lib_simd < 202411L
    #error "Standard SIMD feature macro unavailable"
    #endif
    int main() {}
]=] AIMCPP_SIMD_MACRO_AVAILABLE)
set(_aimcpp_simd_definitions "")
if(AIMCPP_SIMD_BLOCK_API_AVAILABLE AND AIMCPP_SIMD_MACRO_AVAILABLE)
    set(_aimcpp_simd_definitions AIMCPP_USE_SIMD=1 AIMCPP_SIMD_STANDARD=1)
    message(STATUS "AIMCPP_SIMD=STANDARD API compile/link and macro verified")
elseif(AIMCPP_SIMD_BLOCK_API_AVAILABLE AND AIMCPP_ENABLE_SIMD_PREVIEW)
    set(_aimcpp_simd_definitions AIMCPP_USE_SIMD=1)
    message(STATUS "AIMCPP_SIMD=PREVIEW API compile/link verified; standard macro unavailable")
else()
    message(STATUS "AIMCPP_SIMD=FALLBACK (explicit SIMD NOT VERIFIED or preview disabled)")
endif()
if(AIMCPP_REQUIRE_STANDARD_SIMD AND NOT (AIMCPP_SIMD_BLOCK_API_AVAILABLE AND AIMCPP_SIMD_MACRO_AVAILABLE))
    message(FATAL_ERROR "Required standard SIMD feature is unavailable")
endif()

set(_aimcpp_simd_dir "${CMAKE_CURRENT_SOURCE_DIR}/tests/fixtures/simd")
add_library(aimcpp_simd_scalar OBJECT "${_aimcpp_simd_dir}/scalar.cpp")
target_compile_definitions(aimcpp_simd_scalar PRIVATE AIMCPP_SCALAR_BASELINE=1)
# Disable automatic loop and SLP vectorization only for the scalar baseline.
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(aimcpp_simd_scalar PRIVATE -fno-tree-vectorize)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    target_compile_options(aimcpp_simd_scalar PRIVATE -fno-vectorize -fno-slp-vectorize)
else()
    message(STATUS "SIMD scalar baseline: auto-vectorization disable NOT VERIFIED for this compiler")
    if(AIMCPP_BUILD_SIMD_BENCHMARK)
        message(FATAL_ERROR "Benchmark needs a verified scalar baseline compiler configuration")
    endif()
endif()
add_library(aimcpp_simd_auto OBJECT "${_aimcpp_simd_dir}/scalar.cpp")
add_library(aimcpp_simd_vector OBJECT "${_aimcpp_simd_dir}/vector.cpp")
target_compile_definitions(aimcpp_simd_vector PRIVATE ${_aimcpp_simd_definitions})
add_library(aimcpp_simd_fallback OBJECT "${_aimcpp_simd_dir}/vector.cpp")
foreach(target IN ITEMS aimcpp_simd_scalar aimcpp_simd_auto aimcpp_simd_vector aimcpp_simd_fallback)
    target_compile_features(${target} PRIVATE cxx_std_26)
    set_target_properties(${target} PROPERTIES CXX_SCAN_FOR_MODULES OFF INTERPROCEDURAL_OPTIMIZATION OFF)
endforeach()

foreach(backend IN ITEMS vector fallback)
    add_executable(aimcpp_simd_${backend}_tests tests/simd_tests.cpp)
    target_link_libraries(aimcpp_simd_${backend}_tests PRIVATE
        aimcpp_simd_scalar aimcpp_simd_auto aimcpp_simd_${backend})
    set_target_properties(aimcpp_simd_${backend}_tests PROPERTIES
        CXX_SCAN_FOR_MODULES OFF INTERPROCEDURAL_OPTIMIZATION OFF)
    add_test(NAME simd_${backend}_tests COMMAND aimcpp_simd_${backend}_tests)
endforeach()

# Optional operation families get separate compile and runtime evidence.
# A preview may compile a family and still fail correctness. Never silently
# enable it in the reference kernel. The block kernel uses a scalar tail.
if(_aimcpp_simd_definitions)
    include(CheckCXXSourceRuns)
    foreach(family IN ITEMS partial masks)
        string(TOUPPER "${family}" upper)
        file(READ "${_aimcpp_simd_dir}/${family}.cpp" source)
        check_cxx_source_compiles("${source}" AIMCPP_SIMD_${upper}_COMPILES)
        if(AIMCPP_SIMD_${upper}_COMPILES AND NOT CMAKE_CROSSCOMPILING)
            check_cxx_source_runs("${source}" AIMCPP_SIMD_${upper}_RUNS)
        endif()
        if(AIMCPP_SIMD_${upper}_COMPILES AND AIMCPP_SIMD_${upper}_RUNS AND NOT CMAKE_CROSSCOMPILING)
            add_executable(aimcpp_simd_${family}_tests "${_aimcpp_simd_dir}/${family}.cpp")
            set_property(TARGET aimcpp_simd_${family}_tests PROPERTY CXX_SCAN_FOR_MODULES OFF)
            add_test(NAME simd_${family}_tests COMMAND aimcpp_simd_${family}_tests)
            message(STATUS "AIMCPP_SIMD_${upper}=runtime probe passed; CTest enabled")
        else()
            message(STATUS "AIMCPP_SIMD_${upper}=NOT VERIFIED (compile/runtime probe unavailable or failed)")
            if(AIMCPP_REQUIRE_STANDARD_SIMD)
                message(FATAL_ERROR "Required SIMD family ${family} is not verified")
            endif()
        endif()
    endforeach()
endif()

if(AIMCPP_BUILD_SIMD_BENCHMARK)
    add_executable(aimcpp_simd_benchmark "${_aimcpp_simd_dir}/benchmark.cpp")
    target_link_libraries(aimcpp_simd_benchmark PRIVATE
        aimcpp_simd_scalar aimcpp_simd_auto aimcpp_simd_vector)
    set_target_properties(aimcpp_simd_benchmark PROPERTIES
        CXX_SCAN_FOR_MODULES OFF INTERPROCEDURAL_OPTIMIZATION OFF)
    add_test(NAME simd_benchmark COMMAND aimcpp_simd_benchmark)
    set_tests_properties(simd_benchmark PROPERTIES LABELS benchmark)
endif()
