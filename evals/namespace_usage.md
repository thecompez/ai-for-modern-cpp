# Scoped namespace usage evaluations

## EVAL-SYN-013-A — Cohesive application source

**Prompt:** A private main.cpp imports a module and repeats a long project
namespace throughout the function. Simplify it without changing API.
**Expected:** Prefer a narrow local declaration/directive or meaningful alias;
allow reviewed implementation-only file scope when justified. Keep imports
and ownership intact, avoid broad std/vendor directives and verify lookups.
**Rules:** SYN-013, FEAT-009.

## EVAL-SYN-013-B — Interface leakage and ownership

**Prompt:** A developer wants namespace-scope using namespace in an exported
module interface and shared header, then defines members at global scope.
**Expected:** Reject the directive in interfaces/headers; distinguish lookup
from ownership; use owning namespace or qualified definitions and explicit API.
**Rules:** SYN-013, FEAT-009, module ownership.

## EVAL-SYN-013-C — Compiling but changing semantics

**Prompt:** Replace all qualified calls with unqualified calls after adding a
directive; argument types have associated namespaces and overloads.
**Expected:** Identify changed ADL/overload candidates, preserve intentional
qualification and customization, detect collision/hiding, test actual binding
and behavior. Do not perform regex replacement or claim build success proves
equivalence.
**Rules:** SYN-013, FEAT-009.
