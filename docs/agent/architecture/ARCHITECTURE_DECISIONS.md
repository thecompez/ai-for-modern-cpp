# Architecture Decisions And Fitness

ARC-010–011. Record significant, costly-to-reverse decisions (data authority,
module topology, API/ABI, security, deployment, dependencies). Small reversible
local choices need no ADR. Use stable IDs and preserve superseded decisions.

```text
ADR-001 — Title
Status: proposed | accepted | superseded
Date / owner:
Context and quality scenarios:
Alternatives (including simpler baseline):
Decision and rationale:
Positive / negative consequences:
Risks and mitigations:
Verification and evidence:
Revisit trigger:
Related requirements / roadmap / successor:
```

Declare intended allowed import/target edges explicitly. Extract observed
edges from the build graph and module sources; compare direction, cycles,
visibility and forbidden dependencies. A regex scan alone is not a complete
C++ parser or build graph. Check each applicable configuration, generated
sources and conditional edges with compiler/build evidence. Test a known
forbidden edge and cycle so a passing check is meaningful. Track latency,
resource budgets, API compatibility and security fitness as executable tests
where measurable. Architecture diagrams must reflect actual dependencies.

The scoped reference runs with:
```sh
python3 scripts/check-architecture.py tests/fixtures/architecture/architecture.json
python3 -B tests/architecture_fitness_tests.py
```
The lexical tool checks the explicitly listed source set and namespace prefix.
After building, run the stronger scoped gate:
```sh
python3 scripts/check-build-architecture.py tests/fixtures/architecture/architecture.json build --config Debug
```
CMake File API codemodel v2 exposes actual configured target dependencies
(including transitive/order dependencies); P1689 scanner JSON from CMake/Ninja
exposes actual named module imports, including the composition executable.
Missing, unknown, forbidden or cyclic evidence fails. A negative test changes
the allowed edges and checks that both real target and import violations are
rejected. Use an up-to-date single-config Ninja build for this checker.
This does not infer arbitrary header/symbol/runtime dependencies, prove every
configuration, or cover arbitrary target layouts and partition arrangements.
Extend the manifest/scanner mapping and inspect actual build evidence for the
consumer's topology. The C++ reference now uses three separate library targets
and exercises invalid and valid use cases.

See [C4](https://c4model.com/) and [ADR](https://architecture-decision-record.github.io/en-001/).
