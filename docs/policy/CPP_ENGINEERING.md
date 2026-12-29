# Canonical Policy — Cpp Engineering

## 8. Naming Rules

- **NAM-001** — Module names MUST be dotted, lowercase, stable,
  domain-oriented, and contain no underscore. Every component of a module name
  or partition MUST be a valid identifier for the selected C++ standard:
  ordinary keywords and the exact contextual identifiers `module` and
  `import` are forbidden, even after a dot or colon. Project module names
  MUST NOT use implementation-reserved identifiers or begin with a component
  matching `std[0-9]*` (including `std` itself); use a project-owned prefix.
  See [`[module.unit]`](https://eel.is/c++draft/module.unit),
  [`[lex.key]`](https://eel.is/c++draft/lex.key), and
  [`[lex.name]`](https://eel.is/c++draft/lex.name).
  For example, rename `project.module` to `project.feature.registry`, not
  `project.module_registry`: the latter is valid C++ but violates this
  repository's no-underscore convention. Update declarations, partitions,
  imports, re-exports, and affected build metadata together. Check the affected
  module graph with supported compiler scanners where available; one
  compiler's acceptance does not establish conformance. Record untested
  toolchains.
- **NAM-002** — Namespaces MUST mirror module identity.
- **NAM-003** — Types, classes, concepts, and enum-class enumerators MUST use
  PascalCase. The narrow exception is optional exact-width integer aliases
  under SYN-017. Use lowercase i8, i16, i32, i64 and u8, u16, u32, u64
  for the corresponding signed and unsigned representations.
- **NAM-004** — Project-owned functions, parameters, variables (local,
  namespace/global, static and thread-local), public data members, static
  data members and variable templates MUST use lowerCamelCase, including
  `const`, `constexpr`, `constinit` and `inline` variables. NAM-005 governs
  private/protected non-static data members. Do not encode constness or
  storage in names: `kSha256DigestBytes`, `SHA256_DIGEST_BYTES`,
  `sha256_digest_bytes` and `Sha256DigestBytes` are forbidden for constants;
  use `sha256DigestBytes`. Required external ABI/API, generated and language
  mandated names are preserved at their boundary. New project-owned macros,
  when justified by SYN-011, use UPPER_SNAKE_CASE. Before delivery, check
  introduced/modified identifiers against NAM rules, including semantic
  prefixes not detected by casing tools. Use existing compatible lint tooling
  where available; do not broaden the task to unrelated renames or introduce
  new scripts. Record unavailable checks honestly.
- **NAM-005** — Private and protected non-static data members MUST use the
  `m_` prefix followed by lowerCamelCase.
- **NAM-006** — Identifiers ending in `_` are forbidden for project-owned data
  members.
- **NAM-007** — Reserved identifiers and keyword workarounds such as `delete_`,
  `class_`, `_Name`, and `__name` MUST NOT be introduced.
- **NAM-008** — File names MAY use underscores when useful; the module identity
  inside the source remains dotted.
- **NAM-009** — Multiword identifiers MUST preserve word boundaries through the
  required casing; do not collapse `expressionText` into `expressiontext`.
- **NAM-010** — Acronyms MUST be treated as words: use `HttpClient`, `UserId`,
  and `parseJson`, not `HTTPClient`, `UserID`, or `parseJSON`.
- **NAM-011** — Boolean names SHOULD read as predicates, such as `isReady`,
  `hasValue`, `canRetry`, or `shouldClose`.
- **NAM-012** — QML types and files MUST use PascalCase; QML `id` values,
  properties, signals, handlers, and JavaScript functions MUST use lowerCamelCase.
- **NAM-013** — In project-owned C++ source trees, directory hierarchy SHOULD
  carry stable architectural context (layer, subsystem, domain, platform or
  technology where appropriate); a filename SHOULD identify only its local
  responsibility. Prefer concise lowercase `snake_case` basenames. When an
  ancestor directory already identifies the domain or component, the basename
  MUST NOT repeat that context without a concrete disambiguation or external
  compatibility need. For example, under
  `platform/storage/sqlite/workspace/`, use `store.cppm` and `store.cpp`,
  not `workspace_store.cppm`, `workspace_store.cpp`, or
  `sqlite_workspace_store.cppm`. Each additional path segment MUST contribute
  distinct architectural or responsibility information. Add directories for
  cohesive responsibility groups, not one-file wrappers or arbitrary nesting;
  keep depth proportional to the architecture. Include extra basename context
  only to distinguish siblings or satisfy a verified standalone/tooling
  requirement. Physical paths MUST NOT be treated as named-module or partition
  identities. QML naming remains governed by NAM-012.

Correct:

```cpp
export module modern.cpp.agent;

export namespace modern::cpp::agent {
enum class StandardLevel { Cpp20, Cpp23, Cpp26 };

class Expression final
{
private:
    std::string m_expressionText;
};
}
```

Incorrect:

```cpp
enum class ErrorCode { empty_expression };

class Expression final
{
private:
    std::string my_member;
    std::string mymember_;
};
```

See `docs/agent/NAMING.md`.

---

## 9. Syntax And Style Rules

Modern syntax is a correctness and readability contract, not optional polish.

- **SYN-001** — Select return syntax by contract and readability. Conventional
  spelling (`R f()`) SHOULD be the default for straightforward explicit results,
  including void, scalar, pointer and reference types and readable specializations.
  Write readable std::expected and std::optional results directly, including
  start and stop operations. A template alone never warrants a trailing result.
  Trailing spelling (`auto f() -> R`) SHOULD be used when parameter-dependent
  expressions, class-scope lookup, declarator complexity, explicit lambda results
  or materially clearer presentation justify it. Neither spelling is mandatory
  everywhere. Prefer an explicit type for a stable public result. An explicit
  trailing type is not deduction. Deduced `auto` and `decltype(auto)` MUST have
  independent justification; preserve exact reference/value category only with
  a proven lifetime. Preserve language grammar for constructors, destructors and
  conversions. Keep paired declarations and definitions consistent, except where
  scope or grammar justifies a difference; changes MUST preserve type, qualifiers,
  lookup, constraints, overloads, ABI and behavior. Do not select syntax by
  character counts, type categories alone, or blanket rewrites.
- **SYN-002** — Variables MUST be initialized at declaration; default member
  initializers SHOULD establish safe object state.
- **SYN-003** — Use `const`, `constexpr`, `consteval`, and `constinit` whenever
  their guarantees accurately express the intended lifetime and mutability.
- **SYN-004** — Prefer `enum class` with PascalCase types and enumerators
  (NAM-003), including in switch labels. Justify unscoped interop at its
  boundary. Choose underlying types for domain range, storage, ABI and
  interoperability (FEAT-034–035). Leave ordinary internal states implicit.
  Pin stable external values and preserve reserved ranges. Changes to
  established representations or identities require compatibility analysis.
  Validate range before narrowing and membership or allowed bits before
  accepting external values (SAFE-003–004). Provide type-safe flag operations.
  Independent flags MUST use disjoint bits and unsigned shifts within both
  promoted and destination widths. Name composites separately.
- **SYN-005** — Use `nullptr`, never `NULL` or integer zero as a null pointer.
- **SYN-006** — C-style and functional-style casts are forbidden; use the
  narrowest named C++ cast and justify `reinterpret_cast`.
- **SYN-007** — Single-argument constructors MUST be `explicit` unless implicit
  conversion is the documented purpose of the type.
- **SYN-008** — Results whose loss can hide an error or skip required work MUST
  be marked `[[nodiscard]]`. This includes recoverable error/status results and
  meaningful query/computation results whose discard is likely a bug. Do not
  mark every non-`void` function mechanically. Prefer type-level placement
  for intrinsic must-use contracts under `ATTR-003`; optional informational returns
  from side-effect operations (including assignment operators) SHOULD NOT be
  marked. An intentional discard MUST be safe under the documented contract,
  explicit, and justified; it MUST NOT conceal a required error check. See
  `docs/agent/ATTRIBUTES.md` for function/type placement, source references,
  and the Core Guidelines ES.48 deliberate-discard policy.
- **SYN-009** — Overriding virtual functions MUST use `override`; types and
  functions that are intentionally not extensible SHOULD use `final`.
- **SYN-010** — Prefer brace initialization when it prevents narrowing or
  establishes an explicit initial state.
- **SYN-011** — Macros MUST NOT implement constants, types, functions, or
  business logic when a language feature can express the same intent.
- **SYN-012** — Declare one logical object per statement and avoid hidden
  mutation, comma expressions, and dense clever expressions.
- **SYN-013** — Scoped namespace usage and name lookup: define members in
  their owning namespace; prefer qualified names, a meaningful namespace
  alias or a selective using-declaration when appropriate. Using-directives
  MUST NOT appear at namespace scope in headers or module interface units
  (including exported and non-exported sections). In non-interface
  implementation units, entry points, tests and benchmarks, a narrow
  project-owned namespace MAY be nominated at function/block scope; a
  namespace-scope directive MAY be used in a cohesive implementation-only
  translation unit when its broader lookup effects are reviewed and justified.
  Prefer the smallest useful scope. Broad `using namespace std;` and
  third-party namespace directives MUST NOT be introduced; narrowly scoped
  literal namespaces are permitted when required. Do not use directives to
  change declaration ownership or public exports. Preserve overload resolution,
  ADL, hiding, linkage and API/ABI; never shorten names mechanically. Read
  `docs/agent/NAMESPACE_USAGE.md` for the decision and verification rules.
- **SYN-014** — Use `noexcept` only when the contract can be upheld; destructors
  and move operations SHOULD state the guarantee when it affects generic code.
- **SYN-015** — Use braces for control-flow bodies, including loops. A simple
  braceless if with one obvious early exit, no else and no attached comment MAY
  stay on one line (SYN-026). Do not extend this exception to compound bodies
  or ambiguous nested control flow.
- **SYN-016** — Present the class contract before implementation details:
  public types/constants, construction and special members, operations, then
  observers; followed by protected extension points and private types,
  constants, helpers and state. This is a readable default, not an ordering
  mandate. Invariant-bearing data MUST remain private; ownership, declaration
  and destruction order, source compatibility and ABI take precedence over
  visual grouping (SYN-018, MDL-003, MDL-005, MDL-007).
- **SYN-017** — Use `using` aliases instead of `typedef` for project-owned type
  aliases. Custom primitive aliases are optional. Document namespace
  ownership, meaning, representation guarantees and portability requirements.
  Prefer standard names and keep distinct domain types distinct (MDL-004).
- **SYN-018** — Constructor initializer lists MUST follow C++ initialization
  order: virtual bases first where initialized by the most-derived constructor,
  then direct bases in base-specifier order, then data members in declaration
  order. They MUST NOT perform hidden unrelated work. Layout is governed by
  SYN-026 and MUST NOT change initialization order.
- **SYN-019** — Lambda captures MUST make lifetime intent clear; stored or
  asynchronous lambdas MUST NOT capture short-lived objects by reference.
- **SYN-020** — `auto` SHOULD remove repetition without hiding important domain,
  ownership, or conversion semantics.
- **SYN-021** — Prefer range-based loops and standard range algorithms when they
  express iteration more directly without weakening clarity or portability.
- **SYN-022** — Source units SHOULD follow a stable reading order: module
  declaration/imports, namespace, public or member definitions, private helpers,
  then the smallest composition entry point where applicable.
- **SYN-023** — New project-owned formatted console output MUST use
  `std::print` or `std::println`. Stream insertion with `std::cout`,
  `std::cerr`, or `std::clog` is forbidden for ordinary output; a stream-only
  compatibility boundary requires an explicit local justification.
- **SYN-024** — Independent namespace-scope declarations and definitions MUST
  be separated by exactly one blank line, including their attached Doxygen
  blocks. Keep related aliases, constants, members and contiguous imports/includes
  together. Use one blank line between logical member groups. Contiguous assertions for the
  same contract may form one group. Do not insert blank lines
  between a documentation block, template/attributes and its declaration.
- **SYN-025** — Use conventional horizontal spacing: around binary and
  assignment operators, after commas, and between keywords and control-flow
  parentheses. Keep reference/pointer declarators attached to their type;
  never minify statements or alias declarations.
  Vertically align assignment signs within contiguous semantic groups of
  explicit enumerators, aliases, constants, register definitions and protocol
  identifiers. Align corresponding columns of structured lookup and binary
  tables. Use minimal padding. Stop at blank lines, scope/function boundaries
  and unrelated declarations. Never align unrelated assignments.
- **SYN-026** — Nonempty classes, structs and function bodies MUST use
  multiline blocks, with one member per line. Keep short simple enums compact.
  For multiline enums put the opening brace alone on the next line (Allman),
  exactly one enumerator per line with a trailing comma on every entry, and
  a blank line between semantic groups. Preserve attached Doxygen. Empty marker
  types may remain compact. Wrap long aliases, signatures and parameter lists
  at logical boundaries; name public API parameters where meaningful. Use `f()`
  for an empty C++ parameter list, not `f(void)` (Core Guidelines NL.25).
  Keep `(void)` in interfaces intentionally shared with C when required. This
  does not alter return type `void`, function-template arguments, or casts.
  Short readable aliases, template argument and parameter lists (including
  nested templates), function signatures and calls, lambda captures, simple
  constraints and small initializers MUST stay on one line when the full
  construct remains readable inside the formatter envelope (SYN-029). Do not
  split a coherent signature merely because it exceeds the editorial target.
  Preserve separate template prefixes, required
  multiline bodies and meaningful grouping. Simple braceless guard clauses
  with one short early exit and no else MAY share the condition's line. Keep
  long argument lists in meaningful groups, not mechanically one per line.
  Prefer wrapping before a trailing return arrow to fragmenting its nested type.
  Constructor initializer lists MUST start on a continuation with the colon
  before the first initializer. Keep a readable list on one continuation if
  it fits 110 columns including indentation; otherwise use one initializer per
  line, align each with the first initializer, and put separator commas at
  the ends of the preceding lines. Never mix packing on multiline lists or
  use a member-count threshold. Keep the function-body brace on its own line
  and preserve initialization order (SYN-018, SYN-029).
  Structured binary and lookup tables override compact-first. Put the opening
  brace on its own line. Indent rows one level, separate semantic groups,
  use trailing commas and align the closer with the declaration. Use eight
  bytes per row (a final partial row is allowed) unless a documented record
  width fits better. Preserve element types, order, values and extent.
  Document byte order where applicable and verify size at compile time when
  meaningful (SYN-033, SAFE-004).
- **SYN-027** — Separate the file documentation, global module fragment,
  includes, named module declaration, imports and namespace by one blank line
  when present. Preserve correct module grammar and dependency order;
  never insert an unnecessary global fragment for import-only modules.
- **SYN-028** — Attach English Doxygen directly to exported public declarations
  (API-001). Separate brief/details with a documentation paragraph when useful;
  document meaningful parameters, results, errors and ownership. Preserve
  factual file-header authorship, dates and licensing; never invent metadata.
- **SYN-029** — Use four-space indentation, no indentation tabs, no trailing
  whitespace and attached namespace and control braces. Use an Allman opening
  brace for classes, structs, function definitions and multiline enums. Aim for 110 columns, including
  indentation; the default formatter envelope is 150 columns, not a mandate
  to fill the line. A readable signature or call that fits the envelope stays
  together. Wrap at semantic boundaries when complexity or readability calls
  for it. Preserve macros and literals; local exceptions follow SYN-030.
- **SYN-030** — Apply the repository's versioned `.clang-format` and complementary
  layout checks to project-owned .cppm/.cpp/.hpp/.h sources before delivery.
  Formatting and Doxygen review are acceptance criteria, not optional polish.
  Exclude generated/vendor sources; report unsupported formatter syntax or
  legitimate local exceptions rather than rewriting semantics. A formatter
  exception MUST state why and be restricted to the affected expression or
  contiguous declarations that share the same layout constraint. Read
  `docs/agent/SOURCE_LAYOUT.md` for the check commands and limitations.
- **SYN-031** — Project-owned declaration files (.hpp, .h and .cppm) MUST
  begin with an English Doxygen block using `/*! ... */`, @ commands and
  aligned command values. Include accurate @file (basename when unambiguous),
  @brief (project identity and/or purpose), and meaningful @details describing
  responsibility and boundaries. Add @author, @since, @copyright and @license
  only from verified project metadata; use the official license URL and a
  configured Doxygen alias for @license. Ordinary .cpp implementation,
  executable and test files MUST NOT receive boilerplate file documentation.
  Do not add a standalone SPDX-License-Identifier comment as boilerplate.
  Preserve legally required, third-party and owner-mandated notices; centralize
  project-owned copyright and license terms in the distribution's LICENSE when
  the owner has approved that convention. Do not erase required attribution or
  invent author, date, copyright or license facts. Existing projects migrate
  when authorized, not through unrelated repository-wide churn.
- **SYN-032** — Document public declarations at their canonical owner, including
  aliases, public members, enum values and exported types where needed to explain
  meaning and constraints. Nontrivial operations MUST document parameters,
  results, expected failures, exceptions, ownership/lifetime and concurrency
  or side effects when applicable. Use English Doxygen with the `/*! ... */` convention, @ commands and aligned
  values in multiline blocks; concise single-line and trailing member comments
  are permitted. Do not restate syntax; no duplicate API documentation in implementation units
  or import-only compatibility headers. Review new/changed documentation with
  the corresponding code; formatting alone is not evidence of completeness.
- **SYN-034** — A project-owned arithmetic variable initialized directly from a bare numeric literal MUST declare its intended type explicitly; do not use `auto` where deduction only repeats the literal's built-in type. This is especially important for counts, sizes, indexes, durations and domain quantities whose width, signedness or unit is part of the contract. Select the type from `TYPE_SELECTION.md`; do not default every count to one primitive type. `auto` remains appropriate when a typed expression communicates the intended type and deduction does not hide domain, ownership or conversion semantics (SYN-020, FEAT-034–039).
- **SYN-033** — Use decimal for ordinary quantities, hexadecimal for registers,
  masks, binary identifiers and protocol fields, and binary for meaningful bit
  patterns. Use lowercase `0x` and `0b`, uppercase hex digits and meaningful
  digit separators. Match hex width within each fixed-width contract, with
  two digits per represented octet. Never change the base for decoration.
  Preserve literal type, suffix, value and arithmetic behavior (FEAT-034–038).

Correct:

```cpp
void inputDecimalPoint();

[[nodiscard]] std::expected<Expression, ErrorCode> parseExpression(std::string_view text);

std::println("Result: {}", result);

switch (errorCode) {
case ErrorCode::EmptyExpression:
    return "Expression must not be empty.";
case ErrorCode::InvalidToken:
    return "Expression contains an invalid token.";
}
```

See `docs/agent/SYNTAX_AND_STYLE.md`.

---


## 9A. Standard Attribute Discipline

An attribute expresses a **true, useful, legally placed contract**, not a
badge of modernity. All `ATTR-*` rules apply to the actual project language
standard and supported compilers. See `docs/agent/ATTRIBUTES.md` for the
complete standard-attribute matrix, examples, portability, and evidence.

- **ATTR-001** — Agents MUST choose each attribute by semantic contract and
  permitted declaration/statement target. Blanket annotation is forbidden.
- **ATTR-002** — Agents MUST verify standard version, syntax, placement,
  compiler support, and fallback before introducing an attribute; C++26
  reference support MUST NOT be assumed in C++20/23 derived code.
- **ATTR-003** — Significant results MUST follow `SYN-008`. Suppression of
  `[[nodiscard]]` on mandatory errors is forbidden. Deliberate safe discards
  require review; prefer `std::ignore` per Core Guidelines ES.48 to casts.
  Prefer type-level `[[nodiscard]]` on a project-owned class or enum (including
  class templates) when every by-value result of that type has a must-use
  contract. Do not repeat the attribute on functions solely to duplicate that
  contract. Use function-level placement for operation-specific obligations,
  reference/pointer returns requiring diagnostics, or a distinct actionable
  diagnostic reason. Do not annotate a shared type if some results may
  legitimately be discarded.
- **ATTR-004** — `[[noreturn]]` MUST be used only when all execution paths
  never return normally and its first declaration agrees with the contract.
- **ATTR-005** — `[[deprecated("reason")]]` SHOULD accompany a deliberate
  public API migration with an actionable replacement, not arbitrary old code.
  Record migration scope, compatibility period/removal criteria and owner;
  do not attempt to undo deprecation by a later unannotated declaration.
- **ATTR-006** — Unused parameters SHOULD be unnamed. `[[maybe_unused]]`
  SHOULD be used only for legitimate conditionally unused entities and MUST
  NOT conceal dead or forgotten logic.
- **ATTR-007** — `[[fallthrough]];` MUST mark only intentional fallthrough
  to the next switch label, using the required null-statement form.
- **ATTR-008** — `[[likely]]`/`[[unlikely]]` SHOULD be added only after
  representative profiling demonstrates value; speculative hints are forbidden.
- **ATTR-009** — `[[no_unique_address]]` MUST have an intentional layout
  reason and verified address/ABI/compiler behavior; space savings are not
  guaranteed.
- **ATTR-010** — `[[assume(expr)]];` MUST NOT be used for input validation
  or unsupported assumptions; any use requires a proof that the predicate
  holds on every reaching path and evidence of benefit.
- **ATTR-011** — `[[indeterminate]]` MUST NOT be introduced in ordinary
  production code; narrowly reviewed C++26 low-level exceptions require
  initialized-before-read evidence and must respect `SYN-002`.
- **ATTR-012** — Removed C++26 `[[carries_dependency]]` MUST NOT be added
  to new code; pre-C++26 legacy retention requires a specific justification.
- **ATTR-013** — TM TS `[[optimize_for_synchronized]]` and vendor attributes
  (`gnu::`, `clang::`, `msvc::`) MUST NOT enter portable core code without
  an approved, isolated toolchain boundary and verified fallback.
- **ATTR-014** — `alignas` is a separate alignment specifier, not a
  `[[...]]` attribute. Use it only for measured/required alignment contracts;
  do not classify `override`, `final`, `noexcept` or `explicit` as attributes.

---

## 10. API And Compile-Time Rules

- **API-001** — Every exported class, function, enum, concept, and public data
  structure MUST have English Doxygen documentation.
- **API-002** — Public APIs MUST communicate ownership, lifetime, optionality,
  and failure explicitly.
- **API-003** — Use `std::span` for non-owning contiguous views and
  `std::string_view` for read-only strings only when lifetime is clear.
- **API-004** — Use `std::optional` for optional values and `std::variant` for
  closed alternatives.
- **API-005** — Generic public APIs MUST use meaningful concepts when an
  operation set or type category affects correctness.
- **API-006** — Prefer compile-time enforcement when the rule is knowable at
  compile time and produces a useful diagnostic.
- **API-007** — Concepts MUST express real contracts and MUST NOT be decorative.
- **API-008** — Use `constexpr`, `consteval`, `constinit`, ranges, and coroutines
  only when they improve correctness or clarity.

- **API-009** — For a value with a reusable intrinsic invariant or distinct
  semantic meaning, prefer a strong value type with checked construction
  and invariant-preserving copy/move/assignment. Use constrained generic
  policies only when actual callers share a meaningful contract. A concept
  checks type-level requirements, not untrusted runtime values, authorization,
  persistence state or semantic purity. Reject invalid runtime data with
  typed failures at trust boundaries. Test negative construction, type
  substitution, lifetime and boundary behavior; do not add decorative templates
  or blanket validation frameworks.

See `docs/agent/API_DESIGN.md`.

## 10A. Modern Data Modeling And Static Architecture

- **MDL-001** — Prefer transparent aggregates for passive data whose public
  state does not conceal an invariant. Do not add constructors merely for
  member assignment; use `final` only when derivation is intentionally
  forbidden. Types that own invariants MUST encapsulate their state and
  enforce valid construction (API-009, SYN-016). Class and struct differ in
  default member and base access; the keyword alone does not determine layout,
  aggregate status, ownership or encapsulation.
- **MDL-002** — Initialize members deliberately, using safe semantic defaults
  or explicitly required construction. Prefer C++20 designated initializers
  for readable nontrivial aggregate construction; designators follow member
  declaration order. Omitted members MUST have a meaningful default or be
  rejected at the applicable validation boundary. Never invent an enum's zero
  value or a valid-looking default to conceal missing required data.
- **MDL-003** — Compose related fields into meaningful value types; represent
  genuine absence with `std::optional<T>`, not magic sentinel values or
  independently mutable flags and payloads. Use `std::variant` for exclusive
  alternatives and `std::expected` for recoverable failure. Preserve existing
  wire/storage sentinels at compatibility boundaries only when required. Keep
  simple classes flat. Group state, configuration, dependencies and resources
  only around a coherent invariant, lifecycle, access pattern or ownership
  boundary. Consider responsibility, mutability and synchronization when
  separating statistics or diagnostics. Never nest to reduce member count.
  State reset, snapshot, replacement and serialization MUST preserve
  lifecycle, concurrency, ownership and representation contracts. Synchronize
  the whole compound invariant; aggregate grouping or separate atomics do not
  provide transactional updates.
- **MDL-004** — Distinguish semantic quantities, identifiers, units and version
  numbers where mixing them is erroneous. Select numeric width and signedness
  from range, arithmetic and format requirements; fixed-width integers are
  not a universal upgrade. Strong types MUST enforce intrinsic invariants
  when promised; an aggregate wrapper alone provides distinction, not validity.
- **MDL-005** — Prefer Rule of Zero value semantics. For borrowed members
  (`std::string_view`, `std::span`), prove storage lifetime and invalidation
  across all copies and uses; own the data when that proof is unavailable.
  Neither `constexpr` nor a type trait proves borrowed lifetime in general.
  Grouping MUST preserve construction/destruction order, safe callback and
  worker shutdown, and meaningful copy/move semantics. Do not add sharing,
  allocation or indirection solely to organize members.
- **MDL-006** — Use `constexpr`, `consteval`, `static_assert`, type traits and
  meaningful concepts to enforce actual compile-time architectural contracts.
  Prefer requires clauses and standard constexpr algorithms for statically
  knowable constraints. Keep portable alternatives for supported targets
  lacking selected facilities (MDL-008).
  Assert aggregate status, layout, triviality or move guarantees only when a
  consumer depends on them. Validate constant metadata values separately and
  validate untrusted runtime inputs at their boundary; do not mistake a type
  property for a value invariant.
- **MDL-007** — Treat size, alignment, padding, triviality and ABI as explicit
  requirements only where needed. Measure on supported targets before claiming
  a layout/performance improvement. Trivially copyable or standard-layout
  types are not inherently portable serialized formats or stable ABI; never
  serialize borrowed pointers or raw object representations as portable data.
  Review compatibility before changing public or ABI-sensitive member
  order. Arbitrary packing, padding, alignment and assumed cache-line sizes
  are forbidden. ABI-sensitive reordering, packing, alignment and hot/cold
  splits MUST have target and workload evidence. Use PImpl or opaque handles only for a real
  hiding or binary-boundary requirement; measure costs and verify the consumer
  contract. C++ Modules alone do not guarantee ABI stability.
- **MDL-008** — Use C++26 reflection for metadata or structural validation only
  when it materially simplifies an actual requirement and the configured
  toolchain supports the needed feature. Follow FEAT-001–FEAT-006 and MOD rules;
  keep a verified portable path when required. Add relevant positive and
  negative tests; distinguish evaluated behavior from unverified examples.

See `docs/agent/DATA_MODELING.md`.

---

## 11. Error And Resource Rules

- **ERR-001** — Recoverable expected failures SHOULD use `std::expected` or the
  project equivalent.
- **ERR-002** — Exceptions MAY represent construction failure, violated
  invariants, or genuinely exceptional subsystem failures.
- **ERR-003** — Exceptions MUST NOT be ordinary control flow for expected
  outcomes unless the owning subsystem explicitly establishes that policy.
- **ERR-004** — Errors MUST NOT be swallowed, converted into fake success, or
  reduced to an unexplained `bool`.
- **ERR-005** — Logging and continuing is allowed only when continuation is
  demonstrably safe.
  Distinguish domain rejection and recoverable operational failure from a
  programmer contract violation. Assertions cannot validate runtime input.
  Report actionable context once at the responsible boundary. Separate error
  propagation from logs, traces, metrics, telemetry and crash reporting
  (CST-010, PRD-001). Bound costs and redact sensitive data.
- **RES-001** — Every acquired resource MUST have deterministic RAII ownership.
  Prefer values, standard smart pointers and dedicated wrappers for reusable
  ownership. Acquire exception-safely and release exactly once without throwing.
  A verified scope guard may handle local rollback. Prohibit ambiguous ownership
  and unnecessary manual lifetime management (MDL-005, SAFE).
- **RES-002** — Raw owning pointers and scattered manual cleanup are forbidden.
- **RES-003** — `new` and `delete` MAY appear only inside an isolated low-level
  ownership abstraction with tests and justification.
- **RES-004** — Move-only resource owners MUST make copy and move semantics
  explicit.
- **RES-005** — Files, sockets, handles, locks, threads, timers, and temporary
  directories are resources and follow the same ownership rules.

See `docs/agent/ERRORS_AND_RESOURCES.md`.

## Constants, Constraints And Resource Governance

CST applies across all languages and product surfaces, including SQL, schemas,
configuration, APIs, storage, jobs and platform adapters. It is mandatory at
every execution intensity. Bound resource consumption, not legitimate product
capabilities. These rules complement, not weaken, SAFE, RES, DB, ARC and PERF.

- **CST-001** — Introduce a numeric constraint only for an established intrinsic,
  algorithmic, protocol, domain or statutory invariant, approved quota, or
  necessary security/resource protection. Distinguish validity from capacity.
  A named constant is not evidence that the constraint is necessary.
- **CST-002** — Give material limits defensible provenance: specification, type
  range, proven bound, approved requirement, workload/capacity evidence or a
  documented conservative threat-model-based safety default. Powers of two,
  typical counts and convenient tests are not sufficient. Mark unqualified
  operational defaults as provisional, define their scope and review trigger;
  never present them as measured or permanent product ceilings.
- **CST-003** — Maintain one authority per independent value. Dependent values
  MUST be derived from authoritative types, formats, input extents or
  contracts when possible. Never maintain a parallel literal for a derived
  value. Verify relationships under MDL-006 and SAFE-003. Use checked size arithmetic and
  `std::numeric_limits` for the actual shared representation. Preserve genuine
  constants in the narrowest useful scope; do not create symbolic names for
  self-evident literals solely to satisfy a style rule.
- **CST-004** — MUST NOT impose unsupported lifetime ceilings on valid business
  entities, transactions, histories, revisions, documents, contacts or events
  in C++, SQL, API or storage. Approved quotas and finite domain/state-machine
  constraints retain their actual semantics. Do not silently truncate or erase
  authoritative data to satisfy a capacity limit.
- **CST-005** — Distinguish batch/page size, initial reservation, queue capacity,
  request admission, operation budget and total logical dataset. Prefer
  indexed pagination, streaming, incremental aggregation or checkpoints for
  large valid datasets when required. Preserve deterministic ordering, complete
  results, authorization, consistency, cancellation and transactional atomicity.
- **CST-006** — Protect the actual resource and trust boundary: allocation,
  encoded/decoded bytes, recursion, computational work, time, concurrency,
  storage, or I/O. Retain effective bounds, admission controls, deadlines and
  backpressure for hostile input and overload; cardinality is a valid proxy
  only with a defensible cost model. Do not remove protection before an
  equivalent or stronger mechanism is in place.
- **CST-007** — Keep each invariant or budget with its narrowest semantic owner;
  reuse existing policies and distinguish unrelated limits. Avoid duplicate
  literals, global limits dumping grounds and unnecessary public dependencies.
  Independent trust-boundary enforcement is required where appropriate.
- **CST-008** — Keep immutable mathematical, architectural, protocol and hardware
  invariants out of configuration. Detect variable hardware capabilities.
  Separate implementation limits from operational budgets. Never hardcode
  deployment policy into domain logic. Configure only genuine deployment or
  customer variability through existing validated settings and safe defaults. Keep stable
  internal constants private; never expose arbitrary tuning knobs or allow
  untrusted configuration to bypass required security controls.
- **CST-009** — Trace changes through C++ domain/application contracts, SQL
  constraints/triggers/functions, serialization, APIs, clients and tests.
  Preserve independent database invariants and compatible migration/recovery;
  distinguish pagination and overflow witnesses from lifetime rejection.
  Remove unsupported global COUNT/SUM admission caps, not legitimate integrity.
- **CST-010** — Distinguish invalid data, violated domain invariant, genuine
  resource exhaustion, quota, conflict, timeout and cancellation in existing
  error contracts; use appropriate typed failures and boundary mappings.
  Never report valid data as intrinsically invalid merely due to resource cost.
- **CST-011** — Scope prototype/reference-provider/qualification limits explicitly;
  do not leak them into intended production capabilities or durable schemas.
  Record a production exit criterion and preserve fail-closed behavior until
  the replacement is qualified.
- **CST-012** — For material changes verify previous boundary minus/at/plus one
  where representable, larger valid workloads, malformed/over-budget input,
  overflow, concurrency, completeness and applicable recovery/rollback.
  Use existing gates and representative measurements; no fabricated performance
  claims, blanket benchmark requirement or tests that merely encode new numbers.
- **CST-013** — Derive operational budgets from actual execution capabilities,
  workload, deployment requirements and supported resource controls; keep
  shared contracts portable and qualify platform-specific enforcement. Do not
  manufacture platform-name presets or claim untested platform equivalence.
- **CST-014** — Remediate at the cause: eliminate unnecessary constraints,
  derive intrinsic limits, encapsulate real internal bounds, configure only
  demonstrated variability, or redesign processing. MUST NOT merely raise
  arbitrary numbers, relocate them into a global module, add a policy class
  per constant, or perform blanket removal of safety checks. Apply proportionate
  review within authorized scope; no unrelated refactor or documentation-only
  substitute for required implementation.

See `docs/agent/CONSTRAINTS_AND_RESOURCES.md`.

---

## 11A. Modern C++20+ Safety And Lifetime Rules

These rules are **risk-triggered**, not requests for blanket refactors.
They extend `API-*`, `ERR-*`, `RES-*` and `SYN-*`. Exact semantics,
examples, feature gates, and failure modes: `docs/agent/SAFETY_AND_LIFETIME.md`.

- **SAFE-001** — Untrusted indices, offsets, lengths, `std::span` and
  `std::mdspan` extents MUST be validated against live backing storage.
  A non-owning view or hardened STL MUST NOT be treated as bounds validation.
- **SAFE-002** — Views, references, ranges, iterators, borrowed callbacks
  and captures MUST NOT outlive their owners. Returned/retained temporaries,
  including across asynchronous work, require an explicit lifetime proof.
- **SAFE-003** — Integer size arithmetic, narrowing and allocation counts
  MUST be checked **before** overflow or conversion. C++26 `ckd_*` results
  MUST be checked (`true` means overflow); use safe C++20/23 fallbacks.
- **SAFE-004** — Untrusted input parsers MUST validate domain, encoding,
  bounds and required full consumption under CST-001–006; parser protection
  MUST NOT become an unsupported lifetime business ceiling. Binary serialization MUST explicitly
  handle endianness, representation, alignment and size.
- **SAFE-005** — Every recoverable failure MUST be observed, recovered or
  propagated using an appropriate result/error contract. A default value
  MUST NOT conceal failure; this complements `ERR-001` through `ERR-005`.
- **SAFE-006** — Concurrent tasks MUST have deliberate ownership, data
  synchronization and termination behavior. `std::jthread` cancellation
  is cooperative and MUST NOT be assumed to interrupt blocking work.
- **SAFE-007** — Coroutines and asynchronous tasks MUST own or prove the
  lifetime of all state across suspension, cancellation and destruction;
  coroutine handles and borrowed references MUST NOT leak.
- **SAFE-008** — Foreign/C output pointers MUST use matched release/deleter
  contracts. C++23 `std::out_ptr`/`std::inout_ptr` MAY be used only when
  reset, error, lifetime and ownership semantics are correct.
- **SAFE-009** — External strings MUST be treated as formatting **data**
  by default, not trusted format templates. Diagnostic paths, stack traces,
  user data and secrets MUST be bounded/redacted by the logging policy.
- **SAFE-010** — C++26 contracts (`pre`, `post`, `contract_assert`) MUST NOT
  replace input validation, authorization or recoverable runtime checks;
  evaluation may be disabled. Predicate side effects are forbidden.
- **SAFE-011** — Library hardening, debug checks and sanitizers are defense
  in depth, never a replacement for validating preconditions. A non-hardened
  library can still have UB and hardened violation can terminate.
- **SAFE-012** — Filesystem trust boundaries MUST defend traversal, symlink
  escape and check/open races; canonicalization alone is not a secure open.
  OS-dependent enforcement stays at `PLT-*` boundaries.
- **SAFE-013** — Security-sensitive changes MUST be tested against malformed,
  truncated, overflow and lifetime/concurrency failures. Available
  sanitizers SHOULD be run on relevant targets, and missing coverage MUST
  be reported, not presumed.

- **SAFE-014** — Container capacity MUST NOT be confused with live
  element count. `reserve()` does not construct elements: indexed access,
  `front()`, `back()`, and spans over container storage MUST refer only to
  existing elements. Choose construction, `emplace_back()`/`append_range()`,
  or `resize()` according to the required element lifetime.
- **SAFE-015** — Iterators, pointers, references and views MUST be revalidated
  after operations that may invalidate them (growth, `reserve()`, erasure,
  rehash, move or Qt implicit-sharing detachment). Each container's precise
  invalidation guarantees MUST be inspected; do not assume all invalidate alike.
- **SAFE-016** — Every read MUST target an initialized object whose lifetime
  has begun, within suitably sized/aligned storage and with a valid type and
  representation. Uninitialized reads, inactive-union access, invalid
  type-punning and unsupported casts MUST NOT be introduced.
- **SAFE-017** — Arithmetic and pointer operations MUST satisfy their language
  preconditions before evaluation: prevent signed overflow, zero division,
  invalid shifts, out-of-range float-to-integer conversions and invalid
  pointer arithmetic. Check edge cases such as minimum-signed / -1.
- **SAFE-018** — API preconditions MUST be established before access: never
  dereference null or end iterators, access `front()/back()` on empty
  containers, dereference disengaged `std::optional`, or flow off the end
  of a value-returning function. Exception-throwing checked APIs are not
  interchangeable with unchecked operations.
- **SAFE-019** — Shared mutable state MUST be synchronized or confined to one
  execution context. Ordinary unsynchronized conflicting accesses create
  data races and UB; `volatile`, cooperative cancellation and QObject
  thread affinity are not substitutes for C++ memory synchronization.
- **SAFE-020** — Agents MUST classify suspected UB precisely (language UB,
  library precondition violation, defined exception, implementation-defined
  behavior, Qt contract violation or performance issue), document the trigger,
  apply the smallest justified repair and verify relevant negative cases.
  Passing sanitizer tests MUST NOT be reported as proof of no UB.

- **SAFE-021** — Optional compiler-assisted Pre-Safety MUST preserve the
  selected ISO language level and all ordinary safety rules when disabled.
- **SAFE-022** — Selected diagnostics MUST be capability-probed for the actual
  compiler, frontend, STL and configuration; unsupported required checks fail.
- **SAFE-023** — Experimental safety mechanisms MUST be explicitly opted into,
  isolated from portable APIs and assessed for false positives and fallback.
- **SAFE-024** — Hardening and instrumentation MUST preserve consistent
  producer/consumer settings, module BMIs and ABI/ODR boundaries.
- **SAFE-025** — Static diagnostics and runtime sanitizers MUST be reported
  separately; incompatible sanitizers require separate builds.
- **SAFE-026** — Compiler checks MUST NOT be claimed as formal UB-free or
  memory-safe language guarantees or as WG21 adoption.
- **SAFE-027** — Safety claims MUST cite positive and diagnostic-specific
  negative tests; missing coverage is NOT VERIFIED.
- **SAFE-028** — Replace vendor facilities with standardized equivalents only
  after verifying status, semantics, compatibility and regression evidence.

See `docs/agent/PRE_SAFETY.md`.

## 11B. C++20/23/26 Feature Adoption Rules

The feature guide `docs/agent/CPP20_26_FEATURES.md` explains preferred
and avoided uses across language, ranges, containers, numeric facilities,
structured errors, coroutines, diagnostics, and concurrency.

- **FEAT-001** — Newer library/language features MUST match the actual
  target's compiler, STL, language level and feature-test/compile probe.
  C++26 source mode does not guarantee C++26 library implementation.
- **FEAT-002** — Container/range selection MUST account for ownership,
  capacity, iterator/reference invalidation, complexity and lifetime.
  `std::inplace_vector` is bounded and `std::function_ref` is non-owning.
- **FEAT-003** — Interop, serialization and diagnostics MUST preserve
  representation, allocator/deleter, error and privacy boundaries.
  New facilities do not automatically perform these checks.
- **FEAT-004** — New optimization-oriented tools, SIMD, containers or
  algorithms SHOULD be selected by maintainability and workload evidence;
  speculative adoption or unmeasured speed/space claims are forbidden.
- **FEAT-005** — Removed/deprecated language and standard-library facilities
  MUST NOT be introduced into new project-owned code. Audit touched legacy
  code against the selected language revision and
  `docs/agent/COMPATIBILITY_AND_MIGRATION.md`. Distinguish deprecated,
  removed, changed, undeprecated and merely discouraged facilities; preserve
  required compatibility boundaries and verify semantic replacements.
- **FEAT-006** — The C++26 ISO DIS ballot was reported disapproved in
  October 2026; WG21 approved a revised draft for a new DIS ballot in
  November 2026, retaining Contracts with an always-enforced option.
  This repository MAY retain its working C++26 reference
  toolchain, but MUST NOT describe the draft as a published ISO standard.
  Agents MUST NOT introduce C++26 Contracts (`pre`, `post`,
  `contract_assert`, `<contracts>`) into production code or public
  APIs by default while standardization remains unresolved. An explicitly
  human-approved experiment MAY use isolated, opt-in Contracts only with
  verified compiler/version/flags and evaluation semantics, a portable
  fallback, and tests with checks enabled and disabled. Existing
  unrelated C++26 use MUST NOT be downgraded solely because of the
  ballot. SAFE-010 unconditional runtime validation remains mandatory.
- **FEAT-007** — For each relevant C++ change, evaluate the modern language
  decision matrix in `docs/agent/MODERN_LANGUAGE.md`. Prefer the simpler
  supported facility when its semantic contract fits; do not perpetuate
  legacy idioms merely from habit or mechanically insert newer syntax.
- **FEAT-008** — Use constraints, constant evaluation, structural comparison,
  decomposition and range facilities when they materially improve correctness,
  clarity or compile-time checking. Preserve domain semantics, ownership,
  overload behavior and error handling; prove relevant negative cases.
- **FEAT-009** — Keep TU-local entities out of non-local exposures, especially
  importable module interfaces. Use scoped aliases, deliberate using
  declarations, truthful exception specifications and precise attributes.
  Restrict preprocessing to actual translation/build boundaries; use
  typed language facilities for logic and feature-test/probe for support.
- **FEAT-010** — C++26 reflection, splicing, expansion statements, pack
  indexing and other newer compile-time facilities SHOULD replace repetitive
  metaprogramming only if the target implements the required semantics and
  the change improves maintainability. Require feature-specific probes,
  portable alternatives where needed and compile-time positive/negative
  evidence; Contracts additionally follow FEAT-006.
- **FEAT-011** — For modernization reviews, consult the edition-specific
  compatibility annexes, Annex D and current feature/support references.
  Record the standard revision, paper/section, status, semantic difference,
  affected source, replacement and test evidence. Recheck newly adopted
  draft features instead of treating a moving working draft as ISO-final.
  Do not claim a whole-codebase migration or exhaustive reference audit
  from a partial scan.
- **FEAT-012** — Use explicitly deleted functions to prohibit operations,
  conversions or special members when the prohibition is part of the type
  contract. Delete on the first declaration (subject to standard exceptions);
  account for overload resolution and implicit special-member generation.
  Prefer Rule of Zero otherwise. C++26 deletion reasons require a probe.
- **FEAT-013** — Select I/O by actual transport and ownership: use modern
  formatted output per SYN-023, RAII file streams or bounded byte I/O,
  spanstream for appropriate fixed buffers and osyncstream for cooperating
  stream writers. Check stream state, short reads/writes, size limits,
  encoding, failure and concurrency; flushing is not durability.
- **FEAT-014** — Use typed `std::chrono` durations, time points and calendar
  types rather than undocumented integer time units. Use steady_clock for
  elapsed time/deadlines and system_clock/sys_time for wall-clock instants.
  Validate calendar dates, timezone/DST ambiguity and conversion ranges;
  preserve explicit timezone and calendar policy at product boundaries.
- **FEAT-015** — Select string literals, raw literals and owning/borrowed
  string types by encoding and lifetime. Preserve embedded NULs with explicit
  lengths; never modify literal storage, assume address identity, confuse
  UTF code units with characters, or treat raw strings as sanitization.
- **FEAT-016** — Use source_location or bounded, opt-in stacktrace diagnostics
  at appropriate failure boundaries. Probe stacktrace library/link support;
  treat missing frames/symbols as normal, redact sensitive metadata and
  avoid capture/symbolization on hot paths or async-signal-unsafe contexts.
- **FEAT-017** — Assembly and ISA-specific code MUST remain in isolated
  platform/toolchain boundaries, after portable algorithms, auto-vectorization,
  standard facilities and intrinsics have been evaluated. Require documented
  necessity, ABI/register/memory constraints, feature dispatch, portable
  fallback where supported, and correctness plus performance evidence when
  optimization is the motivation. asm volatile is not a C++ synchronization
  primitive.

- **FEAT-018** — Select std::hive only for workloads that benefit from stable surviving-element storage, unspecified insertion position and noncontiguous bidirectional traversal. Verify exact feature/operations, invalidation, allocator and identity contracts; compare alternatives with measured evidence. Do not mistake erased addresses or cached end iterators for valid handles.
- **FEAT-019** — Use C++26 #embed only for controlled, bounded immutable build resources. Probe __cpp_pp_embed and the exact directive/parameters; distinguish missing and empty resources, preserve bytes and explicit length, and gate post-C++26 or vendor extensions.
- **FEAT-020** — Declare resource/generator/consumer build dependencies, enforce deterministic bounded fallback, provenance and binary footprint. Never embed secrets or untrusted paths; verify artifact bytes and rebuild behavior, and retain platform resource systems where their semantics are required.

- **FEAT-021** — Model concurrency with explicit task ownership, synchronization, bounded backpressure, cancellation and completion semantics. Use exact sender/receiver probes before C++26 adoption; verify shutdown and lifetime, never detach borrowed state.
- **FEAT-022** — For PMR and arena allocation, establish resource ownership, destruction order, allocation failure and propagation/equality contracts. Measure real allocation and memory costs.
- **FEAT-023** — Validate multidimensional extents, required span size, layout, accessors, aliasing and numerical contracts before mdspan/linalg use. Probe each facility and compare an independent oracle; later-standard operations are not assumed.
- **FEAT-024** — Qualify reflection and compile-time generation by exact language/library probes, bounded compile-time cost and explicit generated API/ABI and serialization contracts. Retain reviewed constexpr fallbacks.
- **FEAT-025** — Design stable interoperability with versioned ABI, explicit calling convention, resource ownership and representation; verify independently built consumers and platform/FFI boundaries without assuming STL layouts are portable.

- **FEAT-026** — Select containers by the required ownership, order, uniqueness, access/mutation patterns, live-count distribution, proven capacity bounds, handle stability, resource limits and failure contract. For material decisions document alternatives and tradeoffs using docs/agent/containers/README.md. Do not mechanically replace containers or invent bounds from typical counts (CST-001–005).
- **FEAT-027** — For sequence containers distinguish live size from capacity, contiguous from segmented/node storage, and element transfer from owner transfer. Account for position-specific invalidation, allocator/lifetime constraints and actual traversal/mutation cost; choose array, vector, deque, list or forward_list only when the required semantics justify them.
- **FEAT-028** — Actively evaluate std::inplace_vector for variable live count with a proven, affordable fixed maximum and valuable elimination of element-buffer allocation. Compare reserved/reused vector and array where appropriate. Define full-capacity behavior; never silently truncate or index unused capacity. Probe the actual API revision; unchecked insertion MUST have a local capacity proof and measured justification. Verify occupancy, owner footprint, element construction, exception and move/swap costs.
- **FEAT-029** — Ordered and unordered associative selection MUST preserve comparator/hash equivalence, uniqueness/multiplicity, ordering, lookup semantics and handle contracts. Never use insertion-producing operator[] for read-only membership. Evaluate collision worst cases, rehash, load factor, key cost and deterministic output requirements.
- **FEAT-030** — Evaluate C++23 flat associative containers for compact read-heavy ordered workloads and bulk construction; account for shifts, proxy references, underlying-container invalidation and key/value consistency. Prove sorted-tag preconditions and probe exact features. Do not assume node-like stability or use a fallback as evidence of native support.
- **FEAT-031** — Use stack, queue and priority_queue when their restricted access discipline matches the domain. Verify nonempty preconditions, underlying growth and complexity, priority comparator/ties and boundedness/backpressure where required; standard adaptors do not establish thread safety or real-time behavior.
- **FEAT-032** — Distinguish owning storage from span, mdspan and string_view borrowing. Prove live extent, owner lifetime, mapping/stride and arithmetic. Treat vector<bool> as proxy bit storage, bitset as fixed bits, and strings as encoding-aware character sequences; do not assume contiguous bools, NUL-terminated views or portable raw representation.
- **FEAT-033** — Allocator-aware containers and PMR MUST respect resource lifetime, propagation, equality and failure contracts. Justify allocation strategy using actual workloads; no assumption that an arena eliminates all allocations or a synchronized resource makes a container thread-safe. For performance-sensitive container changes compare realistic optimized baselines, memory/occupancy, allocation count and latency where applicable; unsupported features remain NOT VERIFIED.

- **FEAT-034** — Select scalar types by domain, representable range, precision, units, conversion and interface contracts. Prefer ordinary arithmetic types for ordinary computation, strong domain types for distinct quantities, and exact-width types for explicit representation requirements. MUST NOT mechanically replace fundamental types with fixed-width aliases or use unsigned merely to prohibit negative values.
- **FEAT-035** — Distinguish exact-width, minimum-width, fastest-minimum-width, maximum-width, size, difference and pointer-capable integers. MUST verify optional aliases, actual limits, integral promotions, mixed-sign comparisons and intermediate ranges; do not assume a native width, `CHAR_BIT == 8`, or a speedup from `*_fastN_t`.
- **FEAT-036** — Select floating-point types by required range, error budget, accumulation precision, hardware and library support. C++23 extended floating-point aliases MUST be individually capability-probed; do not assume they are synonyms for fundamental floating-point types, or that low precision increases speed. Preserve NaN, infinity, rounding and subnormal behavior when required.
- **FEAT-037** — Validate conversions and arithmetic before unsafe operations; specify reject, saturate, modulo or exact/widened behavior explicitly. Use checked operations, `std::in_range`, `std::cmp_*` and saturation facilities only within their actual domains and verified revision. Exact monetary or decimal contracts MUST NOT silently use binary floating-point.
- **FEAT-038** — Treat bytes, character encodings, object sizes, signed differences, alignment, nulls and RTTI according to their distinct contracts. Preserve ABI and serialization boundaries explicitly; width alone establishes neither byte order, layout, alignment, lifetime nor pointer provenance.
- **FEAT-039** — Native versus fallback support MUST be separately verified for the actual compiler, standard library, architecture and language revision. Numeric performance changes require equivalent accuracy, representative workload and target-specific measurements; unsupported C++26/29 draft APIs and vendor extensions MUST NOT be presented as portable standard facilities.

Read `docs/agent/TYPE_SELECTION.md` for FEAT-034–039 and applicable safety, data-modeling and performance guides.
Read `docs/agent/containers/README.md` and the applicable family guide for
FEAT-026–033. Read `docs/agent/containers/HIVE.md` and `docs/agent/RESOURCE_EMBEDDING.md`
for FEAT-018–FEAT-020; read `docs/agent/ADVANCED_ENGINEERING.md` for FEAT-021–025.

See `docs/agent/LANGUAGE_AND_SYSTEM_BOUNDARIES.md` for FEAT-012–FEAT-017
and the related module and attribute rules.

---

## 11C. Core Guidelines And Performance Engineering

The C++ Core Guidelines are an engineering authority, not an ISO language
specification. Apply relevant guidance to every C++ design, implementation,
refactor and review; do not mechanically apply every rule to every file.

- **CORE-001** — For every C++ task, MUST use the applicability map in
  `docs/agent/CORE_GUIDELINES.md` and consult relevant upstream rules and
  routed guides. Assess the changed surface for applicable rules, not just
  syntax. Preserve repository policy, actual language/toolchain semantics,
  external ABI contracts, and documented human-approved exceptions.
- **CORE-002** — When guidance is inapplicable, conflicting, incomplete or
  superseded by newer language facilities, MUST resolve the specific issue
  against the local contract and authoritative language/library semantics.
  Record material deviations, rule IDs, rationale, risk and verification.
  Do not claim blanket compliance or introduce GSL/dependencies automatically.
- **CORE-003** — Review MUST use available compiler diagnostics, relevant
  static analysis (including applicable `cppcoreguidelines-*` checks where
  supported), tests and sanitizer evidence proportional to risk. Tool coverage
  is partial; do not silence findings indiscriminately or claim proof of safety.

- **PERF-001** — Every C++ change MUST consider algorithmic time/space
  complexity, expected input sizes, copies, allocations, ownership,
  data access and I/O/synchronization costs relevant to the change.
  Prefer clear, efficient defaults and designs that permit later optimization.
- **PERF-002** — Optimize a demonstrated bottleneck or explicit performance
  requirement, not speculative micro-optimizations. Establish a baseline,
  relevant workload and measurable target before intrusive optimization.
- **PERF-003** — Performance claims MUST have reproducible measurements on
  relevant optimized builds with comparable settings, inputs and environments.
  Report actual metrics, variability, costs and limitations; otherwise label
  the claim `NOT VERIFIED`. Complexity reasoning is not a measured speedup.
- **PERF-004** — Choose algorithms and containers by required semantics,
  complexity, access patterns, data size, invalidation and memory costs.
  Avoid redundant traversals, copies, allocations and indirections when
  eliminating them preserves semantics and clarity; do not assume one
  container, reference, move or emplacement strategy is universally faster.
- **PERF-005** — Prefer useful type information and compile-time work where
  semantics permit; consider compile time, binary size and portability.
  Keep hot data compact and access predictable when justified. Do not alter
  ABI/layout, aliasing, alignment or object lifetime for speculative speed.
- **PERF-006** — Critical paths MUST respect established latency, memory,
  allocation and blocking budgets (CST-001–006, CST-012–013). Do not invent
  product ceilings to satisfy a resource budget. Consider batching, bounded queues,
  contention, false sharing, context switches and cancellation where relevant;
  avoid allocation or blocking on paths that explicitly prohibit them.
- **PERF-007** — Intrusive optimization (SIMD, custom allocators, pooling,
  lock-free code, branch hints, forced inlining, LTO/PGO, ISA or math flags)
  requires workload evidence, verified support, correctness and portability
  review, and a justified fallback or target restriction. Never weaken
  validation, synchronization, numerical contracts or safety to gain speed.
- **PERF-008** — Optimization changes MUST preserve observable behavior,
  verify relevant boundary/failure cases and compare before/after results.
  Add a reproducible regression workload when practical; use stable budgets
  and avoid flaky timing assertions in ordinary unit tests.

### Extreme Performance Engineering

Performance is an architectural concern, not an excuse to violate correctness.
For performance-sensitive work, agents MUST assess applicable rules below;
techniques are conditional on the workload, not mandatory implementations.

- **PERF-009** — Data-oriented architecture: Evaluate AoS, SoA, AoSoA, hot/cold splitting and dense or indexed storage according to actual access patterns. Require workload evidence before specializing. Preserve ownership, alignment, ABI and maintainability.
- **PERF-010** — Minimum work: Eliminate redundant work before tuning instructions: repeated parsing, sorting, traversal, recomputation and avoidable materialization. Consider incremental updates, lazy evaluation, caching and early exits.
- **PERF-011** — Algorithm and representation: Compare asymptotic, amortized and worst-case cost and actual input distributions before choosing algorithms or containers.
- **PERF-012** — Cache and data movement: Minimize unnecessary traffic, pointer chasing and working-set size; consider traversal order, tiling, fusion, reuse and hot/cold splitting.
- **PERF-013** — Allocation architecture: Evaluate allocation frequency, size distribution, lifetime, fragmentation, contiguous storage and allocator choice; consider reserve, small buffers, pools, slabs, arenas, bump allocation and standard polymorphic memory resources.
- **PERF-014** — Compile-time specialization: Move suitable invariant computation and type-based decisions to compile time; consider constexpr, consteval, constrained templates and if constexpr.
- **PERF-015** — Zero-overhead abstractions: Evaluate dispatch, indirection, allocation and temporary objects in critical paths; prefer abstractions that permit useful optimization without weakening contracts.
- **PERF-016** — Zero-copy pipelines: Avoid unnecessary copies using explicit ownership transfer, borrowing, views, copy elision, scatter/gather and shared buffers when valid.
- **PERF-017** — Hot-path prioritization: Use measured execution frequency and cost to prioritize critical paths and distinguish local improvements from end-to-end impact.
- **PERF-018** — Vectorization: Start with correct portable code, then optimize and check auto-vectorization, then supported standard SIMD, then justified intrinsics. Assembly requires demonstrated necessity (FEAT-017).
- **PERF-019** — Microarchitecture: Evaluate branch prediction, dependency chains, instruction-level and memory-level parallelism, loop transformations and execution resource pressure.
- **PERF-020** — Concurrency and coherence: Design around ownership, bounded parallelism, contention and cache coherence; consider sharding, batching, work stealing, SPSC/MPSC queues and false sharing.
- **PERF-021** — Hardware and topology: Evaluate ISA, cache geometry, heterogeneous cores, SMT, NUMA placement, affinity and memory topology for actual deployment targets.
- **PERF-022** — Compiler and binary optimization: Compare supported optimization levels, target tuning, LTO/ThinLTO, representative PGO and post-link optimization such as BOLT on supported targets.
- **PERF-023** — Performance counters: Use appropriate profiling and PMU evidence for substantial CPU-bound optimization when available; distinguish frontend, backend, memory, synchronization and I/O limits.
- **PERF-024** — Regression budgets: Define workload-specific performance budgets and regression gates for critical paths; preserve latency, throughput, memory, allocation and other relevant metrics.
- **PERF-025** — Safety and correctness: Never trade defined behavior, lifetime, bounds, synchronization, security checks or required numerical semantics for performance.
- **PERF-026** — Hardware ceilings: For critical kernels estimate applicable empirical or theoretical ceilings and identify distance to the bottleneck limit; do not claim universal optimality.
- **PERF-027** — Scientific benchmarking: Verify correctness and semantic equivalence
  first. Compare representative release-mode baseline and candidate builds.
  Record revisions, commands, compiler, library, flags, hardware, workload,
  warm-up policy, repetitions, variance, samples and regression criteria.
  Prevent dead-code elimination. Report relevant allocations, latency and
  throughput. Smaller types, shorter source, SIMD, custom allocators, branch
  removal, alignment or compiler-specific tuning alone prove no speedup.
- **PERF-028** — Kernel and asynchronous I/O: Evaluate syscall batching, event-driven I/O, scatter/gather, memory mapping, network round trips, OS scheduling and specialized kernel interfaces when relevant.
- **PERF-029** — GPU and heterogeneous compute: Consider accelerators only when workload parallelism and data reuse justify offload; account for transfers, synchronization, dispatch and device memory.
- **PERF-030** — Energy efficiency: Evaluate energy per unit of useful work, power and thermal limits where product requirements or workload warrant it.
- **PERF-031** — Startup and binary footprint: Evaluate initialization, loading, dependency cost, code layout and instruction-cache pressure where startup or footprint matters.
- **PERF-032** — Real-time and tail latency: Honor explicit real-time deadlines and jitter/tail budgets; distinguish hard guarantees from statistical observations.
- **PERF-033** — Serialization and numerical contracts: Evaluate compact representations, parsing, serialization, precision and numerical stability as part of the complete data pipeline.
- **PERF-034** — Dependency and build cost: Audit dependencies, compilation scalability and link-time/resource costs where relevant; avoid unnecessary libraries, instantiation and rebuild work.
- **PERF-035** — Continuous optimization and portability: For explicit performance work iterate baseline, profile, hypothesis, scoped change, correctness verification and comparable measurements until the target is met, gains saturate or a stated resource/verification constraint is reached.

- **PERF-036** — For measured data-parallel hot paths prefer optimized scalar source/auto-vectorization before explicit C++26 SIMD. Use current std::simd API; require advertised feature macro and exact compile/link and runtime probes, never fake conformance. Explicit preview experiments stay opt-in, scoped and reported.
- **PERF-037** — Keep target-dependent SIMD types and instructions behind stable
  module or platform boundaries. Never infer ISA availability solely from
  an OS or architecture name. Verify CPU features and OS support on each
  target, including x86-64 and ARM64 where applicable. Compile variants
  separately when required. Dispatch safely, retain the scalar fallback and
  test deployment ISA and ABI. Native vector width is not runtime dispatch.
- **PERF-038** — Prove live extents, overlap contract, element/over-alignment, tail and inactive-lane behavior. Choose AoS/SoA/AoSoA and cache strategy from observed access patterns; no unsafe reinterpretation or speculative alignment assumptions.
- **PERF-039** — Preserve integer overflow/shift and floating-point semantics, masking, reduction order/identity, conversions, NaN and signed zero as required by the domain. Validate gather/scatter indices and write conflicts; never weaken security, financial or reproducibility contracts.
- **PERF-040** — Compare scalar baseline, normal optimized source and explicit SIMD under equivalent conditions; verify each against a correctness oracle including tails, misalignment, exact aliasing where permitted and edge values. Record target, flags, raw/summarized samples and limits; unsupported or failing operations remain NOT VERIFIED.
- **PERF-041** — Internal performance instrumentation MUST be configurable,
  low-overhead, independently testable and safe under concurrent use.
  Document units, scope, aggregation, reset, overflow and sampling behavior.
  Distinguish cumulative counters, gauges, high-water marks, histograms and
  durations. Bound storage and cardinality. Avoid unconditional expensive
  work on hot paths. Verify disabled cost and enabled overhead (PRD-001).

For SIMD, data layout, CPU dispatch and vectorization, read
`docs/agent/performance/SIMD.md` and the relevant linked specialized guides.

Read `docs/agent/PERFORMANCE.md` for performance-sensitive work, explicit
optimization or regression investigation. Ordinary changes apply the
lightweight PERF-001 review without requiring a benchmark for every edit.

---
