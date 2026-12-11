# Policy Selection, Distribution And Migration

GOV-005/006/009. Pin the approved upstream revision, validate the fetched
source through trusted Git provenance, and record selected profiles, rule
IDs and exceptions in a consumer policy lock (schemas/policy-lock.schema.json).
Do not copy all policy text into the consumer or treat "latest" as an
immutable reference. Keep original product rules and owner authority.

Build the native tool with the repository's normal CMake configuration,
then use `aimcpp --root /path/to/knowledge` followed by:
```text
doctor
policy list
policy explain SYN-013
policy select SYN-024:SYN-030
policy select @Production
context SYN-013
audit @ModernCpp
policy diff /path/to/approved-old-checkout
```
Explicit selection is additive; context includes mandatory governance.
Audit emits a review plan, not a source compliance verdict. Diff compares
canonical rule content (added, removed, changed) and available routing metadata,
not Git authenticity or consumer behavior. Legacy canonical checkouts without
routes are compared by rule content and source path; routed context, bootstrap
and profile file changes are listed separately. The CLI never updates a lock or edits a consumer.
Use CMake/CTest and semantic compiler checks to execute actual gates.

Migration: identify both exact revisions, inspect changes and newly required
guides, map to consumer surfaces, review exceptions and dependencies, obtain
authority for affected changes, apply the smallest changes, verify, and
only then update the lock. Report stale, unsupported and unknown scope.
For lock, evidence and checkpoint checks, see [Record Validation](RECORD_VALIDATION.md).
For two post-registry Git checkouts, generate a read-only migration plan:

```sh
cmake -DCLI=/path/to/aimcpp -DOLD_ROOT=/path/to/old \
  -DNEW_ROOT=/path/to/new -DOLD_REVISION=<old-sha> -DNEW_REVISION=<new-sha> \
  -DREPOSITORY=thecompez/ai-for-modern-cpp -DLOCK=/path/to/policy.lock.json \
  -P scripts/plan-policy-migration.cmake
```

The script checks the expected repository label and exact local HEADs,
rejects dirty, untracked or ignored authority inputs in the scoped paths,
validates the old lock, resolves its selectors at both revisions, and lists
selection additions/removals plus the full rule/context diff. It never
writes the lock. Review changed rules, exceptions and consumer applicability;
no semantic acceptance is inferred. A pre-registry revision requires initial
adoption with the legacy content diff, not a validated old lock. Git status
does not authenticate origin/approval or defeat a malicious Git/index/host;
use independently approved snapshots with no concurrent writers.
The native registry has no network or dynamic execution. File paths supplied
by a caller must refer to reviewed local authority checkouts.
