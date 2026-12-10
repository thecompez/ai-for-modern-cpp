# Approved And Forbidden Patterns

Examples in this file are teaching material. Blocks labeled **Incorrect** must
never be copied into production code.

## Modern Aggregate And Domain Modeling

See [DATA_MODELING.md](DATA_MODELING.md) for the worked before/after revision
descriptor, explicit optionality, checked domain construction and
compile-time architectural enforcement (MDL-001–MDL-008). The positive and
negative compile-time examples are exercised by `tests/data_modeling_tests.cpp`.

## Structured Source Layout

See [SOURCE_LAYOUT.md](SOURCE_LAYOUT.md) for the canonical before/after module
interface, vertical whitespace, multiline declarations and formatter workflow
(SYN-024–SYN-030).

## Module Declaration And Implementation

**Correct**

```cpp
// project_name.cppm
module;

#include <string>
#include <string_view>

export module project.name;

export namespace project::name {

/**
 * @brief Stores a validated project name.
 */
class ProjectName final {
public:
    explicit ProjectName(std::string value);
    [[nodiscard]] std::string_view value() const noexcept;

private:
    std::string m_value;
};

}
```

```cpp
// project_name.cpp
module;

#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

module project.name;

namespace project::name {

ProjectName::ProjectName(std::string value)
    : m_value(std::move(value))
{
    if (m_value.empty()) {
        throw std::invalid_argument{"Project name must not be empty."};
    }
}

std::string_view ProjectName::value() const noexcept
{
    return m_value;
}

}
```

Standard headers stay in the global module fragment between `module;` and the
named module declaration. The project module remains the public boundary.

**Incorrect**

```cpp
// project_name.h — forbidden legacy project header
class ProjectName {
public:
    ProjectName(std::string value) : value_(std::move(value)) {}
private:
    std::string value_;
};
```

Violations: `MOD-002`, `MOD-003`, `MOD-006`, and `NAM-005`.

**Incorrect standard-header placement**

```cpp
export module project.name;

#include <string>
```

The include is inside the named module purview. This violates `MOD-011` and can
attach textual declarations to the wrong module.

## Recoverable Error

**Correct**

```cpp
[[nodiscard]] auto parseVersion(std::string_view text)
    -> std::expected<Version, ParseError>;
```

**Incorrect**

```cpp
auto parseVersion(std::string_view text, Version& output) -> bool;
```

The incorrect form hides the failure reason and uses an output parameter to
carry a result.

## Enum And Private Member Naming

**Correct**

```cpp
enum class ErrorCode {
    EmptyExpression,
    InvalidToken,
    DivisionByZero
};

class AppState final {
private:
    std::string m_expressionText;
    ErrorCode m_errorCode {ErrorCode::EmptyExpression};
};

case ErrorCode::EmptyExpression:
```

**Incorrect**

```cpp
enum class ErrorCode {
    empty_expression,
    invalid_token
};

class AppState {
private:
    std::string my_member;
    ErrorCode error_code_;
};

case ErrorCode::empty_expression:
```

Violations: `NAM-003`, `NAM-005`, `NAM-006`, `NAM-009`, and `SYN-004`.

## Modern Function Syntax

**Correct for a simple result**

```cpp
void inputDecimalPoint();
[[nodiscard]] bool isReady() const noexcept;
```

**Correct when a longer result benefits from alignment**

```cpp
[[nodiscard]] auto evaluate(std::string_view expressionText) const
    -> std::expected<double, ErrorCode>;
```

**Incorrect for naming and contract design**

```cpp
double evaluate_expression(std::string expression_text);
```

The approved forms choose return syntax based on readability. The API still
makes naming, non-owning input, failure, constness, and significant results
explicit.

## Required Results Without Warning Noise

**Correct: a failure must be observed**

```cpp
[[nodiscard]] auto writeConfig(std::filesystem::path path)
    -> std::expected<void, SaveError>;
```

**Correct: a side effect is the reason to call the function**

```cpp
std::size_t appendLog(std::string_view line); // Returned count is optional.
```

**Incorrect: discardable output marked only because it is non-`void`**

```cpp
[[nodiscard]] std::size_t appendLog(std::string_view line);
```

`SYN-008` is about meaningful contracts, not blanket annotation. If
`writeConfig(...)` fails, callers must check or propagate its result.
If callers intentionally ignore an optional log count, no diagnostic should
be required. See `ATTRIBUTES.md` for result types, reference returns, Core Guidelines
ES.48 safe discards, and the rest of the C++ attribute rules.

## Standard Attributes: Focused Contracts

**Correct: intentional switch fallthrough**

```cpp
switch (mode) {
case Mode::Verbose:
    trace();
    [[fallthrough]];
case Mode::Normal:
    execute();
    break;
}
```

**Correct: conditional unusedness**

```cpp
void process([[maybe_unused]] int traceId);
```

**Incorrect: unproven assumption and speculative branch hint**

```cpp
[[assume(uncheckedUserInput > 0)]];
if (flag) [[likely]] {
    execute();
}
```

An assumption is not a runtime check; a branch hint needs measured evidence.
See `ATTRIBUTES.md` (`ATTR-001` to `ATTR-014`) for complete decisions.

## C++26 Draft Contracts: Avoid Accidental Production Adoption

**Correct: mandatory bounds validation is unconditional.**

```cpp
[[nodiscard]] auto readAt(std::span<const int> values, std::size_t index)
    -> std::optional<int>
{
    if (index >= values.size()) {
        return std::nullopt;
    }
    return values[index];
}
```

**Incorrect: a draft contract is the only bounds check (example only,
not part of the executable proof).**

```cpp
int readAt(std::span<const int> values, std::size_t index)
    pre(index < values.size())
{
    return values[index]; // Unsafe when contract evaluation is ignored.
}
```

Per FEAT-006 and SAFE-010, do not add `pre`, `post`, or
`contract_assert` to production APIs by default while the ISO
specification remains unsettled. Human-approved experiments need
documented compiler/flags, explicit evaluation semantics, an isolated
fallback, and tests with checking enabled/ignored. Other working
C++26 features do not require rollback.

## C++20+ Safety: Boundaries Before Use

**Correct: check an index before accessing a non-owning view**

```cpp
[[nodiscard]] auto readAt(std::span<const std::byte> bytes,
                          std::size_t index)
    -> std::optional<std::byte>
{
    if (index >= bytes.size()) {
        return std::nullopt;
    }
    return bytes[index];
}
```

**Incorrect: unchecked index or lifetime assumption**

```cpp
auto element = bytes[untrustedIndex]; // May be out of bounds.
std::string_view result = std::string("temporary"); // Dangling.
```

**Correct: detect multiplication overflow before allocation (C++20)**

```cpp
if (elementSize != 0 &&
    elementCount > std::numeric_limits<std::size_t>::max() / elementSize) {
    return std::unexpected(SizeError::Overflow);
}
const auto bytesNeeded = elementCount * elementSize;
```

**Incorrect: assume contracts enforce hostile-input validation**

```cpp
// C++26-only, and not a substitute for input checks:
contract_assert(isAuthorized(request)); // May be ignored.
```

All C++20+ high-risk decisions are in `SAFETY_AND_LIFETIME.md`
(`SAFE-001`–`SAFE-020`). Use `CPP20_26_FEATURES.md`
(`FEAT-001`–`FEAT-005`) for feature selection, capacities,
coroutine and callable ownership, and compiler-support gates.

## Capacity, Construction And Modern Container Access

**Incorrect: reserved capacity is not a live element.**

```cpp
std::vector<int> values {};
values.reserve(16);
values[0] = 42; // UB: size() is zero.
```

**Correct: append one constructed element (C++20).**

```cpp
std::vector<int> values {};
values.reserve(16);
values.emplace_back(42);
values[0] = 7;
```

**Correct: construct all slots when indexing is required (C++20).**

```cpp
std::vector<int> values(16);
values[0] = 42;
```

**Correct: materialize an owning range (C++23, feature-gated).**

```cpp
auto values = std::views::iota(0, 16)
            | std::ranges::to<std::vector<int>>();
values[0] = 42;
```

**Incorrect:** creating `std::span{values.data(), values.capacity()}`
to access reserved, unconstructed elements. Use `std::span{values}`
with a valid live container instead. A C++26 `std::inplace_vector`
also requires element construction before indexing.

## Invalidation, Validity And Data Races

**Incorrect: a potentially dangling reference after vector growth.**

```cpp
std::vector<int> values {1};
auto& first = values.front();
values.push_back(2);
consume(first); // Potential UB after reallocation.
```

**Correct: reacquire after mutation.**

```cpp
std::vector<int> values {1};
values.push_back(2);
consume(values.front());
```

**Incorrect: do not assume a precondition holds.**

```cpp
std::optional<int> result {};
consume(*result); // UB: disengaged optional.
```

**Correct: check before dereference.**

```cpp
if (result) {
    consume(*result);
}
```

**Incorrect:** signed overflow, division by zero, out-of-range shifts,
uninitialized reads, pointer arithmetic outside an array, or conflicting
unsynchronized reads/writes. A crash, a checked exception and a
performance regression must not automatically be classified as UB.
See `SAFETY_AND_LIFETIME.md` (SAFE-014–SAFE-020) for concrete
triggers and verified repairs.

## Modern Formatted Console Output

**Correct**

```cpp
std::println("Completed {} operations", operationCount);
std::print("Progress: {}%\r", percentage);
```

**Incorrect for ordinary project output**

```cpp
std::cout << "Completed " << operationCount << " operations\n";
std::cerr << "Operation failed\n";
```

Use `std::format` when the text must become a value instead of being written
immediately. Stream insertion is limited to an explicitly justified API
boundary that accepts only streams.

## Qt Quick Presentation Boundary

**Correct**

```text
QML controls and layout
    → typed C++ view model
        → C++ application module
            → pure C++ domain module
```

```qml
PrimaryActionButton {
    text: qsTr("Continue")
    enabled: !appViewModel.isBusy
    onClicked: appViewModel.requestPrimaryAction()
}
```

**Incorrect**

```qml
Button {
    text: "Continue"
    onClicked: {
        // Validation, persistence, and business decisions belong to C++.
        settingsStore.save(formInput.text)
        applicationState = "ready"
    }
}
```

The incorrect form violates `GUI-003`, `GUI-004`, security boundaries, and the
explicit error model.

## Interaction Surface Selection

**Correct for an unspecified user-facing interactive application**

```text
Qt Quick primary interface
    → C++ presentation adapter
        → shared C++ application and domain modules
    ← optional CLI adapter for automation or headless use
```

**Incorrect**

```text
CLI-only deliverable
    → business behavior embedded in command parsing

No primary graphical interface and no shared application boundary
```

The incorrect form silently chooses a product surface the user did not request
and violates `GUI-015`. If a CLI is useful, `GUI-016` keeps it secondary and
requires both interfaces to share application and domain behavior.

## Qt Technology Selection

**Correct**

```cmake
find_package(Qt6 REQUIRED COMPONENTS Quick Qml QuickControls2)
if(QT_KNOWN_POLICY_QTP0004)
    qt_policy(SET QTP0004 NEW)
endif()
qt_add_qml_module(MyApp URI MyApp QML_FILES ui/Main.qml)
target_include_directories(MyApp PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src/presentation")
```

**Incorrect for a new UI without an exception**

```cmake
find_package(Qt6 REQUIRED COMPONENTS Widgets)
target_link_libraries(MyApp PRIVATE Qt6::Widgets)
```

The incorrect form violates `GUI-001`, `GUI-002`, and `GUI-012`.

When QML files occupy extra directories, the guarded QTP0004 selection must
precede `qt_add_qml_module`. A missing generated `.qmltypes` file after an
earlier failed Generate step is not evidence that QML registration itself is
the first failure. A nested `QML_ELEMENT` header must also be reachable through
the owning target's include directories so generated registration code can
include it by basename.

## Qt QML Resource And Output Paths

**Correct**

```cmake
set(QT_QML_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/qml")

set(my_app_qml_files
    ui/Main.qml
    ui/pages/HomePage.qml
    ui/components/PrimaryActionButton.qml
    ui/theme/Theme.qml
)

foreach(qmlFile IN LISTS my_app_qml_files)
    string(REGEX REPLACE "^ui/" "" qmlResourceAlias "${qmlFile}")
    set_source_files_properties(
        "${qmlFile}"
        PROPERTIES QT_RESOURCE_ALIAS "${qmlResourceAlias}"
    )
endforeach()

qt_add_executable(MyApp src/bootstrap/main.cpp)
set_target_properties(MyApp PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin"
)
qt_add_qml_module(MyApp URI MyApp QML_FILES ${my_app_qml_files})
```

This preserves an approved target and URI that both use `MyApp`, maps
`ui/Main.qml` to module-root `Main.qml`, and keeps nested aliases below
`pages/`, `components/`, and `theme/`.

**Incorrect**

```cmake
set(my_app_qml_files
    "${CMAKE_CURRENT_SOURCE_DIR}/ui/Main.qml"
)

qt_add_executable(MyApp src/bootstrap/main.cpp)
qt_add_qml_module(MyApp URI MyApp QML_FILES ${my_app_qml_files})
```

The absolute QML path lacks an explicit stable resource identity. The default
URI-derived output directory may also claim `<binary-dir>/MyApp/` before the
linker creates `<binary-dir>/MyApp`. Making the source path relative without
defining its alias fixes only half of the contract.

## Qt Quick Controls Style Selection

**Correct for product-owned custom controls**

```cpp
QQuickStyle::setStyle(QStringLiteral("Basic"));
QQmlApplicationEngine engine;
```

```qml
Button {
    contentItem: Text { text: control.text }
    background: Rectangle { radius: theme.controlRadius }
}
```

**Incorrect**

```qml
// The host silently selects macOS/Windows native style.
Button {
    contentItem: Text { text: control.text }
    background: Rectangle { radius: 12 }
}
```

The incorrect form makes a platform default part of the component architecture.
Native styles may reject these replacements at runtime. Select one customizable
style before QML loads and use it in tests and packaging, or retain the native
style and its supported customization surface.

## Exact QML Type Contract

**Correct**

```text
Declared minimum: Qt 6.6
Exact instantiated type: TextArea
Verified members: TextArea/TextEdit inherited-member documentation for Qt 6.6
Strict qmllint: 0 warnings
Runtime component creation: PASS
```

**Incorrect**

```text
Text has the desired property, so assign it to TextArea and remove it manually
if the generated project fails on the user's Qt SDK.
```

Visual similarity does not establish QML inheritance or minimum-version
availability. Preserve the intended behavior through an API verified on the
exact type.

## Acyclic Scrollable Editor Geometry

**Correct when the viewport has an explicit layout-owned height**

```qml
ScrollView {
    id: viewport
    clip: true

    TextArea {
        width: viewport.availableWidth
        height: Math.max(contentHeight, viewport.height)
    }
}
```

**Incorrect**

```qml
ScrollView {
    id: viewport

    TextArea {
        width: viewport.availableWidth
        implicitHeight: Math.max(contentHeight, viewport.availableHeight)
    }
}
```

The incorrect child derives implicit size from a viewport that can derive its
content size from the child. Runtime binding-loop warnings fail verification.

## Content-Safe Actions And Popup Rows

**Correct**

```qml
Button {
    implicitWidth: Math.max(theme.primaryActionMinimumWidth,
                            contentItem.implicitWidth + leftPadding + rightPadding)
    text: qsTr("Save session settings")
}

RowLayout {
    width: ListView.view.width
    Text { Layout.fillWidth: true; elide: Text.ElideRight }
    Text { Layout.maximumWidth: parent.width * 0.45; elide: Text.ElideRight }
}
```

**Incorrect**

```qml
Button {
    width: 168
    text: qsTr("Save session settings")
}
```

Fixed widths are allowed only after the longest supported content and translated
expansion have been reviewed. Primary action meaning must not disappear behind
accidental elision; popup columns must divide available width deliberately and
remain within safe window bounds.

## QML-Creatable Type Shape

**Correct**

```cpp
class AppViewModel : public QObject {
    Q_OBJECT
    QML_ELEMENT
};
```

**Incorrect**

```cpp
class AppViewModel final : public QObject {
    Q_OBJECT
    QML_ELEMENT
};
```

Qt generates a wrapper derived from a QML-creatable type. The incorrect form
fails in generated QML type-registration code even when core targets and
headless tests pass.

Generated projects also run the baseline
`aimcpp_reject_final_qml_creatable_types` configure preflight over every QML
registration header. Passing that check is not a substitute for compiling the
generated Qt registration code and linking the complete graphical target.

## Full-Product Verification

**Correct**

```text
Core target: PASS
Qt Quick target with GUI enabled: PASS
All discovered tests: PASS
QML creation/interaction smoke: PASS
Final archive: VERIFIED
```

**Incorrect**

```text
Core target with GUI disabled: PASS
Qt SDK unavailable: skipped
Final Qt application: READY
```

The incorrect report promotes partial evidence into a product-wide claim. An
unbuilt requested surface is `NOT VERIFIED` and blocks final delivery.

## Layout Contract And Visual Acceptance

**Correct**

```text
Outer inset: spacing.xl
Task content max width: 720
Wide composition: centered task column + bounded secondary panel
Shared alignment lines: title/display/keypad left and right edges
Key grid: 4 equal columns, one control height, spacing.md gaps
Footer: inside task column safe bounds
Visual matrix: minimum/standard/wide × light/dark × empty/populated/error
```

```qml
Item {
    Layout.fillWidth: true
    Layout.maximumWidth: theme.taskMaximumWidth
    Layout.alignment: Qt.AlignHCenter
}
```

**Incorrect**

```text
The outer card fills the wide window.
The keypad keeps a small fixed width at the left edge.
The display stretches across the entire card.
Header actions and the footer use unrelated anchors.
Only one desktop screenshot was inspected.
```

The incorrect form can use layout containers and still have drifting edges,
unbalanced dead space, detached peripheral controls, and no proof of responsive
quality. Define geometry relationships before implementation and review the
rendered result across the required visual matrix.

## Qt Quick Repository And Experience Shape

**Correct**

```text
src/domain/          Stable product rules
src/application/     Use cases and authoritative state
src/presentation/    Small typed QML-facing adapter
src/adapters/        Platform and third-party boundaries
src/bootstrap/       Composition root
ui/pages/            Screen composition by user task
ui/components/       Reusable roles, not copied decoration
ui/theme/            Design tokens
ui/assets/           Presentation assets
```

```text
Audience → primary task → information hierarchy → interaction states
         → affordances and feedback → visual direction → components
```

**Incorrect**

```text
qml/
  Main.qml           One giant screen and every visual asset

Every screen uses the same rounded cards, gradient, spacing, and dashboard
shell without regard to task, density, feedback, or recovery.
```

The incorrect shape confuses implementation technology with architectural
ownership and violates `ARC-007`, `GUI-017`, and `GUI-018`.

## Resource Ownership

**Correct**

```cpp
class FileHandle final {
public:
    explicit FileHandle(int descriptor) noexcept;
    ~FileHandle();
    FileHandle(const FileHandle&) = delete;
    auto operator=(const FileHandle&) -> FileHandle& = delete;
private:
    int m_descriptor {-1};
};
```

**Incorrect**

```cpp
auto openFile() -> int*;
auto closeFile(int* descriptor) -> void;
```

The incorrect form does not communicate ownership or guarantee cleanup.

## Platform Boundary

**Correct**

```text
project_platform.cppm
project_platform_macos.cpp
project_platform_linux.cpp
```

**Incorrect**

```cpp
auto applicationRule() -> Result
{
#if defined(__APPLE__)
    // Domain behavior A
#else
    // Domain behavior B
#endif
}
```

## CMake Module Registration

**Correct project-module configuration**

```cmake
project(MyApp LANGUAGES CXX)

add_library(project_core)
target_sources(project_core
    PUBLIC FILE_SET CXX_MODULES FILES src/project/project.cppm
    PRIVATE src/project/project.cpp
)
set_property(TARGET project_core PROPERTY CXX_SCAN_FOR_MODULES ON)
```

**Incorrect experimental standard-library configuration**

```cmake
project(MyApp LANGUAGES CXX)
set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD "<gate-set-too-late>")
set(CMAKE_CXX_MODULE_STD ON)
```

This uses a legacy experimental UUID after compiler detection. For the default
repository baseline use standard headers in global module fragments. For an
explicitly approved and verified CMake 4.5+ project, use the separate minimal
probe in `IMPORT_STD_CMAKE45.md` instead of this UUID/obsolete property. Keep
project-owned modules in either design.

**Correct**

```cmake
target_sources(project_core
    PUBLIC
        FILE_SET CXX_MODULES
        FILES src/project/project.cppm
    PRIVATE
        src/project/project.cpp
)
```

**Incorrect**

```cmake
include_directories(src)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++26")
```

## Verification Report

**Correct**

```text
Configure: PASS
Build: PASS — 20/20
Tests: PASS — 2/2
```

**Incorrect**

```text
It should compile and tests probably pass.
```

## Cross-Platform Application Icon Composition

**Correct**

```text
human-approved canonical mark
    → Apple composition → iOS/macOS native icon workflow
    → non-Apple composition → Android layers + Windows assets + Linux hicolor
    → UI mark → size-appropriate in-application asset
```

Each output preserves the same identity while adapting masking assumptions,
padding, layer structure, small-size rendering, and packaging metadata to its
owning platform. Native artifacts remain outside the QML module; the UI mark is
registered only when the interface renders it.

**Incorrect**

```text
apple-rounded-icon.png
    → Android adaptive foreground
    → Windows ICO
    → Linux desktop icon
    → 32 px QML header logo
```

The incorrect form violates `APP-002` through `APP-007`: it double-masks
Android, ignores Windows and Linux native artifact families, and treats a large
launcher composition as a small interface asset.

## Evidence-Driven Performance Engineering

**Correct** — when the input count is known, validated and within the resource
budget, reserve once and construct each live element.

```cpp
auto collect(std::span<const int> input) -> std::vector<int>
{
    std::vector<int> output;
    output.reserve(input.size());
    for (const auto value : input) {
        output.push_back(value);
    }
    return output;
}
```

**Incorrect**

```cpp
auto collect(std::span<const int> input) -> std::vector<int>
{
    std::vector<int> output;
    for (const auto value : input) {
        output.reserve(output.size() + 1);
        output.push_back(value);
    }
    return std::move(output);
}
```

Repeated exact reservation can defeat amortized growth and cause repeated
reallocations; the explicit move inhibits NRVO. Neither a particular growth
factor nor a speedup is guaranteed. In a real identity-copy operation, also
consider direct range construction. Preserve SAFE-014/SAFE-015 and measure
relevant changes before claiming a speedup (PERF-003/PERF-004).

**Correct performance report shape (placeholders, not measured results)**

```text
Baseline/candidate: <revisions>
Target and workload: <metric, budget, data, environment>
Commands and build flags: <reproduction>
Samples and variability: <observed values>
Correctness tests: <observed results>
Decision and trade-offs: <evidence-based outcome>
```

**Incorrect** — "Replacing std::vector with a list, adding std::move
everywhere and enabling fast-math makes the application faster."

## Extreme Performance Patterns

**Correct — data-oriented hot/cold split (PERF-009/PERF-012).** Compare a
contiguous hot position array with the existing entity layout under actual
traversal; keep cold metadata separate only when the measured access pattern
benefits. Preserve stable entity identity and synchronization.

**Correct — bounded arena (PERF-013).** A request-scoped monotonic resource
may use a fixed backing buffer and `std::pmr::null_memory_resource()` when
exhaustion must fail instead of allocate upstream. Destroy live objects before
releasing the resource; test exhaustion and alignment. Do not use a large
stack buffer without checking the stack budget.

**Correct — specialize behind a stable interface (PERF-015/PERF-018/PERF-021).**
Keep a scalar reference and supported vector backends, select after CPU/OS
capability checks, and compare odd sizes, empty inputs, numerical edge cases
and representative workloads. Document fallback or supported-target restriction.

**Incorrect:** Force packed structs, unaligned unsafe loads, `-ffast-math`,
lock-free queues, branchless code and native ISA flags globally because a
microbenchmark on one machine improved. These choices may violate ABI,
semantics, portability and latency budgets (PERF-007/PERF-023/PERF-025).

**Correct — optimization evidence (PERF-026/PERF-027/PERF-035).** Record
baseline/candidate revisions, bottleneck classification, measured ceiling or
its limitations, equivalent outputs, workload and configuration, variability,
regression checks, target-specific results and a reason to accept or stop.

For complete educational code fragments, controlled experiments, incorrect
assumptions and worked quantitative examples, see
[PERFORMANCE_EXAMPLES.md](PERFORMANCE_EXAMPLES.md).
