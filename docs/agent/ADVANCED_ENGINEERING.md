# Advanced C++ Engineering — Capability And Evidence

FEAT-021–025, SAFE, PERF, ARC, TST-011. This guide extends existing
contracts rather than imposing C++26-only facilities on every project.

## Concurrency and structured asynchronous work

Define the owner of each task, execution context, cancellation path, deadline,
completion/error/stopped semantics, maximum in-flight work and queue capacity.
Choose synchronization before tuning memory order. Mutex/RAII and condition
variables are the baseline; publish with release/acquire only when the
happens-before relationship and object lifetime are proved. Relaxed atomics
do not order unrelated data. Test shutdown, saturated queue, repeated stop,
failure and cancellation races; never detach work borrowing destroyed state.
Do not block an event-loop or a scheduler needed by completion.

Use std::jthread and stop_token for a scoped thread owner. C++26 sender/receiver
(std::execution, __cpp_lib_senders >= 202406L for the initial standardized
family) composes value/error/stopped completion; connect/start creates
operation-state lifetime obligations. Test the exact just/sync_wait API,
not mere <execution> presence. Later revisions of senders and task/async scope
require their own probes. Do not conflate classic execution policies with
senders. Preserve a scoped fallback, not an unbounded detached task.
See https://cppreference.com/cpp/execution.

## Memory resources and numeric layouts

PMR objects borrow a memory_resource; declare resource owners before clients
and destroy clients first. A monotonic resource reclaims storage in bulk;
do not release while containers/views still refer to allocated objects.
Treat upstream choice, alignment, propagation, allocator equality and
allocation failures as contracts. Measure allocations and peak resident
memory; an arena does not provide object destruction or synchronization.

For mdspan (C++23, __cpp_lib_mdspan >= 202207L for the original facility),
prove extent multiplication and required span size against live storage.
Choose layout_right/layout_left/layout_stride deliberately. A view neither
owns memory nor establishes valid bounds. For linalg (C++26,
__cpp_lib_linalg >= 202311L for the initial BLAS family) probe the exact
algorithm and signature; later revisions can require larger macro values.
Document shape, overlap, layout/accessor, floating error, finite values
and reduction semantics. Compare an independently computed scalar oracle.
C++29 mdspan copy/fill is a later facility, not C++26.
See https://cppreference.com/cpp/container/mdspan and
https://cppreference.com/cpp/numeric/linalg.

## Compile-time and ABI

For reflection verify compiler language and library macros, exact syntax
and runtime/compile-time contracts. Initial P2996 support was advertised
with 202506L; revisions of the proposal can advance macros (consult the
feature table for the exact facility). Keep explicit constexpr tables
when unsupported, measure compilation time, instantiation count and
binary size; do not generate arbitrary public ABI or runtime serialization
from unreviewed reflected metadata. C++29 proposals remain provisional.
See https://cppreference.com/cpp/meta/reflection and
https://cppreference.com/cpp/feature_test.

Use C ABI with fixed-width fields, opaque handles and paired allocation/free
ownership at versioned plugin/FFI boundaries when stable interoperability
is required. No C++ exceptions across C ABI, no STL layouts or compiler
private objects in wire protocols, no allocator mismatch. Record symbol
visibility, versioning, calling convention, endian/encoding and ownership.
Test independently built producer/consumer and unsupported versions;
separate source/ABI/runtime evidence per toolchain, WASM and Rust FFI. See
[implementation hiding](LIBRARY_AND_SDK_DESIGN.md#implementation-hiding-mdl-007)
for when to use PImpl rather than ordinary value composition.

## Verification and build engineering

Pair edge/negative and deterministic randomized differential tests with
an independent oracle. For property-based tests state the invariant and
record seed/input; for fuzzing use bounded input and isolate the runner;
never claim coverage of every input. Mutation tests deliberately change a
fixture or oracle input and require the expected gate to reject it, not
just any failure. Pin compiler, dependencies and build configuration;
record compile and link inputs, cache and artifact digests. Compare
reproducible outputs under controlled paths/timestamps rather than merely
requiring clean builds. Use PGO/LTO only with representative profiles,
separate safety runs and measured regression gates. For supply chain,
inventory transitive dependencies, lock versions, verify hashes/signatures
where appropriate and retain SBOM/attestation for releases. Do not execute
unreviewed dependency scripts automatically.

The advanced reference covers a bounded stop-aware queue, acquire/release
publication, PMR resource exhaustion, checked offset differential tests,
and separate exact feature probes for mdspan/linalg/senders/reflection.
Optional probes report missing support and do not claim the entire
facility or C++29 conformance. Full sanitizer, target and release
qualification remains separate.
