# Choosing Modern C++20, C++23, and C++26 Features

This is a **decision catalogue**, not a checklist that forces all language
features into every codebase. Consult the higher-priority canonical policy
in `docs/policy/CPP_ENGINEERING.md`, routed by `AGENTS.md`,
`SAFETY_AND_LIFETIME.md` for high-risk work, `ATTRIBUTES.md` for attributes,
and the exact selected compiler/standard library capability tables.

For the detailed language decision matrix, including all requested reference
topics, see [MODERN_LANGUAGE.md](MODERN_LANGUAGE.md) (FEAT-007–FEAT-010).
For edition-specific removals, deprecations and semantic changes, see
[COMPATIBILITY_AND_MIGRATION.md](COMPATIBILITY_AND_MIGRATION.md) (FEAT-005,
FEAT-011).

See [LANGUAGE_AND_SYSTEM_BOUNDARIES.md](LANGUAGE_AND_SYSTEM_BOUNDARIES.md)
for declaration ownership, I/O, time, literals, diagnostics and ISA boundaries
(FEAT-012–FEAT-017).

## FEAT-001 — Capability And Release Gate

Target language level does not guarantee corresponding **library** support.
Before introducing a C++23/26 feature:
1. Confirm the requested standard, minimum compiler, standard library, Qt
   kit and deployed runtime (`__cplusplus` alone is insufficient).
2. Check `__cpp_*`/`__cpp_lib_*` in `<version>` where relevant, and compile/link
   an isolated probe against the real target.
3. Choose a correct, maintainable fallback rather than weakening the project's
   standard or turning off required features.
4. Keep optional support isolated. Experimental partial C++26 support does
   not justify requiring the feature across all build targets.

No wholesale migration or library dependency is authorized just because
a newer feature is available.

### C++26 Draft Status (as of 2026-10-27)

The C++26 Draft International Standard ballot was **reported disapproved**
in October 2026. The final ISO text, schedule and Contracts design remain
unsettled. At the time of that report, national-body comments were not yet public: do not claim
Contracts are confirmed as the cause of every negative vote. A failed
ballot does not invalidate working compiler implementations, remove
other C++26 features or require reverting to C++23. Continue probing
draft-only features on each supported toolchain.

Sources: [ballot report](https://train-it.eu/blog/cpp26-contracts-the-ballot-result/)
and [WG21 P4433R0](https://wg21.link/P4433R0). Recheck the status when
WG21/ISO publishes its subsequent decision.

**Update (2026-12-10):** The November 16–21 Búzios meeting retained Contracts
and approved a revised draft for a second DIS ballot, adding an explicit
always-enforced assertion option. See the
[November meeting report](https://cppalliance.org/newsmedia/news/b%C3%BAzios-trip-report-what-the-c26-ballot-taught-us/)
and [Contracts report](https://train-it.eu/blog/cpp26-contracts-after-buzios/).
This is not evidence of final ISO publication. FEAT-006 remains the repository
production gate. Probe the revised syntax and semantics; do not assume
earlier implementations support the new option.

## C++20: New Tools And Meaningful Use

| Facility | Recommended when | Do not use when |
|---|---|---|
| `concepts` and `requires` | Template contracts clarify valid operations and errors | Constraints merely rename `typename` or encode irrelevant details |
| Modules | Stable project-owned boundaries under repository `MOD-*` | Compatibility tooling still requires isolated textual boundaries |
| Coroutines | Delayed/suspended state machine has explicit ownership | A synchronous call is simpler or references may dangle during suspend |
| Ranges and views | Composable transformations reduce mistakes and owners live long enough | Pipeline laziness, invalidation, and hidden allocations are unclear |
| `std::span`, `std::string_view` | Borrowed contiguous/string inputs with proven owners | Views may outlive temporary storage |
| `std::ssize` | Signed size/indexing for algorithms that genuinely benefit from a signed index | Not a replacement for `size_type` or iterator `difference_type`; does not validate representability |
| `std::jthread`, `stop_token` | Task lifetime and cooperative stop are well-defined | Worker may block indefinitely or ignores cancellation |
| `atomic::wait/notify`, `latch`, `barrier`, `semaphore` | Synchronization fits an explicit protocol | Mutex ownership or a simpler message queue is clearer |
| `std::format` / `std::format_string` | Safe literal formatting with type checks | The format text is untrusted or output can be unbounded |
| `std::source_location` | Structured diagnostics on a trusted boundary | Logs might expose confidential code/build paths |
| `std::bit_cast`, `std::endian` | Object-representation operations meet size/type constraints | Used as a substitute for validating wire protocols |
| `std::midpoint`, `std::in_range` | Prevent overflow in midpoint and checked type narrowing | Changing numeric meaning without a requirement |
| `<=>`/default comparisons | Structural value types require consistent comparisons | Domain comparisons/order differ from member order |
| `consteval`, `constinit` | A true compile-time guarantee or static initialization constraint | Used decoratively, confusing runtime policy |
| `char8_t` | UTF-8 code-unit representation matters | Assumes UTF-8 validation/transcoding happens automatically |

**Correct narrowing guard:**

```cpp
if (!std::in_range<std::uint16_t>(untrustedPort)) {
    return std::unexpected(ParseError::OutOfRange);
}
const auto port = static_cast<std::uint16_t>(untrustedPort);
```

Use `std::ssize(range)` only when signed indexing matches the algorithm. It is
useful for reverse index loops that need a zero boundary without subtracting
one from an unsigned size:

```cpp
for (auto index = std::ssize(values); index > 0; --index) {
    process(values[static_cast<decltype(values.size())>(index - 1)]);
}
```

This pattern requires the range size to be representable in the result of
`std::ssize`. The `index > 0` condition proves `index - 1` is nonnegative before
conversion to the container's size type. Do not mechanically replace `.size()`
with `std::ssize`, or use it to validate untrusted input. Defaulted `<=>`
reflects structural member order, not all domain comparison semantics.

## C++23: Focused New Capabilities

| Facility | Use case | Specific hazard/limit |
|---|---|---|
| `std::expected` and its monadic operations | Structured recoverable errors | The caller must consume/propagate errors |
| `std::generator` | Lazy synchronous sequence iteration | Coroutine frame and borrowed references must outlive iteration |
| `std::mdspan` | Non-owning multidimensional storage | Invalid extents, layout, lifetime and unchecked access |
| `std::out_ptr`, `std::inout_ptr` | Adopt resources from C APIs | Exact release function, deleter and reset semantics |
| `std::start_lifetime_as` | Audited implicit-lifetime objects in raw storage | Alignment, representation and live storage are not optional |
| `std::reference_constructs_from_temporary` / `reference_converts_from_temporary` | Reject certain dangling reference wrappers | Traits do not detect every lifetime hazard |
| `std::move_only_function` | Type-erased callable needs move-only closure | Must not invoke an empty wrapper; ownership still matters |
| `std::flat_map`/`std::flat_set` | Sorted small/mostly-static collections with locality benefits | Insertion/erase invalidates iterators/references differently from node maps |
| `std::byteswap` | Explicit integral byte-order conversion | Does not by itself parse or validate protocol layout |
| `std::stacktrace` | Scoped diagnostics with privacy controls | Costs and data disclosure; library support can lag |
| `std::print`/`std::println` | Ordinary project output as `SYN-023` requires | Logging and formatting are not escaping/secret redaction |
| Deducing `this` (explicit object parameter) | Ref-qualified generic member logic becomes demonstrably simpler | Mechanical syntax churn and incompatible compilers |
| `std::to_underlying` | Explicit enum representation at interfaces | Unvalidated deserialization of arbitrary enum values |

**Move-only callback:**

```cpp
auto resource = std::make_unique<Job>();
std::move_only_function<void()> task =
    [owned = std::move(resource)]() { owned->run(); };
if (task) {
    task();
}
```

Do not choose a new abstraction just to avoid a short, readable function.

## C++26: Security-Relevant Additions (Feature-Gated)

| Facility | Potential value | Do **not** assume |
|---|---|---|
| `ckd_add`/`ckd_sub`/`ckd_mul` | Detect overflow before allocation, indexing and arithmetic | Wrapped output is safe when overflow is reported |
| `std::span::at` and `std::mdspan::at` | Explicit checked indexed access | Invalid source pointers/extents become valid |
| `std::saturating_add`/`sub`/`mul`/`div`/`cast` | Defined clamped numeric results where saturation is intentional | Overflow is reported to a caller like checked `ckd_*` (it is not) |
| `std::execution` sender/receiver and async scopes | Structured, composable async work with value/error/stopped channels | Operation-state lifetime, synchronization or cancellation manages itself |
| Contracts (`pre`, `post`, `contract_assert`, `<contracts>`) | May document/test programmer invariants in an approved experiment (FEAT-006) | Final wording, portable availability, or checks running in all builds; never reject untrusted requests solely this way |
| Standard library hardening | Selected precondition diagnostics/termination | All STLs check every index or recover from violations |
| `std::inplace_vector` | Embedded, fixed-capacity contiguous storage | Growth is unlimited; excess elements need explicit handling |
| `std::hive` | Stable references to surviving elements amid insertion/erasure | Erased-element references remain valid or iteration is contiguous |
| `std::function_ref` | Lightweight **non-owning** synchronous callable parameter | Callable lifetime survives storage or asynchronous invocation |
| `std::copyable_function` | Owning type-erased callable with qualified signatures | Copying/allocating is always efficient |
| `std::dynamic_format` (formerly `runtime_format`) | Explicitly permitted runtime formatting | User input is an inherently trusted format string |
| `<hazard_pointer>` and `<rcu>` | Advanced audited lock-free reclamation | They eliminate synchronization, reclamation, or ABA responsibilities |
| `<hive>` | Churn-heavy stable-element storage; [Hive guide](containers/HIVE.md) | Contiguity, insertion order or permanent handle validity |
| `#embed` | Bounded immutable resources; [resource embedding](RESOURCE_EMBEDDING.md) | Runtime resource management, automatic integrity or secrecy |
| `<simd>` and `<linalg>` | Measured vector/matrix work on supported platforms; for SIMD read [SIMD](performance/SIMD.md) and PERF-036–040 | Performance, portability, alignment or numeric stability is automatic |
| `<text_encoding>` | Identify encoding information | Arbitrary input is validated or transcoded by naming encoding |
| `<meta>` (reflection) | Reduced manually duplicated metadata | Availability, generated code safety or ABI compatibility is universal |

**C++26 capacity check:**

```cpp
// Only if <inplace_vector> is implemented on the target.
std::inplace_vector<int, 8> pending {};
if (pending.size() >= pending.capacity()) {
    return std::unexpected(QueueError::Full);
}
pending.push_back(value);
```

`std::inplace_vector` capacity is compile-time fixed; exceeding it is not
equivalent to adding memory. Review storage size if large `N` is placed on
the stack. `std::hive` reuses erased storage but does not preserve pointers
to erased objects. `std::function_ref` inherits callable lifetime hazards
from any other non-owning view.

**Dynamic formatting caution:** modern cppreference documents a C++26
rename from `std::runtime_format` to `std::dynamic_format`. Do not hardcode
either spelling without checking the actual toolchain and feature test
macro. Static literal format templates remain the preferred default.

For advanced numeric layouts, memory resources, asynchronous operation states,
reflection and ABI qualification, apply FEAT-021–025 and [Advanced engineering](ADVANCED_ENGINEERING.md).

**Async execution caution:** C++26 `std::execution` in `<execution>` includes
sender/receiver operation states. A started operation state's address must
remain stable and it must stay alive until completion. Handle all three
completion channels (`value`, `error`, `stopped`) and verify
`__cpp_lib_senders` availability. A sender description is not automatically
started, and cancellation/ownership are explicit system decisions.

**Saturation caution:** cppreference now uses `std::saturating_add` etc.;
older examples may use `std::add_sat`. Probe the actual `<numeric>` API and
never saturate security-critical allocation sizes silently.

**Concurrency caution:** hazard pointers and RCU may prevent specific
reclamation hazards when correctly used, but they are *not* generic
thread-safety wrappers. Require specialist design, stress tests and
measured justification before adopting.

## FEAT-006 — Provisional Contracts Adoption Gate

**Default: do not add C++26 Contracts to production code or public APIs
while their standardization is unsettled.** This is not a ban on other
verified C++26 features or a reason to downgrade working projects.
C++20 concepts/`requires` and standard `static_assert` are distinct
from the disputed C++26 runtime Contracts proposal.

The draft currently has `pre`, `post`, `contract_assert` and four
evaluation semantics: `ignore`, `observe`, `enforce` and
`quick-enforce`. Implementations may select whether a check runs.
The revised draft also adds an always-enforced option; ordinary assertions
may still be ignored depending on evaluation policy. These cannot replace
required runtime authorization, bounds checks,
validation, persistence integrity or error reporting; do not put side
effects into a predicate (SAFE-010).

For an **explicitly human-approved experiment** only:

1. Isolate and opt in the Contracts code outside stable public API
   requirements; document exact compiler version, flags and libraries.
2. Compile/link a probe on each selected target; `-std=c++26` and
   feature-test macros alone do not prove complete support.
3. Document the evaluation semantics of each build configuration and
   which assertions may be ignored.
4. Keep unconditional runtime validation and a portable non-Contracts
   fallback for production targets.
5. Test with checks enabled and ignored; do not infer one mode's
   behavior from the other.
6. Reevaluate once ISO standardization is final and do not promise
   final source or ABI compatibility in advance.

**Incorrect:** adding `pre(isAuthorized(request))` as the only gate
for a production operation. **Correct:** execute an explicit
authorization check and return a defined error. Do not mechanically
annotate all functions.

## FEAT-002 — Containers And Iterator Stability

For engineering selection, use [Container Engineering](containers/README.md)
and the relevant family guide (FEAT-026–033). In particular, read
[inplace_vector](containers/INPLACE_VECTOR.md) before bounded-container
adoption; evaluate rather than mechanically replace vector.

Choose `std::vector`, `std::deque`, node-based containers,
`std::flat_map`, `std::inplace_vector` or `std::hive` according to:
owning lifetime, insertion patterns, iterator/reference invalidation,
exception guarantees, memory budget and lookup complexity. Replacing
containers in existing code without examining invalidation is forbidden.
Use `std::ranges::to` (C++23) when materializing a lazy range is necessary
to establish ownership, and verify the target library supports it.

`reserve()` changes capacity, not `size()` or element lifetime. Do not index
unconstructed elements, and do not construct a span over `capacity()` elements.
When the element count must exist, construct or `resize()` it; when building
incrementally, use `reserve()` with insertion/emplacement. C++23
`append_range()` can insert a range, but availability must be probed.
A default-constructed C++26 `std::inplace_vector` also has size zero;
fixed-capacity inline storage does not create live elements.
Follow SAFE-014 and SAFE-015 for allocation and invalidation decisions.

## FEAT-003 — Representation, Interop And Diagnostics

For binary I/O, write an explicit wire contract for endianness, alignment,
framing, UTF-8 validity, length, and version. For C handles, pair acquisition
with matching release. For runtime format strings or stack traces, protect
privacy and restrict unbounded output. New syntax is not a security proof.

## FEAT-004 — Performance And Complexity Evidence

Adopt new containers, SIMD, ranges or algorithms only with clear costs,
representative workloads and a *measured* benefit when performance is the
motivation. Correctness/clarity wins when a feature offers no demonstrated
advantage. Explicitly document complexity regressions and compatibility
trade-offs.

## FEAT-005 — Removed And Deprecated Facilities

The C++26 draft removes certain legacy surfaces, including `<codecvt>`,
`<strstream>`, and the no-argument `std::string::reserve()` overload.
See [COMPATIBILITY_AND_MIGRATION.md](COMPATIBILITY_AND_MIGRATION.md) for the
maintained catalogue and precise edition/status distinctions.
Do not propagate removed APIs into newly generated code. Where existing
compatibility boundaries need migration, identify the precise API,
supported toolchains, correct replacement and tests.

## Source Checklist

- [C++20 overview](https://en.cppreference.com/cpp/20)
- [C++23 overview](https://en.cppreference.com/cpp/23)
- [C++26 overview and support tables](https://en.cppreference.com/cpp/26)
- [C++ compiler support](https://en.cppreference.com/cpp/compiler_support)
- [Modern standard library headers](https://en.cppreference.com/cpp/standard_library)
- [Move-only function](https://en.cppreference.com/cpp/utility/functional/move_only_function)
- [Non-owning C++26 function_ref](https://en.cppreference.com/cpp/utility/functional/function_ref)
- [C++26 inplace_vector](https://en.cppreference.com/cpp/container/inplace_vector)
- [C++26 hive](https://en.cppreference.com/cpp/container/hive)
- [C++26 dynamic format](https://en.cppreference.com/cpp/utility/format/dynamic_format)
- [C++26 saturation arithmetic](https://en.cppreference.com/cpp/numeric/add_sat)
- [C++26 execution](https://en.cppreference.com/cpp/execution)
- [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines)
