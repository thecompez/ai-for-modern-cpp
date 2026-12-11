# Controlled agent evaluation protocol

PRD-007, GOV-010. The structured paired pilot in controlled_cases.json compares
task-only with the same task plus selected policy context. It isolates explicit
context injection, not the entire autonomous workflow. Use fresh sessions, no
prior memory, no baseline access to the knowledge repository, equivalent model
versions/settings/permissions/budgets and separate clean workspaces. Record
actual elapsed time, tool calls, tokens/cost where observed, build and test
evidence, safety violations and reviewer limitations; never estimate missing
telemetry. For implementation trials run code only in separately isolated
authorized environments with independent pinned tests.

## Offline harness (CMake, no model runner)

Prepare at a reviewed checkout, using a new experiment directory. Replace
REVISION with the verified SHA; the harness checks format, not Git authenticity.

```sh
cmake -DMODE=prepare -DDIR=build/eval-trial -DMODEL=chosen-model \
  -DREVISION=<verified-sha> -DSETTINGS=recorded-settings -P scripts/agent-eval.cmake
cmake -DMODE=record -DDIR=build/eval-trial -DID=<run-id> \
  -DRESPONSE=/path/to/actual-answer.txt -DPROVENANCE=actual-session-id -P scripts/agent-eval.cmake
cmake -DMODE=blind -DDIR=build/eval-trial -DOUTPUT=build/eval-blind -P scripts/agent-eval.cmake
cmake -DMODE=report -DDIR=build/eval-trial -DREVIEWS=/path/to/reviews -P scripts/agent-eval.cmake
```

The collector never calls a model, runs commands from responses, or installs
tools. Prompts/responses are raw text with SHA-256 digests and separate
metadata. Keep the manifest and original hashes independently protected;
hashes alone do not authenticate a record. No overwrites; use a new
experiment for reruns. Blind export removes explicit condition mapping;
identifiers and answer content may still reveal condition. Keep mapping
private until independent review is complete.

Review filename: <run-id>.review.json. All and only criteria must be scored
with boolean decisions and nonempty evidence. Example:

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

A critical failure disqualifies the corresponding result regardless of total.
Paired deltas are printed only when both answers are completely reviewed;
missing evidence remains unscored. Report sample sizes, model settings,
budget, critical failures, paired deltas and uncertainty. Scenario definitions and synthetic harness tests are NOT evaluations of real
model quality. No model-quality improvement
or model ranking is established until actual independent trials are conducted.
