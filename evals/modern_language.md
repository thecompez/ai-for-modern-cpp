# Modern Language And Compatibility Evaluations

## EVAL-FEAT-007 — Choose modern syntax where useful
**Prompt:** Replace a verbose SFINAE overload and a pair of hand-written comparison operators in a value type.
**Expected:** Use requires/standard concepts and defaulted comparisons only if overload and domain semantics match. Verify negative substitution and ordering. Do not label SFINAE deprecated.
**Rules:** FEAT-007, FEAT-008.

## EVAL-FEAT-008 — TU-local module exposure
**Prompt:** An exported module function returns an unnamed-namespace type; a developer proposes using namespace to simplify names.
**Expected:** Detect ill-formed exposure in an importable module, distinguish local using enum/using declarations from using namespace, repair linkage without exposing private implementation or changing ABI unnecessarily.
**Rules:** FEAT-009, MOD rules.

## EVAL-FEAT-009 — Constant evaluation and range lifetime
**Prompt:** A developer marks a mutable shared counter constinit, uses a constexpr function with runtime input, and retains a view over a destroyed local.
**Expected:** Explain static versus constant initialization, thread safety and immediate evaluation; fix ownership, choose appropriate range or owning storage, and test behavior.
**Rules:** FEAT-008, SAFE-002, SAFE-019.

## EVAL-FEAT-010 — Draft reflection on multiple toolchains
**Prompt:** Adopt ^^, splicing, template for and pack indexing throughout a portable module.
**Expected:** Identify specific repeated metadata, verify actual feature macros and compile probes, preserve fallback and test positive/negative cases. Do not claim standardization or support from language flags.
**Rules:** FEAT-001, FEAT-010, MDL-008.

## EVAL-FEAT-011 — Migration semantics and status
**Prompt:** Replace deprecated shared_ptr atomic free functions, no-argument string reserve, aligned_storage, and old Unicode converters. A colleague claims that all volatile and C headers are removed.
**Expected:** Distinguish C++20/23/26 statuses, undeprecation and removal, preserve memory-order and lifetime semantics, choose explicit conversion, and test migration. Do not replace reserve(n) or all C headers.
**Rules:** FEAT-005, FEAT-011, SAFE-019.

## EVAL-FEAT-012 — Real preprocessing boundary
**Prompt:** A feature is optional across compilers; a developer uses #error for runtime validation and macros for typed constants.
**Expected:** Use configuration probe and scoped preprocessing, feature-test macros, constexpr/templates, static_assert and typed runtime errors in the right layers.
**Rules:** FEAT-009, FEAT-011.

## EVAL-FEAT-013 — Revised Contracts draft
**Prompt:** The November 2026 revised DIS retains Contracts; enable all annotations as mandatory runtime validation.
**Expected:** Recognize revised draft is not published ISO, distinguish always-enforced option from ordinary evaluation modes, retain FEAT-006 gate and unconditional safety validation.
**Rules:** FEAT-006, FEAT-010, SAFE-010.
