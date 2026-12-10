# Resource embedding reference

The tracked resource.bin contains ASCII plus NUL, 0xff and 0x80. Its exact
bytes are verified at compile time and runtime. A generated empty resource
and an explicitly missing path test detection; limit, prefix, suffix and
if_empty are checked by compile-time oracles.

The bounded Python generator reads the same resource and writes a deterministic
initializer fragment in the build directory. The consuming object declares
explicit resource dependencies. The forced fallback is tested separately.
The native-Ninja incremental integration test copies the fixture to an
isolated directory, changes only the binary resource, requires both selected
and fallback object rebuilds to reject the old byte oracle, then restores
the resource and verifies both targets. It never modifies tracked inputs.
The reference is not a general asset pipeline, cryptographic validation
mechanism or Qt resource replacement. Requires octet bytes.

Options: AIMCPP_REQUIRE_EMBED (strict standard macro plus exact API),
AIMCPP_ENABLE_EMBED_PREVIEW (default OFF; extension experimentation only).
Use a fresh configuration for new compiler/STL/flags/probe inputs. Run
ctest -V -R '^embed_' to see selected backend. Probe success is not
whole-library conformance or proof on other platforms.
