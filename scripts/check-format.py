#!/usr/bin/env python3
"""Check tracked, project-owned C++ sources using clang-format and layout rules."""

import argparse
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SUFFIXES = {".cppm", ".cpp", ".hpp", ".h"}
EXCLUDED = {"vendor", "third_party", "external", "generated", "build"}

# Mask comments and literals without changing line/column positions.
TOKEN = re.compile(
    r'(?P<raw>(?:u8|u|U|L)?R"(?P<delimiter>[^()\s\\]{0,16})\(.*?\)(?P=delimiter)")'
    r'|(?P<block>/\*.*?\*/)|(?P<line>//[^\n]*)'
    r'|(?P<literal>"(?:\\.|[^"\\\n])*"|(?<![\w])\'(?:\\.|[^\'\\\n])*\')',
    re.DOTALL,
)
MODULE = re.compile(r"^(?:export\s+)?module(?:\s+[^;]+)?\s*;$")
IMPORT = re.compile(r"^(?:export\s+)?import\s+.+;$")
INCLUDE = re.compile(r"^#\s*include\b")
NAMESPACE = re.compile(r"^(?:export\s+)?(?:inline\s+)?namespace\b[^;{]*\{")


def masked_source(source):
    protected = set()

    def mask(match):
        value = match.group()
        if match.group("raw"):
            first = source.count("\n", 0, match.start())
            protected.update(range(first, first + value.count("\n") + 1))
        return "".join("\n" if char == "\n" else " " for char in value)

    return TOKEN.sub(mask, source), protected


def layout_errors(source):
    """Conservative lexical checks; not a C++ parser or Doxygen validator."""
    code, protected = masked_source(source)
    lines = source.splitlines()
    stripped = [line.strip() for line in code.splitlines()]
    issues = []

    def report(index, rule, reason):
        issues.append(f"{index + 1}: {rule}: {reason}")

    def attached_start(index):
        # Find documentation immediately preceding a declaration.
        while index > 0 and lines[index - 1].strip().endswith("*/"):
            end = index - 1
            start = end
            while start > 0 and "/*" not in lines[start]:
                start -= 1
            if "/*" not in lines[start] or stripped[start]:
                break
            if re.search(r"[@\\]file\b", "\n".join(lines[start:index])):
                break
            index = start
        while index > 0 and lines[index - 1].lstrip().startswith(("///", "//!")):
            index -= 1
        return index

    def require_gap(index, rule):
        start = attached_start(index)
        if start > 0 and lines[start - 1].strip():
            report(start, rule, "expected one blank line before independent section/declaration")

    # Detect a detached, declaration-level Doxygen block. File headers are
    # intentionally separated from the following module/include section.
    for match in TOKEN.finditer(source):
        if not match.group("block"):
            continue
        value = match.group()
        if not value.startswith(("/*!", "/**")) or value.startswith(("/*!<", "/**<")):
            continue
        if re.search(r"[@\\]file\b", value):
            continue
        if not re.search(r"[@\\]brief\b", value):
            continue
        suffix = source[match.end():]
        if re.match(r"[ \t]*\n[ \t]*\n", suffix):
            following = suffix.lstrip()
            if following and not following.startswith(("//", "/*", "}", "#")):
                report(source.count("\n", 0, match.end()), "SYN-028",
                       "Doxygen block must remain attached to its declaration")

    stack = []
    previous_kind = None
    previous_end = False
    previous_assertion = False
    for i, line in enumerate(lines):
        if i not in protected:
            if line.rstrip(" \t") != line:
                report(i, "SYN-029", "trailing whitespace")
            if re.match(r"^[ ]*\t", line):
                report(i, "SYN-029", "tab in indentation")
            if i and not line.strip() and not lines[i - 1].strip():
                report(i, "SYN-024", "consecutive blank lines")
        current = stripped[i]
        if not current:
            continue
        kind = (
            "module" if MODULE.fullmatch(current) else
            "include" if INCLUDE.match(current) else
            "import" if IMPORT.fullmatch(current) else
            "namespace" if NAMESPACE.match(current) else None
        )
        namespace_scope = all(item == "namespace" for item in stack)
        if namespace_scope:
            if kind and previous_kind and kind != previous_kind:
                require_gap(i, "SYN-027")
            elif kind == "module" and previous_kind == "module":
                require_gap(i, "SYN-027")
            elif kind == "module" and i > 0 and previous_kind is None and not stack:
                require_gap(i, "SYN-027")
            elif previous_kind == "namespace" and not current.startswith("}"):
                require_gap(i, "SYN-024")
            elif previous_end and not current.startswith(("}", ";", "#")):
                # Adjacent assertions may form a logical verification group.
                if not (previous_assertion and current.startswith("static_assert(")):
                    require_gap(i, "SYN-024")

        # Only treat braces outside comments/literals as scopes. Complex
        # macro/conditional declarations remain subject to human review.
        namespace_open = kind == "namespace"
        closed_non_namespace = False
        for char in current:
            if char == "{":
                stack.append("namespace" if namespace_open else "other")
                namespace_open = False
            elif char == "}" and stack:
                closed_non_namespace = stack.pop() == "other"
        at_namespace = all(item == "namespace" for item in stack)
        if kind:
            previous_kind = kind
            previous_end = False
        elif current.startswith("#"):
            previous_kind = None
            previous_end = False
        else:
            previous_kind = None
            previous_end = at_namespace and (
                current.endswith(";") or (current.endswith("}") and closed_non_namespace)
            )
        previous_assertion = current.startswith("static_assert(")
    return issues


def tracked_sources():
    result = subprocess.run(
        ["git", "ls-files", "-z"], cwd=ROOT, check=True, capture_output=True
    )
    return [
        ROOT / path for path in result.stdout.decode().split("\0")
        if path and Path(path).suffix in SUFFIXES
        and not EXCLUDED.intersection(Path(path).parts)
    ]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--clang-format", default="clang-format-18")
    parser.add_argument("--apply", action="store_true",
                        help="apply clang-format to selected files; still check layout")
    parser.add_argument("paths", nargs="*", type=Path,
                        help="explicit source paths (default: all tracked project C++)")
    args = parser.parse_args()
    paths = args.paths or tracked_sources()
    if not paths:
        parser.error("no project C++ source files selected")
    try:
        version = subprocess.check_output([args.clang_format, "--version"], text=True)
    except (OSError, subprocess.CalledProcessError) as error:
        parser.error(f"clang-format 18 is required: {error}")
    if not re.search(r"\bversion 18\.", version):
        parser.error(f"expected clang-format 18.x, got {version.strip()}")
    command = [args.clang_format, "--style=file"]
    command += ["-i"] if args.apply else ["--dry-run", "--Werror"]
    result = subprocess.run(command + [str(path) for path in paths], cwd=ROOT)
    failed = result.returncode != 0
    for path in paths:
        for issue in layout_errors(path.read_text(encoding="utf-8")):
            print(f"{path}:{issue}", file=sys.stderr)
            failed = True
    if not failed:
        print(f"Source layout verified for {len(paths)} C++ files ({version.strip()}).")
    return int(failed)


if __name__ == "__main__":
    sys.exit(main())
