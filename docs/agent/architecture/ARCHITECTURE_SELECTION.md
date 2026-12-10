# Architecture Selection And Requirements

Canonical ARC-009–011. Use before material architecture decisions, not for
every typo fix. Start with approved product intent, not a technology stack.
Record actors, core flows, exclusions, trust boundaries, data classification,
constraints, supported platforms, deployment topology and evolution pressure.
Separate facts, assumptions and decisions requiring approval.

## Quality attribute scenarios
For each architecturally significant requirement record source, stimulus,
environment, affected artifact, response and measurable response criterion.
Example (illustrative, not a default): during 500 concurrent requests,
an unavailable upstream returns a typed failure within a 200 ms deadline;
measure end-to-end P99 and verify retry budget. Never invent product SLOs.
Include correctness, availability, latency, maintainability, accessibility,
security, portability, cost, recovery and privacy when applicable.

## Styles and tradeoffs
| Style | Prefer when | Cost / avoid when |
|---|---|---|
| Layered | Simple direction of responsibility | Layer bypass and ceremonial wrappers |
| Modular monolith | Distinct domain responsibilities, shared deployment | Shared database must not erase ownership |
| Ports and adapters / Clean | Volatile external services, testable domain | Extra indirection when no real boundary |
| Microservices | Independent deployment, ownership or scaling required | Network failure, data consistency, operations |
| Event-driven | Async reactions, decoupled consumers | Ordering, duplicates, schema evolution |
| Local-first | Offline workflows and local ownership | Conflict resolution and sync complexity |
| Plugin-based | Runtime extension and independently evolving implementations | ABI, trust and lifecycle |
| Data-oriented | Measured high-volume homogeneous processing | Layout changes and ownership complexity |
| Pipeline / actor | Explicit staged processing or isolated state | Backpressure, scheduling and recovery |
| Client-server | Central authority with multiple clients | Network/deployment failure, version skew |

Styles may coexist; compare at least the plausible simpler alternative.
A C++ module is a language boundary, not proof of independent service or
bounded context. Prefer a cohesive deployable baseline unless evidence
requires distribution. Avoid mandatory DDD layers in small applications.

## Deliverables
Keep requirements and architecture views in the product, not this upstream
knowledge repository. Document context, runtime/container, component and
deployment views only to depth needed; show external actors and dependencies.
Maintain an ADR index, allowed dependency graph and fitness checks.
Sequence vertical slices that prove the riskiest contracts early. Set acceptance
criteria before implementation; link to roadmap IDs and measured evidence.

Sources: [Software Architecture with C++ 2E](https://www.packtpub.com/en-us/product/software-architecture-with-c-9781803243016),
[C4 model](https://c4model.com/), [arc42](https://arc42.org/).
