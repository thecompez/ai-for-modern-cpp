# Hive reference

The test uses noncopyable/nonmovable records and checks destruction counts,
membership independent of order, and surviving pointer/iterator identity
through insertions and erasure. Native-only checks exercise reserve,
trim_capacity and get_iterator on live elements. No stale iterator is used.
Other hive operations (including splice/reshape/sort) are documented but
not exercised. There is no benchmark claim.

The default selects native hive only when __cpp_lib_hive >= 202502L and
the exact fixture compiles/links. AIMCPP_REQUIRE_HIVE fails configuration
if unsupported. Both selected and forced std::list fallback tests run;
the fallback preserves only this limited shared contract, not hive-specific
capacity/complexity/ordering. See ctest -V -R '^hive_' for actual backend.
