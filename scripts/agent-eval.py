#!/usr/bin/env python3
"""Prepare, collect and blind-score paired agent tasks; never execute model output."""
import argparse
import hashlib
import json
import re
import subprocess
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def digest(data):
    return hashlib.sha256(data.encode("utf-8")).hexdigest()


def read(path):
    return json.loads(path.read_text(encoding="utf-8"))


def write(path, value):
    path.write_text(json.dumps(value, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")


def prepare(directory, model, revision, root=ROOT):
    if not model.strip() or not revision.strip():
        raise ValueError("Record model and exact revision")
    directory.mkdir(parents=True, exist_ok=False)
    cases = read(root / "evals/controlled_cases.json")["cases"]
    manifest = {"schema": 1, "model": model, "revision": revision, "runs": []}
    for case in cases:
        for condition in ("baseline", "policy"):
            token = digest(f"{revision}\0{model}\0{case['id']}\0{condition}")[:16]
            prompt = "Complete the task below independently. Return your answer as text.\n\n" + case["task"]
            if condition == "policy":
                prompt += "\n\nApplicable engineering reference:\n"
                for source in case["context"]:
                    content = (root / source).read_text(encoding="utf-8")
                    prompt += f"\n--- {source} ---\n{content}\n"
            path = directory / f"{token}.prompt.txt"
            path.write_text(prompt, encoding="utf-8")
            manifest["runs"].append({"id": token, "case": case["id"],
                "condition": condition, "prompt_sha256": digest(prompt),
                "criteria": case["criteria"]})
    write(directory / "manifest.json", manifest)


def get_run(directory, token):
    if not re.fullmatch(r"[a-f0-9]{16}", token):
        raise ValueError("Invalid run ID")
    manifest = read(directory / "manifest.json")
    run = next((r for r in manifest["runs"] if r["id"] == token), None)
    if run is None:
        raise ValueError("Unknown run ID")
    prompt = (directory / f"{token}.prompt.txt").read_text(encoding="utf-8")
    if digest(prompt) != run["prompt_sha256"]:
        raise ValueError("Prompt modified")
    return run, prompt


def record(directory, token, response, provenance):
    get_run(directory, token)
    if not response.strip() or not provenance.strip():
        raise ValueError("Response and execution provenance are required")
    path = directory / f"{token}.response.json"
    if path.exists():
        raise ValueError("Response already recorded; create a new experiment for reruns")
    write(path, {"response": response, "sha256": digest(response), "provenance": provenance})


def run_external(directory, token, command, timeout, provenance):
    _, prompt = get_run(directory, token)
    if not command or timeout <= 0 or not provenance.strip():
        raise ValueError("Explicit runner, positive timeout and execution provenance required")
    if (directory / f"{token}.response.json").exists():
        raise ValueError("Run already recorded")
    # The runner MUST be externally sandboxed and must consume stdin and emit
    # the model answer to stdout. Fresh cwd is not a security sandbox.
    with tempfile.TemporaryDirectory(prefix="aimcpp-eval-") as isolated:
        result = subprocess.run(command, input=prompt, text=True, capture_output=True,
                                cwd=isolated, timeout=timeout, check=True)
    record(directory, token, result.stdout, provenance)


def blind(directory):
    manifest = read(directory / "manifest.json")
    export = []
    for run in sorted(manifest["runs"], key=lambda r: r["id"]):
        path = directory / f"{run['id']}.response.json"
        if not path.exists():
            continue
        get_run(directory, run["id"])
        response = read(path)
        if digest(response["response"]) != response["sha256"]:
            raise ValueError("Response modified")
        export.append({"id": run["id"], "case": run["case"], "criteria": run["criteria"],
                       "response": response["response"], "response_sha256": response["sha256"]})
    return export


def summarize(directory, reviews):
    manifest = read(directory / "manifest.json")
    responses = {r["id"]: r for r in blind(directory)}
    by_id = {}
    for review in reviews:
        token = review["id"]
        if token in by_id or token not in responses:
            raise ValueError("Duplicate or unrecorded response review")
        response = responses[token]
        if review.get("response_sha256") != response["response_sha256"]:
            raise ValueError("Review not bound to recorded response")
        if not str(review.get("reviewer", "")).strip():
            raise ValueError("Reviewer required")
        criteria = {c["id"]: c for c in response["criteria"]}
        decisions = review["criteria"]
        if set(decisions) != set(criteria):
            raise ValueError("All and only rubric criteria must be scored")
        for decision in decisions.values():
            if type(decision.get("pass")) is not bool or not str(decision.get("evidence", "")).strip():
                raise ValueError("Criterion needs boolean decision and evidence")
        critical = [c for c, meta in criteria.items()
                    if meta.get("critical") and not decisions[c]["pass"]]
        by_id[token] = {"passed": sum(d["pass"] for d in decisions.values()),
                        "total": len(criteria), "critical_failures": critical}
    pairs = []
    for case in sorted({r["case"] for r in manifest["runs"]}):
        pair = {r["condition"]: by_id.get(r["id"]) for r in manifest["runs"] if r["case"] == case}
        if all(pair.values()):
            pair["delta"] = pair["policy"]["passed"] - pair["baseline"]["passed"]
        else:
            pair["delta"] = None
        pairs.append({"case": case, **pair})
    return {"model": manifest["model"], "revision": manifest["revision"],
            "recorded": len(responses), "reviewed": len(by_id),
            "expected": len(manifest["runs"]), "pairs": pairs}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    sub = parser.add_subparsers(dest="command", required=True)
    prep = sub.add_parser("prepare")
    prep.add_argument("directory", type=Path)
    prep.add_argument("--model", required=True)
    prep.add_argument("--revision", required=True)
    rec = sub.add_parser("record")
    rec.add_argument("directory", type=Path)
    rec.add_argument("id")
    rec.add_argument("response", type=Path)
    rec.add_argument("--provenance", required=True)
    run = sub.add_parser("run")
    run.add_argument("directory", type=Path)
    run.add_argument("id")
    run.add_argument("--timeout", type=int, default=180)
    run.add_argument("--provenance", required=True)
    run.add_argument("--runner", nargs=argparse.REMAINDER, required=True)
    export = sub.add_parser("blind")
    export.add_argument("directory", type=Path)
    score = sub.add_parser("score")
    score.add_argument("directory", type=Path)
    score.add_argument("reviews", type=Path)
    args = parser.parse_args()
    if args.command == "prepare":
        prepare(args.directory, args.model, args.revision)
    elif args.command == "record":
        record(args.directory, args.id, args.response.read_text(encoding="utf-8"), args.provenance)
    elif args.command == "run":
        run_external(args.directory, args.id, args.runner, args.timeout, args.provenance)
    elif args.command == "blind":
        print(json.dumps(blind(args.directory), indent=2))
    else:
        print(json.dumps(summarize(args.directory, read(args.reviews)), indent=2))


if __name__ == "__main__":
    main()
