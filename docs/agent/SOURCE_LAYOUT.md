# Structured Source Layout And Declaration Formatting

Canonical rules: SYN-024 through SYN-032 in [CPP_ENGINEERING.md](../policy/CPP_ENGINEERING.md).
Applies to project-owned `.cppm`, `.cpp`, `.hpp`, and `.h` files. Module
interfaces are public contracts, not compressed transport formats. Formatting
is a review and delivery requirement, not an ISO C++ language requirement.

## SYN-024 — Vertical Whitespace

Use exactly one empty line between independent namespace-level declarations,
definitions, aliases, and their attached documentation. Keep contiguous
includes/imports, related data members, and assertions for one contract
together; separate different logical groups with one empty line. Leave a
blank line inside a nonempty namespace before the first declaration.
Do not separate a Doxygen block, template declaration, attribute or requires
clause from the declaration it describes. Avoid multiple blank lines.

## SYN-025 — Horizontal Whitespace

Write `using Request = Query;`, not `using Request=Query;`. Separate binary
operators with spaces, put one space after commas, and use `if (condition)`.
Reference and pointer declarators attach to the type (`const Request& request`).
Do not add spaces inside ordinary parentheses; use language-aware formatting
for unary operators, templates and scope resolution. Never minify statements.

## SYN-026 — Declaration Structure

Use one member, enumerator or statement per line. Nonempty struct/class/enum
definitions and function bodies are multiline; empty markers may use `{}`.
Prefer named parameters in public interfaces, especially when documenting
their contracts. For long declarations use continuation indentation and
logical wrapping; avoid mechanically forcing every short declaration to span
multiple lines. Apply MDL-001–MDL-008 separately to semantics and defaults.

### Compact expressions and logical wrapping

Keep short readable constructs together. The 110-column editorial target is
not a mandatory break; the default mechanical envelope is 150 columns,
including indentation. Nesting alone does not justify expanding template
arguments. Keep template declaration prefixes on their own line; keep function
bodies, nonempty type definitions and statements separated as required above.

**Preferred:**

```cpp
using Records = mem::HashMap<int, mem::Vector<mem::String>>;
using Result = std::expected<std::optional<Value>, Error>;

template <typename Key, typename Value>
class HashMap;

auto allocate(std::size_t bytes, std::size_t alignment) -> void*;

auto records = mem::makeContainer<Records>(heap);
```

**Avoid unnecessary expansion:**

```cpp
using Records = mem::HashMap<
    int,
    mem::Vector<mem::String>
>;
```

A brief braceless guard with one obvious early exit and no `else` can stay on
one line, e.g. `if (!enabled) continue;`. Do not compact compound bodies,
complex conditions, or a guard with explanatory comments.

Use a logical multiline layout when the full declaration exceeds the
formatter envelope or when complexity, comments, or grouping require it. For example:

```cpp
using LongRecords = std::unordered_map<
    VeryLongRecordIdentifier,
    std::vector<VeryLongSerializedRecord>,
    VeryLongRecordIdentifierHash,
    VeryLongRecordIdentifierEqual>;
```

Apply the same compact-first principle to simple concepts, requires clauses,
lambda capture lists and small braced initializers. Keep complex constraints
and initializer groups readable; do not merge multiple statements or flatten
function bodies to save lines. Do not isolate closing delimiters unnecessarily.
The formatter envelope is a layout default, not an ISO C++ rule. Avoid an
isolated short parameter or a split imposed only by the editorial target.
For example, an unambiguous virtual declaration with one parameter stays
on one line, as does a readable flat signature approaching the envelope:

```cpp
[[nodiscard]] virtual std::expected<ManagementPage<ManagedEntity>, Failure> listManagedEntities(std::uint64_t);
[[nodiscard]] std::expected<void, std::errc> streamTableRows(const ByteSource& source, const RowSink& sink, Format format, TableLimits limits = {});
```

Use `void reset();` rather than `void reset(void);` in C++-only APIs. Keep
`(void)` where intentionally required by a C-compatible interface; this
recommendation does not apply to a `void` return type or a cast.

For a declaration with a long trailing return type, keep qualifiers, the
arrow and nested type readable. A selected declaration may put its trailing
qualifier and return arrow together on the continuation instead of exploding
the parameter list or breaking inside a short result type. Keep a conventional multi-argument call on one
line when it fits. When an entire call is much longer, wrap into a few logical
argument groups:

```cpp
[[nodiscard]] auto resolve(SubjectReference subject, std::string_view selection)
    const -> std::expected<std::optional<CommercialWorkspaceBinding>, std::errc> override;

const auto result = resolveFreeGrant(workspaces, grants, subject, grantId, limits, installation,
    request.targetSystem, request.targetArchitecture, publication);
```

A reviewed call may exceed the target when that one line makes a cohesive
operation easier to scan. Keep the exception to the affected call.

For a multiline call followed by one member access, keep the callee and its
opening parenthesis together and indent the arguments once. If the access is
on its own line, align it with the containing expression, not the argument.
Use the shortest formatter exception that preserves this layout; do not
disable formatting for the whole function.

```cpp
const auto now = [] {
    return std::chrono::duration_cast<std::chrono::seconds>(
        std::chrono::system_clock::now().time_since_epoch())
    .count();
};
```

## SYN-016 — Organize Class Declarations

Present public types/constants, special members, operations and observers first;
then protected extension points and private types, constants, helpers and data.
This default is subordinate to declaration order, ABI and the actual class
contract. Keep declaration documentation attached. See
[DATA_MODELING.md](DATA_MODELING.md) for when groups should exist at all.

### Constructor member initializer lists

Start the initializer list on a continuation line indented four spaces from
the declaration, writing the colon followed by one space and the first
initializer. Keep the entire list on that line if it fits within **110
columns including indentation**. This applies to initializer lists only;
the general formatter envelope remains 150 columns. Otherwise, write one
initializer per line, align subsequent initializers with the first, and
place separator commas at the ends of the preceding lines. Never mix packed
and one-per-line entries. A long individual initializer may wrap internally
without placing a second initializer on the same line. Do not select layout
by member count. Keep the opening body brace on its own line and preserve
the C++ order of bases and members (SYN-018).

**Incorrect: overlong single continuation (148 columns).**

```cpp
Arena::Checkpoint::Checkpoint(Arena& arena) noexcept
    : m_owner(&arena), m_block(arena.m_block), m_remaining(arena.m_remaining), m_used(arena.m_used), m_id(++arena.m_sequence), m_parent(arena.m_top)
{
}
```

**Incorrect: mixed packing across multiple lines.**

```cpp
Arena::Checkpoint::Checkpoint(Arena& arena) noexcept
    : m_owner(&arena), m_block(arena.m_block),
      m_remaining(arena.m_remaining), m_used(arena.m_used),
      m_id(++arena.m_sequence), m_parent(arena.m_top)
{
}
```

**Correct: expanded layout.**

```cpp
Arena::Checkpoint::Checkpoint(Arena& arena) noexcept
    : m_owner(&arena),
      m_block(arena.m_block),
      m_remaining(arena.m_remaining),
      m_used(arena.m_used),
      m_id(++arena.m_sequence),
      m_parent(arena.m_top)
{
}
```

**Correct: compact layout.**

```cpp
Arena::Checkpoint::Checkpoint(Arena& arena) noexcept
    : m_owner(&arena), m_block(arena.m_block)
{
}
```

ClangFormat 18 uses `BeforeColon`, `NextLineOnly`, and an initializer
indent width of four. `NextLine` can keep short initializers on the
declaration line, so it does not meet this rule. The formatter cannot set
a constructor-only column limit. Use a scoped formatter guard only for
approved constructor layouts it would repack at the general 150-column
limit; prefer the native layout check to detect such cases. When generating
a reviewed constructor-only diff, use the canonical style with a
`ColumnLimit: 110` override on that constructor, not on unrelated code.
The lexical check recognizes ordinary constructor declarations and
initializer lists with simple identifiers or qualified bases; review
macro-generated, templated base, or preprocessor-split cases manually.
It cannot verify semantic declaration order; use compiler reorder
diagnostics and source review.

### Fixed-width byte tables

When a fixed byte table is long enough to span multiple lines, group its
values by a meaningful record width. If there is no natural grouping, use
eight bytes per row; the last row may be shorter. Put one space between the
name and the opening brace of a named multiline byte table. Start the values
on the line after that brace, indent one level, put a trailing comma after
the last byte, and align the closing `};` with the declaration. Write byte
literals as two uppercase hexadecimal digits with a lowercase prefix
(`0x0A`, not `0xa` or `0X0A`). Keep short, readable initializers compact.
Preserve the type, byte values, order and count. This convention does not
change numeric literal style elsewhere.

Use the smallest local formatter exception if the pinned formatter cannot
preserve the table's grouping. For clang-format 18, a trailing comma alone
can produce one byte per line; the following scoped guard preserves rows:

```cpp
// clang-format off: preserve byte-table rows.
constexpr std::array<std::uint8_t, 10> imageHeader {
    0x0A, 0x1B, 0x2C, 0x3D, 0x4E, 0x5F, 0x60, 0x71,
    0x82, 0x93,
};
// clang-format on
```

## SYN-027 — Module Sections

Required visual sequence, when sections exist:

```text
File documentation
<blank line>
module;
<blank line>
Contiguous includes
<blank line>
Named module declaration (attached documentation if useful)
<blank line>
Contiguous imports
<blank line>
Namespace declaration (attached documentation if useful)
<blank line>
Independent declarations and attached documentation
<blank line>
Closing namespace brace
```

Do not invent empty sections or reorder dependencies. A module using approved
`import std;` without headers need not have a global module fragment.
Implementation units follow the same separation and preserve their module role.

## SYN-028 — Documentation

Document public exports with English Doxygen (API-001). A brief single-line
block is fine for a small type; use multiline documentation for nontrivial
functions, ownership, lifetimes, errors and parameters. Attach it directly
above the declaration or template prefix. Preserve existing `@file`, `@author`,
`@since`, `@copyright` and licensing facts. Do not generate guessed authors,
dates or licenses. Use `/*! ... */` with @ commands and aligned values in multiline blocks.
Concise single-line or trailing member documentation is permitted; formatter
settings preserve documentation text.

## SYN-031 / SYN-032 — File metadata and API contracts

Use the file block only in declaration files (.hpp, .h, .cppm), including
private module interfaces. Ordinary .cpp implementation units, executable
entry points and test sources start with their actual code (or required legal
notice), not a repeated Doxygen file header. Public API contracts belong at
canonical declarations; implementation comments explain non-obvious decisions.

```cpp
/*!
 * @file        client.cppm
 * @brief       This file is part of Example SDK.
 * @details     Owns the client contract and defines its public operations.
 *              Transport implementation remains in its owning module.
 */

export module example.client;
```

Use an unambiguous filename; include a relative path only if necessary to
distinguish files. A verified owner may add aligned @author, @since,
@copyright and @license fields. @author may link to a verified author profile;
@since is the actual introduction version or date. @license references the
official license, not guessed terms. Define the custom command in Doxyfile:

```ini
ALIASES += license="\\par License:^^"
```

Do not add a standalone SPDX-License-Identifier comment as repeated project
boilerplate. Preserve existing required legal and third-party notices and any
owner-mandated SPDX convention. The owner may approve centralizing project
notices in a LICENSE distributed with the software. Never infer attribution
from Git authorship, brand or the current year. Unverified fields are omitted,
with unresolved legal metadata reported before release. An import-only header
describes its purpose and module/toolchain requirements, not duplicated API
declarations. Public members and operations use the same block convention.

For SDKs/libraries, configure Doxygen to include .cppm and actual public
headers, with version-appropriate FILE_PATTERNS/EXTENSION_MAPPING as needed,
WARN_IF_UNDOCUMENTED and WARN_IF_DOC_ERROR enabled, and EXTRACT_ALL disabled
for the coverage gate. Exclude generated/vendor sources; restrict private
extraction according to the documented API. Run the docs target and inspect
warnings and generated entries for representative modules and public methods.
A successful Doxygen process does not prove semantic accuracy or full parser
coverage; explicitly report unavailable tooling and review actual contracts.
See [Doxygen getting started](https://www.doxygen.nl/manual/starting.html).

## SYN-029 — Indentation And Wrapping

Indent with four spaces, no indentation tabs or trailing whitespace.
Use attached braces for classes, enums, namespaces and control flow;
function definitions use an opening brace on a separate line. Namespace
contents are not additionally indented. Use 110 columns as the editorial
wrapping target. Do not change raw strings, macros, license text,
preprocessing or other significant source content merely to fit a limit.

## Worked example — module interface

**Incorrect (compressed declarations):**

```cpp
module;
#include <cstdint>
#include <string_view>
export module example.search;
export namespace example::search {
struct Conflict final {};
struct Query final { std::string_view definition;std::uint64_t revision; };
using Request=Query;
[[nodiscard]] bool execute(const Request&);
}
```

**Correct (same contract, named parameters and documented layout):**

```cpp
module;

#include <cstdint>
#include <string_view>

/*! @brief Scoped search request contracts. */
export module example.search;

/*! @brief Search operation declarations. */
export namespace example::search {

/*! @brief Represents a conflicting request. */
struct Conflict final {};

/*! @brief Represents a borrowed search request. */
struct Query final {
    std::string_view definition;
    std::uint64_t revision;
};

/*! @brief Search request type. */
using Request = Query;

/*!
 * @brief       Execute one scoped request.
 * @param       request Request whose backing text must remain valid during the call.
 * @return      Whether execution succeeded.
 */
[[nodiscard]] bool execute(const Request& request);

}
```

This is a layout-only illustration; semantic design, initialization and
ownership require their own review. Adding parameter names does not change
the function type. Do not use a formatting pass to modify behavior.

## SYN-030 — Automated Formatting And Quality Gate

The versioned root [`.clang-format`](../../.clang-format) uses clang-format
18.x as the tested baseline. Install that version and run from the root:

```sh
cmake -S tools/source_audit -B build/source-audit -G Ninja
cmake --build build/source-audit
ctest --test-dir build/source-audit --output-on-failure --no-tests=error
cmake -DAUDIT=build/source-audit/aimcpp_source_audit -P scripts/check-format.cmake
```

To format only the changed files, use:

```sh
cmake -DAUDIT=build/source-audit/aimcpp_source_audit -DAPPLY=ON \
  '-DSOURCES=src/example.cppm;src/example.cpp' -P scripts/check-format.cmake
```

The standalone native host checker uses C++20 for bootstrap compatibility.
To use a nondefault formatter executable, pass `-Dformatter=/path/to/clang-format-18`.
The default scope is tracked project-owned C++ files, including tracked fixtures;
vendor, third-party, external, generated and build directories are excluded.
Pass explicit paths for new untracked files before staging. `-DAPPLY=ON` runs
clang-format and then checks layout; manually repair remaining diagnostics.
Always inspect the diff, rerun the gate without `-DAPPLY=ON`, and build/test any
changed C++ translation units. Do not use repository-wide formatting in an
unrelated implementation task; keep formatting-only changes separate.

The supplemental checker uses conservative lexical rules for module sections,
namespace-scope separation, consecutive blank lines, detached declaration-level
Doxygen blocks and whitespace. It
masks comments and literals, but is not a full C++ parser or Doxygen validator;
complex macros, conditional syntax, raw literals and future language features
still require human review. Clang-format handles mechanical formatting, not
the truth or completeness of public API documentation. CI runs both the
checker regression tests and the formatter gate, including the compact-layout
and idempotence fixtures in `tests/formatter_layout_tests.cmake`. Run that
regression independently with `cmake -P tests/formatter_layout_tests.cmake`.
If a newer language feature is unsupported by the pinned tool, document the limitation and update the
formatter profile and regression evidence deliberately, never silently skip.

Related: [SYNTAX_AND_STYLE.md](SYNTAX_AND_STYLE.md), [MODULES.md](MODULES.md),
[DATA_MODELING.md](DATA_MODELING.md), [REVIEW.md](../REVIEW.md).
