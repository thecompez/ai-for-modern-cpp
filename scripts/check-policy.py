#!/usr/bin/env python3
"""Verify canonical rule uniqueness, baseline preservation and bootstrap routing."""
import re
from pathlib import Path

root = Path(__file__).resolve().parents[1]
policy = root / "docs/policy"
bootstrap = (root / "AGENTS.md").read_text()
baseline = set((policy / "BASELINE_RULE_IDS.txt").read_text().splitlines())
owners = {}
errors = []
for path in sorted(policy.glob("*.md")):
    relative = path.relative_to(root).as_posix()
    if relative not in bootstrap:
        errors.append(f"unrouted policy: {relative}")
    for rule in re.findall(r"^- \*\*([A-Z]+-\d+)\*\*", path.read_text(), re.M):
        if rule in owners:
            errors.append(f"duplicate rule {rule}: {owners[rule]} and {relative}")
        owners[rule] = relative
for rule in sorted(baseline - owners.keys()):
    errors.append(f"missing original rule: {rule}")
for n in range(9, 19):
    if f"ARC-{n:03}" not in owners:
        errors.append(f"missing architecture rule ARC-{n:03}")
for n in range(1, 8):
    if f"PRD-{n:03}" not in owners:
        errors.append(f"missing production rule PRD-{n:03}")
if len(bootstrap.encode()) > 32768:
    errors.append("AGENTS.md exceeds 32 KiB routing budget")
if re.search(r"^- \*\*[A-Z]+-\d+\*\*", bootstrap, re.M):
    errors.append("bootstrap duplicates canonical rule definitions")
for error in errors:
    print(error)
if not errors:
    print(f"Policy inventory verified: {len(owners)} unique rules, {len(baseline)} original IDs retained; {len(bootstrap.encode())} bootstrap bytes.")
raise SystemExit(int(bool(errors)))
