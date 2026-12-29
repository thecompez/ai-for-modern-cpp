# C++ engineering requirements (merge into the project's AGENTS.md)

For every C++ task, read the exact AI for Modern C++ revision recorded in
`AUTHORITY.lock.json`. Follow its `AGENTS.md`, mandatory canonical policies,
and all routed C++/architecture/build/verification guides completely before
planning or editing. Do not substitute a summary for the pinned authority.

New project code uses C++26, project-owned named modules, and `import std;`
on a qualified CMake 4.5+ / Ninja / compiler / standard-library / SDK tuple.
Use the project CMake baseline and target-scoped usage requirements. Do not
silently downgrade language mode or replace modules with project headers.

Before delivery, run the native source audit and pinned clang-format gate,
inspect the final diff, then build and test the affected production surfaces.
Formatting checks do not prove semantic correctness, valid lifetimes, API
contracts, or toolchain support. Report every unrun or unqualified gate as
NOT VERIFIED. Do not merge or deploy without explicit authorization.
