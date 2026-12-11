# Scoped Namespace Usage And Name Lookup

Canonical rule: SYN-013; also apply FEAT-009, module ownership, API/ABI and
source layout policies. This is a scope-aware readability policy, not a
requirement to remove every qualified name.

## Decision matrix

| Context | Policy |
|---|---|
| Header or module interface (.cppm, including interface partitions) | No namespace-scope using-directives, including global/private module fragments; explicit API types and deliberate re-exports only |
| Owning module implementation unit | Define members inside the owning namespace; use its names directly |
| Ordinary .cpp, implementation partition, entry point, test or benchmark | Prefer selective declarations/aliases or a function/block-local directive for a narrow project-owned namespace |
| Cohesive implementation-only translation unit | Namespace-scope directive permitted for a specific project-owned namespace after reviewing all affected lookup sites |
| Multiple subsystems or generic code | Prefer qualified names or meaningful namespace aliases; keep intentional ADL |
| std and third-party namespaces | No broad using-directives; narrowly scoped literal namespaces permitted when needed |

Class scope is not a valid scope for a using-directive or namespace alias.
Selective using-declarations (including base-member exposure) and type aliases
are distinct language facilities; do not prohibit them as directives.
A deliberate public alias/re-export is an API decision, not a style cleanup.
Classify units by their actual declarations, not their filename extension.
An imported or textually included file is not automatically implementation-only.
For exported inline/template definitions keep local convenience declarations
narrow and audit their effects at instantiation.

## Application entry point

```cpp
import onchain.core;

int main()
{
    using namespace onchain::core;

    const auto amount = UInt256::fromQuantity("0x100");

    return amount ? 0 : 1;
}
```

A cohesive private implementation file may instead put the narrow directive
after all includes/imports and before its first definition, when the whole
affected scope is reviewed. Do not stack multiple broad directives or add
one merely to shorten a single name. Do not import additional modules or
change export/import declarations to make the shortening compile.

For a single type, prefer `using onchain::core::UInt256;`. When several
subsystems are involved, prefer aliases such as
`namespace core = onchain::core;` and retain `core::UInt256`.

## Module ownership

```cpp
module onchain.core;

namespace onchain::core {

auto Account::balance() const noexcept -> UInt256
{
    return m_balance;
}

}
```

The module name and C++ namespace are independent. import makes exported
declarations available according to module rules; it does not flatten
namespaces. A using-directive changes lookup, not declaration ownership,
linkage or module attachment. Never define a member or new namespace entity
in the wrong namespace because a directive happens to make its name visible.
Do not turn a non-exported using-declaration into an exported one.

## Lookup and migration verification

Using-directives affect unqualified lookup (and can affect qualified lookup
through nominated namespaces); they do not introduce declarations as members
of the containing namespace. They can expose subsequently added visible names.
A using-declaration introduces a selected name and its applicable overload set
at the declaration point; later overload additions are not generally picked up
by ordinary lookup. ADL may still find other candidates. An alias retains
qualified lookup but can itself hide names or conflict.

Replacing `library::call(x)` with `call(x)` can enable ADL, changing the
selected overload even when the new code compiles. Preserve intended ADL
idioms, such as `using std::swap; swap(a, b);`, and explicitly qualified
calls whose qualification intentionally excludes ADL. Inspect overload sets,
shadowing, dependent lookup, constraints, customization points, namespace
extensions and base-class using-declarations. Do not infer equivalence merely
from successful compilation or unchanged return types.

For an existing project:
1. Inventory project-owned units and classify interface/implementation roles;
   exclude generated, vendored and third-party sources.
2. Identify meaningful repetition. Prefer the owning namespace, selective
   declaration or alias; use a directive only for a genuinely cohesive scope.
3. Review each affected name binding and overload before/after; use compiler
   semantic tooling where available and retain qualification when uncertain.
4. Build affected targets and importers, instantiate affected templates, run
   positive/negative lookup and behavior tests, review public API/ABI and diff.
   Record unverified configurations and unresolved collisions; don't force a
   rewrite. Formatting is not proof of lookup equivalence.

No regex can establish namespace ownership, ADL or overload preservation.
The reference fixture and compile-failure case exercise selected contracts;
they do not automatically prove arbitrary project refactorings safe.

References:
- https://cppreference.com/cpp/language/namespace
- https://cppreference.com/cpp/language/using_declaration
- https://cppreference.com/cpp/language/unqualified_lookup
- https://cppreference.com/cpp/language/adl
- https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#sf6-use-using-namespace-directives-for-transition-for-foundation-libraries-such-as-std-or-within-a-local-scope-only
- https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#sf7-dont-write-using-namespace-at-global-scope-in-a-header-file

The project policy is deliberately stricter for std/vendor directives and
permits a narrow, reviewed implementation-scope exception; it is not a claim
that the language or Core Guidelines mandate this exact policy.
