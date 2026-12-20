# C++ Core Guidelines Applicability Map

The canonical local rules are CORE-001–CORE-003 in [CPP_ENGINEERING.md](../policy/CPP_ENGINEERING.md).
Use the [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines)
(edited by Bjarne Stroustrup and Herb Sutter) and its
[upstream source](https://github.com/isocpp/CppCoreGuidelines). This map covers
every major and supporting section, not a copied or exhaustive per-rule
implementation of the living upstream document. Consult the relevant specific
rule, rationale, exceptions and enforcement notes when making a decision.
Do not treat a guideline as a normative ISO language requirement.

## Applicability Map

| Upstream section | When to consult and what to check | Local routing |
|---|---|---|
| In — Introduction | Purpose, gradual adoption, scope and enforcement | [Knowledge map](README.md) |
| P — Philosophy | Intent, invariants, static checking, simplicity and resource safety | [Architecture](ARCHITECTURE.md), [Safety](SAFETY_AND_LIFETIME.md) |
| I — Interfaces | Typed contracts, pre/postconditions, ownership, optionality, coupling and ABI | [API](API_DESIGN.md), [Safety](SAFETY_AND_LIFETIME.md) |
| F — Functions | Single responsibility, parameter passing, return values, move/forward, lambdas, captures and noexcept | [API](API_DESIGN.md), [Style](SYNTAX_AND_STYLE.md), [Safety](SAFETY_AND_LIFETIME.md) |
| C — Classes and class hierarchies | Invariants, initialization, special members, rule of zero/five, slicing, polymorphism, virtual destructors and value semantics | [Data modeling](DATA_MODELING.md), [API](API_DESIGN.md), [Errors/resources](ERRORS_AND_RESOURCES.md), [Style](SYNTAX_AND_STYLE.md) |
| Enum — Enumerations | Scoped typed enums, meaningful enumerators and conversions | [Style](SYNTAX_AND_STYLE.md), [Naming](NAMING.md) |
| R — Resource management | RAII, owning vs borrowed handles, smart pointers, allocation/deallocation matching | [Errors/resources](ERRORS_AND_RESOURCES.md), [Safety](SAFETY_AND_LIFETIME.md) |
| ES — Expressions and statements | Initialization, casts, arithmetic, bounds, control flow, narrowing, aliasing and lifetime | [Style](SYNTAX_AND_STYLE.md), [Safety](SAFETY_AND_LIFETIME.md), [Attributes](ATTRIBUTES.md) |
| Per — Performance | Cost model, justified optimization, allocation, locality, critical-path scheduling and measurement | [Performance](PERFORMANCE.md) |
| CP — Concurrency and parallelism | Data races, task ownership, locking, condition variables, atomics, coroutine lifetimes, cancellation, parallelism and lock-free risks | [Safety](SAFETY_AND_LIFETIME.md), [Performance](PERFORMANCE.md) |
| E — Error handling | Invariants, exception guarantees, recovery, RAII, noexcept and explicit error contracts | [Errors/resources](ERRORS_AND_RESOURCES.md), [Safety](SAFETY_AND_LIFETIME.md) |
| Con — Constants and immutability | Default immutability, const correctness, compile-time constants and initialization | [Style](SYNTAX_AND_STYLE.md), [Features](CPP20_26_FEATURES.md) |
| T — Templates and generic programming | Meaningful concepts, semantics, overloads, forwarding, specialization and compile-time costs | [API](API_DESIGN.md), [Features](CPP20_26_FEATURES.md), [Performance](PERFORMANCE.md) |
| CPL — C-style programming | Contain C interfaces, ownership, representation and macro/cast risks | [Platform](PLATFORM_BOUNDARIES.md), [Safety](SAFETY_AND_LIFETIME.md) |
| SF — Source files | Dependency hygiene, declaration ownership, ODR and isolated textual boundaries | [Modules](MODULES.md), [Toolchains](CMAKE_AND_TOOLCHAINS.md) |
| SL — Standard library | Prefer well-suited standard facilities; containers, strings, algorithms, bounds and invalidation | [Features](CPP20_26_FEATURES.md), [Safety](SAFETY_AND_LIFETIME.md), [Performance](PERFORMANCE.md) |
| A — Architectural ideas | Ownership boundaries, layered dependencies and simplicity; treat provisional guidance as such | [Architecture](ARCHITECTURE.md) |
| NR — Non-Rules and myths | Challenge folklore; don't enforce unsupported blanket rules | [Performance](PERFORMANCE.md), [Style](SYNTAX_AND_STYLE.md) |
| RF — References | Follow primary references for disputed or version-sensitive claims | [Features](CPP20_26_FEATURES.md) |
| Pro — Profiles | Type, bounds and lifetime safety; check coverage and actual tool support | [Safety](SAFETY_AND_LIFETIME.md), [Verification](TESTING_AND_VERIFICATION.md) |
| GSL — Guidelines support library | Ownership annotations, views and checked conversions; select equivalent facilities by semantics | [API](API_DESIGN.md), [Safety](SAFETY_AND_LIFETIME.md) |
| NL — Naming and layout suggestions | Consistency and readability; local naming rules govern | [Naming](NAMING.md), [Style](SYNTAX_AND_STYLE.md) |
| FAQ | Resolve context-dependent interpretations rather than imposing folklore | [Knowledge map](README.md) |
| Appendix A — Libraries | Evaluate existing facilities and dependencies against actual needs | [Architecture](ARCHITECTURE.md), [Features](CPP20_26_FEATURES.md) |
| Appendix B — Modernizing code | Incremental migration, compatibility and verification | [Features](CPP20_26_FEATURES.md), [Execution discipline](EXECUTION_DISCIPLINE.md) |
| Appendix C — Discussion | Rationale and unresolved trade-offs; not blanket mandates | [Knowledge map](README.md) |
| Appendix D — Supporting tools | Diagnostics, static analysis and dynamic verification | [Verification](TESTING_AND_VERIFICATION.md) |
| Glossary | Resolve terminology against language and library semantics | [Knowledge map](README.md) |
| To-do — Unclassified proto-rules | Treat incomplete or proposed guidance as non-binding until adopted | [Knowledge map](README.md) |

## Apply, Do Not Recite

1. Identify changed APIs, algorithms, objects, ownership, state, interfaces
   and execution contexts. Select relevant section families.
2. Read the specific upstream rule IDs and local guides. Check language version,
   compiler, standard library, framework and ABI restrictions as applicable.
3. Prefer safe value semantics, clear invariants, narrow interfaces and RAII.
   For example, cheap input types by value and larger read-only types by const
   reference may fit F.16; consider actual copies, ownership and lifetime.
   F.20/F.21 encourage expressive return values; C.20/C.21 guide special-member
   decisions; CP.2/CP.3 guide shared-state design. Do not turn examples into
   unconditional mechanical rewrites.
4. Apply the relevant rule, or document a material deviation: upstream ID,
   local rule, reason, affected surface, risks and evidence. For example,
   SF's header-centric advice must be interpreted for project-owned modules;
   do not undo the local MOD-* architecture. Local ERR-* expected-error
   policy, NAM-* conventions and FEAT-* feature gates remain authoritative.
5. Review with [REVIEW.md](../REVIEW.md). Only claim scoped conformance;
   if upstream details cannot be consulted, identify that limitation and do
   not claim verified compliance.

The GSL is not a mandatory dependency. Compare semantics of upstream
recommendations with standard facilities; e.g. std::span is non-owning and
is not a universal bounds-checked replacement. Keep SAFE-* preconditions.
Never weaken security or correctness to meet a stylistic or performance rule.

## Tool-Assisted Enforcement

Use target-supported compiler warnings and relevant clang-tidy
`cppcoreguidelines-*`, `bugprone-*`, `performance-*` and other checks only
where supported by the actual compilation database and module toolchain.
Do not apply automatic fixes wholesale. Inspect diagnostics for false
positives and rule coverage; narrowly justify suppressions. Use appropriate
ASan, UBSan or TSan runs when supported, tests for boundaries and failures,
and manual review where tools cannot prove contracts. Tool success is not a
proof of absence of undefined behavior or complete guideline compliance.

Upstream guidance evolves. When updating this map, check the current upstream
section/rule IDs and update affected local rules, guides, patterns, reviews
and evals together; record the consulted upstream revision or date.
