cmake_minimum_required(VERSION 3.30)

if(NOT DEFINED AIMCPP_SOURCE_DIR)
    message(FATAL_ERROR "AIMCPP_SOURCE_DIR is required")
endif()

function(assert_file_exists relativePath)
    if(NOT EXISTS "${AIMCPP_SOURCE_DIR}/${relativePath}")
        message(FATAL_ERROR "Required knowledge surface is missing: ${relativePath}")
    endif()
endfunction()

function(assert_file_absent relativePath)
    if(EXISTS "${AIMCPP_SOURCE_DIR}/${relativePath}")
        message(FATAL_ERROR "Obsolete knowledge surface still exists: ${relativePath}")
    endif()
endfunction()

# Legacy assertions against AGENTS.md check the complete canonical contract.
# Routing/size assertions below separately check the physical bootstrap.
function(read_contract_text relativePath output)
    file(READ "${AIMCPP_SOURCE_DIR}/${relativePath}" content)
    if(relativePath STREQUAL "AGENTS.md")
        foreach(policy IN ITEMS FOUNDATIONS ARCHITECTURE CPP_ENGINEERING PLATFORM_AND_BUILD VERIFICATION_AND_DELIVERY SYSTEM_DESIGN EXECUTION_PROFILES)
            file(READ "${AIMCPP_SOURCE_DIR}/docs/policy/${policy}.md" policyText)
            string(APPEND content "\n${policyText}")
        endforeach()
    endif()
    set(${output} "${content}" PARENT_SCOPE)
endfunction()

function(assert_file_contains relativePath expectedText)
    assert_file_exists("${relativePath}")
    read_contract_text("${relativePath}" content)
    string(FIND "${content}" "${expectedText}" position)
    if(position EQUAL -1)
        message(FATAL_ERROR
            "${relativePath} does not contain required contract text: ${expectedText}"
        )
    endif()
endfunction()

function(assert_file_not_contains relativePath forbiddenText)
    assert_file_exists("${relativePath}")
    read_contract_text("${relativePath}" content)
    string(FIND "${content}" "${forbiddenText}" position)
    if(NOT position EQUAL -1)
        message(FATAL_ERROR
            "${relativePath} contains forbidden active configuration: ${forbiddenText}"
        )
    endif()
endfunction()

function(assert_text_before relativePath firstText secondText)
    assert_file_exists("${relativePath}")
    read_contract_text("${relativePath}" content)
    string(FIND "${content}" "${firstText}" firstPosition)
    string(FIND "${content}" "${secondText}" secondPosition)
    if(firstPosition EQUAL -1 OR secondPosition EQUAL -1 OR
       NOT firstPosition LESS secondPosition)
        message(FATAL_ERROR
            "${relativePath} must place '${firstText}' before '${secondText}'"
        )
    endif()
endfunction()

set(requiredSurfaces
    AGENTS.md
    README.md
    docs/REVIEW.md
    docs/agent/README.md
    docs/agent/APP_ICONS_AND_BRANDING.md
    docs/agent/ATTRIBUTES.md
    docs/agent/DATA_MODELING.md
    docs/agent/TYPE_SELECTION.md
    evals/type_selection.md
    docs/agent/SOURCE_LAYOUT.md
    evals/source_layout.md
    .clang-format
    scripts/check-format.cmake
    tests/formatter_layout_tests.cmake
    tests/fixtures/layout_input.txt
    tests/fixtures/layout_expected.txt
    tools/source_audit/CMakeLists.txt
    tools/source_audit/main.cpp
    evals/data_modeling.md
    tests/data_modeling_tests.cpp
    docs/agent/CORE_GUIDELINES.md
    docs/agent/PERFORMANCE.md
    docs/agent/PERFORMANCE_EXAMPLES.md
    docs/agent/SAFETY_AND_LIFETIME.md
    docs/agent/CPP20_26_FEATURES.md
    docs/agent/MODERN_LANGUAGE.md
    docs/agent/LANGUAGE_AND_SYSTEM_BOUNDARIES.md
    evals/language_and_system_boundaries.md
    tests/system_boundaries_tests.cpp
    docs/agent/COMPATIBILITY_AND_MIGRATION.md
    evals/modern_language.md
    tests/modern_language_tests.cpp
    docs/agent/START_PROJECT.md
    docs/agent/MODULES.md
    docs/agent/CMAKE_AND_TOOLCHAINS.md
    docs/agent/IMPORT_STD_CMAKE45.md
    docs/agent/PROJECT_CMAKE_BASELINE.md
    docs/agent/QT_QUICK_UI.md
    docs/agent/COMMON_FAILURES.md
    docs/agent/EXECUTION_DISCIPLINE.md
    docs/agent/ROADMAP_AND_STATUS.md
    docs/agent/PATTERNS.md
    docs/agent/TESTING_AND_VERIFICATION.md
    evals/README.md
    evals/app_icons.md
    evals/attributes.md
    evals/core_guidelines_and_performance.md
    evals/modern_cpp_safety.md
    evals/execution_efficiency.md
    evals/project_initiation.md
    evals/toolchains.md
    evals/reflection.md
    evals/ui_and_syntax.md
    .agents/skills/source-command-add-module/SKILL.md
    .agents/skills/source-command-start-project/SKILL.md
    .agents/skills/source-command-start-project/agents/openai.yaml
    .agents/skills/source-command-implement/SKILL.md
    .agents/skills/source-command-test/SKILL.md
    .agents/skills/source-command-design-qt-quick-ui/SKILL.md
    .agents/skills/source-command-release/SKILL.md
    .claude/commands/add-module.md
    .claude/commands/start-project.md
    .claude/commands/implement.md
    .claude/commands/test.md
    .claude/commands/design-qt-quick-ui.md
    .claude/commands/release.md
    .github/workflows/ci.yml
    scripts/verify-linux.sh
    cmake/AimcppProjectChecks.cmake
    tests/project_checks.cmake
    tests/qt_quick_baseline_integration.cmake
    tests/fixtures/qt_quick_baseline/CMakeLists.txt
    tests/fixtures/qt_quick_baseline/cmake/AimcppProjectChecks.cmake
    tests/fixtures/qt_quick_baseline/src/domain/app_domain.cppm
    tests/fixtures/qt_quick_baseline/src/domain/app_domain.cpp
    tests/fixtures/qt_quick_baseline/src/presentation/app_view_model.hpp
    tests/fixtures/qt_quick_baseline/src/presentation/app_view_model.cpp
    tests/fixtures/qt_quick_baseline/src/bootstrap/main.cpp
    tests/fixtures/qt_quick_baseline/tests/app_tests.cpp
    tests/fixtures/qt_quick_baseline/ui/Main.qml
    tests/fixtures/qt_quick_baseline/ui/pages/HomePage.qml
    tests/fixtures/qt_quick_baseline/ui/components/PrimaryActionButton.qml
    tests/fixtures/qt_quick_baseline/ui/components/StatusPanel.qml
    tests/fixtures/qt_quick_baseline/ui/theme/Theme.qml
)

foreach(surface IN LISTS requiredSurfaces)
    assert_file_exists("${surface}")
endforeach()

assert_file_absent("cmake/AimcppImportStd.cmake")
assert_file_absent("scripts/bootstrap-linux-cmake.sh")
assert_file_absent("tests/import_std_metadata.cmake")

foreach(ruleId IN ITEMS
    DB-001
    DB-002
    DB-003
    DB-004
    DB-005
    DB-006
    DB-007
    DB-008
    DB-009
    DB-010
    ARC-008
    API-009
    KNO-005
    INI-001
    INI-002
    INI-003
    INI-004
    MOD-009
    MOD-010
    MOD-011
    MOD-012
    SAFE-001
    SAFE-013
    FEAT-001
    FEAT-005
    FEAT-006
    APP-001
    APP-002
    APP-003
    APP-004
    APP-005
    APP-006
    APP-007
    APP-008
    APP-009
    APP-010
    APP-011
    APP-012
    GUI-019
    GUI-020
    GUI-021
    GUI-022
    GUI-023
    GUI-024
    GUI-025
    GUI-026
    GUI-027
    GUI-028
    GUI-029
    GUI-030
    GUI-031
    GUI-032
    GUI-033
    BLD-004
    BLD-005
    BLD-009
    BLD-013
    BLD-014
    BLD-015
    BLD-016
    BLD-017
    VER-002
    VER-007
    VER-008
    VER-009
    VER-010
    VER-011
    VER-012
    VER-013
    VER-014
    VER-015
    VER-016
    VER-017
    VER-018
    TST-007
    TST-008
    TST-009
    TST-010
    REP-008
    REP-009
    REP-010
    REP-011
    REP-012
    EFF-001
    EFF-002
    EFF-003
    EFF-004
    EFF-005
    EFF-006
    EFF-007
    EFF-008
    EFF-009
    EFF-010
)
    assert_file_contains("AGENTS.md" "${ruleId}")
endforeach()

foreach(reviewRule IN ITEMS
    DB-001
    DB-002
    DB-003
    DB-004
    DB-005
    DB-006
    DB-007
    DB-008
    DB-009
    DB-010
    ARC-008
    API-009
    INI-001
    INI-002
    INI-003
    INI-004
    MOD-010
    SYN-008
    ATTR-001
    SAFE-001
    SAFE-013
    FEAT-001
    FEAT-005
    FEAT-006
    APP-001
    APP-002
    APP-003
    APP-004
    APP-005
    APP-006
    APP-007
    APP-008
    APP-009
    APP-010
    APP-011
    APP-012
    GUI-020
    GUI-021
    GUI-022
    GUI-023
    GUI-024
    GUI-025
    GUI-026
    GUI-027
    GUI-028
    GUI-029
    GUI-030
    GUI-031
    GUI-032
    GUI-033
    BLD-005
    BLD-013
    BLD-014
    BLD-015
    BLD-016
    BLD-017
    TST-007
    TST-008
    TST-009
    TST-010
    VER-008
    VER-009
    VER-010
    VER-011
    VER-012
    VER-013
    VER-014
    VER-015
    VER-016
    VER-017
    VER-018
    REP-008
    REP-009
    REP-010
    REP-011
    REP-012
    EFF-001
    EFF-002
    EFF-004
    EFF-005
    EFF-007
    EFF-009
    EFF-010
)
    assert_file_contains("docs/REVIEW.md" "${reviewRule}")
endforeach()

set(activeBuildSurfaces
    CMakeLists.txt
    .github/workflows/ci.yml
    scripts/verify-linux.sh
    docs/agent/PROJECT_CMAKE_BASELINE.md
    .agents/skills/source-command-add-module/SKILL.md
    .agents/skills/source-command-implement/SKILL.md
    .agents/skills/source-command-test/SKILL.md
    .claude/commands/add-module.md
    .claude/commands/implement.md
    .claude/commands/test.md
)

set(forbiddenBuildTokens
    CMAKE_EXPERIMENTAL_CXX_IMPORT_STD
    CMAKE_CXX_COMPILER_IMPORT_STD
    CMAKE_CXX_STDLIB_MODULES_JSON
    CMAKE_CXX_MODULE_STD
    CXX_MODULE_STD
    AIMCPP_STDLIB_MODE
    AIMCPP_USE_IMPORT_STD
    libc++.modules.json
    libstdc++.modules.json
)

foreach(surface IN LISTS activeBuildSurfaces)
    foreach(token IN LISTS forbiddenBuildTokens)
        assert_file_not_contains("${surface}" "${token}")
    endforeach()
endforeach()

set(productionSources
    src/modern_cpp_agent/modern_cpp_agent.cppm
    src/modern_cpp_agent/modern_cpp_agent.cpp
    src/main.cpp
    tests/core_tests.cpp
)

foreach(source IN LISTS productionSources)
    assert_file_not_contains("${source}" "import std")
    assert_file_not_contains("${source}" "AIMCPP_USE_IMPORT_STD")
endforeach()

set(qtFixtureSources
    tests/fixtures/qt_quick_baseline/src/domain/app_domain.cppm
    tests/fixtures/qt_quick_baseline/src/domain/app_domain.cpp
    tests/fixtures/qt_quick_baseline/src/presentation/app_view_model.cpp
    tests/fixtures/qt_quick_baseline/src/bootstrap/main.cpp
    tests/fixtures/qt_quick_baseline/tests/app_tests.cpp
)

foreach(source IN LISTS qtFixtureSources)
    assert_file_not_contains("${source}" "import std")
endforeach()

assert_text_before(
    "tests/fixtures/qt_quick_baseline/src/domain/app_domain.cppm"
    "module;"
    "#include <"
)
assert_text_before(
    "tests/fixtures/qt_quick_baseline/src/domain/app_domain.cppm"
    "#include <"
    "export module my.app.domain;"
)

file(SHA256
    "${AIMCPP_SOURCE_DIR}/cmake/AimcppProjectChecks.cmake"
    projectChecksHash
)
file(SHA256
    "${AIMCPP_SOURCE_DIR}/tests/fixtures/qt_quick_baseline/cmake/AimcppProjectChecks.cmake"
    fixtureProjectChecksHash
)
if(NOT projectChecksHash STREQUAL fixtureProjectChecksHash)
    message(FATAL_ERROR
        "The generated Qt fixture must keep AimcppProjectChecks.cmake synchronized"
    )
endif()

assert_text_before(
    "src/modern_cpp_agent/modern_cpp_agent.cppm"
    "module;"
    "#include <"
)
assert_text_before(
    "src/modern_cpp_agent/modern_cpp_agent.cppm"
    "#include <"
    "export module modern.cpp.agent;"
)
assert_text_before(
    "src/modern_cpp_agent/modern_cpp_agent.cpp"
    "module;"
    "#include <"
)
assert_text_before(
    "src/modern_cpp_agent/modern_cpp_agent.cpp"
    "#include <"
    "module modern.cpp.agent;"
)

foreach(consumer IN ITEMS src/main.cpp tests/core_tests.cpp)
    assert_text_before("${consumer}" "#include <" "import modern.cpp.agent;")
endforeach()

file(GLOB_RECURSE projectHeaders
    "${AIMCPP_SOURCE_DIR}/src/*.h"
    "${AIMCPP_SOURCE_DIR}/src/*.hpp"
)
if(projectHeaders)
    message(FATAL_ERROR
        "Project-owned headers are forbidden in the executable proof: ${projectHeaders}"
    )
endif()

foreach(cmakeShape IN ITEMS
    "FILE_SET CXX_MODULES"
    "CXX_SCAN_FOR_MODULES ON"
    "AIMCPP_PROJECT_MODULES=ON"
    "AIMCPP_STANDARD_LIBRARY=HEADERS"
)
    assert_file_contains("CMakeLists.txt" "${cmakeShape}")
endforeach()

assert_file_contains("CMakeLists.txt" "NAME core_tests")
assert_file_contains("CMakeLists.txt" "NAME knowledge_contract")
assert_file_contains("CMakeLists.txt" "NAME project_checks")

foreach(startGuideText IN ITEMS
    "What should the project be called?"
    "Do not create code"
    "exact commit SHA"
    "$source-command-start-project"
    "/start-project"
)
    assert_file_contains("docs/agent/START_PROJECT.md" "${startGuideText}")
endforeach()

foreach(startWorkflow IN ITEMS
    .agents/skills/source-command-start-project/SKILL.md
    .claude/commands/start-project.md
)
    assert_file_contains("${startWorkflow}" "What should the project be called?")
    assert_file_contains("${startWorkflow}" "stop")
    assert_file_contains("${startWorkflow}" "exact revision")
endforeach()

foreach(moduleGuideText IN ITEMS
    "Never write `import std;`"
    "global module fragment"
    "FILE_SET CXX_MODULES"
    "CXX_SCAN_FOR_MODULES"
    "Source Directory And File Naming"
    "partition identity as three separate design decisions."
)
    assert_file_contains("docs/agent/MODULES.md" "${moduleGuideText}")
endforeach()

foreach(importStdDocText IN ITEMS
    "cmake_minimum_required(VERSION 4.5)"
    "CXX_SCAN_FOR_MODULES ON"
    "CMAKE_EXPERIMENTAL_CXX_IMPORT_STD"
    "CMAKE_CXX_STDLIB_MODULES_JSON"
    "Ubuntu before 26.04"
)
    assert_file_contains("docs/agent/IMPORT_STD_CMAKE45.md" "${importStdDocText}")
endforeach()

assert_file_contains("AGENTS.md" "docs/agent/IMPORT_STD_CMAKE45.md")
assert_file_contains("docs/policy/CPP_ENGINEERING.md" "NAM-013")
assert_file_contains("docs/policy/ARCHITECTURE.md" "Directory hierarchy SHOULD carry stable layer/domain/subdomain context")
assert_file_contains("docs/agent/NAMING.md" "Source Paths And File Names (NAM-013)")
assert_file_contains("docs/agent/NAMING.md" "<source-root>/<layer>/<subsystem>/<component>/")
assert_file_contains("docs/agent/NAMING.md" "<responsibility>.cppm")
assert_file_contains("docs/agent/NAMING.md" "<component>_<responsibility>.cppm")
assert_file_contains("docs/policy/CPP_ENGINEERING.md" "the basename MUST NOT repeat that context")
# The runnable new-project starter is separate from the historical proof.
assert_file_contains("docs/agent/START_PROJECT.md" "examples/import-std-starter")
assert_file_contains("docs/agent/PROJECT_CMAKE_BASELINE.md" "cmake_minimum_required(VERSION 4.5)")
assert_file_contains("examples/import-std-starter/CMakeLists.txt" "FILE_SET CXX_MODULES")
assert_file_contains("examples/import-std-starter/CMakeLists.txt" "CXX_SCAN_FOR_MODULES ON")
assert_file_contains("examples/import-std-starter/CMakeLists.txt" "add_test(NAME starter.run")
assert_file_contains("examples/import-std-starter/CMakeLists.txt" "set(STARTER_CXX_STANDARD 26 CACHE STRING")
assert_file_contains("examples/qt-import-std/CMakeLists.txt" "set(QT_IMPORT_STD_STANDARD 26 CACHE STRING")
assert_file_contains("examples/cxx26-feature-probes/reflection_import.cpp" "std::meta::identifier_of")
assert_file_contains("docs/agent/START_PROJECT.md" "CXX26_PLATFORM_QUALIFICATION.md")
assert_file_contains("examples/import-std-starter/src/core.cppm" "import std;")
assert_file_not_contains("examples/import-std-starter/CMakeLists.txt" "CMAKE_CXX_MODULE_STD")
# The proof is explicitly separate from the portable application build.
assert_file_contains("examples/stdlib-modules/CMakeLists.txt" "CXX_SCAN_FOR_MODULES ON")
assert_file_contains("examples/stdlib-modules/CMakeLists.txt" "FILE_SET CXX_MODULES")
assert_file_not_contains("examples/stdlib-modules/CMakeLists.txt" "CMAKE_CXX_MODULE_STD")
assert_file_not_contains("examples/stdlib-modules/CMakeLists.txt" "CMAKE_EXPERIMENTAL_CXX_IMPORT_STD")


foreach(toolchainGuideText IN ITEMS
    "One source path"
    "project-owned modules"
    "standard-library headers"
    "target_include_directories"
    "src/presentation"
    "default `all` target"
    "aimcpp_reject_final_qml_creatable_types"
    "customizable Qt Quick"
    "strict `qmllint`"
    "warning-fatal runtime"
    "QT_RESOURCE_ALIAS"
    "QT_QML_OUTPUT_DIRECTORY"
    "RUNTIME_OUTPUT_DIRECTORY"
)
    assert_file_contains("docs/agent/CMAKE_AND_TOOLCHAINS.md" "${toolchainGuideText}")
endforeach()

foreach(baselineText IN ITEMS
    "project(MyApp"
    "FILE_SET CXX_MODULES"
    "CXX_SCAN_FOR_MODULES ON"
    "qt_add_qml_module(MyApp"
    "target_include_directories(MyApp"
    "src/presentation"
    "QT_KNOWN_POLICY_QTP0004"
    "-DMY_APP_BUILD_GUI=ON"
    "--target all"
    "NOT VERIFIED"
    "AimcppProjectChecks.cmake"
    "aimcpp_reject_final_qml_creatable_types"
    "MY_APP_QT_QUICK_CONTROLS_STYLE"
    "MyApp_qmllint_strict"
    "--max-warnings 0"
    "QT_FATAL_WARNINGS=1"
    "--smoke-test"
    "QT_RESOURCE_ALIAS"
    "QT_QML_OUTPUT_DIRECTORY"
    "RUNTIME_OUTPUT_DIRECTORY"
    "WORKING_DIRECTORY"
    "-M MyApp"
    "Optional Application Icon And Branding Integration"
    "QT_ANDROID_APP_ICON"
    "APP-009"
    "APP-012"
)
    assert_file_contains("docs/agent/PROJECT_CMAKE_BASELINE.md" "${baselineText}")
endforeach()

assert_file_not_contains(
    "docs/agent/PROJECT_CMAKE_BASELINE.md"
    "\"\${CMAKE_CURRENT_SOURCE_DIR}/ui/Main.qml\""
)

foreach(relativeQmlPath IN ITEMS
    "ui/Main.qml"
    "ui/pages/HomePage.qml"
    "ui/components/PrimaryActionButton.qml"
    "ui/components/StatusPanel.qml"
    "ui/theme/Theme.qml"
)
    assert_file_contains(
        "docs/agent/PROJECT_CMAKE_BASELINE.md"
        "${relativeQmlPath}"
    )
endforeach()

assert_text_before(
    "docs/agent/PROJECT_CMAKE_BASELINE.md"
    "QT_RESOURCE_ALIAS"
    "qt_add_qml_module(MyApp"
)
assert_text_before(
    "docs/agent/PROJECT_CMAKE_BASELINE.md"
    "set(QT_QML_OUTPUT_DIRECTORY"
    "qt_add_qml_module(MyApp"
)
assert_text_before(
    "docs/agent/PROJECT_CMAKE_BASELINE.md"
    "qt_add_executable(MyApp"
    "RUNTIME_OUTPUT_DIRECTORY"
)

assert_text_before(
    "docs/agent/PROJECT_CMAKE_BASELINE.md"
    "qt_policy(SET QTP0004 NEW)"
    "qt_add_qml_module(MyApp"
)
assert_text_before(
    "docs/agent/PROJECT_CMAKE_BASELINE.md"
    "qt_add_qml_module(MyApp"
    "target_include_directories(MyApp"
)

foreach(qtGuideText IN ITEMS
    "target_include_directories"
    "src/presentation"
    "QML_ELEMENT"
    "*_qmltyperegistrations.cpp"
    "must not be declared `final`"
    "full default target"
    "QML creation/interaction smoke check"
    "Layout Contract"
    "Alignment And Rhythm Audit"
    "Content Balance And Empty Space"
    "Visual Acceptance Matrix"
    "minimum, standard, and wide"
    "aimcpp_reject_final_qml_creatable_types"
    "Qt Quick Controls Style Contract"
    "Exact QML API Compatibility"
    "Acyclic Geometry And Scrollable Content"
    "Content-Safe Controls, Popups, And Dialogs"
    "Portable Typography"
    "fixed-delay launch"
    "QT_RESOURCE_ALIAS"
    "QT_QML_OUTPUT_DIRECTORY"
    "RUNTIME_OUTPUT_DIRECTORY"
    "-M MyApp"
    "APP_ICONS_AND_BRANDING.md"
    "Application icon and in-application brand-mark ownership"
)
    assert_file_contains("docs/agent/QT_QUICK_UI.md" "${qtGuideText}")
endforeach()

foreach(appIconGuideText IN ITEMS
    "Canonical brand-mark source"
    "One Identity, Multiple Compositions"
    "108 by 108 dp"
    "66 by 66 dp safe zone"
    "QT_ANDROID_APP_ICON"
    "multi-representation `.ico`"
    "hicolor"
    "In-Application Brand Mark"
    "Deterministic Generation"
    "Rendered verification"
    "Cache And Reinstallation"
)
    assert_file_contains(
        "docs/agent/APP_ICONS_AND_BRANDING.md"
        "${appIconGuideText}"
    )
endforeach()

foreach(appIconRoutingText IN ITEMS
    "APP_ICONS_AND_BRANDING.md"
    "application icons"
    "in-application brand"
)
    assert_file_contains("docs/agent/README.md" "${appIconRoutingText}")
endforeach()

assert_file_contains(
    "docs/agent/PLATFORM_BOUNDARIES.md"
    "APP_ICONS_AND_BRANDING.md"
)
assert_file_contains(
    "docs/agent/PATTERNS.md"
    "Cross-Platform Application Icon Composition"
)
assert_file_contains(
    "evals/README.md"
    "app_icons.md"
)

foreach(failureText IN ITEMS
    "module 'std' not found"
    "undeclared"
    "target_include_directories"
    "*_qmltyperegistrations.cpp"
    "base is marked `final`"
    "Partial Success Is Not Product Success"
    "non-existent property"
    "does not support customization"
    "Binding loop detected"
    "missing font family"
    "A Window That Opens Can Still Fail Verification"
    "specified with an absolute path and is used in a Qt resource"
    "Please set the QT_RESOURCE_ALIAS property"
    "errno=21 (Is a directory)"
    "output-path collision"
)
    assert_file_contains("docs/agent/COMMON_FAILURES.md" "${failureText}")
endforeach()

foreach(executionText IN ITEMS
    "Single-Agent Default"
    "Discovery Budget"
    "External Research"
    "Build-Tree Reuse"
    "Failure Rerun Rule"
    "Stop Conditions"
)
    assert_file_contains("docs/agent/EXECUTION_DISCIPLINE.md" "${executionText}")
endforeach()

foreach(efficiencyWorkflow IN ITEMS
    .agents/skills/source-command-implement/SKILL.md
    .agents/skills/source-command-test/SKILL.md
    .agents/skills/source-command-review/SKILL.md
    .agents/skills/source-command-design-qt-quick-ui/SKILL.md
    .claude/commands/implement.md
    .claude/commands/test.md
    .claude/commands/review.md
    .claude/commands/design-qt-quick-ui.md
)
    assert_file_contains("${efficiencyWorkflow}" "EXECUTION_DISCIPLINE.md")
endforeach()

foreach(adaptiveWorkflow IN ITEMS
    .agents/skills/source-command-implement/SKILL.md
    .agents/skills/source-command-test/SKILL.md
    .agents/skills/source-command-design-qt-quick-ui/SKILL.md
    .claude/commands/implement.md
    .claude/commands/test.md
    .claude/commands/design-qt-quick-ui.md
)
    assert_file_contains("${adaptiveWorkflow}" "V1")
    assert_file_contains("${adaptiveWorkflow}" "V4")
    assert_file_contains("${adaptiveWorkflow}" "NOT VERIFIED")
endforeach()

foreach(roadmapRule IN ITEMS RDM-001 RDM-002 RDM-003 RDM-004 RDM-005 CHG-005)
    assert_file_contains("AGENTS.md" "${roadmapRule}")
    assert_file_contains("docs/REVIEW.md" "${roadmapRule}")
endforeach()
foreach(roadmapSurface IN ITEMS AGENTS.md README.md docs/agent/README.md
    docs/agent/START_PROJECT.md docs/agent/EXECUTION_DISCIPLINE.md)
    assert_file_contains("${roadmapSurface}" "ROADMAP_AND_STATUS.md")
endforeach()
foreach(roadmapText IN ITEMS
    "Canonical task model" "Progress calculation" "Worked visual roadmap example"
    "3/10" "30%" "flowchart TD" "Text fallback" "Implemented / unverified"
    "release gate" "read-only" "git var GIT_AUTHOR_IDENT"
    "git var GIT_COMMITTER_IDENT" "force-with-lease"
)
    assert_file_contains("docs/agent/ROADMAP_AND_STATUS.md" "${roadmapText}")
endforeach()
foreach(roadmapEval IN ITEMS EVAL-RDM-001 EVAL-RDM-002 EVAL-CHG-005)
    assert_file_contains("evals/execution_efficiency.md" "${roadmapEval}")
endforeach()
assert_file_contains("AGENTS.md" "git var GIT_AUTHOR_IDENT")
assert_file_contains("AGENTS.md" "git var GIT_COMMITTER_IDENT")
assert_file_contains("AGENTS.md" "exact force-with-lease")
assert_file_contains("AGENTS.md" "read-only snapshot request")

foreach(exeRule IN ITEMS EXE-001 EXE-002 EXE-003 EXE-004 EXE-005 EXE-006 EXE-007 EXE-008)
    assert_file_contains("AGENTS.md" "${exeRule}")
    assert_file_contains("docs/REVIEW.md" "${exeRule}")
endforeach()

foreach(continuousSurface IN ITEMS
    AGENTS.md README.md CLAUDE.md .agents/README.md
    docs/agent/EXECUTION_DISCIPLINE.md docs/agent/START_PROJECT.md docs/REVIEW.md
)
    assert_file_contains("${continuousSurface}" "`execute`")
    assert_file_contains("${continuousSurface}" "`resume`")
endforeach()

foreach(continuousWorkflow IN ITEMS
    .agents/skills/source-command-implement/SKILL.md
    .agents/skills/source-command-design-qt-quick-ui/SKILL.md
    .claude/commands/implement.md
    .claude/commands/design-qt-quick-ui.md
)
    assert_file_contains("${continuousWorkflow}" "EXE-004")
    assert_file_contains("${continuousWorkflow}" "next eligible increment")
    assert_file_not_contains("${continuousWorkflow}" "then stop.")
endforeach()

foreach(continuousStart IN ITEMS
    docs/agent/START_PROJECT.md
    .agents/skills/source-command-start-project/SKILL.md
    .claude/commands/start-project.md
)
    assert_file_contains("${continuousStart}" "EXE-001 through EXE-008")
    assert_file_contains("${continuousStart}" "checkpoint")
endforeach()

foreach(continuousText IN ITEMS
    "Continuous Mission Mode" "Checkpoint example" "Mission termination"
    "docs/ROADMAP.md" "docs/EXECUTION_PROTOCOL.md" "docs/EXECUTION_STATE.md"
    "Do not duplicate live builds" "next eligible increment"
)
    assert_file_contains("docs/agent/EXECUTION_DISCIPLINE.md" "${continuousText}")
endforeach()
assert_file_contains("AGENTS.md" "`execute` and `resume` alone do not grant it")
assert_file_contains("AGENTS.md" "not a termination condition")
assert_file_not_contains("AGENTS.md" "\nStop\n")

foreach(exeEvalId IN ITEMS
    EVAL-EXE-001 EVAL-EXE-002 EVAL-EXE-003 EVAL-EXE-004 EVAL-EXE-005 EVAL-EXE-006
)
    assert_file_contains("evals/execution_efficiency.md" "${exeEvalId}")
endforeach()

foreach(effEvalId IN ITEMS
    EVAL-EFF-001
    EVAL-EFF-002
    EVAL-EFF-003
    EVAL-EFF-004
    EVAL-EFF-005
    EVAL-EFF-006
)
    assert_file_contains("evals/execution_efficiency.md" "${effEvalId}")
endforeach()

foreach(skill IN ITEMS
    .agents/skills/source-command-add-module/SKILL.md
    .agents/skills/source-command-implement/SKILL.md
    .claude/commands/add-module.md
    .claude/commands/implement.md
)
    assert_file_contains("${skill}" "global module fragment")
endforeach()

foreach(qtWorkflow IN ITEMS
    .agents/skills/source-command-design-qt-quick-ui/SKILL.md
    .claude/commands/design-qt-quick-ui.md
)
    assert_file_contains("${qtWorkflow}" "target-local")
    assert_file_contains("${qtWorkflow}" "*_qmltyperegistrations.cpp")
    assert_file_contains("${qtWorkflow}" "must not be `final`")
    assert_file_contains("${qtWorkflow}" "full default")
    assert_file_contains("${qtWorkflow}" "minimum, standard, and wide")
    assert_file_contains("${qtWorkflow}" "accidental dead space")
    assert_file_contains("${qtWorkflow}" "aimcpp_reject_final_qml_creatable_types")
    assert_file_contains("${qtWorkflow}" "strict `qmllint`")
    assert_file_contains("${qtWorkflow}" "Controls style")
    assert_file_contains("${qtWorkflow}" "binding loops")
    assert_file_contains("${qtWorkflow}" "timer-only")
    assert_file_contains("${qtWorkflow}" "QT_RESOURCE_ALIAS")
    assert_file_contains("${qtWorkflow}" "QT_QML_OUTPUT_DIRECTORY")
    assert_file_contains("${qtWorkflow}" "RUNTIME_OUTPUT_DIRECTORY")
endforeach()

foreach(appIconWorkflow IN ITEMS
    .agents/skills/source-command-design-qt-quick-ui/SKILL.md
    .agents/skills/source-command-test/SKILL.md
    .agents/skills/source-command-release/SKILL.md
    .claude/commands/design-qt-quick-ui.md
    .claude/commands/test.md
    .claude/commands/release.md
)
    assert_file_contains(
        "${appIconWorkflow}"
        "APP_ICONS_AND_BRANDING.md"
    )
    assert_file_contains("${appIconWorkflow}" "NOT VERIFIED")
endforeach()

foreach(verificationWorkflow IN ITEMS
    .agents/skills/source-command-implement/SKILL.md
    .agents/skills/source-command-test/SKILL.md
    .agents/skills/source-command-release/SKILL.md
    .claude/commands/implement.md
    .claude/commands/test.md
    .claude/commands/release.md
)
    assert_file_contains("${verificationWorkflow}" "full default")
    assert_file_contains("${verificationWorkflow}" "NOT VERIFIED")
    assert_file_contains("${verificationWorkflow}" "qmldir")
    assert_file_contains("${verificationWorkflow}" ".qmltypes")
endforeach()

foreach(visualWorkflow IN ITEMS
    .agents/skills/source-command-design-qt-quick-ui/SKILL.md
    .agents/skills/source-command-test/SKILL.md
    .agents/skills/source-command-release/SKILL.md
    .claude/commands/design-qt-quick-ui.md
    .claude/commands/test.md
    .claude/commands/release.md
)
    assert_file_contains("${visualWorkflow}" "acceptance matrix")
endforeach()

foreach(ciText IN ITEMS
    "macOS Clang project modules"
    "Fedora 43 GCC project modules"
    "Ubuntu 25.10 GCC project modules"
    "scripts/verify-linux.sh"
    "--no-tests=error"
)
    assert_file_contains(".github/workflows/ci.yml" "${ciText}")
endforeach()

foreach(readmeText IN ITEMS
    "AIMCPP_PROJECT_MODULES=ON"
    "AIMCPP_STANDARD_LIBRARY=HEADERS"
    "global module fragments"
    "Nested `QML_ELEMENT` adapter headers"
    "passing core"
    "unbuilt Qt executable"
    "`NOT VERIFIED`"
    "Explicit layout contracts"
    "Rendered visual acceptance"
    "START PROJECT"
    "What should the project be called?"
    "exact repository commit SHA"
    "Explicit Qt Quick Controls style selection"
    "zero project warnings"
    "fixed timer"
    "Generated QML sources remain project-relative"
    "receive deterministic"
    "same-name `MyApp` Qt integration fixture"
    "Platform-native application icon and branding workflows"
    "Adaptive `V0`–`V4` verification"
    "Single-agent execution by default"
)
    assert_file_contains("README.md" "${readmeText}")
endforeach()

foreach(evalId IN ITEMS
    EVAL-TCH-001
    EVAL-TCH-007
    EVAL-TCH-008
    EVAL-TCH-009
    EVAL-TCH-010
    EVAL-TCH-011
)
    assert_file_contains("evals/toolchains.md" "${evalId}")
endforeach()
assert_file_contains("evals/reflection.md" "EVAL-REF-010")
assert_file_contains("evals/reflection.md" "EVAL-REF-011")
assert_file_contains("evals/reflection.md" "EVAL-REF-012")
assert_file_contains("evals/reflection.md" "EVAL-REF-013")
assert_file_contains("evals/reflection.md" "EVAL-REF-014")
assert_file_contains("evals/reflection.md" "EVAL-REF-015")
assert_file_contains("evals/ui_and_syntax.md" "EVAL-UI-009")
assert_file_contains("evals/ui_and_syntax.md" "EVAL-UI-010")
assert_file_contains("evals/ui_and_syntax.md" "EVAL-UI-011")
assert_file_contains("evals/ui_and_syntax.md" "EVAL-UI-012")
assert_file_contains("evals/ui_and_syntax.md" "EVAL-UI-013")
assert_file_contains("evals/ui_and_syntax.md" "EVAL-UI-014")
assert_file_contains("evals/ui_and_syntax.md" "EVAL-UI-015")
assert_file_contains("evals/ui_and_syntax.md" "EVAL-UI-016")
assert_file_contains("evals/ui_and_syntax.md" "EVAL-SYN-007")
assert_file_contains("docs/agent/SYNTAX_AND_STYLE.md" "## Discarded Results (`SYN-008`)")
assert_file_contains("docs/agent/PATTERNS.md" "## Required Results Without Warning Noise")
assert_file_contains("docs/agent/PATTERNS.md" "## Standard Attributes: Focused Contracts")
assert_file_contains("README.md" "docs/agent/ATTRIBUTES.md")
assert_file_contains("docs/agent/README.md" "ATTRIBUTES.md")
assert_file_contains("docs/agent/API_DESIGN.md" "ATTRIBUTES.md")
assert_file_contains("docs/agent/SYNTAX_AND_STYLE.md" "ATTRIBUTES.md")
assert_file_contains("evals/README.md" "attributes.md")

foreach(attrRule IN ITEMS
    ATTR-001 ATTR-002 ATTR-003 ATTR-004 ATTR-005 ATTR-006 ATTR-007
    ATTR-008 ATTR-009 ATTR-010 ATTR-011 ATTR-012 ATTR-013 ATTR-014
)
    assert_file_contains("AGENTS.md" "${attrRule}")
    assert_file_contains("docs/agent/ATTRIBUTES.md" "${attrRule}")
endforeach()

foreach(attrName IN ITEMS
    "[[nodiscard]]"
    "[[noreturn]]"
    "[[deprecated("
    "[[fallthrough]]"
    "[[maybe_unused]]"
    "[[likely]]"
    "[[unlikely]]"
    "[[no_unique_address]]"
    "[[assume("
    "[[indeterminate]]"
    "[[carries_dependency]]"
    "[[optimize_for_synchronized]]"
    "alignas"
    "__has_cpp_attribute"
    "std::ignore"
)
    assert_file_contains("docs/agent/ATTRIBUTES.md" "${attrName}")
endforeach()

foreach(attrEval IN ITEMS
    EVAL-ATTR-001 EVAL-ATTR-002 EVAL-ATTR-003 EVAL-ATTR-004
    EVAL-ATTR-005 EVAL-ATTR-006 EVAL-ATTR-007 EVAL-ATTR-008
)
    assert_file_contains("evals/attributes.md" "${attrEval}")
endforeach()

foreach(safeRule IN ITEMS
    SAFE-001 SAFE-002 SAFE-003 SAFE-004 SAFE-005 SAFE-006
    SAFE-007 SAFE-008 SAFE-009 SAFE-010 SAFE-011 SAFE-012 SAFE-013
    SAFE-014 SAFE-015 SAFE-016 SAFE-017 SAFE-018 SAFE-019 SAFE-020
)
    assert_file_contains("AGENTS.md" "${safeRule}")
    assert_file_contains("docs/agent/SAFETY_AND_LIFETIME.md" "${safeRule}")
endforeach()

foreach(featureRule IN ITEMS FEAT-001 FEAT-002 FEAT-003 FEAT-004 FEAT-005 FEAT-006)
    assert_file_contains("AGENTS.md" "${featureRule}")
    assert_file_contains("docs/agent/CPP20_26_FEATURES.md" "${featureRule}")
endforeach()

foreach(featureName IN ITEMS
    "std::span"
    "std::mdspan"
    "std::jthread"
    "std::stop_token"
    "std::expected"
    "std::out_ptr"
    "std::start_lifetime_as"
    "std::ranges::borrowed_range"
    "ckd_mul"
    "std::span::at"
    "contract_assert"
    "std::function_ref"
    "std::inplace_vector"
)
    if(featureName STREQUAL "std::function_ref" OR
       featureName STREQUAL "std::inplace_vector")
        assert_file_contains("docs/agent/CPP20_26_FEATURES.md" "${featureName}")
    else()
        assert_file_contains("docs/agent/SAFETY_AND_LIFETIME.md" "${featureName}")
    endif()
endforeach()

foreach(safetyEval IN ITEMS
    EVAL-SAFE-001 EVAL-SAFE-002 EVAL-SAFE-003 EVAL-SAFE-004
    EVAL-SAFE-005 EVAL-SAFE-006 EVAL-SAFE-007 EVAL-SAFE-008
    EVAL-SAFE-009 EVAL-SAFE-010 EVAL-SAFE-011 EVAL-SAFE-012
    EVAL-SAFE-013 EVAL-SAFE-014 EVAL-SAFE-015 EVAL-SAFE-016
    EVAL-SAFE-017 EVAL-SAFE-018 EVAL-SAFE-019 EVAL-SAFE-020
    EVAL-SAFE-021 EVAL-SAFE-022
)
    assert_file_contains("evals/modern_cpp_safety.md" "${safetyEval}")
endforeach()
assert_file_contains("README.md" "SAFETY_AND_LIFETIME.md")
assert_file_contains("README.md" "CPP20_26_FEATURES.md")
assert_file_contains("README.md" "standardization and Contracts")
assert_file_contains("docs/REVIEW.md" "FEAT-006")
assert_file_contains("docs/REVIEW.md" "SAFE-014")
assert_file_contains("docs/REVIEW.md" "SAFE-020")
assert_file_contains("docs/agent/PATTERNS.md" "Capacity, Construction And Modern Container Access")
assert_file_contains("docs/agent/PATTERNS.md" "SAFE-014")
assert_file_contains("docs/agent/README.md" "SAFE-014")
assert_file_contains("docs/agent/CPP20_26_FEATURES.md" "reserve()")
assert_file_contains("docs/agent/PATTERNS.md" "C++26 Draft Contracts")
assert_file_contains("docs/agent/README.md" "FEAT-006")
assert_file_contains("docs/agent/SAFETY_AND_LIFETIME.md" "Standardization caution (2026-10-27)")
assert_file_contains("docs/agent/CPP20_26_FEATURES.md" "C++26 Draft Status (as of 2026-10-27)")
assert_file_contains("docs/agent/CPP20_26_FEATURES.md" "## FEAT-006")
assert_file_contains("evals/README.md" "22 adversarial")
assert_file_contains("docs/agent/README.md" "SAFETY_AND_LIFETIME.md")
assert_file_contains("docs/agent/README.md" "CPP20_26_FEATURES.md")
assert_file_contains("docs/agent/ERRORS_AND_RESOURCES.md" "SAFETY_AND_LIFETIME.md")
assert_file_contains("docs/agent/API_DESIGN.md" "CPP20_26_FEATURES.md")
assert_file_contains("docs/agent/TESTING_AND_VERIFICATION.md" "SAFETY_AND_LIFETIME.md")
assert_file_contains("evals/README.md" "modern_cpp_safety.md")

foreach(evalId IN ITEMS
    EVAL-APP-001
    EVAL-APP-002
    EVAL-APP-003
    EVAL-APP-004
    EVAL-APP-005
)
    assert_file_contains("evals/app_icons.md" "${evalId}")
endforeach()

foreach(evalId IN ITEMS
    EVAL-INI-001
    EVAL-INI-002
    EVAL-INI-003
    EVAL-INI-004
)
    assert_file_contains("evals/project_initiation.md" "${evalId}")
endforeach()

assert_file_contains("CMakeLists.txt" "NAME qt_quick_baseline_integration")

foreach(fixtureText IN ITEMS
    "project(MyApp"
    "FILE_SET CXX_MODULES"
    "CXX_SCAN_FOR_MODULES ON"
    "QT_RESOURCE_ALIAS"
    "QT_QML_OUTPUT_DIRECTORY"
    "RUNTIME_OUTPUT_DIRECTORY"
    "qt_add_qml_module(MyApp"
    "URI MyApp"
    "loadFromModule(QStringLiteral(\"MyApp\"), QStringLiteral(\"Main\"))"
    "MyApp_qmllint_strict"
    "-M MyApp"
    "QT_FATAL_WARNINGS=1"
)
    if(fixtureText MATCHES "loadFromModule")
        assert_file_contains(
            "tests/fixtures/qt_quick_baseline/src/bootstrap/main.cpp"
            "${fixtureText}"
        )
    elseif(fixtureText STREQUAL "QT_FATAL_WARNINGS=1")
        assert_file_contains(
            "tests/fixtures/qt_quick_baseline/CMakeLists.txt"
            "${fixtureText}"
        )
    else()
        assert_file_contains(
            "tests/fixtures/qt_quick_baseline/CMakeLists.txt"
            "${fixtureText}"
        )
    endif()
endforeach()

assert_file_not_contains(
    "tests/fixtures/qt_quick_baseline/CMakeLists.txt"
    "\"\${CMAKE_CURRENT_SOURCE_DIR}/ui/Main.qml\""
)
assert_text_before(
    "tests/fixtures/qt_quick_baseline/CMakeLists.txt"
    "QT_RESOURCE_ALIAS"
    "qt_add_qml_module(MyApp"
)

foreach(integrationText IN ITEMS
    "qml/MyApp/qmldir"
    "qml/MyApp/MyApp.qmltypes"
    "bin/MyApp"
    "foreach(expectedAlias IN ITEMS"
    "Main.qml"
    "leakedUiAliasPosition"
    "Qt baseline full build"
    "Qt baseline strict QML lint"
    "Qt baseline CTest"
)
    assert_file_contains(
        "tests/qt_quick_baseline_integration.cmake"
        "${integrationText}"
    )
endforeach()

foreach(preflightText IN ITEMS
    "aimcpp_reject_final_qml_creatable_types"
    "GUI-021"
    "QML_ELEMENT"
)
    assert_file_contains("cmake/AimcppProjectChecks.cmake" "${preflightText}")
    assert_file_contains("tests/project_checks.cmake" "${preflightText}")
endforeach()

message(STATUS
    "Knowledge contract verified: project initiation, modules, deterministic QML resources, platform-native application icons, separated outputs, full-product evidence, and visual acceptance remain synchronized."
)

# Core Guidelines and performance policy must remain routed and reviewable.
foreach(ruleId IN ITEMS CORE-001 CORE-002 CORE-003 PERF-001 PERF-002
    PERF-003 PERF-004 PERF-005 PERF-006 PERF-007 PERF-008)
    assert_file_contains("AGENTS.md" "${ruleId}")
    assert_file_contains("docs/REVIEW.md" "${ruleId}")
endforeach()
foreach(ruleId IN ITEMS PERF-009 PERF-010 PERF-011 PERF-012 PERF-013 PERF-014 PERF-015 PERF-016 PERF-017 PERF-018 PERF-019 PERF-020 PERF-021 PERF-022 PERF-023 PERF-024 PERF-025 PERF-026 PERF-027 PERF-028 PERF-029 PERF-030 PERF-031 PERF-032 PERF-033 PERF-034 PERF-035)
    foreach(surface IN ITEMS AGENTS.md docs/REVIEW.md docs/agent/PERFORMANCE.md)
        assert_file_contains("${surface}" "${ruleId}")
    endforeach()
endforeach()
foreach(evalId IN ITEMS EVAL-PERF-007 EVAL-PERF-008 EVAL-PERF-009 EVAL-PERF-010 EVAL-PERF-011 EVAL-PERF-012 EVAL-PERF-013 EVAL-PERF-014 EVAL-PERF-015 EVAL-PERF-016 EVAL-PERF-017)
    assert_file_contains("evals/core_guidelines_and_performance.md" "${evalId}")
endforeach()
assert_file_contains("docs/agent/PATTERNS.md" "Extreme Performance Patterns")
assert_file_exists("docs/agent/assets/performance/data-layout.svg")
assert_file_contains("docs/agent/PERFORMANCE.md" "assets/performance/data-layout.svg")
assert_file_exists("docs/agent/assets/performance/memory-hierarchy.svg")
assert_file_contains("docs/agent/PERFORMANCE.md" "assets/performance/memory-hierarchy.svg")
assert_file_exists("docs/agent/assets/performance/simd.svg")
assert_file_contains("docs/agent/PERFORMANCE.md" "assets/performance/simd.svg")
assert_file_exists("docs/agent/assets/performance/branch-prediction.svg")
assert_file_contains("docs/agent/PERFORMANCE.md" "assets/performance/branch-prediction.svg")
assert_file_exists("docs/agent/assets/performance/false-sharing.svg")
assert_file_contains("docs/agent/PERFORMANCE.md" "assets/performance/false-sharing.svg")
assert_file_exists("docs/agent/assets/performance/roofline.svg")
assert_file_contains("docs/agent/PERFORMANCE.md" "assets/performance/roofline.svg")
assert_file_exists("docs/agent/assets/performance/amdahl.svg")
assert_file_contains("docs/agent/PERFORMANCE.md" "assets/performance/amdahl.svg")
assert_file_exists("docs/agent/assets/performance/regression.svg")
assert_file_contains("docs/agent/PERFORMANCE.md" "assets/performance/regression.svg")
assert_file_exists("docs/agent/assets/performance/complexity.svg")
assert_file_contains("docs/agent/PERFORMANCE.md" "assets/performance/complexity.svg")
assert_file_contains("docs/agent/PERFORMANCE.md" "```mermaid")
assert_file_contains("docs/agent/PERFORMANCE.md" "Visual Engineering And Evidence Quality")
# The primary guide must teach the concrete techniques in context.
foreach(exampleText IN ITEMS "struct ParticleColumns" "std::pmr::monotonic_buffer_resource" "consteval auto makeTable" "concept Renderer" "std::string_view input" "void add(float* dst" "auto countBranch(" "auto countBranchless(" "std::hardware_destructive_interference_size" "-march=native" "perf record -g" "perf report" "-fsanitize=address,undefined" "BENCHMARK(BM_Sum)" "readU32BE")
    assert_file_contains("docs/agent/PERFORMANCE.md" "${exampleText}")
endforeach()
assert_file_contains("docs/agent/PERFORMANCE.md" "PERFORMANCE_EXAMPLES.md")
assert_file_contains("docs/agent/PERFORMANCE_EXAMPLES.md" "Worked quantitative models")
assert_file_contains("docs/agent/PERFORMANCE_EXAMPLES.md" "Google Benchmark")
assert_file_contains("docs/agent/assets/performance/amdahl.svg" "H654 V121")
assert_file_contains("docs/agent/assets/performance/amdahl.svg" "H87 V207")
assert_file_contains("docs/agent/assets/performance/regression.svg" "Median latency")
assert_file_contains("docs/agent/assets/performance/roofline.svg" "Crossover at 10 FLOP/byte")
foreach(surface IN ITEMS AGENTS.md README.md docs/agent/README.md)
    assert_file_contains("${surface}" "CORE_GUIDELINES.md")
    assert_file_contains("${surface}" "PERFORMANCE.md")
endforeach()
foreach(section IN ITEMS "In" "P" "I" "F" "C" "Enum" "R" "ES" "Per"
    "CP" "E" "Con" "T" "CPL" "SF" "SL" "A" "NR" "RF" "Pro" "GSL"
    "NL" "FAQ" "Appendix A" "Appendix B" "Appendix C" "Appendix D"
    "Glossary" "To-do")
    assert_file_contains("docs/agent/CORE_GUIDELINES.md" "| ${section}")
endforeach()
foreach(perRule IN ITEMS 1 2 3 4 5 6 7 10 11 12 13 14 15 16 17 18 19 30)
    assert_file_contains("docs/agent/PERFORMANCE.md" "| Per.${perRule} |")
endforeach()
foreach(evalId IN ITEMS EVAL-PERF-001 EVAL-PERF-002 EVAL-PERF-003
    EVAL-PERF-004 EVAL-PERF-005 EVAL-PERF-006 EVAL-CORE-001
    EVAL-CORE-002 EVAL-CORE-003)
    assert_file_contains("evals/core_guidelines_and_performance.md" "${evalId}")
endforeach()
assert_file_contains("evals/README.md" "core_guidelines_and_performance.md")
assert_file_contains("docs/agent/PATTERNS.md" "Evidence-Driven Performance Engineering")

# Reuse and strong-value review rules must reach the guides and agent workflows.
foreach(reuseSurface IN ITEMS docs/agent/ARCHITECTURE.md docs/REVIEW.md
    evals/review.md .agents/skills/source-command-implement/SKILL.md .claude/commands/implement.md)
    assert_file_contains("${reuseSurface}" "ARC-008")
endforeach()
foreach(valueSurface IN ITEMS docs/agent/API_DESIGN.md docs/REVIEW.md
    evals/review.md .agents/skills/source-command-implement/SKILL.md .claude/commands/implement.md)
    assert_file_contains("${valueSurface}" "API-009")
endforeach()

foreach(persistenceSurface IN ITEMS docs/agent/PERSISTENCE.md docs/agent/ARCHITECTURE.md
    docs/REVIEW.md evals/review.md .agents/skills/source-command-implement/SKILL.md .claude/commands/implement.md)
    assert_file_contains("${persistenceSurface}" "DB-001")
    assert_file_contains("${persistenceSurface}" "DB-010")
endforeach()

# Modern data modeling policy must remain discoverable, reviewable and tested.
foreach(modelRule IN ITEMS MDL-001 MDL-002 MDL-003 MDL-004 MDL-005 MDL-006 MDL-007 MDL-008)
    foreach(surface IN ITEMS AGENTS.md docs/REVIEW.md docs/agent/DATA_MODELING.md)
        assert_file_contains("${surface}" "${modelRule}")
    endforeach()
endforeach()
foreach(surface IN ITEMS AGENTS.md README.md docs/agent/README.md
    docs/agent/API_DESIGN.md docs/agent/SYNTAX_AND_STYLE.md docs/agent/PATTERNS.md
    .agents/skills/source-command-implement/SKILL.md .claude/commands/implement.md)
    assert_file_contains("${surface}" "DATA_MODELING.md")
endforeach()
foreach(modelEval IN ITEMS EVAL-MDL-001 EVAL-MDL-002 EVAL-MDL-003 EVAL-MDL-004 EVAL-MDL-005 EVAL-MDL-006)
    assert_file_contains("evals/data_modeling.md" "${modelEval}")
endforeach()
foreach(typeRule IN ITEMS FEAT-034 FEAT-035 FEAT-036 FEAT-037 FEAT-038 FEAT-039)
    assert_file_contains("docs/policy/CPP_ENGINEERING.md" "${typeRule}")
    assert_file_contains("docs/agent/TYPE_SELECTION.md" "${typeRule}")
endforeach()
foreach(typeSurface IN ITEMS AGENTS.md docs/agent/README.md policy/routes.tsv)
    assert_file_contains("${typeSurface}" "TYPE_SELECTION.md")
endforeach()
assert_file_contains("docs/REVIEW.md" "FEAT-034")
assert_file_contains("evals/README.md" "type_selection.md")
foreach(typeEval RANGE 1 14)
    if(typeEval LESS 10)
        set(typeEvalId "EVAL-TYPE-00${typeEval}")
    else()
        set(typeEvalId "EVAL-TYPE-0${typeEval}")
    endif()
    assert_file_contains("evals/type_selection.md" "${typeEvalId}")
endforeach()
assert_file_contains("evals/README.md" "data_modeling.md")
assert_file_contains("CMakeLists.txt" "NAME data_modeling_tests")
foreach(exampleText IN ITEMS "std::is_aggregate_v<Descriptor>" "std::optional<Revision>"
    "concept PassiveData" "PositiveVersion::make" "static_assert(valid(users))")
    assert_file_contains("docs/agent/DATA_MODELING.md" "${exampleText}")
    assert_file_contains("tests/data_modeling_tests.cpp" "${exampleText}")
endforeach()

# Source layout policy, tooling and agent routing remain synchronized.
foreach(layoutRule IN ITEMS SYN-024 SYN-025 SYN-026 SYN-027 SYN-028 SYN-029 SYN-030 SYN-033 SYN-034)
    foreach(surface IN ITEMS AGENTS.md docs/REVIEW.md docs/agent/SOURCE_LAYOUT.md)
        assert_file_contains("${surface}" "${layoutRule}")
    endforeach()
endforeach()
foreach(surface IN ITEMS AGENTS.md README.md docs/agent/README.md
    docs/agent/SYNTAX_AND_STYLE.md docs/agent/MODULES.md docs/agent/PATTERNS.md
    .agents/skills/source-command-implement/SKILL.md .claude/commands/implement.md)
    assert_file_contains("${surface}" "SOURCE_LAYOUT.md")
endforeach()
foreach(layoutEval IN ITEMS EVAL-LAYOUT-001 EVAL-LAYOUT-002 EVAL-LAYOUT-003 EVAL-LAYOUT-004 EVAL-LAYOUT-006 EVAL-LAYOUT-007 EVAL-LAYOUT-008 EVAL-LAYOUT-009)
    assert_file_contains("evals/source_layout.md" "${layoutEval}")
endforeach()
assert_file_contains("evals/README.md" "source_layout.md")
assert_file_contains(".clang-format" "AllowShortEnumsOnASingleLine: true")
assert_file_contains("tests/fixtures/layout_expected.txt" "enum class Status { Idle, Running, Stopped };")
assert_file_contains("CMakeLists.txt" "tests/systems_policy_tests.cpp")
assert_file_contains("tests/systems_policy_tests.cpp" "static_assert(!decodeOpcode(0x0003))")
assert_file_contains("evals/core_guidelines_and_performance.md" "EVAL-PERF-041")
assert_file_contains("evals/architecture_and_production.md" "EVAL-PRD-003")
foreach(surface IN ITEMS docs/policy/CPP_ENGINEERING.md docs/agent/PERFORMANCE.md docs/REVIEW.md policy/routes.tsv)
    assert_file_contains("${surface}" "PERF-041")
endforeach()
assert_file_contains(".clang-format" "IndentWidth: 4")
assert_file_contains(".clang-format" "SeparateDefinitionBlocks: Always")
assert_file_contains("docs/policy/CPP_ENGINEERING.md" "MUST stay on one line")
assert_file_contains("docs/agent/SOURCE_LAYOUT.md" "using Records = mem::HashMap<int, mem::Vector<mem::String>>;")
assert_file_contains("scripts/check-format.cmake" "tests/formatter_layout_tests.cmake")
assert_file_contains("tests/fixtures/layout_expected.txt" "using Records = mem::HashMap<int, mem::Vector<mem::String>>;")
assert_file_contains(".github/workflows/ci.yml" "scripts/check-format.cmake")
assert_file_contains(".github/workflows/ci.yml" "ctest --test-dir build/source-audit")

# Source and build hygiene policies must remain discoverable.
foreach(rule IN ITEMS SYN-031 SYN-032 BLD-021 BLD-022 BLD-023 VER-020)
    assert_file_contains("AGENTS.md" "${rule}")
    assert_file_contains("docs/REVIEW.md" "${rule}")
endforeach()
assert_file_contains("docs/agent/SOURCE_LAYOUT.md" "WARN_IF_UNDOCUMENTED")
assert_file_contains("docs/agent/CMAKE_AND_TOOLCHAINS.md" "TYPE HEADERS")
assert_file_contains("docs/agent/CMAKE_AND_TOOLCHAINS.md" "Boost::json")
assert_file_contains("evals/source_layout.md" "EVAL-LAYOUT-005")
assert_file_contains("evals/toolchains.md" "EVAL-TCH-013")
foreach(rule IN ITEMS BLD-024 BLD-025 BLD-026 VER-021)
    assert_file_contains("AGENTS.md" "${rule}")
endforeach()
assert_file_contains("docs/agent/CMAKE_AND_TOOLCHAINS.md" "BLD-024–026")
foreach(rule IN ITEMS BLD-027 BLD-028 BLD-029)
    assert_file_contains("AGENTS.md" "${rule}")
    assert_file_contains("docs/policy/PLATFORM_AND_BUILD.md" "${rule}")
endforeach()
assert_file_contains("docs/agent/CMAKE_AND_TOOLCHAINS.md" "Module ownership versus library artifacts")
assert_file_contains("docs/agent/LIBRARY_AND_SDK_DESIGN.md" "BLD-027–029")
assert_file_contains("evals/toolchains.md" "EVAL-TCH-015")
assert_file_contains("evals/toolchains.md" "EVAL-TCH-014")

# Modern language adoption and compatibility catalogue remain routed.
foreach(modernRule IN ITEMS FEAT-007 FEAT-008 FEAT-009 FEAT-010 FEAT-011)
    assert_file_contains("AGENTS.md" "${modernRule}")
    assert_file_contains("docs/REVIEW.md" "${modernRule}")
endforeach()
foreach(surface IN ITEMS AGENTS.md README.md docs/agent/README.md
    docs/agent/CPP20_26_FEATURES.md .agents/skills/source-command-implement/SKILL.md
    .claude/commands/implement.md)
    assert_file_contains("${surface}" "MODERN_LANGUAGE.md")
    assert_file_contains("${surface}" "COMPATIBILITY_AND_MIGRATION.md")
endforeach()
foreach(topic IN ITEMS language/classes language/aggregate_initialization
    language/enum language/using_declaration language/attributes language/tu_local
    language/variable_template language/except_spec language/requires concepts ranges
    language/consteval language/constexpr language/constinit language/coroutines
    language/operator_reflection language/default_comparisons language/template_for
    language/structured_binding language/contract_assert language/pack_indexing
    language/splice_specifiers preprocessor preprocessor/error)
    assert_file_contains("docs/agent/MODERN_LANGUAGE.md" "https://cppreference.com/cpp/${topic}")
endforeach()
foreach(legacy IN ITEMS "std::result_of" "std::aligned_storage" "std::rel_ops"
    "std::shared_ptr::unique" "std::wstring_convert" "std::memory_order::consume"
    "std::filesystem::u8path" "std::pmr::polymorphic_allocator::destroy"
    "Annex D" "diff.cpp17" "diff.cpp20" "diff.cpp23")
    assert_file_contains("docs/agent/COMPATIBILITY_AND_MIGRATION.md" "${legacy}")
endforeach()
foreach(evalId IN ITEMS EVAL-FEAT-007 EVAL-FEAT-008 EVAL-FEAT-009 EVAL-FEAT-010
    EVAL-FEAT-011 EVAL-FEAT-012 EVAL-FEAT-013)
    assert_file_contains("evals/modern_language.md" "${evalId}")
endforeach()
assert_file_contains("evals/README.md" "modern_language.md")
assert_file_contains("CMakeLists.txt" "NAME modern_language_tests")

# Declaration ownership and system-boundary guidance remain discoverable.
foreach(boundaryRule IN ITEMS MOD-013 MOD-014 ATTR-005 FEAT-012 FEAT-013
    FEAT-014 FEAT-015 FEAT-016 FEAT-017)
    assert_file_contains("AGENTS.md" "${boundaryRule}")
    assert_file_contains("docs/agent/LANGUAGE_AND_SYSTEM_BOUNDARIES.md" "${boundaryRule}")
    assert_file_contains("docs/REVIEW.md" "${boundaryRule}")
endforeach()
foreach(topic IN ITEMS "language/conflicting_declarations#Multiple_declarations_of_the_same_entity"
    "language/modules#Module_ownership" io language/attributes/deprecated chrono
    "language/function#Deleted_functions" language/string_literal utility/stacktrace_entry language/asm)
    assert_file_contains("docs/agent/LANGUAGE_AND_SYSTEM_BOUNDARIES.md" "https://cppreference.com/cpp/${topic}")
endforeach()
foreach(surface IN ITEMS AGENTS.md README.md docs/agent/README.md docs/agent/MODULES.md
    docs/agent/ATTRIBUTES.md docs/agent/PLATFORM_BOUNDARIES.md
    docs/agent/MODERN_LANGUAGE.md docs/agent/CPP20_26_FEATURES.md)
    assert_file_contains("${surface}" "LANGUAGE_AND_SYSTEM_BOUNDARIES.md")
endforeach()
foreach(boundaryEval IN ITEMS EVAL-BOUNDARY-001 EVAL-BOUNDARY-002 EVAL-BOUNDARY-003
    EVAL-BOUNDARY-004 EVAL-BOUNDARY-005 EVAL-BOUNDARY-006)
    assert_file_contains("evals/language_and_system_boundaries.md" "${boundaryEval}")
endforeach()
assert_file_contains("evals/README.md" "language_and_system_boundaries.md")
assert_file_contains("CMakeLists.txt" "NAME system_boundaries_tests")

# System architecture and production additions.
foreach(rule IN ITEMS ARC-009 ARC-010 ARC-011 ARC-012 ARC-013 ARC-014 ARC-015 ARC-016 ARC-017 ARC-018 PRD-001 PRD-002 PRD-003 PRD-004 PRD-005 PRD-006 PRD-007)
    assert_file_contains("docs/policy/SYSTEM_DESIGN.md" "${rule}")
    assert_file_contains("docs/REVIEW.md" "${rule}")
endforeach()
foreach(required IN ITEMS docs/policy/BASELINE_RULE_IDS.txt scripts/check-policy.cmake scripts/check-architecture.cmake tests/architecture_fitness_tests.cmake tests/architecture_reference_tests.cpp tests/fixtures/architecture/architecture.json docs/agent/architecture/ARCHITECTURE_SELECTION.md docs/agent/architecture/ARCHITECTURE_DECISIONS.md docs/agent/architecture/DESIGN_PATTERNS.md docs/agent/architecture/DISTRIBUTED_SYSTEMS.md docs/agent/production/PRODUCTION_ENGINEERING.md evals/architecture_and_production.md)
    assert_file_exists("${required}")
endforeach()
assert_file_contains("CMakeLists.txt" "NAME architecture_reference_tests")
assert_file_contains("CMakeLists.txt" "NAME modern_language_fallback_tests")
assert_file_contains(".github/workflows/ci.yml" "scripts/check-policy.cmake")
assert_file_contains(".github/workflows/ci.yml" "scripts/check-architecture.cmake")

# Executable architecture and independent evaluation evidence.
foreach(required IN ITEMS
    scripts/check-build-architecture.cmake tests/build_architecture_tests.cmake
    tests/build_architecture_negative.cmake tests/system_reference_tests.cmake
    tests/fixtures/system_reference/query_oracle.cpp
    tests/fixtures/system_reference/README.md tests/fixtures/system_reference/distributed.cpp
    tests/fixtures/system_reference/local_first.cpp tests/fixtures/system_reference/sqlite_store.hpp
    tests/fixtures/system_reference/plugin_api.h tests/fixtures/system_reference/plugin.cpp
    tests/fixtures/system_reference/plugin_host.cpp
    evals/controlled_cases.json evals/CONTROLLED_EVALUATION.md)
    assert_file_exists("${required}")
endforeach()
foreach(testName IN ITEMS system_reference_tests plugin_reference_tests architecture_build_graph
    architecture_build_graph_negative build_architecture_parser_tests architecture_source_graph)
    assert_file_contains("CMakeLists.txt" "NAME ${testName}")
endforeach()
assert_file_contains("CMakeLists.txt" "cmake_file_api(QUERY API_VERSION 1 CODEMODEL 2)")
assert_file_contains("docs/agent/architecture/ARCHITECTURE_DECISIONS.md" "check-build-architecture.cmake")
assert_file_contains("docs/agent/production/PRODUCTION_ENGINEERING.md" "CONTROLLED_EVALUATION.md")
assert_file_contains("docs/agent/architecture/DISTRIBUTED_SYSTEMS.md" "system_reference/README.md")
assert_file_contains("evals/CONTROLLED_EVALUATION.md" "NOT evaluations")

# SIMD adoption and operation-specific verification.
foreach(rule IN ITEMS PERF-036 PERF-037 PERF-038 PERF-039 PERF-040)
    assert_file_contains("docs/policy/CPP_ENGINEERING.md" "${rule}")
    assert_file_contains("docs/REVIEW.md" "${rule}")
endforeach()
foreach(guide IN ITEMS SIMD VECTORIZATION CPU_DISPATCH DATA_LAYOUT CACHE_OPTIMIZATION)
    assert_file_exists("docs/agent/performance/${guide}.md")
endforeach()
foreach(required IN ITEMS cmake/SimdReference.cmake tests/simd_tests.cpp
    tests/fixtures/simd/kernels.hpp tests/fixtures/simd/scalar.cpp tests/fixtures/simd/vector.cpp
    tests/fixtures/simd/partial.cpp tests/fixtures/simd/masks.cpp tests/fixtures/simd/benchmark.cpp
    tests/fixtures/simd/README.md evals/simd_engineering.md)
    assert_file_exists("${required}")
endforeach()
assert_file_contains("AGENTS.md" "docs/agent/performance/SIMD.md")
assert_file_contains("docs/agent/performance/SIMD.md" "https://cppreference.com/cpp/numeric/simd")
assert_file_contains("CMakeLists.txt" "include(cmake/SimdReference.cmake)")
assert_file_contains("cmake/SimdReference.cmake" "AIMCPP_REQUIRE_STANDARD_SIMD")
assert_file_contains("cmake/SimdReference.cmake" "check_cxx_source_runs")
assert_file_contains("cmake/SimdReference.cmake" "__cpp_lib_simd")

# Hive and embedded resources.
foreach(rule IN ITEMS FEAT-018 FEAT-019 FEAT-020)
    assert_file_contains("docs/policy/CPP_ENGINEERING.md" "${rule}")
    assert_file_contains("docs/REVIEW.md" "${rule}")
endforeach()
foreach(required IN ITEMS docs/agent/containers/HIVE.md docs/agent/RESOURCE_EMBEDDING.md
    cmake/HiveEmbedReference.cmake tests/fixtures/hive/hive_tests.cpp tests/fixtures/hive/README.md
    tests/fixtures/embed/embed_tests.cpp tests/fixtures/embed/resource.bin
    tests/fixtures/embed/generate_bytes.cmake tests/fixtures/embed/README.md
    tests/embed_generator_tests.cmake tests/embed_rebuild_test.cmake evals/hive_and_resource_embedding.md)
    assert_file_exists("${required}")
endforeach()
assert_file_contains("AGENTS.md" "docs/agent/containers/HIVE.md")
assert_file_contains("AGENTS.md" "docs/agent/RESOURCE_EMBEDDING.md")
assert_file_contains("docs/agent/containers/HIVE.md" "https://cppreference.com/cpp/container/hive")
assert_file_contains("docs/agent/RESOURCE_EMBEDDING.md" "https://cppreference.com/cpp/preprocessor/embed")
assert_file_contains("CMakeLists.txt" "include(cmake/HiveEmbedReference.cmake)")
assert_file_contains("cmake/HiveEmbedReference.cmake" "__cpp_lib_hive")
assert_file_contains("cmake/HiveEmbedReference.cmake" "__cpp_pp_embed")
assert_file_contains("cmake/HiveEmbedReference.cmake" "OBJECT_DEPENDS")

# Scoped namespace usage and lookup.
assert_file_exists("docs/agent/NAMESPACE_USAGE.md")
assert_file_exists("evals/namespace_usage.md")
assert_file_contains("AGENTS.md" "docs/agent/NAMESPACE_USAGE.md")
assert_file_contains("docs/policy/CPP_ENGINEERING.md" "Scoped namespace usage and name lookup")
assert_file_contains("docs/agent/SYNTAX_AND_STYLE.md" "NAMESPACE_USAGE.md")
assert_file_contains("docs/agent/MODULES.md" "NAMESPACE_USAGE.md")
assert_file_contains("docs/REVIEW.md" "SYN-013")
assert_file_contains("CMakeLists.txt" "AIMCPP_NAMESPACE_AMBIGUOUS_COMPILES")
foreach(unit IN ITEMS core.cppm core.cpp consumer.cpp file_scope.cpp)
    assert_file_exists("tests/fixtures/namespace_usage/${unit}")
endforeach()

# Optional compiler-assisted safety must remain discoverable and opt-in.
foreach(rule IN ITEMS SAFE-021 SAFE-022 SAFE-023 SAFE-024 SAFE-025 SAFE-026 SAFE-027 SAFE-028)
    assert_file_contains("docs/policy/CPP_ENGINEERING.md" "${rule}")
    assert_file_contains("evals/pre_safety.md" "${rule}")
endforeach()
foreach(rule IN ITEMS BLD-018 BLD-019)
    assert_file_contains("docs/policy/PLATFORM_AND_BUILD.md" "${rule}")
endforeach()
assert_file_contains("AGENTS.md" "docs/agent/PRE_SAFETY.md")
assert_file_contains("docs/agent/PROJECT_CMAKE_BASELINE.md" "aimcpp_enable_pre_safety")
assert_file_contains("CMakeLists.txt" "include(cmake/AimcppPreSafety.cmake)")
assert_file_contains("cmake/AimcppPreSafety.cmake" "option(ENABLE_PRE_SAFETY")
assert_file_contains("cmake/AimcppPreSafety.cmake" "check_cxx_compiler_flag")
assert_file_contains("cmake/AimcppPreSafety.cmake" "formal memory safety NOT ESTABLISHED")
assert_file_contains("tests/fixtures/pre_safety/CMakeLists.txt" "pre_safety_rejects_dangling")
assert_file_contains("docs/agent/PRE_SAFETY.md" "NOT VERIFIED")

# Framework integration and governance.
foreach(rule IN ITEMS GOV-001 GOV-002 GOV-003 GOV-004 GOV-005 GOV-006 GOV-007 GOV-008 GOV-009 GOV-010)
    assert_file_contains("docs/policy/AGENT_GOVERNANCE.md" "${rule}")
endforeach()
foreach(rule IN ITEMS FEAT-021 FEAT-022 FEAT-023 FEAT-024 FEAT-025)
    assert_file_contains("docs/policy/CPP_ENGINEERING.md" "${rule}")
endforeach()
assert_file_contains("docs/policy/VERIFICATION_AND_DELIVERY.md" "TST-011")
foreach(required IN ITEMS docs/FRAMEWORK_ROADMAP.md docs/agent/AGENT_GOVERNANCE.md
    docs/agent/CONTEXT_ENGINEERING.md docs/agent/POLICY_MIGRATION.md
    docs/agent/SPEC_DRIVEN_DEVELOPMENT.md docs/agent/MULTI_AGENT_ENGINEERING.md
    docs/agent/RECORD_VALIDATION.md docs/agent/AGENT_ADAPTERS.md docs/agent/ADVANCED_ENGINEERING.md
    policy/routes.tsv schemas/policy-lock.schema.json schemas/checkpoint.schema.json schemas/evidence.schema.json
    src/policy/policy.cppm src/policy/policy.cpp src/cli/main.cpp
    scripts/RecordValidation.cmake scripts/verify-record.cmake scripts/agent-eval.cmake
    scripts/AuthorityRevision.cmake scripts/plan-policy-migration.cmake tests/policy_migration_tests.cmake
    tests/policy_cli_tests.cmake tests/record_tests.cmake tests/agent_eval_tests.cmake
    cmake/AdvancedReference.cmake tests/advanced_engineering_tests.cpp
    .github/copilot-instructions.md .cursor/rules/aimcpp.mdc GEMINI.md
    evals/agent_governance.md)
    assert_file_exists("${required}")
endforeach()
foreach(profile IN ITEMS Minimal ModernCpp HighPerformance MemorySafe QtQuick Embedded Production SafetyCritical)
    assert_file_exists("profiles/${profile}.profile")
endforeach()
foreach(workflow IN ITEMS audit-policy enforce-policy upgrade-policy)
    assert_file_exists(".agents/skills/source-command-${workflow}/SKILL.md")
    assert_file_exists(".claude/commands/${workflow}.md")
endforeach()
assert_file_contains("AGENTS.md" "docs/policy/AGENT_GOVERNANCE.md")
assert_file_contains("CMakeLists.txt" "policy_cli_tests")
assert_file_contains("CMakeLists.txt" "policy_record_tests")
assert_file_contains("CMakeLists.txt" "agent_eval_harness_tests")
assert_file_contains("CMakeLists.txt" "AIMCPP_REQUIRE_QT_BASELINE")

# Adapter and independent evaluation integrity gates.
foreach(required IN ITEMS scripts/check-agent-adapters.cmake tests/agent_adapter_tests.cmake)
    assert_file_exists("${required}")
endforeach()
assert_file_contains("CMakeLists.txt" "agent_adapter_tests")
assert_file_contains(".github/workflows/ci.yml" "scripts/check-agent-adapters.cmake")
assert_file_contains("scripts/agent-eval.cmake" "MANIFEST_SHA256")
assert_file_contains("scripts/agent-eval.cmake" "DISQUALIFIED PAIR")

# All standard container families are routed to engineering decision guides.
foreach(rule IN ITEMS FEAT-026 FEAT-027 FEAT-028 FEAT-029 FEAT-030 FEAT-031 FEAT-032 FEAT-033)
    assert_file_contains("docs/policy/CPP_ENGINEERING.md" "**${rule}**")
endforeach()
foreach(guide IN ITEMS README SEQUENCE INPLACE_VECTOR ASSOCIATIVE ADAPTORS VIEWS_AND_RESOURCES HIVE)
    assert_file_exists("docs/agent/containers/${guide}.md")
endforeach()
foreach(required IN ITEMS cmake/ContainerReference.cmake tests/fixtures/containers/sequence_associative.cpp tests/fixtures/containers/inplace_vector.cpp tests/fixtures/containers/flat_map.cpp tests/fixtures/containers/flat_set.cpp evals/container_engineering.md)
    assert_file_exists("${required}")
endforeach()
assert_file_contains("AGENTS.md" "docs/agent/containers/README.md")
assert_file_contains("CMakeLists.txt" "cmake/ContainerReference.cmake")
assert_file_contains("policy/routes.tsv" "FEAT-028|docs/agent/containers/INPLACE_VECTOR.md")
assert_file_contains("docs/agent/containers/INPLACE_VECTOR.md" "202603L")
assert_file_contains("docs/agent/containers/INPLACE_VECTOR.md" "unchecked_emplace_back")
assert_file_contains("evals/README.md" "container_engineering.md")

# Execution intensity is canonical, routed and reflected in workflow/eval contracts.
foreach(i RANGE 1 10)
    if(i LESS 10)
        set(id "00${i}")
    else()
        set(id "0${i}")
    endif()
    assert_file_contains("docs/policy/EXECUTION_PROFILES.md" "**PRF-${id}**")
    assert_file_contains("evals/execution_efficiency.md" "EVAL-PRF-${id}")
endforeach()
foreach(level IN ITEMS FAST NORMAL HIGH ULTRA)
    assert_file_contains("AGENTS.md" "Execution Level: ${level}")
    assert_file_contains("docs/policy/EXECUTION_PROFILES.md" "Execution Level: ${level}")
endforeach()
foreach(surface IN ITEMS docs/policy/FOUNDATIONS.md docs/agent/EXECUTION_DISCIPLINE.md docs/agent/ROADMAP_AND_STATUS.md docs/agent/TESTING_AND_VERIFICATION.md docs/REVIEW.md README.md)
    assert_file_contains("${surface}" "PRF-")
endforeach()
assert_file_contains("docs/policy/EXECUTION_PROFILES.md" "NORMAL is the default")
assert_file_contains("docs/policy/EXECUTION_PROFILES.md" "two corrective retries")
assert_file_contains("docs/policy/EXECUTION_PROFILES.md" "No continuous mission or automatic chaining")
assert_file_contains("policy/routes.tsv" "PRF|docs/agent/EXECUTION_DISCIPLINE.md")
assert_file_contains("src/cli/main.cpp" "requested.emplace_back(\"PRF\")")

# Product delivery and native tooling are required for consumer projects.
foreach(id IN ITEMS EFF-011 EFF-012 EXE-009 EXE-010)
    assert_file_contains("docs/policy/FOUNDATIONS.md" "**${id}**")
    assert_file_contains("evals/execution_efficiency.md" "EVAL-${id}")
endforeach()
assert_file_contains("AGENTS.md" "all C++ consumer projects")
assert_file_contains("AGENTS.md" "inline Python helpers")
assert_file_contains("docs/policy/EXECUTION_PROFILES.md" "EFF-011/012 and EXE-009/010")
assert_file_contains("docs/agent/EXECUTION_DISCIPLINE.md" "STALLED")
assert_file_contains("docs/agent/ROADMAP_AND_STATUS.md" "EXE-009/010")
assert_file_contains("docs/agent/TESTING_AND_VERIFICATION.md" "EFF-011/012")
assert_file_contains("docs/agent/CMAKE_AND_TOOLCHAINS.md" "EFF-011/012")
assert_file_contains("README.md" "Recover a stalled development mission")
assert_file_contains("evals/execution_efficiency.md" "EVAL-EXE-011")

# SDK source directories are organizational, not declaration ownership.
assert_file_contains("docs/policy/ARCHITECTURE.md" "This is not a mandatory repository-name directory.")
assert_file_contains("docs/agent/LIBRARY_AND_SDK_DESIGN.md" "repeat that directory under `src/`")
assert_file_contains("docs/agent/MODULES.md" "Directory hierarchy is independent of named-module identity.")

# Declaration-only documentation convention and legal metadata.
assert_file_contains("docs/policy/CPP_ENGINEERING.md" "Ordinary .cpp implementation,")
assert_file_contains("docs/policy/CPP_ENGINEERING.md" "Do not add a standalone SPDX-License-Identifier")
assert_file_contains("docs/agent/SOURCE_LAYOUT.md" "@file        client.cppm")
assert_file_contains("docs/agent/SOURCE_LAYOUT.md" "ALIASES += license=")

# Persistent orchestration is opt-in and routed; these are structural checks,
# not proof of scheduling or agent behavior.
foreach(id IN ITEMS 001 002 003 004 005 006 007 008 009 010 011 012)
    assert_file_contains("docs/policy/PERSISTENT_ORCHESTRATION.md" "**ORC-${id}**")
    assert_file_contains("evals/persistent_orchestration.md" "EVAL-ORC-${id}")
endforeach()
assert_file_contains("AGENTS.md" "docs/policy/PERSISTENT_ORCHESTRATION.md")
assert_file_contains("AGENTS.md" "docs/agent/PERSISTENT_ORCHESTRATION.md")
assert_file_contains("policy/routes.tsv" "ORC|docs/agent/PERSISTENT_ORCHESTRATION.md")
assert_file_contains("README.md" "docs/agent/orchestration/OPENAI_DOT.md")
assert_file_contains("docs/agent/AGENT_ADAPTERS.md" "orchestration/OPENAI_DOT.md")
assert_file_contains("evals/README.md" "persistent_orchestration.md")

# Semantic policy routes are checked without imposing a syntactic preference.
assert_file_contains("docs/policy/CPP_ENGINEERING.md" "Select return syntax by contract and readability")
assert_file_contains("docs/policy/CPP_ENGINEERING.md" "Neither spelling is mandatory")
assert_file_contains("docs/agent/SYNTAX_AND_STYLE.md" "placeholder deduction")
assert_file_contains("docs/agent/DATA_MODELING.md" "State Transitions, Snapshots And Concurrency")
assert_file_contains("docs/agent/LIBRARY_AND_SDK_DESIGN.md" "C++ module can hide names")
assert_file_contains("AGENTS.md" "synchronized state")
assert_file_contains("policy/routes.tsv" "MDL-007|docs/agent/LIBRARY_AND_SDK_DESIGN.md")
foreach(modelEval IN ITEMS EVAL-MDL-007 EVAL-MDL-008 EVAL-MDL-009)
    assert_file_contains("evals/data_modeling.md" "${modelEval}")
endforeach()

# Keep the style contract visible in the agent guidance and formatter oracle.
foreach(option IN ITEMS "AfterClass: true" "AfterStruct: true")
    assert_file_contains(".clang-format" "${option}")
endforeach()
foreach(surface IN ITEMS docs/agent/SYNTAX_AND_STYLE.md tests/fixtures/layout_expected.txt)
    assert_file_contains("${surface}" "[[nodiscard]] std::expected<void, Error> start();")
    assert_file_contains("${surface}" "[[nodiscard]] std::expected<void, Error> stop();")
endforeach()
foreach(surface IN ITEMS docs/agent/SOURCE_LAYOUT.md tests/fixtures/layout_expected.txt)
    assert_file_contains("${surface}" "using u8  = std::uint8_t;")
endforeach()
assert_file_contains("evals/source_layout.md" "EVAL-LAYOUT-010")


# Naming guidance must stay schematic and independent of any consumer project.
foreach(surface IN ITEMS docs/policy/CPP_ENGINEERING.md docs/policy/ARCHITECTURE.md
    docs/agent/NAMING.md docs/agent/MODULES.md)
    assert_file_not_contains("${surface}" "leap.platform.storage.sqlite_workspace")
    assert_file_not_contains("${surface}" "platform/storage/sqlite/workspace")
    assert_file_not_contains("${surface}" "modern.cpp.agent")
endforeach()
