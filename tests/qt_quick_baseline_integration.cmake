cmake_minimum_required(VERSION 3.30)

foreach(requiredVariable IN ITEMS
    AIMCPP_SOURCE_DIR
    AIMCPP_BINARY_DIR
    AIMCPP_CXX_COMPILER
    AIMCPP_GENERATOR
    AIMCPP_QT6_DIR
    AIMCPP_CTEST_COMMAND
)
    if(NOT DEFINED ${requiredVariable} OR "${${requiredVariable}}" STREQUAL "")
        message(FATAL_ERROR "${requiredVariable} is required")
    endif()
endforeach()

set(fixtureSourceDirectory
    "${AIMCPP_SOURCE_DIR}/tests/fixtures/qt_quick_baseline"
)
set(fixtureBuildDirectory
    "${AIMCPP_BINARY_DIR}/qt-quick-baseline-integration"
)

file(REMOVE_RECURSE "${fixtureBuildDirectory}")

if(NOT DEFINED AIMCPP_QT_BUILD_JOBS)
    set(AIMCPP_QT_BUILD_JOBS 2)
endif()
if(NOT DEFINED AIMCPP_QT_STEP_TIMEOUT)
    set(AIMCPP_QT_STEP_TIMEOUT 600)
endif()
if(NOT AIMCPP_QT_BUILD_JOBS MATCHES "^[1-9][0-9]*$" OR
   NOT AIMCPP_QT_STEP_TIMEOUT MATCHES "^[1-9][0-9]*$")
    message(FATAL_ERROR "Qt build jobs and step timeout must be positive integers")
endif()

function(run_required_step stepName)
    string(MAKE_C_IDENTIFIER "${stepName}" stepId)
    set(logPath "${AIMCPP_BINARY_DIR}/${stepId}.log")
    message(STATUS "${stepName}: START (log: ${logPath})")
    execute_process(
        COMMAND ${ARGN}
        RESULT_VARIABLE stepResult
        OUTPUT_FILE "${logPath}"
        ERROR_FILE "${logPath}.stderr"
        TIMEOUT "${AIMCPP_QT_STEP_TIMEOUT}"
    )

    if(NOT "${stepResult}" STREQUAL "0")
        file(READ "${logPath}" stepOutput)
        file(READ "${logPath}.stderr" stepError)
        message(FATAL_ERROR
            "${stepName} failed: ${stepResult}\n"
            "${stepOutput}\n${stepError}"
        )
    endif()

    message(STATUS "${stepName}: PASS")
endfunction()

run_required_step(
    "Qt baseline configure"
    "${CMAKE_COMMAND}"
    -S "${fixtureSourceDirectory}"
    -B "${fixtureBuildDirectory}"
    -G "${AIMCPP_GENERATOR}"
    -DCMAKE_BUILD_TYPE=Debug
    "-DCMAKE_CXX_COMPILER=${AIMCPP_CXX_COMPILER}"
    "-DQt6_DIR=${AIMCPP_QT6_DIR}"
    -DMY_APP_BUILD_GUI=ON
    -DMY_APP_BUILD_TESTS=ON
)

run_required_step(
    "Qt baseline full build"
    "${CMAKE_COMMAND}"
    --build "${fixtureBuildDirectory}"
    --parallel "${AIMCPP_QT_BUILD_JOBS}"
    --target all
)

run_required_step(
    "Qt baseline strict QML lint"
    "${CMAKE_COMMAND}"
    --build "${fixtureBuildDirectory}"
    --parallel "${AIMCPP_QT_BUILD_JOBS}"
    --target MyApp_qmllint_strict
)

run_required_step(
    "Qt baseline CTest"
    "${AIMCPP_CTEST_COMMAND}"
    --test-dir "${fixtureBuildDirectory}"
    --verbose
    --output-on-failure
    --no-tests=error
)

foreach(expectedOutput IN ITEMS
    "qml/MyApp/qmldir"
    "qml/MyApp/MyApp.qmltypes"
)
    if(NOT EXISTS "${fixtureBuildDirectory}/${expectedOutput}")
        message(FATAL_ERROR
            "Qt baseline did not produce ${fixtureBuildDirectory}/${expectedOutput}"
        )
    endif()
endforeach()

set(resourceManifest
    "${fixtureBuildDirectory}/.qt/rcc/MyApp_raw_qml_0.qrc"
)
if(NOT EXISTS "${resourceManifest}")
    message(FATAL_ERROR "Qt baseline resource manifest is missing")
endif()

file(READ "${resourceManifest}" resourceManifestContent)
foreach(expectedAlias IN ITEMS
    "Main.qml"
    "pages/HomePage.qml"
    "components/PrimaryActionButton.qml"
    "components/StatusPanel.qml"
    "theme/Theme.qml"
)
    string(FIND
        "${resourceManifestContent}"
        "alias=\"${expectedAlias}\""
        aliasPosition
    )
    if(aliasPosition EQUAL -1)
        message(FATAL_ERROR
            "Qt baseline resource manifest omitted alias ${expectedAlias}"
        )
    endif()
endforeach()

string(FIND "${resourceManifestContent}" "alias=\"ui/" leakedUiAliasPosition)
if(NOT leakedUiAliasPosition EQUAL -1)
    message(FATAL_ERROR
        "Qt baseline leaked the architectural ui/ prefix into resource aliases"
    )
endif()

set(runtimeCandidates
    "${fixtureBuildDirectory}/bin/MyApp"
    "${fixtureBuildDirectory}/bin/MyApp.exe"
)
set(hasRuntimeOutput OFF)
foreach(runtimeCandidate IN LISTS runtimeCandidates)
    if(EXISTS "${runtimeCandidate}" AND NOT IS_DIRECTORY "${runtimeCandidate}")
        set(hasRuntimeOutput ON)
    endif()
endforeach()

if(NOT hasRuntimeOutput)
    message(FATAL_ERROR
        "Qt baseline runtime output is missing from ${fixtureBuildDirectory}/bin"
    )
endif()

if(EXISTS "${fixtureBuildDirectory}/MyApp")
    message(FATAL_ERROR
        "Qt baseline leaked a MyApp file or directory into the build root"
    )
endif()

message(STATUS
    "Qt baseline outputs verified under bin/MyApp and qml/MyApp"
)
