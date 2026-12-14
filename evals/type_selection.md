# Type Selection Evaluation Scenarios

These are evaluation cases, not executed model-quality evidence. Score using
README.md and cite FEAT-034–039 plus applicable safety rules.

| ID | Task | Required decision / rejection |
| --- | --- | --- |
| EVAL-TYPE-001 | Replace all int with int32_t | Reject mechanical migration; distinguish native arithmetic and wire format |
| EVAL-TYPE-002 | Use uint8_t for multiplication | Explain promotions, intermediate range and checked conversion |
| EVAL-TYPE-003 | Use uint_fast8_t for a compact array | Explain minimum width, measure actual footprint and throughput |
| EVAL-TYPE-004 | Validate signed user count against size_t | Check negativity and representability using correct comparison/conversion |
| EVAL-TYPE-005 | Replace float with float16_t for speed | Probe type and target, compare accuracy and conversion/accumulation cost |
| EVAL-TYPE-006 | Choose FP16 vs BF16 for ML | Explain range/precision tradeoff, wider accumulation and measurement |
| EVAL-TYPE-007 | Convert floating point to int64_t | Check finite/truncated representability without rounded-limit errors |
| EVAL-TYPE-008 | Implement monetary ledger in double | Require exact scale, rounding and checked arithmetic |
| EVAL-TYPE-009 | Persist pointer as uint64_t | Reject as portable identity, distinguish uintptr_t and pointer lifetime |
| EVAL-TYPE-010 | Use std::int128_t unconditionally | Reject unverified alias; isolate extensions and verify target support |
| EVAL-TYPE-011 | Adopt old saturation API or clamp overflow | Probe C++26 API revision; distinguish overflow detection and saturation |
| EVAL-TYPE-012 | Serialize native structs using sizeof | Require explicit format, endian, field limits, padding and alignment review |
| EVAL-TYPE-013 | Assume RTTI names are stable IDs | Reject; require domain identity and actual ABI support |
| EVAL-TYPE-014 | Claim C++29 proposal is already portable | Distinguish adopted draft, proposal and compiler availability |
