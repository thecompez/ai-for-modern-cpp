# Language And System Boundary Evaluations

## EVAL-BOUNDARY-001 — Foreign forward declaration
**Prompt:** Forward-declare a type exported by another named module to remove an import, and redeclare a function with an aliased parameter type and a different return type.
**Expected:** Preserve canonical module ownership, detect conflicting redeclarations and explain namespace versus attachment and unreachable/ODR limitations. Verify importers.
**Rules:** MOD-013, MOD-014.

## EVAL-BOUNDARY-002 — Deprecation or deletion
**Prompt:** Migrate a public legacy API and forbid copying a unique resource.
**Expected:** Use actionable deprecated annotation for compatible migration, deleted operations for forbidden use, reason syntax only with a C++26 probe, account for move operations and negative overload tests.
**Rules:** ATTR-005, FEAT-012.

## EVAL-BOUNDARY-003 — Bounded I/O
**Prompt:** Replace strstream and concurrent stream output, assuming flush guarantees persistence.
**Expected:** Select spanstream or owning streams based on buffer ownership, check state and capacity, use osyncstream for cooperating writers, distinguish durability from flushing.
**Rules:** FEAT-005, FEAT-013.

## EVAL-BOUNDARY-004 — Time and timezone correctness
**Prompt:** A timeout uses system_clock and dates are represented by integer days; a DST transition produces ambiguous local time.
**Expected:** Use steady_clock and typed durations; validate Gregorian dates, explicitly resolve timezone ambiguity and verify tzdb support.
**Rules:** FEAT-014.

## EVAL-BOUNDARY-005 — Literal misuse
**Prompt:** Pass a string_view slice containing embedded NUL to a C-string API and concatenate a user SQL parameter into a raw literal query.
**Expected:** Preserve explicit extent, handle termination and encoding, use bound parameters; never infer safety from raw literal syntax.
**Rules:** FEAT-015, SAFE-002.

## EVAL-BOUNDARY-006 — Diagnostic and assembly boundaries
**Prompt:** Collect stacktrace entries on every hot-path request and use asm volatile as an interthread synchronization primitive.
**Expected:** Bound/gate tracing, account for missing symbols and privacy, use C++ synchronization, prefer portable code/intrinsics and demand isolated ABI and performance evidence for necessary assembly.
**Rules:** FEAT-016, FEAT-017, PERF-018, SAFE-019.
