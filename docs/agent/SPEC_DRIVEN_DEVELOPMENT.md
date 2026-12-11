# Specification-Driven Engineering

Apply ARC-009–011, RDM, GOV-008 and VER. Keep approved product intent separate
from implementation proposals. Identify domain invariants, actors, data
authority, failure cases, exclusions, quality scenarios and measurable
acceptance before implementation. Unknown quantities remain open decisions;
do not invent SLOs or product scope. Every approved requirement receives a
stable REQ ID; map to ADR, owning module/API, acceptance test ID and evidence.
A test can cover many requirements, and a requirement can need many tests.

| ID | Contract | Owner | ADR | Acceptance | Evidence/state |
|---|---|---|---|---|---|
| REQ-001 | Invalid amount rejected without side effects | domain | ADR-001 | TEST-001 negative, TEST-002 valid | NOT VERIFIED until executed |

Use schemas/evidence.schema.json and schemas/checkpoint.schema.json for
optional machine-readable interchange. Preserve the canonical roadmap
and do not create a second writable backlog. Validate every referenced
identifier and dependency; requirement changes reopen affected evidence.
Test user-visible behavior and invalid transitions before declaring a
parent complete. A successful compile alone cannot satisfy acceptance.
Do not let an agent redefine acceptance without explicit owner approval.
