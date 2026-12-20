# C++20–C++26 Compatibility And Modernization Catalogue

Canonical: FEAT-005, FEAT-011. Reviewed 2026-12-10.
This is a maintained migration catalogue, not an exhaustive reproduction of
ISO C++. C++26 entries refer to the revised draft and may change before
publication. The live working draft can include C++29 changes; do not infer
the introduction edition from its current Annex D alone.

## Status And Required Workflow (FEAT-011)

- **D**: deprecated, still specified for the cited edition; avoid new uses.
- **R**: removed from the cited edition; extensions may still accept it.
- **C**: changed semantics or compatibility, not necessarily deprecated.
- **U**: undeprecated; do not falsely warn that the feature is deprecated.
- **P**: repository preference, not an ISO deprecation.
- **Draft**: C++26 candidate, verify actual compiler/STL and standardization.

Audit affected project-owned C++ and interfaces; resolve each relevant case
against the actual selected standard, upstream paper and target. Record the
location, status/edition, replacement, semantic/API/ABI impact, and evidence.
Use compiler warnings (e.g. -Wdeprecated-declarations and supported
-Wdeprecated diagnostics), compile probes, targeted search and review.
Do not suppress a warning globally or perform blind text replacement.
Do not modify vendored, generated or external ABI sources without approval;
isolate unavoidable compatibility adapters and document exit criteria.
Preserve runtime validation, ownership, exception safety and behavior.
For broader audits traverse all edition compatibility annexes and the
current Annex D, including defect reports; keep uncovered items explicit.

## FEAT-005 — Language compatibility

| Old facility / change | Status | Preferred migration / caveat |
|---|---|---|
| Dynamic exception lists throw(T...) | R17 (legacy baseline) | Use ordinary potentially throwing functions, truthful noexcept or typed recoverable errors; old unexpected behavior is not equivalent to noexcept. |
| Empty exception specification throw() | R20 | noexcept; verify termination and function type expectations. |
| Implicit this capture with [=] | D20 | Explicit [this], [=, this] or [*this] when copying the object is intended; prove lifetime. |
| Non-local exposure of TU-local entities | D20; ill-formed in importable module unit | Move private helper to implementation or use a reachable non-TU-local type with correct linkage; consult basic.link. |
| Built-in comparison of two array operands | D20, R26 draft (P2865R6) | std::ranges::equal or lexicographical comparison for contents; explicit pointer conversion only for intended address comparison. |
| Arithmetic mixing distinct unscoped enums or enum and floating point | D20, R26 draft (P2864R2) | Scoped enums and explicit validated conversions (std::to_underlying C++23 where appropriate). |
| volatile ++/--, value-used assignments, top-level volatile function params/returns, volatile structured bindings | D20; precise rules in Annex D | Do not use volatile for thread synchronization; use atomics/locks. Preserve MMIO/ABI requirements and evaluate operation-specific status; do not remove volatile indiscriminately. |
| Volatile compound assignment | U23 for specified operators (P2327R1) | Do not classify all volatile operations as removed; check exact operation and hardware semantics. |
| Unparenthesized comma expression in subscript | D20, C23 | a[(i, j)] only if sequencing/comma result intended; a[i, j] may now mean multidimensional operator[]. Prefer separate statements where clearer. |
| C++20 aggregate with user-declared constructor | C20 | Defaulted constructor also prevents aggregate status; retain aggregate only for passive records, otherwise use encapsulated construction. |
| UTF-8 literals u8 and filesystem UTF-8 results | C20 | char8_t / u8string instead of char / string; define encoding boundaries, never reinterpret as validation. |
| Mixed wide string literal concatenation and invalid wide multichar/non-encodable literals | R23 | Use consistent prefixes and explicit encoding/conversion. |
| User-defined literal suffix declaration separated by whitespace | D23 (CWG2521) | operator""_suffix without whitespace before suffix. |
| Redundant template disambiguator in certain qualified template-template arguments (T::template C without argument list) | D23 (P1787R6) | T::C in contexts where template name is assumed; preserve required template disambiguation before dependent template-id and probe support. |
| Non-comma-separated C variadic ellipsis (int...) | D26 draft (P3176R1) | int, ...; do not confuse with a template parameter pack. Prefer typed variadic templates outside C ABI. |
| Returning reference bound to a temporary | C26 draft (P2748R5) | Return owning value or reference to storage proven to outlive caller. |
| New reflection operator ^^, contract_assert and reserved macro names | C26 draft | Audit name/token collisions; separate tokens deliberately, rename macros/identifiers rather than redefine keywords. |
| Implicit copy special members with certain user-declared copy/destructor | D11, retained | Rule of Zero or explicitly design copy/move/delete; no blanket defaulting for owners. |
| Out-of-class redundant static constexpr member redeclaration | D17, retained | Inline constexpr member definition in class; verify ODR and linkage. |

## Library removed in C++20 (including prior deprecations)

| Legacy | Status | Replacement / caveat |
|---|---|---|
| std::uncaught_exception | R20 | std::uncaught_exceptions; compare counts for scoped exception-aware cleanup. |
| std::result_of / result_of_t | R20 | std::invoke_result_t<F, Args...>, std::is_invocable or requires; check argument categories. |
| std::is_literal_type / is_literal_type_v | R20 | Test actual required constexpr expression; no general equivalent trait. |
| Adaptable function typedefs and legacy helpers (unary_function, binary_function already R17; not1/not2, unary_negate/binary_negate and remaining typedef support R20) | R17/R20 | Lambdas, std::not_fn, std::invoke and concepts; preserve forwarding and lifetime. |
| Legacy std::allocator members pointer, const_pointer, reference, const_reference, rebind, address, construct, destroy, max_size; allocate with hint | R20 | allocator_traits, pointer_traits, addressof, construct_at/destroy_at as applicable; keep allocator-aware customization. |
| Explicit std::allocator<void> specialization | R20 | Use allocator for actual element type and allocator_traits for rebinding. |
| Explicit std::allocator operator!= overload | R20 | C++20 rewritten comparison from operator==; audit overload/address-of usage. |
| std::raw_storage_iterator | R20 | RAII containers or uninitialized algorithms with exception-safe destruction. |
| std::get_temporary_buffer / return_temporary_buffer | R20 | vector or scoped allocator with explicit allocation and object lifetime. |
| std::shared_ptr::unique | R20 | Explicit ownership protocol; use_count()==1 is not a thread-safe uniqueness proof. |
| <ccomplex>, <ctgmath>, <ciso646>, <cstdalign>, <cstdbool> | R20 | <complex>, <cmath>; remove vacuous compatibility headers; use native bool, alignas, alternative tokens. |
| std::iterator_traits<void*> and function-pointer nested types | C20 | Constrain actual iterator operations/categories; do not treat noniterable pointers as iterators. |
| Stream insertion of mismatched wide/UTF code units | C20 | Explicit validated encoding conversion, not accidental address/integer formatting. |
| list/forward_list remove, remove_if, unique result | C20 | Now return count; audit function type and cross-version ABI assumptions. |

## Library deprecated in C++20 or C++23, with later outcomes

| Legacy | Status | Replacement / caveat |
|---|---|---|
| std::is_pod / is_pod_v | D20 | Specific traits (is_trivial or more precise operation traits, is_standard_layout, is_trivially_copyable) according to actual requirement; is_trivial itself deprecated in C++26 draft. |
| std::rel_ops | D20 | Defaulted == and <=> or explicitly correct comparison operators. |
| std::move_iterator::operator-> | D20 | Use dereference/explicit member access as required, preserve value category. |
| Volatile tuple/variant type trait specializations | D20 | Inspect cv/ref semantics; remove volatile only when actually safe and appropriate, not by casting volatile hardware accesses away. |
| Free atomic access functions taking shared_ptr pointer | D20, R26 draft (P2869R4) | std::atomic<std::shared_ptr<T>> and its members; audit all access paths and ordering. Ordinary free functions for atomic<T>* are not the same API. |
| std::basic_string::reserve() with no argument | D20, R26 draft (P2870R3) | shrink_to_fit if desired (nonbinding); reserve(n) remains valid for capacity. |
| std::filesystem::u8path | D20 | path from validated u8string/char8_t input; preserve native encoding behavior. |
| std::atomic_init, ATOMIC_VAR_INIT | D20 | Direct initialization of std::atomic<T>; ensure safe publication. Do not confuse with ATOMIC_FLAG_INIT. |
| Volatile atomic operations on types not always lock-free | D20 | Nonvolatile atomic object or hardware-specific boundary; do not assume lock freedom. |
| UTF conversion locale facets codecvt<char16_t/char32_t, char/char8_t, mbstate_t> | D20 (check exact specialization) | Explicit checked Unicode conversion at the Qt/ICU/platform boundary; not all locale codecvt facets removed. |
| std::aligned_storage / aligned_union | D23 (P1413R3) | Owning types/variant first; if raw storage required, alignas(T) std::byte storage[sizeof(T)] and explicit construction/destruction, or correctly aligned maximum storage. |
| std::numeric_limits::has_denorm, has_denorm_loss and float_denorm_style | D23 (P2614R2; check exact member) | Do not assume a universal one-to-one trait; assess actual numeric requirement and denorm_min/runtime floating-point behavior. |
| std::allocator<T>::is_always_equal | D23, R26 draft (P2868R3) | allocator_traits<Allocator>::is_always_equal, correct stateful allocator semantics. |
| std::pmr::polymorphic_allocator::destroy | U26 draft (P2875R4) after D23 | Valid again in draft; allocator_traits::destroy remains generic option. |
| ENODATA, ENOSR, ENOSTR, ETIME and matching errc enumerators | D23 (P2790R0) | Use domain-appropriate error codes and isolate POSIX STREAMS-specific compatibility; do not silently remap errors. |
| C compatibility .h headers previously deprecated | U23 (P2340R1) | Prefer corresponding C++ headers in C++ where suitable; C compatibility headers are not all deprecated, and removal of vacuous c-prefixed headers is a different rule. |
| Garbage collection/reachability API (declare_reachable, undeclare_reachable, declare_no_pointers, undeclare_no_pointers, get_pointer_safety, pointer_safety) | R23 (P2186R2) | RAII and explicit ownership/resource reclamation; no equivalent GC API in standard C++. |

## C++26 draft additional migration and remaining legacy

| Legacy | Status | Replacement / caveat |
|---|---|---|
| <codecvt> Unicode conversion utilities, codecvt_utf8, codecvt_utf16, codecvt_utf8_utf16, codecvt_mode | R26 draft (D17; P2871R3) | Use explicitly validated Qt/ICU/platform transcoding; text_encoding identifies encoding, it is not a transcoder. Do not conflate with every std::codecvt facet in <locale>. |
| std::wstring_convert / wbuffer_convert | R26 draft (D17; P2872R3) | Explicit owning conversion adapter with clear errors and bounds. |
| <strstream> / istrstream / ostrstream / strstream / strstreambuf | R26 draft (D98; P2867R2) | C++23 spanstream for fixed external buffers; stringstream for owning/growing storage; preserve buffer lifetime and termination semantics. |
| std::is_trivial / is_trivial_v | D26 draft (P3247R2) | Select is_trivially_copyable, is_trivially_default_constructible or other exact traits; no blanket substitution. |
| std::memory_order::consume, memory_order_consume and kill_dependency | D26 draft | Acquire for former consume loads; remove kill_dependency only after auditing synchronization and data dependency. |
| std::visit_format_arg | D26 draft | basic_format_arg::visit where supported; preserve format argument lifetime. |
| std::asctime / std::ctime | D26 draft | chrono and explicit formatting/timezone policy; avoid shared static buffers. |
| filesystem::path::string() / generic_string() | D26 draft | Use native(), explicit UTF encoding or display/native-encoded observers as appropriate; probe final observer spelling (LWG4512). |
| Signed/unsigned char narrow stream insertion/extraction overloads | Deprecated in consulted working draft (P3154R3); do not assume C++26 adoption | Distinguish numeric bytes, character text and binary I/O; use explicit conversion or bounded read/write. |
| vector<bool> special swap | D26 draft for static overload (P3612R1) | Normal suitable proxy-aware ranges/iterator swap; do not replace all vector<bool> use blindly. |
| std::iterator base class | D17, still in consulted draft | Declare appropriate iterator aliases/concepts and actual operations; no universal removal claim. |
| std::strtok in freestanding library | R26 draft from freestanding requirements (P2937R0), not hosted removal | Use explicit bounded tokenization or ranges; no global parsing state. |
| std::make_format_args accepting rvalues | C20 defect report (P2905R2) | Keep argument storage alive and pass lvalues; format_args borrows its arguments. |
| Floating-point std::to_string / to_wstring formatting | C26 draft | For stable output use explicit format precision/locale or to_chars; test persisted/text protocol behavior. |
| std::istream::ignore delimiter overload | C26 draft | Match intended char or traits::int_type delimiter; verify EOF behavior. |

Annex D also lists deprecated C macros: FLT_HAS_SUBNORM, DBL_HAS_SUBNORM,
LDBL_HAS_SUBNORM and DECIMAL_DIG (D26 draft, P3348R4); INFINITY and NAN
from <cmath> are deprecated there, with <cfloat> support in C++26.
__bool_true_false_are_defined was deprecated in C++23 (P2790R0);
__alignas_is_defined and __alignof_is_defined were deprecated in C++23
and are absent from the C++26 draft Annex D after the C23 update.
Prefer precise numeric_limits facilities, explicit floating-point behavior
checks, native bool, alignas and alignof. For these macros
and other narrow locale/volatile overloads, inspect
the exact subsection and edition paper rather than applying an unsourced
global rule. New C++29-only draft changes, such as unprefixed octal literal
deprecation, must not be mislabeled as C++26.

Return syntax alone is not modernization. Review paired declarations and
definitions under SYN-001; preserve lookup, qualifiers, overloads, constraints,
ABI and behavior. See [SYNTAX_AND_STYLE.md](SYNTAX_AND_STYLE.md).

## Valid but prefer a modern alternative (P, not deprecation)

| Existing idiom | Prefer where suitable | Caveat |
|---|---|---|
| SFINAE enable_if, detection idiom, tag dispatch | concepts/requires, if constexpr | Still valid; preserve overload ordering and specialization. |
| Recursive template indexing, tuple plumbing | C++26 pack indexing/expansion/reflection | Only when supported, simpler and correctly constrained; no forced churn. |
| Preprocessor constants/type/function emulation | constexpr, inline variables, templates, modules | Real preprocessing and ABI boundaries remain legitimate. |
| Hand-written relational operator boilerplate | Defaulted comparisons | Domain equality/order must match fields. |
| Pointer/count or iterator pairs | span/ranges | Borrowed lifetime and extents remain explicit. |
| Manual pair.first/second and std::get chains | Structured bindings | Preserve reference/value category. |
| Manual erase-remove | std::erase / std::erase_if C++20 | Match container semantics and invalidation. |
| find(x) != end() for membership | contains (C++20 associative, C++23 string) | When no iterator or position is needed. |
| std::bind for simple partial application | Lambda or bind_front (C++20)/bind_back (C++23) | std::bind is not deprecated; evaluate forwarding/placeholders. |
| Raw owning allocation and manual cleanup | RAII, unique_ptr, containers | Do not change ownership/ABI without analysis. |
| String-stream formatted console output | std::print/println C++23 per SYN-023 | Streams remain valid for stream-based interfaces. |
| C-style casts or typedefs | Named casts and using aliases | Existing language features remain valid; repository rules apply. |
| Hand-written result flags/sentinel pairs | expected, optional, variant | Match absence, alternatives and failure meanings. |
| Manual thread join protocols | jthread/stop_token when appropriate | Cancellation cooperative; preserve shutdown guarantees. |
| Ad hoc numeric narrowing and overflow | in_range, cmp_* and checked arithmetic | Saturation is not checked arithmetic; verify before operations. |

## Sources and update procedure

- Edition overview: [C++20](https://cppreference.com/cpp/20),
  [C++23](https://cppreference.com/cpp/23),
  [C++26](https://cppreference.com/cpp/26), and
  [compiler support](https://cppreference.com/cpp/compiler_support).
- Working draft [Annex D](https://eel.is/c++draft/depr),
  [C++17→20 compatibility](https://eel.is/c++draft/diff.cpp17),
  [C++20→23 compatibility](https://eel.is/c++draft/diff.cpp20),
  [C++23→current draft compatibility](https://eel.is/c++draft/diff.cpp23).
  These are living sources; cross-check edition status with WG21 papers.
- [P2139R2](https://wg21.link/P2139R2) and
  [P2863R9](https://wg21.link/P2863R9) are useful Annex D review histories,
  with a revision snapshot at [N5050 Annex D](https://timsong-cpp.github.io/cppwp/n5050/depr),
  not proof that every suggested removal was adopted.
- Adopted-paper references in the tables can be followed through
  https://wg21.link/ plus the paper identifier.
- Feature-specific references and adoption guidance:
  [MODERN_LANGUAGE.md](MODERN_LANGUAGE.md).
- Specific source checks: [u8path](https://cppreference.com/cpp/filesystem/path/u8path),
  [visit_format_arg](https://en.cppreference.com/cpp/utility/format/visit_format_arg),
  [raw_storage_iterator](https://en.cppreference.com/cpp/memory/raw_storage_iterator),
  [get_temporary_buffer](https://en.cppreference.com/cpp/memory/get_temporary_buffer),
  [LWG4512](https://cplusplus.github.io/LWG/issue4512).

On each standard update, compare the published/draft edition and Annex D
against this table, verify each changed status and replacement, add relevant
examples/evals and update the knowledge contract. Do not treat deprecated
warnings as proof of exhaustive coverage; compiler implementations differ.
