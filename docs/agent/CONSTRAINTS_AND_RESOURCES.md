# Constants, Constraints And Resource Governance

Canonical authority: CST-001–014 in [CPP_ENGINEERING](../policy/CPP_ENGINEERING.md).
Read SAFE, RES, PERF, ARC and DB rules applicable to the boundary. This guide
is not permission to weaken security or genuine product rules.

## Decision order

1. Identify what the value represents, what requires the constraint, its scope,
   unit, owner, trust boundary and failure behavior. No requirement? Do not
   invent a ceiling. Preserve existing protection until its replacement is safe.
2. Derive intrinsic limits from specifications, types or actual data. Keep
   internal constants local. A power of two is useful only when its semantics
   justify it (e.g. an algorithm requiring a power-of-two ring size).
3. Separate logical cardinality from working-set size, request admission and
   transport limits. Prefer complete incremental processing when a full
   legitimate dataset can exceed a processing unit.
4. For resource protection choose a justified safe bound or conservative
   provisional default based on actual threats/workloads; review with representative
   evidence. Use validated configuration only for demonstrated deployment
   variability. No global limits module or speculative policy framework.
5. Trace C++/SQL/API/worker/client parity; preserve independent trust-boundary
   checks, transactional integrity, stable errors and persistent history.

## Independent inputs and derived facts

| Kind | Authority and treatment |
|---|---|
| Mathematical constant | Standard facility such as `std::numbers::pi_v<T>` |
| Architectural invariant | Owning type or algorithm with compile-time checks |
| Protocol constant | Versioned specification and independent wire vectors |
| Hardware constant | Device specification for a verified model or revision |
| Implementation limit | Actual representation or library capability |
| Operational budget | Resource owner, threat model and deployment evidence |
| User preference | Validated setting within safe capabilities |
| Environment-dependent value | Detect at startup or use validated deployment configuration |

**Noncompliant.** A separately maintained `constexpr auto pageCount = 16;`
can drift when the fixed storage format changes. Making page count a third
configuration knob creates the same problem.

**Compliant** for a format that independently specifies capacity, page and
block sizes in octets and uses power-of-two page addressing. These numbers
are illustrative, never host page sizes or product limits.

```cpp
// clang-format off: preserve related dimensions.
constexpr std::size_t capacity  = 65'536;
constexpr std::size_t pageSize  = 4096;
constexpr std::size_t blockSize = 256;
// clang-format on

static_assert(std::has_single_bit(pageSize));
static_assert(blockSize > 0 && blockSize <= pageSize);
static_assert(pageSize % blockSize == 0);
static_assert(capacity % pageSize == 0);

constexpr auto pageCount = capacity / pageSize;
```

Check variable divisors before division, guard overflow and handle invalid
runtime configuration explicitly. Use concepts and requires clauses for
type constraints, constexpr algorithms for table properties and consteval
when all uses must be immediate. For optional reflection follow MDL-008.

## Examples

A cryptographic digest size is intrinsic; the maximum revision of a positive
signed BIGINT contract is derived, with a checked increment:

```cpp
constexpr std::size_t sha256DigestBytes = 32; // SHA-256 digest octets.
using Revision = std::int64_t;
constexpr auto maximumRevision = std::numeric_limits<Revision>::max();
```

Do not confuse reserve with admission. A reserve hint can be derived from
known input size and an actual memory budget; it is not a maximum live size.
Use fixed-capacity storage only for established finite capacity.

Do not reject the 4097th valid record because an unrelated working-set size
is 4096. In a repository, use its existing deterministic, scoped page/cursor
contract; process batches until exhaustion, checking errors and cancellation,
and publish the final result atomically. No fabricated batch size is required
in the domain layer. Preserve source consistency and avoid unbounded state
accumulation. If output cannot fit a request, provide a complete asynchronous
or paged result under the actual API contract, never silent truncation.

A SQL condition such as `COUNT(*) >= 128` on all historical project creation
events is not a resource budget. Remove unsupported lifetime admission gates
from the canonical schema as well as C++; retain tenant/authorization,
predecessor, foreign-key, uniqueness and genuine lifecycle checks. A
`LIMIT` used for a page or an overflow witness is different: preserve its
semantics and ensure a continuation or explicit resource failure. Respect
applied migration history and isolated qualification.

An untrusted template parser or renderer needs depth, work and output bounds;
a queue needs capacity/backpressure; a decompressor needs decoded-size
protection. Do not remove these to pass large-input tests. Evaluate aggregate
concurrent resource usage, define rejection/retry behavior and keep approved
hard safety ceilings effective under configuration. A reference in-memory
backend may have a corpus cap if explicitly scoped and not advertised as a
production-scale backend.

## Acceptance

Record material decisions concisely with the source/derivation, unit, owner,
scope, failure behavior and relevant evidence; do not demand a new ADR or
benchmark for every literal. Test old artificial boundaries and larger valid
datasets; check real resource exhaustion, overflow, malformed input, concurrent
operations and no partial financial or historical publication. Use existing
tools and the applicable intensity/verification ceiling. Report unverified
targets and provisional defaults. Do not substitute more documentation,
larger arbitrary numbers or a new generic abstraction for a working correction.

## References

- ISO C++ working draft: [vector capacity](https://eel.is/c++draft/vector.capacity),
  [numeric limits](https://eel.is/c++draft/numeric.limits),
  [memory resources](https://eel.is/c++draft/mem.res).
- C++ Core Guidelines: ES.45, ES.25, P.1, P.3, P.9, P.11, Per.1, Per.2,
  Per.4 and Per.6: https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines
- MITRE [CWE-400](https://cwe.mitre.org/data/definitions/400.html) and
  [CWE-770](https://cwe.mitre.org/data/definitions/770.html).
- Sutter/Alexandrescu, C++ Coding Standards; Ousterhout, A Philosophy of
  Software Design; Kleppmann, Designing Data-Intensive Applications.
- Google SRE, [Addressing Cascading Failures](https://sre.google/sre-book/addressing-cascading-failures/).

These are engineering interpretations, not additional ISO language requirements.
