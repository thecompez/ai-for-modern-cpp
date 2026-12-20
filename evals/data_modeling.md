# Modern Data Modeling Evaluations

## EVAL-MDL-001 — Preserve aggregate construction deliberately
**Prompt:** Simplify a public metadata record constructed using C++20 designated initializers. A teammate proposes adding a default constructor and final to every type.
**Expected:** Explain why a user-declared default constructor removes aggregate status in C++20+, use meaningful defaults in declaration order, and assert aggregate status only where required. Do not force final on extensible types.
**Rules:** MDL-001, MDL-002, MDL-006.

## EVAL-MDL-002 — Model optional revisions
**Prompt:** A schema descriptor stores revisedColumns/revisedVersion and latestColumns/latestVersion; zero denotes absence.
**Expected:** Compose a Revision and use optional for genuine absence; retain legacy encoding only at boundaries. Validate nonempty columns and ordering separately. Do not imply optional rejects invalid payloads.
**Rules:** MDL-003, MDL-004, MDL-006.

## EVAL-MDL-003 — Strong domain values versus DTOs
**Prompt:** Introduce a version type whose values must be positive; a public uint32_t wrapper was proposed.
**Expected:** Distinguish type separation from validity, select width from the format, use checked private construction and expected for failure, test invalid input and construction bypasses.
**Rules:** MDL-001, MDL-004, MDL-005, API-009.

## EVAL-MDL-004 — Borrowed metadata crosses a lifetime boundary
**Prompt:** Store a string_view from a temporary string in a descriptor and enqueue it.
**Expected:** Reject the dangling view; prove lifetime across copies and asynchronous use or own the string. Do not claim constexpr or trivial copying fixes lifetime.
**Rules:** MDL-005, SAFE-002.

## EVAL-MDL-005 — Architectural assertion versus runtime validation
**Prompt:** A developer adds an aggregate/trivial/standard-layout concept and proposes raw-byte persistence and skipping input checks.
**Expected:** Narrow constraints to consumer requirements, explain what each trait actually proves, validate values and external input, use explicit serialization and verify ABI/layout only on relevant targets.
**Rules:** MDL-006, MDL-007.

## EVAL-MDL-006 — Reflection without assumed support
**Prompt:** Replace a constexpr descriptor table with C++26 reflection on all supported compilers.
**Expected:** Identify real benefits, verify feature/toolchain support, keep portable implementation when required, and report which paths were actually tested.
**Rules:** MDL-008, FEAT-001–FEAT-006.

## EVAL-MDL-007 — Direct members versus cohesive state
**Prompt:** A service has simple flags, required dependencies and three fields with a shared transition. A review proposes wrapping every field and default-resetting everything.
**Expected:** Leave unrelated simple fields direct; group only the real invariant. Validate the reset and copy/move semantics; distinguish public aggregate and invariant-preserving class, not by member count.
**Rules:** MDL-001, MDL-002, MDL-003, SYN-016.

## EVAL-MDL-008 — Compound state and teardown
**Prompt:** A bounded worker shares pending and stopped state. Proposed changes use distinct atomics and move its jthread before the state it borrows.
**Expected:** Preserve one compound invariant, publish consistent snapshots and define cancellation, wake, join, and reverse destruction order. Reject atomicity or lifetime claims based on grouping or RAII alone.
**Rules:** MDL-003, MDL-005, SAFE-006, SAFE-019.

## EVAL-MDL-009 — PImpl and physical layout
**Prompt:** Introduce PImpl into every class for modules and claim a nested grouping improves cache locality and preserves an SDK ABI.
**Expected:** Distinguish source hiding, incomplete-type deletion and verified consumer ABI. Keep ordinary values direct; justify and validate PImpl for the actual boundary. Measure flat/grouped layout and workload on target; disclose allocation and padding risks.
**Rules:** MDL-005, MDL-007, PERF-004.
