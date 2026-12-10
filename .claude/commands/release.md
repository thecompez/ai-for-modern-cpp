---
description: Prepare a release using a strict verification-first workflow.
allowed-tools: Read, Edit, Bash, Grep, Glob
---

# Release

This command is always verification level `V4`. Read `AGENTS.md`,
`docs/agent/EXECUTION_DISCIPLINE.md`, and
`docs/agent/TESTING_AND_VERIFICATION.md` before preparing the release. Resource
and context discipline never weakens the final release gate.

## Required Checks

1. Ensure the working tree is clean.
2. Read the changelog or release notes.
3. Confirm version number.
4. Configure a clean build with every requested default product surface enabled.
5. Build the full default target, not only a core or test target.
6. Run all tests with zero tests treated as an error and applicable product
   startup or interaction smoke checks.
7. Confirm the `knowledge_contract` test passes.
8. Record a per-surface verification matrix; any required `NOT VERIFIED`
   surface blocks a final release artifact.
9. For graphical products, inspect rendered minimum, standard, and wide
   screenshots across relevant appearance/content states and record the visual
   acceptance matrix. Visible alignment, overflow, density, or detail defects
   block final release.
10. For Qt Quick products, run strict QML lint with zero project warnings and a
    warning-fatal primary interaction under the explicit Controls style.
    Invalid APIs, unsupported customization, binding loops, missing fonts,
    clipping, truncated actions, or a timer-only smoke block release.
11. Record the Qt version, style, lint/runtime warning counts, and lazy
    components exercised by the interaction flow.
12. For generated Qt Quick products, record the linked executable path and the
    generated `qmldir` and `.qmltypes` paths, and confirm the QML and runtime
    output roots cannot collide when the target and URI share a name.
13. Prepare release notes.
14. Ask for explicit human approval before tagging or publishing.

Do not create tags or publish artifacts without explicit approval.

When application icons or in-application brand marks are in scope, apply `docs/agent/APP_ICONS_AND_BRANDING.md`; any required unverified packaging/icon surface remains `NOT VERIFIED`.

Load the applicable canonical policy families from `docs/policy/` via
`AGENTS.md` before applying this workflow. For material architecture decisions
and production work, apply SYSTEM_DESIGN and its routed guides.
