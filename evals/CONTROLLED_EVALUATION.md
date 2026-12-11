# Controlled agent evaluation protocol

PRD-007. The Markdown eval catalogue contains human-readable scenarios.
The structured paired pilot in controlled_cases.json contains four tasks
(architecture, module ownership, distributed replay, C++ data modeling).
It compares a task-only prompt with the same task plus selected policy
context. This isolates explicit context injection, not the entire autonomous
workflow. Use fresh sessions, no prior memory, and no access to the
knowledge repository in the baseline condition. Run multiple models and
repetitions with identical settings, permissions, limits and clean
workspaces per pair. Record model, settings, tool permissions, exact
repository revision, trial and execution provenance. Do not execute
model-generated code on the host.

## Manual paired evaluation

1. For every case in controlled_cases.json, prepare a baseline prompt
   containing only task text, and a policy prompt containing the same task
   followed by the listed context files at the recorded revision.
2. Give each run an opaque identifier. Save the exact prompt and response
   as separate text files, record their SHA-256 hashes (for example with
   cmake -E sha256sum), and preserve the mapping from identifier to case,
   condition and model privately. Never overwrite prior evidence.
3. Collect answers from fresh authorized model sessions. Use only
   separately isolated builds for implementation tasks. The repository
   no longer includes a model-runner or automated scoring harness.
4. Give an independent reviewer the response, case identifier, rubric
   and response hash without the condition mapping. The answer can
   reveal its condition; record that limitation. Require all and only
   the case's criteria, binary pass/fail, direct evidence and reviewer ID.

Example review record:

```json
{
  "id": "opaque-run-id",
  "response_sha256": "exact recorded SHA-256",
  "reviewer": "independent reviewer identifier",
  "criteria": {
    "style": {"pass": true, "evidence": "specific answer evidence"}
  }
}
```

Verify the hashes and completeness of the review before unblinding.
A critical failure disqualifies a result regardless of total. Report
critical failures separately. Only compare a paired delta when both
responses have complete reviews; missing answers or reviews remain
unscored. Report sample size, model versions, pairing, critical failures,
scoring limitations and uncertainty. Do not rank models or claim
improvement from a small unrepresentative pilot.

## Execution status

Scenario definitions are NOT evaluations of AI model quality. No real
model outputs or scores are committed without authorized execution and
review. Automated runner, blind-export and score bookkeeping are no
longer provided; the paired protocol and rubric remain available.
