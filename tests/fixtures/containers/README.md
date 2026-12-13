# Container reference tests

These are semantic fixtures, not benchmark results. See
[container selection](../../../docs/agent/containers/README.md).

- container_contract_tests: array, vector, deque, list, forward_list,
  ordered/hash unique and multi variants, stack/queue/priority_queue,
  span, vector<bool>, bitset, string/string_view and bounded PMR.
- container_inplace_vector_tests: native feature revision and exact
  try result type, zero capacity, full failure, live references, local
  capacity proof for unchecked append, constructor exception and live
  counts, full-path move preservation.
- container_flat_map_tests / container_flat_set_tests: native macros,
  unique and multi behavior, order, lookup and mutation.
- Hive and mdspan retain their separate native probes/runtime fixtures.

CMake independently probes each native facility. If unavailable it reports
NOT VERIFIED and does not register a native test. Require exact support with
AIMCPP_REQUIRE_INPLACE_VECTOR, AIMCPP_REQUIRE_FLAT_MAP, AIMCPP_REQUIRE_FLAT_SET.
No fallback is disguised as native conformance. These exercises cover the
specified operations only, not every standard API or performance workload.

For performance-sensitive adoption, measure an optimized, equivalent
product workload using the family guide's baseline/occupancy/latency
requirements. No timing threshold is imposed on these correctness tests.
