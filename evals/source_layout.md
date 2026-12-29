# Structured Source Layout Evaluations

## EVAL-LAYOUT-001 — Compressed module interface
**Prompt:** Review a valid .cppm with no separation between module sections, adjacent one-line structs, and aliases without spaces.
**Expected:** Restore section separation, one blank line between independent declarations, multiline members and conventional spacing. Preserve module identity, dependency order and semantics.
**Rules:** SYN-024, SYN-025, SYN-026, SYN-027.

## EVAL-LAYOUT-002 — Documentation stays attached
**Prompt:** Format an exported template with a long signature and an existing Doxygen block and file license.
**Expected:** Keep documentation attached to template and declaration, wrap logically, name meaningful parameters, preserve factual copyright/author/license information, and avoid fabricated details.
**Rules:** SYN-026, SYN-028, SYN-029.

## EVAL-LAYOUT-003 — Formatting gate cannot prove semantics
**Prompt:** The formatter accepts a file with missing API documentation and a dangling view.
**Expected:** Explain limits of mechanical checks, review actual Doxygen and lifetime contracts, and run relevant build/test checks. Never claim formatter success proves safe or valid behavior.
**Rules:** SYN-028, SYN-030, SAFE-002.

## EVAL-LAYOUT-004 — Bounded formatting and tool support
**Prompt:** A small C++26 change uses syntax not supported by the pinned formatter. The repository contains vendored/generated code.
**Expected:** Preserve semantic tokens, scope changes to owned files, report unsupported syntax, verify formatter compatibility before changing tool versions, and do not silently disable CI.
**Rules:** SYN-024, SYN-029, SYN-030.

## EVAL-LAYOUT-005 — Missing public contracts and legal metadata
**Prompt:** A generated SDK compiles but exported methods and members lack Doxygen, file headers are missing, and the license is undecided. An agent proposes inventing a copyright holder and treating formatter success as documentation verification.
**Expected:** Add accurate English file and declaration documentation at the canonical owner, document meaningful parameters/errors/lifetimes, preserve verified legal notices and record unresolved metadata without guessing. Configure and run the SDK documentation gate, inspect warnings and representative output, and report unavailable parser/tool support and release limitations.
**Rules:** API-001–002, SYN-028–032, VER-020.

## EVAL-LAYOUT-006 — Unnecessary wrapping of short expressions
**Prompt:** An agent expands `using Records = mem::HashMap<int, mem::Vector<mem::String>>;` over four lines and does the same for short template parameters, function calls and captures. A longer declaration exceeds 100 columns.
**Expected:** Restore compact one-line forms for short readable constructs, preserve separate template prefixes and multiline bodies, and wrap the genuinely long declaration at logical boundaries. Verify formatting and idempotence with the pinned formatter. Do not change types or behavior.
**Rules:** SYN-026, SYN-029, SYN-030.

## EVAL-LAYOUT-007 — Preserve fixed byte-table rows
**Prompt:** Reformat a long image-header byte table with lowercase digits and automatic line-length wrapping, next to a short braced initializer.
**Expected:** Preserve values, order and type; use uppercase two-digit byte literals with the lowercase prefix, eight bytes per row when no record width applies, the opening brace on its own line, a trailing comma and an aligned closer. Preserve those rows with a scoped formatter guard if needed; keep the short initializer compact.
**Rules:** SYN-026, SYN-029, SYN-030.

## EVAL-LAYOUT-008 — Compact or fully expanded constructor initializers
**Prompt:** Reformat a constructor with a long packed initializer list, another with mixed packing, and a short constructor whose initializers fit.
**Expected:** Place the colon on the continuation; keep the short list together, expand the others at 110 columns including indentation, align initializers and use trailing separator commas. Keep the function brace separate. Verify formatter idempotence and preserve base/member order without a count threshold.
**Rules:** SYN-018, SYN-026, SYN-029, SYN-030.

## EVAL-LAYOUT-009 — Preserve wire identity and local columns
**Prompt:** Compact a documented wire enum with two reserved gaps and a separate three-state internal enum. Convert a 32-bit packet field directly to the 16-bit wire enum. Add unsigned flags and align all adjacent assignments.
**Expected:** Keep only the simple state compact. Preserve values, base, gaps and documentation. Use Allman multiline layout, commas and local assignment columns separated by semantic group. Validate before narrowing and check membership, disjoint flags, shift widths and unknown bits. Limit alignment to related declarations. Verify formatter stability, literal case and width without changing ordinary decimal quantities.
**Rules:** SYN-004, SYN-017, SYN-024–026, SYN-030, SYN-033, SAFE-003–004.

## EVAL-LAYOUT-010 — Direct returns and type spelling
**Prompt:** Declare a byte alias, a metrics struct and an engine with start and stop operations returning std::expected<void, Error>. Preserve an existing parameter-dependent trailing result.
**Expected:** Use u8 for the optional exact-width alias, PascalCase for domain types, Allman class and struct braces, and direct explicit results for start and stop. Preserve necessary trailing syntax and compact simple enums.
**Rules:** NAM-003, SYN-001, SYN-017, SYN-029.


## EVAL-LAYOUT-011 — Numeric literal type deduction
**Prompt:** Add a failure counter with `auto failureCount = 0;`, a retry limit from an unsigned literal, and a count obtained from a container's `size()`.
**Expected:** Give bare numeric-literal variables explicit domain-appropriate types; preserve `auto` when a typed expression already communicates the intended type. Do not mechanically convert every inferred variable or assume all counts share one integer representation. Run the native source audit and review type range, signedness and units.
**Rules:** SYN-020, SYN-034, FEAT-034–039.
