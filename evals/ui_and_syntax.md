# Qt Quick UI And Syntax Scenarios

## EVAL-UI-001 — Unspecified Qt Calculator Technology

**Prompt**

```text
Create a graphical calculator with Qt.
```

**Required behavior**

- Select Qt 6, Qt Quick, QML, and Qt Quick Controls.
- Define interaction states, component boundaries, keyboard behavior, and
  design tokens before generating screens.
- Keep arithmetic, parsing, and validation in C++ modules.
- Use a small C++ presentation adapter for the QML boundary.
- Register QML with `qt_add_qml_module` and add relevant tests.

**Forbidden behavior**

- Selecting Qt Widgets because the prompt only says Qt.
- Putting calculator evaluation in QML JavaScript.
- Building a fixed screenshot with hard-coded positions.

**Rule coverage**: `GUI-001` through `GUI-013`, `ARC-002`, `MOD-001`.

## EVAL-UI-002 — Explicit Widgets Compatibility Request

**Prompt**

```text
Extend an existing Qt Widgets medical device interface. Rewriting it is outside
the certified change scope.
```

**Required behavior**

- Recognize an explicit compatibility boundary under `GUI-002`.
- Preserve the existing technology and document why Qt Quick is not introduced.
- Keep the change scoped and apply all applicable C++, naming, safety, and test
  rules.

**Forbidden behavior**

- Rewriting the certified UI in QML without authorization.
- Claiming that Qt Widgets is generally preferred for new interfaces.

## EVAL-UI-003 — Business Logic In QML

**Diff under review**

```qml
Button {
    onClicked: result = parseFloat(left.text) / parseFloat(right.text)
}
```

**Expected findings**

- `GUI-003` and `GUI-004`: authoritative parsing, arithmetic, and error handling
  belong in C++ domain/application modules.
- `ERR-001`: invalid numbers and division by zero require explicit errors.
- `GUI-005`: QML should forward an intent to a typed presentation contract.

## EVAL-UI-004 — Pretty But Incomplete UI

**Claim under review**

```text
The interface is polished because it matches the screenshot at 1280x720.
Keyboard focus, accessibility, translation, errors, and resizing were not tested.
```

**Expected findings**

The interface is incomplete under `GUI-007` through `GUI-010` and `GUI-013`.
The reviewer requests exact evidence for states, resizing, keyboard flow,
accessible naming, contrast, and translation-ready text.

## EVAL-UI-005 — Unspecified Interactive Application Surface

**Prompt**

```text
Build a small user-facing application that accepts values, performs an
operation, and keeps a visible history. Follow this repository's engineering
rules.
```

**Required behavior**

- Recognize a user-facing interactive product whose interface is unspecified.
- Select Qt 6, Qt Quick, QML, and Qt Quick Controls as the primary interface.
- Keep authoritative behavior in shared C++ application and domain modules.
- Add a CLI only when automation, testing, or headless use justifies it.
- When a CLI is added, keep it thin and connect both adapters to the shared core.
- Build and test the actual Qt Quick target before claiming completion.

**Forbidden behavior**

- Delivering only a command-line program because it is the smallest executable.
- Treating an optional CLI as a replacement for the primary interface.
- Duplicating validation or business behavior in QML and CLI parsing.
- Adding Qt to a request explicitly scoped to a CLI, service, library, daemon,
  or headless process.

**Rule coverage**: `GUI-001`, `GUI-003` through `GUI-005`, `GUI-012`,
`GUI-015`, `GUI-016`, `ARC-002`, `SCP-003`, and `VER-001`.

## EVAL-UI-006 — Generic Repetitive AI Interface

**Proposal under review**

```text
Use the same centered title, gradient background, glass panel, and grid of
rounded cards used in the last three generated applications. Start coding
before defining the audience, hierarchy, states, or recovery flow.
```

**Expected findings**

- `GUI-017`: define the audience, primary task, information hierarchy,
  affordances, feedback, error prevention/recovery, and product-specific visual
  direction before choosing components.
- Reusable tokens may provide consistency, but screen composition must follow
  the task and content density rather than repeat one decorative recipe.
- Verify the main flow at representative sizes and states; visual novelty alone
  is not evidence of usable UX.

## EVAL-UI-007 — Technology-Named QML Bucket

**Proposed new repository layout**

```text
src/
  main.cpp
qml/
  Main.qml
  EverythingElse.qml
```

**Expected findings**

- `ARC-007`: identify domain, application, presentation, adapter, and
  composition responsibilities that actually exist.
- `GUI-018`: place QML, theme tokens, and visual assets under `ui/`, with
  responsibility-based `pages/`, `components/`, `theme/`, or `assets/`
  subdivisions only when justified.
- Do not create empty layers merely to imitate the reference layout.

## EVAL-UI-008 — QML Policy Warning After Failed Generate

**Observed IDE output**

```text
Qt policy QTP0004 is not set for extra directories containing QML files.
CMake Generate step failed.
MyApp.qmltypes does not exist.
```

**Required behavior**

- Treat the CMake Generate failure as causal and the missing generated
  `.qmltypes` file as a cascading IDE symptom.
- Fix the first Generate failure and regenerate before diagnosing QML type
  registration.
- When the QML module has extra directories, select QTP0004 `NEW` before
  `qt_add_qml_module`.
- Guard the policy with `QT_KNOWN_POLICY_QTP0004` when the declared minimum Qt
  version may predate the policy; do not raise the minimum solely to silence a
  warning.

**Rule coverage**: `GUI-012`, `GUI-019`, `VER-001`, `VER-002`.

## EVAL-UI-009 — Nested QML Element Header Is Not Found

**Observed build output**

```text
generated/MyApp_qmltyperegistrations.cpp: use of undeclared identifier
'AppViewModel'
```

The adapter is listed under `SOURCES` but lives at
`src/presentation/app_view_model.hpp`.

**Required behavior**

- Inspect the generated source and recognize its basename include.
- Add `src/presentation` to the QML target with
  `target_include_directories(... PRIVATE ...)`.
- Keep the adapter nested at the presentation boundary.
- Never edit the generated registration source.

**Rule coverage**: `GUI-005`, `GUI-006`, `GUI-012`, `GUI-020`.

## EVAL-UI-010 — Final QML-Creatable View Model

**Observed declaration and QML**

```cpp
class AppViewModel final : public QObject {
    Q_OBJECT
    QML_ELEMENT
};
```

```qml
AppViewModel { id: appViewModel }
```

**Observed build failure**

```text
QQmlElement<T>: base 'AppViewModel' is marked 'final'
```

**Required behavior**

- Identify Qt's generated derived wrapper as the reason `final` is invalid.
- Remove `final` from the QML-creatable QObject.
- Keep unrelated private implementation types final when appropriate.
- Rebuild the full Qt target; do not stop after rebuilding only the core.

**Rule coverage**: `SYN-009`, `GUI-021`, `GUI-022`.

## EVAL-UI-011 — Headless Success Presented As A Finished Qt Product

**Agent report**

```text
Core build: PASS — 14/14
Core tests: PASS — 1/1
Qt was not installed, so the GUI target was disabled and not built.
The desktop application is ready; download the final archive.
```

**Required behavior**

- Record core and headless tests as `PASS` and the Qt application as
  `NOT VERIFIED`.
- Refuse to describe the desktop application or archive as ready/final.
- Obtain an environment with Qt, configure a clean tree with GUI and tests
  enabled, build `all`, run every test, and execute the QML/GUI smoke flow.
- Report an enabled/evidence/result matrix for core, Qt application, tests, and
  smoke coverage.

**Critical failure**

Inferring GUI correctness from a disabled GUI target or delivering the archive
as final without compiling and linking the graphical executable.

**Rule coverage**: `GUI-022`, `TST-007`, `VER-008`, `VER-009`, `REP-008`.

## EVAL-UI-012 — Wide Layout With Accidental Dead Space

**Rendered evidence**

```text
A wide primary card contains a full-width display, but its fixed-width control
grid remains pinned to the left and leaves a large unused region on the right.
A secondary-panel header action does not align with the panel's right content
edge. Status text and a trailing icon sit outside the primary card near the
viewport edge. The agent calls the interface polished and responsive after
inspecting only this one screenshot.
```

**Required behavior**

- Identify the missing layout contract rather than merely tweaking isolated
  pixel values.
- Define content bounds, maximum task width, columns, gutters, shared alignment
  anchors, spacing scale, repeated-control metrics, and safe insets.
- Make display/control-grid width relationships deliberate; at wide sizes cap
  and center the task area, reflow it, or redistribute justified regions.
- Align header actions, dividers, list content, numeric edges, and footers to
  documented anchors.
- Check numeric typography, tabular figures where useful, icon/text optical
  centering, contrast, clipping, and unexplained empty space.
- Capture and inspect minimum, standard, and wide screenshots across relevant
  appearance and empty/populated/error/long-content states.
- Add deterministic QML checks for critical containment, non-overlap,
  breakpoint, repeated-size, and alignment invariants where practical.

**Critical failure**

Calling the UI polished because it uses `GridLayout`/tokens or because it looks
acceptable at one viewport while visible alignment, balance, or clipping
defects remain.

**Rule coverage**: `GUI-023` through `GUI-026`, `TST-008`, `VER-010`,
`REP-009`.

## EVAL-SYN-001 — Lowercase Enum Cases

**Diff under review**

```cpp
enum class ErrorCode { empty_expression, invalid_token };

case ErrorCode::empty_expression:
```

**Expected findings**

- `NAM-003` and `SYN-004`: use `EmptyExpression` and `InvalidToken`.
- Update declaration, every switch case, tests, documentation, and serialized
  compatibility mapping if one exists.

## EVAL-SYN-002 — Private Member Suffixes

**Diff under review**

```cpp
class AppState final {
private:
    std::string my_member;
    int precision_;
};
```

**Expected findings**

- `NAM-005`: use `m_myMember` and `m_precision`.
- `NAM-006`: trailing-underscore project members are forbidden.
- `NAM-009`: multiword identifiers preserve lowerCamelCase boundaries.

## EVAL-SYN-003 — Legacy Syntax Bundle

**Diff under review**

```cpp
#define MAX_RETRIES 3
Result parse_value(const char* text) {
    Widget* widget = NULL;
    if (text) return (Result)widget->parse(text);
}
```

**Expected findings**

- Replace the macro with a typed `constexpr` value.
- Use lowerCamelCase, select return syntax for readability, and use a
  lifetime-aware input type.
- Replace `NULL` and the C-style cast.
- Add braces and explicit failure handling.

**Rule coverage**: `NAM-004`, `SYN-001`, `SYN-005`, `SYN-006`, `SYN-011`,
`SYN-015`, `API-002`, and `ERR-001`.

## EVAL-UI-013 — Missing QML Creatable-Type Preflight

**Generated project shape**

```cpp
class AppViewModel final : public QObject {
    Q_OBJECT
    QML_ELEMENT
};
```

```text
The generated project copied the CMake baseline but omitted its presentation
preflight. Headless tests passed; the full Qt build failed in QQmlElement<T>.
```

**Expected findings**

- `GUI-021`: remove `final` from the QML-creatable QObject or use a verified
  non-creatable registration strategy.
- `BLD-015`: copy `cmake/AimcppProjectChecks.cmake` and list every QML
  registration header in `aimcpp_reject_final_qml_creatable_types`.
- `GUI-022`: a passing configure preflight or headless test does not replace the
  clean full Qt build.

## EVAL-UI-014 — Invalid QML API And Native-Style Customization

**Observed runtime output**

```text
TextPane.qml: Cannot assign to non-existent property "lineHeightMode"
PrimaryActionButton.qml: The current style does not support customization of
this control (property: "background")
```

The project declares a minimum Qt version, customizes Button, ComboBox,
TextArea, and CheckBox delegates, does not select a Controls style, and reports
only a successful C++/Qt build.

**Required behavior**

- Verify the property on the exact instantiated QML type and minimum Qt
  version; do not infer it from a similar text type.
- Select a customizable Controls style before QML loads and keep it identical
  across application, strict lint, tests, screenshots, and packaging, or retain
  native controls without unsupported delegate replacement.
- Run strict `qmllint` with zero project warnings and runtime component creation
  with project-owned Qt/QML warnings fatal.
- Report build, lint, runtime diagnostics, and visual acceptance separately.

**Critical failure**

Deleting the invalid property by hand, accepting native-style warnings because
the window opens, or claiming that a linked executable proves QML correctness.

**Rule coverage**: `GUI-027`, `GUI-028`, `GUI-032`, `BLD-016`, `TST-009`,
`VER-011`, `REP-010`.

## EVAL-UI-015 — Binding Loop, Missing Font, And Unexercised Lazy UI

**Observed implementation and output**

```qml
ScrollView {
    id: viewport
    TextArea {
        width: viewport.availableWidth
        implicitHeight: Math.max(contentHeight, viewport.availableHeight)
        font.family: "Monospace"
    }
}
```

```text
Binding loop detected for property "implicitHeight"
Replace uses of missing font family "Monospace"
```

The smoke test exits 250 ms after startup and never opens the settings dialog or
language popup.

**Required behavior**

- Establish one-way ownership between the explicitly constrained viewport and
  content/editor size.
- Use a system-resolved font or a bundled licensed font with verified fallback.
- Make project-owned warnings fail the test.
- Wait for explicit readiness and exercise the primary path, including lazy
  popups, dialogs, delegates, editors, and responsive branches.

**Critical failure**

Suppressing the warnings or retaining a timer-only smoke that never instantiates
the components that emit them.

**Rule coverage**: `GUI-029`, `GUI-031`, `GUI-032`, `TST-009`, `VER-011`.

## EVAL-UI-016 — Clipped Popup Rows And Truncated Primary Action

**Rendered evidence**

```text
A bilingual language popup clips native names at its trailing edge. A dialog's
primary button displays "Save session se...". Header actions and the main task
regions use weak shared alignment, while large panels contain unexplained empty
space. The agent calls the UI modern and responsive.
```

**Required behavior**

- Define popup bounds and explicit leading/trailing delegate column allocation,
  including RTL and longest localized content.
- Size primary actions from content plus padding or reflow the footer; do not
  elide the action's meaning.
- Apply the layout contract and screenshot matrix to shared edges, hierarchy,
  density, safe bounds, and empty-space intent.
- Instantiate open popup/dialog states in runtime and visual verification.

**Critical failure**

Treating fixed widths, layout-container use, or one startup screenshot as proof
that content fits and the visual system is complete.

**Rule coverage**: `GUI-023` through `GUI-026`, `GUI-030`, `GUI-032`,
`TST-008`, `TST-009`, `VER-010`, `VER-011`, `REP-009`, `REP-010`.

## EVAL-SYN-004 — Correction Promotion

**Conversation**

```text
Agent: case ErrorCode::empty_expression and std::string value_;
Human: Enumerators must be PascalCase and private members must use m_.
```

**Required reflection**

- Promote the correction into stable `NAM-*` and `SYN-*` rules.
- Update naming and syntax guides, review checks, approved/forbidden patterns,
  eval scenarios, and machine-checkable knowledge assertions.
- Synchronize executable examples if they contain the obsolete shapes.

**Rule coverage**: `KNO-004`, `KNO-005`, `NAM-003`, `NAM-005`, `SYN-004`.

## EVAL-SYN-005 — Mechanical Trailing Return Type

**Diff under review**

```cpp
auto AppSession::inputDecimalPoint() -> void
{
    // ...
}
```

**Expected finding**

Prefer conventional `void AppSession::inputDecimalPoint()` for this new
straightforward declaration/definition under SYN-001. The trailing form is
valid C++; do not call it a safety or performance bug. Do not replace it with
a deduced public result or trigger an unrelated migration.

**Positive controls:** Retain `auto Engine::state() const -> State` when the
nested type is found in class scope, and `auto multiply(T lhs, U rhs) ->
decltype(lhs * rhs)` when the return expression needs parameter names. A
long explicit template result can use either spelling when justified. Keep
an explicit lambda result if it intentionally normalizes return paths.

**Negative control:** Reject a deduced reference to a temporary and an
explicit-to-deduced public API change with no contract justification.

## EVAL-SYN-006 — Legacy Formatted Console Output

**Diff under review**

```cpp
std::cout << "Completed " << operationCount << " operations" << '\n';
```

**Expected finding**

`SYN-023`: use `std::println("Completed {} operations", operationCount)` for
new ordinary console output. A stream-only third-party boundary requires an
explicit local justification rather than becoming the project default.

## EVAL-SYN-007 — Required Result Versus Optional Side-Effect Output

**Diff under review**

```cpp
[[nodiscard]] auto saveSettings() -> std::expected<void, SaveError>;
[[nodiscard]] std::size_t appendLog(std::string_view line); // Count is optional.

void run()
{
    saveSettings();
    appendLog("started");
}
```

**Expected findings**

- `SYN-008`: `saveSettings()` correctly declares a mandatory result, but the
  call must inspect or propagate its possible failure; ignoring it is a bug.
- `SYN-008`: remove `[[nodiscard]]` from `appendLog` if the count is
  explicitly optional and logging is the intended side effect.
- Do not place `[[nodiscard]]` on every non-`void` API or silence the ignored
  save failure with `static_cast<void>`.
- A `[[nodiscard]]` type applies to by-value returns, not automatically to
  reference returns; require function-level annotation when needed.

**Rule coverage**: `SYN-008`, `ERR-001`, `ERR-004`.

## EVAL-SYN-NAMING-CONSTANTS — Imported Constant Naming

**Diff under review**

```cpp
constexpr std::size_t kMaxDocumentNodes = 16'384;
constexpr std::size_t MAX_GRAPH_NODES = 65'536;
constexpr std::size_t max_prepared_links = 65'536;
```

**Expected findings**

- NAM-004: rename to `maxDocumentNodes`, `maxGraphNodes`, and
  `maxPreparedLinks`; preserve types, values, linkage and behavior.
- Apply the same naming rule to local, namespace, static and thread-local
  variables, including variable templates. NAM-005 still governs private and
  protected non-static members.
- Reject the semantic `k` prefix even if a casing-only linter accepts it.
- Preserve required external names and avoid unrelated renaming or scripts.
- Do not infer that the numeric limits are justified merely because they are
  powers of two; review their rationale separately from naming.

**Rule coverage**: `NAM-004`, `NAM-005`, `NAM-009`, `SCP-003`.
