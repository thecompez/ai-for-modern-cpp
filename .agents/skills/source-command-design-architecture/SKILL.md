---
name: source-command-design-architecture
description: Select and verify a product architecture from requirements, quality attributes, tradeoffs and dependency boundaries before implementation.
---

# Design Architecture

1. Read AGENTS.md and the required canonical policy families, including
   docs/policy/SYSTEM_DESIGN.md and docs/policy/ARCHITECTURE.md.
2. For new products apply the name gate before writing product files.
3. Read architecture/ARCHITECTURE_SELECTION.md and ARCHITECTURE_DECISIONS.md
   under docs/agent; load other routed guides by actual system scope.
4. Capture approved requirements, quality scenarios, data authority, risks
   and unknowns. Compare plausible styles and justify the simplest sufficient
   option. Define domain boundaries, dependency direction, interfaces and
   failure model. Record significant ADRs and measurable fitness checks.
5. Show context/component/deployment views where useful and derive acceptance
   and vertical slices for the canonical roadmap. Do not invent metrics or
   impose patterns unrelated to the domain.
6. Design-only requests stay design-only; implementation and Git delivery
   require appropriate authorization. Record decisions and evidence in the
   consumer project, not the knowledge repository.
