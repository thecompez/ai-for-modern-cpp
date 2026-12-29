# Naming Decisions

Names are architecture. They should tell an agent what a symbol owns and where
it belongs. Canonical rules: `NAM-*`.

## Naming Matrix

| Entity | Form | Example |
|---|---|---|
| Module | dotted lowercase | `project.identity` |
| Namespace | module identity with `::` | `project::identity` |
| Type or concept | PascalCase | `RepositoryName`, `TextRenderable` |
| Optional exact-width integer alias (SYN-017) | Lowercase signedness and width | `i8`, `u8`, `u32` |
| Function | lowerCamelCase | `makePolicySummary` |
| Parameter/local | lowerCamelCase | `repositoryName` |
| Namespace/global, static, thread-local variable | lowerCamelCase | `instanceCount` |
| Constant (`const`, `constexpr`, `constinit` variable) | lowerCamelCase, subject to NAM-005 | `sha256DigestBytes` |
| Variable template | lowerCamelCase | `elementBytes` |
| Public non-static or any static data member | lowerCamelCase | `elementCount` |
| Necessary project-owned macro | UPPER_SNAKE_CASE | `GENY_EXPORT` |
| Private/protected non-static member | `m_` + lowerCamelCase | `m_repositoryName` |
| `enum class` enumerator | PascalCase | `Configure`, `Build`, `Test` |
| C++ source file | lowercase `snake_case`, concise within its directory context | `store.cppm`, `schema.cpp` |
| Boolean | predicate-style lowerCamelCase | `isReady`, `hasValue` |
| QML type/file | PascalCase | `PrimaryActionButton.qml` |
| QML id/property/signal | lowerCamelCase | `resultDisplay`, `hasError` |

Multiword identifiers preserve their word boundaries. Acronyms are treated as
words: `HttpClient`, `UserId`, and `parseJson`.

## Source Paths And File Names (NAM-013)

Use the directory tree to express stable architectural context and the filename
to express the file's local responsibility. Do not repeat every ancestor
component in the basename. Prefer a concise filename when its directory makes
the owner clear; add context only to distinguish sibling files or when a tool,
generated documentation or standalone listing genuinely needs it. Keep nesting
proportional: a subdirectory must represent a cohesive responsibility or useful
architectural boundary, not merely wrap one file or mirror every class/type.

The following schematic expresses the relationship between architectural
directories and local file responsibilities. Every angle-bracketed token is
a metavariable selected from the actual architecture; none is a prescribed
project, domain, technology, or literal directory name.

```text
<source-root>/
  <layer>/
    <subsystem>/
      <component>/
        <responsibility>.cppm
        <responsibility>.cpp
```

When the parent directory already identifies `<component>`, do not repeat
that component in the basename:

```text
Preferred: <component>/<responsibility>.cppm
Avoid:     <component>/<component>_<responsibility>.cppm
```

Do not replace redundant basenames with arbitrary directory depth: each
directory must represent a cohesive responsibility or meaningful
architectural boundary. The physical path does not determine the named module,
namespace, or partition. QML files
retain their separate PascalCase convention under NAM-012.

Constness and storage duration do not change the naming convention. Do not
import Google-style `k` prefixes or Hungarian-style storage/type prefixes.
Use `maxGraphNodes`, not `kMaxGraphNodes`, `MAX_GRAPH_NODES`,
`max_graph_nodes` or `MaxGraphNodes`. Preserve required external/generated
names at their boundary. Review introduced and modified identifiers once
before delivery; use compatible existing lint tooling where available.
A casing check alone cannot reject a semantic `k` prefix. Do not rename
unrelated public APIs or generate extra scripts for this check.

## Module Naming Test

A good module name answers: "Which stable domain capability does this own?"

Good:

```text
project.identity
project.search
project.configuration
engine.plugin
company.billing
```

Bad:

```text
project.identity_utils
project.common
helpers
misc
project.stuff
```

## Forbidden Identifier Shapes

- Trailing-underscore project members such as `value_`.
- Unprefixed private members such as `myMember` or `my_member`.
- snake_case enumerators such as `empty_expression`.
- Reserved identifiers such as `__value`, `_Type`, or global `_value`.
- Keyword workarounds such as `delete_`, `class_`, or `concept_`.
- Single-letter public names outside established mathematical conventions.
- Abbreviations that hide the domain concept.

## Canonical Enum And Member Shape

Correct:

```cpp
enum class ErrorCode { EmptyExpression, InvalidToken };

class AppState final
{
private:
    std::string m_expressionText;
    ErrorCode m_errorCode {ErrorCode::EmptyExpression};
};
```

Incorrect:

```cpp
enum class ErrorCode {
    empty_expression,
    invalid_token
};

class AppState
{
private:
    std::string my_member;
    ErrorCode error_code_;
};
```

See `SYNTAX_AND_STYLE.md` for the complete syntax contract.

## Rename Decision

Rename when the current name causes incorrect ownership, ambiguity, or policy
violation. Do not rename public APIs as incidental cleanup during unrelated
work. A necessary public rename must update callers, tests, documentation, and
release notes together.
