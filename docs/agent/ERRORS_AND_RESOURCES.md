# Errors And Resource Ownership

Use this guide for failure modeling, ownership, files, sockets, handles,
threads, locks, timers, and temporary resources. Canonical rules: `ERR-*` and
`RES-*`. For numeric limits and budgets apply [CST-001–014](CONSTRAINTS_AND_RESOURCES.md).
Distinguish invalid data from genuine resource exhaustion, an approved quota,
conflict, deadline or cancellation; do not conflate them to simplify an API.

## Failure Decision Table

| Situation | Mechanism |
|---|---|
| Expected parse, lookup, validation, or I/O failure | `std::expected<T, E>` |
| Value may legitimately be absent without an error | `std::optional<T>` |
| Constructor cannot establish its invariant | Exception or validated factory |
| Programmer violated an internal invariant | Assertion, contract, or exception according to subsystem policy |
| Process cannot continue safely | Translate at composition boundary and return failure |

Errors should carry enough structure for the caller to decide what to do. Avoid
logging deep inside reusable modules unless logging is the module's explicit
responsibility.

## `std::expected` Shape

Prefer a meaningful error type over an unexplained string when callers need to
branch on failure.

```cpp
enum class ParseErrorCode { EmptyInput, InvalidFormat };

struct ParseError final {
    ParseErrorCode code;
    std::string message;
};
```

## RAII Ownership

Every acquire operation must have one deterministic owner. Cleanup belongs in
that owner's destructor, not in every caller. If resources have interdependent
lifetimes, review declaration order, cancellation and join under
[MDL-005](DATA_MODELING.md#mdl-005--lifetime-resource-order-and-shutdown).

```cpp
class NativeHandle final {
public:
    explicit NativeHandle(void* handle) noexcept;
    ~NativeHandle();

    NativeHandle(const NativeHandle&) = delete;
    auto operator=(const NativeHandle&) -> NativeHandle& = delete;

    NativeHandle(NativeHandle&& other) noexcept;
    auto operator=(NativeHandle&& other) noexcept -> NativeHandle&;

private:
    void* m_handle {};
};
```

The raw representation is acceptable only because it is isolated behind an
ownership abstraction at a low-level boundary.

Prefer a value owner, then `std::unique_ptr` with the matching deleter for
an appropriate pointer resource. Use shared ownership only when lifetime
is genuinely shared. A reusable descriptor, lock or transaction needs its
own RAII contract. Establish ownership immediately, even during partial
construction. Expose an explicit checked commit or close for reportable
errors and keep destruction nonthrowing. Test acquisition failure, transfer,
early return, cancellation and unwinding for leaks and double releases.

**Compliant local rollback** for a borrowed transaction with nonthrowing
rollback, where the implementation provides the Library Fundamentals TS
header `<experimental/scope>` and the exact API has been verified.

```cpp
std::experimental::scope_exit rollback{[&transaction]() noexcept {
    transaction.rollback();
}};
transaction.commit(); // Throws on failure.
rollback.release();
```

Do not assume portable `std::scope_exit` in C++23 or C++26. Prefer a standard
RAII owner that fits the operation, or the verified transaction wrapper
whose destructor rolls back unless committed. A manual release after a
potentially throwing operation is noncompliant.

## Ownership Review Questions

1. Who releases the resource?
2. Can two objects believe they own it?
3. What happens during exceptions or early returns?
4. Are move and copy semantics correct?
5. Is a borrowed view able to outlive its owner?
6. Does asynchronous work retain valid state?

If any answer is unclear, the ownership design is incomplete.

## Security, Lifetime And C++20+ Additions

For secure parsing, checked lengths, borrowed views, async tasks, checked
C++26 arithmetic, foreign-output-pointer adapters, contract semantics and
STL hardening, read [`SAFETY_AND_LIFETIME.md`](SAFETY_AND_LIFETIME.md).
Its `SAFE-*` rules extend `ERR-*` and `RES-*` without replacing them.

In particular, `std::jthread` joins after requesting **cooperative** stop;
its destructor can block forever if work cannot stop. Coroutines must keep
by-reference parameters alive across every suspension. `std::out_ptr` must
adopt C handles using the matching deleter and error contract.

`std::expected` is a structured recovery channel, not permission to ignore
a result or fabricate success. C++26 contract assertions may be ignored by
the selected evaluation semantics, so authorization and input validation
remain ordinary checked runtime operations.
