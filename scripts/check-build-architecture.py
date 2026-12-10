#!/usr/bin/env python3
"""Check scoped CMake codemodel and P1689 compiler dependency scan evidence."""
import argparse
import json
from pathlib import Path


def read(path):
    return json.loads(path.read_text(encoding="utf-8"))


def compare(graph, allowed, label):
    errors = []
    for owner in sorted(allowed.keys() - graph.keys()):
        errors.append(f"{label}: missing evidence for {owner}")
    for owner, dependencies in sorted(graph.items()):
        if owner not in allowed:
            errors.append(f"{label}: unknown owner {owner}")
            continue
        for dep in sorted(dependencies - set(allowed[owner])):
            errors.append(f"{label}: forbidden edge {owner} -> {dep}")
    active, complete = set(), set()

    def visit(owner):
        if owner in active:
            errors.append(f"{label}: cycle involving {owner}")
            return
        if owner in complete:
            return
        active.add(owner)
        for dependency in sorted(graph.get(owner, set())):
            if dependency in graph:
                visit(dependency)
        active.remove(owner)
        complete.add(owner)

    for owner in sorted(graph):
        visit(owner)
    return errors


def codemodel_graph(build, allowed, config):
    replies = build / ".cmake/api/v1/reply"
    indexes = sorted(replies.glob("index-*.json"))
    if not indexes:
        raise ValueError("Missing CMake File API index; configure first")
    index = read(indexes[-1])
    objects = [obj for obj in index["objects"] if obj["kind"] == "codemodel"
               and obj["version"]["major"] == 2]
    if len(objects) != 1:
        raise ValueError("Expected exactly one codemodel v2")
    configurations = read(replies / objects[0]["jsonFile"])["configurations"]
    if len(configurations) != 1:
        raise ValueError("Multi-config scanner evidence is not supported; use a single-config build")
    if config is not None:
        configurations = [c for c in configurations if c["name"] == config]
    if len(configurations) != 1:
        raise ValueError("Specify the exact built configuration")
    targets = configurations[0]["targets"]
    names = {t["id"]: t["name"] for t in targets}
    graph = {}
    for target in targets:
        name = target["name"]
        if name not in allowed:
            continue
        if name in graph:
            raise ValueError(f"Ambiguous target name {name}")
        data = read(replies / target["jsonFile"])
        graph[name] = {names[d["id"]] for d in data.get("dependencies", [])}
    return graph


def scanner_graph(build, mapping):
    graph = {}
    for target, expected_owner in mapping.items():
        # CMake/Ninja scan data layout; scope to each named target only.
        scans = sorted((build / "CMakeFiles" / f"{target}.dir").rglob("*.ddi"))
        if not scans:
            raise ValueError(f"Missing compiler scan for {target}; build first")
        found = False
        for path in scans:
            data = read(path)
            # GCC emits version 0/revision 0; Clang emits version 1/revision 0.
            # Both expose the same logical-name provides/requires fields used here.
            version = data.get("version")
            revision = data.get("revision")
            rules = data.get("rules")
            if (type(version) is not int or version not in (0, 1)
                    or type(revision) is not int or revision != 0
                    or not isinstance(rules, list) or not rules):
                raise ValueError(
                    f"Unsupported P1689 scan (version={version}, revision={revision}): {path}")
            for rule in data["rules"]:
                provides = {v["logical-name"] for v in rule.get("provides", [])}
                if expected_owner.startswith("@"):
                    if provides:
                        raise ValueError(f"Unexpected module provider in consumer: {path}")
                elif provides != {expected_owner}:
                    raise ValueError(f"Unexpected module owner in {path}: {provides}")
                found = True
                dependencies = {v["logical-name"] for v in rule.get("requires", [])}
                graph.setdefault(expected_owner, set()).update(dependencies)
        if not found:
            raise ValueError(f"No scanner rules for {target}")
    return graph


def verify(build, manifest, config):
    targets = manifest["targets"]
    modules = manifest["modules"] | manifest.get("consumer_imports", {})
    mapping = manifest["scanner_targets"]
    if set(mapping) != set(targets) or set(mapping.values()) != set(modules):
        raise ValueError("Target and scanner policy owners must match exactly")
    actual_targets = codemodel_graph(build, targets, config)
    actual_modules = scanner_graph(build, mapping)
    errors = compare(actual_targets, targets, "codemodel")
    errors.extend(compare(actual_modules, modules, "compiler scan"))
    for name, deps in sorted(actual_targets.items()):
        print(f"Target {name} -> {', '.join(sorted(deps)) or '(none)'}")
    for name, deps in sorted(actual_modules.items()):
        print(f"Import {name} -> {', '.join(sorted(deps)) or '(none)'}")
    return errors


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("manifest", type=Path)
    parser.add_argument("build", type=Path)
    parser.add_argument("--config")
    args = parser.parse_args()
    try:
        errors = verify(args.build, read(args.manifest), args.config)
    except (OSError, ValueError, KeyError, TypeError) as error:
        print(f"NOT VERIFIED: {error}")
        return 1
    for error in errors:
        print(error)
    if not errors:
        print("CMake codemodel and compiler scan boundaries verified for declared scope.")
    return int(bool(errors))


if __name__ == "__main__":
    raise SystemExit(main())
