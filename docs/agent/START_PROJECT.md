# Start Project Gate

Read this guide before any other task guide when a request creates a new
product, application, service, library, tool, repository, or turns an idea into
an implementation. The gate preserves human ownership of the product identity
and prevents guessed names from leaking into technical identifiers.

## Blocking Decision

Use this decision in order:

1. Inspect the request and, when one exists, the repository using read-only
   operations.
2. If the human supplied one unambiguous project name, record it and continue.
3. If an existing repository already has an established product name, use it
   and continue unless the request explicitly asks for a rename.
4. Otherwise ask one blocking question: **What should the project be called?**
5. Wait for the answer. Do not create code, project files, build files,
   archives, or technical identifiers while waiting.

Requirements discussion and read-only discovery may continue before the name
is known. Implementation planning that commits to identifiers, directory
names, namespaces, QML URIs, package identities, or branding may not.

## After The Human Names The Project

Record the approved display name, then derive technical identities consistently
with `docs/agent/NAMING.md`. If the mapping is not obvious, show it before
implementation:

| Identity | Example derived from an approved name |
|---|---|
| Display name | The exact human-approved product name |
| CMake project | A stable underscore-separated identifier |
| Executable target | A stable target name appropriate to the platform |
| C++ module prefix | Dotted lowercase domain identity |
| QML URI | PascalCase dotted identity |
| Package or bundle ID | Reverse-domain identity only when its owner is known |

Do not invent an organization domain for a package or bundle identifier. Ask a
follow-up question only when that missing choice materially affects the
deliverable.

## Already-Named And Existing Work

Do not interrupt an implementation merely to ask for a name when the request
already says, for example, “Create Aurora Notes,” or when the repository's
established name is Aurora Notes. Generic words such as “calculator,” “chat
app,” or “dashboard” describe a product category; they are not necessarily an
approved name unless the human clearly uses them as one.

`MyApp`, `AppName`, and similar placeholders are documentation-only examples.
They MUST NOT silently become the identity of a generated deliverable.

## Using This Repository As External Authority

Before implementation, load the current `AGENTS.md`, its applicable canonical policy families, this guide, and every
guide selected by the task-routing table. Record the exact commit SHA or other
immutable revision that was read. If the environment can only cite the
repository URL but cannot read the required files or identify the revision,
report the project as blocked rather than claiming compliance.

## Deliver an import-first runnable starter

After the name and target scope are known, scaffold from
[`examples/import-std-starter`](../../examples/import-std-starter/README.md)
and [the project baseline](PROJECT_CMAKE_BASELINE.md). Use CMake 4.5+,
Ninja, required C++26 mode, named project
modules, and `import std;`. Deliver actual sources, a runnable entry point,
a test, a build/run recipe or preset, and a per-target verification status.
For Qt use the same build foundation and keep the Qt composition-root checks.
Qualify all promised target tuples; a successful desktop build does not
qualify Android or Wasm. If an SDK blocks imports, report the failure and
request an explicit stdlib compatibility-profile decision; never silently
change the C++26 language mode, fall back to headers, or represent an unrun
target as passing. Qualify reflection and each required library feature
separately with the [C++26 platform matrix](CXX26_PLATFORM_QUALIFICATION.md).

## Establish source and dependency conventions

Record the approved copyright/license metadata if available; do not infer it
from the project name. Apply SYN-031–032 to new source units and establish
formatting and documentation acceptance before growing the API. For SDKs and
libraries, plan Doxygen generation, header file sets and external dependency
targets under BLD-021–023 and VER-020. Missing legal metadata blocks release
qualification, not unrelated authorized local engineering.

## Establish architecture before implementation

Apply ARC-009–011 in `docs/policy/SYSTEM_DESIGN.md` and the guides
`architecture/ARCHITECTURE_SELECTION.md` and `architecture/ARCHITECTURE_DECISIONS.md`.
Capture requirements, quality scenarios, decisions, data authority, dependency
constraints and acceptance in the consumer project. Scale documentation to
complexity; do not invent requirements or force ceremonial layers.

## Initialize Continuous Engineering

After the project-name gate and approved implementation scope are established,
apply EXE-001 through EXE-008 in `docs/policy/FOUNDATIONS.md` and the continuous mission section
of `EXECUTION_DISCIPLINE.md`. Establish or reuse the product's canonical
roadmap, persistent protocol and checkpoint for applicable HIGH/ULTRA
missions, and link them from its agent instructions. NORMAL uses a light
canonical plan and recovery pointer for multi-package products; FAST is
bounded. Follow PRF-003–010; do not invent trackers. Record scope, stable tasks/dependencies, acceptance and explicit
Git delivery authorization (if any). Do not create a parallel backlog. A
design-only request does not authorize implementation. Future standalone
`execute` and `resume` messages in that project use the persistent contract.
Apply RDM-001 through RDM-005 and [ROADMAP_AND_STATUS.md](ROADMAP_AND_STATUS.md)
as applicable under PRF: maintain full visual overview in HIGH/ULTRA missions,
lightweight tracked state in NORMAL, and existing changed records in FAST.
Derive any progress from canonical task states. A standalone
`status` reads that evidence without starting development.

## Cross-Agent Entry Points

- Codex: invoke `$source-command-start-project`.
- Claude Code: invoke `/start-project`.
- GPT or another agent: use the universal start prompt in the repository
  `README.md`.

Every entry point implements the same gate. Agent-specific commands are
adapters; `INI-001` through `INI-004` in `docs/policy/FOUNDATIONS.md`,
routed by `AGENTS.md`, remain authoritative.
