# Design Principles And Modern C++ Patterns

ARC-012–014. Favor high cohesion, low coupling and explicit ownership.
SRP means one coherent responsibility/change reason, not one function per file.
OCP is extension at real variation points, not speculative abstractions.
LSP preserves invariants, pre/postconditions and observable failure behavior.
ISP offers narrow consumer contracts; DIP places policy-owned ports at stable
boundaries and composes implementations at startup. DRY is semantic reuse
(ARC-008); KISS/YAGNI avoid future-only scaffolding.

| Pattern | Modern C++ implementation choices | Guard |
|---|---|---|
| Strategy / policy | Concept-constrained template, callable or interface | Select static vs runtime variation; code size and ABI |
| Factory | Checked named factory with expected, unique_ptr where ownership requires | Construction invariants, allocation and errors |
| Adapter | Narrow module or value conversion | Preserve errors, lifetime and semantic differences |
| Visitor | variant/visit for closed alternatives; dynamic visitor for open contracts | Exhaustiveness, extensibility and cost |
| Observer | Scoped subscription, Qt signals or callback | Unsubscribe, thread affinity, reentrancy, lifetime |
| State / FSM | enum/variant and explicit transition function | Reject illegal transitions; atomic persistence if required |
| Command | Typed request, move_only_function when suitable | Ownership, cancellation, replay and idempotency |
| Decorator | Composition or generic wrapper | Preserve contracts and avoid hidden latency |
| DI | Constructor injection and composition root | No hidden service locator/global dependency |
| Repository / UoW | Domain-facing ports, adapter transactions | No storage representation leaks |
| Type erasure | function/move_only_function or tailored erased object | Ownership, allocation, ABI and noexcept |
| PImpl | Private implementation behind stable declaration | Allocation and ABI limitations |
| CRTP / explicit object parameter | Static dispatch where genuine reuse | Probe newer syntax, no accidental slicing |
| Monadic | expected/optional transformations | Keep failure context and distinguish absence from errors |

Use Rule of Zero for ordinary values; virtual dispatch is legitimate when
runtime extensibility warrants it. Don't wrap standard functions solely to
give a pattern a name. Test substitution, negative cases, lifetime, and
compile/link or runtime tradeoffs. See API, MDL, PERF and SAFE guides.

## Domain-driven design (ARC-013)
Map business language to bounded contexts with explicit owners and context
map. Entity identity is stable independent of fields; value objects compare
by semantics and validate invariants. An aggregate root governs a consistency
boundary, not a C++ aggregate. Domain services express rules without a natural
entity owner; application services orchestrate transactions and I/O. Domain
events represent facts, not commands; map integration events explicitly.
Use anti-corruption adapters for external schemas. Avoid a universal shared
domain model, global repositories and cross-context mutation.
