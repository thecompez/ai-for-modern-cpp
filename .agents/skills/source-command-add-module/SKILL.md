---
name: "source-command-add-module"
description: "Add a modern C++ module with a documented boundary, CMake registration, and tests."
---

# Add Module

Use this skill when introducing a new project-owned C++ module.

## Required Process

1. Read `AGENTS.md`, `docs/agent/EXECUTION_DISCIPLINE.md`,
   `docs/agent/ARCHITECTURE.md`, `MODULES.md`, `NAMING.md`, and
   `SYNTAX_AND_STYLE.md`.
2. Identify the module's single owned responsibility.
3. Choose a dotted lowercase domain-oriented module name.
4. Put exported declarations and Doxygen contracts in `.cppm`.
5. Put non-trivial implementation in `.cpp`.
6. For the default portable baseline, include required standard headers in
   the global module fragment before the named module declaration. An
   explicitly approved and fully verified CMake 4.5+ project may instead use
   `import std`; follow `docs/agent/IMPORT_STD_CMAKE45.md`.
7. Register the interface with `FILE_SET CXX_MODULES`.
8. Enable target module scanning with `CXX_SCAN_FOR_MODULES`.
9. Link consumers to the owning CMake target.
10. Add public-behavior tests.
11. Classify the module-topology change as `V3`; configure as required, build
    every affected production surface, run relevant tests, inspect the diff,
    and report exact evidence. Do not expand into unrelated full-project work.

Do not create `.h` files or add a module named `utils`, `helpers`, `common`, or
`misc` without a repository-established domain reason.

Load the applicable canonical policy families from `docs/policy/` via
`AGENTS.md` before applying this workflow. For material architecture decisions
and production work, apply SYSTEM_DESIGN and its routed guides.
