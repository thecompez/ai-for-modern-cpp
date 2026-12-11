# Record Validation

Portable schemas document the lock, checkpoint and verification evidence shapes.
The CMake validator checks required fields, allowed status, revision, rule
selectors, expiry and artifact hash where applicable. Pass an independently
verified revision, trusted local CLI/root and approved artifact directory.

```sh
cmake -DKIND=lock -DRECORD=policy.lock.json -DEXPECTED_REVISION=<sha> \
  -DCLI=/path/to/aimcpp -DROOT=/path/to/knowledge -P scripts/verify-record.cmake
cmake -DKIND=evidence -DRECORD=evidence.json -DEXPECTED_REVISION=<sha> \
  -DARTIFACT_ROOT=/path/to/approved/logs -P scripts/verify-record.cmake
cmake -DKIND=checkpoint -DRECORD=checkpoint.json -DEXPECTED_REVISION=<authority-sha> \
  -P scripts/verify-record.cmake
```

For actual Git authority binding, additionally pass
`-DVERIFY_AUTHORITY_GIT=ON -DEXPECTED_REPOSITORY=thecompez/ai-for-modern-cpp`.
This checks exact HEAD and scoped clean authority paths, including ignored
and untracked files. The repository label is compared with the lock, not
authenticated by a network call. Supply independently reviewed revisions.

This is a limited structural/integrity validator, not a general JSON Schema
engine, trusted signature service or independent test executor. It cannot
authenticate the approver, establish that a log is genuine or prove a command
ran. Use trusted host approval and independently captured evidence. Do not
allow untrusted writers to change records or artifacts during validation.
