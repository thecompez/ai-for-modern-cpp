# Production Engineering Decision Guide

PRD-001–007, SEC, DB, TST and CHG. Apply proportional to product exposure
and operational risk; a local library does not need a cluster.

## API and security
Document schema/version, compatibility window, ownership, authn/authz at
every trust boundary, validation, size/rate limits, timeout/cancellation and
typed errors. Add contract and negative tests. Threat model actors/assets,
trust transitions, attack paths and mitigations; least privilege, secret
rotation, dependency trust, safe logs and incident response. Never infer
authorization from a UI flag. Verify applicable OWASP controls.

## Observability and reliability
Use structured logs with correlation IDs, bounded cardinality metrics
(latency/error/rate/saturation), and sampled traces for meaningful boundaries.
Define service-level indicators and owner-approved objectives, error budgets
and alerts based on symptoms. Redact identifiers/secrets as required;
telemetry failure must not lose the original error. Test instrumentation,
missing collector, overload, restart and graceful shutdown. Define RTO/RPO
and verify restore, not just backup creation. Distinguish liveness/readiness
and startup; health checks must not create cascading failure.

### Choosing a diagnostic

| Signal | Decision |
|---|---|
| Domain error | Return a structured reason such as an unsupported protocol code |
| Recoverable failure | Preserve operation, cause and safe retry or cancellation information for the caller |
| Contract violation | Treat an impossible internal state under subsystem failure policy |
| Assertion | Check a developer assumption without side effects, even if checks can be disabled |
| Log | Record an actionable event once at the recovery boundary, with safe context |
| Trace | Correlate sampled spans across steps or backends |
| Metric | Record bounded aggregates under [PERF-041](../PERFORMANCE.md) |
| Telemetry | Control export, consent where applicable, minimization, access and retention of collected signals |
| Crash diagnostic | Restrict dumps and symbolized stacks as sensitive artifacts, record build identity and use platform-safe capture |

For example, return an invalid opcode to the parser's caller. At the handling
boundary record the protocol version, field offset, stable reason and safe
next action when useful. Avoid logging raw packets or repeating the failure
at each layer. Keep request IDs out of metric labels. Rate-limit recurring
events and test redaction and collector loss under load.

## Dependencies and packaging
Select system packages, Conan or vcpkg based on supported toolchains, ABI,
target triplets and distribution. Pin manifests and resolved dependencies
(lockfiles where supported), registries, compiler/STL and build profiles.
Audit transitive licenses/vulnerabilities and provenance; generate SBOM
(SPDX/CycloneDX) when needed; verify clean builds and update/rollback.
Do not silently download mutable unreviewed code or vendor unnecessary libs.

## Containers and deployment
Container only when useful; pin base image digest, multi-stage build, use
least privilege/non-root runtime, minimal filesystem and runtime dependencies.
Keep secrets out of images/layers; configure resource limits and graceful
signals. Deployment requires immutable artifacts, environment configuration,
compatible migrations, rollback/forward strategy, health gates and tested
backup/restore. Canary/rolling/blue-green depend on actual operational model.
Avoid Kubernetes for simple deployments without demonstrated need.
Record platform packaging/signing, release provenance, smoke checks and
explicit authorized delivery. Test exact artifact in target environment.

## Evaluation evidence
Store task, model/version, revision, prompt, observed tools/diff, rubric,
critical failures and reproducible test results. Compare same task and
environment with/without policy; no scores for hypothetical outcomes.
Do not confuse text presence checks with agent behavior execution. Use the [controlled evaluation protocol](../../../evals/CONTROLLED_EVALUATION.md) and paired rubric; scenario definitions are not model results.

References: [OpenTelemetry](https://opentelemetry.io/docs/concepts/signals/),
[Google SRE](https://sre.google/books/), [OWASP ASVS](https://owasp.org/www-project-application-security-verification-standard/),
[Conan](https://docs.conan.io/2/), [vcpkg](https://learn.microsoft.com/vcpkg/),
[OCI](https://opencontainers.org/), [SPDX](https://spdx.dev/).
