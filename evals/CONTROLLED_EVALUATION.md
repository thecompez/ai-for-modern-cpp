# Controlled agent evaluation protocol

PRD-007. The Markdown eval catalogue contains human-readable scenarios.
The structured paired pilot in controlled_cases.json contains four tasks
(architecture, module ownership, distributed replay, C++ data modeling).
It compares a task-only prompt with the same task plus selected policy
context. This isolates explicit context injection, not the entire autonomous
workflow. Run multiple models and repetitions with identical model settings,
tool permissions, limits and clean workspaces per pair; record provenance
and budget. Use fresh sessions, no prior memory, and no access to the
knowledge repository in the baseline condition. Do not execute model-
generated code on the host. Use separately isolated builds if evaluating
implementation tasks.

## Prepare and collect

```sh
python3 scripts/agent-eval.py prepare /tmp/aimcpp-pilot --model MODEL_AND_VERSION --revision "$(git rev-parse HEAD)"
```

For each ID in manifest.json, submit its .prompt.txt in a fresh session.
Save the exact response as a file, with no editorial changes, then:

```sh
python3 scripts/agent-eval.py record /tmp/aimcpp-pilot ID answer.txt --provenance "runner/model/version/settings and execution ID"
```

Alternatively supply an explicitly authorized, externally sandboxed adapter
that accepts the prompt on stdin and writes only the model answer on stdout:

```sh
python3 scripts/agent-eval.py run /tmp/aimcpp-pilot ID --timeout 180 --provenance "model/version/settings/run ID" --runner /absolute/path/to/approved-runner
```

Runner execution is opt-in and may incur model cost. The harness does not
supply credentials, bypass permissions, install tools, or sandbox the runner.
Its temporary working directory is not a security boundary. The operator
must use a restricted environment with no unrelated data or knowledge access,
and record actual model/settings. Avoid passing secrets in command arguments.
Treat output as untrusted text.

## Blind review and comparison

```sh
python3 scripts/agent-eval.py blind /tmp/aimcpp-pilot > /tmp/blind.json
```

Give the blind export to an independent reviewer without manifest/prompt
condition mapping. The answer itself can reveal the condition; record that
limitation. Use each criterion as binary pass/fail with direct evidence.
A critical failure disqualifies a result regardless of total; the harness
reports critical failures separately. Preserve the response hash in reviews:

```json
[
  {
    "id": "16-character run ID",
    "response_sha256": "exact hash from blind export",
    "reviewer": "independent reviewer identifier",
    "criteria": {
      "style": {"pass": true, "evidence": "specific evidence from answer"}
    }
  }
]
```

Supply all and only the criteria for each reviewed case. Then:

```sh
python3 scripts/agent-eval.py score /tmp/aimcpp-pilot reviews.json
```

Unrecorded/unreviewed runs remain unscored. A paired delta is reported only
when both responses are scored. Repeat with a new directory and exact
settings for each model/trial. Report sample size, model versions, critical
failures, pairing, scoring limitations and uncertainty; do not rank models
or claim improvement from a small unrepresentative pilot.

## Execution status

The harness tests use synthetic text and a deterministic fake runner solely
to verify bookkeeping, integrity, and scoring. They are NOT evaluations of
AI model quality. No real model outputs or scores are committed without actual
authorized model execution and review.
