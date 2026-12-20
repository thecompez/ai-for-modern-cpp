# Modern C++ Syntax And Style

Use this guide whenever writing or reviewing C++ syntax. Canonical rules:
`SYN-*` and `NAM-*` in `docs/policy/CPP_ENGINEERING.md`.

The purpose of a style rule is to make ownership, type, control flow, and intent
immediately legible to both humans and agents. Do not trade clarity for novelty.

## Identifier Matrix

| Entity | Required shape | Correct | Incorrect |
|---|---|---|---|
| Type, class, struct, concept | PascalCase | `ExpressionParser` | `expression_parser` |
| `enum class` enumerator | PascalCase | `EmptyExpression` | `empty_expression` |
| Function | lowerCamelCase | `parseExpression` | `parse_expression` |
| Parameter or local | lowerCamelCase | `expressionText` | `expression_text` |
| Private/protected member | `m_` + lowerCamelCase | `m_expressionText` | `my_member`, `mymember_` |
| Boolean | lowerCamelCase predicate | `isReady`, `hasError` | `readyFlag`, `error_bool` |
| Namespace/global, static, thread-local variable | lowerCamelCase | `instanceCount` | `instance_count` |
| Public or static data member | lowerCamelCase | `elementCount` | `kElementCount` |
| Constant or variable template | lowerCamelCase (NAM-005 for private/protected non-static members) | `sha256DigestBytes` | `kSha256DigestBytes`, `SHA256_DIGEST_BYTES`, `sha256_digest_bytes`, `Sha256DigestBytes` |
| Necessary macro | UPPER_SNAKE_CASE | `GENY_EXPORT` | `genyExport` |
| QML type/file | PascalCase | `PrimaryActionButton.qml` | `primary_action_button.qml` |
| QML id/property/signal | lowerCamelCase | `resultDisplay` | `result_display` |

## Enumerations And Switches

Prefer scoped enumerations with PascalCase types and enumerators. Follow
[SYN-004 and the layout guide](SOURCE_LAYOUT.md) for compact states,
multiline values, masks and compatibility. Validate external input before
dispatch. Handle unknown values safely unless the caller proves membership.

**Correct**

```cpp
enum class ErrorCode { EmptyExpression, InvalidToken, DivisionByZero };

[[nodiscard]] std::string_view describeError(ErrorCode errorCode)
{
    switch (errorCode) {
    case ErrorCode::EmptyExpression:
        return "Expression must not be empty.";
    case ErrorCode::InvalidToken:
        return "Expression contains an invalid token.";
    case ErrorCode::DivisionByZero:
        return "Division by zero is not allowed.";
    }

    return "Unknown error code.";
}
```

**Incorrect**

```cpp
enum ErrorCode {
    empty_expression,
    invalid_token
};

case ErrorCode::empty_expression:
```

The incorrect form violates `NAM-003`, `SYN-004`, and strong type scoping.

## Class Shape

**Correct**

```cpp
class ExpressionEvaluator final
{
public:
    explicit ExpressionEvaluator(Precision precision);

    [[nodiscard]] std::expected<double, ErrorCode> evaluate(std::string_view expressionText) const;

private:
    Precision m_precision;
    bool m_isTracingEnabled {false};
};
```

**Incorrect**

```cpp
class expression_evaluator
{
public:
    expression_evaluator(Precision precision);
    double evaluate(std::string expression_text);

private:
    Precision my_member;
    bool tracing_enabled_;
};
```

Private/protected non-static data members are always `m_` plus lowerCamelCase. A trailing underscore does
not become acceptable because another framework or style guide uses it.

## Functions And Results (SYN-001)

Use conventional spelling for a straightforward explicit result. Use a
trailing return type when lookup, a parameter-dependent expression, a
complex declarator, a lambda result or a clearer contract makes it useful.
A template specialization is not automatically complex. Keep both forms
compact where readable; do not make a public type implicit just to save space.

```cpp
void reset();
[[nodiscard]] bool isReady() const noexcept;
[[nodiscard]] std::optional<User> findUser(UserId id);
[[nodiscard]] std::expected<void, Error> start();
[[nodiscard]] std::expected<void, Error> stop();

template <typename T, typename U>
auto multiply(T lhs, U rhs) -> decltype(lhs * rhs);

auto Engine::state() const -> State
{
    return m_state;
}

auto handler = [](const Request& request) -> Response {
    return process(request);
};
```

In `auto count() -> std::size_t`, the result is explicit. In a definition of
`auto count()` it is deduced from the body. Prefer explicit public results
unless deduction is part of the generic or unnameable-result contract. Use
`decltype(auto)` only when preserving the exact type and value category is
needed. Deduction can preserve a dangling reference; parentheses affect
`decltype` for names and member access. A forwarding reference does not
extend the argument's lifetime. Review callers and both declarations and
definitions before migrating. Grammar and class/parameter lookup take
precedence over visual symmetry.

Primary wording: [function declarators](https://eel.is/c++draft/dcl.fct) and
[placeholder deduction](https://eel.is/c++draft/dcl.spec.auto).
See [DATA_MODELING.md](DATA_MODELING.md) for declaration order and class design.

## Discarded Results (`SYN-008`)

For **all** standard attributes, use [`ATTRIBUTES.md`](ATTRIBUTES.md) for
allowed placement, language version, real contract, safe non-use, compiler
portability, and optimization/ABI proof. `[[nodiscard]]` is one case of
`ATTR-001`–`ATTR-014`, not a template for blanket annotation.

Apply `[[nodiscard]]` when ignoring a result would probably be a correctness
error, not merely because a function returns a value. In particular:

- **MUST** mark recoverable failure/status results that callers need to handle:
  `std::expected<T, E>`, failure codes, and success flags when ignoring failure
  would skip necessary work. Annotate the function returning `std::expected`;
  do not assume that its type alone enforces this contract.
- **SHOULD** mark pure queries and computations whose ignored result has no
  meaningful effect (for example, validation predicates or parsing results).
- **SHOULD NOT** mark an optional return from a deliberately side-effecting API
  solely because it is non-`void` (for example, a logger returning a diagnostic
  byte count, or `operator=` returning a reference for chaining).

**Correct: required results**

```cpp
[[nodiscard("Check or propagate the save failure")]]
std::expected<void, SaveError> saveSettings(const std::filesystem::path& path);

[[nodiscard]] bool isReady() const noexcept;
```

The diagnostic reason string is available from C++20; use it when it adds
actionable context, rather than repeating the function name.

**Correct: output deliberately optional**

```cpp
void reset();

std::size_t appendLog(std::string_view message); // Optional diagnostic count.

Widget& operator=(const Widget&); // Assignment is the primary side effect.
```

These declarations describe member functions in their respective classes.
The caller may use their returned values, but discarding them is intentional
API behavior, not a mistake that deserves a warning.

**Incorrect: blanket annotation**

```cpp
[[nodiscard]] std::size_t appendLog(std::string_view message);
[[nodiscard]] Widget& operator=(const Widget&);
```

Marking these solely because they have non-`void` return types creates warning
noise and encourages indiscriminate suppression.

When *every* by-value result of a domain type must be inspected, consider
annotating the type instead:

```cpp
struct [[nodiscard]] ValidationResult
{
    bool isValid;
    ErrorCode error;
};

ValidationResult validateInput(std::string_view input);
```

For such a by-value return, the type annotation can warn when a call result is
discarded. Returning `ValidationResult&` or `const ValidationResult&` does
**not** automatically inherit that warning: annotate the function if ignoring
its reference result is also a contract violation. Prefer function-level
annotations when the same type has both mandatory and optional use cases.

For a **rare, documented, reviewed, demonstrably safe** intentional discard,
Core Guidelines ES.48 prefers `std::ignore = operation();` (from `<tuple>`)
over a cast to `void`. Neither can bypass a required error check: always
handle or propagate recoverable failures. `[[nodiscard]]` encourages but does
not invariably mandate a diagnostic. Review missing/unnecessary annotations
and safe discards against the contract. See `ATTRIBUTES.md`.

## Modern Formatted Output

For new project-owned console output, use C++23 formatted output directly.
`std::print` is appropriate when no newline is wanted, and `std::println` is the
default for complete lines.

**Correct**

```cpp
std::println("Processed {} records in {} ms", recordCount, elapsed.count());
std::print("Progress: {}%\r", percentage);
```

**Incorrect for ordinary project output**

```cpp
std::cout << "Processed " << recordCount << " records\n";
std::cerr << "Operation failed: " << error.message() << '\n';
```

Use `std::format` when formatted text must be stored or passed to another API.
A third-party or legacy boundary that accepts only `std::ostream` may use
stream insertion locally, but the boundary and reason must be explicit. Do not
use C globals such as `stdout` or `stderr` when a standard C++ output facility
expresses the operation.

## Initialization And Mutability

For passive aggregates, C++20 designated initializers and meaningful default
member initialization, see [DATA_MODELING.md](DATA_MODELING.md) (MDL-001,
MDL-002). Avoid user-declared constructors solely for member assignment; do
not preserve aggregate status at the expense of a required invariant.

- Initialize every variable at declaration.
- Prefer `const` when a local does not change.
- Give data members safe default state when meaningful.
- Use braces when they prevent narrowing or clarify construction.
- Do not use a default value to disguise an error.

```cpp
const auto tokenCount = tokens.size();
auto result = std::optional<Result> {};
auto retryCount = std::size_t {0};
```

## Casts And Nullability

Use `nullptr`. Use named casts only when the conversion is intentional and
locally understandable.

```cpp
const auto itemCount = static_cast<std::size_t>(validatedCount);
auto* target = dynamic_cast<Target*>(baseObject);
```

`reinterpret_cast` requires a low-level boundary and explanation. C-style casts
are never a shortcut around type design.

## Control Flow

- Always use braces.
- Prefer early returns when they reduce nesting.
- Keep conditions named when their meaning is not obvious.
- Do not combine unrelated mutation and decisions in one expression.
- Use exhaustive `switch` handling for closed alternatives.

**Correct**

```cpp
if (expressionText.empty()) {
    return std::unexpected{ErrorCode::EmptyExpression};
}
```

**Incorrect**

```cpp
if (expression_text.empty()) return false;
```

## Namespace And Alias Scope

Apply [NAMESPACE_USAGE.md](NAMESPACE_USAGE.md) (SYN-013). Prefer the
owning namespace, selective using-declarations or a meaningful namespace alias.
A narrow project-owned using-directive is permitted in implementation code
when scope and lookup are reviewed; namespace-scope directives are prohibited
in headers and module interfaces. Function-local directives are preferred
over implementation-wide ones. Never mechanically change lookup.

```cpp
namespace ranges = std::ranges;

Iterator findRule(std::span<const Rule> rules)
{
    return ranges::find_if(rules, predicate);
}
```

Use `using` for project-owned aliases:

```cpp
using ParseResult = std::expected<Expression, ErrorCode>;
```

Do not introduce new `typedef` declarations. Preserve compact readable aliases,
including nested template arguments (SYN-026, SYN-029). Use 110 columns as
the normal target, and group arguments when a list needs a continuation:

```cpp
using Records = mem::HashMap<int, mem::Vector<mem::String>>;
```

Wrap only when the full construct exceeds the normal wrapping target or
meaningful grouping requires it. See the compact layout examples in
[SOURCE_LAYOUT.md](SOURCE_LAYOUT.md).

## Class And Source Structure

Apply [SOURCE_LAYOUT.md](SOURCE_LAYOUT.md) (SYN-004, SYN-017, SYN-024–SYN-033) for mandatory
vertical/horizontal spacing, declaration formatting, module sections, Doxygen
and automated layout verification.

Order a class for contract-first reading:

```text
public constructors and special members
public operations
protected extension points, only when intentional
private operations
private data
```

Invariant-bearing data remains private. A `struct` may expose data only when it
is deliberately a transparent passive value without a hidden invariant.
Constructor initializer lists follow C++ base-class and member initialization
order (SYN-018). Keep a fitting list on one continuation line; otherwise
expand it without mixed packing (SYN-026).

Order a module implementation for predictable reading:

```text
module declaration
imports
namespace
member/public definitions
private local helpers
```

## Lambdas And Lifetime

Use the narrowest capture list that explains ownership. A lambda that escapes
the current call must not casually use `[&]`.

```cpp
auto task = [request = std::move(request), owner = m_owner]() mutable {
    return owner->execute(std::move(request));
};
```

Before storing or dispatching a lambda, verify the lifetime of every captured
pointer, reference, Qt object, and cancellation token.

## `auto` And Iteration

Use `auto` when the initializer communicates the type or repeating the type
adds noise. Spell out a domain type when it makes ownership, precision, or a
conversion materially clearer. Prefer range-based loops and stable range
algorithms, but do not force them when an indexed algorithm is clearer.

## Macro Policy

Macros are limited to unavoidable preprocessing and external compatibility.
Use language constructs for project-owned constants and behavior.

```cpp
// SHA-256 produces a 256-bit (32-octet) digest.
inline constexpr auto sha256DigestBytes = std::size_t {32};
```

Do not write:

```cpp
#define SHA256_DIGEST_BYTES 32
#define RETURN_IF_ERROR(value) /* hidden control flow */
```

## C++ Core Guidelines: naming and layout crosswalk

The [NL family](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#S-naming)
provides defaults rather than a universal formatter profile. Use the local
rule for enforcement and record the exceptions explicitly.

| Upstream | Local interpretation |
| --- | --- |
| NL.1–3 | Use concise English comments for intent, invariants, and non-obvious constraints; attach meaningful API documentation at its owner (SYN-028, SYN-032). |
| NL.4, NL.15 | Use the repository's indentation and whitespace conventions (SYN-025, SYN-029). |
| NL.5, NL.7–9 | Avoid type-encoding prefixes; choose names proportionate to scope; use consistent naming and reserve ALL_CAPS for genuine macros. The ownership marker `m_` does not encode a type. |
| NL.10 | The upstream preference for underscore-style is advisory. Preserve this project's lower camelCase for functions and variables and established type names; do not rename a public API merely for style. |
| NL.11, NL.19 | Make literals readable and avoid ambiguous identifiers. Do not add a unit, prefix, or separator that changes the value, encoding, or public meaning. |
| NL.16 | Present the public class contract before implementation details (SYN-016). Do not reorder members when it changes layout or initialization. |
| NL.17–18 | Apply Allman braces to classes, structs, multiline enums and function definitions and C++ declarator spacing (SYN-025, SYN-029). The upstream rules do not prescribe 110 or 150 columns. |
| NL.20–21 | Use one independent statement or declarator per line (SYN-012, SYN-026). The project's narrow single-early-exit guard exception does not merge independent statements. |
| NL.25 | In C++-only declarations and definitions write `void reset()`, not `void reset(void)`. Preserve intentional C compatibility. |
| NL.26 | Prefer `const T&` over `T const&` for newly written C++; preserve cv-qualification semantics and third-party declarations. |
| NL.27 | Preserve this project's module conventions: `.cpp` implementations and `.cppm` interfaces, plus conventional headers where needed. |

## Review Sequence

1. Check module and namespace identity.
2. Check every exported and project-owned identifier.
3. Check enum declarations and every `case` label.
4. Check private/protected data member prefixes.
5. Check initialization, constness, casts, nullability, and control-flow braces.
6. Check attributes with `ATTRIBUTES.md`: legal target and version, semantic
   purpose, safe discards, and evidence for profiling, layout and assumptions.
7. Check that return syntax is deliberate rather than mechanically uniform.
8. Reject new iostream insertion for ordinary formatted console output.
9. Reject unrelated formatting churn during functional changes.
