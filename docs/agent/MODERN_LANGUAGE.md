# Modern Language Feature Adoption

Canonical: FEAT-007–FEAT-010, FEAT-001, FEAT-006, MDL-001–MDL-008.
Reviewed 2026-12-10. C++20 and C++23 are published editions; C++26 is
a revised DIS candidate. An edition label is not compiler support.
See [compatibility and migration](COMPATIBILITY_AND_MIGRATION.md) for
removed/deprecated/changed facilities. The following preferences are
engineering policy, not claims that older valid syntax is ISO-deprecated.

## FEAT-007 / FEAT-009 — Types, Declarations And Boundaries

| Facility and reference | Edition | Prefer when / guard |
|---|---|---|
| [Classes](https://cppreference.com/cpp/language/classes) | All; C++20+ updates | Rule of Zero, explicit ownership and checked construction for invariants; prefer aggregates for transparent records, final only when derivation is forbidden; do not add inheritance or virtual dispatch without a contract. |
| [Aggregate initialization](https://cppreference.com/cpp/language/aggregate_initialization) | C++20 designated initialization and parenthesized aggregate initialization | Prefer braces and designators in declaration order for nontrivial records. Parenthesized initialization permits narrowing and has different temporary reference lifetime; do not assume equivalence. A user-declared constructor, even defaulted, prevents aggregate status in C++20+. See MDL-001/002. |
| [Using enum](https://cppreference.com/cpp/language/enum#Using-enum-declaration) | C++20 | Import enumerators only in a narrow scope when the enum is obvious, e.g. a local exhaustive switch. Existing NAM-003/SYN-004 scoped enums and qualified case-label policy takes precedence; do not import ambiguous enumerators or pollute exported namespaces. |
| [Using declaration](https://cppreference.com/cpp/language/using_declaration) | Existing; C++20 enum support | Introduce a selected name or base overload/constructor deliberately; do not confuse using-declarations with aliases or using namespace. Verify hiding, overload resolution, inherited constructor initialization and access. |
| [Attributes](https://cppreference.com/cpp/language/attributes) | C++11 onward | Use valid placement and semantics (ATTR-001–014); nodiscard, deprecated, likely/unlikely, no_unique_address, assume, indeterminate only when justified. Check __has_cpp_attribute and version; do not treat hints as validation. |
| [Translation-unit-local entities](https://cppreference.com/cpp/language/tu_local) | C++20 rules | Keep internal linkage helpers in implementation units; avoid exposing a TU-local type or entity through a non-local declaration. Exposure is deprecated outside importable units and ill-formed in importable module units, subject to standard exceptions. Read basic.link for exact exposure rules; not all internal references are exposures. |
| [Variable templates](https://cppreference.com/cpp/language/variable_template) | C++14; C++17 inline variables | Prefer named inline constexpr variable templates or standard _v traits for typed constants; concepts for constraints. Avoid duplicate trait wrappers, runtime global state and TU-local dependencies in exported definitions. |
| [Exception specifications](https://cppreference.com/cpp/language/except_spec) | Dynamic type lists removed C++17; throw() removed C++20 | Use noexcept or conditional noexcept only if true. A potentially throwing function need not have an explicit specification. Do not replace throw(T) with noexcept; termination and old unexpected-handler semantics differ. |

Example (C++20, function-local using-enum; keep qualified case labels under
the repository naming policy):

```cpp
enum class Mode { Read, Write };

constexpr Mode defaultMode() noexcept
{
    using enum Mode;
    return Read;
}

template <typename T>
inline constexpr auto elementBytes = sizeof(T);

static_assert(elementBytes<int> == sizeof(int));
```

## FEAT-008 — Constraints, Values, Ranges And Constant Evaluation

| Facility and reference | Edition | Prefer when / guard |
|---|---|---|
| [requires expression](https://cppreference.com/cpp/language/requires) and requires-clause | C++20 | Express well-formed operations and type relations at the template boundary. A requires expression tests validity, not runtime data; distinguish simple, type, compound and nested requirements. Avoid overly broad constraints and accidental hard errors outside dependent context. |
| [Concepts library](https://cppreference.com/cpp/concepts) | C++20 | Use standard concepts before inventing local ones; replace enable_if/tag-dispatch scaffolding when equivalent. Check semantic requirements (e.g. equality preservation) separately from syntax, overload subsumption and negative substitution. |
| [Ranges](https://cppreference.com/cpp/ranges) | C++20; expanded C++23/26 | Prefer range algorithms, projections and views when clearer; materialize via ranges::to (C++23) when ownership is needed. Views may be lazy/non-owning, single pass or invalidated; no automatic lifetime extension, speed or parallelism. |
| [consteval](https://cppreference.com/cpp/language/consteval) | C++20 | Require immediate evaluation for static metadata construction and validation; cannot accept general runtime data. Check immediate-function propagation and address restrictions. |
| [constexpr](https://cppreference.com/cpp/language/constexpr) | C++11; substantially extended C++20/23/26 | Mark eligible computations when compile-time evaluation is useful; a constexpr function can run at runtime. Verify real constant expressions, lifetime and operations on actual compiler/STL. |
| [constinit](https://cppreference.com/cpp/language/constinit) | C++20 | Enforce static initialization of static/thread storage without requiring immutability. It does not imply constexpr, atomicity, or thread safety. Prefer constexpr for immutable constant values. |
| [Coroutines](https://cppreference.com/cpp/language/coroutines) | C++20; generator C++23 | Use a suitable task/generator for suspended or lazy work; establish frame ownership, cancellation, executor lifetime, reference safety, exception propagation and destruction. Not every async operation needs a coroutine; no implicit thread scheduling. |
| [Default comparisons](https://cppreference.com/cpp/language/default_comparisons) | C++20 | Default == and/or <=> for structural value semantics only when all subobjects and declaration order match intended equality/order. Floating-point may be partially ordered; identities, caches and transient fields may need custom comparisons. |
| [Structured binding](https://cppreference.com/cpp/language/structured_binding) | C++17; C++20 capture and C++26 extensions | Prefer named components for pair/tuple/record access when useful; choose auto versus auto&/const auto&/auto&& deliberately. C++26 packs, attributes, condition declarations and constexpr bindings need individual support probes; not all objects are decomposable. |

Executable baseline: [tests/modern_language_tests.cpp](../../tests/modern_language_tests.cpp).
The fixture checks constrained substitution, compile-time metadata, defaulted
comparison, structured binding reference semantics and a range projection.

```cpp
template <typename T>
concept Sized = requires(const T& value) {
    { value.size() } -> std::same_as<std::size_t>;
};

template <Sized T>
constexpr std::size_t count(const T& value) noexcept(noexcept(value.size()))
{
    return value.size();
}
```

The exact size result prevents an additional potentially throwing conversion.
For a broader convertible_to constraint, the noexcept predicate must cover
that conversion too.

## FEAT-010 — C++26 Compile-Time Metaprogramming (Draft)

Use only after checking the selected target and toolchain, not merely its
C++26 mode. Do not force reflection on fixed hand-written schemas or expose
unstable generated implementation details across public ABI boundaries.

| Facility and reference | Prefer when | Guard / portable alternative |
|---|---|---|
| [Reflection operator](https://cppreference.com/cpp/language/operator_reflection) (^^, std::meta::info, <meta>) | Querying supported compile-time program structure removes duplicated metadata | Verify __cpp_impl_reflection / __cpp_lib_reflection or the currently documented feature macros and <meta> probe; use explicit constexpr tables or traits when not supported. Reflection is not runtime introspection or validation. |
| [Splice specifiers](https://cppreference.com/cpp/language/splice_specifiers) | Use reflected entities in types/expressions where splicing is permitted | Verify grammar, context, access and generated entity visibility; prefer ordinary declarations where clearer. |
| [template for expansion](https://cppreference.com/cpp/language/template_for) | Heterogeneous/compile-time expansion needs per-element instantiation | Probe __cpp_expansion_statements and the required form; use fold expressions, std::apply, index_sequence or normal range loops where appropriate. Not a runtime-loop optimization by itself. |
| [Pack indexing](https://cppreference.com/cpp/language/pack_indexing) | Access a compile-time indexed type or expression pack without recursive templates | Probe __cpp_pack_indexing, require valid index and nonempty pack; fallback to tuple_element_t/get or a bounded helper. Preserve forwarding/value categories. |
| [contract_assert](https://cppreference.com/cpp/language/contract_assert) | Programmer invariants in explicitly approved experiments while standardization remains unsettled | FEAT-006 and SAFE-010; no predicate side effects, always-on validation for external input; probe selected evaluation policy and revised always-enforced option. |

Illustrative C++26 syntax, **not verified by the baseline test**:

```cpp
template <std::size_t Index, typename... Types>
    requires (Index < sizeof...(Types))
using At = Types...[Index];

// Reflection/splicing requires the actual <meta> implementation.
constexpr auto reflected = ^^int;
using Integer = [:reflected:];
```

Do not copy these into portable production code without a feature probe.
Use the exact spelling and macro values in the target revision and library.

## FEAT-009 — Preprocessing And Diagnostics

- [Preprocessor](https://cppreference.com/cpp/preprocessor): keep macros at
  conditional compilation, platform/ABI, include/import or external integration
  boundaries. Prefer constexpr constants, templates, inline functions, modules,
  concepts, if constexpr and if consteval over macro business logic.
- Use __has_include, __has_cpp_attribute, <version> and relevant __cpp_* /
  __cpp_lib_* macros plus compile/link probes. Never redefine reserved names
  or standard keywords. C++20 __VA_OPT__ handles optional variadic tokens;
  prefer it to nonportable comma-swallow extensions at required macro boundaries.
- C++23 #elifdef/#elifndef simplify real preprocessor branches; use portable
  #elif defined(...) where older preprocessors are supported.
- [Diagnostic directives](https://cppreference.com/cpp/preprocessor/error):
  use #error when an unsupported configuration must fail translation;
  C++23 #warning for intentional, actionable nonfatal configuration diagnostics.
  Prefer static_assert for type/value invariants and CMake configure diagnostics
  for missing dependencies. Neither #error nor #warning is runtime error handling.
- C++26 #embed may suit explicit binary resource inclusion if supported;
  validate resource path, size and build dependencies, and retain a verified
  generator/resource fallback where needed.

```cpp
#if !defined(__cpp_concepts) || __cpp_concepts < 201907L
#error "This component requires C++20 concepts."
#endif
```

Do not add this guard to every file; a configure-time compile probe for an
entire target is usually sufficient.

## Related declaration and system facilities

Apply [LANGUAGE_AND_SYSTEM_BOUNDARIES.md](LANGUAGE_AND_SYSTEM_BOUNDARIES.md)
for conflicting declarations, module ownership, deleted functions,
deprecation, literal encoding, I/O, chrono, stacktrace and asm
(MOD-013–MOD-014, FEAT-012–FEAT-017).

## Review and verification

1. Identify actual semantics and selected standard; consult exact cppreference
   pages above and the current WG21 paper/draft for new or changed facilities.
2. Record feature-test macro, compiler/STL versions and real probe results for
   new features. A macro alone is not evidence of all defect reports or ABI.
3. Add positive and negative tests for constraints, values, lifetime, ordering
   and relevant fallback. Preserve the selected target standard.
4. Do not claim support from illustrative examples; run the affected target.
5. See [compiler support](https://cppreference.com/cpp/compiler_support),
   [feature-test macros](https://cppreference.com/cpp/feature_test),
   [WG21 papers](https://wg21.link/) and [feature guide](CPP20_26_FEATURES.md).
