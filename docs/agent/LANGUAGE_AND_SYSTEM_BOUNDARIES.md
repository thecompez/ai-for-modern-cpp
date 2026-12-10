# Language And System Boundaries

Canonical rules: MOD-013–MOD-014, ATTR-005, FEAT-012–FEAT-017.
Reviewed 2026-12-10. Use with the feature gates, safety, architecture and
platform policies. Prefer modern facilities when their semantics match;
do not treat older valid mechanisms as deprecated without evidence.

## MOD-013 / MOD-014 — Declaration Identity And Module Ownership

References: [conflicting declarations](https://cppreference.com/cpp/language/conflicting_declarations#Multiple_declarations_of_the_same_entity),
[module ownership](https://cppreference.com/cpp/language/modules#Module_ownership),
[standard module unit rules](https://eel.is/c++draft/module.unit),
[basic.link](https://eel.is/c++draft/basic.link).

A named module is an attachment boundary, not a namespace. Keep an entity
attached to its owning named module, including its declarations and definition.
Import that module at consumers; never reproduce a foreign forward declaration
in another module purview. A namespace name may occur in multiple modules.
Consult the standard's exceptions, including namespace definitions and
language-linkage declarations attached to the global module; the global
module fragment is not the named module purview.

**Correct (three distinct translation units):**

```cpp
// project_types.cppm
export module project.types;

export namespace project {

struct Record final {
    int value{};
};

int read(const Record& record);

}
```

```cpp
// project_types.cpp
module project.types;

namespace project {

int read(const Record& record)
{
    return record.value;
}

}
```

```cpp
// project_client.cppm
export module project.client;

import project.types;

export namespace project {

int consume(const Record& record);

}
```

**Incorrect:** declaring project::Record anew in project.client to avoid the
import, or defining project.types' read in project.client. A matching spelling
does not establish the same entity. Avoid dependency cycles by extracting a
genuinely shared owner, not duplicating foreign declarations.

Before adding overloads compare canonical parameter types (aliases and
parameter adjustments), object parameters, template parameters, constraints
and target scope. Match return type, noexcept and required declaration
properties in redeclarations. Different return types alone do not overload
ordinary functions. Reuse the identical constraint spelling/order for
redeclarations; logical equivalence need not imply redeclaration equivalence.
Do not repeat default arguments. Check reachable declarations and ODR across
translation units; an ill-formed program may require no diagnostic. C++26
name-independent underscore declarations are narrow exceptions, not a
license to introduce arbitrary duplicate names or bypass repository naming.
Probe __cpp_placeholder_variables if deliberately using that feature.

## ATTR-005 / FEAT-012 — Migration And Deleted Operations

References: [deprecated attribute](https://cppreference.com/cpp/language/attributes/deprecated),
[deleted functions](https://cppreference.com/cpp/language/function#Deleted_functions),
[P2573R2 deletion reasons](https://wg21.link/P2573R2).

Use deprecation for an intentional compatible transition; use deletion for
an operation that must be rejected by the compiler. These are distinct from
removal from the C++ standard or removing a published project ABI symbol.

```cpp
int parseVersion(std::string_view input);

[[deprecated("Use parseVersion(input) instead.")]]
int parseLegacyVersion(std::string_view input);

struct UniqueResource final {
    UniqueResource() = default;
    UniqueResource(const UniqueResource&) = delete;
    UniqueResource& operator=(const UniqueResource&) = delete;
};
```

The latter illustrative type also has no implicitly generated move operations;
a real owning resource must explicitly design move/destruction as needed or
use a Rule of Zero owner. Prefer deletion to private undefined copy operations.
A deleted overload participates in overload resolution; if selected, use is
ill-formed. It is not equivalent to constraining an overload out of the set.
Use dependent requires expressions or traits for negative tests. Put explicit
deletion on the first declaration as required, with standard exceptions.
C++26 draft permits a reason string, for example:

```cpp
void setPort(double) = delete("Use an explicitly validated integer port.");
```

Probe __cpp_deleted_function and actual syntax; use plain = delete with
an explanatory Doxygen comment on earlier toolchains. A later unannotated
declaration does not reverse deprecation. Keep a migration plan, preserve
required ABI, and avoid blanket warning suppression.

## FEAT-013 — Input / Output

Reference: [I/O library](https://cppreference.com/cpp/io).

| Facility | Appropriate use | Required checks |
|---|---|---|
| std::print / std::println (C++23) | Formatted console or FILE output; SYN-023 | Literal format templates, error handling, explicit encoding and bounded output |
| std::format / std::format_to (C++20) | Produce text or write to a suitable output iterator | Capacity, allocation, lifetime, exceptions; format_to is not inherently bounded |
| std::ifstream / ofstream / fstream | Owning file streams | Open/read/write/close failures, short reads, binary/text modes, byte limits and trust boundaries |
| std::stringstream | Owning/growing stream buffer | Allocation, locale and size; choose from_chars/to_chars for appropriate numeric protocols |
| std::spanstream / ispanstream / ospanstream (C++23) | Stream interface over caller-owned fixed storage | Buffer lifetime, capacity, stream failure and actual written span; no implicit growth or C-string termination |
| std::osyncstream (C++20) | Grouped writes from cooperating writers to a shared stream buffer | All relevant writers must use compatible synchronized wrappers; not a general data-race or logging-order guarantee |
| Native I/O or C stdio | Required OS, device or ABI integration | RAII, partial I/O, error mapping, platform boundary, synchronization and durability policy |

Prefer explicit errors over treating EOF, failbit and badbit interchangeably.
Validate length conversions to streamsize before I/O. Check results even
after successful opening. Explicitly close/check when output failure must
be reported; destructor cleanup alone cannot report a write failure to
the caller. flush/endl and successful close are not durable storage
guarantees. File replacement, fsync and atomicity are platform-level contracts.
Never mix stdio and C++ I/O casually or change sync_with_stdio after I/O
has started. Input parsing, terminal control characters and log redaction
remain separate concerns. Streams are not deprecated; retain them for
legitimate stream-based interfaces. See FEAT-005 for removed strstream.

## FEAT-014 — Typed Time, Calendar And Clocks

Reference: [chrono](https://cppreference.com/cpp/chrono).

Use std::chrono::duration and time_point in APIs rather than a naked integer
with implied units. Use std::chrono::steady_clock for elapsed durations,
timeouts and monotonic deadlines; system_clock/sys_time for wall-clock
instants, storage and exchange with explicit precision. high_resolution_clock
need not be steady. Do not compare or subtract time points from unrelated
clocks. Validate ranges before casting durations; integral conversions can
truncate or overflow. Choose floor, ceil or round intentionally.

Use year_month_day, sys_days, weekday and calendar arithmetic for civil
Gregorian dates (C++20); check .ok() before converting invalid dates.
Use local_time, time_zone, zoned_time and the timezone database for local
civil time when supported. Handle ambiguous/nonexistent DST times explicitly
and document tzdb availability, updates and policy. UTC instants and local
civil dates are different types of information. A calendar day is not
always 24 elapsed hours in a local timezone. Non-Gregorian calendars need
explicit domain adapters; chrono does not implement all calendar systems.
Do not use raw time_t or localtime/ctime for new domain APIs merely by habit;
isolate required legacy boundaries and handle range/thread-safety.

```cpp
using namespace std::chrono_literals; // Narrow function-local scope only.

const auto deadline = std::chrono::steady_clock::now() + 250ms;
const auto date = std::chrono::year{2026} / std::chrono::December / 10;
if (!date.ok()) {
    return std::unexpected(DateError::InvalidDate);
}
```

Probe actual chrono timezone, formatting and parsing implementation;
calendar support alone does not prove timezone support.

## FEAT-015 — Literal Encoding, Ownership And Raw Strings

Reference: [string literals](https://cppreference.com/cpp/language/string_literal).

Ordinary literals use the ordinary literal encoding, not guaranteed UTF-8.
Use u8 literals (char8_t arrays since C++20), u/U for UTF-16/32 code units,
and L only for an explicit wchar_t/native boundary. A code unit is not
necessarily a code point or grapheme. Choose explicit validated transcoding;
do not cast away const or char8_t semantics. Literal objects have static
storage duration; do not modify them or rely on distinct addresses or
pointer equality as text equality.

Raw literals improve readability for fixed regex, SQL, JSON and multiline
text with backslashes; use a custom delimiter when necessary. They do not
escape untrusted input or make an SQL query safe. Use bound SQL parameters
and real encoders for external data. Preserve whitespace inside raw
literals; use a consistent prefix for adjacent literals. C++23 tightened
mixed-kind concatenation; consult compatibility guidance. Use explicit
length or the standard string-view literal suffix to preserve embedded NULs:

```cpp
constexpr std::string_view bytes{"a\0b", 3};
constexpr std::string_view pattern = R"rx(\d{2}-\d{2})rx";
static_assert(bytes.size() == 3);
```

std::string_view::data() does not promise NUL termination for a slice.
A C API taking a C string needs valid termination and an explicit policy
for embedded NULs. Borrow only as long as the owner survives.

## FEAT-016 — Diagnostics And Stack Frames

Reference: [stacktrace_entry](https://cppreference.com/cpp/utility/stacktrace_entry).

Use std::source_location (C++20) for caller context and std::stacktrace
(C++23) for bounded capture when the diagnostic value warrants it.
Feature-test __cpp_lib_stacktrace, then compile and link a real target
probe (some standard libraries need extra link support). Limit frame
count and diagnostic rate; capture on selected failure/debug paths rather
than every request. A stacktrace_entry is empty or denotes a frame.
Check bool conversion; description(), source_file() and source_line()
can yield unavailable information. Symbolization may allocate or throw;
do not assume signal safety, complete frames, stable addresses or
cross-process identity. Avoid raw addresses and build paths in public logs.
Keep authorization/error propagation independent of tracing and ensure
diagnostics do not replace the original error. Use a no-trace fallback
if unsupported.

## FEAT-017 — Assembly And Intrinsics

Reference: [asm declaration](https://cppreference.com/cpp/language/asm).

asm is conditionally supported with implementation-defined semantics, not a
portable acceleration mechanism. The C++26 draft grammar permits a balanced
token sequence rather than requiring only a string literal; this does not
standardize compiler-specific operand syntax or ISA semantics.

Prefer a correct portable algorithm, optimize compiler flags and
auto-vectorization, then standard SIMD/bit operations, then intrinsics.
Only consider assembly if those cannot satisfy an actual need (such as
a necessary device/ABI instruction or a measured hotspot). Isolate code
in an architecture/compiler-specific implementation unit; document ABI,
register/flags, constraints, clobbers, alignment, memory effects, CPU
feature detection and dispatch. Preserve equivalent portable behavior for
supported fallback targets. Test with optimized builds and representative
inputs; inspect emitted code and measure equivalent workloads when
performance motivates the change. Do not assume asm volatile or a
compiler memory clobber establishes interthread synchronization; use
the C++ memory model and appropriate atomics or audited platform protocols.

## Verification

The portable executable [fixture](../../tests/system_boundaries_tests.cpp)
covers deleted overloads, chrono calendar and unit arithmetic, literal
length/encoding, and fixed/synchronized stream behavior when the library
feature macros are available. The fixture reports unsupported stream
facilities explicitly. Optional platform
assembly, draft deletion reasons, timezone databases and stacktrace
symbolization require separate target-specific evidence. Existing
module consumer tests exercise the canonical module interface; they are
not an exhaustive ODR/redeclaration proof. Use negative compile tests
for new cross-module ownership contracts when applicable.
