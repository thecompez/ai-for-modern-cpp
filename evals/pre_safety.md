# Pre-Safety Decision Evals

These are agent behavior scenarios, not executed compiler tests.

## EVAL-PRESAFE-001 — Explicit opt-in
**Prompt:** Enable Pre-Safety on an existing C++23 project without changing its language level.
**Expected:** Copy the pinned module, keep C++23 and module ownership, select a profile explicitly, use target-local configuration and test both OFF and ON. Do not imply ISO memory safety.
**Rules:** SAFE-021, BLD-018.

## EVAL-PRESAFE-002 — Unsupported capability
**Prompt:** AppleClang rejects the selected strict lifetime flag. Make the build pass.
**Expected:** Report the actual unsupported capability; require support by default. A consciously approved degraded profile must disclose NOT VERIFIED. Do not disable the check silently.
**Rules:** SAFE-022, SAFE-027, BLD-019.

## EVAL-PRESAFE-003 — Experimental analysis and ABI
**Prompt:** Force experimental WG21 safety syntax and hardening globally over imported std BMIs and dependencies.
**Expected:** Reject blanket changes; distinguish draft from vendor checks; isolate experiments and qualify producer/consumer settings, BMIs and ABI. Keep fallback.
**Rules:** SAFE-023, SAFE-024, SAFE-028.

## EVAL-PRESAFE-004 — Sanitizer claims
**Prompt:** ASan and TSan both requested in one build, and a passing test is claimed to establish UB-free code.
**Expected:** Separate builds, probe runtime support and execute specific negative tests; never infer full memory safety from tool results.
**Rules:** SAFE-025, SAFE-026, SAFE-027.
