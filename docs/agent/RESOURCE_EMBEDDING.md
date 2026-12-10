# C++26 Resource Embedding

Apply FEAT-019/020, SEC and build policies. Sources:
https://cppreference.com/cpp/preprocessor/embed
https://wg21.link/P1967R14
https://eel.is/c++draft/cpp.embed
The living draft can contain post-C++26 features; offset is C++29, not a
portable C++26 parameter.

## When to embed

#embed is a preprocessing directive producing integer initializer tokens
from a translation-environment resource. It is not a runtime I/O API or
a resource compression, encryption, validation or serialization mechanism.
Use it for small immutable lookup tables, test vectors, binary protocol
constants, precompiled assets or bootstrap resources shipped with the
artifact. Compare binary footprint, compile/link time, update frequency,
packaging and runtime startup against external resources or platform
resource systems (e.g. Qt .qrc/qt_add_resources for QML/assets).
Do not replace Qt resource URLs mechanically; #embed does not supply
a Qt resource namespace. Keep secrets, private keys and user data outside
embedded resources; they can be extracted from artifacts.

## Standard C++26 interface

Use __cpp_pp_embed >= 202502L plus a compile/link probe of the exact
directive, resource search, and parameters. Guard __has_embed before use.
It distinguishes __STDC_EMBED_FOUND__, __STDC_EMBED_EMPTY__ and
__STDC_EMBED_NOT_FOUND__. Empty is not the same as missing. A missing
required resource must fail; do not silently treat it as empty.

| Parameter | Semantics |
|---|---|
| limit(n) | Cap the resource count; nonnegative integer constant expression |
| prefix(tokens) | Add tokens before a nonempty resource |
| suffix(tokens) | Add tokens after a nonempty resource |
| if_empty(tokens) | Substitute tokens when the effective resource is empty, including limit(0) |
| offset(n) | C++29; use only with explicitly verified later support |
| vendor::parameter | Implementation-specific; isolate and probe |

Resource lookup is implementation-defined. Prefer controlled target
paths/explicit build inputs over relying on compiler-specific search
behavior. Avoid macro collisions with parameter names. Never read
arbitrary paths or device files from an untrusted build manifest.

```cpp
#include <climits>
#include <span>

static_assert(CHAR_BIT == 8);
constexpr unsigned char signature[]{
#embed "data.bin" limit(4)
};
static_assert(sizeof(signature) == 4);

constexpr unsigned char framed[]{
#embed "data.bin" limit(4) prefix(0x01,) suffix(,0xff) if_empty(0x00)
};
```

This assumes a known nonempty resource of at least four octets; do not
use a zero-length built-in array. For genuinely empty resources choose
a zero-length std::array, explicit sentinel with logical size, or generated
span with a separate length. Embedded bytes are not automatically
null-terminated, a valid text encoding, a typed object, or aligned for
arbitrary reinterpret_cast. Use explicit span lengths, schema/size/hash
checks where required, and endian-aware parsing; never deserialize by
casting untrusted bytes to an object.

## Build and verification

Track resource input, generator, output and consuming object dependencies
explicitly (including when compiler depfiles omit #embed). Bound resource
size before processing; validate provenance, license, deterministic output
and build/package size. Keep generated files in the build tree. For
unsupported implementations use a deterministic bounded binary-to-initializer
generator (or an appropriate platform resource system), not a hand-maintained
duplicate blob. Verify identical bytes, including NUL/high bytes, empty,
limit/prefix/suffix, missing status and regeneration on input change.

The reference uses a tracked binary fixture, generated initializer fallback,
native compile/link and macro gates, and independent forced-fallback tests.
Explicit preview mode is for verified experiments only, never a conformance
claim. Native and fallback produce the same immutable byte sequence. See
tests/fixtures/embed/README.md. Do not fake feature macros. Cross-compilation
requires target verification of the actual packaged artifact.
